#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <obs-module.h>
#include <graphics/graphics.h>
#include <windows.h>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstdint>
#include <exception>
#include <mutex>
#include <new>
#include <thread>

namespace {
constexpr uint32_t BASE_W=440, BASE_H=540;
enum Pose : size_t { Idle=0, Left, LeftAlt, Right, RightAlt, Both, Mouse };
constexpr std::array<const char*,7> files={"assets/idle.png","assets/left.png","assets/left_alt.png","assets/right.png","assets/right_alt.png","assets/both.png","assets/mouse.png"};
std::atomic<uint64_t> leftUntil{0}, rightUntil{0}, bothUntil{0}, mouseUntil{0};
std::atomic<bool> stopHookLoop{false};
std::atomic<DWORD> hookThreadId{0};
HHOOK keyboardHook=nullptr, mouseHook=nullptr;
std::thread hookThread;
std::mutex lifecycleMutex, readyMutex;
std::condition_variable readyCv;
unsigned sourceCount=0;
obs_source_info sourceInfo{};

uint64_t nowMs(){ return GetTickCount64(); }
enum class Side{Left,Right,Both};
Side sideFor(UINT vk, UINT scan=0){
 if(vk==VK_SHIFT||vk==VK_CONTROL||vk==VK_MENU){UINT mapped=MapVirtualKeyW(scan,MAPVK_VSC_TO_VK_EX); if(mapped) vk=mapped;}
 if(vk==VK_SPACE) return Side::Both;
 switch(vk){
 case '1':case '2':case '3':case '4':case '5':case 'Q':case 'W':case 'E':case 'R':case 'T':
 case 'A':case 'S':case 'D':case 'F':case 'G':case 'Z':case 'X':case 'C':case 'V':case 'B':
 case VK_TAB:case VK_CAPITAL:case VK_LSHIFT:case VK_LCONTROL:case VK_LMENU:return Side::Left;
 case '6':case '7':case '8':case '9':case '0':case 'Y':case 'U':case 'I':case 'O':case 'P':
 case 'H':case 'J':case 'K':case 'L':case 'N':case 'M':case VK_OEM_1:case VK_OEM_COMMA:
 case VK_OEM_PERIOD:case VK_OEM_2:case VK_OEM_3:case VK_OEM_4:case VK_OEM_5:case VK_OEM_6:
 case VK_OEM_7:case VK_RETURN:case VK_BACK:case VK_RSHIFT:case VK_RCONTROL:case VK_RMENU:return Side::Right;
 default:return Side::Both;
 }
}
void noteKey(UINT vk,UINT scan){
 uint64_t until=nowMs()+180;
 switch(sideFor(vk,scan)){case Side::Left:leftUntil=until;break;case Side::Right:rightUntil=until;break;default:bothUntil=until;break;}
}
LRESULT CALLBACK keyboardProc(int code,WPARAM msg,LPARAM data){
 if(code==HC_ACTION&&(msg==WM_KEYDOWN||msg==WM_SYSKEYDOWN)){auto*k=reinterpret_cast<KBDLLHOOKSTRUCT*>(data);if(k)noteKey(k->vkCode,k->scanCode);}
 return CallNextHookEx(keyboardHook,code,msg,data);
}
LRESULT CALLBACK mouseProc(int code,WPARAM msg,LPARAM data){
 if(code==HC_ACTION&&(msg==WM_LBUTTONDOWN||msg==WM_RBUTTONDOWN||msg==WM_MBUTTONDOWN))mouseUntil=nowMs()+230;
 return CallNextHookEx(mouseHook,code,msg,data);
}
void hookLoop(){
 MSG m{};PeekMessageW(&m,nullptr,WM_USER,WM_USER,PM_NOREMOVE);
 hookThreadId=GetCurrentThreadId();readyCv.notify_all();
 HMODULE module=nullptr;
 GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,reinterpret_cast<LPCWSTR>(&sourceInfo),&module);
 keyboardHook=SetWindowsHookExW(WH_KEYBOARD_LL,keyboardProc,module,0);
 mouseHook=SetWindowsHookExW(WH_MOUSE_LL,mouseProc,module,0);
 if(!keyboardHook||!mouseHook) blog(LOG_WARNING,"Kodari Avatar: input hook setup failed (keyboard=%d mouse=%d error=%lu)",keyboardHook!=nullptr,mouseHook!=nullptr,GetLastError());
 else blog(LOG_INFO,"Kodari Avatar: global input activity hooks active; typed text is not captured.");
 while(!stopHookLoop.load()&&GetMessageW(&m,nullptr,0,0)>0){TranslateMessage(&m);DispatchMessageW(&m);}
 if(keyboardHook){UnhookWindowsHookEx(keyboardHook);keyboardHook=nullptr;}
 if(mouseHook){UnhookWindowsHookEx(mouseHook);mouseHook=nullptr;}
 hookThreadId=0;
}
void startHooks(){
 std::lock_guard<std::mutex> lock(lifecycleMutex);
 if(hookThread.joinable()) return;
 stopHookLoop=false;
 try{hookThread=std::thread(hookLoop);}catch(const std::exception&e){blog(LOG_WARNING,"Kodari Avatar: hook thread failed: %s",e.what());return;}
 std::unique_lock<std::mutex> ready(readyMutex);
 readyCv.wait_for(ready,std::chrono::seconds(3),[]{return hookThreadId.load()!=0;});
}
void stopHooks(){
 std::lock_guard<std::mutex> lock(lifecycleMutex);
 if(!hookThread.joinable())return;
 stopHookLoop=true;DWORD id=hookThreadId.load();if(id)PostThreadMessageW(id,WM_QUIT,0,0);hookThread.join();
}
Pose getPose(){
 uint64_t n=nowMs();if(mouseUntil.load()>n)return Mouse;
 bool l=leftUntil.load()>n,r=rightUntil.load()>n,b=bothUntil.load()>n;
 if(b||(l&&r))return Both;if(l)return Left;if(r)return Right;return Idle;
}
struct Avatar{std::array<gs_texture_t*,7> tex{};std::atomic<uint32_t> width{BASE_W};};
const char* getName(void*){return "Kodari Avatar";}
void* create(obs_data_t*settings,obs_source_t*){
 auto*c=new(std::nothrow)Avatar();if(!c)return nullptr;
 int w=(int)obs_data_get_int(settings,"width");c->width=(uint32_t)(w<160?BASE_W:w);
 obs_enter_graphics();
 for(size_t i=0;i<files.size();++i){
  char*p=obs_module_file(files[i]);
  if(!p){blog(LOG_ERROR,"Kodari Avatar: obs_module_file failed for '%s' (plugin data folder not found)",files[i]);continue;}
  c->tex[i]=gs_texture_create_from_file(p);
  if(c->tex[i]){
   blog(LOG_INFO,"Kodari Avatar: loaded texture '%s' from '%s' (%u x %u)",files[i],p,gs_texture_get_width(c->tex[i]),gs_texture_get_height(c->tex[i]));
  }else{
   blog(LOG_ERROR,"Kodari Avatar: FAILED to load texture '%s' from '%s'",files[i],p);
  }
  bfree(p);
 }
 obs_leave_graphics();
 unsigned loaded=0;for(auto*t:c->tex)if(t)++loaded;
 blog(loaded?LOG_INFO:LOG_ERROR,"Kodari Avatar: source created; %u of %zu pose textures loaded",loaded,files.size());
 {std::lock_guard<std::mutex> lock(lifecycleMutex);++sourceCount;}
 startHooks();
 return c;
}
void destroy(void*data){
 auto*c=(Avatar*)data;if(!c)return;obs_enter_graphics();for(auto*t:c->tex)if(t)gs_texture_destroy(t);obs_leave_graphics();delete c;
 bool last=false;{std::lock_guard<std::mutex> lock(lifecycleMutex);if(sourceCount)--sourceCount;last=sourceCount==0;}
 if(last)stopHooks();
}
void update(void*d,obs_data_t*s){auto*c=(Avatar*)d;if(c){int w=(int)obs_data_get_int(s,"width");c->width=(uint32_t)(w<160?BASE_W:w);}}
uint32_t width(void*d){auto*c=(Avatar*)d;return c?c->width.load():BASE_W;}
uint32_t height(void*d){uint32_t w=width(d);return (uint32_t)((uint64_t)w*BASE_H/BASE_W);}
void render(void*d,gs_effect_t*){
 auto*c=(Avatar*)d;if(!c)return;uint64_t t=nowMs();Pose p=getPose();size_t i=(size_t)p;
 if(p==Left)i=((t/115)%2)?LeftAlt:Left;
 if(p==Right)i=((t/115)%2)?RightAlt:Right;
 gs_texture_t*tex=c->tex[i];if(!tex)tex=c->tex[Idle];if(!tex){static bool warned=false;if(!warned){blog(LOG_ERROR,"Kodari Avatar: render skipped because no pose texture is loaded. Check plugin data/assets folder.");warned=true;}return;}
 gs_effect_t*e=obs_get_base_effect(OBS_EFFECT_DEFAULT);if(!e){static bool warned=false;if(!warned){blog(LOG_ERROR,"Kodari Avatar: OBS default draw effect is unavailable.");warned=true;}return;}
 gs_eparam_t*image=gs_effect_get_param_by_name(e,"image");if(!image){static bool warned=false;if(!warned){blog(LOG_ERROR,"Kodari Avatar: OBS default draw effect has no 'image' parameter.");warned=true;}return;}
 float bob=p==Idle?(float)(std::sin((double)t/420.0)*2.3):0.0f;
 gs_blend_state_push();gs_blend_function(GS_BLEND_SRCALPHA,GS_BLEND_INVSRCALPHA);
 gs_effect_set_texture(image,tex);gs_matrix_push();if(std::abs(bob)>0.01f)gs_matrix_translate3f(0,bob,0);
 while(gs_effect_loop(e,"Draw"))gs_draw_sprite(tex,0,width(d),height(d));
 gs_matrix_pop();gs_blend_state_pop();
}
void defaults(obs_data_t*s){obs_data_set_default_int(s,"width",BASE_W);}
obs_properties_t*properties(void*){obs_properties_t*p=obs_properties_create();obs_properties_add_int_slider(p,"width","Avatar width",160,1000,10);return p;}
} // namespace

OBS_DECLARE_MODULE()
OBS_MODULE_AUTHOR("BucketStar")
bool obs_module_load(void){
 sourceInfo.id="kodari_avatar_source";sourceInfo.type=OBS_SOURCE_TYPE_INPUT;sourceInfo.output_flags=OBS_SOURCE_VIDEO;
 sourceInfo.get_name=getName;sourceInfo.create=create;sourceInfo.destroy=destroy;sourceInfo.update=update;
 sourceInfo.get_width=width;sourceInfo.get_height=height;sourceInfo.video_render=render;
 sourceInfo.get_defaults=defaults;sourceInfo.get_properties=properties;
 obs_register_source(&sourceInfo);blog(LOG_INFO,"Kodari Avatar native OBS source loaded.");return true;
}
void obs_module_unload(void){stopHooks();blog(LOG_INFO,"Kodari Avatar native OBS source unloaded.");}

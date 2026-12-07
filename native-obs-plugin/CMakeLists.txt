cmake_minimum_required(VERSION 3.28...3.30)

include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/common/bootstrap.cmake" NO_POLICY_SCOPE)

project(${_name} VERSION ${_version})

include(compilerconfig)
include(defaults)

find_package(libobs REQUIRED)

add_library(${CMAKE_PROJECT_NAME} MODULE src/plugin-main.cpp)
target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE OBS::libobs user32)
target_compile_features(${CMAKE_PROJECT_NAME} PRIVATE cxx_std_17)
set_target_properties(${CMAKE_PROJECT_NAME} PROPERTIES PREFIX "" OUTPUT_NAME "${_name}")

# OBS plugin package layout: DLL in bin/64bit, shared assets in data/.
install(TARGETS ${CMAKE_PROJECT_NAME}
  RUNTIME DESTINATION "${_name}/bin/64bit"
  LIBRARY DESTINATION "${_name}/bin/64bit"
)
install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/data/"
  DESTINATION "${_name}/data"
  USE_SOURCE_PERMISSIONS
)

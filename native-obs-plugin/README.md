# Kodari Avatar — Native OBS Studio Plugin

A native Windows x64 OBS input source based on the supplied Roblox avatar. It renders directly inside OBS and reacts to global keyboard and mouse activity. There is no Browser Source, local web server, Python runtime, or background controller window.

## Features

- Transparent 2D avatar with cyan hair, crown, black sunglasses, blue hoodie, and dark vest.
- Idle breathing/bobbing pose.
- Left-hand, right-hand, and two-hand typing poses with alternating frames.
- Mouse-click pose.
- Adjustable avatar width in the source properties.
- Global input hooks are active only while at least one Kodari Avatar source instance exists.
- Input handling uses short-lived activity timers only. It does not save, display, transmit, or log typed text or key names.

## Install on Windows (current OBS plugin layout)

1. Close OBS Studio completely.
2. Extract the release ZIP.
3. Run `install.bat`, or manually copy the `kodari-avatar` folder into:

   `%ProgramData%\obs-studio\plugins\`

   The resulting files must include:

   - `%ProgramData%\obs-studio\plugins\kodari-avatar\bin\64bit\kodari-avatar.dll`
   - `%ProgramData%\obs-studio\plugins\kodari-avatar\data\assets\*.png`

4. Start OBS Studio.
5. In **Sources**, click **+ → Kodari Avatar**.
6. Resize and position the source. Use its **Avatar width** property to change its size.

For portable OBS, copy the `kodari-avatar` folder into the `plugins` folder beside the OBS executable.

## Build from source

The Windows x64 build is produced by GitHub Actions from the PR workflow and packaged with an installer script.



The repository includes a GitHub Actions workflow. It checks out the official OBS plugin template, builds the plugin with the OBS SDK on a Windows x64 runner, generates the transparent pose assets, and uploads a ready-to-install ZIP artifact.

The code is built against the OBS Plugin Template dependency manifest (OBS 31.1.1 SDK). It uses the stable libobs module/source/graphics APIs and Windows low-level keyboard/mouse hooks.

## Troubleshooting

- Restart OBS after installing or updating the plugin.
- Check **Help → Log Files → View Current Log** for `Kodari Avatar` if the source does not appear.
- If Windows reports a missing runtime DLL, install the Microsoft Visual C++ 2015–2022 x64 Redistributable from Microsoft's official website.
- If another application is running with higher integrity, Windows may restrict some global input notifications. Running OBS at the same integrity level as that app can resolve this.

## Privacy

The hook callbacks only update short-lived activity timers for keyboard sides and mouse clicks. No character strings, key history, mouse coordinates, or typed content are retained or transmitted. Hooks are removed after the last Kodari Avatar source is deleted or OBS unloads the module.

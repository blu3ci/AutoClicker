# AutoClicker

A simple autoclicker for Windows, written in C++20 with Qt 6.

## Features

- Set the click interval in hours, minutes, seconds and milliseconds
- Left or right button, single or double click
- Repeat a set number of times, or until stopped
- Click at the current cursor position or at a fixed one, typed in or picked on screen
- Start and stop with a global hotkey (F6 by default, reassignable)
- Settings are saved between runs

## Install

Installers for tagged versions are published on the [Releases](https://github.com/blu3ci/AutoClicker/releases) page.

## Build from source

You need CMake 3.19 or newer, Ninja, a C++20 compiler and Qt 6.5 or newer. In PowerShell, replace the Qt path with your own:

```powershell
cmake --preset ninja-rel -DCMAKE_PREFIX_PATH=C:/Qt/6.12.1/mingw_64
```

```powershell
cmake --build build/ninja-rel
```

The program is written to `build/ninja-rel`.

## Settings

Settings are stored in `%APPDATA%\blu3ci\AutoClicker.ini` (`AutoClicker-Debug.ini` for debug builds). Delete the file to restore the defaults.

## Other platforms

Only Windows is supported for now. The hotkey and cursor code sit behind platform-neutral interfaces, but clicking is still Windows-only.

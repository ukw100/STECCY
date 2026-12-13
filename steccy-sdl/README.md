# STECCY SDL2-Version (Windows und Linux)

Verwendet den Emulator aus `../src` und Menü, Anzeige und Tastaturbelegung aus `../steccy-lx`.
Eigene Dateien sind nur `lxsdl.c` (Fenster, Tastatur, Gamepad) und `sdlmain.c`.

## Bauen unter Windows

[MSYS2](https://www.msys2.org) installieren, dann in der Shell "MSYS2 MINGW64":

    pacman -S make mingw-w64-x86_64-gcc mingw-w64-x86_64-SDL2
    cd /f/EmBlocksProjects/steccy/steccy-sdl
    make
    ./steccy.exe

## Bauen unter Linux

    sudo apt install gcc make libsdl2-dev
    make
    ./steccy

## Bedienung

| Taste          | Funktion                  |
|----------------|---------------------------|
| Tab            | Menü                      |
| F3             | Turbo-Modus               |
| Pause          | Anhalten / weiter         |
| F12            | Beenden                   |
| Ziffernblock   | Joystick, 0 = Feuer       |

Ton: Lautsprecher (Beeper) und, mit dem 128K-ROM, der Soundchip AY-3-8912. Im Turbo-Modus bleibt alles stumm.

Gamepad: Steuerkreuz oder linker Stick = Joystick, A = Feuer, Start = Menü, B = zurück.

`steccy -g 1024x600` öffnet ein größeres Fenster; das Fenster lässt sich auch mit der Maus vergrößern.
Zuerst wird `.steccy.ini` im Benutzerverzeichnis gesucht (`$HOME`, unter Windows ersatzweise `%USERPROFILE%`),
danach `steccy.ini` im aktuellen Verzeichnis.

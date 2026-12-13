# STECCY
## _ZX-Spectrum-Emulator 128K und 48K für den STM32F407VET6_

![STECCY 128K](https://raw.githubusercontent.com/ukw100/STECCY/main/images/steccy-128k.png "STECCY 128K")

**[English version of this documentation](README.md)**

## Eigenschaften

- Emulation aller Z80-Befehle - auch der undokumentierten.
- Zeitverhalten ähnlich einer Z80-CPU mit 3,5 MHz.
- Unterstützung von Displays mit SSD1963- oder ILI9341-Controller
- Vergrößerte Darstellung des ZX-Spectrum-Bildschirms inkl. „Border“ auf einem TFT mit 800x480 Pixeln
- Verschiedene ZX-Spectrum-ROMs möglich
- Laden und Speichern von TAPE-Daten über SD-Karte
- Nachbildung der Spectrum-Tastatur durch eine PS/2- oder USB-Tastatur
- Unterstützung einer originalen ZX-Spectrum-Tastatur (Matrix)
- Joystick-Emulation mit Wii Nunchuk, Wii Gamepad oder über die PC-Tastatur
- Patchen von Spielen mit POK-Dateien (unendlich viele Leben usw.)
- Steuerung der beiden LEDs des Boards über Z80-OUT-Befehle (BASIC oder Assembler)
- Ansteuerung der USART2 des STM32 über die ZX-BASIC-Befehle PRINT und INPUT

STECCY emuliert einen ZX Spectrum 128K oder Spectrum 48K auf einem STM32F407VET „Black Board“, das man für etwa 10 Euro bei eBay oder Aliexpress kaufen kann. Außerdem gibt es eine SDL2-Version für Windows. Es gibt auch eine Framebuffer- und eine X11-Portierung für Linux, so dass STECCY auch auf einem Raspberry PI in der Konsole oder auf dem Desktop läuft.

Als Emulator bildet STECCY nicht nur den Befehlssatz der Z80-CPU nach, sondern auch Teile der Hardware des ZX Spectrum. Der Spectrum-Bildschirm mit 256x192 Punkten wird auf einem TFT-Display zweifach vergrößert dargestellt - also mit einer Auflösung von 512x384 Pixeln.

Einige Beispiele:

| ZX BASIC | Manic Miner | Jetset Willy |
|-|-|-|
| ![ZX BASIC](https://github.com/ukw100/STECCY/raw/main/images/steccy-basic.png "ZX BASIC") | ![Manic Miner](https://github.com/ukw100/STECCY/raw/main/images/steccy-manic-miner.png "Manic Miner") | ![Jetset Willy](https://github.com/ukw100/STECCY/raw/main/images/steccy-jetset.png "Jetset Willy") |

Programme werden über eine FAT-formatierte SD-Karte geladen und gespeichert. Dazu sind die Kassettenrekorder-Routinen im virtuellen ROM auf Lade- und Speicherroutinen für SD-Karten umgebogen. STECCY unterstützt hierfür TAP-, TZX- und Snapshot-Dateien. Mit Snapshots lässt sich der aktuelle Zustand des emulierten ZX Spectrum jederzeit einfrieren und speichern. So kann man zum Beispiel ein Spiel am nächsten Tag genau an der Stelle fortsetzen, an der es als Snapshot gespeichert wurde.

Emuliert wird wahlweise der ZX Spectrum 128K oder der ZX Spectrum 48K. Der virtuelle Spectrum 128K hat ein 32 KB großes ROM und 128 KB RAM, der Spectrum 48K ein 16 KB großes ROM und 48 KB RAM.

## Z80-Emulator

Nachgebildet werden nicht nur die dokumentierten, sondern auch alle undokumentierten Befehle der Z80-CPU. Das ist besonders für Spiele wichtig, da einige ZX-Spectrum-Spiele undokumentierte Befehle benutzen.

Unter http://clrhome.org/table/ findet man alle möglichen Z80-Befehle. Die dokumentierten sind grau hinterlegt, die undokumentierten rot - letztere machen den weitaus größten Teil aller Z80-Befehle aus.

## Hardware-Emulator

STECCY emuliert folgende Hardware des ZX Spectrum:

- Z80 durch zeitgetreue Emulation einer mit 3,5 MHz getakteten Z80-CPU
- ULA-Chip für Bildschirmausgabe und Interrupts
- ZX-Tastatur durch PS/2- oder USB-Tastatur oder durch eine ZX-Tastaturmatrix
- Kassettenrekorder durch SD-Karte
- Spectrum-ROMs durch Dateien auf der SD-Karte

Beim Original ist die ULA für die Darstellung des Bildschirms zuständig. Sie liest die dafür nötigen 6912 Bytes 50-mal pro Sekunde aus dem RAM des Spectrum. STECCY macht das genauso: Auch das TFT-Display wird 50-mal pro Sekunde aktualisiert. Dabei wird allerdings optimiert: Um Zeit zu sparen, werden nur die geänderten Daten erneut zum TFT übertragen.

Die ULA erzeugt außerdem den Z80-Interrupt, der dafür sorgt, dass die Tastaturroutinen angesprungen werden, um die Matrixtastatur des Spectrum auszulesen. Dabei werden auch verschiedene Systemvariablen aktualisiert, zum Beispiel ein 16-Bit-Zähler für die Laufzeit. STECCY verwendet je nach aktuellem Interrupt-Modus (IM0/IM1/IM2) die sich daraus ergebende Sprungadresse und ruft die entsprechende Interrupt-Routine auf. Diese Adresse liegt normalerweise im ROM. Viele Spiele biegen sie jedoch auf eigene Adressen im RAM um, etwa um den Bildschirm flackerfrei zu aktualisieren.

## ROM

Das Betriebssystem von Sinclair, also das ROM des ZX Spectrum 128K oder 48K, besteht aus 32 KB bzw. 16 KB Daten, größtenteils Z80-Befehlen. Da der Rechteinhaber Amstrad die Weitergabe zur Verwendung mit Emulatoren erlaubt, solange der Copyright-Vermerk erhalten bleibt, kann man das originale ROM des ZX Spectrum 128K oder 48K problemlos für eine solche Emulation benutzen. Man darf den Inhalt sogar weitergeben.

Siehe auch [Amstrad ROM permissions](https://worldofspectrum.net/assets/amstrad-roms.txt)

Die originalen ROM-Dateien von Sinclair befinden sich im Ordner „rom“:

- [128.rom](https://github.com/ukw100/STECCY/raw/main/rom/128.rom) - originales Sinclair-ROM 128K
- [48.rom](https://github.com/ukw100/STECCY/raw/main/rom/48.rom) - originales Sinclair-ROM 48K
- [48u.rom](https://github.com/ukw100/STECCY/raw/main/rom/48u.rom) - wie 48.rom, aber mit zusätzlichem Stream #4 für Ein- und Ausgaben über die UART2 des STM32.

Zu 48u.rom siehe auch das **Assembler**-Beispiel weiter unten.

Es gibt außerdem abgewandelte und neu implementierte ZX-Spectrum-ROMs. Das Original-ROM sowie viele Abwandlungen und Erweiterungen findet man in der Sammlung „The Spectrum ROMs“ von Philip Kendall.

Wer sich nicht an die ungewohnte Befehlseingabe gewöhnen möchte, bei der BASIC-Schlüsselwörter über einzelne Tasten eingegeben werden, dem sei für den ZX Spectrum 48K das „GOSH WONDERFUL ZX Spectrum ROM“ empfohlen. Der Spectrum 128K bietet im 128K-BASIC ohnehin schon die Eingabe über einzelne Tasten.

Das GOSH-ROM kann hier als Datei gw03.rom heruntergeladen werden: [The GOSH WONDERFUL ROM](http://k1.spdns.de/Vintage/Sinclair/82/Sinclair%20ZX%20Spectrum/ROMs/gw03%20%27gosh%2C%20wonderful%27%20(Geoff%20Wearmouth)/gw03%20info.htm)

Unter dieser Adresse sind auch alle Verbesserungen, Fehlerkorrekturen und Erweiterungen gegenüber dem originalen Sinclair-ROM aufgeführt.

Auch das Handbuch des ZX Spectrum ist frei verfügbar: [World of Spectrum Documentation ZX Spectrum manual](http://www.worldofspectrum.org/ZXBasicManual).

## STECCY-Hex-Dateien

Wer nicht den kompletten Quellcode übersetzen möchte, kann auch direkt die HEX-Dateien flashen:

- [steccy-ili9341.hex](https://github.com/ukw100/STECCY/blob/main/bin/ILI9341-Release/steccy-ili9341.hex) für STM32F407VET6 mit ILI9341-TFT-Display
- [steccy.hex](https://github.com/ukw100/STECCY/blob/main/bin/SSD1963-Release/steccy.hex) für STM32F407VET6 mit SSD1963-TFT-Display

## Übersetzen

Zur Installation reicht es, die passende HEX-Datei auf den STM32F407VET6 zu flashen, siehe oben.

Wer das Programm selbst übersetzen möchte, kann die Entwicklungsumgebung EmBitz verwenden, siehe [www.embitz.org](https://www.embitz.org/).

In EmBitz sind 4 Targets konfiguriert:

- ILI9341-Debug
- ILI9341-Release
- SSD1963-Debug
- SSD1963-Release

Für das SSD1963-Display wählt man SSD1963-Release, für das ILI9341-Display ILI9341-Release.

Alternativ zu EmBitz muss man sich selbst ein entsprechendes Projekt oder Makefile anlegen. Neben der Optimierung (-O2 oder -Os) und diversen Warnstufen sind dafür folgende Compiler-Optionen zu setzen:

```
 -DARM_MATH_CM4
 -D__FPU_USED
 -DSTM32F407VE
 -DSTM32F4XX
 -DUSE_STDPERIPH_DRIVER
 -DHSE_VALUE=8000000
 -fno-strict-aliasing
 -DSSD1963
```

Für die Programmversion für ILI9341-Displays ersetzt man die Option -DSSD1963 durch -DILI9341.

Die Quellen der Linux-Version liegen im Unterverzeichnis steccy-lx, die der Windows-Version (SDL2) im Unterverzeichnis steccy-sdl. Anleitungen dazu stehen unten unter „STECCY unter Windows“ und „STECCY unter Linux“.

## SD-Karte

Zum Starten von STECCY sollten mindestens die ROM-Dateien **128.rom** und **48.rom** auf der SD-Karte vorhanden sein. Man formatiert die Karte am PC mit FAT32, kopiert 128.rom und 48.rom darauf und steckt sie in den SD-Kartenslot des STM32F407VET Black Boards. Zusätzlich kann man die oben erwähnte Datei gw03.rom auf die Karte legen und das GOSH-ROM dann über das STECCY-Menü laden.

Außerdem können weitere ZX-Spectrum-Programme als TAP-, TZX- oder Z80-Dateien auf der SD-Karte gespeichert werden. Letztere sind Snapshots des emulierten ZX Spectrum 128K oder 48K.

Der Aufbau dieser Dateien ist unter anderem hier erklärt:

- TAP: [ZX Spectrum tape file: format specification](https://formats.kaitai.io/zx_spectrum_tap/index.html)
- TZX: [TZX FORMAT](http://k1.spdns.de/Develop/Projects/zasm/Info/TZX%20format.html)
- Snapshots: [Z80 File Format](https://www.worldofspectrum.org/faq/reference/z80format.htm)

Das TZX-Format ist wesentlich flexibler als das TAP-Format. TZX erlaubt auch die Komprimierung und die Schnelllade-Routinen, die es früher für den ZX Spectrum gab. STECCY unterstützt jedoch nur das Laden über die Standard-ROM-Routinen (komprimiert und unkomprimiert), Schnelllader werden also nicht unterstützt. Über 95 Prozent der ZX-Spectrum-Programme benutzen die ROM-Routinen, so dass es dort keine Probleme gibt.

Gibt es ein Programm oder Spiel in beiden Formaten (TAP und TZX), sollte man die TAP-Datei vorziehen. Liegt ein Programm im TZX-Format vor, kann es in seltenen Fällen passieren, dass STECCY die Datei nicht vollständig laden kann. Die Wahrscheinlichkeit liegt aber unter 5 Prozent. In diesem Fall kann man auch den ZX-Spectrum-Emulator „Fuse“ verwenden, der für Windows und Linux frei erhältlich ist, die Datei mit dem Schnelllader dort einlesen und als Snapshot neu speichern. Die Snapshots lassen sich dann problemlos auch mit STECCY verwenden.

Für den Zugriff auf die SD-Karte wird [FatFs - Generic FAT Filesystem Module](http://elm-chan.org/fsw/ff/00index_e.html) verwendet. Vielen Dank an ChaN dafür!

**Bitte beachten: Der STM32 zeigt Dateinamen im Format 8.3 an. Vor dem Punkt sollten also nicht mehr als 8 Zeichen stehen.**

## STM32F407VET Black Board

<img src="https://raw.githubusercontent.com/ukw100/STECCY/main/images/steccy-stm32f407vet6-blackboard.jpg" width=30% align="right">

Auf dem Black Board sind unter anderem folgende Komponenten vorhanden:

- STM32F407VET6
- FSMC-Anschluss für TFT
- SD-Kartenslot
- USB-Anschluss
- Quarze mit 8 MHz und 32 kHz
- SPI-Flash W25Q16
- 2 frei verwendbare LEDs
- 3 Benutzertaster
- Sockel für die RTC-Batterie
- Sockel für ein NRF24L01

Vollständiger Schaltplan des STM32F407VET6 Black Boards: [STM32_F4VE_SCHEMATIC.PDF](https://github.com/palmerr23/Black-F407VET6-cube/raw/master/Documents/STM32_F4VE_SCHEMATIC.PDF)

Vollständige Übersicht der Pinbelegungen: [STM32F407VET6 black board](https://os.mbed.com/users/hudakz/code/STM32F407VET6_Hello/shortlog)

Einzelne Übersichten der Pinbelegungen:

- JTAG und TFT: [Black STM32f4VET6-2 Pinouts JTAG-TFT.pdf](https://github.com/palmerr23/Black-F407VET6-cube/raw/master/STM32F407_Black2/Documents/Black%20STM32f4VET6-2%20Pinouts%20JTAG-TFT.pdf)
- Pinbelegung linke Seite: [Black STM32f4VET6-2 Pinouts Left.pdf](https://github.com/palmerr23/Black-F407VET6-cube/raw/master/STM32F407_Black2/Documents/Black%20STM32f4VET6-2%20Pinouts%20Left.pdf)
- Pinbelegung rechte Seite: [Black STM32f4VET6-2 Pinouts Right.pdf](https://github.com/palmerr23/Black-F407VET6-cube/raw/master/STM32F407_Black2/Documents/Black%20STM32f4VET6-2%20Pinouts%20Right.pdf)
- Pinbelegung linke und rechte Seite: [Black STM32f4VET6-2 Pinouts Left-Right.pdf](https://github.com/palmerr23/Black-F407VET6-cube/raw/master/STM32F407_Black2/Documents/Black%20STM32f4VET6-2%20Pinouts%20Left-Right.pdf)

## Display

### 3,2"-TFT-Display

![3,2-Zoll-TFT-Display](https://github.com/ukw100/STECCY/raw/main/images/steccy-ili9341.png "3,2-Zoll-TFT-Display")

Als kleinstes Display kann das 3,2-Zoll-Display mit ILI9341-Controller und RGB-Interface verwendet werden. Es wird einfach ohne weitere Lötarbeiten auf den TFT-Anschluss des STM32F407VET6 Black Boards gesteckt.

Das Display ist für 11 EUR bei Aliexpress erhältlich.

Allerdings ist das 3,2-Zoll-Display ziemlich klein. Mehr Spaß machen Displays mit 5" oder 7", siehe unten.
Für STECCY werden der FSMC-Anschluss für das Display und der SD-Kartenslot benötigt. Außerdem werden einige wenige Pins für die Tastatur und andere Zwecke benutzt.

### TFT-Display mit 5" oder 7"

![7-Zoll-TFT-Display](https://github.com/ukw100/STECCY/raw/main/images/steccy-prototype.jpg "7-Zoll-TFT-Display")

**Schluss mit dem Kabelsalat:** Auf dem Foto oben ist das Display mit einzelnen Leitungen angeschlossen. Die kleine SSD1963-Adapterplatine (30,48 mm x 53,34 mm, 2 Lagen) ersetzt sie alle und verhindert diesen Kabelsalat. Sie stellt genau die Verbindungen der unten stehenden Tabelle her.

![SSD1963-Adapterplatine](https://github.com/ukw100/STECCY/raw/main/images/SSD1963-adapter-3D.png "SSD1963-Adapterplatine, beide Seiten")

| Stecker | Bauform             | Verbindet mit                                  |
|:--------|:--------------------|:-----------------------------------------------|
| K1      | Buchsenleiste 2x20  | SSD1963-Display                                |
| K2      | Buchsenleiste 2x16  | TFT-Anschluss des STM32F407VET Black Boards    |
| K3      | 2 Pins              | 5V-Netzteil: Pin 1 = 5V, Pin 2 = GND           |

K1 sitzt auf der einen Seite der Platine, K2 und K3 auf der anderen.

Schaltplan:

![Schaltplan der SSD1963-Adapterplatine](https://github.com/ukw100/STECCY/raw/main/images/SSD1963-adapter.png "Schaltplan der SSD1963-Adapterplatine")

Die Gerber- und Bohrdaten zum Bestellen der Platine bei einem Leiterplattenhersteller liegen in [SSD1963-Adapter/SSD1963-7.zip](https://github.com/ukw100/STECCY/raw/main/SSD1963-Adapter/SSD1963-7.zip).

Bitte beachten:

- Der TFT-Anschluss des Black Boards liefert keine 5V. Das Display (samt Hintergrundbeleuchtung) bekommt seine 5V über K3. Das Black Board muss separat versorgt werden, z.B. aus demselben Netzteil über seinen 5V-Pin - aber niemals gleichzeitig mit dem USB-Stecker.
- Pin 37 (LED_A) des Displays ist auf der Adapterplatine nicht angeschlossen.
- Die Lötbrücke „Always On“ auf der Displayplatine muss trotzdem geschlossen werden.

<img src="https://github.com/ukw100/STECCY/raw/main/images/steccy-ssd1963-tft-pins.png" width="150" align="right">

Als Display kann ein 7-Zoll-TFT mit 800x480 Pixeln und SSD1963-Controller verwendet werden. Ein Touchscreen ist möglich, aber nicht erforderlich. Man findet dieses Display bei eBay oder Aliexpress für etwa 30-35 EUR mit den Suchbegriffen „**SSD1963 7" inch TFT LCD Module Display 800x480**“. Das Touchfeld wird von STECCY nicht unterstützt, stört aber auch nicht. Findet man dasselbe Display ohne Touchscreen günstiger, sollte man einfach dieses nehmen.

Dieses Display gibt es mit derselben Auflösung auch als 5-Zoll-Variante für unter 30 EUR. Auch diese kann verwendet werden. Wichtig sind der SSD1963-Controller und die Auflösung von **800x480 Pixeln**.

Das Display wird über das parallele FSMC-Interface des STM32 wie folgt an die TFT-Buchsenleiste des STM32F407VET Black Boards angeschlossen. Wer nicht von Hand verdrahten möchte, nimmt die oben beschriebene SSD1963-Adapterplatine.

| STM32-TFT-Pin | FSMC-Name | STM32-Pin | Display-Pin | Display-Name | Bemerkungen      |
|:--------------|:----------|:---------:|:-----------:|:-------------|:-----------------|
| 1             | GND       | GND       | 1           | GND          | TFT GND          |
| 2             | RST       | RST       | 33          | REST         | SSD1963 RESET    |
| 3             | FSMC D15  | PD10      | 27          | DB15         | FSMC DB15        |
| 4             | FSMC D14  | PD9       | 25          | DB14         | FSMC DB14        |
| 5             | FSMC D13  | PD8       | 23          | DB13         | FSMC DB13        |
| 6             | FSMC D12  | PE15      | 21          | DB12         | FSMC DB12        |
| 7             | FSMC D11  | PE14      | 19          | DB11         | FSMC DB11        |
| 8             | FSMC D10  | PE13      | 17          | DB10         | FSMC DB10        |
| 9             | FSMC D9   | PE12      | 15          | DB9          | FSMC DB9         |
| 10            | FSMC D8   | PE11      | 13          | DB8          | FSMC DB8         |
| 11            | FSMC D7   | PE10      | 16          | DB7          | FSMC DB7         |
| 12            | FSMC D6   | PE9       | 14          | DB6          | FSMC DB6         |
| 13            | FSMC D5   | PE8       | 12          | DB5          | FSMC DB5         |
| 14            | FSMC D4   | PE7       | 10          | DB4          | FSMC DB4         |
| 15            | FSMC D3   | PD1       | 8           | DB3          | FSMC DB3         |
| 16            | FSMC D2   | PD0       | 6           | DB2          | FSMC DB2         |
| 17            | FSMC D1   | PD15      | 4           | DB1          | FSMC DB1         |
| 18            | FSMC D0   | PD14      | 2           | DB0          | FSMC DB0         |
| 19            | FSMC NOE  | PD4       | 11          | RD           | FSMC /RD         |
| 20            | FSMC NWE  | PD5       | 9           | WR           | FSMC /WR         |
| 21            | FSMC A18  | PD13      | 7           | RS           | FSMC /RS         |
| 22            | FSMC NE1  | PD7       | 29          | CS           | FSMC /CS         |
| 23            | T_SCK     | PB13      | 18          | T_CLK        | Touch (unben.)   |
| 24            | T_CS      | PB12      | 20          | T_CS         | Touch (unben.)   |
| 25            | T_MOSI    | PB15      | 22          | T_DIN        | Touch (unben.)   |
| 26            | T_MISO    | PB14      | 26          | T_DO         | Touch (unben.)   |
| 27            | T_PEN     | PC5       | 28          | T_IRQ        | Touch (unben.)   |
| 28            | LCD BL    | PB1       | --          | --           | n.c.             |
| 29            | n.c.      | --        | --          | --           | n.c.             |
| 30            | GND       | GND       | 1           | GND          | TFT GND          |
| 31            | 3V3       | 3V3       | 3           | 3V3          | SSD1963          |
| 32            | GND       | GND       | 1           | GND          | TFT GND          |
| --            | 5V        | 5V        | 35          | 5V           | s. Text          |

Da die Hintergrundbeleuchtung des Displays etwa 400 mA Strom zieht, sollte die 5V-Versorgung des Displays nicht über das STM32-Board erfolgen, sondern direkt über ein 5V-Netzteil mit mindestens 1, besser 2 Ampere. Dieses kann dann auch das STM32-Board versorgen. Auf dem STM32-Board gibt es genügend 5V-Pins, man muss also nicht den USB-Stecker zur Stromversorgung benutzen. Auf keinen Fall darf das Black Board gleichzeitig über die 5V-Stiftleiste und den USB-Stecker versorgt werden!

Für die Versorgung der Hintergrundbeleuchtung geht man so vor:

- LED_A - Pin 37 - NICHT anschließen
- 5V (der Pin daneben) direkt mit dem 5V-Netzteil verbinden
- Die Lötbrücke „Always On“ auf der Displayplatine schließen

Die Pinbelegung des STM32F407VET6 Black Boards findet man hier: [STM32F407VET6 black board](https://os.mbed.com/users/hudakz/code/STM32F407VET6_Hello/shortlog)
Vollständiger Schaltplan des STM32F407VET6 Black Boards: [STM32_F4VE_SCHEMATIC.PDF](https://github.com/palmerr23/Black-F407VET6-cube/raw/master/Documents/STM32_F4VE_SCHEMATIC.PDF)

Die Pinbelegung des Displays findet man hier: [Schematic.pdf](https://ecksteinimg.de/Datasheet/CP11013/Schematic.pdf)

Die Bezeichnungen sind auch direkt neben der Stiftleiste auf der Displayplatine aufgedruckt.

Mit der Taste F1 kann man im laufenden Betrieb zwischen 4 Ausrichtungen wählen:

| Modus | Ausrichtung                     |
|:-----:|:--------------------------------|
| 0     | nicht gespiegelt (Standard)     |
| 1     | vertikal gespiegelt             |
| 2     | horizontal gespiegelt           |
| 3     | vertikal + horizontal gespiegelt |

Die Ausrichtung kann in der INI-Datei „steccy.ini“ gespeichert werden. Dazu zählt man, wie oft man F1 drücken musste, um das Bild richtig herum zu sehen.

Diesen Wert trägt man in die INI-Datei ein:

```ORIENTATION=0              # oder 1, 2, 3```

Es gibt auch TFT-Displays, bei denen die RGB-Farbreihenfolge anders verdrahtet ist. Zeigt das Display falsche Farben, kann man die Reihenfolge mit der Taste F2 umschalten.

Auch das kann in der INI-Datei „steccy.ini“ gespeichert werden.

Dort trägt man ein:

```
RGB=0 # Standard-Reihenfolge RGB
RGB=1 # abweichend: GRB
```

## Tastatur

STECCY unterstützt für die Zeicheneingabe eine originale ZX-Spectrum-Tastatur (Matrix) sowie eine PS/2- oder USB-Tastatur. Es können sogar alle drei Varianten gleichzeitig benutzt werden, was bei Spielen für 2 Personen nützlich sein kann. Tasten, die es auch auf dem ZX Spectrum gibt, werden bei der PC-Tastatur 1:1 umgesetzt. Andere Tasten der PC-Tastatur werden auf Kombinationen von Spectrum-Tasten abgebildet.

Dazu setzt STECCY die Z80-IN-Befehle, die die Matrixtastatur des Spectrum ansprechen, auf die entsprechend zugeordneten Tasten um, die in regelmäßigen Abständen von der Tastatur gelesen werden.

Für PC-Tastaturen gilt:

- Die TAB-Taste führt ins STECCY-Menü.
- F1 stellt die Ausrichtung des TFT-Displays ein
- F2 schaltet die Farbreihenfolge des Displays zwischen RGB und GRB um
- F3 schaltet den Turbo-Modus (ungebremste Emulation) ein und wieder aus
- PAUSE hält die Emulation an, ein weiterer Druck setzt sie fort (Windows- und Linux-X11-Version)
- F12 beendet STECCY (Windows- und Linux-Version)
- Die linke Shift-Taste entspricht der Taste CapsShift des ZX Spectrum.
- Die rechte Shift-Taste entspricht der Shift-Taste der verwendeten PC-Tastatur.
- Die linke und die rechte STRG-Taste entsprechen der Taste Symbol Shift des ZX Spectrum.
- Die ESC-Taste entspricht der Kombination CapsShift-Space, erzeugt also „BREAK“.
- Die vier Pfeiltasten erzeugen die Kombinationen CapsShift-5 bis CapsShift-8, entsprechen also den Cursortasten des ZX Spectrum.
- Die Tasten des rechten Ziffernblocks dienen der Joystick-Emulation, siehe „Joystick-Emulation“.
- Y und Z sind auf deutschen Tastaturen vertauscht, weil das englische Layout so weit wie möglich beibehalten wird.

Beispiele:

- Ein „j“ erzeugt im Kommandomodus des BASIC den Befehl „LOAD“.
- Die Taste „+“ der PC-Tastatur erzeugt die Kombination „SymbolShift-K“, also „+“.
- Die Taste „+“ zusammen mit der rechten Shift-Taste erzeugt die Kombination „SymbolShift-B“, also „*“.
- Die linke Shift-Taste zusammen mit „5“ ergibt „Cursor links“.
- Die rechte Shift-Taste zusammen mit „5“ ergibt „%“.
- Die Pfeiltaste nach links erzeugt „CapsShift-5“, also „Cursor links“.

Wie oben erwähnt, wird versucht, das englische Tastaturlayout so weit wie möglich beizubehalten. Auf der deutschen PC-Tastatur erscheinen Y und Z daher vertauscht. Das ist Absicht, denn manche Spiele benutzen genau diese Tasten. Würde die Emulation die beiden wieder tauschen, um dem deutschen Layout näher zu kommen, müsste man zum Spielen schier unmögliche Fingerverrenkungen vollführen.

Zur Orientierung: Bilder der ZX-Spectrum-Tastatur findet man leicht mit der Suche nach „zx spectrum keyboard layout“.

Gutes Beispiel: [Sinclair ZX Spectrum keyboard layout](http://slady.net/Sinclair-ZX-Spectrum-keyboard/layout/)

## PS/2-Tastatur

<img align="right" width=30% src="https://github.com/ukw100/STECCY/raw/main/images/steccy-ps2-female-connector-front.png">PS/2-Buchse von vorn

Die PS/2-Tastatur wird über ein 4-adriges Kabel wie folgt angeschlossen:

| PS/2  | STM32 | Bemerkungen                 |
|:------|:-----:|:----------------------------|
| CLOCK | PB7   | Pullup 4,7K nach 5V         |
| DATA  | PB6   | Pullup 4,7K nach 5V         |
| GND   | GND   |                             |
| 5V    | 5V    |                             |

**Die beiden Pullup-Widerstände nicht vergessen!**

## USB-Tastatur

Die USB-Tastatur wird über einen Adapter von Mini-USB auf USB-A an die Mini-USB-Buchse des STM32F407 Black Boards angeschlossen.

Wichtig:

Da der STM32 hier als USB-Host (im HID-Modus) arbeitet, muss beim STM32F407VET6 Black Board mit der Kennzeichnung „V2.0“ der Pullup-Widerstand R21 (1,5K) ausgelötet werden. Andernfalls wird die USB-Tastatur nicht erkannt.
<img align="right" width=30% src="https://github.com/ukw100/STECCY/raw/main/images/steccy-stm32f407vet6-blackboard-r21.jpg">

Inzwischen gibt es auch Black Boards mit der Kennzeichnung „V33“ auf der Rückseite. Den im Foto eingekreisten Widerstand gibt es dort nicht mehr. An anderer Stelle gibt es zwar noch einen Widerstand R21, er hat aber eine andere Funktion. In diesem Fall ist also kein Eingriff nötig.

Das Auslöten ist völlig unkritisch, da der externe Widerstand bei der STM32F4XX-Familie auch im Betrieb als USB-Device (nicht USB-Host) überflüssig ist. Beim Betrieb als USB-Device wird automatisch der dafür vorgesehene interne Pullup des STM32F4XX verwendet.

Wird die USB-Tastatur beim Start von STECCY erkannt, leuchtet die LED D2 (meist rot, manchmal grün) auf dem Black Board.

## ZX-Tastatur

STECCY unterstützt auch eine externe ZX-Spectrum-Matrixtastatur. Die Matrix muss wie folgt angeschlossen werden:

**Tastaturmatrix des ZX Spectrum**

| Zeile | STM | ADDR | D0 | D1 | D2 | D3 | D4 |    | D4 | D3 | D2 | D1 | D0 | ADDR | STM | Zeile |
|:---:|:---:|:----:|:--:|:--:|:--:|:--:|:--:|:--:|:--:|:--:|:--:|:--:|:--:|:----:|:---:|:---:|
| 3   | PC3 | A11  | 1  | 2  | 3  | 4  | 5  |    | 6  | 7  | 8  | 9  | 0  | A12  | PC4 | 4   |
| 2   | PC2 | A10  | Q  | W  | E  | R  | T  |    | Y  | U  | I  | O  | P  | A13  | PC5 | 5   |
| 1   | PC1 | A9   | A  | S  | D  | F  | G  |    | H  | J  | K  | L  | CR | A14  | PC6 | 6   |
| 0   | PC0 | A8   | CS | Z  | X  | C  | V  |    | B  | N  | M  | SS | SP | A15  | PC7 | 7   |
| STM |     |      | PE0| PE1| PE2| PE3| PE4|    | PE4| PE3| PE2| PE1| PE0|      |     | STM |

Zusammengefasst:

    PC0 - PC7: Zeile 0 - 7
    PE0 - PE4: Spalte 0 - 4

Wer noch eine originale ZX-Tastatur hat, dem hilft die folgende Belegung der Anschlussfolie:

```
              Spalten                           Zeilen
              --- --- --- --- ---               --- --- --- --- --- --- --- ---
Z80           D0  D1  D2  D3  D4                A11 A10 A9 A12 A13  A8  A14 A15
STM32F407     PE0 PE1 PE2 PE3 PE4               PC3 PC2 PC1 PC4 PC5 PC0 PC6 PC7
```

Die leitenden Flächen der Folien sind unterschiedlich aufgebracht - einmal oben (Spalten) und einmal unten (Zeilen).

Zusätzlich ist eine Spalte 5 (an PE5) vorgesehen, an die bis zu 8 weitere Tasten für Sonderfunktionen angeschlossen werden können. Bisher wird nur eine Zusatztaste unterstützt, nämlich die, die PC0 mit PE5 verbindet. Sie führt ins STECCY-Menü. Die Nutzung der übrigen Sonderfunktionstasten ist geplant.

Für die ZX-Tastatur gilt:

- Die Taste an PE5/PC0 führt ins STECCY-Menü.

Im STECCY-Menü funktionieren folgende Tasten:

- CS 6 - Pfeil nach unten: nächster Menüpunkt
- CS 7 - Pfeil nach oben: vorheriger Menüpunkt
- CS 0 - DELETE: rückwärts löschen
- A - Z: Buchstaben
- 0 - 9: Ziffern
- SS J - SymbolShift J: Minus
- ENTER: Menüpunkt bestätigen
- CS SPACE - BREAK: Menüpunkt verlassen

## ZX-Tastatur als PS/2-Tastatur

<img align="right" width=30% src="https://github.com/ukw100/STECCY/raw/main/images/steccy-keyboard-ps2.png">

Die ZX-Spectrum-Tastatur als Matrix über 13 Leitungen anzuschließen, hat einen großen Nachteil: Das Display samt Black Board kann nicht weit entfernt von der ZX-Tastatur montiert werden.

Deshalb gibt es eine Alternative: Die ZX-Spectrum-Tastatur wird zu einer PS/2-Tastatur umgebaut. Sie kann dann über ein längeres, dünnes PS/2-Kabel an das Black Board angeschlossen werden.

Die Zeilen und Spalten werden dabei wie folgt an den STM32F103 eines BluePill-Boards angeschlossen:

```
              Spalten                           Zeilen
              --- --- --- --- ---               --- --- --- --- --- --- --- ---
Z80           D0  D1  D2  D3  D4                A11 A10 A9  A12 A13 A8  A14 A15
STM32F103     PB3 PB4 PB5 PB6 PB7               PA3 PA2 PA1 PA4 PA5 PA0 PA6 PA7
```

Pin PB8 dient als zusätzliche Spalte für Erweiterungen. Auch hier kann eine Zusatztaste zwischen PB8 und PA3 angebracht werden, um das STECCY-Menü zu starten.

| PS/2  | STM32F103 | Bemerkungen             |
|:------|:---------:|:------------------------|
| CLOCK | PB12      | Pullup am STM32F407     |
| DATA  | PB13      | Pullup am STM32F407     |
| GND   | GND       |                         |
| 5V    | 5V        |                         |

Mehr dazu im eigenen Projekt auf GitHub: [STECCY-Keyboard](https://github.com/ukw100/STECCY-Keyboard)


## Joystick-Emulation

### PC-Tastatur

STECCY kann über den rechten Ziffernblock der PC-Tastatur digitale Joysticks nachbilden.

Folgende Joysticks werden unterstützt:

- Sinclair-Joystick 1
- Sinclair-Joystick 2
- Kempston-Joystick
- Cursor-Joystick

Tastenbelegung:

| Taste | Funktion           |
|:-----:|:-------------------|
| 0     | Feuer              |
| 1     | unten links        |
| 2     | unten              |
| 3     | unten rechts       |
| 4     | links              |
| 5     | unten (wie 2!)     |
| 6     | rechts             |
| 7     | oben links         |
| 8     | oben               |
| 9     | oben rechts        |

Neben der Taste „2“ wirkt auch die Taste „5“ als „Joystick unten“. Der Grund: So liegen die vier Hauptrichtungen näher beieinander, was bei Jump-and-Run-Spielen ein schnelleres Spielen ermöglicht.

### Wii Nunchuk

Als Joystick kann auch ein Wii Gamepad oder ein Wii-Nunchuk-Controller verwendet werden. Nachbauten davon gibt es für ein paar Euro bei eBay.

<img align="right" width="150" src="https://github.com/ukw100/STECCY/raw/main/images/steccy-nunchuk.png">
<img align="right" width="150" src="https://github.com/ukw100/STECCY/raw/main/images/steccy-nunchuk-plug.png">

Beide Wii-Geräte verwenden das I2C-Protokoll. Für den Anschluss an den STM32 sind 4 Leitungen nötig:

- SCL
- SDA
- 3,3V
- GND

Am besten schneidet man den Stecker ab und verbindet die Kabelenden direkt mit den Pins des STM32-Boards. Die Kabelfarben sind hier aufgeführt:

| Pin Nunchuk | Farbe Original | Farbe Nachbau | Pin STM32 |
|:-----------:|:---------------|:--------------|:---------:|
| 1           | grün           | gelb          | PB9 (SDA) |
| 2           | n.c.           | schwarz       | n.c.      |
| 3           | rot            | grün          | 3,3V      |
| 4           | weiß           | rot           | GND       |
| 5           | n.c.           | n.c.          | n.c.      |
| 6           | gelb           | weiß          | PB8 (SCL) |

Da man meist einen Nachbau gekauft hat, kann man sich nicht auf die Farben verlassen. Besser schraubt man den Stecker auf und sieht sich die Kabelfarben selbst an. Mein Nachbau hatte die oben angegebene Farbfolge. Statt das Kabel abzuschneiden, kann man auch bei eBay erhältliche Adapter für die Nunchuk-Stecker verwenden. Diese passen auch zum Wii Classic Gamepad.

Der Nunchuk-Controller hat 2 Tasten, die obere „C“-Taste und die untere „Z“-Taste. Letztere dient als Feuertaste, die „C“-Taste als Menütaste, mit der man das STECCY-Menü sowohl aufrufen als auch verlassen kann. Der Analogstick wird als digitaler Joystick dargestellt - in der jeweils eingestellten Emulation.

| Taste        | ZX Spectrum     | STECCY-Menü                                  |
|:-------------|:----------------|:---------------------------------------------|
| „Z“ unten    | Feuer           | Menüpunkt wählen oder Auswahl ändern         |
| „C“ oben     | Menü aufrufen   | zurück                                       |
| Stick oben   | Joystick oben   | Menüpunkt nach oben                          |
| Stick unten  | Joystick unten  | Menüpunkt nach unten                         |
| Stick links  | Joystick links  | Seite nach oben                              |
| Stick rechts | Joystick rechts | Seite nach unten                             |

### Wii Gamepad Pro

<img align="right" width="150" src="https://github.com/ukw100/STECCY/raw/main/images/steccy-gamepad-pro.png">

Der Gamepad-Controller hat dieselben Anschlüsse wie der Nunchuk-Controller, siehe oben.

Nur die Tastenbelegung ist anders, weil der Gamepad-Controller viel mehr Tasten hat.

| Taste              | ZX Spectrum     | STECCY-Menü                          |
|:-------------------|:----------------|:-------------------------------------|
| Select             | Turbo-Modus     | --                                   |
| HOME               | Menü aufrufen   | zurück                               |
| Start              | Z80-Reset       | --                                   |
| jede andere Taste  | Feuer           | Menüpunkt wählen oder Auswahl ändern |
| Stick oben         | Joystick oben   | Menüpunkt nach oben                  |
| Stick unten        | Joystick unten  | Menüpunkt nach unten                 |
| Stick links        | Joystick links  | Seite nach oben                      |
| Stick rechts       | Joystick rechts | Seite nach unten                     |

## Lautsprecher

<img src="https://github.com/ukw100/STECCY/raw/main/images/steccy-amplifier.png" align="right" width="400">

An PC13 des STM32 kann ein Aktivlautsprecher oder ein kleiner Audioverstärker angeschlossen werden. Aktive PC-Lautsprecher funktionieren zum Beispiel sofort.

Wer etwas Kleineres in ein STECCY-Gehäuse einbauen möchte, kann auch den nebenstehenden Verstärker aufbauen und einen kleinen Lautsprecher anschließen, z.B. einen mit 0,25 W und 27 mm Durchmesser. R9 und R10 bilden dabei ein Potentiometer mit 5k zur Lautstärkeeinstellung.

Sauberer wäre es, 2 zusätzliche Dioden zu verwenden, um die Basis-Emitter-Schwellenspannung auszugleichen und die Verzerrungen zu verringern. Angesichts der bescheidenen Klangqualität, die schon der originale Spectrum hatte, kann man auf diese Dioden aber verzichten.

## Spiele

Viele ZX-Spectrum-Spiele sind heute Public Domain. Informationen zu den Urheberrechten findet man hier: [ARCHIVE - COPYRIGHTS AND DISTRIBUTION PERMISSIONS](https://www.worldofspectrum.org/permits/). Im Zweifel gilt: Wer das Originalspiel als Kompaktkassette besitzt, ist auf der sicheren Seite.

Allgemeine Informationen zum ZX Spectrum sowie Programme und Spiele findet man vor allem bei [Classic World of Spectrum](https://worldofspectrum.net/) (bevorzugt), [World of Spectrum](https://www.worldofspectrum.org/) und [Spectrum Computing](https://spectrumcomputing.co.uk/). Das Archiv bietet Zugriff auf Textadventures, Hilfsprogramme und über 10.000 Spiele für den ZX Spectrum. Bitte die Urheberrechte beachten!

Unter anderem wurden folgende bekannte Spiele erfolgreich mit STECCY getestet und laufen fehlerfrei:

- [Manic Miner](https://worldofspectrum.net/item/0003012/) (auch: [worldofspectrum.org](https://worldofspectrum.org/archive/software/games/manic-miner-bug-byte-software-ltd))
- [Jet Set Willy II](https://worldofspectrum.net/item/0002595/) (auch: [worldofspectrum.org](https://worldofspectrum.org/archive/software/games/jet-set-willy-ii-software-projects-ltd))
- [Bubble Bobble (TAP verwenden!)](https://worldofspectrum.net/item/0000722/) (auch: [worldofspectrum.org](https://worldofspectrum.org/archive/software/games/bubble-bobble-firebird-software-ltd))
- [Chuckie Egg](https://worldofspectrum.net/item/0000958/) (auch: [worldofspectrum.org](https://worldofspectrum.org/archive/software/games/chuckie-egg-anf-software))
- [Pac-Man](https://worldofspectrum.net/item/0003581/) (auch: [worldofspectrum.org](https://worldofspectrum.org/archive/software/games/pac-man-atarisoft))
- [Jetpac](https://worldofspectrum.net/item/0009362/) (auch: [worldofspectrum.org](https://worldofspectrum.org/archive/software/games/jetpac-ultimate-play-the-game))
- [Space Rider](https://worldofspectrum.net/item/0004680/) (auch: [Spectrum Computing](https://spectrumcomputing.co.uk/entry/4680/ZX-Spectrum/Space_Rider_Jet_Pack_Co))
- [Horace goes Skiing](https://worldofspectrum.net/item/0002351/) (auch: [worldofspectrum.org](https://worldofspectrum.org/archive/software/games/horace-goes-skiing-sinclair-research-ltd))
- [Lode Runner](https://worldofspectrum.net/item/0002912/) (auch: [worldofspectrum.org](https://worldofspectrum.org/archive/software/games/lode-runner-software-projects-ltd))
- [Booty](https://worldofspectrum.net/item/0000633/) (auch: [Spectrum Computing](https://spectrumcomputing.co.uk/index.php?cat=96&id=633))
- [The Hobbit](https://worldofspectrum.net/item/0006440/) (auch: [worldofspectrum.org](https://worldofspectrum.org/archive/software/text-adventures/the-hobbit-melbourne-house))

Die Spielnamen führen zur Beschreibung des Spiels bei [Classic World of Spectrum](https://worldofspectrum.net/), der bevorzugten Quelle. Dort findet man unter „Downloads“ die TZX- und TAP-Dateien. Eine alphabetische Liste aller Spiele bietet das dortige [Spielearchiv](https://worldofspectrum.net/archive/games/).

Sucht man ein bestimmtes Spiel bei [World of Spectrum](https://www.worldofspectrum.org/), benutzt man am besten die Suche im Untermenü „Infoseek“. Die Treffer verweisen wiederum auf das Archiv. Das Archiv selbst zu durchsuchen ist bei der Datenmenge viel mühsamer.

### Bedienung der Spiele

Viele Spiele bieten überhaupt keine Hilfe zur Bedienung - vor allem nicht zu den zu verwendenden Tasten.

Bei vielen Jump-and-Run-Spielen sind die Tasten oft:

- o nach links
- p nach rechts
- q nach oben
- a nach unten
- Leertaste: Feuer oder andere Aktion

Bei Manic Miner und Jet Set Willy ist es

- o nach links
- p nach rechts
- Leertaste: springen

In anderen Spielen (wie Bubble Bobble) kann man die Tastenbelegung auswählen oder selbst festlegen, oder es gibt am Anfang eine Hilfe. Hilft nichts davon, muss man ausprobieren.

Bieten die Spiele eine Bedienung per Joystick, wählt man einen Joystick-Typ, der sich auch in STECCY einstellen lässt.

Dann kann man das Spiel mit den Tasten des Ziffernblocks als Joystick-Ersatz spielen. 0 ist Feuer, die Tasten 1-9 erklären sich selbst. Viele Spiele funktionieren auch stillschweigend mit dem Kempston- oder Cursor-Joystick. Man stellt das einfach im Menü um und probiert aus, ob die Tasten reagieren.

Vor allem auf dem STM32 kann es beim Spiel „Bubble Bobble“ in der 48K-Emulation passieren, dass die Blasen nicht richtig dargestellt werden. In diesem Fall sollte man „Bubble Bobble“ in der 128K-Emulation starten. Dort tritt das Problem nicht auf.

### STECCY-Menü

Das STECCY-Menü wird mit der TAB-Taste der PC-Tastatur aufgerufen und mit der ESC-Taste wieder verlassen.

Zu verwendende Tasten:

| Taste                      | Wii              | Funktion                             |
|:---------------------------|:-----------------|:-------------------------------------|
| Tab                        | „C“ oben         | Menü aufrufen                        |
| Pfeil nach unten           | Stick unten      | nächster Eintrag                     |
| Pfeil nach oben            | Stick oben       | vorheriger Eintrag                   |
| Pfeil rechts oder Bild ab  | Stick rechts     | Seite nach unten                     |
| Pfeil links oder Bild auf  | Stick links      | Seite nach oben                      |
| ENTER oder Leertaste       | Feuer („Z“ unten) | Eintrag wählen oder Auswahl ändern  |
| ESC oder BREAK (Shift Space) | „C“ oben       | Menü verlassen                       |

Folgende Menüpunkte stehen zur Verfügung:

#### Joystick

Hier wählt man den Joystick, der über den Ziffernblock nachgebildet werden soll.

Möglichkeiten:

- Sinclair-Joystick 1
- Sinclair-Joystick 2
- Kempston-Joystick
- Cursor-Joystick

Mit der Leertaste („SPACE“) schaltet man zwischen diesen Alternativen um.

#### RESET

RESET bildet einen Hardware-Reset des ZX Spectrum nach. Nach kurzer Zeit sollte die Copyright-Meldung des Sinclair-ROMs erscheinen.

#### ROM

Hier wählt man das ROM, das beim Start verwendet werden soll. Dazu werden alle Dateien der SD-Karte mit der Endung „.ROM“ angezeigt.

Die Standard-ROM-Datei heißt „128.rom“. Wer den originalen ZX Spectrum 48K emulieren möchte, lädt hier „48.rom“. Eine Alternative zum 48K-ROM ist „gw03.rom“, siehe oben.

Empfehlung:

```ROM=128.rom```

#### Autostart

Hier stellt man ein, ob ein BASIC-Programm nach einem LOAD-Befehl direkt gestartet werden soll, damit es weitere Daten nachladen kann. Das ist beim ZX Spectrum der Normalfall, wenn das BASIC-Programm entsprechend gespeichert wurde. Die Standardeinstellung ist daher „YES“.

Die Einstellung wird mit der Leertaste geändert.

#### LOAD

Diesen Menüpunkt gibt es seit Version 1.5.2 nicht mehr. Stattdessen wird das Auswahlmenü für TAPE-Dateien jetzt automatisch geladen, sobald man den ZX Spectrum anweist, eine Datei von Kassette zu laden - entweder über den TAPE LOADER des ZX Spectrum oder mit dem Befehl LOAD "".

Dann wird das Inhaltsverzeichnis der SD-Karte angezeigt. Durch Auswählen legt man eine TAPE-Datei in den virtuellen Kassettenrekorder ein. Wählbar sind TAP-, TZX- und Z80-Dateien. Bei Snapshots (Endung .Z80) wird die Datei sofort geladen und der ZX Spectrum in den gespeicherten Zustand versetzt.

Bei TAP- und TZX-Dateien ist noch ein weiterer Schritt nötig:

Die Tastenfolge zum Laden eines Programms beim ZX Spectrum 48K ist

   ```LOAD ""``` (Tasten: j STRG-P STRG-P RETURN)

Steht AUTOSTART auf YES, wird das Programm automatisch gestartet.

### POKE

Gibt es zur geladenen TZX- oder TAP-Datei auch eine gleichnamige POK-Datei, ist dieser Menüpunkt automatisch aktiv. Dann kann man Einträge aus der POK-Datei auswählen, um bei bestimmten Spielen unsterblich zu werden, in neue Levels zu springen usw.

Eine riesige Sammlung von POK-Dateien für alle erdenklichen Spiele findet man unter https://github.com/ladyeklipse/all-tipshop-pokes.

#### SAVE

Hier kann man eine vorhandene TAPE-Datei überschreiben oder eine neue Datei auf der SD-Karte anlegen. Nach Eingabe des Dateinamens verlässt man das Menü und gibt im BASIC-Interpreter ein:

 ```SAVE "Example"``` (Tasten: s STRG-P Example STRG-P RETURN).

Der Spectrum zeigt dann die bekannte Meldung ```Start tape, then press any key.``` Bestätigt man sie mit RETURN, wird das Programm unter dem Namen „Example“ im TZX-Format in die TAPE-Datei gespeichert.

Soll das Programm nach dem Laden automatisch ab einer bestimmten Zeile (z.B. Zeile 10) starten, verwendet man den Befehl:

 ```SAVE "Example" LINE 10``` (Tasten: überlasse ich dem geneigten Leser ;-) ).

In die vorher gewählte TAPE-Datei kann man nun weitere Daten speichern, die angehängt werden, z.B. einen Code-Bereich aus dem RAM. Der Befehl dafür ist zum Beispiel:

 ```SAVE name CODE 32768,8192``` (Tasten: s name CapsShift-SymbolShift i)

Zum Schließen der TAPE-Datei wählt man im STECCY-Menü „Stop Record“. Damit wird die „Aufnahme“ beendet.

#### SNAPSHOT

Hier wird der aktuelle Zustand des ZX Spectrum gespeichert. Nach Eingabe des Dateinamens werden der Inhalt des RAM und alle Z80-Register in der gewählten Snapshot-Datei abgelegt. Diese kann man später wieder laden, zum Beispiel um ein begonnenes Spiel fortzusetzen.

## STECCY-INI-Datei steccy.ini

Voreinstellungen können in der INI-Datei steccy.ini vorgenommen werden. Die Windows- und die Linux-Version suchen zuerst die Datei .steccy.ini im Benutzerverzeichnis (Windows: %USERPROFILE%), dann steccy.ini im aktuellen Verzeichnis. Für die STM32-Version wird die Datei einfach auf die SD-Karte kopiert.

### PATH

Linux- und Windows-Version: Legt das Verzeichnis fest, in dem die ROM-Datei und die TAPE-Dateien gesucht werden. Ist PATH nicht angegeben oder steht hinter dem Gleichheitszeichen nichts, gilt das aktuelle Verzeichnis.

STM32: Der Eintrag wird ignoriert.

Beispiel für Windows:

```PATH=c:\steccy```

Beispiel für die Konsole des Raspberry PI oder den X11-Desktop:

```PATH=/home/pi/steccy```

### ROM

Name der ROM-Datei, die beim Start automatisch geladen wird. Standard ist „128.rom“.

Beispiel: ```ROM=48.rom```

### AUTOSTART

Gibt an, ob BASIC-Programme, die mit Autostart gespeichert wurden, tatsächlich automatisch gestartet werden sollen. Standard ist „yes“, die Alternative „no“. Empfohlen wird „yes“.

Beispiel: ```AUTOSTART=yes```

### AUTOLOAD

Name der TAPE-Datei, die automatisch in den virtuellen Kassettenrekorder eingelegt wird. Standard ist keine.

Beispiel: ```AUTOLOAD=manic.tzx```

### KEYBOARD

Angabe der verwendeten Tastatur.

Mögliche Werte:

 ```
 KEYBOARD=PS2
 KEYBOARD=USB
 KEYBOARD=ZX
 ```

Dabei bedeuten:

    PS2: PS/2-PC-Tastatur
    USB: USB-PC-Tastatur
    ZX:  Matrixtastatur des ZX Spectrum

Mehrere Tastaturen gibt man an, indem man die KEYBOARD-Zeile wiederholt, z.B.

 ```
 KEYBOARD=PS2
 KEYBOARD=ZX
 ```

In diesem Fall kann man eine PS/2-Tastatur und eine ZX-Matrixtastatur gleichzeitig benutzen. Das ist bei Spielen für mehrere Personen nützlich.

Wird für KEYBOARD kein Wert angegeben, entspricht das der Einstellung:

 ```KEYBOARD=PS2```

Ohne Angabe ist also die PS/2-Tastatur aktiv.

### ORIENTATION

Ausrichtung des TFT-Displays. Standard ist 0. Nur für den STM32.

Mögliche Werte:

| Modus | Ausrichtung                      |
|:-----:|:---------------------------------|
| 0     | nicht gespiegelt (Standard)      |
| 1     | vertikal gespiegelt              |
| 2     | horizontal gespiegelt            |
| 3     | vertikal + horizontal gespiegelt |

Beispiel:

```ORIENTATION=1```

Die Ausrichtung kann im laufenden Betrieb auch mit F1 geändert werden. Am Ende des Kapitels „Display“ ist erklärt, wie man den richtigen Wert für sein Display ermittelt.

### RGB

Farbreihenfolge des TFT-Displays. Die meisten TFTs arbeiten mit der Reihenfolge RGB, manche mit GRB. Standard ist daher RGB=0.

Es gilt:

 ```
 RGB=0        # Standard-Reihenfolge RGB
 RGB=1        # abweichend: GRB
 ```

Diesen Wert sollte man nur ändern, wenn das TFT falsche Farben zeigt.

Der BASIC-Befehl ```BORDER 2``` sollte einen roten Bildschirmrand erzeugen. Erscheint der Rand in einer anderen Farbe, sollte man den Wert ändern. Das lässt sich leicht mit der Taste F2 testen, die zwischen den beiden Werten umschaltet.

### Kommentare

Kommentare in der INI-Datei werden mit „#“ oder „;“ eingeleitet.

Beispiel für eine vollständige INI-Datei:

```
# PATH: Standard ist das aktuelle Verzeichnis (nur Windows und Linux), z.B. PATH=/home/pi/steccy
PATH=c:\steccy
# ROM: Standard ist 128.rom
ROM=128.rom
# Autostart: Standard ist yes
AUTOSTART=yes
# Autoload: Standard ist keine Datei
AUTOLOAD=
# Keyboard: Standard ist PS2 und USB. ZX für die Matrixtastatur des ZX Spectrum
KEYBOARD=PS2
# Orientation: Standard ist 0 (nur STM32)
ORIENTATION=1
# RGB-Reihenfolge: Standard ist 0 (nur STM32)
RGB=0
```

## STECCY unter Windows

Die Windows-Version verwendet SDL2 für Bild, Ton, Tastatur und Gamepad. Gebaut wird sie mit [MSYS2](https://www.msys2.org). In der Shell „MSYS2 MINGW64“ gibt man ein:

```
 pacman -S make mingw-w64-x86_64-gcc mingw-w64-x86_64-SDL2
 cd steccy-sdl
 make
 ./steccy.exe
```

make kopiert die ROM-Dateien und SDL2.dll in das Verzeichnis steccy-sdl. Um STECCY auf einem anderen PC laufen zu lassen, kopiert man steccy.exe, SDL2.dll, steccy.ini und die ROM-Dateien. Sonst muss dort nichts installiert werden.

Tasten und Gamepad sind in [steccy-sdl/README.md](steccy-sdl/README.md) beschrieben.

## STECCY unter Linux

STECCY läuft auch auf dem Linux-Desktop (X11) oder im Framebuffer einer Linux-Konsole, zum Beispiel auf einem Raspberry PI.

![STECCY unter Linux](https://github.com/ukw100/STECCY/raw/main/images/xsteccy.png "STECCY unter Linux")

### Installation

Man meldet sich als normaler Benutzer an, z.B. als „pi“, und gibt in der Konsole folgende Befehle ein:

```
 cd
 mkdir src
 cd src
 wget https://github.com/ukw100/STECCY/archive/refs/heads/main.zip -O steccy.zip
 unzip steccy.zip
 cd STECCY-main/steccy-lx
 cp steccy.ini $HOME/.steccy.ini
```

### Programm „steccy“ für die Linux-Konsole erzeugen

Zuerst stellt man sicher, dass die Entwicklungsumgebung installiert ist:

```sudo apt-get install build-essential```

Für den Ton (Beeper und, mit dem 128K-ROM, der Soundchip AY-3-8912) wird SDL2 benötigt:

```sudo apt-get install libsdl2-dev```

Ohne SDL2 wird das Programm ohne Ton gebaut. Installiert man SDL2 nachträglich, ruft man vorher „make clean“ auf.

Dann baut und installiert man das Programm „steccy“:

 ```
 make steccy
 sudo make steccy-install
 ```

### Turbo-Modus

Der Turbo-Modus wird mit der Taste F3 oder durch die ZX-Spectrum-Software eingeschaltet.

In diesem Modus läuft der ZX Spectrum ungebremst, also unter voller CPU-Last. Außerdem lassen sich spezielle „ROM HOOKS“ einschalten. Dabei werden bestimmte ROM-Routinen durch native CPU-Befehle des STM32 oder PC ersetzt. Derzeit werden bei eingeschalteten ROM HOOKS die BASIC-Befehle „PLOT“ und „DRAW“ beschleunigt.

Die OUT-Adresse zum Aktivieren der ROM HOOKS ist 65151.

Mit folgenden OUT-Werten werden die einzelnen TURBO-Modi geschaltet:

| Wert  | Funktion                       |
|:-----:|:-------------------------------|
| 254   | Turbo-Modus ein                |
| 253   | ROM HOOKS ein                  |
| 252   | Turbo-Modus und ROM HOOKS ein  |
| 0     | alle Optimierungen ein         |
| 255   | alle Optimierungen aus         |

### Assembler

Wer mit Z80-Assembler experimentieren möchte, dem sei der Online-Assembler https://www.asm80.com/onepage/asmz80.html empfohlen.

Dort kann man Z80-Assemblerquelltexte direkt übersetzen und das Ergebnis als TAP-Datei herunterladen. Diese lässt sich dann direkt in STECCY laden und ausprobieren.

Beispiel:

```
 CHAN_OPEN   equ  5633                      ; open channel routine in ROM
 PRINT       equ  8252                      ; print routine in ROM

             org  32768                     ; program start at 32768
             ld   a, 2                      ; stream number
             call CHAN_OPEN                 ; open channel
             ld   de, text                  ; pointer to text
             ld   bc, textend-text          ; length of text
             jp   PRINT                     ; jump to PRINT in ROM
 text        defb 'Hello, this is STECCY!'  ; output string
             defb 13                        ; carriage return
 textend     equ  $
```

Dieses Programm gibt „Hello, this is STECCY!“ auf dem Bildschirm des ZX Spectrum aus.

Vorgehen:

* https://www.asm80.com/onepage/asmz80.html aufrufen
* Assemblercode in das Textfeld kopieren
* Schaltfläche „ASSEMBLE and make .TAP“ drücken
* Ergebnis herunterladen und speichern, z.B. als „hello.tap“
* Eingabe in STECCY:

```
 CLEAR 32000
 LOAD "" CODE
 RANDOMIZE USR 32768
```

Bei der Abfrage der TAPE-Datei wählt man hello.tap.

Danach sollte die gewünschte Meldung auf dem Display erscheinen. Möchte man die Meldung stattdessen über die UART2 des STM32 ausgeben, ändert man die Zeile

```
             ld   a, 2
```

in

```
             ld   a, 4
```

um den Stream #4 zu benutzen. Dafür ist allerdings das ROM 48u.rom nötig, siehe oben.

Das Programm entspricht dem BASIC-Befehl

```
 PRINT "Hello, this is STECCY!"
```

bzw.

```
 PRINT #4;"Hello, this is STECCY!"
```

### Programm „xsteccy“ für den Linux-Desktop (X11)

Zuerst stellt man sicher, dass libx11-dev installiert ist:

 ```sudo apt-get install libx11-dev```

Dann erzeugt und installiert man das Programm „xsteccy“:

 ```
 make xsteccy
 sudo make xsteccy-install
 ```

Das Desktop-Icon für STECCY (LXDE-Desktop auf dem Raspberry PI) wird so installiert:

 ```
 cp steccy.desktop $HOME/Desktop
 cp steccy.desktop $HOME/.local/share/applications/
 ```

Danach sollte das STECCY-Icon auf dem Desktop und im Startmenü unter „Spiele“ erscheinen.

Damit ist die Installation abgeschlossen. Bei Bedarf passt man die Datei $HOME/.steccy.ini im Editor an. Dort trägt man das Verzeichnis ein, in dem die ROM- und TAPE-Dateien liegen:

 ```PATH=/home/pi/steccy```

Dieses Verzeichnis legt man nun im Home-Verzeichnis an:

 ```
 cd
 mkdir steccy
 ```

Dann lädt man die ROM-Dateien herunter und legt sie in diesem Verzeichnis ab. Auch die TAPE-Dateien für Spiele usw. sollten ausschließlich dort liegen.

Möchte man ein anderes Verzeichnis für die ROM- und TAPE-Dateien verwenden, passt man die Datei $HOME/.steccy.ini entsprechend an.

### STECCY als Konsolenprogramm starten

STECCY für Linux läuft nicht nur auf dem Desktop, sondern auch in der Framebuffer-Konsole. Wer einen Desktop installiert hat und STECCY trotzdem als Konsolenprogramm starten möchte, muss zuerst mit STRG-F1 (Konsole 1) oder STRG-F2 (Konsole 2) in die Textkonsole wechseln.

Zum Starten gibt man dann ein:

 ```steccy```

Mit der Taste F12 wird STECCY wieder beendet. Mit F7 kehrt man zum Desktop zurück. Das funktioniert aber nur, wenn STECCY vorher beendet wurde!

Normalerweise wird die aktuelle Auflösung der Konsole beibehalten. Um STECCY im Vollbild laufen zu lassen, gibt man ein:

 ```steccy -g 800x480```

für einen 16:9-Monitor. Auf einem 4:3-Monitor verwendet man:

 ```steccy -g 800x600```

Man kann auch mit anderen Auflösungen experimentieren. Die Breite sollte allerdings nicht unter 800 liegen.

### STECCY auf dem Desktop starten

Am einfachsten startet man STECCY über das Desktop-Icon oder über Startmenü -> Spiele -> STECCY.

Man kann es aber auch von der Kommandozeile starten:

 ```xsteccy &```

In diesem Fall öffnet xsteccy ein Fenster mit der Größe 800x480. Mit der Option „-g“ lassen sich auch andere Fenstergrößen wählen. Dabei wird allerdings nur das Fenster vergrößert, nicht der emulierte Bildschirm des ZX Spectrum.

Auch hier wird STECCY mit der Taste F12 beendet.

Viel Spaß mit STECCY!

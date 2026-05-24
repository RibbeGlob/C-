Autor: Grzegorz Globisz

Opis projektu
==============================

Projekt zosta³ wykonany w jêzyku C++ w œrodowisku C++ Builder
z wykorzystaniem biblioteki OpenGL.

Aplikacja umo¿liwia rysowanie wielolinii 2D z mo¿liwoœci¹ p³ynnego
wstawiania ³uków stycznych pomiêdzy segmentami.

Program zosta³ przygotowany jako lekka aplikacja natywna WinAPI/OpenGL
bez wykorzystania ciê¿kich frameworków GUI, dziêki czemu koñcowy build
jest ma³y oraz ³atwy do uruchomienia na komputerach bez zainstalowanego
œrodowiska programistycznego.

Zastosowane technologie
==============================

- C++ kompilowany w œrodowisku C++ Builder
- OpenGL
- freeglut
- WinAPI popup menu
- STL (std::vector)

Funkcjonalnoœci
==============================

- rysowanie wielolinii 2D,
- tryb rysowania linii,
- tryb rysowania ³uków stycznych,
- p³ynne przejœcia line/arc oraz arc/arc,
- podgl¹d segmentu przed zatwierdzeniem,
- Undo / Redo,
- Finish / Continue,
- siatka pomocnicza,
- wizualizacja punktów kontrolnych oraz œrodków ³uków,
- menu kontekstowe WinAPI,
- skróty klawiszowe.

Sterowanie
==============================

Lewy przycisk myszy:
    dodanie punktu

Prawy przycisk myszy:
    menu kontekstowe

Ctrl + Z:
    Undo

Ctrl + Y:
    Redo

Enter:
    Finish

Esc:
    Continue

Pliki wymagane do uruchomienia
==============================

Program wymaga obecnoœci w tym samym folderze:

- GrzegorzGlobiszLight.exe
- freeglut.dll

Architektura projektu
==============================

Projekt zosta³ podzielony na kilka modu³ów:

Geometry.*
    operacje matematyczne 2D oraz budowa ³uków stycznych

PolylineModel.*
    logika modelu wielolinii, Undo/Redo oraz segmentów

Renderer.*
    renderowanie OpenGL

Application.*
    obs³uga aplikacji, wejœcia u¿ytkownika i menu

main.*
    inicjalizacja programu oraz GLUT/OpenGL


Budowanie ze Ÿróde³
==============================

Projekt mo¿na zbudowaæ za pomoc¹ skryptu:

build_release.bat

Wymagane œrodowisko:
- C++ Builder 64-bit Modern Toolchain

Skrypt:
- uruchamia œrodowisko C++ Builder,
- czyœci poprzedni build,
- buduje konfiguracjê Release Win64x,
- kopiuje plik EXE oraz freeglut.dll do katalogu bin_from_bat

Gotowa wersja znajduje siê w bin_from_bat

Uwaga:
Do samego uruchomienia programu NIE jest wymagany kompilator.
Wystarczy uruchomiæ plik GrzegorzGlobiszLight.exe z katalogu bin/bin_from_bat,
przy zachowaniu pliku freeglut.dll w tym samym katalogu.

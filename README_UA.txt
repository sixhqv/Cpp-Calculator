# KALKULATOR C++ — PROJEKT WIELOPLATFORMOWY

## O programie

Graficzny kalkulator napisany w C++17 z wykorzystaniem Qt 6 Widgets. Interfejs uruchamia się w osobnym oknie. Do zwykłego korzystania z programu konsola nie jest potrzebna.

Projekt wykorzystuje wspólny kod źródłowy dla systemów Windows, Linux i macOS (Intel oraz Apple Silicon). Program należy osobno skompilować dla każdego systemu operacyjnego.

Plik `.exe` przeznaczony dla Windows nie uruchamia się bezpośrednio na macOS/Linux, a aplikacja macOS `.app` nie działa w systemie Windows.

## ZAWARTOŚĆ PROJEKTU

- `main.cpp` — punkt wejścia programu.
- `calculatorwindow.h` — deklaracja klasy okna.
- `calculatorwindow.cpp` — interfejs i logika kalkulatora.
- `CMakeLists.txt` — wieloplatformowa konfiguracja kompilacji.
- `Calculator.pro` — alternatywny plik projektu qmake.
- `.github/workflows/` — automatyczna kompilacja dla Windows i Linux za pomocą GitHub Actions.

## KOMPILACJA NA macOS INTEL

1. Zainstaluj Xcode z App Store i uruchom go przynajmniej raz.
2. Pobierz Qt Online Installer:
   https://www.qt.io/download-qt-installer
3. Zainstaluj Qt 6 dla macOS Desktop (Intel / x86_64), Qt Creator oraz CMake. Dostępne wersje i zestawy narzędzi zależą od wersji macOS.
4. Uruchom Qt Creator.
5. Wybierz File → Open File or Project i otwórz plik `CMakeLists.txt`.
6. Wybierz macOS Desktop Kit i kliknij Configure Project.
7. Kliknij Build, a następnie Run.

Homebrew nie jest potrzebny do tej metody.

## AUTOMATYCZNA KOMPILACJA DLA WINDOWS I LINUX

W folderze `.github/workflows` znajduje się plik `build.yml`. Konfiguruje on GitHub Actions, które automatycznie uruchamia kompilację dla Windows i Ubuntu Linux po przesłaniu projektu do GitHub.

Jak pobrać gotowe pliki:

1. Utwórz repozytorium na https://github.com/ i prześlij do niego zawartość tego folderu (nie sam archiwum ZIP).
2. Otwórz zakładkę Actions w swoim repozytorium.
3. Poczekaj na zakończenie zadania Build Calculator ze statusem zielonym.
4. Otwórz zakończone uruchomienie workflow. Na dole strony znajdziesz sekcję Artifacts:
   - `calculator-windows` — folder zawierający `Calculator.exe` i biblioteki Qt.
   - `calculator-linux` — plik wykonywalny dla Ubuntu 24.04.
5. Pobierz wybrany Artifact i rozpakuj go.

Uwagi:

- Pakiet Windows zawiera biblioteki DLL Qt dodane przez `windeployqt`.
- Pakiet Linux został skompilowany na Ubuntu 24.04. W innych dystrybucjach mogą występować różnice w bibliotekach systemowych lub wersjach Qt. Jeśli program się nie uruchamia, można skompilować projekt bezpośrednio na docelowym systemie zgodnie z poniższą instrukcją.
- GitHub Actions tworzy artefakty, ale nie publikuje ich automatycznie na osobnej stronie internetowej. Można je pobrać ze strony danego uruchomienia Actions.

## KOMPILACJA Z KODU ŹRÓDŁOWEGO W WINDOWS LUB LINUX

Wymagane są: kompilator C++, CMake oraz Qt 6 z komponentem Widgets.

1. Zainstaluj Qt 6 i Qt Creator ze strony https://www.qt.io/download-qt-installer lub zainstaluj Qt za pomocą odpowiedniej metody dla swojego systemu.
2. Otwórz Qt Creator → File → Open File or Project.
3. Wybierz plik `CMakeLists.txt`.
4. Wybierz Desktop Kit odpowiedni dla swojego systemu i kliknij Configure Project.
5. Kliknij Build, a następnie Run.

Projekt można również skompilować za pomocą CMake w terminalu, jeśli środowisko Qt i kompilator są już skonfigurowane:

```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH="SCIEZKA_DO_QT"
cmake --build build --config Release
```

## TESTOWANIE KALKULATORA

- 12 + 8 = 20
- 100 ÷ 4 = 25
- 15 × 3 = 45
- 50 % = 0.5
- 7 ± = -7
- 10 ÷ 0 — komunikat o błędzie
- AC — czyszczenie
- ⌫ — usunięcie ostatniego znaku

## FUNKCJE

Dodawanie, odejmowanie, mnożenie, dzielenie, procenty, zmiana znaku liczby, liczby dziesiętne, czyszczenie, usuwanie ostatniego znaku, obsługa dzielenia przez zero oraz przepełnienia.

**Ważne:** To repozytorium zawiera kod źródłowy i konfigurację automatycznej kompilacji. Gotowe pakiety dla Windows i Linux pojawią się po uruchomieniu GitHub Actions.

# Evidencia príjmov a výdavkov (BPC-PC1T)

Konzolová aplikácia v jazyku C (štandard C90) určená na evidenciu a analýzu osobných príjmov a výdavkov.

**Autori:** Oliver Farkas, Richard Fedor

## Funkcie programu
- Pridávanie, výpis, editácia a mazanie záznamov
- Výpočet bilancie (príjmy, výdavky, bilancia) za deň, týždeň a mesiac
- Porovnanie bilancie po mesiacoch v zadanom roku a vyhodnotenie trendu výdavkov
- Filtrovanie záznamov podľa skupiny (bez ohľadu na veľkosť písmen)
- Vyhľadávanie textu v popise záznamov
- Automatické načítanie a ukladanie dát do textového súboru `vydavky.txt`

## Preklad a spustenie
Projekt využíva **CMake** (`CMakeLists.txt`). Stačí otvoriť priečinok projektu vo Visual Studiu (*File → Open → Folder...*) a spustiť cieľ `EvidenciaVydavkov`. Súbor `vydavky.txt` sa pri konfigurácii automaticky skopíruje vedľa výsledného spustiteľného súboru.

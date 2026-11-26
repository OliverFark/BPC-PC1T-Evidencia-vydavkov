#include "Function.h"

/* Pole, v ktorom su ulozene vsetky zaznamy. */
struct Zaznam zoznam_zaznamov[MAX_POCET_ZAZNAMOV];

/* Pocet zaznamov, ktore su prave v poli (na zaciatku 0). */
int pocet_zaznamov = 0;

/* ========================================================== */
/* ===== Pomocne funkcie pre datum a text ==================== */
/* ========================================================== */

/* Vrati 1, ak je rok priestupny, inak vrati 0. */
int je_priestupny(int rok)
{
    /* Priestupny je rok delitelny 4, ale nie 100 (okrem rokov delitelnych 400). */
    return (rok % 4 == 0 && rok % 100 != 0) || (rok % 400 == 0);
}

/* Vrati pocet dni v danom mesiaci (februar zohladnuje priestupny rok). */
int dni_v_mesiaci(int mesiac, int rok)
{
    /* Pocet dni v jednotlivych mesiacoch (index 0 = januar). */
    int pocet_dni_v_mesiacoch[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

    if (mesiac == 2 && je_priestupny(rok)) {
        return 29;
    }
    return pocet_dni_v_mesiacoch[mesiac - 1];
}

/* Vrati poradove cislo dna od 1.1.1900 (ten ma cislo 0).
   1.1.1900 bol pondelok, preto: cislo % 7 = den v tyzdni (0 = pondelok). */
int cislo_dna(int den, int mesiac, int rok)
{
    int rok_v_cykle;
    int mesiac_v_cykle;
    int pocet_dni_od_zaciatku = den - 1; /* dni v aktualnom mesiaci */

    /* Pripocitame vsetky cele roky od 1900 do roku pred zadanym rokom. */
    for (rok_v_cykle = 1900; rok_v_cykle < rok; rok_v_cykle++) {
        pocet_dni_od_zaciatku += je_priestupny(rok_v_cykle) ? 366 : 365;
    }

    /* Pripocitame vsetky cele mesiace zadaneho roku pred zadanym mesiacom. */
    for (mesiac_v_cykle = 1; mesiac_v_cykle < mesiac; mesiac_v_cykle++) {
        pocet_dni_od_zaciatku += dni_v_mesiaci(mesiac_v_cykle, rok);
    }

    return pocet_dni_od_zaciatku;
}

/* Prevedie text na male pismena (aby hladanie nezalezalo od velkosti pismen). */
void na_male_pismena(char* text)
{
    int pozicia_znaku;

    for (pozicia_znaku = 0; text[pozicia_znaku] != '\0'; pozicia_znaku++) {
        text[pozicia_znaku] = (char)tolower((unsigned char)text[pozicia_znaku]);
    }
}

/* Nacita od pouzivatela datum a opakuje otazku, kym nie je datum platny. */
void nacitaj_datum(int* den, int* mesiac, int* rok)
{
    while (1) {
        printf("Datum (den mesiac rok): ");

        /* scanf vrati pocet uspesne nacitanych cisel, my chceme 3. */
        if (scanf("%d %d %d", den, mesiac, rok) != 3) {
            scanf("%*s"); /* zahodi nespravny vstup (napr. pismena) */
            printf("Neplatny vstup.\n");
            continue;
        }

        /* Kontrola, ci taky datum naozaj existuje. */
        if (*rok >= 1900 && *rok <= 2100 && *mesiac >= 1 && *mesiac <= 12 &&
            *den >= 1 && *den <= dni_v_mesiaci(*mesiac, *rok)) {
            return;
        }
        printf("Taky datum neexistuje.\n");
    }
}

/* ========================================================== */
/* ===== Praca so suborom ==================================== */
/* ========================================================== */

/* Nacita zaznamy zo suboru. Jeden riadok: suma;popis;skupina;den;mesiac;rok */
void nacitaj_zo_suboru(void)
{
    FILE* subor = fopen(NAZOV_SUBORU_S_DATAMI, "r");

    /* Ak subor neexistuje (prve spustenie), zaciname s prazdnou databazou. */
    if (subor == NULL) {
        printf("Subor %s neexistuje, zaciname s prazdnou databazou.\n", NAZOV_SUBORU_S_DATAMI);
        return;
    }

    /* Citame riadok po riadku, kym sa podari nacitat vsetkych 6 poloziek a je volne miesto. */
    while (pocet_zaznamov < MAX_POCET_ZAZNAMOV &&
        fscanf(subor, " %lf;%49[^;];%29[^;];%d;%d;%d",
            &zoznam_zaznamov[pocet_zaznamov].suma,
            zoznam_zaznamov[pocet_zaznamov].popis,
            zoznam_zaznamov[pocet_zaznamov].skupina,
            &zoznam_zaznamov[pocet_zaznamov].den,
            &zoznam_zaznamov[pocet_zaznamov].mesiac,
            &zoznam_zaznamov[pocet_zaznamov].rok) == 6) {
        pocet_zaznamov++;
    }

    fclose(subor);
    printf("Nacitanych zaznamov: %d\n", pocet_zaznamov);
}

/* Ulozi (prepise) vsetky zaznamy do suboru. */
void uloz_do_suboru(void)
{
    int index_zaznamu;
    FILE* subor = fopen(NAZOV_SUBORU_S_DATAMI, "w");

    if (subor == NULL) {
        printf("Subor sa nepodarilo ulozit.\n");
        return;
    }

    /* Kazdy zaznam zapiseme na jeden riadok, polia oddelene bodkociarkou. */
    for (index_zaznamu = 0; index_zaznamu < pocet_zaznamov; index_zaznamu++) {
        fprintf(subor, "%.2f;%s;%s;%d;%d;%d\n",
            zoznam_zaznamov[index_zaznamu].suma,
            zoznam_zaznamov[index_zaznamu].popis,
            zoznam_zaznamov[index_zaznamu].skupina,
            zoznam_zaznamov[index_zaznamu].den,
            zoznam_zaznamov[index_zaznamu].mesiac,
            zoznam_zaznamov[index_zaznamu].rok);
    }

    fclose(subor);
    printf("Ulozenych zaznamov: %d\n", pocet_zaznamov);
}

/* ========================================================== */
/* ===== Zakladne operacie so zaznamami ====================== */
/* ========================================================== */

/* Vypise jeden zaznam na jeden riadok (cislovanie pre pouzivatela zacina od 1). */
void vypis_zaznam(int index_zaznamu)
{
    printf("%3d | %02d.%02d.%04d | %9.2f | %-12s | %s\n",
        index_zaznamu + 1,
        zoznam_zaznamov[index_zaznamu].den,
        zoznam_zaznamov[index_zaznamu].mesiac,
        zoznam_zaznamov[index_zaznamu].rok,
        zoznam_zaznamov[index_zaznamu].suma,
        zoznam_zaznamov[index_zaznamu].skupina,
        zoznam_zaznamov[index_zaznamu].popis);
}

/* Vypise vsetky zaznamy v databaze. */
void vypis_vsetky_zaznamy(void)
{
    int index_zaznamu;

    if (pocet_zaznamov == 0) {
        printf("Databaza je prazdna.\n");
        return;
    }

    for (index_zaznamu = 0; index_zaznamu < pocet_zaznamov; index_zaznamu++) {
        vypis_zaznam(index_zaznamu);
    }
}

/* Opyta sa pouzivatela na vsetky hodnoty a ulozi ich do zaznamu.
   Pouziva sa spolocne pri pridani aj pri editacii. Popis a skupina su jedno slovo. */
void nacitaj_zaznam(struct Zaznam* zaznam)
{
    printf("Suma (vydavok zaporne, napr. -15.5): ");
    /* Opakujeme, kym pouzivatel nezada platne cislo. */
    while (scanf("%lf", &zaznam->suma) != 1) {
        scanf("%*s"); /* zahodi nespravny vstup */
        printf("Zadajte cislo: ");
    }

    printf("Popis (jedno slovo): ");
    scanf("%49s", zaznam->popis);       /* maximalne 49 znakov, aby sa vosla koncova nula */

    printf("Skupina (jedno slovo): ");
    scanf("%29s", zaznam->skupina);     /* maximalne 29 znakov */

    nacitaj_datum(&zaznam->den, &zaznam->mesiac, &zaznam->rok);
}

/* Prida novy zaznam na koniec pola. */
void pridaj_zaznam(void)
{
    if (pocet_zaznamov >= MAX_POCET_ZAZNAMOV) {
        printf("Databaza je plna.\n");
        return;
    }

    /* Novy zaznam sa nacita priamo na prve volne miesto v poli. */
    nacitaj_zaznam(&zoznam_zaznamov[pocet_zaznamov]);
    pocet_zaznamov++;
    printf("Zaznam pridany.\n");
}

/* Prepise vsetky hodnoty vybraneho zaznamu. */
void edituj_zaznam(void)
{
    int cislo_zaznamu; /* cislo, ktore zadal pouzivatel (od 1) */

    vypis_vsetky_zaznamy();
    if (pocet_zaznamov == 0) {
        return;
    }

    printf("Cislo zaznamu: ");
    if (scanf("%d", &cislo_zaznamu) != 1) {
        scanf("%*s");
        printf("Neplatny vstup.\n");
        return;
    }
    if (cislo_zaznamu < 1 || cislo_zaznamu > pocet_zaznamov) {
        printf("Taky zaznam neexistuje.\n");
        return;
    }

    /* Index v poli je o 1 mensi ako cislo, ktore vidi pouzivatel. */
    nacitaj_zaznam(&zoznam_zaznamov[cislo_zaznamu - 1]);
    printf("Zaznam upraveny.\n");
}

/* Zmaze vybrany zaznam: vsetky zaznamy za nim posunie o jedno miesto dolava. */
void zmaz_zaznam(void)
{
    int cislo_zaznamu;  /* cislo, ktore zadal pouzivatel (od 1) */
    int index_posunu;   /* index zaznamu, ktory prave posuvame */

    vypis_vsetky_zaznamy();
    if (pocet_zaznamov == 0) {
        return;
    }

    printf("Cislo zaznamu: ");
    if (scanf("%d", &cislo_zaznamu) != 1) {
        scanf("%*s");
        printf("Neplatny vstup.\n");
        return;
    }
    if (cislo_zaznamu < 1 || cislo_zaznamu > pocet_zaznamov) {
        printf("Taky zaznam neexistuje.\n");
        return;
    }

    /* Kazdy zaznam za zmazanym prepiseme nasledujucim. */
    for (index_posunu = cislo_zaznamu - 1; index_posunu < pocet_zaznamov - 1; index_posunu++) {
        zoznam_zaznamov[index_posunu] = zoznam_zaznamov[index_posunu + 1];
    }
    pocet_zaznamov--;
    printf("Zaznam zmazany.\n");
}

/* ========================================================== */
/* ===== Analyza ============================================= */
/* ========================================================== */

/* Spocita a vypise prijmy, vydavky a balanciu zaznamov,
   ktorych cislo dna lezi v intervale <prvy_den, posledny_den>. */
void vypis_obdobie(const char* nazov_obdobia, int prvy_den, int posledny_den)
{
    int index_zaznamu;
    int cislo_dna_zaznamu;
    double sucet_prijmov = 0.0;   /* sucet kladnych sum */
    double sucet_vydavkov = 0.0;  /* sucet zapornych sum */

    for (index_zaznamu = 0; index_zaznamu < pocet_zaznamov; index_zaznamu++) {
        cislo_dna_zaznamu = cislo_dna(zoznam_zaznamov[index_zaznamu].den,
            zoznam_zaznamov[index_zaznamu].mesiac,
            zoznam_zaznamov[index_zaznamu].rok);

        /* Zaznam patri do obdobia, ak jeho den lezi medzi prvym a poslednym dnom. */
        if (cislo_dna_zaznamu >= prvy_den && cislo_dna_zaznamu <= posledny_den) {
            if (zoznam_zaznamov[index_zaznamu].suma >= 0) {
                sucet_prijmov += zoznam_zaznamov[index_zaznamu].suma;
            }
            else {
                sucet_vydavkov += zoznam_zaznamov[index_zaznamu].suma;
            }
        }
    }

    /* Balancia = prijmy + vydavky (vydavky su zaporne). */
    printf("%s: prijmy %.2f, vydavky %.2f, balancia %.2f\n",
        nazov_obdobia, sucet_prijmov, sucet_vydavkov, sucet_prijmov + sucet_vydavkov);
}

/* Vypise balanciu za den, tyzden (pondelok az nedela) a mesiac zadaneho datumu. */
void zobraz_balanciu(void)
{
    int den, mesiac, rok;           /* datum zadany pouzivatelom */
    int cislo_zadaneho_dna;         /* poradove cislo zadaneho dna */
    int cislo_pondelka;             /* poradove cislo pondelka v tom istom tyzdni */

    nacitaj_datum(&den, &mesiac, &rok);
    cislo_zadaneho_dna = cislo_dna(den, mesiac, rok);

    /* Zvysok po deleni 7 je poradie dna v tyzdni, odpocitanim sa dostaneme na pondelok. */
    cislo_pondelka = cislo_zadaneho_dna - cislo_zadaneho_dna % 7;

    /* Balancia za samotny den. */
    vypis_obdobie("Den   ", cislo_zadaneho_dna, cislo_zadaneho_dna);

    /* Balancia za cely tyzden (7 dni od pondelka). */
    vypis_obdobie("Tyzden", cislo_pondelka, cislo_pondelka + 6);

    /* Balancia za cely mesiac (od 1. dna po posledny den mesiaca). */
    vypis_obdobie("Mesiac", cislo_dna(1, mesiac, rok),
        cislo_dna(dni_v_mesiaci(mesiac, rok), mesiac, rok));
}

/* Vypise bilanciu po mesiacoch zadaneho roku a vyhodnoti, ci vydavky rastu. */
void porovnaj_mesiace(void)
{
    double bilancia_mesiaca[13] = { 0 };   /* bilancia kazdeho mesiaca (index 1 az 12) */
    int mesiac_ma_zaznamy[13] = { 0 };     /* 1 = mesiac ma aspon jeden zaznam */
    int vybrany_rok;                       /* rok zadany pouzivatelom */
    int mesiac;                            /* pocitadlo mesiacov v cykloch */
    int index_zaznamu;                     /* pocitadlo zaznamov v cykle */
    int pocet_zhorseni = 0;                /* kolkokrat sa bilancia zhorsila */
    int aktualna_rada_zhorseni = 0;        /* kolko zhorseni po sebe prave trva */
    int najdlhsia_rada_zhorseni = 0;       /* najdlhsia rada zhorseni po sebe */

    printf("Rok: ");
    if (scanf("%d", &vybrany_rok) != 1) {
        scanf("%*s");
        printf("Neplatny rok.\n");
        return;
    }

    /* Scitame sumy zaznamov zadaneho roku do bilancii jednotlivych mesiacov. */
    for (index_zaznamu = 0; index_zaznamu < pocet_zaznamov; index_zaznamu++) {
        if (zoznam_zaznamov[index_zaznamu].rok == vybrany_rok) {
            bilancia_mesiaca[zoznam_zaznamov[index_zaznamu].mesiac] += zoznam_zaznamov[index_zaznamu].suma;
            mesiac_ma_zaznamy[zoznam_zaznamov[index_zaznamu].mesiac] = 1;
        }
    }

    /* Vypiseme bilanciu kazdeho mesiaca, ktory ma nejake zaznamy. */
    for (mesiac = 1; mesiac <= 12; mesiac++) {
        if (mesiac_ma_zaznamy[mesiac]) {
            printf("%02d/%d: %.2f\n", mesiac, vybrany_rok, bilancia_mesiaca[mesiac]);
        }
    }

    /* Mesiac je "horsi", ak ma nizsiu bilanciu ako predosly mesiac a je zaporna. */
    for (mesiac = 2; mesiac <= 12; mesiac++) {
        if (mesiac_ma_zaznamy[mesiac] && mesiac_ma_zaznamy[mesiac - 1] &&
            bilancia_mesiaca[mesiac] < bilancia_mesiaca[mesiac - 1] &&
            bilancia_mesiaca[mesiac] < 0) {
            pocet_zhorseni++;
            aktualna_rada_zhorseni++;
            if (aktualna_rada_zhorseni > najdlhsia_rada_zhorseni) {
                najdlhsia_rada_zhorseni = aktualna_rada_zhorseni;
            }
        }
        else {
            aktualna_rada_zhorseni = 0; /* rada sa prerusila */
        }
    }

    /* Vyhodnotenie podla najdlhsej rady zhorseni. */
    if (najdlhsia_rada_zhorseni >= 2) {
        printf("VAROVANIE: vydavky nebezpecne rastu (%d mesiace po sebe horsie).\n", najdlhsia_rada_zhorseni);
    }
    else if (pocet_zhorseni >= 1) {
        printf("POZOR: bilancia sa zhorsila (%dx).\n", pocet_zhorseni);
    }
    else {
        printf("Rozpocet je vyrovnany.\n");
    }
}

/* Vypise zaznamy jednej skupiny (bez ohladu na velkost pismen) a ich sucet. */
void vypis_podla_skupiny(void)
{
    char hladana_skupina[MAX_DLZKA_SKUPINY];       /* skupina zadana pouzivatelom */
    char skupina_zaznamu[MAX_DLZKA_SKUPINY];       /* kopia skupiny aktualneho zaznamu */
    int index_zaznamu;
    int pocet_najdenych = 0;                       /* kolko zaznamov skupiny sme nasli */
    double sucet_sum = 0.0;                        /* sucet sum nalezenych zaznamov */

    printf("Skupina: ");
    scanf("%29s", hladana_skupina);
    na_male_pismena(hladana_skupina);

    for (index_zaznamu = 0; index_zaznamu < pocet_zaznamov; index_zaznamu++) {
        /* Skupinu zaznamu skopirujeme a prevedieme na male pismena, originalny zaznam ostane nezmeneny. */
        strcpy(skupina_zaznamu, zoznam_zaznamov[index_zaznamu].skupina);
        na_male_pismena(skupina_zaznamu);

        if (strcmp(skupina_zaznamu, hladana_skupina) == 0) {
            vypis_zaznam(index_zaznamu);
            sucet_sum += zoznam_zaznamov[index_zaznamu].suma;
            pocet_najdenych++;
        }
    }

    if (pocet_najdenych == 0) {
        printf("Ziadne zaznamy.\n");
    }
    else {
        printf("Pocet: %d, suma: %.2f\n", pocet_najdenych, sucet_sum);
    }
}

/* ========================================================== */
/* ===== Bonus =============================================== */
/* ========================================================== */

/* Vypise zaznamy, ktorych popis obsahuje zadany text (bez ohladu na velkost pismen). */
void hladaj_v_popise(void)
{
    char hladany_text[MAX_DLZKA_POPISU];           /* text zadany pouzivatelom */
    char popis_zaznamu[MAX_DLZKA_POPISU];          /* kopia popisu aktualneho zaznamu */
    int index_zaznamu;
    int pocet_najdenych = 0;                       /* kolko zaznamov sme nasli */

    printf("Hladany text: ");
    scanf(" %49[^\n]", hladany_text);   /* nacita cely riadok aj s medzerami (medzera na zaciatku preskoci koniec predosleho riadku) */
    scanf("%*[^\n]");
    na_male_pismena(hladany_text);

    for (index_zaznamu = 0; index_zaznamu < pocet_zaznamov; index_zaznamu++) {
        strcpy(popis_zaznamu, zoznam_zaznamov[index_zaznamu].popis);
        na_male_pismena(popis_zaznamu);

        /* strstr vrati NULL, ak hladany text v popise nie je. */
        if (strstr(popis_zaznamu, hladany_text) != NULL) {
            vypis_zaznam(index_zaznamu);
            pocet_najdenych++;
        }
    }

    if (pocet_najdenych == 0) {
        printf("Ziadne zaznamy.\n");
    }
}
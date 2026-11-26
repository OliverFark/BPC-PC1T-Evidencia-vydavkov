#ifndef FUNCTION_H
#define FUNCTION_H

/* Vypne varovania Visual Studia pri pouziti scanf a fopen. */
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>   /* printf, scanf, fopen, fprintf, fscanf, fclose */
#include <string.h>  /* strcpy, strcmp, strstr */
#include <ctype.h>   /* tolower */

/* ---------- Konstanty programu ---------- */
#define MAX_POCET_ZAZNAMOV 1000           /* kolko zaznamov sa vojde do databazy */
#define MAX_DLZKA_POPISU 50               /* velkost textu popisu vratane koncovej nuly */
#define MAX_DLZKA_SKUPINY 30              /* velkost textu skupiny vratane koncovej nuly */
#define NAZOV_SUBORU_S_DATAMI "vydavky.txt" /* subor, kam sa data ukladaju a odkial sa nacitaju */

/* ---------- Jeden zaznam (jeden prijem alebo vydavok) ---------- */
struct Zaznam {
    double suma;                          /* kladna suma = prijem, zaporna suma = vydavok */
    char popis[MAX_DLZKA_POPISU];         /* kratky popis, napr. "najom" */
    char skupina[MAX_DLZKA_SKUPINY];      /* skupina, napr. "potraviny" */
    int den;                              /* den v mesiaci (1 az 31) */
    int mesiac;                           /* mesiac (1 az 12) */
    int rok;                              /* rok, napr. 2026 */
};

/* ---------- Globalne premenne (definovane vo Function.c) ---------- */
extern struct Zaznam zoznam_zaznamov[MAX_POCET_ZAZNAMOV]; /* pole vsetkych zaznamov */
extern int pocet_zaznamov;                                /* kolko zaznamov je prave ulozenych v poli */

/* ---------- Pomocne funkcie pre datum a text ---------- */
int je_priestupny(int rok);                                  /* vrati 1, ak je rok priestupny */
int dni_v_mesiaci(int mesiac, int rok);                      /* vrati pocet dni v mesiaci */
int cislo_dna(int den, int mesiac, int rok);                 /* vrati poradove cislo dna od 1.1.1900 */
void na_male_pismena(char* text);                            /* prevedie text na male pismena */
void nacitaj_datum(int* den, int* mesiac, int* rok);         /* nacita od pouzivatela platny datum */

/* ---------- Praca so suborom ---------- */
void nacitaj_zo_suboru(void);                                /* nacita zaznamy zo suboru do pola */
void uloz_do_suboru(void);                                   /* ulozi zaznamy z pola do suboru */

/* ---------- Zakladne operacie so zaznamami ---------- */
void vypis_zaznam(int index_zaznamu);                        /* vypise jeden zaznam */
void vypis_vsetky_zaznamy(void);                             /* vypise vsetky zaznamy */
void nacitaj_zaznam(struct Zaznam* zaznam);                  /* opyta sa pouzivatela na hodnoty zaznamu */
void pridaj_zaznam(void);                                    /* prida novy zaznam */
void edituj_zaznam(void);                                    /* upravi existujuci zaznam */
void zmaz_zaznam(void);                                      /* zmaze existujuci zaznam */

/* ---------- Analyza ---------- */
void vypis_obdobie(const char* nazov_obdobia, int prvy_den, int posledny_den); /* prijmy, vydavky a balancia obdobia */
void zobraz_balanciu(void);                                  /* balancia za den, tyzden a mesiac */
void porovnaj_mesiace(void);                                 /* porovnanie mesiacov a trend vydavkov */
void vypis_podla_skupiny(void);                              /* vypis zaznamov jednej skupiny */

/* ---------- Bonus ---------- */
void hladaj_v_popise(void);                                  /* hladanie textu v popisoch */

#endif

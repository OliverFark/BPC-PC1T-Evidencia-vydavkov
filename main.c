#include "Function.h"

/* Hlavny program: nacita data, opakovane zobrazuje menu a po ukonceni data ulozi. */
int main(void)
{
    int volba_v_menu = -1; /* cislo vybrane pouzivatelom (-1 = zatial nic) */

    /* Po spusteni programu nacitame ulozene zaznamy zo suboru. */
    nacitaj_zo_suboru();

    /* Menu sa opakuje, kym pouzivatel nezada 0. */
    while (volba_v_menu != 0) {
        printf("\n=== EVIDENCIA PRIJMOV A VYDAVKOV ===\n");
        printf("1. Pridat zaznam\n2. Vypis zaznamov\n3. Editovat zaznam\n4. Zmazat zaznam\n");
        printf("5. Balancia (den, tyzden, mesiac)\n6. Porovnanie mesiacov\n");
        printf("7. Vypis podla skupiny\n8. Hladanie v popise\n0. Ulozit a skoncit\n");
        printf("Volba: ");

        /* Ak pouzivatel nezadal cislo, nespravny vstup zahodime a volbu nastavime na -1. */
        if (scanf("%d", &volba_v_menu) != 1) {
            scanf("%*s");
            volba_v_menu = -1;
        }

        /* Podla volby zavolame prislusnu funkciu. */
        if (volba_v_menu == 1) pridaj_zaznam();
        else if (volba_v_menu == 2) vypis_vsetky_zaznamy();
        else if (volba_v_menu == 3) edituj_zaznam();
        else if (volba_v_menu == 4) zmaz_zaznam();
        else if (volba_v_menu == 5) zobraz_balanciu();
        else if (volba_v_menu == 6) porovnaj_mesiace();
        else if (volba_v_menu == 7) vypis_podla_skupiny();
        else if (volba_v_menu == 8) hladaj_v_popise();
    }

    /* Pri ukonceni ulozime vsetky zaznamy do suboru. */
    uloz_do_suboru();
    printf("Dovidenia.\n");
    return 0;
}
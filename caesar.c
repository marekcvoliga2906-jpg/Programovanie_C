#include <stdio.h>
#include <stdlib.h>

int nacitaj_posun(const char *s, int *vysledok) {
    if (s == NULL || s[0] == '\0') {
        return 0;
    }

    int i = 0;
    int znamienko = 1;

    if (s[0] == '-') {
        znamienko = -1;
        i = 1;
    } else if (s[0] == '+') {
        i = 1;
    }

    if (s[i] < '0' || s[i] > '9') {
        return 0;
    }

    long cislo = 0;
    while (s[i] != '\0') {
        if (s[i] < '0' || s[i] > '9') {
            return 0; 
        }
        cislo = cislo * 10 + (s[i] - '0');

        if (znamienko == 1 && cislo > 1000000L) {
            return 0;
        }
        if (znamienko == -1 && cislo > 1000000L) {
            return 0;
        }
        i++;
    }

    *vysledok = (int)(cislo * znamienko);
    return 1;
}

unsigned char posun_znak(unsigned char c, int posun) {
    if (c >= 'A' && c <= 'Z') {
        int poradie = c - 'A'; /* 0 až 25 celkom 26 písmen*/
        int nove = (poradie + posun) % 26;
        if (nove < 0) {
            nove += 26;
        }
        return (unsigned char)('A' + nove);
    }

    if (c >= 'a' && c <= 'z') {
        int poradie = c - 'a'; /* 0 až 25 celkom 26 písmen*/
        int nove = (poradie + posun) % 26;
        if (nove < 0) {
            nove += 26;
        }
        return (unsigned char)('a' + nove);
    }
    return c;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Chyba: zadajte program vo tvare: POSUN TEXT\n");
        return 1;
    }
    int posun = 0;
    if (!nacitaj_posun(argv[1], &posun)) {
        fprintf(stderr, "Chyba: posun musi byt cele cislo od -1000000 do 1000000.\n");
        return 1;
    }
    const char *text = argv[2];
    for (int i = 0; text[i] != '\0'; i++) {
        putchar(posun_znak((unsigned char)text[i], posun));
    }
    putchar('\n');
    return 0;
}
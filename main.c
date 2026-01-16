#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAXN 16
#define PAD  2
#define MAXS (MAXN + PAD)

int dis_tablo[MAXS][MAXS];
char tab[MAXS][MAXS];

int N = 8;
int mayin = 7;

void ilk_tablo(void);
void bastir_ilk_tablo(void);
void mayin_yerlestir(int safe_r, int safe_c);
int  delik(int satir, int sutun);
void kesif(int satir, int sutun);
int  kazandi_mi(void);
void mayinlari_goster(void);

int main(void) {
    printf("MAYIN TARLASI (Konsol)\n");

    int secim = 0;
    printf("\nZorluk sec:\n");
    printf("1) Kolay  (8x8,  7 mayin)\n");
    printf("2) Orta   (10x10,15 mayin)\n");
    printf("3) Zor    (16x16,40 mayin)\n");
    printf("Secim: ");
    if (scanf("%d", &secim) != 1) return 0;

    if (secim == 2) { N = 10; mayin = 15; }
    else if (secim == 3) { N = 16; mayin = 40; }
    else { N = 8; mayin = 7; }

    ilk_tablo();
    bastir_ilk_tablo();

    int first_move = 1;
    time_t start_time = 0;
    int hamle = 0;

    while (1) {
        int r, c;
        printf("\nSatir Sutun (1-%d 1-%d): ", N, N);
        if (scanf("%d %d", &r, &c) != 2) break;

        if (r < 1 || r > N || c < 1 || c > N) {
            printf("Gecersiz giris.\n");
            continue;
        }

        if (first_move) {
            mayin_yerlestir(r, c);
            start_time = time(NULL);
            first_move = 0;
        }
        int durum = delik(r, c);
		if(durum != 2) hamle++;
        bastir_ilk_tablo();

        if (durum == -1) {
            mayinlari_goster();
            bastir_ilk_tablo();
            printf("\nKaybettin! Mayina bastin.\n");
            if (!first_move) {
                long sure = (long)(time(NULL) - start_time);
                printf("Sure: %ld sn | Hamle: %d\n", sure, hamle);
            }
            break;
        } else if (durum == 1) {
            printf("\nTebrikler! Kazandin.\n");
            if (!first_move) {
                long sure = (long)(time(NULL) - start_time);
                printf("Sure: %ld sn | Hamle: %d\n", sure, hamle);
            }
            break;
        }
    }

    return 0;
}

void ilk_tablo(void) {
    for (int i = 0; i < MAXS; i++) {
        for (int j = 0; j < MAXS; j++) {
            dis_tablo[i][j] = 0;
            tab[i][j] = ' ';
        }
    }
    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= N; j++) {
            tab[i][j] = '*';
        }
    }
}

void bastir_ilk_tablo(void) {
    printf("\n    ");
    for (int j = 1; j <= N; j++) printf("%2d ", j);
    printf("\n   ");
    for (int k = 0; k < (N * 3 + 1); k++) printf("-");
    printf("\n");

    for (int i = 1; i <= N; i++) {
        printf("%2d |", i);
        for (int j = 1; j <= N; j++) {
            printf(" %c ", tab[i][j]);
        }
        printf("|\n");
    }

    printf("   ");
    for (int k = 0; k < (N * 3 + 1); k++) printf("-");
    printf("\n");
}

void mayin_yerlestir(int safe_r, int safe_c) {
    srand((unsigned)time(NULL));

    int placed = 0;
    while (placed < mayin) {
        int r = 1 + rand() % N;
        int c = 1 + rand() % N;

        if (r == safe_r && c == safe_c) continue;
        if (dis_tablo[r][c] == -1) continue;

        dis_tablo[r][c] = -1;
        placed++;

        for (int dr = -1; dr <= 1; dr++) {
            for (int dc = -1; dc <= 1; dc++) {
                if (dr == 0 && dc == 0) continue;
                int nr = r + dr, nc = c + dc;
                if (nr < 1 || nr > N || nc < 1 || nc > N) continue;
                if (dis_tablo[nr][nc] != -1) dis_tablo[nr][nc]++;
            }
        }
    }
}

int delik(int satir, int sutun) {
    if (tab[satir][sutun] != '*') return 2;

    if (dis_tablo[satir][sutun] == -1) {
        tab[satir][sutun] = 'X';
        return -1;
    }

    if (dis_tablo[satir][sutun] > 0) {
        tab[satir][sutun] = (char)('0' + dis_tablo[satir][sutun]);
    } else {
        kesif(satir, sutun);
    }

    return kazandi_mi();
}

void kesif(int satir, int sutun) {
    if (satir < 1 || satir > N || sutun < 1 || sutun > N) return;
    if (tab[satir][sutun] != '*') return;
    if (dis_tablo[satir][sutun] == -1) return;

    if (dis_tablo[satir][sutun] > 0) {
        tab[satir][sutun] = (char)('0' + dis_tablo[satir][sutun]);
        return;
    }

    tab[satir][sutun] = '0';

    for (int dr = -1; dr <= 1; dr++) {
        for (int dc = -1; dc <= 1; dc++) {
            if (dr == 0 && dc == 0) continue;
            kesif(satir + dr, sutun + dc);
        }
    }
}

int kazandi_mi(void) {
    int opened = 0;
    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= N; j++) {
            if (tab[i][j] != '*') opened++;
        }
    }
    return (opened == (N * N - mayin)) ? 1 : 0;
}

void mayinlari_goster(void) {
    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= N; j++) {
            if (dis_tablo[i][j] == -1) {
                tab[i][j] = 'X';
            }
        }
    }
}



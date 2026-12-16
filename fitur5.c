#include "data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static const char *namaKategori(KategoriMenu kat) {
    switch (kat) {
        case KAT_MINUMAN: return "Minuman";
        case KAT_MAKANAN: return "Makanan";
        case KAT_PAKET:   return "Paket";
        default:          return "Tidak Diketahui";
    }
}

static void salinLower(const char *src, char *dst, size_t ukuran) {
    size_t i = 0;
    if (!src || !dst || ukuran == 0) return;
    while (src[i] != '\0' && i < ukuran - 1) {
        dst[i] = (char)tolower((unsigned char)src[i]);
        i++;
    }
    dst[i] = '\0';
}

static void cetakHeaderTabelMenu(void) {
    printf("\n%-5s | %-25s | %-10s | %-10s | %-6s\n",
           "ID", "Nama Menu", "Kategori", "Harga", "Stok");
    printf("------+---------------------------+------------+------------+-------\n");
}

static void cetakBarisMenu(const Menu *m) {
    printf("%-5d | %-25s | %-10s | Rp%-8d | %-6d\n",
           m->id, m->nama, namaKategori(m->kategori), m->harga, m->stok);
}

static void cariMenuById(const DataKafe *data) {
    int idCari = 0;
    if (!bacaInteger("Masukkan ID menu yang dicari: ", 1, 1000000000, &idCari)) {
        return;
    }

    int ditemukan = 0;
    cetakHeaderTabelMenu();
    for (int i = 0; i < data->jumlahMenu; i++) {
        if (data->menu[i].id == idCari) {
            cetakBarisMenu(&data->menu[i]);
            ditemukan = 1;
            break;
        }
    }

    if (!ditemukan) {
        printf("Menu dengan ID %d tidak ditemukan.\n", idCari);
    }
}

static void cariMenuByNama(const DataKafe *data) {
    char kataKunci[MAKS_NAMA];
    char kunciLower[MAKS_NAMA];
    char namaLower[MAKS_NAMA];

    if (!bacaTeks("Masukkan nama/kata kunci menu: ", kataKunci, sizeof(kataKunci))) {
        return;
    }

    salinLower(kataKunci, kunciLower, sizeof(kunciLower));

    int ditemukan = 0;
    cetakHeaderTabelMenu();
    for (int i = 0; i < data->jumlahMenu; i++) {
        salinLower(data->menu[i].nama, namaLower, sizeof(namaLower));
        if (strstr(namaLower, kunciLower) != NULL) {
            cetakBarisMenu(&data->menu[i]);
            ditemukan++;
        }
    }

    if (ditemukan == 0) {
        printf("Tidak ada menu yang cocok dengan \"%s\".\n", kataKunci);
    } else {
        printf("\nTotal ditemukan: %d menu.\n", ditemukan);
    }
}

static void urutkanMenu(DataKafe *data) {
    if (data->jumlahMenu <= 1) {
        printf("Jumlah menu terlalu sedikit untuk diurutkan.\n");
        return;
    }

    int kriteria = 0;
    int arah = 0;

    printf("\n--- Urutkan Menu Berdasarkan ---\n");
    printf("1. Harga\n");
    printf("2. Nama (A-Z / Z-A)\n");
    printf("3. ID Menu\n");
    if (!bacaInteger("Pilih kriteria (1-3): ", 1, 3, &kriteria)) {
        return;
    }

    printf("1. Ascending (Kecil ke Besar / A-Z)\n");
    printf("2. Descending (Besar ke Kecil / Z-A)\n");
    if (!bacaInteger("Pilih urutan (1-2): ", 1, 2, &arah)) {
        return;
    }

    for (int i = 0; i < data->jumlahMenu - 1; i++) {
        for (int j = 0; j < data->jumlahMenu - 1 - i; j++) {
            int perluTukar = 0;
            const Menu *a = &data->menu[j];
            const Menu *b = &data->menu[j + 1];

            if (kriteria == 1) {
                perluTukar = (arah == 1) ? (a->harga > b->harga) : (a->harga < b->harga);
            } else if (kriteria == 2) {
                int cmp = strcmp(a->nama, b->nama);
                perluTukar = (arah == 1) ? (cmp > 0) : (cmp < 0);
            } else if (kriteria == 3) {
                perluTukar = (arah == 1) ? (a->id > b->id) : (a->id < b->id);
            }

            if (perluTukar) {
                Menu temp = data->menu[j];
                data->menu[j] = data->menu[j + 1];
                data->menu[j + 1] = temp;
            }
        }
    }

    printf("\nDaftar menu berhasil diurutkan:\n");
    cetakHeaderTabelMenu();
    for (int i = 0; i < data->jumlahMenu; i++) {
        cetakBarisMenu(&data->menu[i]);
    }
}

void menuCariUrutMenu(DataKafe *data) {
    if (!data) return;

    int pilih = 0;
    while (1) {
        printf("\n=== CARI & URUTKAN MENU ===\n");
        printf("1. Cari Menu berdasarkan ID\n");
        printf("2. Cari Menu berdasarkan Nama\n");
        printf("3. Urutkan Daftar Menu\n");
        printf("0. Kembali ke Menu Utama\n");

        if (!bacaInteger("Pilih menu: ", 0, 3, &pilih)) {
            break;
        }

        if (pilih == 0) {
            break;
        }

        if (data->jumlahMenu == 0) {
            printf("Data menu masih kosong.\n");
            continue;
        }

        switch (pilih) {
            case 1:
                cariMenuById(data);
                break;
            case 2:
                cariMenuByNama(data);
                break;
            case 3:
                urutkanMenu(data);
                break;
            default:
                break;
        }
    }
}
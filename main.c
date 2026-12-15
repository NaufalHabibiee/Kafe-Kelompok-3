/*
 * main.c - menu utama dan fungsi input yang dipakai semua fitur.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "data.h"

/* Buang sisa karakter satu baris yang belum terbaca. */
static void buangSisaBaris(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

int bacaInteger(const char *prompt, int min, int max, int *hasil)
{
    char buf[64];
    char *akhir;
    long nilai;

    if (prompt == NULL || hasil == NULL) {
        return 0;
    }

    for (;;) {
        printf("%s", prompt);
        if (fgets(buf, sizeof(buf), stdin) == NULL) {
            return 0;
        }
        if (strchr(buf, '\n') == NULL && !feof(stdin)) {
            buangSisaBaris();
            printf("Input terlalu panjang, coba lagi.\n");
            continue;
        }

        errno = 0;
        nilai = strtol(buf, &akhir, 10);
        while (*akhir == ' ' || *akhir == '\t') {
            akhir++;
        }

        if (akhir == buf || (*akhir != '\n' && *akhir != '\0')) {
            printf("Masukkan angka saja.\n");
        } else if (errno == ERANGE || nilai < min || nilai > max) {
            printf("Angka harus antara %d dan %d.\n", min, max);
        } else {
            *hasil = (int)nilai;
            return 1;
        }
    }
}

int bacaTeks(const char *prompt, char *hasil, size_t ukuran)
{
    char buf[256];
    size_t panjang;

    if (prompt == NULL || hasil == NULL || ukuran == 0) {
        return 0;
    }

    for (;;) {
        printf("%s", prompt);
        if (fgets(buf, sizeof(buf), stdin) == NULL) {
            return 0;
        }
        panjang = strlen(buf);
        if (panjang > 0 && buf[panjang - 1] == '\n') {
            buf[--panjang] = '\0';
        } else if (!feof(stdin)) {
            buangSisaBaris();
            printf("Teks terlalu panjang, coba lagi.\n");
            continue;
        }

        if (panjang == 0) {
            printf("Tidak boleh kosong.\n");
        } else if (strchr(buf, ',') != NULL) {
            printf("Tidak boleh memakai tanda koma.\n");
        } else if (panjang >= ukuran) {
            printf("Maksimal %zu karakter.\n", ukuran - 1);
        } else {
            strcpy(hasil, buf);
            return 1;
        }
    }
}

void tampilMenuUtama(void)
{
    printf("\n=== SISTEM KAFE ===\n");
    printf("1. Kelola menu\n");
    printf("2. Kelola pelanggan\n");
    printf("3. Buat pesanan\n");
    printf("4. Ubah status pesanan\n");
    printf("5. Cari dan urutkan menu\n");
    printf("6. Laporan penjualan\n");
    printf("0. Simpan dan keluar\n");
}

int main(void)
{
    static DataKafe data; /* static: ukuran besar, otomatis terisi nol */
    int pilihan;

    if (muatData(&data) != 0) {
        printf("Peringatan: ada file data yang rusak, sebagian data kosong.\n");
    }

    do {
        tampilMenuUtama();
        if (!bacaInteger("Pilih menu: ", 0, 6, &pilihan)) {
            pilihan = 0; /* input habis, keluar dengan aman */
        }

        switch (pilihan) {
        case 1:
            menuKelolaMenu(&data);
            break;
        case 2:
            menuKelolaPelanggan(&data);
            break;
        case 3:
            buatPesanan(&data);
            break;
        case 4:
            ubahStatusPesanan(&data);
            break;
        case 5:
            menuCariUrutMenu(&data);
            break;
        case 6:
            tampilLaporanPenjualan(&data);
            break;
        default:
            break;
        }
    } while (pilihan != 0);

    if (simpanData(&data) != 0) {
        printf("Gagal menyimpan data.\n");
        return 1;
    }
    printf("Data tersimpan. Sampai jumpa.\n");
    return 0;
}

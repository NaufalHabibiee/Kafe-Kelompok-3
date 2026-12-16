/*
 * fitur3.c - pembuatan pesanan dan perhitungan harga normal paket.
 */
#include <stdio.h>
#include <limits.h>
#include "data.h"

static int cariIndeksPelangganPesanan(const DataKafe *data, int id)
{
    int i;

    for (i = 0; i < data->jumlahPelanggan; i++) {
        if (data->pelanggan[i].id == id) {
            return i;
        }
    }
    return -1;
}

static int cariIndeksMenuPesanan(const DataKafe *data, int id)
{
    int i;

    for (i = 0; i < data->jumlahMenu; i++) {
        if (data->menu[i].id == id) {
            return i;
        }
    }
    return -1;
}

static int idPesananBerikutnya(const DataKafe *data)
{
    int i;
    int terbesar = 0;

    for (i = 0; i < data->jumlahPesanan; i++) {
        if (data->pesanan[i].id > terbesar) {
            terbesar = data->pesanan[i].id;
        }
    }
    return terbesar + 1;
}

static int hitungHargaRekursif(const DataKafe *data, int idMenu,
                               int jalur[], int kedalaman)
{
    int indeks;
    int i;
    int total = 0;
    const Menu *menu;

    if (data == NULL || kedalaman >= MAKS_MENU) {
        return -1;
    }

    indeks = cariIndeksMenuPesanan(data, idMenu);
    if (indeks < 0) {
        return -1;
    }

    menu = &data->menu[indeks];

    if (menu->harga < 0) {
        return -1;
    }

    if (menu->kategori != KAT_PAKET) {
        return menu->harga;
    }

    if (menu->jumlahIsi < 1 || menu->jumlahIsi > MAKS_ISI_PAKET) {
        return -1;
    }

    for (i = 0; i < kedalaman; i++) {
        if (jalur[i] == idMenu) {
            return -1;
        }
    }
    jalur[kedalaman] = idMenu;

    for (i = 0; i < menu->jumlahIsi; i++) {
        int hargaIsi = hitungHargaRekursif(
            data, menu->isiPaket[i], jalur, kedalaman + 1
        );

        if (hargaIsi < 0 || total > INT_MAX - hargaIsi) {
            return -1;
        }
        total += hargaIsi;
    }

    return total;
}

/* Mengembalikan -1 jika ID tidak ditemukan atau susunan paket tidak valid. */
int hitungHargaPaket(const DataKafe *data, int idMenu)
{
    int jalur[MAKS_MENU];

    if (data == NULL) {
        return -1;
    }

    return hitungHargaRekursif(data, idMenu, jalur, 0);
}

static void tampilMenuUntukPesanan(const DataKafe *data)
{
    int i;

    printf("\n%-5s %-25s %-10s %12s %8s\n",
           "ID", "Nama menu", "Kategori", "Harga", "Stok");

    for (i = 0; i < data->jumlahMenu; i++) {
        const Menu *menu = &data->menu[i];
        const char *kategori = "Tidak diketahui";

        if (menu->kategori == KAT_MINUMAN) {
            kategori = "Minuman";
        } else if (menu->kategori == KAT_MAKANAN) {
            kategori = "Makanan";
        } else if (menu->kategori == KAT_PAKET) {
            kategori = "Paket";
        }

        printf("%-5d %-25s %-10s %12d %8d\n",
               menu->id, menu->nama, kategori, menu->harga, menu->stok);

        if (menu->kategori == KAT_PAKET) {
            int hargaNormal = hitungHargaPaket(data, menu->id);

            if (hargaNormal >= 0) {
                printf("      Harga normal seluruh isi paket: Rp %d\n",
                       hargaNormal);
            } else {
                printf("      Peringatan: susunan paket tidak valid.\n");
            }
        }
    }
}

static void tampilPelangganUntukPesanan(const DataKafe *data)
{
    int i;

    printf("\n%-5s %-25s %-16s\n", "ID", "Nama pelanggan", "Telepon");
    for (i = 0; i < data->jumlahPelanggan; i++) {
        printf("%-5d %-25s %-16s\n",
               data->pelanggan[i].id,
               data->pelanggan[i].nama,
               data->pelanggan[i].telepon);
    }
}

void buatPesanan(DataKafe *data)
{
    Pesanan baru;
    int idPelanggan;
    int indeksPelanggan;
    int idMenu;
    int jumlah;
    int indeksMenu;
    int indeksItem;
    int i;
    int konfirmasi;
    long long total = 0;

    if (data == NULL) {
        return;
    }

    if (data->jumlahPesanan >= MAKS_PESANAN) {
        printf("Data pesanan penuh (maksimal %d).\n", MAKS_PESANAN);
        return;
    }
    if (data->jumlahPelanggan == 0) {
        printf("Belum ada pelanggan. Tambahkan pelanggan terlebih dahulu.\n");
        return;
    }
    if (data->jumlahMenu == 0) {
        printf("Belum ada menu yang dapat dipesan.\n");
        return;
    }

    tampilPelangganUntukPesanan(data);
    if (!bacaInteger("Masukkan ID pelanggan: ", 1, 999999, &idPelanggan)) {
        return;
    }

    indeksPelanggan = cariIndeksPelangganPesanan(data, idPelanggan);
    if (indeksPelanggan < 0) {
        printf("Pelanggan dengan ID %d tidak ditemukan.\n", idPelanggan);
        return;
    }

    baru.id = idPesananBerikutnya(data);
    baru.idPelanggan = idPelanggan;
    baru.jumlahItem = 0;
    baru.total = 0;
    baru.status = STATUS_MENUNGGU;

    printf("\n=== Pilih Menu Pesanan ===\n");
    tampilMenuUntukPesanan(data);
    printf("Masukkan 0 pada ID menu jika selesai memilih.\n");

    for (;;) {
        if (!bacaInteger("ID menu: ", 0, 999999, &idMenu)) {
            return;
        }
        if (idMenu == 0) {
            break;
        }

        indeksMenu = cariIndeksMenuPesanan(data, idMenu);
        if (indeksMenu < 0) {
            printf("Menu dengan ID %d tidak ditemukan.\n", idMenu);
            continue;
        }

        if (data->menu[indeksMenu].stok <= 0) {
            printf("Stok menu tersebut habis.\n");
            continue;
        }

        if (!bacaInteger("Jumlah yang dipesan: ", 1, 9999, &jumlah)) {
            return;
        }

        indeksItem = -1;
        for (i = 0; i < baru.jumlahItem; i++) {
            if (baru.item[i].idMenu == idMenu) {
                indeksItem = i;
                break;
            }
        }

        if (indeksItem >= 0) {
            if (jumlah > data->menu[indeksMenu].stok -
                         baru.item[indeksItem].jumlah) {
                printf("Jumlah melebihi sisa stok yang tersedia.\n");
                continue;
            }
            baru.item[indeksItem].jumlah += jumlah;
        } else {
            if (baru.jumlahItem >= MAKS_ITEM) {
                printf("Pesanan maksimal berisi %d jenis menu.\n", MAKS_ITEM);
                continue;
            }
            if (jumlah > data->menu[indeksMenu].stok) {
                printf("Jumlah melebihi stok. Stok tersedia: %d.\n",
                       data->menu[indeksMenu].stok);
                continue;
            }
            baru.item[baru.jumlahItem].idMenu = idMenu;
            baru.item[baru.jumlahItem].jumlah = jumlah;
            baru.jumlahItem++;
        }

        printf("%s ditambahkan ke pesanan.\n",
               data->menu[indeksMenu].nama);
    }

    if (baru.jumlahItem == 0) {
        printf("Pesanan dibatalkan karena belum ada menu yang dipilih.\n");
        return;
    }

    for (i = 0; i < baru.jumlahItem; i++) {
        indeksMenu = cariIndeksMenuPesanan(data, baru.item[i].idMenu);
        if (indeksMenu < 0) {
            printf("Pesanan gagal: terdapat menu yang tidak ditemukan.\n");
            return;
        }
        total += (long long)data->menu[indeksMenu].harga *
                 baru.item[i].jumlah;
    }

    if (total > INT_MAX) {
        printf("Pesanan gagal: total melebihi batas penyimpanan.\n");
        return;
    }
    baru.total = (int)total;

    printf("\n=== Ringkasan Pesanan ===\n");
    printf("ID Pesanan    : %d\n", baru.id);
    printf("Pelanggan     : %s\n",
           data->pelanggan[indeksPelanggan].nama);
    for (i = 0; i < baru.jumlahItem; i++) {
        indeksMenu = cariIndeksMenuPesanan(data, baru.item[i].idMenu);
        printf("- %-24s x %d\n",
               data->menu[indeksMenu].nama,
               baru.item[i].jumlah);
    }
    printf("Total         : Rp %d\n", baru.total);
    printf("Status        : Menunggu\n");

    if (!bacaInteger("Simpan pesanan? (1=Ya, 0=Tidak): ",
                     0, 1, &konfirmasi) || !konfirmasi) {
        printf("Pesanan dibatalkan.\n");
        return;
    }

    for (i = 0; i < baru.jumlahItem; i++) {
        indeksMenu = cariIndeksMenuPesanan(data, baru.item[i].idMenu);
        data->menu[indeksMenu].stok -= baru.item[i].jumlah;
    }

    data->pesanan[data->jumlahPesanan] = baru;
    data->jumlahPesanan++;

    printf("Pesanan berhasil dibuat dengan ID %d.\n", baru.id);
}

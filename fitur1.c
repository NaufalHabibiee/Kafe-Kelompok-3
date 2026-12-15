/*
 * fitur1.c - kelola menu kafe: tambah, ubah harga/stok, hapus, tampil.
 */
#include <stdio.h>
#include <string.h>
#include "data.h"

static const char *namaKategori(KategoriMenu k)
{
    switch (k) {
    case KAT_MINUMAN:
        return "Minuman";
    case KAT_MAKANAN:
        return "Makanan";
    case KAT_PAKET:
        return "Paket";
    }
    return "?";
}

/* ID baru = ID terbesar saat ini + 1, jadi tidak pernah bentrok. */
static int idMenuBerikutnya(const DataKafe *data)
{
    int i;
    int terbesar = 0;

    for (i = 0; i < data->jumlahMenu; i++) {
        if (data->menu[i].id > terbesar) {
            terbesar = data->menu[i].id;
        }
    }
    return terbesar + 1;
}

/* 1 jika menu id dipakai pesanan atau menjadi isi paket lain. */
static int menuMasihDipakai(const DataKafe *data, int id)
{
    int i;
    int j;

    for (i = 0; i < data->jumlahPesanan; i++) {
        for (j = 0; j < data->pesanan[i].jumlahItem; j++) {
            if (data->pesanan[i].item[j].idMenu == id) {
                return 1;
            }
        }
    }
    for (i = 0; i < data->jumlahMenu; i++) {
        for (j = 0; j < data->menu[i].jumlahIsi; j++) {
            if (data->menu[i].isiPaket[j] == id) {
                return 1;
            }
        }
    }
    return 0;
}

int cariIndeksMenu(const DataKafe *data, int id)
{
    int i;

    if (data == NULL) {
        return -1;
    }
    for (i = 0; i < data->jumlahMenu; i++) {
        if (data->menu[i].id == id) {
            return i;
        }
    }
    return -1;
}

void tampilDaftarMenu(const DataKafe *data)
{
    int i;
    int j;

    if (data == NULL) {
        return;
    }
    if (data->jumlahMenu == 0) {
        printf("Belum ada menu.\n");
        return;
    }

    printf("\n%-4s %-24s %-8s %10s %6s\n", "ID", "Nama", "Kategori", "Harga", "Stok");
    for (i = 0; i < data->jumlahMenu; i++) {
        const Menu *m = &data->menu[i];
        printf("%-4d %-24s %-8s %10d %6d\n",
               m->id, m->nama, namaKategori(m->kategori), m->harga, m->stok);
        if (m->kategori == KAT_PAKET) {
            printf("     isi paket (ID):");
            for (j = 0; j < m->jumlahIsi; j++) {
                printf(" %d", m->isiPaket[j]);
            }
            printf("\n");
        }
    }
}

void tambahMenu(DataKafe *data)
{
    Menu baru;
    int kategori;
    int i;
    int idIsi;

    if (data == NULL) {
        return;
    }
    if (data->jumlahMenu >= MAKS_MENU) {
        printf("Menu penuh (maksimal %d).\n", MAKS_MENU);
        return;
    }

    memset(&baru, 0, sizeof(baru));
    baru.id = idMenuBerikutnya(data);

    if (!bacaTeks("Nama menu: ", baru.nama, sizeof(baru.nama))) {
        return;
    }
    if (!bacaInteger("Kategori (1=Minuman, 2=Makanan, 3=Paket): ", 1, 3, &kategori)) {
        return;
    }
    baru.kategori = (KategoriMenu)(kategori - 1);

    if (baru.kategori == KAT_PAKET) {
        if (!bacaInteger("Jumlah menu dalam paket: ", 1, MAKS_ISI_PAKET, &baru.jumlahIsi)) {
            return;
        }
        for (i = 0; i < baru.jumlahIsi; i++) {
            if (!bacaInteger("  ID menu isi paket: ", 1, 999999, &idIsi)) {
                return;
            }
            if (cariIndeksMenu(data, idIsi) < 0) {
                printf("  ID %d tidak ditemukan, ulangi.\n", idIsi);
                i--;
                continue;
            }
            baru.isiPaket[i] = idIsi;
        }
    }

    if (!bacaInteger("Harga (Rp): ", 0, 10000000, &baru.harga)) {
        return;
    }
    if (!bacaInteger("Stok: ", 0, 9999, &baru.stok)) {
        return;
    }

    data->menu[data->jumlahMenu] = baru;
    data->jumlahMenu++;
    printf("Menu \"%s\" ditambahkan dengan ID %d.\n", baru.nama, baru.id);

    if (baru.kategori == KAT_PAKET) {
        printf("Harga normal seluruh isi paket: Rp %d\n",
               hitungHargaPaket(data, baru.id));
    }
}

void ubahMenu(DataKafe *data)
{
    int id;
    int indeks;
    int pilihan;

    if (data == NULL) {
        return;
    }
    if (data->jumlahMenu == 0) {
        printf("Belum ada menu.\n");
        return;
    }

    tampilDaftarMenu(data);
    if (!bacaInteger("ID menu yang diubah: ", 1, 999999, &id)) {
        return;
    }
    indeks = cariIndeksMenu(data, id);
    if (indeks < 0) {
        printf("Menu dengan ID %d tidak ditemukan.\n", id);
        return;
    }

    if (!bacaInteger("Ubah apa? (1=Harga, 2=Stok): ", 1, 2, &pilihan)) {
        return;
    }
    if (pilihan == 1) {
        if (bacaInteger("Harga baru (Rp): ", 0, 10000000, &data->menu[indeks].harga)) {
            printf("Harga diperbarui.\n");
        }
    } else {
        if (bacaInteger("Stok baru: ", 0, 9999, &data->menu[indeks].stok)) {
            printf("Stok diperbarui.\n");
        }
    }
}

void hapusMenu(DataKafe *data)
{
    int id;
    int indeks;
    int yakin;
    int i;

    if (data == NULL) {
        return;
    }
    if (data->jumlahMenu == 0) {
        printf("Belum ada menu.\n");
        return;
    }

    tampilDaftarMenu(data);
    if (!bacaInteger("ID menu yang dihapus: ", 1, 999999, &id)) {
        return;
    }
    indeks = cariIndeksMenu(data, id);
    if (indeks < 0) {
        printf("Menu dengan ID %d tidak ditemukan.\n", id);
        return;
    }
    if (menuMasihDipakai(data, id)) {
        printf("Menu tidak bisa dihapus: sudah ada di pesanan atau paket lain.\n");
        return;
    }
    if (!bacaInteger("Yakin hapus? (1=Ya, 0=Batal): ", 0, 1, &yakin) || !yakin) {
        printf("Dibatalkan.\n");
        return;
    }

    for (i = indeks; i < data->jumlahMenu - 1; i++) {
        data->menu[i] = data->menu[i + 1];
    }
    data->jumlahMenu--;
    printf("Menu dihapus.\n");
}

void menuKelolaMenu(DataKafe *data)
{
    int pilihan;

    if (data == NULL) {
        return;
    }

    do {
        printf("\n--- Kelola Menu ---\n");
        printf("1. Lihat daftar menu\n");
        printf("2. Tambah menu\n");
        printf("3. Ubah harga atau stok\n");
        printf("4. Hapus menu\n");
        printf("0. Kembali\n");
        if (!bacaInteger("Pilih: ", 0, 4, &pilihan)) {
            return;
        }

        switch (pilihan) {
        case 1:
            tampilDaftarMenu(data);
            break;
        case 2:
            tambahMenu(data);
            break;
        case 3:
            ubahMenu(data);
            break;
        case 4:
            hapusMenu(data);
            break;
        default:
            break;
        }
    } while (pilihan != 0);
}

/*
 * fitur2.c - kelola pelanggan: tampil, tambah, ubah, hapus.
 */
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "data.h"

#define MIN_DIGIT_TELEPON 8

/* Index pelanggan dengan ID tertentu, -1 jika tidak ada. */
static int cariIndeksPelanggan(const DataKafe *data, int id)
{
    int i;

    for (i = 0; i < data->jumlahPelanggan; i++) {
        if (data->pelanggan[i].id == id) {
            return i;
        }
    }
    return -1;
}

/* ID baru = ID terbesar saat ini + 1, jadi tidak pernah bentrok. */
static int idPelangganBerikutnya(const DataKafe *data)
{
    int i;
    int terbesar = 0;

    for (i = 0; i < data->jumlahPelanggan; i++) {
        if (data->pelanggan[i].id > terbesar) {
            terbesar = data->pelanggan[i].id;
        }
    }
    return terbesar + 1;
}

/* Valid: angka saja (boleh diawali +), minimal 8 digit, muat di buffer. */
static int teleponValid(const char *telepon)
{
    const char *p = telepon;
    int digit = 0;

    if (*p == '+') {
        p++;
    }
    for (; *p != '\0'; p++) {
        if (!isdigit((unsigned char)*p)) {
            return 0;
        }
        digit++;
    }
    return digit >= MIN_DIGIT_TELEPON && strlen(telepon) < MAKS_TELEPON;
}

/* Minta nomor telepon sampai valid. Return 1 jika berhasil, 0 jika EOF. */
static int bacaTelepon(const char *prompt, char *hasil, size_t ukuran)
{
    char buf[MAKS_TELEPON];

    for (;;) {
        if (!bacaTeks(prompt, buf, sizeof(buf))) {
            return 0;
        }
        if (teleponValid(buf)) {
            strncpy(hasil, buf, ukuran - 1);
            hasil[ukuran - 1] = '\0';
            return 1;
        }
        printf("Nomor telepon tidak valid (angka saja, minimal %d digit, maksimal %d karakter).\n",
               MIN_DIGIT_TELEPON, MAKS_TELEPON - 1);
    }
}

/* 1 jika pelanggan id punya pesanan. */
static int pelangganMasihDipakai(const DataKafe *data, int id)
{
    int i;

    for (i = 0; i < data->jumlahPesanan; i++) {
        if (data->pesanan[i].idPelanggan == id) {
            return 1;
        }
    }
    return 0;
}

static void tampilDaftarPelanggan(const DataKafe *data)
{
    int i;

    if (data->jumlahPelanggan == 0) {
        printf("Belum ada pelanggan.\n");
        return;
    }
    printf("\n%-4s %-24s %-16s\n", "ID", "Nama", "Telepon");
    for (i = 0; i < data->jumlahPelanggan; i++) {
        const Pelanggan *p = &data->pelanggan[i];

        printf("%-4d %-24s %-16s\n", p->id, p->nama, p->telepon);
    }
}

static void tambahPelanggan(DataKafe *data)
{
    Pelanggan baru;

    if (data->jumlahPelanggan >= MAKS_PELANGGAN) {
        printf("Pelanggan penuh (maksimal %d).\n", MAKS_PELANGGAN);
        return;
    }

    memset(&baru, 0, sizeof(baru));
    baru.id = idPelangganBerikutnya(data);

    if (!bacaTeks("Nama pelanggan: ", baru.nama, sizeof(baru.nama))) {
        return;
    }
    if (!bacaTelepon("Nomor telepon: ", baru.telepon, sizeof(baru.telepon))) {
        return;
    }

    data->pelanggan[data->jumlahPelanggan] = baru;
    data->jumlahPelanggan++;
    printf("Pelanggan \"%s\" ditambahkan dengan ID %d.\n", baru.nama, baru.id);
}

static void ubahPelanggan(DataKafe *data)
{
    int id;
    int indeks;
    int pilihan;
    Pelanggan *p;

    if (data->jumlahPelanggan == 0) {
        printf("Belum ada pelanggan.\n");
        return;
    }

    tampilDaftarPelanggan(data);
    if (!bacaInteger("ID pelanggan yang diubah: ", 1, 999999, &id)) {
        return;
    }
    indeks = cariIndeksPelanggan(data, id);
    if (indeks < 0) {
        printf("Pelanggan dengan ID %d tidak ditemukan.\n", id);
        return;
    }
    p = &data->pelanggan[indeks];

    if (!bacaInteger("Ubah apa? (1=Nama, 2=Telepon): ", 1, 2, &pilihan)) {
        return;
    }
    if (pilihan == 1) {
        if (bacaTeks("Nama baru: ", p->nama, sizeof(p->nama))) {
            printf("Nama diperbarui.\n");
        }
    } else {
        if (bacaTelepon("Telepon baru: ", p->telepon, sizeof(p->telepon))) {
            printf("Telepon diperbarui.\n");
        }
    }
}

static void hapusPelanggan(DataKafe *data)
{
    int id;
    int indeks;
    int yakin;
    int i;

    if (data->jumlahPelanggan == 0) {
        printf("Belum ada pelanggan.\n");
        return;
    }

    tampilDaftarPelanggan(data);
    if (!bacaInteger("ID pelanggan yang dihapus: ", 1, 999999, &id)) {
        return;
    }
    indeks = cariIndeksPelanggan(data, id);
    if (indeks < 0) {
        printf("Pelanggan dengan ID %d tidak ditemukan.\n", id);
        return;
    }
    if (pelangganMasihDipakai(data, id)) {
        printf("Pelanggan tidak bisa dihapus: sudah punya pesanan.\n");
        return;
    }
    if (!bacaInteger("Yakin hapus? (1=Ya, 0=Batal): ", 0, 1, &yakin) || !yakin) {
        printf("Dibatalkan.\n");
        return;
    }

    for (i = indeks; i < data->jumlahPelanggan - 1; i++) {
        data->pelanggan[i] = data->pelanggan[i + 1];
    }
    data->jumlahPelanggan--;
    printf("Pelanggan dihapus.\n");
}

void menuKelolaPelanggan(DataKafe *data)
{
    int pilihan;

    if (data == NULL) {
        return;
    }

    do {
        printf("\n--- Kelola Pelanggan ---\n");
        printf("1. Lihat daftar pelanggan\n");
        printf("2. Tambah pelanggan\n");
        printf("3. Ubah nama atau telepon\n");
        printf("4. Hapus pelanggan\n");
        printf("0. Kembali\n");
        if (!bacaInteger("Pilih: ", 0, 4, &pilihan)) {
            return;
        }

        switch (pilihan) {
        case 1:
            tampilDaftarPelanggan(data);
            break;
        case 2:
            tambahPelanggan(data);
            break;
        case 3:
            ubahPelanggan(data);
            break;
        case 4:
            hapusPelanggan(data);
            break;
        default:
            break;
        }
    } while (pilihan != 0);
}

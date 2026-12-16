/*
 * file.c - baca dan simpan data kafe ke file CSV.
 *
 * Format file (baris pertama adalah header, dilewati saat dibaca):
 *   menu.csv      : id,nama,kategori,harga,stok,jumlahIsi,isiPaket
 *                   isiPaket = ID dipisah titik koma, kosong jika bukan paket
 *   pelanggan.csv : id,nama,telepon
 *   pesanan.csv   : id,idPelanggan,total,status,jumlahItem,item
 *                   item = idMenu:jumlah dipisah titik koma
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "data.h"

#define MAKS_BARIS   512
#define MAKS_KOLOM   8
#define NILAI_BESAR  2000000000

/* Baca satu baris tanpa karakter newline.
 * Return 1 jika berhasil, 0 jika EOF, -1 jika baris terlalu panjang. */
static int bacaBaris(FILE *f, char *buf, size_t ukuran)
{
    size_t panjang;
    int c;

    if (fgets(buf, (int)ukuran, f) == NULL) {
        return 0;
    }
    panjang = strlen(buf);
    if (panjang > 0 && buf[panjang - 1] == '\n') {
        buf[--panjang] = '\0';
    } else if (!feof(f)) {
        while ((c = fgetc(f)) != '\n' && c != EOF) {
        }
        return -1;
    }
    if (panjang > 0 && buf[panjang - 1] == '\r') {
        buf[panjang - 1] = '\0';
    }
    return 1;
}

/* Pecah baris di tempat menurut pemisah. Kolom kosong tetap dihitung.
 * Return jumlah kolom, atau -1 jika lebih dari maks. */
static int pecah(char *baris, char pemisah, char *kolom[], int maks)
{
    int n = 0;
    char *p = baris;
    char *sep;

    for (;;) {
        if (n >= maks) {
            return -1;
        }
        kolom[n++] = p;
        sep = strchr(p, pemisah);
        if (sep == NULL) {
            break;
        }
        *sep = '\0';
        p = sep + 1;
    }
    return n;
}

/* Ubah teks menjadi int dalam rentang [min, max]. Return 1 jika valid. */
static int keInt(const char *s, long min, long max, int *hasil)
{
    char *akhir;
    long nilai;

    if (s == NULL || *s == '\0') {
        return 0;
    }
    errno = 0;
    nilai = strtol(s, &akhir, 10);
    if (*akhir != '\0' || errno == ERANGE || nilai < min || nilai > max) {
        return 0;
    }
    *hasil = (int)nilai;
    return 1;
}

/* Buka file untuk dibaca dan buang baris header.
 * Return 0 jika siap, 1 jika file belum ada, -1 jika gagal dibuka. */
static int bukaBaca(const char *nama, FILE **f)
{
    char buf[MAKS_BARIS];

    *f = fopen(nama, "r");
    if (*f == NULL) {
        return (errno == ENOENT) ? 1 : -1;
    }
    bacaBaris(*f, buf, sizeof(buf)); /* header */
    return 0;
}

/* ---------- menu ---------- */

static int parseMenu(char *baris, Menu *m)
{
    char *kol[MAKS_KOLOM];
    char *isi[MAKS_ISI_PAKET + 1];
    int n;
    int kategori;
    int i;
    int banyakIsi;

    memset(m, 0, sizeof(*m));
    if (pecah(baris, ',', kol, MAKS_KOLOM) != 7) {
        return 0;
    }
    if (!keInt(kol[0], 1, NILAI_BESAR, &m->id)
        || kol[1][0] == '\0' || strlen(kol[1]) >= MAKS_NAMA
        || !keInt(kol[2], 0, 2, &kategori)
        || !keInt(kol[3], 0, NILAI_BESAR, &m->harga)
        || !keInt(kol[4], 0, NILAI_BESAR, &m->stok)
        || !keInt(kol[5], 0, MAKS_ISI_PAKET, &m->jumlahIsi)) {
        return 0;
    }
    strcpy(m->nama, kol[1]);
    m->kategori = (KategoriMenu)kategori;

    if (m->kategori != KAT_PAKET) {
        return m->jumlahIsi == 0 && kol[6][0] == '\0';
    }
    if (m->jumlahIsi == 0 || kol[6][0] == '\0') {
        return 0;
    }
    banyakIsi = pecah(kol[6], ';', isi, MAKS_ISI_PAKET + 1);
    if (banyakIsi != m->jumlahIsi) {
        return 0;
    }
    n = banyakIsi;
    for (i = 0; i < n; i++) {
        if (!keInt(isi[i], 1, NILAI_BESAR, &m->isiPaket[i])) {
            return 0;
        }
    }
    return 1;
}

static int idMenuSudahAda(const DataKafe *data, int id)
{
    int i;

    for (i = 0; i < data->jumlahMenu; i++) {
        if (data->menu[i].id == id) {
            return 1;
        }
    }
    return 0;
}

static int muatMenu(DataKafe *data)
{
    FILE *f;
    char baris[MAKS_BARIS];
    Menu m;
    int status;
    int rusak = 0;
    int hasil;

    status = bukaBaca(FILE_MENU, &f);
    if (status != 0) {
        return status < 0;
    }
    while ((hasil = bacaBaris(f, baris, sizeof(baris))) != 0) {
        if (hasil < 0) {
            rusak = 1;
            continue;
        }
        if (baris[0] == '\0') {
            continue;
        }
        if (!parseMenu(baris, &m) || idMenuSudahAda(data, m.id)
            || data->jumlahMenu >= MAKS_MENU) {
            rusak = 1;
            continue;
        }
        data->menu[data->jumlahMenu++] = m;
    }
    fclose(f);
    return rusak;
}

static int simpanMenu(const DataKafe *data)
{
    FILE *f = fopen(FILE_MENU, "w");
    int i;
    int j;

    if (f == NULL) {
        return 1;
    }
    fprintf(f, "id,nama,kategori,harga,stok,jumlahIsi,isiPaket\n");
    for (i = 0; i < data->jumlahMenu; i++) {
        const Menu *m = &data->menu[i];

        fprintf(f, "%d,%s,%d,%d,%d,%d,", m->id, m->nama, (int)m->kategori,
                m->harga, m->stok, m->jumlahIsi);
        for (j = 0; j < m->jumlahIsi; j++) {
            fprintf(f, "%s%d", (j > 0) ? ";" : "", m->isiPaket[j]);
        }
        fprintf(f, "\n");
    }
    if (ferror(f)) {
        fclose(f);
        return 1;
    }
    return fclose(f) != 0;
}

/* ---------- pelanggan ---------- */

static int parsePelanggan(char *baris, Pelanggan *p)
{
    char *kol[MAKS_KOLOM];

    memset(p, 0, sizeof(*p));
    if (pecah(baris, ',', kol, MAKS_KOLOM) != 3) {
        return 0;
    }
    if (!keInt(kol[0], 1, NILAI_BESAR, &p->id)
        || kol[1][0] == '\0' || strlen(kol[1]) >= MAKS_NAMA
        || kol[2][0] == '\0' || strlen(kol[2]) >= MAKS_TELEPON) {
        return 0;
    }
    strcpy(p->nama, kol[1]);
    strcpy(p->telepon, kol[2]);
    return 1;
}

static int idPelangganSudahAda(const DataKafe *data, int id)
{
    int i;

    for (i = 0; i < data->jumlahPelanggan; i++) {
        if (data->pelanggan[i].id == id) {
            return 1;
        }
    }
    return 0;
}

static int muatPelanggan(DataKafe *data)
{
    FILE *f;
    char baris[MAKS_BARIS];
    Pelanggan p;
    int status;
    int rusak = 0;
    int hasil;

    status = bukaBaca(FILE_PELANGGAN, &f);
    if (status != 0) {
        return status < 0;
    }
    while ((hasil = bacaBaris(f, baris, sizeof(baris))) != 0) {
        if (hasil < 0) {
            rusak = 1;
            continue;
        }
        if (baris[0] == '\0') {
            continue;
        }
        if (!parsePelanggan(baris, &p) || idPelangganSudahAda(data, p.id)
            || data->jumlahPelanggan >= MAKS_PELANGGAN) {
            rusak = 1;
            continue;
        }
        data->pelanggan[data->jumlahPelanggan++] = p;
    }
    fclose(f);
    return rusak;
}

static int simpanPelanggan(const DataKafe *data)
{
    FILE *f = fopen(FILE_PELANGGAN, "w");
    int i;

    if (f == NULL) {
        return 1;
    }
    fprintf(f, "id,nama,telepon\n");
    for (i = 0; i < data->jumlahPelanggan; i++) {
        const Pelanggan *p = &data->pelanggan[i];

        fprintf(f, "%d,%s,%s\n", p->id, p->nama, p->telepon);
    }
    if (ferror(f)) {
        fclose(f);
        return 1;
    }
    return fclose(f) != 0;
}

/* ---------- pesanan ---------- */

static int parsePesanan(char *baris, Pesanan *p)
{
    char *kol[MAKS_KOLOM];
    char *item[MAKS_ITEM + 1];
    char *bagian[3];
    int status;
    int banyak;
    int i;

    memset(p, 0, sizeof(*p));
    if (pecah(baris, ',', kol, MAKS_KOLOM) != 6) {
        return 0;
    }
    if (!keInt(kol[0], 1, NILAI_BESAR, &p->id)
        || !keInt(kol[1], 1, NILAI_BESAR, &p->idPelanggan)
        || !keInt(kol[2], 0, NILAI_BESAR, &p->total)
        || !keInt(kol[3], 0, 2, &status)
        || !keInt(kol[4], 1, MAKS_ITEM, &p->jumlahItem)) {
        return 0;
    }
    p->status = (StatusPesanan)status;

    banyak = pecah(kol[5], ';', item, MAKS_ITEM + 1);
    if (banyak != p->jumlahItem) {
        return 0;
    }
    for (i = 0; i < banyak; i++) {
        if (pecah(item[i], ':', bagian, 3) != 2
            || !keInt(bagian[0], 1, NILAI_BESAR, &p->item[i].idMenu)
            || !keInt(bagian[1], 1, NILAI_BESAR, &p->item[i].jumlah)) {
            return 0;
        }
    }
    return 1;
}

static int idPesananSudahAda(const DataKafe *data, int id)
{
    int i;

    for (i = 0; i < data->jumlahPesanan; i++) {
        if (data->pesanan[i].id == id) {
            return 1;
        }
    }
    return 0;
}

static int muatPesanan(DataKafe *data)
{
    FILE *f;
    char baris[MAKS_BARIS];
    Pesanan p;
    int status;
    int rusak = 0;
    int hasil;

    status = bukaBaca(FILE_PESANAN, &f);
    if (status != 0) {
        return status < 0;
    }
    while ((hasil = bacaBaris(f, baris, sizeof(baris))) != 0) {
        if (hasil < 0) {
            rusak = 1;
            continue;
        }
        if (baris[0] == '\0') {
            continue;
        }
        if (!parsePesanan(baris, &p) || idPesananSudahAda(data, p.id)
            || data->jumlahPesanan >= MAKS_PESANAN) {
            rusak = 1;
            continue;
        }
        data->pesanan[data->jumlahPesanan++] = p;
    }
    fclose(f);
    return rusak;
}

static int simpanPesanan(const DataKafe *data)
{
    FILE *f = fopen(FILE_PESANAN, "w");
    int i;
    int j;

    if (f == NULL) {
        return 1;
    }
    fprintf(f, "id,idPelanggan,total,status,jumlahItem,item\n");
    for (i = 0; i < data->jumlahPesanan; i++) {
        const Pesanan *p = &data->pesanan[i];

        fprintf(f, "%d,%d,%d,%d,%d,", p->id, p->idPelanggan, p->total,
                (int)p->status, p->jumlahItem);
        for (j = 0; j < p->jumlahItem; j++) {
            fprintf(f, "%s%d:%d", (j > 0) ? ";" : "",
                    p->item[j].idMenu, p->item[j].jumlah);
        }
        fprintf(f, "\n");
    }
    if (ferror(f)) {
        fclose(f);
        return 1;
    }
    return fclose(f) != 0;
}

/* ---------- fungsi publik ---------- */

int muatData(DataKafe *data)
{
    int rusak = 0;

    if (data == NULL) {
        return 1;
    }
    memset(data, 0, sizeof(*data));

    rusak |= muatMenu(data);
    rusak |= muatPelanggan(data);
    rusak |= muatPesanan(data);
    return rusak;
}

int simpanData(const DataKafe *data)
{
    int gagal = 0;

    if (data == NULL) {
        return 1;
    }
    gagal |= simpanMenu(data);
    gagal |= simpanPelanggan(data);
    gagal |= simpanPesanan(data);
    return gagal;
}

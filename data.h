/*
 * data.h - definisi data dan deklarasi fungsi Sistem Kafe.
 * Perubahan pada file ini dilakukan lewat Opal supaya tidak bentrok.
 */
#ifndef DATA_H
#define DATA_H

#include <stddef.h>

/* ---------- Batas ukuran (sesuai proposal) ---------- */
#define MAKS_MENU       100
#define MAKS_PELANGGAN  100
#define MAKS_PESANAN    500
#define MAKS_ITEM       10   /* jenis menu dalam satu pesanan */
#define MAKS_ISI_PAKET  5    /* menu yang menyusun satu paket */
#define MAKS_NAMA       50
#define MAKS_TELEPON    16

/* ---------- Nama file data ---------- */
#define FILE_MENU       "menu.csv"
#define FILE_PELANGGAN  "pelanggan.csv"
#define FILE_PESANAN    "pesanan.csv"

/* ---------- Enum ---------- */
typedef enum {
    KAT_MINUMAN = 0,
    KAT_MAKANAN = 1,
    KAT_PAKET   = 2
} KategoriMenu;

typedef enum {
    STATUS_MENUNGGU = 0,
    STATUS_DIBUAT   = 1,
    STATUS_SELESAI  = 2
} StatusPesanan;

/* ---------- Struct ---------- */
typedef struct {
    int id;
    char nama[MAKS_NAMA];
    KategoriMenu kategori;
    int harga;                    /* rupiah */
    int stok;
    int jumlahIsi;                /* hanya dipakai kategori paket */
    int isiPaket[MAKS_ISI_PAKET]; /* ID menu penyusun paket */
} Menu;

typedef struct {
    int id;
    char nama[MAKS_NAMA];
    char telepon[MAKS_TELEPON];
} Pelanggan;

typedef struct {
    int idMenu;
    int jumlah;
} ItemPesanan;

typedef struct {
    int id;
    int idPelanggan;
    ItemPesanan item[MAKS_ITEM];
    int jumlahItem;
    int total;                    /* rupiah */
    StatusPesanan status;
} Pesanan;

/* Seluruh data program, dikirim antar fungsi lewat satu pointer. */
typedef struct {
    Menu menu[MAKS_MENU];
    int jumlahMenu;
    Pelanggan pelanggan[MAKS_PELANGGAN];
    int jumlahPelanggan;
    Pesanan pesanan[MAKS_PESANAN];
    int jumlahPesanan;
} DataKafe;

/* ---------- main.c (Opal): input dan menu utama ---------- */
/* Baca bilangan bulat dalam rentang [min, max]; ulangi sampai valid.
 * Return 1 jika berhasil, 0 jika input berakhir (EOF) atau hasil NULL. */
int  bacaInteger(const char *prompt, int min, int max, int *hasil);
/* Baca teks satu baris: tidak kosong, tanpa koma, muat di ukuran buffer.
 * Return 1 jika berhasil, 0 jika EOF atau parameter NULL. */
int  bacaTeks(const char *prompt, char *hasil, size_t ukuran);
void tampilMenuUtama(void);

/* ---------- fitur1.c (Opal): kelola menu ---------- */
void menuKelolaMenu(DataKafe *data);
void tampilDaftarMenu(const DataKafe *data);
void tambahMenu(DataKafe *data);
void ubahMenu(DataKafe *data);
void hapusMenu(DataKafe *data);
/* Index menu dengan ID tertentu, -1 jika tidak ada. */
int  cariIndeksMenu(const DataKafe *data, int id);

/* ---------- file.c (Jonathan): baca/simpan CSV ---------- */
/* Return 0 jika sukses (file belum ada = data kosong, bukan error),
 * nonzero jika ada file rusak. */
int  muatData(DataKafe *data);
int  simpanData(const DataKafe *data);

/* ---------- fitur2.c (Jonathan): kelola pelanggan ---------- */
void menuKelolaPelanggan(DataKafe *data);

/* ---------- fitur3.c, fitur4.c (Martin): pesanan ---------- */
void buatPesanan(DataKafe *data);
void ubahStatusPesanan(DataKafe *data);
/* Rekursif: harga normal menu; untuk paket = jumlah harga seluruh isinya. */
int  hitungHargaPaket(const DataKafe *data, int idMenu);

/* ---------- fitur5.c, fitur6.c (Ipal): cari, urut, laporan ---------- */
void menuCariUrutMenu(DataKafe *data);
void tampilLaporanPenjualan(const DataKafe *data);

#endif

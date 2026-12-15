# Kesepakatan Tim: Sistem Kafe

Perubahan `data.h` dan `main.c` lewat Opal. Satu file satu pemilik.

## Struct dan enum (lihat `data.h`)

| Entitas | Isi struct | Terhubung ke |
|---|---|---|
| Menu | id, nama, kategori, harga, stok, jumlahIsi, isiPaket[5] | Pesanan (lewat idMenu); paket berisi ID menu lain |
| Pelanggan | id, nama, telepon | Pesanan (lewat idPelanggan) |
| Pesanan | id, idPelanggan, item[10] (idMenu + jumlah), jumlahItem, total, status | Pelanggan dan Menu |

Enum: `KategoriMenu` (minuman, makanan, paket), `StatusPesanan` (menunggu, dibuat, selesai).
Semua data dibawa satu struct `DataKafe`, dikirim sebagai pointer. Cek NULL di awal setiap fungsi.

## Format CSV (baris pertama = header, tanpa koma di dalam teks)

```
menu.csv       : id,nama,kategori,harga,stok,isi
                 3,Paket Hemat,2,30000,5,1;2        (isi = ID menu dipisah titik koma, kosong jika bukan paket)
pelanggan.csv  : id,nama,telepon
pesanan.csv    : id,idPelanggan,status,total,item
                 1,2,0,48000,1:2;3:1                 (item = idMenu:jumlah dipisah titik koma)
```

kategori: 0 minuman, 1 makanan, 2 paket. status: 0 menunggu, 1 dibuat, 2 selesai.
`bacaTeks` sudah menolak koma, jadi CSV aman.

## Daftar fungsi

| No | Fungsi | Pemilik | Tugas |
|---|---|---|---|
| 1 | `bacaInteger` | Opal | Baca angka dalam rentang, ulangi jika tidak valid |
| 2 | `bacaTeks` | Opal | Baca teks, tolak kosong, koma, dan terlalu panjang |
| 3 | `menuKelolaMenu` (+ `tambahMenu`, `ubahMenu`, `hapusMenu`, `tampilDaftarMenu`, `cariIndeksMenu`) | Opal | Submenu kelola menu |
| 4 | `muatData` | Jonathan | Baca tiga CSV, tangani file tidak ada, kosong, rusak |
| 5 | `simpanData` | Jonathan | Tulis tiga CSV |
| 6 | `menuKelolaPelanggan` | Jonathan | Tambah, ubah, lihat pelanggan |
| 7 | `buatPesanan` | Martin | Pilih menu, hitung total, kurangi stok |
| 8 | `ubahStatusPesanan` | Martin | Menunggu, dibuat, selesai |
| 9 | `hitungHargaPaket` | Martin | Rekursif: harga normal menu atau jumlah isi paket |
| 10 | `menuCariUrutMenu` | Ipal | Sequential/binary search, bubble/selection sort |
| 11 | `tampilLaporanPenjualan` | Ipal | Rekap penjualan (array 2D, loop bersarang) |

Boleh menambah fungsi pembantu `static` di file sendiri. Nama dan parameter fungsi di tabel jangan diubah tanpa kabar ke Opal.

## Cara mulai menulis bagianmu

Belum ada file kerangka. Buat file `.c` milikmu sendiri, tulis `#include <stdio.h>` dan `#include "data.h"`, lalu isi fungsi dengan **nama dan parameter persis seperti di `data.h`**. Cek file sendiri tanpa menjalankan: `gcc -Wall -Wextra -c namafile.c`. Program utuh baru bisa dijalankan setelah semua file ada.

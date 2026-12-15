# Sistem Kafe

Proyek UAS Dasar Pemrograman. Aplikasi konsol berbahasa C untuk kasir dan pengelola kafe: kelola menu dan pelanggan, buat pesanan, cari dan urutkan menu, serta laporan penjualan.

## Anggota

| Nama | Bagian | File |
|---|---|---|
| Opal | Menu utama, validasi input, kelola menu | `main.c`, `data.h`, `fitur1.c` |
| Jonathan | Baca/simpan CSV, kelola pelanggan | `file.c`, `fitur2.c` |
| Martin | Buat pesanan, ubah status, rekursi | `fitur3.c`, `fitur4.c` |
| Ipal | Cari dan urutkan menu, laporan penjualan | `fitur5.c`, `fitur6.c` |

## Alur kerja

```bash
git pull
gcc -Wall -Wextra *.c -o app
git add <file-kamu>
git commit -m "Pesan singkat"
git pull
git push
```

Satu file satu pemilik. Detail struct, format CSV, dan daftar fungsi ada di `KESEPAKATAN.md`. Contoh file data disimpan di `data/`.

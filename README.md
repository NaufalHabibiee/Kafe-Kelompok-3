# Sistem Kafe

Proyek UAS Dasar Pemrograman. Aplikasi konsol berbahasa C.

## Anggota

| Nama | Bagian | File |
|---|---|---|
| Opal (ketua) | Menu utama, validasi input, kelola menu | `main.c`, `data.h`, `fitur1.c` |
| Jonathan | File CSV, kelola pelanggan | `file.c`, `fitur2.c` |
| Martin | Buat pesanan, ubah status, rekursi | `fitur3.c`, `fitur4.c` |
| Ipal | Cari/urutkan menu, laporan penjualan | `fitur5.c`, `fitur6.c` |

## Alur kerja

```bash
git pull --no-rebase
gcc -Wall -Wextra *.c -o app
git add <file-kamu>
git commit -m "Pesan singkat"
git pull --no-rebase
git push
```

Satu file satu pemilik. Contoh file data disimpan di `data/`.

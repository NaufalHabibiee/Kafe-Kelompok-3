# Sistem Kafe

Proyek UAS Dasar Pemrograman. Aplikasi konsol berbahasa C.

## Anggota

| Nama | Bagian | File |
|---|---|---|
| Opal (ketua) | Menu utama, validasi input, kelola menu | `main.c`, `data.h`, `kelola_menu.c` |
| Jonathan | File CSV, kelola pelanggan | `file_csv.c`, `pelanggan.c` |
| Martin | Buat pesanan, ubah status, rekursi | `pesanan.c`, `status.c` |
| Ipal | Cari/urutkan menu, laporan penjualan | `cari_urut.c`, `laporan.c` |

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

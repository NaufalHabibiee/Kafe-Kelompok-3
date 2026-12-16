# Sistem Kafe

Tugas UAS Dasar Pemrograman kelompok 3. Program kasir kafe sederhana pakai bahasa C, jalan di terminal. Bisa buat atur menu, data pelanggan, pesanan, cari/urutkan menu, sama lihat laporan penjualan.

## Pembagian

- Opal: menu utama, cek inputan, kelola menu (main.c, data.h, fitur1.c)
- Jonathan: simpan/baca file CSV dan pelanggan (file.c, fitur2.c)
- Martin: buat pesanan sama ubah statusnya, termasuk yang rekursif (fitur3.c, fitur4.c)
- Ipal: cari, urutkan menu, dan laporan (fitur5.c, fitur6.c)

## Cara jalanin

```
gcc -Wall -Wextra *.c -o app
./app
```

Data baru kesimpan ke file CSV waktu pilih menu 0 (simpan dan keluar), jadi jangan langsung ditutup.

## Kalau mau ngerjain

```
git pull
git add namafile.c
git commit -m "isi perubahannya"
git pull
git push
```

Kerjain file masing-masing aja biar ga bentrok. Format CSV sama daftar fungsinya ada di KESEPAKATAN.md.

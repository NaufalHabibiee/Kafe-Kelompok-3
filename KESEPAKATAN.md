# Kesepakatan kelompok

Kalau mau ubah data.h atau main.c bilang ke Opal dulu. File yang lain dipegang masing-masing.

## Data yang dipakai (ada di data.h)

- Menu: id, nama, kategori, harga, stok. Kalau paket ada jumlahIsi sama isiPaket (maksimal 5).
- Pelanggan: id, nama, telepon.
- Pesanan: id, idPelanggan, item (maksimal 10, isinya idMenu sama jumlah), jumlahItem, total, status.

Kategori: 0 minuman, 1 makanan, 2 paket.
Status: 0 menunggu, 1 dibuat, 2 selesai.

Semua data dimasukin ke satu struct namanya DataKafe, dikirim ke fungsi pakai pointer. Di awal fungsi cek dulu pointernya NULL atau engga.

## Format CSV

Baris pertama judul kolom. Teks ga boleh ada komanya (sudah ditolak di bacaTeks).

```
menu.csv
id,nama,kategori,harga,stok,jumlahIsi,isiPaket
3,Paket Hemat,2,30000,5,2,1;2

pelanggan.csv
id,nama,telepon

pesanan.csv
id,idPelanggan,total,status,jumlahItem,item
1,2,48000,0,2,1:2;3:1
```

isiPaket itu ID menu dipisah titik koma. Di pesanan, 1:2 artinya menu ID 1 sebanyak 2.

## Fungsi per orang

Opal
- bacaInteger: baca angka, diulang kalau salah
- bacaTeks: baca teks, ga boleh kosong, ada koma, atau kepanjangan
- menuKelolaMenu: lihat, tambah, ubah, hapus menu

Jonathan
- muatData dan simpanData: baca dan tulis CSV
- menuKelolaPelanggan: lihat, tambah, ubah, hapus pelanggan

Martin
- buatPesanan: pilih menu, hitung total, stok berkurang
- ubahStatusPesanan: dari menunggu ke dibuat lalu selesai
- hitungHargaPaket: harga normal isi paket, pakai rekursi

Ipal
- menuCariUrutMenu: cari menu (ID/nama) dan urutkan pakai bubble sort
- tampilLaporanPenjualan: rekap penjualan

Boleh nambah fungsi static sendiri di file masing-masing. Nama sama parameter fungsi di atas jangan diganti tanpa bilang.

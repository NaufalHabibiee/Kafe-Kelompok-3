# Test Case Fitur 1: Kelola Menu (Opal)

Dijalankan dengan `gcc -Wall -Wextra *.c -o app` lalu `./app` (macOS). Setiap kasus dimulai dari data kosong.

| No | Fitur | Jenis | Input | Expected | Actual |
|---|---|---|---|---|---|
| 1 | Tambah menu | Normal | Kopi Susu, Minuman, 18000, stok 20 | Menu tersimpan dengan ID 1 | Sesuai: `Menu "Kopi Susu" ditambahkan dengan ID 1.` |
| 2 | Tambah menu | Batas | Teh, Minuman, harga 0, stok 0 | Diterima karena 0 masih dalam rentang | Sesuai: menu "Teh" ditambahkan |
| 3 | Tambah menu | Tidak valid | Harga `abc`, lalu `-5`, lalu `18000` | Dua input pertama ditolak, program meminta ulang | Sesuai: "Masukkan angka saja." lalu "Angka harus antara 0 dan 10000000.", input ketiga diterima |
| 4 | Tambah menu | Tidak valid | Nama `Kopi, Susu` lalu `Kopi Susu` | Nama berkoma ditolak agar CSV tidak rusak | Sesuai: "Tidak boleh memakai tanda koma." lalu nama kedua diterima |
| 5 | Tambah paket | Tidak valid | Isi paket ID 99 (tidak ada), lalu ID 1 | ID 99 ditolak, diminta ulang | Sesuai: "ID 99 tidak ditemukan, ulangi.", paket tersimpan dengan isi ID 1 |
| 6 | Ubah menu | Normal | ID 1, ubah harga ke 20000 | Harga menjadi 20000 | Sesuai: daftar menampilkan 20000 |
| 7 | Ubah menu | Batas | ID 1, ubah stok ke 10000, lalu 9999 | 10000 ditolak (maks 9999), 9999 diterima | Sesuai: "Angka harus antara 0 dan 9999." lalu stok menjadi 9999 |
| 8 | Ubah menu | Tidak valid | ID 99 (tidak ada) | Pesan menu tidak ditemukan, tidak ada data berubah | Sesuai: "Menu dengan ID 99 tidak ditemukan." |
| 9 | Hapus menu | Normal | ID 1, konfirmasi Ya | Menu terhapus | Sesuai: "Menu dihapus." lalu daftar kosong |
| 10 | Hapus menu | Batas | ID 1, konfirmasi 0 (batal) | Menu tetap ada | Sesuai: "Dibatalkan.", menu masih di daftar |
| 11 | Hapus menu | Tidak valid | Hapus ID 1 yang menjadi isi paket ID 2 | Ditolak agar paket tidak merujuk menu hilang | Sesuai: "Menu tidak bisa dihapus: sudah ada di pesanan atau paket lain." |
| 12 | Lihat daftar | Batas | Lihat daftar saat belum ada menu | Pesan bahwa menu masih kosong | Sesuai: "Belum ada menu." |

Catatan: kasus 5 menampilkan "Harga normal seluruh isi paket: Rp 0" karena `hitungHargaPaket` (Martin) masih berupa kerangka. Uji ulang setelah fungsi itu selesai; nilai yang benar untuk paket berisi Kopi Susu adalah Rp 18000.

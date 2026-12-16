/*
 * fitur4.c - mengubah status pesanan.
 */
#include <stdio.h>
#include "data.h"

static const char *namaStatusPesanan(StatusPesanan status)
{
    switch (status) {
    case STATUS_MENUNGGU:
        return "Menunggu";
    case STATUS_DIBUAT:
        return "Dibuat";
    case STATUS_SELESAI:
        return "Selesai";
    }
    return "Tidak diketahui";
}

void ubahStatusPesanan(DataKafe *data)
{
    int i;
    int idPesanan;
    int indeks = -1;
    int pilihanStatus;
    Pesanan *pesanan;

    if (data == NULL) {
        return;
    }

    if (data->jumlahPesanan == 0) {
        printf("Belum ada pesanan.\n");
        return;
    }

    printf("\n=== Daftar Pesanan ===\n");
    printf("%-5s %-25s %12s %-12s\n",
           "ID", "Pelanggan", "Total", "Status");

    for (i = 0; i < data->jumlahPesanan; i++) {
        int j;
        const char *namaPelanggan = "Tidak ditemukan";

        for (j = 0; j < data->jumlahPelanggan; j++) {
            if (data->pelanggan[j].id == data->pesanan[i].idPelanggan) {
                namaPelanggan = data->pelanggan[j].nama;
                break;
            }
        }

        printf("%-5d %-25s %12d %-12s\n",
               data->pesanan[i].id,
               namaPelanggan,
               data->pesanan[i].total,
               namaStatusPesanan(data->pesanan[i].status));
    }

    if (!bacaInteger("Masukkan ID pesanan yang akan diubah: ",
                     1, 999999, &idPesanan)) {
        return;
    }

    for (i = 0; i < data->jumlahPesanan; i++) {
        if (data->pesanan[i].id == idPesanan) {
            indeks = i;
            break;
        }
    }

    if (indeks < 0) {
        printf("Pesanan dengan ID %d tidak ditemukan.\n", idPesanan);
        return;
    }

    pesanan = &data->pesanan[indeks];

    if (pesanan->status == STATUS_SELESAI) {
        printf("Pesanan ini sudah selesai dan tidak dapat dimajukan lagi.\n");
        return;
    }

    printf("\nStatus saat ini: %s\n", namaStatusPesanan(pesanan->status));
    printf("Pilih status berikutnya:\n");

    if (pesanan->status == STATUS_MENUNGGU) {
        printf("1. Dibuat\n");
        if (!bacaInteger("Pilihan: ", 1, 1, &pilihanStatus)) {
            return;
        }
        pesanan->status = STATUS_DIBUAT;
    } else if (pesanan->status == STATUS_DIBUAT) {
        printf("1. Selesai\n");
        if (!bacaInteger("Pilihan: ", 1, 1, &pilihanStatus)) {
            return;
        }
        pesanan->status = STATUS_SELESAI;
    } else {
        printf("Status pesanan tidak valid.\n");
        return;
    }

    printf("Status pesanan ID %d berhasil diubah menjadi %s.\n",
           pesanan->id, namaStatusPesanan(pesanan->status));
}

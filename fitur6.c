#include "data.h"
#include <stdio.h>
#include <string.h>

static int cariIndeksMenuLokal(const DataKafe *data, int idMenu) {
    for (int i = 0; i < data->jumlahMenu; i++) {
        if (data->menu[i].id == idMenu) {
            return i;
        }
    }
    return -1;
}

void tampilLaporanPenjualan(const DataKafe *data) {
    if (!data) return;

    int totalPesanan = data->jumlahPesanan;
    int pesananMenunggu = 0;
    int pesananDibuat = 0;
    int pesananSelesai = 0;

    long long totalPendapatan = 0;
    long long pendapatanMinuman = 0;
    long long pendapatanMakanan = 0;
    long long pendapatanPaket = 0;

    int terjualPerMenu[MAKS_MENU];
    memset(terjualPerMenu, 0, sizeof(terjualPerMenu));

    /* baris = kategori (minuman, makanan, paket), kolom = status pesanan */
    int rekap[3][3];
    memset(rekap, 0, sizeof(rekap));

    for (int i = 0; i < data->jumlahPesanan; i++) {
        const Pesanan *p = &data->pesanan[i];

        if (p->status == STATUS_MENUNGGU) {
            pesananMenunggu++;
        } else if (p->status == STATUS_DIBUAT) {
            pesananDibuat++;
        } else if (p->status == STATUS_SELESAI) {
            pesananSelesai++;
        }

        /* semua status dihitung, termasuk yang belum selesai */
        totalPendapatan += p->total;

        for (int j = 0; j < p->jumlahItem; j++) {
            int idxMenu = cariIndeksMenuLokal(data, p->item[j].idMenu);
            if (idxMenu >= 0) {
                int qty = p->item[j].jumlah;
                terjualPerMenu[idxMenu] += qty;
                rekap[data->menu[idxMenu].kategori][p->status] += qty;

                long long subtotalItem = (long long)data->menu[idxMenu].harga * qty;
                if (data->menu[idxMenu].kategori == KAT_MINUMAN) {
                    pendapatanMinuman += subtotalItem;
                } else if (data->menu[idxMenu].kategori == KAT_MAKANAN) {
                    pendapatanMakanan += subtotalItem;
                } else if (data->menu[idxMenu].kategori == KAT_PAKET) {
                    pendapatanPaket += subtotalItem;
                }
            }
        }
    }

    printf("\n================ LAPORAN PENJUALAN KAFE ================\n");
    printf("Total Pesanan Masuk : %d\n", totalPesanan);
    printf("  - Menunggu        : %d\n", pesananMenunggu);
    printf("  - Sedang Dibuat   : %d\n", pesananDibuat);
    printf("  - Selesai         : %d\n", pesananSelesai);
    printf("--------------------------------------------------------\n");
    printf("Pendapatan Minuman  : Rp%lld\n", pendapatanMinuman);
    printf("Pendapatan Makanan  : Rp%lld\n", pendapatanMakanan);
    printf("Pendapatan Paket    : Rp%lld\n", pendapatanPaket);
    printf("Total Pendapatan    : Rp%lld\n", totalPendapatan);
    printf("--------------------------------------------------------\n");

    const char *namaKat[3] = {"Minuman", "Makanan", "Paket"};
    printf("Jumlah terjual per kategori dan status:\n");
    printf("%-10s %10s %10s %10s\n", "Kategori", "Menunggu", "Dibuat", "Selesai");
    for (int k = 0; k < 3; k++) {
        printf("%-10s", namaKat[k]);
        for (int s = 0; s < 3; s++) {
            printf(" %10d", rekap[k][s]);
        }
        printf("\n");
    }
    printf("--------------------------------------------------------\n");

    printf("Rekap Terjual per Menu:\n");
    printf("%-5s | %-25s | %-10s\n", "ID", "Nama Menu", "Terjual");
    printf("------+---------------------------+-----------\n");

    int adaTerjual = 0;
    int idxTerlaris = -1;
    int maxTerjual = 0;

    for (int i = 0; i < data->jumlahMenu; i++) {
        if (terjualPerMenu[i] > 0) {
            adaTerjual = 1;
            printf("%-5d | %-25s | %-10d\n",
                   data->menu[i].id, data->menu[i].nama, terjualPerMenu[i]);

            if (terjualPerMenu[i] > maxTerjual) {
                maxTerjual = terjualPerMenu[i];
                idxTerlaris = i;
            }
        }
    }

    if (!adaTerjual) {
        printf("Belum ada item menu yang terjual.\n");
    } else if (idxTerlaris >= 0) {
        printf("\nMenu Terlaris: %s (%d porsi/item terjual)\n",
               data->menu[idxTerlaris].nama, maxTerjual);
    }
    printf("========================================================\n");
}
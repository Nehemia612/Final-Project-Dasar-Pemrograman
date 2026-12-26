#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 200100

int main(){
    struct barang {
        char kelompok[30];
        char nama[30];
        char deskripsi[100];
        int harga;
    };
    
    struct barang list[MAX];

    FILE *fp = fopen("barang.txt", "r");
    int n = 0;
    if (fp == NULL) {
        printf("barang.txt belum ada, mulai dari data kosong.\n");
    } else {
        while (n < MAX){
            fscanf(fp, " %29[^|]|%29[^|]|%99[^|]|%d", list[n].kelompok, list[n].nama, list[n].deskripsi, &list[n].harga); 
            n++;
        }
        fclose(fp);
    }

    char menu[5][24] = {
        "(T)ambah Data",
        "(U)bah Data",
        "(H)apus Data",
        "Tampi(L)kan Data",
        "(K)eluar"
    };

    int pilih = 0;
    char simpan[32];

    while (1) {
        printf("============================================\n");
        printf("               LIST PERINTAH                \n");
        printf("============================================\n");
        for (int i = 0; i < 5; i++) {
            if (i == pilih) {
                printf("-> %s\n", menu[i]);
            } else {
                printf("   %s\n", menu[i]);
            }
        }

        printf("Input (w/s geser, Enter pilih, atau huruf): ");
        fgets(simpan, sizeof(simpan), stdin);
        simpan[strcspn(simpan, "\r\n")] = '\0';

        int aksi = -1;
        if (simpan[0] == '\0') {
            aksi = pilih;
        } else {
            char c = (char)tolower((char)simpan[0]);
            if (c == 'w') {
                pilih = (pilih + 4) % 5;
                continue;
            } else if (c == 's') {
                pilih = (pilih + 1) % 5;
                continue;
            } else if (c == 't') {
                aksi = 0;
            } else if (c == 'u') {
                aksi = 1;
            } else if (c == 'h') {
                aksi = 2;
            } else if (c == 'l') {
                aksi = 3;
            } else if (c == 'k') {
                aksi = 4;
            }
        }

        if (aksi == 0) {
            if (n >= MAX) {
                printf("Data sudah penuh (maks %d).\n", MAX);
                continue;
            }
            printf("-> Menjalankan Tambah Data\n");
            printf("Kelompok: ");
            scanf(" %29[^\n]", list[n].kelompok);

            printf("Nama barang: ");
            scanf(" %29[^\n]", list[n].nama);

            printf("Deskripsi: ");
            scanf(" %99[^\n]", list[n].deskripsi);

            printf("Harga: ");
            scanf("%d", &list[n].harga);
            if(list[n].harga < 0) {
                list[n].harga = 0;
            }
            n++;
            printf("Berhasil masuk ke struct (total data: %d).\n", n);
        }
        else if (aksi == 1){
            printf("-> Menjalankan Ubah Data\n");
            if (n == 0) {
                printf("Data masih kosong, tidak ada yang bisa diubah.\n");
                continue;
            }

            printf("============================================\n");
            printf("         PILIH DATA YANG AKAN DIUBAH        \n");
            printf("============================================\n");
            for (int i = 0; i < n; i++) {
                printf("%d. %s [%s] - Rp %d\n", i + 1, list[i].nama, list[i].kelompok, list[i].harga);
            }

            int idx = 0;
            printf("Masukkan nomor data (1-%d, 0 untuk batal): ", n);
            scanf("%d", &idx);

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}

            if (idx == 0) {
                printf("Perubahan dibatalkan.\n");
                continue;
            }
            if (idx < 1 || idx > n) {
                printf("Nomor tidak valid.\n");
                continue;
            }

            int pos = idx - 1;
            int harga_baru = 0;

            printf("Kelompok baru: ");
            scanf(" %29[^\n]", list[pos].kelompok);

            printf("Nama barang baru: ");
            scanf(" %29[^\n]", list[pos].nama);

            printf("Deskripsi baru: ");
            scanf(" %99[^\n]", list[pos].deskripsi);

            printf("Harga baru: ");
            if (scanf("%d", &harga_baru) == 1) {
                list[pos].harga = harga_baru;
            } else {
                printf("Input harga tidak valid, harga lama dipertahankan.\n");
            }

            while ((ch = getchar()) != '\n' && ch != EOF) {}

            printf("Data nomor %d berhasil diubah.\n", idx);
        } 
        else if (aksi == 2) {
            printf("-> Menjalankan Hapus Data\n");
            if (n == 0) {
                printf("Data masih kosong, tidak ada yang bisa dihapus.\n");
                continue;
            }

            printf("============================================\n");
            printf("        PILIH DATA YANG AKAN DIHAPUS        \n");
            printf("============================================\n");
            for (int i = 0; i < n; i++) {
                printf("%d. %s [%s] - Rp %d\n",
                       i + 1, list[i].nama, list[i].kelompok, list[i].harga);
            }

            int idx = 0;
            printf("Masukkan nomor data (1-%d, 0 untuk batal): ", n);
            scanf("%d", &idx);

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}

            if (idx == 0) {
                printf("Penghapusan dibatalkan.\n");
                continue;
            }
            if (idx < 1 || idx > n) {
                printf("Nomor tidak valid.\n");
                continue;
            }

            int pos = idx - 1;
            for (int i = pos; i < n - 1; i++) {
                list[i] = list[i + 1];
            }
            n--;

            printf("Data nomor %d berhasil dihapus (sisa data: %d).\n", idx, n);
        }
        else if (aksi == 3) {
            printf("-> Menjalankan Tampilkan Data\n");
            printf("============================================\n");
            printf("           LIST MENU TOKO BANGUNAN          \n");
            printf("============================================\n");
            for (int i = 0; i < n; i++) {
                printf("%d. %s\n", i + 1, list[i].nama);
                printf("   Kelompok: %s\n", list[i].kelompok);
                printf("   Deskripsi: %s\n", list[i].deskripsi);
                printf("   Harga: Rp %d\n", list[i].harga);
                printf("============================================\n");
            }
        }
        else if (aksi == 4) break;
    }

    return 0;
}
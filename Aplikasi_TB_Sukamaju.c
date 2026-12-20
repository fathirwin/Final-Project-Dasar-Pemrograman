#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>

typedef struct {
    char kelompok[30];
    char nama[50];
    char deskripsi[100];
    long harga;
} Barang;

Barang alat[500];
int total;

char *kelmenu[5] = {"Semen", "Cat", "Keramik", "Sanitasi", "Elektronik"};

void simpan() {
    FILE *file = fopen("inventory.txt", "w");
    for (int i = 0; i < total; i++) {
        fprintf(file, "%s,%s,%s,%ld\n", alat[i].kelompok, alat[i].nama, alat[i].deskripsi, alat[i].harga);
    }
    fclose(file);
}

void tampilkan() {
    system("cls");
    printf("DAFTAR INVENTORY TOKO BANGUNAN SUKAMAJU\n");

    for (int k = 0; k < 5; k++) {
        printf("\nKelompok: %s\n", kelmenu[k]);
        int kosong = 1;

        for (int i = 0; i < total; i++) {
            if (strcmp(alat[i].kelompok, kelmenu[k]) == 0) {
                printf("%d. %s | %s | Rp %ld\n", i + 1, alat[i].nama, alat[i].deskripsi, alat[i].harga);
                kosong = 0;
            }
        }

        if (kosong == 1) {
            printf("(Data Kosong)\n");
        }
    }
    printf("\n");
}

void tambah() {
    system("cls");
    printf("TAMBAH DATA\n");
    printf("Pilih Kelompok:\n");
    for (int i = 0; i < 5; i++) {
        printf("%d. %s\n", i + 1, kelmenu[i]);
    }

    int pilih;
    printf("Masukkan angka (1-5): ");
    scanf("%d", &pilih);

    if (pilih < 1 || pilih > 5) {
        printf("pilihan tidak ada\n");
        system("pause");
        return;
    }

    strcpy(alat[total].kelompok, kelmenu[pilih - 1]);

    printf("Nama Menu      : ");
    scanf(" %[^\n]", alat[total].nama);

    printf("Deskripsi Menu : ");
    scanf(" %[^\n]", alat[total].deskripsi);

    printf("Harga          : ");
    scanf("%ld", &alat[total].harga);

    total++;
    simpan();
    printf("\nData Ditambah\n");
    system("pause");
}

void ubah() {
    tampilkan();
    if (total == 0) {
        system("pause");
        return;
    }

    int nomor;
    printf("Masukkan nomor barang yang mau diubah (0 untuk batal): ");
    scanf("%d", &nomor);

    if (nomor < 1 || nomor > total) {
        return;
    }

    int index = nomor - 1;
    int bagian;

    printf("\nApa yang ingin diubah :\n");
    printf("1. Nama Menu\n");
    printf("2. Deskripsi Menu\n");
    printf("3. Harga\n");
    printf("Pilih (1-3): ");
    scanf("%d", &bagian);

    if (bagian == 1) {
        printf("Nama Baru: ");
        scanf(" %[^\n]", alat[index].nama);
    } else if (bagian == 2) {
        printf("Deskripsi Baru: ");
        scanf(" %[^\n]", alat[index].deskripsi);
    } else if (bagian == 3) {
        printf("Harga Baru: ");
        scanf("%ld", &alat[index].harga);
    } else {
        printf("Pilihan salah\n");
        system("pause");
        return;
    }

    simpan();
    printf("\nData Diubah\n");
    system("pause");
}

void hapus() {
    tampilkan();
    if (total == 0) {
        system("pause");
        return;
    }

    int nomor;
    printf("Masukkan nomor barang yang mau dihapus (0 untuk batal): ");
    scanf("%d", &nomor);

    if (nomor < 1 || nomor > total) {
        return;
    }

    int index = nomor - 1;
    for (int i = index; i < total - 1; i++) {
        alat[i] = alat[i + 1];
    }
    total--;

    simpan();
    printf("\nData Dihapus\n");
    system("pause");
}

int main() {
    FILE *file = fopen("inventory.txt", "r");
    total = 0;
    if (file != NULL) {
        while (fscanf(file, " %[^,],%[^,],%[^,],%ld\n", alat[total].kelompok, alat[total].nama, alat[total].deskripsi, &alat[total].harga) == 4) {
            total++;
        }
        fclose(file);
    }

    int panah = 0;
    int tombol;
    char *menu[5] = {
        "T : Tambah Data",
        "U : Ubah Data",
        "H : Hapus Data",
        "L : Tampilkan Data",
        "K : Keluar"
    };

    while (1) {
        system("cls");
        printf("MENU TOKO BANGUNAN SUKAMAJU\n\n");

        for (int i = 0; i < 5; i++) {
            if (i == panah) {
                printf(" -> %s\n", menu[i]);
            } else {
                printf("    %s\n", menu[i]);
            }
        }

        printf("\npakai panah atas/bawah atau tekan huruf T/U/H/L/K\n");

        tombol = getch();
        int pilihan = -1;

        if (tombol == 224 || tombol == 0) {
            tombol = getch();
            if (tombol == 72 && panah > 0) {
                panah--;
            } else if (tombol == 80 && panah < 4) {
                panah++;
            }
        } else if (tombol == 13) {
            pilihan = panah;
        } else if (tombol == 't' || tombol == 'T') {
            pilihan = 0;
        } else if (tombol == 'u' || tombol == 'U') {
            pilihan = 1;
        } else if (tombol == 'h' || tombol == 'H') {
            pilihan = 2;
        } else if (tombol == 'l' || tombol == 'L') {
            pilihan = 3;
        } else if (tombol == 'k' || tombol == 'K') {
            pilihan = 4;
        }

        if (pilihan == 0) {
            tambah();
        } else if (pilihan == 1) {
            ubah();
        } else if (pilihan == 2) {
            hapus();
        } else if (pilihan == 3) {
            tampilkan();
            system("pause");
        } else if (pilihan == 4) {
            system("cls");
            printf("\nTerima kasih sudah mengakses Aplikasi TB. Sukamaju\n");
            break;
        }
    }

    return 0;
}

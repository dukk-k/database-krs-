
#include "filedata.h"   
#include <stdio.h>
#include <stdlib.h> 
#include <string.h>


void tampilMenu(char *namaprogram) {
    printf("==> Tugas_DPK <==\n");
    printf("pilihan_menu:\n");
    printf("1 = Input_Data_Matakuliah\n");
    printf("2 = Input_Data_Mahasiswa\n");
    printf("3 = Input_Data_KRS\n");
    printf("cara penggunaan = ./(nama_program) (pilihan_menu)\n");
}


int main(int argc, char *argv[]) {
    int jumlahMhs = 0, jumlahMatkul = 0, jumlahKRS = 0;
    char Nomor[100];
    Matakuliah *matkul = NULL;
    Mahasiswa *mhs = NULL;
    KRS *krs = NULL;
    int pilihanmenu;

    if (argc != 2) {
        tampilMenu(argv[0]);
        return 1;
    } 

    pilihanmenu = atoi(argv[1]);

    switch (pilihanmenu) {
        case 1:
            matkul = inputDataMatakuliah(&jumlahMatkul);
            simpanKeMatakuliahCSV(matkul, jumlahMatkul, FILE_MATKUL);
            bacaDariFileCSV(FILE_MATKUL);
            free(matkul);
            break;
        case 2:
            mhs = inputDataMahasiswa(&jumlahMhs);
            simpanKeMahasiswaCSV(mhs, jumlahMhs, FILE_MHS);
            bacaDariFileCSV(FILE_MHS);
            free(mhs);
            break;
        case 3:
            matkul = loadMatakuliah(&jumlahMatkul);
            mhs = loadMahasiswa(&jumlahMhs);    

            if (jumlahMhs == 0 || jumlahMatkul == 0) {
                printf("\n Data mahasiswa/matkul belum diinput!\n");
                free(matkul);  
                free(mhs);
                return 0;
            }
            krs = inputDataKRS(&jumlahKRS, matkul, jumlahMatkul, mhs, jumlahMhs);

            if (krs != NULL && jumlahKRS > 0) {
                simpanKeKRSCVS(krs, jumlahKRS, FILE_KRS);
                bacaDariFileCSV(FILE_KRS);
            } else {
                printf("\nTidak ada Data KRS yang disimpan (jumlah 0 atau gagal alokasi).\n");
            }
            free(krs);
            free(matkul);
            free(mhs);
            break;
        default:
            printf("Pilihan tidak valid.\n");
            break;
    }
    return 0;
}
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef filedata_h
#include "filedata.h"
#endif

Matakuliah* inputDataMatakuliah(int *jumlah) {
    printf("Masukkan jumlah mata kuliah: ");
    scanf("%d", jumlah);
    bersihkanBufferInput();

    Matakuliah *data = (Matakuliah*) malloc((*jumlah) * sizeof(Matakuliah));
    if (!data) {
        printf("Alokasi memori gagal!\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < *jumlah; i++) {
        printf("\nMata Kuliah #%d\n", i + 1);
        printf("Kode Mata Kuliah : ");
        fgets(data[i].id_matkul, MAX_KODE_MATKUL_LEN, stdin);
        data[i].id_matkul[strcspn(data[i].id_matkul, "\n")] = '\0';

        printf("Nama Mata Kuliah : ");
        fgets(data[i].nama_matkul, MAX_NAME_LEN, stdin);
        data[i].nama_matkul[strcspn(data[i].nama_matkul, "\n")] = '\0';

        printf("SKS              : ");
        scanf("%d", &data[i].sks);
        bersihkanBufferInput();
    }

    return data;
}

void simpanKeMatakuliahCSV(Matakuliah *mk, int jumlah, const char *namaFile) {
    FILE *fp = fopen(namaFile, "w");
    if (!fp) {
        printf("Gagal membuka file untuk menulis!\n");
        return;
    }

    fprintf(fp, "Kode_Matkul,Nama_Matkul,SKS\n");

    for (int i = 0; i < jumlah; i++) {
        fprintf(fp, "%s,%s,%d\n",
                mk[i].id_matkul, mk[i].nama_matkul, mk[i].sks);
    }

    fclose(fp);
    printf("\nData berhasil disimpan ke file '%s'\n", namaFile);
}

Mahasiswa* inputDataMahasiswa(int *jumlah) {
    printf("Masukkan jumlah mahasiswa: ");
    scanf("%d", jumlah);
    bersihkanBufferInput();

    Mahasiswa *data = (Mahasiswa*) malloc((*jumlah) * sizeof(Mahasiswa));
    if (!data) {
        printf("Alokasi memori gagal!\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < *jumlah; i++) {
        printf("\nMahasiswa #%d\n", i + 1);
        
        printf("NIM    : ");
        fgets(data[i].id_mhs, MAX_NIM_LEN, stdin);
        data[i].id_mhs[strcspn(data[i].id_mhs, "\n")] = '\0';

        printf("Nama   : ");
        fgets(data[i].nama, MAX_NAME_LEN, stdin);
        data[i].nama[strcspn(data[i].nama, "\n")] = '\0';

        printf("Prodi  : ");
        fgets(data[i].prodi, MAX_PRODI_LEN, stdin);
        data[i].prodi[strcspn(data[i].prodi, "\n")] = '\0';

        printf("IPK    : ");
        scanf("%f", &data[i].ipk);
        bersihkanBufferInput();
    }

    return data;
}

void simpanKeMahasiswaCSV(Mahasiswa *mhs, int jumlah, const char *namaFile) {
    FILE *fp = fopen(namaFile, "w");
    if (!fp) {
        printf("Gagal membuka file untuk menulis!\n");
        return;
    }

    fprintf(fp, "NIM,Nama,Prodi,IPK\n");

    for (int i = 0; i < jumlah; i++) {
        fprintf(fp, "%s,%s,%s,%.2f\n",
                mhs[i].id_mhs, mhs[i].nama, mhs[i].prodi, mhs[i].ipk);
    }

    fclose(fp);
    printf("\nData berhasil disimpan ke file '%s'\n", namaFile);
}

Mahasiswa* loadMahasiswa(int *jumlah) {
    FILE *fp = fopen(FILE_MHS, "r");
    if (!fp) {
        *jumlah = 0;
        return NULL;
    }

    char baris[256];
    int count = 0;
    
    if (fgets(baris, sizeof(baris), fp) == NULL) {
        fclose(fp);
        *jumlah = 0;
        return NULL;
    }

    while (fgets(baris, sizeof(baris), fp)) {
        count++;
    }

    rewind(fp); 
    fgets(baris, sizeof(baris), fp);
    
    *jumlah = count;
    if (count == 0) {
        fclose(fp);
        return NULL;
    }

    Mahasiswa *mhs = (Mahasiswa*) malloc(count * sizeof(Mahasiswa));
    if (!mhs) {
        printf("Alokasi memori gagal!\n");
        fclose(fp);
        exit(EXIT_FAILURE);
    }
    
    int idx = 0;
    while (fgets(baris, sizeof(baris), fp) && idx < count) {
        sscanf(baris, "%[^,],%[^,],%[^,],%f",
               mhs[idx].id_mhs, mhs[idx].nama, mhs[idx].prodi, &mhs[idx].ipk);
        idx++;
    }

    fclose(fp);
    return mhs;
}

Matakuliah* loadMatakuliah(int *jumlah) {
    FILE *fp = fopen(FILE_MATKUL, "r");
    if (!fp) {
        *jumlah = 0;
        return NULL;
    }

    char baris[256];
    int count = 0;
    
    if (fgets(baris, sizeof(baris), fp) == NULL) {
        fclose(fp);
        *jumlah = 0;
        return NULL;
    }

    while (fgets(baris, sizeof(baris), fp)) {
        count++;
    }

    rewind(fp); 
    fgets(baris, sizeof(baris), fp);
    
    *jumlah = count;
    if (count == 0) {
        fclose(fp);
        return NULL;
    }

    Matakuliah *mk = (Matakuliah*) malloc(count * sizeof(Matakuliah));
    if (!mk) {
        printf("Alokasi memori gagal!\n");
        fclose(fp);
        exit(EXIT_FAILURE);
    }
    
    int idx = 0;
    while (fgets(baris, sizeof(baris), fp) && idx < count) {
        sscanf(baris, "%[^,],%[^,],%d",
               mk[idx].id_matkul, mk[idx].nama_matkul, &mk[idx].sks);
        idx++;
    }

    fclose(fp);
    return mk;
}

int cekidmhs(Mahasiswa* mhs, int jumlah, const char* id) {
    for (int i = 0; i < jumlah; i++) {
        if (strcmp(mhs[i].id_mhs, id) == 0) {
            return 1;
        }
    }
    return 0;
}

int cekidmatkul(Matakuliah* mk, int jumlah, const char* id) {
    for (int i = 0; i < jumlah; i++) {
        if (strcmp(mk[i].id_matkul, id) == 0) {
            return 1;
        }
    }
    return 0;
}

void tampilkanTabelMatakuliah(Matakuliah *mk, int jumlah) {
    printf("\n");
    printf("=============================================================\n");
    printf("| %-12s | %-30s | %-6s |\n", "Kode Matkul", "Nama Mata Kuliah", "SKS");
    printf("=============================================================\n");
    
    for (int i = 0; i < jumlah; i++) {
        printf("| %-12s | %-30s | %-6d |\n", 
               mk[i].id_matkul, mk[i].nama_matkul, mk[i].sks);
    }
    
    printf("=============================================================\n\n");
}

KRS* inputDataKRS(int *jumlah, Matakuliah *mk, int jumlahMatkul, Mahasiswa *mhs, int jumlahMhs) {
    char nim[MAX_NIM_LEN];
    int jumlahMatkul_dipilih;
    
    while (1) {
        printf("Masukkan NIM Mahasiswa: ");
        fgets(nim, MAX_NIM_LEN, stdin);
        nim[strcspn(nim, "\n")] = '\0';

        if (cekidmhs(mhs, jumlahMhs, nim)) {
            for (int i = 0; i < jumlahMhs; i++) {
                if (strcmp(mhs[i].id_mhs, nim) == 0) {
                    printf("\nMahasiswa ditemukan: %s (%s)\n", mhs[i].nama, mhs[i].prodi);
                    break;
                }
            }
            break;
        }
        printf("NIM tidak ditemukan! Silakan coba lagi.\n\n");
    }

    tampilkanTabelMatakuliah(mk, jumlahMatkul);

    printf("Berapa mata kuliah yang ingin diambil? ");
    scanf("%d", &jumlahMatkul_dipilih);
    bersihkanBufferInput();

    KRS *data = (KRS*) malloc(jumlahMatkul_dipilih * sizeof(KRS));
    if (!data) {
        printf("Alokasi memori gagal!\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < jumlahMatkul_dipilih; i++) {
        strcpy(data[i].Nim_mhs, nim);
        
        while (1) {
            printf("Pilih Kode Mata Kuliah ke-%d: ", i + 1);
            fgets(data[i].kode_matkul, MAX_KODE_MATKUL_LEN, stdin);
            data[i].kode_matkul[strcspn(data[i].kode_matkul, "\n")] = '\0';

            if (cekidmatkul(mk, jumlahMatkul, data[i].kode_matkul)) {
                for (int j = 0; j < jumlahMatkul; j++) {
                    if (strcmp(mk[j].id_matkul, data[i].kode_matkul) == 0) {
                        printf("   -> Dipilih: %s (%d SKS)\n", mk[j].nama_matkul, mk[j].sks);
                        break;
                    }
                }
                break;
            }
            printf("Kode mata kuliah tidak valid! Silakan pilih dari tabel di atas.\n");
        }
    }

    *jumlah = jumlahMatkul_dipilih;
    return data;
}

void simpanKeKRSCVS(KRS *krs, int jumlah, const char *namaFile) {
    FILE *fpCek = fopen(namaFile, "r");
    int fileExists = 0;
    
    if (fpCek) {
        char baris[256];
        if (fgets(baris, sizeof(baris), fpCek) != NULL) {
            fileExists = 1;
        }
        fclose(fpCek);
    }

    FILE *fp = fopen(namaFile, "a");
    if (!fp) {
        printf("Gagal membuka file untuk menulis!\n");
        return;
    }

    if (!fileExists) {
        fprintf(fp, "NIM_Mahasiswa,Kode_Matkul\n");
    }

    for (int i = 0; i < jumlah; i++) {
        fprintf(fp, "%s,%s\n",
                krs[i].Nim_mhs, krs[i].kode_matkul);
    }

    fclose(fp);
    printf("\nData berhasil disimpan ke file '%s'\n", namaFile);
}

void bacaDariFileCSV(const char *namaFile) {
    FILE *fp = fopen(namaFile, "r");
    if (!fp) {
        printf("File '%s' tidak ditemukan!\n", namaFile);
        return;
    }

    char baris[256];
    int barisKe = 0;

    printf("\n=== Data dari File %s ===\n", namaFile);

    while (fgets(baris, sizeof(baris), fp)) {
        if (barisKe == 0) {
            printf("%s", baris); 
        } else {
            printf("%s", baris); 
        }
        barisKe++;
    }

    fclose(fp);
}

void bersihkanBufferInput() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
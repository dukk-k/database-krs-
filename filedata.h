#ifndef filedata_h
#define filedata_h


#define MAX_NAME_LEN 100
#define MAX_PRODI_LEN 50
#define MAX_NIM_LEN 20
#define MAX_KODE_MATKUL_LEN 50
#define FILE_MHS "data_mahasiswa.csv"
#define FILE_MATKUL "data_matakuliah.csv"
#define FILE_KRS "data_krs.csv"

typedef struct {
    char id_mhs[MAX_NIM_LEN];
    char nama[MAX_NAME_LEN];
    char prodi[MAX_PRODI_LEN];
    float ipk;
} Mahasiswa;

typedef struct {
    char id_matkul[MAX_KODE_MATKUL_LEN];
    char nama_matkul[MAX_NAME_LEN];
    int sks;
} Matakuliah;

typedef struct {
    char Nim_mhs[MAX_NIM_LEN];
    char kode_matkul[MAX_KODE_MATKUL_LEN];
} KRS;

Matakuliah* inputDataMatakuliah(int *jumlah);
Mahasiswa* inputDataMahasiswa(int *jumlah);
KRS* inputDataKRS(int *jumlah, Matakuliah *mk, int jmlMatkul, Mahasiswa *mhs, int jmlMhs);

Mahasiswa* loadMahasiswa(int *jumlah);
Matakuliah* loadMatakuliah(int *jumlah);

int cekidmhs(Mahasiswa* mhs, int jumlah, const char* id);
int cekidmatkul(Matakuliah* mk, int jumlah, const char* id);

void tampilkantabelmatakuliah(Matakuliah *mk, int jumlah);

void simpanKeMatakuliahCSV(Matakuliah *mk, int jumlah, const char *namaFile);
void simpanKeMahasiswaCSV(Mahasiswa *mhs, int jumlah, const char *namaFile);
void simpanKeKRSCVS(KRS *krs, int jumlah, const char *namaFile);

void bacaDariFileCSV(const char *namaFile);
void bersihkanBufferInput();

#endif
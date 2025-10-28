#include <stdio.h>
#include <stdlib.h>


#define MAX_TASK 15 //jumlah maksimum tugas
#define RESET_COLOUR "\033[0m"
#define RED_COLOUR "\033[31m"
#define GREEN_COLOUR "\033[32m"

typedef struct {
    char namaTugas[50]; // Nama tugas
    int date, month, year;  // Tenggat tugas
    int prioritas;           // Prioritas tugas (1-15)
    int selesai;       // Status pengerjaan tugas (0 = belum selesai, 1 =selesai)
} tugas;

tugas task[MAX_TASK];  // Array untuk menyimpan tugas
int jumlahTugas = 0;      // Menghitung jumlah tugas yang ada

// Fungsi untuk menambahkan tugas
void tambahTugas(){
    if (jumlahTugas >= MAX_TASK){ // Peringatan tidak dapat menambah tugas apabila sudah melebihi batas maksimal tugas
        printf("Maaf daftar tugas sudah penuh.\n");
        printf("Silakan hapus tugas yang telah diselesaikan.\n");

        return;
    }

    tugas *tugasBaru = &task[jumlahTugas]; // Pointer untuk menambah tugas baru dan memasukannya ke dalam array
    printf("1. Masukan nama tugas:");
    getchar();
    scanf("%[^\n]", tugasBaru->namaTugas);
    
    //memasukkan tenggat beserta validasi waktu tenggat
    int tanggalValid = 0;
    // Perulangan akan terus berlangsung hingga tanggalValid
    while (!tanggalValid) {
        printf("\n2. Tambahkan tenggat waktu (DD/MM/YYYY):");
        scanf("%d/%d/%d", &tugasBaru->date, &tugasBaru->month, &tugasBaru->year);
        
        if (tugasBaru->month < 1 || tugasBaru->month > 12) {
            printf("Bulan tidak valid! Silakan coba lagi.\n");
            continue;
        }
        
        int hariBulan[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        if (tugasBaru->year % 4 == 0) {
            hariBulan[1] = 29;  // Tahun kabisat bulan Februari 29 hari
        }

        if (tugasBaru->date < 1 || tugasBaru->date > hariBulan[tugasBaru->month - 1]) {
            printf("Tanggal tidak valid! Silakan coba lagi.\n");
        } 
        else {
            tanggalValid = 1;
        }
    }

    tugasBaru->prioritas = jumlahTugas + 1;
    printf("Tugas berada di urutan ke-%d", tugasBaru->prioritas);
    tugasBaru->selesai = 0;
    jumlahTugas++;
}

// Fungsi untuk mengurutkan tugas berdasarkan prioritas
void urutanPrioritas(){
    for (int i = 0; i < jumlahTugas-1; i++) { //selanjutnya ada pengecekan j+1
        for (int j = 0; j < jumlahTugas - 1 - i; j++) {
            if (task[j].prioritas > task[j + 1].prioritas) {
                // Tukar tugas[j] dengan tugas[j + 1] jika prioritasnya lebih tinggi
                tugas temp = task[j];
                task[j] = task[j + 1];
                task[j + 1] = temp;
            }
        }
    }
}

// Fungsi untuk rekursif untuk menampilkan daftar tugas
void daftarTugas(int urutan){
    if(jumlahTugas == 0){
        printf("\nTidak ada tugas yang tersimpan.\n");
    }
    if (urutan >= jumlahTugas) {
        return;  // Keluar karena melebihi batas maksimal tugas
    }

    tugas *tugas1 = &task[urutan];
    printf("Tugas %d: %s\n", urutan + 1, tugas1->namaTugas);
    printf("Tenggat waktu: %d/%d/%d\n", tugas1->date, tugas1->month, tugas1->year);
    printf("%s[%s]%s\n", tugas1->selesai ? GREEN_COLOUR : RED_COLOUR, tugas1->selesai ? "Selesai" : "Belum Selesai", RESET_COLOUR);
    printf("--------------------------\n");

    daftarTugas(urutan + 1);  // Rekursi untuk menampilkan tugas berikutnya
}

// Fungsi untuk menampilkan daftar tugas 
void urutanTugas(){
    urutanPrioritas();

    printf("\n==== Daftar Tugas ====\n");
    daftarTugas(0);  // Memulai rekursi dari indeks 0
}

// Fungsi untuk mengubah prioritas (urutan tugas yang ditampilkan)
void ubahPrioritas(){
    if(jumlahTugas == 0){
        printf("Belum ada tugas yang dapat diubah prioritasnya");
    }
    else {
        int skalaPrioritas, prioritasBaru;
        printf("Pilih nomor tugas yang ingin diubah prioritasnya [1-%d]: \n", jumlahTugas);
        scanf("%d", &skalaPrioritas);
        if (skalaPrioritas < 1 || skalaPrioritas > jumlahTugas) {
            printf("Tugas tidak ditemukan!\n");
            return;
        }

        // Memastikan prioritas baru valid
        printf("Ingin diubah menjadi prioritas ke berapa? [1-%d]\n", jumlahTugas);
        scanf("%d", &prioritasBaru);
        if (prioritasBaru < 1 || prioritasBaru > jumlahTugas) {
            printf("Prioritas tidak valid, masukan prioritas antara 1 hingga %d.\n", jumlahTugas);
            printf("Ingin diubah menjadi prioritas ke berapa? [1-%d]\n", jumlahTugas);
            scanf("%d", &prioritasBaru);
        }

        // Mendapatkan prioritas lama dari tugas yang dipilih
        int prioritasLama = task[skalaPrioritas - 1].prioritas;

        // Memeriksa apakah prioritas lama dan baru sama
        if (prioritasLama == prioritasBaru) {
            printf("Prioritas sudah pada posisi yang sama.\n");
            return;
        }

        // Mengubah prioritas tugas lainnya
        for (int i = 0; i < jumlahTugas; i++) {
            if (i == skalaPrioritas - 1) {
                continue; // Lewati tugas yang sedang diubah
            }
            // Jika prioritas baru lebih rendah dari prioritas lama, naikkan prioritas di antara rentang tersebut
            if (prioritasBaru < prioritasLama && 
                task[i].prioritas >= prioritasBaru && task[i].prioritas < prioritasLama) {
                task[i].prioritas++; 
            }
            // Jika prioritas baru lebih tinggi dari prioritas lama, turunkan prioritas di antara rentang tersebut
            else if (prioritasBaru > prioritasLama && 
                    task[i].prioritas <= prioritasBaru && task[i].prioritas > prioritasLama) {
                task[i].prioritas--;
            }
        }

        task[skalaPrioritas - 1].prioritas = prioritasBaru; 
        printf("Prioritas berhasil diubah.\n");

        // Menyusun ulang urutan berdasarkan prioritas setelah diubah
        urutanPrioritas();
    }
}

// Fungsi untuk menandai tugas yang telah selesai dikerjakan
void tandaiTugas(){
    if (jumlahTugas == 0){
        printf("\nTidak ada tugas yang terdaftar.\n");
    } else {
        int tugasSelesai;
        printf("Tugas mana nih yang udah dikerjain?[1-%d]:\n", jumlahTugas);
        scanf("%d", &tugasSelesai);

        if(tugasSelesai < 1 || tugasSelesai > jumlahTugas){
            printf("Mohon isi dengan input yang valid");
            return;
        }

        task[tugasSelesai - 1].selesai = 1;
        printf("Sip, sip. Keren nih udah ngerjain");
    }
}

// Fungsi untuk menghapus tugas
void hapusTugas(){
    if (jumlahTugas == 0){
        printf("\nBelum ada tugas");
    } else{
        int nomorTugas;
        printf("Pilih nomor yang ingin dihapus [1-%d]: ", jumlahTugas);
        scanf("%d", &nomorTugas);

        if (task[nomorTugas-1].selesai == 0){
            printf("\nTugas belum selesai.\nHarap kerjakan terlebih dahulu.");
        }
        else {
            for (int i = nomorTugas - 1; i < jumlahTugas-1; i++){
            task[i] = task[i+1];
            }
        jumlahTugas--;

        printf("\nTugas telah dihapus.");
        }
    }
}

// Fungsi untuk  menampilkan menu utama
void menu(char *nama){
    int option;

    printf(" Hi, %s! ada rencana apa hari ini?\n", nama);
    printf("        -----------------       \n");
    printf("        |   MAIN MENU   |\n");
    printf("-------------------------------\n");
    printf("|       1. Tambah Tugas        |\n");
    printf("|       2. Edit prioritas      |\n");
    printf("|       3. Tandai Selesai      |\n");
    printf("|       4. Daftar Tugas        |\n");
    printf("|       5. Hapus Tugas         |\n");
    printf("|       6. Exit                |\n");
    printf("--------------------------------\n");
    printf("\n \n Pilih menu [1-6]: ");
    scanf("%d", &option);

    switch(option){
    case 1:
    tambahTugas();
    break;
    case 2:
    urutanTugas();
    ubahPrioritas();
    break;
    case 3:
    urutanTugas();
    tandaiTugas();
    break;
    case 4:
    urutanTugas();
    break;
    case 5:
    urutanTugas();
    hapusTugas();
    break;
    case 6:
    printf("Terima kasih telah menggunakan program ini.\nSemoga membantu ^__^");
    exit (0); // keluar dari program
    break;

    default:
    printf("pilihan tidak valid.");
    }
    printf("\n \n");
    menu(nama); // rekursi agar menu selalu keluar setelah user selesai memasukan option
}

int main(){
    char nama[50];
    printf("Halo, siapa namamu?\n");
    scanf("%[^\n]", nama);
    menu(nama);

    return 0;
}
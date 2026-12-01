#include "menu.h"

// login admin
// I.S. maksPercobaan > 0
// F.S. return true jika username/password benar sebelum percobaan habis, false jika gagal maksPercobaan kali
bool loginAdmin(int maksPercobaan) {
    string username, password;
    int sisa = maksPercobaan;
    bool berhasil = false;

    while (sisa > 0 && !berhasil) {
        cout << "\n===== LOGIN ADMIN =====" << endl;
        cout << "Username   : ";
        cin >> username;
        cout << "Password   : ";
        cin >> password;

        // cek username & password
        if ((username == "ADMIN" && password == "ADMIN123") || 
            (username == "admin" && password == "admin123")) {
            cout << "Login Berhasil!" << endl;
            berhasil = true;
        } else {
            sisa--;
            cout << "Username atau Password salah!!" << endl;
            if (sisa > 0) {
                cout << "Sisa percobaan: " << sisa << endl;
            }
        }
    }

    if (!berhasil) {
        cout << "\nAnda gagal login " << maksPercobaan << " kali" << endl;
        cout << "Kembali ke menu utama" << endl;
    }
    return berhasil;
}

// menu utama (pilih role)
// I.S. L dan Q terdefinisi
// F.S. user memilih role sampai memilih 0 (keluar); L dan Q berubah sesuai aksi di menu
void menuUtama(MLL &L, Queue &Q) {
    int pilihan;

    do {
        cout << "\n==============================" << endl;
        cout << "      ARENAGO - PILIH ROLE    " << endl;
        cout << "==============================" << endl;
        cout << "1. Masuk sebagai Admin" << endl;
        cout << "2. Masuk sebagai User" << endl;
        cout << "0. Keluar" << endl;
        cout << "------------------------------" << endl;
        cout << "Pilih: ";
        if (!inputInt(pilihan)) {
            pilihan = -1;   // bukan angka, dianggap pilihan salah
        }

        if (pilihan == 1) {
            if (loginAdmin(3)) {
                menuAdmin(L, Q);
            }
        } else if (pilihan == 2) {
            menuUser(L, Q);
        } else if (pilihan == 0) {
            cout << "Terima kasih!" << endl;
        } else {
            cout << "Pilihan salah." << endl;
        }
    } while (pilihan != 0);
}

// menu admin
// I.S. L dan Q terdefinisi, admin sudah login
// F.S. aksi admin dijalankan sampai memilih 0 (kembali)
void menuAdmin(MLL &L, Queue &Q) {
    int pilihan;

    do {
        cout << "\n=== MENU ADMIN ===" << endl;
        cout << "1. Tambah Lapangan" << endl;
        cout << "2. Hapus Lapangan" << endl;
        cout << "3. Lihat Daftar Lapangan" << endl;
        cout << "4. Lihat Waiting List" << endl;
        cout << "5. Proses Waiting List" << endl;
        cout << "0. Kembali" << endl;
        cout << "Pilih: ";
        if (!inputInt(pilihan)) {
            pilihan = -1;   // bukan angka, dianggap pilihan salah
        }

        if (pilihan == 1) {
            lapanganBaru(L);
        } else if (pilihan == 2) {
            hapusLapanganMenu(L);
        } else if (pilihan == 3) {
            tampilkanLapangan(L);
        } else if (pilihan == 4) {
            tampilkanAntrean(Q);
        } else if (pilihan == 5) {
            prosesWaitingList(L, Q);
        } else if (pilihan == 0) {
            cout << "Keluar dari menu admin." << endl;
        } else {
            cout << "Pilihan salah." << endl;
        }
    } while (pilihan != 0);
}

// menu user
// I.S. L dan Q terdefinisi
// F.S. aksi user dijalankan sampai memilih 0 (kembali)
void menuUser(MLL &L, Queue &Q) {
    int pilihan;
    string kode;

    do {
        cout << "\n=== MENU USER ===" << endl;
        cout << "1. Lihat Daftar Lapangan" << endl;
        cout << "2. Booking Lapangan" << endl;
        cout << "3. Cek Booking Saya" << endl;
        cout << "4. Batal Booking" << endl;
        cout << "5. Batal Waiting List" << endl;
        cout << "6. Lihat Semua Booking di Lapangan" << endl;
        cout << "0. Kembali" << endl;
        cout << "Pilih: ";
        if (!inputInt(pilihan)) {
            pilihan = -1;   // bukan angka, dianggap pilihan salah
        }

        if (pilihan == 1) {
            tampilkanLapangan(L);
        } else if (pilihan == 2) {
            pesanLapangan(L, Q);
        } else if (pilihan == 3) {
            cekBookingMenu(L);
        } else if (pilihan == 4) {
            batalBooking(L);
        } else if (pilihan == 5) {
            batalWaitingListMenu(Q);
        } else if (pilihan == 6) {
            cout << "Kode Lapangan: ";
            cin >> kode;
            tampilkanBooking(L, kode);
        } else if (pilihan == 0) {
            cout << "Keluar dari menu user." << endl;
        } else {
            cout << "Pilihan salah." << endl;
        }
    } while (pilihan != 0);
}
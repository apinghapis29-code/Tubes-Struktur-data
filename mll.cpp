#include "mll.h"
#include <iomanip>
#include <ctime>

// status booking dibanding waktu sekarang (tanggal format YYYY-MM-DD)
// I.S. data booking terdefinisi (tanggal YYYY-MM-DD, jamMulai dalam menit)
// F.S. mengembalikan "Akan Datang", "Sedang Berlangsung", atau "Selesai" dibanding waktu sekarang
string statusBooking(Booking data) {
    time_t sekarang = time(NULL);
    tm* waktu = localtime(&sekarang);

    char buf[11];
    strftime(buf, sizeof(buf), "%Y-%m-%d", waktu);
    string hariIni = buf;
    int menitSekarang = waktu->tm_hour * 60 + waktu->tm_min;
    int jamSelesai = data.jamMulai + (data.durasi * 60);

    // format YYYY-MM-DD bisa dibandingkan langsung sebagai string
    if (data.tanggal < hariIni) return "Selesai";
    if (data.tanggal > hariIni) return "Akan Datang";

    // tanggalnya hari ini, cek jamnya
    if (menitSekarang < data.jamMulai) return "Akan Datang";
    if (menitSekarang < jamSelesai) return "Sedang Berlangsung";
    return "Selesai";
}

// ubah huruf kecil jadi kapital
// I.S. teks terdefinisi
// F.S. mengembalikan teks dengan semua huruf a-z diganti A-Z, karakter lain tetap
string kapital(string teks) {
    string hasil = teks;
    for (int i = 0; i < (int)hasil.length(); i++) {
        if (hasil[i] >= 'a' && hasil[i] <= 'z') {
            hasil[i] = hasil[i] - 'a' + 'A';
        }
    }
    return hasil;
}

// bikin MLL kosong
// I.S. L sembarang
// F.S. L kosong (firstLapangan = NULL)
void createMLL(MLL &L) {
    L.firstLapangan = NULL;
}

// cari lapangan berdasarkan kode
// I.S. L terdefinisi, mungkin kosong
// F.S. mengembalikan alamat lapangan dengan kodeLapangan, NULL jika tidak ada
NodeLapangan* cariLapangan(MLL L, string kodeLapangan) {
    NodeLapangan* cek = L.firstLapangan;
    NodeLapangan* hasil = NULL;
    while (cek != NULL && hasil == NULL) {
        if (cek->info.kodeLapangan == kapital(kodeLapangan)) {
            hasil = cek;
        }
        cek = cek->next;
    }
    return hasil;
}

// tambah lapangan (admin)
// I.S. L terdefinisi, data lapangan terisi
// F.S. jika kode belum dipakai, data masuk di akhir list lapangan dan return true; jika dobel, L tetap dan return false
bool tambahLapangan(MLL &L, Lapangan data) {
    // kode selalu disimpan kapital
    data.kodeLapangan = kapital(data.kodeLapangan);

    // cek dulu, kode jangan sampai dobel
    if (cariLapangan(L, data.kodeLapangan) != NULL) {
        cout << "KODE SUDAH TERPAKAI!!" << endl;
        return false;
    }

    // bikin node baru
    NodeLapangan* baru = new NodeLapangan;
    baru->info = data;
    baru->next = NULL;
    baru->firstBooking = NULL;

    // kalau list kosong, jadi node pertama
    if (L.firstLapangan == NULL) {
        L.firstLapangan = baru;
    } else {
        // kalau sudah ada, taruh di paling belakang
        NodeLapangan* cek = L.firstLapangan;
        while (cek->next != NULL) {
            cek = cek->next;
        }
        cek->next = baru;
    }
    return true;
}

// hapus lapangan (admin)
// I.S. L terdefinisi, mungkin kosong
// F.S. lapangan kodeLapangan beserta semua booking-nya dihapus dan return true; jika tidak ada, L tetap dan return false
bool hapusLapangan(MLL &L, string kodeLapangan) {
    if (L.firstLapangan == NULL) {
        cout << "BELUM ADA LAPANGAN!!" << endl;
        return false;
    }

    // cari dulu lapangannya
    NodeLapangan* hapus = cariLapangan(L, kodeLapangan);
    if (hapus == NULL) {
        cout << "LAPANGAN TIDAK DITEMUKAN!!" << endl;
        return false;
    }

    // hapus semua booking di dalamnya dulu
    NodeBooking* boking = hapus->firstBooking;
    while (boking != NULL) {
        NodeBooking* nextBooking = boking->next;
        delete boking;
        boking = nextBooking;
    }

    // lepas lapangan dari rantai
    if (hapus == L.firstLapangan) {
        // kalau lapangan pertama
        L.firstLapangan = hapus->next;
    } else {
        // cari lapangan sebelumnya
        NodeLapangan* sebelum = L.firstLapangan;
        while (sebelum->next != hapus) {
            sebelum = sebelum->next;
        }
        sebelum->next = hapus->next;
    }

    delete hapus;
    cout << "LAPANGAN BERHASIL DIHAPUS!!" << endl;
    return true;
}

// tampilkan semua lapangan
// I.S. L terdefinisi, mungkin kosong
// F.S. semua lapangan tampil dalam tabel, atau pesan jika kosong
void tampilkanLapangan(MLL L) {
    if (L.firstLapangan == NULL) {
        cout << "BELUM ADA LAPANGAN!!" << endl;
        return;
    }

    cout << "\n========== DAFTAR LAPANGAN ==========" << endl;
    cout << "+----------+----------------------+--------------+-----------------+" << endl;
    cout << "| " << left << setw(8)  << "Kode"
         << " | " << setw(20) << "Nama"
         << " | " << setw(12) << "Jenis"
         << " | " << setw(15) << "Harga/Jam"
         << " |" << endl;
    cout << "+----------+----------------------+--------------+-----------------+" << endl;

    NodeLapangan* cek = L.firstLapangan;
    while (cek != NULL) {
        cout << "| " << left << setw(8)  << cek->info.kodeLapangan
             << " | " << setw(20) << cek->info.namaLapangan
             << " | " << setw(12) << cek->info.jenisOlahraga
             << " | " << setw(15) << ("Rp" + to_string((int)cek->info.hargaPerJam))
             << " |" << endl;
        cek = cek->next;
    }
    cout << "+----------+----------------------+--------------+-----------------+" << endl;
}

// tambah booking (user)
// I.S. L terdefinisi, data booking terisi (tanpa totalHarga)
// F.S. jika lapangan ada dan jadwal tidak bentrok, booking masuk di akhir list booking lapangan dengan totalHarga terhitung dan return true; selain itu L tetap dan return false
bool tambahBooking(MLL &L, string kodeLapangan, Booking data) {
    // cek lapangan ada atau tidak
    NodeLapangan* lapangan = cariLapangan(L, kodeLapangan);
    if (lapangan == NULL) {
        cout << "LAPANGAN TIDAK ADA!!" << endl;
        return false;
    }

    // cek bentrok jadwal
    int jamSelesai = data.jamMulai + (data.durasi * 60);
    NodeBooking* cek = lapangan->firstBooking;
    bool bentrok = false;
    while (cek != NULL && !bentrok) {
        if (cek->info.tanggal == data.tanggal) {
            int mulaiLama = cek->info.jamMulai;
            int selesaiLama = mulaiLama + (cek->info.durasi * 60);
            if (data.jamMulai < selesaiLama && jamSelesai > mulaiLama) {
                bentrok = true;
            }
        }
        cek = cek->next;
    }

    if (bentrok) {
        cout << "JADWAL BENTROK!!" << endl;
        return false;
    }

    // hitung total harga
    data.totalHarga = lapangan->info.hargaPerJam * data.durasi;

    // bikin node booking baru
    NodeBooking* baru = new NodeBooking;
    baru->info = data;
    baru->next = NULL;

    // taruh di akhir daftar booking
    if (lapangan->firstBooking == NULL) {
        lapangan->firstBooking = baru;
    } else {
        NodeBooking* bantu = lapangan->firstBooking;
        while (bantu->next != NULL) {
            bantu = bantu->next;
        }
        bantu->next = baru;
    }
    return true;
}

// hapus booking (batal)
// I.S. L terdefinisi
// F.S. booking yang cocok (nama, tanggal, jam) di lapangan kodeLapangan dihapus dan return true; jika tidak ada, L tetap dan return false
bool hapusBooking(MLL &L, string namaPelanggan, string kodeLapangan, string tanggal, int jamMulai) {
    NodeLapangan* cek = cariLapangan(L, kodeLapangan);
    if (cek == NULL) {
        cout << "LAPANGAN TIDAK ADA!!" << endl;
        return false;
    }

    // cari bookingnya
    NodeBooking* hapus = cek->firstBooking;
    NodeBooking* sebelum = NULL;
    bool ketemu = false;

    while (hapus != NULL && !ketemu) {
        if (kapital(hapus->info.namaPelanggan) == kapital(namaPelanggan) &&
            hapus->info.tanggal == tanggal &&
            hapus->info.jamMulai == jamMulai) {
            ketemu = true;
        } else {
            sebelum = hapus;
            hapus = hapus->next;
        }
    }

    if (!ketemu) {
        cout << "BOOKING TIDAK DITEMUKAN!!" << endl;
        return false;
    }

    // lepas dari rantai
    if (sebelum == NULL) {
        cek->firstBooking = hapus->next;
    } else {
        sebelum->next = hapus->next;
    }

    delete hapus;
    cout << "BOOKING BERHASIL DIBATALKAN!!" << endl;
    return true;
}

// cari booking
// I.S. L terdefinisi
// F.S. mengembalikan alamat booking yang cocok (nama, tanggal, jam) di lapangan kodeLapangan, NULL jika tidak ada
NodeBooking* cariBooking(MLL L, string kodeLapangan, string namaPelanggan, string tanggal, int jamMulai) {
    NodeLapangan* lapangan = cariLapangan(L, kodeLapangan);
    if (lapangan == NULL) {
        return NULL;
    }

    NodeBooking* cek = lapangan->firstBooking;
    NodeBooking* hasil = NULL;
    while (cek != NULL && hasil == NULL) {
        if (kapital(cek->info.namaPelanggan) == kapital(namaPelanggan) &&
            cek->info.tanggal == tanggal &&
            cek->info.jamMulai == jamMulai) {
            hasil = cek;
        }
        cek = cek->next;
    }
    return hasil;
}

// cek booking (tampil detail kalau ada)
// I.S. L terdefinisi
// F.S. detail booking yang cocok tampil dan return true; jika tidak ada, tampil pesan dan return false
bool cekBooking(MLL L, string namaPelanggan, string kodeLapangan, string tanggal, int jamMulai) {
    NodeBooking* hasil = cariBooking(L, kodeLapangan, namaPelanggan, tanggal, jamMulai);

    if (hasil == NULL) {
        cout << "BOOKING TIDAK DITEMUKAN!!" << endl;
        return false;
    }

    int jam = hasil->info.jamMulai / 60;
    int menit = hasil->info.jamMulai % 60;

    cout << "\n=== BOOKING DITEMUKAN ===" << endl;
    cout << "Kode Lapangan  : " << kodeLapangan << endl;
    cout << "Nama Pelanggan : " << hasil->info.namaPelanggan << endl;
    cout << "Tanggal        : " << hasil->info.tanggal << endl;
    cout << "Jam Mulai      : ";
    if (jam < 10) cout << "0";
    cout << jam << ":";
    if (menit < 10) cout << "0";
    cout << menit << endl;
    cout << "Durasi         : " << hasil->info.durasi << " jam" << endl;
    cout << "Total Harga    : Rp" << (int)hasil->info.totalHarga << endl;
    cout << "Status         : " << statusBooking(hasil->info) << endl;

    return true;
}

// tampilkan semua booking di satu lapangan
// I.S. L terdefinisi
// F.S. semua booking di lapangan kodeLapangan tampil dalam tabel beserta status, atau pesan jika lapangan/booking tidak ada
void tampilkanBooking(MLL L, string kodeLapangan) {
    NodeLapangan* lapangan = cariLapangan(L, kodeLapangan);
    if (lapangan == NULL) {
        cout << "LAPANGAN TIDAK ADA!!" << endl;
        return;
    }

    if (lapangan->firstBooking == NULL) {
        cout << "BELUM ADA BOOKING!!" << endl;
        return;
    }

    cout << "\n========== BOOKING " << lapangan->info.namaLapangan << " ==========" << endl;
    cout << "+--------------------+--------------+----------+----------+-----------------+--------------------+" << endl;
    cout << "| " << left << setw(18) << "Nama"
         << " | " << setw(12) << "Tanggal"
         << " | " << setw(8)  << "Jam"
         << " | " << setw(8)  << "Durasi"
         << " | " << setw(15) << "Total"
         << " | " << setw(18) << "Status"
         << " |" << endl;
    cout << "+--------------------+--------------+----------+----------+-----------------+--------------------+" << endl;

    NodeBooking* cek = lapangan->firstBooking;
    while (cek != NULL) {
        int jam = cek->info.jamMulai / 60;
        int menit = cek->info.jamMulai % 60;

        // susun dulu jadi string biar setw-nya tepat
        string jamStr = (jam < 10 ? "0" : "") + to_string(jam) + ":" +
                        (menit < 10 ? "0" : "") + to_string(menit);
        string durasiStr = to_string(cek->info.durasi) + " jam";
        string totalStr = "Rp" + to_string((int)cek->info.totalHarga);

        cout << "| " << left << setw(18) << cek->info.namaPelanggan
             << " | " << setw(12) << cek->info.tanggal
             << " | " << setw(8)  << jamStr
             << " | " << setw(8)  << durasiStr
             << " | " << setw(15) << totalStr
             << " | " << setw(18) << statusBooking(cek->info)
             << " |" << endl;

        cek = cek->next;
    }
    cout << "+--------------------+--------------+----------+----------+-----------------+--------------------+" << endl;
}
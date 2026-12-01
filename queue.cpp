#include "queue.h"
#include <iomanip>

// bikin queue kosong
// I.S. Q sembarang
// F.S. Q kosong (head = tail = NULL)
void createQueue(Queue &Q) {
    Q.head = NULL;
    Q.tail = NULL;
}

// cek queue kosong
// I.S. Q terdefinisi
// F.S. mengembalikan true jika Q kosong
bool isEmpty(Queue Q) {
    return Q.head == NULL;
}

// tambah antrean di belakang
// I.S. Q terdefinisi, mungkin kosong
// F.S. node baru (kodeLapangan, data) masuk di belakang Q (tail)
void enqueue(Queue &Q, string kodeLapangan, Booking data) {
    NodeQueue* baru = new NodeQueue;
    baru->kodeLapangan = kapital(kodeLapangan);
    baru->info = data;
    baru->next = NULL;

    if (isEmpty(Q)) {
        // antrean kosong
        Q.head = baru;
        Q.tail = baru;
    } else {
        // sambung di belakang
        Q.tail->next = baru;
        Q.tail = baru;
    }

    cout << "BERHASIL MASUK WAITING LIST!!" << endl;
}

// keluarkan antrean paling depan
// I.S. Q terdefinisi, mungkin kosong
// F.S. jika Q tidak kosong, node terdepan keluar dan isinya disimpan di kodeLapangan dan data; jika kosong, tampil pesan
void dequeue(Queue &Q, string &kodeLapangan, Booking &data) {
    if (isEmpty(Q)) {
        cout << "WAITING LIST KOSONG!!" << endl;
        return;
    }

    NodeQueue* hapus = Q.head;
    kodeLapangan = hapus->kodeLapangan;
    data = hapus->info;

    if (Q.head == Q.tail) {
        // cuma 1 node
        Q.head = NULL;
        Q.tail = NULL;
    } else {
        Q.head = Q.head->next;
    }

    delete hapus;
}

// batal waiting list (user berubah pikiran)
// I.S. Q terdefinisi, mungkin kosong
// F.S. node milik namaPelanggan di kodeLapangan dihapus dari Q dan return true; jika tidak ada, Q tetap dan return false
bool batalWaitingList(Queue &Q, string kodeLapangan, string namaPelanggan) {
    if (isEmpty(Q)) {
        cout << "WAITING LIST KOSONG!!" << endl;
        return false;
    }

    // cari dulu node-nya
    NodeQueue* hapus = Q.head;
    NodeQueue* sebelum = NULL;
    bool ketemu = false;

    while (hapus != NULL && !ketemu) {
        if (kapital(hapus->info.namaPelanggan) == kapital(namaPelanggan) &&
            hapus->kodeLapangan == kapital(kodeLapangan)) {
            ketemu = true;
        } else {
            sebelum = hapus;
            hapus = hapus->next;
        }
    }

    if (!ketemu) {
        cout << "ANTREAN TIDAK DITEMUKAN!!" << endl;
        return false;
    }

    // lepas dari rantai (queue ada head & tail, jadi ada 4 kasus)
    if (sebelum == NULL) {
        // node pertama
        Q.head = hapus->next;
        if (Q.head == NULL) {
            Q.tail = NULL;
        }
    } else if (hapus == Q.tail) {
        // node terakhir
        sebelum->next = NULL;
        Q.tail = sebelum;
    } else {
        // node tengah
        sebelum->next = hapus->next;
    }

    delete hapus;
    cout << "ANTREAN BERHASIL DIBATALKAN!!" << endl;
    return true;
}

// tampilkan semua antrean
// I.S. Q terdefinisi, mungkin kosong
// F.S. semua antrean tampil berurutan dari head, atau pesan jika kosong
void tampilkanAntrean(Queue Q) {
    if (isEmpty(Q)) {
        cout << "WAITING LIST KOSONG!!" << endl;
        return;
    }

    cout << "\n========== DAFTAR WAITING LIST ==========" << endl;
    cout << "+------+--------------------+----------+--------------+----------+----------+-----------------+" << endl;
    cout << "| " << left << setw(4)  << "No"
         << " | " << setw(18) << "Nama"
         << " | " << setw(8)  << "Kode"
         << " | " << setw(12) << "Tanggal"
         << " | " << setw(8)  << "Jam"
         << " | " << setw(8)  << "Durasi"
         << " | " << setw(15) << "Total"
         << " |" << endl;
    cout << "+------+--------------------+----------+--------------+----------+----------+-----------------+" << endl;

    NodeQueue* cek = Q.head;
    int nomor = 1;

    while (cek != NULL) {
        int jam = cek->info.jamMulai / 60;
        int menit = cek->info.jamMulai % 60;

        string jamStr = (jam < 10 ? "0" : "") + to_string(jam) + ":" +
                        (menit < 10 ? "0" : "") + to_string(menit);
        string durasiStr = to_string(cek->info.durasi) + " jam";
        string totalStr = "Rp" + to_string((int)cek->info.totalHarga);

        cout << "| " << left << setw(4)  << nomor
             << " | " << setw(18) << cek->info.namaPelanggan
             << " | " << setw(8)  << cek->kodeLapangan
             << " | " << setw(12) << cek->info.tanggal
             << " | " << setw(8)  << jamStr
             << " | " << setw(8)  << durasiStr
             << " | " << setw(15) << totalStr
             << " |" << endl;

        cek = cek->next;
        nomor++;
    }
    cout << "+------+--------------------+----------+--------------+----------+----------+-----------------+" << endl;
}
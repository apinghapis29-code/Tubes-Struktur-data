#include "menu.h"

// I.S. program belum berjalan
// F.S. data dimuat dari data.txt, menu dijalankan, lalu data disimpan kembali ke data.txt
int main() {
    MLL daftarLapangan;
    Queue antrean;

    // bikin list dan queue kosong
    createMLL(daftarLapangan);
    createQueue(antrean);

    // muat data
    muatData(daftarLapangan, antrean);

    // jalankan menu utama
    menuUtama(daftarLapangan, antrean);

    // simpan data
    simpanData(daftarLapangan, antrean);

    return 0;
}
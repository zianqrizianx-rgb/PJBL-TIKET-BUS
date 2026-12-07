
#include <iostream>
#include <string>
using namespace std;

// Fungsi menampilkan menu tiket
int menuTiket() {
    cout << "==================================" << endl;
    cout << "       PROGRAM PEMESANAN BUS      " << endl;
    cout << "==================================" << endl;
    cout << "1. Malang - Surabaya" << endl;
    cout << "   Harga : Rp 35000" << endl;
    cout << "2. Malang - Pasuruan" << endl;
    cout << "   Harga : Rp 20000" << endl;
    cout << "3. Malang - Jombang" << endl;
    cout << "   Harga : Rp 25000" << endl;
    cout << "==================================" << endl;

    return 0;
}

// Fungsi menghitung total pembelian
int hitungTotal(int harga, int jumlah) {
    return harga * jumlah;
}

// Fungsi menghitung diskon
int hitungDiskon(int total) {
    if (total >= 100000) {
        return total * 1 / 100;
    } else {
        return 0;
    }
}

int main() {
    const int MAKS = 100;

    int pilihan, jumlah, harga;
    int total, diskon, bayar;
    int jumlahTransaksi = 0;
    int totalPendapatan = 0;
    char ulang;

    // Array tujuan dan harga
    string daftarTujuan[3] = {
        "Malang - Surabaya",
        "Malang - Pasuruan",
        "Malang - Jombang"
    };

    int daftarHarga[3] = {
        35000, 20000, 25000
    };

    // Array riwayat pemesanan
    string riwayatTujuan[MAKS];
    string riwayatNama[MAKS];
    int riwayatUmur[MAKS];
    int riwayatJumlah[MAKS];
    int riwayatHarga[MAKS];
    int riwayatTotal[MAKS];
    int riwayatDiskon[MAKS];
    int riwayatBayar[MAKS];

    do {
        menuTiket();

        cout << "Pilih tujuan (1-3) : ";
        cin >> pilihan;

        if (pilihan < 1 || pilihan > 3) {
            cout << "Pilihan tidak tersedia!" << endl;
        } else {
            string tujuan = daftarTujuan[pilihan - 1];
            harga = daftarHarga[pilihan - 1];

            cout << "Jumlah penumpang : ";
            cin >> jumlah;

            if (jumlah <= 0) {
                cout << "Jumlah penumpang tidak valid!" << endl;
            } else if (jumlahTransaksi + jumlah > MAKS) {
                cout << "Batas penyimpanan penumpang tercapai!" << endl;
            } else {
                total = 0;

                // Input data setiap penumpang
                for (int i = 0; i < jumlah; i++) {
                    string nama;
                    int umur;
                    int hargaPenumpang;

                    cout << endl;
                    cout << "Penumpang ke-" << i + 1 << endl;

                    cout << "Nama penumpang : ";
                    cin.ignore();
                    getline(cin, nama);

                    cout << "Umur penumpang : ";
                    cin >> umur;

                    if (umur < 5 || umur > 50) {
                        hargaPenumpang = harga / 2;
                        cout << "Harga mendapat potongan 50%" << endl;
                    } else {
                        hargaPenumpang = harga;
                    }

                    // Menyimpan data penumpang
                    riwayatTujuan[jumlahTransaksi] = tujuan;
                    riwayatNama[jumlahTransaksi] = nama;
                    riwayatUmur[jumlahTransaksi] = umur;
                    riwayatJumlah[jumlahTransaksi] = 1;
                    riwayatHarga[jumlahTransaksi] = hargaPenumpang;
                    riwayatTotal[jumlahTransaksi] = hargaPenumpang;
                    riwayatDiskon[jumlahTransaksi] = 0;
                    riwayatBayar[jumlahTransaksi] = hargaPenumpang;

                    total += hargaPenumpang;
                    jumlahTransaksi++;
                }

                // Menghitung diskon pembelian
                diskon = hitungDiskon(total);
                bayar = total - diskon;

                // Menampilkan struk
                cout << endl;
                cout << "========== STRUK TIKET ==========" << endl;
                cout << "Tujuan           : " << tujuan << endl;
                cout << "Jumlah penumpang : " << jumlah << endl;
                cout << "Total pembelian  : Rp " << total << endl;
                cout << "Diskon 1%        : Rp " << diskon << endl;
                cout << "Total pembayaran : Rp " << bayar << endl;
                cout << "=================================" << endl;

                // Menyimpan total pembayaran pada transaksi terakhir
                riwayatDiskon[jumlahTransaksi - 1] = diskon;
                riwayatBayar[jumlahTransaksi - 1] = bayar;

                totalPendapatan += bayar;
            }
        }

        if (jumlahTransaksi < MAKS) {
            cout << endl;
            cout << "Pesan tiket lagi? (y/n) : ";
            cin >> ulang;
        } else {
            cout << "Batas pemesanan tercapai!" << endl;
            ulang = 'n';
        }

    } while ((ulang == 'y' || ulang == 'Y') &&
             jumlahTransaksi < MAKS);

    // Menampilkan daftar pemesanan
    cout << endl;
    cout << "========= DAFTAR PEMESANAN =========" << endl;

    for (int i = 0; i < jumlahTransaksi; i++) {
        cout << endl;
        cout << "Penumpang ke-" << i + 1 << endl;
        cout << "Nama             : " << riwayatNama[i] << endl;
        cout << "Umur             : " << riwayatUmur[i] << " tahun" << endl;
        cout << "Tujuan           : " << riwayatTujuan[i] << endl;
        cout << "Harga tiket      : Rp " << riwayatHarga[i] << endl;
        cout << "------------------------------------" << endl;
    }

    // Rekap transaksi
    cout << endl;
    cout << "========= REKAP TRANSAKSI =========" << endl;
    cout << "Jumlah penumpang : " << jumlahTransaksi << endl;
    cout << "Total pendapatan : Rp " << totalPendapatan << endl;
    cout << "===================================" << endl;

    cout << "Terima kasih telah memesan tiket!" << endl;

    return 0;
}

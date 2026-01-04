#include <iostream>
#include <iomanip>   // untuk setw, setprecision
using namespace std;

int main() {
    const int MAKS_BARANG = 100;

    // Data katalog minimarket (bisa dianggap sebagai "database" sederhana)
    string kodeBarang[]  = {"A01", "A02", "B01", "B02", "C01"};
    string namaBarang[]  = {"Indomie Goreng", "Gula 1kg", "Minyak 1L", "Susu UHT", "Teh Celup"};
    int    hargaBarang[] = {3500,           14000,       18000,       12000,      6000};
    int jumlahJenis = 5;

    // Data transaksi (disimpan dalam array)
    string beliKode[MAKS_BARANG];
    string beliNama[MAKS_BARANG];
    int    beliHarga[MAKS_BARANG];
    int    beliQty[MAKS_BARANG];
    int    beliSubTotal[MAKS_BARANG];

    char lagi = 'Y';
    int jumlahBeli = 0;
    int totalBelanja = 0;
    string namaKasir, namaPembeli;
    char metodeBayar;
    int bayar, kembalian;
    double diskon = 0.0;

    cout << "===== PROGRAM KASIR MINIMARKET =====\n";
    cout << "Masukkan nama kasir   : ";
    getline(cin, namaKasir);
    cout << "Masukkan nama pembeli : ";
    getline(cin, namaPembeli);
    cout << "====================================\n\n";

    // Tampilkan katalog barang
    cout << left << setw(8) << "Kode"
         << left << setw(20) << "Nama Barang"
         << right << setw(10) << "Harga" << endl;
    cout << "--------------------------------------------\n";
    for (int i = 0; i < jumlahJenis; i++) {
        cout << left << setw(8) << kodeBarang[i]
             << left << setw(20) << namaBarang[i]
             << right << setw(10) << hargaBarang[i] << endl;
    }
    cout << "--------------------------------------------\n\n";

    // Input pembelian (perulangan dan array)
    while ((lagi == 'Y' || lagi == 'y') && jumlahBeli < MAKS_BARANG) {
        string kode;
        int qty;
        bool ditemukan = false;

        cout << "Masukkan kode barang : ";
        cin >> kode;
        cout << "Masukkan jumlah      : ";
        cin >> qty;

        // Cari barang berdasarkan kode (loop + if)
        for (int i = 0; i < jumlahJenis; i++) {
            if (kode == kodeBarang[i]) {
                beliKode[jumlahBeli] = kodeBarang[i];
                beliNama[jumlahBeli] = namaBarang[i];
                beliHarga[jumlahBeli] = hargaBarang[i];
                beliQty[jumlahBeli] = qty;
                beliSubTotal[jumlahBeli] = hargaBarang[i] * qty;

                totalBelanja += beliSubTotal[jumlahBeli];
                jumlahBeli++;
                ditemukan = true;
                break;
            }
        }

        if (!ditemukan) {
            cout << "Kode barang tidak ditemukan!\n";
        }

        cout << "Tambah barang lagi? (Y/T): ";
        cin >> lagi;
        cout << endl;
    }

    // Hitung diskon berdasarkan total belanja (percabangan if)
    if (totalBelanja >= 200000) {
        diskon = 0.1;     // 10%
    } else if (totalBelanja >= 100000) {
        diskon = 0.05;    // 5%
    } else {
        diskon = 0.0;
    }

    int nominalDiskon = static_cast<int>(totalBelanja * diskon);
    int totalSetelahDiskon = totalBelanja - nominalDiskon;

    // Pilih metode bayar (switch)
    cout << "Pilih metode pembayaran:\n";
    cout << "1. Tunai\n";
    cout << "2. Non-Tunai (QR/Transfer)\n";
    cout << "Masukkan pilihan (1/2): ";
    cin >> metodeBayar;

    switch (metodeBayar) {
        case '1':
            cout << "Metode: Tunai\n";
            break;
        case '2':
            cout << "Metode: Non-Tunai\n";
            break;
        default:
            cout << "Pilihan tidak dikenal, dianggap Tunai.\n";
            metodeBayar = '1';
            break;
    }

    // Cetak struk
    cout << "\n============= STRUK PEMBAYARAN =============\n";
    cout << "Kasir   : " << namaKasir << endl;
    cout << "Pembeli : " << namaPembeli << endl;
    cout << "--------------------------------------------\n";
    cout << left << setw(4)  << "No"
         << left << setw(10) << "Kode"
         << left << setw(18) << "Nama"
         << right << setw(4) << "Qty"
         << right << setw(10) << "Harga"
         << right << setw(12) << "Subtotal" << endl;
    cout << "--------------------------------------------\n";

    for (int i = 0; i < jumlahBeli; i++) {
        cout << left << setw(4)  << i + 1
             << left << setw(10) << beliKode[i]
             << left << setw(18) << beliNama[i]
             << right << setw(4) << beliQty[i]
             << right << setw(10) << beliHarga[i]
             << right << setw(12) << beliSubTotal[i] << endl;
    }

    cout << "--------------------------------------------\n";
    cout << setw(30) << left << "Total Belanja"
         << setw(16) << right << totalBelanja << endl;
    cout << setw(30) << left << "Diskon"
         << setw(16) << right << nominalDiskon << endl;
    cout << setw(30) << left << "Total Bayar"
         << setw(16) << right << totalSetelahDiskon << endl;

    if (metodeBayar == '1') {
        cout << "Bayar tunai : ";
        cin >> bayar;
        kembalian = bayar - totalSetelahDiskon;
        cout << "Kembalian   : " << kembalian << endl;
    } else {
        cout << "Silakan bayar sesuai total melalui QR/Transfer.\n";
    }

    cout << "============================================\n";
    cout << "Terima kasih telah berbelanja!\n";

    return 0;
}

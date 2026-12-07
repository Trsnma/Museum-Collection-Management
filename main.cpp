/*file : main.cpp*/
#include <iostream>
#include "museum.h"

using namespace std;

void isiDataContoh(ListMuseum &L) {
    address p;

    insertMuseum(L, createMuseum("Museum Nasional", "Jakarta", 1778));
    insertMuseum(L, createMuseum("Museum Geologi", "Bandung", 1929));
    insertMuseum(L, createMuseum("Museum Sonobudoyo", "Yogyakarta", 1935));

    p = findMuseum(L, "Museum Nasional");
    insertKoleksi(p, createKoleksi("Arca Ganesha", 1300, "Arkeologi", "Baik"));
    insertKoleksi(p, createKoleksi("Prasasti Kedukan Bukit", 682, "Prasasti", "Rusak Ringan"));
    insertKoleksi(p, createKoleksi("Keris Pusaka", 1700, "Etnografi", "Baik"));

    p = findMuseum(L, "Museum Geologi");
    insertKoleksi(p, createKoleksi("Fosil Stegodon", 1950, "Paleontologi", "Rusak Berat"));
    insertKoleksi(p, createKoleksi("Batuan Vulkanik", 1980, "Geologi", "Baik"));

    p = findMuseum(L, "Museum Sonobudoyo");
    insertKoleksi(p, createKoleksi("Wayang Kulit", 1900, "Etnografi", "Baik"));
}

void tampilMenu() {
    cout << endl;
    cout << "===== MUSEUM COLLECTION MANAGEMENT =====" << endl;
    cout << " 1. Tambah museum" << endl;
    cout << " 2. Cari museum" << endl;
    cout << " 3. Tampilkan semua museum" << endl;
    cout << " 4. Hapus museum" << endl;
    cout << " 5. Tambah koleksi ke museum" << endl;
    cout << " 6. Cari koleksi pada museum" << endl;
    cout << " 7. Tampilkan koleksi sebuah museum" << endl;
    cout << " 8. Hapus koleksi dari museum" << endl;
    cout << " 9. Tampilkan seluruh data (printAll)" << endl;
    cout << "10. Jumlah koleksi sebuah museum" << endl;
    cout << "11. Cari koleksi berdasarkan kategori" << endl;
    cout << "12. Isi data contoh" << endl;
    cout << "13. Operasi lanjutan museum (First / Last / After)" << endl;
    cout << "14. Operasi lanjutan koleksi (First / Last / After)" << endl;
    cout << "15. Urutkan koleksi sebuah museum berdasarkan nama" << endl;
    cout << " 0. Keluar" << endl;
    cout << "Pilih menu : ";
}

void menuLanjutanMuseum(ListMuseum &L) {
    int pilih, tahun;
    string nama, kota, namaPrec;
    address p, prec, hapus;

    cout << "--- OPERASI LANJUTAN MUSEUM ---" << endl;
    cout << "1. Sisip museum di awal   (insertFirstMuseum)" << endl;
    cout << "2. Sisip museum di akhir  (insertLastMuseum)" << endl;
    cout << "3. Sisip museum setelah museum tertentu (insertAfterMuseum)" << endl;
    cout << "4. Hapus museum pertama   (deleteFirstMuseum)" << endl;
    cout << "5. Hapus museum terakhir  (deleteLastMuseum)" << endl;
    cout << "6. Hapus museum setelah museum tertentu (deleteAfterMuseum)" << endl;
    cout << "0. Kembali" << endl;
    cout << "Pilih : ";
    cin >> pilih;
    cin.ignore();

    if (pilih >= 1 && pilih <= 3) {
        cout << "Nama museum   : ";
        getline(cin, nama);
        cout << "Kota          : ";
        getline(cin, kota);
        cout << "Tahun berdiri : ";
        cin >> tahun;
        cin.ignore();
        p = createMuseum(nama, kota, tahun);
        if (pilih == 1) {
            insertFirstMuseum(L, p);
        } else if (pilih == 2) {
            insertLastMuseum(L, p);
        } else {
            cout << "Disisipkan setelah museum : ";
            getline(cin, namaPrec);
            prec = findMuseum(L, namaPrec);
            insertAfterMusem(L, p, prec);
        }
    } else if (pilih >= 4 && pilih <= 6) {
        hapus = nullptr;
        if (pilih == 4) {
            deleteFirstMuseum(L, hapus);
        } else if (pilih == 5) {
            deleteLastMuseum(L, hapus);
        } else {
            cout << "Hapus museum setelah museum : ";
            getline(cin, namaPrec);
            prec = findMuseum(L, namaPrec);
            deleteAfterMuseum(L, hapus, prec);
        }
        if (hapus != nullptr) {
            dealokasiMuseum(hapus);     /* museum beserta seluruh koleksinya dibuang */
        }
    } else if (pilih != 0) {
        cout << "Menu tidak valid." << endl;
    }
}

void menuLanjutanKoleksi(ListMuseum &L) {
    int pilih, tahun;
    string nama, kategori, kondisi, namaPrec;
    address p;
    addressKoleksi q, prec, hapus;

    cout << "Nama museum : ";
    getline(cin, nama);
    p = findMuseum(L, nama);
    if (p == nullptr) {
        cout << "Museum tidak ditemukan." << endl;
    } else {
        cout << "--- OPERASI LANJUTAN KOLEKSI (" << p->info.nama << ") ---" << endl;
        cout << "1. Sisip koleksi di awal   (insertFirstKoleksi)" << endl;
        cout << "2. Sisip koleksi di akhir  (insertLastKoleksi)" << endl;
        cout << "3. Sisip koleksi setelah koleksi tertentu (insertAfterKoleksi)" << endl;
        cout << "4. Hapus koleksi pertama   (deleteFirstKoleksi)" << endl;
        cout << "5. Hapus koleksi terakhir  (deleteLastKoleksi)" << endl;
        cout << "6. Hapus koleksi setelah koleksi tertentu (deleteAfterKoleksi)" << endl;
        cout << "0. Kembali" << endl;
        cout << "Pilih : ";
        cin >> pilih;
        cin.ignore();

        if (pilih >= 1 && pilih <= 3) {
            cout << "Nama koleksi  : ";
            getline(cin, nama);
            cout << "Tahun koleksi : ";
            cin >> tahun;
            cin.ignore();
            cout << "Kategori      : ";
            getline(cin, kategori);
            cout << "Kondisi (Baik / Rusak Ringan / Rusak Berat) : ";
            getline(cin, kondisi);
            q = createKoleksi(nama, tahun, kategori, kondisi);
            if (pilih == 1) {
                insertFirstKoleksi(p, q);
            } else if (pilih == 2) {
                insertLastKoleksi(p, q);
            } else {
                cout << "Disisipkan setelah koleksi : ";
                getline(cin, namaPrec);
                prec = findKoleksi(p, namaPrec);
                insertAFterKoleksi(p, q, prec);
            }
        } else if (pilih >= 4 && pilih <= 6) {
            hapus = nullptr;
            if (pilih == 4) {
                deleteFirstKoleksi(p, hapus);
            } else if (pilih == 5) {
                deleteLastKoleksi(p, hapus);
            } else {
                cout << "Hapus koleksi setelah koleksi : ";
                getline(cin, namaPrec);
                prec = findKoleksi(p, namaPrec);
                deleteAfterKoleksi(p, hapus, prec);
            }
            if (hapus != nullptr) {
                cout << "Koleksi " << hapus->info.nama << " berhasil dihapus." << endl;
                dealokasiKoleksi(hapus);
            }
        } else if (pilih != 0) {
            cout << "Menu tidak valid." << endl;
        }
    }
}

int main() {
    ListMuseum L;
    address p;
    addressKoleksi q;
    string nama, kota, kategori, kondisi;
    int tahun, pilihan;

    createListMuseum(L);

    do {
        tampilMenu();
        cin >> pilihan;
        cin.ignore();
        cout << endl;

        if (pilihan == 1) {
            cout << "Nama museum   : ";
            getline(cin, nama);
            cout << "Kota          : ";
            getline(cin, kota);
            cout << "Tahun berdiri : ";
            cin >> tahun;
            cin.ignore();
            p = createMuseum(nama, kota, tahun);
            insertMuseum(L, p);

        } else if (pilihan == 2) {
            cout << "Nama museum yang dicari : ";
            getline(cin, nama);
            if (isEmptyMuseum(L)) {
                cout << "Daftar museum kosong." << endl;
            } else {
                p = findMuseum(L, nama);
                if (p == nullptr) {
                    cout << "Museum tidak ditemukan." << endl;
                } else {
                    cout << "Ditemukan : " << p->info.nama << " | " << p->info.kota
                         << " | " << p->info.tahun_berdiri
                         << " | " << countKoleksi(p) << " koleksi" << endl;
                }
            }

        } else if (pilihan == 3) {
            printMuseum(L);

        } else if (pilihan == 4) {
            cout << "Nama museum yang dihapus : ";
            getline(cin, nama);
            deleteMuseum(L, nama);

        } else if (pilihan == 5) {
            cout << "Nama museum tujuan : ";
            getline(cin, nama);
            p = findMuseum(L, nama);
            if (p == nullptr) {
                cout << "Museum tidak ditemukan." << endl;
            } else {
                cout << "Nama koleksi  : ";
                getline(cin, nama);
                cout << "Tahun koleksi : ";
                cin >> tahun;
                cin.ignore();
                cout << "Kategori      : ";
                getline(cin, kategori);
                cout << "Kondisi (Baik / Rusak Ringan / Rusak Berat) : ";
                getline(cin, kondisi);
                q = createKoleksi(nama, tahun, kategori, kondisi);
                insertKoleksi(p, q);
            }

        } else if (pilihan == 6) {
            cout << "Nama museum : ";
            getline(cin, nama);
            p = findMuseum(L, nama);
            if (p == nullptr) {
                cout << "Museum tidak ditemukan." << endl;
            } else if (isEmptyKoleksi(p)) {
                cout << "Museum ini belum memiliki koleksi." << endl;
            } else {
                cout << "Nama koleksi yang dicari : ";
                getline(cin, nama);
                q = findKoleksi(p, nama);
                if (q == nullptr) {
                    cout << "Koleksi tidak ditemukan." << endl;
                } else {
                    cout << "Ditemukan : " << q->info.nama << " | Tahun: " << q->info.tahun
                         << " | Kategori: " << q->info.kategori
                         << " | Kondisi: " << q->info.kondisi << endl;
                }
            }

        } else if (pilihan == 7) {
            cout << "Nama museum : ";
            getline(cin, nama);
            p = findMuseum(L, nama);
            printKoleksi(p);

        } else if (pilihan == 8) {
            cout << "Nama museum : ";
            getline(cin, nama);
            p = findMuseum(L, nama);
            if (p == nullptr) {
                cout << "Museum tidak ditemukan." << endl;
            } else {
                cout << "Nama koleksi yang dihapus : ";
                getline(cin, nama);
                deleteKoleksi(p, nama);
            }

        } else if (pilihan == 9) {
            printAll(L);

        } else if (pilihan == 10) {
            cout << "Nama museum : ";
            getline(cin, nama);
            p = findMuseum(L, nama);
            if (p == nullptr) {
                cout << "Museum tidak ditemukan." << endl;
            } else {
                cout << p->info.nama << " memiliki " << countKoleksi(p)
                     << " koleksi." << endl;
            }

        } else if (pilihan == 11) {
            cout << "Kategori : ";
            getline(cin, kategori);
            cariKategori(L, kategori);

        } else if (pilihan == 12) {
            isiDataContoh(L);

        } else if (pilihan == 13) {
            menuLanjutanMuseum(L);

        } else if (pilihan == 14) {
            menuLanjutanKoleksi(L);

        } else if (pilihan == 15) {
            cout << "Nama museum : ";
            getline(cin, nama);
            p = findMuseum(L, nama);
            sortKoleksi(p);
            if (p != nullptr) {
                printKoleksi(p);
            }

        } else if (pilihan == 0) {
            cout << "Terima kasih." << endl;

        } else {
            cout << "Menu tidak valid." << endl;
        }

    } while (pilihan != 0);

    deleteAll(L);
    return 0;
}
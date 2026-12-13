#include <iostream>
#include "museum.h"

using namespace std;

void tampilMenu() {
    cout << endl;
    cout << "======================================" << endl;
    cout << "   MUSEUM COLLECTION MANAGEMENT" << endl;
    cout << "======================================" << endl;
    cout << "[ MUSEUM ]" << endl;
    cout << " 1. Tambah museum" << endl;
    cout << " 2. Tampilkan semua museum" << endl;
    cout << " 3. Cari museum" << endl;
    cout << " 4. Hapus museum" << endl;
    cout << " 5. Operasi lanjutan museum (First / Last / After)" << endl;
    cout << "======================================" << endl;
    cout << "[ KOLEKSI ]" << endl;
    cout << " 6. Tambah koleksi ke museum" << endl;
    cout << " 7. Tampilkan koleksi sebuah museum" << endl;
    cout << " 8. Cari koleksi pada museum" << endl;
    cout << " 9. Hapus koleksi dari museum" << endl;
    cout << "10. Operasi lanjutan koleksi (First / Last / After)" << endl;
    cout << "======================================" << endl;
    cout << "[ LAPORAN & PENCARIAN ]" << endl;
    cout << "11. Tampilkan seluruh data (printAll)" << endl;
    cout << "12. Jumlah koleksi sebuah museum" << endl;
    cout << "13. Cari koleksi berdasarkan kategori" << endl;
    cout << "14. Urutkan museum berdasarkan jumlah koleksi" << endl;
    cout << "======================================" << endl;
    cout << "[ LAINNYA ]" << endl;
    cout << "15. Isi data contoh" << endl;
    cout << " 0. Keluar" << endl;
    cout << "======================================" << endl;
    cout << " * Input teks tanpa spasi, pakai _ (contoh: Museum_Nasional)" << endl;
    cout << " * Pada input nama, ketik 0 untuk membatalkan" << endl;
    cout << "======================================" << endl;
    cout << "Pilih menu : ";
}

void menuLanjutanMuseum(ListMuseum &L) {
    int pilih, tahun;
    string nama, kota, namaPrec;
    address p, prec, hapus;
    bool batal;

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

    if (pilih >= 1 && pilih <= 3) {
        batal = false;
        prec = nullptr;
        if (pilih == 3) {
            tampilDaftarNamaMuseum(L);
            cout << "Disisipkan setelah museum (ketik 0 untuk batal) : ";
            cin >> namaPrec;
            if (namaPrec == "0") {
                cout << "Penambahan museum dibatalkan." << endl;
                batal = true;
            } else {
                prec = findMuseum(L, namaPrec);
                if (prec == nullptr) {
                    cout << "Museum acuan tidak ditemukan." << endl;
                    batal = true;
                }
            }
        }
        if (!batal) {
            cout << "Nama museum (ketik 0 untuk batal) : ";
            cin >> nama;
            if (nama == "0") {
                cout << "Penambahan museum dibatalkan." << endl;
            } else {
                cout << "Kota          : ";
                cin >> kota;
                cout << "Tahun berdiri : ";
                cin >> tahun;
                p = createMuseum(nama, kota, tahun);
                if (pilih == 1) {
                    insertFirstMuseum(L, p);
                } else if (pilih == 2) {
                    insertLastMuseum(L, p);
                } else {
                    insertAfterMusem(L, p, prec);
                }
            }
        }
    } else if (pilih >= 4 && pilih <= 6) {
        batal = false;
        hapus = nullptr;
        prec = nullptr;
        if (pilih == 6) {
            tampilDaftarNamaMuseum(L);
            cout << "Hapus museum setelah museum (ketik 0 untuk batal) : ";
            cin >> namaPrec;
            if (namaPrec == "0") {
                cout << "Penghapusan museum dibatalkan." << endl;
                batal = true;
            } else {
                prec = findMuseum(L, namaPrec);
                if (prec == nullptr) {
                    cout << "Museum acuan tidak ditemukan." << endl;
                    batal = true;
                }
            }
        }
        if (!batal) {
            if (pilih == 4) {
                deleteFirstMuseum(L, hapus);
            } else if (pilih == 5) {
                deleteLastMuseum(L, hapus);
            } else {
                deleteAfterMuseum(L, hapus, prec);
            }
            if (hapus != nullptr) {
                dealokasiMuseum(hapus);     /* museum beserta seluruh koleksinya dibuang */
            }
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
    bool batal;

    tampilDaftarNamaMuseum(L);
    cout << "Nama museum (ketik 0 untuk batal) : ";
    cin >> nama;
    if (nama == "0") {
        cout << "Dibatalkan." << endl;
        return;
    }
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

        if (pilih >= 1 && pilih <= 3) {
            batal = false;
            prec = nullptr;
            if (pilih == 3) {
                printKoleksi(p);
                cout << "Disisipkan setelah koleksi (ketik 0 untuk batal) : ";
                cin >> namaPrec;
                if (namaPrec == "0") {
                    cout << "Penambahan koleksi dibatalkan." << endl;
                    batal = true;
                } else {
                    prec = findKoleksi(p, namaPrec);
                    if (prec == nullptr) {
                        cout << "Koleksi acuan tidak ditemukan." << endl;
                        batal = true;
                    }
                }
            }
            if (!batal) {
                cout << "Nama koleksi (ketik 0 untuk batal) : ";
                cin >> nama;
                if (nama == "0") {
                    cout << "Penambahan koleksi dibatalkan." << endl;
                } else {
                    cout << "Tahun koleksi : ";
                    cin >> tahun;
                    tampilDaftarKategori(L);
                    cout << "Kategori (pilih dari daftar atau ketik kategori baru) : ";
                    cin >> kategori;
                    cout << "Kondisi (Baik / Rusak_Ringan / Rusak_Berat) : ";
                    cin >> kondisi;
                    q = createKoleksi(nama, tahun, kategori, kondisi);
                    if (pilih == 1) {
                        insertFirstKoleksi(p, q);
                    } else if (pilih == 2) {
                        insertLastKoleksi(p, q);
                    } else {
                        insertAFterKoleksi(p, q, prec);
                    }
                }
            }
        } else if (pilih >= 4 && pilih <= 6) {
            batal = false;
            hapus = nullptr;
            prec = nullptr;
            if (pilih == 6) {
                printKoleksi(p);
                cout << "Hapus koleksi setelah koleksi (ketik 0 untuk batal) : ";
                cin >> namaPrec;
                if (namaPrec == "0") {
                    cout << "Penghapusan koleksi dibatalkan." << endl;
                    batal = true;
                } else {
                    prec = findKoleksi(p, namaPrec);
                    if (prec == nullptr) {
                        cout << "Koleksi acuan tidak ditemukan." << endl;
                        batal = true;
                    }
                }
            }
            if (!batal) {
                if (pilih == 4) {
                    deleteFirstKoleksi(p, hapus);
                } else if (pilih == 5) {
                    deleteLastKoleksi(p, hapus);
                } else {
                    deleteAfterKoleksi(p, hapus, prec);
                }
                if (hapus != nullptr) {
                    cout << "Koleksi " << hapus->info.nama << " berhasil dihapus." << endl;
                    dealokasiKoleksi(hapus);
                }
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
    int tahun, pilihan, pilihUrut;

    createListMuseum(L);

    do {
        tampilMenu();
        cin >> pilihan;
        cout << endl;

        if (pilihan == 1) {
            tampilDaftarNamaMuseum(L);
            cout << "Nama museum baru (ketik 0 untuk batal) : ";
            cin >> nama;
            if (nama == "0") {
                cout << "Penambahan museum dibatalkan." << endl;
            } else {
                cout << "Kota          : ";
                cin >> kota;
                cout << "Tahun berdiri : ";
                cin >> tahun;
                p = createMuseum(nama, kota, tahun);
                insertMuseum(L, p);
            }

        } else if (pilihan == 3) {
            if (isEmptyMuseum(L)) {
                cout << "Daftar museum kosong." << endl;
            } else {
                tampilDaftarNamaMuseum(L);
                cout << "Nama museum yang dicari (ketik 0 untuk batal) : ";
                cin >> nama;
                if (nama == "0") {
                    cout << "Pencarian museum dibatalkan." << endl;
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
            }

        } else if (pilihan == 2) {
            printMuseum(L);

        } else if (pilihan == 4) {
            tampilDaftarNamaMuseum(L);
            cout << "Nama museum yang dihapus (ketik 0 untuk batal) : ";
            cin >> nama;
            if (nama == "0") {
                cout << "Penghapusan museum dibatalkan." << endl;
            } else {
                deleteMuseum(L, nama);
            }

        } else if (pilihan == 6) {
            tampilDaftarNamaMuseum(L);
            cout << "Nama museum tujuan (ketik 0 untuk batal) : ";
            cin >> nama;
            if (nama == "0") {
                cout << "Penambahan koleksi dibatalkan." << endl;
            } else {
                p = findMuseum(L, nama);
                if (p == nullptr) {
                    cout << "Museum tidak ditemukan." << endl;
                } else {
                    cout << "Koleksi yang sudah ada di " << p->info.nama << " :" << endl;
                    printKoleksi(p);
                    cout << "Nama koleksi baru (ketik 0 untuk batal) : ";
                    cin >> nama;
                    if (nama == "0") {
                        cout << "Penambahan koleksi dibatalkan." << endl;
                    } else {
                        cout << "Tahun koleksi : ";
                        cin >> tahun;
                        tampilDaftarKategori(L);
                        cout << "Kategori (pilih dari daftar atau ketik kategori baru) : ";
                        cin >> kategori;
                        cout << "Kondisi (Baik / Rusak_Ringan / Rusak_Berat) : ";
                        cin >> kondisi;
                        q = createKoleksi(nama, tahun, kategori, kondisi);
                        insertKoleksi(p, q);
                    }
                }
            }

        } else if (pilihan == 8) {
            tampilDaftarNamaMuseum(L);
            cout << "Nama museum (ketik 0 untuk batal) : ";
            cin >> nama;
            if (nama == "0") {
                cout << "Pencarian koleksi dibatalkan." << endl;
            } else {
                p = findMuseum(L, nama);
                if (p == nullptr) {
                    cout << "Museum tidak ditemukan." << endl;
                } else if (isEmptyKoleksi(p)) {
                    cout << "Museum ini belum memiliki koleksi." << endl;
                } else {
                    printKoleksi(p);
                    cout << "Nama koleksi yang dicari (ketik 0 untuk batal) : ";
                    cin >> nama;
                    if (nama == "0") {
                        cout << "Pencarian koleksi dibatalkan." << endl;
                    } else {
                        q = findKoleksi(p, nama);
                        if (q == nullptr) {
                            cout << "Koleksi tidak ditemukan." << endl;
                        } else {
                            cout << "Ditemukan : " << q->info.nama << " | Tahun: " << q->info.tahun
                                 << " | Kategori: " << q->info.kategori
                                 << " | Kondisi: " << q->info.kondisi << endl;
                        }
                    }
                }
            }

        } else if (pilihan == 7) {
            tampilDaftarNamaMuseum(L);
            cout << "Nama museum (ketik 0 untuk batal) : ";
            cin >> nama;
            if (nama == "0") {
                cout << "Dibatalkan." << endl;
            } else {
                p = findMuseum(L, nama);
                if (p == nullptr) {
                    cout << "Museum tidak ditemukan." << endl;
                } else {
                    printKoleksi(p);
                }
            }

        } else if (pilihan == 9) {
            tampilDaftarNamaMuseum(L);
            cout << "Nama museum (ketik 0 untuk batal) : ";
            cin >> nama;
            if (nama == "0") {
                cout << "Penghapusan koleksi dibatalkan." << endl;
            } else {
                p = findMuseum(L, nama);
                if (p == nullptr) {
                    cout << "Museum tidak ditemukan." << endl;
                } else {
                    cout << "Koleksi di " << p->info.nama << " :" << endl;
                    printKoleksi(p);
                    cout << "Nama koleksi yang dihapus (ketik 0 untuk batal) : ";
                    cin >> nama;
                    if (nama == "0") {
                        cout << "Penghapusan koleksi dibatalkan." << endl;
                    } else {
                        deleteKoleksi(p, nama);
                    }
                }
            }

        } else if (pilihan == 11) {
            printAll(L);

        } else if (pilihan == 12) {
            tampilDaftarNamaMuseum(L);
            cout << "Nama museum (ketik 0 untuk batal) : ";
            cin >> nama;
            if (nama == "0") {
                cout << "Dibatalkan." << endl;
            } else {
                p = findMuseum(L, nama);
                if (p == nullptr) {
                    cout << "Museum tidak ditemukan." << endl;
                } else {
                    cout << p->info.nama << " memiliki " << countKoleksi(p)
                         << " koleksi." << endl;
                }
            }

        } else if (pilihan == 13) {
            tampilDaftarKategori(L);
            cout << "Kategori (ketik 0 untuk batal) : ";
            cin >> kategori;
            if (kategori == "0") {
                cout << "Dibatalkan." << endl;
            } else {
                cariKategori(L, kategori);
            }

        } else if (pilihan == 15) {
            isiDataContoh(L);

        } else if (pilihan == 5) {
            menuLanjutanMuseum(L);

        } else if (pilihan == 10) {
            menuLanjutanKoleksi(L);

        } else if (pilihan == 14) {
            cout << "Urutkan museum berdasarkan jumlah koleksi" << endl;
            cout << "1. Ascending  (sedikit -> banyak)" << endl;
            cout << "2. Descending (banyak -> sedikit)" << endl;
            cout << "0. Batal" << endl;
            cout << "Pilih : ";
            cin >> pilihUrut;
            if (pilihUrut == 1 || pilihUrut == 2) {
                sortMuseumByJumlahKoleksi(L, pilihUrut == 1);
                printMuseum(L);
            } else if (pilihUrut == 0) {
                cout << "Dibatalkan." << endl;
            } else {
                cout << "Pilihan tidak valid." << endl;
            }

        } else if (pilihan == 0) {
            cout << "Terima kasih." << endl;

        } else {
            cout << "Menu tidak valid." << endl;
        }

    } while (pilihan != 0);

    deleteAllMuseum(L);
    return 0;
}
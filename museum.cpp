#include "museum.h"

//  isempty
bool isEmptyMuseum(ListMuseum L){
    return L.first == nullptr;
};
bool isEmptyKoleksi(address p){
    return p->firstkoleksi == nullptr;
};

// CreateList
void createListMuseum(ListMuseum &L){
    L.first = nullptr;
    L.last = nullptr;
};

// Museum
address createMuseum(string nama, string kota, int tahun_berdiri){
    address p = new elmmuseum;
    p->info.nama = nama;
    p->info.kota = kota;
    p->info.tahun_berdiri = tahun_berdiri;
    p->next = nullptr;
    p->prev = nullptr;
    p->firstkoleksi = nullptr;
    return p;
};

void dealokasiMuseum(address p){
    deleteAllKategori(p);
    delete p;
};

bool cariMuseum(ListMuseum L, address p){
    address q = L.first;
    while(q != nullptr && p != nullptr){
        if(q == p){
            return true;
        };
        q = q->next;
    };
    return false;
};

//  Insert Museum
void insertFirstMuseum(ListMuseum &L, address p){
    if (!isEmptyMuseum(L)){
        if(p == nullptr){
            cout << "Elemen museum belum dibuat. Penambahan dibatalkan." << endl;
        }else if(findMuseum(L, p->info.nama) != nullptr){
            cout << "Museum " << p->info.nama << " sudah terdaftar." << endl;
            dealokasiMuseum(p);
        }else{
            p->next = L.first;
            L.first->prev = p;
            L.first = p;
            p->prev = nullptr;
            cout << "Museum " << p->info.nama << " berhasil ditambahkan di awal." << endl;
        };
    }else{
        L.first = p;
        L.last = p;
        cout << "Museum " << p->info.nama << " barhasil ditambahkan di element pertama" << endl;
    };
};

void insertLastMuseum(ListMuseum &L, address p){
    if (!isEmptyMuseum(L)){
        if(p == nullptr){
            cout << "Elemen museum belum dibuat. Penambahan dibatalkan." << endl;
        }else if(findMuseum(L, p->info.nama) != nullptr){
            cout << "Museum " << p->info.nama << " sudah terdaftar." << endl;
            dealokasiMuseum(p); 
        }else{
            p->prev = L.last;
            L.last->next = p;
            L.last = p;
            p->next = nullptr;
            cout << "Museum " << p->info.nama << " berhasil ditambahkan di akhir." << endl;
        };
    }else{
        cout << "List Museum masih kosong" << endl;
        insertFirstMuseum(L, p);
    };
};

void insertAfterMusem(ListMuseum &L, address p, address prec){
    if (!isEmptyMuseum(L)){
        if(p == nullptr){
            cout << "Elemen museum belum dibuat. Penambahan dibatalkan." << endl;
        }else if(!cariMuseum(L, prec)){
            cout << "Museum acuan tidak ada di list. Penambahan dibatalkan." << endl;
            dealokasiMuseum(p);  
        }else if (findMuseum(L, p->info.nama) != nullptr){
            cout << "Museum " << p->info.nama << " sudah terdaftar." << endl;
            dealokasiMuseum(p);
        }else{
            if (prec == L.last){
                p->prev = L.last;
                L.last->next = p;
                p->next = nullptr;
                L.last = p;
            }else{
                p->next = prec->next;
                p->prev = prec;
                prec->next->prev = p;
                prec->next = p;
            };
            cout << "Museum " << p->info.nama << " berhasil ditambahkan setelah " << prec->info.nama << endl;
        };
    }else{
        cout << "List Museum masih kosong" << endl;
        insertFirstMuseum(L, p);
    };
};

// Delete Museum 
void deleteFirstMuseum(ListMuseum &L, address &p){
    if(!isEmptyMuseum(L)){
        p = L.first;
        if(L.first == L.last){
            L.first = nullptr;
            L.last = nullptr;
        }else{
            L.first = p->next;
            L.first->prev = nullptr;
            p->next = nullptr;
        };
        cout << "Museum telah dihapus" << endl;
    }else{
        cout << "List museum kosong. Tidak ada yang dihapus" << endl;
    }
};

void deleteLastMuseum(ListMuseum &L, address &p){
    if(!isEmptyMuseum(L)){
        p = L.last;
        if(L.first == L.last){
            L.first = nullptr;
            L.last = nullptr;
        }else{
            L.last = p->prev;
            L.last->next = nullptr;
            p->prev = nullptr;
        };
        cout << "Museum telah dihapus" << endl;
    }else{
        cout << "List museum kosong. Tidak ada yang dihapus" << endl;
    };
};

void deleteAfterMuseum(ListMuseum &L, address &p, address prec){
    if(!isEmptyMuseum(L)){
        if(prec == nullptr){
            cout << "Elemen museum belum dibuat. Tidak ada yang dihapus." << endl;
        }else if (!cariMuseum(L, prec)){
            cout << "Museum acuan tidak ada di list. Tidak ada yang dihapus." << endl;
        }else if (prec->next == nullptr){
            cout << "Tidak ada museum setelah " << prec->info.nama << " (museum itu elemen terakhir). Tidak ada yang dihapus." << endl;
        }else{
            p = prec->next;
            prec->next = p->next;
            if (p->next != nullptr){
                p->next->prev = prec;
            }else{
                L.last = prec;
            }
            p->next = nullptr;
            p->prev = nullptr;
            cout << "Museum setelah " << prec->info.nama << " sudah terhapus" << endl;
        }
    }else{
        cout << "List museum kosong. Tidak ada yang dihapus" << endl;
    };
};

void insertMuseum(ListMuseum &L, address p){
    if (!isEmptyMuseum(L)){
        if(p == nullptr){
            cout << "Elemen museum belum dibuat. Penambahan dibatalkan." << endl;
        }else if(findMuseum(L, p->info.nama) != nullptr){
            cout << "Museum " << p->info.nama << " sudah terdaftar." << endl;
            dealokasiMuseum(p); 
        }else{
            p->prev = L.last;
            L.last->next = p;
            L.last = p;
            p->next = nullptr;
            cout << "Museum " << p->info.nama << " berhasil ditambahkan." << endl;
        };
    }else{
        cout << "List Museum masih kosong" << endl;
        insertFirstMuseum(L, p);
    };
};

void deleteMuseum(ListMuseum &L, string nama){
    address p;
    address hapus;
    if(!isEmptyMuseum(L)){
        p = findMuseum(L, nama);
        if (p == nullptr) {
            cout << "Museum " << nama << " tidak ditemukan" << endl;
        } else {
            if (p->prev == nullptr){
                deleteFirstMuseum(L, hapus);
            } else if (p->next == nullptr) {
                deleteLastMuseum(L, hapus);
            }else{
                deleteAfterMuseum(L, hapus, p->prev);
            }
            dealokasiMuseum(hapus);
            cout << "Museum " << nama << " beserta seluruh koleksinya berhasil dihapus." << endl;
        };
    }else{
        cout << "List museum kosong. Tidak ada yang dihapus" << endl;
    }
};

address findMuseum(ListMuseum L, string nama){
    address p = L.first;
    while (p != nullptr){
        if(p->info.nama == nama){
            return p;
        };
        p = p->next;
    };
    return nullptr;
};

void printMuseum(ListMuseum L){
    address p = L.first;
    int index = 1;
    if (!isEmptyMuseum(L)){
        while (p != nullptr){
            cout << index << ". ";
            cout << p->info.nama << " | Kota: ";
            cout << p->info.kota << " | Berdiri: ";
            cout << p->info.tahun_berdiri << " | Jumlah koleksi:  ";
            cout << countKoleksi(p) << endl;
            p = p->next;     
            index++; 
        }

    }else{
        cout << "List museum masih kosong" << endl;
    }
};

// Koleksi
addressKoleksi createKoleksi(string nama, int tahun, string kategori, string kondisi){
    addressKoleksi q = new elmkoleksi;
    q->info.nama = nama;
    q->info.tahun = tahun;
    q->info.kategori = kategori;
    q->info.kondisi = kondisi;
    q->next = nullptr;
    q->prev = nullptr;
    return q;
};

void dealokasiKoleksi(addressKoleksi q){
    delete q;
};

bool cariKoleksi(address p, addressKoleksi q){
    addressKoleksi r;
    if (p == nullptr){
        return false;
    };
    r = p->firstkoleksi;
    while(r != nullptr){
        if (r == q){
            return true;
        };
        r = r->next;
    };
    return false;
};

void insertFirstKoleksi(address p, addressKoleksi q){
    if(!isEmptyKoleksi(p)){
        if (q == nullptr){
            cout << "Elemen koleksi belum dibuat (NULL). Penambahan dibatalkan." << endl;
        } else if (p == nullptr){
            cout << "Museum tujuan tidak ditemukan. Penambahan dibatalkan." << endl;
            dealokasiKoleksi(q);
        } else if (findKoleksi(p, q->info.nama) != nullptr) {
            cout << "Koleksi " << q->info.nama << " sudah ada di museum ini. Penambahan dibatalkan." << endl;
            dealokasiKoleksi(q);
        } else {
            q->prev = nullptr;
            q->next = p->firstkoleksi;
            p->firstkoleksi->prev = q;
            p->firstkoleksi = q;
            cout << "Koleksi " << q->info.nama << " berhasil ditambahkan di awal " << p->info.nama << "." << endl;
        };
    }else{
        p->firstkoleksi = q;
        q->prev = nullptr;
        q->next = nullptr;
        cout << "Koleksi " << q->info.nama << " berhasil ditambahkan di element pertama." << endl;
    };
};

void insertLastKoleksi(address p, addressKoleksi q){
    addressKoleksi r;
    if (!isEmptyKoleksi(p)){
        if (q == nullptr){
            cout << "Elemen koleksi belum dibuat (NULL). Penambahan dibatalkan." << endl; 
        } else if (p == nullptr){
            cout << "Museum tujuan tidak ditemukan. Penambahan dibatalkan." << endl;
            dealokasiKoleksi(q);
        } else if (findKoleksi(p, q->info.nama) != nullptr){
            cout << "Koleksi " << q->info.nama << " sudah ada di museum ini. Penambahan dibatalkan." << endl;
            dealokasiKoleksi(q);
        } else {
            r = p->firstkoleksi;
            while (r->next != nullptr){
                r = r->next;
            };
            r->next = q;
            q->prev = r;
            cout << "Koleksi " << q->info.nama << " berhasil ditambahkan di akhir " << p->info.nama << "." << endl;
        };
    }else{
        insertFirstKoleksi(p, q);
    };
};

void insertAFterKoleksi(address p, addressKoleksi q, addressKoleksi prec){
    if (!isEmptyKoleksi(p)){
        if (q == nullptr){
            cout << "Elemen koleksi belum dibuat (NULL). Penambahan dibatalkan." << endl; 
        } else if (p == nullptr){
            cout << "Museum tujuan tidak ditemukan. Penambahan dibatalkan." << endl;
            dealokasiKoleksi(q);
        } else if (!cariKoleksi(p, prec)){
            cout << "Koleksi acuan tidak ada di museum " << p->info.nama << ". Penambahan dibatalkan." << endl;
            dealokasiKoleksi(q);
        } else if (findKoleksi(p, q->info.nama) != nullptr){
            cout << "Koleksi " << q->info.nama << " sudah ada di museum ini. Penambahan dibatalkan." << endl;
            dealokasiKoleksi(q);
        } else {
            q->next = prec->next;
            q->prev = prec;
            if (prec->next != NULL) {
                prec->next->prev = q;
            };
            prec->next = q;
            cout << "Koleksi " << q->info.nama << " berhasil ditambahkan setelah " << prec->info.nama << " di " << p->info.nama << "." << endl;
        };
    } else {
        insertFirstKoleksi(p, q);
    };
};

void deleteFirstKoleksi(address p, addressKoleksi &q){
    if (p == NULL) {
        cout << "Museum tidak ditemukan." << endl;
    } else if (isEmptyKoleksi(p)) {
        cout << "Museum " << p->info.nama << " belum memiliki koleksi. Tidak ada yang dihapus." << endl;
    } else {
        q = p->firstkoleksi;
        p->firstkoleksi = q->next;
        if (q->next != NULL) {
            q->next->prev = NULL;
        };
        q->next = NULL;
    };
};


void deleteLastKoleksi(address p, addressKoleksi &q){
    if (p == NULL) {
        cout << "Museum tidak ditemukan." << endl;
    } else if (isEmptyKoleksi(p)) {
        cout << "Museum \"" << p->info.nama << "\" belum memiliki koleksi. Tidak ada yang dihapus." << endl;
    } else {
        q = p->firstkoleksi;
        if (q->next == NULL) {
            p->firstkoleksi = NULL;
        } else {
            while (q->next != NULL) {
                q = q->next;
            };
            q->prev->next = NULL;
            q->prev = NULL;
        };
    };
};

void deleteAfterKoleksi(address p, addressKoleksi &q, addressKoleksi prec){
    if (p == NULL) {
        cout << "Museum tidak ditemukan." << endl;
    } else if (isEmptyKoleksi(p)) {
        cout << "Museum " << p->info.nama << " belum memiliki koleksi. Tidak ada yang dihapus." << endl;
    } else if (prec == NULL) {
        cout << "Koleksi acuan tidak ditemukan. Penghapusan dibatalkan." << endl;
    } else if (!cariKoleksi(p, prec)) {
        cout << "Koleksi acuan tidak ada di museum " << p->info.nama << ". Penghapusan dibatalkan." << endl;
    } else if (prec->next == NULL) {
        cout << "Tidak ada koleksi setelah " << prec->info.nama << " (koleksi itu elemen terakhir). Penghapusan dibatalkan." << endl;
    } else {
        q = prec->next;
        prec->next = q->next;
        if (q->next != NULL) {
            q->next->prev = prec;
        }
        q->next = NULL;
        q->prev = NULL;
    };
};

void insertKoleksi(address p, addressKoleksi q){
    insertLastKoleksi(p, q);
};

void deleteKoleksi(address p, string nama){
    addressKoleksi q;
    addressKoleksi hapus;
    if (!isEmptyKoleksi(p)){
        if (p == nullptr){
            cout << "Museum tidak ditemukan" << endl;
        } else {
            q = findKoleksi(p, nama);
            if (q == nullptr){
                cout << "Koleksi " << nama << " tidak ditemukan di museum ini." << endl;   
            }else{
                if (q == p->firstkoleksi){
                    deleteFirstKoleksi(p, hapus);
                } else if (q->next == nullptr){
                    deleteLastKoleksi(p, hapus);
                } else {
                    deleteAfterKoleksi(p, hapus, q->prev);
                };
                dealokasiKoleksi(hapus);
                cout << "Koleksi " << nama << " berhasil dihapus." << endl;
            };
        };
    }else{
        cout << "Museum " << p->info.nama << " belum memiliki koleksi." << endl;
    };
};

addressKoleksi findKoleksi(address p, string nama){
    addressKoleksi q;
    if (p == nullptr){
        return nullptr;
    };
    q = p->firstkoleksi;
    while (q != nullptr){
        if(q->info.nama == nama){
            return q;
        }
        q = q->next;
    };
    return nullptr;
};

void printKoleksi(address p){
    addressKoleksi q;
    int index = 1;
    if (p == NULL) {
        cout << "Museum tidak ditemukan." << endl;
    } else {
        cout << "Koleksi " << p->info.nama << ":" << endl;
        if (isEmptyKoleksi(p)) {
            cout << "   (Belum ada koleksi)" << endl;
        } else {
            q = p->firstkoleksi;
            while (q != NULL) {
                cout << "   " << index << ". " << q->info.nama << " | Tahun: " << q->info.tahun << " | Kategori: " << q->info.kategori << " | Kondisi: " << q->info.kondisi << endl;
                q = q->next;
                index++;
            };
        };
    };
};


// Seluruh Data
void printAll(ListMuseum L){
    address p = L.first;
    addressKoleksi q;
    int index = 1;
    int noKoleksi;
    if (isEmptyMuseum(L)) {
        cout << "Data kosong. Belum ada museum yang tersimpan." << endl;
    } else {
        cout << "=== SELURUH DATA MUSEUM DAN KOLEKSI ===" << endl;
        while (p != NULL) {
            cout << index << ". " << p->info.nama << " (" << p->info.kota << ", " << p->info.tahun_berdiri << ")" << " - " << countKoleksi(p) << " koleksi" << endl;
            if (isEmptyKoleksi(p)) {
                cout << "   (Belum ada koleksi)" << endl;
            } else {
                q = p->firstkoleksi;
                noKoleksi = 1;
                while (q != NULL) {
                    cout << "   " << noKoleksi << ". " << q->info.nama << " | Tahun: " << q->info.tahun << " | Kategori: " << q->info.kategori << " | Kondisi: " << q->info.kondisi << endl;
                    q = q->next;
                    noKoleksi++;
                };
            };
            cout << endl;
            p = p->next;
            index++;
        };
    };
};

// fiture tambahan
int countKoleksi(address p){
    int jumlah = 0;
    addressKoleksi q;
    if (p != nullptr){
        q = p->firstkoleksi;
        while (q != nullptr){
            jumlah++;
            q = q->next;
        };
    };
    return jumlah;
};

void cariKategori(ListMuseum L, string kategori){
    address p = L.first;
    addressKoleksi q;
    bool ketemu = false;
    if (isEmptyMuseum(L)) {
        cout << "Data kosong." << endl;
    } else {
        while (p != NULL) {
            q = p->firstkoleksi;
            while (q != NULL) {
                if (q->info.kategori == kategori) {
                    cout << "- " << q->info.nama << " (" << q->info.tahun << ", " << q->info.kondisi << ") di " << p->info.nama << endl;
                    ketemu = true;
                };
                q = q->next;
            };
            p = p->next;
        };
        if (!ketemu) {
            cout << "Tidak ada koleksi dengan kategori \"" << kategori << "\"." << endl;
        };
    };
};

void sortKoleksi(address p){
    addressKoleksi q, r;
    infotypeKoleksi temp;
    bool tukar;
    if (p == NULL) {
        cout << "Museum tidak ditemukan." << endl;
    } else if (isEmptyKoleksi(p)) {
        cout << "Museum " << p->info.nama << " belum memiliki koleksi. Tidak ada yang diurutkan." << endl;
    } else {
        do {
            tukar = false;
            q = p->firstkoleksi;
            while (q->next != NULL) {
                r = q->next;
                if (q->info.nama > r->info.nama) {
                    temp = q->info;
                    q->info = r->info;
                    r->info = temp;
                    tukar = true;
                };
                q = q->next;
            };
        } while (tukar);
        cout << "Koleksi " << p->info.nama << " berhasil diurutkan berdasarkan nama." << endl;
    };
};

void deleteAllKategori(address p){
    addressKoleksi q;
    while (p->firstkoleksi != NULL) {
        q = p->firstkoleksi;
        p->firstkoleksi = q->next;
        delete q;
    };
};

void deleteAll(ListMuseum &L){
    address p;
    while (L.first != NULL) {
        p = L.first;
        L.first = p->next;
        dealokasiMuseum(p);
    };
    L.last = NULL;
};

void sortMuseumByJumlahKoleksi(ListMuseum &L, bool ascending){
    address p, r;
    infotypeMuseum tempInfo;
    addressKoleksi tempKoleksi;
    bool tukar, perluTukar;
    if (isEmptyMuseum(L)) {
        cout << "List museum masih kosong." << endl;
    } else {
        do {
            tukar = false;
            p = L.first;
            while (p->next != nullptr) {
                r = p->next;
                if (ascending) {
                    perluTukar = countKoleksi(p) > countKoleksi(r);
                } else {
                    perluTukar = countKoleksi(p) < countKoleksi(r);
                }
                if (perluTukar) {
                    tempInfo = p->info;
                    p->info = r->info;
                    r->info = tempInfo;
                    tempKoleksi = p->firstkoleksi;
                    p->firstkoleksi = r->firstkoleksi;
                    r->firstkoleksi = tempKoleksi;
                    tukar = true;
                };
                p = p->next;
            };
        } while (tukar);
        cout << "Museum berhasil diurutkan berdasarkan jumlah koleksi ("
             << (ascending ? "ascending" : "descending") << ")." << endl;
    };
};

// Tampilan bantu
void tampilDaftarNamaMuseum(ListMuseum L) {
    address p = L.first;
    int i = 1;
    cout << "--- Daftar museum yang sudah ada ---" << endl;
    if (p == nullptr) {
        cout << "(belum ada museum)" << endl;
    }
    while (p != nullptr) {
        cout << i << ". " << p->info.nama << endl;
        p = p->next;
        i++;
    }
    cout << "------------------------------------" << endl;
}

void tampilDaftarKategori(ListMuseum L) {
    string daftar[100];
    int jumlah = 0;
    address p = L.first;
    addressKoleksi q;
    int i, j;
    bool ada;

    while (p != nullptr) {
        q = p->firstkoleksi;
        while (q != nullptr && jumlah < 100) {
            ada = false;
            for (j = 0; j < jumlah; j++) {
                if (daftar[j] == q->info.kategori) {
                    ada = true;
                }
            }
            if (!ada) {
                daftar[jumlah] = q->info.kategori;
                jumlah++;
            }
            q = q->next;
        }
        p = p->next;
    }

    cout << "--- Kategori yang tersedia ---" << endl;
    if (jumlah == 0) {
        cout << "(belum ada koleksi)" << endl;
    }
    for (i = 0; i < jumlah; i++) {
        cout << i + 1 << ". " << daftar[i] << endl;
    }
    cout << "------------------------------" << endl;
}

// Data contoh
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

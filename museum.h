#ifndef museum_H_INCLUDED
#define museum_H_INCLUDED


#include <iostream>
#include <string>

using namespace std;

struct koleksi {
    string nama;
    int tahun;
    string kategori;
    string kondisi;
};

struct museum {
    string nama;
    string kota;
    int tahun_berdiri;
};

typedef koleksi infotypeKoleksi;
typedef museum infotypeMuseum;
typedef struct elmmuseum *address;
typedef struct elmkoleksi *addressKoleksi;

struct elmmuseum {
    infotypeMuseum info;
    addressKoleksi firstkoleksi;
    address next;
    address prev;
};

struct elmkoleksi {
    infotypeKoleksi info;
    addressKoleksi next;
    addressKoleksi prev;
};

struct ListMuseum {
    address first;
    address last;
};

//  isempty
bool isEmptyMuseum(ListMuseum L);
bool isEmptyKoleksi(address p);

// CreateList
void createListMuseum(ListMuseum &L);

// Museum
address createMuseum(string nama, string kota, int tahun_berdiri);
void dealokasiMuseum(address p);
bool cekMuseum(ListMuseum L, address p);

void insertFirstMuseum(ListMuseum &L, address p);
void insertLastMuseum(ListMuseum &L, address p);
void insertAfterMusem(ListMuseum &L, address p, address prec);

void deleteFirstMuseum(ListMuseum &L, address &p);
void deleteLastMuseum(ListMuseum &L, address &p);
void deleteAfterMuseum(ListMuseum &L, address &p, address prec);

void insertMuseum(ListMuseum &L, address p);
void deleteMuseum(ListMuseum &L, string nama);
address findMuseum(ListMuseum L, string nama);
void printMuseum(ListMuseum L);

// Koleksi
addressKoleksi createKoleksi(string nama, int tahun, string kategori, string kondisi);
void dealokasiKoleksi(addressKoleksi q);
bool cariKoleksi(address p, addressKoleksi q);

void insertFirstKoleksi(address p, addressKoleksi q);
void insertLastKoleksi(address p, addressKoleksi q);
void insertAFterKoleksi(address p, addressKoleksi q, addressKoleksi prec);

void deleteFirstKoleksi(address p, addressKoleksi &q);
void deleteLastKoleksi(address p, addressKoleksi &q);
void deleteAfterKoleksi(address p, addressKoleksi &q, addressKoleksi prec);

void insertKoleksi(address p, addressKoleksi q);
void deleteKoleksi(address p, string nama);
addressKoleksi findKoleksi(address p, string nama);
void printKoleksi(address p);

// Seluruh Data
void printAll(ListMuseum L);

// fiture tambahan
int countKoleksi(address p);
void cariKategori(ListMuseum L, string kategori);
void sortKoleksi(address p);
void deleteAllKategori(address p);
void deleteAll(ListMuseum &L);
void sortMuseumByJumlahKoleksi(ListMuseum &L, bool ascending);

// Tampilan bantu & data contoh
void tampilDaftarNamaMuseum(ListMuseum L);
void tampilDaftarKategori(ListMuseum L);
void isiDataContoh(ListMuseum &L);

#endif
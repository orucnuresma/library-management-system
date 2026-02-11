#ifndef PROJE1_H
#define PROJE1_H

/**
* @file Proje1.h
* @description Kitap ve Kategori yönetimi için struct tanımları ve prototipler.
* @assignment 1. Ödev
* @date 21.12.2025
* @author Esmanur Oruç
*/

// Yönerge Sayfa 1'deki Struct Tanımları
struct Kitap {
    char *kitapAdi;         // Dinamik bellek (max 50)
    char *yazar;            // Dinamik bellek (max 40)
    unsigned short int kategoriKodu; 
    float fiyat;
    int basimYili;
};

struct Kategori {
    char *kategoriAdi;      // Dinamik bellek (max 30)
    unsigned short int kategoriKodu;
    struct Kitap *kategoriKitaplar; // Kitap türünden dinamik dizi
    int kitapSayisi;
    int kapasite;
};

// Fonksiyon Prototipleri
struct Kategori KategoriOlustur(char *ad, unsigned short kod);
struct Kitap KitapOlustur(char *ad, char *yazar, unsigned short kod, float fiyat, int yil);
void KitapEkle(struct Kategori *kategoriDizi, int kategoriSayisi, struct Kitap yeniKitap);
void KitapBilgileriniYazdir(struct Kitap *kitap);
void KategoriBilgileriniYazdir(struct Kategori *kategori);
void TumKategorileriYazdir(struct Kategori *kategoriDizi, int kategoriSayisi);
float FiyatOrtalamasiHesapla(struct Kategori *kategori);
void OrtalamaUstuKitaplariListele(struct Kategori *kategori);
void EnPahaliKitaplariYazdir(struct Kategori *kategoriDizi, int kategoriSayisi);
void EskiKitapFiyatGuncelle(struct Kategori *kategoriDizi, int kategoriSayisi, int yil, float yeniFiyat);
void DiziyDosyayaYaz(struct Kategori *kategoriDizi, int kategoriSayisi);
void DosyadanDiziyeAktar(struct Kategori **kategoriDiziPtr, int *kategoriSayisiPtr);
void TumBellekleriFreeEt(struct Kategori *kategoriDizi, int kategoriSayisi);

#endif
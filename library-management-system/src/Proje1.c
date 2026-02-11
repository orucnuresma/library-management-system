#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Proje1.h"

/**
 * @brief Kategori yapısı oluşturur. İlk kapasite 2'dir.
 */
struct Kategori KategoriOlustur(char *ad, unsigned short kod) {
    struct Kategori yeni;
    yeni.kategoriAdi = (char *)malloc(strlen(ad) + 1);
    if (yeni.kategoriAdi) strcpy(yeni.kategoriAdi, ad);
    
    yeni.kategoriKodu = kod;
    yeni.kitapSayisi = 0;
    yeni.kapasite = 2; // Yönerge şartı
    yeni.kategoriKitaplar = (struct Kitap *)malloc(yeni.kapasite * sizeof(struct Kitap));
    return yeni;
}

/**
 * @brief Kitap yapısı oluşturur. İsim ve yazar için dinamik yer ayırır.
 */
struct Kitap KitapOlustur(char *ad, char *yazar, unsigned short kod, float fiyat, int yil) {
    struct Kitap yeni;
    yeni.kitapAdi = (char *)malloc(strlen(ad) + 1);
    if (yeni.kitapAdi) strcpy(yeni.kitapAdi, ad);
    
    yeni.yazar = (char *)malloc(strlen(yazar) + 1);
    if (yeni.yazar) strcpy(yeni.yazar, yazar);
    
    yeni.kategoriKodu = kod;
    yeni.fiyat = fiyat;
    yeni.basimYili = yil;
    return yeni;
}

/**
 * @brief Kitabı kategoriye ekler. Dizi dolunca kapasiteyi 2 katına çıkarır.
 */
void KitapEkle(struct Kategori *kategoriDizi, int kategoriSayisi, struct Kitap yeniKitap) {
    for (int i = 0; i < kategoriSayisi; i++) {
        if (kategoriDizi[i].kategoriKodu == yeniKitap.kategoriKodu) {
            // Kapasite kontrolü ve realloc (Yönerge Sayfa 3)
            if (kategoriDizi[i].kitapSayisi >= kategoriDizi[i].kapasite) {
                kategoriDizi[i].kapasite *= 2;
                struct Kitap *gecici = realloc(kategoriDizi[i].kategoriKitaplar, 
                                               kategoriDizi[i].kapasite * sizeof(struct Kitap));
                if (gecici) kategoriDizi[i].kategoriKitaplar = gecici;
            }
            kategoriDizi[i].kategoriKitaplar[kategoriDizi[i].kitapSayisi] = yeniKitap;
            kategoriDizi[i].kitapSayisi++;
            return;
        }
    }
}

// --- Yazdırma ve Analiz Fonksiyonları ---
void KitapBilgileriniYazdir(struct Kitap *kitap) {
    if (!kitap) return;
    printf("  - %s | %s | %.2f TL | %d\n", kitap->kitapAdi, kitap->yazar, kitap->fiyat, kitap->basimYili);
}

void KategoriBilgileriniYazdir(struct Kategori *kategori) {
    if (!kategori) return;
    printf("\nKategori: %s (Kod: %hu) [%d Kitap]\n", kategori->kategoriAdi, kategori->kategoriKodu, kategori->kitapSayisi);
    printf("--------------------------------------------------\n");
}

void TumKategorileriYazdir(struct Kategori *kategoriDizi, int kategoriSayisi) {
    for (int i = 0; i < kategoriSayisi; i++) {
        KategoriBilgileriniYazdir(&kategoriDizi[i]);
        for (int j = 0; j < kategoriDizi[i].kitapSayisi; j++) {
            KitapBilgileriniYazdir(&kategoriDizi[i].kategoriKitaplar[j]);
        }
    }
}

float FiyatOrtalamasiHesapla(struct Kategori *kategori) {
    if (!kategori || kategori->kitapSayisi == 0) return 0;
    float toplam = 0;
    for (int i = 0; i < kategori->kitapSayisi; i++) toplam += kategori->kategoriKitaplar[i].fiyat;
    return toplam / kategori->kitapSayisi;
}

void OrtalamaUstuKitaplariListele(struct Kategori *kategori) {
    float ort = FiyatOrtalamasiHesapla(kategori);
    printf("\n--- %s Kategorisi Ortalama (%.2f) Ustu Kitaplar ---\n", kategori->kategoriAdi, ort);
    for (int i = 0; i < kategori->kitapSayisi; i++) {
        if (kategori->kategoriKitaplar[i].fiyat > ort) KitapBilgileriniYazdir(&kategori->kategoriKitaplar[i]);
    }
}

void EnPahaliKitaplariYazdir(struct Kategori *kategoriDizi, int kategoriSayisi) {
    printf("\n--- Her Kategorinin En Pahali Kitabi ---\n");
    for (int i = 0; i < kategoriSayisi; i++) {
        if (kategoriDizi[i].kitapSayisi == 0) continue;
        int maxIdx = 0;
        for (int j = 1; j < kategoriDizi[i].kitapSayisi; j++) {
            if (kategoriDizi[i].kategoriKitaplar[j].fiyat > kategoriDizi[i].kategoriKitaplar[maxIdx].fiyat) maxIdx = j;
        }
        printf("%s: %s (%.2f TL)\n", kategoriDizi[i].kategoriAdi, kategoriDizi[i].kategoriKitaplar[maxIdx].kitapAdi, kategoriDizi[i].kategoriKitaplar[maxIdx].fiyat);
    }
}

void EskiKitapFiyatGuncelle(struct Kategori *kategoriDizi, int kategoriSayisi, int yil, float yeniFiyat) {
    for (int i = 0; i < kategoriSayisi; i++) {
        for (int j = 0; j < kategoriDizi[i].kitapSayisi; j++) {
            if (kategoriDizi[i].kategoriKitaplar[j].basimYili < yil) kategoriDizi[i].kategoriKitaplar[j].fiyat = yeniFiyat;
        }
    }
}

// --- Dosyalama ve Bellek Yönetimi ---

void DiziyDosyayaYaz(struct Kategori *kategoriDizi, int kategoriSayisi) {
    FILE *f1 = fopen("kategoriler.txt", "w");
    FILE *f2 = fopen("kitaplar.txt", "w");
    if (!f1 || !f2) return;
    for (int i = 0; i < kategoriSayisi; i++) {
        fprintf(f1, "%s;%hu\n", kategoriDizi[i].kategoriAdi, kategoriDizi[i].kategoriKodu);
        for (int j = 0; j < kategoriDizi[i].kitapSayisi; j++) {
            struct Kitap *k = &kategoriDizi[i].kategoriKitaplar[j];
            fprintf(f2, "%s;%s;%hu;%.2f;%d\n", k->kitapAdi, k->yazar, k->kategoriKodu, k->fiyat, k->basimYili);
        }
    }
    fclose(f1); fclose(f2);
}

void DosyadanDiziyeAktar(struct Kategori **kategoriDiziPtr, int *kategoriSayisiPtr) {
    // Önce dosyalar yoksa "append" modunda açıp kapatarak oluşturuyoruz (Hocanın istediği)
    FILE *t1 = fopen("kategoriler.txt", "a"); if(t1) fclose(t1);
    FILE *t2 = fopen("kitaplar.txt", "a"); if(t2) fclose(t2);

    *kategoriSayisiPtr = 0;
    int kapasite = 5;
    *kategoriDiziPtr = malloc(kapasite * sizeof(struct Kategori));

    FILE *f1 = fopen("kategoriler.txt", "r");
    char satir[512];
    if (f1) {
        while (fgets(satir, 256, f1)) {
            char *ad = strtok(satir, ";\n");
            char *kod = strtok(NULL, ";\n");
            if (ad && kod) {
                if (*kategoriSayisiPtr >= kapasite) {
                    kapasite *= 2;
                    *kategoriDiziPtr = realloc(*kategoriDiziPtr, kapasite * sizeof(struct Kategori));
                }
                (*kategoriDiziPtr)[*kategoriSayisiPtr] = KategoriOlustur(ad, atoi(kod));
                (*kategoriSayisiPtr)++;
            }
        }
        fclose(f1);
    }

    FILE *f2 = fopen("kitaplar.txt", "r");
    if (f2) {
        while (fgets(satir, 512, f2)) {
            char *ad = strtok(satir, ";\n");
            char *yz = strtok(NULL, ";\n");
            char *kd = strtok(NULL, ";\n");
            char *fy = strtok(NULL, ";\n");
            char *yl = strtok(NULL, ";\n");
            if (ad && yz && kd && fy && yl) {
                struct Kitap k = KitapOlustur(ad, yz, atoi(kd), atof(fy), atoi(yl));
                KitapEkle(*kategoriDiziPtr, *kategoriSayisiPtr, k);
            }
        }
        fclose(f2);
    }
}

void TumBellekleriFreeEt(struct Kategori *kategoriDizi, int kategoriSayisi) {
    if (!kategoriDizi) return;
    for (int i = 0; i < kategoriSayisi; i++) {
        for (int j = 0; j < kategoriDizi[i].kitapSayisi; j++) {
            free(kategoriDizi[i].kategoriKitaplar[j].kitapAdi);
            free(kategoriDizi[i].kategoriKitaplar[j].yazar);
        }
        free(kategoriDizi[i].kategoriKitaplar);
        free(kategoriDizi[i].kategoriAdi);
    }
    free(kategoriDizi);
}
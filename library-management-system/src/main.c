#include <stdio.h>
#include <stdlib.h>
#include "Proje1.h"

int main(void) {
    struct Kategori *kategoriDizisi = NULL;
    int kategoriSayisi = 0;

    // Dosyalardan verileri yükle (Yoksa boş dosyalar oluşur)
    DosyadanDiziyeAktar(&kategoriDizisi, &kategoriSayisi);

    // Eğer dosyalar ilk kez oluştuysa ve boşsa, test için manuel ekleme yapalım
    if (kategoriSayisi == 0) {
        printf("[SISTEM] Dosyalar bos, ornek veriler yukleniyor...\n");
        free(kategoriDizisi); // Eski boş diziyi temizle
        kategoriSayisi = 2;
        kategoriDizisi = malloc(kategoriSayisi * sizeof(struct Kategori));
        kategoriDizisi[0] = KategoriOlustur("Roman", 101);
        kategoriDizisi[1] = KategoriOlustur("Bilim", 102);

        KitapEkle(kategoriDizisi, kategoriSayisi, KitapOlustur("Suc ve Ceza", "Dostoyevski", 101, 120.50, 1866));
        KitapEkle(kategoriDizisi, kategoriSayisi, KitapOlustur("Sapiens", "Harari", 102, 150.00, 2011));
    }

    // Listeleme ve Testler
    TumKategorileriYazdir(kategoriDizisi, kategoriSayisi);
    EnPahaliKitaplariYazdir(kategoriDizisi, kategoriSayisi);
    EskiKitapFiyatGuncelle(kategoriDizisi, kategoriSayisi, 1900, 50.0);

    // Kaydet ve Temizle
    DiziyDosyayaYaz(kategoriDizisi, kategoriSayisi);
    TumBellekleriFreeEt(kategoriDizisi, kategoriSayisi);

    printf("\n[TAMAMLANDI] Bellek temizlendi ve dosyalar guncellendi.\n");
    return 0;
}
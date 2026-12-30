#include <stdio.h>

#define MAX_KAYIT 1000
#define ID_UZUNLUK 12 /* 11 karakterlik kimlik + '\0' sonlandirici icin */
/* Basariliysa okunan kayit sayisini, dosya acilamazsa -1 dondurur. */
int kayitlariOku(const char *dosyaAdi, char kimlikler[][ID_UZUNLUK]);

/* Kendi esitlik kontrolumuz; buyuk-kucuk harf duyarli karsilastirma yapar. */
int metinEsitMi(const char *s1, const char *s2);

/* Tekrar eden kimlikleri tekillestirerek hedef dosyaya yazar.*/
void casuslariBulVeYaz(const char *dosyaAdi, char kimlikler[][ID_UZUNLUK], int kayitSayisi);

int main() {
    char kimlikler[MAX_KAYIT][ID_UZUNLUK];

    int kayitSayisi = kayitlariOku("giris.txt", kimlikler);
    if (kayitSayisi == -1) {
        printf("Hata: giris.txt dosyasi acilamadi!\n");
        return 1;
    }


    casuslariBulVeYaz("casus.txt", kimlikler, kayitSayisi);

    printf("Tarama tamamlandi. Toplam %d kayit incelendi.\n", kayitSayisi);
    return 0;
}

int kayitlariOku(const char *dosyaAdi, char kimlikler[][ID_UZUNLUK]) {
    FILE *dosya = fopen(dosyaAdi, "r");
    if (dosya == NULL) {
        return -1;
    }

    int sayac = 0;
    /* %11s tasma riskini onler; 11 karakterden uzun ID'ler bolunerek okunur. */
    while (sayac < MAX_KAYIT && fscanf(dosya, "%11s", kimlikler[sayac]) == 1) {
        sayac++;
    }

    fclose(dosya);
    return sayac;
}

int metinEsitMi(const char *s1, const char *s2) {
    int i = 0;

    while (s1[i] != '\0' && s2[i] != '\0') {
        if (s1[i] != s2[i]) {
            return 0;
        }
        i++;
    }

    /* Her ikisi de ayni anda bitmediyse biri digerinin on ekidir. */
    return (s1[i] == '\0' && s2[i] == '\0');
}

void casuslariBulVeYaz(const char *dosyaAdi, char kimlikler[][ID_UZUNLUK], int kayitSayisi) {
    FILE *dosya = fopen(dosyaAdi, "w");
    if (dosya == NULL) {
        printf("Hata: %s dosyasi olusturulamadi!\n", dosyaAdi);
        return;
    }

    for (int i = 0; i < kayitSayisi; i++) {
        /* Daha once baska bir grubun parcasi olarak isaretlenen kaydi atla. */
        if (kimlikler[i][0] == '\0') {
            continue;
        }

        int tekrarSayisi = 1;
        for (int j = i + 1; j < kayitSayisi; j++) {
            if (metinEsitMi(kimlikler[i], kimlikler[j])) {
                tekrarSayisi++;
                /* Ayni kimligin casus.txt'ye birden fazla yazilmasini engeller. */
                kimlikler[j][0] = '\0';
            }
        }

        if (tekrarSayisi > 1) {
            fprintf(dosya, "%s\n", kimlikler[i]);
        }
    }

    fclose(dosya);
}

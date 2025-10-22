#include <stdio.h>
#include <stdlib.h>
#include <ctype.h> 

// Girdiyi almayý ve hatayý kontrol etmeyi kolaylaþtýran yardýmcý fonksiyon.
// Kullanýcýdan bir ondalýk (double) deðer alýr ve geçerli bir sayý girilene kadar döngüde kalýr.
// pozitifOlmalý: Eðer 1 ise, deðerin 0'dan büyük olmasý gerekir.
double girdiAlVeKontrolEt(const char *mesaj, const char *hataMesaji, int pozitifOlmali) {
    double deger;
    int durum;

    // Geçerli bir sayýsal deðer alýnana kadar döngü devam eder.
    do {
        printf("%s", mesaj);
        
        // Sayýsal bir deðer okumaya çalýþ.
        durum = scanf("%lf", &deger);
        
        // Tamponu temizleme: Bu döngü, '\n' veya EOF görene kadar tüm karakterleri okur.
        int c;
        while ((c = getchar()) != '\n' && c != EOF); 

        if (durum == 1) { // Baþarýlý sayý giriþi
            if (pozitifOlmali && deger <= 0.0) {
                // Deðerin pozitif olmasý gerektiði kuralýný kontrol et.
                printf("Hata: %s (Deger pozitif olmali ve sifirdan buyuk olmalidir).\n", hataMesaji);
                // Döngü devam eder.
            } else {
                return deger; // Geçerli deðeri döndür.
            }
        } else { // Sayýsal olmayan giriþ (durum != 1)
            printf("Hata: %s (Lutfen gecerli sayisal bir deger giriniz).\n", hataMesaji);
            // Döngü devam eder.
        }
    } while (1); // Geçerli bir deðer alana kadar sonsuz döngü
}

// Fonksiyon: Þarpe Oranýný hesaplar ve yorumlar
void hesaplaSharpeOraniTekCalisma() {
    double yatirimGetirisiYuzde;
    double risksizFaizOraniYuzde;
    double standartSapmaYuzde;
    double sharpeOrani;

    // 1. Yatýrým Getirisi Girdisi
    yatirimGetirisiYuzde = girdiAlVeKontrolEt(
        "Yatirim Getirisini (ornegin 15.0) %% cinsinden giriniz: ",
        "Yatirim Getirisi hatali.",
        0 
    );

    // 2. Risksiz Faiz Oraný Girdisi
    risksizFaizOraniYuzde = girdiAlVeKontrolEt(
        "Risksiz Faiz Oranini (ornegin 5.0) %% cinsinden giriniz: ",
        "Risksiz Faiz Orani hatali.",
        0
    );

    // 3. Portföy Standart Sapmasý (Risk) Girdisi
    standartSapmaYuzde = girdiAlVeKontrolEt(
        "Portfoyun Standart Sapmasini (ornegin 12.0) %% cinsinden giriniz: ",
        "Standart Sapma hatali.",
        1 
    );

    // Yüzde deðerlerini ondalýk sayýya çevirme
    double yatirimGetirisi = yatirimGetirisiYuzde / 100.0;
    double risksizFaizOrani = risksizFaizOraniYuzde / 100.0;
    double standartSapma = standartSapmaYuzde / 100.0;

    // Þarpe Oraný Hesaplama: (Getiri - Risksiz Oran) / Standart Sapma
    sharpeOrani = (yatirimGetirisi - risksizFaizOrani) / standartSapma;

    // Sonuçlarý Ekrana Yazdýrma
    printf("\n--- Hesaplama Sonuclari ---\n");
    printf("Yatirim Getirisi: %.2lf%%\n", yatirimGetirisiYuzde);
    printf("Risksiz Faiz Orani: %.2lf%%\n", risksizFaizOraniYuzde);
    printf("Portfoy Riski (Standart Sapma): %.2lf%%\n", standartSapmaYuzde);
    printf("Hesaplanan Sharpe Orani: **%.4lf**\n", sharpeOrani);

    // Þarpe Oranýný Yorumlama
    printf("\n--- Sharpe Orani Yorumu ---\n");
    if (sharpeOrani >= 3.0) {
        printf("Sharpe Orani (%.4lf), Mukemmel bir risk-ayarli performansi gosteriyor (3'un uzeri).\n", sharpeOrani);
    } else if (sharpeOrani >= 2.0) {
        printf("Sharpe Orani (%.4lf), Cok iyi bir risk-ayarli performansi gosteriyor (2'nin uzeri).\n", sharpeOrani);
    } else if (sharpeOrani >= 1.0) {
        printf("Sharpe Orani (%.4lf), Iyi bir risk-ayarli performansi gosteriyor (1'in uzeri).\n", sharpeOrani);
    } else {
        printf("Sharpe Orani (%.4lf), 1'in altindadir. Bu, portfoyun riskine gore risksiz yatirimdan yeterince fazla getiri saglayamadigini gosterir.\n", sharpeOrani);
    }
}

int main() {
    char devamEt = 'E'; // E (Evet) ile baþlar
    
    printf("--- Sharpe Orani Hesaplayicisi ve Analizi ---\n\n");

    // Kullanýcý 'E' (veya 'e') dediði sürece döngü devam eder.
    while (toupper(devamEt) == 'E') {
        
        hesaplaSharpeOraniTekCalisma();
        
        // Kullanýcýya tekrar devam edip etmek istemediðini sorma
        printf("\nBaska bir hesaplama yapmak ister misiniz? (E/H): ");
        
        // Karakteri okuma
        if (scanf(" %c", &devamEt) != 1) { // Boþluk (' ') scanf'in önceki giriþlerde kalan boþluklarý atlamasýný saðlar.
             devamEt = 'H'; // Okuma hatasý olursa döngüyü sonlandýr
        }
        
        // Tamponu temizleme (Tekrar çalýþma seçiminden sonraki enter tuþunu atar)
        int c;
        while ((c = getchar()) != '\n' && c != EOF); 

        // Programýn yeni bir hesaplama için hazýr olduðunu gösteren ayýrýcý
        if (toupper(devamEt) == 'E') {
            printf("\n======================================================\n");
        }
    }

    printf("\nProgram sonlandiriliyor.\n");
    return 0;
}

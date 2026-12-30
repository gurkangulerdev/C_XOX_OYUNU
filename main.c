#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Oyun Tahtasının Dizisi
char oyun_tahtasi[3][3] = {
    {'1', '2', '3'},
    {'4', '5', '6'},
    {'7', '8', '9'},
};

int secim;

// Fonksiyon Bildirimleri
void ekrani_temizle();
void tahta_ciz();
void tahta_sifirla();
char kazanan_kim();
int guvenli_sayi_al();
int bilgisayar_hamlesi_sec();
void tek_kisilik_oyun();
void iki_kisilik_oyun();

int main(int argc, char const *argv[])
{
    srand(time(NULL));

    while (1)
    {
        ekrani_temizle();
        tahta_sifirla();

        printf("------------ XOX OYUNU ---------------\n");
        printf("1. TEK KİŞİLİK OYUN\n");
        printf("2. İKİ KİŞİLİK OYUN\n");
        printf("3. ÇIKIŞ YAP\n");
        printf("[?] LÜTFEN SEÇİMİNİZİ YAPINIZ ----> ");

        secim = guvenli_sayi_al();

        if (secim == 1)
        {
            tek_kisilik_oyun();
        }
        else if (secim == 2)
        {
            iki_kisilik_oyun();
        }
        else if (secim == 3)
        {
            printf("\nÇıkış yapılıyor...\n");
            break;
        }
        else
        {
            printf("\n[-] GEÇERSİZ SEÇİM! Tekrar denemek için Enter'a basın...");
            getchar();
        }
    }

    return 0;
}

// Harf/sembol girildiğinde programın bozulmasını önleyen güvenli giriş fonksiyonu
int guvenli_sayi_al()
{
    int sayi;
    // scanf başarılı bir tam sayı okuyamazsa (sonuç 1 değilse)
    if (scanf("%d", &sayi) != 1)
    {
        while (getchar() != '\n')
            ;      // Hatalı girişi tampon bellekten temizle
        return -1; // Geçersiz değer döndür
    }
    while (getchar() != '\n')
        ; // Sayıdan sonra girilen fazlalıkları temizle
    return sayi;
}

// Ekranı Temizleyen Fonksiyon
void ekrani_temizle()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Yeni oyun için tahtayı 1-9 rakamlarına döndüren fonksiyon
void tahta_sifirla()
{
    char rakam = '1';
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            oyun_tahtasi[i][j] = rakam++;
        }
    }
}

// Tahtayı Hazırlayan Fonksiyon
void tahta_ciz()
{
    printf("------------------- XOX OYUNU --------------------\n");
    printf("|          %c        |        %c      |       %c     |\n", oyun_tahtasi[0][0], oyun_tahtasi[0][1], oyun_tahtasi[0][2]);
    printf("|___________________|_______________|_____________|\n");
    printf("|          %c        |        %c      |       %c     |\n", oyun_tahtasi[1][0], oyun_tahtasi[1][1], oyun_tahtasi[1][2]);
    printf("|___________________|_______________|_____________|\n");
    printf("|          %c        |        %c      |       %c     |\n", oyun_tahtasi[2][0], oyun_tahtasi[2][1], oyun_tahtasi[2][2]);
    printf("|___________________|_______________|_____________|\n");
    printf("|                 KODLAYAN: GÜRKAN GÜLER          |\n");
    printf("|_________________________________________________|\n");
}

// Kazananı Kontrol Eden Fonksiyon
char kazanan_kim()
{
    for (int i = 0; i < 3; i++)
    {
        if (oyun_tahtasi[i][0] == oyun_tahtasi[i][1] && oyun_tahtasi[i][1] == oyun_tahtasi[i][2])
            return oyun_tahtasi[i][0];
        if (oyun_tahtasi[0][i] == oyun_tahtasi[1][i] && oyun_tahtasi[1][i] == oyun_tahtasi[2][i])
            return oyun_tahtasi[0][i];
    }
    if (oyun_tahtasi[0][0] == oyun_tahtasi[1][1] && oyun_tahtasi[1][1] == oyun_tahtasi[2][2])
        return oyun_tahtasi[0][0];
    if (oyun_tahtasi[0][2] == oyun_tahtasi[1][1] && oyun_tahtasi[1][1] == oyun_tahtasi[2][0])
        return oyun_tahtasi[0][2];

    return ' ';
}

// Bilgisayar için akıllı hamle belirleyen fonksiyon (1-9 arası döner)
int bilgisayar_hamlesi_sec()
{
    char eski_deger;

    // 1. ÖNCELİK: Bilgisayar ('O') bu hamlede kazanabiliyorsa kazan
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (oyun_tahtasi[i][j] != 'X' && oyun_tahtasi[i][j] != 'O')
            {
                eski_deger = oyun_tahtasi[i][j];
                oyun_tahtasi[i][j] = 'O';
                if (kazanan_kim() == 'O')
                {
                    oyun_tahtasi[i][j] = eski_deger;
                    return (i * 3) + j + 1;
                }
                oyun_tahtasi[i][j] = eski_deger;
            }
        }
    }

    // 2. ÖNCELİK: Oyuncu ('X') bir sonraki hamlede kazanacaksa onu engelle
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (oyun_tahtasi[i][j] != 'X' && oyun_tahtasi[i][j] != 'O')
            {
                eski_deger = oyun_tahtasi[i][j];
                oyun_tahtasi[i][j] = 'X';
                if (kazanan_kim() == 'X')
                {
                    oyun_tahtasi[i][j] = eski_deger;
                    return (i * 3) + j + 1;
                }
                oyun_tahtasi[i][j] = eski_deger;
            }
        }
    }

    // 3. ÖNCELİK: Merkez (5) boşsa orayı al
    if (oyun_tahtasi[1][1] != 'X' && oyun_tahtasi[1][1] != 'O')
    {
        return 5;
    }

    // 4. ÖNCELİK: Köşelerden boş olan varsa rastgele birini seç (1, 3, 7, 9)
    int koseler[4] = {1, 3, 7, 9};
    int bos_koseler[4];
    int kose_sayaci = 0;
    for (int k = 0; k < 4; k++)
    {
        int r = (koseler[k] - 1) / 3;
        int c = (koseler[k] - 1) % 3;
        if (oyun_tahtasi[r][c] != 'X' && oyun_tahtasi[r][c] != 'O')
        {
            bos_koseler[kose_sayaci++] = koseler[k];
        }
    }
    if (kose_sayaci > 0)
    {
        return bos_koseler[rand() % kose_sayaci];
    }

    // 5. ÖNCELİK: Kalan boş karelerden rastgele birini seç
    int hamle, r, c;
    do
    {
        hamle = (rand() % 9) + 1;
        r = (hamle - 1) / 3;
        c = (hamle - 1) % 3;
    } while (oyun_tahtasi[r][c] == 'X' || oyun_tahtasi[r][c] == 'O');

    return hamle;
}

// Tek Kişilik Oyun Modu
void tek_kisilik_oyun()
{
    int hamle, satir, sutun, sayac = 0, bilgisayar_hamle;
    char sonuc = ' ';

    while (1)
    {
        ekrani_temizle();
        tahta_ciz();

        if (sayac % 2 == 0)
        {
            printf("[+] LÜTFEN HAMLENİZİ GİRİNİZ (X) ----> ");
            hamle = guvenli_sayi_al();

            if (hamle < 1 || hamle > 9)
            {
                printf("\n[-] HATALI GİRİŞ! LÜTFEN 1 İLE 9 ARASINDA BİR SAYI GİRİNİZ...\n");
                getchar();
                continue;
            }
            satir = (hamle - 1) / 3;
            sutun = (hamle - 1) % 3;

            if (oyun_tahtasi[satir][sutun] == 'X' || oyun_tahtasi[satir][sutun] == 'O')
            {
                printf("[-] HAMLE DOLU LÜTFEN GEÇERLİ HAMLE GİRİNİZ...\n");
                getchar();
                continue;
            }
            oyun_tahtasi[satir][sutun] = 'X';
        }
        else
        {
            bilgisayar_hamle = bilgisayar_hamlesi_sec();
            satir = (bilgisayar_hamle - 1) / 3;
            sutun = (bilgisayar_hamle - 1) % 3;
            oyun_tahtasi[satir][sutun] = 'O';
        }

        sayac++;
        sonuc = kazanan_kim();

        if (sonuc == 'X' || sonuc == 'O' || sayac == 9)
        {
            ekrani_temizle();
            tahta_ciz();
            if (sonuc == 'X')
                printf("\n[+] TEBRİKLER! OYUNU KAZANDINIZ!\n");
            else if (sonuc == 'O')
                printf("\n[-] BİLGİSAYAR KAZANDI!\n");
            else
                printf("\n[!] OYUN BERABERE BİTTİ!\n");

            printf("\nAna menüye dönmek için Enter'a basın...");
            getchar();
            break;
        }
    }
}

// İki Kişilik Oyun Modu
void iki_kisilik_oyun()
{
    int hamle, satir, sutun, sayac = 0;
    char sonuc = ' ';
    char aktif_oyuncu;

    while (1)
    {
        ekrani_temizle();
        tahta_ciz();

        aktif_oyuncu = (sayac % 2 == 0) ? 'X' : 'O';
        printf("[+] %c OYUNCUSU HAMLENİZİ GİRİNİZ ----> ", aktif_oyuncu);
        hamle = guvenli_sayi_al();

        if (hamle < 1 || hamle > 9)
        {
            printf("\n[-] HATALI GİRİŞ! LÜTFEN 1 İLE 9 ARASINDA BİR SAYI GİRİNİZ...\n");
            getchar();
            continue;
        }

        satir = (hamle - 1) / 3;
        sutun = (hamle - 1) % 3;

        if (oyun_tahtasi[satir][sutun] == 'X' || oyun_tahtasi[satir][sutun] == 'O')
        {
            printf("[-] HAMLE DOLU LÜTFEN GEÇERLİ HAMLE GİRİNİZ...\n");
            getchar();
            continue;
        }

        oyun_tahtasi[satir][sutun] = aktif_oyuncu;
        sayac++;
        sonuc = kazanan_kim();

        if (sonuc == 'X' || sonuc == 'O' || sayac == 9)
        {
            ekrani_temizle();
            tahta_ciz();
            if (sonuc == 'X')
                printf("\n[+] TEBRİKLER! X OYUNCUSU KAZANDI!\n");
            else if (sonuc == 'O')
                printf("\n[+] TEBRİKLER! O OYUNCUSU KAZANDI!\n");
            else
                printf("\n[!] OYUN BERABERE BİTTİ!\n");

            printf("\nAna menüye dönmek için Enter'a basın...");
            getchar();
            break;
        }
    }
}

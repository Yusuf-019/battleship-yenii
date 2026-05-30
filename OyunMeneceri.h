#pragma once 

#include "constants.h"
#include "Oyuncu.h"
#include "TarixceMeneceri.h"

inline void ekranıCiz(Oyuncu* aktiv, Oyuncu* reqib) {
    system("cls");
    cout << R_YASIL << "\n=== NOVBETI HAMLE: " << aktiv->oyuncu_adi << " ===\n\n" << R_SIFIRLA;
    cout << R_AG << "  REQIBIN XERITESI (Hucum zonasi)\n";
    cout << "    A B C D E F G H I J\n";
    cout << "  --------------------\n" << R_SIFIRLA;

    for (int r = 0; r < XERITE_OLCUSU; r++) {
        if (r + 1 < 10)
            cout << " " << r + 1 << "|";
        else
            cout << r + 1 << "|";

        for (int c = 0; c < XERITE_OLCUSU; c++) {
            if (r == aktiv->kursor_satir && c == aktiv->kursor_sutun) {
                cout << R_SARI << "[]" << R_SIFIRLA;
            }
            else {
                char simvol = reqib->xerite.duman_toru[r][c];
                if (simvol == 'A') {
                    cout << R_QIRMIZI << " A" << R_SIFIRLA;
                }
                else if (simvol == 'M') {
                    cout << R_BOZ << " M" << R_SIFIRLA;
                }
                else {
                    cout << R_MAVI << " ~" << R_SIFIRLA;
                }
            }
        }
        cout << "|\n";
    }
    cout << "  --------------------\n\n";
}

inline void ekraniGizle(string novbedekiOyuncu) {
    system("cls");
    cout << R_QIRMIZI << "\n\n==================================================\n";
    cout << "                DIQQET! DIQQET!                   \n";
    cout << "==================================================\n" << R_SIFIRLA;
    cout << "  Ekran hazirda gizledilib.\n";
    cout << "  Zehmet olmasa klaviaturani [ " << R_SARI << novbedekiOyuncu << R_SIFIRLA << " ] sexsine verin.\n\n";
    cout << R_QIRMIZI << "  O biri oyuncu ekrana BAXMASIN!\n";
    cout << "==================================================\n" << R_SIFIRLA;
    cout << "  Davam etmek ucun ENTER duymesini basin...";

    while (true) {
        int d = _getch();
        if (d == 13)
            break;
    }
}

inline int oxluMenyuSecimi(string basliq, vector<string> variantlar) {
    int secilenIndex = 0;
    int say = variantlar.size();
    while (true) {
        system("cls");
        cout << R_YASIL << "=================================\n";
        cout << "        " << basliq << "\n";
        cout << "=================================\n" << R_SIFIRLA;

        for (int i = 0; i < say; i++) {
            if (i == secilenIndex) {
                cout << R_SARI << " -> [ " << variantlar[i] << " ]\n" << R_SIFIRLA;
            }
            else {
                cout << "      " << variantlar[i] << "\n";
            }
        }
        cout << R_YASIL << "=================================\n" << R_SIFIRLA;
        cout << "Idare: OXlar | Secim: ENTER\n";

        int duyme = duymeOxu();
        if (duyme == YUXARI) {
            if (secilenIndex > 0)
                secilenIndex--;
            else
                secilenIndex = say - 1;
        }
        else if (duyme == ASAGI) {
            if (secilenIndex < say - 1)
                secilenIndex++;
            else
                secilenIndex = 0;
        }
        else if (duyme == 13) {
            return secilenIndex;
        }
    }
}

class OyunMeneceri {
    Oyuncu* o1;
    Oyuncu* o2;
public:
    OyunMeneceri(Oyuncu* a, Oyuncu* b) {
        o1 = a;
        o2 = b;
    }
    ~OyunMeneceri() {
        delete o1;
        delete o2;
    }

    void oyunuBaslat() {
        if (o1->oyuncu_tipi == 0) {
            ekraniGizle(o1->oyuncu_adi);
            o1->gemileriQur();
        }

        if (o2->oyuncu_tipi == 0) {
            ekraniGizle(o2->oyuncu_adi);
            o2->gemileriQur();
        }

        Oyuncu* siraKimsedir = o1;
        Oyuncu* hedefKmdir = o2;

        if (siraKimsedir->oyuncu_tipi != 2) {
            ekraniGizle(siraKimsedir->oyuncu_adi);
        }

        while (true) {
            if (siraKimsedir->oyuncu_tipi == 2) {
                ekranıCiz(siraKimsedir, hedefKmdir);
                cout << "\nBot ates acir...\n";
                bool deydi = siraKimsedir->hucumEt(hedefKmdir->xerite);
                ekranıCiz(siraKimsedir, hedefKmdir);
                if (deydi) {
                    cout << R_QIRMIZI << "Bot gaminizi VURDU! \n" << R_SIFIRLA;
                }
                else {
                    cout << "Bot bosa atdi... \n";
                }
            }
            else {
                bool atisBtdi = false;
                while (!atisBtdi) {
                    ekranıCiz(siraKimsedir, hedefKmdir);
                    cout << "Oxlar: Nisan al | ENTER: Ates et | Hedef: " << (char)('A' + siraKimsedir->kursor_sutun) << siraKimsedir->kursor_satir + 1 << "\n";

                    int duyme = duymeOxu();
                    if (duyme == YUXARI && siraKimsedir->kursor_satir > 0)
                        siraKimsedir->kursor_satir--;
                    else if (duyme == ASAGI && siraKimsedir->kursor_satir < XERITE_OLCUSU - 1)
                        siraKimsedir->kursor_satir++;
                    else if (duyme == SOLA && siraKimsedir->kursor_sutun > 0)
                        siraKimsedir->kursor_sutun--;
                    else if (duyme == SAGA && siraKimsedir->kursor_sutun < XERITE_OLCUSU - 1)
                        siraKimsedir->kursor_sutun++;
                    else if (duyme == 13) {
                        try {
                            bool deydi = hedefKmdir->xerite.atesEt(siraKimsedir->kursor_satir, siraKimsedir->kursor_sutun);
                            ekranıCiz(siraKimsedir, hedefKmdir);

                            if (deydi) {
                                cout << R_YASIL << "DURUST ATIS! Reqib gemisi vuruldu! [A] \n" << R_SIFIRLA;
                            }
                            else {
                                cout << R_BOZ << "Teessuf, bosa getdi... [M] \n" << R_SIFIRLA;
                            }

                            cout << "\nNovbe deyisir, davam etmek ucun ENTER basin...";
                            while (_getch() != 13);

                            atisBtdi = true;
                        }
                        catch (const TekrarAtesXetasi& e) {
                            cout << R_SARI << "\n" << e.what() << "\n" << R_SIFIRLA;
                        }
                        catch (const exception& e) {
                            cout << "\nXeta bas verdi!\n";
                        }
                    }
                }
            }

            if (hedefKmdir->xerite.hamisiBatdi()) {
                system("cls");
                cout << R_YASIL << "\n\n=========================================\n";
                cout << "          OYUN BITDI! QALIB: " << siraKimsedir->oyuncu_adi << "\n";
                cout << "=========================================\n\n" << R_SIFIRLA;

                TarixceMeneceri::oyunuYaddaSaxla(siraKimsedir->oyuncu_adi);
                cout << "Oyun neticesi tarixceye elave edildi!\n\n";

                cout << "Cixis ucun ENTER basin...";
                while (_getch() != 13);
                break;
            }

            Oyuncu* temp = siraKimsedir;
            siraKimsedir = hedefKmdir;
            hedefKmdir = temp;

            if (siraKimsedir->oyuncu_tipi != 2) {
                ekraniGizle(siraKimsedir->oyuncu_adi);
            }
        }
    }
};


#pragma once


#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#include <vector>     
#include <cstdlib>
#include <ctime>
#include <conio.h>
#include <fstream>    

using namespace std;

#define YUXARI  72
#define ASAGI   80
#define SAGA    77
#define SOLA    75

const int XERITE_OLCUSU = 10;

#define R_SIFIRLA   "\033[0m"
#define R_QALIN     "\033[1m"
#define R_QIRMIZI   "\033[31m"
#define R_YASIL     "\033[32m"
#define R_SARI      "\033[33m"
#define R_GOU       "\033[34m"
#define R_CEHRAYI   "\033[35m"
#define R_MAVI      "\033[36m"
#define R_AG        "\033[37m"
#define R_BOZ       "\033[90m"

inline int duymeOxu() {
    int c = _getch();
    if (c == 0 || c == 224) {
        int c2 = _getch();
        if (c2 == YUXARI)
            return YUXARI;
        if (c2 == ASAGI)
            return ASAGI;
        if (c2 == SOLA)
            return SOLA;
        if (c2 == SAGA)
            return SAGA;
    }
    return c;
}

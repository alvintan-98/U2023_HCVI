#pragma once
#include "UnisonDriver.h"

namespace Helpers {
    StringS1D S1D(const char* v1);
    StringS1D S1D(const char* v1, const char* v2);
    BoolM BM(bool v1);
    BoolM BM(bool v1, bool v2);
    UnsignedM UM(unsigned int v1);
    UnsignedM UM(unsigned int v1, unsigned int v2);
    FloatM FM(double v1);
    FloatM FM(double v1, double v2);
    StringM SM(const char* v1, const char* v2);
    BoolM1D BM1D(bool v1, bool v2);
    BoolM1D BM1D(bool v1, bool v2, bool v3, bool v4);
    FloatM1D FM1D(double v1, double v2);
    FloatM1D FM1D(double v1, double v2, double v3, double v4);
    template <typename E> EnumM<E> EM(E v1);
    template <typename E> EnumM<E> EM(E v1, E v2);

    bool checkInList(const char *, const StringS1D);
}

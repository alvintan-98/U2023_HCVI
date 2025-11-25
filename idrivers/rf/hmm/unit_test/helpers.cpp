#include "helpers.h"

StringS1D Helpers::S1D(const char* v1) {
    StringS1D v(1);   v[0] = v1;
    return v;
}

StringS1D Helpers::S1D(const char* v1, const char* v2) {
    StringS1D v(2);
    v[0] = v1;
    v[1] = v2;
    return v;
}

BoolM Helpers::BM(bool v1) {
    BoolM v;
    v[SITE_1] = v1;
    v[SITE_2] = v1;
    return v;
}

BoolM Helpers::BM(bool v1, bool v2) {
    BoolM v;
    v[SITE_1] = v1;
    v[SITE_2] = v2;
    return v;
}


UnsignedM Helpers::UM(unsigned int v1) {
    UnsignedM v;
    v[SITE_1] = v1;
    v[SITE_2] = v1;
    return v;
}


UnsignedM Helpers::UM(unsigned int v1, unsigned int v2) {
    UnsignedM v;
    v[SITE_1] = v1;
    v[SITE_2] = v2;
    return v;
}


FloatM Helpers::FM(double v1) {
    FloatM v;
    v[SITE_1] = v1;
    v[SITE_2] = v1;
    return v;
}

FloatM Helpers::FM(double v1, double v2) {
    FloatM v;
    v[SITE_1] = v1;
    v[SITE_2] = v2;
    return v;
}

StringM Helpers::SM(const char* v1, const char* v2) {
    StringM v;
    v[SITE_1] = v1;
    v[SITE_2] = v2;
    return v;
}

BoolM1D Helpers::BM1D(bool v1, bool v2) {
    BoolM1D v(1);
    v[SITE_1][0] = v1;
    v[SITE_2][0] = v2;
    return v;
}

BoolM1D Helpers::BM1D(bool v1, bool v2, bool v3, bool v4) {
    BoolM1D v(2);
    v[SITE_1][0] = v1;
    v[SITE_2][0] = v2;
    v[SITE_1][1] = v3;
    v[SITE_2][1] = v4;
    return v;
}

FloatM1D Helpers::FM1D(double v1, double v2) {
    FloatM1D v(2);
    v[SITE_1][0] = v1;
    v[SITE_1][1] = v2;
    v[SITE_2][0] = v1;
    v[SITE_2][1] = v2;
    return v;
}

FloatM1D Helpers::FM1D(double v1, double v2, double v3, double v4) {
    FloatM1D v(2);
    v[SITE_1][0] = v1;
    v[SITE_2][0] = v2;
    v[SITE_1][1] = v3;
    v[SITE_2][1] = v4;
    return v;
}

template <typename E> EnumM<E> Helpers::EM(E v1) {
    EnumM<E> v;
    v[SITE_1] = v1;
    v[SITE_2] = v1;
    return v;
}

template <typename E> EnumM<E> Helpers::EM(E v1, E v2) {
    EnumM<E> v;
    v[SITE_1] = v1;
    v[SITE_2] = v2;
    return v;
}

bool Helpers::checkInList(const char *find, StringS1D list) {
    return list.AnyEqual(find);
}

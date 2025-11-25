#include <Unison.h>
#include "GP_Level2.h"

class L1SubClass {
private:
    double * dblPtr;

public:
    L1SubClass(double d){dblPtr = new double; *dblPtr = d;}
    ~L1SubClass(){if (dblPtr) delete dblPtr;}
    double Func1L1SubClass(const FloatS& fs);
    double Func1L1SubClass();
    double Func1L1SubClass(const FloatS& fs, double d1, double d2);
    inline void Func2L1SubClass(double * dptr) {*dblPtr = *dptr;}

    static inline bool ReturnBool(bool b = true) {return b;}

    L2SubClass Level2PublicSubClass;
};

class MainClass {
private:
    L1SubClass Level1PrivateSubClass;
    int FuncLevel1Private() { return 0; }

    int privateInt;
    
public:
    MainClass(int i);
    ~MainClass();
    int Func1Public(int in = 0);
    int Func2Public();
    void Clear();

    L1SubClass Level1PublicSubClass;
    IntM mainIntM;
    UnsignedM1D mainUnsignedM1D;
};

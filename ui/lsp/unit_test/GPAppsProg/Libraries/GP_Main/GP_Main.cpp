#include "GP_Main.h"

double L1SubClass::Func1L1SubClass(const FloatS& fs)
{
    return fs;
}

double L1SubClass::Func1L1SubClass()
{
    return 0.0;
}

double L1SubClass::Func1L1SubClass(const FloatS& fs, double d1, double d2)
{
    return fs + d1 + d2;
}

MainClass::MainClass(int i):
privateInt(i),
mainIntM(12),
Level1PrivateSubClass(1.0),
Level1PublicSubClass(2.0)
{
    int max = 10;
    int siteoffset = 0;
    mainUnsignedM1D.Resize(max);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
        ++siteoffset;
        for (int j = 0; j < max; ++j)
            mainUnsignedM1D[*si][j] == mainIntM[*si]+siteoffset+j;
    }
    // mainIntM should be 12 on all sites
    // mainUnsignedM1D should be 13-22 on site1, 14-23 on site2 ...
}

MainClass::~MainClass() {}


int MainClass::Func1Public(int in)
{
    privateInt = in;
    return privateInt;
}

int MainClass::Func2Public()
{
    return privateInt;
}

void MainClass::Clear() {}

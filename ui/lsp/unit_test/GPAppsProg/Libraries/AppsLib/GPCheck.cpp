#include <Unison.h>
#include "GP_Main.h"

using namespace std;

namespace {
    IntM mainIntM = 55;
    IntM mainintm = 33;
    UnsignedM1D mainUnsignedM1D(5, 5);
    std::vector<double> dblVec;
}

TMResultM Playground() {
    /////////////////////////////////////////////////////
    // Area for Guided Programming Navigation
    /////////////////////////////////////////////////////
    mainIntM = 2;
    MainClass GPM(0);
    GPM.Clear();
    GPM.mainIntM.Clear();
    GPM.Level1PublicSubClass.Level2PublicSubClass.Level3Struct.myInt1 = 1;
    GPM.Level1PublicSubClass.Level2PublicSubClass.Level3Struct.SomeL3StructFunc();
    GPM.Level1PublicSubClass.Func1L1SubClass(1.1mV);
    GPM.Func1Public(0);
    GPM.Level1PublicSubClass.Level2PublicSubClass.SomeL2Func();



    /////////////////////////////////////////////////////
    // Area for Guided Programming Development
    /////////////////////////////////////////////////////
    // GPM.Level1PublicSubClass.FuncL1SubClass(3.3, 2.2, 1.1);

    // L1SubClass * l1 = new L1SubClass(1.0);

    
    
    /////////////////////////////////////////////////////
    // Breakpoint line for Guided Programming Debug
    /////////////////////////////////////////////////////
    GPM.mainUnsignedM1D = UnsignedM1D(2, 99);
    mainIntM = 3;
    
    return TM_PASS;
}


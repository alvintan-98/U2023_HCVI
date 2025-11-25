Unison:SyntaxRevision6.310000;
__Mask DianaSpec1Mask1 {
    DianaSpec1P1 = Min;
    DianaSpec1P2 = Min;
    DianaSpec1P3 = Min;
}
__Mask DianaSpec1Mask2 {
    DianaSpec1P1 = Typ;
    DianaSpec1P2 = Typ;
    DianaSpec1P3 = Typ;
}
__Mask DianaSpec1Mask3 {
    DianaSpec1P1 = Max;
    DianaSpec1P2 = Max;
    DianaSpec1P3 = Max;
}
__Mask DianaSpec2Mask1 {
    DianaSpec2P1 = Max;
    DianaSpec2P2 = Max;
    DianaSpec2P3 = Max;
}
__Mask DianaSpec2Mask2 {
    DianaSpec2P1 = Typ;
    DianaSpec2P2 = Typ;
    DianaSpec2P3 = Typ;
}
__Mask DianaSpec2Mask3 {
    DianaSpec2P1 = Min;
    DianaSpec2P2 = Min;
    DianaSpec2P3 = Min;
    DianaSpec2P4 = Min;
}

__Mask DianaSpec3Mask1 {
    DianaSpec3P1 = Typ;
    DianaSpec3P2 = Typ;
    DianaSpec3P3 = Typ;
}
__Mask DianaSpec4Mask1 {
    DianaSpec4P1 = Typ;
    DianaSpec4P2 = Typ;
    DianaSpec4P3 = Typ;
}

__Spec DianaSpec1 {
    __Category Cat1 {
        DianaSpec1P1.Min = "1";
        DianaSpec1P1.Typ = "2";
        DianaSpec1P1.Max = "3";
        DianaSpec1P2.Min = "4";
        DianaSpec1P2.Typ = "5";
        DianaSpec1P2.Max = "6";
        DianaSpec1P3.Min = "7";
        DianaSpec1P3.Typ = "8";
        DianaSpec1P3.Max = "9";
    }
    __Category Cat2 {
        DianaSpec1P1.Min = "10";
        DianaSpec1P1.Typ = "20";
        DianaSpec1P1.Max = "30";
        DianaSpec1P2.Min = "40";
        DianaSpec1P2.Typ = "50";
        DianaSpec1P2.Max = "60";
        DianaSpec1P3.Min = "70";
        DianaSpec1P3.Typ = "80";
        DianaSpec1P3.Max = "90";
    }
    __Category Cat3 {
        DianaSpec1P1.Min = "100";
        DianaSpec1P1.Typ = "200";
        DianaSpec1P1.Max = "300";
        DianaSpec1P2.Min = "400";
        DianaSpec1P2.Typ = "500";
        DianaSpec1P2.Max = "600";
        DianaSpec1P3.Min = "700";
        DianaSpec1P3.Typ = "800";
        DianaSpec1P3.Max = "900";
    }
    __ParamGlobals {
            DianaSpec1P1 { __Type = SCALAR; }
            DianaSpec1P2 { __Type = SCALAR; }
            DianaSpec1P3 { __Type = SCALAR; }
    }
}
__Spec DianaSpec2 {
    __Category Cat1 {
        DianaSpec2P1.Min = "-1";
        DianaSpec2P1.Typ = "-2";
        DianaSpec2P1.Max = "-3";
        DianaSpec2P2.Min = "-4";
        DianaSpec2P2.Typ = "-5";
        DianaSpec2P2.Max = "-6";
        DianaSpec2P3.Min = "-7";
        DianaSpec2P3.Typ = "-8";
        DianaSpec2P3.Max = "-9";
    }
    __Category  Cat2{
        DianaSpec2P1.Min = "-10";
        DianaSpec2P1.Typ = "-20";
        DianaSpec2P1.Max = "-30";
        DianaSpec2P2.Min = "-40";
        DianaSpec2P2.Typ = "-50";
        DianaSpec2P2.Max = "-60";
        DianaSpec2P3.Min = "-70";
        DianaSpec2P3.Typ = "-80";
        DianaSpec2P3.Max = "-90";
    }
    __Category  Cat3{
        DianaSpec2P1.Min = "-100";
        DianaSpec2P1.Typ = "-200";
        DianaSpec2P1.Max = "-300";
        DianaSpec2P2.Min = "-400";
        DianaSpec2P2.Typ = "-500";
        DianaSpec2P2.Max = "-600";
        DianaSpec2P3.Min = "-700";
        DianaSpec2P3.Typ = "-800";
        DianaSpec2P3.Max = "-900";
        DianaSpec2P4.Min = "DianaSpec2P1 + DianaSpec2P2";
    }
    __ParamGlobals {
            DianaSpec2P1 { __Type = SCALAR; }
            DianaSpec2P2 { __Type = SCALAR; }
            DianaSpec2P3 { __Type = SCALAR; }
            DianaSpec2P4 { __Type = SCALAR; }
    }
}
__Spec DianaSpec3 {
    __Category Cat1 {
        DianaSpec3P1.Min = "-1000";
        DianaSpec3P1.Typ = "-2000";
        DianaSpec3P1.Max = "-3000";
        DianaSpec3P2.Min = "-4000";
        DianaSpec3P2.Typ = "-5000";
        DianaSpec3P2.Max = "-6000";
        DianaSpec3P3.Min = "-7000";
        DianaSpec3P3.Typ = "-8000";
        DianaSpec3P3.Max = "-9000";
    }
    __Category  Cat2{
        DianaSpec3P1.Min = "-10000";
        DianaSpec3P1.Typ = "-20000";
        DianaSpec3P1.Max = "-30000";
        DianaSpec3P2.Min = "-40000";
        DianaSpec3P2.Typ = "-50000";
        DianaSpec3P2.Max = "-60000";
        DianaSpec3P3.Min = "-70000";
        DianaSpec3P3.Typ = "-80000";
        DianaSpec3P3.Max = "-90000";
    }
    __ParamGlobals {
            DianaSpec3P1 { __Type = SCALAR; }
            DianaSpec3P2 { __Type = SCALAR; }
            DianaSpec3P3 { __Type = SCALAR; }
    }
}

__Spec DianaSpec4 {
    __Category Cat1 {
        DianaSpec4P1.Min = "1000";
        DianaSpec4P1.Typ = "2000";
        DianaSpec4P1.Max = "3000";
        DianaSpec4P2.Min = "4000";
        DianaSpec4P2.Typ = "5000";
        DianaSpec4P2.Max = "6000";
        DianaSpec4P3.Min = "7000";
        DianaSpec4P3.Typ = "8000";
        DianaSpec4P3.Max = "9000";
    }
    __Category Cat2 {
        DianaSpec4P1.Min = "10000";
        DianaSpec4P1.Typ = "20000";
        DianaSpec4P1.Max = "30000";
        DianaSpec4P2.Min = "40000";
        DianaSpec4P2.Typ = "50000";
        DianaSpec4P2.Max = "60000";
        DianaSpec4P3.Min = "70000";
        DianaSpec4P3.Typ = "80000";
        DianaSpec4P3.Max = "90000";
    }
    __ParamGlobals {
            DianaSpec4P1 { __Type = SCALAR; }
            DianaSpec4P2 { __Type = SCALAR; }
            DianaSpec4P3 { __Type = SCALAR; }
    }
}

Unison:SyntaxRevision1709.1;
__PinType ResPinType {
    __Type = ResourcePin;
}

__PinType VIPinType {
    __Type = VIPin;
}
__PinType VIPinType12p5V {
    __Type = VIPin;
    Min {
        PinVoltage = __Expression { __String = "-12.5V"; }
    }
    Max {
        PinVoltage = __Expression { __String = "12.5V"; }
    }
}
__PinType VIPinType25V {
    __Type = VIPin;
    Min {
        PinVoltage = __Expression { __String = "-2.0V"; }
    }
    Max {
        PinVoltage = __Expression { __String = "25.0V"; }
    }
}

__AdapterBoard my_lb_12p5V {
    __Pin { __Name = pin1; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_1; __SlotChannel[2] = Slot33.VI_1; }
    }
    __Pin { __Name = pin2; __XCoord = (100,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_2; __SlotChannel[2] = Slot33.VI_2; }
    }
    __Pin { __Name = pin3; __XCoord = (200,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_3; __SlotChannel[2] = Slot33.VI_3; }
    }
    __Pin { __Name = pin4; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_4; __SlotChannel[2] = Slot33.VI_4; }
    }
    __Pin { __Name = pin5; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_5; __SlotChannel[2] = Slot33.VI_5; }
    }
    __Pin { __Name = pin6; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_6; __SlotChannel[2] = Slot33.VI_6; }
    }
    __Pin { __Name = pin7; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_7; __SlotChannel[2] = Slot33.VI_7; }
    }
    __Pin { __Name = pin8; __XCoord = (100,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_8; __SlotChannel[2] = Slot33.VI_8; }
    }
    __Pin { __Name = pin9; __XCoord = (200,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_9; __SlotChannel[2] = Slot33.VI_9; }
    }
    __Pin { __Name = pin10; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_10; __SlotChannel[2] = Slot33.VI_10; }
    }
    __Pin { __Name = pin11; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_11; __SlotChannel[2] = Slot33.VI_11; }
    }
    __Pin { __Name = pin12; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_12; __SlotChannel[2] = Slot33.VI_12; }
    }
    __Pin { __Name = pin13; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_13; __SlotChannel[2] = Slot33.VI_13; }
    }
    __Pin { __Name = pin14; __XCoord = (100,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_14; __SlotChannel[2] = Slot33.VI_14; }
    }
    __Pin { __Name = pin15; __XCoord = (200,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_15; __SlotChannel[2] = Slot33.VI_15; }
    }
    __Pin { __Name = pin16; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_16; __SlotChannel[2] = Slot33.VI_16; }
    }
    __Pin { __Name = pin17; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_17; __SlotChannel[2] = Slot33.VI_17; }
    }
    __Pin { __Name = pin18; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_18; __SlotChannel[2] = Slot33.VI_18; }
    }
    __Pin { __Name = pin19; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_19; __SlotChannel[2] = Slot33.VI_19; }
    }
    __Pin { __Name = pin20; __XCoord = (100,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_20; __SlotChannel[2] = Slot33.VI_20; }
    }
    __Pin { __Name = pin21; __XCoord = (200,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_21; __SlotChannel[2] = Slot33.VI_21; }
    }
    __Pin { __Name = pin22; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_22; __SlotChannel[2] = Slot33.VI_22; }
    }
    __Pin { __Name = pin23; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_23; __SlotChannel[2] = Slot33.VI_23; }
    }
    __Pin { __Name = pin24; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_24; __SlotChannel[2] = Slot33.VI_24; }
    }
    __Pin { __Name = pin25; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_25; __SlotChannel[2] = Slot33.VI_25; }
    }
    __Pin { __Name = pin26; __XCoord = (100,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_26; __SlotChannel[2] = Slot33.VI_26; }
    }
    __Pin { __Name = pin27; __XCoord = (200,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_27; __SlotChannel[2] = Slot33.VI_27; }
    }
    __Pin { __Name = pin28; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_28; __SlotChannel[2] = Slot33.VI_28; }
    }
    __Pin { __Name = pin29; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_29; __SlotChannel[2] = Slot33.VI_29; }
    }
    __Pin { __Name = pin30; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_30; __SlotChannel[2] = Slot33.VI_30; }
    }
    __Pin { __Name = pin31; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_31; __SlotChannel[2] = Slot33.VI_31; }
    }
    __Pin { __Name = pin32; __XCoord = (100,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_32; __SlotChannel[2] = Slot33.VI_32; }
    }
    __Pin { __Name = pin33; __XCoord = (200,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_33; __SlotChannel[2] = Slot33.VI_33; }
    }
    __Pin { __Name = pin34; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_34; __SlotChannel[2] = Slot33.VI_34; }
    }
    __Pin { __Name = pin35; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_35; __SlotChannel[2] = Slot33.VI_35; }
    }
    __Pin { __Name = pin36; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_36; __SlotChannel[2] = Slot33.VI_36; }
    }
    __Pin { __Name = pin37; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_37; __SlotChannel[2] = Slot33.VI_37; }
    }
    __Pin { __Name = pin38; __XCoord = (100,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_38; __SlotChannel[2] = Slot33.VI_38; }
    }
    __Pin { __Name = pin39; __XCoord = (200,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_39; __SlotChannel[2] = Slot33.VI_39; }
    }
    __Pin { __Name = pin40; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_40; __SlotChannel[2] = Slot33.VI_40; }
    }
    __Pin { __Name = pin41; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_41; __SlotChannel[2] = Slot33.VI_41; }
    }
    __Pin { __Name = pin42; __XCoord = (100,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_42; __SlotChannel[2] = Slot33.VI_42; }
    }
    __Pin { __Name = pin43; __XCoord = (200,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_43; __SlotChannel[2] = Slot33.VI_43; }
    }
    __Pin { __Name = pin44; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_44; __SlotChannel[2] = Slot33.VI_44; }
    }
    __Pin { __Name = pin45; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_45; __SlotChannel[2] = Slot33.VI_45; }
    }
    __Pin { __Name = pin46; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_46; __SlotChannel[2] = Slot33.VI_46; }
    }
    __Pin { __Name = pin47; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_47; __SlotChannel[2] = Slot33.VI_47; }
    }
    __Pin { __Name = pin48; __XCoord = (100,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_48; __SlotChannel[2] = Slot33.VI_48; }
    }
    __Pin { __Name = pin49; __XCoord = (200,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_49; __SlotChannel[2] = Slot33.VI_49; }
    }
    __Pin { __Name = pin50; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_50; __SlotChannel[2] = Slot33.VI_50; }
    }
    __Pin { __Name = pin51; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_51; __SlotChannel[2] = Slot33.VI_51; }
    }
    __Pin { __Name = pin52; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_52; __SlotChannel[2] = Slot33.VI_52; }
    }
    __Pin { __Name = pin53; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_53; __SlotChannel[2] = Slot33.VI_53; }
    }
    __Pin { __Name = pin54; __XCoord = (100,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_54; __SlotChannel[2] = Slot33.VI_54; }
    }
    __Pin { __Name = pin55; __XCoord = (200,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_55; __SlotChannel[2] = Slot33.VI_55; }
    }
    __Pin { __Name = pin56; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_56; __SlotChannel[2] = Slot33.VI_56; }
    }
    __Pin { __Name = pin57; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_57; __SlotChannel[2] = Slot33.VI_57; }
    }
    __Pin { __Name = pin58; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_58; __SlotChannel[2] = Slot33.VI_58; }
    }
    __Pin { __Name = pin59; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_59; __SlotChannel[2] = Slot33.VI_59; }
    }
    __Pin { __Name = pin60; __XCoord = (100,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_60; __SlotChannel[2] = Slot33.VI_60; }
    }
    __Pin { __Name = pin61; __XCoord = (200,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_61; __SlotChannel[2] = Slot33.VI_61; }
    }
    __Pin { __Name = pin62; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_62; __SlotChannel[2] = Slot33.VI_62; }
    }
    __Pin { __Name = pin63; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_63; __SlotChannel[2] = Slot33.VI_63; }
    }
    __Pin { __Name = pin64; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_64; __SlotChannel[2] = Slot33.VI_64; }
    }
    __Pin { __Name = pin65; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_65; __SlotChannel[2] = Slot33.VI_65; }
    }
    __Pin { __Name = pin66; __XCoord = (100,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_66; __SlotChannel[2] = Slot33.VI_66; }
    }
    __Pin { __Name = pin67; __XCoord = (200,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_67; __SlotChannel[2] = Slot33.VI_67; }
    }
    __Pin { __Name = pin68; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_68; __SlotChannel[2] = Slot33.VI_68; }
    }
    __Pin { __Name = pin69; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_69; __SlotChannel[2] = Slot33.VI_69; }
    }
    __Pin { __Name = pin70; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_70; __SlotChannel[2] = Slot33.VI_70; }
    }
    __Pin { __Name = pin71; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_71; __SlotChannel[2] = Slot33.VI_71; }
    }
    __Pin { __Name = pin72; __XCoord = (100,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_72; __SlotChannel[2] = Slot33.VI_72; }
    }
    __Pin { __Name = pin73; __XCoord = (200,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_73; __SlotChannel[2] = Slot33.VI_73; }
    }
    __Pin { __Name = pin74; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_74; __SlotChannel[2] = Slot33.VI_74; }
    }
    __Pin { __Name = pin75; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_75; __SlotChannel[2] = Slot33.VI_75; }
    }
    __Pin { __Name = pin76; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_76; __SlotChannel[2] = Slot33.VI_76; }
    }
    __Pin { __Name = pin77; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_77; __SlotChannel[2] = Slot33.VI_77; }
    }
    __Pin { __Name = pin78; __XCoord = (100,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_78; __SlotChannel[2] = Slot33.VI_78; }
    }
    __Pin { __Name = pin79; __XCoord = (200,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_79; __SlotChannel[2] = Slot33.VI_79; }
    }
    __Pin { __Name = pin80; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_80; __SlotChannel[2] = Slot33.VI_80; }
    }

    __Pin { __Name = pin81; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_81; __SlotChannel[2] = Slot33.VI_81; }
    }
    __Pin { __Name = pin82; __XCoord = (100,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_82; __SlotChannel[2] = Slot33.VI_82; }
    }
    __Pin { __Name = pin83; __XCoord = (200,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_119; __SlotChannel[2] = Slot33.VI_119; }
    }
    __Pin { __Name = pin84; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_120; __SlotChannel[2] = Slot33.VI_120; }
    }
    __Pin { __Name = pin85; __XCoord = (200,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_159; __SlotChannel[2] = Slot33.VI_159; }
    }
    __Pin { __Name = pin86; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_160; __SlotChannel[2] = Slot33.VI_160; }
    }

    __Pin { __Name = pin87; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_161; __SlotChannel[2] = Slot33.VI_161; }
    }
    __Pin { __Name = pin88; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_200; __SlotChannel[2] = Slot33.VI_200; }
    }
    __Pin { __Name = pin89; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_240; __SlotChannel[2] = Slot33.VI_240; }
    }

    __Pin { __Name = pin90; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_241; __SlotChannel[2] = Slot33.VI_241; }
    }
    __Pin { __Name = pin91; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_280; __SlotChannel[2] = Slot33.VI_280; }
    }
    __Pin { __Name = pin92; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType12p5V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_320; __SlotChannel[2] = Slot33.VI_320; }
    }

    __Pin { __Name = trigOut; __XCoord = (0,0); __Shape = 0; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; __SlotChannel[2] = SYSTRIGOUT_2; }
    }
    __Pin { __Name = trigOutShared; __XCoord = (0,0); __Shape = 0; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_3; }
    }

    __MaxSite = 2;
    __SyncToConfig = __True;
}

__AdapterBoard my_lb_25V {
    __Pin { __Name = pin1; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_1; __SlotChannel[2] = Slot33.VI_1; }
    }
    __Pin { __Name = pin2; __XCoord = (100,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_2; __SlotChannel[2] = Slot33.VI_2; }
    }
    __Pin { __Name = pin3; __XCoord = (200,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_3; __SlotChannel[2] = Slot33.VI_3; }
    }
    __Pin { __Name = pin4; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_4; __SlotChannel[2] = Slot33.VI_4; }
    }
    __Pin { __Name = pin5; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_5; __SlotChannel[2] = Slot33.VI_5; }
    }
    __Pin { __Name = pin6; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_6; __SlotChannel[2] = Slot33.VI_6; }
    }
    __Pin { __Name = pin7; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_7; __SlotChannel[2] = Slot33.VI_7; }
    }
    __Pin { __Name = pin8; __XCoord = (100,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_8; __SlotChannel[2] = Slot33.VI_8; }
    }
    __Pin { __Name = pin9; __XCoord = (200,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_9; __SlotChannel[2] = Slot33.VI_9; }
    }
    __Pin { __Name = pin10; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_10; __SlotChannel[2] = Slot33.VI_10; }
    }
    __Pin { __Name = pin11; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_11; __SlotChannel[2] = Slot33.VI_11; }
    }
    __Pin { __Name = pin12; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_12; __SlotChannel[2] = Slot33.VI_12; }
    }
    __Pin { __Name = pin13; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_13; __SlotChannel[2] = Slot33.VI_13; }
    }
    __Pin { __Name = pin14; __XCoord = (100,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_14; __SlotChannel[2] = Slot33.VI_14; }
    }
    __Pin { __Name = pin15; __XCoord = (200,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_15; __SlotChannel[2] = Slot33.VI_15; }
    }
    __Pin { __Name = pin16; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_16; __SlotChannel[2] = Slot33.VI_16; }
    }
    __Pin { __Name = pin17; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_17; __SlotChannel[2] = Slot33.VI_17; }
    }
    __Pin { __Name = pin18; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_18; __SlotChannel[2] = Slot33.VI_18; }
    }
    __Pin { __Name = pin19; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_19; __SlotChannel[2] = Slot33.VI_19; }
    }
    __Pin { __Name = pin20; __XCoord = (100,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_20; __SlotChannel[2] = Slot33.VI_20; }
    }
    __Pin { __Name = pin21; __XCoord = (200,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_21; __SlotChannel[2] = Slot33.VI_21; }
    }
    __Pin { __Name = pin22; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_22; __SlotChannel[2] = Slot33.VI_22; }
    }
    __Pin { __Name = pin23; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_23; __SlotChannel[2] = Slot33.VI_23; }
    }
    __Pin { __Name = pin24; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_24; __SlotChannel[2] = Slot33.VI_24; }
    }
    __Pin { __Name = pin25; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_25; __SlotChannel[2] = Slot33.VI_25; }
    }
    __Pin { __Name = pin26; __XCoord = (100,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_26; __SlotChannel[2] = Slot33.VI_26; }
    }
    __Pin { __Name = pin27; __XCoord = (200,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_27; __SlotChannel[2] = Slot33.VI_27; }
    }
    __Pin { __Name = pin28; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_28; __SlotChannel[2] = Slot33.VI_28; }
    }
    __Pin { __Name = pin29; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_29; __SlotChannel[2] = Slot33.VI_29; }
    }
    __Pin { __Name = pin30; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_30; __SlotChannel[2] = Slot33.VI_30; }
    }
    __Pin { __Name = pin31; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_31; __SlotChannel[2] = Slot33.VI_31; }
    }
    __Pin { __Name = pin32; __XCoord = (100,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_32; __SlotChannel[2] = Slot33.VI_32; }
    }
    __Pin { __Name = pin33; __XCoord = (200,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_33; __SlotChannel[2] = Slot33.VI_33; }
    }
    __Pin { __Name = pin34; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_34; __SlotChannel[2] = Slot33.VI_34; }
    }
    __Pin { __Name = pin35; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_35; __SlotChannel[2] = Slot33.VI_35; }
    }
    __Pin { __Name = pin36; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_36; __SlotChannel[2] = Slot33.VI_36; }
    }
    __Pin { __Name = pin37; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_37; __SlotChannel[2] = Slot33.VI_37; }
    }
    __Pin { __Name = pin38; __XCoord = (100,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_38; __SlotChannel[2] = Slot33.VI_38; }
    }
    __Pin { __Name = pin39; __XCoord = (200,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_39; __SlotChannel[2] = Slot33.VI_39; }
    }
    __Pin { __Name = pin40; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_40; __SlotChannel[2] = Slot33.VI_40; }
    }
    __Pin { __Name = pin41; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_41; __SlotChannel[2] = Slot33.VI_41; }
    }
    __Pin { __Name = pin42; __XCoord = (100,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_42; __SlotChannel[2] = Slot33.VI_42; }
    }
    __Pin { __Name = pin43; __XCoord = (200,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_43; __SlotChannel[2] = Slot33.VI_43; }
    }
    __Pin { __Name = pin44; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_44; __SlotChannel[2] = Slot33.VI_44; }
    }
    __Pin { __Name = pin45; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_45; __SlotChannel[2] = Slot33.VI_45; }
    }
    __Pin { __Name = pin46; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_46; __SlotChannel[2] = Slot33.VI_46; }
    }
    __Pin { __Name = pin47; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_47; __SlotChannel[2] = Slot33.VI_47; }
    }
    __Pin { __Name = pin48; __XCoord = (100,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_48; __SlotChannel[2] = Slot33.VI_48; }
    }
    __Pin { __Name = pin49; __XCoord = (200,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_49; __SlotChannel[2] = Slot33.VI_49; }
    }
    __Pin { __Name = pin50; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_50; __SlotChannel[2] = Slot33.VI_50; }
    }
    __Pin { __Name = pin51; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_51; __SlotChannel[2] = Slot33.VI_51; }
    }
    __Pin { __Name = pin52; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_52; __SlotChannel[2] = Slot33.VI_52; }
    }
    __Pin { __Name = pin53; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_53; __SlotChannel[2] = Slot33.VI_53; }
    }
    __Pin { __Name = pin54; __XCoord = (100,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_54; __SlotChannel[2] = Slot33.VI_54; }
    }
    __Pin { __Name = pin55; __XCoord = (200,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_55; __SlotChannel[2] = Slot33.VI_55; }
    }
    __Pin { __Name = pin56; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_56; __SlotChannel[2] = Slot33.VI_56; }
    }
    __Pin { __Name = pin57; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_57; __SlotChannel[2] = Slot33.VI_57; }
    }
    __Pin { __Name = pin58; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_58; __SlotChannel[2] = Slot33.VI_58; }
    }
    __Pin { __Name = pin59; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_59; __SlotChannel[2] = Slot33.VI_59; }
    }
    __Pin { __Name = pin60; __XCoord = (100,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_60; __SlotChannel[2] = Slot33.VI_60; }
    }
    __Pin { __Name = pin61; __XCoord = (200,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_61; __SlotChannel[2] = Slot33.VI_61; }
    }
    __Pin { __Name = pin62; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_62; __SlotChannel[2] = Slot33.VI_62; }
    }
    __Pin { __Name = pin63; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_63; __SlotChannel[2] = Slot33.VI_63; }
    }
    __Pin { __Name = pin64; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_64; __SlotChannel[2] = Slot33.VI_64; }
    }
    __Pin { __Name = pin65; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_65; __SlotChannel[2] = Slot33.VI_65; }
    }
    __Pin { __Name = pin66; __XCoord = (100,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_66; __SlotChannel[2] = Slot33.VI_66; }
    }
    __Pin { __Name = pin67; __XCoord = (200,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_67; __SlotChannel[2] = Slot33.VI_67; }
    }
    __Pin { __Name = pin68; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_68; __SlotChannel[2] = Slot33.VI_68; }
    }
    __Pin { __Name = pin69; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_69; __SlotChannel[2] = Slot33.VI_69; }
    }
    __Pin { __Name = pin70; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_70; __SlotChannel[2] = Slot33.VI_70; }
    }
    __Pin { __Name = pin71; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_71; __SlotChannel[2] = Slot33.VI_71; }
    }
    __Pin { __Name = pin72; __XCoord = (100,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_72; __SlotChannel[2] = Slot33.VI_72; }
    }
    __Pin { __Name = pin73; __XCoord = (200,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_73; __SlotChannel[2] = Slot33.VI_73; }
    }
    __Pin { __Name = pin74; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_74; __SlotChannel[2] = Slot33.VI_74; }
    }
    __Pin { __Name = pin75; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_75; __SlotChannel[2] = Slot33.VI_75; }
    }
    __Pin { __Name = pin76; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_76; __SlotChannel[2] = Slot33.VI_76; }
    }
    __Pin { __Name = pin77; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_77; __SlotChannel[2] = Slot33.VI_77; }
    }
    __Pin { __Name = pin78; __XCoord = (100,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_78; __SlotChannel[2] = Slot33.VI_78; }
    }
    __Pin { __Name = pin79; __XCoord = (200,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_79; __SlotChannel[2] = Slot33.VI_79; }
    }
    __Pin { __Name = pin80; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_80; __SlotChannel[2] = Slot33.VI_80; }
    }

    __Pin { __Name = pin81; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_81; __SlotChannel[2] = Slot33.VI_81; }
    }
    __Pin { __Name = pin82; __XCoord = (100,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_82; __SlotChannel[2] = Slot33.VI_82; }
    }
    __Pin { __Name = pin83; __XCoord = (200,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_119; __SlotChannel[2] = Slot33.VI_119; }
    }
    __Pin { __Name = pin84; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_120; __SlotChannel[2] = Slot33.VI_120; }
    }
    __Pin { __Name = pin85; __XCoord = (200,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_159; __SlotChannel[2] = Slot33.VI_159; }
    }
    __Pin { __Name = pin86; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_160; __SlotChannel[2] = Slot33.VI_160; }
    }

    __Pin { __Name = pin87; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_161; __SlotChannel[2] = Slot33.VI_161; }
    }
    __Pin { __Name = pin88; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_200; __SlotChannel[2] = Slot33.VI_200; }
    }
    __Pin { __Name = pin89; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_240; __SlotChannel[2] = Slot33.VI_240; }
    }

    __Pin { __Name = pin90; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_241; __SlotChannel[2] = Slot33.VI_241; }
    }
    __Pin { __Name = pin91; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_280; __SlotChannel[2] = Slot33.VI_280; }
    }
    __Pin { __Name = pin92; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType25V;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_320; __SlotChannel[2] = Slot33.VI_320; }
    }

    __Pin { __Name = trigOut; __XCoord = (0,0); __Shape = 0; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; __SlotChannel[2] = SYSTRIGOUT_2; }
    }
    __Pin { __Name = trigOutShared; __XCoord = (0,0); __Shape = 0; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_3; }
    }

    __MaxSite = 2;
    __SyncToConfig = __True;
}

__PinGroup pgHiSampleRate
{
    __Group = __Expression { __String = "pin1+pin2+pin3+pin4+pin9+pin10+pin11+pin12+pin17+pin18+pin19+pin20+pin25+pin26+pin27+pin28+pin33+pin34+pin35+pin36"; }
}
__PinGroup pgLoSampleRate
{
    __Group = __Expression { __String = "pin5+pin6+pin7+pin8+pin13+pin14+pin15+pin16+pin21+pin22+pin23+pin24+pin29+pin30+pin31+pin32+pin37+pin38+pin39+pin40"; }
}
__PinGroup pgOdd
{
    __Group = __Expression { __String = "pin1+pin3+pin5+pin7+pin9+pin11+pin13+pin15+pin17+pin19+pin21+pin23+pin25+pin27+pin29+pin31+pin33+pin35+pin37+pin39+pin41+pin43+pin45+pin47+pin49+pin51+pin53+pin55+pin57+pin59+pin61+pin63+pin65+pin67+pin69+pin71+pin73+pin75+pin77+pin79+pin81+pin83+pin85+pin87+pin89+pin91"; }
}
__PinGroup pgEven
{
    __Group = __Expression { __String = "pin2+pin4+pin6+pin8+pin10+pin12+pin14+pin16+pin18+pin20+pin22+pin24+pin26+pin28+pin30+pin32+pin34+pin36+pin38+pin40+pin42+pin44+pin46+pin48+pin50+pin52+pin54+pin56+pin58+pin60+pin62+pin64+pin66+pin68+pin70+pin72+pin74+pin76+pin78+pin80+pin82+pin84+pin86+pin88+pin90+pin92"; }
}

__PinGroup pgAll
{
    __Group = __Expression { __String = "pin1+pin2+pin3+pin4+pin5+pin6+pin7+pin8+pin9+pin10+pin11+pin12+pin13+pin14+pin15+pin16+pin17+pin18+pin19+pin20+pin21+pin22+pin23+pin24+pin25+pin26+pin27+pin28+pin29+pin30+pin31+pin32+pin33+pin34+pin35+pin36+pin37+pin38+pin39+pin40+pin41+pin42+pin43+pin44+pin45+pin46+pin47+pin48+pin49+pin50+pin51+pin52+pin53+pin54+pin55+pin56+pin57+pin58+pin59+pin60+pin61+pin62+pin63+pin64+pin65+pin66+pin67+pin68+pin69+pin70+pin71+pin72+pin73+pin74+pin75+pin76+pin77+pin78+pin79+pin80+pin81+pin82+pin83+pin84+pin85+pin86+pin87+pin88+pin89+pin90+pin91+pin92"; }
}

__SyncTable SyncTable1 {
    __SyncRow Sync1 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "trigOut"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "pgAll"; __Type = PIN; }
    }
    __SyncRow Sync2 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "trigOutShared"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "pgAll"; __Type = PIN; }
    }
}

__TestProg my_test {
    __ParamCheck = 1;
    __AdapterBoard = my_lb_12p5V;
}

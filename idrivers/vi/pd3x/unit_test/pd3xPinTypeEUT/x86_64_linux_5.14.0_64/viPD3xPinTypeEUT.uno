Unison:SyntaxRevision1709.1;
__PinType ResPinType {
    __Type = ResourcePin;
}

__PinType VIPinTypeA {
    __Type = VIPin;
    Min {
        PinVoltage = __Expression { __String = "-10.0V"; }
    }
    Max {
        PinVoltage = __Expression { __String = "-3.0V"; }
    }
}
__PinType VIPinTypeB {
    __Type = VIPin;
    Min {
        PinVoltage = __Expression { __String = "2.0V"; }
    }
    Max {
        PinVoltage = __Expression { __String = "8.0V"; }
    }
}
__PinType VIPinTypeC {
    __Type = VIPin;
    Min {
        PinVoltage = __Expression { __String = "13.0V"; }
    }
    Max {
        PinVoltage = __Expression { __String = "25.0V"; }
    }
}
__PinType VIPinTypeD {
    __Type = VIPin;
    Min {
        PinVoltage = __Expression { __String = "-12.5V"; }
    }
    Max {
        PinVoltage = __Expression { __String = "24.5V"; }
    }
}
__PinType VIPinTypeE {
    __Type = VIPin;
    Min {
        PinVoltage = __Expression { __String = "-11.5V"; }
    }
}
__PinType VIPinTypeF {
    __Type = VIPin;
    Min {
        PinVoltage = __Expression { __String = "5.0V"; }
    }
}
__PinType VIPinTypeG {
    __Type = VIPin;
    Max {
        PinVoltage = __Expression { __String = "4.0V"; }
    }
}
__PinType VIPinTypeH {
    __Type = VIPin;
    Max {
        PinVoltage = __Expression { __String = "23.0V"; }
    }
}
__PinType VIPinTypeI {
    __Type = VIPin;
}
__PinType VIPinTypeJ {
    __Type = VIPin;
    Min {
        PinVoltage = __Expression { __String = "2.5V"; }
    }
    Max {
        PinVoltage = __Expression { __String = "25.5V"; }
    }
}
__PinType DigPinTypeK {
    __Type = DigitalPin;
    Min {
        PinVoltage = __Expression { __String = "-14V"; }
    }
}

__PinType TmuPin {
   __Type = TMUPin;
}

__PinType RfPin {
   __Type = RFPin;
}

__PinType NULLPin {
   __Type = NullPin;
}


__AdapterBoard my_lb {
    __Pin { __Name = pin1; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinTypeA;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_1; __SlotChannel[2] = Slot33.VI_2; }
    }
    __Pin { __Name = pin2; __XCoord = (100,0); __Shape = 16; __PinType = VIPinTypeA;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_80; __SlotChannel[2] = Slot33.VI_79; }
    }
    __Pin { __Name = pin3; __XCoord = (200,0); __Shape = 16; __PinType = VIPinTypeA;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_81; __SlotChannel[2] = Slot33.VI_82; }
    }
    __Pin { __Name = pin4; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeA;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_160; __SlotChannel[2] = Slot33.VI_159; }
    }
    __Pin { __Name = pin5; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeA;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_161; __SlotChannel[2] = Slot33.VI_162; }
    }
    __Pin { __Name = pin6; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeA;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_240; __SlotChannel[2] = Slot33.VI_239; }
    }
    __Pin { __Name = pin7; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinTypeA;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_241; __SlotChannel[2] = Slot33.VI_242; }
    }
    __Pin { __Name = pin8; __XCoord = (100,0); __Shape = 16; __PinType = VIPinTypeA;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_320; __SlotChannel[2] = Slot33.VI_319; }
    }

    __Pin { __Name = pin9; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinTypeB;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot4.VI_1; __SlotChannel[2] = Slot34.VI_2; }
    }
    __Pin { __Name = pin10; __XCoord = (100,0); __Shape = 16; __PinType = VIPinTypeB;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot4.VI_80; __SlotChannel[2] = Slot34.VI_79; }
    }
    __Pin { __Name = pin11; __XCoord = (200,0); __Shape = 16; __PinType = VIPinTypeB;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot4.VI_81; __SlotChannel[2] = Slot34.VI_82; }
    }
    __Pin { __Name = pin12; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeB;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot4.VI_160; __SlotChannel[2] = Slot34.VI_159; }
    }
    __Pin { __Name = pin13; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeB;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot4.VI_161; __SlotChannel[2] = Slot34.VI_162; }
    }
    __Pin { __Name = pin14; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeB;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot4.VI_240; __SlotChannel[2] = Slot34.VI_239; }
    }
    __Pin { __Name = pin15; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinTypeB;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot4.VI_241; __SlotChannel[2] = Slot34.VI_242; }
    }
    __Pin { __Name = pin16; __XCoord = (100,0); __Shape = 16; __PinType = VIPinTypeB;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot4.VI_320; __SlotChannel[2] = Slot34.VI_319; }
    }

    __Pin { __Name = pin17; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinTypeC;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot18.VI_1; __SlotChannel[2] = Slot48.VI_2; }
    }
    __Pin { __Name = pin18; __XCoord = (100,0); __Shape = 16; __PinType = VIPinTypeC;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot18.VI_80; __SlotChannel[2] = Slot48.VI_79; }
    }
    __Pin { __Name = pin19; __XCoord = (200,0); __Shape = 16; __PinType = VIPinTypeC;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot18.VI_81; __SlotChannel[2] = Slot48.VI_82; }
    }
    __Pin { __Name = pin20; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeC;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot18.VI_160; __SlotChannel[2] = Slot48.VI_159; }
    }
    __Pin { __Name = pin21; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeC;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot18.VI_161; __SlotChannel[2] = Slot48.VI_162; }
    }
    __Pin { __Name = pin22; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeC;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot18.VI_240; __SlotChannel[2] = Slot48.VI_239; }
    }
    __Pin { __Name = pin23; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinTypeC;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot18.VI_241; __SlotChannel[2] = Slot48.VI_242; }
    }
    __Pin { __Name = pin24; __XCoord = (100,0); __Shape = 16; __PinType = VIPinTypeC;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot18.VI_320; __SlotChannel[2] = Slot48.VI_319; }
    }

    __Pin { __Name = pin25; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinTypeD;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot2.VI_1; __SlotChannel[2] = Slot32.VI_2; }
    }
    __Pin { __Name = pin26; __XCoord = (100,0); __Shape = 16; __PinType = VIPinTypeD;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot2.VI_80; __SlotChannel[2] = Slot32.VI_79; }
    }
    __Pin { __Name = pin27; __XCoord = (200,0); __Shape = 16; __PinType = VIPinTypeD;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot2.VI_81; __SlotChannel[2] = Slot32.VI_82; }
    }
    __Pin { __Name = pin28; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeD;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot2.VI_160; __SlotChannel[2] = Slot32.VI_159; }
    }
    __Pin { __Name = pin29; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeD;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot2.VI_161; __SlotChannel[2] = Slot32.VI_162; }
    }
    __Pin { __Name = pin30; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeD;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot2.VI_240; __SlotChannel[2] = Slot32.VI_239; }
    }
    __Pin { __Name = pin31; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinTypeD;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot2.VI_241; __SlotChannel[2] = Slot32.VI_242; }
    }
    __Pin { __Name = pin32; __XCoord = (100,0); __Shape = 16; __PinType = VIPinTypeD;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot2.VI_320; __SlotChannel[2] = Slot32.VI_319; }
    }

    __Pin { __Name = pin33; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinTypeE;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot5.VI_1; __SlotChannel[2] = Slot35.VI_2; }
    }
    __Pin { __Name = pin34; __XCoord = (100,0); __Shape = 16; __PinType = VIPinTypeE;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot5.VI_320; __SlotChannel[2] = Slot35.VI_319; }
    }

    __Pin { __Name = pin35; __XCoord = (200,0); __Shape = 16; __PinType = VIPinTypeF;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot6.VI_1; __SlotChannel[2] = Slot36.VI_2; }
    }
    __Pin { __Name = pin36; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeF;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot6.VI_320; __SlotChannel[2] = Slot36.VI_319; }
    }

    __Pin { __Name = pin37; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeG;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot7.VI_1; __SlotChannel[2] = Slot37.VI_2; }
    }
    __Pin { __Name = pin38; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeG;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot7.VI_320; __SlotChannel[2] = Slot37.VI_319; }
    }

    __Pin { __Name = pin39; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinTypeH;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot8.VI_1; __SlotChannel[2] = Slot38.VI_2; }
    }
    __Pin { __Name = pin40; __XCoord = (100,0); __Shape = 16; __PinType = VIPinTypeH;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot8.VI_320; __SlotChannel[2] = Slot38.VI_319; }
    }

    __Pin { __Name = pin41; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinTypeI;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot9.VI_1; __SlotChannel[2] = Slot39.VI_2; }
    }
    __Pin { __Name = pin42; __XCoord = (100,0); __Shape = 16; __PinType = VIPinTypeI;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot9.VI_320; __SlotChannel[2] = Slot39.VI_319; }
    }

    __Pin { __Name = pin43; __XCoord = (200,0); __Shape = 16; __PinType = VIPinTypeJ;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot10.VI_1; __SlotChannel[2] = Slot40.VI_2; }
    }
    __Pin { __Name = pin44; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeJ;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot10.VI_320; __SlotChannel[2] = Slot40.VI_319; }
    }

    __Pin { __Name = pin45; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeA;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot11.VI_1; __SlotChannel[2] = Slot41.VI_2; }
    }
    __Pin { __Name = pin46; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeA;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot11.VI_320; __SlotChannel[2] = Slot41.VI_319; }
    }

    __Pin { __Name = pin47; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinTypeA;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot12.VI_1; __SlotChannel[2] = Slot42.VI_2; }
    }
    __Pin { __Name = pin48; __XCoord = (100,0); __Shape = 16; __PinType = VIPinTypeB;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot12.VI_320; __SlotChannel[2] = Slot42.VI_319; }
    }

    __Pin { __Name = pin49; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinTypeC;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot13.VI_1; __SlotChannel[2] = Slot43.VI_2; }
    }
    __Pin { __Name = pin50; __XCoord = (100,0); __Shape = 16; __PinType = VIPinTypeH;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot13.VI_320; __SlotChannel[2] = Slot43.VI_319; }
    }

    __Pin { __Name = pin51; __XCoord = (200,0); __Shape = 16; __PinType = VIPinTypeA;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot14.VI_1; __SlotChannel[2] = Slot44.VI_2; }
    }
    __Pin { __Name = pin52; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeC;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot14.VI_320; __SlotChannel[2] = Slot44.VI_319; }
    }

    __Pin { __Name = pin53; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeE;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot15.VI_1; __SlotChannel[2] = Slot45.VI_2; }
    }
    __Pin { __Name = pin54; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeE;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot15.VI_320; __SlotChannel[2] = Slot45.VI_319; }
    }
    __Pin { __Name = pin55; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeC;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot15.VI_2; __SlotChannel[2] = Slot45.VI_1; }
    }
    __Pin { __Name = pin56; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeC;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot15.VI_319; __SlotChannel[2] = Slot45.VI_320; }
    }

    __Pin { __Name = pin57; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinTypeB;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot16.VI_1; __SlotChannel[2] = Slot46.VI_2; }
    }
    __Pin { __Name = pin58; __XCoord = (100,0); __Shape = 16; __PinType = VIPinTypeB;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot16.VI_320; __SlotChannel[2] = Slot46.VI_319; }
    }
    __Pin { __Name = pin59; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinTypeC;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot16.VI_2; __SlotChannel[2] = Slot46.VI_1; }
    }
    __Pin { __Name = pin60; __XCoord = (100,0); __Shape = 16; __PinType = VIPinTypeC;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot16.VI_319; __SlotChannel[2] = Slot46.VI_320; }
    }

    __Pin { __Name = pin61; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinTypeB;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot17.VI_1; __SlotChannel[2] = Slot47.VI_2; }
    }
    __Pin { __Name = pin62; __XCoord = (100,0); __Shape = 16; __PinType = VIPinTypeC;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot17.VI_320; __SlotChannel[2] = Slot47.VI_319; }
    }
    __Pin { __Name = pin63; __XCoord = (200,0); __Shape = 16; __PinType = VIPinTypeG;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot17.VI_2; __SlotChannel[2] = Slot47.VI_1; }
    }
    __Pin { __Name = pin64; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeH;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot17.VI_319; __SlotChannel[2] = Slot47.VI_320; }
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

__AdapterBoard bad_pin_types_lb {
    __Pin { __Name = pin1; __XCoord = (  0,0); __Shape = 16; __PinType = DigPinTypeK;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_1; __SlotChannel[2] = Slot33.VI_2; }
    }
    __Pin { __Name = pin2; __XCoord = (100,0); __Shape = 16; __PinType = DigPinTypeK;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_80; __SlotChannel[2] = Slot33.VI_79; }
    }
    __Pin { __Name = pin3; __XCoord = (200,0); __Shape = 16; __PinType = DigPinTypeK;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_81; __SlotChannel[2] = Slot33.VI_82; }
    }
    __Pin { __Name = pin4; __XCoord = (300,0); __Shape = 16; __PinType = DigPinTypeK;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_160; __SlotChannel[2] = Slot33.VI_159; }
    }
    __Pin { __Name = pin5; __XCoord = (300,0); __Shape = 16; __PinType = DigPinTypeK;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_161; __SlotChannel[2] = Slot33.VI_162; }
    }
    __Pin { __Name = pin6; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeA;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_240; __SlotChannel[2] = Slot33.VI_239; }
    }
    __Pin { __Name = pin7; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinTypeA;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_241; __SlotChannel[2] = Slot33.VI_242; }
    }
    __Pin { __Name = pin8; __XCoord = (100,0); __Shape = 16; __PinType = VIPinTypeA;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot3.VI_320; __SlotChannel[2] = Slot33.VI_319; }
    }

    __Pin { __Name = pin9; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinTypeB;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot4.VI_1; __SlotChannel[2] = Slot34.VI_2; }
    }
    __Pin { __Name = pin10; __XCoord = (100,0); __Shape = 16; __PinType = VIPinTypeB;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot4.VI_80; __SlotChannel[2] = Slot34.VI_79; }
    }
    __Pin { __Name = pin11; __XCoord = (200,0); __Shape = 16; __PinType = VIPinTypeB;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot4.VI_81; __SlotChannel[2] = Slot34.VI_82; }
    }
    __Pin { __Name = pin12; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeB;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot4.VI_160; __SlotChannel[2] = Slot34.VI_159; }
    }
    __Pin { __Name = pin13; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeB;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot4.VI_161; __SlotChannel[2] = Slot34.VI_162; }
    }
    __Pin { __Name = pin14; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeB;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot4.VI_240; __SlotChannel[2] = Slot34.VI_239; }
    }
    __Pin { __Name = pin15; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinTypeB;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot4.VI_241; __SlotChannel[2] = Slot34.VI_242; }
    }
    __Pin { __Name = pin16; __XCoord = (100,0); __Shape = 16; __PinType = VIPinTypeB;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot4.VI_320; __SlotChannel[2] = Slot34.VI_319; }
    }

    __Pin { __Name = pin17; __XCoord = (  0,0); __Shape = 16; __PinType = TmuPin;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot18.VI_1; __SlotChannel[2] = Slot48.VI_2; }
    }
    __Pin { __Name = pin18; __XCoord = (100,0); __Shape = 16; __PinType = TmuPin;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot18.VI_80; __SlotChannel[2] = Slot48.VI_79; }
    }
    __Pin { __Name = pin19; __XCoord = (200,0); __Shape = 16; __PinType = VIPinTypeC;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot18.VI_81; __SlotChannel[2] = Slot48.VI_82; }
    }
    __Pin { __Name = pin20; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeC;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot18.VI_160; __SlotChannel[2] = Slot48.VI_159; }
    }
    __Pin { __Name = pin21; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeC;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot18.VI_161; __SlotChannel[2] = Slot48.VI_162; }
    }
    __Pin { __Name = pin22; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeC;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot18.VI_240; __SlotChannel[2] = Slot48.VI_239; }
    }
    __Pin { __Name = pin23; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinTypeC;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot18.VI_241; __SlotChannel[2] = Slot48.VI_242; }
    }
    __Pin { __Name = pin24; __XCoord = (100,0); __Shape = 16; __PinType = VIPinTypeC;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot18.VI_320; __SlotChannel[2] = Slot48.VI_319; }
    }

    __Pin { __Name = pin25; __XCoord = (  0,0); __Shape = 16; __PinType = RfPin;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot2.VI_1; __SlotChannel[2] = Slot32.VI_2; }
    }
    __Pin { __Name = pin26; __XCoord = (100,0); __Shape = 16; __PinType = NULLPin;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot2.VI_80; __SlotChannel[2] = Slot32.VI_79; }
    }
    __Pin { __Name = pin27; __XCoord = (200,0); __Shape = 16; __PinType = NULLPin;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot2.VI_81; __SlotChannel[2] = Slot32.VI_82; }
    }
    __Pin { __Name = pin28; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeD;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot2.VI_160; __SlotChannel[2] = Slot32.VI_159; }
    }
    __Pin { __Name = pin29; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeD;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot2.VI_161; __SlotChannel[2] = Slot32.VI_162; }
    }
    __Pin { __Name = pin30; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeD;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot2.VI_240; __SlotChannel[2] = Slot32.VI_239; }
    }
    __Pin { __Name = pin31; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinTypeD;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot2.VI_241; __SlotChannel[2] = Slot32.VI_242; }
    }
    __Pin { __Name = pin32; __XCoord = (100,0); __Shape = 16; __PinType = VIPinTypeD;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot2.VI_320; __SlotChannel[2] = Slot32.VI_319; }
    }

    __Pin { __Name = pin33; __XCoord = (  0,0); __Shape = 16; __PinType = RfPin;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot5.VI_1; __SlotChannel[2] = Slot35.VI_2; }
    }
    __Pin { __Name = pin34; __XCoord = (100,0); __Shape = 16; __PinType = RfPin;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot5.VI_320; __SlotChannel[2] = Slot35.VI_319; }
    }

    __Pin { __Name = pin35; __XCoord = (200,0); __Shape = 16; __PinType = VIPinTypeF;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot6.VI_1; __SlotChannel[2] = Slot36.VI_2; }
    }
    __Pin { __Name = pin36; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeF;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot6.VI_320; __SlotChannel[2] = Slot36.VI_319; }
    }

    __Pin { __Name = pin37; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeG;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot7.VI_1; __SlotChannel[2] = Slot37.VI_2; }
    }
    __Pin { __Name = pin38; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeG;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot7.VI_320; __SlotChannel[2] = Slot37.VI_319; }
    }

    __Pin { __Name = pin39; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinTypeH;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot8.VI_1; __SlotChannel[2] = Slot38.VI_2; }
    }
    __Pin { __Name = pin40; __XCoord = (100,0); __Shape = 16; __PinType = VIPinTypeH;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot8.VI_320; __SlotChannel[2] = Slot38.VI_319; }
    }

    __Pin { __Name = pin41; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinTypeI;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot9.VI_1; __SlotChannel[2] = Slot39.VI_2; }
    }
    __Pin { __Name = pin42; __XCoord = (100,0); __Shape = 16; __PinType = VIPinTypeI;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot9.VI_320; __SlotChannel[2] = Slot39.VI_319; }
    }

    __Pin { __Name = pin43; __XCoord = (200,0); __Shape = 16; __PinType = VIPinTypeJ;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot10.VI_1; __SlotChannel[2] = Slot40.VI_2; }
    }
    __Pin { __Name = pin44; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeJ;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot10.VI_320; __SlotChannel[2] = Slot40.VI_319; }
    }

    __Pin { __Name = pin45; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeA;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot11.VI_1; __SlotChannel[2] = Slot41.VI_2; }
    }
    __Pin { __Name = pin46; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeA;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot11.VI_320; __SlotChannel[2] = Slot41.VI_319; }
    }

    __Pin { __Name = pin47; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinTypeA;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot12.VI_1; __SlotChannel[2] = Slot42.VI_2; }
    }
    __Pin { __Name = pin48; __XCoord = (100,0); __Shape = 16; __PinType = VIPinTypeB;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot12.VI_320; __SlotChannel[2] = Slot42.VI_319; }
    }

    __Pin { __Name = pin49; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinTypeC;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot13.VI_1; __SlotChannel[2] = Slot43.VI_2; }
    }
    __Pin { __Name = pin50; __XCoord = (100,0); __Shape = 16; __PinType = VIPinTypeH;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot13.VI_320; __SlotChannel[2] = Slot43.VI_319; }
    }

    __Pin { __Name = pin51; __XCoord = (200,0); __Shape = 16; __PinType = VIPinTypeA;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot14.VI_1; __SlotChannel[2] = Slot44.VI_2; }
    }
    __Pin { __Name = pin52; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeC;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot14.VI_320; __SlotChannel[2] = Slot44.VI_319; }
    }

    __Pin { __Name = pin53; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeE;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot15.VI_1; __SlotChannel[2] = Slot45.VI_2; }
    }
    __Pin { __Name = pin54; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeE;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot15.VI_320; __SlotChannel[2] = Slot45.VI_319; }
    }
    __Pin { __Name = pin55; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeC;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot15.VI_2; __SlotChannel[2] = Slot45.VI_1; }
    }
    __Pin { __Name = pin56; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeC;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot15.VI_319; __SlotChannel[2] = Slot45.VI_320; }
    }

    __Pin { __Name = pin57; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinTypeB;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot16.VI_1; __SlotChannel[2] = Slot46.VI_2; }
    }
    __Pin { __Name = pin58; __XCoord = (100,0); __Shape = 16; __PinType = VIPinTypeB;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot16.VI_320; __SlotChannel[2] = Slot46.VI_319; }
    }
    __Pin { __Name = pin59; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinTypeC;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot16.VI_2; __SlotChannel[2] = Slot46.VI_1; }
    }
    __Pin { __Name = pin60; __XCoord = (100,0); __Shape = 16; __PinType = VIPinTypeC;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot16.VI_319; __SlotChannel[2] = Slot46.VI_320; }
    }

    __Pin { __Name = pin61; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinTypeB;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot17.VI_1; __SlotChannel[2] = Slot47.VI_2; }
    }
    __Pin { __Name = pin62; __XCoord = (100,0); __Shape = 16; __PinType = VIPinTypeC;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot17.VI_320; __SlotChannel[2] = Slot47.VI_319; }
    }
    __Pin { __Name = pin63; __XCoord = (200,0); __Shape = 16; __PinType = VIPinTypeG;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot17.VI_2; __SlotChannel[2] = Slot47.VI_1; }
    }
    __Pin { __Name = pin64; __XCoord = (300,0); __Shape = 16; __PinType = VIPinTypeH;
        __Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot17.VI_319; __SlotChannel[2] = Slot47.VI_320; }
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




__PinGroup pgA
{
    __Group = __Expression { __String = "pin1+pin2+pin3+pin4+pin5+pin6+pin7+pin8"; }
}
__PinGroup pgB
{
    __Group = __Expression { __String = "pin9+pin10+pin11+pin12+pin13+pin14+pin15+pin16"; }
}
__PinGroup pgC
{
    __Group = __Expression { __String = "pin17+pin18+pin19+pin20+pin21+pin22+pin23+pin24"; }
}
__PinGroup pgD
{
    __Group = __Expression { __String = "pin25+pin26+pin27+pin28+pin29+pin30+pin31+pin32"; }
}
__PinGroup pgE
{
    __Group = __Expression { __String = "pin33+pin34"; }
}
__PinGroup pgF
{
    __Group = __Expression { __String = "pin35+pin36"; }
}
__PinGroup pgG
{
    __Group = __Expression { __String = "pin37+pin38"; }
}
__PinGroup pgH
{
    __Group = __Expression { __String = "pin39+pin40"; }
}
__PinGroup pgI
{
    __Group = __Expression { __String = "pin41+pin42"; }
}
__PinGroup pgJ
{
    __Group = __Expression { __String = "pin43+pin44"; }
}
__PinGroup pgK
{
    __Group = __Expression { __String = "pin45+pin46"; }
}
__PinGroup pgAB
{
    __Group = __Expression { __String = "pin47+pin48"; }
}
__PinGroup pgCH
{
    __Group = __Expression { __String = "pin49+pin50"; }
}
__PinGroup pgAC
{
    __Group = __Expression { __String = "pin51+pin52"; }
}
__PinGroup pgEC
{
    __Group = __Expression { __String = "pin53+pin54+pin55+pin56"; }
}
__PinGroup pgBC
{
    __Group = __Expression { __String = "pin57+pin58+pin59+pin60"; }
}
__PinGroup pgBCGH
{
    __Group = __Expression { __String = "pin61+pin62+pin63+pin64"; }
}
__PinGroup pg12p5V
{
    __Group = __Expression { __String = "pgA+pgB+pgD+pgE+pgG+pgI+pgK+pgAB+pgAC+pgEC"; }
}
__PinGroup pg25V
{
    __Group = __Expression { __String = "pgC+pgF+pgH+pgJ+pgCH+pgBC+pgBCGH"; }
}
__PinGroup pgAll
{
    __Group = __Expression { __String = "pgA+pgB+pgC+pgD+pgE+pgF+pgG+pgH+pgI+pgJ+pgK+pgAB+pgCH+pgAC+pgEC+pgBC+pgBCGH"; }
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
    __AdapterBoard = my_lb;
}

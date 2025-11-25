Unison:SyntaxRevision1909.3;
__PinType TypeOne {
    __Type = DigitalPin;
}
__PinType TypeTwo {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinVoltage = __Expression { __String = "0V"; }
    }
    Max {
        PinVoltage = __Expression { __String = "7.0V"; }
        LoadCapacitance = __Expression { __String = "10uF"; }
    }
}
__PinType TypeThree {
    __Type = CBitPin;
}
__PinType TypeFour {
    __Type = DigitalPin;
    Min {
        Vil = __Expression { __String = "0V"; }
        Vih = __Expression { __String = "1V"; }
    }
    Max {
        Vil = __Expression { __String = "3V"; }
        Vih = __Expression { __String = "4V"; }
    }
}

__PinType TypeFive {
    __Type = DigitalPin;
    Min {
        Vil = __Expression { __String = "-500mV"; }
        Vih = __Expression { __String = "500mV"; }
    }
    Max {
        Vil = __Expression { __String = "2.5V"; }
        Vih = __Expression { __String = "3.5V"; }
    }
}
__PinType TypeSix {
    __Type = VIPin;
    Min {
        PinCurrent = __Expression { __String = "-3mA"; }
    }
    Max {
        PinCurrent = __Expression { __String = "4mA"; }
    }
}
__PinType TypeSeven {
    __Type = VIPin;
    Min {
        PinVoltage = __Expression { __String = "-500mV"; }
    }
    Max {
        PinVoltage = __Expression { __String = "3.3V"; }
    }
}
__PinType NullType {
    __Type = NullPin;
}
__AdapterBoard Adapt {
    __Pin { __Name = PinOne; __Ppid = "1"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = PinTwo; __Ppid = "2"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = PinThree; __Ppid = "3"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = PinFour; __Ppid = "4"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = PinFive; __Ppid = "5"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = PinSix; __Ppid = "6"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = PinSeven; __Ppid = "7"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = NullPin; __Ppid = "8"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin9; __Ppid = "9"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin10; __Ppid = "10"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin11; __Ppid = "11"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin12; __Ppid = "12"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin13; __Ppid = "13"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin14; __Ppid = "14"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin15; __Ppid = "15"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin16; __Ppid = "16"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin17; __Ppid = "17"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin18; __Ppid = "18"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin19; __Ppid = "19"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin20; __Ppid = "20"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin21; __Ppid = "21"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin22; __Ppid = "22"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin23; __Ppid = "23"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin24; __Ppid = "24"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin25; __Ppid = "25"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin26; __Ppid = "26"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin27; __Ppid = "27"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin28; __Ppid = "28"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin29; __Ppid = "29"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin30; __Ppid = "30"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin31; __Ppid = "31"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin32; __Ppid = "32"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin33; __Ppid = "33"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin34; __Ppid = "34"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin35; __Ppid = "35"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin36; __Ppid = "36"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin37; __Ppid = "37"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin38; __Ppid = "38"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin39; __Ppid = "39"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin40; __Ppid = "40"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin41; __Ppid = "41"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin42; __Ppid = "42"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin43; __Ppid = "43"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin44; __Ppid = "44"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin45; __Ppid = "45"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin46; __Ppid = "46"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin47; __Ppid = "47"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin48; __Ppid = "48"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin49; __Ppid = "49"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin50; __Ppid = "50"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin51; __Ppid = "51"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin52; __Ppid = "52"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin53; __Ppid = "53"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin54; __Ppid = "54"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin55; __Ppid = "55"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin56; __Ppid = "56"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin57; __Ppid = "57"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin58; __Ppid = "58"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin59; __Ppid = "59"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin60; __Ppid = "60"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin61; __Ppid = "61"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin62; __Ppid = "62"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin63; __Ppid = "63"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin64; __Ppid = "64"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin65; __Ppid = "65"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin66; __Ppid = "66"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin67; __Ppid = "67"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin68; __Ppid = "68"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin69; __Ppid = "69"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin70; __Ppid = "70"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin71; __Ppid = "71"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin72; __Ppid = "72"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin73; __Ppid = "73"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin74; __Ppid = "74"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin75; __Ppid = "75"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin76; __Ppid = "76"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin77; __Ppid = "77"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin78; __Ppid = "78"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin79; __Ppid = "79"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin80; __Ppid = "80"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin81; __Ppid = "81"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin82; __Ppid = "82"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin83; __Ppid = "83"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin84; __Ppid = "84"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin85; __Ppid = "85"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin86; __Ppid = "86"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin87; __Ppid = "87"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin88; __Ppid = "88"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin89; __Ppid = "89"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin90; __Ppid = "90"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin91; __Ppid = "91"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin92; __Ppid = "92"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin93; __Ppid = "93"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin94; __Ppid = "94"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin95; __Ppid = "95"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin96; __Ppid = "96"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin97; __Ppid = "97"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin98; __Ppid = "98"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin99; __Ppid = "99"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin100; __Ppid = "100"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin101; __Ppid = "101"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin102; __Ppid = "102"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin103; __Ppid = "103"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin104; __Ppid = "104"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin105; __Ppid = "105"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin106; __Ppid = "106"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin107; __Ppid = "107"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin108; __Ppid = "108"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin109; __Ppid = "109"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin110; __Ppid = "110"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin111; __Ppid = "111"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin112; __Ppid = "112"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin113; __Ppid = "113"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin114; __Ppid = "114"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin115; __Ppid = "115"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin116; __Ppid = "116"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin117; __Ppid = "117"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin118; __Ppid = "118"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin119; __Ppid = "119"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin120; __Ppid = "120"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin121; __Ppid = "121"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin122; __Ppid = "122"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin123; __Ppid = "123"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin124; __Ppid = "124"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin125; __Ppid = "125"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin126; __Ppid = "126"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin127; __Ppid = "127"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin128; __Ppid = "128"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin129; __Ppid = "129"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin130; __Ppid = "130"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin131; __Ppid = "131"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin132; __Ppid = "132"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin133; __Ppid = "133"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin134; __Ppid = "134"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin135; __Ppid = "135"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin136; __Ppid = "136"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin137; __Ppid = "137"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin138; __Ppid = "138"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin139; __Ppid = "139"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin140; __Ppid = "140"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin141; __Ppid = "141"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin142; __Ppid = "142"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin143; __Ppid = "143"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin144; __Ppid = "144"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin145; __Ppid = "145"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin146; __Ppid = "146"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin147; __Ppid = "147"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin148; __Ppid = "148"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin149; __Ppid = "149"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin150; __Ppid = "150"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin151; __Ppid = "151"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin152; __Ppid = "152"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin153; __Ppid = "153"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin154; __Ppid = "154"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin155; __Ppid = "155"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin156; __Ppid = "156"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin157; __Ppid = "157"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin158; __Ppid = "158"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin159; __Ppid = "159"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin160; __Ppid = "160"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin161; __Ppid = "161"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin162; __Ppid = "162"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin163; __Ppid = "163"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin164; __Ppid = "164"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin165; __Ppid = "165"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin166; __Ppid = "166"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin167; __Ppid = "167"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin168; __Ppid = "168"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin169; __Ppid = "169"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin170; __Ppid = "170"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin171; __Ppid = "171"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin172; __Ppid = "172"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin173; __Ppid = "173"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin174; __Ppid = "174"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin175; __Ppid = "175"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin176; __Ppid = "176"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin177; __Ppid = "177"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin178; __Ppid = "178"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin179; __Ppid = "179"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin180; __Ppid = "180"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin181; __Ppid = "181"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin182; __Ppid = "182"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin183; __Ppid = "183"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin184; __Ppid = "184"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin185; __Ppid = "185"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin186; __Ppid = "186"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin187; __Ppid = "187"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin188; __Ppid = "188"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin189; __Ppid = "189"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin190; __Ppid = "190"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin191; __Ppid = "191"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin192; __Ppid = "192"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin193; __Ppid = "193"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin194; __Ppid = "194"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin195; __Ppid = "195"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin196; __Ppid = "196"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin197; __Ppid = "197"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin198; __Ppid = "198"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin199; __Ppid = "199"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin200; __Ppid = "200"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin201; __Ppid = "201"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin202; __Ppid = "202"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin203; __Ppid = "203"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin204; __Ppid = "204"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin205; __Ppid = "205"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin206; __Ppid = "206"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin207; __Ppid = "207"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin208; __Ppid = "208"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin209; __Ppid = "209"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin210; __Ppid = "210"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin211; __Ppid = "211"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin212; __Ppid = "212"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin213; __Ppid = "213"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin214; __Ppid = "214"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin215; __Ppid = "215"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin216; __Ppid = "216"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin217; __Ppid = "217"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin218; __Ppid = "218"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin219; __Ppid = "219"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin220; __Ppid = "220"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin221; __Ppid = "221"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin222; __Ppid = "222"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin223; __Ppid = "223"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin224; __Ppid = "224"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin225; __Ppid = "225"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin226; __Ppid = "226"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin227; __Ppid = "227"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin228; __Ppid = "228"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin229; __Ppid = "229"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin230; __Ppid = "230"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin231; __Ppid = "231"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin232; __Ppid = "232"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin233; __Ppid = "233"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin234; __Ppid = "234"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin235; __Ppid = "235"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin236; __Ppid = "236"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin237; __Ppid = "237"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin238; __Ppid = "238"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin239; __Ppid = "239"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin240; __Ppid = "240"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin241; __Ppid = "241"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin242; __Ppid = "242"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin243; __Ppid = "243"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin244; __Ppid = "244"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin245; __Ppid = "245"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin246; __Ppid = "246"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin247; __Ppid = "247"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin248; __Ppid = "248"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin249; __Ppid = "249"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin250; __Ppid = "250"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin251; __Ppid = "251"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin252; __Ppid = "252"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin253; __Ppid = "253"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin254; __Ppid = "254"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin255; __Ppid = "255"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin256; __Ppid = "256"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin257; __Ppid = "257"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin258; __Ppid = "258"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin259; __Ppid = "259"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin260; __Ppid = "260"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin261; __Ppid = "261"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin262; __Ppid = "262"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin263; __Ppid = "263"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin264; __Ppid = "264"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin265; __Ppid = "265"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin266; __Ppid = "266"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin267; __Ppid = "267"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin268; __Ppid = "268"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin269; __Ppid = "269"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin270; __Ppid = "270"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin271; __Ppid = "271"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin272; __Ppid = "272"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin273; __Ppid = "273"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin274; __Ppid = "274"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin275; __Ppid = "275"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin276; __Ppid = "276"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin277; __Ppid = "277"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin278; __Ppid = "278"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin279; __Ppid = "279"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin280; __Ppid = "280"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin281; __Ppid = "281"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin282; __Ppid = "282"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin283; __Ppid = "283"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin284; __Ppid = "284"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin285; __Ppid = "285"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin286; __Ppid = "286"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin287; __Ppid = "287"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin288; __Ppid = "288"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin289; __Ppid = "289"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin290; __Ppid = "290"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin291; __Ppid = "291"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin292; __Ppid = "292"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin293; __Ppid = "293"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin294; __Ppid = "294"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin295; __Ppid = "295"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin296; __Ppid = "296"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin297; __Ppid = "297"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin298; __Ppid = "298"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin299; __Ppid = "299"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin300; __Ppid = "300"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin301; __Ppid = "301"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin302; __Ppid = "302"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin303; __Ppid = "303"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin304; __Ppid = "304"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin305; __Ppid = "305"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin306; __Ppid = "306"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin307; __Ppid = "307"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin308; __Ppid = "308"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin309; __Ppid = "309"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin310; __Ppid = "310"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin311; __Ppid = "311"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin312; __Ppid = "312"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin313; __Ppid = "313"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin314; __Ppid = "314"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin315; __Ppid = "315"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin316; __Ppid = "316"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin317; __Ppid = "317"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin318; __Ppid = "318"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin319; __Ppid = "319"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin320; __Ppid = "320"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin321; __Ppid = "321"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin322; __Ppid = "322"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin323; __Ppid = "323"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin324; __Ppid = "324"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin325; __Ppid = "325"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin326; __Ppid = "326"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin327; __Ppid = "327"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin328; __Ppid = "328"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin329; __Ppid = "329"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin330; __Ppid = "330"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin331; __Ppid = "331"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin332; __Ppid = "332"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin333; __Ppid = "333"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin334; __Ppid = "334"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin335; __Ppid = "335"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin336; __Ppid = "336"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin337; __Ppid = "337"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin338; __Ppid = "338"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin339; __Ppid = "339"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin340; __Ppid = "340"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin341; __Ppid = "341"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin342; __Ppid = "342"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin343; __Ppid = "343"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin344; __Ppid = "344"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin345; __Ppid = "345"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin346; __Ppid = "346"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin347; __Ppid = "347"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin348; __Ppid = "348"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin349; __Ppid = "349"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin350; __Ppid = "350"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin351; __Ppid = "351"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin352; __Ppid = "352"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin353; __Ppid = "353"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin354; __Ppid = "354"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin355; __Ppid = "355"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin356; __Ppid = "356"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin357; __Ppid = "357"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin358; __Ppid = "358"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin359; __Ppid = "359"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin360; __Ppid = "360"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin361; __Ppid = "361"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin362; __Ppid = "362"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin363; __Ppid = "363"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin364; __Ppid = "364"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin365; __Ppid = "365"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin366; __Ppid = "366"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin367; __Ppid = "367"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin368; __Ppid = "368"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin369; __Ppid = "369"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin370; __Ppid = "370"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin371; __Ppid = "371"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin372; __Ppid = "372"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin373; __Ppid = "373"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin374; __Ppid = "374"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin375; __Ppid = "375"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin376; __Ppid = "376"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin377; __Ppid = "377"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin378; __Ppid = "378"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin379; __Ppid = "379"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin380; __Ppid = "380"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin381; __Ppid = "381"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin382; __Ppid = "382"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin383; __Ppid = "383"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin384; __Ppid = "384"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin385; __Ppid = "385"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin386; __Ppid = "386"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin387; __Ppid = "387"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin388; __Ppid = "388"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin389; __Ppid = "389"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin390; __Ppid = "390"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin391; __Ppid = "391"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin392; __Ppid = "392"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin393; __Ppid = "393"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin394; __Ppid = "394"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin395; __Ppid = "395"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin396; __Ppid = "396"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin397; __Ppid = "397"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin398; __Ppid = "398"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin399; __Ppid = "399"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin400; __Ppid = "400"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin401; __Ppid = "401"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin402; __Ppid = "402"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin403; __Ppid = "403"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin404; __Ppid = "404"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin405; __Ppid = "405"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin406; __Ppid = "406"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin407; __Ppid = "407"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin408; __Ppid = "408"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin409; __Ppid = "409"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin410; __Ppid = "410"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin411; __Ppid = "411"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin412; __Ppid = "412"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin413; __Ppid = "413"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin414; __Ppid = "414"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin415; __Ppid = "415"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin416; __Ppid = "416"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin417; __Ppid = "417"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin418; __Ppid = "418"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin419; __Ppid = "419"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin420; __Ppid = "420"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin421; __Ppid = "421"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin422; __Ppid = "422"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin423; __Ppid = "423"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin424; __Ppid = "424"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin425; __Ppid = "425"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin426; __Ppid = "426"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin427; __Ppid = "427"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin428; __Ppid = "428"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin429; __Ppid = "429"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin430; __Ppid = "430"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin431; __Ppid = "431"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin432; __Ppid = "432"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin433; __Ppid = "433"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin434; __Ppid = "434"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin435; __Ppid = "435"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin436; __Ppid = "436"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin437; __Ppid = "437"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin438; __Ppid = "438"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin439; __Ppid = "439"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin440; __Ppid = "440"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin441; __Ppid = "441"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin442; __Ppid = "442"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin443; __Ppid = "443"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin444; __Ppid = "444"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin445; __Ppid = "445"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin446; __Ppid = "446"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin447; __Ppid = "447"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin448; __Ppid = "448"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin449; __Ppid = "449"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin450; __Ppid = "450"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin451; __Ppid = "451"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin452; __Ppid = "452"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin453; __Ppid = "453"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin454; __Ppid = "454"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin455; __Ppid = "455"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin456; __Ppid = "456"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin457; __Ppid = "457"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin458; __Ppid = "458"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin459; __Ppid = "459"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin460; __Ppid = "460"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin461; __Ppid = "461"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin462; __Ppid = "462"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin463; __Ppid = "463"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin464; __Ppid = "464"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin465; __Ppid = "465"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin466; __Ppid = "466"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin467; __Ppid = "467"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin468; __Ppid = "468"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin469; __Ppid = "469"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin470; __Ppid = "470"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin471; __Ppid = "471"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin472; __Ppid = "472"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin473; __Ppid = "473"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin474; __Ppid = "474"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin475; __Ppid = "475"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin476; __Ppid = "476"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin477; __Ppid = "477"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin478; __Ppid = "478"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin479; __Ppid = "479"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin480; __Ppid = "480"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin481; __Ppid = "481"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin482; __Ppid = "482"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin483; __Ppid = "483"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin484; __Ppid = "484"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin485; __Ppid = "485"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin486; __Ppid = "486"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin487; __Ppid = "487"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin488; __Ppid = "488"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin489; __Ppid = "489"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin490; __Ppid = "490"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin491; __Ppid = "491"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin492; __Ppid = "492"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin493; __Ppid = "493"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin494; __Ppid = "494"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin495; __Ppid = "495"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin496; __Ppid = "496"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin497; __Ppid = "497"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin498; __Ppid = "498"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin499; __Ppid = "499"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin500; __Ppid = "500"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin501; __Ppid = "501"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin502; __Ppid = "502"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin503; __Ppid = "503"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin504; __Ppid = "504"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin505; __Ppid = "505"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin506; __Ppid = "506"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin507; __Ppid = "507"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin508; __Ppid = "508"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin509; __Ppid = "509"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin510; __Ppid = "510"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin511; __Ppid = "511"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin512; __Ppid = "512"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin513; __Ppid = "513"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin514; __Ppid = "514"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin515; __Ppid = "515"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin516; __Ppid = "516"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin517; __Ppid = "517"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin518; __Ppid = "518"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin519; __Ppid = "519"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin520; __Ppid = "520"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin521; __Ppid = "521"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin522; __Ppid = "522"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin523; __Ppid = "523"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin524; __Ppid = "524"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin525; __Ppid = "525"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin526; __Ppid = "526"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin527; __Ppid = "527"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin528; __Ppid = "528"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin529; __Ppid = "529"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin530; __Ppid = "530"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin531; __Ppid = "531"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin532; __Ppid = "532"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin533; __Ppid = "533"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin534; __Ppid = "534"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin535; __Ppid = "535"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin536; __Ppid = "536"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin537; __Ppid = "537"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin538; __Ppid = "538"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin539; __Ppid = "539"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin540; __Ppid = "540"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin541; __Ppid = "541"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin542; __Ppid = "542"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin543; __Ppid = "543"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin544; __Ppid = "544"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin545; __Ppid = "545"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin546; __Ppid = "546"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin547; __Ppid = "547"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin548; __Ppid = "548"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin549; __Ppid = "549"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin550; __Ppid = "550"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin551; __Ppid = "551"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin552; __Ppid = "552"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin553; __Ppid = "553"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin554; __Ppid = "554"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin555; __Ppid = "555"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin556; __Ppid = "556"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin557; __Ppid = "557"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin558; __Ppid = "558"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin559; __Ppid = "559"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin560; __Ppid = "560"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin561; __Ppid = "561"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin562; __Ppid = "562"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin563; __Ppid = "563"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin564; __Ppid = "564"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin565; __Ppid = "565"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin566; __Ppid = "566"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin567; __Ppid = "567"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin568; __Ppid = "568"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin569; __Ppid = "569"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin570; __Ppid = "570"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin571; __Ppid = "571"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin572; __Ppid = "572"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin573; __Ppid = "573"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin574; __Ppid = "574"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin575; __Ppid = "575"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin576; __Ppid = "576"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin577; __Ppid = "577"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin578; __Ppid = "578"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin579; __Ppid = "579"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin580; __Ppid = "580"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin581; __Ppid = "581"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin582; __Ppid = "582"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin583; __Ppid = "583"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin584; __Ppid = "584"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin585; __Ppid = "585"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin586; __Ppid = "586"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin587; __Ppid = "587"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin588; __Ppid = "588"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin589; __Ppid = "589"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin590; __Ppid = "590"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin591; __Ppid = "591"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin592; __Ppid = "592"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin593; __Ppid = "593"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin594; __Ppid = "594"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin595; __Ppid = "595"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin596; __Ppid = "596"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin597; __Ppid = "597"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin598; __Ppid = "598"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin599; __Ppid = "599"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin600; __Ppid = "600"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin601; __Ppid = "601"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin602; __Ppid = "602"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin603; __Ppid = "603"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin604; __Ppid = "604"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin605; __Ppid = "605"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin606; __Ppid = "606"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin607; __Ppid = "607"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin608; __Ppid = "608"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin609; __Ppid = "609"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin610; __Ppid = "610"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin611; __Ppid = "611"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin612; __Ppid = "612"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin613; __Ppid = "613"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin614; __Ppid = "614"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin615; __Ppid = "615"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin616; __Ppid = "616"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin617; __Ppid = "617"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin618; __Ppid = "618"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin619; __Ppid = "619"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin620; __Ppid = "620"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin621; __Ppid = "621"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin622; __Ppid = "622"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin623; __Ppid = "623"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin624; __Ppid = "624"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin625; __Ppid = "625"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin626; __Ppid = "626"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin627; __Ppid = "627"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin628; __Ppid = "628"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin629; __Ppid = "629"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin630; __Ppid = "630"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin631; __Ppid = "631"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin632; __Ppid = "632"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin633; __Ppid = "633"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin634; __Ppid = "634"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin635; __Ppid = "635"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin636; __Ppid = "636"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin637; __Ppid = "637"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin638; __Ppid = "638"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin639; __Ppid = "639"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin640; __Ppid = "640"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin641; __Ppid = "641"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin642; __Ppid = "642"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin643; __Ppid = "643"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin644; __Ppid = "644"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin645; __Ppid = "645"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin646; __Ppid = "646"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin647; __Ppid = "647"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin648; __Ppid = "648"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin649; __Ppid = "649"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin650; __Ppid = "650"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin651; __Ppid = "651"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin652; __Ppid = "652"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin653; __Ppid = "653"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin654; __Ppid = "654"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin655; __Ppid = "655"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin656; __Ppid = "656"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin657; __Ppid = "657"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin658; __Ppid = "658"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin659; __Ppid = "659"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin660; __Ppid = "660"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin661; __Ppid = "661"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin662; __Ppid = "662"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin663; __Ppid = "663"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin664; __Ppid = "664"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin665; __Ppid = "665"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin666; __Ppid = "666"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin667; __Ppid = "667"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin668; __Ppid = "668"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin669; __Ppid = "669"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin670; __Ppid = "670"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin671; __Ppid = "671"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin672; __Ppid = "672"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin673; __Ppid = "673"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin674; __Ppid = "674"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin675; __Ppid = "675"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin676; __Ppid = "676"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin677; __Ppid = "677"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin678; __Ppid = "678"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin679; __Ppid = "679"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin680; __Ppid = "680"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin681; __Ppid = "681"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin682; __Ppid = "682"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin683; __Ppid = "683"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin684; __Ppid = "684"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin685; __Ppid = "685"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin686; __Ppid = "686"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin687; __Ppid = "687"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin688; __Ppid = "688"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin689; __Ppid = "689"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin690; __Ppid = "690"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin691; __Ppid = "691"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin692; __Ppid = "692"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin693; __Ppid = "693"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin694; __Ppid = "694"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin695; __Ppid = "695"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin696; __Ppid = "696"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin697; __Ppid = "697"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin698; __Ppid = "698"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin699; __Ppid = "699"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin700; __Ppid = "700"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin701; __Ppid = "701"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin702; __Ppid = "702"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin703; __Ppid = "703"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin704; __Ppid = "704"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin705; __Ppid = "705"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin706; __Ppid = "706"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin707; __Ppid = "707"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin708; __Ppid = "708"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin709; __Ppid = "709"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin710; __Ppid = "710"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin711; __Ppid = "711"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin712; __Ppid = "712"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin713; __Ppid = "713"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin714; __Ppid = "714"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin715; __Ppid = "715"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin716; __Ppid = "716"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin717; __Ppid = "717"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin718; __Ppid = "718"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin719; __Ppid = "719"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin720; __Ppid = "720"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin721; __Ppid = "721"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin722; __Ppid = "722"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin723; __Ppid = "723"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin724; __Ppid = "724"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin725; __Ppid = "725"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin726; __Ppid = "726"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin727; __Ppid = "727"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin728; __Ppid = "728"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin729; __Ppid = "729"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin730; __Ppid = "730"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin731; __Ppid = "731"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin732; __Ppid = "732"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin733; __Ppid = "733"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin734; __Ppid = "734"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin735; __Ppid = "735"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin736; __Ppid = "736"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin737; __Ppid = "737"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin738; __Ppid = "738"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin739; __Ppid = "739"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin740; __Ppid = "740"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin741; __Ppid = "741"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin742; __Ppid = "742"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin743; __Ppid = "743"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin744; __Ppid = "744"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin745; __Ppid = "745"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin746; __Ppid = "746"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin747; __Ppid = "747"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin748; __Ppid = "748"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin749; __Ppid = "749"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin750; __Ppid = "750"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin751; __Ppid = "751"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin752; __Ppid = "752"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin753; __Ppid = "753"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin754; __Ppid = "754"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin755; __Ppid = "755"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin756; __Ppid = "756"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin757; __Ppid = "757"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin758; __Ppid = "758"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin759; __Ppid = "759"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin760; __Ppid = "760"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin761; __Ppid = "761"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin762; __Ppid = "762"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin763; __Ppid = "763"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin764; __Ppid = "764"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin765; __Ppid = "765"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin766; __Ppid = "766"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin767; __Ppid = "767"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin768; __Ppid = "768"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin769; __Ppid = "769"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin770; __Ppid = "770"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin771; __Ppid = "771"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin772; __Ppid = "772"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin773; __Ppid = "773"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin774; __Ppid = "774"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin775; __Ppid = "775"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin776; __Ppid = "776"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin777; __Ppid = "777"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin778; __Ppid = "778"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin779; __Ppid = "779"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin780; __Ppid = "780"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin781; __Ppid = "781"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin782; __Ppid = "782"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin783; __Ppid = "783"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin784; __Ppid = "784"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin785; __Ppid = "785"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin786; __Ppid = "786"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin787; __Ppid = "787"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin788; __Ppid = "788"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin789; __Ppid = "789"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin790; __Ppid = "790"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin791; __Ppid = "791"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin792; __Ppid = "792"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin793; __Ppid = "793"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin794; __Ppid = "794"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin795; __Ppid = "795"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin796; __Ppid = "796"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin797; __Ppid = "797"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin798; __Ppid = "798"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin799; __Ppid = "799"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin800; __Ppid = "800"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin801; __Ppid = "801"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin802; __Ppid = "802"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin803; __Ppid = "803"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin804; __Ppid = "804"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin805; __Ppid = "805"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin806; __Ppid = "806"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin807; __Ppid = "807"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin808; __Ppid = "808"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin809; __Ppid = "809"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin810; __Ppid = "810"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin811; __Ppid = "811"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin812; __Ppid = "812"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin813; __Ppid = "813"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin814; __Ppid = "814"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin815; __Ppid = "815"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin816; __Ppid = "816"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin817; __Ppid = "817"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin818; __Ppid = "818"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin819; __Ppid = "819"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin820; __Ppid = "820"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin821; __Ppid = "821"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin822; __Ppid = "822"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin823; __Ppid = "823"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin824; __Ppid = "824"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin825; __Ppid = "825"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin826; __Ppid = "826"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin827; __Ppid = "827"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin828; __Ppid = "828"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin829; __Ppid = "829"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin830; __Ppid = "830"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin831; __Ppid = "831"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin832; __Ppid = "832"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin833; __Ppid = "833"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin834; __Ppid = "834"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin835; __Ppid = "835"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin836; __Ppid = "836"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin837; __Ppid = "837"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin838; __Ppid = "838"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin839; __Ppid = "839"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin840; __Ppid = "840"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin841; __Ppid = "841"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin842; __Ppid = "842"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin843; __Ppid = "843"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin844; __Ppid = "844"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin845; __Ppid = "845"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin846; __Ppid = "846"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin847; __Ppid = "847"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin848; __Ppid = "848"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin849; __Ppid = "849"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin850; __Ppid = "850"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin851; __Ppid = "851"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin852; __Ppid = "852"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin853; __Ppid = "853"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin854; __Ppid = "854"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin855; __Ppid = "855"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin856; __Ppid = "856"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin857; __Ppid = "857"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin858; __Ppid = "858"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin859; __Ppid = "859"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin860; __Ppid = "860"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin861; __Ppid = "861"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin862; __Ppid = "862"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin863; __Ppid = "863"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin864; __Ppid = "864"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin865; __Ppid = "865"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin866; __Ppid = "866"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin867; __Ppid = "867"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin868; __Ppid = "868"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin869; __Ppid = "869"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin870; __Ppid = "870"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin871; __Ppid = "871"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin872; __Ppid = "872"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin873; __Ppid = "873"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin874; __Ppid = "874"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin875; __Ppid = "875"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin876; __Ppid = "876"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin877; __Ppid = "877"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin878; __Ppid = "878"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin879; __Ppid = "879"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin880; __Ppid = "880"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin881; __Ppid = "881"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin882; __Ppid = "882"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin883; __Ppid = "883"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin884; __Ppid = "884"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin885; __Ppid = "885"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin886; __Ppid = "886"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin887; __Ppid = "887"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin888; __Ppid = "888"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin889; __Ppid = "889"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin890; __Ppid = "890"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin891; __Ppid = "891"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin892; __Ppid = "892"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin893; __Ppid = "893"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin894; __Ppid = "894"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin895; __Ppid = "895"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin896; __Ppid = "896"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin897; __Ppid = "897"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin898; __Ppid = "898"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin899; __Ppid = "899"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin900; __Ppid = "900"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin901; __Ppid = "901"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin902; __Ppid = "902"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin903; __Ppid = "903"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin904; __Ppid = "904"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin905; __Ppid = "905"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin906; __Ppid = "906"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin907; __Ppid = "907"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin908; __Ppid = "908"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin909; __Ppid = "909"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin910; __Ppid = "910"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin911; __Ppid = "911"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin912; __Ppid = "912"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin913; __Ppid = "913"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin914; __Ppid = "914"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin915; __Ppid = "915"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin916; __Ppid = "916"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin917; __Ppid = "917"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin918; __Ppid = "918"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin919; __Ppid = "919"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin920; __Ppid = "920"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin921; __Ppid = "921"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin922; __Ppid = "922"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin923; __Ppid = "923"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin924; __Ppid = "924"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin925; __Ppid = "925"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin926; __Ppid = "926"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin927; __Ppid = "927"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin928; __Ppid = "928"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin929; __Ppid = "929"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin930; __Ppid = "930"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin931; __Ppid = "931"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin932; __Ppid = "932"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin933; __Ppid = "933"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin934; __Ppid = "934"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin935; __Ppid = "935"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin936; __Ppid = "936"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin937; __Ppid = "937"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin938; __Ppid = "938"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin939; __Ppid = "939"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin940; __Ppid = "940"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin941; __Ppid = "941"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin942; __Ppid = "942"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin943; __Ppid = "943"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin944; __Ppid = "944"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin945; __Ppid = "945"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin946; __Ppid = "946"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin947; __Ppid = "947"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin948; __Ppid = "948"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin949; __Ppid = "949"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin950; __Ppid = "950"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin951; __Ppid = "951"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin952; __Ppid = "952"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin953; __Ppid = "953"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin954; __Ppid = "954"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin955; __Ppid = "955"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin956; __Ppid = "956"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin957; __Ppid = "957"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin958; __Ppid = "958"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin959; __Ppid = "959"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin960; __Ppid = "960"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin961; __Ppid = "961"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin962; __Ppid = "962"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin963; __Ppid = "963"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin964; __Ppid = "964"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin965; __Ppid = "965"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin966; __Ppid = "966"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin967; __Ppid = "967"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin968; __Ppid = "968"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin969; __Ppid = "969"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin970; __Ppid = "970"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin971; __Ppid = "971"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin972; __Ppid = "972"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin973; __Ppid = "973"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin974; __Ppid = "974"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin975; __Ppid = "975"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin976; __Ppid = "976"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin977; __Ppid = "977"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin978; __Ppid = "978"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin979; __Ppid = "979"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin980; __Ppid = "980"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin981; __Ppid = "981"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin982; __Ppid = "982"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin983; __Ppid = "983"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin984; __Ppid = "984"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin985; __Ppid = "985"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin986; __Ppid = "986"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin987; __Ppid = "987"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin988; __Ppid = "988"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin989; __Ppid = "989"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin990; __Ppid = "990"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin991; __Ppid = "991"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin992; __Ppid = "992"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin993; __Ppid = "993"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin994; __Ppid = "994"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin995; __Ppid = "995"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin996; __Ppid = "996"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin997; __Ppid = "997"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin998; __Ppid = "998"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin999; __Ppid = "999"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin1000; __Ppid = "1000"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Pin { __Name = Pin1001; __Ppid = "1001"; __XCoord = (360,240); __Shape = 16; __PinType = TypeOne; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
    }
    __Pin { __Name = Pin1002; __Ppid = "1002"; __XCoord = (360,240); __Shape = 16; __PinType = TypeTwo; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; }
    }
    __Pin { __Name = Pin1003; __Ppid = "1003"; __XCoord = (360,240); __Shape = 16; __PinType = TypeThree; 
        __Connection[0] { __Instrument { "OVICBIT" }; __SlotChannel[1] = Slot2.CBIT_1; }
    }
    __Pin { __Name = Pin1004; __Ppid = "1004"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFour; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }
    }
    __Pin { __Name = Pin1005; __Ppid = "1005"; __XCoord = (360,240); __Shape = 16; __PinType = TypeFive; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }
    }
    __Pin { __Name = Pin1006; __Ppid = "1006"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSix; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }
    }
    __Pin { __Name = Pin1007; __Ppid = "1007"; __XCoord = (360,240); __Shape = 16; __PinType = TypeSeven; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }
    }
    __Pin { __Name = Pin1008; __Ppid = "1008"; __XCoord = (360,240); __Shape = 16; __PinType = NullType; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }
    }
    __Background {
        __Data = (3,0,460,208,146,170,15,3,1,0,281,237,0,0,1,1);
    }
    __SyncToConfig = __True;
}
__PinGroup GroupOne {
    __Group = __Expression { __String = " PinOne"; }
}
__PinGroup GroupTwo {
    __Group = __Expression { __String = " PinTwo"; }
}
__PinGroup GroupThree {
    __Group = __Expression { __String = " PinThree"; }
}
__PinGroup GroupFour {
    __Group = __Expression { __String = " PinFour"; }
}
__PinGroup GroupOneTwo {
    __Group = __Expression { __String = " PinOne+PinTwo"; }
}
__PinGroup GroupThreeFour {
    __Group = __Expression { __String = " PinThree+PinFour"; }
}
__PinGroup GroupAll {
    __Group = __Expression { __String = " GroupOneTwo+GroupThreeFour"; }
}
__PinGroup All1k {
    __Group = __Expression { __String = " Pin9+Pin10+Pin11+Pin12+Pin13+Pin14+Pin15+Pin16+Pin17+Pin18+Pin19+Pin20+Pin21+Pin22+Pin23+Pin24+Pin25+Pin26+Pin27+Pin28+Pin29+Pin30+Pin31+Pin32+Pin33+Pin34+Pin35+Pin36+Pin37+Pin38+Pin39+Pin40+Pin41+Pin42+Pin43+Pin44+Pin45+Pin46+Pin47+Pin48+Pin49+Pin50+Pin51+Pin52+Pin53+Pin54+Pin55+Pin56+Pin57+Pin58+Pin59+Pin60+Pin61+Pin62+Pin63+Pin64+Pin65+Pin66+Pin67+Pin68+Pin69+Pin70+Pin71+Pin72+Pin73+Pin74+Pin75+Pin76+Pin77+Pin78+Pin79+Pin80+Pin81+Pin82+Pin83+Pin84+Pin85+Pin86+Pin87+Pin88+Pin89+Pin90+Pin91+Pin92+Pin93+Pin94+Pin95+Pin96+Pin97+Pin98+Pin99+Pin100+Pin101+Pin102+Pin103+Pin104+Pin105+Pin106+Pin107+Pin108+Pin109+Pin110+Pin111+Pin112+Pin113+Pin114+Pin115+Pin116+Pin117+Pin118+Pin119+Pin120+Pin121+Pin122+Pin123+Pin124+Pin125+Pin126+Pin127+Pin128+Pin129+Pin130+Pin131+Pin132+Pin133+Pin134+Pin135+Pin136+Pin137+Pin138+Pin139+Pin140+Pin141+Pin142+Pin143+Pin144+Pin145+Pin146+Pin147+Pin148+Pin149+Pin150+Pin151+Pin152+Pin153+Pin154+Pin155+Pin156+Pin157+Pin158+Pin159+Pin160+Pin161+Pin162+Pin163+Pin164+Pin165+Pin166+Pin167+Pin168+Pin169+Pin170+Pin171+Pin172+Pin173+Pin174+Pin175+Pin176+Pin177+Pin178+Pin179+Pin180+Pin181+Pin182+Pin183+Pin184+Pin185+Pin186+Pin187+Pin188+Pin189+Pin190+Pin191+Pin192+Pin193+Pin194+Pin195+Pin196+Pin197+Pin198+Pin199+Pin200+Pin201+Pin202+Pin203+Pin204+Pin205+Pin206+Pin207+Pin208+Pin209+Pin210+Pin211+Pin212+Pin213+Pin214+Pin215+Pin216+Pin217+Pin218+Pin219+Pin220+Pin221+Pin222+Pin223+Pin224+Pin225+Pin226+Pin227+Pin228+Pin229+Pin230+Pin231+Pin232+Pin233+Pin234+Pin235+Pin236+Pin237+Pin238+Pin239+Pin240+Pin241+Pin242+Pin243+Pin244+Pin245+Pin246+Pin247+Pin248+Pin249+Pin250+Pin251+Pin252+Pin253+Pin254+Pin255+Pin256+Pin257+Pin258+Pin259+Pin260+Pin261+Pin262+Pin263+Pin264+Pin265+Pin266+Pin267+Pin268+Pin269+Pin270+Pin271+Pin272+Pin273+Pin274+Pin275+Pin276+Pin277+Pin278+Pin279+Pin280+Pin281+Pin282+Pin283+Pin284+Pin285+Pin286+Pin287+Pin288+Pin289+Pin290+Pin291+Pin292+Pin293+Pin294+Pin295+Pin296+Pin297+Pin298+Pin299+Pin300+Pin301+Pin302+Pin303+Pin304+Pin305+Pin306+Pin307+Pin308+Pin309+Pin310+Pin311+Pin312+Pin313+Pin314+Pin315+Pin316+Pin317+Pin318+Pin319+Pin320+Pin321+Pin322+Pin323+Pin324+Pin325+Pin326+Pin327+Pin328+Pin329+Pin330+Pin331+Pin332+Pin333+Pin334+Pin335+Pin336+Pin337+Pin338+Pin339+Pin340+Pin341+Pin342+Pin343+Pin344+Pin345+Pin346+Pin347+Pin348+Pin349+Pin350+Pin351+Pin352+Pin353+Pin354+Pin355+Pin356+Pin357+Pin358+Pin359+Pin360+Pin361+Pin362+Pin363+Pin364+Pin365+Pin366+Pin367+Pin368+Pin369+Pin370+Pin371+Pin372+Pin373+Pin374+Pin375+Pin376+Pin377+Pin378+Pin379+Pin380+Pin381+Pin382+Pin383+Pin384+Pin385+Pin386+Pin387+Pin388+Pin389+Pin390+Pin391+Pin392+Pin393+Pin394+Pin395+Pin396+Pin397+Pin398+Pin399+Pin400+Pin401+Pin402+Pin403+Pin404+Pin405+Pin406+Pin407+Pin408+Pin409+Pin410+Pin411+Pin412+Pin413+Pin414+Pin415+Pin416+Pin417+Pin418+Pin419+Pin420+Pin421+Pin422+Pin423+Pin424+Pin425+Pin426+Pin427+Pin428+Pin429+Pin430+Pin431+Pin432+Pin433+Pin434+Pin435+Pin436+Pin437+Pin438+Pin439+Pin440+Pin441+Pin442+Pin443+Pin444+Pin445+Pin446+Pin447+Pin448+Pin449+Pin450+Pin451+Pin452+Pin453+Pin454+Pin455+Pin456+Pin457+Pin458+Pin459+Pin460+Pin461+Pin462+Pin463+Pin464+Pin465+Pin466+Pin467+Pin468+Pin469+Pin470+Pin471+Pin472+Pin473+Pin474+Pin475+Pin476+Pin477+Pin478+Pin479+Pin480+Pin481+Pin482+Pin483+Pin484+Pin485+Pin486+Pin487+Pin488+Pin489+Pin490+Pin491+Pin492+Pin493+Pin494+Pin495+Pin496+Pin497+Pin498+Pin499+Pin500+Pin501+Pin502+Pin503+Pin504+Pin505+Pin506+Pin507+Pin508+Pin509+Pin510+Pin511+Pin512+Pin513+Pin514+Pin515+Pin516+Pin517+Pin518+Pin519+Pin520+Pin521+Pin522+Pin523+Pin524+Pin525+Pin526+Pin527+Pin528+Pin529+Pin530+Pin531+Pin532+Pin533+Pin534+Pin535+Pin536+Pin537+Pin538+Pin539+Pin540+Pin541+Pin542+Pin543+Pin544+Pin545+Pin546+Pin547+Pin548+Pin549+Pin550+Pin551+Pin552+Pin553+Pin554+Pin555+Pin556+Pin557+Pin558+Pin559+Pin560+Pin561+Pin562+Pin563+Pin564+Pin565+Pin566+Pin567+Pin568+Pin569+Pin570+Pin571+Pin572+Pin573+Pin574+Pin575+Pin576+Pin577+Pin578+Pin579+Pin580+Pin581+Pin582+Pin583+Pin584+Pin585+Pin586+Pin587+Pin588+Pin589+Pin590+Pin591+Pin592+Pin593+Pin594+Pin595+Pin596+Pin597+Pin598+Pin599+Pin600+Pin601+Pin602+Pin603+Pin604+Pin605+Pin606+Pin607+Pin608+Pin609+Pin610+Pin611+Pin612+Pin613+Pin614+Pin615+Pin616+Pin617+Pin618+Pin619+Pin620+Pin621+Pin622+Pin623+Pin624+Pin625+Pin626+Pin627+Pin628+Pin629+Pin630+Pin631+Pin632+Pin633+Pin634+Pin635+Pin636+Pin637+Pin638+Pin639+Pin640+Pin641+Pin642+Pin643+Pin644+Pin645+Pin646+Pin647+Pin648+Pin649+Pin650+Pin651+Pin652+Pin653+Pin654+Pin655+Pin656+Pin657+Pin658+Pin659+Pin660+Pin661+Pin662+Pin663+Pin664+Pin665+Pin666+Pin667+Pin668+Pin669+Pin670+Pin671+Pin672+Pin673+Pin674+Pin675+Pin676+Pin677+Pin678+Pin679+Pin680+Pin681+Pin682+Pin683+Pin684+Pin685+Pin686+Pin687+Pin688+Pin689+Pin690+Pin691+Pin692+Pin693+Pin694+Pin695+Pin696+Pin697+Pin698+Pin699+Pin700+Pin701+Pin702+Pin703+Pin704+Pin705+Pin706+Pin707+Pin708+Pin709+Pin710+Pin711+Pin712+Pin713+Pin714+Pin715+Pin716+Pin717+Pin718+Pin719+Pin720+Pin721+Pin722+Pin723+Pin724+Pin725+Pin726+Pin727+Pin728+Pin729+Pin730+Pin731+Pin732+Pin733+Pin734+Pin735+Pin736+Pin737+Pin738+Pin739+Pin740+Pin741+Pin742+Pin743+Pin744+Pin745+Pin746+Pin747+Pin748+Pin749+Pin750+Pin751+Pin752+Pin753+Pin754+Pin755+Pin756+Pin757+Pin758+Pin759+Pin760+Pin761+Pin762+Pin763+Pin764+Pin765+Pin766+Pin767+Pin768+Pin769+Pin770+Pin771+Pin772+Pin773+Pin774+Pin775+Pin776+Pin777+Pin778+Pin779+Pin780+Pin781+Pin782+Pin783+Pin784+Pin785+Pin786+Pin787+Pin788+Pin789+Pin790+Pin791+Pin792+Pin793+Pin794+Pin795+Pin796+Pin797+Pin798+Pin799+Pin800+Pin801+Pin802+Pin803+Pin804+Pin805+Pin806+Pin807+Pin808+Pin809+Pin810+Pin811+Pin812+Pin813+Pin814+Pin815+Pin816+Pin817+Pin818+Pin819+Pin820+Pin821+Pin822+Pin823+Pin824+Pin825+Pin826+Pin827+Pin828+Pin829+Pin830+Pin831+Pin832+Pin833+Pin834+Pin835+Pin836+Pin837+Pin838+Pin839+Pin840+Pin841+Pin842+Pin843+Pin844+Pin845+Pin846+Pin847+Pin848+Pin849+Pin850+Pin851+Pin852+Pin853+Pin854+Pin855+Pin856+Pin857+Pin858+Pin859+Pin860+Pin861+Pin862+Pin863+Pin864+Pin865+Pin866+Pin867+Pin868+Pin869+Pin870+Pin871+Pin872+Pin873+Pin874+Pin875+Pin876+Pin877+Pin878+Pin879+Pin880+Pin881+Pin882+Pin883+Pin884+Pin885+Pin886+Pin887+Pin888+Pin889+Pin890+Pin891+Pin892+Pin893+Pin894+Pin895+Pin896+Pin897+Pin898+Pin899+Pin900+Pin901+Pin902+Pin903+Pin904+Pin905+Pin906+Pin907+Pin908+Pin909+Pin910+Pin911+Pin912+Pin913+Pin914+Pin915+Pin916+Pin917+Pin918+Pin919+Pin920+Pin921+Pin922+Pin923+Pin924+Pin925+Pin926+Pin927+Pin928+Pin929+Pin930+Pin931+Pin932+Pin933+Pin934+Pin935+Pin936+Pin937+Pin938+Pin939+Pin940+Pin941+Pin942+Pin943+Pin944+Pin945+Pin946+Pin947+Pin948+Pin949+Pin950+Pin951+Pin952+Pin953+Pin954+Pin955+Pin956+Pin957+Pin958+Pin959+Pin960+Pin961+Pin962+Pin963+Pin964+Pin965+Pin966+Pin967+Pin968+Pin969+Pin970+Pin971+Pin972+Pin973+Pin974+Pin975+Pin976+Pin977+Pin978+Pin979+Pin980+Pin981+Pin982+Pin983+Pin984+Pin985+Pin986+Pin987+Pin988+Pin989+Pin990+Pin991+Pin992+Pin993+Pin994+Pin995+Pin996+Pin997+Pin998+Pin999+Pin1000+Pin1001+Pin1002+Pin1003+Pin1004+Pin1005+Pin1006+Pin1007+Pin1008"; }
}
__Flow main {
    OnStart = main_OnStart;
    OnReset = evDefaultReset;
    OnWaferStart = main_OnWaferStart;
    OnWaferEnd = main_OnWaferEnd;
    __LoopNotify = __False;
}
__Bin PassAll {
    __Number = 0;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__TestProg Simple {
    __ParamCheck = 0;
        __AdapterBoard = Adapt;
        __Flow = main;
        __BinMap = Simple_BM;
        __Mode = 0x00000000, 0x00000000, 0x80000000;
        __CollectTestSummaryInfo = __True;
        __FunctionalFails = 1;
        __IOStreamList[0] {
           __IOStreamType = DataViewIO;
           __IOStreamCode = 0x00001bff;
        }
        __LotTypeSummary = "Lot";
        __ReportSummary = "Final";
        __ShowAllExecTime = __False;
}
__ExternalRef {
   __Type = __UnitTestLibrary;
   __Cache = PinVarsHUTLib.utso;
   __Path = "./";
}
__Bin FailShorts {
    __Number = 10;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 5;
}
__SubFlow main_OnStart {
    __Node main_OnStart_0_0 {
        __XCoord = (74,52);
        __Port[0] {
            __PortPosition = 3;
        }
        __InputPosition = 0;
        __TestID = "1";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __Node FlowNode_12 {
        __XCoord = (340,53);
        __Port[0] {
            __PortPosition = 3;
        }
        __Port[1] {
            __PortPosition = 7;
        }
        __InputPosition = 0;
        __TestID = "6";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __Node PassAll_13 {
        __XCoord = (490,105);
        __InputPosition = 0;
        __TestID = "9";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = PassAll;
    }
    __Node FailShorts_14 {
        __XCoord = (256,239);
        __InputPosition = 0;
        __TestID = "10";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = FailShorts;
    }
    __StartNode = main_OnStart_0_0;
    __PortConnections {
        main_OnStart_0_0 __Port[0] = FlowNode_12;
        FlowNode_12 __Port[0] = PassAll_13;
        FlowNode_12 __Port[1] = FailShorts_14;
    }
}
__SubFlow main_OnWaferStart {
    __Node main_OnWaferStart_0_1 {
        __XCoord = (395,72);
        __InputPosition = 0;
        __TestID = "3";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __StartNode = main_OnWaferStart_0_1;
}
__SubFlow main_OnWaferEnd {
    __Node main_OnWaferEnd_0_2 {
        __XCoord = (561,126);
        __TestID = "4";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
    }
    __StartNode = main_OnWaferEnd_0_2;
}


__BinMap Simple_BM {
    __Bin PassAll = 1;
    __Bin FailShorts = 10;
    __Bin evResetBin = 0;
    __Bin evDefaultBin = 0;
}
__Bin evResetBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__SubFlow evDefaultReset {
    __Node FlowNode_20 {
        __XCoord = (-1,-1);
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = evResetBin;
    }
    __StartNode = FlowNode_20;
}
__Bin evDefaultBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}

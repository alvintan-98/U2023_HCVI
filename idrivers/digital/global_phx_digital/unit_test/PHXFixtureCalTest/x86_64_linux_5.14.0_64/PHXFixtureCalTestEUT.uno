Unison:SyntaxRevision2023.1;

__PinType PinTypeDigital {
    __Type = DigitalPin;
}

__PinType PinTypeSerDes {
    __Type = SerDesPin;
    __Direction = Input;
}

__AdapterBoard PHXAdapterboard {
    __Pin { __Name = P000; __XCoord = (600,120); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_0; __SlotChannel[2] = @Slot0.DP_32; }
    }
    __Pin { __Name = P001; __XCoord = (600,120); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_1; __SlotChannel[2] = @Slot0.DP_33; }
    }
    __Pin { __Name = P002; __XCoord = (600,120); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_2; __SlotChannel[2] = @Slot0.DP_34; }
    }
    __Pin { __Name = P003; __XCoord = (600,120); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_3; __SlotChannel[2] = @Slot0.DP_35; }
    }
    __Pin { __Name = P0D0; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = @Slot0.DP_0_D0; __SlotChannel[2] = @Slot1.DP_0_D0; }
    }
    __Pin { __Name = P0D1; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = @Slot0.DP_0_D1; __SlotChannel[2] = @Slot1.DP_0_D1; }
    }
    __Pin { __Name = P0D2; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = @Slot0.DP_0_D2; __SlotChannel[2] = @Slot1.DP_0_D2; }
    }
    __Pin { __Name = P0D3; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = @Slot0.DP_0_D3; __SlotChannel[2] = @Slot1.DP_0_D3; }
    }
    __Pin { __Name = TX_1P; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeSerDes; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_1_P; __SlotChannel[2] = @Slot0.TX_5_P; }
    }
    __Pin { __Name = TX_1N; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeSerDes; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_1_N; __SlotChannel[2] = @Slot0.TX_5_N; }
    }
    __Pin { __Name = TX_2P; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeSerDes; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_2_P; __SlotChannel[2] = @Slot0.TX_6_P; }
    }
    __Pin { __Name = TX_2N; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeSerDes; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_2_N; __SlotChannel[2] = @Slot0.TX_6_N; }
    }
    __Pin { __Name = TX_3P; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeSerDes; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_3_P; __SlotChannel[2] = @Slot0.TX_7_P; }
    }
    __Pin { __Name = TX_3N; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeSerDes; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_3_N; __SlotChannel[2] = @Slot0.TX_7_N; }
    }
    __Pin { __Name = TX_4P; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeSerDes; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_4_P; __SlotChannel[2] = @Slot0.TX_8_P; }
    }
    __Pin { __Name = TX_4N; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeSerDes; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_4_N; __SlotChannel[2] = @Slot0.TX_8_N; }
    }
    __Pin { __Name = DP000; __XCoord = (600,120); __Shape = 16; __PinType = PinTypeDigital; 
	__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot15.DP_0; __SlotChannel[2] = Slot15.DP_32; }
    }
    __Pin { __Name = DP001; __XCoord = (600,120); __Shape = 16; __PinType = PinTypeDigital; 
	__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot15.DP_1; __SlotChannel[2] = Slot15.DP_33; }
    }
    __Pin { __Name = DP002; __XCoord = (600,120); __Shape = 16; __PinType = PinTypeDigital; 
 	__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot15.DP_2; __SlotChannel[2] = Slot15.DP_34; }
    }
    __Pin { __Name = DP003; __XCoord = (600,120); __Shape = 16; __PinType = PinTypeDigital; 
	__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot15.DP_3; __SlotChannel[2] = Slot15.DP_35; }
    }
    __MaxSite = 2;
    __SlotChannelCal Slot3.DP_1 = __Expression { __String = "GX1ChCal_1"; __Type = s; }
    __SlotChannelCal Slot3.DP_2 = __Expression { __String = "GX1ChCal_2"; __Type = s; }
    __SlotChannelCal Slot3.DP_3 = __Expression { __String = "GX1ChCal_3"; __Type = s; }
    __SlotChannelCal Slot3.DP_32 = __Expression { __String = "GX1ChCal_0"; __Type = s; }
    __SlotChannelCal Slot3.DP_34 = __Expression { __String = "GX1ChCal_2"; __Type = s; }
    __SlotChannelCal Slot3.DP_35 = __Expression { __String = "GX1ChCal_3"; __Type = s; }
    __SlotChannelCal Slot13.DP_0_D2 = __Expression { __String = "MP1ChCal_2"; __Type = s; }
    __SlotChannelCal Slot13.DP_0_D3 = __Expression { __String = "MP1ChCal_3"; __Type = s; }
    __SlotChannelCal Slot14.DP_0_D0 = __Expression { __String = "MP1ChCal_0"; __Type = s; }
    __SlotChannelCal Slot14.DP_0_D1 = __Expression { __String = "MP1ChCal_1"; __Type = s; }
    __SlotChannelCal Slot14.DP_0_D2 = __Expression { __String = "MP1ChCal_2"; __Type = s; }
    __SlotChannelCal Slot14.DP_0_D3 = __Expression { __String = "MP1ChCal_3"; __Type = s; }
    __SlotChannelCal Slot10.TX_1_P = __Expression { __String = "HSIChCal_0"; __Type = s; }
    __SlotChannelCal Slot10.TX_2_P = __Expression { __String = "HSIChCal_1"; __Type = s; }
    __SlotChannelCal Slot10.TX_3_P = __Expression { __String = "HSIChCal_2"; __Type = s; }
    __SlotChannelCal Slot10.TX_4_P = __Expression { __String = "HSIChCal_3"; __Type = s; }
    __SlotChannelCal Slot10.TX_5_P = __Expression { __String = "HSIChCal_0"; __Type = s; }
    __SlotChannelCal Slot10.TX_8_P = __Expression { __String = "HSIChCal_3"; __Type = s; }
    __SlotChannelCal Slot15.DP_0 = __Expression { __String = "D96ChCal_0"; __Type = s; }
    __SlotChannelCal Slot15.DP_1 = __Expression { __String = "D96ChCal_1"; __Type = s; }
//    __SlotChannelCal Slot15.DP_32 = __Expression { __String = "D96ChCal_0"; __Type = s; }
//    __SlotChannelCal Slot15.DP_35 = __Expression { __String = "D96ChCal_3"; __Type = s; }

    __SlotChannelCal Slot15.DP_32 = __Expression { __String = "D96ChCal_0"; __Type = s; }
    __SlotChannelCal Slot15.DP_33 = __Expression { __String = "D96ChCal_1"; __Type = s; }
//    __SlotChannelCal Slot15.DP_34 = __Expression { __String = "D96ChCal_2"; __Type = s; }
//    __SlotChannelCal Slot15.DP_35 = __Expression { __String = "D96ChCal_3"; __Type = s; }

    __SyncToConfig = __True;
}


__AdapterBoard PHXAdapterboardAllCalValues {
    __Pin { __Name = P000; __XCoord = (600,120); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_0; __SlotChannel[2] = @Slot0.DP_32; }
    }
    __Pin { __Name = P001; __XCoord = (600,120); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_1; __SlotChannel[2] = @Slot0.DP_33; }
    }
    __Pin { __Name = P002; __XCoord = (600,120); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_2; __SlotChannel[2] = @Slot0.DP_34; }
    }
    __Pin { __Name = P003; __XCoord = (600,120); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_3; __SlotChannel[2] = @Slot0.DP_35; }
    }
    __Pin { __Name = P0D0; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = @Slot0.DP_0_D0; __SlotChannel[2] = @Slot1.DP_0_D0; }
    }
    __Pin { __Name = P0D1; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = @Slot0.DP_0_D1; __SlotChannel[2] = @Slot1.DP_0_D1; }
    }
    __Pin { __Name = P0D2; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = @Slot0.DP_0_D2; __SlotChannel[2] = @Slot1.DP_0_D2; }
    }
    __Pin { __Name = P0D3; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = @Slot0.DP_0_D3; __SlotChannel[2] = @Slot1.DP_0_D3; }
    }
    __Pin { __Name = TX_1P; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeSerDes; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_1_P; __SlotChannel[2] = @Slot0.TX_5_P; }
    }
    __Pin { __Name = TX_1N; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeSerDes; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_1_N; __SlotChannel[2] = @Slot0.TX_5_N; }
    }
    __Pin { __Name = TX_2P; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeSerDes; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_2_P; __SlotChannel[2] = @Slot0.TX_6_P; }
    }
    __Pin { __Name = TX_2N; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeSerDes; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_2_N; __SlotChannel[2] = @Slot0.TX_6_N; }
    }
    __Pin { __Name = TX_3P; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeSerDes; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_3_P; __SlotChannel[2] = @Slot0.TX_7_P; }
    }
    __Pin { __Name = TX_3N; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeSerDes; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_3_N; __SlotChannel[2] = @Slot0.TX_7_N; }
    }
    __Pin { __Name = TX_4P; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeSerDes; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_4_P; __SlotChannel[2] = @Slot0.TX_8_P; }
    }
    __Pin { __Name = TX_4N; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeSerDes; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_4_N; __SlotChannel[2] = @Slot0.TX_8_N; }
    }
    __Pin { __Name = DP000; __XCoord = (600,120); __Shape = 16; __PinType = PinTypeDigital; 
	__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot15.DP_0; __SlotChannel[2] = Slot15.DP_32; }
    }
    __Pin { __Name = DP001; __XCoord = (600,120); __Shape = 16; __PinType = PinTypeDigital; 
	__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot15.DP_1; __SlotChannel[2] = Slot15.DP_33; }
    }
    __Pin { __Name = DP002; __XCoord = (600,120); __Shape = 16; __PinType = PinTypeDigital; 
 	__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot15.DP_2; __SlotChannel[2] = Slot15.DP_34; }
    }
    __Pin { __Name = DP003; __XCoord = (600,120); __Shape = 16; __PinType = PinTypeDigital; 
	__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot15.DP_3; __SlotChannel[2] = Slot15.DP_35; }
    }
    
    __MaxSite = 2;
    __SlotChannelCal Slot3.DP_0 = __Expression { __String = "GX1ChCal_0"; __Type = s; }
    __SlotChannelCal Slot3.DP_1 = __Expression { __String = "GX1ChCal_1"; __Type = s; }
    __SlotChannelCal Slot3.DP_2 = __Expression { __String = "GX1ChCal_2"; __Type = s; }
    __SlotChannelCal Slot3.DP_3 = __Expression { __String = "GX1ChCal_3"; __Type = s; }
    __SlotChannelCal Slot3.DP_32 = __Expression { __String = "GX1ChCal_0"; __Type = s; }
    __SlotChannelCal Slot3.DP_33 = __Expression { __String = "GX1ChCal_1"; __Type = s; }
    __SlotChannelCal Slot3.DP_34 = __Expression { __String = "GX1ChCal_2"; __Type = s; }
    __SlotChannelCal Slot3.DP_35 = __Expression { __String = "GX1ChCal_3"; __Type = s; }
    __SlotChannelCal Slot13.DP_0_D0 = __Expression { __String = "MP1ChCal_0"; __Type = s; }
    __SlotChannelCal Slot13.DP_0_D1 = __Expression { __String = "MP1ChCal_1"; __Type = s; }
    __SlotChannelCal Slot13.DP_0_D2 = __Expression { __String = "MP1ChCal_2"; __Type = s; }
    __SlotChannelCal Slot13.DP_0_D3 = __Expression { __String = "MP1ChCal_3"; __Type = s; }
    __SlotChannelCal Slot14.DP_0_D0 = __Expression { __String = "MP1ChCal_0"; __Type = s; }
    __SlotChannelCal Slot14.DP_0_D1 = __Expression { __String = "MP1ChCal_1"; __Type = s; }
    __SlotChannelCal Slot14.DP_0_D2 = __Expression { __String = "MP1ChCal_2"; __Type = s; }
    __SlotChannelCal Slot14.DP_0_D3 = __Expression { __String = "MP1ChCal_3"; __Type = s; }
    __SlotChannelCal Slot10.TX_1_P = __Expression { __String = "HSIChCal_0"; __Type = s; }
    __SlotChannelCal Slot10.TX_2_P = __Expression { __String = "HSIChCal_1"; __Type = s; }
    __SlotChannelCal Slot10.TX_3_P = __Expression { __String = "HSIChCal_2"; __Type = s; }
    __SlotChannelCal Slot10.TX_4_P = __Expression { __String = "HSIChCal_3"; __Type = s; }
    __SlotChannelCal Slot10.TX_5_P = __Expression { __String = "HSIChCal_0"; __Type = s; }
    __SlotChannelCal Slot10.TX_6_P = __Expression { __String = "HSIChCal_1"; __Type = s; }
    __SlotChannelCal Slot10.TX_7_P = __Expression { __String = "HSIChCal_2"; __Type = s; }
    __SlotChannelCal Slot10.TX_8_P = __Expression { __String = "HSIChCal_3"; __Type = s; }
    __SlotChannelCal Slot15.DP_0 = __Expression { __String = "D96ChCal_0"; __Type = s; }
    __SlotChannelCal Slot15.DP_1 = __Expression { __String = "D96ChCal_1"; __Type = s; }
    __SlotChannelCal Slot15.DP_2 = __Expression { __String = "D96ChCal_2"; __Type = s; }
    __SlotChannelCal Slot15.DP_3 = __Expression { __String = "D96ChCal_3"; __Type = s; }
    __SlotChannelCal Slot15.DP_32 = __Expression { __String = "D96ChCal_0"; __Type = s; }
    __SlotChannelCal Slot15.DP_33 = __Expression { __String = "D96ChCal_1"; __Type = s; }
    __SlotChannelCal Slot15.DP_34 = __Expression { __String = "D96ChCal_2"; __Type = s; }
    __SlotChannelCal Slot15.DP_35 = __Expression { __String = "D96ChCal_3"; __Type = s; }

    __SyncToConfig = __True;
}

__PinGroup AllDigitalPins {
    __Group = __Expression { __String = "PG_GX+PG_MP+PG_D96"; }
}
__PinGroup AllHSIPins {
    __Group = __Expression { __String = "TX_1P+TX_2P+TX_3P+TX_4P"; }
}
__PinGroup AllPins {
    __Group = __Expression { __String = "AllDigitalPins+AllHSIPins"; }
}

__PinGroup GXTestPins {
    __Group = __Expression { __String = "P000+P001"; }
}

__PinGroup D96TestPins {
    __Group = __Expression { __String = "DP000+DP001"; }
}

__PinGroup MPTestPins {
    __Group = __Expression { __String = "P0D0+P0D1"; }
}

__PinGroup PG_GX {
    __Group = __Expression { __String = "P000+P001+P002+P003"; }
}

__PinGroup PG_D96 {
    __Group = __Expression { __String = "DP000+DP001+DP002+DP003"; }
}

__PinGroup PG_MP {
    __Group = __Expression { __String = "P0D0+P0D1+P0D2+P0D3"; }
}

__PinGroup PG_HSI {
    __Group = __Expression { __String = "TX_1P+TX_2P+TX_3P+TX_4P"; }
}

__PinGroup PG_HSINpins {
    __Group = __Expression { __String = "TX_1N+TX_2N+TX_3N+TX_4N"; }
}
__Spec TesterCal_specs {
    __Category DMDxFixtureLengths {
        MP1ChCal_0 = "75ps";
        MP1ChCal_1 = "78ps";
        MP1ChCal_2 = "83ps";
        MP1ChCal_3 = "64ps";
        GX1ChCal_0 = "147.5ps";
        GX1ChCal_1 = "42.5ps";
        GX1ChCal_2 = "40.5ps";
        GX1ChCal_3 = "54ps";
        HSIChCal_0 = "87.5ps";
        HSIChCal_1 = "82.5ps";
        HSIChCal_2 = "82.4ps";
        HSIChCal_3 = "84ps";
        D96ChCal_0 = "4.202ns";
        D96ChCal_1 = "4.239ns";
        D96ChCal_2 = "4.169ns";
        D96ChCal_3 = "4.244ns";
	
        t_freq = "533.3333333333MHz";
        W0_per = "1/t_freq";
        W0_vec_per = "W0_per*8";
        W0_t10 = "W0_per * 0.1";
        W0_t20 = "W0_per * 0.2";
        W0_t30 = "W0_per * 0.3";
        W0_t40 = "W0_per * 0.4";
        W0_t50 = "W0_per * 0.5";
        W0_t60 = "W0_per * 0.6";
        W0_t70 = "W0_per * 0.7";
        W0_t80 = "W0_per * 0.8";
        W0_t90 = "W0_per * 0.9";
        t_drv1 = "100pS";
        t_cmp1 = "100ps + (W0_per / 4) + t_comp";
        t_comp = "0.9nS+100pS";
        tdrv1 = "300pS";
        W0_D533M_per = "W0_per";
        W0_D33M_per = "W0_per * 16";
        W0_D17M_per = "W0_per * 32";
        W0_MP_tcomp = "0nS + 1nS - 270pS";
        W0_D533M_tdrv = "300pS";
        W0_D533M_tcmp = "300ps + (W0_per / 4) + W0_MP_tcomp";
        W0_D33M_tdrv = "W0_D33M_per * 0.3";
        W0_D33M_tcmp = "W0_D33M_per * 0.7";
        W0_D17M_tdrv = "W0_D17M_per * 0.3";
        W0_D17M_tcmp = "W0_D17M_per * 0.7";
    }
    __ParamGlobals {
        MP1ChCal_0 { __Type = s; }
        MP1ChCal_1 { __Type = s; }
        MP1ChCal_2 { __Type = s; }
        MP1ChCal_3 { __Type = s; }
        GX1ChCal_0 { __Type = s; }
        GX1ChCal_1 { __Type = s; }
        GX1ChCal_2 { __Type = s; }
        GX1ChCal_3 { __Type = s; }
        HSIChCal_0 { __Type = s; }
        HSIChCal_1 { __Type = s; }
        HSIChCal_2 { __Type = s; }
        HSIChCal_3 { __Type = s; }
        D96ChCal_0 { __Type = s; }
        D96ChCal_1 { __Type = s; }
        D96ChCal_2 { __Type = s; }
        D96ChCal_3 { __Type = s; }

        t_freq { __Type = Hz; }
        W0_per { __Type = s; }
        W0_vec_per { __Type = s; }
        W0_t10 { __Type = s; }
        W0_t20 { __Type = s; }
        W0_t30 { __Type = s; }
        W0_t40 { __Type = s; }
        W0_t50 { __Type = s; }
        W0_t60 { __Type = s; }
        W0_t70 { __Type = s; }
        W0_t80 { __Type = s; }
        W0_t90 { __Type = s; }
        t_drv1 { __Type = s; }
        t_cmp1 { __Type = s; }
        t_comp { __Type = s; }
        tdrv1 { __Type = s; }
        W0_D533M_per { __Type = s; }
        W0_D33M_per { __Type = s; }
        W0_D17M_per { __Type = s; }
        W0_MP_tcomp { __Type = s; }
        W0_D533M_tdrv { __Type = s; }
        W0_D533M_tcmp { __Type = s; }
        W0_D33M_tdrv { __Type = s; }
        W0_D33M_tcmp { __Type = s; }
        W0_D17M_tdrv { __Type = s; }
        W0_D17M_tcmp { __Type = s; }
    }
}

__Mask mask {
    MP1ChCal_0 = Typ;
    MP1ChCal_1 = Typ;
    MP1ChCal_2 = Typ;
    MP1ChCal_3 = Typ;
    GX1ChCal_0 = Typ;
    GX1ChCal_1 = Typ;
    GX1ChCal_2 = Typ;
    GX1ChCal_3 = Typ;
    HSIChCal_0 = Typ;
    HSIChCal_1 = Typ;
    HSIChCal_2 = Typ;
    HSIChCal_3 = Typ;
    D96ChCal_0 = Typ;
    D96ChCal_1 = Typ;
    D96ChCal_2 = Typ;
    D96ChCal_3 = Typ;


    t_freq = Typ;
    W0_per = Typ;
    W0_vec_per = Typ;
    W0_t10 = Typ;
    W0_t20 = Typ;
    W0_t30 = Typ;
    W0_t40 = Typ;
    W0_t50 = Typ;
    W0_t60 = Typ;
    W0_t70 = Typ;
    W0_t80 = Typ;
    W0_t90 = Typ;
    t_drv1 = Typ;
    t_cmp1 = Typ;
    t_comp = Typ;
    tdrv1 = Typ;
    W0_D533M_per= Typ; 
    W0_D33M_per = Typ;
    W0_D17M_per = Typ;
    W0_MP_tcomp = Typ;
    W0_D533M_tdrv = Typ;
    W0_D533M_tcmp = Typ;
    W0_D33M_tdrv = Typ;
    W0_D33M_tcmp = Typ;
    W0_D17M_tdrv = Typ;
    W0_D17M_tcmp = Typ;

}

__Levels pwt_levels1 {
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Title = GXPins;
    	__Group = __Expression { __String = "PG_GX"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "3V"; }
    	Vol = __Expression { __String = "0V"; }
    	Voh = __Expression { __String = "1.8V"; }
    	Iol = __Expression { __String = "0.2mA"; }
    	Ioh = __Expression { __String = "-0.2mA"; }
    	Vref = __Expression { __String = "1.5V"; }
    }
	__Column[1] {
		__LevelsColumnType = __DigitalType;
		__Title = MP_AllPins;
		__Group = __Expression { __String = "PG_MP"; }
		Vil = __Expression { __String = "0V"; }
		Vih = __Expression { __String = "2V"; }
		Voh = __Expression { __String = "1V"; }
		Vref = __Expression { __String = "1V"; }
	}

}


__PatternSetup MixPatSetup_GX_MP_D96 {
    __Namespace = "Namespace_GX_MP_D96";
    __PatternList {
        __DefaultSourcePath = "./";
        __DefaultBinaryPath = "./";
        __Row Pattern_GX_MP_D96 {
            __File = "Pattern_GX_MP_D96";
        }
    }
    __PatternBurstList {
        __PatternBurst PatBurstMpGxD96 {
            __Row {
                __Pattern = Pattern_GX_MP_D96;
                __Action = __Expression { __String = "Burst:Execute"; __Type = Burst:; }
            }
        }
    }
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "PG_GX"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HISPEED'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'GX1:SLEWRATE:MAX'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'MP1:EXT_XOR:DISABLED'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'HSI2:EXT_PIN:DIFF'"; __Type = STRING; }
        }
        __Row {
            __Pins = __Expression { __String = "PG_MP"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOn"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HISPEED'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'GX1:SLEWRATE:MAX'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'MP1:EXT_XOR:DISABLED'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'HSI2:EXT_PIN:DIFF'"; __Type = STRING; }
        }
    }
    __Clocking {
        __DisplayPeriod = __True;
        __Row WFT0 {
            WaveformTable_GX_MP_D96;
        }
        __Row WFT1 {
            WaveformTable_GX_MP_D96;
        }
    }
}

__WaveformTable WaveformTable_GX_MP_D96 {
    __FormatSet LTXC_Formats;
    __FormatSet LTXC_MPFormats = __Expression { __String = "PG_MP"; __Type = PIN; }
    __AliasMap LTXC_DigMap;
    __AliasMap LTXC_MPMap = __Expression { __String = "PG_MP"; __Type = PIN; }
    __T0 = __Expression { __String = "W0_vec_per"; __Type = ANY_REAL; }
    __Row TSR3 {
        __Alias = 0, 1, L, H, X;
        __Pins = __Expression { __String = "PG_GX"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "W0_t10*8"; __Type = s; },
            __Expression { __String = "W0_t20*8"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "W0_t10*8"; __Type = s; },
            __Expression { __String = "W0_t60*8"; __Type = s; }
        }
    }
    __Row WRDrvData {
        __Alias = 0, 1, L, H, X;
        __Pins = __Expression { __String = "PG_MP"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "t_drv1"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "t_drv1"; __Type = s; },
            __Expression { __String = "t_cmp1"; __Type = s; }
        }
    }
    __Row DrNorm {
        __Alias = 0, 1;
        __Pins = __Expression { __String = "PG_D96"; __Type = PIN; }
        __IOType = IONone;
        __Drive NRZ {
            __Expression { __String = ".RzNorm.Drive.Data + W0_nt1"; __Type = s; }
        }
    }

}



__PatternSetup MixPatSetup_GX_MP_D96_HSI {
    __Namespace = "Namespace_GX_MP_D96_HSI";
    __PatternList {
        __DefaultSourcePath = "./";
        __DefaultBinaryPath = "./";
        __Row Pattern_GX_MP_D96_HSI {
            __File = "Pattern_GX_MP_D96_HSI";
        }
    }
    __PatternBurstList {
        __PatternBurst PatBurstMpGxD96Hsi {
            __Row {
                __Pattern = Pattern_GX_MP_D96_HSI;
                __Action = __Expression { __String = "Burst:Execute"; __Type = Burst:; }
            }
        }
    }
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "PG_GX"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HISPEED'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'GX1:SLEWRATE:MAX'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'MP1:EXT_XOR:DISABLED'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'HSI2:EXT_PIN:DIFF'"; __Type = STRING; }
        }
        __Row {
            __Pins = __Expression { __String = "PG_MP"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOn"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HISPEED'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'GX1:SLEWRATE:MAX'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'MP1:EXT_XOR:DISABLED'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'HSI2:EXT_PIN:DIFF'"; __Type = STRING; }
        }
        __Row {
            __Pins = __Expression { __String = "PG_HSI+PG_HSINpins"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:Input"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HISPEED'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'GX1:SLEWRATE:MAX'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'MP1:EXT_XOR:DISABLED'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'HSI2:EXT_PIN:DIFF'"; __Type = STRING; }
        }
	
    }
    __Clocking {
        __DisplayPeriod = __True;
        __Row WFT0 {
            WaveformTable_GX_MP_D96_HSI;
        }
        __Row WFT1 {
            WaveformTable_GX_MP_D96_HSI;
        }
    }
}

__WaveformTable WaveformTable_GX_MP_D96_HSI {
    __FormatSet LTXC_Formats;
    __FormatSet LTXC_MPFormats = __Expression { __String = "PG_MP"; __Type = PIN; }
    __AliasMap LTXC_DigMap;
    __AliasMap LTXC_MPMap = __Expression { __String = "PG_MP"; __Type = PIN; }
    __T0 = __Expression { __String = "W0_vec_per"; __Type = ANY_REAL; }
    __Row TSR3 {
        __Alias = 0, 1, L, H, X;
        __Pins = __Expression { __String = "PG_GX"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "W0_t10*8"; __Type = s; },
            __Expression { __String = "W0_t20*8"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "W0_t10*8"; __Type = s; },
            __Expression { __String = "W0_t60*8"; __Type = s; }
        }
    }
    __Row WRDrvData {
        __Alias = 0, 1, L, H, X;
        __Pins = __Expression { __String = "PG_MP"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "t_drv1"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "t_drv1"; __Type = s; },
            __Expression { __String = "t_cmp1"; __Type = s; }
        }
    }
    __Row HSIDrvData {
        __Alias = 0, 1;
        __Pins = __Expression { __String = "PG_HSI"; __Type = PIN; }
        __IOType = IOUnidirect;
        __Drive NRZ {
            __Expression { __String = "0s"; __Type = s; }
        }

    }
    __Row DrNorm {
        __Alias = 0, 1;
        __Pins = __Expression { __String = "PG_D96"; __Type = PIN; }
        __IOType = IONone;
        __Drive NRZ {
            __Expression { __String = ".RzNorm.Drive.Data + W0_nt1"; __Type = s; }
        }
      }
}


__TestProg my_test {
    __ParamCheck = 1;
    __AdapterBoard = PHXAdapterboard;
    __Flow = MainFlow_0;
    __BinMap = __BinMap {
        __Bin Pass = 1;
        __Bin Fail = 2;
    }
    __Mode = 0x00000000, 0x00000000, 0xc0000000;
    __DatalogObject[0] {
        __Method = UnisonDatalog;
        __Format = ASCII;
        __Mode = __Immediate;
        __Type = __Production;
        __SamplingSize = 1;
        __TestIDFilter = __Expression { __String = "#"; __Mode = Output; }
        __FileFrequency = __Expression { __String = "DlogFreq:Lot"; }
        __Attribute ASCIIDatalogInColumns = __False;
        __Attribute ASCIIOptimizeForUnscaledValues = __False;
        __Attribute ASCIIShortSummary = __False;
        __Attribute ASCIISummaryOnly = __False;
        __Attribute ASCIIWaferSublotSummary = __True;
        __Attribute AppendPinName = __True;
        __Attribute EnableDebugText = __False;
        __Attribute EnableScan2007 = __False;
        __Attribute EnableVerbose = __True;
        __Attribute EnhancedFunctionalChars = __False;
        __Attribute PerSiteSummary = __True;
        __Attribute UnitAutoscaling = __True;
    }
    __CollectTestSummaryInfo = __True;
    __FunctionalFails = 15;
    __CalMethod = __Expression { __String = "CalMethod:Standard"; }
    __IOStreamList[0] {
        __IOStreamType = DataViewIO;
        __IOStreamCode = 0x000019fb;
    }
    __IOStreamList[1] {
        __IOStreamType = DataViewIO;
        __IOStreamCode = 0x800019fb;
    }
    __LotTypeSummary = "Lot";
    __ReportSummary = "Final";
    __ShowAllExecTime = __False;
    __SearchPaths {
      "$CUSTOMER_DIR/unison/ltx/methods";
      "$CUSTOMER_DIR/unison/ltx/libraries";
      "$CUSTOMER_DIR/unison/site/methods";
      "$CUSTOMER_DIR/unison/site/libraries";
      "./";
    }
}

__Bin evDefaultBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Flow MainFlow_0 {
    OnStart = SubFlowInstance_0;
    OnReset = evDefaultReset;
    __LoopNotify = __False;
}
__SubFlow SubFlowInstance_0 {
    __Node FlowNode_14 {
        __XCoord = (165,199);
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = Pass;
    }
    __TestGroup funcTest_0 {
        __XCoord = (110,67);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __SpecPairs {
            TesterCal_specs = __Expression { __String = "TesterCal_specs.DMDxFixtureLengths"; __Type = INTEGER; }
        }
        __TestID = "1000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Mask[0] = mask;
            __Entry[0] = MixPatSetup_GX_MP_D96;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = LTXC::FuncTest;
                    ShowAdditionalArgs = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    TestPins = __Expression { __String = "PG_GX+PG_MP"; }
                    TestPatterns = __Expression { __String = "'Pattern_GX_MP_D96'"; }
                    TestMode = __Expression { __String = "FUNC_MODE_ENUM:SETUP_AND_EXECUTE"; }
                    ConnectSyncRefs = __Expression { __String = "SYNCREFS_CONNECT_ENUM:DEFAULT_NOCONNECT"; }
                    DisablePatternDatalog = __Expression { __String = "FALSE"; }
                    TestLimitSource = __Expression { __String = "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS"; }
                    ExpectedResult = __Expression { __String = "EXPECTED_RESULT:ER_PASS"; }
                    MinorID = __Expression { __String = "0"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
                __CharacterizationResults {
                    __Result[1] { __Name = "Fail Cycle Count"; __Enable = __False; }
                    __Result[2] { __Name = "Fail Pin Count"; __Enable = __False; }
                }
            }
        }
    }
    __Node FlowNode_17 {
        __XCoord = (79,199);
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = Fail;
    }
    __TestGroup FuncTest_All_0 {
        __XCoord = (296,77);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __SpecPairs {
            TesterCal_specs = __Expression { __String = "TesterCal_specs.DMDxFixtureLengths"; __Type = INTEGER; }
        }
        __TestID = "2000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Mask[0] = mask;
            __Entry[0] = MixPatSetup_GX_MP_D96_HSI;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = LTXC::FuncTest;
                    ShowAdditionalArgs = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    TestPins = __Expression { __String = "AllPins"; }
                    TestPatterns = __Expression { __String = "'Pattern_GX_MP_D96_HSI'"; }
                    TestMode = __Expression { __String = "FUNC_MODE_ENUM:SETUP_AND_EXECUTE"; }
                    ConnectSyncRefs = __Expression { __String = "SYNCREFS_CONNECT_ENUM:DEFAULT_NOCONNECT"; }
                    DisablePatternDatalog = __Expression { __String = "FALSE"; }
                    TestLimitSource = __Expression { __String = "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS"; }
                    ExpectedResult = __Expression { __String = "EXPECTED_RESULT:ER_PASS"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
        }
    }
    __StartNode = funcTest_0;
    __PortConnections {
        funcTest_0 __Port[0] = FuncTest_All_0;
        funcTest_0 __Port[1] = FlowNode_17;
        FuncTest_All_0 __Port[0] = FlowNode_14;
        FuncTest_All_0 __Port[1] = FlowNode_17;
    }
}
__Bin Pass {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin Fail {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin evResetBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__SubFlow evDefaultReset {
    __Node FlowNode_10 {
        __XCoord = (-1,-1);
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = evResetBin;
    }
    __StartNode = FlowNode_10;
}
__BinMap MyBins {
    __Bin Pass = 1;
    __Bin Fail = 2;
}

Unison:SyntaxRevision1709.1;

__PinType PinTypeDigital {
    __Type = DigitalPin;
}

__PinType PinTypeNull {
    __Type = NullPin;
}

__PinType Type_Power {
    __Type = VIPin;
}

__PinType PTVI {
    __Type = VIPin;
    Min {
        PinCurrent = __Expression { __String = "-20mA"; }
        PinVoltage = __Expression { __String = "-2V"; }
    }
    Max {
        PinCurrent = __Expression { __String = "20mA"; }
        PinVoltage = __Expression { __String = "2V"; }
    }
}

__PinType PTPOWER_ASYM {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-40mA"; }
        PinVoltage = __Expression { __String = "-1V"; }
    }
    Max {
        PinCurrent = __Expression { __String = "40mA"; }
        PinVoltage = __Expression { __String = "5V"; }
        LoadCapacitance = __Expression { __String = "100nF"; }
    }
}


__AdapterBoard AdapterBoard_NullPins {
    __Pin { __Name = M00D0; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = M00D1; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = M00D2; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = M00D3; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = M00D4; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = M00D5; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = M00D6; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = M00D7; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = M00D8; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = M00D9; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = M00CP; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = M00CN; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0004; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0005; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0006; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0007; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0008; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0009; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0010; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0011; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0012; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0013; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0014; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0015; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0004; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0005; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0006; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0007; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0008; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0009; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0010; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0011; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0012; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0013; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0014; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0015; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0016; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0017; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0018; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0019; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0020; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0021; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0022; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0023; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0024; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0025; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0026; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0027; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0028; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0029; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0030; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0031; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = GEN0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = GEN0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = GEN0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = GEN0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0004; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0005; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0006; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0007; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0008; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0009; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0010; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0011; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0012; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0013; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0014; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0015; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __MaxSite = 8;
    __SyncToConfig = __True;
}



__AdapterBoard AdapterBoard_8Sites_16GX {
    __Pin { __Name = M00D0; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = M00D1; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = M00D2; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = M00D3; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = M00D4; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = M00D5; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = M00D6; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = M00D7; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = M00D8; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = M00D9; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = M00CP; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = M00CN; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0004; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0005; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0006; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0007; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0008; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0009; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0010; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0011; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0012; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0013; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0014; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0015; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0004; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0005; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0006; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0007; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0008; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0009; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0010; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0011; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0012; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0013; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0014; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0015; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0016; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0017; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0018; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0019; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0020; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0021; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0022; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0023; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0024; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0025; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0026; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0027; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0028; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0029; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0030; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0031; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = GEN0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = GEN0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = GEN0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = GEN0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_0;  __SlotChannel[2] = @Slot0.DP_32; 
        __SlotChannel[3] = @Slot0.DP_64; __SlotChannel[4] = @Slot0.DP_96; 
        __SlotChannel[5] = @Slot1.DP_0;  __SlotChannel[6] = @Slot1.DP_32; 
        __SlotChannel[7] = @Slot1.DP_64; __SlotChannel[8] = @Slot1.DP_96; 
       }
    }
    __Pin { __Name = Gen0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_1;  __SlotChannel[2] = @Slot0.DP_33; 
        __SlotChannel[3] = @Slot0.DP_65; __SlotChannel[4] = @Slot0.DP_97; 
        __SlotChannel[5] = @Slot1.DP_1;  __SlotChannel[6] = @Slot1.DP_33; 
        __SlotChannel[7] = @Slot1.DP_65; __SlotChannel[8] = @Slot1.DP_97; 
       }
    }
    __Pin { __Name = Gen0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_2;  __SlotChannel[2] = @Slot0.DP_34; 
        __SlotChannel[3] = @Slot0.DP_66; __SlotChannel[4] = @Slot0.DP_98; 
        __SlotChannel[5] = @Slot1.DP_2;  __SlotChannel[6] = @Slot1.DP_34; 
        __SlotChannel[7] = @Slot1.DP_66; __SlotChannel[8] = @Slot1.DP_98; 
       }
    }
    __Pin { __Name = Gen0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_3;  __SlotChannel[2] = @Slot0.DP_35; 
        __SlotChannel[3] = @Slot0.DP_67; __SlotChannel[4] = @Slot0.DP_99; 
        __SlotChannel[5] = @Slot1.DP_3;  __SlotChannel[6] = @Slot1.DP_35; 
        __SlotChannel[7] = @Slot1.DP_67; __SlotChannel[8] = @Slot1.DP_99; 
       }
    }
    __Pin { __Name = Gen0004; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_4;  __SlotChannel[2] = @Slot0.DP_36; 
        __SlotChannel[3] = @Slot0.DP_68; __SlotChannel[4] = @Slot0.DP_100; 
        __SlotChannel[5] = @Slot1.DP_4;  __SlotChannel[6] = @Slot1.DP_36; 
        __SlotChannel[7] = @Slot1.DP_68; __SlotChannel[8] = @Slot1.DP_100; 
       }
    }
    __Pin { __Name = Gen0005; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_5;  __SlotChannel[2] = @Slot0.DP_37; 
        __SlotChannel[3] = @Slot0.DP_69; __SlotChannel[4] = @Slot0.DP_101; 
        __SlotChannel[5] = @Slot1.DP_5;  __SlotChannel[6] = @Slot1.DP_37; 
        __SlotChannel[7] = @Slot1.DP_69; __SlotChannel[8] = @Slot1.DP_101; 
       }
    }
    __Pin { __Name = Gen0006; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_6;  __SlotChannel[2] = @Slot0.DP_38; 
        __SlotChannel[3] = @Slot0.DP_70; __SlotChannel[4] = @Slot0.DP_102; 
        __SlotChannel[5] = @Slot1.DP_6;  __SlotChannel[6] = @Slot1.DP_38; 
        __SlotChannel[7] = @Slot1.DP_70; __SlotChannel[8] = @Slot1.DP_102; 
       }
    }
    __Pin { __Name = Gen0007; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_7;  __SlotChannel[2] = @Slot0.DP_39; 
        __SlotChannel[3] = @Slot0.DP_71; __SlotChannel[4] = @Slot0.DP_103; 
        __SlotChannel[5] = @Slot1.DP_7;  __SlotChannel[6] = @Slot1.DP_39; 
        __SlotChannel[7] = @Slot1.DP_71; __SlotChannel[8] = @Slot1.DP_103; 
       }
    }
    __Pin { __Name = Gen0008; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_8;  __SlotChannel[2] = @Slot0.DP_40; 
        __SlotChannel[3] = @Slot0.DP_72; __SlotChannel[4] = @Slot0.DP_104; 
        __SlotChannel[5] = @Slot1.DP_8;  __SlotChannel[6] = @Slot1.DP_40; 
        __SlotChannel[7] = @Slot1.DP_72; __SlotChannel[8] = @Slot1.DP_104; 
       }
    }
    __Pin { __Name = Gen0009; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_9;  __SlotChannel[2] = @Slot0.DP_41; 
        __SlotChannel[3] = @Slot0.DP_73; __SlotChannel[4] = @Slot0.DP_105; 
        __SlotChannel[5] = @Slot1.DP_9;  __SlotChannel[6] = @Slot1.DP_41; 
        __SlotChannel[7] = @Slot1.DP_73; __SlotChannel[8] = @Slot1.DP_105; 
       }
    }
    __Pin { __Name = Gen0010; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_10; __SlotChannel[2] = @Slot0.DP_42; 
        __SlotChannel[3] = @Slot0.DP_74; __SlotChannel[4] = @Slot0.DP_106; 
        __SlotChannel[5] = @Slot1.DP_10; __SlotChannel[6] = @Slot1.DP_42; 
        __SlotChannel[7] = @Slot1.DP_74; __SlotChannel[8] = @Slot1.DP_106; 
       }
    }
    __Pin { __Name = Gen0011; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_11; __SlotChannel[2] = @Slot0.DP_43; 
        __SlotChannel[3] = @Slot0.DP_75; __SlotChannel[4] = @Slot0.DP_107; 
        __SlotChannel[5] = @Slot1.DP_11; __SlotChannel[6] = @Slot1.DP_43; 
        __SlotChannel[7] = @Slot1.DP_75; __SlotChannel[8] = @Slot1.DP_107; 
       }
    }
    __Pin { __Name = Gen0012; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_12; __SlotChannel[2] = @Slot0.DP_44; 
        __SlotChannel[3] = @Slot0.DP_76; __SlotChannel[4] = @Slot0.DP_108; 
        __SlotChannel[5] = @Slot1.DP_12; __SlotChannel[6] = @Slot1.DP_44; 
        __SlotChannel[7] = @Slot1.DP_76; __SlotChannel[8] = @Slot1.DP_108; 
       }
    }
    __Pin { __Name = Gen0013; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_13; __SlotChannel[2] = @Slot0.DP_45; 
        __SlotChannel[3] = @Slot0.DP_77; __SlotChannel[4] = @Slot0.DP_109; 
        __SlotChannel[5] = @Slot1.DP_13; __SlotChannel[6] = @Slot1.DP_45; 
        __SlotChannel[7] = @Slot1.DP_77; __SlotChannel[8] = @Slot1.DP_109; 
       }
    }
    __Pin { __Name = Gen0014; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_14; __SlotChannel[2] = @Slot0.DP_46; 
        __SlotChannel[3] = @Slot0.DP_78; __SlotChannel[4] = @Slot0.DP_110; 
        __SlotChannel[5] = @Slot1.DP_14; __SlotChannel[6] = @Slot1.DP_46; 
        __SlotChannel[7] = @Slot1.DP_78; __SlotChannel[8] = @Slot1.DP_110; 
       }
    }
    __Pin { __Name = Gen0015; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_15; __SlotChannel[2] = @Slot0.DP_47; 
        __SlotChannel[3] = @Slot0.DP_79; __SlotChannel[4] = @Slot0.DP_111; 
        __SlotChannel[5] = @Slot1.DP_15; __SlotChannel[6] = @Slot1.DP_47; 
        __SlotChannel[7] = @Slot1.DP_79; __SlotChannel[8] = @Slot1.DP_111; 
       }
    }
    __Pin { __Name = HDVIPower; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = Type_Power; 
         __Connection[0] { __Instrument { "HDVI" }; 
         __SlotChannel[1] = Slot8.VI_1; __SlotChannel[2] = Slot8.VI_2; 
         __SlotChannel[3] = Slot8.VI_3; __SlotChannel[4] = Slot8.VI_4; 
         __SlotChannel[5] = Slot8.VI_5; __SlotChannel[6] = Slot8.VI_6; 
         __SlotChannel[7] = Slot8.VI_7; __SlotChannel[8] = Slot8.VI_8; 
        }
    }
    __Pin { __Name = DPSPower; __XCoord = (0,0); __Shape = 0; __PinType = PTPOWER_ASYM; 
        __Connection[0] { __Instrument { "DPS16" }; 
        __SlotChannel[1] = Slot10.VI_1; __SlotChannel[2] = Slot10.VI_2; 
        __SlotChannel[3] = Slot10.VI_3; __SlotChannel[4] = Slot10.VI_4; 
        __SlotChannel[5] = Slot10.VI_5; __SlotChannel[6] = Slot10.VI_6; 
        __SlotChannel[7] = Slot10.VI_7; __SlotChannel[8] = Slot10.VI_8; 
        }
    }
    __Pin { __Name = VISDCRef; __XCoord = (0,0); __Shape = 0; __PinType = PTVI; 
        __Connection[0] { __Instrument { "VIS16" }; 
        __SlotChannel[1] = Slot11.VI_1; __SlotChannel[2] = Slot11.VI_2;
        __SlotChannel[3] = Slot11.VI_3; __SlotChannel[4] = Slot11.VI_4;
        __SlotChannel[5] = Slot11.VI_5; __SlotChannel[6] = Slot11.VI_6;
        __SlotChannel[7] = Slot11.VI_7; __SlotChannel[8] = Slot11.VI_8; 
        }
    }
    __MaxSite = 8;
    __SyncToConfig = __True;
}

__AdapterBoard AdapterBoard_8Sites_16DP {

    __Pin { __Name = M00D0; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = M00D1; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = M00D2; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = M00D3; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = M00D4; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = M00D5; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = M00D6; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = M00D7; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = M00D8; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = M00D9; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = M00CP; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = M00CN; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0004; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0005; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0006; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0007; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0008; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0009; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0010; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0011; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0012; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0013; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0014; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0015; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0004; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0005; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0006; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0007; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0008; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0009; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0010; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0011; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0012; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0013; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0014; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0015; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0016; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0017; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0018; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0019; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0020; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0021; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0022; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0023; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0024; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0025; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0026; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0027; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0028; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0029; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0030; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = G0031; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = GEN0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = GEN0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = GEN0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = GEN0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" }; 
        __SlotChannel[1] = @Slot0.DP_0;  __SlotChannel[2] = @Slot0.DP_16; 
        __SlotChannel[3] = @Slot0.DP_32; __SlotChannel[4] = @Slot0.DP_48; 
        __SlotChannel[5] = @Slot1.DP_0;  __SlotChannel[6] = @Slot1.DP_16; 
        __SlotChannel[7] = @Slot1.DP_32; __SlotChannel[8] = @Slot1.DP_48; 
        }
    }
    __Pin { __Name = Gen0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" }; 
        __SlotChannel[1] = @Slot0.DP_1;  __SlotChannel[2] = @Slot0.DP_17; 
        __SlotChannel[3] = @Slot0.DP_33; __SlotChannel[4] = @Slot0.DP_49; 
        __SlotChannel[5] = @Slot1.DP_1;  __SlotChannel[6] = @Slot1.DP_17; 
        __SlotChannel[7] = @Slot1.DP_33; __SlotChannel[8] = @Slot1.DP_49; 
        }
    }
    __Pin { __Name = Gen0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_2;  __SlotChannel[2] = @Slot0.DP_18; 
        __SlotChannel[3] = @Slot0.DP_34; __SlotChannel[4] = @Slot0.DP_50; 
        __SlotChannel[5] = @Slot1.DP_2;  __SlotChannel[6] = @Slot1.DP_18; 
        __SlotChannel[7] = @Slot1.DP_34; __SlotChannel[8] = @Slot1.DP_50; 
        }
    }
    __Pin { __Name = Gen0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_3;  __SlotChannel[2] = @Slot0.DP_19; 
        __SlotChannel[3] = @Slot0.DP_35; __SlotChannel[4] = @Slot0.DP_51; 
        __SlotChannel[5] = @Slot1.DP_3;  __SlotChannel[6] = @Slot1.DP_19; 
        __SlotChannel[7] = @Slot1.DP_35; __SlotChannel[8] = @Slot1.DP_51; 
        }
    }
    __Pin { __Name = Gen0004; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_4; __SlotChannel[2] = @Slot0.DP_20; 
        __SlotChannel[3] = @Slot0.DP_36; __SlotChannel[4] = @Slot0.DP_52; 
        __SlotChannel[5] = @Slot1.DP_4; __SlotChannel[6] = @Slot1.DP_20; 
        __SlotChannel[7] = @Slot1.DP_36; __SlotChannel[8] = @Slot1.DP_52; 
        }
    }
    __Pin { __Name = Gen0005; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_5;  __SlotChannel[2] = @Slot0.DP_21; 
        __SlotChannel[3] = @Slot0.DP_37; __SlotChannel[4] = @Slot0.DP_53; 
        __SlotChannel[5] = @Slot1.DP_5;  __SlotChannel[6] = @Slot1.DP_21; 
        __SlotChannel[7] = @Slot1.DP_37; __SlotChannel[8] = @Slot1.DP_53; 
        }
    }
    __Pin { __Name = Gen0006; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_6;  __SlotChannel[2] = @Slot0.DP_22; 
        __SlotChannel[3] = @Slot0.DP_38; __SlotChannel[4] = @Slot0.DP_54; 
        __SlotChannel[5] = @Slot1.DP_6;  __SlotChannel[6] = @Slot1.DP_22; 
        __SlotChannel[7] = @Slot1.DP_38; __SlotChannel[8] = @Slot1.DP_54; 
        }
    }
    __Pin { __Name = Gen0007; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_7;  __SlotChannel[2] = @Slot0.DP_23; 
        __SlotChannel[3] = @Slot0.DP_39; __SlotChannel[4] = @Slot0.DP_55; 
        __SlotChannel[5] = @Slot1.DP_7;  __SlotChannel[6] = @Slot1.DP_23; 
        __SlotChannel[7] = @Slot1.DP_39; __SlotChannel[8] = @Slot1.DP_55; 
        }
    }
    __Pin { __Name = Gen0008; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_8;  __SlotChannel[2] = @Slot0.DP_24; 
        __SlotChannel[3] = @Slot0.DP_40; __SlotChannel[4] = @Slot0.DP_56; 
        __SlotChannel[5] = @Slot1.DP_8;  __SlotChannel[6] = @Slot1.DP_24; 
        __SlotChannel[7] = @Slot1.DP_40; __SlotChannel[8] = @Slot1.DP_56; 
        }
    }
    __Pin { __Name = Gen0009; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_9;  __SlotChannel[2] = @Slot0.DP_25; 
        __SlotChannel[3] = @Slot0.DP_41; __SlotChannel[4] = @Slot0.DP_57; 
        __SlotChannel[5] = @Slot1.DP_9;  __SlotChannel[6] = @Slot1.DP_25; 
        __SlotChannel[7] = @Slot1.DP_41; __SlotChannel[8] = @Slot1.DP_57; 
        }
    }
    __Pin { __Name = Gen0010; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_10; __SlotChannel[2] = @Slot0.DP_26; 
        __SlotChannel[3] = @Slot0.DP_42; __SlotChannel[4] = @Slot0.DP_58; 
        __SlotChannel[5] = @Slot1.DP_10; __SlotChannel[6] = @Slot1.DP_26; 
        __SlotChannel[7] = @Slot1.DP_42; __SlotChannel[8] = @Slot1.DP_58; 
       }
    }
    __Pin { __Name = Gen0011; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_11; __SlotChannel[2] = @Slot0.DP_27; 
        __SlotChannel[3] = @Slot0.DP_43; __SlotChannel[4] = @Slot0.DP_59; 
        __SlotChannel[5] = @Slot1.DP_11; __SlotChannel[6] = @Slot1.DP_27; 
        __SlotChannel[7] = @Slot1.DP_43; __SlotChannel[8] = @Slot1.DP_59; 
        }
    }
    __Pin { __Name = Gen0012; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_12; __SlotChannel[2] = @Slot0.DP_28; 
        __SlotChannel[3] = @Slot0.DP_44; __SlotChannel[4] = @Slot0.DP_60; 
        __SlotChannel[5] = @Slot1.DP_12; __SlotChannel[6] = @Slot1.DP_28; 
        __SlotChannel[7] = @Slot1.DP_44; __SlotChannel[8] = @Slot1.DP_60; 
        }
    }
    __Pin { __Name = Gen0013; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_13; __SlotChannel[2] = @Slot0.DP_29; 
        __SlotChannel[3] = @Slot0.DP_45; __SlotChannel[4] = @Slot0.DP_61; 
        __SlotChannel[5] = @Slot1.DP_13; __SlotChannel[6] = @Slot1.DP_29; 
        __SlotChannel[7] = @Slot1.DP_45; __SlotChannel[8] = @Slot1.DP_61; 
        }
    }
    __Pin { __Name = Gen0014; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_14; __SlotChannel[2] = @Slot0.DP_30; 
        __SlotChannel[3] = @Slot0.DP_46; __SlotChannel[4] = @Slot0.DP_62; 
        __SlotChannel[5] = @Slot1.DP_14; __SlotChannel[6] = @Slot1.DP_30; 
        __SlotChannel[7] = @Slot1.DP_46; __SlotChannel[8] = @Slot1.DP_62; 
        }
    }
    __Pin { __Name = Gen0015; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_15; __SlotChannel[2] = @Slot0.DP_31; 
        __SlotChannel[3] = @Slot0.DP_47; __SlotChannel[4] = @Slot0.DP_63; 
        __SlotChannel[5] = @Slot1.DP_15; __SlotChannel[6] = @Slot1.DP_31; 
        __SlotChannel[7] = @Slot1.DP_47; __SlotChannel[8] = @Slot1.DP_63; 
        }
    }

    __Pin { __Name = HDVIPower; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = Type_Power; 
        __Connection[0] { __Instrument { "HDVI" }; 
        __SlotChannel[1] = Slot8.VI_1; __SlotChannel[2] = Slot8.VI_2; 
        __SlotChannel[3] = Slot8.VI_3; __SlotChannel[4] = Slot8.VI_4; 
        __SlotChannel[5] = Slot8.VI_5; __SlotChannel[6] = Slot8.VI_6; 
        __SlotChannel[7] = Slot8.VI_7; __SlotChannel[8] = Slot8.VI_8; 
        }
    }

    __Pin { __Name = DPSPower; __XCoord = (0,0); __Shape = 0; __PinType = PTPOWER_ASYM; 
        __Connection[0] { __Instrument { "DPS16" }; 
        __SlotChannel[1] = Slot10.VI_1; __SlotChannel[2] = Slot10.VI_2; 
        __SlotChannel[3] = Slot10.VI_3; __SlotChannel[4] = Slot10.VI_4; 
        __SlotChannel[5] = Slot10.VI_5; __SlotChannel[6] = Slot10.VI_6; 
        __SlotChannel[7] = Slot10.VI_7; __SlotChannel[8] = Slot10.VI_8; 
        }
    }

    __Pin { __Name = VISDCRef; __XCoord = (0,0); __Shape = 0; __PinType = PTVI; 
        __Connection[0] { __Instrument { "VIS16" }; 
        __SlotChannel[1] = Slot11.VI_1; __SlotChannel[2] = Slot11.VI_2;
        __SlotChannel[3] = Slot11.VI_3; __SlotChannel[4] = Slot11.VI_4;
        __SlotChannel[5] = Slot11.VI_5; __SlotChannel[6] = Slot11.VI_6;
        __SlotChannel[7] = Slot11.VI_7; __SlotChannel[8] = Slot11.VI_8; 
        }
    }
    __MaxSite = 8;
    __SyncToConfig = __True;
}




__AdapterBoard AdapterBoard_8Sites {
    __Pin { __Name = M00D0; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" }; 
        __SlotChannel[1] = @Slot0.DP_0_D0; __SlotChannel[2] = @Slot0.DP_2_D0; 
        __SlotChannel[3] = @Slot0.DP_1_D0; __SlotChannel[4] = @Slot0.DP_3_D0;
        __SlotChannel[5] = @Slot1.DP_0_D0; __SlotChannel[6] = @Slot1.DP_2_D0; 
        __SlotChannel[7] = @Slot1.DP_1_D0; __SlotChannel[8] = @Slot1.DP_3_D0;
       }
    }
    __Pin { __Name = M00D1; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D1; __SlotChannel[2] = @Slot0.DP_2_D1; 
        __SlotChannel[3] = @Slot0.DP_1_D1; __SlotChannel[4] = @Slot0.DP_3_D1; 
        __SlotChannel[5] = @Slot1.DP_0_D1; __SlotChannel[6] = @Slot1.DP_2_D1; 
        __SlotChannel[7] = @Slot1.DP_1_D1; __SlotChannel[8] = @Slot1.DP_3_D1; 
       }
    }
    __Pin { __Name = M00D2; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D2; __SlotChannel[2] = @Slot0.DP_2_D2; 
        __SlotChannel[3] = @Slot0.DP_1_D2; __SlotChannel[4] = @Slot0.DP_3_D2; 
        __SlotChannel[5] = @Slot1.DP_0_D2; __SlotChannel[6] = @Slot1.DP_2_D2; 
        __SlotChannel[7] = @Slot1.DP_1_D2; __SlotChannel[8] = @Slot1.DP_3_D2; 
       }
    }
    __Pin { __Name = M00D3; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D3; __SlotChannel[2] = @Slot0.DP_2_D3; 
        __SlotChannel[3] = @Slot0.DP_1_D3; __SlotChannel[4] = @Slot0.DP_3_D3; 
        __SlotChannel[5] = @Slot1.DP_0_D3; __SlotChannel[6] = @Slot1.DP_2_D3; 
        __SlotChannel[7] = @Slot1.DP_1_D3; __SlotChannel[8] = @Slot1.DP_3_D3; 
       }
    }
    __Pin { __Name = M00D4; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D4; __SlotChannel[2] = @Slot0.DP_2_D4; 
        __SlotChannel[3] = @Slot0.DP_1_D4; __SlotChannel[4] = @Slot0.DP_3_D4; 
        __SlotChannel[5] = @Slot1.DP_0_D4; __SlotChannel[6] = @Slot1.DP_2_D4; 
        __SlotChannel[7] = @Slot1.DP_1_D4; __SlotChannel[8] = @Slot1.DP_3_D4; 
       }
    }
    __Pin { __Name = M00D5; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D5; __SlotChannel[2] = @Slot0.DP_2_D5; 
        __SlotChannel[3] = @Slot0.DP_1_D5; __SlotChannel[4] = @Slot0.DP_3_D5; 
        __SlotChannel[5] = @Slot1.DP_0_D5; __SlotChannel[6] = @Slot1.DP_2_D5; 
        __SlotChannel[7] = @Slot1.DP_1_D5; __SlotChannel[8] = @Slot1.DP_3_D5; 
       }
    }
    __Pin { __Name = M00D6; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D6; __SlotChannel[2] = @Slot0.DP_2_D6; 
        __SlotChannel[3] = @Slot0.DP_1_D6; __SlotChannel[4] = @Slot0.DP_3_D6; 
        __SlotChannel[5] = @Slot1.DP_0_D6; __SlotChannel[6] = @Slot1.DP_2_D6; 
        __SlotChannel[7] = @Slot1.DP_1_D6; __SlotChannel[8] = @Slot1.DP_3_D6; 
       }
    }
    __Pin { __Name = M00D7; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D7; __SlotChannel[2] = @Slot0.DP_2_D7; 
        __SlotChannel[3] = @Slot0.DP_1_D7; __SlotChannel[4] = @Slot0.DP_3_D7; 
        __SlotChannel[5] = @Slot1.DP_0_D7; __SlotChannel[6] = @Slot1.DP_2_D7; 
        __SlotChannel[7] = @Slot1.DP_1_D7; __SlotChannel[8] = @Slot1.DP_3_D7; 
       }
    }
    __Pin { __Name = M00D8; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D8; __SlotChannel[2] = @Slot0.DP_2_D8; 
        __SlotChannel[3] = @Slot0.DP_1_D8; __SlotChannel[4] = @Slot0.DP_3_D8; 
        __SlotChannel[5] = @Slot1.DP_0_D8; __SlotChannel[6] = @Slot1.DP_2_D8; 
        __SlotChannel[7] = @Slot1.DP_1_D8; __SlotChannel[8] = @Slot1.DP_3_D8; 
       }
    }
    __Pin { __Name = M00D9; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D9; __SlotChannel[2] = @Slot0.DP_2_D9; 
        __SlotChannel[3] = @Slot0.DP_1_D9; __SlotChannel[4] = @Slot0.DP_3_D9; 
        __SlotChannel[5] = @Slot1.DP_0_D9; __SlotChannel[6] = @Slot1.DP_2_D9; 
        __SlotChannel[7] = @Slot1.DP_1_D9; __SlotChannel[8] = @Slot1.DP_3_D9; 
       }
    }
    __Pin { __Name = M00CP; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_CP; __SlotChannel[2] = @Slot0.DP_2_CP; 
        __SlotChannel[3] = @Slot0.DP_1_CP; __SlotChannel[4] = @Slot0.DP_3_CP; 
        __SlotChannel[5] = @Slot1.DP_0_CP; __SlotChannel[6] = @Slot1.DP_2_CP; 
        __SlotChannel[7] = @Slot1.DP_1_CP; __SlotChannel[8] = @Slot1.DP_3_CP; 
       }
    }
    __Pin { __Name = M00CN; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_CN; __SlotChannel[2] = @Slot0.DP_2_CN; 
        __SlotChannel[3] = @Slot0.DP_1_CN; __SlotChannel[4] = @Slot0.DP_3_CN; 
        __SlotChannel[5] = @Slot1.DP_0_CN; __SlotChannel[6] = @Slot1.DP_2_CN; 
        __SlotChannel[7] = @Slot1.DP_1_CN; __SlotChannel[8] = @Slot1.DP_3_CN; 
       }
    }
    __Pin { __Name = D0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" }; 
       __SlotChannel[1] = @Slot0.DP_0;  __SlotChannel[2] = @Slot0.DP_16; 
       __SlotChannel[3] = @Slot0.DP_32; __SlotChannel[4] = @Slot0.DP_48; 
       __SlotChannel[5] = @Slot1.DP_0;  __SlotChannel[6] = @Slot1.DP_16; 
       __SlotChannel[7] = @Slot1.DP_32; __SlotChannel[8] = @Slot1.DP_48; 
       }
    }
    __Pin { __Name = D0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" }; 
       __SlotChannel[1] = @Slot0.DP_1;  __SlotChannel[2] = @Slot0.DP_17; 
       __SlotChannel[3] = @Slot0.DP_33; __SlotChannel[4] = @Slot0.DP_49; 
       __SlotChannel[5] = @Slot1.DP_1;  __SlotChannel[6] = @Slot1.DP_17; 
       __SlotChannel[7] = @Slot1.DP_33; __SlotChannel[8] = @Slot1.DP_49; 
       }
    }
    __Pin { __Name = D0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_2;  __SlotChannel[2] = @Slot0.DP_18; 
        __SlotChannel[3] = @Slot0.DP_34; __SlotChannel[4] = @Slot0.DP_50; 
        __SlotChannel[5] = @Slot1.DP_2;  __SlotChannel[6] = @Slot1.DP_18; 
        __SlotChannel[7] = @Slot1.DP_34; __SlotChannel[8] = @Slot1.DP_50; 
       }
    }
    __Pin { __Name = D0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_3;  __SlotChannel[2] = @Slot0.DP_19; 
        __SlotChannel[3] = @Slot0.DP_35; __SlotChannel[4] = @Slot0.DP_51; 
        __SlotChannel[5] = @Slot1.DP_3;  __SlotChannel[6] = @Slot1.DP_19; 
        __SlotChannel[7] = @Slot1.DP_35; __SlotChannel[8] = @Slot1.DP_51; 
       }
    }
    __Pin { __Name = D0004; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_4; __SlotChannel[2] = @Slot0.DP_20; 
        __SlotChannel[3] = @Slot0.DP_36; __SlotChannel[4] = @Slot0.DP_52; 
        __SlotChannel[5] = @Slot1.DP_4; __SlotChannel[6] = @Slot1.DP_20; 
        __SlotChannel[7] = @Slot1.DP_36; __SlotChannel[8] = @Slot1.DP_52; 
       }
    }
    __Pin { __Name = D0005; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_5;  __SlotChannel[2] = @Slot0.DP_21; 
        __SlotChannel[3] = @Slot0.DP_37; __SlotChannel[4] = @Slot0.DP_53; 
        __SlotChannel[5] = @Slot1.DP_5;  __SlotChannel[6] = @Slot1.DP_21; 
        __SlotChannel[7] = @Slot1.DP_37; __SlotChannel[8] = @Slot1.DP_53; 
       }
    }
    __Pin { __Name = D0006; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_6;  __SlotChannel[2] = @Slot0.DP_22; 
        __SlotChannel[3] = @Slot0.DP_38; __SlotChannel[4] = @Slot0.DP_54; 
        __SlotChannel[5] = @Slot1.DP_6;  __SlotChannel[6] = @Slot1.DP_22; 
        __SlotChannel[7] = @Slot1.DP_38; __SlotChannel[8] = @Slot1.DP_54; 
       }
    }
    __Pin { __Name = D0007; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_7;  __SlotChannel[2] = @Slot0.DP_23; 
        __SlotChannel[3] = @Slot0.DP_39; __SlotChannel[4] = @Slot0.DP_55; 
        __SlotChannel[5] = @Slot1.DP_7;  __SlotChannel[6] = @Slot1.DP_23; 
        __SlotChannel[7] = @Slot1.DP_39; __SlotChannel[8] = @Slot1.DP_55; 
       }
    }
    __Pin { __Name = D0008; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_8;  __SlotChannel[2] = @Slot0.DP_24; 
        __SlotChannel[3] = @Slot0.DP_40; __SlotChannel[4] = @Slot0.DP_56; 
        __SlotChannel[5] = @Slot1.DP_8;  __SlotChannel[6] = @Slot1.DP_24; 
        __SlotChannel[7] = @Slot1.DP_40; __SlotChannel[8] = @Slot1.DP_56; 
       }
    }
    __Pin { __Name = D0009; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_9;  __SlotChannel[2] = @Slot0.DP_25; 
        __SlotChannel[3] = @Slot0.DP_41; __SlotChannel[4] = @Slot0.DP_57; 
        __SlotChannel[5] = @Slot1.DP_9;  __SlotChannel[6] = @Slot1.DP_25; 
        __SlotChannel[7] = @Slot1.DP_41; __SlotChannel[8] = @Slot1.DP_57; 
       }
    }
    __Pin { __Name = D0010; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_10; __SlotChannel[2] = @Slot0.DP_26; 
        __SlotChannel[3] = @Slot0.DP_42; __SlotChannel[4] = @Slot0.DP_58; 
        __SlotChannel[5] = @Slot1.DP_10; __SlotChannel[6] = @Slot1.DP_26; 
        __SlotChannel[7] = @Slot1.DP_42; __SlotChannel[8] = @Slot1.DP_58; 
       }
    }
    __Pin { __Name = D0011; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_11; __SlotChannel[2] = @Slot0.DP_27; 
        __SlotChannel[3] = @Slot0.DP_43; __SlotChannel[4] = @Slot0.DP_59; 
        __SlotChannel[5] = @Slot1.DP_11; __SlotChannel[6] = @Slot1.DP_27; 
        __SlotChannel[7] = @Slot1.DP_43; __SlotChannel[8] = @Slot1.DP_59; 
       }
    }
    __Pin { __Name = D0012; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_12; __SlotChannel[2] = @Slot0.DP_28; 
        __SlotChannel[3] = @Slot0.DP_44; __SlotChannel[4] = @Slot0.DP_60; 
        __SlotChannel[5] = @Slot1.DP_12; __SlotChannel[6] = @Slot1.DP_28; 
        __SlotChannel[7] = @Slot1.DP_44; __SlotChannel[8] = @Slot1.DP_60; 
       }
    }
    __Pin { __Name = D0013; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_13; __SlotChannel[2] = @Slot0.DP_29; 
        __SlotChannel[3] = @Slot0.DP_45; __SlotChannel[4] = @Slot0.DP_61; 
        __SlotChannel[5] = @Slot1.DP_13; __SlotChannel[6] = @Slot1.DP_29; 
        __SlotChannel[7] = @Slot1.DP_45; __SlotChannel[8] = @Slot1.DP_61; 
       }
    }
    __Pin { __Name = D0014; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_14; __SlotChannel[2] = @Slot0.DP_30; 
        __SlotChannel[3] = @Slot0.DP_46; __SlotChannel[4] = @Slot0.DP_62; 
        __SlotChannel[5] = @Slot1.DP_14; __SlotChannel[6] = @Slot1.DP_30; 
        __SlotChannel[7] = @Slot1.DP_46; __SlotChannel[8] = @Slot1.DP_62; 
       }
    }
    __Pin { __Name = D0015; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_15; __SlotChannel[2] = @Slot0.DP_31; 
        __SlotChannel[3] = @Slot0.DP_47; __SlotChannel[4] = @Slot0.DP_63; 
        __SlotChannel[5] = @Slot1.DP_15; __SlotChannel[6] = @Slot1.DP_31; 
        __SlotChannel[7] = @Slot1.DP_47; __SlotChannel[8] = @Slot1.DP_63; 
       }
    }
    __Pin { __Name = G0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_0;  __SlotChannel[2] = @Slot0.DP_32; 
        __SlotChannel[3] = @Slot0.DP_64; __SlotChannel[4] = @Slot0.DP_96; 
        __SlotChannel[5] = @Slot1.DP_0;  __SlotChannel[6] = @Slot1.DP_32; 
        __SlotChannel[7] = @Slot1.DP_64; __SlotChannel[8] = @Slot1.DP_96; 
       }
    }
    __Pin { __Name = G0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_1;  __SlotChannel[2] = @Slot0.DP_33; 
        __SlotChannel[3] = @Slot0.DP_65; __SlotChannel[4] = @Slot0.DP_97; 
        __SlotChannel[5] = @Slot1.DP_1;  __SlotChannel[6] = @Slot1.DP_33; 
        __SlotChannel[7] = @Slot1.DP_65; __SlotChannel[8] = @Slot1.DP_97; 
       }
    }
    __Pin { __Name = G0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_2;  __SlotChannel[2] = @Slot0.DP_34; 
        __SlotChannel[3] = @Slot0.DP_66; __SlotChannel[4] = @Slot0.DP_98; 
        __SlotChannel[5] = @Slot1.DP_2;  __SlotChannel[6] = @Slot1.DP_34; 
        __SlotChannel[7] = @Slot1.DP_66; __SlotChannel[8] = @Slot1.DP_98; 
       }
    }
    __Pin { __Name = G0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_3;  __SlotChannel[2] = @Slot0.DP_35; 
        __SlotChannel[3] = @Slot0.DP_67; __SlotChannel[4] = @Slot0.DP_99; 
        __SlotChannel[5] = @Slot1.DP_3;  __SlotChannel[6] = @Slot1.DP_35; 
        __SlotChannel[7] = @Slot1.DP_67; __SlotChannel[8] = @Slot1.DP_99; 
       }
    }
    __Pin { __Name = G0004; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_4;  __SlotChannel[2] = @Slot0.DP_36; 
        __SlotChannel[3] = @Slot0.DP_68; __SlotChannel[4] = @Slot0.DP_100; 
        __SlotChannel[5] = @Slot1.DP_4;  __SlotChannel[6] = @Slot1.DP_36; 
        __SlotChannel[7] = @Slot1.DP_68; __SlotChannel[8] = @Slot1.DP_100; 
       }
    }
    __Pin { __Name = G0005; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_5;  __SlotChannel[2] = @Slot0.DP_37; 
        __SlotChannel[3] = @Slot0.DP_69; __SlotChannel[4] = @Slot0.DP_101; 
        __SlotChannel[5] = @Slot1.DP_5;  __SlotChannel[6] = @Slot1.DP_37; 
        __SlotChannel[7] = @Slot1.DP_69; __SlotChannel[8] = @Slot1.DP_101; 
       }
    }
    __Pin { __Name = G0006; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_6;  __SlotChannel[2] = @Slot0.DP_38; 
        __SlotChannel[3] = @Slot0.DP_70; __SlotChannel[4] = @Slot0.DP_102; 
        __SlotChannel[5] = @Slot1.DP_6;  __SlotChannel[6] = @Slot1.DP_38; 
        __SlotChannel[7] = @Slot1.DP_70; __SlotChannel[8] = @Slot1.DP_102; 
       }
    }
    __Pin { __Name = G0007; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_7;  __SlotChannel[2] = @Slot0.DP_39; 
        __SlotChannel[3] = @Slot0.DP_71; __SlotChannel[4] = @Slot0.DP_103; 
        __SlotChannel[5] = @Slot1.DP_7;  __SlotChannel[6] = @Slot1.DP_39; 
        __SlotChannel[7] = @Slot1.DP_71; __SlotChannel[8] = @Slot1.DP_103; 
       }
    }
    __Pin { __Name = G0008; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_8;  __SlotChannel[2] = @Slot0.DP_40; 
        __SlotChannel[3] = @Slot0.DP_72; __SlotChannel[4] = @Slot0.DP_104; 
        __SlotChannel[5] = @Slot1.DP_8;  __SlotChannel[6] = @Slot1.DP_40; 
        __SlotChannel[7] = @Slot1.DP_72; __SlotChannel[8] = @Slot1.DP_104; 
       }
    }
    __Pin { __Name = G0009; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_9;  __SlotChannel[2] = @Slot0.DP_41; 
        __SlotChannel[3] = @Slot0.DP_73; __SlotChannel[4] = @Slot0.DP_105; 
        __SlotChannel[5] = @Slot1.DP_9;  __SlotChannel[6] = @Slot1.DP_41; 
        __SlotChannel[7] = @Slot1.DP_73; __SlotChannel[8] = @Slot1.DP_105; 
       }
    }
    __Pin { __Name = G0010; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_10; __SlotChannel[2] = @Slot0.DP_42; 
        __SlotChannel[3] = @Slot0.DP_74; __SlotChannel[4] = @Slot0.DP_106; 
        __SlotChannel[5] = @Slot1.DP_10; __SlotChannel[6] = @Slot1.DP_42; 
        __SlotChannel[7] = @Slot1.DP_74; __SlotChannel[8] = @Slot1.DP_106; 
       }
    }
    __Pin { __Name = G0011; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_11; __SlotChannel[2] = @Slot0.DP_43; 
        __SlotChannel[3] = @Slot0.DP_75; __SlotChannel[4] = @Slot0.DP_107; 
        __SlotChannel[5] = @Slot1.DP_11; __SlotChannel[6] = @Slot1.DP_43; 
        __SlotChannel[7] = @Slot1.DP_75; __SlotChannel[8] = @Slot1.DP_107; 
       }
    }
    __Pin { __Name = G0012; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_12; __SlotChannel[2] = @Slot0.DP_44; 
        __SlotChannel[3] = @Slot0.DP_76; __SlotChannel[4] = @Slot0.DP_108; 
        __SlotChannel[5] = @Slot1.DP_12; __SlotChannel[6] = @Slot1.DP_44; 
        __SlotChannel[7] = @Slot1.DP_76; __SlotChannel[8] = @Slot1.DP_108; 
       }
    }
    __Pin { __Name = G0013; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_13; __SlotChannel[2] = @Slot0.DP_45; 
        __SlotChannel[3] = @Slot0.DP_77; __SlotChannel[4] = @Slot0.DP_109; 
        __SlotChannel[5] = @Slot1.DP_13; __SlotChannel[6] = @Slot1.DP_45; 
        __SlotChannel[7] = @Slot1.DP_77; __SlotChannel[8] = @Slot1.DP_109; 
       }
    }
    __Pin { __Name = G0014; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_14; __SlotChannel[2] = @Slot0.DP_46; 
        __SlotChannel[3] = @Slot0.DP_78; __SlotChannel[4] = @Slot0.DP_110; 
        __SlotChannel[5] = @Slot1.DP_14; __SlotChannel[6] = @Slot1.DP_46; 
        __SlotChannel[7] = @Slot1.DP_78; __SlotChannel[8] = @Slot1.DP_110; 
       }
    }
    __Pin { __Name = G0015; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_15; __SlotChannel[2] = @Slot0.DP_47; 
        __SlotChannel[3] = @Slot0.DP_79; __SlotChannel[4] = @Slot0.DP_111; 
        __SlotChannel[5] = @Slot1.DP_15; __SlotChannel[6] = @Slot1.DP_47; 
        __SlotChannel[7] = @Slot1.DP_79; __SlotChannel[8] = @Slot1.DP_111; 
       }
    }
    __Pin { __Name = G0016; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_16; __SlotChannel[2] = @Slot0.DP_48; 
        __SlotChannel[3] = @Slot0.DP_80; __SlotChannel[4] = @Slot0.DP_112; 
        __SlotChannel[5] = @Slot1.DP_16; __SlotChannel[6] = @Slot1.DP_48; 
        __SlotChannel[7] = @Slot1.DP_80; __SlotChannel[8] = @Slot1.DP_112; 
       }
    }
    __Pin { __Name = G0017; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_17; __SlotChannel[2] = @Slot0.DP_49; 
        __SlotChannel[3] = @Slot0.DP_81; __SlotChannel[4] = @Slot0.DP_113; 
        __SlotChannel[5] = @Slot1.DP_17; __SlotChannel[6] = @Slot1.DP_49; 
        __SlotChannel[7] = @Slot1.DP_81; __SlotChannel[8] = @Slot1.DP_113; 
       }
    }
    __Pin { __Name = G0018; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_18; __SlotChannel[2] = @Slot0.DP_50; 
        __SlotChannel[3] = @Slot0.DP_82; __SlotChannel[4] = @Slot0.DP_114; 
        __SlotChannel[5] = @Slot1.DP_18; __SlotChannel[6] = @Slot1.DP_50; 
        __SlotChannel[7] = @Slot1.DP_82; __SlotChannel[8] = @Slot1.DP_114; 
       }
    }
    __Pin { __Name = G0019; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_19; __SlotChannel[2] = @Slot0.DP_51; 
        __SlotChannel[3] = @Slot0.DP_83; __SlotChannel[4] = @Slot0.DP_115; 
        __SlotChannel[5] = @Slot1.DP_19; __SlotChannel[6] = @Slot1.DP_51; 
        __SlotChannel[7] = @Slot1.DP_83; __SlotChannel[8] = @Slot1.DP_115; 
       }
    }
    __Pin { __Name = G0020; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_20; __SlotChannel[2] = @Slot0.DP_52; 
        __SlotChannel[3] = @Slot0.DP_84; __SlotChannel[4] = @Slot0.DP_116; 
        __SlotChannel[5] = @Slot1.DP_20; __SlotChannel[6] = @Slot1.DP_52; 
        __SlotChannel[7] = @Slot1.DP_84; __SlotChannel[8] = @Slot1.DP_116; 
       }
    }
    __Pin { __Name = G0021; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_21; __SlotChannel[2] = @Slot0.DP_53; 
        __SlotChannel[3] = @Slot0.DP_85; __SlotChannel[4] = @Slot0.DP_117; 
        __SlotChannel[5] = @Slot1.DP_21; __SlotChannel[6] = @Slot1.DP_53; 
        __SlotChannel[7] = @Slot1.DP_85; __SlotChannel[8] = @Slot1.DP_117; 
       }
    }
    __Pin { __Name = G0022; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_22; __SlotChannel[2] = @Slot0.DP_54; 
        __SlotChannel[3] = @Slot0.DP_86; __SlotChannel[4] = @Slot0.DP_118; 
        __SlotChannel[5] = @Slot1.DP_22; __SlotChannel[6] = @Slot1.DP_54; 
        __SlotChannel[7] = @Slot1.DP_86; __SlotChannel[8] = @Slot1.DP_118; 
       }
    }
    __Pin { __Name = G0023; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_23; __SlotChannel[2] = @Slot0.DP_55; 
        __SlotChannel[3] = @Slot0.DP_87; __SlotChannel[4] = @Slot0.DP_119; 
        __SlotChannel[5] = @Slot1.DP_23; __SlotChannel[6] = @Slot1.DP_55; 
        __SlotChannel[7] = @Slot1.DP_87; __SlotChannel[8] = @Slot1.DP_119; 
       }
    }
    __Pin { __Name = G0024; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_24; __SlotChannel[2] = @Slot0.DP_56; 
        __SlotChannel[3] = @Slot0.DP_88; __SlotChannel[4] = @Slot0.DP_120; 
        __SlotChannel[5] = @Slot1.DP_24; __SlotChannel[6] = @Slot1.DP_56; 
        __SlotChannel[7] = @Slot1.DP_88; __SlotChannel[8] = @Slot1.DP_120; 
       }
    }
    __Pin { __Name = G0025; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_25; __SlotChannel[2] = @Slot0.DP_57; 
        __SlotChannel[3] = @Slot0.DP_89; __SlotChannel[4] = @Slot0.DP_121; 
        __SlotChannel[5] = @Slot1.DP_25; __SlotChannel[6] = @Slot1.DP_57; 
        __SlotChannel[7] = @Slot1.DP_89; __SlotChannel[8] = @Slot1.DP_121; 
       }
    }
    __Pin { __Name = G0026; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_26; __SlotChannel[2] = @Slot0.DP_58; 
        __SlotChannel[3] = @Slot0.DP_90; __SlotChannel[4] = @Slot0.DP_122; 
        __SlotChannel[5] = @Slot1.DP_26; __SlotChannel[6] = @Slot1.DP_58; 
        __SlotChannel[7] = @Slot1.DP_90; __SlotChannel[8] = @Slot1.DP_122; 
       }
    }
    __Pin { __Name = G0027; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_27; __SlotChannel[2] = @Slot0.DP_59; 
        __SlotChannel[3] = @Slot0.DP_91; __SlotChannel[4] = @Slot0.DP_123; 
        __SlotChannel[5] = @Slot1.DP_27; __SlotChannel[6] = @Slot1.DP_59; 
        __SlotChannel[7] = @Slot1.DP_91; __SlotChannel[8] = @Slot1.DP_123; 
       }
    }
    __Pin { __Name = G0028; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_28; __SlotChannel[2] = @Slot0.DP_60; 
        __SlotChannel[3] = @Slot0.DP_92; __SlotChannel[4] = @Slot0.DP_124; 
        __SlotChannel[5] = @Slot1.DP_28; __SlotChannel[6] = @Slot1.DP_60; 
        __SlotChannel[7] = @Slot1.DP_92; __SlotChannel[8] = @Slot1.DP_124; 
       }
    }
    __Pin { __Name = G0029; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_29; __SlotChannel[2] = @Slot0.DP_61; 
        __SlotChannel[3] = @Slot0.DP_93; __SlotChannel[4] = @Slot0.DP_125; 
        __SlotChannel[5] = @Slot1.DP_29; __SlotChannel[6] = @Slot1.DP_61; 
        __SlotChannel[7] = @Slot1.DP_93; __SlotChannel[8] = @Slot1.DP_125; 
       }
    }
    __Pin { __Name = G0030; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_30; __SlotChannel[2] = @Slot0.DP_62; 
        __SlotChannel[3] = @Slot0.DP_94; __SlotChannel[4] = @Slot0.DP_126; 
        __SlotChannel[5] = @Slot1.DP_30; __SlotChannel[6] = @Slot1.DP_62; 
        __SlotChannel[7] = @Slot1.DP_94; __SlotChannel[8] = @Slot1.DP_126; 
       }
    }
    __Pin { __Name = G0031; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_31; __SlotChannel[2] = @Slot0.DP_63; 
        __SlotChannel[3] = @Slot0.DP_95; __SlotChannel[4] = @Slot0.DP_127; 
        __SlotChannel[5] = @Slot1.DP_31; __SlotChannel[6] = @Slot1.DP_63; 
        __SlotChannel[7] = @Slot1.DP_95; __SlotChannel[8] = @Slot1.DP_127; 
       }
    }
    __Pin { __Name = GEN0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot2.DP_0;  __SlotChannel[2] = @Slot2.DP_4; 
        __SlotChannel[3] = @Slot2.DP_8;  __SlotChannel[4] = @Slot2.DP_12; 
        __SlotChannel[5] = @Slot2.DP_16; __SlotChannel[6] = @Slot2.DP_20; 
        __SlotChannel[7] = @Slot2.DP_24; __SlotChannel[8] = @Slot2.DP_28; 
       }
    }
    __Pin { __Name = GEN0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot2.DP_1;  __SlotChannel[2] = @Slot2.DP_5; 
        __SlotChannel[3] = @Slot2.DP_9;  __SlotChannel[4] = @Slot2.DP_13; 
        __SlotChannel[5] = @Slot2.DP_17; __SlotChannel[6] = @Slot2.DP_21; 
        __SlotChannel[7] = @Slot2.DP_25; __SlotChannel[8] = @Slot2.DP_29; 
       }
    }
    __Pin { __Name = GEN0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot2.DP_2;  __SlotChannel[2] = @Slot2.DP_6; 
        __SlotChannel[3] = @Slot2.DP_10; __SlotChannel[4] = @Slot2.DP_14; 
        __SlotChannel[5] = @Slot2.DP_18; __SlotChannel[6] = @Slot2.DP_22; 
        __SlotChannel[7] = @Slot2.DP_26; __SlotChannel[8] = @Slot2.DP_30; 
       }
    }
    __Pin { __Name = GEN0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot2.DP_3;  __SlotChannel[2] = @Slot2.DP_7; 
        __SlotChannel[3] = @Slot2.DP_11; __SlotChannel[4] = @Slot2.DP_15; 
        __SlotChannel[5] = @Slot2.DP_19; __SlotChannel[6] = @Slot2.DP_23; 
        __SlotChannel[7] = @Slot2.DP_27; __SlotChannel[8] = @Slot2.DP_31; 
       }
    }
    __Pin { __Name = Gen0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0004; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0005; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0006; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0007; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0008; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0009; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0010; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0011; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0012; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0013; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0014; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0015; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = HDVIPower; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeNull; 
        __Connection[0] { } 
    }
    __Pin { __Name = DPSPower; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = VISDCRef; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __MaxSite = 8;
    __SyncToConfig = __True;
}

__AdapterBoard AdapterBoard_8Sites_GenD96 {
    __Pin { __Name = M00D0; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" }; 
        __SlotChannel[1] = @Slot0.DP_0_D0; __SlotChannel[2] = @Slot0.DP_2_D0; 
        __SlotChannel[3] = @Slot0.DP_1_D0; __SlotChannel[4] = @Slot0.DP_3_D0;
        __SlotChannel[5] = @Slot1.DP_0_D0; __SlotChannel[6] = @Slot1.DP_2_D0; 
        __SlotChannel[7] = @Slot1.DP_1_D0; __SlotChannel[8] = @Slot1.DP_3_D0;
       }
    }
    __Pin { __Name = M00D1; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D1; __SlotChannel[2] = @Slot0.DP_2_D1; 
        __SlotChannel[3] = @Slot0.DP_1_D1; __SlotChannel[4] = @Slot0.DP_3_D1; 
        __SlotChannel[5] = @Slot1.DP_0_D1; __SlotChannel[6] = @Slot1.DP_2_D1; 
        __SlotChannel[7] = @Slot1.DP_1_D1; __SlotChannel[8] = @Slot1.DP_3_D1; 
       }
    }
    __Pin { __Name = M00D2; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D2; __SlotChannel[2] = @Slot0.DP_2_D2; 
        __SlotChannel[3] = @Slot0.DP_1_D2; __SlotChannel[4] = @Slot0.DP_3_D2; 
        __SlotChannel[5] = @Slot1.DP_0_D2; __SlotChannel[6] = @Slot1.DP_2_D2; 
        __SlotChannel[7] = @Slot1.DP_1_D2; __SlotChannel[8] = @Slot1.DP_3_D2; 
       }
    }
    __Pin { __Name = M00D3; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D3; __SlotChannel[2] = @Slot0.DP_2_D3; 
        __SlotChannel[3] = @Slot0.DP_1_D3; __SlotChannel[4] = @Slot0.DP_3_D3; 
        __SlotChannel[5] = @Slot1.DP_0_D3; __SlotChannel[6] = @Slot1.DP_2_D3; 
        __SlotChannel[7] = @Slot1.DP_1_D3; __SlotChannel[8] = @Slot1.DP_3_D3; 
       }
    }
    __Pin { __Name = M00D4; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D4; __SlotChannel[2] = @Slot0.DP_2_D4; 
        __SlotChannel[3] = @Slot0.DP_1_D4; __SlotChannel[4] = @Slot0.DP_3_D4; 
        __SlotChannel[5] = @Slot1.DP_0_D4; __SlotChannel[6] = @Slot1.DP_2_D4; 
        __SlotChannel[7] = @Slot1.DP_1_D4; __SlotChannel[8] = @Slot1.DP_3_D4; 
       }
    }
    __Pin { __Name = M00D5; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D5; __SlotChannel[2] = @Slot0.DP_2_D5; 
        __SlotChannel[3] = @Slot0.DP_1_D5; __SlotChannel[4] = @Slot0.DP_3_D5; 
        __SlotChannel[5] = @Slot1.DP_0_D5; __SlotChannel[6] = @Slot1.DP_2_D5; 
        __SlotChannel[7] = @Slot1.DP_1_D5; __SlotChannel[8] = @Slot1.DP_3_D5; 
       }
    }
    __Pin { __Name = M00D6; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D6; __SlotChannel[2] = @Slot0.DP_2_D6; 
        __SlotChannel[3] = @Slot0.DP_1_D6; __SlotChannel[4] = @Slot0.DP_3_D6; 
        __SlotChannel[5] = @Slot1.DP_0_D6; __SlotChannel[6] = @Slot1.DP_2_D6; 
        __SlotChannel[7] = @Slot1.DP_1_D6; __SlotChannel[8] = @Slot1.DP_3_D6; 
       }
    }
    __Pin { __Name = M00D7; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D7; __SlotChannel[2] = @Slot0.DP_2_D7; 
        __SlotChannel[3] = @Slot0.DP_1_D7; __SlotChannel[4] = @Slot0.DP_3_D7; 
        __SlotChannel[5] = @Slot1.DP_0_D7; __SlotChannel[6] = @Slot1.DP_2_D7; 
        __SlotChannel[7] = @Slot1.DP_1_D7; __SlotChannel[8] = @Slot1.DP_3_D7; 
       }
    }
    __Pin { __Name = M00D8; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D8; __SlotChannel[2] = @Slot0.DP_2_D8; 
        __SlotChannel[3] = @Slot0.DP_1_D8; __SlotChannel[4] = @Slot0.DP_3_D8; 
        __SlotChannel[5] = @Slot1.DP_0_D8; __SlotChannel[6] = @Slot1.DP_2_D8; 
        __SlotChannel[7] = @Slot1.DP_1_D8; __SlotChannel[8] = @Slot1.DP_3_D8; 
       }
    }
    __Pin { __Name = M00D9; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D9; __SlotChannel[2] = @Slot0.DP_2_D9; 
        __SlotChannel[3] = @Slot0.DP_1_D9; __SlotChannel[4] = @Slot0.DP_3_D9; 
        __SlotChannel[5] = @Slot1.DP_0_D9; __SlotChannel[6] = @Slot1.DP_2_D9; 
        __SlotChannel[7] = @Slot1.DP_1_D9; __SlotChannel[8] = @Slot1.DP_3_D9; 
       }
    }
    __Pin { __Name = M00CP; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_CP; __SlotChannel[2] = @Slot0.DP_2_CP; 
        __SlotChannel[3] = @Slot0.DP_1_CP; __SlotChannel[4] = @Slot0.DP_3_CP; 
        __SlotChannel[5] = @Slot1.DP_0_CP; __SlotChannel[6] = @Slot1.DP_2_CP; 
        __SlotChannel[7] = @Slot1.DP_1_CP; __SlotChannel[8] = @Slot1.DP_3_CP; 
       }
    }
    __Pin { __Name = M00CN; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_CN; __SlotChannel[2] = @Slot0.DP_2_CN; 
        __SlotChannel[3] = @Slot0.DP_1_CN; __SlotChannel[4] = @Slot0.DP_3_CN; 
        __SlotChannel[5] = @Slot1.DP_0_CN; __SlotChannel[6] = @Slot1.DP_2_CN; 
        __SlotChannel[7] = @Slot1.DP_1_CN; __SlotChannel[8] = @Slot1.DP_3_CN; 
       }
    }

    __Pin { __Name = D0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" }; 
       __SlotChannel[1] = @Slot0.DP_0;  __SlotChannel[2] = @Slot0.DP_16; 
       __SlotChannel[3] = @Slot0.DP_32; __SlotChannel[4] = @Slot0.DP_48; 
       __SlotChannel[5] = @Slot1.DP_0;  __SlotChannel[6] = @Slot1.DP_16; 
       __SlotChannel[7] = @Slot1.DP_32; __SlotChannel[8] = @Slot1.DP_48; 
       }
    }
    __Pin { __Name = D0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" }; 
       __SlotChannel[1] = @Slot0.DP_1;  __SlotChannel[2] = @Slot0.DP_17; 
       __SlotChannel[3] = @Slot0.DP_33; __SlotChannel[4] = @Slot0.DP_49; 
       __SlotChannel[5] = @Slot1.DP_1;  __SlotChannel[6] = @Slot1.DP_17; 
       __SlotChannel[7] = @Slot1.DP_33; __SlotChannel[8] = @Slot1.DP_49; 
       }
    }
    __Pin { __Name = D0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_2;  __SlotChannel[2] = @Slot0.DP_18; 
        __SlotChannel[3] = @Slot0.DP_34; __SlotChannel[4] = @Slot0.DP_50; 
        __SlotChannel[5] = @Slot1.DP_2;  __SlotChannel[6] = @Slot1.DP_18; 
        __SlotChannel[7] = @Slot1.DP_34; __SlotChannel[8] = @Slot1.DP_50; 
       }
    }
    __Pin { __Name = D0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_3;  __SlotChannel[2] = @Slot0.DP_19; 
        __SlotChannel[3] = @Slot0.DP_35; __SlotChannel[4] = @Slot0.DP_51; 
        __SlotChannel[5] = @Slot1.DP_3;  __SlotChannel[6] = @Slot1.DP_19; 
        __SlotChannel[7] = @Slot1.DP_35; __SlotChannel[8] = @Slot1.DP_51; 
       }
    }
    __Pin { __Name = D0004; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_4; __SlotChannel[2] = @Slot0.DP_20; 
        __SlotChannel[3] = @Slot0.DP_36; __SlotChannel[4] = @Slot0.DP_52; 
        __SlotChannel[5] = @Slot1.DP_4; __SlotChannel[6] = @Slot1.DP_20; 
        __SlotChannel[7] = @Slot1.DP_36; __SlotChannel[8] = @Slot1.DP_52; 
       }
    }
    __Pin { __Name = D0005; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_5;  __SlotChannel[2] = @Slot0.DP_21; 
        __SlotChannel[3] = @Slot0.DP_37; __SlotChannel[4] = @Slot0.DP_53; 
        __SlotChannel[5] = @Slot1.DP_5;  __SlotChannel[6] = @Slot1.DP_21; 
        __SlotChannel[7] = @Slot1.DP_37; __SlotChannel[8] = @Slot1.DP_53; 
       }
    }
    __Pin { __Name = D0006; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_6;  __SlotChannel[2] = @Slot0.DP_22; 
        __SlotChannel[3] = @Slot0.DP_38; __SlotChannel[4] = @Slot0.DP_54; 
        __SlotChannel[5] = @Slot1.DP_6;  __SlotChannel[6] = @Slot1.DP_22; 
        __SlotChannel[7] = @Slot1.DP_38; __SlotChannel[8] = @Slot1.DP_54; 
       }
    }
    __Pin { __Name = D0007; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_7;  __SlotChannel[2] = @Slot0.DP_23; 
        __SlotChannel[3] = @Slot0.DP_39; __SlotChannel[4] = @Slot0.DP_55; 
        __SlotChannel[5] = @Slot1.DP_7;  __SlotChannel[6] = @Slot1.DP_23; 
        __SlotChannel[7] = @Slot1.DP_39; __SlotChannel[8] = @Slot1.DP_55; 
       }
    }
    __Pin { __Name = D0008; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_8;  __SlotChannel[2] = @Slot0.DP_24; 
        __SlotChannel[3] = @Slot0.DP_40; __SlotChannel[4] = @Slot0.DP_56; 
        __SlotChannel[5] = @Slot1.DP_8;  __SlotChannel[6] = @Slot1.DP_24; 
        __SlotChannel[7] = @Slot1.DP_40; __SlotChannel[8] = @Slot1.DP_56; 
       }
    }
    __Pin { __Name = D0009; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_9;  __SlotChannel[2] = @Slot0.DP_25; 
        __SlotChannel[3] = @Slot0.DP_41; __SlotChannel[4] = @Slot0.DP_57; 
        __SlotChannel[5] = @Slot1.DP_9;  __SlotChannel[6] = @Slot1.DP_25; 
        __SlotChannel[7] = @Slot1.DP_41; __SlotChannel[8] = @Slot1.DP_57; 
       }
    }
    __Pin { __Name = D0010; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_10; __SlotChannel[2] = @Slot0.DP_26; 
        __SlotChannel[3] = @Slot0.DP_42; __SlotChannel[4] = @Slot0.DP_58; 
        __SlotChannel[5] = @Slot1.DP_10; __SlotChannel[6] = @Slot1.DP_26; 
        __SlotChannel[7] = @Slot1.DP_42; __SlotChannel[8] = @Slot1.DP_58; 
       }
    }
    __Pin { __Name = D0011; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_11; __SlotChannel[2] = @Slot0.DP_27; 
        __SlotChannel[3] = @Slot0.DP_43; __SlotChannel[4] = @Slot0.DP_59; 
        __SlotChannel[5] = @Slot1.DP_11; __SlotChannel[6] = @Slot1.DP_27; 
        __SlotChannel[7] = @Slot1.DP_43; __SlotChannel[8] = @Slot1.DP_59; 
       }
    }
    __Pin { __Name = D0012; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_12; __SlotChannel[2] = @Slot0.DP_28; 
        __SlotChannel[3] = @Slot0.DP_44; __SlotChannel[4] = @Slot0.DP_60; 
        __SlotChannel[5] = @Slot1.DP_12; __SlotChannel[6] = @Slot1.DP_28; 
        __SlotChannel[7] = @Slot1.DP_44; __SlotChannel[8] = @Slot1.DP_60; 
       }
    }
    __Pin { __Name = D0013; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_13; __SlotChannel[2] = @Slot0.DP_29; 
        __SlotChannel[3] = @Slot0.DP_45; __SlotChannel[4] = @Slot0.DP_61; 
        __SlotChannel[5] = @Slot1.DP_13; __SlotChannel[6] = @Slot1.DP_29; 
        __SlotChannel[7] = @Slot1.DP_45; __SlotChannel[8] = @Slot1.DP_61; 
       }
    }
    __Pin { __Name = D0014; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_14; __SlotChannel[2] = @Slot0.DP_30; 
        __SlotChannel[3] = @Slot0.DP_46; __SlotChannel[4] = @Slot0.DP_62; 
        __SlotChannel[5] = @Slot1.DP_14; __SlotChannel[6] = @Slot1.DP_30; 
        __SlotChannel[7] = @Slot1.DP_46; __SlotChannel[8] = @Slot1.DP_62; 
       }
    }
    __Pin { __Name = D0015; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_15; __SlotChannel[2] = @Slot0.DP_31; 
        __SlotChannel[3] = @Slot0.DP_47; __SlotChannel[4] = @Slot0.DP_63; 
        __SlotChannel[5] = @Slot1.DP_15; __SlotChannel[6] = @Slot1.DP_31; 
        __SlotChannel[7] = @Slot1.DP_47; __SlotChannel[8] = @Slot1.DP_63; 
       }
    }
    __Pin { __Name = G0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_0;  __SlotChannel[2] = @Slot0.DP_32; 
        __SlotChannel[3] = @Slot0.DP_64; __SlotChannel[4] = @Slot0.DP_96; 
        __SlotChannel[5] = @Slot1.DP_0;  __SlotChannel[6] = @Slot1.DP_32; 
        __SlotChannel[7] = @Slot1.DP_64; __SlotChannel[8] = @Slot1.DP_96; 
       }
    }
    __Pin { __Name = G0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_1;  __SlotChannel[2] = @Slot0.DP_33; 
        __SlotChannel[3] = @Slot0.DP_65; __SlotChannel[4] = @Slot0.DP_97; 
        __SlotChannel[5] = @Slot1.DP_1;  __SlotChannel[6] = @Slot1.DP_33; 
        __SlotChannel[7] = @Slot1.DP_65; __SlotChannel[8] = @Slot1.DP_97; 
       }
    }
    __Pin { __Name = G0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_2;  __SlotChannel[2] = @Slot0.DP_34; 
        __SlotChannel[3] = @Slot0.DP_66; __SlotChannel[4] = @Slot0.DP_98; 
        __SlotChannel[5] = @Slot1.DP_2;  __SlotChannel[6] = @Slot1.DP_34; 
        __SlotChannel[7] = @Slot1.DP_66; __SlotChannel[8] = @Slot1.DP_98; 
       }
    }
    __Pin { __Name = G0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_3;  __SlotChannel[2] = @Slot0.DP_35; 
        __SlotChannel[3] = @Slot0.DP_67; __SlotChannel[4] = @Slot0.DP_99; 
        __SlotChannel[5] = @Slot1.DP_3;  __SlotChannel[6] = @Slot1.DP_35; 
        __SlotChannel[7] = @Slot1.DP_67; __SlotChannel[8] = @Slot1.DP_99; 
       }
    }
    __Pin { __Name = G0004; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_4;  __SlotChannel[2] = @Slot0.DP_36; 
        __SlotChannel[3] = @Slot0.DP_68; __SlotChannel[4] = @Slot0.DP_100; 
        __SlotChannel[5] = @Slot1.DP_4;  __SlotChannel[6] = @Slot1.DP_36; 
        __SlotChannel[7] = @Slot1.DP_68; __SlotChannel[8] = @Slot1.DP_100; 
       }
    }
    __Pin { __Name = G0005; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_5;  __SlotChannel[2] = @Slot0.DP_37; 
        __SlotChannel[3] = @Slot0.DP_69; __SlotChannel[4] = @Slot0.DP_101; 
        __SlotChannel[5] = @Slot1.DP_5;  __SlotChannel[6] = @Slot1.DP_37; 
        __SlotChannel[7] = @Slot1.DP_69; __SlotChannel[8] = @Slot1.DP_101; 
       }
    }
    __Pin { __Name = G0006; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_6;  __SlotChannel[2] = @Slot0.DP_38; 
        __SlotChannel[3] = @Slot0.DP_70; __SlotChannel[4] = @Slot0.DP_102; 
        __SlotChannel[5] = @Slot1.DP_6;  __SlotChannel[6] = @Slot1.DP_38; 
        __SlotChannel[7] = @Slot1.DP_70; __SlotChannel[8] = @Slot1.DP_102; 
       }
    }
    __Pin { __Name = G0007; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_7;  __SlotChannel[2] = @Slot0.DP_39; 
        __SlotChannel[3] = @Slot0.DP_71; __SlotChannel[4] = @Slot0.DP_103; 
        __SlotChannel[5] = @Slot1.DP_7;  __SlotChannel[6] = @Slot1.DP_39; 
        __SlotChannel[7] = @Slot1.DP_71; __SlotChannel[8] = @Slot1.DP_103; 
       }
    }
    __Pin { __Name = G0008; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_8;  __SlotChannel[2] = @Slot0.DP_40; 
        __SlotChannel[3] = @Slot0.DP_72; __SlotChannel[4] = @Slot0.DP_104; 
        __SlotChannel[5] = @Slot1.DP_8;  __SlotChannel[6] = @Slot1.DP_40; 
        __SlotChannel[7] = @Slot1.DP_72; __SlotChannel[8] = @Slot1.DP_104; 
       }
    }
    __Pin { __Name = G0009; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_9;  __SlotChannel[2] = @Slot0.DP_41; 
        __SlotChannel[3] = @Slot0.DP_73; __SlotChannel[4] = @Slot0.DP_105; 
        __SlotChannel[5] = @Slot1.DP_9;  __SlotChannel[6] = @Slot1.DP_41; 
        __SlotChannel[7] = @Slot1.DP_73; __SlotChannel[8] = @Slot1.DP_105; 
       }
    }
    __Pin { __Name = G0010; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_10; __SlotChannel[2] = @Slot0.DP_42; 
        __SlotChannel[3] = @Slot0.DP_74; __SlotChannel[4] = @Slot0.DP_106; 
        __SlotChannel[5] = @Slot1.DP_10; __SlotChannel[6] = @Slot1.DP_42; 
        __SlotChannel[7] = @Slot1.DP_74; __SlotChannel[8] = @Slot1.DP_106; 
       }
    }
    __Pin { __Name = G0011; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_11; __SlotChannel[2] = @Slot0.DP_43; 
        __SlotChannel[3] = @Slot0.DP_75; __SlotChannel[4] = @Slot0.DP_107; 
        __SlotChannel[5] = @Slot1.DP_11; __SlotChannel[6] = @Slot1.DP_43; 
        __SlotChannel[7] = @Slot1.DP_75; __SlotChannel[8] = @Slot1.DP_107; 
       }
    }
    __Pin { __Name = G0012; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_12; __SlotChannel[2] = @Slot0.DP_44; 
        __SlotChannel[3] = @Slot0.DP_76; __SlotChannel[4] = @Slot0.DP_108; 
        __SlotChannel[5] = @Slot1.DP_12; __SlotChannel[6] = @Slot1.DP_44; 
        __SlotChannel[7] = @Slot1.DP_76; __SlotChannel[8] = @Slot1.DP_108; 
       }
    }
    __Pin { __Name = G0013; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_13; __SlotChannel[2] = @Slot0.DP_45; 
        __SlotChannel[3] = @Slot0.DP_77; __SlotChannel[4] = @Slot0.DP_109; 
        __SlotChannel[5] = @Slot1.DP_13; __SlotChannel[6] = @Slot1.DP_45; 
        __SlotChannel[7] = @Slot1.DP_77; __SlotChannel[8] = @Slot1.DP_109; 
       }
    }
    __Pin { __Name = G0014; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_14; __SlotChannel[2] = @Slot0.DP_46; 
        __SlotChannel[3] = @Slot0.DP_78; __SlotChannel[4] = @Slot0.DP_110; 
        __SlotChannel[5] = @Slot1.DP_14; __SlotChannel[6] = @Slot1.DP_46; 
        __SlotChannel[7] = @Slot1.DP_78; __SlotChannel[8] = @Slot1.DP_110; 
       }
    }
    __Pin { __Name = G0015; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_15; __SlotChannel[2] = @Slot0.DP_47; 
        __SlotChannel[3] = @Slot0.DP_79; __SlotChannel[4] = @Slot0.DP_111; 
        __SlotChannel[5] = @Slot1.DP_15; __SlotChannel[6] = @Slot1.DP_47; 
        __SlotChannel[7] = @Slot1.DP_79; __SlotChannel[8] = @Slot1.DP_111; 
       }
    }
    __Pin { __Name = G0016; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_16; __SlotChannel[2] = @Slot0.DP_48; 
        __SlotChannel[3] = @Slot0.DP_80; __SlotChannel[4] = @Slot0.DP_112; 
        __SlotChannel[5] = @Slot1.DP_16; __SlotChannel[6] = @Slot1.DP_48; 
        __SlotChannel[7] = @Slot1.DP_80; __SlotChannel[8] = @Slot1.DP_112; 
       }
    }
    __Pin { __Name = G0017; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_17; __SlotChannel[2] = @Slot0.DP_49; 
        __SlotChannel[3] = @Slot0.DP_81; __SlotChannel[4] = @Slot0.DP_113; 
        __SlotChannel[5] = @Slot1.DP_17; __SlotChannel[6] = @Slot1.DP_49; 
        __SlotChannel[7] = @Slot1.DP_81; __SlotChannel[8] = @Slot1.DP_113; 
       }
    }
    __Pin { __Name = G0018; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_18; __SlotChannel[2] = @Slot0.DP_50; 
        __SlotChannel[3] = @Slot0.DP_82; __SlotChannel[4] = @Slot0.DP_114; 
        __SlotChannel[5] = @Slot1.DP_18; __SlotChannel[6] = @Slot1.DP_50; 
        __SlotChannel[7] = @Slot1.DP_82; __SlotChannel[8] = @Slot1.DP_114; 
       }
    }
    __Pin { __Name = G0019; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_19; __SlotChannel[2] = @Slot0.DP_51; 
        __SlotChannel[3] = @Slot0.DP_83; __SlotChannel[4] = @Slot0.DP_115; 
        __SlotChannel[5] = @Slot1.DP_19; __SlotChannel[6] = @Slot1.DP_51; 
        __SlotChannel[7] = @Slot1.DP_83; __SlotChannel[8] = @Slot1.DP_115; 
       }
    }
    __Pin { __Name = G0020; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_20; __SlotChannel[2] = @Slot0.DP_52; 
        __SlotChannel[3] = @Slot0.DP_84; __SlotChannel[4] = @Slot0.DP_116; 
        __SlotChannel[5] = @Slot1.DP_20; __SlotChannel[6] = @Slot1.DP_52; 
        __SlotChannel[7] = @Slot1.DP_84; __SlotChannel[8] = @Slot1.DP_116; 
       }
    }
    __Pin { __Name = G0021; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_21; __SlotChannel[2] = @Slot0.DP_53; 
        __SlotChannel[3] = @Slot0.DP_85; __SlotChannel[4] = @Slot0.DP_117; 
        __SlotChannel[5] = @Slot1.DP_21; __SlotChannel[6] = @Slot1.DP_53; 
        __SlotChannel[7] = @Slot1.DP_85; __SlotChannel[8] = @Slot1.DP_117; 
       }
    }
    __Pin { __Name = G0022; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_22; __SlotChannel[2] = @Slot0.DP_54; 
        __SlotChannel[3] = @Slot0.DP_86; __SlotChannel[4] = @Slot0.DP_118; 
        __SlotChannel[5] = @Slot1.DP_22; __SlotChannel[6] = @Slot1.DP_54; 
        __SlotChannel[7] = @Slot1.DP_86; __SlotChannel[8] = @Slot1.DP_118; 
       }
    }
    __Pin { __Name = G0023; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_23; __SlotChannel[2] = @Slot0.DP_55; 
        __SlotChannel[3] = @Slot0.DP_87; __SlotChannel[4] = @Slot0.DP_119; 
        __SlotChannel[5] = @Slot1.DP_23; __SlotChannel[6] = @Slot1.DP_55; 
        __SlotChannel[7] = @Slot1.DP_87; __SlotChannel[8] = @Slot1.DP_119; 
       }
    }
    __Pin { __Name = G0024; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_24; __SlotChannel[2] = @Slot0.DP_56; 
        __SlotChannel[3] = @Slot0.DP_88; __SlotChannel[4] = @Slot0.DP_120; 
        __SlotChannel[5] = @Slot1.DP_24; __SlotChannel[6] = @Slot1.DP_56; 
        __SlotChannel[7] = @Slot1.DP_88; __SlotChannel[8] = @Slot1.DP_120; 
       }
    }
    __Pin { __Name = G0025; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_25; __SlotChannel[2] = @Slot0.DP_57; 
        __SlotChannel[3] = @Slot0.DP_89; __SlotChannel[4] = @Slot0.DP_121; 
        __SlotChannel[5] = @Slot1.DP_25; __SlotChannel[6] = @Slot1.DP_57; 
        __SlotChannel[7] = @Slot1.DP_89; __SlotChannel[8] = @Slot1.DP_121; 
       }
    }
    __Pin { __Name = G0026; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_26; __SlotChannel[2] = @Slot0.DP_58; 
        __SlotChannel[3] = @Slot0.DP_90; __SlotChannel[4] = @Slot0.DP_122; 
        __SlotChannel[5] = @Slot1.DP_26; __SlotChannel[6] = @Slot1.DP_58; 
        __SlotChannel[7] = @Slot1.DP_90; __SlotChannel[8] = @Slot1.DP_122; 
       }
    }
    __Pin { __Name = G0027; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_27; __SlotChannel[2] = @Slot0.DP_59; 
        __SlotChannel[3] = @Slot0.DP_91; __SlotChannel[4] = @Slot0.DP_123; 
        __SlotChannel[5] = @Slot1.DP_27; __SlotChannel[6] = @Slot1.DP_59; 
        __SlotChannel[7] = @Slot1.DP_91; __SlotChannel[8] = @Slot1.DP_123; 
       }
    }
    __Pin { __Name = G0028; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_28; __SlotChannel[2] = @Slot0.DP_60; 
        __SlotChannel[3] = @Slot0.DP_92; __SlotChannel[4] = @Slot0.DP_124; 
        __SlotChannel[5] = @Slot1.DP_28; __SlotChannel[6] = @Slot1.DP_60; 
        __SlotChannel[7] = @Slot1.DP_92; __SlotChannel[8] = @Slot1.DP_124; 
       }
    }
    __Pin { __Name = G0029; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_29; __SlotChannel[2] = @Slot0.DP_61; 
        __SlotChannel[3] = @Slot0.DP_93; __SlotChannel[4] = @Slot0.DP_125; 
        __SlotChannel[5] = @Slot1.DP_29; __SlotChannel[6] = @Slot1.DP_61; 
        __SlotChannel[7] = @Slot1.DP_93; __SlotChannel[8] = @Slot1.DP_125; 
       }
    }
    __Pin { __Name = G0030; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_30; __SlotChannel[2] = @Slot0.DP_62; 
        __SlotChannel[3] = @Slot0.DP_94; __SlotChannel[4] = @Slot0.DP_126; 
        __SlotChannel[5] = @Slot1.DP_30; __SlotChannel[6] = @Slot1.DP_62; 
        __SlotChannel[7] = @Slot1.DP_94; __SlotChannel[8] = @Slot1.DP_126; 
       }
    }
    __Pin { __Name = G0031; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_31; __SlotChannel[2] = @Slot0.DP_63; 
        __SlotChannel[3] = @Slot0.DP_95; __SlotChannel[4] = @Slot0.DP_127; 
        __SlotChannel[5] = @Slot1.DP_31; __SlotChannel[6] = @Slot1.DP_63; 
        __SlotChannel[7] = @Slot1.DP_95; __SlotChannel[8] = @Slot1.DP_127; 
       }
    }
    __Pin { __Name = GEN0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot2.DP_0;  __SlotChannel[2] = @Slot2.DP_4; 
        __SlotChannel[3] = @Slot2.DP_8;  __SlotChannel[4] = @Slot2.DP_12; 
        __SlotChannel[5] = @Slot2.DP_16; __SlotChannel[6] = @Slot2.DP_20; 
        __SlotChannel[7] = @Slot2.DP_24; __SlotChannel[8] = @Slot2.DP_28; 
       }
    }
    __Pin { __Name = GEN0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot2.DP_1;  __SlotChannel[2] = @Slot2.DP_5; 
        __SlotChannel[3] = @Slot2.DP_9;  __SlotChannel[4] = @Slot2.DP_13; 
        __SlotChannel[5] = @Slot2.DP_17; __SlotChannel[6] = @Slot2.DP_21; 
        __SlotChannel[7] = @Slot2.DP_25; __SlotChannel[8] = @Slot2.DP_29; 
       }
    }
    __Pin { __Name = GEN0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot2.DP_2;  __SlotChannel[2] = @Slot2.DP_6; 
        __SlotChannel[3] = @Slot2.DP_10; __SlotChannel[4] = @Slot2.DP_14; 
        __SlotChannel[5] = @Slot2.DP_18; __SlotChannel[6] = @Slot2.DP_22; 
        __SlotChannel[7] = @Slot2.DP_26; __SlotChannel[8] = @Slot2.DP_30; 
       }
    }
    __Pin { __Name = GEN0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot2.DP_3;  __SlotChannel[2] = @Slot2.DP_7; 
        __SlotChannel[3] = @Slot2.DP_11; __SlotChannel[4] = @Slot2.DP_15; 
        __SlotChannel[5] = @Slot2.DP_19; __SlotChannel[6] = @Slot2.DP_23; 
        __SlotChannel[7] = @Slot2.DP_27; __SlotChannel[8] = @Slot2.DP_31; 
       }
    }
    __Pin { __Name = Gen0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0004; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0005; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0006; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0007; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0008; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0009; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0010; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0011; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0012; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0013; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0014; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0015; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = VISDCRef; __XCoord = (0,0); __Shape = 0; __PinType = PTVI; 
        __Connection[0] { __Instrument { "HDVI" }; 
        __SlotChannel[1] = Slot8.VI_1; __SlotChannel[2] = Slot8.VI_2; 
        __SlotChannel[3] = Slot8.VI_3; __SlotChannel[4] = Slot8.VI_4; 
        __SlotChannel[5] = Slot8.VI_5; __SlotChannel[6] = Slot8.VI_6; 
        __SlotChannel[7] = Slot8.VI_7; __SlotChannel[8] = Slot8.VI_8; 
        }
    }
    __Pin { __Name = HDVIPower; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = Type_Power; 
        __Connection[0] { __Instrument { "DPS16" }; 
        __SlotChannel[1] = Slot10.VI_1; __SlotChannel[2] = Slot10.VI_2;
        __SlotChannel[3] = Slot10.VI_3; __SlotChannel[4] = Slot10.VI_4;
        __SlotChannel[5] = Slot10.VI_5; __SlotChannel[6] = Slot10.VI_6;
        __SlotChannel[7] = Slot10.VI_7; __SlotChannel[8] = Slot10.VI_8;
        }
    }
    __Pin { __Name = DPSPower; __XCoord = (0,0); __Shape = 0; __PinType = PTPOWER_ASYM; 
        __Connection[0] { __Instrument { "VIS16" }; 
        __SlotChannel[1] = Slot11.VI_1; __SlotChannel[2] = Slot11.VI_2; 
        __SlotChannel[3] = Slot11.VI_3; __SlotChannel[4] = Slot11.VI_4; 
        __SlotChannel[5] = Slot11.VI_5; __SlotChannel[6] = Slot11.VI_6; 
        __SlotChannel[7] = Slot11.VI_7; __SlotChannel[8] = Slot11.VI_8; 
       }
    }
    __MaxSite = 8;
    __SyncToConfig = __True;
}

__AdapterBoard AdapterBoard_8Sites_4Available {
    __Pin { __Name = M00D0; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" }; 
        __SlotChannel[1] = @Slot0.DP_0_D0; __SlotChannel[2] = @Slot0.DP_2_D0; 
        __SlotChannel[3] = @Slot0.DP_1_D0; __SlotChannel[4] = @Slot0.DP_3_D0;
        __SlotChannel[5] = @Slot4.DP_0_D0; __SlotChannel[6] = @Slot4.DP_2_D0; 
        __SlotChannel[7] = @Slot4.DP_1_D0; __SlotChannel[8] = @Slot4.DP_3_D0;
       }
    }
    __Pin { __Name = M00D1; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D1; __SlotChannel[2] = @Slot0.DP_2_D1; 
        __SlotChannel[3] = @Slot0.DP_1_D1; __SlotChannel[4] = @Slot0.DP_3_D1; 
        __SlotChannel[5] = @Slot4.DP_0_D1; __SlotChannel[6] = @Slot4.DP_2_D1; 
        __SlotChannel[7] = @Slot4.DP_1_D1; __SlotChannel[8] = @Slot4.DP_3_D1; 
       }
    }
    __Pin { __Name = M00D2; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D2; __SlotChannel[2] = @Slot0.DP_2_D2; 
        __SlotChannel[3] = @Slot0.DP_1_D2; __SlotChannel[4] = @Slot0.DP_3_D2; 
        __SlotChannel[5] = @Slot4.DP_0_D2; __SlotChannel[6] = @Slot4.DP_2_D2; 
        __SlotChannel[7] = @Slot4.DP_1_D2; __SlotChannel[8] = @Slot4.DP_3_D2; 
       }
    }
    __Pin { __Name = M00D3; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D3; __SlotChannel[2] = @Slot0.DP_2_D3; 
        __SlotChannel[3] = @Slot0.DP_1_D3; __SlotChannel[4] = @Slot0.DP_3_D3; 
        __SlotChannel[5] = @Slot4.DP_0_D3; __SlotChannel[6] = @Slot4.DP_2_D3; 
        __SlotChannel[7] = @Slot4.DP_1_D3; __SlotChannel[8] = @Slot4.DP_3_D3; 
       }
    }
    __Pin { __Name = M00D4; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D4; __SlotChannel[2] = @Slot0.DP_2_D4; 
        __SlotChannel[3] = @Slot0.DP_1_D4; __SlotChannel[4] = @Slot0.DP_3_D4; 
        __SlotChannel[5] = @Slot4.DP_0_D4; __SlotChannel[6] = @Slot4.DP_2_D4; 
        __SlotChannel[7] = @Slot4.DP_1_D4; __SlotChannel[8] = @Slot4.DP_3_D4; 
       }
    }
    __Pin { __Name = M00D5; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D5; __SlotChannel[2] = @Slot0.DP_2_D5; 
        __SlotChannel[3] = @Slot0.DP_1_D5; __SlotChannel[4] = @Slot0.DP_3_D5; 
        __SlotChannel[5] = @Slot4.DP_0_D5; __SlotChannel[6] = @Slot4.DP_2_D5; 
        __SlotChannel[7] = @Slot4.DP_1_D5; __SlotChannel[8] = @Slot4.DP_3_D5; 
       }
    }
    __Pin { __Name = M00D6; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D6; __SlotChannel[2] = @Slot0.DP_2_D6; 
        __SlotChannel[3] = @Slot0.DP_1_D6; __SlotChannel[4] = @Slot0.DP_3_D6; 
        __SlotChannel[5] = @Slot4.DP_0_D6; __SlotChannel[6] = @Slot4.DP_2_D6; 
        __SlotChannel[7] = @Slot4.DP_1_D6; __SlotChannel[8] = @Slot4.DP_3_D6; 
       }
    }
    __Pin { __Name = M00D7; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D7; __SlotChannel[2] = @Slot0.DP_2_D7; 
        __SlotChannel[3] = @Slot0.DP_1_D7; __SlotChannel[4] = @Slot0.DP_3_D7; 
        __SlotChannel[5] = @Slot4.DP_0_D7; __SlotChannel[6] = @Slot4.DP_2_D7; 
        __SlotChannel[7] = @Slot4.DP_1_D7; __SlotChannel[8] = @Slot4.DP_3_D7; 
       }
    }
    __Pin { __Name = M00D8; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D8; __SlotChannel[2] = @Slot0.DP_2_D8; 
        __SlotChannel[3] = @Slot0.DP_1_D8; __SlotChannel[4] = @Slot0.DP_3_D8; 
        __SlotChannel[5] = @Slot4.DP_0_D8; __SlotChannel[6] = @Slot4.DP_2_D8; 
        __SlotChannel[7] = @Slot4.DP_1_D8; __SlotChannel[8] = @Slot4.DP_3_D8; 
       }
    }
    __Pin { __Name = M00D9; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D9; __SlotChannel[2] = @Slot0.DP_2_D9; 
        __SlotChannel[3] = @Slot0.DP_1_D9; __SlotChannel[4] = @Slot0.DP_3_D9; 
        __SlotChannel[5] = @Slot4.DP_0_D9; __SlotChannel[6] = @Slot4.DP_2_D9; 
        __SlotChannel[7] = @Slot4.DP_1_D9; __SlotChannel[8] = @Slot4.DP_3_D9; 
       }
    }
    __Pin { __Name = M00CP; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_CP; __SlotChannel[2] = @Slot0.DP_2_CP; 
        __SlotChannel[3] = @Slot0.DP_1_CP; __SlotChannel[4] = @Slot0.DP_3_CP; 
        __SlotChannel[5] = @Slot4.DP_0_CP; __SlotChannel[6] = @Slot4.DP_2_CP; 
        __SlotChannel[7] = @Slot4.DP_1_CP; __SlotChannel[8] = @Slot4.DP_3_CP; 
       }
    }
    __Pin { __Name = M00CN; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_CN; __SlotChannel[2] = @Slot0.DP_2_CN; 
        __SlotChannel[3] = @Slot0.DP_1_CN; __SlotChannel[4] = @Slot0.DP_3_CN; 
        __SlotChannel[5] = @Slot4.DP_0_CN; __SlotChannel[6] = @Slot4.DP_2_CN; 
        __SlotChannel[7] = @Slot4.DP_1_CN; __SlotChannel[8] = @Slot4.DP_3_CN; 
       }
    }
    __Pin { __Name = D0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" }; 
       __SlotChannel[1] = @Slot0.DP_0;  __SlotChannel[2] = @Slot0.DP_16; 
       __SlotChannel[3] = @Slot0.DP_32; __SlotChannel[4] = @Slot0.DP_48; 
       __SlotChannel[5] = @Slot4.DP_0;  __SlotChannel[6] = @Slot4.DP_16; 
       __SlotChannel[7] = @Slot4.DP_32; __SlotChannel[8] = @Slot4.DP_48; 
       }
    }
    __Pin { __Name = D0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" }; 
       __SlotChannel[1] = @Slot0.DP_1;  __SlotChannel[2] = @Slot0.DP_17; 
       __SlotChannel[3] = @Slot0.DP_33; __SlotChannel[4] = @Slot0.DP_49; 
       __SlotChannel[5] = @Slot4.DP_1;  __SlotChannel[6] = @Slot4.DP_17; 
       __SlotChannel[7] = @Slot4.DP_33; __SlotChannel[8] = @Slot4.DP_49; 
       }
    }
    __Pin { __Name = D0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_2;  __SlotChannel[2] = @Slot0.DP_18; 
        __SlotChannel[3] = @Slot0.DP_34; __SlotChannel[4] = @Slot0.DP_50; 
        __SlotChannel[5] = @Slot4.DP_2;  __SlotChannel[6] = @Slot4.DP_18; 
        __SlotChannel[7] = @Slot4.DP_34; __SlotChannel[8] = @Slot4.DP_50; 
       }
    }
    __Pin { __Name = D0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_3;  __SlotChannel[2] = @Slot0.DP_19; 
        __SlotChannel[3] = @Slot0.DP_35; __SlotChannel[4] = @Slot0.DP_51; 
        __SlotChannel[5] = @Slot4.DP_3;  __SlotChannel[6] = @Slot4.DP_19; 
        __SlotChannel[7] = @Slot4.DP_35; __SlotChannel[8] = @Slot4.DP_51; 
       }
    }
    __Pin { __Name = D0004; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_4; __SlotChannel[2] = @Slot0.DP_20; 
        __SlotChannel[3] = @Slot0.DP_36; __SlotChannel[4] = @Slot0.DP_52; 
        __SlotChannel[5] = @Slot4.DP_4; __SlotChannel[6] = @Slot4.DP_20; 
        __SlotChannel[7] = @Slot4.DP_36; __SlotChannel[8] = @Slot4.DP_52; 
       }
    }
    __Pin { __Name = D0005; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_5;  __SlotChannel[2] = @Slot0.DP_21; 
        __SlotChannel[3] = @Slot0.DP_37; __SlotChannel[4] = @Slot0.DP_53; 
        __SlotChannel[5] = @Slot4.DP_5;  __SlotChannel[6] = @Slot4.DP_21; 
        __SlotChannel[7] = @Slot4.DP_37; __SlotChannel[8] = @Slot4.DP_53; 
       }
    }
    __Pin { __Name = D0006; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_6;  __SlotChannel[2] = @Slot0.DP_22; 
        __SlotChannel[3] = @Slot0.DP_38; __SlotChannel[4] = @Slot0.DP_54; 
        __SlotChannel[5] = @Slot4.DP_6;  __SlotChannel[6] = @Slot4.DP_22; 
        __SlotChannel[7] = @Slot4.DP_38; __SlotChannel[8] = @Slot4.DP_54; 
       }
    }
    __Pin { __Name = D0007; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_7;  __SlotChannel[2] = @Slot0.DP_23; 
        __SlotChannel[3] = @Slot0.DP_39; __SlotChannel[4] = @Slot0.DP_55; 
        __SlotChannel[5] = @Slot4.DP_7;  __SlotChannel[6] = @Slot4.DP_23; 
        __SlotChannel[7] = @Slot4.DP_39; __SlotChannel[8] = @Slot4.DP_55; 
       }
    }
    __Pin { __Name = D0008; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_8;  __SlotChannel[2] = @Slot0.DP_24; 
        __SlotChannel[3] = @Slot0.DP_40; __SlotChannel[4] = @Slot0.DP_56; 
        __SlotChannel[5] = @Slot4.DP_8;  __SlotChannel[6] = @Slot4.DP_24; 
        __SlotChannel[7] = @Slot4.DP_40; __SlotChannel[8] = @Slot4.DP_56; 
       }
    }
    __Pin { __Name = D0009; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_9;  __SlotChannel[2] = @Slot0.DP_25; 
        __SlotChannel[3] = @Slot0.DP_41; __SlotChannel[4] = @Slot0.DP_57; 
        __SlotChannel[5] = @Slot4.DP_9;  __SlotChannel[6] = @Slot4.DP_25; 
        __SlotChannel[7] = @Slot4.DP_41; __SlotChannel[8] = @Slot4.DP_57; 
       }
    }
    __Pin { __Name = D0010; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_10; __SlotChannel[2] = @Slot0.DP_26; 
        __SlotChannel[3] = @Slot0.DP_42; __SlotChannel[4] = @Slot0.DP_58; 
        __SlotChannel[5] = @Slot4.DP_10; __SlotChannel[6] = @Slot4.DP_26; 
        __SlotChannel[7] = @Slot4.DP_42; __SlotChannel[8] = @Slot4.DP_58; 
       }
    }
    __Pin { __Name = D0011; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_11; __SlotChannel[2] = @Slot0.DP_27; 
        __SlotChannel[3] = @Slot0.DP_43; __SlotChannel[4] = @Slot0.DP_59; 
        __SlotChannel[5] = @Slot4.DP_11; __SlotChannel[6] = @Slot4.DP_27; 
        __SlotChannel[7] = @Slot4.DP_43; __SlotChannel[8] = @Slot4.DP_59; 
       }
    }
    __Pin { __Name = D0012; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_12; __SlotChannel[2] = @Slot0.DP_28; 
        __SlotChannel[3] = @Slot0.DP_44; __SlotChannel[4] = @Slot0.DP_60; 
        __SlotChannel[5] = @Slot4.DP_12; __SlotChannel[6] = @Slot4.DP_28; 
        __SlotChannel[7] = @Slot4.DP_44; __SlotChannel[8] = @Slot4.DP_60; 
       }
    }
    __Pin { __Name = D0013; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_13; __SlotChannel[2] = @Slot0.DP_29; 
        __SlotChannel[3] = @Slot0.DP_45; __SlotChannel[4] = @Slot0.DP_61; 
        __SlotChannel[5] = @Slot4.DP_13; __SlotChannel[6] = @Slot4.DP_29; 
        __SlotChannel[7] = @Slot4.DP_45; __SlotChannel[8] = @Slot4.DP_61; 
       }
    }
    __Pin { __Name = D0014; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_14; __SlotChannel[2] = @Slot0.DP_30; 
        __SlotChannel[3] = @Slot0.DP_46; __SlotChannel[4] = @Slot0.DP_62; 
        __SlotChannel[5] = @Slot4.DP_14; __SlotChannel[6] = @Slot4.DP_30; 
        __SlotChannel[7] = @Slot4.DP_46; __SlotChannel[8] = @Slot4.DP_62; 
       }
    }
    __Pin { __Name = D0015; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_15; __SlotChannel[2] = @Slot0.DP_31; 
        __SlotChannel[3] = @Slot0.DP_47; __SlotChannel[4] = @Slot0.DP_63; 
        __SlotChannel[5] = @Slot4.DP_15; __SlotChannel[6] = @Slot4.DP_31; 
        __SlotChannel[7] = @Slot4.DP_47; __SlotChannel[8] = @Slot4.DP_63; 
       }
    }
    __Pin { __Name = G0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_0;  __SlotChannel[2] = @Slot0.DP_32; 
        __SlotChannel[3] = @Slot0.DP_64; __SlotChannel[4] = @Slot0.DP_96; 
        __SlotChannel[5] = @Slot4.DP_0;  __SlotChannel[6] = @Slot4.DP_32; 
        __SlotChannel[7] = @Slot4.DP_64; __SlotChannel[8] = @Slot4.DP_96; 
       }
    }
    __Pin { __Name = G0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_1;  __SlotChannel[2] = @Slot0.DP_33; 
        __SlotChannel[3] = @Slot0.DP_65; __SlotChannel[4] = @Slot0.DP_97; 
        __SlotChannel[5] = @Slot4.DP_1;  __SlotChannel[6] = @Slot4.DP_33; 
        __SlotChannel[7] = @Slot4.DP_65; __SlotChannel[8] = @Slot4.DP_97; 
       }
    }
    __Pin { __Name = G0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_2;  __SlotChannel[2] = @Slot0.DP_34; 
        __SlotChannel[3] = @Slot0.DP_66; __SlotChannel[4] = @Slot0.DP_98; 
        __SlotChannel[5] = @Slot4.DP_2;  __SlotChannel[6] = @Slot4.DP_34; 
        __SlotChannel[7] = @Slot4.DP_66; __SlotChannel[8] = @Slot4.DP_98; 
       }
    }
    __Pin { __Name = G0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_3;  __SlotChannel[2] = @Slot0.DP_35; 
        __SlotChannel[3] = @Slot0.DP_67; __SlotChannel[4] = @Slot0.DP_99; 
        __SlotChannel[5] = @Slot4.DP_3;  __SlotChannel[6] = @Slot4.DP_35; 
        __SlotChannel[7] = @Slot4.DP_67; __SlotChannel[8] = @Slot4.DP_99; 
       }
    }
    __Pin { __Name = G0004; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_4;  __SlotChannel[2] = @Slot0.DP_36; 
        __SlotChannel[3] = @Slot0.DP_68; __SlotChannel[4] = @Slot0.DP_100; 
        __SlotChannel[5] = @Slot4.DP_4;  __SlotChannel[6] = @Slot4.DP_36; 
        __SlotChannel[7] = @Slot4.DP_68; __SlotChannel[8] = @Slot4.DP_100; 
       }
    }
    __Pin { __Name = G0005; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_5;  __SlotChannel[2] = @Slot0.DP_37; 
        __SlotChannel[3] = @Slot0.DP_69; __SlotChannel[4] = @Slot0.DP_101; 
        __SlotChannel[5] = @Slot4.DP_5;  __SlotChannel[6] = @Slot4.DP_37; 
        __SlotChannel[7] = @Slot4.DP_69; __SlotChannel[8] = @Slot4.DP_101; 
       }
    }
    __Pin { __Name = G0006; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_6;  __SlotChannel[2] = @Slot0.DP_38; 
        __SlotChannel[3] = @Slot0.DP_70; __SlotChannel[4] = @Slot0.DP_102; 
        __SlotChannel[5] = @Slot4.DP_6;  __SlotChannel[6] = @Slot4.DP_38; 
        __SlotChannel[7] = @Slot4.DP_70; __SlotChannel[8] = @Slot4.DP_102; 
       }
    }
    __Pin { __Name = G0007; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_7;  __SlotChannel[2] = @Slot0.DP_39; 
        __SlotChannel[3] = @Slot0.DP_71; __SlotChannel[4] = @Slot0.DP_103; 
        __SlotChannel[5] = @Slot4.DP_7;  __SlotChannel[6] = @Slot4.DP_39; 
        __SlotChannel[7] = @Slot4.DP_71; __SlotChannel[8] = @Slot4.DP_103; 
       }
    }
    __Pin { __Name = G0008; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_8;  __SlotChannel[2] = @Slot0.DP_40; 
        __SlotChannel[3] = @Slot0.DP_72; __SlotChannel[4] = @Slot0.DP_104; 
        __SlotChannel[5] = @Slot4.DP_8;  __SlotChannel[6] = @Slot4.DP_40; 
        __SlotChannel[7] = @Slot4.DP_72; __SlotChannel[8] = @Slot4.DP_104; 
       }
    }
    __Pin { __Name = G0009; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_9;  __SlotChannel[2] = @Slot0.DP_41; 
        __SlotChannel[3] = @Slot0.DP_73; __SlotChannel[4] = @Slot0.DP_105; 
        __SlotChannel[5] = @Slot4.DP_9;  __SlotChannel[6] = @Slot4.DP_41; 
        __SlotChannel[7] = @Slot4.DP_73; __SlotChannel[8] = @Slot4.DP_105; 
       }
    }
    __Pin { __Name = G0010; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_10; __SlotChannel[2] = @Slot0.DP_42; 
        __SlotChannel[3] = @Slot0.DP_74; __SlotChannel[4] = @Slot0.DP_106; 
        __SlotChannel[5] = @Slot4.DP_10; __SlotChannel[6] = @Slot4.DP_42; 
        __SlotChannel[7] = @Slot4.DP_74; __SlotChannel[8] = @Slot4.DP_106; 
       }
    }
    __Pin { __Name = G0011; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_11; __SlotChannel[2] = @Slot0.DP_43; 
        __SlotChannel[3] = @Slot0.DP_75; __SlotChannel[4] = @Slot0.DP_107; 
        __SlotChannel[5] = @Slot4.DP_11; __SlotChannel[6] = @Slot4.DP_43; 
        __SlotChannel[7] = @Slot4.DP_75; __SlotChannel[8] = @Slot4.DP_107; 
       }
    }
    __Pin { __Name = G0012; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_12; __SlotChannel[2] = @Slot0.DP_44; 
        __SlotChannel[3] = @Slot0.DP_76; __SlotChannel[4] = @Slot0.DP_108; 
        __SlotChannel[5] = @Slot4.DP_12; __SlotChannel[6] = @Slot4.DP_44; 
        __SlotChannel[7] = @Slot4.DP_76; __SlotChannel[8] = @Slot4.DP_108; 
       }
    }
    __Pin { __Name = G0013; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_13; __SlotChannel[2] = @Slot0.DP_45; 
        __SlotChannel[3] = @Slot0.DP_77; __SlotChannel[4] = @Slot0.DP_109; 
        __SlotChannel[5] = @Slot4.DP_13; __SlotChannel[6] = @Slot4.DP_45; 
        __SlotChannel[7] = @Slot4.DP_77; __SlotChannel[8] = @Slot4.DP_109; 
       }
    }
    __Pin { __Name = G0014; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_14; __SlotChannel[2] = @Slot0.DP_46; 
        __SlotChannel[3] = @Slot0.DP_78; __SlotChannel[4] = @Slot0.DP_110; 
        __SlotChannel[5] = @Slot4.DP_14; __SlotChannel[6] = @Slot4.DP_46; 
        __SlotChannel[7] = @Slot4.DP_78; __SlotChannel[8] = @Slot4.DP_110; 
       }
    }
    __Pin { __Name = G0015; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_15; __SlotChannel[2] = @Slot0.DP_47; 
        __SlotChannel[3] = @Slot0.DP_79; __SlotChannel[4] = @Slot0.DP_111; 
        __SlotChannel[5] = @Slot4.DP_15; __SlotChannel[6] = @Slot4.DP_47; 
        __SlotChannel[7] = @Slot4.DP_79; __SlotChannel[8] = @Slot4.DP_111; 
       }
    }
    __Pin { __Name = G0016; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_16; __SlotChannel[2] = @Slot0.DP_48; 
        __SlotChannel[3] = @Slot0.DP_80; __SlotChannel[4] = @Slot0.DP_112; 
        __SlotChannel[5] = @Slot4.DP_16; __SlotChannel[6] = @Slot4.DP_48; 
        __SlotChannel[7] = @Slot4.DP_80; __SlotChannel[8] = @Slot4.DP_112; 
       }
    }
    __Pin { __Name = G0017; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_17; __SlotChannel[2] = @Slot0.DP_49; 
        __SlotChannel[3] = @Slot0.DP_81; __SlotChannel[4] = @Slot0.DP_113; 
        __SlotChannel[5] = @Slot4.DP_17; __SlotChannel[6] = @Slot4.DP_49; 
        __SlotChannel[7] = @Slot4.DP_81; __SlotChannel[8] = @Slot4.DP_113; 
       }
    }
    __Pin { __Name = G0018; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_18; __SlotChannel[2] = @Slot0.DP_50; 
        __SlotChannel[3] = @Slot0.DP_82; __SlotChannel[4] = @Slot0.DP_114; 
        __SlotChannel[5] = @Slot4.DP_18; __SlotChannel[6] = @Slot4.DP_50; 
        __SlotChannel[7] = @Slot4.DP_82; __SlotChannel[8] = @Slot4.DP_114; 
       }
    }
    __Pin { __Name = G0019; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_19; __SlotChannel[2] = @Slot0.DP_51; 
        __SlotChannel[3] = @Slot0.DP_83; __SlotChannel[4] = @Slot0.DP_115; 
        __SlotChannel[5] = @Slot4.DP_19; __SlotChannel[6] = @Slot4.DP_51; 
        __SlotChannel[7] = @Slot4.DP_83; __SlotChannel[8] = @Slot4.DP_115; 
       }
    }
    __Pin { __Name = G0020; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_20; __SlotChannel[2] = @Slot0.DP_52; 
        __SlotChannel[3] = @Slot0.DP_84; __SlotChannel[4] = @Slot0.DP_116; 
        __SlotChannel[5] = @Slot4.DP_20; __SlotChannel[6] = @Slot4.DP_52; 
        __SlotChannel[7] = @Slot4.DP_84; __SlotChannel[8] = @Slot4.DP_116; 
       }
    }
    __Pin { __Name = G0021; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_21; __SlotChannel[2] = @Slot0.DP_53; 
        __SlotChannel[3] = @Slot0.DP_85; __SlotChannel[4] = @Slot0.DP_117; 
        __SlotChannel[5] = @Slot4.DP_21; __SlotChannel[6] = @Slot4.DP_53; 
        __SlotChannel[7] = @Slot4.DP_85; __SlotChannel[8] = @Slot4.DP_117; 
       }
    }
    __Pin { __Name = G0022; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_22; __SlotChannel[2] = @Slot0.DP_54; 
        __SlotChannel[3] = @Slot0.DP_86; __SlotChannel[4] = @Slot0.DP_118; 
        __SlotChannel[5] = @Slot4.DP_22; __SlotChannel[6] = @Slot4.DP_54; 
        __SlotChannel[7] = @Slot4.DP_86; __SlotChannel[8] = @Slot4.DP_118; 
       }
    }
    __Pin { __Name = G0023; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_23; __SlotChannel[2] = @Slot0.DP_55; 
        __SlotChannel[3] = @Slot0.DP_87; __SlotChannel[4] = @Slot0.DP_119; 
        __SlotChannel[5] = @Slot4.DP_23; __SlotChannel[6] = @Slot4.DP_55; 
        __SlotChannel[7] = @Slot4.DP_87; __SlotChannel[8] = @Slot4.DP_119; 
       }
    }
    __Pin { __Name = G0024; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_24; __SlotChannel[2] = @Slot0.DP_56; 
        __SlotChannel[3] = @Slot0.DP_88; __SlotChannel[4] = @Slot0.DP_120; 
        __SlotChannel[5] = @Slot4.DP_24; __SlotChannel[6] = @Slot4.DP_56; 
        __SlotChannel[7] = @Slot4.DP_88; __SlotChannel[8] = @Slot4.DP_120; 
       }
    }
    __Pin { __Name = G0025; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_25; __SlotChannel[2] = @Slot0.DP_57; 
        __SlotChannel[3] = @Slot0.DP_89; __SlotChannel[4] = @Slot0.DP_121; 
        __SlotChannel[5] = @Slot4.DP_25; __SlotChannel[6] = @Slot4.DP_57; 
        __SlotChannel[7] = @Slot4.DP_89; __SlotChannel[8] = @Slot4.DP_121; 
       }
    }
    __Pin { __Name = G0026; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_26; __SlotChannel[2] = @Slot0.DP_58; 
        __SlotChannel[3] = @Slot0.DP_90; __SlotChannel[4] = @Slot0.DP_122; 
        __SlotChannel[5] = @Slot4.DP_26; __SlotChannel[6] = @Slot4.DP_58; 
        __SlotChannel[7] = @Slot4.DP_90; __SlotChannel[8] = @Slot4.DP_122; 
       }
    }
    __Pin { __Name = G0027; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_27; __SlotChannel[2] = @Slot0.DP_59; 
        __SlotChannel[3] = @Slot0.DP_91; __SlotChannel[4] = @Slot0.DP_123; 
        __SlotChannel[5] = @Slot4.DP_27; __SlotChannel[6] = @Slot4.DP_59; 
        __SlotChannel[7] = @Slot4.DP_91; __SlotChannel[8] = @Slot4.DP_123; 
       }
    }
    __Pin { __Name = G0028; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_28; __SlotChannel[2] = @Slot0.DP_60; 
        __SlotChannel[3] = @Slot0.DP_92; __SlotChannel[4] = @Slot0.DP_124; 
        __SlotChannel[5] = @Slot4.DP_28; __SlotChannel[6] = @Slot4.DP_60; 
        __SlotChannel[7] = @Slot4.DP_92; __SlotChannel[8] = @Slot4.DP_124; 
       }
    }
    __Pin { __Name = G0029; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_29; __SlotChannel[2] = @Slot0.DP_61; 
        __SlotChannel[3] = @Slot0.DP_93; __SlotChannel[4] = @Slot0.DP_125; 
        __SlotChannel[5] = @Slot4.DP_29; __SlotChannel[6] = @Slot4.DP_61; 
        __SlotChannel[7] = @Slot4.DP_93; __SlotChannel[8] = @Slot4.DP_125; 
       }
    }
    __Pin { __Name = G0030; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_30; __SlotChannel[2] = @Slot0.DP_62; 
        __SlotChannel[3] = @Slot0.DP_94; __SlotChannel[4] = @Slot0.DP_126; 
        __SlotChannel[5] = @Slot4.DP_30; __SlotChannel[6] = @Slot4.DP_62; 
        __SlotChannel[7] = @Slot4.DP_94; __SlotChannel[8] = @Slot4.DP_126; 
       }
    }
    __Pin { __Name = G0031; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_31; __SlotChannel[2] = @Slot0.DP_63; 
        __SlotChannel[3] = @Slot0.DP_95; __SlotChannel[4] = @Slot0.DP_127; 
        __SlotChannel[5] = @Slot4.DP_31; __SlotChannel[6] = @Slot4.DP_63; 
        __SlotChannel[7] = @Slot4.DP_95; __SlotChannel[8] = @Slot4.DP_127; 
       }
    }
    __Pin { __Name = GEN0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot2.DP_0;  __SlotChannel[2] = @Slot2.DP_4; 
        __SlotChannel[3] = @Slot2.DP_8;  __SlotChannel[4] = @Slot2.DP_12; 
        __SlotChannel[5] = @Slot4.DP_16; __SlotChannel[6] = @Slot4.DP_20; 
        __SlotChannel[7] = @Slot4.DP_24; __SlotChannel[8] = @Slot4.DP_28; 
       }
    }
    __Pin { __Name = GEN0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot2.DP_1;  __SlotChannel[2] = @Slot2.DP_5; 
        __SlotChannel[3] = @Slot2.DP_9;  __SlotChannel[4] = @Slot2.DP_13; 
        __SlotChannel[5] = @Slot4.DP_17; __SlotChannel[6] = @Slot4.DP_21; 
        __SlotChannel[7] = @Slot4.DP_25; __SlotChannel[8] = @Slot4.DP_29; 
       }
    }
    __Pin { __Name = GEN0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot2.DP_2;  __SlotChannel[2] = @Slot2.DP_6; 
        __SlotChannel[3] = @Slot2.DP_10; __SlotChannel[4] = @Slot2.DP_14; 
        __SlotChannel[5] = @Slot4.DP_18; __SlotChannel[6] = @Slot4.DP_22; 
        __SlotChannel[7] = @Slot4.DP_26; __SlotChannel[8] = @Slot4.DP_30; 
       }
    }
    __Pin { __Name = GEN0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot2.DP_3;  __SlotChannel[2] = @Slot2.DP_7; 
        __SlotChannel[3] = @Slot2.DP_11; __SlotChannel[4] = @Slot2.DP_15; 
        __SlotChannel[5] = @Slot4.DP_19; __SlotChannel[6] = @Slot4.DP_23; 
        __SlotChannel[7] = @Slot4.DP_27; __SlotChannel[8] = @Slot4.DP_31; 
       }
    }
    __Pin { __Name = Gen0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0004; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0005; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0006; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0007; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0008; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0009; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0010; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0011; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0012; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0013; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0014; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0015; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = HDVIPower; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = Type_Power; 
       __Connection[0] { __Instrument { "HDVI" }; 
         __SlotChannel[1] = Slot8.VI_1; __SlotChannel[2] = Slot8.VI_2; 
         __SlotChannel[3] = Slot8.VI_3; __SlotChannel[4] = Slot8.VI_4; 
         __SlotChannel[5] = Slot8.VI_5; __SlotChannel[6] = Slot8.VI_6; 
         __SlotChannel[7] = Slot8.VI_7; __SlotChannel[8] = Slot8.VI_8; 
        }
    }
    __Pin { __Name = DPSPower; __XCoord = (0,0); __Shape = 0; __PinType = PTPOWER_ASYM; 
       __Connection[0] { __Instrument { "DPS16" }; 
         __SlotChannel[1] = Slot10.VI_1; __SlotChannel[2] = Slot10.VI_2; 
          __SlotChannel[3] = Slot10.VI_3; __SlotChannel[4] = Slot10.VI_4; 
          __SlotChannel[5] = Slot10.VI_5; __SlotChannel[6] = Slot10.VI_6; 
          __SlotChannel[7] = Slot10.VI_7; __SlotChannel[8] = Slot10.VI_8; 
         }
    }
    __Pin { __Name = VISDCRef; __XCoord = (0,0); __Shape = 0; __PinType = PTVI; 
       __Connection[0] { __Instrument { "VIS16" }; 
          __SlotChannel[1] = Slot11.VI_1; __SlotChannel[2] = Slot11.VI_2;
        __SlotChannel[3] = Slot11.VI_3; __SlotChannel[4] = Slot11.VI_4;
        __SlotChannel[5] = Slot11.VI_5; __SlotChannel[6] = Slot11.VI_6;
        __SlotChannel[7] = Slot11.VI_7; __SlotChannel[8] = Slot11.VI_8; }
    }
    __MaxSite = 8;
    __SyncToConfig = __True;
}


__AdapterBoard AdapterBoard_4Sites {
    __Pin { __Name = M00D0; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" }; 
        __SlotChannel[1] = @Slot0.DP_0_D0; __SlotChannel[2] = @Slot0.DP_2_D0; 
        __SlotChannel[3] = @Slot1.DP_1_D0; __SlotChannel[4] = @Slot1.DP_3_D0;       
       }
    }
    __Pin { __Name = M00D1; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D1; __SlotChannel[2] = @Slot0.DP_2_D1; 
        __SlotChannel[3] = @Slot1.DP_1_D1; __SlotChannel[4] = @Slot1.DP_3_D1; 
       }
    }
    __Pin { __Name = M00D2; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D2; __SlotChannel[2] = @Slot0.DP_2_D2; 
        __SlotChannel[3] = @Slot1.DP_1_D2; __SlotChannel[4] = @Slot1.DP_3_D2; 
       }
    }
    __Pin { __Name = M00D3; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D3; __SlotChannel[2] = @Slot0.DP_2_D3; 
        __SlotChannel[3] = @Slot1.DP_1_D3; __SlotChannel[4] = @Slot1.DP_3_D3; 
       }
    }
    __Pin { __Name = M00D4; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D4; __SlotChannel[2] = @Slot0.DP_2_D4; 
        __SlotChannel[3] = @Slot1.DP_1_D4; __SlotChannel[4] = @Slot1.DP_3_D4; 
       }
    }
    __Pin { __Name = M00D5; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D5; __SlotChannel[2] = @Slot0.DP_2_D5; 
        __SlotChannel[3] = @Slot1.DP_1_D5; __SlotChannel[4] = @Slot1.DP_3_D5; 
       }
    }
    __Pin { __Name = M00D6; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D6; __SlotChannel[2] = @Slot0.DP_2_D6; 
        __SlotChannel[3] = @Slot1.DP_1_D6; __SlotChannel[4] = @Slot1.DP_3_D6; 
       }
    }
    __Pin { __Name = M00D7; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D7; __SlotChannel[2] = @Slot0.DP_2_D7; 
        __SlotChannel[3] = @Slot1.DP_1_D7; __SlotChannel[4] = @Slot1.DP_3_D7; 
       }
    }
    __Pin { __Name = M00D8; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D8; __SlotChannel[2] = @Slot0.DP_2_D8; 
        __SlotChannel[3] = @Slot1.DP_1_D8; __SlotChannel[4] = @Slot1.DP_3_D8; 
       }
    }
    __Pin { __Name = M00D9; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D9; __SlotChannel[2] = @Slot0.DP_2_D9; 
        __SlotChannel[3] = @Slot1.DP_1_D9; __SlotChannel[4] = @Slot1.DP_3_D9; 
       }
    }
    __Pin { __Name = M00CP; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_CP; __SlotChannel[2] = @Slot0.DP_2_CP; 
        __SlotChannel[3] = @Slot1.DP_1_CP; __SlotChannel[4] = @Slot1.DP_3_CP; 
       }
    }
    __Pin { __Name = M00CN; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_CN; __SlotChannel[2] = @Slot0.DP_2_CN; 
        __SlotChannel[3] = @Slot1.DP_1_CN; __SlotChannel[4] = @Slot1.DP_3_CN; 
       }
    }
    __Pin { __Name = D0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" }; 
       __SlotChannel[1] = @Slot0.DP_0;  __SlotChannel[2] = @Slot0.DP_16; 
       __SlotChannel[3] = @Slot1.DP_32; __SlotChannel[4] = @Slot1.DP_48; 
       }
    }
    __Pin { __Name = D0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" }; 
       __SlotChannel[1] = @Slot0.DP_1;  __SlotChannel[2] = @Slot0.DP_17; 
       __SlotChannel[3] = @Slot1.DP_33; __SlotChannel[4] = @Slot1.DP_49; 
       }
    }
    __Pin { __Name = D0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_2;  __SlotChannel[2] = @Slot0.DP_18; 
        __SlotChannel[3] = @Slot1.DP_34; __SlotChannel[4] = @Slot1.DP_50; 
       }
    }
    __Pin { __Name = D0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_3;  __SlotChannel[2] = @Slot0.DP_19; 
        __SlotChannel[3] = @Slot1.DP_35; __SlotChannel[4] = @Slot1.DP_51; 
       }
    }
    __Pin { __Name = D0004; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_4; __SlotChannel[2] = @Slot0.DP_20; 
        __SlotChannel[3] = @Slot1.DP_36; __SlotChannel[4] = @Slot1.DP_52; 
       }
    }
    __Pin { __Name = D0005; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_5;  __SlotChannel[2] = @Slot0.DP_21; 
        __SlotChannel[3] = @Slot1.DP_37; __SlotChannel[4] = @Slot1.DP_53; 
       }
    }
    __Pin { __Name = D0006; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_6;  __SlotChannel[2] = @Slot0.DP_22; 
        __SlotChannel[3] = @Slot1.DP_38; __SlotChannel[4] = @Slot1.DP_54; 
       }
    }
    __Pin { __Name = D0007; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_7;  __SlotChannel[2] = @Slot0.DP_23; 
        __SlotChannel[3] = @Slot1.DP_39; __SlotChannel[4] = @Slot1.DP_55; 
       }
    }
    __Pin { __Name = D0008; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_8;  __SlotChannel[2] = @Slot0.DP_24; 
        __SlotChannel[3] = @Slot1.DP_40; __SlotChannel[4] = @Slot1.DP_56; 
       }
    }
    __Pin { __Name = D0009; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_9;  __SlotChannel[2] = @Slot0.DP_25; 
        __SlotChannel[3] = @Slot1.DP_41; __SlotChannel[4] = @Slot1.DP_57; 
       }
    }
    __Pin { __Name = D0010; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_10; __SlotChannel[2] = @Slot0.DP_26; 
        __SlotChannel[3] = @Slot1.DP_42; __SlotChannel[4] = @Slot1.DP_58; 
       }
    }
    __Pin { __Name = D0011; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_11; __SlotChannel[2] = @Slot0.DP_27; 
        __SlotChannel[3] = @Slot1.DP_43; __SlotChannel[4] = @Slot1.DP_59; 
       }
    }
    __Pin { __Name = D0012; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_12; __SlotChannel[2] = @Slot0.DP_28; 
        __SlotChannel[3] = @Slot1.DP_44; __SlotChannel[4] = @Slot1.DP_60; 
       }
    }
    __Pin { __Name = D0013; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_13; __SlotChannel[2] = @Slot0.DP_29; 
        __SlotChannel[3] = @Slot1.DP_45; __SlotChannel[4] = @Slot1.DP_61; 
       }
    }
    __Pin { __Name = D0014; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_14; __SlotChannel[2] = @Slot0.DP_30; 
        __SlotChannel[3] = @Slot1.DP_46; __SlotChannel[4] = @Slot1.DP_62; 
       }
    }
    __Pin { __Name = D0015; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_15; __SlotChannel[2] = @Slot0.DP_31; 
        __SlotChannel[3] = @Slot1.DP_47; __SlotChannel[4] = @Slot1.DP_63; 
       }
    }
    __Pin { __Name = G0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_0;  __SlotChannel[2] = @Slot0.DP_32; 
        __SlotChannel[3] = @Slot1.DP_64; __SlotChannel[4] = @Slot1.DP_96; 
       }
    }
    __Pin { __Name = G0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_1;  __SlotChannel[2] = @Slot0.DP_33; 
        __SlotChannel[3] = @Slot1.DP_65; __SlotChannel[4] = @Slot1.DP_97; 
       }
    }
    __Pin { __Name = G0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_2;  __SlotChannel[2] = @Slot0.DP_34; 
        __SlotChannel[3] = @Slot1.DP_66; __SlotChannel[4] = @Slot1.DP_98; 
       }
    }
    __Pin { __Name = G0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_3;  __SlotChannel[2] = @Slot0.DP_35; 
        __SlotChannel[3] = @Slot1.DP_67; __SlotChannel[4] = @Slot1.DP_99; 
       }
    }
    __Pin { __Name = G0004; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_4;  __SlotChannel[2] = @Slot0.DP_36; 
        __SlotChannel[3] = @Slot1.DP_68; __SlotChannel[4] = @Slot1.DP_100; 
       }
    }
    __Pin { __Name = G0005; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_5;  __SlotChannel[2] = @Slot0.DP_37; 
        __SlotChannel[3] = @Slot1.DP_69; __SlotChannel[4] = @Slot1.DP_101; 
       }
    }
    __Pin { __Name = G0006; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_6;  __SlotChannel[2] = @Slot0.DP_38; 
        __SlotChannel[3] = @Slot1.DP_70; __SlotChannel[4] = @Slot1.DP_102; 
       }
    }
    __Pin { __Name = G0007; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_7;  __SlotChannel[2] = @Slot0.DP_39; 
        __SlotChannel[3] = @Slot1.DP_71; __SlotChannel[4] = @Slot1.DP_103; 
       }
    }
    __Pin { __Name = G0008; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_8;  __SlotChannel[2] = @Slot0.DP_40; 
        __SlotChannel[3] = @Slot1.DP_72; __SlotChannel[4] = @Slot1.DP_104; 
       }
    }
    __Pin { __Name = G0009; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_9;  __SlotChannel[2] = @Slot0.DP_41; 
        __SlotChannel[3] = @Slot1.DP_73; __SlotChannel[4] = @Slot1.DP_105; 
       }
    }
    __Pin { __Name = G0010; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_10; __SlotChannel[2] = @Slot0.DP_42; 
        __SlotChannel[3] = @Slot1.DP_74; __SlotChannel[4] = @Slot1.DP_106; 
       }
    }
    __Pin { __Name = G0011; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_11; __SlotChannel[2] = @Slot0.DP_43; 
        __SlotChannel[3] = @Slot1.DP_75; __SlotChannel[4] = @Slot1.DP_107; 
       }
    }
    __Pin { __Name = G0012; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_12; __SlotChannel[2] = @Slot0.DP_44; 
        __SlotChannel[3] = @Slot1.DP_76; __SlotChannel[4] = @Slot1.DP_108; 
       }
    }
    __Pin { __Name = G0013; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_13; __SlotChannel[2] = @Slot0.DP_45; 
        __SlotChannel[3] = @Slot1.DP_77; __SlotChannel[4] = @Slot1.DP_109; 
       }
    }
    __Pin { __Name = G0014; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_14; __SlotChannel[2] = @Slot0.DP_46; 
        __SlotChannel[3] = @Slot1.DP_78; __SlotChannel[4] = @Slot1.DP_110; 
       }
    }
    __Pin { __Name = G0015; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_15; __SlotChannel[2] = @Slot0.DP_47; 
        __SlotChannel[3] = @Slot1.DP_79; __SlotChannel[4] = @Slot1.DP_111; 
       }
    }
    __Pin { __Name = G0016; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_16; __SlotChannel[2] = @Slot0.DP_48; 
        __SlotChannel[3] = @Slot1.DP_80; __SlotChannel[4] = @Slot1.DP_112; 
       }
    }
    __Pin { __Name = G0017; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_17; __SlotChannel[2] = @Slot0.DP_49; 
        __SlotChannel[3] = @Slot1.DP_81; __SlotChannel[4] = @Slot1.DP_113; 
       }
    }
    __Pin { __Name = G0018; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_18; __SlotChannel[2] = @Slot0.DP_50; 
        __SlotChannel[3] = @Slot1.DP_82; __SlotChannel[4] = @Slot1.DP_114; 
       }
    }
    __Pin { __Name = G0019; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_19; __SlotChannel[2] = @Slot0.DP_51; 
        __SlotChannel[3] = @Slot1.DP_83; __SlotChannel[4] = @Slot1.DP_115; 
       }
    }
    __Pin { __Name = G0020; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_20; __SlotChannel[2] = @Slot0.DP_52; 
        __SlotChannel[3] = @Slot1.DP_84; __SlotChannel[4] = @Slot1.DP_116; 
       }
    }
    __Pin { __Name = G0021; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_21; __SlotChannel[2] = @Slot0.DP_53; 
        __SlotChannel[3] = @Slot1.DP_85; __SlotChannel[4] = @Slot1.DP_117; 
       }
    }
    __Pin { __Name = G0022; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_22; __SlotChannel[2] = @Slot0.DP_54; 
        __SlotChannel[3] = @Slot1.DP_86; __SlotChannel[4] = @Slot1.DP_118; 
       }
    }
    __Pin { __Name = G0023; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_23; __SlotChannel[2] = @Slot0.DP_55; 
        __SlotChannel[3] = @Slot1.DP_87; __SlotChannel[4] = @Slot1.DP_119; 
       }
    }
    __Pin { __Name = G0024; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_24; __SlotChannel[2] = @Slot0.DP_56; 
        __SlotChannel[3] = @Slot1.DP_88; __SlotChannel[4] = @Slot1.DP_120; 
       }
    }
    __Pin { __Name = G0025; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_25; __SlotChannel[2] = @Slot0.DP_57; 
        __SlotChannel[3] = @Slot1.DP_89; __SlotChannel[4] = @Slot1.DP_121; 
       }
    }
    __Pin { __Name = G0026; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_26; __SlotChannel[2] = @Slot0.DP_58; 
        __SlotChannel[3] = @Slot1.DP_90; __SlotChannel[4] = @Slot1.DP_122; 
       }
    }
    __Pin { __Name = G0027; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_27; __SlotChannel[2] = @Slot0.DP_59; 
        __SlotChannel[3] = @Slot1.DP_91; __SlotChannel[4] = @Slot1.DP_123; 
       }
    }
    __Pin { __Name = G0028; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_28; __SlotChannel[2] = @Slot0.DP_60; 
        __SlotChannel[3] = @Slot1.DP_92; __SlotChannel[4] = @Slot1.DP_124; 
       }
    }
    __Pin { __Name = G0029; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_29; __SlotChannel[2] = @Slot0.DP_61; 
        __SlotChannel[3] = @Slot1.DP_93; __SlotChannel[4] = @Slot1.DP_125; 
       }
    }
    __Pin { __Name = G0030; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_30; __SlotChannel[2] = @Slot0.DP_62; 
        __SlotChannel[3] = @Slot1.DP_94; __SlotChannel[4] = @Slot1.DP_126; 
       }
    }
    __Pin { __Name = G0031; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_31; __SlotChannel[2] = @Slot0.DP_63; 
        __SlotChannel[3] = @Slot1.DP_95; __SlotChannel[4] = @Slot1.DP_127; 
       }
    }
    __Pin { __Name = GEN0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot2.DP_0;  __SlotChannel[2] = @Slot2.DP_4; 
        __SlotChannel[3] = @Slot2.DP_8;  __SlotChannel[4] = @Slot2.DP_12; 
       }
    }
    __Pin { __Name = GEN0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot2.DP_1;  __SlotChannel[2] = @Slot2.DP_5; 
        __SlotChannel[3] = @Slot2.DP_9;  __SlotChannel[4] = @Slot2.DP_13; 
       }
    }
    __Pin { __Name = GEN0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot2.DP_2;  __SlotChannel[2] = @Slot2.DP_6; 
        __SlotChannel[3] = @Slot2.DP_10; __SlotChannel[4] = @Slot2.DP_14; 
       }
    }
    __Pin { __Name = GEN0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot2.DP_3;  __SlotChannel[2] = @Slot2.DP_7; 
        __SlotChannel[3] = @Slot2.DP_11; __SlotChannel[4] = @Slot2.DP_15; 
       }
    }
    __Pin { __Name = Gen0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0004; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0005; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0006; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0007; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0008; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0009; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0010; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0011; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0012; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0013; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0014; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0015; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = HDVIPower; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = Type_Power; 
        __Connection[0] { __Instrument { "HDVI" }; 
        __SlotChannel[1] = Slot8.VI_1; __SlotChannel[2] = Slot8.VI_2; 
        __SlotChannel[3] = Slot8.VI_3; __SlotChannel[4] = Slot8.VI_4; 
        }
    }
    __Pin { __Name = DPSPower; __XCoord = (0,0); __Shape = 0; __PinType = PTPOWER_ASYM; 
        __Connection[0] { __Instrument { "DPS16" }; 
        __SlotChannel[1] = Slot10.VI_1; __SlotChannel[2] = Slot10.VI_2; 
         __SlotChannel[3] = Slot10.VI_3; __SlotChannel[4] = Slot10.VI_4; 
        }
    }

    __Pin { __Name = VISDCRef; __XCoord = (0,0); __Shape = 0; __PinType = PTVI; 
        __Connection[0] { __Instrument { "VIS16" }; 
        __SlotChannel[1] = Slot11.VI_1; __SlotChannel[2] = Slot11.VI_2;
        __SlotChannel[3] = Slot11.VI_3; __SlotChannel[4] = Slot11.VI_4;
        }
    }
    __MaxSite = 4;
    __SyncToConfig = __True;
}


__AdapterBoard AdapterBoard_4Sites_S0 {
    __Pin { __Name = M00D0; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" }; 
        __SlotChannel[1] = @Slot0.DP_0_D0; __SlotChannel[2] = @Slot0.DP_2_D0; 
        __SlotChannel[3] = @Slot0.DP_1_D0; __SlotChannel[4] = @Slot0.DP_3_D0;
       }
    }
    __Pin { __Name = M00D1; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D1; __SlotChannel[2] = @Slot0.DP_2_D1; 
        __SlotChannel[3] = @Slot0.DP_1_D1; __SlotChannel[4] = @Slot0.DP_3_D1; 
       }
    }
    __Pin { __Name = M00D2; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D2; __SlotChannel[2] = @Slot0.DP_2_D2; 
        __SlotChannel[3] = @Slot0.DP_1_D2; __SlotChannel[4] = @Slot0.DP_3_D2; 
       }
    }
    __Pin { __Name = M00D3; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D3; __SlotChannel[2] = @Slot0.DP_2_D3; 
        __SlotChannel[3] = @Slot0.DP_1_D3; __SlotChannel[4] = @Slot0.DP_3_D3; 
       }
    }
    __Pin { __Name = M00D4; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D4; __SlotChannel[2] = @Slot0.DP_2_D4; 
        __SlotChannel[3] = @Slot0.DP_1_D4; __SlotChannel[4] = @Slot0.DP_3_D4; 
       }
    }
    __Pin { __Name = M00D5; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D5; __SlotChannel[2] = @Slot0.DP_2_D5; 
        __SlotChannel[3] = @Slot0.DP_1_D5; __SlotChannel[4] = @Slot0.DP_3_D5; 
       }
    }
    __Pin { __Name = M00D6; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D6; __SlotChannel[2] = @Slot0.DP_2_D6; 
        __SlotChannel[3] = @Slot0.DP_1_D6; __SlotChannel[4] = @Slot0.DP_3_D6; 
       }
    }
    __Pin { __Name = M00D7; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D7; __SlotChannel[2] = @Slot0.DP_2_D7; 
        __SlotChannel[3] = @Slot0.DP_1_D7; __SlotChannel[4] = @Slot0.DP_3_D7; 
       }
    }
    __Pin { __Name = M00D8; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D8; __SlotChannel[2] = @Slot0.DP_2_D8; 
        __SlotChannel[3] = @Slot0.DP_1_D8; __SlotChannel[4] = @Slot0.DP_3_D8; 
       }
    }
    __Pin { __Name = M00D9; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D9; __SlotChannel[2] = @Slot0.DP_2_D9; 
        __SlotChannel[3] = @Slot0.DP_1_D9; __SlotChannel[4] = @Slot0.DP_3_D9; 
       }
    }
    __Pin { __Name = M00CP; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_CP; __SlotChannel[2] = @Slot0.DP_2_CP; 
        __SlotChannel[3] = @Slot0.DP_1_CP; __SlotChannel[4] = @Slot0.DP_3_CP; 
       }
    }
    __Pin { __Name = M00CN; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_CN; __SlotChannel[2] = @Slot0.DP_2_CN; 
        __SlotChannel[3] = @Slot0.DP_1_CN; __SlotChannel[4] = @Slot0.DP_3_CN; 
       }
    }
    __Pin { __Name = D0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" }; 
       __SlotChannel[1] = @Slot0.DP_0;  __SlotChannel[2] = @Slot0.DP_16; 
       __SlotChannel[3] = @Slot0.DP_32; __SlotChannel[4] = @Slot0.DP_48; 
       }
    }
    __Pin { __Name = D0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" }; 
       __SlotChannel[1] = @Slot0.DP_1;  __SlotChannel[2] = @Slot0.DP_17; 
       __SlotChannel[3] = @Slot0.DP_33; __SlotChannel[4] = @Slot0.DP_49; 
       }
    }
    __Pin { __Name = D0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_2;  __SlotChannel[2] = @Slot0.DP_18; 
        __SlotChannel[3] = @Slot0.DP_34; __SlotChannel[4] = @Slot0.DP_50; 
       }
    }
    __Pin { __Name = D0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_3;  __SlotChannel[2] = @Slot0.DP_19; 
        __SlotChannel[3] = @Slot0.DP_35; __SlotChannel[4] = @Slot0.DP_51; 
       }
    }
    __Pin { __Name = D0004; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_4; __SlotChannel[2] = @Slot0.DP_20; 
        __SlotChannel[3] = @Slot0.DP_36; __SlotChannel[4] = @Slot0.DP_52; 
       }
    }
    __Pin { __Name = D0005; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_5;  __SlotChannel[2] = @Slot0.DP_21; 
        __SlotChannel[3] = @Slot0.DP_37; __SlotChannel[4] = @Slot0.DP_53; 
       }
    }
    __Pin { __Name = D0006; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_6;  __SlotChannel[2] = @Slot0.DP_22; 
        __SlotChannel[3] = @Slot0.DP_38; __SlotChannel[4] = @Slot0.DP_54; 
       }
    }
    __Pin { __Name = D0007; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_7;  __SlotChannel[2] = @Slot0.DP_23; 
        __SlotChannel[3] = @Slot0.DP_39; __SlotChannel[4] = @Slot0.DP_55; 
       }
    }
    __Pin { __Name = D0008; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_8;  __SlotChannel[2] = @Slot0.DP_24; 
        __SlotChannel[3] = @Slot0.DP_40; __SlotChannel[4] = @Slot0.DP_56; 
       }
    }
    __Pin { __Name = D0009; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_9;  __SlotChannel[2] = @Slot0.DP_25; 
        __SlotChannel[3] = @Slot0.DP_41; __SlotChannel[4] = @Slot0.DP_57; 
       }
    }
    __Pin { __Name = D0010; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_10; __SlotChannel[2] = @Slot0.DP_26; 
        __SlotChannel[3] = @Slot0.DP_42; __SlotChannel[4] = @Slot0.DP_58; 
       }
    }
    __Pin { __Name = D0011; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_11; __SlotChannel[2] = @Slot0.DP_27; 
        __SlotChannel[3] = @Slot0.DP_43; __SlotChannel[4] = @Slot0.DP_59; 
       }
    }
    __Pin { __Name = D0012; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_12; __SlotChannel[2] = @Slot0.DP_28; 
        __SlotChannel[3] = @Slot0.DP_44; __SlotChannel[4] = @Slot0.DP_60; 
       }
    }
    __Pin { __Name = D0013; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_13; __SlotChannel[2] = @Slot0.DP_29; 
        __SlotChannel[3] = @Slot0.DP_45; __SlotChannel[4] = @Slot0.DP_61; 
       }
    }
    __Pin { __Name = D0014; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_14; __SlotChannel[2] = @Slot0.DP_30; 
        __SlotChannel[3] = @Slot0.DP_46; __SlotChannel[4] = @Slot0.DP_62; 
       }
    }
    __Pin { __Name = D0015; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_15; __SlotChannel[2] = @Slot0.DP_31; 
        __SlotChannel[3] = @Slot0.DP_47; __SlotChannel[4] = @Slot0.DP_63; 
       }
    }
    __Pin { __Name = G0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_0;  __SlotChannel[2] = @Slot0.DP_32; 
        __SlotChannel[3] = @Slot0.DP_64; __SlotChannel[4] = @Slot0.DP_96; 
       }
    }
    __Pin { __Name = G0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_1;  __SlotChannel[2] = @Slot0.DP_33; 
        __SlotChannel[3] = @Slot0.DP_65; __SlotChannel[4] = @Slot0.DP_97; 
       }
    }
    __Pin { __Name = G0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_2;  __SlotChannel[2] = @Slot0.DP_34; 
        __SlotChannel[3] = @Slot0.DP_66; __SlotChannel[4] = @Slot0.DP_98; 
       }
    }
    __Pin { __Name = G0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_3;  __SlotChannel[2] = @Slot0.DP_35; 
        __SlotChannel[3] = @Slot0.DP_67; __SlotChannel[4] = @Slot0.DP_99; 
       }
    }
    __Pin { __Name = G0004; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_4;  __SlotChannel[2] = @Slot0.DP_36; 
        __SlotChannel[3] = @Slot0.DP_68; __SlotChannel[4] = @Slot0.DP_100; 
       }
    }
    __Pin { __Name = G0005; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_5;  __SlotChannel[2] = @Slot0.DP_37; 
        __SlotChannel[3] = @Slot0.DP_69; __SlotChannel[4] = @Slot0.DP_101; 
       }
    }
    __Pin { __Name = G0006; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_6;  __SlotChannel[2] = @Slot0.DP_38; 
        __SlotChannel[3] = @Slot0.DP_70; __SlotChannel[4] = @Slot0.DP_102; 
       }
    }
    __Pin { __Name = G0007; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_7;  __SlotChannel[2] = @Slot0.DP_39; 
        __SlotChannel[3] = @Slot0.DP_71; __SlotChannel[4] = @Slot0.DP_103; 
       }
    }
    __Pin { __Name = G0008; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_8;  __SlotChannel[2] = @Slot0.DP_40; 
        __SlotChannel[3] = @Slot0.DP_72; __SlotChannel[4] = @Slot0.DP_104; 
       }
    }
    __Pin { __Name = G0009; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_9;  __SlotChannel[2] = @Slot0.DP_41; 
        __SlotChannel[3] = @Slot0.DP_73; __SlotChannel[4] = @Slot0.DP_105; 
       }
    }
    __Pin { __Name = G0010; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_10; __SlotChannel[2] = @Slot0.DP_42; 
        __SlotChannel[3] = @Slot0.DP_74; __SlotChannel[4] = @Slot0.DP_106; 
       }
    }
    __Pin { __Name = G0011; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_11; __SlotChannel[2] = @Slot0.DP_43; 
        __SlotChannel[3] = @Slot0.DP_75; __SlotChannel[4] = @Slot0.DP_107; 
       }
    }
    __Pin { __Name = G0012; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_12; __SlotChannel[2] = @Slot0.DP_44; 
        __SlotChannel[3] = @Slot0.DP_76; __SlotChannel[4] = @Slot0.DP_108; 
       }
    }
    __Pin { __Name = G0013; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_13; __SlotChannel[2] = @Slot0.DP_45; 
        __SlotChannel[3] = @Slot0.DP_77; __SlotChannel[4] = @Slot0.DP_109; 
       }
    }
    __Pin { __Name = G0014; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_14; __SlotChannel[2] = @Slot0.DP_46; 
        __SlotChannel[3] = @Slot0.DP_78; __SlotChannel[4] = @Slot0.DP_110; 
       }
    }
    __Pin { __Name = G0015; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_15; __SlotChannel[2] = @Slot0.DP_47; 
        __SlotChannel[3] = @Slot0.DP_79; __SlotChannel[4] = @Slot0.DP_111; 
       }
    }
    __Pin { __Name = G0016; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_16; __SlotChannel[2] = @Slot0.DP_48; 
        __SlotChannel[3] = @Slot0.DP_80; __SlotChannel[4] = @Slot0.DP_112; 
       }
    }
    __Pin { __Name = G0017; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_17; __SlotChannel[2] = @Slot0.DP_49; 
        __SlotChannel[3] = @Slot0.DP_81; __SlotChannel[4] = @Slot0.DP_113; 
       }
    }
    __Pin { __Name = G0018; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_18; __SlotChannel[2] = @Slot0.DP_50; 
        __SlotChannel[3] = @Slot0.DP_82; __SlotChannel[4] = @Slot0.DP_114; 
       }
    }
    __Pin { __Name = G0019; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_19; __SlotChannel[2] = @Slot0.DP_51; 
        __SlotChannel[3] = @Slot0.DP_83; __SlotChannel[4] = @Slot0.DP_115; 
       }
    }
    __Pin { __Name = G0020; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_20; __SlotChannel[2] = @Slot0.DP_52; 
        __SlotChannel[3] = @Slot0.DP_84; __SlotChannel[4] = @Slot0.DP_116; 
       }
    }
    __Pin { __Name = G0021; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_21; __SlotChannel[2] = @Slot0.DP_53; 
        __SlotChannel[3] = @Slot0.DP_85; __SlotChannel[4] = @Slot0.DP_117; 
       }
    }
    __Pin { __Name = G0022; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_22; __SlotChannel[2] = @Slot0.DP_54; 
        __SlotChannel[3] = @Slot0.DP_86; __SlotChannel[4] = @Slot0.DP_118; 
       }
    }
    __Pin { __Name = G0023; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_23; __SlotChannel[2] = @Slot0.DP_55; 
        __SlotChannel[3] = @Slot0.DP_87; __SlotChannel[4] = @Slot0.DP_119; 
       }
    }
    __Pin { __Name = G0024; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_24; __SlotChannel[2] = @Slot0.DP_56; 
        __SlotChannel[3] = @Slot0.DP_88; __SlotChannel[4] = @Slot0.DP_120; 
       }
    }
    __Pin { __Name = G0025; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_25; __SlotChannel[2] = @Slot0.DP_57; 
        __SlotChannel[3] = @Slot0.DP_89; __SlotChannel[4] = @Slot0.DP_121; 
       }
    }
    __Pin { __Name = G0026; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_26; __SlotChannel[2] = @Slot0.DP_58; 
        __SlotChannel[3] = @Slot0.DP_90; __SlotChannel[4] = @Slot0.DP_122; 
       }
    }
    __Pin { __Name = G0027; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_27; __SlotChannel[2] = @Slot0.DP_59; 
        __SlotChannel[3] = @Slot0.DP_91; __SlotChannel[4] = @Slot0.DP_123; 
       }
    }
    __Pin { __Name = G0028; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_28; __SlotChannel[2] = @Slot0.DP_60; 
        __SlotChannel[3] = @Slot0.DP_92; __SlotChannel[4] = @Slot0.DP_124; 
       }
    }
    __Pin { __Name = G0029; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_29; __SlotChannel[2] = @Slot0.DP_61; 
        __SlotChannel[3] = @Slot0.DP_93; __SlotChannel[4] = @Slot0.DP_125; 
       }
    }
    __Pin { __Name = G0030; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_30; __SlotChannel[2] = @Slot0.DP_62; 
        __SlotChannel[3] = @Slot0.DP_94; __SlotChannel[4] = @Slot0.DP_126; 
       }
    }
    __Pin { __Name = G0031; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_31; __SlotChannel[2] = @Slot0.DP_63; 
        __SlotChannel[3] = @Slot0.DP_95; __SlotChannel[4] = @Slot0.DP_127; 
       }
    }
    __Pin { __Name = GEN0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot2.DP_0;  __SlotChannel[2] = @Slot2.DP_4; 
        __SlotChannel[3] = @Slot2.DP_8;  __SlotChannel[4] = @Slot2.DP_12; 
       }
    }
    __Pin { __Name = GEN0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot2.DP_1;  __SlotChannel[2] = @Slot2.DP_5; 
        __SlotChannel[3] = @Slot2.DP_9;  __SlotChannel[4] = @Slot2.DP_13; 
       }
    }
    __Pin { __Name = GEN0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot2.DP_2;  __SlotChannel[2] = @Slot2.DP_6; 
        __SlotChannel[3] = @Slot2.DP_10; __SlotChannel[4] = @Slot2.DP_14; 
       }
    }
    __Pin { __Name = GEN0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot2.DP_3;  __SlotChannel[2] = @Slot2.DP_7; 
        __SlotChannel[3] = @Slot2.DP_11; __SlotChannel[4] = @Slot2.DP_15; 
       }
    }
    __Pin { __Name = Gen0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0004; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0005; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0006; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0007; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0008; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0009; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0010; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0011; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0012; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0013; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0014; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0015; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = HDVIPower; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = Type_Power; 
       __Connection[0] { __Instrument { "HDVI" }; 
         __SlotChannel[1] = Slot8.VI_1; __SlotChannel[2] = Slot8.VI_2; 
         __SlotChannel[3] = Slot8.VI_3; __SlotChannel[4] = Slot8.VI_4; 
        }
    }
    __Pin { __Name = DPSPower; __XCoord = (0,0); __Shape = 0; __PinType = PTPOWER_ASYM; 
       __Connection[0] { __Instrument { "DPS16" }; 
         __SlotChannel[1] = Slot10.VI_1; __SlotChannel[2] = Slot10.VI_2; 
          __SlotChannel[3] = Slot10.VI_3; __SlotChannel[4] = Slot10.VI_4; 
         }
    }
    __Pin { __Name = VISDCRef; __XCoord = (0,0); __Shape = 0; __PinType = PTVI; 
       __Connection[0] { __Instrument { "VIS16" }; 
        __SlotChannel[1] = Slot11.VI_1; __SlotChannel[2] = Slot11.VI_2;
        __SlotChannel[3] = Slot11.VI_3; __SlotChannel[4] = Slot11.VI_4;
         }
    }
    __MaxSite = 4;
    __SyncToConfig = __True;
}


__AdapterBoard AdapterBoard_4Sites_S1 {
    __Pin { __Name = M00D0; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" }; 
        __SlotChannel[1] = @Slot1.DP_0_D0; __SlotChannel[2] = @Slot1.DP_2_D0; 
        __SlotChannel[3] = @Slot1.DP_1_D0; __SlotChannel[4] = @Slot1.DP_3_D0;
       }
    }
    __Pin { __Name = M00D1; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot1.DP_0_D1; __SlotChannel[2] = @Slot1.DP_2_D1; 
        __SlotChannel[3] = @Slot1.DP_1_D1; __SlotChannel[4] = @Slot1.DP_3_D1; 
       }
    }
    __Pin { __Name = M00D2; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot1.DP_0_D2; __SlotChannel[2] = @Slot1.DP_2_D2; 
        __SlotChannel[3] = @Slot1.DP_1_D2; __SlotChannel[4] = @Slot1.DP_3_D2; 
       }
    }
    __Pin { __Name = M00D3; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot1.DP_0_D3; __SlotChannel[2] = @Slot1.DP_2_D3; 
        __SlotChannel[3] = @Slot1.DP_1_D3; __SlotChannel[4] = @Slot1.DP_3_D3; 
       }
    }
    __Pin { __Name = M00D4; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot1.DP_0_D4; __SlotChannel[2] = @Slot1.DP_2_D4; 
        __SlotChannel[3] = @Slot1.DP_1_D4; __SlotChannel[4] = @Slot1.DP_3_D4; 
       }
    }
    __Pin { __Name = M00D5; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot1.DP_0_D5; __SlotChannel[2] = @Slot1.DP_2_D5; 
        __SlotChannel[3] = @Slot1.DP_1_D5; __SlotChannel[4] = @Slot1.DP_3_D5; 
       }
    }
    __Pin { __Name = M00D6; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot1.DP_0_D6; __SlotChannel[2] = @Slot1.DP_2_D6; 
        __SlotChannel[3] = @Slot1.DP_1_D6; __SlotChannel[4] = @Slot1.DP_3_D6; 
       }
    }
    __Pin { __Name = M00D7; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot1.DP_0_D7; __SlotChannel[2] = @Slot1.DP_2_D7; 
        __SlotChannel[3] = @Slot1.DP_1_D7; __SlotChannel[4] = @Slot1.DP_3_D7; 
       }
    }
    __Pin { __Name = M00D8; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot1.DP_0_D8; __SlotChannel[2] = @Slot1.DP_2_D8; 
        __SlotChannel[3] = @Slot1.DP_1_D8; __SlotChannel[4] = @Slot1.DP_3_D8; 
       }
    }
    __Pin { __Name = M00D9; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot1.DP_0_D9; __SlotChannel[2] = @Slot1.DP_2_D9; 
        __SlotChannel[3] = @Slot1.DP_1_D9; __SlotChannel[4] = @Slot1.DP_3_D9; 
       }
    }
    __Pin { __Name = M00CP; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot1.DP_0_CP; __SlotChannel[2] = @Slot1.DP_2_CP; 
        __SlotChannel[3] = @Slot1.DP_1_CP; __SlotChannel[4] = @Slot1.DP_3_CP; 
       }
    }
    __Pin { __Name = M00CN; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot1.DP_0_CN; __SlotChannel[2] = @Slot1.DP_2_CN; 
        __SlotChannel[3] = @Slot1.DP_1_CN; __SlotChannel[4] = @Slot1.DP_3_CN; 
       }
    }
    __Pin { __Name = D0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" }; 
       __SlotChannel[1] = @Slot1.DP_0;  __SlotChannel[2] = @Slot1.DP_16; 
       __SlotChannel[3] = @Slot1.DP_32; __SlotChannel[4] = @Slot1.DP_48; 
       }
    }
    __Pin { __Name = D0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" }; 
       __SlotChannel[1] = @Slot1.DP_1;  __SlotChannel[2] = @Slot1.DP_17; 
       __SlotChannel[3] = @Slot1.DP_33; __SlotChannel[4] = @Slot1.DP_49; 
       }
    }
    __Pin { __Name = D0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot1.DP_2;  __SlotChannel[2] = @Slot1.DP_18; 
        __SlotChannel[3] = @Slot1.DP_34; __SlotChannel[4] = @Slot1.DP_50; 
       }
    }
    __Pin { __Name = D0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot1.DP_3;  __SlotChannel[2] = @Slot1.DP_19; 
        __SlotChannel[3] = @Slot1.DP_35; __SlotChannel[4] = @Slot1.DP_51; 
       }
    }
    __Pin { __Name = D0004; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot1.DP_4; __SlotChannel[2] = @Slot1.DP_20; 
        __SlotChannel[3] = @Slot1.DP_36; __SlotChannel[4] = @Slot1.DP_52; 
       }
    }
    __Pin { __Name = D0005; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot1.DP_5;  __SlotChannel[2] = @Slot1.DP_21; 
        __SlotChannel[3] = @Slot1.DP_37; __SlotChannel[4] = @Slot1.DP_53; 
       }
    }
    __Pin { __Name = D0006; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot1.DP_6;  __SlotChannel[2] = @Slot1.DP_22; 
        __SlotChannel[3] = @Slot1.DP_38; __SlotChannel[4] = @Slot1.DP_54; 
       }
    }
    __Pin { __Name = D0007; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot1.DP_7;  __SlotChannel[2] = @Slot1.DP_23; 
        __SlotChannel[3] = @Slot1.DP_39; __SlotChannel[4] = @Slot1.DP_55; 
       }
    }
    __Pin { __Name = D0008; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot1.DP_8;  __SlotChannel[2] = @Slot1.DP_24; 
        __SlotChannel[3] = @Slot1.DP_40; __SlotChannel[4] = @Slot1.DP_56; 
       }
    }
    __Pin { __Name = D0009; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot1.DP_9;  __SlotChannel[2] = @Slot1.DP_25; 
        __SlotChannel[3] = @Slot1.DP_41; __SlotChannel[4] = @Slot1.DP_57; 
       }
    }
    __Pin { __Name = D0010; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot1.DP_10; __SlotChannel[2] = @Slot1.DP_26; 
        __SlotChannel[3] = @Slot1.DP_42; __SlotChannel[4] = @Slot1.DP_58; 
       }
    }
    __Pin { __Name = D0011; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot1.DP_11; __SlotChannel[2] = @Slot1.DP_27; 
        __SlotChannel[3] = @Slot1.DP_43; __SlotChannel[4] = @Slot1.DP_59; 
       }
    }
    __Pin { __Name = D0012; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot1.DP_12; __SlotChannel[2] = @Slot1.DP_28; 
        __SlotChannel[3] = @Slot1.DP_44; __SlotChannel[4] = @Slot1.DP_60; 
       }
    }
    __Pin { __Name = D0013; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot1.DP_13; __SlotChannel[2] = @Slot1.DP_29; 
        __SlotChannel[3] = @Slot1.DP_45; __SlotChannel[4] = @Slot1.DP_61; 
       }
    }
    __Pin { __Name = D0014; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot1.DP_14; __SlotChannel[2] = @Slot1.DP_30; 
        __SlotChannel[3] = @Slot1.DP_46; __SlotChannel[4] = @Slot1.DP_62; 
       }
    }
    __Pin { __Name = D0015; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot1.DP_15; __SlotChannel[2] = @Slot1.DP_31; 
        __SlotChannel[3] = @Slot1.DP_47; __SlotChannel[4] = @Slot1.DP_63; 
       }
    }
    __Pin { __Name = G0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot1.DP_0;  __SlotChannel[2] = @Slot1.DP_32; 
        __SlotChannel[3] = @Slot1.DP_64; __SlotChannel[4] = @Slot1.DP_96; 
       }
    }
    __Pin { __Name = G0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot1.DP_1;  __SlotChannel[2] = @Slot1.DP_33; 
        __SlotChannel[3] = @Slot1.DP_65; __SlotChannel[4] = @Slot1.DP_97; 
       }
    }
    __Pin { __Name = G0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot1.DP_2;  __SlotChannel[2] = @Slot1.DP_34; 
        __SlotChannel[3] = @Slot1.DP_66; __SlotChannel[4] = @Slot1.DP_98; 
       }
    }
    __Pin { __Name = G0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot1.DP_3;  __SlotChannel[2] = @Slot1.DP_35; 
        __SlotChannel[3] = @Slot1.DP_67; __SlotChannel[4] = @Slot1.DP_99; 
       }
    }
    __Pin { __Name = G0004; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot1.DP_4;  __SlotChannel[2] = @Slot1.DP_36; 
        __SlotChannel[3] = @Slot1.DP_68; __SlotChannel[4] = @Slot1.DP_100; 
       }
    }
    __Pin { __Name = G0005; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot1.DP_5;  __SlotChannel[2] = @Slot1.DP_37; 
        __SlotChannel[3] = @Slot1.DP_69; __SlotChannel[4] = @Slot1.DP_101; 
       }
    }
    __Pin { __Name = G0006; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot1.DP_6;  __SlotChannel[2] = @Slot1.DP_38; 
        __SlotChannel[3] = @Slot1.DP_70; __SlotChannel[4] = @Slot1.DP_102; 
       }
    }
    __Pin { __Name = G0007; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot1.DP_7;  __SlotChannel[2] = @Slot1.DP_39; 
        __SlotChannel[3] = @Slot1.DP_71; __SlotChannel[4] = @Slot1.DP_103; 
       }
    }
    __Pin { __Name = G0008; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot1.DP_8;  __SlotChannel[2] = @Slot1.DP_40; 
        __SlotChannel[3] = @Slot1.DP_72; __SlotChannel[4] = @Slot1.DP_104; 
       }
    }
    __Pin { __Name = G0009; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot1.DP_9;  __SlotChannel[2] = @Slot1.DP_41; 
        __SlotChannel[3] = @Slot1.DP_73; __SlotChannel[4] = @Slot1.DP_105; 
       }
    }
    __Pin { __Name = G0010; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot1.DP_10; __SlotChannel[2] = @Slot1.DP_42; 
        __SlotChannel[3] = @Slot1.DP_74; __SlotChannel[4] = @Slot1.DP_106; 
       }
    }
    __Pin { __Name = G0011; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot1.DP_11; __SlotChannel[2] = @Slot1.DP_43; 
        __SlotChannel[3] = @Slot1.DP_75; __SlotChannel[4] = @Slot1.DP_107; 
       }
    }
    __Pin { __Name = G0012; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot1.DP_12; __SlotChannel[2] = @Slot1.DP_44; 
        __SlotChannel[3] = @Slot1.DP_76; __SlotChannel[4] = @Slot1.DP_108; 
       }
    }
    __Pin { __Name = G0013; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot1.DP_13; __SlotChannel[2] = @Slot1.DP_45; 
        __SlotChannel[3] = @Slot1.DP_77; __SlotChannel[4] = @Slot1.DP_109; 
       }
    }
    __Pin { __Name = G0014; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot1.DP_14; __SlotChannel[2] = @Slot1.DP_46; 
        __SlotChannel[3] = @Slot1.DP_78; __SlotChannel[4] = @Slot1.DP_110; 
       }
    }
    __Pin { __Name = G0015; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot1.DP_15; __SlotChannel[2] = @Slot1.DP_47; 
        __SlotChannel[3] = @Slot1.DP_79; __SlotChannel[4] = @Slot1.DP_111; 
       }
    }
    __Pin { __Name = G0016; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot1.DP_16; __SlotChannel[2] = @Slot1.DP_48; 
        __SlotChannel[3] = @Slot1.DP_80; __SlotChannel[4] = @Slot1.DP_112; 
       }
    }
    __Pin { __Name = G0017; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot1.DP_17; __SlotChannel[2] = @Slot1.DP_49; 
        __SlotChannel[3] = @Slot1.DP_81; __SlotChannel[4] = @Slot1.DP_113; 
       }
    }
    __Pin { __Name = G0018; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot1.DP_18; __SlotChannel[2] = @Slot1.DP_50; 
        __SlotChannel[3] = @Slot1.DP_82; __SlotChannel[4] = @Slot1.DP_114; 
       }
    }
    __Pin { __Name = G0019; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot1.DP_19; __SlotChannel[2] = @Slot1.DP_51; 
        __SlotChannel[3] = @Slot1.DP_83; __SlotChannel[4] = @Slot1.DP_115; 
       }
    }
    __Pin { __Name = G0020; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot1.DP_20; __SlotChannel[2] = @Slot1.DP_52; 
        __SlotChannel[3] = @Slot1.DP_84; __SlotChannel[4] = @Slot1.DP_116; 
       }
    }
    __Pin { __Name = G0021; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot1.DP_21; __SlotChannel[2] = @Slot1.DP_53; 
        __SlotChannel[3] = @Slot1.DP_85; __SlotChannel[4] = @Slot1.DP_117; 
       }
    }
    __Pin { __Name = G0022; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot1.DP_22; __SlotChannel[2] = @Slot1.DP_54; 
        __SlotChannel[3] = @Slot1.DP_86; __SlotChannel[4] = @Slot1.DP_118; 
       }
    }
    __Pin { __Name = G0023; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot1.DP_23; __SlotChannel[2] = @Slot1.DP_55; 
        __SlotChannel[3] = @Slot1.DP_87; __SlotChannel[4] = @Slot1.DP_119; 
       }
    }
    __Pin { __Name = G0024; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot1.DP_24; __SlotChannel[2] = @Slot1.DP_56; 
        __SlotChannel[3] = @Slot1.DP_88; __SlotChannel[4] = @Slot1.DP_120; 
       }
    }
    __Pin { __Name = G0025; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot1.DP_25; __SlotChannel[2] = @Slot1.DP_57; 
        __SlotChannel[3] = @Slot1.DP_89; __SlotChannel[4] = @Slot1.DP_121; 
       }
    }
    __Pin { __Name = G0026; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot1.DP_26; __SlotChannel[2] = @Slot1.DP_58; 
        __SlotChannel[3] = @Slot1.DP_90; __SlotChannel[4] = @Slot1.DP_122; 
       }
    }
    __Pin { __Name = G0027; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot1.DP_27; __SlotChannel[2] = @Slot1.DP_59; 
        __SlotChannel[3] = @Slot1.DP_91; __SlotChannel[4] = @Slot1.DP_123; 
       }
    }
    __Pin { __Name = G0028; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot1.DP_28; __SlotChannel[2] = @Slot1.DP_60; 
        __SlotChannel[3] = @Slot1.DP_92; __SlotChannel[4] = @Slot1.DP_124; 
       }
    }
    __Pin { __Name = G0029; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot1.DP_29; __SlotChannel[2] = @Slot1.DP_61; 
        __SlotChannel[3] = @Slot1.DP_93; __SlotChannel[4] = @Slot1.DP_125; 
       }
    }
    __Pin { __Name = G0030; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot1.DP_30; __SlotChannel[2] = @Slot1.DP_62; 
        __SlotChannel[3] = @Slot1.DP_94; __SlotChannel[4] = @Slot1.DP_126; 
       }
    }
    __Pin { __Name = G0031; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot1.DP_31; __SlotChannel[2] = @Slot1.DP_63; 
        __SlotChannel[3] = @Slot1.DP_95; __SlotChannel[4] = @Slot1.DP_127; 
       }
    }
    __Pin { __Name = GEN0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot2.DP_0;  __SlotChannel[2] = @Slot2.DP_4; 
        __SlotChannel[3] = @Slot2.DP_8;  __SlotChannel[4] = @Slot2.DP_12; 
       }
    }
    __Pin { __Name = GEN0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot2.DP_1;  __SlotChannel[2] = @Slot2.DP_5; 
        __SlotChannel[3] = @Slot2.DP_9;  __SlotChannel[4] = @Slot2.DP_13; 
       }
    }
    __Pin { __Name = GEN0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot2.DP_2;  __SlotChannel[2] = @Slot2.DP_6; 
        __SlotChannel[3] = @Slot2.DP_10; __SlotChannel[4] = @Slot2.DP_14; 
       }
    }
    __Pin { __Name = GEN0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot2.DP_3;  __SlotChannel[2] = @Slot2.DP_7; 
        __SlotChannel[3] = @Slot2.DP_11; __SlotChannel[4] = @Slot2.DP_15; 
       }
    }
    __Pin { __Name = Gen0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0004; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0005; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0006; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0007; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0008; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0009; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0010; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0011; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0012; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0013; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0014; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0015; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = HDVIPower; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = Type_Power; 
       __Connection[0] { __Instrument { "HDVI" }; 
         __SlotChannel[1] = Slot8.VI_1; __SlotChannel[2] = Slot8.VI_2; 
         __SlotChannel[3] = Slot8.VI_3; __SlotChannel[4] = Slot8.VI_4; 
        }
    }
    __Pin { __Name = DPSPower; __XCoord = (0,0); __Shape = 0; __PinType = PTPOWER_ASYM; 
       __Connection[0] { __Instrument { "DPS16" }; 
         __SlotChannel[1] = Slot10.VI_1; __SlotChannel[2] = Slot10.VI_2; 
          __SlotChannel[3] = Slot10.VI_3; __SlotChannel[4] = Slot10.VI_4; 
         }
    }
    __Pin { __Name = VISDCRef; __XCoord = (0,0); __Shape = 0; __PinType = PTVI; 
       __Connection[0] { __Instrument { "VIS16" }; 
        __SlotChannel[1] = Slot11.VI_1; __SlotChannel[2] = Slot11.VI_2;
        __SlotChannel[3] = Slot11.VI_3; __SlotChannel[4] = Slot11.VI_4;
         }
    }
    __MaxSite = 4;
    __SyncToConfig = __True;
}



__AdapterBoard AdapterBoard_1Site {
    __Pin { __Name = M00D0; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" }; 
        __SlotChannel[1] = @Slot0.DP_0_D0;
       }
    }
    __Pin { __Name = M00D1; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D1;
       }
    }
    __Pin { __Name = M00D2; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D2;
       }
    }
    __Pin { __Name = M00D3; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D3;
       }
    }
    __Pin { __Name = M00D4; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D4;
       }
    }
    __Pin { __Name = M00D5; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D5;
       }
    }
    __Pin { __Name = M00D6; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D6;
       }
    }
    __Pin { __Name = M00D7; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D7;
       }
    }
    __Pin { __Name = M00D8; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D8;
       }
    }
    __Pin { __Name = M00D9; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_D9;
       }
    }
    __Pin { __Name = M00CP; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_CP;
       }
    }
    __Pin { __Name = M00CN; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "MP1" };
        __SlotChannel[1] = @Slot0.DP_0_CN;
       }
    }
    __Pin { __Name = D0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" }; 
       __SlotChannel[1] = @Slot0.DP_0;
       }
    }
    __Pin { __Name = D0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" }; 
       __SlotChannel[1] = @Slot0.DP_1;
       }
    }
    __Pin { __Name = D0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_2;
       }
    }
    __Pin { __Name = D0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_3;
       }
    }
    __Pin { __Name = D0004; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_4;
       }
    }
    __Pin { __Name = D0005; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_5;
       }
    }
    __Pin { __Name = D0006; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_6;
       }
    }
    __Pin { __Name = D0007; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_7;
       }
    }
    __Pin { __Name = D0008; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_8;
       }
    }
    __Pin { __Name = D0009; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_9;
       }
    }
    __Pin { __Name = D0010; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_10;
       }
    }
    __Pin { __Name = D0011; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_11;
       }
    }
    __Pin { __Name = D0012; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_12;
       }
    }
    __Pin { __Name = D0013; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_13;
       }
    }
    __Pin { __Name = D0014; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_14;
       }
    }
    __Pin { __Name = D0015; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
        __SlotChannel[1] = @Slot0.DP_15;
       }
    }
    __Pin { __Name = G0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_0;
       }
    }
    __Pin { __Name = G0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_1;
       }
    }
    __Pin { __Name = G0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_2;
       }
    }
    __Pin { __Name = G0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_3;
       }
    }
    __Pin { __Name = G0004; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_4;
       }
    }
    __Pin { __Name = G0005; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_5;
       }
    }
    __Pin { __Name = G0006; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_6;
       }
    }
    __Pin { __Name = G0007; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_7;
       }
    }
    __Pin { __Name = G0008; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_8;
       }
    }
    __Pin { __Name = G0009; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_9;
       }
    }
    __Pin { __Name = G0010; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_10;
       }
    }
    __Pin { __Name = G0011; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_11;
       }
    }
    __Pin { __Name = G0012; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_12;
       }
    }
    __Pin { __Name = G0013; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_13;
       }
    }
    __Pin { __Name = G0014; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_14;
       }
    }
    __Pin { __Name = G0015; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_15;
       }
    }
    __Pin { __Name = G0016; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_16;
       }
    }
    __Pin { __Name = G0017; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_17;
       }
    }
    __Pin { __Name = G0018; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_18;
       }
    }
    __Pin { __Name = G0019; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_19;
       }
    }
    __Pin { __Name = G0020; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_20;
       }
    }
    __Pin { __Name = G0021; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_21;
       }
    }
    __Pin { __Name = G0022; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_22;
       }
    }
    __Pin { __Name = G0023; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_23;
       }
    }
    __Pin { __Name = G0024; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_24;
       }
    }
    __Pin { __Name = G0025; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_25;
       }
    }
    __Pin { __Name = G0026; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_26;
       }
    }
    __Pin { __Name = G0027; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_27;
       }
    }
    __Pin { __Name = G0028; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_28;
       }
    }
    __Pin { __Name = G0029; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_29;
       }
    }
    __Pin { __Name = G0030; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_30;
       }
    }
    __Pin { __Name = G0031; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot0.DP_31;
       }
    }
    __Pin { __Name = GEN0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot2.DP_0;
       }
    }
    __Pin { __Name = GEN0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot2.DP_1;
       }
    }
    __Pin { __Name = GEN0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot2.DP_2;
       }
    }
    __Pin { __Name = GEN0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "GX1" };
        __SlotChannel[1] = @Slot2.DP_3;
       }
    }
    __Pin { __Name = Gen0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0004; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0005; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0006; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0007; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0008; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0009; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0010; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0011; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0012; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0013; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0014; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = Gen0015; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull; 
        __Connection[0] { }
    }
    __Pin { __Name = HDVIPower; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = Type_Power; 
       __Connection[0] { __Instrument { "HDVI" }; 
         __SlotChannel[1] = Slot8.VI_1;
        }
    }
    __Pin { __Name = DPSPower; __XCoord = (0,0); __Shape = 0; __PinType = PTPOWER_ASYM; 
       __Connection[0] { __Instrument { "DPS16" }; 
         __SlotChannel[1] = Slot10.VI_1;
         }
    }
    __Pin { __Name = VISDCRef; __XCoord = (0,0); __Shape = 0; __PinType = PTVI; 
       __Connection[0] { __Instrument { "VIS16" }; 
        __SlotChannel[1] = Slot11.VI_1;
         }
    }
    __SyncToConfig = __True;
}



__PinGroup PG_MP_S0 {
	__Group = __Expression { __String =
	"M00D0+M00D1+M00D2+M00D3+M00D4+M00D5+M00D6+M00D7+M00D8+M00CP+M00CN"; }
}
__PinGroup PG_MP_Clock_S0 {
	__Group = __Expression { __String =
	"M00CP + M00CN"; }
}



__PinGroup PG_MP_ALL {
	__Group = __Expression { __String = "PG_MP_S0 + PG_MP_Clock_S0 "; }
}
__PinGroup PG_DPIN_EVEN_0_14 {
	__Group = __Expression { __String = 
	"D0000+D0002+D0004+D0006+D0008+D0010+D0012+D0014"; }
}

__PinGroup PG_DPIN_ODD_1_15 {
		__Group = __Expression { __String = 
		"D0001+D0003+D0005+D0007+D0009+D0011+D0013+D0015"; }
}


__PinGroup PG_DPIN {
	__Group = __Expression { __String =
	"PG_DPIN_EVEN_0_14 + PG_DPIN_ODD_1_15"; }
}

__PinGroup PG_GX_SEG1_EVEN_0_14 {
	__Group = __Expression { __String =
	"G0000+G0002+G0004+G0006+G0008+G0010+G0012+G0014"; }
}
__PinGroup PG_GX_SEG1_EVEN_16_30 {
	__Group = __Expression { __String =
	"G0016+G0018+G0020+G0022+G0024+G0026+G0028+G0030"; }
}
__PinGroup PG_GX_SEG1_ODD_1_15 {
	__Group = __Expression { __String =
	"G0001+G0003+G0005+G0007+G0009+G0011+G0013+G0015"; }
}

__PinGroup PG_GX_SEG1_ODD_17_31 {
	__Group = __Expression { __String =
	"G0017+G0019+G0021+G0023+G0025+G0027+G0029+G0031"; }
}

__PinGroup PG_GX_SEG1 {
	__Group = __Expression { __String = 
	"PG_GX_SEG1_EVEN_0_14 + PG_GX_SEG1_ODD_1_15 + PG_GX_SEG1_EVEN_16_30 + PG_GX_SEG1_ODD_17_31 "; }
}

__PinGroup PG_GX {
	__Group = __Expression { __String = "PG_GX_SEG1"; }
}

__PinGroup PG_GX_ALL {
	__Group = __Expression { __String = "PG_GX_SEG1"; }
}


__PinGroup PG_GenericPins {
	__Group = __Expression { __String =
	"Gen0000+Gen0001+Gen0002+Gen0003+Gen0004+Gen0005+Gen0006+Gen0007+Gen0008+Gen0009+Gen0010+Gen0011+Gen0012+Gen0013+Gen0014+Gen0015"; }
}


__PinGroup PG_GENPins {
	__Group = __Expression { __String =
	"GEN0000+GEN0001+GEN0002+GEN0003"; }
}

__PinGroup PG_MP_P0 {
	__Group = __Expression { __String =
	"M00D0+M00D1+M00D2+M00D3+M00D4+M00D5+M00D6+M00D7"; }
}



__PinGroup PG_MP {
       __Group = __Expression { __String = "PG_MP_P0"; }
}

__PinGroup PG_DPIN_GX {
       __Group = __Expression { __String = "PG_DPIN + PG_GX_SEG1"; }
}

__PinGroup PG_DPIN_MP {
       __Group = __Expression { __String = "PG_DPIN + PG_MP_P0"; }
}

__PinGroup PG_MP_GX {
       __Group = __Expression { __String = "PG_MP_P0 + PG_GX_SEG1 "; }
}

__PinGroup PG_DPIN_GX_MP {
       __Group = __Expression { __String = "PG_DPIN + PG_GX_SEG1 + PG_MP_P0 "; }
}

__PinGroup PG_ALL {
       __Group = __Expression { __String = "PG_MP_ALL + PG_DPIN_ALL + PG_GX_ALL"; }
}

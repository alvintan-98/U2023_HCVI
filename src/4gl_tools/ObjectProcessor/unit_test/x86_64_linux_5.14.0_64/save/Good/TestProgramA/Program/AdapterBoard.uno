Unison:SyntaxRevision2023.1;

__ExternalRef {
    __Path = "./";
    __File = "EmptyObjects.uno";
}

__PinType pwt_pt {
    __Type = DigitalPin;
}
__PinType power1 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-500mA"; }
    }
    Max {
        PinCurrent = __Expression { __String = "500mA"; }
        PinVoltage = __Expression { __String = "3.2V"; }
        LoadCapacitance = __Expression { __String = "1uF"; }
    }
    __SetupSelection = __Expression { __String = "power1.Select.Fast.e4"; }
    __SupplyType = __Expression { __String = "PowerType:HCOVI"; }
    __Setup Slow {
        __IntegratorTimeConstant = __Expression { __String = "1.5mS"; }
        __Gain = __Expression { __String = "0.75"; }
    }
    __Setup Fast {
        __IntegratorTimeConstant = __Expression { __String = "1uS"; }
        __Gain = __Expression { __String = "40"; }
    }
}

__PinType power2 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-500mA"; }
    }
    Max {
        PinCurrent = __Expression { __String = "500mA"; }
        PinVoltage = __Expression { __String = "3.2V"; }
        LoadCapacitance = __Expression { __String = "1uF"; }
    }
    __SetupSelection = __Expression { __String = "power1.Select.Fast.e4"; }
    __SupplyType = __Expression { __String = "PowerType:HCOVI"; }
    __Setup Slow {
        __IntegratorTimeConstant = __Expression { __String = "1.5mS"; }
        __Gain = __Expression { __String = "0.75"; }
    }
    __Setup Fast2 {
        __IntegratorTimeConstant = __Expression { __String = "1uS"; }
        __Gain = __Expression { __String = "40"; }
    }
}

__PinType serdes_out_pt2 {
    __Comment = "This is to test User defined SyncWord 0x027D, The LSB X was included for testing Mask feature";
    __Type = SerDesPin;
    __Direction = Input;
    __SyncWord = __Expression { __String = "'100111110X'"; __Type = STRING; }
}

__PinType serdes_out_pt3 {
    __Comment = "This is to test User defined SyncWord 0x027D, The LSB X was included for testing Mask feature";
    __Type = SerDesPin;
    __Direction = Input;
    __Coupling = AC;
    __SyncWord = __Expression { __String = "'1001110X'"; __Type = STRING; }
}

__AdapterBoard Site2_SlotN {
    __Pin { __Name = P00; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Name = TEST; __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_0; __SlotChannel[2] = Slot0.DP_32; }
    }
    __Pin { __Name = P01; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_1; __SlotChannel[2] = Slot0.DP_33; }
    }
    __Pin { __Name = P02; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_2; __SlotChannel[2] = Slot0.DP_34; }
    }
    __Pin { __Name = P03; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_3; __SlotChannel[2] = Slot0.DP_35; }
    }
    __Pin { __Name = P04; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_4; __SlotChannel[2] = Slot0.DP_36; }
    }
    __Pin { __Name = P05; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_5; __SlotChannel[2] = Slot0.DP_37; }
    }
    __Pin { __Name = P06; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_0; __SlotChannel[2] = Slot1.DP_38; }
    }
    __Pin { __Name = P07; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_1; __SlotChannel[2] = @Slot1.DP_39; }
    }
    __Pin { __Name = P08; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_8; __SlotChannel[2] = @Slot0.DP_40; }
    }
    __Pin { __Name = P09; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_9; __SlotChannel[2] = @Slot0.DP_41; }
    }
    __Pin { __Name = P10; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_10; __SlotChannel[2] = @Slot0.DP_42; }
    }
    __Pin { __Name = P11; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_11; __SlotChannel[2] = @Slot0.DP_43; }
    }
    __Pin { __Name = P12; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_12; __SlotChannel[2] = @Slot0.DP_44; }
    }
    __Pin { __Name = P13; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_13; __SlotChannel[2] = @Slot0.DP_45; }
    }
    __Pin { __Name = P14; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_14; __SlotChannel[2] = @Slot0.DP_46; }
    }
    __Pin { __Name = P15; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_15; __SlotChannel[2] = @Slot0.DP_47; }
    }
    __Pin { __Name = P16; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_16; __SlotChannel[2] = @Slot0.DP_48; }
    }
    __Pin { __Name = P17; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_17; __SlotChannel[2] = @Slot0.DP_49; }
    }
    __Pin { __Name = P18; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_18; __SlotChannel[2] = @Slot0.DP_50; }
    }
    __Pin { __Name = P19; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_19; __SlotChannel[2] = @Slot0.DP_51; }
    }
    __Pin { __Name = P20; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_20; __SlotChannel[2] = @Slot0.DP_52; }
    }
    __Pin { __Name = P21; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_21; __SlotChannel[2] = @Slot0.DP_53; }
    }
    __Pin { __Name = P22; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_22; __SlotChannel[2] = @Slot0.DP_54; }
    }
    __Pin { __Name = P23; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_23; __SlotChannel[2] = @Slot0.DP_55; }
    }
    __Pin { __Name = P24; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_24; __SlotChannel[2] = @Slot0.DP_56; }
    }
    __Pin { __Name = P25; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_25; __SlotChannel[2] = @Slot0.DP_57; }
    }
    __Pin { __Name = P26; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_26; __SlotChannel[2] = @Slot0.DP_58; }
    }
    __Pin { __Name = P27; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_27; __SlotChannel[2] = @Slot0.DP_59; }
    }
    __Pin { __Name = P28; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_28; __SlotChannel[2] = @Slot0.DP_60; }
    }
    __Pin { __Name = P29; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_29; __SlotChannel[2] = @Slot0.DP_61; }
    }
    __Pin { __Name = P30; __XCoord = (600,120); __Shape = 16; __PinType = power1; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_30; __SlotChannel[2] = @Slot0.DP_62; }
    }
    __Pin { __Name = P32; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_31; __SlotChannel[2] = @Slot0.DP_63; }
    }
    __Pin { __Name = PGX00; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_0; __SlotChannel[2] = Slot14.DP_32; }
    }
    __Pin { __Name = PGX01; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_1; __SlotChannel[2] = Slot14.DP_33; }
    }
    __Pin { __Name = PGX02; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_2; __SlotChannel[2] = Slot14.DP_34; }
    }
    __Pin { __Name = PGX03; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_3; __SlotChannel[2] = Slot14.DP_35; }
    }
    __Pin { __Name = PGX04; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_4; __SlotChannel[2] = Slot14.DP_36; }
    }
    __Pin { __Name = PGX05; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_5; __SlotChannel[2] = Slot14.DP_37; }
    }
    __Pin { __Name = PGX06; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_64; __SlotChannel[2] = Slot14.DP_96; }
    }
    __Pin { __Name = PGX07; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_65; __SlotChannel[2] = Slot14.DP_97; }
    }
    __Pin { __Name = PGX08; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_66; __SlotChannel[2] = Slot14.DP_98; }
    }
    __Pin { __Name = PGX09; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_67; __SlotChannel[2] = Slot14.DP_99; }
    }
    __Pin { __Name = PGX10; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_68; __SlotChannel[2] = Slot14.DP_100; }
    }
    __Pin { __Name = PGX11; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_69; __SlotChannel[2] = Slot14.DP_101; }
    }
    __Pin { __Name = PGX12; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_70; __SlotChannel[2] = Slot14.DP_102; }
    }
    __Pin { __Name = PGX13; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_71; __SlotChannel[2] = Slot14.DP_103; }
    }
    __Pin { __Name = PinAwg1P; __XCoord = (0,0); __Shape = 0; 
        __Connection[0] { __Instrument { "AWGMW" }; __SlotChannel[1] = @Slot0.AWG_1_P; }
    }
    __Pin { __Name = PinAwg2P; __XCoord = (100,0); __Shape = 0; 
        __Connection[0] { __Instrument { "AWGMW" }; __SlotChannel[1] = @Slot0.AWG_2_P; }
    }
    __Pin { __Name = PinAwg3P; __XCoord = (100,0); __Shape = 0; 
        __Connection[0] { __Instrument { "AWGMW" }; __SlotChannel[1] = @Slot0.AWG_3_P; }
    }
    __Pin { __Name = TrigPin; __XCoord = (0,0); __Shape = 0; 
        __Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; __SlotChannel[2] = SYSTRIGOUT_1; }
    }
    __MaxSite = 2;
    __SlotChannelCal Slot14.DP_28 = __Expression { __String = "4.202e-09s"; __Type = s; }
    __SlotChannelCal Slot14.DP_29 = __Expression { __String = "5.239e-09s"; __Type = s; }
    __SlotChannelCal Slot14.DP_31 = __Expression { __String = "4.169e-09s"; __Type = s; }
    __SlotChannelCal Slot14.DP_33 = __Expression { __String = "4.244e-09s"; __Type = s; }
    __SlotChannelCal Slot14.DP_34 = __Expression { __String = "4.167e-09s"; __Type = s; }
    __SlotChannelCal Slot14.DP_36 = __Expression { __String = "4.015e-09s"; __Type = s; }
    __SlotChannelCal Slot14.DP_37 = __Expression { __String = "5.083e-09s"; __Type = s; }
    __SlotChannelCal Slot14.DP_39 = __Expression { __String = "3.999e-09s"; __Type = s; }
    __SlotChannelCal Slot14.DP_64 = __Expression { __String = "5.274e-09s"; __Type = s; }
    __SlotChannelCal Slot14.DP_65 = __Expression { __String = "5.235e-09s"; __Type = s; }
    __SlotChannelCal Slot14.DP_68 = __Expression { __String = "1.025e-09s"; __Type = s; }
        __SerMap {
            __Name = Site_Map_Both;
            __Type = SerMapSitesOnly;
            __MapRow {
                __Site[1] = 1;
                __Site[2] = 1;
            }
        }
        __SerMap {
            __Name = Site_Map_Single;
            __Type = SerMapSitesOnly;
            __MapRow {
                __Site[1] = 1;
                __Site[2] = 2;
            }
        }
        __SerMap {
            __Name = Pin_Ser_Map_Single;
            __Type = SerMapPinsAndSites;
            __UserExpression[0] {
                __Name = MyExpression_00;
                __Expression = __Expression { __String = "1"; __Mode = Output; }
            }
            __UserExpression[1] {
                __Name = MyExpression_01;
                __Expression = __Expression { __String = "2"; __Mode = Output; }
            }
            __PinGroupMap[0]  {
                __PinGroup = __Expression { __String = "P11+P12"; __Type = PIN; }
                __Pin[0] { 
                    __Name = P11;
                    __MapRow {
                        __Site[1] = 1;
                        __Site[2] = 2;
                    }
                }
                __Pin[1] { 
                    __Name = P12;
                    __MapRow {
                        __Site[1] = 2;
                        __Site[2] = 1;
                    }
                }
            }
        }
        __SerMap {
            __Name = SerMap_2;
            __Type = SerMapRef;
            __Reference = __Expression { __String = "'Pin_Ser_Map_Single'"; __Type = STRING; }
        }
}
__AdapterBoard Site2_SlotNplus1 {
    __Pin { __Name = P00; __Ppid = "1"; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_0; __SlotChannel[2] = @Slot1.DP_32; }
    }
    __Pin { __Name = P01; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_1; __SlotChannel[2] = @Slot1.DP_33; }
    }
    __Pin { __Name = P02; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_2; __SlotChannel[2] = @Slot1.DP_34; }
    }
    __Pin { __Name = P03; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_3; __SlotChannel[2] = @Slot1.DP_35; }
    }
    __Pin { __Name = P04; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_4; __SlotChannel[2] = @Slot1.DP_36; }
    }
    __Pin { __Name = P05; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_5; __SlotChannel[2] = @Slot1.DP_37; }
    }
    __Pin { __Name = P06; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_6; __SlotChannel[2] = @Slot1.DP_38; }
    }
    __Pin { __Name = P07; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_7; __SlotChannel[2] = @Slot1.DP_39; }
    }
    __Pin { __Name = P08; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_8; __SlotChannel[2] = @Slot1.DP_40; }
    }
    __Pin { __Name = P09; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_9; __SlotChannel[2] = @Slot1.DP_41; }
    }
    __Pin { __Name = P10; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_10; __SlotChannel[2] = @Slot1.DP_42; }
    }
    __Pin { __Name = P11; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_11; __SlotChannel[2] = @Slot1.DP_43; }
    }
    __Pin { __Name = P12; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_12; __SlotChannel[2] = @Slot1.DP_44; }
    }
    __Pin { __Name = P13; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_13; __SlotChannel[2] = @Slot1.DP_45; }
    }
    __Pin { __Name = P14; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_14; __SlotChannel[2] = @Slot1.DP_46; }
    }
    __Pin { __Name = P15; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_15; __SlotChannel[2] = @Slot1.DP_47; }
    }
    __Pin { __Name = P16; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_16; __SlotChannel[2] = @Slot1.DP_48; }
    }
    __Pin { __Name = P17; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_17; __SlotChannel[2] = @Slot1.DP_49; }
    }
    __Pin { __Name = P18; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_18; __SlotChannel[2] = @Slot1.DP_50; }
    }
    __Pin { __Name = P19; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_19; __SlotChannel[2] = @Slot1.DP_51; }
    }
    __Pin { __Name = P20; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_20; __SlotChannel[2] = @Slot1.DP_52; }
    }
    __Pin { __Name = P21; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_21; __SlotChannel[2] = @Slot1.DP_53; }
    }
    __Pin { __Name = P22; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_22; __SlotChannel[2] = @Slot1.DP_54; }
    }
    __Pin { __Name = P23; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_23; __SlotChannel[2] = @Slot1.DP_55; }
    }
    __Pin { __Name = P24; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_24; __SlotChannel[2] = @Slot1.DP_56; }
    }
    __Pin { __Name = P25; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_25; __SlotChannel[2] = @Slot1.DP_57; }
    }
    __Pin { __Name = P26; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_26; __SlotChannel[2] = @Slot1.DP_58; }
    }
    __Pin { __Name = P27; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_27; __SlotChannel[2] = @Slot1.DP_59; }
    }
    __Pin { __Name = P28; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_28; __SlotChannel[2] = @Slot1.DP_60; }
    }
    __Pin { __Name = P29; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_29; __SlotChannel[2] = @Slot1.DP_61; }
    }
    __Pin { __Name = P30; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_30; __SlotChannel[2] = @Slot1.DP_62; }
    }
    __Pin { __Name = P31; __Comment = "This is a comment"; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot1.DP_31; __SlotChannel[2] = @Slot1.DP_63; }
    }
    __Pin { __Name = PGX00; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_0; __SlotChannel[2] = Slot14.DP_32; }
    }
    __Pin { __Name = PGX01; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_1; __SlotChannel[2] = Slot14.DP_33; }
    }
    __Pin { __Name = PGX02; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_2; __SlotChannel[2] = Slot14.DP_34; }
    }
    __Pin { __Name = PGX03; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_3; __SlotChannel[2] = Slot14.DP_35; }
    }
    __Pin { __Name = PGX04; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_4; __SlotChannel[2] = Slot14.DP_36; }
    }
    __Pin { __Name = PGX05; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_5; __SlotChannel[2] = Slot14.DP_37; }
    }
    __Pin { __Name = PGX06; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_64; __SlotChannel[2] = Slot14.DP_96; }
    }
    __Pin { __Name = PGX07; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_65; __SlotChannel[2] = Slot14.DP_97; }
    }
    __Pin { __Name = PGX08; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_66; __SlotChannel[2] = Slot14.DP_98; }
    }
    __Pin { __Name = PGX09; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_67; __SlotChannel[2] = Slot14.DP_99; }
    }
    __Pin { __Name = PGX10; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_68; __SlotChannel[2] = Slot14.DP_100; }
    }
    __Pin { __Name = PGX11; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_69; __SlotChannel[2] = Slot14.DP_101; }
    }
    __Pin { __Name = PGX12; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_70; __SlotChannel[2] = Slot14.DP_102; }
    }
    __Pin { __Name = PGX13; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot14.DP_71; __SlotChannel[2] = Slot14.DP_103; }
    }
    __Background {
        __Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);
    }
    __MaxSite = 2;
    __SyncToConfig = __True;
}

__AdapterBoard AdapterBoardWithInstancing {
    __Pin { __Name = P00; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_0; __SlotChannel[2] = Slot1.DP_0; __SlotChannel[3] = Slot2.DP_0; __SlotChannel[4] = Slot3.DP_0; __SlotChannel[5] = Slot4.DP_0; __SlotChannel[6] = Slot5.DP_0; __SlotChannel[7] = Slot6.DP_0; __SlotChannel[8] = Slot7.DP_0; }
    }
    __Pin { __Name = P01; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_1; __SlotChannel[2] = Slot1.DP_1; __SlotChannel[3] = Slot2.DP_1; __SlotChannel[4] = Slot3.DP_1; __SlotChannel[5] = Slot4.DP_1; __SlotChannel[6] = Slot5.DP_1; __SlotChannel[7] = Slot6.DP_1; __SlotChannel[8] = Slot7.DP_1; }
    }
    __Pin { __Name = P02; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_2; __SlotChannel[2] = Slot1.DP_2; __SlotChannel[3] = Slot2.DP_2; __SlotChannel[4] = Slot3.DP_2; __SlotChannel[5] = Slot4.DP_2; __SlotChannel[6] = Slot5.DP_2; __SlotChannel[7] = Slot6.DP_2; __SlotChannel[8] = Slot7.DP_2; }
    }
    __Pin { __Name = P03; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_3; __SlotChannel[2] = Slot1.DP_3; __SlotChannel[3] = Slot2.DP_3; __SlotChannel[4] = Slot3.DP_3; __SlotChannel[5] = Slot4.DP_3; __SlotChannel[6] = Slot5.DP_3; __SlotChannel[7] = Slot6.DP_3; __SlotChannel[8] = Slot7.DP_3; }
    }
    __Pin { __Name = P04; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_4; __SlotChannel[2] = Slot1.DP_4; __SlotChannel[3] = Slot2.DP_4; __SlotChannel[4] = Slot3.DP_4; __SlotChannel[5] = Slot4.DP_4; __SlotChannel[6] = Slot5.DP_4; __SlotChannel[7] = Slot6.DP_4; __SlotChannel[8] = Slot7.DP_4; }
    }
    __Pin { __Name = P05; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_5; __SlotChannel[2] = Slot1.DP_5; __SlotChannel[3] = Slot2.DP_5; __SlotChannel[4] = Slot3.DP_5; __SlotChannel[5] = Slot4.DP_5; __SlotChannel[6] = Slot5.DP_5; __SlotChannel[7] = Slot6.DP_5; __SlotChannel[8] = Slot7.DP_5; }
    }
    __Pin { __Name = P06; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_6; __SlotChannel[2] = Slot1.DP_6; __SlotChannel[3] = Slot2.DP_6; __SlotChannel[4] = Slot3.DP_6; __SlotChannel[5] = Slot4.DP_6; __SlotChannel[6] = Slot5.DP_6; __SlotChannel[7] = Slot6.DP_6; __SlotChannel[8] = Slot7.DP_6; }
    }
    __Pin { __Name = P07; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_7; __SlotChannel[2] = Slot1.DP_7; __SlotChannel[3] = Slot2.DP_7; __SlotChannel[4] = Slot3.DP_7; __SlotChannel[5] = Slot4.DP_7; __SlotChannel[6] = Slot5.DP_7; __SlotChannel[7] = Slot6.DP_7; __SlotChannel[8] = Slot7.DP_7; }
    }
    __Pin { __Name = P08; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_8; __SlotChannel[2] = Slot1.DP_8; __SlotChannel[3] = Slot2.DP_8; __SlotChannel[4] = Slot3.DP_8; __SlotChannel[5] = Slot4.DP_8; __SlotChannel[6] = Slot5.DP_8; __SlotChannel[7] = Slot6.DP_8; __SlotChannel[8] = Slot7.DP_8; }
    }
    __Pin { __Name = P09; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_9; __SlotChannel[2] = Slot1.DP_9; __SlotChannel[3] = Slot2.DP_9; __SlotChannel[4] = Slot3.DP_9; __SlotChannel[5] = Slot4.DP_9; __SlotChannel[6] = Slot5.DP_9; __SlotChannel[7] = Slot6.DP_9; __SlotChannel[8] = Slot7.DP_9; }
    }
    __Pin { __Name = P10; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_10; __SlotChannel[2] = Slot1.DP_10; __SlotChannel[3] = Slot2.DP_10; __SlotChannel[4] = Slot3.DP_10; __SlotChannel[5] = Slot4.DP_10; __SlotChannel[6] = Slot5.DP_10; __SlotChannel[7] = Slot6.DP_10; __SlotChannel[8] = Slot7.DP_10; }
    }
    __Pin { __Name = P11; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_11; __SlotChannel[2] = Slot1.DP_11; __SlotChannel[3] = Slot2.DP_11; __SlotChannel[4] = Slot3.DP_11; __SlotChannel[5] = Slot4.DP_11; __SlotChannel[6] = Slot5.DP_11; __SlotChannel[7] = Slot6.DP_11; __SlotChannel[8] = Slot7.DP_11; }
    }
    __Pin { __Name = P12; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_12; __SlotChannel[2] = Slot1.DP_12; __SlotChannel[3] = Slot2.DP_12; __SlotChannel[4] = Slot3.DP_12; __SlotChannel[5] = Slot4.DP_12; __SlotChannel[6] = Slot5.DP_12; __SlotChannel[7] = Slot6.DP_12; __SlotChannel[8] = Slot7.DP_12; }
    }
    __Pin { __Name = P13; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_13; __SlotChannel[2] = Slot1.DP_13; __SlotChannel[3] = Slot2.DP_13; __SlotChannel[4] = Slot3.DP_13; __SlotChannel[5] = Slot4.DP_13; __SlotChannel[6] = Slot5.DP_13; __SlotChannel[7] = Slot6.DP_13; __SlotChannel[8] = Slot7.DP_13; }
    }
    __Pin { __Name = P14; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_14; __SlotChannel[2] = Slot1.DP_14; __SlotChannel[3] = Slot2.DP_14; __SlotChannel[4] = Slot3.DP_14; __SlotChannel[5] = Slot4.DP_14; __SlotChannel[6] = Slot5.DP_14; __SlotChannel[7] = Slot6.DP_14; __SlotChannel[8] = Slot7.DP_14; }
    }
    __Pin { __Name = P15; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_15; __SlotChannel[2] = Slot1.DP_15; __SlotChannel[3] = Slot2.DP_15; __SlotChannel[4] = Slot3.DP_15; __SlotChannel[5] = Slot4.DP_15; __SlotChannel[6] = Slot5.DP_15; __SlotChannel[7] = Slot6.DP_15; __SlotChannel[8] = Slot7.DP_15; }
    }
    __InstanceMap {
        __Sites = 1, 2;
        __Sites = 7..8;
        __Sites = 4, 3;
        __Sites = 5..6;
    }
    __MaxSite = 8;
}
__PinGroup Lbus {
    __Group = __Expression { __String = " P00+P01+P02+P03+P04+P05+P06+P07+P08+P09+P10+P11+P12+P13+P14+P15"; }
}
__PinGroup Hbus {
    __Group = __Expression { __String = " P16+P17+P18+P19+P20+P21+P22+P23+P24+P25+P26+P27+P28+P29+P30+P31"; }
}
__PinGroup DataPins {
    __Group = __Expression { __String = " Lbus+Hbus"; }
}
__PinGroup AllPins {
    __Group = __Expression { __String = "DataPins"; }
}
__PinGroup SecA_pins {
    __Group = __Expression { __String = "P15+P13+P11+P09+P14+P12+P10+P08+P07+P05+P03+P01+P06+P04+P02+P00"; }
}
__PinType dsp_type {
    __Type = DSPPin;
    __Direction = Input;
}

Unison:SyntaxRevision1909.15;

/*
__AdapterBoard WT_8Sites {
    __Pin { __Name = BUCK1_LX_FP_A_HF;      __XCoord = (0,0); __Shape = 0; __PinType = Type_FPVI;  __Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot8.VI_1_A_HF; __SlotChannel[2] = Slot8.VI_2_A_HF; __SlotChannel[3] = Slot8.VI_3_A_HF; __SlotChannel[4] = Slot8.VI_4_A_HF; __SlotChannel[5] = Slot9.VI_1_A_HF; __SlotChannel[6] = Slot9.VI_2_A_HF; __SlotChannel[7] = Slot9.VI_3_A_HF; __SlotChannel[8] = Slot9.VI_4_A_HF; }    }
    __Pin { __Name = BUCK1_LX_FP_A_LF;      __XCoord = (0,0); __Shape = 0; __PinType = Type_FPVI;  __Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot8.VI_1_A_LF; __SlotChannel[2] = Slot8.VI_2_A_LF; __SlotChannel[3] = Slot8.VI_3_A_LF; __SlotChannel[4] = Slot8.VI_4_A_LF; __SlotChannel[5] = Slot9.VI_1_A_LF; __SlotChannel[6] = Slot9.VI_2_A_LF; __SlotChannel[7] = Slot9.VI_3_A_LF; __SlotChannel[8] = Slot9.VI_4_A_LF; }    }
    __Pin { __Name = BUCK1_LX_FP_B_HF;      __XCoord = (0,0); __Shape = 0; __PinType = Type_FPVI;  __Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot8.VI_1_B_HF; __SlotChannel[2] = Slot8.VI_2_B_HF; __SlotChannel[3] = Slot8.VI_3_B_HF; __SlotChannel[4] = Slot8.VI_4_B_HF; __SlotChannel[5] = Slot9.VI_1_B_HF; __SlotChannel[6] = Slot9.VI_2_B_HF; __SlotChannel[7] = Slot9.VI_3_B_HF; __SlotChannel[8] = Slot9.VI_4_B_HF; }    }
    __Pin { __Name = BUCK1_LX_FP_B_LF;      __XCoord = (0,0); __Shape = 0; __PinType = Type_FPVI;  __Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot8.VI_1_B_LF; __SlotChannel[2] = Slot8.VI_2_B_LF; __SlotChannel[3] = Slot8.VI_3_B_LF; __SlotChannel[4] = Slot8.VI_4_B_LF; __SlotChannel[5] = Slot9.VI_1_B_LF; __SlotChannel[6] = Slot9.VI_2_B_LF; __SlotChannel[7] = Slot9.VI_3_B_LF; __SlotChannel[8] = Slot9.VI_4_B_LF; }    }
    __Pin { __Name = BUCK2_LX_FP_A_HF;      __XCoord = (0,0); __Shape = 0; __PinType = Type_FPVI;  __Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot8.VI_5_A_HF; __SlotChannel[2] = Slot8.VI_6_A_HF; __SlotChannel[3] = Slot8.VI_7_A_HF; __SlotChannel[4] = Slot8.VI_8_A_HF; __SlotChannel[5] = Slot9.VI_5_A_HF; __SlotChannel[6] = Slot9.VI_6_A_HF; __SlotChannel[7] = Slot9.VI_7_A_HF; __SlotChannel[8] = Slot9.VI_8_A_HF; }    }
    __Pin { __Name = BUCK2_LX_FP_A_LF;      __XCoord = (0,0); __Shape = 0; __PinType = Type_FPVI;  __Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot8.VI_5_A_LF; __SlotChannel[2] = Slot8.VI_6_A_LF; __SlotChannel[3] = Slot8.VI_7_A_LF; __SlotChannel[4] = Slot8.VI_8_A_LF; __SlotChannel[5] = Slot9.VI_5_A_LF; __SlotChannel[6] = Slot9.VI_6_A_LF; __SlotChannel[7] = Slot9.VI_7_A_LF; __SlotChannel[8] = Slot9.VI_8_A_LF; }    }
    __Pin { __Name = BUCK2_LX_FP_B_HF;      __XCoord = (0,0); __Shape = 0; __PinType = Type_FPVI;  __Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot8.VI_5_B_HF; __SlotChannel[2] = Slot8.VI_6_B_HF; __SlotChannel[3] = Slot8.VI_7_B_HF; __SlotChannel[4] = Slot8.VI_8_B_HF; __SlotChannel[5] = Slot9.VI_5_B_HF; __SlotChannel[6] = Slot9.VI_6_B_HF; __SlotChannel[7] = Slot9.VI_7_B_HF; __SlotChannel[8] = Slot9.VI_8_B_HF; }    }
    __Pin { __Name = BUCK2_LX_FP_B_LF;      __XCoord = (0,0); __Shape = 0; __PinType = Type_FPVI;  __Connection[0] { __Instrument { "QFVI" }; __SlotChannel[1] = Slot8.VI_5_B_LF; __SlotChannel[2] = Slot8.VI_6_B_LF; __SlotChannel[3] = Slot8.VI_7_B_LF; __SlotChannel[4] = Slot8.VI_8_B_LF; __SlotChannel[5] = Slot9.VI_5_B_LF; __SlotChannel[6] = Slot9.VI_6_B_LF; __SlotChannel[7] = Slot9.VI_7_B_LF; __SlotChannel[8] = Slot9.VI_8_B_LF; }    }
    __MaxSite = 8;
}
*/

__AdapterBoard WT2_8Sites {
    __Pin { __Name = VI_01_HF; __XCoord = (0,0); __Shape = 0; __PinType = Type_HDVI; 
        __Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot1.VI_1; __SlotChannel[2] = Slot1.VI_9; __SlotChannel[3] = Slot1.VI_17; __SlotChannel[4] = Slot1.VI_25; __SlotChannel[5] = Slot1.VI_33; __SlotChannel[6] = Slot1.VI_41; __SlotChannel[7] = Slot1.VI_49; __SlotChannel[8] = Slot1.VI_57; }
    }
    __Pin { __Name = VI_02_HF; __XCoord = (0,0); __Shape = 0; __PinType = Type_HDVI; 
        __Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot1.VI_2; __SlotChannel[2] = Slot1.VI_10; __SlotChannel[3] = Slot1.VI_18; __SlotChannel[4] = Slot1.VI_26; __SlotChannel[5] = Slot1.VI_34; __SlotChannel[6] = Slot1.VI_42; __SlotChannel[7] = Slot1.VI_50; __SlotChannel[8] = Slot1.VI_58; }
    }
    __Pin { __Name = VI_03_HF; __XCoord = (0,0); __Shape = 0; __PinType = Type_HDVI; 
        __Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot1.VI_3; __SlotChannel[2] = Slot1.VI_11; __SlotChannel[3] = Slot1.VI_19; __SlotChannel[4] = Slot1.VI_27; __SlotChannel[5] = Slot1.VI_35; __SlotChannel[6] = Slot1.VI_43; __SlotChannel[7] = Slot1.VI_51; __SlotChannel[8] = Slot1.VI_59; }
    }
    __Pin { __Name = VI_04_HF; __XCoord = (0,0); __Shape = 0; __PinType = Type_HDVI; 
        __Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot1.VI_4; __SlotChannel[2] = Slot1.VI_12; __SlotChannel[3] = Slot1.VI_20; __SlotChannel[4] = Slot1.VI_28; __SlotChannel[5] = Slot1.VI_36; __SlotChannel[6] = Slot1.VI_44; __SlotChannel[7] = Slot1.VI_52; __SlotChannel[8] = Slot1.VI_60; }
    }
    __Pin { __Name = VI_05_HF; __XCoord = (0,0); __Shape = 0; __PinType = Type_HDVI; 
        __Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot1.VI_5; __SlotChannel[2] = Slot1.VI_13; __SlotChannel[3] = Slot1.VI_21; __SlotChannel[4] = Slot1.VI_29; __SlotChannel[5] = Slot1.VI_37; __SlotChannel[6] = Slot1.VI_45; __SlotChannel[7] = Slot1.VI_53; __SlotChannel[8] = Slot1.VI_61; }
    }
    __Pin { __Name = VI_06_HF; __XCoord = (0,0); __Shape = 0; __PinType = Type_HDVI; 
        __Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot1.VI_6; __SlotChannel[2] = Slot1.VI_14; __SlotChannel[3] = Slot1.VI_22; __SlotChannel[4] = Slot1.VI_30; __SlotChannel[5] = Slot1.VI_38; __SlotChannel[6] = Slot1.VI_46; __SlotChannel[7] = Slot1.VI_54; __SlotChannel[8] = Slot1.VI_62; }
    }
    __Pin { __Name = VI_07_HF; __XCoord = (0,0); __Shape = 0; __PinType = Type_HDVI; 
        __Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot1.VI_7; __SlotChannel[2] = Slot1.VI_15; __SlotChannel[3] = Slot1.VI_23; __SlotChannel[4] = Slot1.VI_31; __SlotChannel[5] = Slot1.VI_39; __SlotChannel[6] = Slot1.VI_47; __SlotChannel[7] = Slot1.VI_55; __SlotChannel[8] = Slot1.VI_63; }
    }
    __Pin { __Name = VI_08_HF; __XCoord = (0,0); __Shape = 0; __PinType = Type_HDVI; 
        __Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = Slot1.VI_8; __SlotChannel[2] = Slot1.VI_16; __SlotChannel[3] = Slot1.VI_24; __SlotChannel[4] = Slot1.VI_32; __SlotChannel[5] = Slot1.VI_40; __SlotChannel[6] = Slot1.VI_48; __SlotChannel[7] = Slot1.VI_56; __SlotChannel[8] = Slot1.VI_64; }
    }
    __Pin { __Name = VI_11_HF; __XCoord = (0,0); __Shape = 0; __PinType = Type_PMVIx; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot18.VI_1; __SlotChannel[2] = Slot18.VI_9; __SlotChannel[3] = Slot18.VI_17; __SlotChannel[4] = Slot18.VI_25; __SlotChannel[5] = Slot18.VI_33; __SlotChannel[6] = Slot18.VI_41; __SlotChannel[7] = Slot18.VI_49; __SlotChannel[8] = Slot18.VI_57; }
    }
    __Pin { __Name = VI_12_HF; __XCoord = (0,0); __Shape = 0; __PinType = Type_PMVIx; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot18.VI_2; __SlotChannel[2] = Slot18.VI_10; __SlotChannel[3] = Slot18.VI_18; __SlotChannel[4] = Slot18.VI_26; __SlotChannel[5] = Slot18.VI_34; __SlotChannel[6] = Slot18.VI_42; __SlotChannel[7] = Slot18.VI_50; __SlotChannel[8] = Slot18.VI_58; }
    }
    __Pin { __Name = VI_13_HF; __XCoord = (0,0); __Shape = 0; __PinType = Type_PMVIx; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot18.VI_3; __SlotChannel[2] = Slot18.VI_11; __SlotChannel[3] = Slot18.VI_19; __SlotChannel[4] = Slot18.VI_27; __SlotChannel[5] = Slot18.VI_35; __SlotChannel[6] = Slot18.VI_43; __SlotChannel[7] = Slot18.VI_51; __SlotChannel[8] = Slot18.VI_59; }
    }
    __Pin { __Name = VI_14_HF; __XCoord = (0,0); __Shape = 0; __PinType = Type_PMVIx; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot18.VI_4; __SlotChannel[2] = Slot18.VI_12; __SlotChannel[3] = Slot18.VI_20; __SlotChannel[4] = Slot18.VI_28; __SlotChannel[5] = Slot18.VI_36; __SlotChannel[6] = Slot18.VI_44; __SlotChannel[7] = Slot18.VI_52; __SlotChannel[8] = Slot18.VI_60; }
    }
    __Pin { __Name = VI_15_HF; __XCoord = (0,0); __Shape = 0; __PinType = Type_PMVIx; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot18.VI_5; __SlotChannel[2] = Slot18.VI_13; __SlotChannel[3] = Slot18.VI_21; __SlotChannel[4] = Slot18.VI_29; __SlotChannel[5] = Slot18.VI_37; __SlotChannel[6] = Slot18.VI_45; __SlotChannel[7] = Slot18.VI_53; __SlotChannel[8] = Slot18.VI_61; }
    }
    __Pin { __Name = VI_16_HF; __XCoord = (0,0); __Shape = 0; __PinType = Type_PMVIx; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot18.VI_6; __SlotChannel[2] = Slot18.VI_14; __SlotChannel[3] = Slot18.VI_22; __SlotChannel[4] = Slot18.VI_30; __SlotChannel[5] = Slot18.VI_38; __SlotChannel[6] = Slot18.VI_46; __SlotChannel[7] = Slot18.VI_54; __SlotChannel[8] = Slot18.VI_62; }
    }
    __Pin { __Name = VI_17_HF; __XCoord = (0,0); __Shape = 0; __PinType = Type_PMVIx; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot18.VI_7; __SlotChannel[2] = Slot18.VI_15; __SlotChannel[3] = Slot18.VI_23; __SlotChannel[4] = Slot18.VI_31; __SlotChannel[5] = Slot18.VI_39; __SlotChannel[6] = Slot18.VI_47; __SlotChannel[7] = Slot18.VI_55; __SlotChannel[8] = Slot18.VI_63; }
    }
    __Pin { __Name = VI_18_HF; __XCoord = (0,0); __Shape = 0; __PinType = Type_PMVIx; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot18.VI_8; __SlotChannel[2] = Slot18.VI_16; __SlotChannel[3] = Slot18.VI_24; __SlotChannel[4] = Slot18.VI_32; __SlotChannel[5] = Slot18.VI_40; __SlotChannel[6] = Slot18.VI_48; __SlotChannel[7] = Slot18.VI_56; __SlotChannel[8] = Slot18.VI_64; }
    }
    __Pin { __Name = DigRef; __XCoord = (0,0); __Shape = 0; __PinType = Type_DIGITAL; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot3.DP_0; __SlotChannel[2] = Slot3.DP_1; __SlotChannel[3] = Slot3.DP_2; __SlotChannel[4] = Slot3.DP_3; __SlotChannel[5] = Slot3.DP_4; __SlotChannel[6] = Slot3.DP_5; __SlotChannel[7] = Slot3.DP_6; __SlotChannel[8] = Slot3.DP_7; }
    }
    __MaxSite = 8;
}

__AdapterBoard WT2_8Sites_for_HDVI {
    __Pin { __Name = VI_01_HF; __XCoord = (0,0); __Shape = 0; __PinType = Type_HDVI; 
        __Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_1; __SlotChannel[2] = @Slot0.VI_9; __SlotChannel[3] = @Slot0.VI_17; __SlotChannel[4] = @Slot0.VI_25; __SlotChannel[5] = @Slot0.VI_33; __SlotChannel[6] = @Slot0.VI_41; __SlotChannel[7] = @Slot0.VI_49; __SlotChannel[8] = @Slot0.VI_57; }
    }
    __Pin { __Name = VI_02_HF; __XCoord = (0,0); __Shape = 0; __PinType = Type_HDVI; 
        __Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot0.VI_2; __SlotChannel[2] = @Slot0.VI_10; __SlotChannel[3] = @Slot0.VI_18; __SlotChannel[4] = @Slot0.VI_26; __SlotChannel[5] = @Slot0.VI_34; __SlotChannel[6] = @Slot0.VI_42; __SlotChannel[7] = @Slot0.VI_50; __SlotChannel[8] = @Slot0.VI_58; }
    }
    __Pin { __Name = VI_11_HF; __XCoord = (0,0); __Shape = 0; __PinType = Type_HDVI; 
        __Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot1.VI_1; __SlotChannel[2] = @Slot1.VI_9; __SlotChannel[3] = @Slot1.VI_17; __SlotChannel[4] = @Slot1.VI_25; __SlotChannel[5] = @Slot1.VI_33; __SlotChannel[6] = @Slot1.VI_41; __SlotChannel[7] = @Slot1.VI_49; __SlotChannel[8] = @Slot1.VI_57; }
    }
    __Pin { __Name = VI_12_HF; __XCoord = (0,0); __Shape = 0; __PinType = Type_HDVI; 
        __Connection[0] { __Instrument { "HDVI" }; __SlotChannel[1] = @Slot1.VI_2; __SlotChannel[2] = @Slot1.VI_10; __SlotChannel[3] = @Slot1.VI_18; __SlotChannel[4] = @Slot1.VI_26; __SlotChannel[5] = @Slot1.VI_34; __SlotChannel[6] = @Slot1.VI_42; __SlotChannel[7] = @Slot1.VI_50; __SlotChannel[8] = @Slot1.VI_58; }
    }
    __MaxSite = 8;
    __SyncToConfig = __True;
}

__AdapterBoard WT2_8Sites_for_PMVIx {
   __Pin { __Name = VI_11_HF; __XCoord = (0,0); __Shape = 0; __PinType = Type_PMVIx; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = @Slot0.VI_1; __SlotChannel[2] = @Slot0.VI_9; __SlotChannel[3] = @Slot0.VI_17; __SlotChannel[4] = @Slot0.VI_25; __SlotChannel[5] = @Slot0.VI_33; __SlotChannel[6] = @Slot0.VI_41; __SlotChannel[7] = @Slot0.VI_49; __SlotChannel[8] = @Slot0.VI_57; }
    }
    __Pin { __Name = VI_12_HF; __XCoord = (0,0); __Shape = 0; __PinType = Type_PMVIx; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = @Slot0.VI_2; __SlotChannel[2] = @Slot0.VI_10; __SlotChannel[3] = @Slot0.VI_18; __SlotChannel[4] = @Slot0.VI_26; __SlotChannel[5] = @Slot0.VI_34; __SlotChannel[6] = @Slot0.VI_42; __SlotChannel[7] = @Slot0.VI_50; __SlotChannel[8] = @Slot0.VI_58; }
    }
    __MaxSite = 8;
    __SyncToConfig = __True;
}

__AdapterBoard WT2_8Sites_NGVI8_for_ch1_2 {
    __Pin { __Name = VI_01_HF; __XCoord = (0,0); __Shape = 0; __PinType = Type_NGVI8; 
        __Connection[0] { __Instrument { "NGVI" }; __SlotChannel[1] = @Slot0.VI_1_A; __SlotChannel[2] = @Slot0.VI_2_A; __SlotChannel[3] = @Slot0.VI_3_A; __SlotChannel[4] = @Slot0.VI_4_A; __SlotChannel[5] = @Slot0.VI_5_A; __SlotChannel[6] = @Slot0.VI_6_A; __SlotChannel[7] = @Slot0.VI_7_A; __SlotChannel[8] = @Slot0.VI_8_A; }
    }
    __Pin { __Name = VI_02_HF; __XCoord = (0,0); __Shape = 0; __PinType = Type_NGVI8; 
        __Connection[0] { __Instrument { "NGVI" }; __SlotChannel[1] = @Slot1.VI_1_A; __SlotChannel[2] = @Slot1.VI_2_A; __SlotChannel[3] = @Slot1.VI_3_A; __SlotChannel[4] = @Slot1.VI_4_A; __SlotChannel[5] = @Slot1.VI_5_A; __SlotChannel[6] = @Slot1.VI_6_A; __SlotChannel[7] = @Slot1.VI_7_A; __SlotChannel[8] = @Slot1.VI_8_A; }
    }
    __MaxSite = 8;
    __SyncToConfig = __True;
}

__AdapterBoard WT2_8Sites_NGVI8_for_ch11_12 {
    __Pin { __Name = VI_11_HF; __XCoord = (0,0); __Shape = 0; __PinType = Type_NGVI8; 
        __Connection[0] { __Instrument { "NGVI" }; __SlotChannel[1] = @Slot0.VI_1_A; __SlotChannel[2] = @Slot0.VI_2_A; __SlotChannel[3] = @Slot0.VI_3_A; __SlotChannel[4] = @Slot0.VI_4_A; __SlotChannel[5] = @Slot0.VI_5_A; __SlotChannel[6] = @Slot0.VI_6_A; __SlotChannel[7] = @Slot0.VI_7_A; __SlotChannel[8] = @Slot0.VI_8_A; }
    }
    __Pin { __Name = VI_12_HF; __XCoord = (0,0); __Shape = 0; __PinType = Type_NGVI8; 
        __Connection[0] { __Instrument { "NGVI" }; __SlotChannel[1] = @Slot1.VI_1_A; __SlotChannel[2] = @Slot1.VI_2_A; __SlotChannel[3] = @Slot1.VI_3_A; __SlotChannel[4] = @Slot1.VI_4_A; __SlotChannel[5] = @Slot1.VI_5_A; __SlotChannel[6] = @Slot1.VI_6_A; __SlotChannel[7] = @Slot1.VI_7_A; __SlotChannel[8] = @Slot1.VI_8_A; }
    }
    __MaxSite = 8;
    __SyncToConfig = __True;
}

__AdapterBoard WT2_8Sites_VI100_16 {
    __Pin { __Name = VI_11_HF; __XCoord = (0,0); __Shape = 0; __PinType = Type_VI100; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = @Slot0.VI_1_A; __SlotChannel[2] = @Slot0.VI_2_A; __SlotChannel[3] = @Slot0.VI_3_A; __SlotChannel[4] = @Slot0.VI_4_A; __SlotChannel[5] = @Slot0.VI_5_A; __SlotChannel[6] = @Slot0.VI_6_A; __SlotChannel[7] = @Slot0.VI_7_A; __SlotChannel[8] = @Slot0.VI_8_A; }
    }
    __Pin { __Name = VI_12_HF; __XCoord = (0,0); __Shape = 0; __PinType = Type_VI100; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = @Slot0.VI_9_A; __SlotChannel[2] = @Slot0.VI_10_A; __SlotChannel[3] = @Slot0.VI_11_A; __SlotChannel[4] = @Slot0.VI_12_A; __SlotChannel[5] = @Slot0.VI_13_A; __SlotChannel[6] = @Slot0.VI_14_A; __SlotChannel[7] = @Slot0.VI_15_A; __SlotChannel[8] = @Slot0.VI_16_A; }
    }
    __MaxSite = 8;
    __SyncToConfig = __True;
}

__AdapterBoard WT2_8Sites_VI100_32 {
    __Pin { __Name = VI_11_HF; __XCoord = (0,0); __Shape = 0; __PinType = Type_VI100; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = @Slot0.VI_1_A; __SlotChannel[2] = @Slot0.VI_2_A; __SlotChannel[3] = @Slot0.VI_3_A; __SlotChannel[4] = @Slot0.VI_4_A; __SlotChannel[5] = @Slot0.VI_5_A; __SlotChannel[6] = @Slot0.VI_17_A; __SlotChannel[7] = @Slot0.VI_18_A; __SlotChannel[8] = @Slot0.VI_19_A; }
    }
    __Pin { __Name = VI_12_HF; __XCoord = (0,0); __Shape = 0; __PinType = Type_VI100; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = @Slot0.VI_9_A; __SlotChannel[2] = @Slot0.VI_10_A; __SlotChannel[3] = @Slot0.VI_11_A; __SlotChannel[4] = @Slot0.VI_12_A; __SlotChannel[5] = @Slot0.VI_13_A; __SlotChannel[6] = @Slot0.VI_25_A; __SlotChannel[7] = @Slot0.VI_26_A; __SlotChannel[8] = @Slot0.VI_27_A; }
    }
    __MaxSite = 8;
    __SyncToConfig = __True;
}

__AdapterBoard WT2_8Sites_VIS16 {
    __Pin { __Name = VI_11_HF; __XCoord = (0,0); __Shape = 0; __PinType = Type_VIS16; 
        __Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_1; __SlotChannel[2] = @Slot0.VI_2; __SlotChannel[3] = @Slot0.VI_3; __SlotChannel[4] = @Slot0.VI_4; __SlotChannel[5] = @Slot0.VI_5; __SlotChannel[6] = @Slot0.VI_6; __SlotChannel[7] = @Slot0.VI_7; __SlotChannel[8] = @Slot0.VI_8; }
    }
    __Pin { __Name = VI_12_HF; __XCoord = (0,0); __Shape = 0; __PinType = Type_VIS16; 
        __Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_9; __SlotChannel[2] = @Slot0.VI_10; __SlotChannel[3] = @Slot0.VI_11; __SlotChannel[4] = @Slot0.VI_12; __SlotChannel[5] = @Slot0.VI_13; __SlotChannel[6] = @Slot0.VI_14; __SlotChannel[7] = @Slot0.VI_15; __SlotChannel[8] = @Slot0.VI_16; }
    }
    __MaxSite = 8;
    __SyncToConfig = __True;
}

__PinType Type_DIGITAL {
    __Type = DigitalPin;
}
__PinType Type_HDVI {
    __Type = VIPin;
}
__PinType Type_PMVIx {
    __Type = VIPin;
}
__PinType Type_VIS16 {
    __Type = VIPin;
}
__PinType Type_NGVI8 {
    __Type = VIPin;
}
__PinType Type_VI100 {
    __Type = VIPin;
}
__PinType Type_Null {
    __Type = NullPin;
}
__PinGroup ALL_FPVI {
    __Group = __Expression { __String = "VI_01_HF + VI_02_HF + VI_03_HF + VI_04_HF + VI_05_HF + VI_06_HF + VI_07_HF + VI_08_HF + VI_11_HF + VI_12_HF + VI_13_HF + VI_14_HF + VI_15_HF + VI_16_HF + VI_17_HF + VI_18_HF"; }
}

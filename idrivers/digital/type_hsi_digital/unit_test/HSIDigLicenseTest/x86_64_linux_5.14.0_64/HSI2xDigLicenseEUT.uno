Unison:SyntaxRevision1909.20;
 

__PinType null_pt {
    __Type = NullPin;
}
__PinType serdes_in_pt {
    __Type = SerDesPin;
    __Direction = Input;
}
__PinType serdes_out_pt {
    __Type = SerDesPin;
    __Direction = Output;
}
__PinType my_res_pt {
    __Type = ResourcePin;
}

__PinType pwt_pt {
    __Type = DigitalPin;
}

__AdapterBoard lb_Empty {
}


__AdapterBoard lb_License_8_lanes {
    __Pin { __Name = P000; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_1_P; __SlotChannel[2] = @Slot1.TX_1_P; __SlotChannel[3] = @Slot2.TX_1_P; __SlotChannel[4] = @Slot3.TX_1_P; }
    }
    __Pin { __Name = P000n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_1_N; __SlotChannel[2] = @Slot1.TX_1_N; __SlotChannel[3] = @Slot2.TX_1_N; __SlotChannel[4] = @Slot3.TX_1_N; }
    }
    __Pin { __Name = P001; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_2_P; __SlotChannel[2] = @Slot1.TX_2_P; __SlotChannel[3] = @Slot2.TX_2_P; __SlotChannel[4] = @Slot3.TX_2_P; }
    }
    __Pin { __Name = P001n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_2_N; __SlotChannel[2] = @Slot1.TX_2_N; __SlotChannel[3] = @Slot2.TX_2_N; __SlotChannel[4] = @Slot3.TX_2_N; }
    }
    __Pin { __Name = P002; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_3_P; __SlotChannel[2] = @Slot1.TX_3_P; __SlotChannel[3] = @Slot2.TX_3_P; __SlotChannel[4] = @Slot3.TX_3_P; }
    }
    __Pin { __Name = P002n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_3_N; __SlotChannel[2] = @Slot1.TX_3_N; __SlotChannel[3] = @Slot2.TX_3_N; __SlotChannel[4] = @Slot3.TX_3_N; }
    }
    __Pin { __Name = P003; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_4_P; __SlotChannel[2] = @Slot1.TX_4_P; __SlotChannel[3] = @Slot2.TX_4_P; __SlotChannel[4] = @Slot3.TX_4_P; }
    }
    __Pin { __Name = P003n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_4_N; __SlotChannel[2] = @Slot1.TX_4_N; __SlotChannel[3] = @Slot2.TX_4_N; __SlotChannel[4] = @Slot3.TX_4_N; }
    }
    __Pin { __Name = P004; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_5_P; __SlotChannel[2] = @Slot1.TX_5_P; __SlotChannel[3] = @Slot2.TX_5_P; __SlotChannel[4] = @Slot3.TX_5_P; }
    }
    __Pin { __Name = P004n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_5_N; __SlotChannel[2] = @Slot1.TX_5_N; __SlotChannel[3] = @Slot2.TX_5_N; __SlotChannel[4] = @Slot3.TX_5_N; }
    }
    __Pin { __Name = P005; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_6_P; __SlotChannel[2] = @Slot1.TX_6_P; __SlotChannel[3] = @Slot2.TX_6_P; __SlotChannel[4] = @Slot3.TX_6_P; }
    }
    __Pin { __Name = P005n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_6_N; __SlotChannel[2] = @Slot1.TX_6_N; __SlotChannel[3] = @Slot2.TX_6_N; __SlotChannel[4] = @Slot3.TX_6_N; }
    }
    __Pin { __Name = P006; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_7_P; __SlotChannel[2] = @Slot1.TX_7_P; __SlotChannel[3] = @Slot2.TX_7_P; __SlotChannel[4] = @Slot3.TX_7_P; }
    }
    __Pin { __Name = P006n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_7_N; __SlotChannel[2] = @Slot1.TX_7_N; __SlotChannel[3] = @Slot2.TX_7_N; __SlotChannel[4] = @Slot3.TX_7_N; }
    }
    __Pin { __Name = P007; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_8_P; __SlotChannel[2] = @Slot1.TX_8_P; __SlotChannel[3] = @Slot2.TX_8_P; __SlotChannel[4] = @Slot3.TX_8_P; }
    }
    __Pin { __Name = P007n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_8_N; __SlotChannel[2] = @Slot1.TX_8_N; __SlotChannel[3] = @Slot2.TX_8_N; __SlotChannel[4] = @Slot3.TX_8_N; }
    }
    __Pin { __Name = P000_GX; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_0; __SlotChannel[2] = @Slot0.DP_16; __SlotChannel[3] = @Slot0.DP_32; __SlotChannel[4] = @Slot0.DP_48; }
    }
    __Pin { __Name = P001_GX; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_1; __SlotChannel[2] = @Slot0.DP_17; __SlotChannel[3] = @Slot0.DP_33; __SlotChannel[4] = @Slot0.DP_49; }
    }
    __Pin { __Name = P002_GX; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_2; __SlotChannel[2] = @Slot0.DP_18; __SlotChannel[3] = @Slot0.DP_34; __SlotChannel[4] = @Slot0.DP_50; }
    }
    __Pin { __Name = P003_GX; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_3; __SlotChannel[2] = @Slot0.DP_19; __SlotChannel[3] = @Slot0.DP_35; __SlotChannel[4] = @Slot0.DP_51; }
    }
    __MaxSite = 4;
    __SyncToConfig = __True;
}
 

__AdapterBoard lb_License_8_lanes_1Slot {
    __Pin { __Name = P000; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_1_P; }
    }
    __Pin { __Name = P000n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_1_N; }
    }
    __Pin { __Name = P001; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_2_P; }
    }
    __Pin { __Name = P001n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_2_N; }
    }
    __Pin { __Name = P002; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_3_P; }
    }
    __Pin { __Name = P002n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_3_N; }
    }
    __Pin { __Name = P003; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_4_P; }
    }
    __Pin { __Name = P003n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_4_N; }
    }
    __Pin { __Name = P004; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_5_P; }
    }
    __Pin { __Name = P004n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_5_N; }
    }
    __Pin { __Name = P005; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_6_P; }
    }
    __Pin { __Name = P005n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_6_N; }
    }
    __Pin { __Name = P006; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_7_P; }
    }
    __Pin { __Name = P006n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_7_N; }
    }
    __Pin { __Name = P007; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_8_P; }
    }
    __Pin { __Name = P007n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_8_N; }
    }

    __Pin { __Name = P000_GX; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_0; }
    }
    __Pin { __Name = P001_GX; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_1; }
    }
    __Pin { __Name = P002_GX; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_2; }
    }
    __Pin { __Name = P003_GX; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_3; }
    }

    __SyncToConfig = __True;
}


__AdapterBoard lb_License_32_lanes_1Slot {
    __Pin { __Name = P000; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_1_P; }
    }
    __Pin { __Name = P000n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_1_N; }
    }
    __Pin { __Name = P001; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_2_P; }
    }
    __Pin { __Name = P001n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_2_N; }
    }
    __Pin { __Name = P002; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_3_P; }
    }
    __Pin { __Name = P002n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_3_N; }
    }
    __Pin { __Name = P003; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_4_P; }
    }
    __Pin { __Name = P003n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_4_N; }
    }
    __Pin { __Name = P004; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_5_P; }
    }
    __Pin { __Name = P004n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_5_N; }
    }
    __Pin { __Name = P005; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_6_P; }
    }
    __Pin { __Name = P005n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_6_N; }
    }
    __Pin { __Name = P006; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_7_P; }
    }
    __Pin { __Name = P006n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_7_N; }
    }
    __Pin { __Name = P007; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_8_P; }
    }
    __Pin { __Name = P007n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_8_N; }
    }
    __Pin { __Name = P008; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_9_P; }
    }
    __Pin { __Name = P008n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_9_N; }
    }
    __Pin { __Name = P009; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_10_P; }
    }
    __Pin { __Name = P009n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_10_N; }
    }
    __Pin { __Name = P010; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_11_P; }
    }
    __Pin { __Name = P010n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_11_N; }
    }
    __Pin { __Name = P011; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_12_P; }
    }
    __Pin { __Name = P011n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_12_N; }
    }
    __Pin { __Name = P012; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_13_P; }
    }
    __Pin { __Name = P012n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_13_N; }
    }
    __Pin { __Name = P013; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_14_P; }
    }
    __Pin { __Name = P013n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_14_N; }
    }
    __Pin { __Name = P014; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_15_P; }
    }
    __Pin { __Name = P014n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_15_N; }
    }
    __Pin { __Name = P015; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_16_P; }
    }
    __Pin { __Name = P015n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_16_N; }
    }
    __Pin { __Name = P016; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_17_P; }
    }
    __Pin { __Name = P016n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_17_N; }
    }
    __Pin { __Name = P017; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_18_P; }
    }
    __Pin { __Name = P017n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_18_N; }
    }
    __Pin { __Name = P018; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_19_P; }
    }
    __Pin { __Name = P018n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_19_N; }
    }
    __Pin { __Name = P019; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_20_P; }
    }
    __Pin { __Name = P019n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_20_N; }
    }
    __Pin { __Name = P020; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_21_P; }
    }
    __Pin { __Name = P020n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_21_N; }
    }
    __Pin { __Name = P021; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_22_P; }
    }
    __Pin { __Name = P021n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_22_N; }
    }
    __Pin { __Name = P022; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_23_P; }
    }
    __Pin { __Name = P022n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_23_N; }
    }
    __Pin { __Name = P023; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_24_P; }
    }
    __Pin { __Name = P023n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_24_N; }
    }
    __Pin { __Name = P024; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_25_P; }
    }
    __Pin { __Name = P024n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_25_N; }
    }
    __Pin { __Name = P025; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_26_P; }
    }
    __Pin { __Name = P025n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_26_N; }
    }
    __Pin { __Name = P026; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_27_P; }
    }
    __Pin { __Name = P026n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_27_N; }
    }
    __Pin { __Name = P027; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_28_P; }
    }
    __Pin { __Name = P027n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_28_N; }
    }
    __Pin { __Name = P028; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_29_P; }
    }
    __Pin { __Name = P028n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_29_N; }
    }
    __Pin { __Name = P029; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_30_P; }
    }
    __Pin { __Name = P029n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_30_N; }
    }
    __Pin { __Name = P030; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_31_P; }
    }
    __Pin { __Name = P030n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_31_N; }
    }
    __Pin { __Name = P031; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_32_P; }
    }
    __Pin { __Name = P031n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_32_N; }
    }

    __Pin { __Name = P000_GX; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_0; }
    }
    __Pin { __Name = P001_GX; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_1; }
    }
    __Pin { __Name = P002_GX; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_2; }
    }
    __Pin { __Name = P003_GX; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_3; }
    }

    __SyncToConfig = __True;
}
 

__AdapterBoard lb_License_32_lanes {
    __Pin { __Name = P000; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_1_P; __SlotChannel[2] = @Slot0.TX_17_P; __SlotChannel[3] = @Slot0.TX_9_P; __SlotChannel[4] = @Slot0.TX_25_P; }
    }
    __Pin { __Name = P000n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_1_N; __SlotChannel[2] = @Slot0.TX_17_N; __SlotChannel[3] = @Slot0.TX_9_N; __SlotChannel[4] = @Slot0.TX_25_N; }
    }
    __Pin { __Name = P001; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_2_P; __SlotChannel[2] = @Slot0.TX_18_P; __SlotChannel[3] = @Slot0.TX_10_P; __SlotChannel[4] = @Slot0.TX_26_P; }
    }
    __Pin { __Name = P001n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_2_N; __SlotChannel[2] = @Slot0.TX_18_N; __SlotChannel[3] = @Slot0.TX_10_N; __SlotChannel[4] = @Slot0.TX_26_N; }
    }
    __Pin { __Name = P002; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_3_P; __SlotChannel[2] = @Slot0.TX_19_P; __SlotChannel[3] = @Slot0.TX_11_P; __SlotChannel[4] = @Slot0.TX_27_P; }
    }
    __Pin { __Name = P002n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_3_N; __SlotChannel[2] = @Slot0.TX_19_N; __SlotChannel[3] = @Slot0.TX_11_N; __SlotChannel[4] = @Slot0.TX_27_N; }
    }
    __Pin { __Name = P003; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_4_P; __SlotChannel[2] = @Slot0.TX_20_P; __SlotChannel[3] = @Slot0.TX_12_P; __SlotChannel[4] = @Slot0.TX_28_P; }
    }
    __Pin { __Name = P003n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_4_N; __SlotChannel[2] = @Slot0.TX_20_N; __SlotChannel[3] = @Slot0.TX_12_N; __SlotChannel[4] = @Slot0.TX_28_N; }
    }
    __Pin { __Name = P004; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_5_P; __SlotChannel[2] = @Slot0.TX_21_P; __SlotChannel[3] = @Slot0.TX_13_P; __SlotChannel[4] = @Slot0.TX_29_P; }
    }
    __Pin { __Name = P004n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_5_N; __SlotChannel[2] = @Slot0.TX_21_N; __SlotChannel[3] = @Slot0.TX_13_N; __SlotChannel[4] = @Slot0.TX_29_N; }
    }
    __Pin { __Name = P005; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_6_P; __SlotChannel[2] = @Slot0.TX_22_P; __SlotChannel[3] = @Slot0.TX_14_P; __SlotChannel[4] = @Slot0.TX_30_P; }
    }
    __Pin { __Name = P005n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_6_N; __SlotChannel[2] = @Slot0.TX_22_N; __SlotChannel[3] = @Slot0.TX_14_N; __SlotChannel[4] = @Slot0.TX_30_N; }
    }
    __Pin { __Name = P006; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_7_P; __SlotChannel[2] = @Slot0.TX_23_P; __SlotChannel[3] = @Slot0.TX_15_P; __SlotChannel[4] = @Slot0.TX_31_P; }
    }
    __Pin { __Name = P006n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_7_N; __SlotChannel[2] = @Slot0.TX_23_N; __SlotChannel[3] = @Slot0.TX_15_N; __SlotChannel[4] = @Slot0.TX_31_N; }
    }
    __Pin { __Name = P007; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_8_P; __SlotChannel[2] = @Slot0.TX_24_P; __SlotChannel[3] = @Slot0.TX_16_P; __SlotChannel[4] = @Slot0.TX_32_P; }
    }
    __Pin { __Name = P007n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; 
        __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[1] = @Slot0.TX_8_N; __SlotChannel[2] = @Slot0.TX_24_N; __SlotChannel[3] = @Slot0.TX_16_N; __SlotChannel[4] = @Slot0.TX_32_N; }
    }

    __Pin { __Name = P000_GX; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_0; __SlotChannel[2] = @Slot0.DP_16; __SlotChannel[3] = @Slot0.DP_32; __SlotChannel[4] = @Slot0.DP_48; }
    }
    __Pin { __Name = P001_GX; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_1; __SlotChannel[2] = @Slot0.DP_17; __SlotChannel[3] = @Slot0.DP_33; __SlotChannel[4] = @Slot0.DP_49; }
    }
    __Pin { __Name = P002_GX; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_2; __SlotChannel[2] = @Slot0.DP_18; __SlotChannel[3] = @Slot0.DP_34; __SlotChannel[4] = @Slot0.DP_50; }
    }
    __Pin { __Name = P003_GX; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_3; __SlotChannel[2] = @Slot0.DP_19; __SlotChannel[3] = @Slot0.DP_35; __SlotChannel[4] = @Slot0.DP_51; }
    }

    __MaxSite = 4;
    __SyncToConfig = __True;
}
                                                                                      


__PinGroup AllHSIPatternPins {
    __Group = __Expression { __String = "P007 + P006 + P005 + P004 + P003 + P002 + P001 + P000"; }
}

__PinGroup AllGXPatternPins {
    __Group = __Expression { __String = "P003_GX + P002_GX + P001_GX + P000_GX"; }
}

__PinGroup AllGXPins {
    __Group = __Expression { __String = "AllGXPatternPins"; }
}

__PinGroup AllHSIPins {
    __Group = __Expression { __String = "AllHSIPatternPins+AllHSIPinsN"; }
}

__PinGroup AllHSIPinsN {
    __Group = __Expression { __String = "P007n + P006n + P005n + P004n + P003n + P002n + P001n + P000n"; }
}


__PinGroup AllPins {
    __Group = __Expression { __String = "AllHSIPins"; }
}


__PinGroup AllHSIPatternPins2G {
    __Group = __Expression { __String = "P015 + P014 + P013 + P012 + P011 + P010 + P009 + P008 +
                                         P007 + P006 + P005 + P004 + P003 + P002 + P001 + P000"; }
}

__PinGroup AllHSIPinsN2G {
    __Group = __Expression { __String = "P015n + P014n + P013n + P012n + P011n + P010n + P009n + P008n +
                                         P007n + P006n + P005n + P004n + P003n + P002n + P001n + P000n"; }
}


__PinGroup AllHSIPatternPins4G {
    __Group = __Expression { __String = "P007 + P006 + P005 + P004 + P003 + P002 + P001 + P000"; }
}

__PinGroup AllHSIPinsN4G {
    __Group = __Expression { __String = "P007n + P006n + P005n + P004n + P003n + P002n + P001n + P000n"; }
}


__PinGroup AllHSIPatternPinsHS {
    __Group = __Expression { __String = "P003 + P002 + P001 + P000"; }
}

__PinGroup AllHSIPinsNHS {
    __Group = __Expression { __String = "P003n + P002n + P001n + P000n"; }
}


__PinGroup AllHSIPatternPins12G {
    __Group = __Expression { __String = "P001 + P000"; }
}

__PinGroup AllHSIPinsN12G {
    __Group = __Expression { __String = "P001n + P000n"; }
}


__PinGroup AllHSIPatternPins32 {
    __Group = __Expression { __String = "P031 + P030 + P029 + P028 + P027 + P026 + P025 + P024 +
                                         P023 + P022 + P021 + P020 + P019 + P018 + P017 + P016 + 
                                         P015 + P014 + P013 + P012 + P011 + P010 + P009 + P008 +
                                         P007 + P006 + P005 + P004 + P003 + P002 + P001 + P000"; }
}

__PinGroup AllHSIPinsN32 {
    __Group = __Expression { __String = "P031n + P030n + P029n + P028n + P027n + P026n + P025n + P024n +
                                         P023n + P022n + P021n + P020n + P019n + P018n + P017n + P016n + 
                                         P015n + P014n + P013n + P012n + P011n + P010n + P009n + P008n +
                                         P007n + P006n + P005n + P004n + P003n + P002n + P001n + P000n"; }
}



__Spec SpecTiming {
    __Category TCat400Mhz {
        t0_freq = "400MHz";
        t0_per = "1 / (t0_freq)";
        t0_cmp = "0nS";
        t0_drv = "0nS";
        t0_io = "0nS";
        t0_offset = "t0_per * 33%";
        t1_freq = "100KHz";
        t1_per = "1 / t1_freq";
        t1_cmp = "0nS";
        t1_offset = "t1_per * 33%";
    }
    __Category TCat2Ghz {
        t0_freq = "2GHz";
        t0_per = "1 / (t0_freq)";
        t0_cmp = "0nS";
        t0_drv = "0nS";
        t0_io = "0nS";
        t0_offset = "t0_per * 33%";
        t1_freq = "100KHz";
        t1_per = "1 / t1_freq";
        t1_cmp = "0nS";
        t1_offset = "t1_per * 33%";
    }
    __Category TCat4Ghz {
        t0_freq = "4GHz";
        t0_per = "1 / (t0_freq)";
        t0_cmp = "0nS";
        t0_drv = "0nS";
        t0_io = "0nS";
        t0_offset = "t0_per * 33%";
        t1_freq = "100KHz";
        t1_per = "1 / t1_freq";
        t1_cmp = "0nS";
        t1_offset = "t1_per * 33%";
    }
    __Category TCat8Ghz {
        t0_freq = "8GHz";
        t0_per = "1 / (t0_freq)";
        t0_cmp = "0nS";
        t0_drv = "0nS";
        t0_io = "0nS";
        t0_offset = "t0_per * 33%";
        t1_freq = "100KHz";
        t1_per = "1 / t1_freq";
        t1_cmp = "0nS";
        t1_offset = "t1_per * 33%";
    }
    __Category TCat12Ghz {
        t0_freq = "12GHz";
        t0_per = "1 / (t0_freq)";
        t0_cmp = "0nS";
        t0_drv = "0nS";
        t0_io = "0nS";
        t0_offset = "t0_per * 33%";
        t1_freq = "100KHz";
        t1_per = "1 / t1_freq";
        t1_cmp = "0nS";
        t1_offset = "t1_per * 33%";
    }
    __ParamGlobals {
        t0_freq { __Type = Hz; }
        t0_per { __Type = s; }
        t0_cmp { __Type = s; }
        t0_drv { __Type = s; }
        t0_io { __Type = s; }
        t0_offset { __Type = s; }
        t1_freq { __Type = Hz; }
        t1_per { __Type = s; }
        t1_cmp { __Type = s; }
        t1_offset { __Type = s; }
    }
}
__Mask MaskTiming {
    t0_freq = Typ;
    t0_per = Typ;
    t0_cmp = Typ;
    t0_drv = Typ;
    t0_io = Typ;
    t1_freq = Typ;
    t1_per = Typ;
    t0_offset = Typ;
    t1_cmp = Typ;
    t1_offset = Typ;
}

__Spec DCSpec {
    __Category Cat1 {
        vswing = "600mV";
    }
    __ParamGlobals {
        vswing { __Type = V; }
    }
}
__Mask DCMask {
    vswing = Typ;
}

__Levels SerdesLevels {
    __AlwaysExec = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
    __Column[0] {
        __LevelsColumnType = __SerDesType;
        __Title = TxLevels;
        __Group = __Expression { __String = "AllPins"; }
        Vswing = __Expression { __String = "vswing"; }
        Emphasis = __Expression { __String = "0%"; }
    }
}


__Flow FlowMain {
    OnStart = SubFlowOnStart;
    OnReset = evDefaultReset;
    OnPowerDown = SubFlowOnPowerDown;
    OnInitFlow = SubFlowOnInitFlow;
    __LoopNotify = __False;
}
__SubFlow SubFlowOnStart {
    __Node ProgramExecDone_56 {
        __XCoord = (525,92);
        __InputPosition = 252;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = Program_Done;
    }
    __Node Func_Fail_26 {
        __XCoord = (216,216);
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = Func_Fail;
    }
    __TestGroup TG_Test1 {
        __XCoord = (96,69);
        __Port[0] {
            __PortPosition = 84;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __SpecPairs {
            DCSpec = __Expression { __String = "DCSpec.Cat1"; __Type = INTEGER; }
            SpecTiming = __Expression { __String = "SpecTiming.TCat400Mhz"; __Type = INTEGER; }
        }
        __TestID = "1000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Mask[0] = DCMask;
            __Mask[1] = MaskTiming;
            __Entry[0] = PatSetup1;
            __Entry[1] = SerdesLevels;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
        }
    }
    __TestGroup TG_Test2Ghz {
        __XCoord = (96,69);
        __Port[0] {
            __PortPosition = 84;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __SpecPairs {
            DCSpec = __Expression { __String = "DCSpec.Cat1"; __Type = INTEGER; }
            SpecTiming = __Expression { __String = "SpecTiming.TCat2Ghz"; __Type = INTEGER; }
        }
        __TestID = "1000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Mask[0] = DCMask;
            __Mask[1] = MaskTiming;
            __Entry[0] = PatSetup1;
            __Entry[1] = SerdesLevels;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
        }
    }
    __TestGroup TG_Test4Ghz {
        __XCoord = (96,69);
        __Port[0] {
            __PortPosition = 84;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __SpecPairs {
            DCSpec = __Expression { __String = "DCSpec.Cat1"; __Type = INTEGER; }
            SpecTiming = __Expression { __String = "SpecTiming.TCat4Ghz"; __Type = INTEGER; }
        }
        __TestID = "1000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Mask[0] = DCMask;
            __Mask[1] = MaskTiming;
            __Entry[0] = PatSetup1;
            __Entry[1] = SerdesLevels;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
        }
    }
    __TestGroup TG_Test8Ghz {
        __XCoord = (96,69);
        __Port[0] {
            __PortPosition = 84;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __SpecPairs {
            DCSpec = __Expression { __String = "DCSpec.Cat1"; __Type = INTEGER; }
            SpecTiming = __Expression { __String = "SpecTiming.TCat8Ghz"; __Type = INTEGER; }
        }
        __TestID = "1000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Mask[0] = DCMask;
            __Mask[1] = MaskTiming;
            __Entry[0] = PatSetup1;
            __Entry[1] = SerdesLevels;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
        }
    }
    __TestGroup TG_Test12Ghz {
        __XCoord = (96,69);
        __Port[0] {
            __PortPosition = 84;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __SpecPairs {
            DCSpec = __Expression { __String = "DCSpec.Cat1"; __Type = INTEGER; }
            SpecTiming = __Expression { __String = "SpecTiming.TCat12Ghz"; __Type = INTEGER; }
        }
        __TestID = "1000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Mask[0] = DCMask;
            __Mask[1] = MaskTiming;
            __Entry[0] = PatSetup1;
            __Entry[1] = SerdesLevels;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
        }
    }
    __TestGroup TestGroup_Mixed {
        __XCoord = (308,282);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __SpecPairs { 
            DCSpec = __Expression { __String = "DCSpec.Cat1"; __Type = INTEGER; }
            SpecTiming = __Expression { __String = "SpecTiming.TCat2Ghz"; __Type = INTEGER; }
        }
        __TestID = "3000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Mask[0] = DCMask;
            __Mask[1] = MaskTiming;
            __Entry[0] = PatSetupMixed;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = LTXC::FuncTest;
                    ShowAdditionalArgs = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    TestPins = __Expression { __String = "AllPins"; }
                    TestPatterns = __Expression { __String = "'PatMixed'"; }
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
    __StartNode = TG_Test1;
    __PortConnections {
        TG_Test1 __Port[0] = TG_Test12Ghz;
        TG_Test1 __Port[1] = TG_Test12Ghz;
        TG_Test2Ghz __Port[0] = TestGroup_Mixed;
        TG_Test2Ghz __Port[1] = TestGroup_Mixed;
        TG_Test4Ghz __Port[0] = TG_Test2Ghz;
        TG_Test4Ghz __Port[1] = TG_Test2Ghz;
        TG_Test8Ghz __Port[0] = TG_Test4Ghz;
        TG_Test8Ghz __Port[1] = TG_Test4Ghz;
        TG_Test12Ghz __Port[0] = TG_Test8Ghz;
        TG_Test12Ghz __Port[1] = TG_Test8Ghz;
    }
}
__SubFlow SubFlowOnPowerDown {
    __TestGroup TG_DisconnectPins {
        __XCoord = (80,40);
        __Port[0] {
            __PortPosition = 90;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "6000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __EnableExpression = __Expression { __String = "TRUE"; }
            }
        }
    }
    __StartNode = TG_DisconnectPins;
}
__SubFlow SubFlowOnInitFlow {
    __TestGroup TG_ConnectPins {
        __XCoord = (80,40);
        __Port[0] {
            __PortPosition = 90;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "5000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __EnableExpression = __Expression { __String = "TRUE"; }
            }
        }
    }
    __StartNode = TG_ConnectPins;
}
__SubFlow evDefaultReset {
}
__Bin evResetBin {
    __Number = 0;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 0;
}
__BinMap BinMap0 {
    __Bin evResetBin = 0;
    __Bin Func_Fail = 20;
    __Bin Program_Done = 10;
    __Bin PassFocusCal = 20;
    __Bin FCal_Done = 10;
    __Bin FailFocusCal = 20;
    __Bin evDefaultBin = 0;
}

//-----------------------------------------------------------
__ExternalRef {
    __Type = __UnitTestLibrary;
    __Cache = HSIPatternLoaderHUTLIB.utso;
    __Path = "./";
}

__TestProg HSIPatternLoaderHUT {
    __ParamCheck = 1;
    __AdapterBoard = lb_License_8_lanes;
    __Flow = FlowMain;
    __BinMap = BinMap0;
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
        __Attribute ASCIIShortSummary = __True;
        __Attribute ASCIISummaryOnly = __False;
        __Attribute ASCIIWaferSublotSummary = __True;
        __Attribute AppendPinName = __True;
        __Attribute EnableDebugText = __True;
        __Attribute EnableScan2007 = __False;
        __Attribute EnableVerbose = __True;
        __Attribute EnhancedFunctionalChars = __True;
        __Attribute PerSiteSummary = __True;
        __Attribute UnitAutoscaling = __True;
    }
    __CollectTestSummaryInfo = __True;
    __FunctionalFails = 512;
    __CalMethod = __Expression { __String = "CalMethod:Standard"; }
    __IOStreamList[0] {
        __IOStreamType = DataViewIO;
        __IOStreamCode = 0x800019fb;
    }
    __LotTypeSummary = "Lot";
    __ReportSummary = "Final";
    __FastBinning = __True;
    __ShowAllExecTime = __False;
    __SearchPaths {
      "$CUSTOMER_DIR/unison/ltx/methods";
      "$CUSTOMER_DIR/unison/ltx/libraries";
    }
}
__Bin Program_Done {
    __Number = 10;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 3;
}
__Bin Func_Fail {
    __Number = 20;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin FCal_Done {
    __Number = 11;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 3;
}
__Bin PassFocusCal {
    __Number = 50;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__SubFlow CalFlow {
    __TestGroup UserCalibration {
        __XCoord = (82,41);
        __Port[0] {
            __PortPosition = 90;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __SpecPairs {
            DCSpec = __Expression { __String = "DCSpec.Cat1"; __Type = INTEGER; }
            SpecTiming = __Expression { __String = "SpecTiming.TCat400Mhz"; __Type = INTEGER; }
        }
        __TestID = "2000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Mask[0] = MaskTiming;
            __Mask[1] = DCMask;
            __Entry[0] = SerdesLevels;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __EnableExpression = __Expression { __String = "FALSE"; }
                __TestMethod {
                    __Name = LTXC::FocusCalibration;
                    ShowAdditionalArgs = __Expression { __String = "FALSE"; }
                    TestPins = __Expression { __String = "AllPins"; }
                    CalibrationType = __Expression { __String = "FOCUS_CAL_TYPE_ENUM:CALIBRATE_FIXTURE"; }
                    FixtureCalFileName = __Expression { __String = "'HardwareHealthFixtureCalFile'"; }
                    LoadFromFile = __Expression { __String = "FALSE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                }
            }
        }
    }
    __Node PassFocusCal_39 {
        __XCoord = (217,57);
        __InputPosition = 257;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = PassFocusCal;
    }
    __Node FailFocusCal_40 {
        __XCoord = (81,174);
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = FailFocusCal;
    }
    __StartNode = UserCalibration;
    __PortConnections {
        UserCalibration __Port[0] = PassFocusCal_39;
        UserCalibration __Port[1] = FailFocusCal_40;
    }
}
__Bin FailFocusCal {
    __Number = 51;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}



__PatternSetup PatSetup1 {
    __Namespace = "DR1Ns";
    __PatternList {
        __DefaultSourcePath = "./";
        __DefaultBinaryPath = "./";
        __Row Pat1 {
            __File = "Pat1";
        }
    }
    __PatternBurstList {
        __PatternBurst Burst1 {
            __Row {
                __Pattern = Pat1;
                __Action = __Expression { __String = "Burst:Execute"; __Type = Burst:; }
            }
        }
    }
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "AllHSIPatternPins"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOn"; __Type = Drv:; }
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
        __Row {
            __Pins = __Expression { __String = "AllHSIPinsN"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOn"; __Type = Drv:; }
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
        __Row WFT0 {
            WFTable0_early;
        }
    }
}



__PatternSetup PatSetupHS {
    __Namespace = "DR1NHS";
    __PatternList {
        __DefaultSourcePath = "./";
        __DefaultBinaryPath = "./";
        __Row PatHS {
            __File = "PatHS";
        }
    }
    __PatternBurstList {
        __PatternBurst BurstHS {
            __Row {
                __Pattern = PatHS;
                __Action = __Expression { __String = "Burst:Execute"; __Type = Burst:; }
            }
        }
    }
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "AllHSIPatternPinsHS"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOn"; __Type = Drv:; }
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
        __Row {
            __Pins = __Expression { __String = "AllHSIPinsNHS"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOn"; __Type = Drv:; }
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
        __Row WFT0 {
            WFTable0_earlyHS;
        }
    }
}


__PatternSetup PatSetupMixed {
    __Namespace = "DR1Mixed";
    __PatternList {
        __DefaultSourcePath = "./";
        __DefaultBinaryPath = "./";
        __Row PatMixed {
            __File = "PatMixed";
        }
    }
    __PatternBurstList {
        __PatternBurst BurstMixed {
            __Row {
                __Pattern = PatMixed;
                __Action = __Expression { __String = "Burst:Execute"; __Type = Burst:; }
            }
        }
    }
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "AllHSIPins"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOn"; __Type = Drv:; }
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
        __Row {
            __Pins = __Expression { __String = "AllGXPins"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOn"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HISPEED'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'GX1:SLEWRATE:MAX'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'MP1:EXT_XOR:DISABLED'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'HSI2:EXT_PIN:DIFF'"; __Type = STRING; }
        }
    }
    __Clocking {
        __Row WFT0 {
            WFTableMixed_early;
        }
    }
}


__WaveformTable WFTable0_early {
    __FormatSet LTXC_Formats;
    __AliasMap LTXC_DigMap;
    __T0 = __Expression { __String = "t0_per"; __Type = ANY_REAL; }
    __Row WTR0 {
        __Alias = 0, 1;
        __Pins = __Expression { __String = "AllHSIPins"; __Type = PIN; }
        __IOType = IOUnidirect;
        __Drive NRZ {
            __Expression { __String = "t0_drv"; __Type = s; }
        }
    }
}


__WaveformTable WFTable0_earlyHS {
    __FormatSet LTXC_Formats;
    __AliasMap LTXC_DigMap;
    __T0 = __Expression { __String = "t0_per"; __Type = ANY_REAL; }
    __Row WTR0 {
        __Alias = 0, 1;
        __Pins = __Expression { __String = "AllHSIPatternPinsHS+AllHSIPinsNHS"; __Type = PIN; }
        __IOType = IOUnidirect;
        __Drive NRZ {
            __Expression { __String = "t0_drv"; __Type = s; }
        }
    }
}


__WaveformTable WFTableMixed_early {
    __FormatSet LTXC_Formats;
    __AliasMap LTXC_DigMap;
    __T0 = __Expression { __String = "t0_per*64"; __Type = ANY_REAL; }
    __Row WTR0 {
        __Alias = 0, 1;
        __Pins = __Expression { __String = "AllHSIPins+AllGXPins"; __Type = PIN; }
        __IOType = IOUnidirect;
        __Drive NRZ {
            __Expression { __String = "t0_drv"; __Type = s; }
        }
    }
}



__Bin evDefaultBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}

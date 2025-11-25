Unison:U1.0:S4.3;

__PinType null_pt {
    __Type = NullPin;
}
__PinType pwt_pt {
__Type = DigitalPin;
    __Mux = __False;
}

__PinType vi_pt {
__Type = DSPPin;
}
__AdapterBoard Site4 {
	__Pin { __Name = P00; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_0; __SlotChannel[2] = Slot0.DP_32; __SlotChannel[3] = Slot0.DP_64; __SlotChannel[4] = Slot1.DP_0; }
	}
	__Pin { __Name = P01; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_8; __SlotChannel[2] = Slot0.DP_40; __SlotChannel[3] = Slot0.DP_72; __SlotChannel[4] = Slot1.DP_8; }
	}
	__Pin { __Name = P02; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_16; __SlotChannel[2] = Slot0.DP_48; __SlotChannel[3] = Slot0.DP_80; __SlotChannel[4] = Slot1.DP_16; }
	}
	__Pin { __Name = P03; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_24; __SlotChannel[2] = Slot0.DP_56; __SlotChannel[3] = Slot0.DP_88; __SlotChannel[4] = Slot1.DP_24; }
	}
	__MaxSite = 4;
}
__AdapterBoard Site96 {
	__Pin { __Name = P00; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_0; __SlotChannel[2] = Slot1.DP_1; __SlotChannel[3] = Slot1.DP_2; __SlotChannel[4] = Slot1.DP_3; __SlotChannel[5] = Slot1.DP_4; __SlotChannel[6] = Slot1.DP_5; __SlotChannel[7] = Slot1.DP_6; __SlotChannel[8] = Slot1.DP_7; __SlotChannel[9] = Slot1.DP_8; __SlotChannel[10] = Slot1.DP_9; __SlotChannel[11] = Slot1.DP_10; __SlotChannel[12] = Slot1.DP_11; __SlotChannel[13] = Slot1.DP_12; __SlotChannel[14] = Slot1.DP_13; __SlotChannel[15] = Slot1.DP_14; __SlotChannel[16] = Slot1.DP_15; __SlotChannel[17] = Slot1.DP_16; __SlotChannel[18] = Slot1.DP_17; __SlotChannel[19] = Slot1.DP_18; __SlotChannel[20] = Slot1.DP_19; __SlotChannel[21] = Slot1.DP_20; __SlotChannel[22] = Slot1.DP_21; __SlotChannel[23] = Slot1.DP_22; __SlotChannel[24] = Slot1.DP_23; __SlotChannel[25] = Slot1.DP_24; __SlotChannel[26] = Slot1.DP_25; __SlotChannel[27] = Slot1.DP_26; __SlotChannel[28] = Slot1.DP_27; __SlotChannel[29] = Slot1.DP_28; __SlotChannel[30] = Slot1.DP_29; __SlotChannel[31] = Slot1.DP_30; __SlotChannel[32] = Slot1.DP_31; __SlotChannel[33] = Slot1.DP_32; __SlotChannel[34] = Slot1.DP_33; __SlotChannel[35] = Slot1.DP_34; __SlotChannel[36] = Slot1.DP_35; __SlotChannel[37] = Slot1.DP_36; __SlotChannel[38] = Slot1.DP_37; __SlotChannel[39] = Slot1.DP_38; __SlotChannel[40] = Slot1.DP_39; __SlotChannel[41] = Slot1.DP_40; __SlotChannel[42] = Slot1.DP_41; __SlotChannel[43] = Slot1.DP_42; __SlotChannel[44] = Slot1.DP_43; __SlotChannel[45] = Slot1.DP_44; __SlotChannel[46] = Slot1.DP_45; __SlotChannel[47] = Slot1.DP_46; __SlotChannel[48] = Slot1.DP_47; __SlotChannel[49] = Slot1.DP_48; __SlotChannel[50] = Slot1.DP_49; __SlotChannel[51] = Slot1.DP_50; __SlotChannel[52] = Slot1.DP_51; __SlotChannel[53] = Slot1.DP_52; __SlotChannel[54] = Slot1.DP_53; __SlotChannel[55] = Slot1.DP_54; __SlotChannel[56] = Slot1.DP_55; __SlotChannel[57] = Slot1.DP_56; __SlotChannel[58] = Slot1.DP_57; __SlotChannel[59] = Slot1.DP_58; __SlotChannel[60] = Slot1.DP_59; __SlotChannel[61] = Slot1.DP_60; __SlotChannel[62] = Slot1.DP_61; __SlotChannel[63] = Slot1.DP_62; __SlotChannel[64] = Slot1.DP_63; __SlotChannel[65] = Slot1.DP_64; __SlotChannel[66] = Slot1.DP_65; __SlotChannel[67] = Slot1.DP_66; __SlotChannel[68] = Slot1.DP_67; __SlotChannel[69] = Slot1.DP_68; __SlotChannel[70] = Slot1.DP_69; __SlotChannel[71] = Slot1.DP_70; __SlotChannel[72] = Slot1.DP_71; __SlotChannel[73] = Slot1.DP_72; __SlotChannel[74] = Slot1.DP_73; __SlotChannel[75] = Slot1.DP_74; __SlotChannel[76] = Slot1.DP_75; __SlotChannel[77] = Slot1.DP_76; __SlotChannel[78] = Slot1.DP_77; __SlotChannel[79] = Slot1.DP_78; __SlotChannel[80] = Slot1.DP_79; __SlotChannel[81] = Slot1.DP_80; __SlotChannel[82] = Slot1.DP_81; __SlotChannel[83] = Slot1.DP_82; __SlotChannel[84] = Slot1.DP_83; __SlotChannel[85] = Slot1.DP_84; __SlotChannel[86] = Slot1.DP_85; __SlotChannel[87] = Slot1.DP_86; __SlotChannel[88] = Slot1.DP_87; __SlotChannel[89] = Slot1.DP_88; __SlotChannel[90] = Slot1.DP_89; __SlotChannel[91] = Slot1.DP_90; __SlotChannel[92] = Slot1.DP_91; __SlotChannel[93] = Slot1.DP_92; __SlotChannel[94] = Slot1.DP_93; __SlotChannel[95] = Slot1.DP_94; __SlotChannel[96] = Slot1.DP_95; }
	}
	__MaxSite = 96;
         __SerMap {
            __Name = SerMap_96;
            __Type = SerMapSitesOnly;
            __UserExpression[0] {
                __Name = MyExpression_10;
                __Expression = __Expression { __String = "TRUE"; __Mode = Output; }
            }
            __MapRow {
                __Site[1] = 1;
                __Site[2] = 2;
                __Site[3] = 3;
                __Site[4] = 4;
                __Site[5] = 5;
                __Site[6] = 6;
                __Site[7] = 7;
                __Site[8] = 8;
                __Site[9] = 9;
                __Site[10] = 10;
                __Site[11] = 11;
                __Site[12] = 12;
                __Site[13] = 13;
                __Site[14] = 14;
                __Site[15] = 15;
                __Site[16] = 16;
                __Site[17] = 17;
                __Site[18] = 18;
                __Site[19] = 19;
                __Site[20] = 20;
                __Site[21] = 21;
                __Site[22] = 22;
                __Site[23] = 23;
                __Site[24] = 24;
                __Site[25] = 25;
                __Site[26] = 26;
                __Site[27] = 27;
                __Site[28] = 28;
                __Site[29] = 29;
                __Site[30] = 30;
                __Site[31] = 31;
                __Site[32] = 32;
                __Site[33] = 33;
                __Site[34] = 34;
                __Site[35] = 35;
                __Site[36] = 36;
                __Site[37] = 37;
                __Site[38] = 38;
                __Site[39] = 39;
                __Site[40] = 40;
                __Site[41] = 41;
                __Site[42] = 42;
                __Site[43] = 43;
                __Site[44] = 44;
                __Site[45] = 45;
                __Site[46] = 46;
                __Site[47] = 47;
                __Site[48] = 48;
                __Site[49] = 49;
                __Site[50] = 50;
                __Site[51] = 51;
                __Site[52] = 52;
                __Site[53] = 53;
                __Site[54] = 54;
                __Site[55] = 55;
                __Site[56] = 56;
                __Site[57] = 57;
                __Site[58] = 58;
                __Site[59] = 59;
                __Site[60] = 60;
                __Site[61] = 61;
                __Site[62] = 62;
                __Site[63] = 63;
                __Site[64] = 64;
                __Site[65] = 65;
                __Site[66] = 66;
                __Site[67] = 67;
                __Site[68] = 68;
                __Site[69] = 69;
                __Site[70] = 70;
                __Site[71] = 71;
                __Site[72] = 72;
                __Site[73] = 73;
                __Site[74] = 74;
                __Site[75] = 75;
                __Site[76] = 76;
                __Site[77] = 77;
                __Site[78] = 78;
                __Site[79] = 79;
                __Site[80] = 80;
                __Site[81] = 81;
                __Site[82] = 82;
                __Site[83] = 83;
                __Site[84] = 84;
                __Site[85] = 85;
                __Site[86] = 86;
                __Site[87] = 87;
                __Site[88] = 88;
                __Site[89] = 89;
                __Site[90] = 90;
                __Site[91] = 91;
                __Site[92] = 92;
                __Site[93] = 93;
                __Site[94] = 94;
                __Site[95] = 95;
                __Site[96] = 96;
            }
         }
}

__PinGroup odd {
        __Group = __Expression { __String = "P01+P03"; }
}
__PinGroup even {
        __Group = __Expression { __String = "P00+P02"; }
}
__PinGroup all {
        __Group = __Expression { __String = "even+odd"; }
}
__PinGroup first {
        __Group = __Expression { __String = "P00"; }
}


__TestProg NeedToSpecifyActive {
        __AdapterBoard = Site4;
}

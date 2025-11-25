Unison:SyntaxRevision1809.1;

__PinType DspPinType {
    __Type = DSPPin;
    __Direction = Bidirect;
}

__PinType DspPinTypeLimited {
    __Comment = "DSP PinType with user limited PinVoltage setting";
    __Type = DSPPin;
    __Direction = Bidirect;
    Min {
        PinVoltage = __Expression { __String = "-1V"; }
    }
    Max {
        PinVoltage = __Expression { __String = "3V"; }
    }
}

__PinType NullPinType {
    __Type = NullPin;
}

__PinType ResPinType {
    __Type = ResourcePin;
}

__AdapterBoard my_lb {
    __Pin { __Name = dig1ap; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "DIGPRISM" }; __SlotChannel[1] = Slot6.DIG_1_AP; __SlotChannel[2] = Slot34.DIG_1_AP; }
    }
    __Pin { __Name = dig1an; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "DIGPRISM" }; __SlotChannel[1] = Slot6.DIG_1_AN; __SlotChannel[2] = Slot34.DIG_1_AN; }
    }
    __Pin { __Name = dig1bp; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "DIGPRISM" }; __SlotChannel[1] = Slot6.DIG_1_BP; __SlotChannel[2] = Slot34.DIG_1_BP; }
    }
    __Pin { __Name = dig1bn; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "DIGPRISM" }; __SlotChannel[1] = Slot6.DIG_1_BN; __SlotChannel[2] = Slot34.DIG_1_BN; }
    }
    __Pin { __Name = dig1altp; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_ALT" }; __SlotChannel[1] = Slot6.DIG_1_ALTP; __SlotChannel[2] = Slot34.DIG_1_ALTP; }
    }
    __Pin { __Name = dig1altn; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_ALT" }; __SlotChannel[1] = Slot6.DIG_1_ALTN; __SlotChannel[2] = Slot34.DIG_1_ALTN; }
    }
    __Pin { __Name = dig1vcm1; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_VCM" }; __SlotChannel[1] = Slot6.DIG_1_VCM1; __SlotChannel[2] = Slot34.DIG_1_VCM1; }
    }
    __Pin { __Name = dig1vcm2; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_VCM" }; __SlotChannel[1] = Slot6.DIG_1_VCM2; __SlotChannel[2] = Slot34.DIG_1_VCM2; }
    }
    __Pin { __Name = dig1vcm_alt; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_VCM_ALT" }; __SlotChannel[1] = Slot6.DIG_1_VCM_ALT; __SlotChannel[2] = Slot34.DIG_1_VCM_ALT; }
    }
    __Pin { __Name = dig2ap; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "DIGPRISM" }; __SlotChannel[1] = Slot6.DIG_2_AP; __SlotChannel[2] = Slot34.DIG_2_AP; }
    }
    __Pin { __Name = dig2an; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "DIGPRISM" }; __SlotChannel[1] = Slot6.DIG_2_AN; __SlotChannel[2] = Slot34.DIG_2_AN; }
    }
    __Pin { __Name = dig2bp; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "DIGPRISM" }; __SlotChannel[1] = Slot6.DIG_2_BP; __SlotChannel[2] = Slot34.DIG_2_BP; }
    }
    __Pin { __Name = dig2bn; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "DIGPRISM" }; __SlotChannel[1] = Slot6.DIG_2_BN; __SlotChannel[2] = Slot34.DIG_2_BN; }
    }
    __Pin { __Name = dig2altp; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_ALT" }; __SlotChannel[1] = Slot6.DIG_2_ALTP; __SlotChannel[2] = Slot34.DIG_2_ALTP; }
    }
    __Pin { __Name = dig2altn; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_ALT" }; __SlotChannel[1] = Slot6.DIG_2_ALTN; __SlotChannel[2] = Slot34.DIG_2_ALTN; }
    }
    __Pin { __Name = dig2vcm1; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_VCM" }; __SlotChannel[1] = Slot6.DIG_2_VCM1; __SlotChannel[2] = Slot34.DIG_2_VCM1; }
    }
    __Pin { __Name = dig2vcm2; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_VCM" }; __SlotChannel[1] = Slot6.DIG_2_VCM2; __SlotChannel[2] = Slot34.DIG_2_VCM2; }
    }
    __Pin { __Name = dig2vcm_alt; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_VCM_ALT" }; __SlotChannel[1] = Slot6.DIG_2_VCM_ALT; __SlotChannel[2] = Slot34.DIG_2_VCM_ALT; }
    }
    __Pin { __Name = dig3ap; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "DIGPRISM" }; __SlotChannel[1] = Slot6.DIG_3_AP; __SlotChannel[2] = Slot34.DIG_3_AP; }
    }
    __Pin { __Name = dig3an; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "DIGPRISM" }; __SlotChannel[1] = Slot6.DIG_3_AN; __SlotChannel[2] = Slot34.DIG_3_AN; }
    }
    __Pin { __Name = dig3bp; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "DIGPRISM" }; __SlotChannel[1] = Slot6.DIG_3_BP; __SlotChannel[2] = Slot34.DIG_3_BP; }
    }
    __Pin { __Name = dig3bn; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "DIGPRISM" }; __SlotChannel[1] = Slot6.DIG_3_BN; __SlotChannel[2] = Slot34.DIG_3_BN; }
    }
    __Pin { __Name = dig3altp; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_ALT" }; __SlotChannel[1] = Slot6.DIG_3_ALTP; __SlotChannel[2] = Slot34.DIG_3_ALTP; }
    }
    __Pin { __Name = dig3altn; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_ALT" }; __SlotChannel[1] = Slot6.DIG_3_ALTN; __SlotChannel[2] = Slot34.DIG_3_ALTN; }
    }
    __Pin { __Name = dig3vcm1; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_VCM" }; __SlotChannel[1] = Slot6.DIG_3_VCM1; __SlotChannel[2] = Slot34.DIG_3_VCM1; }
    }
    __Pin { __Name = dig3vcm2; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_VCM" }; __SlotChannel[1] = Slot6.DIG_3_VCM2; __SlotChannel[2] = Slot34.DIG_3_VCM2; }
    }
    __Pin { __Name = dig3vcm_alt; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_VCM_ALT" }; __SlotChannel[1] = Slot6.DIG_3_VCM_ALT; __SlotChannel[2] = Slot34.DIG_3_VCM_ALT; }
    }
    __Pin { __Name = dig4ap; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "DIGPRISM" }; __SlotChannel[1] = Slot6.DIG_4_AP; __SlotChannel[2] = Slot34.DIG_4_AP; }
    }
    __Pin { __Name = dig4an; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "DIGPRISM" }; __SlotChannel[1] = Slot6.DIG_4_AN; __SlotChannel[2] = Slot34.DIG_4_AN; }
    }
    __Pin { __Name = dig4bp; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "DIGPRISM" }; __SlotChannel[1] = Slot6.DIG_4_BP; __SlotChannel[2] = Slot34.DIG_4_BP; }
    }
    __Pin { __Name = dig4bn; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "DIGPRISM" }; __SlotChannel[1] = Slot6.DIG_4_BN; __SlotChannel[2] = Slot34.DIG_4_BN; }
    }
    __Pin { __Name = dig4altp; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_ALT" }; __SlotChannel[1] = Slot6.DIG_4_ALTP; __SlotChannel[2] = Slot34.DIG_4_ALTP; }
    }
    __Pin { __Name = dig4altn; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_ALT" }; __SlotChannel[1] = Slot6.DIG_4_ALTN; __SlotChannel[2] = Slot34.DIG_4_ALTN; }
    }
    __Pin { __Name = dig4vcm1; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_VCM" }; __SlotChannel[1] = Slot6.DIG_4_VCM1; __SlotChannel[2] = Slot34.DIG_4_VCM1; }
    }
    __Pin { __Name = dig4vcm2; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_VCM" }; __SlotChannel[1] = Slot6.DIG_4_VCM2; __SlotChannel[2] = Slot34.DIG_4_VCM2; }
    }
    __Pin { __Name = dig4vcm_alt; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_VCM_ALT" }; __SlotChannel[1] = Slot6.DIG_4_VCM_ALT; __SlotChannel[2] = Slot34.DIG_4_VCM_ALT; }
    }
    __Pin { __Name = dig5ap; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "DIGPRISM" }; __SlotChannel[1] = Slot6.DIG_5_AP; __SlotChannel[2] = Slot34.DIG_5_AP; }
    }
    __Pin { __Name = dig5an; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "DIGPRISM" }; __SlotChannel[1] = Slot6.DIG_5_AN; __SlotChannel[2] = Slot34.DIG_5_AN; }
    }
    __Pin { __Name = dig5bp; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "DIGPRISM" }; __SlotChannel[1] = Slot6.DIG_5_BP; __SlotChannel[2] = Slot34.DIG_5_BP; }
    }
    __Pin { __Name = dig5bn; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "DIGPRISM" }; __SlotChannel[1] = Slot6.DIG_5_BN; __SlotChannel[2] = Slot34.DIG_5_BN; }
    }
    __Pin { __Name = dig5altp; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_ALT" }; __SlotChannel[1] = Slot6.DIG_5_ALTP; __SlotChannel[2] = Slot34.DIG_5_ALTP; }
    }
    __Pin { __Name = dig5altn; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_ALT" }; __SlotChannel[1] = Slot6.DIG_5_ALTN; __SlotChannel[2] = Slot34.DIG_5_ALTN; }
    }
    __Pin { __Name = dig5vcm1; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_VCM" }; __SlotChannel[1] = Slot6.DIG_5_VCM1; __SlotChannel[2] = Slot34.DIG_5_VCM1; }
    }
    __Pin { __Name = dig5vcm2; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_VCM" }; __SlotChannel[1] = Slot6.DIG_5_VCM2; __SlotChannel[2] = Slot34.DIG_5_VCM2; }
    }
    __Pin { __Name = dig5vcm_alt; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_VCM_ALT" }; __SlotChannel[1] = Slot6.DIG_5_VCM_ALT; __SlotChannel[2] = Slot34.DIG_5_VCM_ALT; }
    }
    __Pin { __Name = dig6ap; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "DIGPRISM" }; __SlotChannel[1] = Slot6.DIG_6_AP; __SlotChannel[2] = Slot34.DIG_6_AP; }
    }
    __Pin { __Name = dig6an; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "DIGPRISM" }; __SlotChannel[1] = Slot6.DIG_6_AN; __SlotChannel[2] = Slot34.DIG_6_AN; }
    }
    __Pin { __Name = dig6bp; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "DIGPRISM" }; __SlotChannel[1] = Slot6.DIG_6_BP; __SlotChannel[2] = Slot34.DIG_6_BP; }
    }
    __Pin { __Name = dig6bn; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "DIGPRISM" }; __SlotChannel[1] = Slot6.DIG_6_BN; __SlotChannel[2] = Slot34.DIG_6_BN; }
    }
    __Pin { __Name = dig6altp; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_ALT" }; __SlotChannel[1] = Slot6.DIG_6_ALTP; __SlotChannel[2] = Slot34.DIG_6_ALTP; }
    }
    __Pin { __Name = dig6altn; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_ALT" }; __SlotChannel[1] = Slot6.DIG_6_ALTN; __SlotChannel[2] = Slot34.DIG_6_ALTN; }
    }
    __Pin { __Name = dig6vcm1; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_VCM" }; __SlotChannel[1] = Slot6.DIG_6_VCM1; __SlotChannel[2] = Slot34.DIG_6_VCM1; }
    }
    __Pin { __Name = dig6vcm2; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_VCM" }; __SlotChannel[1] = Slot6.DIG_6_VCM2; __SlotChannel[2] = Slot34.DIG_6_VCM2; }
    }
    __Pin { __Name = dig6vcm_alt; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_VCM_ALT" }; __SlotChannel[1] = Slot6.DIG_6_VCM_ALT; __SlotChannel[2] = Slot34.DIG_6_VCM_ALT; }
    }
    __Pin { __Name = dig7ap; __XCoord = (0,0); __Shape = 16; __PinType = DspPinTypeLimited; 
        __Connection[0] { __Instrument { "DIGPRISM" }; __SlotChannel[1] = Slot6.DIG_7_AP; __SlotChannel[2] = Slot34.DIG_7_AP; }
    }
    __Pin { __Name = dig7an; __XCoord = (0,0); __Shape = 16; __PinType = DspPinTypeLimited; 
        __Connection[0] { __Instrument { "DIGPRISM" }; __SlotChannel[1] = Slot6.DIG_7_AN; __SlotChannel[2] = Slot34.DIG_7_AN; }
    }
    __Pin { __Name = dig7bp; __XCoord = (0,0); __Shape = 16; __PinType = DspPinTypeLimited; 
        __Connection[0] { __Instrument { "DIGPRISM" }; __SlotChannel[1] = Slot6.DIG_7_BP; __SlotChannel[2] = Slot34.DIG_7_BP; }
    }
    __Pin { __Name = dig7bn; __XCoord = (0,0); __Shape = 16; __PinType = DspPinTypeLimited; 
        __Connection[0] { __Instrument { "DIGPRISM" }; __SlotChannel[1] = Slot6.DIG_7_BN; __SlotChannel[2] = Slot34.DIG_7_BN; }
    }
    __Pin { __Name = dig7altp; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_ALT" }; __SlotChannel[1] = Slot6.DIG_7_ALTP; __SlotChannel[2] = Slot34.DIG_7_ALTP; }
    }
    __Pin { __Name = dig7altn; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_ALT" }; __SlotChannel[1] = Slot6.DIG_7_ALTN; __SlotChannel[2] = Slot34.DIG_7_ALTN; }
    }
    __Pin { __Name = dig7vcm1; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_VCM" }; __SlotChannel[1] = Slot6.DIG_7_VCM1; __SlotChannel[2] = Slot34.DIG_7_VCM1; }
    }
    __Pin { __Name = dig7vcm2; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_VCM" }; __SlotChannel[1] = Slot6.DIG_7_VCM2; __SlotChannel[2] = Slot34.DIG_7_VCM2; }
    }
    __Pin { __Name = dig7vcm_alt; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_VCM_ALT" }; __SlotChannel[1] = Slot6.DIG_7_VCM_ALT; __SlotChannel[2] = Slot34.DIG_7_VCM_ALT; }
    }
    __Pin { __Name = dig8ap; __XCoord = (0,0); __Shape = 16; __PinType = DspPinTypeLimited; 
        __Connection[0] { __Instrument { "DIGPRISM" }; __SlotChannel[1] = Slot6.DIG_8_AP; __SlotChannel[2] = Slot34.DIG_8_AP; }
    }
    __Pin { __Name = dig8an; __XCoord = (0,0); __Shape = 16; __PinType = DspPinTypeLimited; 
        __Connection[0] { __Instrument { "DIGPRISM" }; __SlotChannel[1] = Slot6.DIG_8_AN; __SlotChannel[2] = Slot34.DIG_8_AN; }
    }
    __Pin { __Name = dig8bp; __XCoord = (0,0); __Shape = 16; __PinType = DspPinTypeLimited; 
        __Connection[0] { __Instrument { "DIGPRISM" }; __SlotChannel[1] = Slot6.DIG_8_BP; __SlotChannel[2] = Slot34.DIG_8_BP; }
    }
    __Pin { __Name = dig8bn; __XCoord = (0,0); __Shape = 16; __PinType = DspPinTypeLimited; 
        __Connection[0] { __Instrument { "DIGPRISM" }; __SlotChannel[1] = Slot6.DIG_8_BN; __SlotChannel[2] = Slot34.DIG_8_BN; }
    }
    __Pin { __Name = dig8altp; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_ALT" }; __SlotChannel[1] = Slot6.DIG_8_ALTP; __SlotChannel[2] = Slot34.DIG_8_ALTP; }
    }
    __Pin { __Name = dig8altn; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_ALT" }; __SlotChannel[1] = Slot6.DIG_8_ALTN; __SlotChannel[2] = Slot34.DIG_8_ALTN; }
    }
    __Pin { __Name = dig8vcm1; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_VCM" }; __SlotChannel[1] = Slot6.DIG_8_VCM1; __SlotChannel[2] = Slot34.DIG_8_VCM1; }
    }
    __Pin { __Name = dig8vcm2; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_VCM" }; __SlotChannel[1] = Slot6.DIG_8_VCM2; __SlotChannel[2] = Slot34.DIG_8_VCM2; }
    }
    __Pin { __Name = dig8vcm_alt; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "DIGPRISM_VCM_ALT" }; __SlotChannel[1] = Slot6.DIG_8_VCM_ALT; __SlotChannel[2] = Slot34.DIG_8_VCM_ALT; }
    }
    __Pin { __Name = awg1ap; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "AWGPRISM" }; __SlotChannel[1] = Slot6.AWG_1_AP; __SlotChannel[2] = Slot34.AWG_1_AP; }
    }
    __Pin { __Name = awg1an; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "AWGPRISM" }; __SlotChannel[1] = Slot6.AWG_1_AN; __SlotChannel[2] = Slot34.AWG_1_AN; }
    }
    __Pin { __Name = awg1bp; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "AWGPRISM" }; __SlotChannel[1] = Slot6.AWG_1_BP; __SlotChannel[2] = Slot34.AWG_1_BP; }
    }
    __Pin { __Name = awg1bn; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "AWGPRISM" }; __SlotChannel[1] = Slot6.AWG_1_BN; __SlotChannel[2] = Slot34.AWG_1_BN; }
    }
    __Pin { __Name = awg1altp; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_ALT" }; __SlotChannel[1] = Slot6.AWG_1_ALTP; __SlotChannel[2] = Slot34.AWG_1_ALTP; }
    }
    __Pin { __Name = awg1altn; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_ALT" }; __SlotChannel[1] = Slot6.AWG_1_ALTN; __SlotChannel[2] = Slot34.AWG_1_ALTN; }
    }
    __Pin { __Name = awg1vcm1; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_VCM" }; __SlotChannel[1] = Slot6.AWG_1_VCM1; __SlotChannel[2] = Slot34.AWG_1_VCM1; }
    }
    __Pin { __Name = awg1vcm2; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_VCM" }; __SlotChannel[1] = Slot6.AWG_1_VCM2; __SlotChannel[2] = Slot34.AWG_1_VCM2; }
    }
    __Pin { __Name = awg1vcm_alt; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_VCM_ALT" }; __SlotChannel[1] = Slot6.AWG_1_VCM_ALT; __SlotChannel[2] = Slot34.AWG_1_VCM_ALT; }
    }
    __Pin { __Name = awg2ap; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "AWGPRISM" }; __SlotChannel[1] = Slot6.AWG_2_AP; __SlotChannel[2] = Slot34.AWG_2_AP; }
    }
    __Pin { __Name = awg2an; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "AWGPRISM" }; __SlotChannel[1] = Slot6.AWG_2_AN; __SlotChannel[2] = Slot34.AWG_2_AN; }
    }
    __Pin { __Name = awg2bp; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "AWGPRISM" }; __SlotChannel[1] = Slot6.AWG_2_BP; __SlotChannel[2] = Slot34.AWG_2_BP; }
    }
    __Pin { __Name = awg2bn; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "AWGPRISM" }; __SlotChannel[1] = Slot6.AWG_2_BN; __SlotChannel[2] = Slot34.AWG_2_BN; }
    }
    __Pin { __Name = awg2altp; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_ALT" }; __SlotChannel[1] = Slot6.AWG_2_ALTP; __SlotChannel[2] = Slot34.AWG_2_ALTP; }
    }
    __Pin { __Name = awg2altn; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_ALT" }; __SlotChannel[1] = Slot6.AWG_2_ALTN; __SlotChannel[2] = Slot34.AWG_2_ALTN; }
    }
    __Pin { __Name = awg2vcm1; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_VCM" }; __SlotChannel[1] = Slot6.AWG_2_VCM1; __SlotChannel[2] = Slot34.AWG_2_VCM1; }
    }
    __Pin { __Name = awg2vcm2; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_VCM" }; __SlotChannel[1] = Slot6.AWG_2_VCM2; __SlotChannel[2] = Slot34.AWG_2_VCM2; }
    }
    __Pin { __Name = awg2vcm_alt; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_VCM_ALT" }; __SlotChannel[1] = Slot6.AWG_2_VCM_ALT; __SlotChannel[2] = Slot34.AWG_2_VCM_ALT; }
    }
    __Pin { __Name = awg3ap; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "AWGPRISM" }; __SlotChannel[1] = Slot6.AWG_3_AP; __SlotChannel[2] = Slot34.AWG_3_AP; }
    }
    __Pin { __Name = awg3an; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "AWGPRISM" }; __SlotChannel[1] = Slot6.AWG_3_AN; __SlotChannel[2] = Slot34.AWG_3_AN; }
    }
    __Pin { __Name = awg3bp; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "AWGPRISM" }; __SlotChannel[1] = Slot6.AWG_3_BP; __SlotChannel[2] = Slot34.AWG_3_BP; }
    }
    __Pin { __Name = awg3bn; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "AWGPRISM" }; __SlotChannel[1] = Slot6.AWG_3_BN; __SlotChannel[2] = Slot34.AWG_3_BN; }
    }
    __Pin { __Name = awg3altp; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_ALT" }; __SlotChannel[1] = Slot6.AWG_3_ALTP; __SlotChannel[2] = Slot34.AWG_3_ALTP; }
    }
    __Pin { __Name = awg3altn; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_ALT" }; __SlotChannel[1] = Slot6.AWG_3_ALTN; __SlotChannel[2] = Slot34.AWG_3_ALTN; }
    }
    __Pin { __Name = awg3vcm1; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_VCM" }; __SlotChannel[1] = Slot6.AWG_3_VCM1; __SlotChannel[2] = Slot34.AWG_3_VCM1; }
    }
    __Pin { __Name = awg3vcm2; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_VCM" }; __SlotChannel[1] = Slot6.AWG_3_VCM2; __SlotChannel[2] = Slot34.AWG_3_VCM2; }
    }
    __Pin { __Name = awg3vcm_alt; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_VCM_ALT" }; __SlotChannel[1] = Slot6.AWG_3_VCM_ALT; __SlotChannel[2] = Slot34.AWG_3_VCM_ALT; }
    }
    __Pin { __Name = awg4ap; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "AWGPRISM" }; __SlotChannel[1] = Slot6.AWG_4_AP; __SlotChannel[2] = Slot34.AWG_4_AP; }
    }
    __Pin { __Name = awg4an; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "AWGPRISM" }; __SlotChannel[1] = Slot6.AWG_4_AN; __SlotChannel[2] = Slot34.AWG_4_AN; }
    }
    __Pin { __Name = awg4bp; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "AWGPRISM" }; __SlotChannel[1] = Slot6.AWG_4_BP; __SlotChannel[2] = Slot34.AWG_4_BP; }
    }
    __Pin { __Name = awg4bn; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "AWGPRISM" }; __SlotChannel[1] = Slot6.AWG_4_BN; __SlotChannel[2] = Slot34.AWG_4_BN; }
    }
    __Pin { __Name = awg4altp; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_ALT" }; __SlotChannel[1] = Slot6.AWG_4_ALTP; __SlotChannel[2] = Slot34.AWG_4_ALTP; }
    }
    __Pin { __Name = awg4altn; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_ALT" }; __SlotChannel[1] = Slot6.AWG_4_ALTN; __SlotChannel[2] = Slot34.AWG_4_ALTN; }
    }
    __Pin { __Name = awg4vcm1; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_VCM" }; __SlotChannel[1] = Slot6.AWG_4_VCM1; __SlotChannel[2] = Slot34.AWG_4_VCM1; }
    }
    __Pin { __Name = awg4vcm2; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_VCM" }; __SlotChannel[1] = Slot6.AWG_4_VCM2; __SlotChannel[2] = Slot34.AWG_4_VCM2; }
    }
    __Pin { __Name = awg4vcm_alt; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_VCM_ALT" }; __SlotChannel[1] = Slot6.AWG_4_VCM_ALT; __SlotChannel[2] = Slot34.AWG_4_VCM_ALT; }
    }
    __Pin { __Name = awg5ap; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "AWGPRISM" }; __SlotChannel[1] = Slot6.AWG_5_AP; __SlotChannel[2] = Slot34.AWG_5_AP; }
    }
    __Pin { __Name = awg5an; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "AWGPRISM" }; __SlotChannel[1] = Slot6.AWG_5_AN; __SlotChannel[2] = Slot34.AWG_5_AN; }
    }
    __Pin { __Name = awg5bp; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "AWGPRISM" }; __SlotChannel[1] = Slot6.AWG_5_BP; __SlotChannel[2] = Slot34.AWG_5_BP; }
    }
    __Pin { __Name = awg5bn; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "AWGPRISM" }; __SlotChannel[1] = Slot6.AWG_5_BN; __SlotChannel[2] = Slot34.AWG_5_BN; }
    }
    __Pin { __Name = awg5altp; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_ALT" }; __SlotChannel[1] = Slot6.AWG_5_ALTP; __SlotChannel[2] = Slot34.AWG_5_ALTP; }
    }
    __Pin { __Name = awg5altn; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_ALT" }; __SlotChannel[1] = Slot6.AWG_5_ALTN; __SlotChannel[2] = Slot34.AWG_5_ALTN; }
    }
    __Pin { __Name = awg5vcm1; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_VCM" }; __SlotChannel[1] = Slot6.AWG_5_VCM1; __SlotChannel[2] = Slot34.AWG_5_VCM1; }
    }
    __Pin { __Name = awg5vcm2; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_VCM" }; __SlotChannel[1] = Slot6.AWG_5_VCM2; __SlotChannel[2] = Slot34.AWG_5_VCM2; }
    }
    __Pin { __Name = awg5vcm_alt; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_VCM_ALT" }; __SlotChannel[1] = Slot6.AWG_5_VCM_ALT; __SlotChannel[2] = Slot34.AWG_5_VCM_ALT; }
    }
    __Pin { __Name = awg6ap; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "AWGPRISM" }; __SlotChannel[1] = Slot6.AWG_6_AP; __SlotChannel[2] = Slot34.AWG_6_AP; }
    }
    __Pin { __Name = awg6an; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "AWGPRISM" }; __SlotChannel[1] = Slot6.AWG_6_AN; __SlotChannel[2] = Slot34.AWG_6_AN; }
    }
    __Pin { __Name = awg6bp; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "AWGPRISM" }; __SlotChannel[1] = Slot6.AWG_6_BP; __SlotChannel[2] = Slot34.AWG_6_BP; }
    }
    __Pin { __Name = awg6bn; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "AWGPRISM" }; __SlotChannel[1] = Slot6.AWG_6_BN; __SlotChannel[2] = Slot34.AWG_6_BN; }
    }
    __Pin { __Name = awg6altp; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_ALT" }; __SlotChannel[1] = Slot6.AWG_6_ALTP; __SlotChannel[2] = Slot34.AWG_6_ALTP; }
    }
    __Pin { __Name = awg6altn; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_ALT" }; __SlotChannel[1] = Slot6.AWG_6_ALTN; __SlotChannel[2] = Slot34.AWG_6_ALTN; }
    }
    __Pin { __Name = awg6vcm1; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_VCM" }; __SlotChannel[1] = Slot6.AWG_6_VCM1; __SlotChannel[2] = Slot34.AWG_6_VCM1; }
    }
    __Pin { __Name = awg6vcm2; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_VCM" }; __SlotChannel[1] = Slot6.AWG_6_VCM2; __SlotChannel[2] = Slot34.AWG_6_VCM2; }
    }
    __Pin { __Name = awg6vcm_alt; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_VCM_ALT" }; __SlotChannel[1] = Slot6.AWG_6_VCM_ALT; __SlotChannel[2] = Slot34.AWG_6_VCM_ALT; }
    }
    __Pin { __Name = awg7ap; __XCoord = (0,0); __Shape = 16; __PinType = DspPinTypeLimited; 
        __Connection[0] { __Instrument { "AWGPRISM" }; __SlotChannel[1] = Slot6.AWG_7_AP; __SlotChannel[2] = Slot34.AWG_7_AP; }
    }
    __Pin { __Name = awg7an; __XCoord = (0,0); __Shape = 16; __PinType = DspPinTypeLimited; 
        __Connection[0] { __Instrument { "AWGPRISM" }; __SlotChannel[1] = Slot6.AWG_7_AN; __SlotChannel[2] = Slot34.AWG_7_AN; }
    }
    __Pin { __Name = awg7bp; __XCoord = (0,0); __Shape = 16; __PinType = DspPinTypeLimited; 
        __Connection[0] { __Instrument { "AWGPRISM" }; __SlotChannel[1] = Slot6.AWG_7_BP; __SlotChannel[2] = Slot34.AWG_7_BP; }
    }
    __Pin { __Name = awg7bn; __XCoord = (0,0); __Shape = 16; __PinType = DspPinTypeLimited; 
        __Connection[0] { __Instrument { "AWGPRISM" }; __SlotChannel[1] = Slot6.AWG_7_BN; __SlotChannel[2] = Slot34.AWG_7_BN; }
    }
    __Pin { __Name = awg7altp; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_ALT" }; __SlotChannel[1] = Slot6.AWG_7_ALTP; __SlotChannel[2] = Slot34.AWG_7_ALTP; }
    }
    __Pin { __Name = awg7altn; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_ALT" }; __SlotChannel[1] = Slot6.AWG_7_ALTN; __SlotChannel[2] = Slot34.AWG_7_ALTN; }
    }
    __Pin { __Name = awg7vcm1; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_VCM" }; __SlotChannel[1] = Slot6.AWG_7_VCM1; __SlotChannel[2] = Slot34.AWG_7_VCM1; }
    }
    __Pin { __Name = awg7vcm2; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_VCM" }; __SlotChannel[1] = Slot6.AWG_7_VCM2; __SlotChannel[2] = Slot34.AWG_7_VCM2; }
    }
    __Pin { __Name = awg7vcm_alt; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_VCM_ALT" }; __SlotChannel[1] = Slot6.AWG_7_VCM_ALT; __SlotChannel[2] = Slot34.AWG_7_VCM_ALT; }
    }
    __Pin { __Name = awg8ap; __XCoord = (0,0); __Shape = 16; __PinType = DspPinTypeLimited; 
        __Connection[0] { __Instrument { "AWGPRISM" }; __SlotChannel[1] = Slot6.AWG_8_AP; __SlotChannel[2] = Slot34.AWG_8_AP; }
    }
    __Pin { __Name = awg8an; __XCoord = (0,0); __Shape = 16; __PinType = DspPinTypeLimited; 
        __Connection[0] { __Instrument { "AWGPRISM" }; __SlotChannel[1] = Slot6.AWG_8_AN; __SlotChannel[2] = Slot34.AWG_8_AN; }
    }
    __Pin { __Name = awg8bp; __XCoord = (0,0); __Shape = 16; __PinType = DspPinTypeLimited; 
        __Connection[0] { __Instrument { "AWGPRISM" }; __SlotChannel[1] = Slot6.AWG_8_BP; __SlotChannel[2] = Slot34.AWG_8_BP; }
    }
    __Pin { __Name = awg8bn; __XCoord = (0,0); __Shape = 16; __PinType = DspPinTypeLimited; 
        __Connection[0] { __Instrument { "AWGPRISM" }; __SlotChannel[1] = Slot6.AWG_8_BN; __SlotChannel[2] = Slot34.AWG_8_BN; }
    }
    __Pin { __Name = awg8altp; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_ALT" }; __SlotChannel[1] = Slot6.AWG_8_ALTP; __SlotChannel[2] = Slot34.AWG_8_ALTP; }
    }
    __Pin { __Name = awg8altn; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_ALT" }; __SlotChannel[1] = Slot6.AWG_8_ALTN; __SlotChannel[2] = Slot34.AWG_8_ALTN; }
    }
    __Pin { __Name = awg8vcm1; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_VCM" }; __SlotChannel[1] = Slot6.AWG_8_VCM1; __SlotChannel[2] = Slot34.AWG_8_VCM1; }
    }
    __Pin { __Name = awg8vcm2; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_VCM" }; __SlotChannel[1] = Slot6.AWG_8_VCM2; __SlotChannel[2] = Slot34.AWG_8_VCM2; }
    }
    __Pin { __Name = awg8vcm_alt; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_VCM_ALT" }; __SlotChannel[1] = Slot6.AWG_8_VCM_ALT; __SlotChannel[2] = Slot34.AWG_8_VCM_ALT; }
    }
    __Pin { __Name = trOut; __XCoord = (400,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; __SlotChannel[2] = SYSTRIGOUT_2; }
    }
    __Pin { __Name = trOut2; __XCoord = (400,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_3; __SlotChannel[2] = SYSTRIGOUT_4; }
    }
    __MaxSite = 2;
}

__PinGroup allDigP {
    __Group = __Expression { __String = "dig1ap+dig1bp+dig2ap+dig2bp+dig3ap+dig3bp+dig4ap+dig4bp+dig5ap+dig5bp+dig6ap+dig6bp+dig7ap+dig7bp+dig8ap+dig8bp"; }
}
__PinGroup allDigN {
    __Group = __Expression { __String = "dig1an+dig1bn+dig2an+dig2bn+dig3an+dig3bn+dig4an+dig4bn+dig5an+dig5bn+dig6an+dig6bn+dig7an+dig7bn+dig8an+dig8bn"; }
}
__PinGroup allDig {
    __Group = __Expression { __String = "allDigP+allDigN"; }
}
__PinGroup allDspPins {
    __Group = __Expression { __String = "allDig"; }
}
__PinGroup dig1a {
    __Group = __Expression { __String = "dig1ap+dig1an"; }
}
__PinGroup dig1b {
    __Group = __Expression { __String = "dig1bp+dig1bn"; }
}
__PinGroup dig1 {
    __Group = __Expression { __String = "dig1a+dig1b"; }
}
__PinGroup dig2a {
    __Group = __Expression { __String = "dig2ap+dig2an"; }
}
__PinGroup dig2b {
    __Group = __Expression { __String = "dig2bp+dig2bn"; }
}
__PinGroup dig2 {
    __Group = __Expression { __String = "dig2a+dig2b"; }
}
__PinGroup dig3a {
    __Group = __Expression { __String = "dig3ap+dig3an"; }
}
__PinGroup dig3b {
    __Group = __Expression { __String = "dig3bp+dig3bn"; }
}
__PinGroup dig3 {
    __Group = __Expression { __String = "dig3a+dig3b"; }
}
__PinGroup dig4a {
    __Group = __Expression { __String = "dig4ap+dig4an"; }
}
__PinGroup dig4b {
    __Group = __Expression { __String = "dig4bp+dig4bn"; }
}
__PinGroup dig4 {
    __Group = __Expression { __String = "dig4a+dig4b"; }
}
__PinGroup dig5a {
    __Group = __Expression { __String = "dig5ap+dig5an"; }
}
__PinGroup dig5b {
    __Group = __Expression { __String = "dig5bp+dig5bn"; }
}
__PinGroup dig5 {
    __Group = __Expression { __String = "dig5a+dig5b"; }
}
__PinGroup dig6a {
    __Group = __Expression { __String = "dig6ap+dig6an"; }
}
__PinGroup dig6b {
    __Group = __Expression { __String = "dig6bp+dig6bn"; }
}
__PinGroup dig6 {
    __Group = __Expression { __String = "dig6a+dig6b"; }
}
__PinGroup dig7a {
    __Group = __Expression { __String = "dig7ap+dig7an"; }
}
__PinGroup dig7b {
    __Group = __Expression { __String = "dig7bp+dig7bn"; }
}
__PinGroup dig7 {
    __Group = __Expression { __String = "dig7a+dig7b"; }
}
__PinGroup dig8a {
    __Group = __Expression { __String = "dig8ap+dig8an"; }
}
__PinGroup dig8b {
    __Group = __Expression { __String = "dig8bp+dig8bn"; }
}
__PinGroup dig8 {
    __Group = __Expression { __String = "dig8a+dig8b"; }
}
__PinGroup allAwgP {
    __Group = __Expression { __String = "awg1ap+awg1bp+awg2ap+awg2bp+awg3ap+awg3bp+awg4ap+awg4bp+awg5ap+awg5bp+awg6ap+awg6bp+awg7ap+awg7bp+awg8ap+awg8bp"; }
}
__PinGroup allAwgN {
    __Group = __Expression { __String = "awg1an+awg1bn+awg2an+awg2bn+awg3an+awg3bn+awg4an+awg4bn+awg5an+awg5bn+awg6an+awg6bn+awg7an+awg7bn+awg8an+awg8bn"; }
}
__PinGroup allAwg {
    __Group = __Expression { __String = "allAwgP+allAwgN"; }
}
__PinGroup awg1a {
    __Group = __Expression { __String = "awg1ap+awg1an"; }
}
__PinGroup awg1b {
    __Group = __Expression { __String = "awg1bp+awg1bn"; }
}
__PinGroup awg1 {
    __Group = __Expression { __String = "awg1a+awg1b"; }
}
__PinGroup awg2a {
    __Group = __Expression { __String = "awg2ap+awg2an"; }
}
__PinGroup awg2b {
    __Group = __Expression { __String = "awg2bp+awg2bn"; }
}
__PinGroup awg2 {
    __Group = __Expression { __String = "awg2a+awg2b"; }
}
__PinGroup awg3a {
    __Group = __Expression { __String = "awg3ap+awg3an"; }
}
__PinGroup awg3b {
    __Group = __Expression { __String = "awg3bp+awg3bn"; }
}
__PinGroup awg3 {
    __Group = __Expression { __String = "awg3a+awg3b"; }
}
__PinGroup awg4a {
    __Group = __Expression { __String = "awg4ap+awg4an"; }
}
__PinGroup awg4b {
    __Group = __Expression { __String = "awg4bp+awg4bn"; }
}
__PinGroup awg4 {
    __Group = __Expression { __String = "awg4a+awg4b"; }
}
__PinGroup awg5a {
    __Group = __Expression { __String = "awg5ap+awg5an"; }
}
__PinGroup awg5b {
    __Group = __Expression { __String = "awg5bp+awg5bn"; }
}
__PinGroup awg5 {
    __Group = __Expression { __String = "awg5a+awg5b"; }
}
__PinGroup awg6a {
    __Group = __Expression { __String = "awg6ap+awg6an"; }
}
__PinGroup awg6b {
    __Group = __Expression { __String = "awg6bp+awg6bn"; }
}
__PinGroup awg6 {
    __Group = __Expression { __String = "awg6a+awg6b"; }
}
__PinGroup awg7a {
    __Group = __Expression { __String = "awg7ap+awg7an"; }
}
__PinGroup awg7b {
    __Group = __Expression { __String = "awg7bp+awg7bn"; }
}
__PinGroup awg7 {
    __Group = __Expression { __String = "awg7a+awg7b"; }
}
__PinGroup awg8a {
    __Group = __Expression { __String = "awg8ap+awg8an"; }
}
__PinGroup awg8b {
    __Group = __Expression { __String = "awg8bp+awg8bn"; }
}
__PinGroup awg8 {
    __Group = __Expression { __String = "awg8a+awg8b"; }
}
__PinGroup allAwgRes {
    __Group = __Expression { __String = "
	awg1ap+awg1an+awg1bp+awg1bn+awg1altp+awg1altn+awg1vcm1+awg1vcm2+awg1vcm_alt+
	awg2ap+awg2an+awg2bp+awg2bn+awg2altp+awg2altn+awg2vcm1+awg2vcm2+awg2vcm_alt+
	awg3ap+awg3an+awg3bp+awg3bn+awg3altp+awg3altn+awg3vcm1+awg3vcm2+awg3vcm_alt+
	awg4ap+awg4an+awg4bp+awg4bn+awg4altp+awg4altn+awg4vcm1+awg4vcm2+awg4vcm_alt+
	awg5ap+awg5an+awg5bp+awg5bn+awg5altp+awg5altn+awg5vcm1+awg5vcm2+awg5vcm_alt+
	awg6ap+awg6an+awg6bp+awg6bn+awg6altp+awg6altn+awg6vcm1+awg6vcm2+awg6vcm_alt+
	awg7ap+awg7an+awg7bp+awg7bn+awg7altp+awg7altn+awg7vcm1+awg7vcm2+awg7vcm_alt+
	awg8ap+awg8an+awg8bp+awg8bn+awg8altp+awg8altn+awg8vcm1+awg8vcm2+awg8vcm_alt
	"; }
}
__PinGroup allDigRes {
    __Group = __Expression { __String = "
	dig1ap+dig1an+dig1bp+dig1bn+dig1altp+dig1altn+dig1vcm1+dig1vcm2+dig1vcm_alt+
	dig2ap+dig2an+dig2bp+dig2bn+dig2altp+dig2altn+dig2vcm1+dig2vcm2+dig2vcm_alt+
	dig3ap+dig3an+dig3bp+dig3bn+dig3altp+dig3altn+dig3vcm1+dig3vcm2+dig3vcm_alt+
	dig4ap+dig4an+dig4bp+dig4bn+dig4altp+dig4altn+dig4vcm1+dig4vcm2+dig4vcm_alt+
	dig5ap+dig5an+dig5bp+dig5bn+dig5altp+dig5altn+dig5vcm1+dig5vcm2+dig5vcm_alt+
	dig6ap+dig6an+dig6bp+dig6bn+dig6altp+dig6altn+dig6vcm1+dig6vcm2+dig6vcm_alt+
	dig7ap+dig7an+dig7bp+dig7bn+dig7altp+dig7altn+dig7vcm1+dig7vcm2+dig7vcm_alt+
	dig8ap+dig8an+dig8bp+dig8bn+dig8altp+dig8altn+dig8vcm1+dig8vcm2+dig8vcm_alt
	"; }
}

__TestProg my_test {
    __ParamCheck = 1;
        __OperatorVariable[0] = intVar;
        __OperatorVariable[1] = Verbose;         
        __AdapterBoard = my_lb;
        __BinMap =         __BinMap  {
        }
        __Mode = 0x00000000, 0x00000000, 0x80000000;
        __CollectTestSummaryInfo = __True;
        __FunctionalFails = 1;
        __IOStreamList[0] {
           __IOStreamType = DataViewIO;
           __IOStreamCode = 0x000019fb;
        }
        __LotTypeSummary = "Lot";
        __ReportSummary = "Final";
        __ShowAllExecTime = __False;
}

__SyncTable SyncTable1 {
    __SyncRow mySyncRef1 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "trOut"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "allDspPins"; __Type = PIN; }
    }
    __SyncRow mySyncRef2 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "trOut2"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "allDspPins"; __Type = PIN; }
    }
}
__Bin evDefaultBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}

__OperatorVariable intVar {
    __Comment = "Integer type of expression, for GCOV coverage";
    __Expression = __Expression { __String = "0"; __Type = INTEGER; }
    __UserMode = Production;
}
__OperatorVariable Verbose {
    __Comment = "Verbose integer type of expression, Debug more information if set to > 5";
    __Expression = __Expression { __String = "0"; __Type = INTEGER; }
    __UserMode = Production;
}

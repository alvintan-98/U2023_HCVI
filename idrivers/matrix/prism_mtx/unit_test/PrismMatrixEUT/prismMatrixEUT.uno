Unison:SyntaxRevision1809.1;

__PinType DspPinType {
    __Type = DSPPin;
    __Direction = Bidirect;
}

__PinType NullPinType {
    __Type = NullPin;
}

__PinType ResPinType {
    __Type = ResourcePin;
}

__AdapterBoard my_lb {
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
    __Pin { __Name = awg7ap; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "AWGPRISM" }; __SlotChannel[1] = Slot6.AWG_7_AP; __SlotChannel[2] = Slot34.AWG_7_AP; }
    }
    __Pin { __Name = awg7an; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "AWGPRISM" }; __SlotChannel[1] = Slot6.AWG_7_AN; __SlotChannel[2] = Slot34.AWG_7_AN; }
    }
    __Pin { __Name = awg7bp; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "AWGPRISM" }; __SlotChannel[1] = Slot6.AWG_7_BP; __SlotChannel[2] = Slot34.AWG_7_BP; }
    }
    __Pin { __Name = awg7bn; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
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
    __Pin { __Name = dig7ap; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "DIGPRISM" }; __SlotChannel[1] = Slot6.DIG_7_AP; __SlotChannel[2] = Slot34.DIG_7_AP; }
    }
    __Pin { __Name = dig7an; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "DIGPRISM" }; __SlotChannel[1] = Slot6.DIG_7_AN; __SlotChannel[2] = Slot34.DIG_7_AN; }
    }
    __Pin { __Name = dig7bp; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "DIGPRISM" }; __SlotChannel[1] = Slot6.DIG_7_BP; __SlotChannel[2] = Slot34.DIG_7_BP; }
    }
    __Pin { __Name = dig7bn; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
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
    __Pin { __Name = awg8ap; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "AWGPRISM" }; __SlotChannel[1] = Slot6.AWG_8_AP; __SlotChannel[2] = Slot34.AWG_8_AP; }
    }
    __Pin { __Name = awg8an; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "AWGPRISM" }; __SlotChannel[1] = Slot6.AWG_8_AN; __SlotChannel[2] = Slot34.AWG_8_AN; }
    }
    __Pin { __Name = awg8bp; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "AWGPRISM" }; __SlotChannel[1] = Slot6.AWG_8_BP; __SlotChannel[2] = Slot34.AWG_8_BP; }
    }
    __Pin { __Name = awg8bn; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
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
    __Pin { __Name = dig8ap; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "DIGPRISM" }; __SlotChannel[1] = Slot6.DIG_8_AP; __SlotChannel[2] = Slot34.DIG_8_AP; }
    }
    __Pin { __Name = dig8an; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "DIGPRISM" }; __SlotChannel[1] = Slot6.DIG_8_AN; __SlotChannel[2] = Slot34.DIG_8_AN; }
    }
    __Pin { __Name = dig8bp; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
        __Connection[0] { __Instrument { "DIGPRISM" }; __SlotChannel[1] = Slot6.DIG_8_BP; __SlotChannel[2] = Slot34.DIG_8_BP; }
    }
    __Pin { __Name = dig8bn; __XCoord = (0,0); __Shape = 16; __PinType = DspPinType; 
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
    __Pin { __Name = awg1altp_dup; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType; 
        __Connection[0] { __Instrument { "AWGPRISM_ALT" }; __SlotChannel[1] = Slot6.AWG_1_ALTP; __SlotChannel[2] = Slot34.AWG_1_ALTP; }
    }
    __MaxSite = 2;
}

__PinGroup allAwgAP {
    __Group = __Expression { __String = "awg1ap+awg2ap+awg3ap+awg4ap+awg5ap+awg6ap+awg7ap+awg8ap"; }
}
__PinGroup allDigAP {
    __Group = __Expression { __String = "dig1ap+dig2ap+dig3ap+dig4ap+dig5ap+dig6ap+dig7ap+dig8ap"; }
}
__PinGroup allAP {
    __Group = __Expression { __String = "allAwgAP+allDigAP"; }
}
__PinGroup allAwgBP {
    __Group = __Expression { __String = "awg1bp+awg2bp+awg3bp+awg4bp+awg5bp+awg6bp+awg7bp+awg8bp"; }
}
__PinGroup allDigBP {
    __Group = __Expression { __String = "dig1bp+dig2bp+dig3bp+dig4bp+dig5bp+dig6bp+dig7bp+dig8bp"; }
}
__PinGroup allBP {
    __Group = __Expression { __String = "allAwgBP+allDigBP"; }
}
__PinGroup allAwgAN {
    __Group = __Expression { __String = "awg1an+awg2an+awg3an+awg4an+awg5an+awg6an+awg7an+awg8an"; }
}
__PinGroup allDigAN {
    __Group = __Expression { __String = "dig1an+dig2an+dig3an+dig4an+dig5an+dig6an+dig7an+dig8an"; }
}
__PinGroup allAN {
    __Group = __Expression { __String = "allAwgAN+allDigAN"; }
}
__PinGroup allAwgBN {
    __Group = __Expression { __String = "awg1bn+awg2bn+awg3bn+awg4bn+awg5bn+awg6bn+awg7bn+awg8bn"; }
}
__PinGroup allDigBN {
    __Group = __Expression { __String = "dig1bn+dig2bn+dig3bn+dig4bn+dig5bn+dig6bn+dig7bn+dig8bn"; }
}
__PinGroup allBN {
    __Group = __Expression { __String = "allAwgBN+allDigBN"; }
}
__PinGroup allAwgALTP {
    __Group = __Expression { __String = "awg1altp+awg2altp+awg3altp+awg4altp+awg5altp+awg6altp+awg7altp+awg8altp"; }
}
__PinGroup allDigALTP {
    __Group = __Expression { __String = "dig1altp+dig2altp+dig3altp+dig4altp+dig5altp+dig6altp+dig7altp+dig8altp"; }
}
__PinGroup allALTP {
    __Group = __Expression { __String = "allAwgALTP+allDigALTP"; }
}
__PinGroup allAwgALTN {
    __Group = __Expression { __String = "awg1altn+awg2altn+awg3altn+awg4altn+awg5altn+awg6altn+awg7altn+awg8altn"; }
}
__PinGroup allDigALTN {
    __Group = __Expression { __String = "dig1altn+dig2altn+dig3altn+dig4altn+dig5altn+dig6altn+dig7altn+dig8altn"; }
}
__PinGroup allALTN {
    __Group = __Expression { __String = "allAwgALTN+allDigALTN"; }
}
__PinGroup allAwg {
    __Group = __Expression { __String = "allAwgAP+allAwgAN+allAwgBP+allAwgBN"; }
}
__PinGroup allDig {
    __Group = __Expression { __String = "allDigAP+allDigAN+allDigBP+allDigBN"; }
}
__PinGroup allPins {
    __Group = __Expression { __String = "allAwg+allDig"; }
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
    __Expression = __Expression { __String = "1"; __Type = INTEGER; }
    __UserMode = Production;
}

Unison:U1.0:S3.6; /* 5.7 */

__PinType null_pt {
    __Type = NullPin;
}
__PinType my_pt {
    __Type = DSPPin;
    __Direction = Bidirect;
}
__AdapterBoard my_lb_Empty {
}

__AdapterBoard my_lb_phx {
	__Pin { __Name = pinhf1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMDC_MTX" }; __SlotChannel[1] = Slot9.DCTMDC_1_A_HF; __SlotChannel[2] = Slot10.DCTMDC_1_A_HF; }
    }
	__Pin { __Name = pinhf2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMAC_MTX" }; __SlotChannel[1] = Slot9.DCTMAC_2_A_HF; __SlotChannel[2] = Slot10.DCTMAC_2_A_HF; }
    }
	__Pin { __Name = pinhf3; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMAC_MTX" }; __SlotChannel[1] = Slot10.DCTMAC_3_A_HF; __SlotChannel[2] = Slot10.DCTMAC_3_A_HF; }
    }
	__Pin { __Name = pinhf4; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMAC_MTX" }; __SlotChannel[1] = Slot10.DCTMAC_4_A_HF; __SlotChannel[2] = Slot10.DCTMAC_4_A_HF; }
    }
	__Pin { __Name = pinhf5; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMAC_MTX" }; __SlotChannel[1] = Slot9.DCTMAC_1_A_HF; __SlotChannel[2] = Slot10.DCTMAC_1_A_HF; }
    }
	__Pin { __Name = pinmh1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMDC_MTX" }; __SlotChannel[1] = Slot9.DCTMDC_1_A_MH; __SlotChannel[2] = Slot10.DCTMDC_1_A_MH; }
    }
	__Pin { __Name = pinmh2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMAC_MTX" }; __SlotChannel[1] = Slot9.DCTMAC_2_A_MH; __SlotChannel[2] = Slot10.DCTMAC_2_A_MH; }
    }
	__Pin { __Name = pinmh3; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMAC_MTX" }; __SlotChannel[1] = Slot9.DCTMAC_1_A_MH; __SlotChannel[2] = Slot10.DCTMAC_1_A_MH; }
    }

	__Pin { __Name = pinhf_ch1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMAC_MTX" }; __SlotChannel[1] = Slot9.DCTMAC_1_B_HF; __SlotChannel[2] = Slot10.DCTMAC_1_B_HF; }
    }
	__Pin { __Name = pinhf_ch2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMAC_MTX" }; __SlotChannel[1] = Slot9.DCTMAC_2_B_HF; __SlotChannel[2] = Slot10.DCTMAC_2_B_HF; }
    }
	__Pin { __Name = pinhf_ch3; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMDC_MTX" }; __SlotChannel[1] = Slot10.DCTMDC_3_B_HF; __SlotChannel[2] = Slot10.DCTMDC_3_B_HF; }
    }
	__Pin { __Name = pinhf_ch4; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMDC_MTX" }; __SlotChannel[1] = Slot10.DCTMDC_4_B_HF; __SlotChannel[2] = Slot10.DCTMDC_4_B_HF; }
    }
	__Pin { __Name = pinhf_ch5; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMAC_MTX" }; __SlotChannel[1] = Slot9.DCTMAC_1_B_HF; __SlotChannel[2] = Slot10.DCTMAC_1_B_HF; }
    }
	__Pin { __Name = pinmh_ch1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMAC_MTX" }; __SlotChannel[1] = Slot9.DCTMAC_1_B_MH; __SlotChannel[2] = Slot10.DCTMAC_1_B_MH; }
    }
	__Pin { __Name = pinmh_ch2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMDC_MTX" }; __SlotChannel[1] = Slot9.DCTMDC_2_B_MH; __SlotChannel[2] = Slot10.DCTMDC_2_B_MH; }
    }
	__Pin { __Name = pinmh_ch3; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMAC_MTX" }; __SlotChannel[1] = Slot9.DCTMAC_1_B_MH; __SlotChannel[2] = Slot10.DCTMAC_1_B_MH; }
    }

	__Pin { __Name = pinmtachf1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMAC_MTX" }; __SlotChannel[1] = Slot7.DCTMAC_1_A_HF; __SlotChannel[2] = Slot8.DCTMAC_1_A_HF; }
    }
	__Pin { __Name = pinmtaclf1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMAC_MTX" }; __SlotChannel[1] = Slot7.DCTMAC_1_A_LF; __SlotChannel[2] = Slot8.DCTMAC_1_A_LF; }
    }
	__Pin { __Name = pinmtacmh1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMAC_MTX" }; __SlotChannel[1] = Slot7.DCTMAC_1_A_MH; __SlotChannel[2] = Slot8.DCTMAC_1_A_MH; }
    }
	__Pin { __Name = pinmtacml1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMAC_MTX" }; __SlotChannel[1] = Slot7.DCTMAC_1_A_ML; __SlotChannel[2] = Slot8.DCTMAC_1_A_ML; }
    }
	__Pin { __Name = pinmtachf2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMAC_MTX" }; __SlotChannel[1] = Slot8.DCTMAC_2_A_HF; __SlotChannel[2] = Slot9.DCTMAC_2_A_HF; }
    }
	__Pin { __Name = pinmtaclf2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMAC_MTX" }; __SlotChannel[1] = Slot8.DCTMAC_2_A_LF; __SlotChannel[2] = Slot9.DCTMAC_2_A_LF; }
    }
	__Pin { __Name = pinmtacmh2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMAC_MTX" }; __SlotChannel[1] = Slot8.DCTMAC_2_A_MH; __SlotChannel[2] = Slot9.DCTMAC_2_A_MH; }
    }
	__Pin { __Name = pinmtacml2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMAC_MTX" }; __SlotChannel[1] = Slot8.DCTMAC_2_A_ML; __SlotChannel[2] = Slot9.DCTMAC_2_A_ML; }
    }
	__Pin { __Name = pinmtachf3; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMAC_MTX" }; __SlotChannel[1] = Slot9.DCTMAC_3_A_HF; __SlotChannel[2] = Slot10.DCTMAC_3_A_HF; }
    }
	__Pin { __Name = pinmtaclf3; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMAC_MTX" }; __SlotChannel[1] = Slot9.DCTMAC_3_A_LF; __SlotChannel[2] = Slot10.DCTMAC_3_A_LF; }
    }
	__Pin { __Name = pinmtacmh3; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMAC_MTX" }; __SlotChannel[1] = Slot9.DCTMAC_3_A_MH; __SlotChannel[2] = Slot10.DCTMAC_3_A_MH; }
    }
	__Pin { __Name = pinmtacml3; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMAC_MTX" }; __SlotChannel[1] = Slot9.DCTMAC_3_A_ML; __SlotChannel[2] = Slot10.DCTMAC_3_A_ML; }
    }
	__Pin { __Name = pinmtachf4; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMAC_MTX" }; __SlotChannel[1] = Slot10.DCTMAC_4_A_HF; __SlotChannel[2] = Slot7.DCTMAC_4_A_HF; }
    }
	__Pin { __Name = pinmtaclf4; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMAC_MTX" }; __SlotChannel[1] = Slot10.DCTMAC_4_A_LF; __SlotChannel[2] = Slot7.DCTMAC_4_A_LF; }
    }
	__Pin { __Name = pinmtacmh4; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMAC_MTX" }; __SlotChannel[1] = Slot10.DCTMAC_4_A_MH; __SlotChannel[2] = Slot7.DCTMAC_4_A_MH; }
    }
	__Pin { __Name = pinmtacml4; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMAC_MTX" }; __SlotChannel[1] = Slot10.DCTMAC_4_A_ML; __SlotChannel[2] = Slot7.DCTMAC_4_A_ML; }
    }

	__Pin { __Name = pinmtdchf1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMDC_MTX" }; __SlotChannel[1] = Slot7.DCTMDC_1_A_HF; __SlotChannel[2] = Slot8.DCTMDC_1_A_HF; }
    }
	__Pin { __Name = pinmtdclf1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMDC_MTX" }; __SlotChannel[1] = Slot7.DCTMDC_1_A_LF; __SlotChannel[2] = Slot8.DCTMDC_1_A_LF; }
    }
	__Pin { __Name = pinmtdcmh1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMDC_MTX" }; __SlotChannel[1] = Slot7.DCTMDC_1_A_MH; __SlotChannel[2] = Slot8.DCTMDC_1_A_MH; }
    }
	__Pin { __Name = pinmtdcml1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMDC_MTX" }; __SlotChannel[1] = Slot7.DCTMDC_1_A_ML; __SlotChannel[2] = Slot8.DCTMDC_1_A_ML; }
    }
	__Pin { __Name = pinmtdchf2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMDC_MTX" }; __SlotChannel[1] = Slot8.DCTMDC_2_A_HF; __SlotChannel[2] = Slot9.DCTMDC_2_A_HF; }
    }
	__Pin { __Name = pinmtdclf2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMDC_MTX" }; __SlotChannel[1] = Slot8.DCTMDC_2_A_LF; __SlotChannel[2] = Slot9.DCTMDC_2_A_LF; }
    }
	__Pin { __Name = pinmtdcmh2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMDC_MTX" }; __SlotChannel[1] = Slot8.DCTMDC_2_A_MH; __SlotChannel[2] = Slot9.DCTMDC_2_A_MH; }
    }
	__Pin { __Name = pinmtdcml2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMDC_MTX" }; __SlotChannel[1] = Slot8.DCTMDC_2_A_ML; __SlotChannel[2] = Slot9.DCTMDC_2_A_ML; }
    }
	__Pin { __Name = pinmtdchf3; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMDC_MTX" }; __SlotChannel[1] = Slot9.DCTMDC_3_A_HF; __SlotChannel[2] = Slot10.DCTMDC_3_A_HF; }
    }
	__Pin { __Name = pinmtdclf3; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMDC_MTX" }; __SlotChannel[1] = Slot9.DCTMDC_3_A_LF; __SlotChannel[2] = Slot10.DCTMDC_3_A_LF; }
    }
	__Pin { __Name = pinmtdcmh3; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMDC_MTX" }; __SlotChannel[1] = Slot9.DCTMDC_3_A_MH; __SlotChannel[2] = Slot10.DCTMDC_3_A_MH; }
    }
	__Pin { __Name = pinmtdcml3; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMDC_MTX" }; __SlotChannel[1] = Slot9.DCTMDC_3_A_ML; __SlotChannel[2] = Slot10.DCTMDC_3_A_ML; }
    }
	__Pin { __Name = pinmtdchf4; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMDC_MTX" }; __SlotChannel[1] = Slot10.DCTMDC_4_A_HF; __SlotChannel[2] = Slot7.DCTMDC_4_A_HF; }
    }
	__Pin { __Name = pinmtdclf4; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMDC_MTX" }; __SlotChannel[1] = Slot10.DCTMDC_4_A_LF; __SlotChannel[2] = Slot7.DCTMDC_4_A_LF; }
    }
	__Pin { __Name = pinmtdcmh4; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMDC_MTX" }; __SlotChannel[1] = Slot10.DCTMDC_4_A_MH; __SlotChannel[2] = Slot7.DCTMDC_4_A_MH; }
    }
	__Pin { __Name = pinmtdcml4; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTMDC_MTX" }; __SlotChannel[1] = Slot10.DCTMDC_4_A_ML; __SlotChannel[2] = Slot7.DCTMDC_4_A_ML; }
    }
    __MaxSite = 2;
}

__AdapterBoard my_lb_xs {
	__Pin { __Name = pinhf1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTM" }; __SlotChannel[1] = Slot3.DCTM_1_HF; __SlotChannel[2] = Slot4.DCTM_1_HF; }
    }
	__Pin { __Name = pinhf2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTM" }; __SlotChannel[1] = Slot3.DCTM_2_HF; __SlotChannel[2] = Slot4.DCTM_2_HF; }
    }
	/*
	__Pin { __Name = pinhf3; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTM, DIGHR" }; __SlotChannel[1] = Slot4.DCTM_3_HF; __SlotChannel[2] = Slot12.DIG_1_P; }
    }
	__Pin { __Name = pinhf4; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTM, DIGHR" }; __SlotChannel[1] = Slot4.DCTM_4_HF; __SlotChannel[2] = Slot12.DIG_2_P; }
    }
	*/
	__Pin { __Name = pinmh1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTM" }; __SlotChannel[1] = Slot3.DCTM_1_MH; __SlotChannel[2] = Slot4.DCTM_1_MH; }
    }
	__Pin { __Name = pinmh2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt;
		__Connection[0] { __Instrument { "DCTM" }; __SlotChannel[1] = Slot3.DCTM_2_MH; __SlotChannel[2] = Slot4.DCTM_2_MH; }
    }
    __MaxSite = 2;
}

__TestProg my_test {
    __ParamCheck = 1;
	__AdapterBoard = my_lb;
}

__PinGroup all_pins_ch {
	__Group = __Expression { __String = "pinhf_ch1+pinhf_ch2+pinhf_ch3+pinhf_ch4+pinhf_ch5+pinmh_ch1+pinmh_ch2+pinmh_ch3"; }
}

__PinGroup pins_ch1 {
	__Group = __Expression { __String = "pinhf_ch1+pinhf_ch2"; }
}

__PinGroup pins_ch2 {
	__Group = __Expression { __String = "pinhf_ch3+pinhf_ch4"; }
}

__PinGroup pins_ch3 {
	__Group = __Expression { __String = "pinhf_ch5+pinmh_ch1"; }
}

__PinGroup pins_ch4 {
	__Group = __Expression { __String = "pinmh_ch2+pinmh_ch3"; }
}

__PinGroup mt_pins_ac_group {
	__Group = __Expression { __String = "pinmtachf1+pinmtaclf1+pinmtacmh1+pinmtacml1+pinmtachf2+pinmtaclf2+pinmtacmh2+pinmtacml2+pinmtachf3+pinmtaclf3+pinmtacmh3+pinmtacml3+pinmtachf4+pinmtaclf4+pinmtacmh4+pinmtacml4"; }
}

__PinGroup mt_pins_dc_group {
	__Group = __Expression { __String = "pinmtdchf1+pinmtdclf1+pinmtdcmh1+pinmtdcml1+pinmtdchf2+pinmtdclf2+pinmtdcmh2+pinmtdcml2+pinmtdchf3+pinmtdclf3+pinmtdcmh3+pinmtdcml3+pinmtdchf4+pinmtdclf4+pinmtdcmh4+pinmtdcml4"; }
}

__PinGroup mt_pins_ac_group_mh {
	__Group = __Expression { __String = "pinmtacmh1+pinmtacmh2+pinmtacmh3+pinmtacmh4"; }
}

__PinGroup mt_pins_ac_group_ml {
	__Group = __Expression { __String = "pinmtacml1+pinmtacml2+pinmtacml3+pinmtacml4"; }
}

__PinGroup mt_pins_ac_group_hf {
	__Group = __Expression { __String = "pinmtachf1+pinmtachf2+pinmtachf3+pinmtachf4"; }
}

__PinGroup mt_pins_ac_group_lf {
	__Group = __Expression { __String = "pinmtaclf1+pinmtaclf2+pinmtaclf3+pinmtaclf4"; }
}

__PinGroup mt_pins_dc_group_mh {
	__Group = __Expression { __String = "pinmtdcmh1+pinmtdcmh2+pinmtdcmh3+pinmtdcmh4"; }
}

__PinGroup mt_pins_dc_group_ml {
	__Group = __Expression { __String = "pinmtdcml1+pinmtdcml2+pinmtdcml3+pinmtdcml4"; }
}

__PinGroup mt_pins_dc_group_hf {
	__Group = __Expression { __String = "pinmtdchf1+pinmtdchf2+pinmtdchf3+pinmtdchf4"; }
}

__PinGroup mt_pins_dc_group_lf {
	__Group = __Expression { __String = "pinmtdclf1+pinmtdclf2+pinmtdclf3+pinmtdclf4"; }
}

__SyncTable EUTSyncTable {
    __SyncRow syncref1 {
        __SyncType = __Expression { __String = "Pattern"; }
        __DestinationPins = __Expression { __String = "pinmh1"; }
    }
    __SyncRow syncref2 {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "pinmh1"; }
        __DestinationPins = __Expression { __String = "pinhf1"; }
    }

}

__SyncTable EUTSyncTable_X {
    __SyncRow syncref1 {
        __SyncType = __Expression { __String = "Pattern"; }
        __DestinationPins = __Expression { __String = "pinmh1"; }
    }
    __SyncRow syncref2 {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "pinmh1"; }
        __DestinationPins = __Expression { __String = "pinhf1"; }
    }

}

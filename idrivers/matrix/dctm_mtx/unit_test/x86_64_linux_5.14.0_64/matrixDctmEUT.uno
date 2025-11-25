Unison:U1.0:S3.6; /* 5.7 */

__PinType null_pt {
    __Type = NullPin;
}
__PinType my_pt {
    __Type = DSPPin;
    __Direction = Bidirect;
}
__PinType my_res_pt {
    __Type = ResourcePin;
}

__AdapterBoard my_lb {
	__Pin { __Name = pinDS11; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DCTMDC_MTX" }; __SlotChannel[1] = Slot1.DCTMDC_1_AltA_HF; __SlotChannel[2] = Slot1.DCTMDC_3_D_HF;
		__SlotChannel[3] = Slot1.DCTMDC_2_AltA_HF; __SlotChannel[4] = Slot1.DCTMDC_4_D_HF; }
	}
	__Pin { __Name = pinDS22; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DCTMDC_MTX" }; __SlotChannel[1] = Slot2.DCTMDC_2_AltA_HF; __SlotChannel[2] = Slot2.DCTMDC_4_AltA_HF;
		__SlotChannel[3] = Slot2.DCTMDC_1_AltA_HF; __SlotChannel[4] = Slot2.DCTMDC_3_AltA_HF; }
	}
	__Pin { __Name = pinDM11; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DCTMDC_MTX" }; __SlotChannel[1] = Slot1.DCTMDC_1_AltA_MH; __SlotChannel[2] = Slot1.DCTMDC_3_D_MH;
		__SlotChannel[3] = Slot2.DCTMDC_1_AltA_MH; __SlotChannel[4] = Slot2.DCTMDC_3_D_MH; }
	}
	__Pin { __Name = pinAS22; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DCTMAC_MTX" }; __SlotChannel[1] = Slot1.DCTMAC_2_AltA_HF; __SlotChannel[2] = Slot1.DCTMAC_4_AltA_HF;
		__SlotChannel[3] = Slot2.DCTMAC_2_AltA_HF; __SlotChannel[4] = Slot2.DCTMAC_4_AltA_HF; }
	}
	__Pin { __Name = pinAM33; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Resource = shared;__Instrument { "DCTMAC_MTX" }; __SlotChannel[1] = Slot1.DCTMAC_3_A_ML; }
	}
	__Pin { __Name = pinAM44; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Resource = shared;__Instrument { "DCTMAC_MTX" }; __SlotChannel[1] = Slot1.DCTMAC_3_AltA_ML; }
	}
	__Pin { __Name = pinDS1; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DCTMDC_MTX" }; __SlotChannel[1] = Slot1.DCTMDC_1_A_HF; __SlotChannel[2] = Slot1.DCTMDC_3_C_HF;
		__SlotChannel[3] = Slot1.DCTMDC_2_B_HF; __SlotChannel[4] = Slot1.DCTMDC_4_AltA_HF; }
	}
	__Pin { __Name = pinDS2; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DCTMDC_MTX" }; __SlotChannel[1] = Slot2.DCTMDC_2_B_HF; __SlotChannel[2] = Slot2.DCTMDC_4_D_HF;
 		__SlotChannel[3] = Slot2.DCTMDC_1_C_HF; __SlotChannel[4] = Slot2.DCTMDC_3_A_HF; }
	}
	__Pin { __Name = pinDM1; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DCTMDC_MTX" }; __SlotChannel[1] = Slot1.DCTMDC_1_A_MH; __SlotChannel[2] = Slot1.DCTMDC_3_C_MH;
		__SlotChannel[3] = Slot2.DCTMDC_1_A_MH; __SlotChannel[4] = Slot2.DCTMDC_3_C_MH; }
	}
	__Pin { __Name = pinAS2; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DCTMAC_MTX" }; __SlotChannel[1] = Slot1.DCTMAC_2_B_HF; __SlotChannel[2] = Slot1.DCTMAC_4_D_HF;
		__SlotChannel[3] = Slot2.DCTMAC_2_B_HF; __SlotChannel[4] = Slot2.DCTMAC_4_D_HF; }
	}
	__Pin { __Name = trigpin1; __XCoord = (0,0); __Shape = 0; __PinType = my_res_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_1; __SlotChannel[2] = SYSTRIGOUT_1;
		__SlotChannel[3] = SYSTRIGOUT_1; __SlotChannel[4] = SYSTRIGOUT_1; }
	}
	__Pin { __Name = trigpin2; __XCoord = (0,0); __Shape = 0; __PinType = my_res_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_5; __SlotChannel[2] = SYSTRIGOUT_5;
		__SlotChannel[3] = SYSTRIGOUT_5; __SlotChannel[4] = SYSTRIGOUT_5; }
	}
	__MaxSite = 4;
	__SyncToConfig = __True;
}

__PinGroup alldctmpins {
	__Group = __Expression { __String = "pinDS1+pinDS2"; }
}

__PinGroup dctmpins {
	__Group = __Expression { __String = "pinDS1"; }
}

__TestProg my_test {
  __ParamCheck = 1;
  __AdapterBoard = my_lb;
}


__SyncTable MySyncTable {
    __SyncRow MySyncRef1 {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "trigpin1"; }
        __DestinationPins = __Expression { __String = "alldctmpins"; }
    }
    __SyncRow MySyncRef2 {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "trigpin2"; }
        __DestinationPins = __Expression { __String = "alldctmpins"; }
    }
}

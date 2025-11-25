Unison:U1.0:S3.6; /* 5.7 */

__PinType null_pt {
    __Type = NullPin;
}

__PinType VIPT {
__Type = VIPin;
}

__PinType ResPT {
__Type = ResourcePin;
}

__PinType DSPPT {
__Type = DSPPin;
}

/*
 * Changed channels to 4 and 5 because channels 1 and 2 don't work
 * There must be some special wiring for channels 1 and 2
 * This seems to be true for every slot, not just slot 2
 */
__AdapterBoard my_lb_dflt {
    __Pin { __Name = dmmPins; __XCoord = (0,0); __Shape  = 0; __PinType = ResPT;
		__Connection[0] { __Instrument { "DMM34401A,DMM3458A" }; __Resource = shared; __SlotChannel[1] = Slot214.DMM_1; }
    }
    __MaxSite = 2;
}

__AdapterBoard my_lb_sb2 {
/*
    __Pin { __Name = pin1; __XCoord = (480,0); __Shape = 16; __PinType = ResPT;
            __Connection[0] { __TesterChannel[1] = ABUSC1L3; __TesterChannel[2] = ABUSC1L4; }
    }
    __Pin { __Name = pin2; __XCoord = (480,0); __Shape = 16; __PinType = ResPT;
	    __Connection[0] { __TesterChannel[1] = ABUSC2L3; __TesterChannel[2] = ABUSC2L4; }
    }
*/
    __Pin { __Name = XIOPin; __XCoord = (0,0); __Shape = 0; __PinType = ResPT;
		__Connection[0] { __Instrument { "SSBAIO" }; __SlotChannel[1] = Slot1.IO_1; __SlotChannel[2] = Slot33.IO_1; }
    }
    __Pin { __Name = DigitizerPin; __XCoord = (480,0); __Shape = 16; __PinType = DSPPT;
		__Connection[0] { __Instrument { "DIGHSB" }; __SlotChannel[1] = Slot12.DIG_1_AP; __SlotChannel[2] = Slot11.DIG_1_AP; }
    }
    __Pin { __Name = AwghsbPin; __XCoord = (480,0); __Shape = 16; __PinType = DSPPT;
		__Connection[0] { __Instrument { "AWGHSB" }; __SlotChannel[1] = Slot9.AWG_1_AP; __SlotChannel[2] = Slot10.AWG_1_AP; }
    }
    __Pin { __Name = OviPin; __XCoord = (480,0); __Shape = 16; __PinType = VIPT;
		__Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_3; __SlotChannel[2] = Slot2.VI_4; }
    }
    __Pin { __Name = pin4; __XCoord = (480,0); __Shape = 16; __PinType = VIPT;
		__Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; __SlotChannel[2] = Slot2.VI_6; }
    }
    __Pin { __Name = dmmPins; __XCoord = (0,0); __Shape  = 0; __PinType = ResPT;
		__Connection[0] { __Instrument { "DMM34401A,DMM3458A" }; __Resource = shared; __SlotChannel[1] = Slot214.DMM_1; }
    }
    __Pin { __Name = TrigInPins; __XCoord = (0,0); __Shape = 0; __PinType = ResPT;
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = SYSTRIGIN_1; __SlotChannel[2] = SYSTRIGIN_8; }
    }
    __Pin { __Name = TrigOutPins; __XCoord = (0,0); __Shape = 0; __PinType = ResPT;
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; __SlotChannel[2] = SYSTRIGOUT_8; }
    }
    __Pin { __Name = SbaSyncPins; __XCoord = (0,0); __Shape = 0; __PinType = ResPT;
		__Connection[0] { __Instrument { "SSBASYNC" }; __SlotChannel[1] = Slot1.SYNC_1; __SlotChannel[2] = Slot33.SYNC_1; }
    }
    __MaxSite = 2;
}

__AdapterBoard my_lb_sb3 {
/*
    __Pin { __Name = pin1; __XCoord = (480,0); __Shape = 16; __PinType = ResPT;
            __Connection[0] { __TesterChannel[1] = ABUSC1L3; __TesterChannel[2] = ABUSC1L4; }
    }
    __Pin { __Name = pin2; __XCoord = (480,0); __Shape = 16; __PinType = ResPT;
	    __Connection[0] { __TesterChannel[1] = ABUSC2L3; __TesterChannel[2] = ABUSC2L4; }
    }
*/
    __Pin { __Name = XIOPin; __XCoord = (0,0); __Shape = 0; __PinType = ResPT;
		__Connection[0] { __Instrument { "SSBAIO" }; __SlotChannel[1] = Slot1.IO_1; __SlotChannel[2] = Slot1.IO_1; }
    }
    __Pin { __Name = DigitizerPin; __XCoord = (480,0); __Shape = 16; __PinType = DSPPT;
		__Connection[0] { __Instrument { "DIGHSB" }; __SlotChannel[1] = Slot12.DIG_1_AP; __SlotChannel[2] = Slot11.DIG_1_AP; }
    }
    __Pin { __Name = AwghsbPin; __XCoord = (480,0); __Shape = 16; __PinType = DSPPT;
		__Connection[0] { __Instrument { "AWGHSB" }; __SlotChannel[1] = Slot9.AWG_1_AP; __SlotChannel[2] = Slot10.AWG_1_AP; }
    }
    __Pin { __Name = OviPin; __XCoord = (480,0); __Shape = 16; __PinType = VIPT;
		__Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_3; __SlotChannel[2] = Slot2.VI_4; }
    }
    __Pin { __Name = pin4; __XCoord = (480,0); __Shape = 16; __PinType = VIPT;
		__Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_5; __SlotChannel[2] = Slot2.VI_6; }
    }
    __Pin { __Name = dmmPins; __XCoord = (0,0); __Shape  = 0; __PinType = ResPT;
		__Connection[0] { __Instrument { "DMM34401A,DMM3458A" }; __Resource = shared; __SlotChannel[1] = Slot214.DMM_1; }
    }
    __Pin { __Name = TrigInPins; __XCoord = (0,0); __Shape = 0; __PinType = ResPT;
		__Connection[0] { __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = SYSTRIGIN_1; __SlotChannel[2] = SYSTRIGIN_8; }
    }
    __Pin { __Name = TrigOutPins; __XCoord = (0,0); __Shape = 0; __PinType = ResPT;
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; __SlotChannel[2] = SYSTRIGOUT_8; }
    }
    __Pin { __Name = SbaSyncPins; __XCoord = (0,0); __Shape = 0; __PinType = ResPT;
		__Connection[0] { __Instrument { "SSBASYNC" }; __SlotChannel[1] = Slot1.SYNC_1; __SlotChannel[2] = Slot1.SYNC_1; }
    }
    __MaxSite = 2;
}

__TestProg my_test {
    __ParamCheck = 1;
    __AdapterBoard = my_lb_dflt;
}


__SyncTable MySyncTable {
    __SyncRow SyncRef1 {
        __SyncType = __Expression { __String = "SyncType:Pattern"; }
        __DestinationPins = __Expression { __String = "TrigInPins"; }
    }
    __SyncRow SyncRef2 {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "TrigOutPins"; }
        __DestinationPins = __Expression { __String = "DigitizerPin+SbaSyncPins"; }
    }
    __SyncRow SyncRef3 {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "TrigOutPins"; }
        __DestinationPins = __Expression { __String = "TrigInPins"; }
    }
}

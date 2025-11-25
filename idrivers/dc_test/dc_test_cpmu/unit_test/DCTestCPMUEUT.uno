Unison:U1.0:S3.6; /* 5.7 */

__PinType null_pt {
    __Type = NullPin;
}
__PinType dsp_pt {
    __Type = DSPPin;
    __Direction = Output;
}
__PinType vi_pt {
    __Type = VIPin;
}
__AdapterBoard my_lb {
	__Pin { __Name = pinDIG1A; __XCoord = (480,0); __Shape = 16; __PinType = dsp_pt;
		__Connection[0] { __Instrument { "DIGHSB" }; __SlotChannel[1] = Slot12.DIG_1_AP; __SlotChannel[2] = Slot12.DIG_1_AN; }
    }
	__Pin { __Name = pinDIG2A; __XCoord = (480,0); __Shape = 16; __PinType = dsp_pt;
		__Connection[0] { __Instrument { "DIGHSB" }; __SlotChannel[1] = Slot12.DIG_2_AP; __SlotChannel[2] = Slot12.DIG_2_AN; }
    }
	__Pin { __Name = pinDIG3B; __XCoord = (480,0); __Shape = 16; __PinType = dsp_pt;
		__Connection[0] { __Instrument { "DIGHSB" }; __SlotChannel[1] = Slot11.DIG_1_BP; __SlotChannel[2] = Slot11.DIG_1_BN; }
    }
	__Pin { __Name = pinDIG4B; __XCoord = (480,0); __Shape = 16; __PinType = dsp_pt;
		__Connection[0] { __Instrument { "DIGHSB" }; __SlotChannel[1] = Slot11.DIG_2_BP; __SlotChannel[2] = Slot11.DIG_2_BN; }
    }
	__Pin { __Name = pinAWG1A; __XCoord = (480,0); __Shape = 16; __PinType = dsp_pt;
		__Connection[0] { __Instrument { "AWGHSB" }; __SlotChannel[1] = Slot9.AWG_1_AP; __SlotChannel[2] = Slot9.AWG_1_AN; }
    }
	__Pin { __Name = pinAWG3A; __XCoord = (480,0); __Shape = 16; __PinType = dsp_pt;
		__Connection[0] { __Instrument { "AWGHSB" }; __SlotChannel[1] = Slot10.AWG_1_AP; __SlotChannel[2] = Slot10.AWG_1_AN; }
    }
	__Pin { __Name = pinAWG5B; __XCoord = (480,0); __Shape = 16; __PinType = dsp_pt;
		__Connection[0] { __Instrument { "AWGHSB" }; __SlotChannel[1] = Slot13.AWG_1_BP; __SlotChannel[2] = Slot13.AWG_1_BN; }
    }
	__Pin { __Name = pinSWG7B; __XCoord = (480,0); __Shape = 16; __PinType = dsp_pt;
		__Connection[0] { __Instrument { "SWGHSB" }; __SlotChannel[1] = Slot21.AWG_1_BP; __SlotChannel[2] = Slot21.AWG_1_BN; }
    }
	__Pin { __Name = pinOVI; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;
		__Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_1; __SlotChannel[2] = Slot2.VI_2; }
    }
    __MaxSite = 2;
}
__PinGroup all_pins
{
        __Group = __Expression { __String = "pinDIG1A+pinDIG2A+pinDIG3B+pinDIG4B+pinAWG1A+pinAWG3A+pinAWG5B+pinSWG7B"; }
}
__TestProg my_test {
    __ParamCheck = 1;
        __AdapterBoard = my_lb;
}


Unison:SyntaxRevision1709.1;

__PinType PinType_DP_Digital {
    __Type = DigitalPin;
}
__PinType PinType_AT_Digital {
    __Type = DigitalPin;
}
__PinType ResourcePinType {
    __Type = ResourcePin;
}
__PinType NullPinType {
    __Type = NullPin;
}

__PinType ViPinType {
    __Type = VIPin;
    __ControlFlags ReloadAtTest = __True;
}

////////////////////////////////////////////////////////////////////////////////
__AdapterBoard AT1x_STANDALONE {
	__Pin { __Name = P00; __XCoord = (0,0); __Shape = 0; __PinType = PinType_AT_Digital; 
		__Connection[0] { __Instrument { "AT1x" }; __SlotChannel[1] = @Slot0.AT_1; __SlotChannel[2] = @Slot0.AT_2; __SlotChannel[3] = @Slot0.AT_3; __SlotChannel[4] = @Slot0.AT_4; __SlotChannel[5] = @Slot0.AT_33; }
	}
	__Pin { __Name = P01; __XCoord = (0,0); __Shape = 0; __PinType = PinType_AT_Digital; 
		__Connection[0] { __Instrument { "AT1x" }; __SlotChannel[1] = @Slot0.AT_5; __SlotChannel[2] = @Slot0.AT_6; __SlotChannel[3] = @Slot0.AT_7; __SlotChannel[4] = @Slot0.AT_8; __SlotChannel[5] = @Slot0.AT_37; }
	}
	__Pin { __Name = P02; __XCoord = (0,0); __Shape = 0; __PinType = PinType_AT_Digital; 
		__Connection[0] { __Instrument { "AT1x" }; __SlotChannel[1] = @Slot0.AT_9; __SlotChannel[2] = @Slot0.AT_10; __SlotChannel[3] = @Slot0.AT_11; __SlotChannel[4] = @Slot0.AT_12; __SlotChannel[5] = @Slot0.AT_41; }
	}
	__Pin { __Name = P03; __XCoord = (0,0); __Shape = 0; __PinType = PinType_AT_Digital; 
		__Connection[0] { __Instrument { "AT1x" }; __SlotChannel[1] = @Slot0.AT_13; __SlotChannel[2] = @Slot0.AT_14; __SlotChannel[3] = @Slot0.AT_15; __SlotChannel[4] = @Slot0.AT_16; __SlotChannel[5] = @Slot0.AT_45; }
	}
	__Pin { __Name = P04; __XCoord = (0,0); __Shape = 0; __PinType = PinType_AT_Digital; 
		__Connection[0] { __Instrument { "AT1x" }; __SlotChannel[1] = @Slot0.AT_17; __SlotChannel[2] = @Slot0.AT_21; __SlotChannel[3] = @Slot0.AT_25; __SlotChannel[4] = @Slot0.AT_29; __SlotChannel[5] = @Slot0.AT_49; }
	}
	__Pin { __Name = P05; __XCoord = (0,0); __Shape = 0; __PinType = PinType_AT_Digital; 
		__Connection[0] { __Instrument { "AT1x" }; __SlotChannel[1] = @Slot0.AT_18; __SlotChannel[2] = @Slot0.AT_22; __SlotChannel[3] = @Slot0.AT_26; __SlotChannel[4] = @Slot0.AT_30; __SlotChannel[5] = @Slot0.AT_50; }
	}
	__Pin { __Name = P06; __XCoord = (0,0); __Shape = 0; __PinType = PinType_AT_Digital; 
		__Connection[0] { __Instrument { "AT1x" }; __SlotChannel[1] = @Slot0.AT_19; __SlotChannel[2] = @Slot0.AT_23; __SlotChannel[3] = @Slot0.AT_27; __SlotChannel[4] = @Slot0.AT_31; __SlotChannel[5] = @Slot0.AT_51; }
	}
	__Pin { __Name = P07; __XCoord = (0,0); __Shape = 0; __PinType = PinType_AT_Digital; 
		__Connection[0] { __Instrument { "AT1x" }; __SlotChannel[1] = @Slot0.AT_20; __SlotChannel[2] = @Slot0.AT_24; __SlotChannel[3] = @Slot0.AT_28; __SlotChannel[4] = @Slot0.AT_32; __SlotChannel[5] = @Slot0.AT_52; }
	}
	__Pin { __Name = P08; __XCoord = (0,0); __Shape = 0; __PinType = PinType_AT_Digital; 
		__Connection[0] { __Instrument { "AT1x" }; __SlotChannel[1] = @Slot0.AT_53; __SlotChannel[2] = @Slot0.AT_55; __SlotChannel[3] = @Slot0.AT_57; __SlotChannel[4] = @Slot0.AT_59; __SlotChannel[5] = @Slot0.AT_35; }
	}
	__Pin { __Name = P09; __XCoord = (0,0); __Shape = 0; __PinType = PinType_AT_Digital; 
		__Connection[0] { __Instrument { "AT1x" }; __SlotChannel[1] = @Slot0.AT_54; __SlotChannel[2] = @Slot0.AT_56; __SlotChannel[3] = @Slot0.AT_58; __SlotChannel[4] = @Slot0.AT_60; __SlotChannel[5] = @Slot0.AT_36; }
	}
	__Pin { __Name = P10; __XCoord = (0,0); __Shape = 0; __PinType = PinType_AT_Digital; 
		__Connection[0] { __Instrument { "AT1x" }; __SlotChannel[1] = @Slot0.AT_61; __SlotChannel[2] = @Slot0.AT_63; __SlotChannel[3] = @Slot0.AT_39; __SlotChannel[4] = @Slot0.AT_43; __SlotChannel[5] = @Slot0.AT_47; }
	}
	__Pin { __Name = P11; __XCoord = (0,0); __Shape = 0; __PinType = PinType_AT_Digital; 
		__Connection[0] { __Instrument { "AT1x" }; __SlotChannel[1] = @Slot0.AT_62; __SlotChannel[2] = @Slot0.AT_64; __SlotChannel[3] = @Slot0.AT_40; __SlotChannel[4] = @Slot0.AT_44; __SlotChannel[5] = @Slot0.AT_48; }
	}
	__Pin { __Name = P12; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = P13; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = P14; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = P15; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = P00_DC; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDC" }; __SlotChannel[1] = @Slot0.AT_1_DC; __SlotChannel[2] = @Slot0.AT_2_DC; __SlotChannel[3] = @Slot0.AT_3_DC; __SlotChannel[4] = @Slot0.AT_4_DC; __SlotChannel[5] = @Slot0.AT_33_DC; }
	}
	__Pin { __Name = P01_DC; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDC" }; __SlotChannel[1] = @Slot0.AT_5_DC; __SlotChannel[2] = @Slot0.AT_6_DC; __SlotChannel[3] = @Slot0.AT_7_DC; __SlotChannel[4] = @Slot0.AT_8_DC; __SlotChannel[5] = @Slot0.AT_37_DC; }
	}
	__Pin { __Name = P02_DC; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDC" }; __SlotChannel[1] = @Slot0.AT_9_DC; __SlotChannel[2] = @Slot0.AT_10_DC; __SlotChannel[3] = @Slot0.AT_11_DC; __SlotChannel[4] = @Slot0.AT_12_DC; __SlotChannel[5] = @Slot0.AT_41_DC; }
	}
	__Pin { __Name = P03_DC; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDC" }; __SlotChannel[1] = @Slot0.AT_13_DC; __SlotChannel[2] = @Slot0.AT_14_DC; __SlotChannel[3] = @Slot0.AT_15_DC; __SlotChannel[4] = @Slot0.AT_16_DC; __SlotChannel[5] = @Slot0.AT_45_DC; }
	}
	__Pin { __Name = P04_DC; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDC" }; __SlotChannel[1] = @Slot0.AT_17_DC; __SlotChannel[2] = @Slot0.AT_21_DC; __SlotChannel[3] = @Slot0.AT_25_DC; __SlotChannel[4] = @Slot0.AT_29_DC; __SlotChannel[5] = @Slot0.AT_49_DC; }
	}
	__Pin { __Name = P05_DC; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDC" }; __SlotChannel[1] = @Slot0.AT_18_DC; __SlotChannel[2] = @Slot0.AT_22_DC; __SlotChannel[3] = @Slot0.AT_26_DC; __SlotChannel[4] = @Slot0.AT_30_DC; __SlotChannel[5] = @Slot0.AT_50_DC; }
	}
	__Pin { __Name = P06_DC; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDC" }; __SlotChannel[1] = @Slot0.AT_19_DC; __SlotChannel[2] = @Slot0.AT_23_DC; __SlotChannel[3] = @Slot0.AT_27_DC; __SlotChannel[4] = @Slot0.AT_31_DC; __SlotChannel[5] = @Slot0.AT_51_DC; }
	}
	__Pin { __Name = P07_DC; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDC" }; __SlotChannel[1] = @Slot0.AT_20_DC; __SlotChannel[2] = @Slot0.AT_24_DC; __SlotChannel[3] = @Slot0.AT_28_DC; __SlotChannel[4] = @Slot0.AT_32_DC; __SlotChannel[5] = @Slot0.AT_52_DC; }
	}
	__Pin { __Name = P08_DC; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDC" }; __SlotChannel[1] = @Slot0.AT_53_DC; __SlotChannel[2] = @Slot0.AT_55_DC; __SlotChannel[3] = @Slot0.AT_57_DC; __SlotChannel[4] = @Slot0.AT_59_DC; __SlotChannel[5] = @Slot0.AT_35_DC; }
	}
	__Pin { __Name = P09_DC; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDC" }; __SlotChannel[1] = @Slot0.AT_54_DC; __SlotChannel[2] = @Slot0.AT_56_DC; __SlotChannel[3] = @Slot0.AT_58_DC; __SlotChannel[4] = @Slot0.AT_60_DC; __SlotChannel[5] = @Slot0.AT_36_DC; }
	}
	__Pin { __Name = P10_DC; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDC" }; __SlotChannel[1] = @Slot0.AT_61_DC; __SlotChannel[2] = @Slot0.AT_63_DC; __SlotChannel[3] = @Slot0.AT_39_DC; __SlotChannel[4] = @Slot0.AT_43_DC; __SlotChannel[5] = @Slot0.AT_47_DC; }
	}
	__Pin { __Name = P11_DC; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDC" }; __SlotChannel[1] = @Slot0.AT_62_DC; __SlotChannel[2] = @Slot0.AT_64_DC; __SlotChannel[3] = @Slot0.AT_40_DC; __SlotChannel[4] = @Slot0.AT_44_DC; __SlotChannel[5] = @Slot0.AT_48_DC; }
	}
	__Pin { __Name = P12_DC; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = P13_DC; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = P14_DC; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = P15_DC; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = P00_DIG; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDIGITAL" }; __SlotChannel[1] = @Slot0.AT_1_DIGITAL; __SlotChannel[2] = @Slot0.AT_2_DIGITAL; __SlotChannel[3] = @Slot0.AT_3_DIGITAL; __SlotChannel[4] = @Slot0.AT_4_DIGITAL; __SlotChannel[5] = @Slot0.AT_33_DIGITAL; }
	}
	__Pin { __Name = P01_DIG; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDIGITAL" }; __SlotChannel[1] = @Slot0.AT_5_DIGITAL; __SlotChannel[2] = @Slot0.AT_6_DIGITAL; __SlotChannel[3] = @Slot0.AT_7_DIGITAL; __SlotChannel[4] = @Slot0.AT_8_DIGITAL; __SlotChannel[5] = @Slot0.AT_37_DIGITAL; }
	}
	__Pin { __Name = P02_DIG; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDIGITAL" }; __SlotChannel[1] = @Slot0.AT_9_DIGITAL; __SlotChannel[2] = @Slot0.AT_10_DIGITAL; __SlotChannel[3] = @Slot0.AT_11_DIGITAL; __SlotChannel[4] = @Slot0.AT_12_DIGITAL; __SlotChannel[5] = @Slot0.AT_41_DIGITAL; }
	}
	__Pin { __Name = P03_DIG; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDIGITAL" }; __SlotChannel[1] = @Slot0.AT_13_DIGITAL; __SlotChannel[2] = @Slot0.AT_14_DIGITAL; __SlotChannel[3] = @Slot0.AT_15_DIGITAL; __SlotChannel[4] = @Slot0.AT_16_DIGITAL; __SlotChannel[5] = @Slot0.AT_45_DIGITAL; }
	}
	__Pin { __Name = P04_DIG; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDIGITAL" }; __SlotChannel[1] = @Slot0.AT_17_DIGITAL; __SlotChannel[2] = @Slot0.AT_21_DIGITAL; __SlotChannel[3] = @Slot0.AT_25_DIGITAL; __SlotChannel[4] = @Slot0.AT_29_DIGITAL; __SlotChannel[5] = @Slot0.AT_49_DIGITAL; }
	}
	__Pin { __Name = P05_DIG; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDIGITAL" }; __SlotChannel[1] = @Slot0.AT_18_DIGITAL; __SlotChannel[2] = @Slot0.AT_22_DIGITAL; __SlotChannel[3] = @Slot0.AT_26_DIGITAL; __SlotChannel[4] = @Slot0.AT_30_DIGITAL; __SlotChannel[5] = @Slot0.AT_50_DIGITAL; }
	}
	__Pin { __Name = P06_DIG; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDIGITAL" }; __SlotChannel[1] = @Slot0.AT_19_DIGITAL; __SlotChannel[2] = @Slot0.AT_23_DIGITAL; __SlotChannel[3] = @Slot0.AT_27_DIGITAL; __SlotChannel[4] = @Slot0.AT_31_DIGITAL; __SlotChannel[5] = @Slot0.AT_51_DIGITAL; }
	}
	__Pin { __Name = P07_DIG; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDIGITAL" }; __SlotChannel[1] = @Slot0.AT_20_DIGITAL; __SlotChannel[2] = @Slot0.AT_24_DIGITAL; __SlotChannel[3] = @Slot0.AT_28_DIGITAL; __SlotChannel[4] = @Slot0.AT_32_DIGITAL; __SlotChannel[5] = @Slot0.AT_52_DIGITAL; }
	}
	__Pin { __Name = P08_DIG; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDIGITAL" }; __SlotChannel[1] = @Slot0.AT_53_DIGITAL; __SlotChannel[2] = @Slot0.AT_55_DIGITAL; __SlotChannel[3] = @Slot0.AT_57_DIGITAL; __SlotChannel[4] = @Slot0.AT_59_DIGITAL; __SlotChannel[5] = @Slot0.AT_35_DIGITAL; }
	}
	__Pin { __Name = P09_DIG; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDIGITAL" }; __SlotChannel[1] = @Slot0.AT_54_DIGITAL; __SlotChannel[2] = @Slot0.AT_56_DIGITAL; __SlotChannel[3] = @Slot0.AT_58_DIGITAL; __SlotChannel[4] = @Slot0.AT_60_DIGITAL; __SlotChannel[5] = @Slot0.AT_36_DIGITAL; }
	}
	__Pin { __Name = P10_DIG; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDIGITAL" }; __SlotChannel[1] = @Slot0.AT_61_DIGITAL; __SlotChannel[2] = @Slot0.AT_63_DIGITAL; __SlotChannel[3] = @Slot0.AT_39_DIGITAL; __SlotChannel[4] = @Slot0.AT_43_DIGITAL; __SlotChannel[5] = @Slot0.AT_47_DIGITAL; }
	}
	__Pin { __Name = P11_DIG; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDIGITAL" }; __SlotChannel[1] = @Slot0.AT_62_DIGITAL; __SlotChannel[2] = @Slot0.AT_64_DIGITAL; __SlotChannel[3] = @Slot0.AT_40_DIGITAL; __SlotChannel[4] = @Slot0.AT_44_DIGITAL; __SlotChannel[5] = @Slot0.AT_48_DIGITAL; }
	}
	__Pin { __Name = P12_DIG; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = P13_DIG; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = P14_DIG; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = P15_DIG; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B00; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B01; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B02; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B03; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B04; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B05; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B06; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B07; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B08; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B09; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B10; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B11; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B12; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B13; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B14; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B15; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B00_DC; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B01_DC; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B02_DC; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B03_DC; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B04_DC; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B05_DC; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B06_DC; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B07_DC; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B08_DC; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B09_DC; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B10_DC; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B11_DC; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B12_DC; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B13_DC; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B14_DC; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B15_DC; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B00_DIG; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B01_DIG; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B02_DIG; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B03_DIG; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B04_DIG; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B05_DIG; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B06_DIG; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B07_DIG; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B08_DIG; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B09_DIG; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B10_DIG; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B11_DIG; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B12_DIG; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B13_DIG; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B14_DIG; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B15_DIG; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = P_TREF; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B_TREF; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = TrigOut1; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_1; }
	}
	__Pin { __Name = TrigIn1; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_1; }
	}
	__MaxSite = 5;
	__SlotChannelCal Slot1.AT_17 = __Expression { __String = "15.0ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_18 = __Expression { __String = "15.0ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_19 = __Expression { __String = "15.0ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_20 = __Expression { __String = "15.0ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_21 = __Expression { __String = "15.0ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_22 = __Expression { __String = "15.0ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_23 = __Expression { __String = "20.0ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_24 = __Expression { __String = "15.0ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_25 = __Expression { __String = "15.0ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_26 = __Expression { __String = "15.0ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_27 = __Expression { __String = "15.0ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_28 = __Expression { __String = "15.0ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_29 = __Expression { __String = "15.0ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_30 = __Expression { __String = "15.0ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_31 = __Expression { __String = "15.0ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_32 = __Expression { __String = "15.0ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_49 = __Expression { __String = "15.0ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_50 = __Expression { __String = "15.0ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_51 = __Expression { __String = "15.0ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_52 = __Expression { __String = "15.0ns"; __Type = s; }
	__SyncToConfig = __True;
}

__AdapterBoard AT1x_DIGITAL_VI {
	__Pin { __Name = P00; __XCoord = (0,0); __Shape = 0; __PinType = PinType_AT_Digital; 
		__Connection[0] { __Instrument { "AT1x" }; __SlotChannel[1] = Slot16.AT_1; __SlotChannel[2] = Slot16.AT_2; __SlotChannel[3] = Slot16.AT_3; __SlotChannel[4] = Slot16.AT_4; __SlotChannel[5] = Slot16.AT_33; __SlotChannel[6] = Slot1.AT_1; __SlotChannel[7] = Slot1.AT_2; __SlotChannel[8] = Slot1.AT_3; __SlotChannel[9] = Slot1.AT_4; __SlotChannel[10] = Slot1.AT_33; }
	}
	__Pin { __Name = P01; __XCoord = (0,0); __Shape = 0; __PinType = PinType_AT_Digital; 
		__Connection[0] { __Instrument { "AT1x" }; __SlotChannel[1] = Slot16.AT_5; __SlotChannel[2] = Slot16.AT_6; __SlotChannel[3] = Slot16.AT_7; __SlotChannel[4] = Slot16.AT_8; __SlotChannel[5] = Slot16.AT_37; __SlotChannel[6] = Slot1.AT_5; __SlotChannel[7] = Slot1.AT_6; __SlotChannel[8] = Slot1.AT_7; __SlotChannel[9] = Slot1.AT_8; __SlotChannel[10] = Slot1.AT_37; }
	}
	__Pin { __Name = P02; __XCoord = (0,0); __Shape = 0; __PinType = PinType_AT_Digital; 
		__Connection[0] { __Instrument { "AT1x" }; __SlotChannel[1] = Slot16.AT_9; __SlotChannel[2] = Slot16.AT_10; __SlotChannel[3] = Slot16.AT_11; __SlotChannel[4] = Slot16.AT_12; __SlotChannel[5] = Slot16.AT_41; __SlotChannel[6] = Slot1.AT_9; __SlotChannel[7] = Slot1.AT_10; __SlotChannel[8] = Slot1.AT_11; __SlotChannel[9] = Slot1.AT_12; __SlotChannel[10] = Slot1.AT_41; }
	}
	__Pin { __Name = P03; __XCoord = (0,0); __Shape = 0; __PinType = PinType_AT_Digital; 
		__Connection[0] { __Instrument { "AT1x" }; __SlotChannel[1] = Slot16.AT_13; __SlotChannel[2] = Slot16.AT_14; __SlotChannel[3] = Slot16.AT_15; __SlotChannel[4] = Slot16.AT_16; __SlotChannel[5] = Slot16.AT_45; __SlotChannel[6] = Slot1.AT_13; __SlotChannel[7] = Slot1.AT_14; __SlotChannel[8] = Slot1.AT_15; __SlotChannel[9] = Slot1.AT_16; __SlotChannel[10] = Slot1.AT_45; }
	}
	__Pin { __Name = P00_DIG; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDIGITAL" }; __SlotChannel[1] = Slot16.AT_1_DIGITAL; __SlotChannel[2] = Slot16.AT_2_DIGITAL; __SlotChannel[3] = Slot16.AT_3_DIGITAL; __SlotChannel[4] = Slot16.AT_4_DIGITAL; __SlotChannel[5] = Slot16.AT_33_DIGITAL; __SlotChannel[6] = Slot1.AT_1_DIGITAL; __SlotChannel[7] = Slot1.AT_2_DIGITAL; __SlotChannel[8] = Slot1.AT_3_DIGITAL; __SlotChannel[9] = Slot1.AT_4_DIGITAL; __SlotChannel[10] = Slot1.AT_33_DIGITAL; }
	}
	__Pin { __Name = P01_DIG; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDIGITAL" }; __SlotChannel[1] = Slot16.AT_5_DIGITAL; __SlotChannel[2] = Slot16.AT_6_DIGITAL; __SlotChannel[3] = Slot16.AT_7_DIGITAL; __SlotChannel[4] = Slot16.AT_8_DIGITAL; __SlotChannel[5] = Slot16.AT_37_DIGITAL; __SlotChannel[6] = Slot1.AT_5_DIGITAL; __SlotChannel[7] = Slot1.AT_6_DIGITAL; __SlotChannel[8] = Slot1.AT_7_DIGITAL; __SlotChannel[9] = Slot1.AT_8_DIGITAL; __SlotChannel[10] = Slot1.AT_37_DIGITAL; }
	}
	__Pin { __Name = P02_DIG; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDIGITAL" }; __SlotChannel[1] = Slot16.AT_9_DIGITAL; __SlotChannel[2] = Slot16.AT_10_DIGITAL; __SlotChannel[3] = Slot16.AT_11_DIGITAL; __SlotChannel[4] = Slot16.AT_12_DIGITAL; __SlotChannel[5] = Slot16.AT_41_DIGITAL; __SlotChannel[6] = Slot1.AT_9_DIGITAL; __SlotChannel[7] = Slot1.AT_10_DIGITAL; __SlotChannel[8] = Slot1.AT_11_DIGITAL; __SlotChannel[9] = Slot1.AT_12_DIGITAL; __SlotChannel[10] = Slot1.AT_41_DIGITAL; }
	}
	__Pin { __Name = P03_DIG; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDIGITAL" }; __SlotChannel[1] = Slot16.AT_13_DIGITAL; __SlotChannel[2] = Slot16.AT_14_DIGITAL; __SlotChannel[3] = Slot16.AT_15_DIGITAL; __SlotChannel[4] = Slot16.AT_16_DIGITAL; __SlotChannel[5] = Slot16.AT_45_DIGITAL; __SlotChannel[6] = Slot1.AT_13_DIGITAL; __SlotChannel[7] = Slot1.AT_14_DIGITAL; __SlotChannel[8] = Slot1.AT_15_DIGITAL; __SlotChannel[9] = Slot1.AT_16_DIGITAL; __SlotChannel[10] = Slot1.AT_45_DIGITAL; }
	}
	__Pin { __Name = P00_DC; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDC" }; __SlotChannel[1] = Slot16.AT_1_DC; __SlotChannel[2] = Slot16.AT_2_DC; __SlotChannel[3] = Slot16.AT_3_DC; __SlotChannel[4] = Slot16.AT_4_DC; __SlotChannel[5] = Slot16.AT_33_DC; __SlotChannel[6] = Slot1.AT_1_DC; __SlotChannel[7] = Slot1.AT_2_DC; __SlotChannel[8] = Slot1.AT_3_DC; __SlotChannel[9] = Slot1.AT_4_DC; __SlotChannel[10] = Slot1.AT_33_DC; }
	}
	__Pin { __Name = P01_DC; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDC" }; __SlotChannel[1] = Slot16.AT_5_DC; __SlotChannel[2] = Slot16.AT_6_DC; __SlotChannel[3] = Slot16.AT_7_DC; __SlotChannel[4] = Slot16.AT_8_DC; __SlotChannel[5] = Slot16.AT_37_DC; __SlotChannel[6] = Slot1.AT_5_DC; __SlotChannel[7] = Slot1.AT_6_DC; __SlotChannel[8] = Slot1.AT_7_DC; __SlotChannel[9] = Slot1.AT_8_DC; __SlotChannel[10] = Slot1.AT_37_DC; }
	}
	__Pin { __Name = P02_DC; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDC" }; __SlotChannel[1] = Slot16.AT_9_DC; __SlotChannel[2] = Slot16.AT_10_DC; __SlotChannel[3] = Slot16.AT_11_DC; __SlotChannel[4] = Slot16.AT_12_DC; __SlotChannel[5] = Slot16.AT_41_DC; __SlotChannel[6] = Slot1.AT_9_DC; __SlotChannel[7] = Slot1.AT_10_DC; __SlotChannel[8] = Slot1.AT_11_DC; __SlotChannel[9] = Slot1.AT_12_DC; __SlotChannel[10] = Slot1.AT_41_DC; }
	}
	__Pin { __Name = P03_DC; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDC" }; __SlotChannel[1] = Slot16.AT_13_DC; __SlotChannel[2] = Slot16.AT_14_DC; __SlotChannel[3] = Slot16.AT_15_DC; __SlotChannel[4] = Slot16.AT_16_DC; __SlotChannel[5] = Slot16.AT_45_DC; __SlotChannel[6] = Slot1.AT_13_DC; __SlotChannel[7] = Slot1.AT_14_DC; __SlotChannel[8] = Slot1.AT_15_DC; __SlotChannel[9] = Slot1.AT_16_DC; __SlotChannel[10] = Slot1.AT_45_DC; }
	}
	__Pin { __Name = B00; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B01; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B02; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B03; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B00_DIG; __XCoord = (0,0); __Shape = 0; __PinType = PinType_DP_Digital; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot13.DP_20; __SlotChannel[2] = Slot13.DP_21; __SlotChannel[3] = Slot13.DP_22; __SlotChannel[4] = Slot13.DP_23; __SlotChannel[5] = Slot13.DP_28; __SlotChannel[6] = Slot3.DP_20; __SlotChannel[7] = Slot3.DP_21; __SlotChannel[8] = Slot3.DP_22; __SlotChannel[9] = Slot3.DP_23; __SlotChannel[10] = Slot3.DP_28; }
	}
	__Pin { __Name = B01_DIG; __XCoord = (0,0); __Shape = 0; __PinType = PinType_DP_Digital; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot13.DP_24; __SlotChannel[2] = Slot13.DP_25; __SlotChannel[3] = Slot13.DP_26; __SlotChannel[4] = Slot13.DP_27; __SlotChannel[5] = Slot13.DP_29; __SlotChannel[6] = Slot3.DP_24; __SlotChannel[7] = Slot3.DP_25; __SlotChannel[8] = Slot3.DP_26; __SlotChannel[9] = Slot3.DP_27; __SlotChannel[10] = Slot3.DP_29; }
	}
	__Pin { __Name = B02_DIG; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B03_DIG; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B00_DC; __XCoord = (0,0); __Shape = 0; __PinType = ViPinType; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = Slot11.VI_13; __SlotChannel[2] = Slot11.VI_9; __SlotChannel[3] = Slot11.VI_11; __SlotChannel[4] = Slot11.VI_8; __SlotChannel[5] = Slot11.VI_15; __SlotChannel[6] = Slot2.VI_13; __SlotChannel[7] = Slot2.VI_9; __SlotChannel[8] = Slot2.VI_11; __SlotChannel[9] = Slot2.VI_8; __SlotChannel[10] = Slot2.VI_15; }
	}
	__Pin { __Name = B01_DC; __XCoord = (0,0); __Shape = 0; __PinType = ViPinType; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = Slot11.VI_12; __SlotChannel[2] = Slot11.VI_16; __SlotChannel[3] = Slot11.VI_10; __SlotChannel[4] = Slot11.VI_7; __SlotChannel[5] = Slot11.VI_14; __SlotChannel[6] = Slot2.VI_12; __SlotChannel[7] = Slot2.VI_16; __SlotChannel[8] = Slot2.VI_10; __SlotChannel[9] = Slot2.VI_7; __SlotChannel[10] = Slot2.VI_14; }
	}
	__Pin { __Name = B02_DC; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B03_DC; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = P04; __XCoord = (0,0); __Shape = 0; __PinType = PinType_AT_Digital; 
		__Connection[0] { __Instrument { "AT1x" }; __SlotChannel[1] = Slot16.AT_17; __SlotChannel[2] = Slot16.AT_21; __SlotChannel[3] = Slot16.AT_25; __SlotChannel[4] = Slot16.AT_29; __SlotChannel[5] = Slot16.AT_49; __SlotChannel[6] = Slot1.AT_17; __SlotChannel[7] = Slot1.AT_21; __SlotChannel[8] = Slot1.AT_25; __SlotChannel[9] = Slot1.AT_29; __SlotChannel[10] = Slot1.AT_49; }
	}
	__Pin { __Name = P05; __XCoord = (0,0); __Shape = 0; __PinType = PinType_AT_Digital; 
		__Connection[0] { __Instrument { "AT1x" }; __SlotChannel[1] = Slot16.AT_18; __SlotChannel[2] = Slot16.AT_22; __SlotChannel[3] = Slot16.AT_26; __SlotChannel[4] = Slot16.AT_30; __SlotChannel[5] = Slot16.AT_50; __SlotChannel[6] = Slot1.AT_18; __SlotChannel[7] = Slot1.AT_22; __SlotChannel[8] = Slot1.AT_26; __SlotChannel[9] = Slot1.AT_30; __SlotChannel[10] = Slot1.AT_50; }
	}
	__Pin { __Name = P06; __XCoord = (0,0); __Shape = 0; __PinType = PinType_AT_Digital; 
		__Connection[0] { __Instrument { "AT1x" }; __SlotChannel[1] = Slot16.AT_19; __SlotChannel[2] = Slot16.AT_23; __SlotChannel[3] = Slot16.AT_27; __SlotChannel[4] = Slot16.AT_31; __SlotChannel[5] = Slot16.AT_51; __SlotChannel[6] = Slot1.AT_19; __SlotChannel[7] = Slot1.AT_23; __SlotChannel[8] = Slot1.AT_27; __SlotChannel[9] = Slot1.AT_31; __SlotChannel[10] = Slot1.AT_51; }
	}
	__Pin { __Name = P07; __XCoord = (0,0); __Shape = 0; __PinType = PinType_AT_Digital; 
		__Connection[0] { __Instrument { "AT1x" }; __SlotChannel[1] = Slot16.AT_20; __SlotChannel[2] = Slot16.AT_24; __SlotChannel[3] = Slot16.AT_28; __SlotChannel[4] = Slot16.AT_32; __SlotChannel[5] = Slot16.AT_52; __SlotChannel[6] = Slot1.AT_20; __SlotChannel[7] = Slot1.AT_24; __SlotChannel[8] = Slot1.AT_28; __SlotChannel[9] = Slot1.AT_32; __SlotChannel[10] = Slot1.AT_52; }
	}
	__Pin { __Name = P04_DIG; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDIGITAL" }; __SlotChannel[1] = Slot16.AT_17_DIGITAL; __SlotChannel[2] = Slot16.AT_21_DIGITAL; __SlotChannel[3] = Slot16.AT_25_DIGITAL; __SlotChannel[4] = Slot16.AT_29_DIGITAL; __SlotChannel[5] = Slot16.AT_49_DIGITAL; __SlotChannel[6] = Slot1.AT_17_DIGITAL; __SlotChannel[7] = Slot1.AT_21_DIGITAL; __SlotChannel[8] = Slot1.AT_25_DIGITAL; __SlotChannel[9] = Slot1.AT_29_DIGITAL; __SlotChannel[10] = Slot1.AT_49_DIGITAL; }
	}
	__Pin { __Name = P05_DIG; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDIGITAL" }; __SlotChannel[1] = Slot16.AT_18_DIGITAL; __SlotChannel[2] = Slot16.AT_22_DIGITAL; __SlotChannel[3] = Slot16.AT_26_DIGITAL; __SlotChannel[4] = Slot16.AT_30_DIGITAL; __SlotChannel[5] = Slot16.AT_50_DIGITAL; __SlotChannel[6] = Slot1.AT_18_DIGITAL; __SlotChannel[7] = Slot1.AT_22_DIGITAL; __SlotChannel[8] = Slot1.AT_26_DIGITAL; __SlotChannel[9] = Slot1.AT_30_DIGITAL; __SlotChannel[10] = Slot1.AT_50_DIGITAL; }
	}
	__Pin { __Name = P06_DIG; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDIGITAL" }; __SlotChannel[1] = Slot16.AT_19_DIGITAL; __SlotChannel[2] = Slot16.AT_23_DIGITAL; __SlotChannel[3] = Slot16.AT_27_DIGITAL; __SlotChannel[4] = Slot16.AT_31_DIGITAL; __SlotChannel[5] = Slot16.AT_51_DIGITAL; __SlotChannel[6] = Slot1.AT_19_DIGITAL; __SlotChannel[7] = Slot1.AT_23_DIGITAL; __SlotChannel[8] = Slot1.AT_27_DIGITAL; __SlotChannel[9] = Slot1.AT_31_DIGITAL; __SlotChannel[10] = Slot1.AT_51_DIGITAL; }
	}
	__Pin { __Name = P07_DIG; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDIGITAL" }; __SlotChannel[1] = Slot16.AT_20_DIGITAL; __SlotChannel[2] = Slot16.AT_24_DIGITAL; __SlotChannel[3] = Slot16.AT_28_DIGITAL; __SlotChannel[4] = Slot16.AT_32_DIGITAL; __SlotChannel[5] = Slot16.AT_52_DIGITAL; __SlotChannel[6] = Slot1.AT_20_DIGITAL; __SlotChannel[7] = Slot1.AT_24_DIGITAL; __SlotChannel[8] = Slot1.AT_28_DIGITAL; __SlotChannel[9] = Slot1.AT_32_DIGITAL; __SlotChannel[10] = Slot1.AT_52_DIGITAL; }
	}
	__Pin { __Name = P04_DC; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDC" }; __SlotChannel[1] = Slot16.AT_17_DC; __SlotChannel[2] = Slot16.AT_21_DC; __SlotChannel[3] = Slot16.AT_25_DC; __SlotChannel[4] = Slot16.AT_29_DC; __SlotChannel[5] = Slot16.AT_49_DC; __SlotChannel[6] = Slot1.AT_17_DC; __SlotChannel[7] = Slot1.AT_21_DC; __SlotChannel[8] = Slot1.AT_25_DC; __SlotChannel[9] = Slot1.AT_29_DC; __SlotChannel[10] = Slot1.AT_49_DC; }
	}
	__Pin { __Name = P05_DC; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDC" }; __SlotChannel[1] = Slot16.AT_18_DC; __SlotChannel[2] = Slot16.AT_22_DC; __SlotChannel[3] = Slot16.AT_26_DC; __SlotChannel[4] = Slot16.AT_30_DC; __SlotChannel[5] = Slot16.AT_50_DC; __SlotChannel[6] = Slot1.AT_18_DC; __SlotChannel[7] = Slot1.AT_22_DC; __SlotChannel[8] = Slot1.AT_26_DC; __SlotChannel[9] = Slot1.AT_30_DC; __SlotChannel[10] = Slot1.AT_50_DC; }
	}
	__Pin { __Name = P06_DC; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDC" }; __SlotChannel[1] = Slot16.AT_19_DC; __SlotChannel[2] = Slot16.AT_23_DC; __SlotChannel[3] = Slot16.AT_27_DC; __SlotChannel[4] = Slot16.AT_31_DC; __SlotChannel[5] = Slot16.AT_51_DC; __SlotChannel[6] = Slot1.AT_19_DC; __SlotChannel[7] = Slot1.AT_23_DC; __SlotChannel[8] = Slot1.AT_27_DC; __SlotChannel[9] = Slot1.AT_31_DC; __SlotChannel[10] = Slot1.AT_51_DC; }
	}
	__Pin { __Name = P07_DC; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDC" }; __SlotChannel[1] = Slot16.AT_20_DC; __SlotChannel[2] = Slot16.AT_24_DC; __SlotChannel[3] = Slot16.AT_28_DC; __SlotChannel[4] = Slot16.AT_32_DC; __SlotChannel[5] = Slot16.AT_52_DC; __SlotChannel[6] = Slot1.AT_20_DC; __SlotChannel[7] = Slot1.AT_24_DC; __SlotChannel[8] = Slot1.AT_28_DC; __SlotChannel[9] = Slot1.AT_32_DC; __SlotChannel[10] = Slot1.AT_52_DC; }
	}
	__Pin { __Name = B04; __XCoord = (0,0); __Shape = 0; __PinType = PinType_DP_Digital; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot13.DP_0; __SlotChannel[2] = Slot13.DP_4; __SlotChannel[3] = Slot13.DP_8; __SlotChannel[4] = Slot13.DP_12; __SlotChannel[5] = Slot13.DP_16; __SlotChannel[6] = Slot3.DP_0; __SlotChannel[7] = Slot3.DP_4; __SlotChannel[8] = Slot3.DP_8; __SlotChannel[9] = Slot3.DP_12; __SlotChannel[10] = Slot3.DP_16; }
	}
	__Pin { __Name = B05; __XCoord = (0,0); __Shape = 0; __PinType = PinType_DP_Digital; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot13.DP_1; __SlotChannel[2] = Slot13.DP_5; __SlotChannel[3] = Slot13.DP_9; __SlotChannel[4] = Slot13.DP_13; __SlotChannel[5] = Slot13.DP_17; __SlotChannel[6] = Slot3.DP_1; __SlotChannel[7] = Slot3.DP_5; __SlotChannel[8] = Slot3.DP_9; __SlotChannel[9] = Slot3.DP_13; __SlotChannel[10] = Slot3.DP_17; }
	}
	__Pin { __Name = B06; __XCoord = (0,0); __Shape = 0; __PinType = PinType_DP_Digital; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot13.DP_2; __SlotChannel[2] = Slot13.DP_6; __SlotChannel[3] = Slot13.DP_10; __SlotChannel[4] = Slot13.DP_14; __SlotChannel[5] = Slot13.DP_18; __SlotChannel[6] = Slot3.DP_2; __SlotChannel[7] = Slot3.DP_6; __SlotChannel[8] = Slot3.DP_10; __SlotChannel[9] = Slot3.DP_14; __SlotChannel[10] = Slot3.DP_18; }
	}
	__Pin { __Name = B07; __XCoord = (0,0); __Shape = 0; __PinType = PinType_DP_Digital; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot13.DP_3; __SlotChannel[2] = Slot13.DP_7; __SlotChannel[3] = Slot13.DP_11; __SlotChannel[4] = Slot13.DP_15; __SlotChannel[5] = Slot13.DP_19; __SlotChannel[6] = Slot3.DP_3; __SlotChannel[7] = Slot3.DP_7; __SlotChannel[8] = Slot3.DP_11; __SlotChannel[9] = Slot3.DP_15; __SlotChannel[10] = Slot3.DP_19; }
	}
	__Pin { __Name = B04_DIG; __XCoord = (0,0); __Shape = 0; __PinType = PinType_DP_Digital; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot13.DP_30; __SlotChannel[2] = Slot13.DP_34; __SlotChannel[3] = Slot13.DP_38; __SlotChannel[4] = Slot13.DP_42; __SlotChannel[5] = Slot13.DP_46; __SlotChannel[6] = Slot3.DP_30; __SlotChannel[7] = Slot3.DP_34; __SlotChannel[8] = Slot3.DP_38; __SlotChannel[9] = Slot3.DP_42; __SlotChannel[10] = Slot3.DP_46; }
	}
	__Pin { __Name = B05_DIG; __XCoord = (0,0); __Shape = 0; __PinType = PinType_DP_Digital; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot13.DP_31; __SlotChannel[2] = Slot13.DP_35; __SlotChannel[3] = Slot13.DP_39; __SlotChannel[4] = Slot13.DP_43; __SlotChannel[5] = Slot13.DP_47; __SlotChannel[6] = Slot3.DP_31; __SlotChannel[7] = Slot3.DP_35; __SlotChannel[8] = Slot3.DP_39; __SlotChannel[9] = Slot3.DP_43; __SlotChannel[10] = Slot3.DP_47; }
	}
	__Pin { __Name = B06_DIG; __XCoord = (0,0); __Shape = 0; __PinType = PinType_DP_Digital; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot13.DP_32; __SlotChannel[2] = Slot13.DP_36; __SlotChannel[3] = Slot13.DP_40; __SlotChannel[4] = Slot13.DP_44; __SlotChannel[5] = Slot13.DP_48; __SlotChannel[6] = Slot3.DP_32; __SlotChannel[7] = Slot3.DP_36; __SlotChannel[8] = Slot3.DP_40; __SlotChannel[9] = Slot3.DP_44; __SlotChannel[10] = Slot3.DP_48; }
	}
	__Pin { __Name = B07_DIG; __XCoord = (0,0); __Shape = 0; __PinType = PinType_DP_Digital; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot13.DP_33; __SlotChannel[2] = Slot13.DP_37; __SlotChannel[3] = Slot13.DP_41; __SlotChannel[4] = Slot13.DP_45; __SlotChannel[5] = Slot13.DP_49; __SlotChannel[6] = Slot3.DP_33; __SlotChannel[7] = Slot3.DP_37; __SlotChannel[8] = Slot3.DP_41; __SlotChannel[9] = Slot3.DP_45; __SlotChannel[10] = Slot3.DP_49; }
	}
	__Pin { __Name = B04_DC; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B05_DC; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B06_DC; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B07_DC; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = P08; __XCoord = (0,0); __Shape = 0; __PinType = PinType_AT_Digital; 
		__Connection[0] { __Instrument { "AT1x" }; __SlotChannel[1] = Slot16.AT_53; __SlotChannel[2] = Slot16.AT_55; __SlotChannel[3] = Slot16.AT_57; __SlotChannel[4] = Slot16.AT_59; __SlotChannel[5] = Slot16.AT_35; __SlotChannel[6] = Slot1.AT_53; __SlotChannel[7] = Slot1.AT_55; __SlotChannel[8] = Slot1.AT_57; __SlotChannel[9] = Slot1.AT_59; __SlotChannel[10] = Slot1.AT_35; }
	}
	__Pin { __Name = P09; __XCoord = (0,0); __Shape = 0; __PinType = PinType_AT_Digital; 
		__Connection[0] { __Instrument { "AT1x" }; __SlotChannel[1] = Slot16.AT_54; __SlotChannel[2] = Slot16.AT_56; __SlotChannel[3] = Slot16.AT_58; __SlotChannel[4] = Slot16.AT_60; __SlotChannel[5] = Slot16.AT_36; __SlotChannel[6] = Slot1.AT_54; __SlotChannel[7] = Slot1.AT_56; __SlotChannel[8] = Slot1.AT_58; __SlotChannel[9] = Slot1.AT_60; __SlotChannel[10] = Slot1.AT_36; }
	}
	__Pin { __Name = P08_DIG; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDIGITAL" }; __SlotChannel[1] = Slot16.AT_53_DIGITAL; __SlotChannel[2] = Slot16.AT_55_DIGITAL; __SlotChannel[3] = Slot16.AT_57_DIGITAL; __SlotChannel[4] = Slot16.AT_59_DIGITAL; __SlotChannel[5] = Slot16.AT_35_DIGITAL; __SlotChannel[6] = Slot1.AT_53_DIGITAL; __SlotChannel[7] = Slot1.AT_55_DIGITAL; __SlotChannel[8] = Slot1.AT_57_DIGITAL; __SlotChannel[9] = Slot1.AT_59_DIGITAL; __SlotChannel[10] = Slot1.AT_35_DIGITAL; }
	}
	__Pin { __Name = P09_DIG; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDIGITAL" }; __SlotChannel[1] = Slot16.AT_54_DIGITAL; __SlotChannel[2] = Slot16.AT_56_DIGITAL; __SlotChannel[3] = Slot16.AT_58_DIGITAL; __SlotChannel[4] = Slot16.AT_60_DIGITAL; __SlotChannel[5] = Slot16.AT_36_DIGITAL; __SlotChannel[6] = Slot1.AT_54_DIGITAL; __SlotChannel[7] = Slot1.AT_56_DIGITAL; __SlotChannel[8] = Slot1.AT_58_DIGITAL; __SlotChannel[9] = Slot1.AT_60_DIGITAL; __SlotChannel[10] = Slot1.AT_36_DIGITAL; }
	}
	__Pin { __Name = P08_DC; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDC" }; __SlotChannel[1] = Slot16.AT_53_DC; __SlotChannel[2] = Slot16.AT_55_DC; __SlotChannel[3] = Slot16.AT_57_DC; __SlotChannel[4] = Slot16.AT_59_DC; __SlotChannel[5] = Slot16.AT_35_DC; __SlotChannel[6] = Slot1.AT_53_DC; __SlotChannel[7] = Slot1.AT_55_DC; __SlotChannel[8] = Slot1.AT_57_DC; __SlotChannel[9] = Slot1.AT_59_DC; __SlotChannel[10] = Slot1.AT_35_DC; }
	}
	__Pin { __Name = P09_DC; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDC" }; __SlotChannel[1] = Slot16.AT_54_DC; __SlotChannel[2] = Slot16.AT_56_DC; __SlotChannel[3] = Slot16.AT_58_DC; __SlotChannel[4] = Slot16.AT_60_DC; __SlotChannel[5] = Slot16.AT_36_DC; __SlotChannel[6] = Slot1.AT_54_DC; __SlotChannel[7] = Slot1.AT_56_DC; __SlotChannel[8] = Slot1.AT_58_DC; __SlotChannel[9] = Slot1.AT_60_DC; __SlotChannel[10] = Slot1.AT_36_DC; }
	}
	__Pin { __Name = B08; __XCoord = (0,0); __Shape = 0; __PinType = PinType_DP_Digital; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot13.DP_60; __SlotChannel[2] = Slot13.DP_62; __SlotChannel[3] = Slot13.DP_64; __SlotChannel[4] = Slot13.DP_66; __SlotChannel[5] = Slot13.DP_68; __SlotChannel[6] = Slot3.DP_60; __SlotChannel[7] = Slot3.DP_62; __SlotChannel[8] = Slot3.DP_64; __SlotChannel[9] = Slot3.DP_66; __SlotChannel[10] = Slot3.DP_68; }
	}
	__Pin { __Name = B09; __XCoord = (0,0); __Shape = 0; __PinType = PinType_DP_Digital; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot13.DP_61; __SlotChannel[2] = Slot13.DP_63; __SlotChannel[3] = Slot13.DP_65; __SlotChannel[4] = Slot13.DP_67; __SlotChannel[5] = Slot13.DP_69; __SlotChannel[6] = Slot3.DP_61; __SlotChannel[7] = Slot3.DP_63; __SlotChannel[8] = Slot3.DP_65; __SlotChannel[9] = Slot3.DP_67; __SlotChannel[10] = Slot3.DP_69; }
	}
	__Pin { __Name = B08_DIG; __XCoord = (0,0); __Shape = 0; __PinType = PinType_DP_Digital; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot13.DP_50; __SlotChannel[2] = Slot13.DP_52; __SlotChannel[3] = Slot13.DP_54; __SlotChannel[4] = Slot13.DP_56; __SlotChannel[5] = Slot13.DP_58; __SlotChannel[6] = Slot3.DP_50; __SlotChannel[7] = Slot3.DP_52; __SlotChannel[8] = Slot3.DP_54; __SlotChannel[9] = Slot3.DP_56; __SlotChannel[10] = Slot3.DP_58; }
	}
	__Pin { __Name = B09_DIG; __XCoord = (0,0); __Shape = 0; __PinType = PinType_DP_Digital; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot13.DP_51; __SlotChannel[2] = Slot13.DP_53; __SlotChannel[3] = Slot13.DP_55; __SlotChannel[4] = Slot13.DP_57; __SlotChannel[5] = Slot13.DP_59; __SlotChannel[6] = Slot3.DP_51; __SlotChannel[7] = Slot3.DP_53; __SlotChannel[8] = Slot3.DP_55; __SlotChannel[9] = Slot3.DP_57; __SlotChannel[10] = Slot3.DP_59; }
	}
	__Pin { __Name = B08_DC; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B09_DC; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = P10; __XCoord = (0,0); __Shape = 0; __PinType = PinType_AT_Digital; 
		__Connection[0] { __Instrument { "AT1x" }; __SlotChannel[1] = Slot16.AT_61; __SlotChannel[2] = Slot16.AT_63; __SlotChannel[3] = Slot16.AT_39; __SlotChannel[4] = Slot16.AT_43; __SlotChannel[5] = Slot16.AT_47; __SlotChannel[6] = Slot1.AT_61; __SlotChannel[7] = Slot1.AT_63; __SlotChannel[8] = Slot1.AT_39; __SlotChannel[9] = Slot1.AT_43; __SlotChannel[10] = Slot1.AT_47; }
	}
	__Pin { __Name = P11; __XCoord = (0,0); __Shape = 0; __PinType = PinType_AT_Digital; 
		__Connection[0] { __Instrument { "AT1x" }; __SlotChannel[1] = Slot16.AT_62; __SlotChannel[2] = Slot16.AT_64; __SlotChannel[3] = Slot16.AT_40; __SlotChannel[4] = Slot16.AT_44; __SlotChannel[5] = Slot16.AT_48; __SlotChannel[6] = Slot1.AT_62; __SlotChannel[7] = Slot1.AT_64; __SlotChannel[8] = Slot1.AT_40; __SlotChannel[9] = Slot1.AT_44; __SlotChannel[10] = Slot1.AT_48; }
	}
	__Pin { __Name = P10_DIG; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDIGITAL" }; __SlotChannel[1] = Slot16.AT_61_DIGITAL; __SlotChannel[2] = Slot16.AT_63_DIGITAL; __SlotChannel[3] = Slot16.AT_39_DIGITAL; __SlotChannel[4] = Slot16.AT_43_DIGITAL; __SlotChannel[5] = Slot16.AT_47_DIGITAL; __SlotChannel[6] = Slot1.AT_61_DIGITAL; __SlotChannel[7] = Slot1.AT_63_DIGITAL; __SlotChannel[8] = Slot1.AT_39_DIGITAL; __SlotChannel[9] = Slot1.AT_43_DIGITAL; __SlotChannel[10] = Slot1.AT_47_DIGITAL; }
	}
	__Pin { __Name = P11_DIG; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDIGITAL" }; __SlotChannel[1] = Slot16.AT_62_DIGITAL; __SlotChannel[2] = Slot16.AT_64_DIGITAL; __SlotChannel[3] = Slot16.AT_40_DIGITAL; __SlotChannel[4] = Slot16.AT_44_DIGITAL; __SlotChannel[5] = Slot16.AT_48_DIGITAL; __SlotChannel[6] = Slot1.AT_62_DIGITAL; __SlotChannel[7] = Slot1.AT_64_DIGITAL; __SlotChannel[8] = Slot1.AT_40_DIGITAL; __SlotChannel[9] = Slot1.AT_44_DIGITAL; __SlotChannel[10] = Slot1.AT_48_DIGITAL; }
	}
	__Pin { __Name = P10_DC; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDC" }; __SlotChannel[1] = Slot16.AT_61_DC; __SlotChannel[2] = Slot16.AT_63_DC; __SlotChannel[3] = Slot16.AT_39_DC; __SlotChannel[4] = Slot16.AT_43_DC; __SlotChannel[5] = Slot16.AT_47_DC; __SlotChannel[6] = Slot1.AT_61_DC; __SlotChannel[7] = Slot1.AT_63_DC; __SlotChannel[8] = Slot1.AT_39_DC; __SlotChannel[9] = Slot1.AT_43_DC; __SlotChannel[10] = Slot1.AT_47_DC; }
	}
	__Pin { __Name = P11_DC; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Instrument { "AT1xDC" }; __SlotChannel[1] = Slot16.AT_62_DC; __SlotChannel[2] = Slot16.AT_64_DC; __SlotChannel[3] = Slot16.AT_40_DC; __SlotChannel[4] = Slot16.AT_44_DC; __SlotChannel[5] = Slot16.AT_48_DC; __SlotChannel[6] = Slot1.AT_62_DC; __SlotChannel[7] = Slot1.AT_64_DC; __SlotChannel[8] = Slot1.AT_40_DC; __SlotChannel[9] = Slot1.AT_44_DC; __SlotChannel[10] = Slot1.AT_48_DC; }
	}
	__Pin { __Name = B10; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B11; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B10_DIG; __XCoord = (0,0); __Shape = 0; __PinType = PinType_DP_Digital; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot13.DP_70; __SlotChannel[2] = Slot13.DP_72; __SlotChannel[3] = Slot13.DP_74; __SlotChannel[4] = Slot13.DP_76; __SlotChannel[5] = Slot13.DP_78; __SlotChannel[6] = Slot3.DP_70; __SlotChannel[7] = Slot3.DP_72; __SlotChannel[8] = Slot3.DP_74; __SlotChannel[9] = Slot3.DP_76; __SlotChannel[10] = Slot3.DP_78; }
	}
	__Pin { __Name = B11_DIG; __XCoord = (0,0); __Shape = 0; __PinType = PinType_DP_Digital; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot13.DP_71; __SlotChannel[2] = Slot13.DP_73; __SlotChannel[3] = Slot13.DP_75; __SlotChannel[4] = Slot13.DP_77; __SlotChannel[5] = Slot13.DP_79; __SlotChannel[6] = Slot3.DP_71; __SlotChannel[7] = Slot3.DP_73; __SlotChannel[8] = Slot3.DP_75; __SlotChannel[9] = Slot3.DP_77; __SlotChannel[10] = Slot3.DP_79; }
	}
	__Pin { __Name = B10_DC; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B11_DC; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = P_TREF; __XCoord = (0,0); __Shape = 0; __PinType = NullPinType; 
		__Connection[0] { }
	}
	__Pin { __Name = B_TREF; __XCoord = (0,0); __Shape = 0; __PinType = PinType_DP_Digital; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot13.DP_80; __SlotChannel[2] = Slot13.DP_80; __SlotChannel[3] = Slot13.DP_80; __SlotChannel[4] = Slot13.DP_80; __SlotChannel[5] = Slot13.DP_80; __SlotChannel[6] = Slot3.DP_80; __SlotChannel[7] = Slot3.DP_80; __SlotChannel[8] = Slot3.DP_80; __SlotChannel[9] = Slot3.DP_80; __SlotChannel[10] = Slot3.DP_80; }
	}
	__Pin { __Name = TrigOut1; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = @SYSTRIGOUT_1; }
	}
	__Pin { __Name = TrigIn1; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGIN" }; __SlotChannel[1] = @SYSTRIGIN_1; }
	}
	__MaxSite = 10;
	__SlotChannelCal Slot16.AT_1 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_2 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_3 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_4 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_5 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_6 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_7 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_8 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_9 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_10 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_11 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_12 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_13 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_14 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_15 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_16 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_17 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_18 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_19 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_20 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_21 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_22 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_23 = __Expression { __String = "20ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_24 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_25 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_26 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_27 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_28 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_29 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_30 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_31 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_32 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_33 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_34 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_35 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_36 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_37 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_38 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_39 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_40 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_41 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_42 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_43 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_44 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_45 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_46 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_47 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_48 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_49 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_50 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_51 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_52 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_53 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_54 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_55 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_56 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_57 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_58 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_59 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_60 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_61 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_62 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_63 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot16.AT_64 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_1 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_2 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_3 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_4 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_5 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_6 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_7 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_8 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_9 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_10 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_11 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_12 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_13 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_14 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_15 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_16 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_17 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_18 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_19 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_20 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_21 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_22 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_23 = __Expression { __String = "20ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_24 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_25 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_26 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_27 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_28 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_29 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_30 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_31 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_32 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_33 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_34 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_35 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_36 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_37 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_38 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_39 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_40 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_41 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_42 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_43 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_44 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_45 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_46 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_47 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_48 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_49 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_50 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_51 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_52 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_53 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_54 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_55 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_56 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_57 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_58 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_59 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_60 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_61 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_62 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_63 = __Expression { __String = "15ns"; __Type = s; }
	__SlotChannelCal Slot1.AT_64 = __Expression { __String = "15ns"; __Type = s; }
	__SyncToConfig = __True;
}

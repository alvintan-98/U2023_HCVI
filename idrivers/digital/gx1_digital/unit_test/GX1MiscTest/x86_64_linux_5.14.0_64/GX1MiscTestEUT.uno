Unison:U1.0:S4.1;

__PinType digital_pt {
  __Type = DigitalPin;
}

__AdapterBoard my_bd {
	__Pin { __Name = pin1; __XCoord = (0,0); __Shape = 16; __PinType = digital_pt; 
		__Connection[0] { __Instrument { "GX1,GX1_SPEARLET" }; __SlotChannel[1] = Slot4.DP_0; __SlotChannel[2] = Slot4.DP_4; __SlotChannel[3] = Slot4.DP_8; }
	}
	__Pin { __Name = pin2; __XCoord = (100,0); __Shape = 16; __PinType = digital_pt; 
		__Connection[0] { __Instrument { "GX1,GX1_SPEARLET" }; __SlotChannel[1] = Slot4.DP_1; __SlotChannel[2] = Slot4.DP_5; __SlotChannel[3] = Slot4.DP_9; }
	}
	__Pin { __Name = pin3; __XCoord = (200,0); __Shape = 16; __PinType = digital_pt; 
		__Connection[0] { __Instrument { "GX1,GX1_SPEARLET" }; __SlotChannel[1] = Slot4.DP_2; __SlotChannel[2] = Slot4.DP_6; __SlotChannel[3] = Slot4.DP_10; }
	}
	__Pin { __Name = pin4; __XCoord = (300,0); __Shape = 16; __PinType = digital_pt; 
		__Connection[0] { __Instrument { "GX1,GX1_SPEARLET" }; __SlotChannel[1] = Slot4.DP_3; __SlotChannel[2] = Slot4.DP_7; __SlotChannel[3] = Slot4.DP_11; }
	}
	__Pin { __Name = pin5; __XCoord = (0,0); __Shape = 16; __PinType = digital_pt; 
		__Connection[0] { __Instrument { "GX1,GX1_SPEARLET" }; __SlotChannel[1] = Slot4.DP_64; __SlotChannel[2] = Slot4.DP_66; __SlotChannel[3] = Slot4.DP_126; }
	}
	__Pin { __Name = pin6; __XCoord = (100,0); __Shape = 16; __PinType = digital_pt; 
		__Connection[0] { __Instrument { "GX1,GX1_SPEARLET" }; __SlotChannel[1] = Slot4.DP_65; __SlotChannel[2] = Slot4.DP_67; __SlotChannel[3] = Slot4.DP_127; }
	}
	__Pin { __Name = pin7; __XCoord = (200,0); __Shape = 16; __PinType = digital_pt; 
		__Connection[0] { __Instrument { "GX1,GX1_SPEARLET" }; __SlotChannel[1] = Slot4.DP_128; __SlotChannel[2] = Slot4.DP_130; __SlotChannel[3] = Slot4.DP_190; }
	}
	__Pin { __Name = pin8; __XCoord = (300,0); __Shape = 16; __PinType = digital_pt; 
		__Connection[0] { __Instrument { "GX1,GX1_SPEARLET" }; __SlotChannel[1] = Slot4.DP_129; __SlotChannel[2] = Slot4.DP_131; __SlotChannel[3] = Slot4.DP_191; }
	}
	__Pin { __Name = pin9; __XCoord = (300,0); __Shape = 16; __PinType = digital_pt; 
		__Connection[0] { __Instrument { "GX1,GX1_SPEARLET" }; __SlotChannel[1] = Slot5.DP_0; __SlotChannel[2] = Slot5.DP_64; __SlotChannel[3] = Slot5.DP_128; }
	}
	__Pin { __Name = pin10; __XCoord = (300,0); __Shape = 16; __PinType = digital_pt; 
		__Connection[0] { __Instrument { "GX1,GX1_SPEARLET" }; __SlotChannel[1] = Slot6.DP_0; __SlotChannel[2] = Slot6.DP_64; __SlotChannel[3] = Slot6.DP_128; }
	}
	__Pin { __Name = pin11; __XCoord = (300,0); __Shape = 16; __PinType = digital_pt; 
		__Connection[0] { __Instrument { "GX1,GX1_SPEARLET" }; __SlotChannel[1] = Slot7.DP_0; __SlotChannel[2] = Slot7.DP_64; __SlotChannel[3] = Slot7.DP_128; }
	}
	__Pin { __Name = pin12; __XCoord = (300,0); __Shape = 16; __PinType = digital_pt; 
		__Connection[0] { __Instrument { "GX1,GX1_SPEARLET" }; __SlotChannel[1] = Slot8.DP_0; __SlotChannel[2] = Slot8.DP_64; __SlotChannel[3] = Slot8.DP_128; }
	}
	__MaxSite = 3;
}

__Levels lvl {
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Title = lv_norm;
    	__Group = __Expression { __String = "pinGroup1"; }
    	Vih = __Expression { __String = "2.2V"; }
    	Vil = __Expression { __String = "0.8V"; }
    	Voh = __Expression { __String = "1.7V"; }
    	Vol = __Expression { __String = "0.2V"; }
    	Vref = __Expression { __String = "1.5V"; }
    }
}

__Levels lvl_digit_delay_100ms {
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Title = lv_norm;
    	__Group = __Expression { __String = "pinGroup1"; }
    	Vil = __Expression { __String = "0.1V"; }
    	Vih = __Expression { __String = "3V"; }
    	Delay = __Expression { __String = "100ms"; }
    }
}

__Levels lvl_digit_delay_zero {
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Title = lv_norm;
    	__Group = __Expression { __String = "pinGroup1"; }
    	Vil = __Expression { __String = "0.1V"; }
    	Vih = __Expression { __String = "3V"; }
    }
}
__Levels lvl_01seg {
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Title = lv_norm;
    	__Group = __Expression { __String = "pinGroup1seg"; }
    	Vih = __Expression { __String = "2.2V"; }
    	Vil = __Expression { __String = "0.8V"; }
    	Voh = __Expression { __String = "1.7V"; }
    	Vol = __Expression { __String = "0.2V"; }
    	Vref = __Expression { __String = "1.0V"; }
    }
}
__Levels lvl_03seg {
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Title = lv_norm;
    	__Group = __Expression { __String = "pinGroup3seg"; }
    	Vih = __Expression { __String = "2.2V"; }
    	Vil = __Expression { __String = "0.8V"; }
    	Voh = __Expression { __String = "1.7V"; }
    	Vol = __Expression { __String = "0.2V"; }
    	Vref = __Expression { __String = "1.0V"; }
    }
}
__Levels lvl_15seg {
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Title = lv_norm;
    	__Group = __Expression { __String = "pinGroup15seg"; }
    	Vih = __Expression { __String = "2.2V"; }
    	Vil = __Expression { __String = "0.8V"; }
    	Voh = __Expression { __String = "1.7V"; }
    	Vol = __Expression { __String = "0.2V"; }
    	Vref = __Expression { __String = "1.0V"; }
    }
}
__PinGroup pinGroup1
{
  __Group = __Expression { __String = "pin1+pin2+pin3+pin4"; }
}
__PinGroup pinGroup1seg
{
  __Group = __Expression { __String = "pin1+pin2+pin3"; }
}
__PinGroup pinGroup3seg
{
  __Group = __Expression { __String = "pin1+pin5+pin7"; }
}
__PinGroup pinGroup15seg
{
  __Group = __Expression { __String = "pin1+pin5+pin7+pin8+pin9+pin10+pin11+pin12"; }
}
__TestProg my_test {
  __ParamCheck = 1;
  __AdapterBoard = my_bd;
}

Unison:U1.0:S4.1;

__PinType PinTypeVI_A {
  __Type = VIPin;
    Min {
        PinVoltage = __Expression { __String = "-10.0V"; }
    }
    Max {
        PinVoltage = __Expression { __String = "-3.0V"; }
    }
}
__PinType PinTypeVI_B {
  __Type = VIPin;
    Min {
        PinVoltage = __Expression { __String = "13.0V"; }
    }
    Max {
        PinVoltage = __Expression { __String = "25.0V"; }
    }
}

__AdapterBoard my_bd {
	__Pin { __Name = pin1; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI_A; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot4.VI_1; __SlotChannel[2] = Slot4.VI_5; __SlotChannel[3] = Slot4.VI_9; }
	}
	__Pin { __Name = pin2; __XCoord = (100,0); __Shape = 16; __PinType = PinTypeVI_A; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot4.VI_2; __SlotChannel[2] = Slot4.VI_6; __SlotChannel[3] = Slot4.VI_10; }
	}
	__Pin { __Name = pin3; __XCoord = (200,0); __Shape = 16; __PinType = PinTypeVI_A; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot4.VI_3; __SlotChannel[2] = Slot4.VI_7; __SlotChannel[3] = Slot4.VI_11; }
	}
	__Pin { __Name = pin4; __XCoord = (300,0); __Shape = 16; __PinType = PinTypeVI_A; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot4.VI_4; __SlotChannel[2] = Slot4.VI_8; __SlotChannel[3] = Slot4.VI_12; }
	}
	__Pin { __Name = pin5; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeVI_B; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot7.VI_87; __SlotChannel[2] = Slot7.VI_89; __SlotChannel[3] = Slot7.VI_91; }
	}
	__Pin { __Name = pin6; __XCoord = (100,0); __Shape = 16; __PinType = PinTypeVI_B; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot7.VI_88; __SlotChannel[2] = Slot7.VI_90; __SlotChannel[3] = Slot7.VI_92; }
	}
	__Pin { __Name = pin7; __XCoord = (200,0); __Shape = 16; __PinType = PinTypeVI_A; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot4.VI_185; __SlotChannel[2] = Slot4.VI_187; __SlotChannel[3] = Slot4.VI_189; }
	}
	__Pin { __Name = pin8; __XCoord = (300,0); __Shape = 16; __PinType = PinTypeVI_A; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot4.VI_186; __SlotChannel[2] = Slot4.VI_188; __SlotChannel[3] = Slot4.VI_190; }
	}
	__Pin { __Name = pin9; __XCoord = (300,0); __Shape = 16; __PinType = PinTypeVI_A; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot4.VI_266; __SlotChannel[2] = Slot4.VI_268; __SlotChannel[3] = Slot4.VI_270; }
	}
	__Pin { __Name = pin10; __XCoord = (300,0); __Shape = 16; __PinType = PinTypeVI_A; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot4.VI_267; __SlotChannel[2] = Slot4.VI_269; __SlotChannel[3] = Slot4.VI_271; }
	}
	__Pin { __Name = pin11; __XCoord = (300,0); __Shape = 16; __PinType = PinTypeVI_A; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot5.VI_1; __SlotChannel[2] = Slot6.VI_320; __SlotChannel[3] = Slot6.VI_305; }
	}
	__Pin { __Name = pin12; __XCoord = (300,0); __Shape = 16; __PinType = PinTypeVI_A; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = Slot6.VI_1; __SlotChannel[2] = Slot5.VI_190; __SlotChannel[3] = Slot8.VI_201; }
	}
	__MaxSite = 3;
}

__Levels lvl {
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Title = lv_norm;
    	__Group = __Expression { __String = "pinGroup1"; }
    	Voh = __Expression { __String = "1.7V"; }
    	Vol = __Expression { __String = "0.2V"; }
    	Ioh = __Expression { __String = "-1.8mA"; }
    	Iol = __Expression { __String = "1.3mA"; }
    	Vref = __Expression { __String = "1.5V"; }
    }
}

__Levels lvl_digit_delay_100ms {
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Title = lv_norm;
    	__Group = __Expression { __String = "pinGroup1"; }
    	Voh = __Expression { __String = "0.1V"; }
    	Vol = __Expression { __String = "3V"; }
    	Delay = __Expression { __String = "100ms"; }
    }
}

__Levels lvl_digit_delay_zero {
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Title = lv_norm;
    	__Group = __Expression { __String = "pinGroup1"; }
    	Voh = __Expression { __String = "0.1V"; }
    	Vol = __Expression { __String = "3V"; }
    }
}
__Levels lvl_01seg {
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Title = lv_norm;
    	__Group = __Expression { __String = "pinGroup1seg"; }
    	Voh = __Expression { __String = "1.7V"; }
    	Vol = __Expression { __String = "0.2V"; }
        /* TODO: put back this line and remove the next line when FW supports power consumption */
        /*Ioh = __Expression { __String = "-2.2mA"; }*/
    	Ioh = __Expression { __String = "-2.0mA"; }
    	Iol = __Expression { __String = "0.8mA"; }
    	Vref = __Expression { __String = "1.0V"; }
    }
}
__Levels lvl_03seg {
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Title = lv_norm;
    	__Group = __Expression { __String = "pinGroup3seg"; }
    	Voh = __Expression { __String = "1.7V"; }
    	Vol = __Expression { __String = "0.2V"; }
        /* TODO: put back this line and remove the next line when FW supports power consumption */
    	/*Ioh = __Expression { __String = "-2.2mA"; }*/
    	Ioh = __Expression { __String = "-2.0mA"; }
    	Iol = __Expression { __String = "0.8mA"; }
    	Vref = __Expression { __String = "1.0V"; }
    }
}
__Levels lvl_15seg {
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Title = lv_norm;
    	__Group = __Expression { __String = "pinGroup15seg"; }
    	Voh = __Expression { __String = "1.7V"; }
    	Vol = __Expression { __String = "0.2V"; }
        /* TODO: put back this line and remove the next line when FW supports power consumption */
    	/*Ioh = __Expression { __String = "-2.2mA"; }*/
    	Ioh = __Expression { __String = "-2.0mA"; }
    	Iol = __Expression { __String = "0.8mA"; }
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
__PinGroup pinGroupTypeA
{
  __Group = __Expression { __String = "pin1+pin2+pin3+pin4+pin7+pin8+pin9+pin10+pin11+pin12"; }
}
__PinGroup pinGroupTypeB
{
  __Group = __Expression { __String = "pin5+pin6"; }
}
__PinGroup pinGroupAllPins
{
  __Group = __Expression { __String = "pinGroupTypeA+pinGroupTypeB"; }
}

__TestProg my_test {
  __ParamCheck = 1;
  __AdapterBoard = my_bd;
}

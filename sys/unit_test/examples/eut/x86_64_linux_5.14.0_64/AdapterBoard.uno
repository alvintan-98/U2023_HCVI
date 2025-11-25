Unison:U1.0:S3.5; /* 5.7 */

__PinType BID 
{
    __Type = DigitalPin;
    __Direction = Bidirect;
    __Mux = __False;
    Min {
        Vil = __Expression { __String = "-1V"; }
        Vih = __Expression { __String = "VIL+300mV"; }
    }
    Max {
        Vil = __Expression { __String = "VIH-300mV"; }
        Vih = __Expression { __String = "Vsupply+1V"; }
    }
}
__PinType Cbit 
{
    __Type = CBitPin;
}
__PinType Ground 
{
    __Type = VIPin;
}
__PinType IN 
{
    __Type = DigitalPin;
    __Direction = Input;
    __Mux = __False;
    Min {
        Vil = __Expression { __String = "-1V"; }
        Vih = __Expression { __String = "VIL+300mV"; }
    }
    Max {
        Vil = __Expression { __String = "VIH-300mV"; }
        Vih = __Expression { __String = "Vsupply+1V"; }
    }
}
__PinType OUT 
{
    __Type = DigitalPin;
    __Direction = Output;
    __Mux = __False;
}
__PinType PS 
{
    __Type = VIPin;
    Min {
        PowerSupply = __Expression { __String = "0V"; }
    }
    Max {
        PowerSupply = __Expression { __String = "8V"; }
        LoadCapacitance = __Expression { __String = "10uF"; }
    }
}
__PinType PS_HCOVI {
    __Type = VIPin;
    Min {
        PowerSupply = __Expression { __String = "0V"; }
    }
    Max {
        PowerSupply = __Expression { __String = "8V"; }
        LoadCapacitance = __Expression { __String = "47uF"; }
    }
    __SetupSelection = __Expression { __String = "PS_HCOVI.Select.NewSafe.e4"; }
    __SupplyType = __Expression { __String = "PowerType:HCOVI"; }
    __Setup NewSafe {
        __IntegratorTimeConstant = __Expression { __String = "150uS"; }
        __Gain = __Expression { __String = "3"; }
    }
}
__PinType PS_HCOVI_MX20c {
    __Type = VIPin;
    Min {
        PowerSupply = __Expression { __String = "0V"; }
    }
    Max {
        PowerSupply = __Expression { __String = "8V"; }
        LoadCapacitance = __Expression { __String = "47uF"; }
    }
    __SetupSelection = __Expression { __String = "PS_HCOVI.Select.NewSafe.e4"; }
    __SupplyType = __Expression { __String = "PowerType:HCOVI"; }
    __Setup NewSafe {
        __IntegratorTimeConstant = __Expression { __String = "500uS"; }
        __Gain = __Expression { __String = "2.5"; }
    }
}
__AdapterBoard Blank_Adapter_Board 
{
}
__AdapterBoard EX_parallel_OVI 
{
	__Comment = "C8086 adapter board for FX1 with OVI as power supplies. This is a hand-wired LTX adapter board jig, 
        designed to test the devices on a native Fusion-EX tester, in parallel, with OVI power supply resources.";
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_2; __SlotChannel[2] = Slot20.DP_2; __SlotChannel[3] = Slot50.DP_2; __SlotChannel[4] = Slot82.DP_2; __SlotChannel[5] = Slot114.DP_2; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_4; __SlotChannel[2] = Slot20.DP_4; __SlotChannel[3] = Slot50.DP_4; __SlotChannel[4] = Slot82.DP_4; __SlotChannel[5] = Slot114.DP_4; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_6; __SlotChannel[2] = Slot20.DP_6; __SlotChannel[3] = Slot50.DP_6; __SlotChannel[4] = Slot82.DP_6; __SlotChannel[5] = Slot114.DP_6; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; __SlotChannel[2] = Slot20.DP_8; __SlotChannel[3] = Slot50.DP_8; __SlotChannel[4] = Slot82.DP_8; __SlotChannel[5] = Slot114.DP_8; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_10; __SlotChannel[2] = Slot20.DP_10; __SlotChannel[3] = Slot50.DP_10; __SlotChannel[4] = Slot82.DP_10; __SlotChannel[5] = Slot114.DP_10; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_12; __SlotChannel[2] = Slot20.DP_12; __SlotChannel[3] = Slot50.DP_12; __SlotChannel[4] = Slot82.DP_12; __SlotChannel[5] = Slot114.DP_12; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_14; __SlotChannel[2] = Slot20.DP_14; __SlotChannel[3] = Slot50.DP_14; __SlotChannel[4] = Slot82.DP_14; __SlotChannel[5] = Slot114.DP_14; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_13; __SlotChannel[2] = Slot20.DP_13; __SlotChannel[3] = Slot50.DP_13; __SlotChannel[4] = Slot82.DP_13; __SlotChannel[5] = Slot114.DP_13; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_15; __SlotChannel[2] = Slot20.DP_15; __SlotChannel[3] = Slot50.DP_15; __SlotChannel[4] = Slot82.DP_15; __SlotChannel[5] = Slot114.DP_15; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; __SlotChannel[2] = Slot14.DP_8; __SlotChannel[3] = Slot48.DP_8; __SlotChannel[4] = Slot80.DP_8; __SlotChannel[5] = Slot112.DP_8; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_10; __SlotChannel[2] = Slot14.DP_10; __SlotChannel[3] = Slot48.DP_10; __SlotChannel[4] = Slot80.DP_10; __SlotChannel[5] = Slot112.DP_10; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_12; __SlotChannel[2] = Slot14.DP_12; __SlotChannel[3] = Slot48.DP_12; __SlotChannel[4] = Slot80.DP_12; __SlotChannel[5] = Slot112.DP_12; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_14; __SlotChannel[2] = Slot14.DP_14; __SlotChannel[3] = Slot48.DP_14; __SlotChannel[4] = Slot80.DP_14; __SlotChannel[5] = Slot112.DP_14; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_7; __SlotChannel[2] = Slot14.DP_7; __SlotChannel[3] = Slot48.DP_7; __SlotChannel[4] = Slot80.DP_7; __SlotChannel[5] = Slot112.DP_7; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_9; __SlotChannel[2] = Slot14.DP_9; __SlotChannel[3] = Slot48.DP_9; __SlotChannel[4] = Slot80.DP_9; __SlotChannel[5] = Slot112.DP_9; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_11; __SlotChannel[2] = Slot14.DP_11; __SlotChannel[3] = Slot48.DP_11; __SlotChannel[4] = Slot80.DP_11; __SlotChannel[5] = Slot112.DP_11; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_13; __SlotChannel[2] = Slot14.DP_13; __SlotChannel[3] = Slot48.DP_13; __SlotChannel[4] = Slot80.DP_13; __SlotChannel[5] = Slot112.DP_13; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_15; __SlotChannel[2] = Slot14.DP_15; __SlotChannel[3] = Slot48.DP_15; __SlotChannel[4] = Slot80.DP_15; __SlotChannel[5] = Slot112.DP_15; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; __SlotChannel[2] = GND; __SlotChannel[3] = GND; __SlotChannel[4] = GND; __SlotChannel[5] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; __SlotChannel[2] = Slot14.DP_2; __SlotChannel[3] = Slot48.DP_2; __SlotChannel[4] = Slot80.DP_2; __SlotChannel[5] = Slot112.DP_2; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_6; __SlotChannel[2] = Slot14.DP_6; __SlotChannel[3] = Slot48.DP_6; __SlotChannel[4] = Slot80.DP_6; __SlotChannel[5] = Slot112.DP_6; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; __SlotChannel[2] = Slot14.DP_4; __SlotChannel[3] = Slot48.DP_4; __SlotChannel[4] = Slot80.DP_4; __SlotChannel[5] = Slot112.DP_4; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; __SlotChannel[2] = Slot14.DP_5; __SlotChannel[3] = Slot48.DP_5; __SlotChannel[4] = Slot80.DP_5; __SlotChannel[5] = Slot112.DP_5; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; __SlotChannel[2] = Slot14.DP_3; __SlotChannel[3] = Slot48.DP_3; __SlotChannel[4] = Slot80.DP_3; __SlotChannel[5] = Slot112.DP_3; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; __SlotChannel[2] = Slot14.DP_1; __SlotChannel[3] = Slot48.DP_1; __SlotChannel[4] = Slot80.DP_1; __SlotChannel[5] = Slot112.DP_1; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_5; __SlotChannel[2] = Slot20.DP_5; __SlotChannel[3] = Slot50.DP_5; __SlotChannel[4] = Slot82.DP_5; __SlotChannel[5] = Slot114.DP_5; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_7; __SlotChannel[2] = Slot20.DP_7; __SlotChannel[3] = Slot50.DP_7; __SlotChannel[4] = Slot82.DP_7; __SlotChannel[5] = Slot114.DP_7; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_9; __SlotChannel[2] = Slot20.DP_9; __SlotChannel[3] = Slot50.DP_9; __SlotChannel[4] = Slot82.DP_9; __SlotChannel[5] = Slot114.DP_9; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_11; __SlotChannel[2] = Slot20.DP_11; __SlotChannel[3] = Slot50.DP_11; __SlotChannel[4] = Slot82.DP_11; __SlotChannel[5] = Slot114.DP_11; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_3; __SlotChannel[2] = Slot20.DP_3; __SlotChannel[3] = Slot50.DP_3; __SlotChannel[4] = Slot82.DP_3; __SlotChannel[5] = Slot114.DP_3; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_1; __SlotChannel[2] = Slot20.DP_1; __SlotChannel[3] = Slot50.DP_1; __SlotChannel[4] = Slot82.DP_1; __SlotChannel[5] = Slot114.DP_1; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; __SlotChannel[2] = Slot20.DP_0; __SlotChannel[3] = Slot50.DP_0; __SlotChannel[4] = Slot82.DP_0; __SlotChannel[5] = Slot114.DP_0; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_7; __SlotChannel[2] = Slot13.DP_7; __SlotChannel[3] = Slot47.DP_7; __SlotChannel[4] = Slot79.DP_7; __SlotChannel[5] = Slot111.DP_7; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_9; __SlotChannel[2] = Slot13.DP_9; __SlotChannel[3] = Slot47.DP_9; __SlotChannel[4] = Slot79.DP_9; __SlotChannel[5] = Slot111.DP_9; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_11; __SlotChannel[2] = Slot13.DP_11; __SlotChannel[3] = Slot47.DP_11; __SlotChannel[4] = Slot79.DP_11; __SlotChannel[5] = Slot111.DP_11; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_13; __SlotChannel[2] = Slot13.DP_13; __SlotChannel[3] = Slot47.DP_13; __SlotChannel[4] = Slot79.DP_13; __SlotChannel[5] = Slot111.DP_13; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_5; __SlotChannel[2] = Slot13.DP_5; __SlotChannel[3] = Slot47.DP_5; __SlotChannel[4] = Slot79.DP_5; __SlotChannel[5] = Slot111.DP_5; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_3; __SlotChannel[2] = Slot13.DP_3; __SlotChannel[3] = Slot47.DP_3; __SlotChannel[4] = Slot79.DP_3; __SlotChannel[5] = Slot111.DP_3; }}
	__Pin { __Name = VDD; __Ppid = "40"; __XCoord = (1440,0); __Shape = 16; __PinType = PS; __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot3.VI_1; __SlotChannel[2] = Slot3.VI_2; __SlotChannel[3] = Slot3.VI_3; __SlotChannel[4] = Slot3.VI_4; __SlotChannel[5] = Slot3.VI_5; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_0; __SlotChannel[2] = Slot15.DP_0; __SlotChannel[3] = Slot15.DP_0; __SlotChannel[4] = Slot15.DP_0; __SlotChannel[5] = Slot15.DP_0; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_1; __SlotChannel[2] = Slot15.DP_1; __SlotChannel[3] = Slot15.DP_1; __SlotChannel[4] = Slot15.DP_1; __SlotChannel[5] = Slot15.DP_1; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; __SlotChannel[2] = Slot15.DP_2; __SlotChannel[3] = Slot48.DP_0; __SlotChannel[4] = Slot79.DP_0; __SlotChannel[5] = Slot112.DP_0; }}
	__Pin { __Name = K1; __Comment = "Not connected to any hardware."; __XCoord = (1920,360); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_1; __SlotChannel[2] = CBIT_9; __SlotChannel[3] = CBIT_2; __SlotChannel[4] = CBIT_7; __SlotChannel[5] = CBIT_31; }}
	__Pin { __Name = K2; __Comment = "Not connected to any hardware."; __XCoord = (1920,600); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_3; __SlotChannel[2] = CBIT_11; __SlotChannel[3] = CBIT_4; __SlotChannel[4] = CBIT_8; __SlotChannel[5] = CBIT_30; }}
	__Pin { __Name = K3; __Comment = "Not connected to any hardware."; __XCoord = (1920,840); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_6; __SlotChannel[2] = CBIT_14; __SlotChannel[3] = CBIT_5; __SlotChannel[4] = CBIT_10; __SlotChannel[5] = CBIT_29; }}
	__Pin { __Name = K4; __Comment = "Not connected to any hardware."; __XCoord = (1920,1080); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_29; __SlotChannel[2] = CBIT_28; __SlotChannel[3] = CBIT_27; __SlotChannel[4] = CBIT_26; __SlotChannel[5] = CBIT_25; }}
	__Pin { __Name = K5; __Comment = "Not connected to any hardware."; __XCoord = (1920,1320); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_24; __SlotChannel[2] = CBIT_23; __SlotChannel[3] = CBIT_22; __SlotChannel[4] = CBIT_21; __SlotChannel[5] = CBIT_20; }}
	__Pin { __Name = K6; __Comment = "Not connected to any hardware."; __XCoord = (1920,1560); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_19; __SlotChannel[2] = CBIT_18; __SlotChannel[3] = CBIT_17; __SlotChannel[4] = CBIT_16; __SlotChannel[5] = CBIT_15; }}
	__Pin { __Ppid = "1"; __XCoord = (0,0); __Shape = 16; __Connection[0] { }}
	__Background {__Data = (7,1,457,820,544,525,21,3,2,0,510,77,0,0,0,0);}
	__Background {__String = "C8086 DIP";__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
	__MaxSite = 5;
}
__AdapterBoard EX_parallel_HCOVI 
{
	__Comment = "C8086 adapter board for FX1 with HCOVI as power supplies. This is a hand-wired LTX adapter board jig, 
        designed to test the devices on a native Fusion-EX tester, in parallel, with HCOVI power supply resources.";
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_2; __SlotChannel[2] = Slot20.DP_2; __SlotChannel[3] = Slot50.DP_2; __SlotChannel[4] = Slot82.DP_2; __SlotChannel[5] = Slot114.DP_2; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_4; __SlotChannel[2] = Slot20.DP_4; __SlotChannel[3] = Slot50.DP_4; __SlotChannel[4] = Slot82.DP_4; __SlotChannel[5] = Slot114.DP_4; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_6; __SlotChannel[2] = Slot20.DP_6; __SlotChannel[3] = Slot50.DP_6; __SlotChannel[4] = Slot82.DP_6; __SlotChannel[5] = Slot114.DP_6; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; __SlotChannel[2] = Slot20.DP_8; __SlotChannel[3] = Slot50.DP_8; __SlotChannel[4] = Slot82.DP_8; __SlotChannel[5] = Slot114.DP_8; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_10; __SlotChannel[2] = Slot20.DP_10; __SlotChannel[3] = Slot50.DP_10; __SlotChannel[4] = Slot82.DP_10; __SlotChannel[5] = Slot114.DP_10; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_12; __SlotChannel[2] = Slot20.DP_12; __SlotChannel[3] = Slot50.DP_12; __SlotChannel[4] = Slot82.DP_12; __SlotChannel[5] = Slot114.DP_12; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_14; __SlotChannel[2] = Slot20.DP_14; __SlotChannel[3] = Slot50.DP_14; __SlotChannel[4] = Slot82.DP_14; __SlotChannel[5] = Slot114.DP_14; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_13; __SlotChannel[2] = Slot20.DP_13; __SlotChannel[3] = Slot50.DP_13; __SlotChannel[4] = Slot82.DP_13; __SlotChannel[5] = Slot114.DP_13; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_15; __SlotChannel[2] = Slot20.DP_15; __SlotChannel[3] = Slot50.DP_15; __SlotChannel[4] = Slot82.DP_15; __SlotChannel[5] = Slot114.DP_15; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; __SlotChannel[2] = Slot14.DP_8; __SlotChannel[3] = Slot48.DP_8; __SlotChannel[4] = Slot80.DP_8; __SlotChannel[5] = Slot112.DP_8; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_10; __SlotChannel[2] = Slot14.DP_10; __SlotChannel[3] = Slot48.DP_10; __SlotChannel[4] = Slot80.DP_10; __SlotChannel[5] = Slot112.DP_10; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_12; __SlotChannel[2] = Slot14.DP_12; __SlotChannel[3] = Slot48.DP_12; __SlotChannel[4] = Slot80.DP_12; __SlotChannel[5] = Slot112.DP_12; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_14; __SlotChannel[2] = Slot14.DP_14; __SlotChannel[3] = Slot48.DP_14; __SlotChannel[4] = Slot80.DP_14; __SlotChannel[5] = Slot112.DP_14; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_7; __SlotChannel[2] = Slot14.DP_7; __SlotChannel[3] = Slot48.DP_7; __SlotChannel[4] = Slot80.DP_7; __SlotChannel[5] = Slot112.DP_7; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_9; __SlotChannel[2] = Slot14.DP_9; __SlotChannel[3] = Slot48.DP_9; __SlotChannel[4] = Slot80.DP_9; __SlotChannel[5] = Slot112.DP_9; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_11; __SlotChannel[2] = Slot14.DP_11; __SlotChannel[3] = Slot48.DP_11; __SlotChannel[4] = Slot80.DP_11; __SlotChannel[5] = Slot112.DP_11; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_13; __SlotChannel[2] = Slot14.DP_13; __SlotChannel[3] = Slot48.DP_13; __SlotChannel[4] = Slot80.DP_13; __SlotChannel[5] = Slot112.DP_13; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_15; __SlotChannel[2] = Slot14.DP_15; __SlotChannel[3] = Slot48.DP_15; __SlotChannel[4] = Slot80.DP_15; __SlotChannel[5] = Slot112.DP_15; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; __SlotChannel[2] = GND; __SlotChannel[3] = GND; __SlotChannel[4] = GND; __SlotChannel[5] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; __SlotChannel[2] = Slot14.DP_2; __SlotChannel[3] = Slot48.DP_2; __SlotChannel[4] = Slot80.DP_2; __SlotChannel[5] = Slot112.DP_2; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_6; __SlotChannel[2] = Slot14.DP_6; __SlotChannel[3] = Slot48.DP_6; __SlotChannel[4] = Slot80.DP_6; __SlotChannel[5] = Slot112.DP_6; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; __SlotChannel[2] = Slot14.DP_4; __SlotChannel[3] = Slot48.DP_4; __SlotChannel[4] = Slot80.DP_4; __SlotChannel[5] = Slot112.DP_4; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; __SlotChannel[2] = Slot14.DP_5; __SlotChannel[3] = Slot48.DP_5; __SlotChannel[4] = Slot80.DP_5; __SlotChannel[5] = Slot112.DP_5; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; __SlotChannel[2] = Slot14.DP_3; __SlotChannel[3] = Slot48.DP_3; __SlotChannel[4] = Slot80.DP_3; __SlotChannel[5] = Slot112.DP_3; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; __SlotChannel[2] = Slot14.DP_1; __SlotChannel[3] = Slot48.DP_1; __SlotChannel[4] = Slot80.DP_1; __SlotChannel[5] = Slot112.DP_1; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_5; __SlotChannel[2] = Slot20.DP_5; __SlotChannel[3] = Slot50.DP_5; __SlotChannel[4] = Slot82.DP_5; __SlotChannel[5] = Slot114.DP_5; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_7; __SlotChannel[2] = Slot20.DP_7; __SlotChannel[3] = Slot50.DP_7; __SlotChannel[4] = Slot82.DP_7; __SlotChannel[5] = Slot114.DP_7; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_9; __SlotChannel[2] = Slot20.DP_9; __SlotChannel[3] = Slot50.DP_9; __SlotChannel[4] = Slot82.DP_9; __SlotChannel[5] = Slot114.DP_9; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_11; __SlotChannel[2] = Slot20.DP_11; __SlotChannel[3] = Slot50.DP_11; __SlotChannel[4] = Slot82.DP_11; __SlotChannel[5] = Slot114.DP_11; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_3; __SlotChannel[2] = Slot20.DP_3; __SlotChannel[3] = Slot50.DP_3; __SlotChannel[4] = Slot82.DP_3; __SlotChannel[5] = Slot114.DP_3; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_1; __SlotChannel[2] = Slot20.DP_1; __SlotChannel[3] = Slot50.DP_1; __SlotChannel[4] = Slot82.DP_1; __SlotChannel[5] = Slot114.DP_1; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; __SlotChannel[2] = Slot20.DP_0; __SlotChannel[3] = Slot50.DP_0; __SlotChannel[4] = Slot82.DP_0; __SlotChannel[5] = Slot114.DP_0; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_7; __SlotChannel[2] = Slot13.DP_7; __SlotChannel[3] = Slot47.DP_7; __SlotChannel[4] = Slot79.DP_7; __SlotChannel[5] = Slot111.DP_7; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_9; __SlotChannel[2] = Slot13.DP_9; __SlotChannel[3] = Slot47.DP_9; __SlotChannel[4] = Slot79.DP_9; __SlotChannel[5] = Slot111.DP_9; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_11; __SlotChannel[2] = Slot13.DP_11; __SlotChannel[3] = Slot47.DP_11; __SlotChannel[4] = Slot79.DP_11; __SlotChannel[5] = Slot111.DP_11; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_13; __SlotChannel[2] = Slot13.DP_13; __SlotChannel[3] = Slot47.DP_13; __SlotChannel[4] = Slot79.DP_13; __SlotChannel[5] = Slot111.DP_13; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_5; __SlotChannel[2] = Slot13.DP_5; __SlotChannel[3] = Slot47.DP_5; __SlotChannel[4] = Slot79.DP_5; __SlotChannel[5] = Slot111.DP_5; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_3; __SlotChannel[2] = Slot13.DP_3; __SlotChannel[3] = Slot47.DP_3; __SlotChannel[4] = Slot79.DP_3; __SlotChannel[5] = Slot111.DP_3; }}
	__Pin { __Name = VDD; __Ppid = "40"; __XCoord = (1440,0); __Shape = 16; __PinType = PS_HCOVI; __Connection[0] { __Instrument { "HCOVI" }; __SlotChannel[1] = Slot3.VI_1; __SlotChannel[2] = Slot3.VI_2; __SlotChannel[3] = Slot3.VI_3; __SlotChannel[4] = Slot3.VI_4; __SlotChannel[5] = Slot3.VI_5; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_0; __SlotChannel[2] = Slot15.DP_0; __SlotChannel[3] = Slot15.DP_0; __SlotChannel[4] = Slot15.DP_0; __SlotChannel[5] = Slot15.DP_0; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_1; __SlotChannel[2] = Slot15.DP_1; __SlotChannel[3] = Slot15.DP_1; __SlotChannel[4] = Slot15.DP_1; __SlotChannel[5] = Slot15.DP_1; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; __SlotChannel[2] = Slot15.DP_2; __SlotChannel[3] = Slot48.DP_0; __SlotChannel[4] = Slot79.DP_0; __SlotChannel[5] = Slot112.DP_0; }}
	__Pin { __Name = K1; __Comment = "Not connected to any hardware."; __XCoord = (1920,360); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_1; __SlotChannel[2] = CBIT_9; __SlotChannel[3] = CBIT_2; __SlotChannel[4] = CBIT_7; __SlotChannel[5] = CBIT_31; }}
	__Pin { __Name = K2; __Comment = "Not connected to any hardware."; __XCoord = (1920,600); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_3; __SlotChannel[2] = CBIT_11; __SlotChannel[3] = CBIT_4; __SlotChannel[4] = CBIT_8; __SlotChannel[5] = CBIT_30; }}
	__Pin { __Name = K3; __Comment = "Not connected to any hardware."; __XCoord = (1920,840); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_6; __SlotChannel[2] = CBIT_14; __SlotChannel[3] = CBIT_5; __SlotChannel[4] = CBIT_10; __SlotChannel[5] = CBIT_29; }}
	__Pin { __Name = K4; __Comment = "Not connected to any hardware."; __XCoord = (1920,1080); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_29; __SlotChannel[2] = CBIT_28; __SlotChannel[3] = CBIT_27; __SlotChannel[4] = CBIT_26; __SlotChannel[5] = CBIT_25; }}
	__Pin { __Name = K5; __Comment = "Not connected to any hardware."; __XCoord = (1920,1320); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_24; __SlotChannel[2] = CBIT_23; __SlotChannel[3] = CBIT_22; __SlotChannel[4] = CBIT_21; __SlotChannel[5] = CBIT_20; }}
	__Pin { __Name = K6; __Comment = "Not connected to any hardware."; __XCoord = (1920,1560); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_19; __SlotChannel[2] = CBIT_18; __SlotChannel[3] = CBIT_17; __SlotChannel[4] = CBIT_16; __SlotChannel[5] = CBIT_15; }}
	__Pin { __Ppid = "1"; __XCoord = (0,0); __Shape = 16; __Connection[0] { }}
	__Background {__Data = (7,1,457,820,544,525,21,3,2,0,510,77,0,0,0,0);}
	__Background {__String = "C8086 DIP";__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
	__MaxSite = 5;
}
__AdapterBoard EX_HCOVI_EXHFAdapter 
{
	__Comment = "C8086 adapter board for DIP packages. This is a Fusion-HF style LTX adapter board,
                   designed to test the devices on a Fusion-EX tester with the EX-to-HF adapter, in parallel, with HCOVI power supply resources.";
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot83.DP_2; __SlotChannel[2] = Slot78.DP_1; __SlotChannel[3] = Slot115.DP_5; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot83.DP_4; __SlotChannel[2] = Slot78.DP_2; __SlotChannel[3] = Slot115.DP_7; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot83.DP_6; __SlotChannel[2] = Slot78.DP_3; __SlotChannel[3] = Slot115.DP_15; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot83.DP_8; __SlotChannel[2] = Slot78.DP_4; __SlotChannel[3] = Slot115.DP_13; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot83.DP_10; __SlotChannel[2] = Slot78.DP_5; __SlotChannel[3] = Slot115.DP_11; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot83.DP_12; __SlotChannel[2] = Slot78.DP_6; __SlotChannel[3] = Slot115.DP_9; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot83.DP_14; __SlotChannel[2] = Slot78.DP_7; __SlotChannel[3] = Slot117.DP_12; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot83.DP_13; __SlotChannel[2] = Slot78.DP_8; __SlotChannel[3] = Slot117.DP_14; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot83.DP_15; __SlotChannel[2] = Slot78.DP_10; __SlotChannel[3] = Slot117.DP_10; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_8; __SlotChannel[2] = Slot78.DP_12; __SlotChannel[3] = Slot117.DP_8; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_10; __SlotChannel[2] = Slot78.DP_14; __SlotChannel[3] = Slot117.DP_15; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_12; __SlotChannel[2] = Slot78.DP_15; __SlotChannel[3] = Slot117.DP_13; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_14; __SlotChannel[2] = Slot80.DP_14; __SlotChannel[3] = Slot117.DP_11; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_7; __SlotChannel[2] = Slot80.DP_12; __SlotChannel[3] = Slot117.DP_9; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_9; __SlotChannel[2] = Slot80.DP_10; __SlotChannel[3] = Slot117.DP_7; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_11; __SlotChannel[2] = Slot80.DP_8; __SlotChannel[3] = Slot117.DP_5; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_13; __SlotChannel[2] = Slot80.DP_6; __SlotChannel[3] = Slot117.DP_3; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_15; __SlotChannel[2] = Slot80.DP_4; __SlotChannel[3] = Slot117.DP_1; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; __SlotChannel[2] = GND; __SlotChannel[3] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_2; __SlotChannel[2] = Slot53.DP_13; __SlotChannel[3] = Slot116.DP_11; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_6; __SlotChannel[2] = Slot53.DP_11; __SlotChannel[3] = Slot116.DP_13; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_4; __SlotChannel[2] = Slot53.DP_9; __SlotChannel[3] = Slot116.DP_15; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_5; __SlotChannel[2] = Slot53.DP_7; __SlotChannel[3] = Slot116.DP_9; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_3; __SlotChannel[2] = Slot53.DP_5; __SlotChannel[3] = Slot116.DP_7; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_1; __SlotChannel[2] = Slot53.DP_3; __SlotChannel[3] = Slot116.DP_14; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot83.DP_5; __SlotChannel[2] = Slot53.DP_1; __SlotChannel[3] = Slot116.DP_12; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot83.DP_7; __SlotChannel[2] = Slot78.DP_9; __SlotChannel[3] = Slot116.DP_10; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot83.DP_9; __SlotChannel[2] = Slot78.DP_11; __SlotChannel[3] = Slot114.DP_4; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot83.DP_11; __SlotChannel[2] = Slot78.DP_13; __SlotChannel[3] = Slot114.DP_6; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot83.DP_3; __SlotChannel[2] = Slot53.DP_15; __SlotChannel[3] = Slot114.DP_8; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot83.DP_1; __SlotChannel[2] = Slot53.DP_14; __SlotChannel[3] = Slot114.DP_10; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot83.DP_0; __SlotChannel[2] = Slot53.DP_12; __SlotChannel[3] = Slot114.DP_12; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot80.DP_7; __SlotChannel[2] = Slot53.DP_10; __SlotChannel[3] = Slot114.DP_14; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot80.DP_9; __SlotChannel[2] = Slot53.DP_8; __SlotChannel[3] = Slot114.DP_7; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot80.DP_11; __SlotChannel[2] = Slot53.DP_6; __SlotChannel[3] = Slot114.DP_9; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot80.DP_13; __SlotChannel[2] = Slot53.DP_4; __SlotChannel[3] = Slot114.DP_15; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot80.DP_5; __SlotChannel[2] = Slot53.DP_2; __SlotChannel[3] = Slot114.DP_13; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot80.DP_3; __SlotChannel[2] = Slot53.DP_0; __SlotChannel[3] = Slot114.DP_11; }}
	__Pin { __Name = VDD; __Ppid = "40"; __XCoord = (1440,0); __Shape = 16; __PinType = PS_HCOVI; __Connection[0] { __Instrument { "HCOVI" }; __SlotChannel[1] = Slot67.VI_1; __SlotChannel[2] = Slot3.VI_7; __SlotChannel[3] = Slot67.VI_7; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot80.DP_0; __SlotChannel[2] = Slot80.DP_0; __SlotChannel[3] = Slot80.DP_0; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot80.DP_1; __SlotChannel[2] = Slot80.DP_1; __SlotChannel[3] = Slot80.DP_1; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_0; __SlotChannel[2] = Slot80.DP_2; __SlotChannel[3] = Slot115.DP_1; }}
	__Pin { __Name = K1; __Comment = "Not connected to any hardware."; __XCoord = (1920,360); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_1; __SlotChannel[2] = CBIT_9; __SlotChannel[3] = CBIT_2; }}
	__Pin { __Name = K2; __Comment = "Not connected to any hardware."; __XCoord = (1920,600); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_3; __SlotChannel[2] = CBIT_11; __SlotChannel[3] = CBIT_4; }}
	__Pin { __Name = K3; __Comment = "Not connected to any hardware."; __XCoord = (1920,840); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_6; __SlotChannel[2] = CBIT_14; __SlotChannel[3] = CBIT_5; }}
	__Pin { __Name = K4; __Comment = "Not connected to any hardware."; __XCoord = (1920,1080); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_29; __SlotChannel[2] = CBIT_28; __SlotChannel[3] = CBIT_27; }}
	__Pin { __Name = K5; __Comment = "Not connected to any hardware."; __XCoord = (1920,1320); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_24; __SlotChannel[2] = CBIT_23; __SlotChannel[3] = CBIT_22; }}
	__Pin { __Name = K6; __Comment = "Not connected to any hardware."; __XCoord = (1920,1560); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_19; __SlotChannel[2] = CBIT_18; __SlotChannel[3] = CBIT_17; }}
	__Pin { __Ppid = "1"; __XCoord = (0,0); __Shape = 16; __Connection[0] { }}
	__Background {__Data = (7,1,457,820,544,525,21,3,2,0,510,77,0,0,0,0);}
	__Background {__String = "C8086 DIP";       __Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
	__MaxSite = 3;
}
__AdapterBoard MX20c_HCOVI_CX_RAPTOR_JIG 
{
	__Comment = "C8086 adapter board for DIP packages. This is a hand-wired LTX adapter board jig,
                   designed to test the devices on a Fusion-MX20c tester with CX style Raptor Adapter, in parallel, with HCOVI power supply resources.";
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; __SlotChannel[2] = Slot19.DP_0; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; __SlotChannel[2] = Slot19.DP_1; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; __SlotChannel[2] = Slot19.DP_2; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; __SlotChannel[2] = Slot19.DP_3; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; __SlotChannel[2] = Slot19.DP_4; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; __SlotChannel[2] = Slot19.DP_5; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_6; __SlotChannel[2] = Slot19.DP_6; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_7; __SlotChannel[2] = Slot19.DP_7; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; __SlotChannel[2] = Slot19.DP_8; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_9; __SlotChannel[2] = Slot19.DP_9; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_10; __SlotChannel[2] = Slot19.DP_10; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_11; __SlotChannel[2] = Slot19.DP_11; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_12; __SlotChannel[2] = Slot19.DP_12; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_13; __SlotChannel[2] = Slot19.DP_13; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_14; __SlotChannel[2] = Slot19.DP_14; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_15; __SlotChannel[2] = Slot19.DP_15; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; __SlotChannel[2] = Slot14.DP_0; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_1; __SlotChannel[2] = Slot14.DP_1; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; __SlotChannel[2] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_4; __SlotChannel[2] = Slot14.DP_4; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_5; __SlotChannel[2] = Slot14.DP_5; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_6; __SlotChannel[2] = Slot14.DP_6; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_7; __SlotChannel[2] = Slot14.DP_7; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; __SlotChannel[2] = Slot14.DP_8; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_9; __SlotChannel[2] = Slot14.DP_9; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_10; __SlotChannel[2] = Slot14.DP_10; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_11; __SlotChannel[2] = Slot14.DP_11; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_12; __SlotChannel[2] = Slot14.DP_12; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_13; __SlotChannel[2] = Slot14.DP_13; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_14; __SlotChannel[2] = Slot14.DP_14; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_15; __SlotChannel[2] = Slot14.DP_15; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_0; __SlotChannel[2] = Slot20.DP_0; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_1; __SlotChannel[2] = Slot20.DP_1; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_2; __SlotChannel[2] = Slot20.DP_2; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_3; __SlotChannel[2] = Slot20.DP_3; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_4; __SlotChannel[2] = Slot20.DP_4; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_5; __SlotChannel[2] = Slot20.DP_5; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_6; __SlotChannel[2] = Slot20.DP_6; }}
	__Pin { __Name = VDD; __Ppid = "40"; __XCoord = (1440,0); __Shape = 16; __PinType = PS_HCOVI_MX20c; __Connection[0] { __Instrument { "HCOVI" }; __SlotChannel[1] = Slot4.VI_1; __SlotChannel[2] = Slot4.VI_2; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_3; __SlotChannel[2] = Slot14.DP_3; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_3; __SlotChannel[2] = Slot18.DP_3; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_2; __SlotChannel[2] = Slot14.DP_2; }}
	__Pin { __Name = K1; __Comment = "Not connected to any hardware."; __XCoord = (1920,360); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_1; __SlotChannel[2] = CBIT_9; }}
	__Pin { __Name = K2; __Comment = "Not connected to any hardware."; __XCoord = (1920,600); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_3; __SlotChannel[2] = CBIT_11; }}
	__Pin { __Name = K3; __Comment = "Not connected to any hardware."; __XCoord = (1920,840); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_6; __SlotChannel[2] = CBIT_14; }}
	__Pin { __Name = K4; __Comment = "Not connected to any hardware."; __XCoord = (1920,1080); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_29; __SlotChannel[2] = CBIT_28; }}
	__Pin { __Name = K5; __Comment = "Not connected to any hardware."; __XCoord = (1920,1320); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_24; __SlotChannel[2] = CBIT_23; }}
	__Pin { __Name = K6; __Comment = "Not connected to any hardware."; __XCoord = (1920,1560); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_19; __SlotChannel[2] = CBIT_18; }}
	__Pin { __Ppid = "1"; __XCoord = (0,0); __Shape = 16; __Connection[0] { }}
	__Background {__Data = (7,1,457,820,544,525,21,3,2,0,510,77,0,0,0,0);}
	__Background {__String = "C8086 DIP";       __Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
	__MaxSite = 2;
}


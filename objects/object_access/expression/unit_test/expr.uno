Unison:U1.0:S3.6; /* 5.7 */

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
__PinType BID_HV {
__Type = DigitalPin;
    __Direction = Bidirect;
    __Mux = __False;
    Min {
        Vil = __Expression { __String = "-1V"; }
        Vih = __Expression { __String = "VIL+300mV"; }
        Vol = __Expression { __String = "-2V"; }
        Voh = __Expression { __String = "-2V"; }
        Vref = __Expression { __String = "-2V"; }
    }
    Max {
        Vil = __Expression { __String = "VIH-300mV"; }
        Vih = __Expression { __String = "Vsupply+1V"; }
        Vol = __Expression { __String = "Vsupply+2V"; }
        Voh = __Expression { __String = "Vsupply+2V"; }
        Vref = __Expression { __String = "Vsupply+2V"; }
    }
}
__PinType IN_HV {
__Type = DigitalPin;
    __Direction = Input;
    __Mux = __False;
    Min {
        Vil = __Expression { __String = "-1V"; }
        Vih = __Expression { __String = "VIL+300mV"; }
        Vol = __Expression { __String = "-2V"; }
        Voh = __Expression { __String = "-2V"; }
        Vref = __Expression { __String = "-2V"; }
    }
    Max {
        Vil = __Expression { __String = "VIH-300mV"; }
        Vih = __Expression { __String = "Vsupply+1V"; }
        Vol = __Expression { __String = "Vsupply+2V"; }
        Voh = __Expression { __String = "Vsupply+2V"; }
        Vref = __Expression { __String = "Vsupply+2V"; }
    }
}
__PinType OUT_HV {
__Type = DigitalPin;
    __Direction = Output;
    __Mux = __False;
    Min {
        Vil = __Expression { __String = "-1V"; }
        Vih = __Expression { __String = "VIL+300mV"; }
        Vol = __Expression { __String = "-2V"; }
        Voh = __Expression { __String = "-2V"; }
        Vref = __Expression { __String = "-2V"; }
    }
    Max {
        Vil = __Expression { __String = "VIH-300mV"; }
        Vih = __Expression { __String = "Vsupply+1V"; }
        Vol = __Expression { __String = "Vsupply+2V"; }
        Voh = __Expression { __String = "Vsupply+2V"; }
        Vref = __Expression { __String = "Vsupply+2V"; }
    }
}
__PinType PS 
{
    __Type = VIPin;
    Min {
        PowerSupply = __Expression { __String = "0V"; }
    }
    Max {
        PowerSupply = __Expression { __String = "8V"; }
        LoadComp = __Expression { __String = "10uF"; }
    }
}
__PinType PS_HCOVI {
__Type = VIPin;
    Min {
        PowerSupply = __Expression { __String = "0V"; }
    }
    Max {
        PowerSupply = __Expression { __String = "8V"; }
        LoadComp = __Expression { __String = "47uF"; }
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
        LoadComp = __Expression { __String = "47uF"; }
    }
    __SetupSelection = __Expression { __String = "PS_HCOVI.Select.NewSafe.e4"; }
    __SupplyType = __Expression { __String = "PowerType:HCOVI"; }
    __Setup NewSafe {
        __IntegratorTimeConstant = __Expression { __String = "500uS"; }
        __Gain = __Expression { __String = "2.5"; }
    }
}
__PinType PS_OVI {
__Type = VIPin;
    Min {
        PowerSupply = __Expression { __String = "0V"; }
    }
    Max {
        PowerSupply = __Expression { __String = "8V"; }
        LoadComp = __Expression { __String = "47uF"; }
    }
    __SetupSelection = __Expression { __String = "PS_OVI.Select.NewSafe.e4"; }
    __SupplyType = __Expression { __String = "PowerType:HCOVI"; }
    __Setup NewSafe {
        __IntegratorTimeConstant = __Expression { __String = "150uS"; }
        __Gain = __Expression { __String = "3"; }
    }
}
__PinType PS_VI16B {
__Type = VIPin;
    Min {
        PowerSupply = __Expression { __String = "0V"; }
    }
    Max {
        PowerSupply = __Expression { __String = "8V"; }
        LoadComp = __Expression { __String = "47uF"; }
    }
}
__AdapterBoard Blank_Adapter_Board {
	__Comment = "Blank adapter board to select the real one on on_load flow.";
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_2; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_4; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_6; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_10; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_12; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_14; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_13; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_15; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_10; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_12; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_14; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_7; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_9; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_11; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_13; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_15; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_6; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_5; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_7; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_9; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_11; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_3; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_1; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_7; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_9; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_11; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_13; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_5; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_3; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_0; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_1; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }}
	__Pin { __Name = VDD; __Ppid = "40"; __XCoord = (1440,0); __Shape = 16; __PinType = PS; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
}
__AdapterBoard HF_Site_1_CPS {
	__Comment = "Site 1 of C8086 adapter board for DIP packages using pins 000-047.
This is an LTX adapter board, 
designed to test the devices on a
Fusion HF tester, with CPS power
supply resources.";
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_2; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_4; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_6; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_10; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_12; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_14; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_13; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_15; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_10; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_12; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_14; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_7; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_9; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_11; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_13; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_15; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_6; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_5; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_7; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_9; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_11; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_3; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_1; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_7; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_9; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_11; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_13; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_5; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_3; }}
//		__Pin { __Name = VDD; __Ppid = "40"; __XCoord = (1440,0); __Shape = 16; __PinType = PS; __Connection[0] { __TesterChannel[1] = CPS2; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_0; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_1; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }}
	__Background {__String = "C8086 DIP";	__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,434,820,544,525,21,3,2,0,510,77,0,0,1,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
}
__AdapterBoard HF_Site_1_DPS {
	__Comment = "Site 1 of C8086 adapter board for DIP packages using pins 000-047.
This is an LTX adapter board, 
designed to test the devices on a
Fusion HF tester, with DPS power
supply resources.";
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_2; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_4; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_6; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_10; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_12; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_14; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_13; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_15; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_10; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_12; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_14; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_7; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_9; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_11; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_13; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_15; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_6; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_5; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_7; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_9; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_11; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_3; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_1; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_7; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_9; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_11; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_13; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_5; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_3; }}
//		__Pin { __Name = VDD; __Ppid = "40"; __XCoord = (1440,0); __Shape = 16; __PinType = PS; __Connection[0] { __TesterChannel[1] = DPS2; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_0; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_1; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }}
	__Background {__String = "C8086 DIP";	__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,434,820,544,525,21,3,2,0,510,77,0,0,1,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
}
__AdapterBoard HF_Site_2_CPS {
	__Comment = "Site 2 of C8086 adapter board for DIP packages using pins 032-079.
This is an LTX adapter board, 
designed to test the devices on a
Fusion HF tester, with CPS power
supply resources.";
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_1; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_2; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_3; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_4; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_5; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_6; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_7; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_8; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_10; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_12; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_14; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_15; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_14; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_12; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_10; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_8; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_6; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_4; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_13; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_11; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_9; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_7; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_5; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_3; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_1; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_9; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_11; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_13; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_15; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_14; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_12; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_10; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_8; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_6; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_4; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_2; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_0; }}
//		__Pin { __Name = VDD; __Ppid = "40"; __XCoord = (1440,0); __Shape = 16; __PinType = PS; __Connection[0] { __TesterChannel[1] = CPS3; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_0; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_1; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_2; }}
	__Background {__String = "C8086 DIP";	__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,434,820,544,525,21,3,2,0,510,77,0,0,1,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
}
__AdapterBoard HF_Site_2_DPS {
	__Comment = "Site 2 of C8086 adapter board for DIP packages using pins 032-079.
This is an LTX adapter board, 
designed to test the devices on a
Fusion HF tester, with DPS power
supply resources.";
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_1; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_2; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_3; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_4; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_5; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_6; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_7; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_8; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_10; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_12; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_14; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_15; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_14; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_12; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_10; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_8; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_6; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_4; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_13; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_11; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_9; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_7; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_5; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_3; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_1; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_9; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_11; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_13; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_15; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_14; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_12; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_10; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_8; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_6; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_4; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_2; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_0; }}
//		__Pin { __Name = VDD; __Ppid = "40"; __XCoord = (1440,0); __Shape = 16; __PinType = PS; __Connection[0] { __TesterChannel[1] = DPS3; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_0; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_1; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_2; }}
	__Background {__String = "C8086 DIP";	__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,434,820,544,525,21,3,2,0,510,77,0,0,1,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
}
__AdapterBoard HF_Site_3_CPS {
	__Comment = "Site 3 of C8086 adapter board for DIP packages using pins 128-415.
This is an LTX adapter board, 
designed to test the devices on a
Fusion HF tester, with CPS power
supply resources.";
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot50.DP_5; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot50.DP_7; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot50.DP_15; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot50.DP_13; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot50.DP_11; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot50.DP_9; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_12; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_14; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_10; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_8; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_15; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_13; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_11; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_9; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_7; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_5; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_3; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_1; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot112.DP_11; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot112.DP_13; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot112.DP_15; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot112.DP_9; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot112.DP_7; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot112.DP_14; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot112.DP_12; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot112.DP_10; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_4; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_6; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_8; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_10; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_12; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_14; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_7; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_9; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_15; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_13; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_11; }}
//		__Pin { __Name = VDD; __Ppid = "40"; __XCoord = (1440,0); __Shape = 16; __PinType = PS; __Connection[0] { __TesterChannel[1] = CPS4; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_0; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_1; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot50.DP_1; }}
	__Background {__String = "C8086 DIP";	__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,434,820,544,525,21,3,2,0,510,77,0,0,1,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
}
__AdapterBoard HF_Site_3_DPS {
	__Comment = "Site 3 of C8086 adapter board for DIP packages using pins 128-415.
This is an LTX adapter board, 
designed to test the devices on a
Fusion HF tester, with DPS power
supply resources.";
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot50.DP_5; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot50.DP_7; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot50.DP_15; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot50.DP_13; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot50.DP_11; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot50.DP_9; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_12; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_14; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_10; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_8; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_15; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_13; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_11; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_9; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_7; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_5; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_3; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot48.DP_1; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot112.DP_11; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot112.DP_13; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot112.DP_15; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot112.DP_9; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot112.DP_7; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot112.DP_14; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot112.DP_12; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot112.DP_10; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_4; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_6; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_8; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_10; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_12; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_14; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_7; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_9; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_15; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_13; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot114.DP_11; }}
//		__Pin { __Name = VDD; __Ppid = "40"; __XCoord = (1440,0); __Shape = 16; __PinType = PS; __Connection[0] { __TesterChannel[1] = DPS4; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_0; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_1; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot50.DP_1; }}
	__Background {__String = "C8086 DIP";	__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,434,820,544,525,21,3,2,0,510,77,0,0,1,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
}
__AdapterBoard HF_Site_4_CPS {
	__Comment = "Site 4 of C8086 adapter board for DIP packages using pins 672-719.
This is an LTX adapter board, 
designed to test the devices on a
Fusion HF tester, with CPS power
supply resources.";
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_29; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_27; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_30; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_28; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_18; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_20; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_22; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_24; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_26; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_28; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_30; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_19; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_21; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_31; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_29; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_27; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_25; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_23; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_17; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_16; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_17; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_19; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_21; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_23; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_25; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot46.DP_30; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot46.DP_28; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot46.DP_31; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot46.DP_29; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot46.DP_27; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot46.DP_25; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_20; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_22; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_24; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_26; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_18; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_16; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_0; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_1; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_31; }}
	__Background {__String = "C8086 DIP";	__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,434,820,544,525,21,3,2,0,510,77,0,0,1,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
}
__AdapterBoard HF_Site_4_DPS {
	__Comment = "Site 4 of C8086 adapter board for DIP packages using pins 672-719.
This is an LTX adapter board, 
designed to test the devices on a
Fusion HF tester, with DPS power
supply resources.";
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_29; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_27; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_30; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_28; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_18; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_20; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_22; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_24; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_26; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_28; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_30; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_19; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_21; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_31; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_29; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_27; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_25; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_23; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_17; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot47.DP_16; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_17; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_19; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_21; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_23; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_25; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot46.DP_30; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot46.DP_28; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot46.DP_31; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot46.DP_29; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot46.DP_27; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot46.DP_25; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_20; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_22; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_24; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_26; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_18; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_16; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_0; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_1; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot51.DP_31; }}
	__Background {__String = "C8086 DIP";	__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,434,820,544,525,21,3,2,0,510,77,0,0,1,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
}
__AdapterBoard HF_Site_5_CPS {
	__Comment = "Site 5 of C8086 adapter board for DIP packages using pins 960-1007.
This is an LTX adapter board, 
designed to test the devices on a
Fusion HF tester, with CPS power
supply resources.";
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_19; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_16; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_18; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_22; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_20; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_17; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_19; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_21; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_23; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_16; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_18; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_26; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_24; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_22; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_20; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_17; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_19; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_16; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_28; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_30; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_26; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_25; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_31; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_29; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_27; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_30; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_28; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_25; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_31; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_29; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_27; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_30; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_28; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_26; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_31; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_29; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_27; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_0; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_1; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_24; }}
	__Background {__String = "C8086 DIP";	__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,434,820,544,525,21,3,2,0,510,77,0,0,1,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
}
__AdapterBoard HF_Site_5_DPS {
	__Comment = "Site 5 of C8086 adapter board for DIP packages using pins 960-1007.
This is an LTX adapter board, 
designed to test the devices on a
Fusion HF tester, with DPS power
supply resources.";
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_19; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_16; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_18; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_22; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_20; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_17; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_19; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_21; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_23; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_16; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_18; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_26; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_24; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_22; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_20; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_17; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_19; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_16; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_28; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_30; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_26; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_25; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_31; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_29; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot109.DP_27; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_30; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_28; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_25; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_31; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_29; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_27; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_30; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_28; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_26; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_31; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_29; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_27; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_0; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_1; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_24; }}
	__Background {__String = "C8086 DIP";	__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,434,820,544,525,21,3,2,0,510,77,0,0,1,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
}
__AdapterBoard HF_parallel_CPS {
	__Comment = "C8086 adapter board for DIP packages. This is an LTX adapter board,
                   designed to test the devices on a Fusion-HF tester, in parallel, with CPS power supply resources.";
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_2; __SlotChannel[2] = Slot19.DP_1; __SlotChannel[3] = Slot50.DP_5; __SlotChannel[4] = Slot51.DP_29; __SlotChannel[5] = Slot110.DP_19; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_4; __SlotChannel[2] = Slot19.DP_2; __SlotChannel[3] = Slot50.DP_7; __SlotChannel[4] = Slot51.DP_27; __SlotChannel[5] = Slot110.DP_16; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_6; __SlotChannel[2] = Slot19.DP_3; __SlotChannel[3] = Slot50.DP_15; __SlotChannel[4] = Slot51.DP_30; __SlotChannel[5] = Slot110.DP_18; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; __SlotChannel[2] = Slot19.DP_4; __SlotChannel[3] = Slot50.DP_13; __SlotChannel[4] = Slot51.DP_28; __SlotChannel[5] = Slot110.DP_22; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_10; __SlotChannel[2] = Slot19.DP_5; __SlotChannel[3] = Slot50.DP_11; __SlotChannel[4] = Slot47.DP_18; __SlotChannel[5] = Slot110.DP_20; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_12; __SlotChannel[2] = Slot19.DP_6; __SlotChannel[3] = Slot50.DP_9; __SlotChannel[4] = Slot47.DP_20; __SlotChannel[5] = Slot116.DP_17; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_14; __SlotChannel[2] = Slot19.DP_7; __SlotChannel[3] = Slot48.DP_12; __SlotChannel[4] = Slot47.DP_22; __SlotChannel[5] = Slot116.DP_19; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_13; __SlotChannel[2] = Slot19.DP_8; __SlotChannel[3] = Slot48.DP_14; __SlotChannel[4] = Slot47.DP_24; __SlotChannel[5] = Slot116.DP_21; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_15; __SlotChannel[2] = Slot19.DP_10; __SlotChannel[3] = Slot48.DP_10; __SlotChannel[4] = Slot47.DP_26; __SlotChannel[5] = Slot116.DP_23; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; __SlotChannel[2] = Slot19.DP_12; __SlotChannel[3] = Slot48.DP_8; __SlotChannel[4] = Slot47.DP_28; __SlotChannel[5] = Slot116.DP_16; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_10; __SlotChannel[2] = Slot19.DP_14; __SlotChannel[3] = Slot48.DP_15; __SlotChannel[4] = Slot47.DP_30; __SlotChannel[5] = Slot116.DP_18; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_12; __SlotChannel[2] = Slot19.DP_15; __SlotChannel[3] = Slot48.DP_13; __SlotChannel[4] = Slot47.DP_19; __SlotChannel[5] = Slot116.DP_26; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_14; __SlotChannel[2] = Slot15.DP_14; __SlotChannel[3] = Slot48.DP_11; __SlotChannel[4] = Slot47.DP_21; __SlotChannel[5] = Slot116.DP_24; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_7; __SlotChannel[2] = Slot15.DP_12; __SlotChannel[3] = Slot48.DP_9; __SlotChannel[4] = Slot47.DP_31; __SlotChannel[5] = Slot116.DP_22; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_9; __SlotChannel[2] = Slot15.DP_10; __SlotChannel[3] = Slot48.DP_7; __SlotChannel[4] = Slot47.DP_29; __SlotChannel[5] = Slot116.DP_20; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_11; __SlotChannel[2] = Slot15.DP_8; __SlotChannel[3] = Slot48.DP_5; __SlotChannel[4] = Slot47.DP_27; __SlotChannel[5] = Slot109.DP_17; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_13; __SlotChannel[2] = Slot15.DP_6; __SlotChannel[3] = Slot48.DP_3; __SlotChannel[4] = Slot47.DP_25; __SlotChannel[5] = Slot109.DP_19; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_15; __SlotChannel[2] = Slot15.DP_4; __SlotChannel[3] = Slot48.DP_1; __SlotChannel[4] = Slot47.DP_23; __SlotChannel[5] = Slot109.DP_16; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; __SlotChannel[2] = Slot14.DP_13; __SlotChannel[3] = Slot112.DP_11; __SlotChannel[4] = Slot47.DP_17; __SlotChannel[5] = Slot109.DP_28; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_6; __SlotChannel[2] = Slot14.DP_11; __SlotChannel[3] = Slot112.DP_13; __SlotChannel[4] = Slot47.DP_16; __SlotChannel[5] = Slot109.DP_30; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; __SlotChannel[2] = Slot14.DP_9; __SlotChannel[3] = Slot112.DP_15; __SlotChannel[4] = Slot51.DP_17; __SlotChannel[5] = Slot109.DP_26; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; __SlotChannel[2] = Slot14.DP_7; __SlotChannel[3] = Slot112.DP_9; __SlotChannel[4] = Slot51.DP_19; __SlotChannel[5] = Slot109.DP_25; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; __SlotChannel[2] = Slot14.DP_5; __SlotChannel[3] = Slot112.DP_7; __SlotChannel[4] = Slot51.DP_21; __SlotChannel[5] = Slot109.DP_31; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; __SlotChannel[2] = Slot14.DP_3; __SlotChannel[3] = Slot112.DP_14; __SlotChannel[4] = Slot51.DP_23; __SlotChannel[5] = Slot109.DP_29; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_5; __SlotChannel[2] = Slot14.DP_1; __SlotChannel[3] = Slot112.DP_12; __SlotChannel[4] = Slot51.DP_25; __SlotChannel[5] = Slot109.DP_27; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_7; __SlotChannel[2] = Slot19.DP_9; __SlotChannel[3] = Slot112.DP_10; __SlotChannel[4] = Slot46.DP_30; __SlotChannel[5] = Slot116.DP_30; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_9; __SlotChannel[2] = Slot19.DP_11; __SlotChannel[3] = Slot114.DP_4; __SlotChannel[4] = Slot46.DP_28; __SlotChannel[5] = Slot116.DP_28; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_11; __SlotChannel[2] = Slot19.DP_13; __SlotChannel[3] = Slot114.DP_6; __SlotChannel[4] = Slot46.DP_31; __SlotChannel[5] = Slot116.DP_25; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_3; __SlotChannel[2] = Slot14.DP_15; __SlotChannel[3] = Slot114.DP_8; __SlotChannel[4] = Slot46.DP_29; __SlotChannel[5] = Slot116.DP_31; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_1; __SlotChannel[2] = Slot14.DP_14; __SlotChannel[3] = Slot114.DP_10; __SlotChannel[4] = Slot46.DP_27; __SlotChannel[5] = Slot116.DP_29; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; __SlotChannel[2] = Slot14.DP_12; __SlotChannel[3] = Slot114.DP_12; __SlotChannel[4] = Slot46.DP_25; __SlotChannel[5] = Slot116.DP_27; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_7; __SlotChannel[2] = Slot14.DP_10; __SlotChannel[3] = Slot114.DP_14; __SlotChannel[4] = Slot51.DP_20; __SlotChannel[5] = Slot110.DP_30; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_9; __SlotChannel[2] = Slot14.DP_8; __SlotChannel[3] = Slot114.DP_7; __SlotChannel[4] = Slot51.DP_22; __SlotChannel[5] = Slot110.DP_28; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_11; __SlotChannel[2] = Slot14.DP_6; __SlotChannel[3] = Slot114.DP_9; __SlotChannel[4] = Slot51.DP_24; __SlotChannel[5] = Slot110.DP_26; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_13; __SlotChannel[2] = Slot14.DP_4; __SlotChannel[3] = Slot114.DP_15; __SlotChannel[4] = Slot51.DP_26; __SlotChannel[5] = Slot110.DP_31; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_5; __SlotChannel[2] = Slot14.DP_2; __SlotChannel[3] = Slot114.DP_13; __SlotChannel[4] = Slot51.DP_18; __SlotChannel[5] = Slot110.DP_29; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_3; __SlotChannel[2] = Slot14.DP_0; __SlotChannel[3] = Slot114.DP_11; __SlotChannel[4] = Slot51.DP_16; __SlotChannel[5] = Slot110.DP_27; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_0; __SlotChannel[2] = Slot15.DP_0; __SlotChannel[3] = Slot15.DP_0; __SlotChannel[4] = Slot15.DP_0; __SlotChannel[5] = Slot15.DP_0; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_1; __SlotChannel[2] = Slot15.DP_1; __SlotChannel[3] = Slot15.DP_1; __SlotChannel[4] = Slot15.DP_1; __SlotChannel[5] = Slot15.DP_1; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; __SlotChannel[2] = Slot15.DP_2; __SlotChannel[3] = Slot50.DP_1; __SlotChannel[4] = Slot51.DP_31; __SlotChannel[5] = Slot110.DP_24; }}
	__Background {__Data = (7,1,457,820,544,525,21,3,2,0,510,77,0,0,0,0);}
	__Background {__String = "C8086 DIP";	__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
	__MaxSite = 5;
}
__AdapterBoard HF_parallel_DPS {
	__Comment = "C8086 adapter board for DIP packages. This is an LTX adapter board, designed to test the devices
                   on a Fusion-HF tester, in parallel,with DPS power supply resources.";
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_2; __SlotChannel[2] = Slot19.DP_1; __SlotChannel[3] = Slot50.DP_5; __SlotChannel[4] = Slot51.DP_29; __SlotChannel[5] = Slot110.DP_19; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_4; __SlotChannel[2] = Slot19.DP_2; __SlotChannel[3] = Slot50.DP_7; __SlotChannel[4] = Slot51.DP_27; __SlotChannel[5] = Slot110.DP_16; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_6; __SlotChannel[2] = Slot19.DP_3; __SlotChannel[3] = Slot50.DP_15; __SlotChannel[4] = Slot51.DP_30; __SlotChannel[5] = Slot110.DP_18; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; __SlotChannel[2] = Slot19.DP_4; __SlotChannel[3] = Slot50.DP_13; __SlotChannel[4] = Slot51.DP_28; __SlotChannel[5] = Slot110.DP_22; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_10; __SlotChannel[2] = Slot19.DP_5; __SlotChannel[3] = Slot50.DP_11; __SlotChannel[4] = Slot47.DP_18; __SlotChannel[5] = Slot110.DP_20; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_12; __SlotChannel[2] = Slot19.DP_6; __SlotChannel[3] = Slot50.DP_9; __SlotChannel[4] = Slot47.DP_20; __SlotChannel[5] = Slot116.DP_17; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_14; __SlotChannel[2] = Slot19.DP_7; __SlotChannel[3] = Slot48.DP_12; __SlotChannel[4] = Slot47.DP_22; __SlotChannel[5] = Slot116.DP_19; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_13; __SlotChannel[2] = Slot19.DP_8; __SlotChannel[3] = Slot48.DP_14; __SlotChannel[4] = Slot47.DP_24; __SlotChannel[5] = Slot116.DP_21; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_15; __SlotChannel[2] = Slot19.DP_10; __SlotChannel[3] = Slot48.DP_10; __SlotChannel[4] = Slot47.DP_26; __SlotChannel[5] = Slot116.DP_23; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; __SlotChannel[2] = Slot19.DP_12; __SlotChannel[3] = Slot48.DP_8; __SlotChannel[4] = Slot47.DP_28; __SlotChannel[5] = Slot116.DP_16; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_10; __SlotChannel[2] = Slot19.DP_14; __SlotChannel[3] = Slot48.DP_15; __SlotChannel[4] = Slot47.DP_30; __SlotChannel[5] = Slot116.DP_18; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_12; __SlotChannel[2] = Slot19.DP_15; __SlotChannel[3] = Slot48.DP_13; __SlotChannel[4] = Slot47.DP_19; __SlotChannel[5] = Slot116.DP_26; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_14; __SlotChannel[2] = Slot15.DP_14; __SlotChannel[3] = Slot48.DP_11; __SlotChannel[4] = Slot47.DP_21; __SlotChannel[5] = Slot116.DP_24; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_7; __SlotChannel[2] = Slot15.DP_12; __SlotChannel[3] = Slot48.DP_9; __SlotChannel[4] = Slot47.DP_31; __SlotChannel[5] = Slot116.DP_22; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_9; __SlotChannel[2] = Slot15.DP_10; __SlotChannel[3] = Slot48.DP_7; __SlotChannel[4] = Slot47.DP_29; __SlotChannel[5] = Slot116.DP_20; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_11; __SlotChannel[2] = Slot15.DP_8; __SlotChannel[3] = Slot48.DP_5; __SlotChannel[4] = Slot47.DP_27; __SlotChannel[5] = Slot109.DP_17; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_13; __SlotChannel[2] = Slot15.DP_6; __SlotChannel[3] = Slot48.DP_3; __SlotChannel[4] = Slot47.DP_25; __SlotChannel[5] = Slot109.DP_19; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_15; __SlotChannel[2] = Slot15.DP_4; __SlotChannel[3] = Slot48.DP_1; __SlotChannel[4] = Slot47.DP_23; __SlotChannel[5] = Slot109.DP_16; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; __SlotChannel[2] = GND; __SlotChannel[3] = GND; __SlotChannel[4] = GND; __SlotChannel[5] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; __SlotChannel[2] = Slot14.DP_13; __SlotChannel[3] = Slot112.DP_11; __SlotChannel[4] = Slot47.DP_17; __SlotChannel[5] = Slot109.DP_28; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_6; __SlotChannel[2] = Slot14.DP_11; __SlotChannel[3] = Slot112.DP_13; __SlotChannel[4] = Slot47.DP_16; __SlotChannel[5] = Slot109.DP_30; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; __SlotChannel[2] = Slot14.DP_9; __SlotChannel[3] = Slot112.DP_15; __SlotChannel[4] = Slot51.DP_17; __SlotChannel[5] = Slot109.DP_26; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; __SlotChannel[2] = Slot14.DP_7; __SlotChannel[3] = Slot112.DP_9; __SlotChannel[4] = Slot51.DP_19; __SlotChannel[5] = Slot109.DP_25; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; __SlotChannel[2] = Slot14.DP_5; __SlotChannel[3] = Slot112.DP_7; __SlotChannel[4] = Slot51.DP_21; __SlotChannel[5] = Slot109.DP_31; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; __SlotChannel[2] = Slot14.DP_3; __SlotChannel[3] = Slot112.DP_14; __SlotChannel[4] = Slot51.DP_23; __SlotChannel[5] = Slot109.DP_29; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_5; __SlotChannel[2] = Slot14.DP_1; __SlotChannel[3] = Slot112.DP_12; __SlotChannel[4] = Slot51.DP_25; __SlotChannel[5] = Slot109.DP_27; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_7; __SlotChannel[2] = Slot19.DP_9; __SlotChannel[3] = Slot112.DP_10; __SlotChannel[4] = Slot46.DP_30; __SlotChannel[5] = Slot116.DP_30; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_9; __SlotChannel[2] = Slot19.DP_11; __SlotChannel[3] = Slot114.DP_4; __SlotChannel[4] = Slot46.DP_28; __SlotChannel[5] = Slot116.DP_28; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_11; __SlotChannel[2] = Slot19.DP_13; __SlotChannel[3] = Slot114.DP_6; __SlotChannel[4] = Slot46.DP_31; __SlotChannel[5] = Slot116.DP_25; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_3; __SlotChannel[2] = Slot14.DP_15; __SlotChannel[3] = Slot114.DP_8; __SlotChannel[4] = Slot46.DP_29; __SlotChannel[5] = Slot116.DP_31; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_1; __SlotChannel[2] = Slot14.DP_14; __SlotChannel[3] = Slot114.DP_10; __SlotChannel[4] = Slot46.DP_27; __SlotChannel[5] = Slot116.DP_29; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; __SlotChannel[2] = Slot14.DP_12; __SlotChannel[3] = Slot114.DP_12; __SlotChannel[4] = Slot46.DP_25; __SlotChannel[5] = Slot116.DP_27; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_7; __SlotChannel[2] = Slot14.DP_10; __SlotChannel[3] = Slot114.DP_14; __SlotChannel[4] = Slot51.DP_20; __SlotChannel[5] = Slot110.DP_30; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_9; __SlotChannel[2] = Slot14.DP_8; __SlotChannel[3] = Slot114.DP_7; __SlotChannel[4] = Slot51.DP_22; __SlotChannel[5] = Slot110.DP_28; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_11; __SlotChannel[2] = Slot14.DP_6; __SlotChannel[3] = Slot114.DP_9; __SlotChannel[4] = Slot51.DP_24; __SlotChannel[5] = Slot110.DP_26; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_13; __SlotChannel[2] = Slot14.DP_4; __SlotChannel[3] = Slot114.DP_15; __SlotChannel[4] = Slot51.DP_26; __SlotChannel[5] = Slot110.DP_31; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_5; __SlotChannel[2] = Slot14.DP_2; __SlotChannel[3] = Slot114.DP_13; __SlotChannel[4] = Slot51.DP_18; __SlotChannel[5] = Slot110.DP_29; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_3; __SlotChannel[2] = Slot14.DP_0; __SlotChannel[3] = Slot114.DP_11; __SlotChannel[4] = Slot51.DP_16; __SlotChannel[5] = Slot110.DP_27; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_0; __SlotChannel[2] = Slot15.DP_0; __SlotChannel[3] = Slot15.DP_0; __SlotChannel[4] = Slot15.DP_0; __SlotChannel[5] = Slot15.DP_0; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_1; __SlotChannel[2] = Slot15.DP_1; __SlotChannel[3] = Slot15.DP_1; __SlotChannel[4] = Slot15.DP_1; __SlotChannel[5] = Slot15.DP_1; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; __SlotChannel[2] = Slot15.DP_2; __SlotChannel[3] = Slot50.DP_1; __SlotChannel[4] = Slot51.DP_31; __SlotChannel[5] = Slot110.DP_24; }}
	__Background {__Data = (7,1,457,820,544,525,21,3,2,0,510,77,0,0,0,0);}
	__Background {__String = "C8086 DIP";	__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
	__MaxSite = 5;
}
__AdapterBoard EX_parallel_OVI_JIG {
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
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_0; __SlotChannel[2] = Slot15.DP_0; __SlotChannel[3] = Slot15.DP_0; __SlotChannel[4] = Slot15.DP_0; __SlotChannel[5] = Slot15.DP_0; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_1; __SlotChannel[2] = Slot15.DP_1; __SlotChannel[3] = Slot15.DP_1; __SlotChannel[4] = Slot15.DP_1; __SlotChannel[5] = Slot15.DP_1; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; __SlotChannel[2] = Slot15.DP_2; __SlotChannel[3] = Slot48.DP_0; __SlotChannel[4] = Slot79.DP_0; __SlotChannel[5] = Slot112.DP_0; }}
	__Background {__Data = (7,1,457,820,544,525,21,3,2,0,510,77,0,0,0,0);}
	__Background {__String = "C8086 DIP";__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
	__MaxSite = 5;
}
__AdapterBoard EX_parallel_HCOVI_JIG {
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
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_0; __SlotChannel[2] = Slot15.DP_0; __SlotChannel[3] = Slot15.DP_0; __SlotChannel[4] = Slot15.DP_0; __SlotChannel[5] = Slot15.DP_0; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_1; __SlotChannel[2] = Slot15.DP_1; __SlotChannel[3] = Slot15.DP_1; __SlotChannel[4] = Slot15.DP_1; __SlotChannel[5] = Slot15.DP_1; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; __SlotChannel[2] = Slot15.DP_2; __SlotChannel[3] = Slot48.DP_0; __SlotChannel[4] = Slot79.DP_0; __SlotChannel[5] = Slot112.DP_0; }}
	__Background {__Data = (7,1,457,820,544,525,21,3,2,0,510,77,0,0,0,0);}
	__Background {__String = "C8086 DIP";__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
	__MaxSite = 5;
}
__AdapterBoard EX_HCOVI_EXHFAdapter {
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
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot80.DP_0; __SlotChannel[2] = Slot80.DP_0; __SlotChannel[3] = Slot80.DP_0; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot80.DP_1; __SlotChannel[2] = Slot80.DP_1; __SlotChannel[3] = Slot80.DP_1; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot85.DP_0; __SlotChannel[2] = Slot80.DP_2; __SlotChannel[3] = Slot115.DP_1; }}
	__Background {__Data = (7,1,457,820,544,525,21,3,2,0,510,77,0,0,0,0);}
	__Background {__String = "C8086 DIP";       __Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
	__MaxSite = 3;
}
__AdapterBoard MX20c_HCOVI_CX_RAPTOR_JIG {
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
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot14.DP_3; __SlotChannel[2] = Slot14.DP_3; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_3; __SlotChannel[2] = Slot18.DP_3; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_2; __SlotChannel[2] = Slot14.DP_2; }}
	__Background {__Data = (7,1,457,820,544,525,21,3,2,0,510,77,0,0,0,0);}
	__Background {__String = "C8086 DIP";       __Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
	__MaxSite = 2;
}
__AdapterBoard EX18Sites_1FX1_2FX1_6FX1_7FX1_HCOVI {
	__Comment = "C8086 adapter board for FX digital with HCOVI as power supplies by default. This is a pre-wired, 18 site adapter board, 
        designed to test the devices on a native Fusion X-Series tester, in parallel, with mixed digital resources.";
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_13; __SlotChannel[2] = Slot14.DP_13; __SlotChannel[3] = Slot48.DP_13; __SlotChannel[4] = Slot46.DP_13; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_11; __SlotChannel[2] = Slot14.DP_11; __SlotChannel[3] = Slot48.DP_11; __SlotChannel[4] = Slot46.DP_11; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; __SlotChannel[2] = Slot14.DP_7; __SlotChannel[3] = Slot48.DP_5; __SlotChannel[4] = Slot46.DP_7; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; __SlotChannel[2] = Slot14.DP_5; __SlotChannel[3] = Slot48.DP_8; __SlotChannel[4] = Slot46.DP_5; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_7; __SlotChannel[2] = Slot14.DP_8; __SlotChannel[3] = Slot48.DP_7; __SlotChannel[4] = Slot46.DP_8; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_6; __SlotChannel[2] = Slot14.DP_6; __SlotChannel[3] = Slot48.DP_6; __SlotChannel[4] = Slot46.DP_6; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; __SlotChannel[2] = Slot14.DP_4; __SlotChannel[3] = Slot48.DP_4; __SlotChannel[4] = Slot46.DP_4; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_12; __SlotChannel[2] = Slot14.DP_10; __SlotChannel[3] = Slot48.DP_12; __SlotChannel[4] = Slot46.DP_10; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_9; __SlotChannel[2] = Slot14.DP_12; __SlotChannel[3] = Slot48.DP_9; __SlotChannel[4] = Slot46.DP_12; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_10; __SlotChannel[2] = Slot14.DP_9; __SlotChannel[3] = Slot48.DP_10; __SlotChannel[4] = Slot46.DP_9; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_11; __SlotChannel[2] = Slot20.DP_10; __SlotChannel[3] = Slot50.DP_11; __SlotChannel[4] = Slot52.DP_10; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_5; __SlotChannel[2] = Slot20.DP_12; __SlotChannel[3] = Slot50.DP_5; __SlotChannel[4] = Slot52.DP_12; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; __SlotChannel[2] = Slot20.DP_9; __SlotChannel[3] = Slot50.DP_8; __SlotChannel[4] = Slot52.DP_9; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_7; __SlotChannel[2] = Slot20.DP_6; __SlotChannel[3] = Slot50.DP_7; __SlotChannel[4] = Slot52.DP_6; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_4; __SlotChannel[2] = Slot20.DP_4; __SlotChannel[3] = Slot50.DP_4; __SlotChannel[4] = Slot52.DP_4; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_6; __SlotChannel[2] = Slot20.DP_8; __SlotChannel[3] = Slot50.DP_6; __SlotChannel[4] = Slot52.DP_8; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_12; __SlotChannel[2] = Slot20.DP_5; __SlotChannel[3] = Slot50.DP_12; __SlotChannel[4] = Slot52.DP_5; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_9; __SlotChannel[2] = Slot20.DP_7; __SlotChannel[3] = Slot50.DP_9; __SlotChannel[4] = Slot52.DP_7; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; __SlotChannel[2] = GND; __SlotChannel[3] = GND; __SlotChannel[4] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_10; __SlotChannel[2] = Slot20.DP_11; __SlotChannel[3] = Slot50.DP_10; __SlotChannel[4] = Slot52.DP_11; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_12; __SlotChannel[2] = Slot13.DP_11; __SlotChannel[3] = Slot47.DP_12; __SlotChannel[4] = Slot45.DP_11; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_9; __SlotChannel[2] = Slot13.DP_8; __SlotChannel[3] = Slot47.DP_9; __SlotChannel[4] = Slot45.DP_8; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_10; __SlotChannel[2] = Slot13.DP_5; __SlotChannel[3] = Slot47.DP_10; __SlotChannel[4] = Slot45.DP_5; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_6; __SlotChannel[2] = Slot13.DP_7; __SlotChannel[3] = Slot47.DP_6; __SlotChannel[4] = Slot45.DP_7; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_4; __SlotChannel[2] = Slot13.DP_4; __SlotChannel[3] = Slot47.DP_4; __SlotChannel[4] = Slot45.DP_4; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_7; __SlotChannel[2] = Slot13.DP_6; __SlotChannel[3] = Slot47.DP_7; __SlotChannel[4] = Slot45.DP_6; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_8; __SlotChannel[2] = Slot13.DP_12; __SlotChannel[3] = Slot47.DP_8; __SlotChannel[4] = Slot45.DP_12; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_5; __SlotChannel[2] = Slot13.DP_10; __SlotChannel[3] = Slot47.DP_5; __SlotChannel[4] = Slot45.DP_10; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_11; __SlotChannel[2] = Slot13.DP_9; __SlotChannel[3] = Slot47.DP_11; __SlotChannel[4] = Slot45.DP_9; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_9; __SlotChannel[2] = Slot21.DP_10; __SlotChannel[3] = Slot51.DP_9; __SlotChannel[4] = Slot53.DP_10; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_10; __SlotChannel[2] = Slot21.DP_9; __SlotChannel[3] = Slot51.DP_10; __SlotChannel[4] = Slot53.DP_9; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_6; __SlotChannel[2] = Slot21.DP_3; __SlotChannel[3] = Slot51.DP_6; __SlotChannel[4] = Slot53.DP_3; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_3; __SlotChannel[2] = Slot21.DP_6; __SlotChannel[3] = Slot51.DP_3; __SlotChannel[4] = Slot53.DP_6; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_4; __SlotChannel[2] = Slot21.DP_4; __SlotChannel[3] = Slot51.DP_4; __SlotChannel[4] = Slot53.DP_4; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_5; __SlotChannel[2] = Slot21.DP_8; __SlotChannel[3] = Slot51.DP_5; __SlotChannel[4] = Slot53.DP_8; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_8; __SlotChannel[2] = Slot21.DP_7; __SlotChannel[3] = Slot51.DP_8; __SlotChannel[4] = Slot53.DP_7; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_7; __SlotChannel[2] = Slot21.DP_5; __SlotChannel[3] = Slot51.DP_7; __SlotChannel[4] = Slot53.DP_5; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_11; __SlotChannel[2] = Slot21.DP_11; __SlotChannel[3] = Slot51.DP_11; __SlotChannel[4] = Slot53.DP_11; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_15; __SlotChannel[2] = Slot16.DP_15; __SlotChannel[3] = Slot16.DP_15; __SlotChannel[4] = Slot16.DP_15; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_14; __SlotChannel[2] = Slot16.DP_14; __SlotChannel[3] = Slot16.DP_14; __SlotChannel[4] = Slot16.DP_14; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; __SlotChannel[2] = Slot13.DP_1; __SlotChannel[3] = Slot47.DP_2; __SlotChannel[4] = Slot52.DP_3; }}
	__Background {__Data = (7,1,457,820,544,525,21,3,2,0,510,77,0,0,0,0);}
	__Background {__String = "C8086 DIP";__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
	__MaxSite = 4;
}
__AdapterBoard EX18Sites_1FXHV_2FXHV_6FXHV_7FXHV_HCOVI {
	__Comment = "C8086 adapter board for FX digital with HCOVI as power supplies by default. This is a pre-wired, 18 site adapter board, 
        designed to test the devices on a native Fusion X-Series tester, in parallel, with mixed digital resources.";
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_13; __SlotChannel[2] = Slot14.DP_13; __SlotChannel[3] = Slot48.DP_13; __SlotChannel[4] = Slot46.DP_13; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_11; __SlotChannel[2] = Slot14.DP_11; __SlotChannel[3] = Slot48.DP_11; __SlotChannel[4] = Slot46.DP_11; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; __SlotChannel[2] = Slot14.DP_7; __SlotChannel[3] = Slot48.DP_5; __SlotChannel[4] = Slot46.DP_7; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; __SlotChannel[2] = Slot14.DP_5; __SlotChannel[3] = Slot48.DP_8; __SlotChannel[4] = Slot46.DP_5; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_7; __SlotChannel[2] = Slot14.DP_8; __SlotChannel[3] = Slot48.DP_7; __SlotChannel[4] = Slot46.DP_8; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_6; __SlotChannel[2] = Slot14.DP_6; __SlotChannel[3] = Slot48.DP_6; __SlotChannel[4] = Slot46.DP_6; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; __SlotChannel[2] = Slot14.DP_4; __SlotChannel[3] = Slot48.DP_4; __SlotChannel[4] = Slot46.DP_4; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_12; __SlotChannel[2] = Slot14.DP_10; __SlotChannel[3] = Slot48.DP_12; __SlotChannel[4] = Slot46.DP_10; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_9; __SlotChannel[2] = Slot14.DP_12; __SlotChannel[3] = Slot48.DP_9; __SlotChannel[4] = Slot46.DP_12; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_10; __SlotChannel[2] = Slot14.DP_9; __SlotChannel[3] = Slot48.DP_10; __SlotChannel[4] = Slot46.DP_9; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_11; __SlotChannel[2] = Slot20.DP_10; __SlotChannel[3] = Slot50.DP_11; __SlotChannel[4] = Slot52.DP_10; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_5; __SlotChannel[2] = Slot20.DP_12; __SlotChannel[3] = Slot50.DP_5; __SlotChannel[4] = Slot52.DP_12; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; __SlotChannel[2] = Slot20.DP_9; __SlotChannel[3] = Slot50.DP_8; __SlotChannel[4] = Slot52.DP_9; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_7; __SlotChannel[2] = Slot20.DP_6; __SlotChannel[3] = Slot50.DP_7; __SlotChannel[4] = Slot52.DP_6; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_4; __SlotChannel[2] = Slot20.DP_4; __SlotChannel[3] = Slot50.DP_4; __SlotChannel[4] = Slot52.DP_4; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_6; __SlotChannel[2] = Slot20.DP_8; __SlotChannel[3] = Slot50.DP_6; __SlotChannel[4] = Slot52.DP_8; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_12; __SlotChannel[2] = Slot20.DP_5; __SlotChannel[3] = Slot50.DP_12; __SlotChannel[4] = Slot52.DP_5; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_9; __SlotChannel[2] = Slot20.DP_7; __SlotChannel[3] = Slot50.DP_9; __SlotChannel[4] = Slot52.DP_7; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; __SlotChannel[2] = GND; __SlotChannel[3] = GND; __SlotChannel[4] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_10; __SlotChannel[2] = Slot20.DP_11; __SlotChannel[3] = Slot50.DP_10; __SlotChannel[4] = Slot52.DP_11; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_12; __SlotChannel[2] = Slot13.DP_11; __SlotChannel[3] = Slot47.DP_12; __SlotChannel[4] = Slot45.DP_11; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_9; __SlotChannel[2] = Slot13.DP_8; __SlotChannel[3] = Slot47.DP_9; __SlotChannel[4] = Slot45.DP_8; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_10; __SlotChannel[2] = Slot13.DP_5; __SlotChannel[3] = Slot47.DP_10; __SlotChannel[4] = Slot45.DP_5; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_6; __SlotChannel[2] = Slot13.DP_7; __SlotChannel[3] = Slot47.DP_6; __SlotChannel[4] = Slot45.DP_7; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_4; __SlotChannel[2] = Slot13.DP_4; __SlotChannel[3] = Slot47.DP_4; __SlotChannel[4] = Slot45.DP_4; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_7; __SlotChannel[2] = Slot13.DP_6; __SlotChannel[3] = Slot47.DP_7; __SlotChannel[4] = Slot45.DP_6; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_8; __SlotChannel[2] = Slot13.DP_12; __SlotChannel[3] = Slot47.DP_8; __SlotChannel[4] = Slot45.DP_12; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_5; __SlotChannel[2] = Slot13.DP_10; __SlotChannel[3] = Slot47.DP_5; __SlotChannel[4] = Slot45.DP_10; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_11; __SlotChannel[2] = Slot13.DP_9; __SlotChannel[3] = Slot47.DP_11; __SlotChannel[4] = Slot45.DP_9; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_9; __SlotChannel[2] = Slot21.DP_10; __SlotChannel[3] = Slot51.DP_9; __SlotChannel[4] = Slot53.DP_10; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_10; __SlotChannel[2] = Slot21.DP_9; __SlotChannel[3] = Slot51.DP_10; __SlotChannel[4] = Slot53.DP_9; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_6; __SlotChannel[2] = Slot21.DP_3; __SlotChannel[3] = Slot51.DP_6; __SlotChannel[4] = Slot53.DP_3; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_3; __SlotChannel[2] = Slot21.DP_6; __SlotChannel[3] = Slot51.DP_3; __SlotChannel[4] = Slot53.DP_6; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_4; __SlotChannel[2] = Slot21.DP_4; __SlotChannel[3] = Slot51.DP_4; __SlotChannel[4] = Slot53.DP_4; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_5; __SlotChannel[2] = Slot21.DP_8; __SlotChannel[3] = Slot51.DP_5; __SlotChannel[4] = Slot53.DP_8; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_8; __SlotChannel[2] = Slot21.DP_7; __SlotChannel[3] = Slot51.DP_8; __SlotChannel[4] = Slot53.DP_7; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_7; __SlotChannel[2] = Slot21.DP_5; __SlotChannel[3] = Slot51.DP_7; __SlotChannel[4] = Slot53.DP_5; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_11; __SlotChannel[2] = Slot21.DP_11; __SlotChannel[3] = Slot51.DP_11; __SlotChannel[4] = Slot53.DP_11; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_15; __SlotChannel[2] = Slot16.DP_15; __SlotChannel[3] = Slot16.DP_15; __SlotChannel[4] = Slot16.DP_15; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_14; __SlotChannel[2] = Slot16.DP_14; __SlotChannel[3] = Slot16.DP_14; __SlotChannel[4] = Slot16.DP_14; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; __SlotChannel[2] = Slot13.DP_1; __SlotChannel[3] = Slot47.DP_2; __SlotChannel[4] = Slot52.DP_3; }}
	__Background {__Data = (7,1,457,820,544,525,21,3,2,0,510,77,0,0,0,0);}
	__Background {__String = "C8086 DIP";__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
	__MaxSite = 4;
}
__AdapterBoard EX18Sites_1FXHV_HCOVI {
	__Comment = "C8086 adapter board for FX digital with HCOVI as power supplies by default. This is a pre-wired, 18 site adapter board, 
        designed to test the devices on a native Fusion X-Series tester, in parallel, with mixed digital resources.";
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_13; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_11; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_7; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_6; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_12; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_9; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_10; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_11; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_5; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_7; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_4; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_6; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_12; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_9; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_10; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_12; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_9; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_10; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_6; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_4; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_7; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_8; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_5; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_11; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_9; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_10; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_6; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_3; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_4; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_5; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_8; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_7; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_11; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_15; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_14; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID_HV; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; }}
	__Background {__Data = (7,1,457,820,544,525,21,3,2,0,510,77,0,0,0,0);}
	__Background {__String = "C8086 DIP";__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
	__MaxSite = 1;
}
__AdapterBoard EX18Sites_3FXHD_4FXHD_8FXHD_9FXHD_HCOVI {
	__Comment = "C8086 adapter board for FXHD digital with HCOVI as power supplies by default. This is a pre-wired, 18 site adapter board, 
        designed to test the devices on a native Fusion X-Series tester, in parallel, with mixed digital resources.";
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_29; __SlotChannel[2] = Slot14.DP_29; __SlotChannel[3] = Slot48.DP_29; __SlotChannel[4] = Slot46.DP_29; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_23; __SlotChannel[2] = Slot14.DP_25; __SlotChannel[3] = Slot48.DP_23; __SlotChannel[4] = Slot46.DP_25; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_26; __SlotChannel[2] = Slot14.DP_26; __SlotChannel[3] = Slot48.DP_26; __SlotChannel[4] = Slot46.DP_26; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_25; __SlotChannel[2] = Slot14.DP_23; __SlotChannel[3] = Slot48.DP_25; __SlotChannel[4] = Slot46.DP_23; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_20; __SlotChannel[2] = Slot14.DP_20; __SlotChannel[3] = Slot48.DP_20; __SlotChannel[4] = Slot46.DP_20; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_22; __SlotChannel[2] = Slot14.DP_22; __SlotChannel[3] = Slot48.DP_22; __SlotChannel[4] = Slot46.DP_22; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_21; __SlotChannel[2] = Slot14.DP_21; __SlotChannel[3] = Slot48.DP_21; __SlotChannel[4] = Slot46.DP_21; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_24; __SlotChannel[2] = Slot14.DP_24; __SlotChannel[3] = Slot48.DP_24; __SlotChannel[4] = Slot46.DP_24; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_27; __SlotChannel[2] = Slot14.DP_28; __SlotChannel[3] = Slot48.DP_27; __SlotChannel[4] = Slot46.DP_28; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_28; __SlotChannel[2] = Slot14.DP_27; __SlotChannel[3] = Slot48.DP_28; __SlotChannel[4] = Slot46.DP_27; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_25; __SlotChannel[2] = Slot20.DP_26; __SlotChannel[3] = Slot50.DP_25; __SlotChannel[4] = Slot52.DP_26; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_26; __SlotChannel[2] = Slot20.DP_25; __SlotChannel[3] = Slot50.DP_26; __SlotChannel[4] = Slot52.DP_25; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_23; __SlotChannel[2] = Slot20.DP_23; __SlotChannel[3] = Slot50.DP_23; __SlotChannel[4] = Slot52.DP_23; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_20; __SlotChannel[2] = Slot20.DP_20; __SlotChannel[3] = Slot50.DP_20; __SlotChannel[4] = Slot52.DP_20; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_22; __SlotChannel[2] = Slot20.DP_22; __SlotChannel[3] = Slot50.DP_22; __SlotChannel[4] = Slot52.DP_22; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_21; __SlotChannel[2] = Slot20.DP_21; __SlotChannel[3] = Slot50.DP_21; __SlotChannel[4] = Slot52.DP_21; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_24; __SlotChannel[2] = Slot20.DP_24; __SlotChannel[3] = Slot50.DP_24; __SlotChannel[4] = Slot52.DP_24; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_27; __SlotChannel[2] = Slot20.DP_28; __SlotChannel[3] = Slot50.DP_27; __SlotChannel[4] = Slot52.DP_28; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; __SlotChannel[2] = GND; __SlotChannel[3] = GND; __SlotChannel[4] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_28; __SlotChannel[2] = Slot20.DP_27; __SlotChannel[3] = Slot50.DP_28; __SlotChannel[4] = Slot52.DP_27; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_27; __SlotChannel[2] = Slot13.DP_27; __SlotChannel[3] = Slot47.DP_27; __SlotChannel[4] = Slot45.DP_27; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_28; __SlotChannel[2] = Slot13.DP_28; __SlotChannel[3] = Slot47.DP_28; __SlotChannel[4] = Slot45.DP_28; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_24; __SlotChannel[2] = Slot13.DP_22; __SlotChannel[3] = Slot47.DP_24; __SlotChannel[4] = Slot45.DP_22; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_21; __SlotChannel[2] = Slot13.DP_21; __SlotChannel[3] = Slot47.DP_21; __SlotChannel[4] = Slot45.DP_21; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_22; __SlotChannel[2] = Slot13.DP_24; __SlotChannel[3] = Slot47.DP_22; __SlotChannel[4] = Slot45.DP_24; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_20; __SlotChannel[2] = Slot13.DP_20; __SlotChannel[3] = Slot47.DP_20; __SlotChannel[4] = Slot45.DP_20; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_23; __SlotChannel[2] = Slot13.DP_23; __SlotChannel[3] = Slot47.DP_23; __SlotChannel[4] = Slot45.DP_23; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_26; __SlotChannel[2] = Slot13.DP_26; __SlotChannel[3] = Slot47.DP_26; __SlotChannel[4] = Slot45.DP_26; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_25; __SlotChannel[2] = Slot13.DP_25; __SlotChannel[3] = Slot47.DP_25; __SlotChannel[4] = Slot45.DP_25; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_27; __SlotChannel[2] = Slot21.DP_27; __SlotChannel[3] = Slot51.DP_27; __SlotChannel[4] = Slot53.DP_27; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_24; __SlotChannel[2] = Slot21.DP_24; __SlotChannel[3] = Slot51.DP_24; __SlotChannel[4] = Slot53.DP_24; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_21; __SlotChannel[2] = Slot21.DP_21; __SlotChannel[3] = Slot51.DP_21; __SlotChannel[4] = Slot53.DP_21; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_22; __SlotChannel[2] = Slot21.DP_22; __SlotChannel[3] = Slot51.DP_22; __SlotChannel[4] = Slot53.DP_22; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_20; __SlotChannel[2] = Slot21.DP_20; __SlotChannel[3] = Slot51.DP_20; __SlotChannel[4] = Slot53.DP_20; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_19; __SlotChannel[2] = Slot21.DP_19; __SlotChannel[3] = Slot51.DP_19; __SlotChannel[4] = Slot53.DP_19; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_23; __SlotChannel[2] = Slot21.DP_23; __SlotChannel[3] = Slot51.DP_23; __SlotChannel[4] = Slot53.DP_23; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_26; __SlotChannel[2] = Slot21.DP_26; __SlotChannel[3] = Slot51.DP_26; __SlotChannel[4] = Slot53.DP_26; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_25; __SlotChannel[2] = Slot21.DP_25; __SlotChannel[3] = Slot51.DP_25; __SlotChannel[4] = Slot53.DP_25; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_15; __SlotChannel[2] = Slot16.DP_15; __SlotChannel[3] = Slot16.DP_15; __SlotChannel[4] = Slot16.DP_15; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_14; __SlotChannel[2] = Slot16.DP_14; __SlotChannel[3] = Slot16.DP_14; __SlotChannel[4] = Slot16.DP_14; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_16; __SlotChannel[2] = Slot20.DP_17; __SlotChannel[3] = Slot50.DP_18; __SlotChannel[4] = Slot45.DP_19; }}
	__Background {__Data = (7,1,457,820,544,525,21,3,2,0,510,77,0,0,0,0);}
	__Background {__String = "C8086 DIP";__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
	__MaxSite = 4;
}
__AdapterBoard EX18Sites_5FXHS_10FXHS_HCOVI {
	__Comment = "C8086 adapter board for FXHS digital with HCOVI as power supplies by default. This is a pre-wired, 18 site adapter board, 
        designed to test the devices on a native Fusion X-Series tester, in parallel, with mixed digital resources.";
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot14.DP_12; __SlotChannel[2] = Slot46.DP_12; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot14.DP_13; __SlotChannel[2] = Slot46.DP_13; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot14.DP_10; __SlotChannel[2] = Slot46.DP_10; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot14.DP_11; __SlotChannel[2] = Slot46.DP_11; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot14.DP_8; __SlotChannel[2] = Slot46.DP_8; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot14.DP_9; __SlotChannel[2] = Slot46.DP_9; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot14.DP_6; __SlotChannel[2] = Slot46.DP_6; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot14.DP_7; __SlotChannel[2] = Slot46.DP_7; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot14.DP_4; __SlotChannel[2] = Slot46.DP_4; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot14.DP_5; __SlotChannel[2] = Slot46.DP_5; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot20.DP_5; __SlotChannel[2] = Slot52.DP_5; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot20.DP_4; __SlotChannel[2] = Slot52.DP_4; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot20.DP_7; __SlotChannel[2] = Slot52.DP_7; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot20.DP_6; __SlotChannel[2] = Slot52.DP_6; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot20.DP_9; __SlotChannel[2] = Slot52.DP_9; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot20.DP_8; __SlotChannel[2] = Slot52.DP_8; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot20.DP_11; __SlotChannel[2] = Slot52.DP_11; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot20.DP_10; __SlotChannel[2] = Slot52.DP_10; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; __SlotChannel[2] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot20.DP_12; __SlotChannel[2] = Slot52.DP_12; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot13.DP_12; __SlotChannel[2] = Slot45.DP_12; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot13.DP_10; __SlotChannel[2] = Slot45.DP_10; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot13.DP_11; __SlotChannel[2] = Slot45.DP_11; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot13.DP_8; __SlotChannel[2] = Slot45.DP_8; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot13.DP_9; __SlotChannel[2] = Slot45.DP_9; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot13.DP_6; __SlotChannel[2] = Slot45.DP_6; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot13.DP_7; __SlotChannel[2] = Slot45.DP_7; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot13.DP_4; __SlotChannel[2] = Slot45.DP_4; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot13.DP_5; __SlotChannel[2] = Slot45.DP_5; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot21.DP_11; __SlotChannel[2] = Slot53.DP_11; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot21.DP_10; __SlotChannel[2] = Slot53.DP_10; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot21.DP_9; __SlotChannel[2] = Slot53.DP_9; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot21.DP_8; __SlotChannel[2] = Slot53.DP_8; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot21.DP_7; __SlotChannel[2] = Slot53.DP_7; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot21.DP_6; __SlotChannel[2] = Slot53.DP_6; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot21.DP_5; __SlotChannel[2] = Slot53.DP_5; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot21.DP_4; __SlotChannel[2] = Slot53.DP_4; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot21.DP_3; __SlotChannel[2] = Slot53.DP_3; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_15; __SlotChannel[2] = Slot16.DP_15; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_14; __SlotChannel[2] = Slot16.DP_14; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot13.DP_0; __SlotChannel[2] = Slot52.DP_1; }}
	__Background {__Data = (7,1,457,820,544,525,21,3,2,0,510,77,0,0,0,0);}
	__Background {__String = "C8086 DIP";__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
	__MaxSite = 2;
}
__AdapterBoard EX18Sites_1FX1_2FX1_6FX1_7FX1_OVI {
	__Comment = "C8086 adapter board for FX digital with OVI as power supplies by default. This is a pre-wired, 18 site adapter board, 
        designed to test the devices on a native Fusion X-Series tester, in parallel, with mixed digital resources.";
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_13; __SlotChannel[2] = Slot14.DP_13; __SlotChannel[3] = Slot48.DP_13; __SlotChannel[4] = Slot46.DP_13; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_11; __SlotChannel[2] = Slot14.DP_11; __SlotChannel[3] = Slot48.DP_11; __SlotChannel[4] = Slot46.DP_11; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; __SlotChannel[2] = Slot14.DP_7; __SlotChannel[3] = Slot48.DP_5; __SlotChannel[4] = Slot46.DP_7; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; __SlotChannel[2] = Slot14.DP_5; __SlotChannel[3] = Slot48.DP_8; __SlotChannel[4] = Slot46.DP_5; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_7; __SlotChannel[2] = Slot14.DP_8; __SlotChannel[3] = Slot48.DP_7; __SlotChannel[4] = Slot46.DP_8; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_6; __SlotChannel[2] = Slot14.DP_6; __SlotChannel[3] = Slot48.DP_6; __SlotChannel[4] = Slot46.DP_6; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; __SlotChannel[2] = Slot14.DP_4; __SlotChannel[3] = Slot48.DP_4; __SlotChannel[4] = Slot46.DP_4; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_12; __SlotChannel[2] = Slot14.DP_10; __SlotChannel[3] = Slot48.DP_12; __SlotChannel[4] = Slot46.DP_10; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_9; __SlotChannel[2] = Slot14.DP_12; __SlotChannel[3] = Slot48.DP_9; __SlotChannel[4] = Slot46.DP_12; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_10; __SlotChannel[2] = Slot14.DP_9; __SlotChannel[3] = Slot48.DP_10; __SlotChannel[4] = Slot46.DP_9; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_11; __SlotChannel[2] = Slot20.DP_10; __SlotChannel[3] = Slot50.DP_11; __SlotChannel[4] = Slot52.DP_10; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_5; __SlotChannel[2] = Slot20.DP_12; __SlotChannel[3] = Slot50.DP_5; __SlotChannel[4] = Slot52.DP_12; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; __SlotChannel[2] = Slot20.DP_9; __SlotChannel[3] = Slot50.DP_8; __SlotChannel[4] = Slot52.DP_9; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_7; __SlotChannel[2] = Slot20.DP_6; __SlotChannel[3] = Slot50.DP_7; __SlotChannel[4] = Slot52.DP_6; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_4; __SlotChannel[2] = Slot20.DP_4; __SlotChannel[3] = Slot50.DP_4; __SlotChannel[4] = Slot52.DP_4; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_6; __SlotChannel[2] = Slot20.DP_8; __SlotChannel[3] = Slot50.DP_6; __SlotChannel[4] = Slot52.DP_8; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_12; __SlotChannel[2] = Slot20.DP_5; __SlotChannel[3] = Slot50.DP_12; __SlotChannel[4] = Slot52.DP_5; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_9; __SlotChannel[2] = Slot20.DP_7; __SlotChannel[3] = Slot50.DP_9; __SlotChannel[4] = Slot52.DP_7; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; __SlotChannel[2] = GND; __SlotChannel[3] = GND; __SlotChannel[4] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_10; __SlotChannel[2] = Slot20.DP_11; __SlotChannel[3] = Slot50.DP_10; __SlotChannel[4] = Slot52.DP_11; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_12; __SlotChannel[2] = Slot13.DP_11; __SlotChannel[3] = Slot47.DP_12; __SlotChannel[4] = Slot45.DP_11; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_9; __SlotChannel[2] = Slot13.DP_8; __SlotChannel[3] = Slot47.DP_9; __SlotChannel[4] = Slot45.DP_8; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_10; __SlotChannel[2] = Slot13.DP_5; __SlotChannel[3] = Slot47.DP_10; __SlotChannel[4] = Slot45.DP_5; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_6; __SlotChannel[2] = Slot13.DP_7; __SlotChannel[3] = Slot47.DP_6; __SlotChannel[4] = Slot45.DP_7; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_4; __SlotChannel[2] = Slot13.DP_4; __SlotChannel[3] = Slot47.DP_4; __SlotChannel[4] = Slot45.DP_4; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_7; __SlotChannel[2] = Slot13.DP_6; __SlotChannel[3] = Slot47.DP_7; __SlotChannel[4] = Slot45.DP_6; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_8; __SlotChannel[2] = Slot13.DP_12; __SlotChannel[3] = Slot47.DP_8; __SlotChannel[4] = Slot45.DP_12; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_5; __SlotChannel[2] = Slot13.DP_10; __SlotChannel[3] = Slot47.DP_5; __SlotChannel[4] = Slot45.DP_10; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_11; __SlotChannel[2] = Slot13.DP_9; __SlotChannel[3] = Slot47.DP_11; __SlotChannel[4] = Slot45.DP_9; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_9; __SlotChannel[2] = Slot21.DP_10; __SlotChannel[3] = Slot51.DP_9; __SlotChannel[4] = Slot53.DP_10; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_10; __SlotChannel[2] = Slot21.DP_9; __SlotChannel[3] = Slot51.DP_10; __SlotChannel[4] = Slot53.DP_9; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_6; __SlotChannel[2] = Slot21.DP_3; __SlotChannel[3] = Slot51.DP_6; __SlotChannel[4] = Slot53.DP_3; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_3; __SlotChannel[2] = Slot21.DP_6; __SlotChannel[3] = Slot51.DP_3; __SlotChannel[4] = Slot53.DP_6; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_4; __SlotChannel[2] = Slot21.DP_4; __SlotChannel[3] = Slot51.DP_4; __SlotChannel[4] = Slot53.DP_4; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_5; __SlotChannel[2] = Slot21.DP_8; __SlotChannel[3] = Slot51.DP_5; __SlotChannel[4] = Slot53.DP_8; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_8; __SlotChannel[2] = Slot21.DP_7; __SlotChannel[3] = Slot51.DP_8; __SlotChannel[4] = Slot53.DP_7; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_7; __SlotChannel[2] = Slot21.DP_5; __SlotChannel[3] = Slot51.DP_7; __SlotChannel[4] = Slot53.DP_5; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_11; __SlotChannel[2] = Slot21.DP_11; __SlotChannel[3] = Slot51.DP_11; __SlotChannel[4] = Slot53.DP_11; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_15; __SlotChannel[2] = Slot16.DP_15; __SlotChannel[3] = Slot16.DP_15; __SlotChannel[4] = Slot16.DP_15; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_14; __SlotChannel[2] = Slot16.DP_14; __SlotChannel[3] = Slot16.DP_14; __SlotChannel[4] = Slot16.DP_14; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; __SlotChannel[2] = Slot13.DP_1; __SlotChannel[3] = Slot47.DP_2; __SlotChannel[4] = Slot52.DP_3; }}
	__Background { __Data = (7,1,457,820,544,525,21,3,2,0,510,77,0,0,0,0); }
	__Background { __String = "C8086 DIP"; __Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1); }
	__Background { __Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0); }
	__MaxSite = 4;
}
__AdapterBoard EX18Sites_1FX1_2FX1_6FX1_7FX1_VI16B {
	__Comment = "C8086 adapter board for FX digital with VI16B as power supplies by default. This is a pre-wired, 18 site adapter board, 
        designed to test the devices on a native Fusion X-Series tester, in parallel, with mixed digital resources.";
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_13; __SlotChannel[2] = Slot14.DP_13; __SlotChannel[3] = Slot48.DP_13; __SlotChannel[4] = Slot46.DP_13; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_11; __SlotChannel[2] = Slot14.DP_11; __SlotChannel[3] = Slot48.DP_11; __SlotChannel[4] = Slot46.DP_11; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; __SlotChannel[2] = Slot14.DP_7; __SlotChannel[3] = Slot48.DP_5; __SlotChannel[4] = Slot46.DP_7; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; __SlotChannel[2] = Slot14.DP_5; __SlotChannel[3] = Slot48.DP_8; __SlotChannel[4] = Slot46.DP_5; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_7; __SlotChannel[2] = Slot14.DP_8; __SlotChannel[3] = Slot48.DP_7; __SlotChannel[4] = Slot46.DP_8; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_6; __SlotChannel[2] = Slot14.DP_6; __SlotChannel[3] = Slot48.DP_6; __SlotChannel[4] = Slot46.DP_6; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; __SlotChannel[2] = Slot14.DP_4; __SlotChannel[3] = Slot48.DP_4; __SlotChannel[4] = Slot46.DP_4; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_12; __SlotChannel[2] = Slot14.DP_10; __SlotChannel[3] = Slot48.DP_12; __SlotChannel[4] = Slot46.DP_10; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_9; __SlotChannel[2] = Slot14.DP_12; __SlotChannel[3] = Slot48.DP_9; __SlotChannel[4] = Slot46.DP_12; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_10; __SlotChannel[2] = Slot14.DP_9; __SlotChannel[3] = Slot48.DP_10; __SlotChannel[4] = Slot46.DP_9; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_11; __SlotChannel[2] = Slot20.DP_10; __SlotChannel[3] = Slot50.DP_11; __SlotChannel[4] = Slot52.DP_10; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_5; __SlotChannel[2] = Slot20.DP_12; __SlotChannel[3] = Slot50.DP_5; __SlotChannel[4] = Slot52.DP_12; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; __SlotChannel[2] = Slot20.DP_9; __SlotChannel[3] = Slot50.DP_8; __SlotChannel[4] = Slot52.DP_9; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_7; __SlotChannel[2] = Slot20.DP_6; __SlotChannel[3] = Slot50.DP_7; __SlotChannel[4] = Slot52.DP_6; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_4; __SlotChannel[2] = Slot20.DP_4; __SlotChannel[3] = Slot50.DP_4; __SlotChannel[4] = Slot52.DP_4; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_6; __SlotChannel[2] = Slot20.DP_8; __SlotChannel[3] = Slot50.DP_6; __SlotChannel[4] = Slot52.DP_8; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_12; __SlotChannel[2] = Slot20.DP_5; __SlotChannel[3] = Slot50.DP_12; __SlotChannel[4] = Slot52.DP_5; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_9; __SlotChannel[2] = Slot20.DP_7; __SlotChannel[3] = Slot50.DP_9; __SlotChannel[4] = Slot52.DP_7; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; __SlotChannel[2] = GND; __SlotChannel[3] = GND; __SlotChannel[4] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_10; __SlotChannel[2] = Slot20.DP_11; __SlotChannel[3] = Slot50.DP_10; __SlotChannel[4] = Slot52.DP_11; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_12; __SlotChannel[2] = Slot13.DP_11; __SlotChannel[3] = Slot47.DP_12; __SlotChannel[4] = Slot45.DP_11; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_9; __SlotChannel[2] = Slot13.DP_8; __SlotChannel[3] = Slot47.DP_9; __SlotChannel[4] = Slot45.DP_8; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_10; __SlotChannel[2] = Slot13.DP_5; __SlotChannel[3] = Slot47.DP_10; __SlotChannel[4] = Slot45.DP_5; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_6; __SlotChannel[2] = Slot13.DP_7; __SlotChannel[3] = Slot47.DP_6; __SlotChannel[4] = Slot45.DP_7; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_4; __SlotChannel[2] = Slot13.DP_4; __SlotChannel[3] = Slot47.DP_4; __SlotChannel[4] = Slot45.DP_4; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_7; __SlotChannel[2] = Slot13.DP_6; __SlotChannel[3] = Slot47.DP_7; __SlotChannel[4] = Slot45.DP_6; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_8; __SlotChannel[2] = Slot13.DP_12; __SlotChannel[3] = Slot47.DP_8; __SlotChannel[4] = Slot45.DP_12; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_5; __SlotChannel[2] = Slot13.DP_10; __SlotChannel[3] = Slot47.DP_5; __SlotChannel[4] = Slot45.DP_10; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_11; __SlotChannel[2] = Slot13.DP_9; __SlotChannel[3] = Slot47.DP_11; __SlotChannel[4] = Slot45.DP_9; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_9; __SlotChannel[2] = Slot21.DP_10; __SlotChannel[3] = Slot51.DP_9; __SlotChannel[4] = Slot53.DP_10; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_10; __SlotChannel[2] = Slot21.DP_9; __SlotChannel[3] = Slot51.DP_10; __SlotChannel[4] = Slot53.DP_9; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_6; __SlotChannel[2] = Slot21.DP_3; __SlotChannel[3] = Slot51.DP_6; __SlotChannel[4] = Slot53.DP_3; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_3; __SlotChannel[2] = Slot21.DP_6; __SlotChannel[3] = Slot51.DP_3; __SlotChannel[4] = Slot53.DP_6; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_4; __SlotChannel[2] = Slot21.DP_4; __SlotChannel[3] = Slot51.DP_4; __SlotChannel[4] = Slot53.DP_4; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_5; __SlotChannel[2] = Slot21.DP_8; __SlotChannel[3] = Slot51.DP_5; __SlotChannel[4] = Slot53.DP_8; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_8; __SlotChannel[2] = Slot21.DP_7; __SlotChannel[3] = Slot51.DP_8; __SlotChannel[4] = Slot53.DP_7; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_7; __SlotChannel[2] = Slot21.DP_5; __SlotChannel[3] = Slot51.DP_7; __SlotChannel[4] = Slot53.DP_5; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot19.DP_11; __SlotChannel[2] = Slot21.DP_11; __SlotChannel[3] = Slot51.DP_11; __SlotChannel[4] = Slot53.DP_11; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_15; __SlotChannel[2] = Slot16.DP_15; __SlotChannel[3] = Slot16.DP_15; __SlotChannel[4] = Slot16.DP_15; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_14; __SlotChannel[2] = Slot16.DP_14; __SlotChannel[3] = Slot16.DP_14; __SlotChannel[4] = Slot16.DP_14; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; __SlotChannel[2] = Slot13.DP_1; __SlotChannel[3] = Slot47.DP_2; __SlotChannel[4] = Slot52.DP_3; }}
	__Background { __Data = (7,1,457,820,544,525,21,3,2,0,510,77,0,0,0,0); }
	__Background { __String = "C8086 DIP"; __Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1); }
	__Background { __Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0); }
	__MaxSite = 4;
}
__AdapterBoard Probe_card {
	__Comment = "C8086 probe card.";
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (354,0); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (223,0); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_9; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (31,119); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_10; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (23,247); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_11; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (23,361); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_12; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (23,488); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_13; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (23,605); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_14; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (23,719); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_15; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (23,846); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_1; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (23,964); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_2; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (23,1081); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_3; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (23,1198); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_10; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (117,1325); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_9; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (244,1325); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (361,1325); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_7; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (475,1325); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_6; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (605,1325); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_5; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (719,1325); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_4; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (889,1325); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1054,1327); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_11; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1176,1327); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_12; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1298,1329); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_13; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1217); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_14; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1098); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_0; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,978); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_1; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,859); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_2; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,743); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_3; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,624); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_4; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,505); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_5; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,385); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_6; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,266); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_7; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,135); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1336,0); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1217,0); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1098,0); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (978,0); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_7; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (847,0); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_6; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (728,0); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1813,1207); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_9; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1813,1321); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_8; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1813,1435); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; }}
	__Background {__String = "C8086 dice";	__Data = (27,0,697,672,85,18,16,3,1,5,0,0,0,0,0,1);}
}
__PinGroup AD_bus 
{
	__Group = __Expression { __String = "AD15+AD14+AD13+AD12+AD11+AD10+AD9+AD8+AD7+AD6+AD5+AD4+AD3+AD2+AD1+AD0 "; }
}
__PinGroup AD_even 
{
	__Group = __Expression { __String = "AD14+AD12+AD10+AD8+AD6+AD4+AD2+AD0"; }
}
__PinGroup AD_odd 
{
	__Group = __Expression { __String = "AD15+AD13+AD11+AD9+AD7+AD5+AD3+AD1"; }
}
__PinGroup All_bids 
{
	__Group = __Expression { __String = "AD_bus+RQ_gnt"; }
}
__PinGroup All_ins 
{
	__Group = __Expression { __String = "Ins+Async"; }
}
__PinGroup All_outs 
{
	__Group = __Expression { __String = "QS+Stats+BHE_stats+Lock+RD"; }
}
__PinGroup All_pins 
{
	__Group = __Expression { __String = "All_ins+All_outs+All_bids"; }
}
__PinGroup Async 
{
	__Group = __Expression { __String = "NMI+INTR+Test0"; }
}
__PinGroup BHE_stats 
{
	__Group = __Expression { __String = "BHE_S7+A19_S6+A18_S5+A17_S4+A16_S3"; }
}
__PinGroup Ins 
{
	__Group = __Expression { __String = "Clk+RES+Ready+MN_MX"; }
}
__PinGroup QS 
{
	__Group = __Expression { __String = "QS1+QS0"; }
}
__PinGroup RQ_gnt 
{
	__Group = __Expression { __String = "RQ_GT1+RQ_GT0"; }
}
__PinGroup Stats 
{
	__Group = __Expression { __String = "S0+S1+S2"; }
}
__BinMap Hand_test 
{
    __Bin Pass_7MHz = 1;
    __Bin Pass_5MHz = 2;
    __Bin Pass_4MHz = 3;
    __Bin Fail_pin_opens = 4;
    __Bin Fail_power_opens = 4;
    __Bin Fail_pin_shorts = 5;
    __Bin Fail_power_shorts = 5;
    __Bin Fail_static_IDD = 7;
    __Bin Fail_In_lkg = 6;
    __Bin Fail_functional = 7;
    __Bin Fail_levels = 7;
    __Bin Fail_Out_lkg = 6;
    __Bin Fail_Out_levels = 6;
    __Bin Fail_cap_diff = 7;
    __Bin Fail_freq = 7;
    __Bin Fail_microflows = 8;
    __Bin Fail_high_speed = 7;
    __Bin Fail_timing = 6;
    __Bin Fail_init = 8;
    __Bin Fail_board_id = 8;
    __Bin Fail_board_select = 8;
    __Bin Pass_all_tests = 1;
    __Bin Pass_focus_cal = 1;
    __Bin Fail_focus_cal = 8;
    __Bin Pass_load_tests = 1;
    __Bin evResetBin = 0;
    __Bin AutoGenerated_Cadence_Bin_OnReset = 0;
}
__Bin Fail_In_lkg 
{
    __Number = 20;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_Out_levels 
{
    __Number = 41;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_Out_lkg 
{
    __Number = 40;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_cap_diff 
{
    __Number = 51;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_focus_cal 
{
    __Number = 103;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 1;
}
__Bin Fail_freq 
{
    __Number = 52;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_functional 
{
    __Number = 30;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_high_speed 
{
    __Number = 60;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_init 
{
    __Number = 100;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 1;
}
__Bin Fail_board_id 
{
    __Number = 105;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 5;
}
__Bin Fail_board_select 
{
    __Number = 106;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 6;
}
__Bin Fail_levels 
{
    __Number = 31;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_microflows 
{
    __Number = 53;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_pin_opens 
{
    __Number = 10;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_pin_shorts 
{
    __Number = 12;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_power_opens 
{
    __Number = 11;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_power_shorts 
{
    __Number = 13;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_static_IDD 
{
    __Number = 14;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_timing 
{
    __Number = 70;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Pass_4MHz 
{
    __Number = 3;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin Pass_5MHz 
{
    __Number = 2;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin Pass_7MHz 
{
    __Number = 1;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin Pass_all_tests 
{
    __Comment = "Used for Wafer flow.  No speed binning.";
    __Number = 101;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin Pass_focus_cal 
{
    __Comment = "Forces binning after calibration";
    __Number = 102;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 8;
}
__Bin Pass_load_tests 
{
    __Comment = "Provides a bin at the end of loading.";
    __Number = 104;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 3;
}
__Bin evResetBin 
{
    __Comment = "Default system bin.";
    __Number = 200;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 1;
}
__Spec AC_spec_table 
{
    __Comment = "This is the Table of AC specifications used by this Test program.";
    __Category High_7MHz {
        Per = "140ns";
        T0 = "0ns";
        T1 = "Per/3+T0";
        T1_dc = "T1";
        PW = "Per/3+T0";
        Tanchor = "Per/10+T0";
        Tpd = "Per*0.35";
        Tpd_dc = "Tpd";
        Ts.Min = "-Per*0.025";
        Ts.Typ = "Per*0.15";
        Ts.Max = "Per*0.025";
        Th.Min = "0ns";
        Th.Typ = "Per/10";
        Th.Max = "Per*0.05";
        Strobe_end = "Per*0.55";
        Strobe_end_dc = "Strobe_end";
        Tpz = "Per/2";
        Tpz_dc = "Tpz";
        Ton = "Per*0.3";
        Toff = "Per*2/3+T0";
        Tbus_width.Min = "0ns";
        Tbus_width.Max = "15ns";
    }
    __Category High_5MHz {
        __Inherit High_7MHz;
        Per = "200ns";
        Tbus_width.Max = "20ns";
    }
    __Category High_4MHz {
        __Inherit High_7MHz;
        Per = "250ns";
        Ts.Min = "-Per*0.05";
        Tbus_width.Max = "25ns";
    }
    __Category Low_speed {
        __Inherit High_7MHz;
        Per = "1us";
        T1 = "Per/2+T0";
        T1_dc = "Per*2/5+T0";
        PW = "Per/6+T0";
        Tanchor = "T0+20ns";
        Tpd = "Per/3+T0";
        Tpd_dc = "Per/5+T0";
        Ts.Min = "-5ns";
        Ts.Typ = "Per*0.3";
        Ts.Max = "5ns";
        Th.Max = "10ns";
        Strobe_end = "400ns";
        Strobe_end_dc = "Tpd_dc+10ns";
        Tpz = "Per/3+T0";
        Tpz_dc = "Tpd_dc";
        Ton = "100ns";
        Toff = "100ns";
        Tbus_width.Max = "100ns";
    }
    __ParamGlobals {
            Per { __Type = s; __Comment = "Period"; }
            T0 { __Type = s; __Comment = "Anchor"; }
            T1 { __Type = s; __Comment = "Clock rising edge"; }
            T1_dc { __Type = s; __Comment = "Clock rising edge dc"; }
            PW { __Type = s; __Comment = "Clock width"; }
            Tanchor { __Type = s; __Comment = "Offset from T0"; }
            Tpd { __Type = s; __Comment = "Propagation delay"; }
            Tpd_dc { __Type = s; __Comment = "Propagation delay dc"; }
            Ts { __Type = s; __Comment = "Setup"; }
            Th { __Type = s; __Comment = "Hold"; }
            Strobe_end { __Type = s; __Comment = "Window strobe end edge"; }
            Strobe_end_dc { __Type = s; __Comment = "Window strobe end edge dc"; }
            Tpz { __Type = s; __Comment = "Tristate delay"; }
            Tpz_dc { __Type = s; __Comment = "Tristate delay dc"; }
            Ton { __Type = s; __Comment = "Driver turn on time"; }
            Toff { __Type = s; __Comment = "Driver turn off"; }
            Tbus_width { __Type = s; __Comment = "Bus pulse width"; }
    }
}
__Spec DC_spec_table 
{
    __Comment = "Table of device DC specifications.";
    __Category StdSpec_DNT {
        Vsupply.Min = "Vsupply.Typ - 5%";
        Vsupply.Typ = "5V";
        Vsupply.Max = "5.25V";
        VIL.Min = "-500mV";
        VIL.Typ = "0V";
        VIL.Max = "350mV";
        VIH.Min = "3V";
        VIH.Typ = "4V";
        VIH.Max = "Vsupply.Min+0.5V";
        VOL.Min = "0V";
        VOL.Typ = "1.2V";
        VOL.Max = "400mV";
        VOH.Min = "2.4V";
        VOH.Typ = "1.8V";
        VOH.Max = "Vsupply";
        IOH.Min = "0uA";
        IOH.Typ = "-1mA";
        IOH.Max = "-2mA";
        IOL.Min = "0uA";
        IOL.Typ = "2mA";
        IOL.Max = "4mA";
        VREF = "1.5V";
        Icc_stat.Typ = "200uA";
        Icc_stat.Max = "1mA";
        Icc_dyn.Min = "5mA";
        Icc_dyn.Typ = "10mA";
        Icc_dyn.Max = "10mA / (Per * 1MHz) + 10mA";
        IDD_compliance = "40mA";
        Iin.Min = "-1uA";
        Iin.Typ = "0uA";
        Iin.Max = "1uA";
        Iout.Min = "-20uA";
        Iout.Typ = "1uA";
        Iout.Max = "20uA";
        Imax = "2mA";
        Icont = "100uA";
        Opens_limit = "-1.5V";
        Shorts_limit = "-200mV";
        Vcont = "-1.9V";
        VDD_shorts = "500mV";
        VDD_opens = "Vsupply";
        VDD_os_dly = "2ms";
        IDD_shorts = "5mA";
        IDD_opens = "50uA";
        IDD_OS_max = "20mA";
        SCM_Id = "7420";
        DUT_Id = "7420";
        DUT_Id_enable = "Seq_en:BYPASS";
        Cin1.Min = "0F";
        Cin1.Max = "70pF";
        Cin2.Min = "0pF";
        Cin2.Max = "20pF";
        Cdiff.Max = "25pF";
        Xtal1_freq.Min = "49.5MHz";
        Xtal1_freq.Max = "50.5MHz";
        Xtal2_freq.Min = "9.75MHz";
        Xtal2_freq.Max = "10.25MHz";
        Sync_pin_freq.Min = "950KHz";
        Sync_pin_freq.Max = "1.05MHz";
        CAL_VIL = "0V";
        CAL_VIH = "4V";
        CAL_IOH = "-30mA";
        CAL_IOL = "30mA";
        CAL_VREF = "(CAL_VIH-CAL_VIL)*0.5";
        CAL_VIL_ON_OFF = "(CAL_VIH-CAL_VIL)*0.25";
        CAL_VIH_ON_OFF = "(CAL_VIH-CAL_VIL)*0.75";
        Obsolete_test_enable = "Seq_en:DEFAULT_EXECUTION";
    }
    __Category StdSpec_VX500 {
        Vsupply.Min = "Vsupply.Typ - 5%";
        Vsupply.Typ = "5V";
        Vsupply.Max = "5.25V";
        VIL.Min = "-500mV";
        VIL.Typ = "0V";
        VIL.Max = "350mV";
        VIH.Min = "3V";
        VIH.Typ = "4V";
        VIH.Max = "Vsupply.Min+0.5V";
        VOL.Min = "0V";
        VOL.Typ = "1.2V";
        VOL.Max = "400mV";
        VOH.Min = "2.4V";
        VOH.Typ = "1.8V";
        VOH.Max = "Vsupply";
        IOH.Min = "0uA";
        IOH.Typ = "-1mA";
        IOH.Max = "-2mA";
        IOL.Min = "0uA";
        IOL.Typ = "2mA";
        IOL.Max = "4mA";
        VREF = "1.5V";
        Icc_stat.Typ = "200uA";
        Icc_stat.Max = "1mA";
        Icc_dyn.Min = "5mA";
        Icc_dyn.Typ = "10mA";
        Icc_dyn.Max = "10mA / (Per * 1MHz) + 10mA";
        IDD_compliance = "40mA";
        Iin.Min = "-1uA";
        Iin.Typ = "0uA";
        Iin.Max = "1uA";
        Iout.Min = "-20uA";
        Iout.Typ = "1uA";
        Iout.Max = "20uA";
        Imax = "2mA";
        Icont = "100uA";
        Opens_limit = "-1.5V";
        Shorts_limit = "-200mV";
        Vcont = "-1.9V";
        VDD_shorts = "500mV";
        VDD_opens = "Vsupply";
        VDD_os_dly = "2ms";
        IDD_shorts = "5mA";
        IDD_opens = "50uA";
        IDD_OS_max = "20mA";
        SCM_Id = "7420";
        DUT_Id = "7420";
        DUT_Id_enable = "Seq_en:BYPASS";
        Cin1.Min = "0F";
        Cin1.Max = "70pF";
        Cin2.Min = "0pF";
        Cin2.Max = "20pF";
        Cdiff.Max = "25pF";
        Xtal1_freq.Min = "49.5MHz";
        Xtal1_freq.Max = "50.5MHz";
        Xtal2_freq.Min = "9.75MHz";
        Xtal2_freq.Max = "10.25MHz";
        Sync_pin_freq.Min = "950KHz";
        Sync_pin_freq.Max = "1.05MHz";
        CAL_VIL = "0V";
        CAL_VIH = "4V";
        CAL_IOH = "-30mA";
        CAL_IOL = "30mA";
        CAL_VREF = "(CAL_VIH-CAL_VIL)*0.5";
        CAL_VIL_ON_OFF = "(CAL_VIH-CAL_VIL)*0.25";
        CAL_VIH_ON_OFF = "(CAL_VIH-CAL_VIL)*0.75";
        Obsolete_test_enable = "Seq_en:DEFAULT_EXECUTION";
    }
    __Category StdSpec_VX4 {
        Vsupply.Min = "Vsupply.Typ - 5%";
        Vsupply.Typ = "4.75V";
        Vsupply.Max = "4.75V";
        VIL.Min = "-500mV";
        VIL.Typ = "0V";
        VIL.Max = "350mV";
        VIH.Min = "3V";
        VIH.Typ = "4V";
        VIH.Max = "4.75V";
        VOL.Min = "0V";
        VOL.Typ = "1.2V";
        VOL.Max = "400mV";
        VOH.Min = "2.4V";
        VOH.Typ = "1.8V";
        VOH.Max = "Vsupply";
        IOH.Min = "0uA";
        IOH.Typ = "-1mA";
        IOH.Max = "-2mA";
        IOL.Min = "0uA";
        IOL.Typ = "2mA";
        IOL.Max = "4mA";
        VREF = "1.5V";
        Icc_stat.Typ = "200uA";
        Icc_stat.Max = "1mA";
        Icc_dyn.Min = "5mA";
        Icc_dyn.Typ = "10mA";
        Icc_dyn.Max = "10mA / (Per * 1MHz) + 10mA";
        IDD_compliance = "40mA";
        Iin.Min = "-1uA";
        Iin.Typ = "0uA";
        Iin.Max = "1uA";
        Iout.Min = "-20uA";
        Iout.Typ = "1uA";
        Iout.Max = "20uA";
        Imax = "2mA";
        Icont = "100uA";
        Opens_limit = "-1.5V";
        Shorts_limit = "-200mV";
        Vcont = "-1.75V";
        VDD_shorts = "500mV";
        VDD_opens = "Vsupply";
        VDD_os_dly = "2ms";
        IDD_shorts = "5mA";
        IDD_opens = "50uA";
        IDD_OS_max = "20mA";
        SCM_Id = "7420";
        DUT_Id = "7420";
        DUT_Id_enable = "Seq_en:BYPASS";
        Cin1.Min = "0F";
        Cin1.Max = "70pF";
        Cin2.Min = "0pF";
        Cin2.Max = "20pF";
        Cdiff.Max = "25pF";
        Xtal1_freq.Min = "49.5MHz";
        Xtal1_freq.Max = "50.5MHz";
        Xtal2_freq.Min = "9.75MHz";
        Xtal2_freq.Max = "10.25MHz";
        Sync_pin_freq.Min = "950KHz";
        Sync_pin_freq.Max = "1.05MHz";
        CAL_VIL = "0V";
        CAL_VIH = "4V";
        CAL_IOH = "-30mA";
        CAL_IOL = "30mA";
        CAL_VREF = "(CAL_VIH-CAL_VIL)*0.5";
        CAL_VIL_ON_OFF = "(CAL_VIH-CAL_VIL)*0.25";
        CAL_VIH_ON_OFF = "(CAL_VIH-CAL_VIL)*0.75";
        Obsolete_test_enable = "Seq_en:DEFAULT_EXECUTION";
    }
    __Category StdSpec_VX5 {
        Vsupply.Min = "3.3V";
        Vsupply.Typ = "3.4V";
        Vsupply.Max = "3.5V";
        VIL.Min = "-500mV";
        VIL.Typ = "0V";
        VIL.Max = "350mV";
        VIH.Min = "3.2V";
        VIH.Typ = "3.3V";
        VIH.Max = "3.4V";
        VOL.Min = "0V";
        VOL.Typ = "1.2V";
        VOL.Max = "400mV";
        VOH.Min = "2.4V";
        VOH.Typ = "1.8V";
        VOH.Max = "Vsupply";
        IOH.Min = "0uA";
        IOH.Typ = "-1mA";
        IOH.Max = "-2mA";
        IOL.Min = "0uA";
        IOL.Typ = "2mA";
        IOL.Max = "4mA";
        VREF = "1.5V";
        Icc_stat.Typ = "200uA";
        Icc_stat.Max = "1mA";
        Icc_dyn.Min = "5mA";
        Icc_dyn.Typ = "10mA";
        Icc_dyn.Max = "10mA / (Per * 1MHz) + 10mA";
        IDD_compliance = "40mA";
        Iin.Min = "-1uA";
        Iin.Typ = "0uA";
        Iin.Max = "1uA";
        Iout.Min = "-20uA";
        Iout.Typ = "1uA";
        Iout.Max = "20uA";
        Imax = "2mA";
        Icont = "100uA";
        Opens_limit = "-1.5V";
        Shorts_limit = "-200mV";
        Vcont = "-1.75V";
        VDD_shorts = "500mV";
        VDD_opens = "Vsupply";
        VDD_os_dly = "2ms";
        IDD_shorts = "5mA";
        IDD_opens = "50uA";
        IDD_OS_max = "20mA";
        SCM_Id = "7420";
        DUT_Id = "7420";
        DUT_Id_enable = "Seq_en:BYPASS";
        Cin1.Min = "0F";
        Cin1.Max = "70pF";
        Cin2.Min = "0pF";
        Cin2.Max = "20pF";
        Cdiff.Max = "25pF";
        Xtal1_freq.Min = "49.5MHz";
        Xtal1_freq.Max = "50.5MHz";
        Xtal2_freq.Min = "9.75MHz";
        Xtal2_freq.Max = "10.25MHz";
        Sync_pin_freq.Min = "950KHz";
        Sync_pin_freq.Max = "1.05MHz";
        CAL_VIL = "0V";
        CAL_VIH = "3.5V";
        CAL_IOH = "-30mA";
        CAL_IOL = "30mA";
        CAL_VREF = "(CAL_VIH-CAL_VIL)*0.5";
        CAL_VIL_ON_OFF = "(CAL_VIH-CAL_VIL)*0.25";
        CAL_VIH_ON_OFF = "(CAL_VIH-CAL_VIL)*0.75";
        Obsolete_test_enable = "Seq_en:DEFAULT_EXECUTION";
    }
    __Category StdSpec_VX6 {
        Vsupply.Min = "3.3V";
        Vsupply.Typ = "3.4V";
        Vsupply.Max = "3.5V";
        VIL.Min = "-500mV";
        VIL.Typ = "0V";
        VIL.Max = "350mV";
        VIH.Min = "3.2V";
        VIH.Typ = "3.3V";
        VIH.Max = "3.4V";
        VOL.Min = "0V";
        VOL.Typ = "1.2V";
        VOL.Max = "400mV";
        VOH.Min = "2.4V";
        VOH.Typ = "1.8V";
        VOH.Max = "Vsupply";
        IOH.Min = "0uA";
        IOH.Typ = "-1mA";
        IOH.Max = "-2mA";
        IOL.Min = "0uA";
        IOL.Typ = "2mA";
        IOL.Max = "4mA";
        VREF = "1.5V";
        Icc_stat.Typ = "200uA";
        Icc_stat.Max = "1mA";
        Icc_dyn.Min = "5mA";
        Icc_dyn.Typ = "10mA";
        Icc_dyn.Max = "10mA / (Per * 1MHz) + 10mA";
        IDD_compliance = "40mA";
        Iin.Min = "-1uA";
        Iin.Typ = "0uA";
        Iin.Max = "1uA";
        Iout.Min = "-20uA";
        Iout.Typ = "1uA";
        Iout.Max = "20uA";
        Imax = "2mA";
        Icont = "100uA";
        Opens_limit = "-1.5V";
        Shorts_limit = "-200mV";
        Vcont = "-1.9V";
        VDD_shorts = "500mV";
        VDD_opens = "Vsupply";
        VDD_os_dly = "2ms";
        IDD_shorts = "5mA";
        IDD_opens = "50uA";
        IDD_OS_max = "20mA";
        SCM_Id = "7420";
        DUT_Id = "7420";
        DUT_Id_enable = "Seq_en:BYPASS";
        Cin1.Min = "0F";
        Cin1.Max = "70pF";
        Cin2.Min = "0pF";
        Cin2.Max = "20pF";
        Cdiff.Max = "25pF";
        Xtal1_freq.Min = "49.5MHz";
        Xtal1_freq.Max = "50.5MHz";
        Xtal2_freq.Min = "9.75MHz";
        Xtal2_freq.Max = "10.25MHz";
        Sync_pin_freq.Min = "950KHz";
        Sync_pin_freq.Max = "1.05MHz";
        CAL_VIL = "0V";
        CAL_VIH = "3.5V";
        CAL_IOH = "-30mA";
        CAL_IOL = "30mA";
        CAL_VREF = "(CAL_VIH-CAL_VIL)*0.5";
        CAL_VIL_ON_OFF = "(CAL_VIH-CAL_VIL)*0.25";
        CAL_VIH_ON_OFF = "(CAL_VIH-CAL_VIL)*0.75";
        Obsolete_test_enable = "Seq_en:BYPASS";
    }
    __Category StdSpec_FX1 {
        Vsupply.Min = "Vsupply.Typ - 5%";
        Vsupply.Typ = "5V";
        Vsupply.Max = "5.25V";
        VIL.Min = "-500mV";
        VIL.Typ = "0V";
        VIL.Max = "350mV";
        VIH.Min = "3V";
        VIH.Typ = "4V";
        VIH.Max = "Vsupply.Min+0.5V";
        VOL.Min = "0V";
        VOL.Typ = "1.2V";
        VOL.Max = "400mV";
        VOH.Min = "2.4V";
        VOH.Typ = "1.8V";
        VOH.Max = "Vsupply";
        IOH.Min = "0uA";
        IOH.Typ = "-1mA";
        IOH.Max = "-2mA";
        IOL.Min = "0uA";
        IOL.Typ = "2mA";
        IOL.Max = "4mA";
        VREF = "1.5V";
        Icc_stat.Typ = "200uA";
        Icc_stat.Max = "1mA";
        Icc_dyn.Min = "5mA";
        Icc_dyn.Typ = "10mA";
        Icc_dyn.Max = "10mA / (Per * 1MHz) + 10mA";
        IDD_compliance = "40mA";
        Iin.Min = "-1uA";
        Iin.Typ = "0uA";
        Iin.Max = "1uA";
        Iout.Min = "-20uA";
        Iout.Typ = "1uA";
        Iout.Max = "20uA";
        Imax = "2mA";
        Icont = "100uA";
        Opens_limit = "-1.4V";
        Shorts_limit = "-200mV";
        Vcont = "-1.5V";
        VDD_shorts = "500mV";
        VDD_opens = "Vsupply";
        VDD_os_dly = "2ms";
        IDD_shorts = "5mA";
        IDD_opens = "50uA";
        IDD_OS_max = "20mA";
        SCM_Id = "if(strcmp(TestProgData.ActiveLoadBrdName,'EX_HCOVI_EXHFAdapter')=0,3230,1121)";
        DUT_Id = "1121";
        DUT_Id_enable = "if(Test_head_type = testhead_type:HF OR Test_head_type = testhead_type:HFi OR strcmp(TestProgData.ActiveLoadBrdName,'EX_HCOVI_EXHFAdapter')=0, Seq_en:BYPASS, Seq_en:DEFAULT_EXECUTION)";
        Cin1.Min = "0F";
        Cin1.Max = "70pF";
        Cin2.Min = "0pF";
        Cin2.Max = "20pF";
        Cdiff.Max = "25pF";
        Xtal1_freq.Min = "49.5MHz";
        Xtal1_freq.Max = "50.5MHz";
        Xtal2_freq.Min = "9.75MHz";
        Xtal2_freq.Max = "10.25MHz";
        Sync_pin_freq.Min = "950KHz";
        Sync_pin_freq.Max = "1.05MHz";
        CAL_VIL = "0V";
        CAL_VIH = "4V";
        CAL_IOH = "switchx(-10mA, Digital_type_pins = Dig:FX1, -25mA, Digital_type_pins = Dig:HV, -24mA, Digital_type_pins = Dig:HS, -10mA)";
        CAL_IOL = "switchx(10mA, Digital_type_pins = Dig:FX1, 25mA, Digital_type_pins = Dig:HV, 24mA, Digital_type_pins = Dig:HS, 10mA)";
        CAL_VREF = "(CAL_VIH-CAL_VIL)*0.5";
        CAL_VIL_ON_OFF = "(CAL_VIH-CAL_VIL)*0.25";
        CAL_VIH_ON_OFF = "(CAL_VIH-CAL_VIL)*0.75";
        Obsolete_test_enable = "Seq_en:BYPASS";
    }
    __ParamGlobals {
            Vsupply { __Type = V; __Comment = "Power"; }
            VIL { __Type = V; __Comment = "Low input"; }
            VIH { __Type = V; __Comment = "High input"; }
            VOL { __Type = V; __Comment = "Low ouput"; }
            VOH { __Type = V; __Comment = "High output"; }
            IOH { __Type = A; __Comment = "High output load"; }
            IOL { __Type = A; __Comment = "Low output load"; }
            VREF { __Type = V; __Comment = "Current loads termination"; }
            Icc_stat { __Type = A; __Comment = "Static IDD"; }
            Icc_dyn { __Type = A; __Comment = "Dynamic IDD"; }
            IDD_compliance { __Type = A; __Comment = "IDD Max current allowed"; }
            Iin { __Type = A; __Comment = "Input leakage"; }
            Iout { __Type = A; __Comment = "Output leakage"; }
            Imax { __Type = A; __Comment = "Leakage compliance current"; }
            Icont { __Type = A; __Comment = "Continuity force current"; }
            Opens_limit { __Type = V; __Comment = "Opens limit"; }
            Shorts_limit { __Type = V; __Comment = "Shorts limit"; }
            Vcont { __Type = V; __Comment = "Pull down continuity voltage"; }
            VDD_shorts { __Type = V; __Comment = "VDD voltage for shorts test"; }
            VDD_opens { __Type = V; __Comment = "VDD voltage for opens"; }
            VDD_os_dly { __Type = s; __Comment = "VDD delay for supply continuity tests"; }
            IDD_shorts { __Type = A; __Comment = "IDD shorts limit"; }
            IDD_opens { __Type = A; __Comment = "IDD opens limit"; }
            IDD_OS_max { __Type = A; __Comment = "IDD shorts\/opens Max current"; }
            SCM_Id { __Type = SCALAR; __Comment = "SCM interface version Id."; }
            DUT_Id { __Type = SCALAR; __Comment = "DUT interface version Id."; }
            DUT_Id_enable { __Type = Seq_en:; __Comment = "DUT interface version Id for native X-Series load boards."; }
            Cin1 { __Type = F; __Comment = "Input capacitance - 1st value"; }
            Cin2 { __Type = F; __Comment = "Input capacitance - 2nd value"; }
            Cdiff { __Type = F; __Comment = "Capacitance difference"; }
            Xtal1_freq { __Type = Hz; __Comment = "Xtal1 frequency"; }
            Xtal2_freq { __Type = Hz; __Comment = "Xtal2 frequency"; }
            Sync_pin_freq { __Type = Hz; __Comment = "Output pin frequency"; }
            CAL_VIL { __Type = V; __Comment = "Drive low calibration voltage"; }
            CAL_VIH { __Type = V; __Comment = "Drive high calibration voltage"; }
            CAL_IOH { __Type = A; __Comment = "On\/Off calibration load sink calibration current"; }
            CAL_IOL { __Type = A; __Comment = "On\/Off calibration load source calibration current"; }
            CAL_VREF { __Type = V; __Comment = "Termination calibration voltage"; }
            CAL_VIL_ON_OFF { __Type = V; __Comment = "Termination to Drive low calibration voltage"; }
            CAL_VIH_ON_OFF { __Type = V; __Comment = "Termination to Drive high calibration voltage"; }
            Obsolete_test_enable { __Type = Seq_en:; __Comment = "Parameter used to gate execution of Obsolete test objects"; }
    }
}
__Spec Globals 
{
    __Comment = "Table of program global variables.";
    __Category Vars {
        MF_flag.Min = "0";
        MF_flag.Typ = "1";
        MF_flag.Max = "2";
    }
    __ParamGlobals {
            MF_flag { __Type = SCALAR; __Comment = "Used to test Microflows in entry\/exit objects\/"; }
    }
}
__Mask AC_typical 
{
    __Comment = "Default parameter value selections for all AC tests.";    Per = Typ;
    T0 = Typ;
    T1 = Typ;
    T1_dc = Typ;
    PW = Typ;
    Tanchor = Typ;
    Tpd = Typ;
    Tpd_dc = Typ;
    Ts = Typ;
    Th = Typ;
    Strobe_end = Typ;
    Strobe_end_dc = Typ;
    Tpz = Typ;
    Tpz_dc = Typ;
    Ton = Typ;
    Tbus_width = Max;
    Toff = Typ;
}
__Mask DC_typical 
{
    __Comment = "List of typical parameter selections for DC tests.  These are generally
associated with relaxed functional testing and DC parameter limits.";    Vsupply = Typ;
    VIL = Typ;
    VIH = Typ;
    VOL = Typ;
    VOH = Typ;
    IOH = Typ;
    IOL = Typ;
    Iin = Typ;
    Iout = Typ;
    Icc_stat = Typ;
    Icc_dyn = Typ;
    Icont = Typ;
    Shorts_limit = Typ;
    Opens_limit = Typ;
    Vcont = Typ;
    VDD_shorts = Typ;
    VDD_opens = Typ;
    VDD_os_dly = Typ;
    IDD_shorts = Typ;
    IDD_opens = Typ;
    VREF = Typ;
    Imax = Typ;
    IDD_OS_max = Typ;
    Cin1 = Max;
    Cin2 = Max;
    Cdiff = Max;
    Xtal1_freq = Max;
    Sync_pin_freq = Max;
    SCM_Id = Typ;
    DUT_Id = Typ;
    DUT_Id_enable = Typ;
    IDD_compliance = Typ;
    Xtal2_freq = Max;
    CAL_VIL = Typ;
    CAL_VIH = Typ;
    CAL_IOH = Typ;
    CAL_IOL = Typ;
    CAL_VREF = Typ;
    CAL_VIL_ON_OFF = Typ;
    CAL_VIH_ON_OFF = Typ;
    Obsolete_test_enable = Typ;
}
__Mask DC_worst_case 
{
    __Comment = "Parameter selections for worst-case Level tests.";    Vsupply = Max;
    VIL = Max;
    VIH = Min;
    VOL = Max;
    VOH = Min;
    IOH = Max;
    IOL = Max;
    Iin = Typ;
    Iout = Typ;
    Icc_stat = Max;
    Icc_dyn = Max;
    Icont = Typ;
    Shorts_limit = Typ;
    Opens_limit = Typ;
    Vcont = Typ;
    VDD_shorts = Typ;
    VDD_opens = Typ;
    VDD_os_dly = Typ;
    IDD_shorts = Typ;
    IDD_opens = Typ;
    VREF = Typ;
    Imax = Typ;
    IDD_OS_max = Typ;
    CAL_VIL = Typ;
    CAL_VIH = Typ;
    CAL_IOH = Typ;
    CAL_IOL = Typ;
    CAL_VREF = Typ;
    CAL_VIL_ON_OFF = Typ;
    CAL_VIH_ON_OFF = Typ;
    Obsolete_test_enable = Typ;
}
__Mask Global_vars 
{
    MF_flag = Meas;
}
__TestProg C8086_verification 
{
    __TPHeader = "Example Test Program Header.";
    __Device = "C8086";
        __AdapterBoard = HF_parallel_CPS;
}

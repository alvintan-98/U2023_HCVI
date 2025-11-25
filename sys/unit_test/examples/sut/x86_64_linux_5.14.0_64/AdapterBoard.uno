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
__AdapterBoard Blank_Adapter_Board {
	__Comment = "Blank adapter board to select the real one on on_load flow.";
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_18; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_20; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_22; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_24; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_26; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_28; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_30; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_29; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_31; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_8; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_10; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_12; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_14; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_7; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_9; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_11; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_13; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_15; }}
	/* commnet out to be able to run in the Unison session
	// __Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __TesterChannel[1] = GND; }}
*/
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_2; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_6; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_4; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_5; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_3; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_1; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_21; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_23; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_25; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_27; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_19; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_17; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_16; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_39; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_41; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_43; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_45; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_37; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_35; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_32; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_33; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_0; }}
	/* comment out to be able to run in the Unison session
	// __Pin { __Name = VDD; __Ppid = "40"; __XCoord = (1440,0); __Shape = 16; __PinType = PS; __Connection[0] { __TesterChannel[1] = GND; }}
*/
}
__AdapterBoard HF_Site_1_CPS {
	__Comment = "Site 1 of C8086 adapter board for DIP packages using pins 000-047.
This is an LTX adapter board, 
designed to test the devices on a
Fusion HF tester, with CPS power
supply resources.";
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_18; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_20; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_22; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_24; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_26; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_28; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_30; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_29; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_31; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_8; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_10; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_12; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_14; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_7; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_9; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_11; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_13; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_15; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_2; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_6; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_4; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_5; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_3; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_1; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_21; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_23; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_25; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_27; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_19; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_17; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_16; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_39; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_41; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_43; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_45; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_37; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_35; }}
// 	__Pin { __Name = VDD; __Ppid = "40"; __XCoord = (1440,0); __Shape = 16; __PinType = PS; __Connection[0] { __TesterChannel[1] = CPS2; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_32; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_33; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_0; }}
	__Pin { __Name = K1; __Comment = "Not connected to any hardware."; __XCoord = (1920,360); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_1; }}
	__Pin { __Name = K2; __Comment = "Not connected to any hardware."; __XCoord = (1920,600); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_3; }}
	__Pin { __Name = K3; __Comment = "Not connected to any hardware."; __XCoord = (1920,840); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_6; }}
	__Pin { __Name = K4; __Comment = "Not connected to any hardware."; __XCoord = (1920,1080); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_31; }}
	__Pin { __Name = K5; __Comment = "Not connected to any hardware."; __XCoord = (1920,1320); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_30; }}
	__Pin { __Name = K6; __Comment = "Not connected to any hardware."; __XCoord = (1920,1560); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_29; }}
	__Pin { __Ppid = "1"; __XCoord = (0,0); __Shape = 16; __Connection[0] { }}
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
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_18; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_20; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_22; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_24; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_26; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_28; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_30; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_29; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_31; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_8; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_10; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_12; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_14; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_7; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_9; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_11; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_13; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_15; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_2; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_6; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_4; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_5; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_3; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_1; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_21; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_23; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_25; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_27; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_19; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_17; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_16; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_39; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_41; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_43; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_45; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_37; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_35; }}
// 	__Pin { __Name = VDD; __Ppid = "40"; __XCoord = (1440,0); __Shape = 16; __PinType = PS; __Connection[0] { __TesterChannel[1] = DPS2; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_32; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_33; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_0; }}
	__Pin { __Name = K1; __Comment = "Not connected to any hardware."; __XCoord = (1920,360); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_1; }}
	__Pin { __Name = K2; __Comment = "Not connected to any hardware."; __XCoord = (1920,600); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_3; }}
	__Pin { __Name = K3; __Comment = "Not connected to any hardware."; __XCoord = (1920,840); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_6; }}
	__Pin { __Name = K4; __Comment = "Not connected to any hardware."; __XCoord = (1920,1080); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_31; }}
	__Pin { __Name = K5; __Comment = "Not connected to any hardware."; __XCoord = (1920,1320); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_30; }}
	__Pin { __Name = K6; __Comment = "Not connected to any hardware."; __XCoord = (1920,1560); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_29; }}
	__Pin { __Ppid = "1"; __XCoord = (0,0); __Shape = 16; __Connection[0] { }}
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
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_49; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_50; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_51; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_52; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_53; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_54; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_55; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_56; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_58; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_60; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_62; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_63; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_46; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_44; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_42; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_40; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_38; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_36; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_77; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_75; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_73; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_71; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_69; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_67; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_65; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_57; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_59; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_61; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_79; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_78; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_76; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_74; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_72; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_70; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_68; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_66; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_64; }}
// 	__Pin { __Name = VDD; __Ppid = "40"; __XCoord = (1440,0); __Shape = 16; __PinType = PS; __Connection[0] { __TesterChannel[1] = CPS3; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_32; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_33; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_34; }}
	__Pin { __Name = K1; __Comment = "Not connected to any hardware."; __XCoord = (1920,360); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_9; }}
	__Pin { __Name = K2; __Comment = "Not connected to any hardware."; __XCoord = (1920,600); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_11; }}
	__Pin { __Name = K3; __Comment = "Not connected to any hardware."; __XCoord = (1920,840); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_14; }}
	__Pin { __Name = K4; __Comment = "Not connected to any hardware."; __XCoord = (1920,1080); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_28; }}
	__Pin { __Name = K5; __Comment = "Not connected to any hardware."; __XCoord = (1920,1320); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_27; }}
	__Pin { __Name = K6; __Comment = "Not connected to any hardware."; __XCoord = (1920,1560); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_26; }}
	__Pin { __Ppid = "1"; __XCoord = (0,0); __Shape = 16; __Connection[0] { }}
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
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_49; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_50; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_51; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_52; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_53; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_54; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_55; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_56; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_58; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_60; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_62; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_63; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_46; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_44; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_42; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_40; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_38; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_36; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_77; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_75; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_73; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_71; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_69; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_67; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_65; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_57; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_59; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_61; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_79; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_78; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_76; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_74; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_72; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_70; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_68; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_66; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_64; }}
// 	__Pin { __Name = VDD; __Ppid = "40"; __XCoord = (1440,0); __Shape = 16; __PinType = PS; __Connection[0] { __TesterChannel[1] = DPS3; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_32; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_33; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_34; }}
	__Pin { __Name = K1; __Comment = "Not connected to any hardware."; __XCoord = (1920,360); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_9; }}
	__Pin { __Name = K2; __Comment = "Not connected to any hardware."; __XCoord = (1920,600); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_11; }}
	__Pin { __Name = K3; __Comment = "Not connected to any hardware."; __XCoord = (1920,840); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_14; }}
	__Pin { __Name = K4; __Comment = "Not connected to any hardware."; __XCoord = (1920,1080); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_28; }}
	__Pin { __Name = K5; __Comment = "Not connected to any hardware."; __XCoord = (1920,1320); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_27; }}
	__Pin { __Name = K6; __Comment = "Not connected to any hardware."; __XCoord = (1920,1560); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_26; }}
	__Pin { __Ppid = "1"; __XCoord = (0,0); __Shape = 16; __Connection[0] { }}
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
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_53; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_55; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_63; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_61; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_59; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_57; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_44; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_46; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_42; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_40; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_47; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_45; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_43; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_41; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_39; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_37; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_35; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_33; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_11; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_13; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_15; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_9; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_7; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_14; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_12; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_10; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_20; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_22; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_24; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_26; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_28; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_30; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_23; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_25; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_31; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_29; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_27; }}
// 	__Pin { __Name = VDD; __Ppid = "40"; __XCoord = (1440,0); __Shape = 16; __PinType = PS; __Connection[0] { __TesterChannel[1] = CPS4; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_32; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_33; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_49; }}
	__Pin { __Name = K1; __Comment = "Not connected to any hardware."; __XCoord = (1920,360); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_2; }}
	__Pin { __Name = K2; __Comment = "Not connected to any hardware."; __XCoord = (1920,600); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_4; }}
	__Pin { __Name = K3; __Comment = "Not connected to any hardware."; __XCoord = (1920,840); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_5; }}
	__Pin { __Name = K4; __Comment = "Not connected to any hardware."; __XCoord = (1920,1080); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_25; }}
	__Pin { __Name = K5; __Comment = "Not connected to any hardware."; __XCoord = (1920,1320); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_24; }}
	__Pin { __Name = K6; __Comment = "Not connected to any hardware."; __XCoord = (1920,1560); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_23; }}
	__Pin { __Ppid = "1"; __XCoord = (0,0); __Shape = 16; __Connection[0] { }}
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
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_53; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_55; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_63; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_61; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_59; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_57; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_44; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_46; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_42; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_40; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_47; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_45; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_43; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_41; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_39; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_37; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_35; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_33; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_11; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_13; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_15; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_9; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_7; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_14; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_12; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_10; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_20; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_22; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_24; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_26; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_28; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_30; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_23; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_25; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_31; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_29; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_27; }}
// 	__Pin { __Name = VDD; __Ppid = "40"; __XCoord = (1440,0); __Shape = 16; __PinType = PS; __Connection[0] { __TesterChannel[1] = DPS4; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_32; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_33; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_49; }}
	__Pin { __Name = K1; __Comment = "Not connected to any hardware."; __XCoord = (1920,360); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_2; }}
	__Pin { __Name = K2; __Comment = "Not connected to any hardware."; __XCoord = (1920,600); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_4; }}
	__Pin { __Name = K3; __Comment = "Not connected to any hardware."; __XCoord = (1920,840); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_5; }}
	__Pin { __Name = K4; __Comment = "Not connected to any hardware."; __XCoord = (1920,1080); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_25; }}
	__Pin { __Name = K5; __Comment = "Not connected to any hardware."; __XCoord = (1920,1320); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_24; }}
	__Pin { __Name = K6; __Comment = "Not connected to any hardware."; __XCoord = (1920,1560); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_23; }}
	__Pin { __Ppid = "1"; __XCoord = (0,0); __Shape = 16; __Connection[0] { }}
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
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_29; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_27; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_30; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_28; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_2; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_4; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_6; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_8; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_10; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_12; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_14; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_3; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_5; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_15; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_13; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_11; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_9; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_7; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_1; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_0; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_17; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_19; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_21; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_23; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_25; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_46; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_44; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_47; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_45; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_43; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_41; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_20; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_22; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_24; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_26; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_18; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_16; }}
// 	__Pin { __Name = VDD; __Ppid = "40"; __XCoord = (1440,0); __Shape = 16; __PinType = PS; __Connection[0] { __TesterChannel[1] = CPS5; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_32; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_33; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_31; }}
	__Pin { __Name = K1; __Comment = "Not connected to any hardware."; __XCoord = (1920,360); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_7; }}
	__Pin { __Name = K2; __Comment = "Not connected to any hardware."; __XCoord = (1920,600); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_8; }}
	__Pin { __Name = K3; __Comment = "Not connected to any hardware."; __XCoord = (1920,840); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_10; }}
	__Pin { __Name = K4; __Comment = "Not connected to any hardware."; __XCoord = (1920,1080); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_22; }}
	__Pin { __Name = K5; __Comment = "Not connected to any hardware."; __XCoord = (1920,1320); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_21; }}
	__Pin { __Name = K6; __Comment = "Not connected to any hardware."; __XCoord = (1920,1560); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_20; }}
	__Pin { __Ppid = "1"; __XCoord = (0,0); __Shape = 16; __Connection[0] { }}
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
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_29; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_27; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_30; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_28; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_2; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_4; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_6; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_8; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_10; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_12; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_14; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_3; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_5; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_15; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_13; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_11; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_9; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_7; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_1; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_0; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_17; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_19; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_21; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_23; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_25; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_46; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_44; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_47; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_45; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_43; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_41; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_20; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_22; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_24; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_26; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_18; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_16; }}
// 	__Pin { __Name = VDD; __Ppid = "40"; __XCoord = (1440,0); __Shape = 16; __PinType = PS; __Connection[0] { __TesterChannel[1] = DPS5; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_32; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_33; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot7.DP_31; }}
	__Pin { __Name = K1; __Comment = "Not connected to any hardware."; __XCoord = (1920,360); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_7; }}
	__Pin { __Name = K2; __Comment = "Not connected to any hardware."; __XCoord = (1920,600); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_8; }}
	__Pin { __Name = K3; __Comment = "Not connected to any hardware."; __XCoord = (1920,840); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_10; }}
	__Pin { __Name = K4; __Comment = "Not connected to any hardware."; __XCoord = (1920,1080); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_22; }}
	__Pin { __Name = K5; __Comment = "Not connected to any hardware."; __XCoord = (1920,1320); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_21; }}
	__Pin { __Name = K6; __Comment = "Not connected to any hardware."; __XCoord = (1920,1560); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_20; }}
	__Pin { __Ppid = "1"; __XCoord = (0,0); __Shape = 16; __Connection[0] { }}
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
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_3; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_0; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_2; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_6; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_4; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_17; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_19; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_21; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_23; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_16; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_18; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_26; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_24; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_22; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_20; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_33; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_35; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_32; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_44; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_46; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_42; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_41; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_47; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_45; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_43; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_30; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_28; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_25; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_31; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_29; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_27; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_14; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_12; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_10; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_15; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_13; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_11; }}
// 	__Pin { __Name = VDD; __Ppid = "40"; __XCoord = (1440,0); __Shape = 16; __PinType = PS; __Connection[0] { __TesterChannel[1] = CPS6; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_32; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_33; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_8; }}
	__Pin { __Name = K1; __Comment = "Not connected to any hardware."; __XCoord = (1920,360); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_19; }}
	__Pin { __Name = K2; __Comment = "Not connected to any hardware."; __XCoord = (1920,600); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_18; }}
	__Pin { __Name = K3; __Comment = "Not connected to any hardware."; __XCoord = (1920,840); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_17; }}
	__Pin { __Name = K4; __Comment = "Not connected to any hardware."; __XCoord = (1920,1080); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_16; }}
	__Pin { __Name = K5; __Comment = "Not connected to any hardware."; __XCoord = (1920,1320); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_15; }}
	__Pin { __Name = K6; __Comment = "Not connected to any hardware."; __XCoord = (1920,1560); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_14; }}
	__Pin { __Ppid = "1"; __XCoord = (0,0); __Shape = 16; __Connection[0] { }}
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
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_3; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_0; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_2; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_6; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_4; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_17; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_19; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_21; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_23; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_16; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_18; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_26; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_24; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_22; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_20; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_33; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_35; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_32; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_44; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_46; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_42; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_41; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_47; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_45; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_43; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_30; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_28; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_25; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_31; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_29; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_27; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_14; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_12; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_10; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_15; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_13; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_11; }}
// 	__Pin { __Name = VDD; __Ppid = "40"; __XCoord = (1440,0); __Shape = 16; __PinType = PS; __Connection[0] { __TesterChannel[1] = DPS6; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_32; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_33; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot10.DP_8; }}
	__Pin { __Name = K1; __Comment = "Not connected to any hardware."; __XCoord = (1920,360); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_19; }}
	__Pin { __Name = K2; __Comment = "Not connected to any hardware."; __XCoord = (1920,600); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_18; }}
	__Pin { __Name = K3; __Comment = "Not connected to any hardware."; __XCoord = (1920,840); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_17; }}
	__Pin { __Name = K4; __Comment = "Not connected to any hardware."; __XCoord = (1920,1080); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_16; }}
	__Pin { __Name = K5; __Comment = "Not connected to any hardware."; __XCoord = (1920,1320); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_15; }}
	__Pin { __Name = K6; __Comment = "Not connected to any hardware."; __XCoord = (1920,1560); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_14; }}
	__Pin { __Ppid = "1"; __XCoord = (0,0); __Shape = 16; __Connection[0] { }}
	__Background {__String = "C8086 DIP";	__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,434,820,544,525,21,3,2,0,510,77,0,0,1,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
}
__AdapterBoard HF_parallel_CPS {
	__Comment = "C8086 adapter board for DIP packages. This is an LTX adapter board,
                   designed to test the devices on a Fusion-HF tester, in parallel, with CPS power supply resources.";
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_18; __SlotChannel[2] = Slot0.DP_49; __SlotChannel[3] = Slot1.DP_53; __SlotChannel[4] = Slot7.DP_29; __SlotChannel[5] = Slot10.DP_3; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_20; __SlotChannel[2] = Slot0.DP_50; __SlotChannel[3] = Slot1.DP_55; __SlotChannel[4] = Slot7.DP_27; __SlotChannel[5] = Slot10.DP_0; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_22; __SlotChannel[2] = Slot0.DP_51; __SlotChannel[3] = Slot1.DP_63; __SlotChannel[4] = Slot7.DP_30; __SlotChannel[5] = Slot10.DP_2; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_24; __SlotChannel[2] = Slot0.DP_52; __SlotChannel[3] = Slot1.DP_61; __SlotChannel[4] = Slot7.DP_28; __SlotChannel[5] = Slot10.DP_6; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_26; __SlotChannel[2] = Slot0.DP_53; __SlotChannel[3] = Slot1.DP_59; __SlotChannel[4] = Slot7.DP_2; __SlotChannel[5] = Slot10.DP_4; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_28; __SlotChannel[2] = Slot0.DP_54; __SlotChannel[3] = Slot1.DP_57; __SlotChannel[4] = Slot7.DP_4; __SlotChannel[5] = Slot10.DP_17; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_30; __SlotChannel[2] = Slot0.DP_55; __SlotChannel[3] = Slot1.DP_44; __SlotChannel[4] = Slot7.DP_6; __SlotChannel[5] = Slot10.DP_19; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_29; __SlotChannel[2] = Slot0.DP_56; __SlotChannel[3] = Slot1.DP_46; __SlotChannel[4] = Slot7.DP_8; __SlotChannel[5] = Slot10.DP_21; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_31; __SlotChannel[2] = Slot0.DP_58; __SlotChannel[3] = Slot1.DP_42; __SlotChannel[4] = Slot7.DP_10; __SlotChannel[5] = Slot10.DP_23; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_8; __SlotChannel[2] = Slot0.DP_60; __SlotChannel[3] = Slot1.DP_40; __SlotChannel[4] = Slot7.DP_12; __SlotChannel[5] = Slot10.DP_16; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_10; __SlotChannel[2] = Slot0.DP_62; __SlotChannel[3] = Slot1.DP_47; __SlotChannel[4] = Slot7.DP_14; __SlotChannel[5] = Slot10.DP_18; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_12; __SlotChannel[2] = Slot0.DP_63; __SlotChannel[3] = Slot1.DP_45; __SlotChannel[4] = Slot7.DP_3; __SlotChannel[5] = Slot10.DP_26; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_14; __SlotChannel[2] = Slot0.DP_46; __SlotChannel[3] = Slot1.DP_43; __SlotChannel[4] = Slot7.DP_5; __SlotChannel[5] = Slot10.DP_24; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_7; __SlotChannel[2] = Slot0.DP_44; __SlotChannel[3] = Slot1.DP_41; __SlotChannel[4] = Slot7.DP_15; __SlotChannel[5] = Slot10.DP_22; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_9; __SlotChannel[2] = Slot0.DP_42; __SlotChannel[3] = Slot1.DP_39; __SlotChannel[4] = Slot7.DP_13; __SlotChannel[5] = Slot10.DP_20; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_11; __SlotChannel[2] = Slot0.DP_40; __SlotChannel[3] = Slot1.DP_37; __SlotChannel[4] = Slot7.DP_11; __SlotChannel[5] = Slot10.DP_33; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_13; __SlotChannel[2] = Slot0.DP_38; __SlotChannel[3] = Slot1.DP_35; __SlotChannel[4] = Slot7.DP_9; __SlotChannel[5] = Slot10.DP_35; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_15; __SlotChannel[2] = Slot0.DP_36; __SlotChannel[3] = Slot1.DP_33; __SlotChannel[4] = Slot7.DP_7; __SlotChannel[5] = Slot10.DP_32; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; __SlotChannel[2] = GND; __SlotChannel[3] = GND; __SlotChannel[4] = GND; __SlotChannel[5] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_2; __SlotChannel[2] = Slot0.DP_77; __SlotChannel[3] = Slot4.DP_11; __SlotChannel[4] = Slot7.DP_1; __SlotChannel[5] = Slot10.DP_44; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_6; __SlotChannel[2] = Slot0.DP_75; __SlotChannel[3] = Slot4.DP_13; __SlotChannel[4] = Slot7.DP_0; __SlotChannel[5] = Slot10.DP_46; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_4; __SlotChannel[2] = Slot0.DP_73; __SlotChannel[3] = Slot4.DP_15; __SlotChannel[4] = Slot7.DP_17; __SlotChannel[5] = Slot10.DP_42; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_5; __SlotChannel[2] = Slot0.DP_71; __SlotChannel[3] = Slot4.DP_9; __SlotChannel[4] = Slot7.DP_19; __SlotChannel[5] = Slot10.DP_41; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_3; __SlotChannel[2] = Slot0.DP_69; __SlotChannel[3] = Slot4.DP_7; __SlotChannel[4] = Slot7.DP_21; __SlotChannel[5] = Slot10.DP_47; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_1; __SlotChannel[2] = Slot0.DP_67; __SlotChannel[3] = Slot4.DP_14; __SlotChannel[4] = Slot7.DP_23; __SlotChannel[5] = Slot10.DP_45; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_21; __SlotChannel[2] = Slot0.DP_65; __SlotChannel[3] = Slot4.DP_12; __SlotChannel[4] = Slot7.DP_25; __SlotChannel[5] = Slot10.DP_43; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_23; __SlotChannel[2] = Slot0.DP_57; __SlotChannel[3] = Slot4.DP_10; __SlotChannel[4] = Slot7.DP_46; __SlotChannel[5] = Slot10.DP_30; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_25; __SlotChannel[2] = Slot0.DP_59; __SlotChannel[3] = Slot4.DP_20; __SlotChannel[4] = Slot7.DP_44; __SlotChannel[5] = Slot10.DP_28; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_27; __SlotChannel[2] = Slot0.DP_61; __SlotChannel[3] = Slot4.DP_22; __SlotChannel[4] = Slot7.DP_47; __SlotChannel[5] = Slot10.DP_25; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_19; __SlotChannel[2] = Slot0.DP_79; __SlotChannel[3] = Slot4.DP_24; __SlotChannel[4] = Slot7.DP_45; __SlotChannel[5] = Slot10.DP_31; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_17; __SlotChannel[2] = Slot0.DP_78; __SlotChannel[3] = Slot4.DP_26; __SlotChannel[4] = Slot7.DP_43; __SlotChannel[5] = Slot10.DP_29; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_16; __SlotChannel[2] = Slot0.DP_76; __SlotChannel[3] = Slot4.DP_28; __SlotChannel[4] = Slot7.DP_41; __SlotChannel[5] = Slot10.DP_27; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_39; __SlotChannel[2] = Slot0.DP_74; __SlotChannel[3] = Slot4.DP_30; __SlotChannel[4] = Slot7.DP_20; __SlotChannel[5] = Slot10.DP_14; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_41; __SlotChannel[2] = Slot0.DP_72; __SlotChannel[3] = Slot4.DP_23; __SlotChannel[4] = Slot7.DP_22; __SlotChannel[5] = Slot10.DP_12; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_43; __SlotChannel[2] = Slot0.DP_70; __SlotChannel[3] = Slot4.DP_25; __SlotChannel[4] = Slot7.DP_24; __SlotChannel[5] = Slot10.DP_10; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_45; __SlotChannel[2] = Slot0.DP_68; __SlotChannel[3] = Slot4.DP_31; __SlotChannel[4] = Slot7.DP_26; __SlotChannel[5] = Slot10.DP_15; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_37; __SlotChannel[2] = Slot0.DP_66; __SlotChannel[3] = Slot4.DP_29; __SlotChannel[4] = Slot7.DP_18; __SlotChannel[5] = Slot10.DP_13; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_35; __SlotChannel[2] = Slot0.DP_64; __SlotChannel[3] = Slot4.DP_27; __SlotChannel[4] = Slot7.DP_16; __SlotChannel[5] = Slot10.DP_11; }}
// 	__Pin { __Name = VDD; __Ppid = "40"; __XCoord = (1440,0); __Shape = 16; __PinType = PS; __Connection[0] { __TesterChannel[1] = CPS2; __TesterChannel[2] = CPS3; __TesterChannel[3] = CPS4; __TesterChannel[4] = CPS5; __TesterChannel[5] = CPS6; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_32; __SlotChannel[2] = Slot0.DP_32; __SlotChannel[3] = Slot0.DP_32; __SlotChannel[4] = Slot0.DP_32; __SlotChannel[5] = Slot0.DP_32; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_33; __SlotChannel[2] = Slot0.DP_33; __SlotChannel[3] = Slot0.DP_33; __SlotChannel[4] = Slot0.DP_33; __SlotChannel[5] = Slot0.DP_33; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_0; __SlotChannel[2] = Slot0.DP_34; __SlotChannel[3] = Slot1.DP_49; __SlotChannel[4] = Slot7.DP_31; __SlotChannel[5] = Slot10.DP_8; }}
	__Pin { __Name = K1; __Comment = "Not connected to any hardware."; __XCoord = (1920,360); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_1; __SlotChannel[2] = CBIT_9; __SlotChannel[3] = CBIT_2; __SlotChannel[4] = CBIT_7; __SlotChannel[5] = CBIT_31; }}
	__Pin { __Name = K2; __Comment = "Not connected to any hardware."; __XCoord = (1920,600); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_3; __SlotChannel[2] = CBIT_11; __SlotChannel[3] = CBIT_4; __SlotChannel[4] = CBIT_8; __SlotChannel[5] = CBIT_30; }}
	__Pin { __Name = K3; __Comment = "Not connected to any hardware."; __XCoord = (1920,840); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_6; __SlotChannel[2] = CBIT_14; __SlotChannel[3] = CBIT_5; __SlotChannel[4] = CBIT_10; __SlotChannel[5] = CBIT_29; }}
	__Pin { __Name = K4; __Comment = "Not connected to any hardware."; __XCoord = (1920,1080); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_29; __SlotChannel[2] = CBIT_28; __SlotChannel[3] = CBIT_27; __SlotChannel[4] = CBIT_26; __SlotChannel[5] = CBIT_25; }}
	__Pin { __Name = K5; __Comment = "Not connected to any hardware."; __XCoord = (1920,1320); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_24; __SlotChannel[2] = CBIT_23; __SlotChannel[3] = CBIT_22; __SlotChannel[4] = CBIT_21; __SlotChannel[5] = CBIT_20; }}
	__Pin { __Name = K6; __Comment = "Not connected to any hardware."; __XCoord = (1920,1560); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_19; __SlotChannel[2] = CBIT_18; __SlotChannel[3] = CBIT_17; __SlotChannel[4] = CBIT_16; __SlotChannel[5] = CBIT_15; }}
	__Pin { __Ppid = "1"; __XCoord = (0,0); __Shape = 16; __Connection[0] { }}
	__Background {__Data = (7,1,457,820,544,525,21,3,2,0,510,77,0,0,0,0);}
	__Background {__String = "C8086 DIP";	__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
	__MaxSite = 5;
}
__AdapterBoard HF_parallel_DPS {
	__Comment = "C8086 adapter board for DIP packages. This is an LTX adapter board, designed to test the devices
                   on a Fusion-HF tester, in parallel,with DPS power supply resources.";
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_18; __SlotChannel[2] = Slot0.DP_49; __SlotChannel[3] = Slot1.DP_53; __SlotChannel[4] = Slot7.DP_29; __SlotChannel[5] = Slot10.DP_3; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_20; __SlotChannel[2] = Slot0.DP_50; __SlotChannel[3] = Slot1.DP_55; __SlotChannel[4] = Slot7.DP_27; __SlotChannel[5] = Slot10.DP_0; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_22; __SlotChannel[2] = Slot0.DP_51; __SlotChannel[3] = Slot1.DP_63; __SlotChannel[4] = Slot7.DP_30; __SlotChannel[5] = Slot10.DP_2; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_24; __SlotChannel[2] = Slot0.DP_52; __SlotChannel[3] = Slot1.DP_61; __SlotChannel[4] = Slot7.DP_28; __SlotChannel[5] = Slot10.DP_6; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_26; __SlotChannel[2] = Slot0.DP_53; __SlotChannel[3] = Slot1.DP_59; __SlotChannel[4] = Slot7.DP_2; __SlotChannel[5] = Slot10.DP_4; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_28; __SlotChannel[2] = Slot0.DP_54; __SlotChannel[3] = Slot1.DP_57; __SlotChannel[4] = Slot7.DP_4; __SlotChannel[5] = Slot10.DP_17; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_30; __SlotChannel[2] = Slot0.DP_55; __SlotChannel[3] = Slot1.DP_44; __SlotChannel[4] = Slot7.DP_6; __SlotChannel[5] = Slot10.DP_19; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_29; __SlotChannel[2] = Slot0.DP_56; __SlotChannel[3] = Slot1.DP_46; __SlotChannel[4] = Slot7.DP_8; __SlotChannel[5] = Slot10.DP_21; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_31; __SlotChannel[2] = Slot0.DP_58; __SlotChannel[3] = Slot1.DP_42; __SlotChannel[4] = Slot7.DP_10; __SlotChannel[5] = Slot10.DP_23; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_8; __SlotChannel[2] = Slot0.DP_60; __SlotChannel[3] = Slot1.DP_40; __SlotChannel[4] = Slot7.DP_12; __SlotChannel[5] = Slot10.DP_16; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_10; __SlotChannel[2] = Slot0.DP_62; __SlotChannel[3] = Slot1.DP_47; __SlotChannel[4] = Slot7.DP_14; __SlotChannel[5] = Slot10.DP_18; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_12; __SlotChannel[2] = Slot0.DP_63; __SlotChannel[3] = Slot1.DP_45; __SlotChannel[4] = Slot7.DP_3; __SlotChannel[5] = Slot10.DP_26; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_14; __SlotChannel[2] = Slot0.DP_46; __SlotChannel[3] = Slot1.DP_43; __SlotChannel[4] = Slot7.DP_5; __SlotChannel[5] = Slot10.DP_24; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_7; __SlotChannel[2] = Slot0.DP_44; __SlotChannel[3] = Slot1.DP_41; __SlotChannel[4] = Slot7.DP_15; __SlotChannel[5] = Slot10.DP_22; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_9; __SlotChannel[2] = Slot0.DP_42; __SlotChannel[3] = Slot1.DP_39; __SlotChannel[4] = Slot7.DP_13; __SlotChannel[5] = Slot10.DP_20; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_11; __SlotChannel[2] = Slot0.DP_40; __SlotChannel[3] = Slot1.DP_37; __SlotChannel[4] = Slot7.DP_11; __SlotChannel[5] = Slot10.DP_33; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_13; __SlotChannel[2] = Slot0.DP_38; __SlotChannel[3] = Slot1.DP_35; __SlotChannel[4] = Slot7.DP_9; __SlotChannel[5] = Slot10.DP_35; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_15; __SlotChannel[2] = Slot0.DP_36; __SlotChannel[3] = Slot1.DP_33; __SlotChannel[4] = Slot7.DP_7; __SlotChannel[5] = Slot10.DP_32; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; __SlotChannel[2] = GND; __SlotChannel[3] = GND; __SlotChannel[4] = GND; __SlotChannel[5] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_2; __SlotChannel[2] = Slot0.DP_77; __SlotChannel[3] = Slot4.DP_11; __SlotChannel[4] = Slot7.DP_1; __SlotChannel[5] = Slot10.DP_44; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_6; __SlotChannel[2] = Slot0.DP_75; __SlotChannel[3] = Slot4.DP_13; __SlotChannel[4] = Slot7.DP_0; __SlotChannel[5] = Slot10.DP_46; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_4; __SlotChannel[2] = Slot0.DP_73; __SlotChannel[3] = Slot4.DP_15; __SlotChannel[4] = Slot7.DP_17; __SlotChannel[5] = Slot10.DP_42; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_5; __SlotChannel[2] = Slot0.DP_71; __SlotChannel[3] = Slot4.DP_9; __SlotChannel[4] = Slot7.DP_19; __SlotChannel[5] = Slot10.DP_41; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_3; __SlotChannel[2] = Slot0.DP_69; __SlotChannel[3] = Slot4.DP_7; __SlotChannel[4] = Slot7.DP_21; __SlotChannel[5] = Slot10.DP_47; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_1; __SlotChannel[2] = Slot0.DP_67; __SlotChannel[3] = Slot4.DP_14; __SlotChannel[4] = Slot7.DP_23; __SlotChannel[5] = Slot10.DP_45; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_21; __SlotChannel[2] = Slot0.DP_65; __SlotChannel[3] = Slot4.DP_12; __SlotChannel[4] = Slot7.DP_25; __SlotChannel[5] = Slot10.DP_43; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_23; __SlotChannel[2] = Slot0.DP_57; __SlotChannel[3] = Slot4.DP_10; __SlotChannel[4] = Slot7.DP_46; __SlotChannel[5] = Slot10.DP_30; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_25; __SlotChannel[2] = Slot0.DP_59; __SlotChannel[3] = Slot4.DP_20; __SlotChannel[4] = Slot7.DP_44; __SlotChannel[5] = Slot10.DP_28; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_27; __SlotChannel[2] = Slot0.DP_61; __SlotChannel[3] = Slot4.DP_22; __SlotChannel[4] = Slot7.DP_47; __SlotChannel[5] = Slot10.DP_25; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_19; __SlotChannel[2] = Slot0.DP_79; __SlotChannel[3] = Slot4.DP_24; __SlotChannel[4] = Slot7.DP_45; __SlotChannel[5] = Slot10.DP_31; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_17; __SlotChannel[2] = Slot0.DP_78; __SlotChannel[3] = Slot4.DP_26; __SlotChannel[4] = Slot7.DP_43; __SlotChannel[5] = Slot10.DP_29; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_16; __SlotChannel[2] = Slot0.DP_76; __SlotChannel[3] = Slot4.DP_28; __SlotChannel[4] = Slot7.DP_41; __SlotChannel[5] = Slot10.DP_27; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_39; __SlotChannel[2] = Slot0.DP_74; __SlotChannel[3] = Slot4.DP_30; __SlotChannel[4] = Slot7.DP_20; __SlotChannel[5] = Slot10.DP_14; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_41; __SlotChannel[2] = Slot0.DP_72; __SlotChannel[3] = Slot4.DP_23; __SlotChannel[4] = Slot7.DP_22; __SlotChannel[5] = Slot10.DP_12; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_43; __SlotChannel[2] = Slot0.DP_70; __SlotChannel[3] = Slot4.DP_25; __SlotChannel[4] = Slot7.DP_24; __SlotChannel[5] = Slot10.DP_10; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_45; __SlotChannel[2] = Slot0.DP_68; __SlotChannel[3] = Slot4.DP_31; __SlotChannel[4] = Slot7.DP_26; __SlotChannel[5] = Slot10.DP_15; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_37; __SlotChannel[2] = Slot0.DP_66; __SlotChannel[3] = Slot4.DP_29; __SlotChannel[4] = Slot7.DP_18; __SlotChannel[5] = Slot10.DP_13; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_35; __SlotChannel[2] = Slot0.DP_64; __SlotChannel[3] = Slot4.DP_27; __SlotChannel[4] = Slot7.DP_16; __SlotChannel[5] = Slot10.DP_11; }}
// 	__Pin { __Name = VDD; __Ppid = "40"; __XCoord = (1440,0); __Shape = 16; __PinType = PS; __Connection[0] { __TesterChannel[1] = DPS2; __TesterChannel[2] = DPS3; __TesterChannel[3] = DPS4; __TesterChannel[4] = DPS5; __TesterChannel[5] = DPS6; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_32; __SlotChannel[2] = Slot0.DP_32; __SlotChannel[3] = Slot0.DP_32; __SlotChannel[4] = Slot0.DP_32; __SlotChannel[5] = Slot0.DP_32; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_33; __SlotChannel[2] = Slot0.DP_33; __SlotChannel[3] = Slot0.DP_33; __SlotChannel[4] = Slot0.DP_33; __SlotChannel[5] = Slot0.DP_33; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_0; __SlotChannel[2] = Slot0.DP_34; __SlotChannel[3] = Slot1.DP_49; __SlotChannel[4] = Slot7.DP_31; __SlotChannel[5] = Slot10.DP_8; }}
	__Pin { __Name = K1; __Comment = "Not connected to any hardware."; __XCoord = (1920,360); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_1; __SlotChannel[2] = CBIT_9; __SlotChannel[3] = CBIT_2; __SlotChannel[4] = CBIT_7; __SlotChannel[5] = CBIT_31; }}
	__Pin { __Name = K2; __Comment = "Not connected to any hardware."; __XCoord = (1920,600); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_3; __SlotChannel[2] = CBIT_11; __SlotChannel[3] = CBIT_4; __SlotChannel[4] = CBIT_8; __SlotChannel[5] = CBIT_30; }}
	__Pin { __Name = K3; __Comment = "Not connected to any hardware."; __XCoord = (1920,840); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_6; __SlotChannel[2] = CBIT_14; __SlotChannel[3] = CBIT_5; __SlotChannel[4] = CBIT_10; __SlotChannel[5] = CBIT_29; }}
	__Pin { __Name = K4; __Comment = "Not connected to any hardware."; __XCoord = (1920,1080); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_29; __SlotChannel[2] = CBIT_28; __SlotChannel[3] = CBIT_27; __SlotChannel[4] = CBIT_26; __SlotChannel[5] = CBIT_25; }}
	__Pin { __Name = K5; __Comment = "Not connected to any hardware."; __XCoord = (1920,1320); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_24; __SlotChannel[2] = CBIT_23; __SlotChannel[3] = CBIT_22; __SlotChannel[4] = CBIT_21; __SlotChannel[5] = CBIT_20; }}
	__Pin { __Name = K6; __Comment = "Not connected to any hardware."; __XCoord = (1920,1560); __Shape = 15; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_19; __SlotChannel[2] = CBIT_18; __SlotChannel[3] = CBIT_17; __SlotChannel[4] = CBIT_16; __SlotChannel[5] = CBIT_15; }}
	__Pin { __Ppid = "1"; __XCoord = (0,0); __Shape = 16; __Connection[0] { }}
	__Background {__Data = (7,1,457,820,544,525,21,3,2,0,510,77,0,0,0,0);}
	__Background {__String = "C8086 DIP";	__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
	__MaxSite = 5;
}
__AdapterBoard EX_parallel_OVI {
	__Comment = "C8086 adapter board for FX1 with OVI as power supplies. This is a hand-wired LTX adapter board jig, 
        designed to test the devices on a native Fusion-EX tester, in parallel, with OVI power supply resources.";
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_18; __SlotChannel[2] = Slot0.DP_82; __SlotChannel[3] = Slot1.DP_50; __SlotChannel[4] = Slot2.DP_82; __SlotChannel[5] = Slot4.DP_18; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_20; __SlotChannel[2] = Slot0.DP_84; __SlotChannel[3] = Slot1.DP_52; __SlotChannel[4] = Slot2.DP_84; __SlotChannel[5] = Slot4.DP_20; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_22; __SlotChannel[2] = Slot0.DP_86; __SlotChannel[3] = Slot1.DP_54; __SlotChannel[4] = Slot2.DP_86; __SlotChannel[5] = Slot4.DP_22; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_24; __SlotChannel[2] = Slot0.DP_88; __SlotChannel[3] = Slot1.DP_56; __SlotChannel[4] = Slot2.DP_88; __SlotChannel[5] = Slot4.DP_24; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_26; __SlotChannel[2] = Slot0.DP_90; __SlotChannel[3] = Slot1.DP_58; __SlotChannel[4] = Slot2.DP_90; __SlotChannel[5] = Slot4.DP_26; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_28; __SlotChannel[2] = Slot0.DP_92; __SlotChannel[3] = Slot1.DP_60; __SlotChannel[4] = Slot2.DP_92; __SlotChannel[5] = Slot4.DP_28; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_30; __SlotChannel[2] = Slot0.DP_94; __SlotChannel[3] = Slot1.DP_62; __SlotChannel[4] = Slot2.DP_94; __SlotChannel[5] = Slot4.DP_30; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_29; __SlotChannel[2] = Slot0.DP_93; __SlotChannel[3] = Slot1.DP_61; __SlotChannel[4] = Slot2.DP_93; __SlotChannel[5] = Slot4.DP_29; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_31; __SlotChannel[2] = Slot0.DP_95; __SlotChannel[3] = Slot1.DP_63; __SlotChannel[4] = Slot2.DP_95; __SlotChannel[5] = Slot4.DP_31; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_8; __SlotChannel[2] = Slot0.DP_72; __SlotChannel[3] = Slot1.DP_40; __SlotChannel[4] = Slot2.DP_72; __SlotChannel[5] = Slot4.DP_8; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_10; __SlotChannel[2] = Slot0.DP_74; __SlotChannel[3] = Slot1.DP_42; __SlotChannel[4] = Slot2.DP_74; __SlotChannel[5] = Slot4.DP_10; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_12; __SlotChannel[2] = Slot0.DP_76; __SlotChannel[3] = Slot1.DP_44; __SlotChannel[4] = Slot2.DP_76; __SlotChannel[5] = Slot4.DP_12; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_14; __SlotChannel[2] = Slot0.DP_78; __SlotChannel[3] = Slot1.DP_46; __SlotChannel[4] = Slot2.DP_78; __SlotChannel[5] = Slot4.DP_14; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_7; __SlotChannel[2] = Slot0.DP_71; __SlotChannel[3] = Slot1.DP_39; __SlotChannel[4] = Slot2.DP_71; __SlotChannel[5] = Slot4.DP_7; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_9; __SlotChannel[2] = Slot0.DP_73; __SlotChannel[3] = Slot1.DP_41; __SlotChannel[4] = Slot2.DP_73; __SlotChannel[5] = Slot4.DP_9; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_11; __SlotChannel[2] = Slot0.DP_75; __SlotChannel[3] = Slot1.DP_43; __SlotChannel[4] = Slot2.DP_75; __SlotChannel[5] = Slot4.DP_11; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_13; __SlotChannel[2] = Slot0.DP_77; __SlotChannel[3] = Slot1.DP_45; __SlotChannel[4] = Slot2.DP_77; __SlotChannel[5] = Slot4.DP_13; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_15; __SlotChannel[2] = Slot0.DP_79; __SlotChannel[3] = Slot1.DP_47; __SlotChannel[4] = Slot2.DP_79; __SlotChannel[5] = Slot4.DP_15; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; __SlotChannel[2] = GND; __SlotChannel[3] = GND; __SlotChannel[4] = GND; __SlotChannel[5] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_2; __SlotChannel[2] = Slot0.DP_66; __SlotChannel[3] = Slot1.DP_34; __SlotChannel[4] = Slot2.DP_66; __SlotChannel[5] = Slot4.DP_2; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_6; __SlotChannel[2] = Slot0.DP_70; __SlotChannel[3] = Slot1.DP_38; __SlotChannel[4] = Slot2.DP_70; __SlotChannel[5] = Slot4.DP_6; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_4; __SlotChannel[2] = Slot0.DP_68; __SlotChannel[3] = Slot1.DP_36; __SlotChannel[4] = Slot2.DP_68; __SlotChannel[5] = Slot4.DP_4; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_5; __SlotChannel[2] = Slot0.DP_69; __SlotChannel[3] = Slot1.DP_37; __SlotChannel[4] = Slot2.DP_69; __SlotChannel[5] = Slot4.DP_5; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_3; __SlotChannel[2] = Slot0.DP_67; __SlotChannel[3] = Slot1.DP_35; __SlotChannel[4] = Slot2.DP_67; __SlotChannel[5] = Slot4.DP_3; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_1; __SlotChannel[2] = Slot0.DP_65; __SlotChannel[3] = Slot1.DP_33; __SlotChannel[4] = Slot2.DP_65; __SlotChannel[5] = Slot4.DP_1; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_21; __SlotChannel[2] = Slot0.DP_85; __SlotChannel[3] = Slot1.DP_53; __SlotChannel[4] = Slot2.DP_85; __SlotChannel[5] = Slot4.DP_21; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_23; __SlotChannel[2] = Slot0.DP_87; __SlotChannel[3] = Slot1.DP_55; __SlotChannel[4] = Slot2.DP_87; __SlotChannel[5] = Slot4.DP_23; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_25; __SlotChannel[2] = Slot0.DP_89; __SlotChannel[3] = Slot1.DP_57; __SlotChannel[4] = Slot2.DP_89; __SlotChannel[5] = Slot4.DP_25; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_27; __SlotChannel[2] = Slot0.DP_91; __SlotChannel[3] = Slot1.DP_59; __SlotChannel[4] = Slot2.DP_91; __SlotChannel[5] = Slot4.DP_27; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_19; __SlotChannel[2] = Slot0.DP_83; __SlotChannel[3] = Slot1.DP_51; __SlotChannel[4] = Slot2.DP_83; __SlotChannel[5] = Slot4.DP_19; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_17; __SlotChannel[2] = Slot0.DP_81; __SlotChannel[3] = Slot1.DP_49; __SlotChannel[4] = Slot2.DP_81; __SlotChannel[5] = Slot4.DP_17; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_16; __SlotChannel[2] = Slot0.DP_80; __SlotChannel[3] = Slot1.DP_48; __SlotChannel[4] = Slot2.DP_80; __SlotChannel[5] = Slot4.DP_16; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_39; __SlotChannel[2] = Slot1.DP_7; __SlotChannel[3] = Slot1.DP_71; __SlotChannel[4] = Slot3.DP_7; __SlotChannel[5] = Slot4.DP_39; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_41; __SlotChannel[2] = Slot1.DP_9; __SlotChannel[3] = Slot1.DP_73; __SlotChannel[4] = Slot3.DP_9; __SlotChannel[5] = Slot4.DP_41; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_43; __SlotChannel[2] = Slot1.DP_11; __SlotChannel[3] = Slot1.DP_75; __SlotChannel[4] = Slot3.DP_11; __SlotChannel[5] = Slot4.DP_43; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_45; __SlotChannel[2] = Slot1.DP_13; __SlotChannel[3] = Slot1.DP_77; __SlotChannel[4] = Slot3.DP_13; __SlotChannel[5] = Slot4.DP_45; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_37; __SlotChannel[2] = Slot1.DP_5; __SlotChannel[3] = Slot1.DP_69; __SlotChannel[4] = Slot3.DP_5; __SlotChannel[5] = Slot4.DP_37; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_35; __SlotChannel[2] = Slot1.DP_3; __SlotChannel[3] = Slot1.DP_67; __SlotChannel[4] = Slot3.DP_3; __SlotChannel[5] = Slot4.DP_35; }}
	__Pin { __Name = VDD; __Ppid = "40"; __XCoord = (1440,0); __Shape = 16; __PinType = PS; __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot3.VI_1; __SlotChannel[2] = Slot3.VI_2; __SlotChannel[3] = Slot3.VI_3; __SlotChannel[4] = Slot3.VI_4; __SlotChannel[5] = Slot3.VI_5; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_32; __SlotChannel[2] = Slot0.DP_32; __SlotChannel[3] = Slot0.DP_32; __SlotChannel[4] = Slot0.DP_32; __SlotChannel[5] = Slot0.DP_32; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_33; __SlotChannel[2] = Slot0.DP_33; __SlotChannel[3] = Slot0.DP_33; __SlotChannel[4] = Slot0.DP_33; __SlotChannel[5] = Slot0.DP_33; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_0; __SlotChannel[2] = Slot0.DP_34; __SlotChannel[3] = Slot1.DP_32; __SlotChannel[4] = Slot3.DP_0; __SlotChannel[5] = Slot4.DP_0; }}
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
__AdapterBoard EX_parallel_HCOVI {
	__Comment = "C8086 adapter board for FX1 with HCOVI as power supplies. This is a hand-wired LTX adapter board jig, 
        designed to test the devices on a native Fusion-EX tester, in parallel, with HCOVI power supply resources.";
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_18; __SlotChannel[2] = Slot0.DP_82; __SlotChannel[3] = Slot1.DP_50; __SlotChannel[4] = Slot2.DP_82; __SlotChannel[5] = Slot4.DP_18; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_20; __SlotChannel[2] = Slot0.DP_84; __SlotChannel[3] = Slot1.DP_52; __SlotChannel[4] = Slot2.DP_84; __SlotChannel[5] = Slot4.DP_20; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_22; __SlotChannel[2] = Slot0.DP_86; __SlotChannel[3] = Slot1.DP_54; __SlotChannel[4] = Slot2.DP_86; __SlotChannel[5] = Slot4.DP_22; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_24; __SlotChannel[2] = Slot0.DP_88; __SlotChannel[3] = Slot1.DP_56; __SlotChannel[4] = Slot2.DP_88; __SlotChannel[5] = Slot4.DP_24; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_26; __SlotChannel[2] = Slot0.DP_90; __SlotChannel[3] = Slot1.DP_58; __SlotChannel[4] = Slot2.DP_90; __SlotChannel[5] = Slot4.DP_26; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_28; __SlotChannel[2] = Slot0.DP_92; __SlotChannel[3] = Slot1.DP_60; __SlotChannel[4] = Slot2.DP_92; __SlotChannel[5] = Slot4.DP_28; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_30; __SlotChannel[2] = Slot0.DP_94; __SlotChannel[3] = Slot1.DP_62; __SlotChannel[4] = Slot2.DP_94; __SlotChannel[5] = Slot4.DP_30; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_29; __SlotChannel[2] = Slot0.DP_93; __SlotChannel[3] = Slot1.DP_61; __SlotChannel[4] = Slot2.DP_93; __SlotChannel[5] = Slot4.DP_29; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_31; __SlotChannel[2] = Slot0.DP_95; __SlotChannel[3] = Slot1.DP_63; __SlotChannel[4] = Slot2.DP_95; __SlotChannel[5] = Slot4.DP_31; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_8; __SlotChannel[2] = Slot0.DP_72; __SlotChannel[3] = Slot1.DP_40; __SlotChannel[4] = Slot2.DP_72; __SlotChannel[5] = Slot4.DP_8; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_10; __SlotChannel[2] = Slot0.DP_74; __SlotChannel[3] = Slot1.DP_42; __SlotChannel[4] = Slot2.DP_74; __SlotChannel[5] = Slot4.DP_10; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_12; __SlotChannel[2] = Slot0.DP_76; __SlotChannel[3] = Slot1.DP_44; __SlotChannel[4] = Slot2.DP_76; __SlotChannel[5] = Slot4.DP_12; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_14; __SlotChannel[2] = Slot0.DP_78; __SlotChannel[3] = Slot1.DP_46; __SlotChannel[4] = Slot2.DP_78; __SlotChannel[5] = Slot4.DP_14; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_7; __SlotChannel[2] = Slot0.DP_71; __SlotChannel[3] = Slot1.DP_39; __SlotChannel[4] = Slot2.DP_71; __SlotChannel[5] = Slot4.DP_7; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_9; __SlotChannel[2] = Slot0.DP_73; __SlotChannel[3] = Slot1.DP_41; __SlotChannel[4] = Slot2.DP_73; __SlotChannel[5] = Slot4.DP_9; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_11; __SlotChannel[2] = Slot0.DP_75; __SlotChannel[3] = Slot1.DP_43; __SlotChannel[4] = Slot2.DP_75; __SlotChannel[5] = Slot4.DP_11; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_13; __SlotChannel[2] = Slot0.DP_77; __SlotChannel[3] = Slot1.DP_45; __SlotChannel[4] = Slot2.DP_77; __SlotChannel[5] = Slot4.DP_13; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_15; __SlotChannel[2] = Slot0.DP_79; __SlotChannel[3] = Slot1.DP_47; __SlotChannel[4] = Slot2.DP_79; __SlotChannel[5] = Slot4.DP_15; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; __SlotChannel[2] = GND; __SlotChannel[3] = GND; __SlotChannel[4] = GND; __SlotChannel[5] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_2; __SlotChannel[2] = Slot0.DP_66; __SlotChannel[3] = Slot1.DP_34; __SlotChannel[4] = Slot2.DP_66; __SlotChannel[5] = Slot4.DP_2; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_6; __SlotChannel[2] = Slot0.DP_70; __SlotChannel[3] = Slot1.DP_38; __SlotChannel[4] = Slot2.DP_70; __SlotChannel[5] = Slot4.DP_6; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_4; __SlotChannel[2] = Slot0.DP_68; __SlotChannel[3] = Slot1.DP_36; __SlotChannel[4] = Slot2.DP_68; __SlotChannel[5] = Slot4.DP_4; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_5; __SlotChannel[2] = Slot0.DP_69; __SlotChannel[3] = Slot1.DP_37; __SlotChannel[4] = Slot2.DP_69; __SlotChannel[5] = Slot4.DP_5; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_3; __SlotChannel[2] = Slot0.DP_67; __SlotChannel[3] = Slot1.DP_35; __SlotChannel[4] = Slot2.DP_67; __SlotChannel[5] = Slot4.DP_3; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_1; __SlotChannel[2] = Slot0.DP_65; __SlotChannel[3] = Slot1.DP_33; __SlotChannel[4] = Slot2.DP_65; __SlotChannel[5] = Slot4.DP_1; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_21; __SlotChannel[2] = Slot0.DP_85; __SlotChannel[3] = Slot1.DP_53; __SlotChannel[4] = Slot2.DP_85; __SlotChannel[5] = Slot4.DP_21; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_23; __SlotChannel[2] = Slot0.DP_87; __SlotChannel[3] = Slot1.DP_55; __SlotChannel[4] = Slot2.DP_87; __SlotChannel[5] = Slot4.DP_23; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_25; __SlotChannel[2] = Slot0.DP_89; __SlotChannel[3] = Slot1.DP_57; __SlotChannel[4] = Slot2.DP_89; __SlotChannel[5] = Slot4.DP_25; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_27; __SlotChannel[2] = Slot0.DP_91; __SlotChannel[3] = Slot1.DP_59; __SlotChannel[4] = Slot2.DP_91; __SlotChannel[5] = Slot4.DP_27; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_19; __SlotChannel[2] = Slot0.DP_83; __SlotChannel[3] = Slot1.DP_51; __SlotChannel[4] = Slot2.DP_83; __SlotChannel[5] = Slot4.DP_19; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_17; __SlotChannel[2] = Slot0.DP_81; __SlotChannel[3] = Slot1.DP_49; __SlotChannel[4] = Slot2.DP_81; __SlotChannel[5] = Slot4.DP_17; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_16; __SlotChannel[2] = Slot0.DP_80; __SlotChannel[3] = Slot1.DP_48; __SlotChannel[4] = Slot2.DP_80; __SlotChannel[5] = Slot4.DP_16; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_39; __SlotChannel[2] = Slot1.DP_7; __SlotChannel[3] = Slot1.DP_71; __SlotChannel[4] = Slot3.DP_7; __SlotChannel[5] = Slot4.DP_39; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_41; __SlotChannel[2] = Slot1.DP_9; __SlotChannel[3] = Slot1.DP_73; __SlotChannel[4] = Slot3.DP_9; __SlotChannel[5] = Slot4.DP_41; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_43; __SlotChannel[2] = Slot1.DP_11; __SlotChannel[3] = Slot1.DP_75; __SlotChannel[4] = Slot3.DP_11; __SlotChannel[5] = Slot4.DP_43; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_45; __SlotChannel[2] = Slot1.DP_13; __SlotChannel[3] = Slot1.DP_77; __SlotChannel[4] = Slot3.DP_13; __SlotChannel[5] = Slot4.DP_45; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_37; __SlotChannel[2] = Slot1.DP_5; __SlotChannel[3] = Slot1.DP_69; __SlotChannel[4] = Slot3.DP_5; __SlotChannel[5] = Slot4.DP_37; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_35; __SlotChannel[2] = Slot1.DP_3; __SlotChannel[3] = Slot1.DP_67; __SlotChannel[4] = Slot3.DP_3; __SlotChannel[5] = Slot4.DP_35; }}
	__Pin { __Name = VDD; __Ppid = "40"; __XCoord = (1440,0); __Shape = 16; __PinType = PS_HCOVI; __Connection[0] { __Instrument { "HCOVI" }; __SlotChannel[1] = Slot3.VI_1; __SlotChannel[2] = Slot3.VI_2; __SlotChannel[3] = Slot3.VI_3; __SlotChannel[4] = Slot3.VI_4; __SlotChannel[5] = Slot3.VI_5; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_32; __SlotChannel[2] = Slot0.DP_32; __SlotChannel[3] = Slot0.DP_32; __SlotChannel[4] = Slot0.DP_32; __SlotChannel[5] = Slot0.DP_32; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_33; __SlotChannel[2] = Slot0.DP_33; __SlotChannel[3] = Slot0.DP_33; __SlotChannel[4] = Slot0.DP_33; __SlotChannel[5] = Slot0.DP_33; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_0; __SlotChannel[2] = Slot0.DP_34; __SlotChannel[3] = Slot1.DP_32; __SlotChannel[4] = Slot3.DP_0; __SlotChannel[5] = Slot4.DP_0; }}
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
__AdapterBoard EX_HCOVI_EXHFAdapter {
	__Comment = "C8086 adapter board for DIP packages. This is a Fusion-HF style LTX adapter board,
                   designed to test the devices on a Fusion-EX tester with the EX-to-HF adapter, in parallel, with HCOVI power supply resources.";
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot3.DP_18; __SlotChannel[2] = Slot3.DP_33; __SlotChannel[3] = Slot4.DP_53; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot3.DP_20; __SlotChannel[2] = Slot3.DP_34; __SlotChannel[3] = Slot4.DP_55; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot3.DP_22; __SlotChannel[2] = Slot3.DP_35; __SlotChannel[3] = Slot4.DP_63; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot3.DP_24; __SlotChannel[2] = Slot3.DP_36; __SlotChannel[3] = Slot4.DP_61; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot3.DP_26; __SlotChannel[2] = Slot3.DP_37; __SlotChannel[3] = Slot4.DP_59; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot3.DP_28; __SlotChannel[2] = Slot3.DP_38; __SlotChannel[3] = Slot4.DP_57; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot3.DP_30; __SlotChannel[2] = Slot3.DP_39; __SlotChannel[3] = Slot5.DP_28; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot3.DP_29; __SlotChannel[2] = Slot3.DP_40; __SlotChannel[3] = Slot5.DP_30; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot3.DP_31; __SlotChannel[2] = Slot3.DP_42; __SlotChannel[3] = Slot5.DP_26; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot3.DP_88; __SlotChannel[2] = Slot3.DP_44; __SlotChannel[3] = Slot5.DP_24; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot3.DP_90; __SlotChannel[2] = Slot3.DP_46; __SlotChannel[3] = Slot5.DP_31; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot3.DP_92; __SlotChannel[2] = Slot3.DP_47; __SlotChannel[3] = Slot5.DP_29; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot3.DP_94; __SlotChannel[2] = Slot2.DP_78; __SlotChannel[3] = Slot5.DP_27; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot3.DP_87; __SlotChannel[2] = Slot2.DP_76; __SlotChannel[3] = Slot5.DP_25; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot3.DP_89; __SlotChannel[2] = Slot2.DP_74; __SlotChannel[3] = Slot5.DP_23; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot3.DP_91; __SlotChannel[2] = Slot2.DP_72; __SlotChannel[3] = Slot5.DP_21; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot3.DP_93; __SlotChannel[2] = Slot2.DP_70; __SlotChannel[3] = Slot5.DP_19; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot3.DP_95; __SlotChannel[2] = Slot2.DP_68; __SlotChannel[3] = Slot5.DP_17; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; __SlotChannel[2] = GND; __SlotChannel[3] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot3.DP_82; __SlotChannel[2] = Slot2.DP_61; __SlotChannel[3] = Slot4.DP_91; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot3.DP_86; __SlotChannel[2] = Slot2.DP_59; __SlotChannel[3] = Slot4.DP_93; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot3.DP_84; __SlotChannel[2] = Slot2.DP_57; __SlotChannel[3] = Slot4.DP_95; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot3.DP_85; __SlotChannel[2] = Slot2.DP_55; __SlotChannel[3] = Slot4.DP_89; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot3.DP_83; __SlotChannel[2] = Slot2.DP_53; __SlotChannel[3] = Slot4.DP_87; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot3.DP_81; __SlotChannel[2] = Slot2.DP_51; __SlotChannel[3] = Slot4.DP_94; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot3.DP_21; __SlotChannel[2] = Slot2.DP_49; __SlotChannel[3] = Slot4.DP_92; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot3.DP_23; __SlotChannel[2] = Slot3.DP_41; __SlotChannel[3] = Slot4.DP_90; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot3.DP_25; __SlotChannel[2] = Slot3.DP_43; __SlotChannel[3] = Slot4.DP_20; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot3.DP_27; __SlotChannel[2] = Slot3.DP_45; __SlotChannel[3] = Slot4.DP_22; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot3.DP_19; __SlotChannel[2] = Slot2.DP_63; __SlotChannel[3] = Slot4.DP_24; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot3.DP_17; __SlotChannel[2] = Slot2.DP_62; __SlotChannel[3] = Slot4.DP_26; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot3.DP_16; __SlotChannel[2] = Slot2.DP_60; __SlotChannel[3] = Slot4.DP_28; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_71; __SlotChannel[2] = Slot2.DP_58; __SlotChannel[3] = Slot4.DP_30; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_73; __SlotChannel[2] = Slot2.DP_56; __SlotChannel[3] = Slot4.DP_23; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_75; __SlotChannel[2] = Slot2.DP_54; __SlotChannel[3] = Slot4.DP_25; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_77; __SlotChannel[2] = Slot2.DP_52; __SlotChannel[3] = Slot4.DP_31; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_69; __SlotChannel[2] = Slot2.DP_50; __SlotChannel[3] = Slot4.DP_29; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_67; __SlotChannel[2] = Slot2.DP_48; __SlotChannel[3] = Slot4.DP_27; }}
	__Pin { __Name = VDD; __Ppid = "40"; __XCoord = (1440,0); __Shape = 16; __PinType = PS_HCOVI; __Connection[0] { __Instrument { "HCOVI" }; __SlotChannel[1] = Slot67.VI_1; __SlotChannel[2] = Slot3.VI_7; __SlotChannel[3] = Slot67.VI_7; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_64; __SlotChannel[2] = Slot2.DP_64; __SlotChannel[3] = Slot2.DP_64; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_65; __SlotChannel[2] = Slot2.DP_65; __SlotChannel[3] = Slot2.DP_65; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot3.DP_80; __SlotChannel[2] = Slot2.DP_66; __SlotChannel[3] = Slot4.DP_49; }}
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
__AdapterBoard MX20c_HCOVI_CX_RAPTOR_JIG {
	__Comment = "C8086 adapter board for DIP packages. This is a hand-wired LTX adapter board jig,
                   designed to test the devices on a Fusion-MX20c tester with CX style Raptor Adapter, in parallel, with HCOVI power supply resources.";
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_0; __SlotChannel[2] = Slot0.DP_48; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_1; __SlotChannel[2] = Slot0.DP_49; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_2; __SlotChannel[2] = Slot0.DP_50; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_3; __SlotChannel[2] = Slot0.DP_51; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_4; __SlotChannel[2] = Slot0.DP_52; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_5; __SlotChannel[2] = Slot0.DP_53; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_6; __SlotChannel[2] = Slot0.DP_54; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_7; __SlotChannel[2] = Slot0.DP_55; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_8; __SlotChannel[2] = Slot0.DP_56; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_9; __SlotChannel[2] = Slot0.DP_57; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_10; __SlotChannel[2] = Slot0.DP_58; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_11; __SlotChannel[2] = Slot0.DP_59; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_12; __SlotChannel[2] = Slot0.DP_60; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_13; __SlotChannel[2] = Slot0.DP_61; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_14; __SlotChannel[2] = Slot0.DP_62; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_15; __SlotChannel[2] = Slot0.DP_63; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_16; __SlotChannel[2] = Slot0.DP_64; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_17; __SlotChannel[2] = Slot0.DP_65; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; __SlotChannel[2] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_20; __SlotChannel[2] = Slot0.DP_68; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_21; __SlotChannel[2] = Slot0.DP_69; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_22; __SlotChannel[2] = Slot0.DP_70; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_23; __SlotChannel[2] = Slot0.DP_71; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_24; __SlotChannel[2] = Slot0.DP_72; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_25; __SlotChannel[2] = Slot0.DP_73; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_26; __SlotChannel[2] = Slot0.DP_74; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_27; __SlotChannel[2] = Slot0.DP_75; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_28; __SlotChannel[2] = Slot0.DP_76; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_29; __SlotChannel[2] = Slot0.DP_77; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_30; __SlotChannel[2] = Slot0.DP_78; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_31; __SlotChannel[2] = Slot0.DP_79; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_32; __SlotChannel[2] = Slot0.DP_80; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_33; __SlotChannel[2] = Slot0.DP_81; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_34; __SlotChannel[2] = Slot0.DP_82; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_35; __SlotChannel[2] = Slot0.DP_83; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_36; __SlotChannel[2] = Slot0.DP_84; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_37; __SlotChannel[2] = Slot0.DP_85; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_38; __SlotChannel[2] = Slot0.DP_86; }}
	__Pin { __Name = VDD; __Ppid = "40"; __XCoord = (1440,0); __Shape = 16; __PinType = PS_HCOVI_MX20c; __Connection[0] { __Instrument { "HCOVI" }; __SlotChannel[1] = Slot4.VI_1; __SlotChannel[2] = Slot4.VI_2; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1908,2024); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_67; __SlotChannel[2] = Slot0.DP_67; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1908,2273); __Shape = 15; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_19; __SlotChannel[2] = Slot0.DP_19; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1908,2522); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_18; __SlotChannel[2] = Slot0.DP_66; }}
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
__AdapterBoard Probe_card {
	__Comment = "C8086 probe card.";
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (354,0); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_8; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (223,0); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_9; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (31,119); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_10; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (23,247); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_11; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (23,361); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_12; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (23,488); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_13; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (23,605); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_14; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (23,719); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_15; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (23,846); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_17; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (23,964); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_18; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (23,1081); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_19; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (23,1198); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_26; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (117,1325); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_25; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (244,1325); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_24; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (361,1325); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_23; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (475,1325); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_22; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (605,1325); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_21; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (719,1325); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_20; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (889,1325); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1054,1327); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_27; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1176,1327); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_28; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1298,1329); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_29; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1217); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_30; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1098); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_32; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,978); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_33; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,859); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_34; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,743); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_35; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,624); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_36; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,505); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_37; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,385); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_38; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,266); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_39; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,135); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_3; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1336,0); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_2; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1217,0); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_1; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1098,0); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_0; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (978,0); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_7; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (847,0); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_6; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (728,0); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_5; }}
// 	__Pin { __Name = VDD; __Ppid = "40"; __XCoord = (551,0); __Shape = 16; __PinType = PS; __Connection[0] { __TesterChannel[1] = DPS2; }}
	__Pin { __Name = K1; __Comment = "Not connected to any hardware."; __XCoord = (1813,137); __Shape = 16; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_25; }}
	__Pin { __Name = K2; __Comment = "Not connected to any hardware."; __XCoord = (1813,264); __Shape = 16; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_26; }}
	__Pin { __Name = K3; __Comment = "Not connected to any hardware."; __XCoord = (1813,391); __Shape = 16; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_27; }}
	__Pin { __Name = K4; __Comment = "Not connected to any hardware."; __XCoord = (1813,625); __Shape = 16; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_28; }}
	__Pin { __Name = K5; __Comment = "Not connected to any hardware."; __XCoord = (1813,742); __Shape = 16; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_29; }}
	__Pin { __Name = K6; __Comment = "Not connected to any hardware."; __XCoord = (1813,859); __Shape = 16; __PinType = Cbit; __Connection[0] { __Instrument { "CBIT" }; __SlotChannel[1] = CBIT_30; }}
	__Pin { __Name = Xtal1; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "41"; __XCoord = (1813,1207); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_41; }}
	__Pin { __Name = Xtal2; __Comment = "An external oscillator, not a DUT pin"; __Ppid = "42"; __XCoord = (1813,1321); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_40; }}
	__Pin { __Name = Sync_pin; __Comment = "A debug pin, not a DUT pin"; __Ppid = "43"; __XCoord = (1813,1435); __Shape = 15; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_4; }}
	__Background {__String = "C8086 dice";	__Data = (27,0,697,672,85,18,16,3,1,5,0,0,0,0,0,1);}
}

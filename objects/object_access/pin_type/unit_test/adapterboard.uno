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
__PinType NoConnect1
{
    __Type = NullPin;
}
__PinType NoConnect2
{
    __Type = NullPin;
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
/*PinType PS_HCOVI {
    Type = VIPin;
    Min {
        PowerSupply = Expr { String = "0V"; }
    }
    Max {
        PowerSupply = Expr { String = "8V"; }
        LoadComp = Expr { String = "47uF"; }
    }
    evSetupSelection = Expr { String = "PS_HCOVI.Select.NewSafe.e4"; }
    evSupplyType = Expr { String = "PowerType:HCOVI"; }
    evSetup NewSafe {
        evIntegratorTimeConstant = Expr { String = "150uS"; }
        evGain = Expr { String = "3"; }
    }
}
PinType PS_HCOVI_MX20c {
    Type = VIPin;
    Min {
        PowerSupply = Expr { String = "0V"; }
    }
    Max {
        PowerSupply = Expr { String = "8V"; }
        LoadComp = Expr { String = "47uF"; }
    }
    evSetupSelection = Expr { String = "PS_HCOVI.Select.NewSafe.e4"; }
    evSupplyType = Expr { String = "PowerType:HCOVI"; }
    evSetup NewSafe {
        evIntegratorTimeConstant = Expr { String = "500uS"; }
        evGain = Expr { String = "2.5"; }
    }
}
PinType PS_OVI {
    Type = VIPin;
    Min {
        PowerSupply = Expr { String = "0V"; }
    }
    Max {
        PowerSupply = Expr { String = "8V"; }
        LoadComp = Expr { String = "47uF"; }
    }
    evSetupSelection = Expr { String = "PS_OVI.Select.NewSafe.e4"; }
    evSupplyType = Expr { String = "PowerType:HCOVI"; }
    evSetup NewSafe {
        evIntegratorTimeConstant = Expr { String = "150uS"; }
        evGain = Expr { String = "3"; }
    }
}
PinType PS_VI16B {
    Type = VIPin;
    Min {
        PowerSupply = Expr { String = "0V"; }
    }
    Max {
        PowerSupply = Expr { String = "8V"; }
        LoadComp = Expr { String = "47uF"; }
    }
}
*/
__PinType RFPinType {
__Type = RFPin;
    Min {
        PowerLevel = __Expression { __String = "-30dBm"; }
    }
    Max {
        PowerLevel = __Expression { __String = "0dBm"; }
    }
}
__PinType TMUPinType {
    __Type = TMUPin;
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
	__Pin { __Name = NC1; __Ppid = ""; __XCoord = (1440,120); __Shape = 16; __PinType = NoConnect1; __Connection[0] { }}
	__Pin { __Name = NC2; __Ppid = ""; __XCoord = (1440,120); __Shape = 16; __PinType = NoConnect2; __Connection[0] { }}
}

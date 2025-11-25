Unison:U1.0:S3.5; /* 5.7 */

__PinType BID
{
    __Type = DigitalPin;
    __Direction = Bidirect;
    Min {
        Vil = __Expression { __String = "-1V"; }
        Vih = __Expression { __String = "800mV"; }
    }
    Max {
        Vil = __Expression { __String = "3V"; }
        Vih = __Expression { __String = "5V"; }
    }
}
__PinType IN
{
    __Type = DigitalPin;
    __Direction = Input;
    __Mux = __False;
    Min {
        Vil = __Expression { __String = "-1V"; }
        Vih = __Expression { __String = "800mV"; }
    }
    Max {
        Vil = __Expression { __String = "3V"; }
        Vih = __Expression { __String = "5V"; }
    }
}
__PinType OUT
{
    __Type = DigitalPin;
    __Direction = Output;
}
__AdapterBoard BD_Site_0 {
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
	__Background {__String = "C8086 DIP";	__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,434,820,544,525,21,3,2,0,510,77,0,0,1,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
}
__AdapterBoard BD_Site_1 {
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
	__Background {__String = "C8086 DIP";	__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,434,820,544,525,21,3,2,0,510,77,0,0,1,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
}
__AdapterBoard BD_Site_2 {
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
	__Background {__String = "C8086 DIP";	__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,434,820,544,525,21,3,2,0,510,77,0,0,1,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
}
__AdapterBoard BD_Site_3 {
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
	__Background {__String = "C8086 DIP";	__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,434,820,544,525,21,3,2,0,510,77,0,0,1,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
}
__AdapterBoard BD_Site_4 {
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_36; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_37; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_38; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_39; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_40; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_41; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_42; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_43; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_44; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_45; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_46; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_47; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_48; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_49; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_60; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_61; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_62; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_63; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_64; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_65; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_66; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_67; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_68; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_69; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_70; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_71; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_73; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_74; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_75; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_76; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_77; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_78; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_79; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_80; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_81; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_82; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_83; }}
	__Background {__String = "C8086 DIP";	__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,434,820,544,525,21,3,2,0,510,77,0,0,1,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
}
__AdapterBoard BD_Site_5 {
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_36; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_37; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_38; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_39; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_40; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_41; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_42; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_43; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_44; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_45; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_46; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_47; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_48; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_49; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_60; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_61; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_62; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_63; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_64; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_65; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_66; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_67; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_68; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_69; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_70; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_71; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_73; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_74; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_75; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_76; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_77; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_78; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_79; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_80; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_81; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_82; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_83; }}
	__Background {__String = "C8086 DIP";	__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,434,820,544,525,21,3,2,0,510,77,0,0,1,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
}
__AdapterBoard BD_Site_6 {
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_36; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_37; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_38; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_39; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_40; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_41; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_42; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_43; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_44; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_45; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_46; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_47; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_48; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_49; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_60; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_61; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_62; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_63; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_64; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_65; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_66; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_67; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_68; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_69; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_70; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_71; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_73; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_74; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_75; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_76; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_77; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_78; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_79; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_80; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_81; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_82; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_83; }}
	__Background {__String = "C8086 DIP";	__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,434,820,544,525,21,3,2,0,510,77,0,0,1,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
}
__AdapterBoard BD_Site_7 {
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_36; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_37; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_38; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_39; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_40; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_41; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_42; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_43; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_44; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_45; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_46; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_47; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_48; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_49; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_60; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_61; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_62; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_63; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_64; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_65; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_66; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_67; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_68; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_69; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_70; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_71; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_73; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_74; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_75; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_76; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_77; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_78; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_79; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_80; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_81; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_82; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_83; }}
	__Background {__String = "C8086 DIP";	__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,434,820,544,525,21,3,2,0,510,77,0,0,1,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
}
__AdapterBoard BD_Site_8 {
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_36; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_37; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_38; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_39; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_40; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_41; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_42; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_43; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_44; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_45; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_46; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_47; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_48; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_49; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_60; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_61; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_62; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_63; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_64; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_65; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_66; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_67; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_68; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_69; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_70; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_71; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_73; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_74; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_75; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_76; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_77; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_78; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_79; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_80; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_81; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_82; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_83; }}
	__Background {__String = "C8086 DIP";	__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,434,820,544,525,21,3,2,0,510,77,0,0,1,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
}
__AdapterBoard BD_Site_9 {
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_36; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_37; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_38; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_39; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_40; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_41; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_42; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_43; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_44; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_45; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_46; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_47; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_48; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_49; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_60; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_61; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_62; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_63; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_64; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_65; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_66; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_67; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_68; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_69; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_70; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_71; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_73; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_74; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_75; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_76; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_77; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_78; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_79; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_80; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_81; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_82; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_83; }}
	__Background {__String = "C8086 DIP";	__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,434,820,544,525,21,3,2,0,510,77,0,0,1,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
}
__AdapterBoard BD_Site_10 {
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_36; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_37; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_38; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_39; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_40; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_41; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_42; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_43; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_44; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_45; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_46; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_47; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_48; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_49; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_60; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_61; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_62; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_63; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_64; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_65; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_66; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_67; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_68; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_69; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_70; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_71; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_73; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_74; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_75; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_76; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_77; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_78; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_79; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_80; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_81; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_82; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_83; }}
	__Background {__String = "C8086 DIP";	__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,434,820,544,525,21,3,2,0,510,77,0,0,1,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
}
__AdapterBoard BD_Site_11 {
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_36; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_37; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_38; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_39; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_40; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_41; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_42; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_43; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_44; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_45; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_46; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_47; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_48; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_49; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_60; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_61; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_62; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_63; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_64; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_65; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_66; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_67; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_68; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_69; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_70; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_71; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_73; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_74; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_75; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_76; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_77; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_78; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_79; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_80; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_81; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_82; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_83; }}
	__Background {__String = "C8086 DIP";	__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,434,820,544,525,21,3,2,0,510,77,0,0,1,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
}
__AdapterBoard BD_Site_12 {
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_36; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_37; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_38; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_39; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_40; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_41; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_42; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_43; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_44; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_45; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_46; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_47; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_48; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_49; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_60; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_61; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_62; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_63; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_64; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_65; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_66; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_67; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_68; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_69; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_70; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_71; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_73; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_74; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_75; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_76; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_77; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_78; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_79; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_80; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_81; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_82; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_83; }}
	__Background {__String = "C8086 DIP";	__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,434,820,544,525,21,3,2,0,510,77,0,0,1,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
}
__AdapterBoard BD_Site_13 {
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_36; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_37; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_38; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_39; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_40; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_41; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_42; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_43; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_44; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_45; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_46; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_47; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_48; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_49; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_60; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_61; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_62; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_63; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_64; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_65; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_66; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_67; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_68; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_69; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_70; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_71; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_73; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_74; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_75; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_76; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_77; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_78; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_79; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_80; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_81; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_82; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_83; }}
	__Background {__String = "C8086 DIP";	__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,434,820,544,525,21,3,2,0,510,77,0,0,1,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
}
__AdapterBoard BD_Site_14 {
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_36; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_37; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_38; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_39; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_40; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_41; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_42; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_43; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_44; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_45; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_46; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_47; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_48; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_49; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_60; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_61; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_62; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_63; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_64; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_65; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_66; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_67; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_68; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_69; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_70; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_71; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_73; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_74; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_75; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_76; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_77; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_78; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_79; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_80; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_81; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_82; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_83; }}
	__Background {__String = "C8086 DIP";	__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,434,820,544,525,21,3,2,0,510,77,0,0,1,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
}
__AdapterBoard BD_Site_15 {
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_36; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_37; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_38; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_39; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_40; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_41; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_42; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_43; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_44; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_45; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_46; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_47; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_48; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_49; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_60; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_61; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_62; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_63; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_64; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_65; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_66; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_67; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_68; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_69; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_70; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_71; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_73; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_74; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_75; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_76; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_77; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_78; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_79; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_80; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_81; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_82; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_83; }}
	__Background {__String = "C8086 DIP";	__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,434,820,544,525,21,3,2,0,510,77,0,0,1,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
}
__AdapterBoard BD_Site_16 {
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_36; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_37; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_38; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_39; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_40; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_41; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_42; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_43; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_44; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_45; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_46; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_47; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_48; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_49; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_60; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_61; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_62; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_63; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_64; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_65; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_66; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_67; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_68; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_69; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_70; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_71; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_73; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_74; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_75; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_76; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_77; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_78; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_79; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_80; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_81; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_82; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot4.DP_83; }}
	__Background {__String = "C8086 DIP";	__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,434,820,544,525,21,3,2,0,510,77,0,0,1,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
}
__AdapterBoard BD_5_Sites {
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_18; __SlotChannel[2] = Slot0.DP_49; __SlotChannel[3] = Slot1.DP_53; __SlotChannel[4] = Slot4.DP_32; __SlotChannel[5] = Slot5.DP_9; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_20; __SlotChannel[2] = Slot0.DP_50; __SlotChannel[3] = Slot1.DP_55; __SlotChannel[4] = Slot4.DP_33; __SlotChannel[5] = Slot5.DP_8; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_22; __SlotChannel[2] = Slot0.DP_51; __SlotChannel[3] = Slot1.DP_63; __SlotChannel[4] = Slot4.DP_34; __SlotChannel[5] = Slot5.DP_7; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_24; __SlotChannel[2] = Slot0.DP_52; __SlotChannel[3] = Slot1.DP_61; __SlotChannel[4] = Slot4.DP_35; __SlotChannel[5] = Slot5.DP_6; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_26; __SlotChannel[2] = Slot0.DP_53; __SlotChannel[3] = Slot1.DP_59; __SlotChannel[4] = Slot4.DP_36; __SlotChannel[5] = Slot5.DP_5; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_28; __SlotChannel[2] = Slot0.DP_54; __SlotChannel[3] = Slot1.DP_57; __SlotChannel[4] = Slot4.DP_37; __SlotChannel[5] = Slot5.DP_4; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_30; __SlotChannel[2] = Slot0.DP_55; __SlotChannel[3] = Slot1.DP_44; __SlotChannel[4] = Slot4.DP_38; __SlotChannel[5] = Slot5.DP_3; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_29; __SlotChannel[2] = Slot0.DP_56; __SlotChannel[3] = Slot1.DP_46; __SlotChannel[4] = Slot4.DP_39; __SlotChannel[5] = Slot5.DP_2; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_31; __SlotChannel[2] = Slot0.DP_58; __SlotChannel[3] = Slot1.DP_42; __SlotChannel[4] = Slot4.DP_40; __SlotChannel[5] = Slot5.DP_1; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_8; __SlotChannel[2] = Slot0.DP_60; __SlotChannel[3] = Slot1.DP_40; __SlotChannel[4] = Slot4.DP_41; __SlotChannel[5] = Slot5.DP_0; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_10; __SlotChannel[2] = Slot0.DP_62; __SlotChannel[3] = Slot1.DP_47; __SlotChannel[4] = Slot4.DP_42; __SlotChannel[5] = Slot4.DP_95; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_12; __SlotChannel[2] = Slot0.DP_63; __SlotChannel[3] = Slot1.DP_45; __SlotChannel[4] = Slot4.DP_43; __SlotChannel[5] = Slot4.DP_94; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_14; __SlotChannel[2] = Slot0.DP_46; __SlotChannel[3] = Slot1.DP_43; __SlotChannel[4] = Slot4.DP_44; __SlotChannel[5] = Slot4.DP_93; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_7; __SlotChannel[2] = Slot0.DP_44; __SlotChannel[3] = Slot1.DP_41; __SlotChannel[4] = Slot4.DP_45; __SlotChannel[5] = Slot4.DP_92; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_9; __SlotChannel[2] = Slot0.DP_42; __SlotChannel[3] = Slot1.DP_39; __SlotChannel[4] = Slot4.DP_46; __SlotChannel[5] = Slot4.DP_91; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_11; __SlotChannel[2] = Slot0.DP_40; __SlotChannel[3] = Slot1.DP_37; __SlotChannel[4] = Slot4.DP_47; __SlotChannel[5] = Slot4.DP_90; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_13; __SlotChannel[2] = Slot0.DP_38; __SlotChannel[3] = Slot1.DP_35; __SlotChannel[4] = Slot4.DP_48; __SlotChannel[5] = Slot4.DP_89; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_15; __SlotChannel[2] = Slot0.DP_36; __SlotChannel[3] = Slot1.DP_33; __SlotChannel[4] = Slot4.DP_49; __SlotChannel[5] = Slot4.DP_88; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; __SlotChannel[2] = GND; __SlotChannel[3] = GND; __SlotChannel[4] = GND; __SlotChannel[5] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_2; __SlotChannel[2] = Slot0.DP_77; __SlotChannel[3] = Slot4.DP_11; __SlotChannel[4] = Slot4.DP_50; __SlotChannel[5] = Slot4.DP_87; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_6; __SlotChannel[2] = Slot0.DP_75; __SlotChannel[3] = Slot4.DP_13; __SlotChannel[4] = Slot4.DP_51; __SlotChannel[5] = Slot4.DP_86; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_4; __SlotChannel[2] = Slot0.DP_73; __SlotChannel[3] = Slot4.DP_15; __SlotChannel[4] = Slot4.DP_52; __SlotChannel[5] = Slot4.DP_85; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_5; __SlotChannel[2] = Slot0.DP_71; __SlotChannel[3] = Slot4.DP_9; __SlotChannel[4] = Slot4.DP_53; __SlotChannel[5] = Slot4.DP_84; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_3; __SlotChannel[2] = Slot0.DP_69; __SlotChannel[3] = Slot4.DP_7; __SlotChannel[4] = Slot4.DP_54; __SlotChannel[5] = Slot4.DP_83; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_1; __SlotChannel[2] = Slot0.DP_67; __SlotChannel[3] = Slot4.DP_14; __SlotChannel[4] = Slot4.DP_55; __SlotChannel[5] = Slot4.DP_82; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_21; __SlotChannel[2] = Slot0.DP_65; __SlotChannel[3] = Slot4.DP_12; __SlotChannel[4] = Slot4.DP_56; __SlotChannel[5] = Slot4.DP_81; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_23; __SlotChannel[2] = Slot0.DP_57; __SlotChannel[3] = Slot4.DP_10; __SlotChannel[4] = Slot4.DP_57; __SlotChannel[5] = Slot4.DP_80; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_25; __SlotChannel[2] = Slot0.DP_59; __SlotChannel[3] = Slot4.DP_20; __SlotChannel[4] = Slot4.DP_58; __SlotChannel[5] = Slot4.DP_79; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_27; __SlotChannel[2] = Slot0.DP_61; __SlotChannel[3] = Slot4.DP_22; __SlotChannel[4] = Slot4.DP_59; __SlotChannel[5] = Slot4.DP_78; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_19; __SlotChannel[2] = Slot0.DP_79; __SlotChannel[3] = Slot4.DP_24; __SlotChannel[4] = Slot4.DP_60; __SlotChannel[5] = Slot4.DP_77; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_17; __SlotChannel[2] = Slot0.DP_78; __SlotChannel[3] = Slot4.DP_26; __SlotChannel[4] = Slot4.DP_61; __SlotChannel[5] = Slot4.DP_76; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_16; __SlotChannel[2] = Slot0.DP_76; __SlotChannel[3] = Slot4.DP_28; __SlotChannel[4] = Slot4.DP_62; __SlotChannel[5] = Slot4.DP_75; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_39; __SlotChannel[2] = Slot0.DP_74; __SlotChannel[3] = Slot4.DP_30; __SlotChannel[4] = Slot4.DP_63; __SlotChannel[5] = Slot4.DP_74; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_41; __SlotChannel[2] = Slot0.DP_72; __SlotChannel[3] = Slot4.DP_23; __SlotChannel[4] = Slot4.DP_64; __SlotChannel[5] = Slot4.DP_73; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_43; __SlotChannel[2] = Slot0.DP_70; __SlotChannel[3] = Slot4.DP_25; __SlotChannel[4] = Slot4.DP_65; __SlotChannel[5] = Slot4.DP_72; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_45; __SlotChannel[2] = Slot0.DP_68; __SlotChannel[3] = Slot4.DP_31; __SlotChannel[4] = Slot4.DP_66; __SlotChannel[5] = Slot4.DP_71; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_37; __SlotChannel[2] = Slot0.DP_66; __SlotChannel[3] = Slot4.DP_29; __SlotChannel[4] = Slot4.DP_67; __SlotChannel[5] = Slot4.DP_70; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_35; __SlotChannel[2] = Slot0.DP_64; __SlotChannel[3] = Slot4.DP_27; __SlotChannel[4] = Slot4.DP_68; __SlotChannel[5] = Slot4.DP_69; }}
	__Background {__Data = (7,1,457,820,544,525,21,3,2,0,510,77,0,0,0,0);}
	__Background {__String = "C8086 DIP";	__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
	__MaxSite = 5;
}
__AdapterBoard BD_3_Sites {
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
	__Background {__Data = (7,1,457,820,544,525,21,3,2,0,510,77,0,0,0,0);}
	__Background {__String = "C8086 DIP";       __Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
	__MaxSite = 3;
}
__AdapterBoard BD_2_Sites {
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
	__Background {__Data = (7,1,457,820,544,525,21,3,2,0,510,77,0,0,0,0);}
	__Background {__String = "C8086 DIP";       __Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
	__MaxSite = 2;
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

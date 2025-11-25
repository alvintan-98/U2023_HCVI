Unison:U1.0:S3.5; /* 5.7 */

__PinType BID
{
    __Type = Norm;
    __Direction = Bidirect;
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
__PinType IN
{
    __Type = Norm;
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
    __Type = Norm;
    __Direction = Output;
    __Mux = __False;
}
__AdapterBoard BD_Site_1 {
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
	__Background {__String = "C8086 DIP";	__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,434,820,544,525,21,3,2,0,510,77,0,0,1,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
}
__AdapterBoard BD_Site_2 {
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
	__Background {__String = "C8086 DIP";	__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,434,820,544,525,21,3,2,0,510,77,0,0,1,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
}
__AdapterBoard BD_Site_3 {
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
	__Background {__String = "C8086 DIP";	__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,434,820,544,525,21,3,2,0,510,77,0,0,1,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
}
__AdapterBoard BD_Site_4 {
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot111.DP_4; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot111.DP_5; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot111.DP_6; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot111.DP_7; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot111.DP_8; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot111.DP_9; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot111.DP_10; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot111.DP_11; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot111.DP_12; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot111.DP_13; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot111.DP_14; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot111.DP_15; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot115.DP_0; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot115.DP_1; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot115.DP_12; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot115.DP_13; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot115.DP_14; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot115.DP_15; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_0; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_1; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_2; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_3; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_4; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_5; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_6; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_7; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_9; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_10; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_11; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_12; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_13; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_14; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot110.DP_15; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_0; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_1; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_2; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot116.DP_3; }}
	__Background {__String = "C8086 DIP";	__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,434,820,544,525,21,3,2,0,510,77,0,0,1,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
}
__AdapterBoard BD_5_Sites {
	__Pin { __Name = AD14; __Ppid = "2"; __XCoord = (0,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_2; __SlotChannel[2] = Slot19.DP_1; __SlotChannel[3] = Slot50.DP_5; __SlotChannel[4] = Slot111.DP_0; __SlotChannel[5] = Slot109.DP_9; }}
	__Pin { __Name = AD13; __Ppid = "3"; __XCoord = (0,240); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_4; __SlotChannel[2] = Slot19.DP_2; __SlotChannel[3] = Slot50.DP_7; __SlotChannel[4] = Slot111.DP_1; __SlotChannel[5] = Slot109.DP_8; }}
	__Pin { __Name = AD12; __Ppid = "4"; __XCoord = (0,360); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_6; __SlotChannel[2] = Slot19.DP_3; __SlotChannel[3] = Slot50.DP_15; __SlotChannel[4] = Slot111.DP_2; __SlotChannel[5] = Slot109.DP_7; }}
	__Pin { __Name = AD11; __Ppid = "5"; __XCoord = (0,480); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; __SlotChannel[2] = Slot19.DP_4; __SlotChannel[3] = Slot50.DP_13; __SlotChannel[4] = Slot111.DP_3; __SlotChannel[5] = Slot109.DP_6; }}
	__Pin { __Name = AD10; __Ppid = "6"; __XCoord = (0,600); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_10; __SlotChannel[2] = Slot19.DP_5; __SlotChannel[3] = Slot50.DP_11; __SlotChannel[4] = Slot111.DP_4; __SlotChannel[5] = Slot109.DP_5; }}
	__Pin { __Name = AD9; __Ppid = "7"; __XCoord = (0,720); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_12; __SlotChannel[2] = Slot19.DP_6; __SlotChannel[3] = Slot50.DP_9; __SlotChannel[4] = Slot111.DP_5; __SlotChannel[5] = Slot109.DP_4; }}
	__Pin { __Name = AD8; __Ppid = "8"; __XCoord = (0,840); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_14; __SlotChannel[2] = Slot19.DP_7; __SlotChannel[3] = Slot48.DP_12; __SlotChannel[4] = Slot111.DP_6; __SlotChannel[5] = Slot109.DP_3; }}
	__Pin { __Name = AD7; __Ppid = "9"; __XCoord = (0,960); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_13; __SlotChannel[2] = Slot19.DP_8; __SlotChannel[3] = Slot48.DP_14; __SlotChannel[4] = Slot111.DP_7; __SlotChannel[5] = Slot109.DP_2; }}
	__Pin { __Name = AD6; __Ppid = "10"; __XCoord = (0,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_15; __SlotChannel[2] = Slot19.DP_10; __SlotChannel[3] = Slot48.DP_10; __SlotChannel[4] = Slot111.DP_8; __SlotChannel[5] = Slot109.DP_1; }}
	__Pin { __Name = AD5; __Ppid = "11"; __XCoord = (0,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; __SlotChannel[2] = Slot19.DP_12; __SlotChannel[3] = Slot48.DP_8; __SlotChannel[4] = Slot111.DP_9; __SlotChannel[5] = Slot109.DP_0; }}
	__Pin { __Name = AD4; __Ppid = "12"; __XCoord = (0,1320); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_10; __SlotChannel[2] = Slot19.DP_14; __SlotChannel[3] = Slot48.DP_15; __SlotChannel[4] = Slot111.DP_10; __SlotChannel[5] = Slot116.DP_15; }}
	__Pin { __Name = AD3; __Ppid = "13"; __XCoord = (0,1440); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_12; __SlotChannel[2] = Slot19.DP_15; __SlotChannel[3] = Slot48.DP_13; __SlotChannel[4] = Slot111.DP_11; __SlotChannel[5] = Slot116.DP_14; }}
	__Pin { __Name = AD2; __Ppid = "14"; __XCoord = (0,1560); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_14; __SlotChannel[2] = Slot15.DP_14; __SlotChannel[3] = Slot48.DP_11; __SlotChannel[4] = Slot111.DP_12; __SlotChannel[5] = Slot116.DP_13; }}
	__Pin { __Name = AD1; __Ppid = "15"; __XCoord = (0,1680); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_7; __SlotChannel[2] = Slot15.DP_12; __SlotChannel[3] = Slot48.DP_9; __SlotChannel[4] = Slot111.DP_13; __SlotChannel[5] = Slot116.DP_12; }}
	__Pin { __Name = AD0; __Ppid = "16"; __XCoord = (0,1800); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_9; __SlotChannel[2] = Slot15.DP_10; __SlotChannel[3] = Slot48.DP_7; __SlotChannel[4] = Slot111.DP_14; __SlotChannel[5] = Slot116.DP_11; }}
	__Pin { __Name = NMI; __Ppid = "17"; __XCoord = (0,1920); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_11; __SlotChannel[2] = Slot15.DP_8; __SlotChannel[3] = Slot48.DP_5; __SlotChannel[4] = Slot111.DP_15; __SlotChannel[5] = Slot116.DP_10; }}
	__Pin { __Name = INTR; __Ppid = "18"; __XCoord = (0,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_13; __SlotChannel[2] = Slot15.DP_6; __SlotChannel[3] = Slot48.DP_3; __SlotChannel[4] = Slot115.DP_0; __SlotChannel[5] = Slot116.DP_9; }}
	__Pin { __Name = Clk; __Ppid = "19"; __XCoord = (0,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_15; __SlotChannel[2] = Slot15.DP_4; __SlotChannel[3] = Slot48.DP_1; __SlotChannel[4] = Slot115.DP_1; __SlotChannel[5] = Slot116.DP_8; }}
	__Pin { __Name = Gnd; __Ppid = "20"; __XCoord = (0,2280); __Shape = 16; __PinType = Ground; __Connection[0] { __Instrument { "GND" }; __SlotChannel[1] = GND; __SlotChannel[2] = GND; __SlotChannel[3] = GND; __SlotChannel[4] = GND; __SlotChannel[5] = GND; }}
	__Pin { __Name = RES; __Ppid = "21"; __XCoord = (1440,2280); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; __SlotChannel[2] = Slot14.DP_13; __SlotChannel[3] = Slot112.DP_11; __SlotChannel[4] = Slot115.DP_2; __SlotChannel[5] = Slot116.DP_7; }}
	__Pin { __Name = Ready; __Ppid = "22"; __XCoord = (1440,2160); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_6; __SlotChannel[2] = Slot14.DP_11; __SlotChannel[3] = Slot112.DP_13; __SlotChannel[4] = Slot115.DP_3; __SlotChannel[5] = Slot116.DP_6; }}
	__Pin { __Name = Test0; __Ppid = "23"; __XCoord = (1440,2040); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; __SlotChannel[2] = Slot14.DP_9; __SlotChannel[3] = Slot112.DP_15; __SlotChannel[4] = Slot115.DP_4; __SlotChannel[5] = Slot116.DP_5; }}
	__Pin { __Name = QS1; __Ppid = "24"; __XCoord = (1440,1920); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; __SlotChannel[2] = Slot14.DP_7; __SlotChannel[3] = Slot112.DP_9; __SlotChannel[4] = Slot115.DP_5; __SlotChannel[5] = Slot116.DP_4; }}
	__Pin { __Name = QS0; __Ppid = "25"; __XCoord = (1440,1800); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; __SlotChannel[2] = Slot14.DP_5; __SlotChannel[3] = Slot112.DP_7; __SlotChannel[4] = Slot115.DP_6; __SlotChannel[5] = Slot116.DP_3; }}
	__Pin { __Name = S0; __Ppid = "26"; __XCoord = (1440,1680); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; __SlotChannel[2] = Slot14.DP_3; __SlotChannel[3] = Slot112.DP_14; __SlotChannel[4] = Slot115.DP_7; __SlotChannel[5] = Slot116.DP_2; }}
	__Pin { __Name = S1; __Ppid = "27"; __XCoord = (1440,1560); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_5; __SlotChannel[2] = Slot14.DP_1; __SlotChannel[3] = Slot112.DP_12; __SlotChannel[4] = Slot115.DP_8; __SlotChannel[5] = Slot116.DP_1; }}
	__Pin { __Name = S2; __Ppid = "28"; __XCoord = (1440,1440); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_7; __SlotChannel[2] = Slot19.DP_9; __SlotChannel[3] = Slot112.DP_10; __SlotChannel[4] = Slot115.DP_9; __SlotChannel[5] = Slot116.DP_0; }}
	__Pin { __Name = Lock; __Ppid = "29"; __XCoord = (1440,1320); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_9; __SlotChannel[2] = Slot19.DP_11; __SlotChannel[3] = Slot114.DP_4; __SlotChannel[4] = Slot115.DP_10; __SlotChannel[5] = Slot110.DP_15; }}
	__Pin { __Name = RQ_GT1; __Ppid = "30"; __XCoord = (1440,1200); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_11; __SlotChannel[2] = Slot19.DP_13; __SlotChannel[3] = Slot114.DP_6; __SlotChannel[4] = Slot115.DP_11; __SlotChannel[5] = Slot110.DP_14; }}
	__Pin { __Name = RQ_GT0; __Ppid = "31"; __XCoord = (1440,1080); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_3; __SlotChannel[2] = Slot14.DP_15; __SlotChannel[3] = Slot114.DP_8; __SlotChannel[4] = Slot115.DP_12; __SlotChannel[5] = Slot110.DP_13; }}
	__Pin { __Name = RD; __Ppid = "32"; __XCoord = (1440,960); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_1; __SlotChannel[2] = Slot14.DP_14; __SlotChannel[3] = Slot114.DP_10; __SlotChannel[4] = Slot115.DP_13; __SlotChannel[5] = Slot110.DP_12; }}
	__Pin { __Name = MN_MX; __Ppid = "33"; __XCoord = (1440,840); __Shape = 16; __PinType = IN; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; __SlotChannel[2] = Slot14.DP_12; __SlotChannel[3] = Slot114.DP_12; __SlotChannel[4] = Slot115.DP_14; __SlotChannel[5] = Slot110.DP_11; }}
	__Pin { __Name = BHE_S7; __Ppid = "34"; __XCoord = (1440,720); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_7; __SlotChannel[2] = Slot14.DP_10; __SlotChannel[3] = Slot114.DP_14; __SlotChannel[4] = Slot115.DP_15; __SlotChannel[5] = Slot110.DP_10; }}
	__Pin { __Name = A19_S6; __Ppid = "35"; __XCoord = (1440,600); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_9; __SlotChannel[2] = Slot14.DP_8; __SlotChannel[3] = Slot114.DP_7; __SlotChannel[4] = Slot110.DP_0; __SlotChannel[5] = Slot110.DP_9; }}
	__Pin { __Name = A18_S5; __Ppid = "36"; __XCoord = (1440,480); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_11; __SlotChannel[2] = Slot14.DP_6; __SlotChannel[3] = Slot114.DP_9; __SlotChannel[4] = Slot110.DP_1; __SlotChannel[5] = Slot110.DP_8; }}
	__Pin { __Name = A17_S4; __Ppid = "37"; __XCoord = (1440,360); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_13; __SlotChannel[2] = Slot14.DP_4; __SlotChannel[3] = Slot114.DP_15; __SlotChannel[4] = Slot110.DP_2; __SlotChannel[5] = Slot110.DP_7; }}
	__Pin { __Name = A16_S3; __Ppid = "38"; __XCoord = (1440,240); __Shape = 16; __PinType = OUT; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_5; __SlotChannel[2] = Slot14.DP_2; __SlotChannel[3] = Slot114.DP_13; __SlotChannel[4] = Slot110.DP_3; __SlotChannel[5] = Slot110.DP_6; }}
	__Pin { __Name = AD15; __Ppid = "39"; __XCoord = (1440,120); __Shape = 16; __PinType = BID; __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_3; __SlotChannel[2] = Slot14.DP_0; __SlotChannel[3] = Slot114.DP_11; __SlotChannel[4] = Slot110.DP_4; __SlotChannel[5] = Slot110.DP_5; }}
	__Background {__Data = (7,1,457,820,544,525,21,3,2,0,510,77,0,0,0,0);}
	__Background {__String = "C8086 DIP";	__Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
	__MaxSite = 5;
}
__AdapterBoard BD_3_Sites {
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
	__Background {__Data = (7,1,457,820,544,525,21,3,2,0,510,77,0,0,0,0);}
	__Background {__String = "C8086 DIP";       __Data = (27,0,598,1045,67,18,16,3,1,4,0,0,0,0,0,1);}
	__Background {__Data = (7,0,122,22,63,63,16,3,2,0,33,23,0,0,0,0);}
	__MaxSite = 3;
}
__AdapterBoard BD_2_Sites {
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

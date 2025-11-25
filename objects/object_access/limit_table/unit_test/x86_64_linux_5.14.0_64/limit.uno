Unison:U0.1:S4.3;
__LimitTable LimitTable_1 {
    __GBSetting = __Off;
    __LimitDefault {
        __Increment = __None;
    }
    __FileHeader {
        __Name = "FileHeader Name";
        __LimitType = "FileHeader LimitType";
        __Revision = "Revision 1.0";
        __Date = "Sep 1, 2010";
        __Comment = "FileHeader Comment";
    }
    __LimitStruct 10 {
        __Units = "A";
        __DlogText = "DlogText 10";
        __Name = Name_10;
        __SimulateValue = __Expression { __String = "1.0"; }
        __Limits[0] {
            __LowLimit = __Expression { __String = "-1.0"; }
            __HighLimit = __Expression { __String = "2.0"; }
            __Bin = BadDUT;
        }
    }
    __LimitStruct 20 {
        __SimulateValue = __Expression { __String = "1.5"; }
        __Name = Name_20;
        __Limits[0] {
            __LowLimit = __Expression { __String = "0"; }
            __HighLimit = __Expression { __String = "3"; }
        }
    }
    __LimitStruct 30 {
        __SimulateValue = __Expression { __String = "1.5"; }
        __Name = Name_30;
        __Limits[0] {
            __LowLimit = __Expression { __String = "1"; }
            __HighLimit = __Expression { __String = "3"; }
            __Bin = BadDUT;
        }
    }
    __Group "LimitGrp_1" {
        __LimitStruct 100 {
            __Units = "uA";
            __DlogText = "DlogText 100";
            __Name = Name_100;
            __SimulateValue = __Expression { __String = "1.0"; }
            __Limits[0] {
                __LowLimit = __Expression { __String = "-1.0"; }
                __HighLimit = __Expression { __String = "2.0"; }
                __Bin = BadDUT;
            }
        }
        __LimitStruct 101 {
            __DlogText = "Log 101_A";
            __Limits[0] {
                __HighLimit = __Expression { __String = "2.1"; }
                __Bin = BadDUT;
            }
        }
    }
    __Group "LimitGrp_2" {
        __LimitStruct 200 {
            __Units = "mA";
            __DlogText = "DlogText 200";
            __Name = Name_200;
            __SimulateValue = __Expression { __String = "0.1"; }
            __Limits[0] {
                __LowLimit = __Expression { __String = "-0.1"; }
                __HighLimit = __Expression { __String = "0.2"; }
            }
        }
    }
}

__BinMap MainBinMap {
    __Bin GoodDUT = 1;
    __Bin BadDUT = 2;
    __Bin Bin_4 = 3;
    __Bin Bin_101 = 4;
    __Bin evResetBin = 0;
}
__Bin GoodDUT {
    __Number = 1000;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin BadDUT {
    __Number = 2000;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Bin_4 {
    __Number = 4;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin Bin_101 {
    __Number = 101;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}

__TestProg testProg {
        __AdapterBoard = SimpleAdapter;
}
__AdapterBoard SimpleAdapter {
	__Pin { __Name = Data0; __XCoord = (0,0); __Shape = 0; __PinType = DigitalPin; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; __SlotChannel[2] = Slot16.DP_10; }
	}
	__Pin { __Name = Data1; __XCoord = (0,0); __Shape = 0; __PinType = DigitalPin; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; __SlotChannel[2] = Slot16.DP_11; }
	}
	__Pin { __Name = Data2; __XCoord = (0,0); __Shape = 0; __PinType = DigitalPin; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; __SlotChannel[2] = Slot16.DP_12; }
	}
	__Pin { __Name = Data3; __XCoord = (0,0); __Shape = 0; __PinType = DigitalPin; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; __SlotChannel[2] = Slot16.DP_13; }
	}
	__Pin { __Name = Vcc; __XCoord = (0,0); __Shape = 0; __PinType = PowerPin; 
		__Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_4; __SlotChannel[2] = Slot2.VI_5; }
	}
	__MaxSite = 2;
}
__PinType DigitalPin {
__Type = DigitalPin;
    __Mux = __False;
}
__PinType PowerPin {
__Type = VIPin;
}

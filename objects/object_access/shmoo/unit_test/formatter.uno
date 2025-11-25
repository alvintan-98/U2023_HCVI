Unison:SyntaxRevision7.000000;
__TestProg TestProg {
    __Device = "TestDev";
    __AdapterBoard = EvenOdd_Generic;
}
__SubFlow StartFlow {
    __TestGroup TestGroup1 {
        __XCoord = (22,21);
        __Port[0] {
            __PortPosition = 72;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "10000000";
        __Exec = __Test {
            __Entry[0] = AllLevelsZero;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block0;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LTXC::DCTest;
                }
            }
        }
    }
}
__PinType pwt_out_pt {
    __Type = DigitalPin;
}
__AdapterBoard EvenOdd_Generic {
	__Pin { __Name = P000; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_0; __SlotChannel[2] = @Slot0.DP_32; }
	}
	__Pin { __Name = P001; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_2; __SlotChannel[2] = @Slot0.DP_34; }
	}
	__Pin { __Name = P002; __Ppid = "2"; __XCoord = (0,2); __Shape = 16; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_4; __SlotChannel[2] = @Slot0.DP_36; }
	}
	__Pin { __Name = P003; __Ppid = "3"; __XCoord = (0,3); __Shape = 16; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_6; __SlotChannel[2] = @Slot0.DP_38; }
	}
        __Pin { __Name = LongPinName; __Ppid = "4"; __XCoord = (0,4); __Shape = 16; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_8; __SlotChannel[2] = @Slot0.DP_40; }
	}
	__MaxSite = 2;
	__SyncToConfig = __True;
}
__PinGroup AllPins {
	__Group = __Expression { __String = "P000+P001+P002+P003"; }
}
__Levels AllLevelsZero {
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Title = DigitalZero;
    	__Group = __Expression { __String = "AllPins"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "300mV"; }
    	Vol = __Expression { __String = "0V"; }
    	Voh = __Expression { __String = "0V"; }
    	Iol = __Expression { __String = "0mA"; }
    	Ioh = __Expression { __String = "0mA"; }
    	Vref = __Expression { __String = "0V"; }
    }
}
__Levels LongParamNameLevels {
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Title = LongNameLevelsTitle123456789;
    	__Group = __Expression { __String = "AllPins"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "300mV"; }
    	Vol = __Expression { __String = "0V"; }
    	Voh = __Expression { __String = "0V"; }
    	Iol = __Expression { __String = "0mA"; }
    	Ioh = __Expression { __String = "10mA"; }
    	Vref = __Expression { __String = "0V"; }
    }
}
__Axis Axis1 {
    __Title = "X Title";
    __NumberSteps = __Expression { __String = "15"; }
    __ExpressionVariance {
        __PinGroup = __Expression { __String = "AllPins"; }
        __Start = __Expression { __String = "1V"; }
        __Stop = __Expression { __String = "4V"; }
        __SendTo "AllLevelsZero.Voh.DigitalZero";
    }
}
__Axis Axis2 {
    __Title = "Y Title";
    __NumberSteps = __Expression { __String = "4"; }
    __ExpressionVariance {
        __Start = __Expression { __String = "0mA"; }
        __Stop = __Expression { __String = "100mA"; }
        __SendTo "AllLevelsZero.Ioh.DigitalZero";
    }
}
__Axis Axis3 {
    __NumberSteps = __Expression { __String = "4"; }
    __ExpressionVariance {
        __Start = __Expression { __String = "1V"; }
    }
}
__Axis AxisLong1 {
    __NumberSteps = __Expression { __String = "10"; }
    __ExpressionVariance {
        __PinGroup = __Expression { __String = "P000+P001+P002+P003+LongPinName"; }
        __Start = __Expression { __String = "-500nA"; }
        __Stop = __Expression { __String = "-100nA"; }
        __SendTo "LongParamNameLevels.Ioh.LongNameLevelsTitle123456789";
        __SendTo "LongParamNameLevels.Iol.LongNameLevelsTitle123456789";
    }
}
__Axis AxisLong2 {
    __NumberSteps = __Expression { __String = "3"; }
    __ExpressionVariance {
        __Start = __Expression { __String = "0.1"; }
        __Stop = __Expression { __String = "0.3"; }
        __SendTo "LongParamNameLevels.Vol.LongNameLevelsTitle123456789";
    }
}
__Axis AxisLong3 {
    __NumberSteps = __Expression { __String = "10"; }
    __ExpressionVariance {
        __PinGroup = __Expression { __String = "InvalidPinName"; }
        __Start = __Expression { __String = "-400uA"; }
        __Stop = __Expression { __String = "-100uA"; }
        __SendTo "LongParamNameLevels.Iol.LongNameLevelsTitle123456789";
    }
}
__Shmoo Shmoo1 {
    __Axis = Axis1;
    __TestSpace {
        __Algorithm = "SCAN";
    }
}
__Shmoo Shmoo2 {
    __Axis = Axis1;
    __Axis = Axis2;
    __TestSpace {
        __Algorithm = "SCAN";
    }
}
__Shmoo Shmoo3 {
    __Axis = Axis1;
    __TestSpace {
        __Algorithm = "LINEAR_SEARCH";
    }
}
__Shmoo Shmoo4 {
    __Axis = Axis1;
    __Axis = Axis2;
    __TestSpace {
        __Algorithm = "LINEAR_SEARCH";
    }
}
__Shmoo Shmoo5 {
}
__Shmoo Shmoo6 {
    __Axis = Axis3;
}
__Shmoo ShmooLong1 {
    __Axis = AxisLong1;
    __Axis = AxisLong2;
    __TestSpace {
        __Algorithm = "LINEAR_SEARCH";
    }
}
__Shmoo ShmooLong2 {
    __Axis = AxisLong1;
}
__Shmoo ShmooLong3 {
    __Axis = AxisLong3;
}

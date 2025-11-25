Unison:U1.0:S4.3;

__PinType my_pt {
__Type = ResourcePin;
}
__PinType my_pt1 {
    __Type = DigitalPin;
    __Direction = Bidirect;
}

__AdapterBoard my_lb {
	__Pin { __Name = pinCal; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DIBUCAL" }; __Resource = shared; __SlotChannel[1] = Slot9.CAL_1; }
	}
	__Pin { __Name = pinDmm; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "DMM34401A,DMM3458A" }; __Resource = shared; __SlotChannel[1] = Slot208.DMM_1; }
	}
	__Pin { __Name = pin10; __XCoord = (0,0); __Shape = 16; __PinType = my_pt1; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_80; __SlotChannel[2] = Slot0.DP_36; }
	}
}

__TestProg my_test {
    __ParamCheck = 1;
        __AdapterBoard = my_lb;
        __BinMap =         __BinMap  {
        }
        __Mode = 0x00000000, 0x00000000, 0x00000001;
        __FunctionalFails = 1;
        __IOStreamList[0] {
           __IOStreamType = DataViewIO;
           __IOStreamCode = 0x00001bff;
        }
        __LotTypeSummary = "Lot";
        __ReportSummary = "Final";
}



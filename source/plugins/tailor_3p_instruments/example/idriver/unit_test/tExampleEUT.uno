Unison:U1.0:S4.1;

__PinType ResPinType {
  __Type = ResourcePin;
}

__AdapterBoard my_lb {
  __Pin { __Name = pin1; __XCoord = (0,0); __Shape = 16; __PinType = ResPinType;
  		__Connection[0] { __Instrument { "TEXAMPLE" }; __SlotChannel[1] = Slot18.TEXAMPLE_1; __SlotChannel[2] = Slot50.TEXAMPLE_1; }
  }	
  __Pin { __Name = pinDmm; __XCoord = (0,0); __Shape = 0; __PinType = ResPinType; 
		__Connection[0] { __Instrument { "DMM34401A,DMM3458A" }; __Resource = shared; __SlotChannel[1] = Slot208.DMM_1; }
  }

  __MaxSite = 2;
}

__PinGroup pgAll {
  __Group = __Expression { __String = "pin1"; }
}

__TestProg my_test {
  __ParamCheck = 1;
  __AdapterBoard = my_lb;
}

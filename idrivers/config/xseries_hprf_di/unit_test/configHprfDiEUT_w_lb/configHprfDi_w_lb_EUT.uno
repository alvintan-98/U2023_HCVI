Unison:U1.0:S3.6; /* 5.7 */

__PinType ResPT {
    __Type = ResourcePin;
}

__PinType cbit_pt {
    __Type = CBitPin;
}

__AdapterBoard AdapterBoard {
  __Pin { __Name = XIOPin; __XCoord = (0,0); __Shape = 0; __PinType = ResPT;
    __Connection[0] { __Instrument { "SSBAIO" }; __SlotChannel[1] = Slot1.IO_1; __SlotChannel[2] = Slot1.IO_1; }
  }
  __Pin { __Name = pin1; __XCoord = (100,0); __Shape = 16; __PinType = cbit_pt; 
    __Connection[0] { __Instrument { "HPRFDICBIT" }; __SlotChannel[1] = Slot232.CBIT_1; __SlotChannel[2] = Slot232.CBIT_33;}
  }
  __Pin { __Name = pin2; __XCoord = (100,0); __Shape = 16; __PinType = cbit_pt; 
    __Connection[0] { __Instrument { "HPRFDICBIT" }; __SlotChannel[1] = Slot232.CBIT_2; __SlotChannel[2] = Slot232.CBIT_34;}
  }
  __MaxSite = 2;
  __SyncToConfig = __True;
}

__TestProg TestProg {
    __ParamCheck = 1;
    __OperatorVariable[0] = Verbose;
    __AdapterBoard = AdapterBoard;
}

__OperatorVariable Verbose {
    __Comment = "Verbose Level 0 - 10";
    __Expression = __Expression { __String = "4"; __Type = INTEGER; }
    __UserMode = Production;
}

Unison:U1.0:S4.3;

__PinType my_pt {
__Type = ResourcePin;
}

__PinType null_pt {
  __Type = NullPin;
}

__PinType cbit_pt {
__Type = CBitPin;
  __Direction = Input;
}

__AdapterBoard my_lb_dflt {
	__Pin { __Name = pinI2C; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUI2C" }; __SlotChannel[1] = @Slot0.I2C_1; __SlotChannel[2] = @Slot1.I2C_1; }
	}
	__Pin { __Name = pinSPI; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUSPI" }; __SlotChannel[1] = @Slot0.SPI_1; __SlotChannel[2] = @Slot1.SPI_1; }
	}
	__MaxSite = 2;
	__SyncToConfig = __True;
}

__AdapterBoard my_lb_vtap {
	__Pin { __Name = pinI2C; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUI2C" }; __SlotChannel[1] = @Slot0.I2C_1; __SlotChannel[2] = @Slot1.I2C_1; }
	}
	__Pin { __Name = pinSPI; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUSPI" }; __SlotChannel[1] = @Slot0.SPI_1; __SlotChannel[2] = @Slot1.SPI_1; }
	}
	__Pin { __Name = cbit32; __XCoord = (  0,0); __Shape = 16; __PinType = cbit_pt; 
		__Connection[0] { __Instrument { "SDU3CBIT" }; __SlotChannel[1] = @Slot0.CBIT_32; __SlotChannel[2] = @Slot1.CBIT_30; }
	}
	__Pin { __Name = cbit31; __XCoord = (100,0); __Shape = 16; __PinType = cbit_pt; 
		__Connection[0] { __Instrument { "SDU3CBIT" }; __SlotChannel[1] = @Slot0.CBIT_31; __SlotChannel[2] = @Slot1.CBIT_31; }
	}
	__Pin { __Name = cbit30; __XCoord = (200,0); __Shape = 16; __PinType = cbit_pt; 
		__Connection[0] { __Instrument { "SDU3CBIT" }; __SlotChannel[1] = @Slot0.CBIT_30; __SlotChannel[2] = @Slot1.CBIT_32; }
	}
	__MaxSite = 2;
	__SyncToConfig = __True;
}

__AdapterBoard my_lb {
	__Pin { __Name = pinI2C; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUI2C" }; __SlotChannel[1] = @Slot0.I2C_1; __SlotChannel[2] = @Slot1.I2C_1; }
	}
	__Pin { __Name = pinBusIO; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUIO" }; __SlotChannel[1] = @Slot0.IO_1; __SlotChannel[2] = @Slot1.IO_1; }
	}
	__Pin { __Name = pinSPI; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SDUSPI" }; __SlotChannel[1] = @Slot0.SPI_1; __SlotChannel[2] = @Slot1.SPI_1; }
	}
	__Pin { __Name = cbit32; __XCoord = (  0,0); __Shape = 16; __PinType = cbit_pt; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = @Slot0.CBIT_32; __SlotChannel[2] = @Slot1.CBIT_30; }
	}
	__Pin { __Name = cbit31; __XCoord = (100,0); __Shape = 16; __PinType = cbit_pt; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = @Slot0.CBIT_31; __SlotChannel[2] = @Slot1.CBIT_31; }
	}
	__Pin { __Name = cbit30; __XCoord = (200,0); __Shape = 16; __PinType = cbit_pt; 
		__Connection[0] { __Instrument { "SDUCBIT" }; __SlotChannel[1] = @Slot0.CBIT_30; __SlotChannel[2] = @Slot1.CBIT_32; }
	}
	__MaxSite = 2;
	__SyncToConfig = __True;
}


__PinGroup cbitPinGroup {
  __Group = __Expression { __String = "cbit32+cbit31+cbit30"; }
}

__TestProg my_test {
  __ParamCheck = 1;
  __AdapterBoard = my_lb_dflt;
  __BinMap = __BinMap {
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



Unison:U1.0:S3.6;

__PinType resPT {
    __Type = ResourcePin;
}

__PinType viGang2PT {
  __Type = VIPin;
      __ControlFlags EnableGanging = __True;
  Min {
    PinCurrent = __Expression { __String = "100mA"; }
    PinVoltage = __Expression { __String = "-1V"; }
    LoadComp = __Expression { __String = "10uF"; }
  }
  Max {
    PinCurrent = __Expression { __String = "3.9A"; }
    PinVoltage = __Expression { __String = "1V"; }
    LoadComp = __Expression { __String = "500uF*2"; }
  }
}

__PinType viGang3PT {
  __Type = VIPin;
  __ControlFlags EnableGanging = __True;
  Min {
    PinCurrent = __Expression { __String = "100mA"; }
    PinVoltage = __Expression { __String = "-1V"; }
    LoadComp = __Expression { __String = "10uF"; }
  }
  Max {
    PinCurrent = __Expression { __String = "5.9A"; }
    PinVoltage = __Expression { __String = "1V"; }
    LoadComp = __Expression { __String = "500uF*3"; }
  }
}

__PinType viGang4PT {
  __Type = VIPin;
    __ControlFlags EnableGanging = __True;
  Min {
    PinCurrent = __Expression { __String = "100mA"; }
    PinVoltage = __Expression { __String = "-1V"; }
    LoadComp = __Expression { __String = "10uF"; }
  }
  Max {
    PinCurrent = __Expression { __String = "7.9A"; }
    PinVoltage = __Expression { __String = "1V"; }
    LoadComp = __Expression { __String = "500uF*4"; }
  }
}

__PinType viPT {
  __Type = VIPin;
    __ControlFlags EnableGanging = __True;
  Min {
    PinCurrent = __Expression { __String = "-1.9A"; }
    PinVoltage = __Expression { __String = "-2V"; }
    LoadComp = __Expression { __String = "10uF"; }
  }
  Max {
    PinCurrent = __Expression { __String = "1.9A"; }
    PinVoltage = __Expression { __String = "8V"; }
    LoadComp = __Expression { __String = "500uF"; }
  }
}

__PinType viGang8BadPT {
  __Type = VIPin;
    __ControlFlags EnableGanging = __True;
  Min {
    PinCurrent = __Expression { __String = "100mA"; }
    PinVoltage = __Expression { __String = "-1V"; }
    LoadComp = __Expression { __String = "10uF"; }
  }
  Max {
    PinCurrent = __Expression { __String = "8.1A"; }
    PinVoltage = __Expression { __String = "1V"; }
    LoadComp = __Expression { __String = "500uF*4"; }
  }
}

__AdapterBoard my_lb {
	__Pin { __Name = trigpin; __XCoord = (0,0); __Shape = 0; __PinType = resPT; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_1; }
	}
	__Pin { __Name = pinDmm; __XCoord = (0,0); __Shape = 0; __PinType = resPT; 
		__Connection[0] { __Instrument { "DMM34401A" }; __Resource = shared; __SlotChannel[1] = Slot208.DMM_1; }
	}
	__Pin { __Name = abus1; __XCoord = (480,0); __Shape = 16; __PinType = resPT; 
		__Connection[0] { __Instrument { "SSBAABUS" }; __SlotChannel[1] = Slot1.ABUS_1; __SlotChannel[2] = Slot33.ABUS_1; }
	}
	__Pin { __Name = abus2; __XCoord = (480,0); __Shape = 16; __PinType = resPT; 
		__Connection[0] { __Instrument { "SSBAABUS" }; __SlotChannel[1] = Slot1.ABUS_2; __SlotChannel[2] = Slot33.ABUS_2; }
	}
	__Pin { __Name = abus3; __XCoord = (480,0); __Shape = 16; __PinType = resPT; 
		__Connection[0] { __Instrument { "SSBAABUS" }; __SlotChannel[1] = Slot1.ABUS_3; __SlotChannel[2] = Slot33.ABUS_3; }
	}
	__Pin { __Name = abus4; __XCoord = (480,0); __Shape = 16; __PinType = resPT; 
		__Connection[0] { __Instrument { "SSBAABUS" }; __SlotChannel[1] = Slot1.ABUS_4; __SlotChannel[2] = Slot33.ABUS_4; }
	}
	__Pin { __Name = pinb1c12; __XCoord = (480,0); __Shape = 16; __PinType = viPT; 
		__Connection[0] { __Instrument { "PADPS1" }; __SlotChannel[1] = Slot3.VI_1; __SlotChannel[2] = Slot3.VI_2; }
	}
	__Pin { __Name = pinb1c34; __XCoord = (480,0); __Shape = 16; __PinType = viPT; 
		__Connection[0] { __Instrument { "PADPS1" }; __SlotChannel[1] = Slot3.VI_3; __SlotChannel[2] = Slot3.VI_4; }
	}
	__Pin { __Name = pinb2c12; __XCoord = (480,0); __Shape = 16; __PinType = viPT; 
		__Connection[0] { __Instrument { "PADPS1" }; __SlotChannel[1] = Slot4.VI_1; __SlotChannel[2] = Slot4.VI_2; }
	}
	__Pin { __Name = pin1; __XCoord = (0,0); __Shape = 0; __PinType = viPT; 
		__Connection[0] { __Instrument { "PADPS1" }; __SlotChannel[1] = Slot5.VI_1; __SlotChannel[2] = Slot39.VI_1; }
	}
	__Pin { __Name = pin2; __XCoord = (0,0); __Shape = 0; __PinType = viPT; 
		__Connection[0] { __Instrument { "PADPS1" }; __SlotChannel[1] = Slot5.VI_2; __SlotChannel[2] = Slot39.VI_2; }
	}
	__Pin { __Name = pin3; __XCoord = (0,0); __Shape = 0; __PinType = viPT; 
		__Connection[0] { __Instrument { "PADPS1" }; __SlotChannel[1] = Slot5.VI_3; __SlotChannel[2] = Slot39.VI_3; }
	}
	__Pin { __Name = pin4; __XCoord = (0,0); __Shape = 0; __PinType = viPT; 
		__Connection[0] { __Instrument { "PADPS1" }; __SlotChannel[1] = Slot5.VI_4; __SlotChannel[2] = Slot39.VI_4; }
	}
	__Pin { __Name = pinGang2a; __XCoord = (0,0); __Shape = 0; __PinType = viGang2PT; 
		__Connection[0] { __Instrument { "PADPS1" }; __SlotChannel[1] = Slot8.VI_1; __SlotChannel[2] = Slot8.VI_3; }
	}
	__Pin { __Name = pinGang2b; __XCoord = (0,0); __Shape = 0; __PinType = viGang2PT; 
		__Connection[0] { __Instrument { "PADPS1" }; __SlotChannel[1] = Slot14.VI_3; __SlotChannel[2] = Slot35.VI_3; }
	}
	__Pin { __Name = pinGang3; __XCoord = (0,0); __Shape = 0; __PinType = viGang3PT; 
		__Connection[0] { __Instrument { "PADPS1" }; __SlotChannel[1] = Slot36.VI_1; __SlotChannel[2] = Slot40.VI_1; }
	}
	__Pin { __Name = pinGang4; __XCoord = (0,0); __Shape = 0; __PinType = viGang4PT; 
		__Connection[0] { __Instrument { "PADPS1" }; __SlotChannel[1] = Slot37.VI_1; __SlotChannel[2] = Slot46.VI_1; }
	}
	/****************************************************/
	/* ganged pins aliases should not results in faults */
	/****************************************************/
	__Pin { __Name = pinAliasG2; __XCoord = (0,0); __Shape = 0; __PinType = viGang2PT; 
		__Connection[0] { __Instrument { "PADPS1" }; __SlotChannel[1] = Slot8.VI_1; __SlotChannel[2] = Slot8.VI_3; }
	}
	/********************************************************/
	/* attempt to gang over curent should results in faults */
	/********************************************************/
	__Pin { __Name = pinBadOverCurrentG8; __XCoord = (0,0); __Shape = 0; __PinType = viGang8BadPT; 
		__Connection[0] { __Instrument { "PADPS1" }; __SlotChannel[1] = Slot38.VI_1; __SlotChannel[2] = Slot6.VI_1; }
	}
	/*******************************************************/
	/* attempt to gang slave pins should results in faults */
	/*******************************************************/
/*	__Pin { __Name = pinBadSlaveG2a; __XCoord = (0,0); __Shape = 0; __PinType = viGang2PT; 
		__Connection[0] { __Instrument { "PADPS1" }; __SlotChannel[1] = Slot38.VI_2; __SlotChannel[2] = Slot38.VI_4; }
	}
	__Pin { __Name = pinBadSlaveG2b; __XCoord = (0,0); __Shape = 0; __PinType = viGang2PT; 
		__Connection[0] { __Instrument { "PADPS1" }; __SlotChannel[1] = Slot8.VI_2; __SlotChannel[2] = Slot8.VI_4; }
	}
	__Pin { __Name = pinBadSlaveG3a; __XCoord = (0,0); __Shape = 0; __PinType = viGang3PT; 
		__Connection[0] { __Instrument { "PADPS1" }; __SlotChannel[1] = Slot38.VI_2; __SlotChannel[2] = Slot36.VI_2; }
	}
	__Pin { __Name = pinBadSlaveG3b; __XCoord = (0,0); __Shape = 0; __PinType = viGang3PT; 
		__Connection[0] { __Instrument { "PADPS1" }; __SlotChannel[1] = Slot38.VI_3; __SlotChannel[2] = Slot36.VI_3; }
	}
	__Pin { __Name = pinBadSlaveG3c; __XCoord = (0,0); __Shape = 0; __PinType = viGang3PT; 
		__Connection[0] { __Instrument { "PADPS1" }; __SlotChannel[1] = Slot38.VI_4; __SlotChannel[2] = Slot36.VI_4; }
	}
	__Pin { __Name = pinBadSlaveG4a; __XCoord = (0,0); __Shape = 0; __PinType = viGang4PT; 
		__Connection[0] { __Instrument { "PADPS1" }; __SlotChannel[1] = Slot38.VI_2; __SlotChannel[2] = Slot37.VI_2; }
	}
	__Pin { __Name = pinBadSlaveG4b; __XCoord = (0,0); __Shape = 0; __PinType = viGang4PT; 
		__Connection[0] { __Instrument { "PADPS1" }; __SlotChannel[1] = Slot38.VI_3; __SlotChannel[2] = Slot37.VI_3; }
	}
	__Pin { __Name = pinBadSlaveG4c; __XCoord = (0,0); __Shape = 0; __PinType = viGang4PT; 
		__Connection[0] { __Instrument { "PADPS1" }; __SlotChannel[1] = Slot38.VI_4; __SlotChannel[2] = Slot37.VI_4; }
	}
*/
	/**************************************************************************/
	/* attempt to gang unavailable pins should results in faults              */
	/* Driver constructs gangs from lowest to highest gang multiplier         */
	/* thus can test static ganging only with higher gang multiplier.         */
	/* Testing with lower gang multiplier eill be tested with dynamic ganging */
	/**************************************************************************/
/*	__Pin { __Name = pinBadUnavailableG3; __XCoord = (0,0); __Shape = 0; __PinType = viGang3PT; 
		__Connection[0] { __Instrument { "PADPS1" }; __SlotChannel[1] = Slot8.VI_1; __SlotChannel[2] = Slot35.VI_1; }
	}
	__Pin { __Name = pinBadUnavailableG4; __XCoord = (0,0); __Shape = 0; __PinType = viGang4PT; 
		__Connection[0] { __Instrument { "PADPS1" }; __SlotChannel[1] = Slot36.VI_1; __SlotChannel[2] = Slot35.VI_1; }
	}
*/
	/********************************************************/
	/* attempt to dynamically gang bad pins should results in faults */
	/********************************************************/
/*	__Pin { __Name = pinBadWrongPinType; __XCoord = (0,0); __Shape = 0; __PinType = resPT; 
		__Connection[0] { __Instrument { "PADPS1" }; __SlotChannel[1] = Slot7.VI_3; __SlotChannel[2] = Slot7.VI_4; }
	}
	__Pin { __Name = pinBadUnavailable; __XCoord = (0,0); __Shape = 0; __PinType = viPT; 
		__Connection[0] { __Instrument { "PADPS1" }; __SlotChannel[1] = Slot14.VI_1; __SlotChannel[2] = Slot7.VI_1; }
	}
*/	__MaxSite = 2;

}

__PinGroup abus12
{
  __Group = __Expression { __String = "abus1+abus2"; }
}
__PinGroup abus34
{
  __Group = __Expression { __String = "abus3+abus4"; }
}
__PinGroup pinsb12c12
{
  __Group = __Expression { __String = "pinb1c12+pinb2c12"; }
}
__PinGroup pgGang1
{
  __Group = __Expression { __String = "pin1+pin2+pin3+pin4"; }
}
__PinGroup pgGang2
{
  __Group = __Expression { __String = "pinGang2a+pinGang2b"; }
}
__PinGroup pgAll
{
  __Group = __Expression { __String = "pinsb12c12+pinb1c34+pgGang1+pgGang2+pinGang3+pinGang4"; }
}

__TestProg my_test {
  __ParamCheck = 1;
  __AdapterBoard = my_lb;
}

__SyncTable MySyncTable {
  __SyncRow MySyncRef1 {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "trigpin"; }
    __DestinationPins = __Expression { __String = "pgAll"; }
  }
}

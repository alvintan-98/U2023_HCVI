Unison:U1.0:S3.6; 

__PinType null_pt {
    __Type = NullPin;
}

__PinType my_pt {
__Type = ResourcePin;
}

__PinType hcovi1PT {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-1A"; }
        PinVoltage = __Expression { __String = "-8V"; }
        LoadCapacitance = __Expression { __String = "10uF"; }
    }
    Max {
        PinCurrent = __Expression { __String = "1A"; }
        PinVoltage = __Expression { __String = "8V"; }
        LoadCapacitance = __Expression { __String = "500uF"; }
    }
}

__PinType hcoviGang2PT {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "100mA"; }
        PinVoltage = __Expression { __String = "-1V"; }
        LoadCapacitance = __Expression { __String = "10uF"; }
    }
    Max {
        PinCurrent = __Expression { __String = "1.9A"; }
        PinVoltage = __Expression { __String = "1V"; }
        LoadCapacitance = __Expression { __String = "500uF*2"; }
    }
}

__PinType hcoviGang3PT {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "100mA"; }
        PinVoltage = __Expression { __String = "-1V"; }
        LoadCapacitance = __Expression { __String = "10uF"; }
    }
    Max {
        PinCurrent = __Expression { __String = "2.9A"; }
        PinVoltage = __Expression { __String = "1V"; }
        LoadCapacitance = __Expression { __String = "500uF*3"; }
    }
}

__PinType hcoviGang4PT {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "100mA"; }
        PinVoltage = __Expression { __String = "-1V"; }
        LoadCapacitance = __Expression { __String = "10uF"; }
    }
    Max {
        PinCurrent = __Expression { __String = "3.9A"; }
        PinVoltage = __Expression { __String = "1V"; }
        LoadCapacitance = __Expression { __String = "500uF*4"; }
    }
}

__PinType hcoviGang5PT {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "100mA"; }
        PinVoltage = __Expression { __String = "-1V"; }
        LoadCapacitance = __Expression { __String = "10uF"; }
    }
    Max {
        PinCurrent = __Expression { __String = "4.9A"; }
        PinVoltage = __Expression { __String = "1V"; }
        LoadCapacitance = __Expression { __String = "500uF*5"; }
    }
}

__PinType hcoviGang6PT {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "100mA"; }
        PinVoltage = __Expression { __String = "-1V"; }
        LoadCapacitance = __Expression { __String = "10uF"; }
    }
    Max {
        PinCurrent = __Expression { __String = "5.9A"; }
        PinVoltage = __Expression { __String = "1V"; }
        LoadCapacitance = __Expression { __String = "500uF*6"; }
    }
}

__PinType hcoviGang7PT {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "100mA"; }
        PinVoltage = __Expression { __String = "-1V"; }
        LoadCapacitance = __Expression { __String = "10uF"; }
    }
    Max {
        PinCurrent = __Expression { __String = "6.9A"; }
        PinVoltage = __Expression { __String = "1V"; }
        LoadCapacitance = __Expression { __String = "500uF*7"; }
    }
}

__PinType hcoviGang8PT {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "100mA"; }
        PinVoltage = __Expression { __String = "-1V"; }
        LoadCapacitance = __Expression { __String = "10uF"; }
    }
    Max {
        PinCurrent = __Expression { __String = "7.9A"; }
        PinVoltage = __Expression { __String = "1V"; }
        LoadCapacitance = __Expression { __String = "500uF*8"; }
    }
}


__AdapterBoard my_lb {
    __Pin { __Name = trigpin; __XCoord = (0,0); __Shape = 0; __PinType = my_pt; 
		__Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_1; __SlotChannel[2] = SYSTRIGOUT_1; }
    }
    __Pin { __Name = pinb1c12; __XCoord = (480,0); __Shape = 16; __PinType = hcovi1PT;
		__Connection[0] { __Instrument { "HCOVI" }; __SlotChannel[1] = Slot8.VI_1; __SlotChannel[2] = Slot8.VI_3; }
    }
    __Pin { __Name = pinb1c34; __XCoord = (480,0); __Shape = 16; __PinType = hcovi1PT;
		__Connection[0] { __Instrument { "HCOVI" }; __SlotChannel[1] = Slot8.VI_5; __SlotChannel[2] = Slot8.VI_7; }
    }
    __Pin { __Name = hcoviChan1; __XCoord = (0,0); __Shape = 0; __PinType = hcovi1PT; 
		__Connection[0] { __Instrument { "HCOVI" }; __SlotChannel[1] = Slot3.VI_1; __SlotChannel[2] = Slot4.VI_1; }
    }
    __Pin { __Name = hcoviChan2; __XCoord = (0,0); __Shape = 0; __PinType = hcovi1PT; 
		__Connection[0] { __Instrument { "HCOVI" }; __SlotChannel[1] = Slot3.VI_2; __SlotChannel[2] = Slot4.VI_2; }
    }
    __Pin { __Name = hcoviChan3; __XCoord = (0,0); __Shape = 0; __PinType = hcovi1PT; 
		__Connection[0] { __Instrument { "HCOVI" }; __SlotChannel[1] = Slot3.VI_3; __SlotChannel[2] = Slot4.VI_3; }
    }
    __Pin { __Name = hcoviChan4; __XCoord = (0,0); __Shape = 0; __PinType = hcovi1PT; 
		__Connection[0] { __Instrument { "HCOVI" }; __SlotChannel[1] = Slot3.VI_4; __SlotChannel[2] = Slot4.VI_4; }
    }
    __Pin { __Name = hcoviChan5; __XCoord = (0,0); __Shape = 0; __PinType = hcovi1PT; 
		__Connection[0] { __Instrument { "HCOVI" }; __SlotChannel[1] = Slot3.VI_5; __SlotChannel[2] = Slot4.VI_5; }
    }
    __Pin { __Name = hcoviChan6; __XCoord = (0,0); __Shape = 0; __PinType = hcovi1PT; 
		__Connection[0] { __Instrument { "HCOVI" }; __SlotChannel[1] = Slot3.VI_6; __SlotChannel[2] = Slot4.VI_6; }
    }
    __Pin { __Name = hcoviChan7; __XCoord = (0,0); __Shape = 0; __PinType = hcovi1PT; 
		__Connection[0] { __Instrument { "HCOVI" }; __SlotChannel[1] = Slot3.VI_7; __SlotChannel[2] = Slot4.VI_7; }
    }
    __Pin { __Name = hcoviChan8; __XCoord = (0,0); __Shape = 0; __PinType = hcovi1PT; 
		__Connection[0] { __Instrument { "HCOVI" }; __SlotChannel[1] = Slot3.VI_8; __SlotChannel[2] = Slot4.VI_8; }
    }
    __Pin { __Name = hcoviGang2; __XCoord = (0,0); __Shape = 0; __PinType = hcoviGang2PT; 
		__Connection[0] { __Instrument { "HCOVI" }; __SlotChannel[1] = Slot5.VI_1; __SlotChannel[2] = Slot6.VI_1; }
    }
    __Pin { __Name = hcoviGang3A; __XCoord = (0,0); __Shape = 0; __PinType = hcoviGang3PT; 
		__Connection[0] { __Instrument { "HCOVI" }; __SlotChannel[1] = Slot7.VI_1; __SlotChannel[2] = Slot14.VI_1; }
    }
    __Pin { __Name = hcoviGang3B; __XCoord = (0,0); __Shape = 0; __PinType = hcoviGang3PT; 
		__Connection[0] { __Instrument { "HCOVI" }; __SlotChannel[1] = Slot7.VI_5; __SlotChannel[2] = Slot14.VI_5; }
    }
    __Pin { __Name = hcoviGang4A; __XCoord = (0,0); __Shape = 0; __PinType = hcoviGang4PT; 
		__Connection[0] { __Instrument { "HCOVI" }; __SlotChannel[1] = Slot35.VI_1; __SlotChannel[2] = Slot36.VI_1; }
    }
    __Pin { __Name = hcoviGang4B; __XCoord = (0,0); __Shape = 0; __PinType = hcoviGang4PT; 
		__Connection[0] { __Instrument { "HCOVI" }; __SlotChannel[1] = Slot35.VI_5; __SlotChannel[2] = Slot36.VI_5; }
    }
    __Pin { __Name = hcoviGang5; __XCoord = (0,0); __Shape = 0; __PinType = hcoviGang5PT; 
		__Connection[0] { __Instrument { "HCOVI" }; __SlotChannel[1] = Slot37.VI_1; __SlotChannel[2] = Slot38.VI_1; }
    }
    __Pin { __Name = hcoviGang6; __XCoord = (0,0); __Shape = 0; __PinType = hcoviGang6PT; 
		__Connection[0] { __Instrument { "HCOVI" }; __SlotChannel[1] = Slot39.VI_1; __SlotChannel[2] = Slot40.VI_1; }
    }
    __Pin { __Name = hcoviGang7; __XCoord = (0,0); __Shape = 0; __PinType = hcoviGang7PT; 
		__Connection[0] { __Instrument { "HCOVI" }; __SlotChannel[1] = Slot99.VI_1; __SlotChannel[2] = Slot100.VI_1; }
    }
    __Pin { __Name = hcoviGang8; __XCoord = (0,0); __Shape = 0; __PinType = hcoviGang8PT; 
		__Connection[0] { __Instrument { "HCOVI" }; __SlotChannel[1] = Slot67.VI_1; __SlotChannel[2] = Slot68.VI_1; }
    }
    /*******************************************************/
    /* attempt to gang slave pins should results in faults */
    /*******************************************************/
    __Pin { __Name = hcoviSlave2; __XCoord = (0,0); __Shape = 0; __PinType = hcoviGang2PT; 
		__Connection[0] { __Instrument { "HCOVI" }; __SlotChannel[1] = Slot69.VI_2; __SlotChannel[2] = Slot70.VI_2; }
    }
    __Pin { __Name = hcoviSlave4; __XCoord = (0,0); __Shape = 0; __PinType = hcoviGang2PT; 
		__Connection[0] { __Instrument { "HCOVI" }; __SlotChannel[1] = Slot69.VI_4; __SlotChannel[2] = Slot70.VI_4; }
    }
    __Pin { __Name = hcoviSlave6; __XCoord = (0,0); __Shape = 0; __PinType = hcoviGang2PT; 
		__Connection[0] { __Instrument { "HCOVI" }; __SlotChannel[1] = Slot69.VI_6; __SlotChannel[2] = Slot70.VI_6; }
    }
    __Pin { __Name = hcoviSlave8; __XCoord = (0,0); __Shape = 0; __PinType = hcoviGang2PT; 
		__Connection[0] { __Instrument { "HCOVI" }; __SlotChannel[1] = Slot69.VI_8; __SlotChannel[2] = Slot70.VI_8; }
    }
    /*************************************************************/
    /* attempt to gang unavailable pins should results in faults */
    /*    these resources are already ganged in 'hcoviGang8B'    */
    /*************************************************************/
    __Pin { __Name = hcoviGang8B; __XCoord = (0,0); __Shape = 0; __PinType = hcoviGang8PT; 
		__Connection[0] { __Instrument { "HCOVI" }; __SlotChannel[1] = Slot101.VI_1; __SlotChannel[2] = Slot102.VI_1; }
    }
    __Pin { __Name = hcoviUnavailable1; __XCoord = (0,0); __Shape = 0; __PinType = hcoviGang2PT; 
		__Connection[0] { __Instrument { "HCOVI" }; __SlotChannel[1] = Slot101.VI_1; __SlotChannel[2] = Slot102.VI_1; }
    }
    __Pin { __Name = hcoviUnavailable3; __XCoord = (0,0); __Shape = 0; __PinType = hcoviGang2PT; 
		__Connection[0] { __Instrument { "HCOVI" }; __SlotChannel[1] = Slot101.VI_3; __SlotChannel[2] = Slot102.VI_3; }
    }
    __Pin { __Name = hcoviUnavailable5; __XCoord = (0,0); __Shape = 0; __PinType = hcoviGang2PT; 
		__Connection[0] { __Instrument { "HCOVI" }; __SlotChannel[1] = Slot101.VI_5; __SlotChannel[2] = Slot102.VI_5; }
    }
    __Pin { __Name = hcoviUnavailable7; __XCoord = (0,0); __Shape = 0; __PinType = hcoviGang2PT; 
		__Connection[0] { __Instrument { "HCOVI" }; __SlotChannel[1] = Slot101.VI_7; __SlotChannel[2] = Slot102.VI_7; }
    }
    __MaxSite = 2;
}

__PinGroup pinsb12c12
{
    __Group = __Expression { __String = "pinb1c12+pinb2c12"; }
}

__TestProg my_test {
    __ParamCheck = 1;
    __AdapterBoard = my_lb;
}

__SyncTable MySyncTable {
    __SyncRow MySyncRef1 {
        __SyncType = __Expression { __String = "SyncType:Pin"; }
        __SourcePin = __Expression { __String = "trigpin"; }
        __DestinationPins = __Expression { __String = "pinb1c12"; }
    }
}

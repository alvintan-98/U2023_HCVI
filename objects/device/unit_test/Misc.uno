Unison:SyntaxRevision7.000000;

__AdapterBoard Loadboard1 {
    __Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_0; __SlotChannel[2] = Slot2.DP_32; }
    }
    __Pin { __Name = P1; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot2.DP_1; __SlotChannel[2] = Slot2.DP_33; }
    }
    __Pin { __Name = P2; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = powerPin; 
        __Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot4.VI_2; __SlotChannel[2] = Slot4.VI_4; }
    }
    __Pin { __Name = P3; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = serdesPin; 
        __Connection[0] { __Instrument { "HSIO" }; __SlotChannel[1] = Slot20.TX_1_P; __SlotChannel[2] = Slot20.TX_2_P; }
    }
    __MaxSite = 2;
    __SlotChannelCal Slot0.DP_0 = __Expression { __String = "7.88e-10s"; __Type = s; }
    __SlotChannelCal Slot2.DP_0 = __Expression { __String = "7.88e-10s"; __Type = s; }
}
__PinType digPin {
    __Type = DigitalPin;
}
__PinType powerPin {
    __Type = VIPin;
}
__PinType serdesPin {
    __Type = SerDesPin;
    __Direction = Input;
    Min {
        Vswing = __Expression { __String = "30mV"; }
    }
    Max {
        Vswing = __Expression { __String = "1.2V"; }
    }
}
__Levels serdesLevels {
    __AlwaysExec = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
    __Column[0] {
        __LevelsColumnType = __SerDesType;
        __Title = tx_levels;
        __Group = __Expression { __String = "P3"; }
        Vswing = __Expression { __String = "1V"; }
        Vod = __Expression { __String = "0V"; }
        Emphasis = __Expression { __String = "15%"; }
    }
}

Unison:U1.0:S4.1;

__PinType vi_pt {
    __Type = VIPin;
}

__AdapterBoard dual_site_lb {
    __Comment = "No loadboard required for PD3x";
    __Pin { __Name = pin001; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;
        __Connection[0] { __Instrument { "PD3x" };
        __SlotChannel[ 1] = @Slot0.VI_1; __SlotChannel[ 2] = @Slot0.VI_17;  } }
    __Pin { __Name = pin002; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;
        __Connection[0] { __Instrument { "PD3x" };
        __SlotChannel[ 1] = @Slot0.VI_2; __SlotChannel[ 2] = @Slot0.VI_18;  } }
    __Pin { __Name = pin003; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;
        __Connection[0] { __Instrument { "PD3x" };
        __SlotChannel[ 1] = @Slot0.VI_3; __SlotChannel[ 2] = @Slot0.VI_19;  } }
    __Pin { __Name = pin004; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;
        __Connection[0] { __Instrument { "PD3x" };
        __SlotChannel[ 1] = @Slot0.VI_4; __SlotChannel[ 2] = @Slot0.VI_20;  } }
    __Pin { __Name = pin005; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;
        __Connection[0] { __Instrument { "PD3x" };
        __SlotChannel[ 1] = @Slot0.VI_5; __SlotChannel[ 2] = @Slot0.VI_21;  } }
    __Pin { __Name = pin006; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;
        __Connection[0] { __Instrument { "PD3x" };
        __SlotChannel[ 1] = @Slot0.VI_6; __SlotChannel[ 2] = @Slot0.VI_22;  } }
    __Pin { __Name = pin007; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;
        __Connection[0] { __Instrument { "PD3x" };
        __SlotChannel[ 1] = @Slot0.VI_7; __SlotChannel[ 2] = @Slot0.VI_23;  } }
    __Pin { __Name = pin008; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;
        __Connection[0] { __Instrument { "PD3x" };
        __SlotChannel[ 1] = @Slot0.VI_8; __SlotChannel[ 2] = @Slot0.VI_24;  } }
    __Pin { __Name = pin009; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;
        __Connection[0] { __Instrument { "PD3x" };
        __SlotChannel[ 1] = @Slot0.VI_9; __SlotChannel[ 2] = @Slot0.VI_25;  } }
    __Pin { __Name = pin010; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;
        __Connection[0] { __Instrument { "PD3x" };
        __SlotChannel[ 1] = @Slot0.VI_10; __SlotChannel[ 2] = @Slot0.VI_26;  } }
    __Pin { __Name = pin011; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;
        __Connection[0] { __Instrument { "PD3x" };
        __SlotChannel[ 1] = @Slot0.VI_11; __SlotChannel[ 2] = @Slot0.VI_27;  } }
    __Pin { __Name = pin012; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;
        __Connection[0] { __Instrument { "PD3x" };
        __SlotChannel[ 1] = @Slot0.VI_12; __SlotChannel[ 2] = @Slot0.VI_28;  } }
    __Pin { __Name = pin013; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;
        __Connection[0] { __Instrument { "PD3x" };
        __SlotChannel[ 1] = @Slot0.VI_13; __SlotChannel[ 2] = @Slot0.VI_29;  } }
    __Pin { __Name = pin014; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;
        __Connection[0] { __Instrument { "PD3x" };
        __SlotChannel[ 1] = @Slot0.VI_14; __SlotChannel[ 2] = @Slot0.VI_30;  } }
    __Pin { __Name = pin015; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;
        __Connection[0] { __Instrument { "PD3x" };
        __SlotChannel[ 1] = @Slot0.VI_15; __SlotChannel[ 2] = @Slot0.VI_31;  } }
    __Pin { __Name = pin016; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;
        __Connection[0] { __Instrument { "PD3x" };
        __SlotChannel[ 1] = @Slot0.VI_16; __SlotChannel[ 2] = @Slot0.VI_32;  } }

  __MaxSite = 2;
  __SyncToConfig = __True;
}

__PinGroup evenPins
{
    __Group = __Expression { __String = 
    "pin002+pin004+pin006+pin008+pin010+pin012+pin014+pin016"; }
}
__PinGroup oddPins
{
    __Group = __Expression { __String =
    "pin001+pin003+pin005+pin007+pin009+pin011+pin013+pin015"; }
}
__PinGroup AllPins 
{
    __Group = __Expression { __String = "evenPins+oddPins"; }
}

__TestProg my_test {
  __ParamCheck = 1;
  __AdapterBoard = dual_site_lb ;
}

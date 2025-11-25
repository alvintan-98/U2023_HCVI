Unison:SyntaxRevision1909.20;

__PinType nullPin {
    __Type = NullPin;
}
__PinType digPin {
    __Type = DigitalPin;
}
__PinType resourcePin {
    __Type = ResourcePin;
}

__AdapterBoard FourInstanceNull {
    __Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = nullPin; 
        __Connection[0] { }
    }
    __Pin { __Name = P1; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = nullPin; 
        __Connection[0] { }
    }
    __Pin { __Name = P2; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = nullPin; 
        __Connection[0] { }
    }
    __Pin { __Name = SysTrig1; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = nullPin; 
        __Connection[0] { }
    }
    __InstanceMap {
        __Sites = 1..4;
        __Sites = 5..8;
        __Sites = 9..12;
        __Sites = 13..16;
    }
    __MaxSite = 16;
}

// I don't see a way in the UT framework to change a unison_config once loaded into the framework
// So, to be able to check all 'instances' we use 4 different adapterboards with the hardware 
// set such that the instance we are going to poke into tr_sp->instanceIndex and the Adapterboard
// we use will have matching hardware 
__AdapterBoard FourInstanceAllGood_0 {
    __Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot13.DP_0; __SlotChannel[2] = Slot13.DP_1; __SlotChannel[3] = Slot13.DP_2; __SlotChannel[4] = Slot13.DP_3; 
            __SlotChannel[5] = Slot12.DP_0; __SlotChannel[6] = Slot12.DP_1; __SlotChannel[7] = Slot12.DP_2; __SlotChannel[8] = Slot12.DP_3; 
            __SlotChannel[9] = Slot14.DP_0; __SlotChannel[10] = Slot14.DP_1; __SlotChannel[11] = Slot14.DP_2; __SlotChannel[12] = Slot14.DP_3; 
            __SlotChannel[13] = Slot15.DP_0; __SlotChannel[14] = Slot15.DP_1; __SlotChannel[15] = Slot15.DP_2; __SlotChannel[16] = Slot15.DP_3; }
    }
    __Pin { __Name = P1; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot13.DP_20; __SlotChannel[2] = Slot13.DP_21; __SlotChannel[3] = Slot13.DP_22; __SlotChannel[4] = Slot13.DP_23; 
            __SlotChannel[5] = Slot12.DP_20; __SlotChannel[6] = Slot12.DP_21; __SlotChannel[7] = Slot12.DP_22; __SlotChannel[8] = Slot12.DP_23; 
            __SlotChannel[9] = Slot14.DP_20; __SlotChannel[10] = Slot14.DP_21; __SlotChannel[11] = Slot14.DP_22; __SlotChannel[12] = Slot14.DP_23; 
            __SlotChannel[13] = Slot15.DP_20; __SlotChannel[14] = Slot15.DP_21; __SlotChannel[15] = Slot15.DP_22; __SlotChannel[16] = Slot15.DP_23; }
    }
    __Pin { __Name = P2; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Resource = relayed; __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot13.DP_30; __SlotChannel[2] = Slot13.DP_31; __SlotChannel[3] = Slot13.DP_32; __SlotChannel[4] = Slot13.DP_33; 
            __SlotChannel[5] = Slot12.DP_30; __SlotChannel[6] = Slot12.DP_31; __SlotChannel[7] = Slot12.DP_32; __SlotChannel[8] = Slot12.DP_33; 
            __SlotChannel[9] = Slot14.DP_30; __SlotChannel[10] = Slot14.DP_31; __SlotChannel[11] = Slot14.DP_32; __SlotChannel[12] = Slot14.DP_33; 
            __SlotChannel[13] = Slot15.DP_30; __SlotChannel[14] = Slot15.DP_31; __SlotChannel[15] = Slot15.DP_32; __SlotChannel[16] = Slot15.DP_33; }
    }
	__Pin { __Name = SysTrig1; __Ppid = "SysTrig_1"; __XCoord = (360,600); __Shape = 16; __PinType = resourcePin; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
	}
    __InstanceMap {
        __Sites = 1..4;
        __Sites = 5,6,7,8;
        __Sites = 11,12,10,9;
        __Sites = 13..15,16;
    }
    __MaxSite = 16;
}
__AdapterBoard FourInstanceAllGood_1 {
    __Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot12.DP_0; __SlotChannel[2] = Slot12.DP_1; __SlotChannel[3] = Slot12.DP_2; __SlotChannel[4] = Slot12.DP_3; 
            __SlotChannel[5] = Slot13.DP_0; __SlotChannel[6] = Slot13.DP_1; __SlotChannel[7] = Slot13.DP_2; __SlotChannel[8] = Slot13.DP_3; 
            __SlotChannel[9] = Slot14.DP_0; __SlotChannel[10] = Slot14.DP_1; __SlotChannel[11] = Slot14.DP_2; __SlotChannel[12] = Slot14.DP_3; 
            __SlotChannel[13] = Slot15.DP_0; __SlotChannel[14] = Slot15.DP_1; __SlotChannel[15] = Slot15.DP_2; __SlotChannel[16] = Slot15.DP_3; }
    }
    __Pin { __Name = P1; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot12.DP_20; __SlotChannel[2] = Slot12.DP_21; __SlotChannel[3] = Slot12.DP_22; __SlotChannel[4] = Slot12.DP_23; 
            __SlotChannel[5] = Slot13.DP_20; __SlotChannel[6] = Slot13.DP_21; __SlotChannel[7] = Slot13.DP_22; __SlotChannel[8] = Slot13.DP_23; 
            __SlotChannel[9] = Slot14.DP_20; __SlotChannel[10] = Slot14.DP_21; __SlotChannel[11] = Slot14.DP_22; __SlotChannel[12] = Slot14.DP_23; 
            __SlotChannel[13] = Slot15.DP_20; __SlotChannel[14] = Slot15.DP_21; __SlotChannel[15] = Slot15.DP_22; __SlotChannel[16] = Slot15.DP_23; }
    }
    __Pin { __Name = P2; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Resource = relayed; __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot12.DP_30; __SlotChannel[2] = Slot12.DP_31; __SlotChannel[3] = Slot12.DP_32; __SlotChannel[4] = Slot12.DP_33; 
            __SlotChannel[5] = Slot13.DP_30; __SlotChannel[6] = Slot13.DP_31; __SlotChannel[7] = Slot13.DP_32; __SlotChannel[8] = Slot13.DP_33; 
            __SlotChannel[9] = Slot14.DP_30; __SlotChannel[10] = Slot14.DP_31; __SlotChannel[11] = Slot14.DP_32; __SlotChannel[12] = Slot14.DP_33; 
            __SlotChannel[13] = Slot15.DP_30; __SlotChannel[14] = Slot15.DP_31; __SlotChannel[15] = Slot15.DP_32; __SlotChannel[16] = Slot15.DP_33; }
    }
	__Pin { __Name = SysTrig1; __Ppid = "SysTrig_1"; __XCoord = (360,600); __Shape = 16; __PinType = resourcePin; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
	}
    __InstanceMap {
        __Sites = 1..4;
        __Sites = 5,6,7,8;
        __Sites = 11,12,10,9;
        __Sites = 13..15,16;
    }
    __MaxSite = 16;
}
__AdapterBoard FourInstanceAllGood_2 {
    __Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot14.DP_0; __SlotChannel[2] = Slot14.DP_1; __SlotChannel[3] = Slot14.DP_2; __SlotChannel[4] = Slot14.DP_3; 
            __SlotChannel[5] = Slot12.DP_0; __SlotChannel[6] = Slot12.DP_1; __SlotChannel[7] = Slot12.DP_2; __SlotChannel[8] = Slot12.DP_3; 
            __SlotChannel[9] = Slot13.DP_0; __SlotChannel[10] = Slot13.DP_1; __SlotChannel[11] = Slot13.DP_2; __SlotChannel[12] = Slot13.DP_3; 
            __SlotChannel[13] = Slot15.DP_0; __SlotChannel[14] = Slot15.DP_1; __SlotChannel[15] = Slot15.DP_2; __SlotChannel[16] = Slot15.DP_3; }
    }
    __Pin { __Name = P1; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot14.DP_20; __SlotChannel[2] = Slot14.DP_21; __SlotChannel[3] = Slot14.DP_22; __SlotChannel[4] = Slot14.DP_23; 
            __SlotChannel[5] = Slot12.DP_20; __SlotChannel[6] = Slot12.DP_21; __SlotChannel[7] = Slot12.DP_22; __SlotChannel[8] = Slot12.DP_23; 
            __SlotChannel[9] = Slot13.DP_20; __SlotChannel[10] = Slot13.DP_21; __SlotChannel[11] = Slot13.DP_22; __SlotChannel[12] = Slot13.DP_23; 
            __SlotChannel[13] = Slot15.DP_20; __SlotChannel[14] = Slot15.DP_21; __SlotChannel[15] = Slot15.DP_22; __SlotChannel[16] = Slot15.DP_23; }
    }
    __Pin { __Name = P2; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Resource = relayed; __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot14.DP_30; __SlotChannel[2] = Slot14.DP_31; __SlotChannel[3] = Slot14.DP_32; __SlotChannel[4] = Slot14.DP_33; 
            __SlotChannel[5] = Slot12.DP_30; __SlotChannel[6] = Slot12.DP_31; __SlotChannel[7] = Slot12.DP_32; __SlotChannel[8] = Slot12.DP_33; 
            __SlotChannel[9] = Slot13.DP_30; __SlotChannel[10] = Slot13.DP_31; __SlotChannel[11] = Slot13.DP_32; __SlotChannel[12] = Slot13.DP_33; 
            __SlotChannel[13] = Slot15.DP_30; __SlotChannel[14] = Slot15.DP_31; __SlotChannel[15] = Slot15.DP_32; __SlotChannel[16] = Slot15.DP_33; }
    }
	__Pin { __Name = SysTrig1; __Ppid = "SysTrig_1"; __XCoord = (360,600); __Shape = 16; __PinType = resourcePin; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
	}
    __InstanceMap {
        __Sites = 1..4;
        __Sites = 5,6,7,8;
        __Sites = 11,12,10,9;
        __Sites = 13..15,16;
    }
    __MaxSite = 16;
}
__AdapterBoard FourInstanceAllGood_3 {
    __Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot15.DP_0; __SlotChannel[2] = Slot15.DP_1; __SlotChannel[3] = Slot15.DP_2; __SlotChannel[4] = Slot15.DP_3; 
            __SlotChannel[5] = Slot12.DP_0; __SlotChannel[6] = Slot12.DP_1; __SlotChannel[7] = Slot12.DP_2; __SlotChannel[8] = Slot12.DP_3; 
            __SlotChannel[9] = Slot14.DP_0; __SlotChannel[10] = Slot14.DP_1; __SlotChannel[11] = Slot14.DP_2; __SlotChannel[12] = Slot14.DP_3; 
            __SlotChannel[13] = Slot13.DP_0; __SlotChannel[14] = Slot13.DP_1; __SlotChannel[15] = Slot13.DP_2; __SlotChannel[16] = Slot13.DP_3; }
    }
    __Pin { __Name = P1; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot15.DP_20; __SlotChannel[2] = Slot15.DP_21; __SlotChannel[3] = Slot15.DP_22; __SlotChannel[4] = Slot15.DP_23; 
            __SlotChannel[5] = Slot12.DP_20; __SlotChannel[6] = Slot12.DP_21; __SlotChannel[7] = Slot12.DP_22; __SlotChannel[8] = Slot12.DP_23; 
            __SlotChannel[9] = Slot14.DP_20; __SlotChannel[10] = Slot14.DP_21; __SlotChannel[11] = Slot14.DP_22; __SlotChannel[12] = Slot14.DP_23; 
            __SlotChannel[13] = Slot13.DP_20; __SlotChannel[14] = Slot13.DP_21; __SlotChannel[15] = Slot13.DP_22; __SlotChannel[16] = Slot13.DP_23; }
    }
    __Pin { __Name = P2; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Resource = relayed; __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot15.DP_30; __SlotChannel[2] = Slot15.DP_31; __SlotChannel[3] = Slot15.DP_32; __SlotChannel[4] = Slot15.DP_33; 
            __SlotChannel[5] = Slot12.DP_30; __SlotChannel[6] = Slot12.DP_31; __SlotChannel[7] = Slot12.DP_32; __SlotChannel[8] = Slot12.DP_33; 
            __SlotChannel[9] = Slot14.DP_30; __SlotChannel[10] = Slot14.DP_31; __SlotChannel[11] = Slot14.DP_32; __SlotChannel[12] = Slot14.DP_33; 
            __SlotChannel[13] = Slot13.DP_30; __SlotChannel[14] = Slot13.DP_31; __SlotChannel[15] = Slot13.DP_32; __SlotChannel[16] = Slot13.DP_33; }
    }
	__Pin { __Name = SysTrig1; __Ppid = "SysTrig_1"; __XCoord = (360,600); __Shape = 16; __PinType = resourcePin; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
	}
    __InstanceMap {
        __Sites = 1..4;
        __Sites = 5,6,7,8;
        __Sites = 11,12,10,9;
        __Sites = 13..15,16;
    }
    __MaxSite = 16;
}

__AdapterBoard FourInstanceSite2MissingHW_0 {
    __Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot13.DP_0; __SlotChannel[2] = Slot13.DP_1; __SlotChannel[3] = Slot13.DP_2; __SlotChannel[4] = Slot13.DP_3; 
            __SlotChannel[5] = Slot12.DP_0; __SlotChannel[6] = Slot12.DP_1; __SlotChannel[7] = Slot12.DP_2; __SlotChannel[8] = Slot12.DP_3; 
            __SlotChannel[9] = Slot14.DP_0; __SlotChannel[10] = Slot14.DP_1; __SlotChannel[11] = Slot14.DP_2; __SlotChannel[12] = Slot14.DP_3; 
            __SlotChannel[13] = Slot15.DP_0; __SlotChannel[14] = Slot15.DP_1; __SlotChannel[15] = Slot15.DP_2; __SlotChannel[16] = Slot15.DP_3; }
    }
    __Pin { __Name = P1; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot13.DP_20; __SlotChannel[2] = Slot33.DP_21; __SlotChannel[3] = Slot13.DP_22; __SlotChannel[4] = Slot13.DP_23; 
            __SlotChannel[5] = Slot12.DP_20; __SlotChannel[6] = Slot12.DP_21; __SlotChannel[7] = Slot12.DP_22; __SlotChannel[8] = Slot12.DP_23; 
            __SlotChannel[9] = Slot14.DP_20; __SlotChannel[10] = Slot14.DP_21; __SlotChannel[11] = Slot14.DP_22; __SlotChannel[12] = Slot14.DP_23; 
            __SlotChannel[13] = Slot15.DP_20; __SlotChannel[14] = Slot15.DP_21; __SlotChannel[15] = Slot15.DP_22; __SlotChannel[16] = Slot15.DP_23; }
    }
    __Pin { __Name = P2; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = nullPin; 
        __Connection[0] { }
    }
	__Pin { __Name = SysTrig1; __Ppid = "SysTrig_1"; __XCoord = (360,600); __Shape = 16; __PinType = resourcePin; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
	}
    __InstanceMap {
        __Sites = 1..4;
        __Sites = 5,6,7,8;
        __Sites = 11,12,10,9;
        __Sites = 13..15,16;
    }
    __MaxSite = 16;
}
__AdapterBoard FourInstanceSite2MissingHW_1 {
    __Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot12.DP_0; __SlotChannel[2] = Slot12.DP_1; __SlotChannel[3] = Slot12.DP_2; __SlotChannel[4] = Slot12.DP_3; 
            __SlotChannel[5] = Slot13.DP_0; __SlotChannel[6] = Slot13.DP_1; __SlotChannel[7] = Slot13.DP_2; __SlotChannel[8] = Slot13.DP_3; 
            __SlotChannel[9] = Slot14.DP_0; __SlotChannel[10] = Slot14.DP_1; __SlotChannel[11] = Slot14.DP_2; __SlotChannel[12] = Slot14.DP_3; 
            __SlotChannel[13] = Slot15.DP_0; __SlotChannel[14] = Slot15.DP_1; __SlotChannel[15] = Slot15.DP_2; __SlotChannel[16] = Slot15.DP_3; }
    }
    __Pin { __Name = P1; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot12.DP_20; __SlotChannel[2] = Slot33.DP_21; __SlotChannel[3] = Slot12.DP_22; __SlotChannel[4] = Slot12.DP_23; 
            __SlotChannel[5] = Slot13.DP_20; __SlotChannel[6] = Slot13.DP_21; __SlotChannel[7] = Slot13.DP_22; __SlotChannel[8] = Slot13.DP_23; 
            __SlotChannel[9] = Slot14.DP_20; __SlotChannel[10] = Slot14.DP_21; __SlotChannel[11] = Slot14.DP_22; __SlotChannel[12] = Slot14.DP_23; 
            __SlotChannel[13] = Slot15.DP_20; __SlotChannel[14] = Slot15.DP_21; __SlotChannel[15] = Slot15.DP_22; __SlotChannel[16] = Slot15.DP_23; }
    }
    __Pin { __Name = P2; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = nullPin; 
        __Connection[0] { }
    }
	__Pin { __Name = SysTrig1; __Ppid = "SysTrig_1"; __XCoord = (360,600); __Shape = 16; __PinType = resourcePin; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
	}
    __InstanceMap {
        __Sites = 1..4;
        __Sites = 5,6,7,8;
        __Sites = 11,12,10,9;
        __Sites = 13..15,16;
    }
    __MaxSite = 16;
}
__AdapterBoard FourInstanceSite2MissingHW_2 {
    __Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot14.DP_0; __SlotChannel[2] = Slot14.DP_1; __SlotChannel[3] = Slot14.DP_2; __SlotChannel[4] = Slot14.DP_3; 
            __SlotChannel[5] = Slot12.DP_0; __SlotChannel[6] = Slot12.DP_1; __SlotChannel[7] = Slot12.DP_2; __SlotChannel[8] = Slot12.DP_3; 
            __SlotChannel[9] = Slot13.DP_0; __SlotChannel[10] = Slot13.DP_1; __SlotChannel[11] = Slot13.DP_2; __SlotChannel[12] = Slot13.DP_3; 
            __SlotChannel[13] = Slot15.DP_0; __SlotChannel[14] = Slot15.DP_1; __SlotChannel[15] = Slot15.DP_2; __SlotChannel[16] = Slot15.DP_3; }
    }
    __Pin { __Name = P1; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot14.DP_20; __SlotChannel[2] = Slot33.DP_21; __SlotChannel[3] = Slot14.DP_22; __SlotChannel[4] = Slot14.DP_23; 
            __SlotChannel[5] = Slot12.DP_20; __SlotChannel[6] = Slot12.DP_21; __SlotChannel[7] = Slot12.DP_22; __SlotChannel[8] = Slot12.DP_23; 
            __SlotChannel[9] = Slot13.DP_20; __SlotChannel[10] = Slot13.DP_21; __SlotChannel[11] = Slot13.DP_22; __SlotChannel[12] = Slot13.DP_23; 
            __SlotChannel[13] = Slot15.DP_20; __SlotChannel[14] = Slot15.DP_21; __SlotChannel[15] = Slot15.DP_22; __SlotChannel[16] = Slot15.DP_23; }
    }
    __Pin { __Name = P2; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = nullPin; 
        __Connection[0] { }
    }
	__Pin { __Name = SysTrig1; __Ppid = "SysTrig_1"; __XCoord = (360,600); __Shape = 16; __PinType = resourcePin; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
	}
    __InstanceMap {
        __Sites = 1..4;
        __Sites = 5,6,7,8;
        __Sites = 11,12,10,9;
        __Sites = 13..15,16;
    }
    __MaxSite = 16;
}
__AdapterBoard FourInstanceSite2MissingHW_3 {
    __Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot15.DP_0; __SlotChannel[2] = Slot15.DP_1; __SlotChannel[3] = Slot15.DP_2; __SlotChannel[4] = Slot15.DP_3; 
            __SlotChannel[5] = Slot12.DP_0; __SlotChannel[6] = Slot12.DP_1; __SlotChannel[7] = Slot12.DP_2; __SlotChannel[8] = Slot12.DP_3; 
            __SlotChannel[9] = Slot14.DP_0; __SlotChannel[10] = Slot14.DP_1; __SlotChannel[11] = Slot14.DP_2; __SlotChannel[12] = Slot14.DP_3; 
            __SlotChannel[13] = Slot13.DP_0; __SlotChannel[14] = Slot13.DP_1; __SlotChannel[15] = Slot13.DP_2; __SlotChannel[16] = Slot13.DP_3; }
    }
    __Pin { __Name = P1; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot15.DP_20; __SlotChannel[2] = Slot33.DP_21; __SlotChannel[3] = Slot15.DP_22; __SlotChannel[4] = Slot15.DP_23; 
            __SlotChannel[5] = Slot12.DP_20; __SlotChannel[6] = Slot12.DP_21; __SlotChannel[7] = Slot12.DP_22; __SlotChannel[8] = Slot12.DP_23; 
            __SlotChannel[9] = Slot14.DP_20; __SlotChannel[10] = Slot14.DP_21; __SlotChannel[11] = Slot14.DP_22; __SlotChannel[12] = Slot14.DP_23; 
            __SlotChannel[13] = Slot13.DP_20; __SlotChannel[14] = Slot13.DP_21; __SlotChannel[15] = Slot13.DP_22; __SlotChannel[16] = Slot13.DP_23; }
    }
    __Pin { __Name = P2; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = nullPin; 
        __Connection[0] { }
    }
	__Pin { __Name = SysTrig1; __Ppid = "SysTrig_1"; __XCoord = (360,600); __Shape = 16; __PinType = resourcePin; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
	}
    __InstanceMap {
        __Sites = 1..4;
        __Sites = 5,6,7,8;
        __Sites = 11,12,10,9;
        __Sites = 13..15,16;
    }
    __MaxSite = 16;
}

__AdapterBoard FourInstanceSite2OnInst3_0 {
    __Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot13.DP_0; __SlotChannel[2] = Slot15.DP_10; __SlotChannel[3] = Slot13.DP_2; __SlotChannel[4] = Slot13.DP_3; 
            __SlotChannel[5] = Slot12.DP_0; __SlotChannel[6] = Slot12.DP_1; __SlotChannel[7] = Slot12.DP_2; __SlotChannel[8] = Slot12.DP_3; 
            __SlotChannel[9] = Slot14.DP_0; __SlotChannel[10] = Slot14.DP_1; __SlotChannel[11] = Slot14.DP_2; __SlotChannel[12] = Slot14.DP_3; 
            __SlotChannel[13] = Slot15.DP_0; __SlotChannel[14] = Slot15.DP_1; __SlotChannel[15] = Slot15.DP_2; __SlotChannel[16] = Slot15.DP_3; }
    }
    __Pin { __Name = P1; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot13.DP_20; __SlotChannel[2] = Slot15.DP_31; __SlotChannel[3] = Slot13.DP_22; __SlotChannel[4] = Slot13.DP_23; 
            __SlotChannel[5] = Slot12.DP_20; __SlotChannel[6] = Slot12.DP_21; __SlotChannel[7] = Slot12.DP_22; __SlotChannel[8] = Slot12.DP_23; 
            __SlotChannel[9] = Slot14.DP_20; __SlotChannel[10] = Slot14.DP_21; __SlotChannel[11] = Slot14.DP_22; __SlotChannel[12] = Slot14.DP_23; 
            __SlotChannel[13] = Slot15.DP_20; __SlotChannel[14] = Slot15.DP_21; __SlotChannel[15] = Slot15.DP_22; __SlotChannel[16] = Slot15.DP_23; }
    }
    __Pin { __Name = P2; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = nullPin; 
        __Connection[0] { }
    }
	__Pin { __Name = SysTrig1; __Ppid = "SysTrig_1"; __XCoord = (360,600); __Shape = 16; __PinType = resourcePin; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
	}
    __InstanceMap {
        __Sites = 1..4;
        __Sites = 5,6,7,8;
        __Sites = 11,12,10,9;
        __Sites = 13..15,16;
    }
    __MaxSite = 16;
}
__AdapterBoard FourInstanceSite2OnInst3_1 {
    __Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot12.DP_0; __SlotChannel[2] = Slot15.DP_10; __SlotChannel[3] = Slot12.DP_2; __SlotChannel[4] = Slot12.DP_3; 
            __SlotChannel[5] = Slot13.DP_0; __SlotChannel[6] = Slot13.DP_1; __SlotChannel[7] = Slot13.DP_2; __SlotChannel[8] = Slot13.DP_3; 
            __SlotChannel[9] = Slot14.DP_0; __SlotChannel[10] = Slot14.DP_1; __SlotChannel[11] = Slot14.DP_2; __SlotChannel[12] = Slot14.DP_3; 
            __SlotChannel[13] = Slot15.DP_0; __SlotChannel[14] = Slot15.DP_1; __SlotChannel[15] = Slot15.DP_2; __SlotChannel[16] = Slot15.DP_3; }
    }
    __Pin { __Name = P1; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot12.DP_20; __SlotChannel[2] = Slot15.DP_31; __SlotChannel[3] = Slot12.DP_22; __SlotChannel[4] = Slot12.DP_23; 
            __SlotChannel[5] = Slot13.DP_20; __SlotChannel[6] = Slot13.DP_21; __SlotChannel[7] = Slot13.DP_22; __SlotChannel[8] = Slot13.DP_23; 
            __SlotChannel[9] = Slot14.DP_20; __SlotChannel[10] = Slot14.DP_21; __SlotChannel[11] = Slot14.DP_22; __SlotChannel[12] = Slot14.DP_23; 
            __SlotChannel[13] = Slot15.DP_20; __SlotChannel[14] = Slot15.DP_21; __SlotChannel[15] = Slot15.DP_22; __SlotChannel[16] = Slot15.DP_23; }
    }
    __Pin { __Name = P2; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = nullPin; 
        __Connection[0] { }
    }
	__Pin { __Name = SysTrig1; __Ppid = "SysTrig_1"; __XCoord = (360,600); __Shape = 16; __PinType = resourcePin; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
	}
    __InstanceMap {
        __Sites = 1..4;
        __Sites = 5,6,7,8;
        __Sites = 11,12,10,9;
        __Sites = 13..15,16;
    }
    __MaxSite = 16;
}
__AdapterBoard FourInstanceSite2OnInst3_2 {
    __Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot14.DP_0; __SlotChannel[2] = Slot15.DP_10; __SlotChannel[3] = Slot14.DP_2; __SlotChannel[4] = Slot14.DP_3; 
            __SlotChannel[5] = Slot12.DP_0; __SlotChannel[6] = Slot12.DP_1; __SlotChannel[7] = Slot12.DP_2; __SlotChannel[8] = Slot12.DP_3; 
            __SlotChannel[9] = Slot13.DP_0; __SlotChannel[10] = Slot13.DP_1; __SlotChannel[11] = Slot13.DP_2; __SlotChannel[12] = Slot13.DP_3; 
            __SlotChannel[13] = Slot15.DP_0; __SlotChannel[14] = Slot15.DP_1; __SlotChannel[15] = Slot15.DP_2; __SlotChannel[16] = Slot15.DP_3; }
    }
    __Pin { __Name = P1; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot14.DP_20; __SlotChannel[2] = Slot15.DP_31; __SlotChannel[3] = Slot14.DP_22; __SlotChannel[4] = Slot14.DP_23; 
            __SlotChannel[5] = Slot12.DP_20; __SlotChannel[6] = Slot12.DP_21; __SlotChannel[7] = Slot12.DP_22; __SlotChannel[8] = Slot12.DP_23; 
            __SlotChannel[9] = Slot13.DP_20; __SlotChannel[10] = Slot13.DP_21; __SlotChannel[11] = Slot13.DP_22; __SlotChannel[12] = Slot13.DP_23; 
            __SlotChannel[13] = Slot15.DP_20; __SlotChannel[14] = Slot15.DP_21; __SlotChannel[15] = Slot15.DP_22; __SlotChannel[16] = Slot15.DP_23; }
    }
    __Pin { __Name = P2; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = nullPin; 
        __Connection[0] { }
    }
	__Pin { __Name = SysTrig1; __Ppid = "SysTrig_1"; __XCoord = (360,600); __Shape = 16; __PinType = resourcePin; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
	}
    __InstanceMap {
        __Sites = 1..4;
        __Sites = 5,6,7,8;
        __Sites = 11,12,10,9;
        __Sites = 13..15,16;
    }
    __MaxSite = 16;
}
__AdapterBoard FourInstanceSite2OnInst3_3 {
    __Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot15.DP_0; __SlotChannel[2] = Slot13.DP_10; __SlotChannel[3] = Slot15.DP_2; __SlotChannel[4] = Slot15.DP_3; 
            __SlotChannel[5] = Slot12.DP_0; __SlotChannel[6] = Slot12.DP_1; __SlotChannel[7] = Slot12.DP_2; __SlotChannel[8] = Slot12.DP_3; 
            __SlotChannel[9] = Slot14.DP_0; __SlotChannel[10] = Slot14.DP_1; __SlotChannel[11] = Slot14.DP_2; __SlotChannel[12] = Slot14.DP_3; 
            __SlotChannel[13] = Slot13.DP_0; __SlotChannel[14] = Slot13.DP_1; __SlotChannel[15] = Slot13.DP_2; __SlotChannel[16] = Slot13.DP_3; }
    }
    __Pin { __Name = P1; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot15.DP_20; __SlotChannel[2] = Slot13.DP_31; __SlotChannel[3] = Slot15.DP_22; __SlotChannel[4] = Slot15.DP_23; 
            __SlotChannel[5] = Slot12.DP_20; __SlotChannel[6] = Slot12.DP_21; __SlotChannel[7] = Slot12.DP_22; __SlotChannel[8] = Slot12.DP_23; 
            __SlotChannel[9] = Slot14.DP_20; __SlotChannel[10] = Slot14.DP_21; __SlotChannel[11] = Slot14.DP_22; __SlotChannel[12] = Slot14.DP_23; 
            __SlotChannel[13] = Slot13.DP_20; __SlotChannel[14] = Slot13.DP_21; __SlotChannel[15] = Slot13.DP_22; __SlotChannel[16] = Slot13.DP_23; }
    }
    __Pin { __Name = P2; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = nullPin; 
        __Connection[0] { }
    }
	__Pin { __Name = SysTrig1; __Ppid = "SysTrig_1"; __XCoord = (360,600); __Shape = 16; __PinType = resourcePin; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
	}
    __InstanceMap {
        __Sites = 1..4;
        __Sites = 5,6,7,8;
        __Sites = 11,12,10,9;
        __Sites = 13..15,16;
    }
    __MaxSite = 16;
}

__AdapterBoard FourInstanceSite6PinOnInst0_0 {
    __Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot13.DP_0; __SlotChannel[2] = Slot13.DP_1; __SlotChannel[3] = Slot13.DP_2; __SlotChannel[4] = Slot13.DP_3; 
            __SlotChannel[5] = Slot12.DP_0; __SlotChannel[6] = Slot13.DP_11; __SlotChannel[7] = Slot12.DP_2; __SlotChannel[8] = Slot12.DP_3; 
            __SlotChannel[9] = Slot14.DP_0; __SlotChannel[10] = Slot14.DP_1; __SlotChannel[11] = Slot14.DP_2; __SlotChannel[12] = Slot14.DP_3; 
            __SlotChannel[13] = Slot15.DP_0; __SlotChannel[14] = Slot15.DP_1; __SlotChannel[15] = Slot15.DP_2; __SlotChannel[16] = Slot15.DP_3; }
    }
    __Pin { __Name = P1; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot13.DP_20; __SlotChannel[2] = Slot13.DP_21; __SlotChannel[3] = Slot13.DP_22; __SlotChannel[4] = Slot13.DP_23; 
            __SlotChannel[5] = Slot12.DP_20; __SlotChannel[6] = Slot12.DP_21; __SlotChannel[7] = Slot12.DP_22; __SlotChannel[8] = Slot12.DP_23; 
            __SlotChannel[9] = Slot14.DP_20; __SlotChannel[10] = Slot14.DP_21; __SlotChannel[11] = Slot14.DP_22; __SlotChannel[12] = Slot14.DP_23; 
            __SlotChannel[13] = Slot15.DP_20; __SlotChannel[14] = Slot15.DP_21; __SlotChannel[15] = Slot15.DP_22; __SlotChannel[16] = Slot15.DP_23; }
    }
    __Pin { __Name = P2; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = nullPin; 
        __Connection[0] { }
    }
	__Pin { __Name = SysTrig1; __Ppid = "SysTrig_1"; __XCoord = (360,600); __Shape = 16; __PinType = resourcePin; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
	}
    __InstanceMap {
        __Sites = 1..4;
        __Sites = 5,6,7,8;
        __Sites = 11,12,10,9;
        __Sites = 13..15,16;
    }
    __MaxSite = 16;
}
__AdapterBoard FourInstanceSite6PinOnInst0_1 {
    __Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot12.DP_0; __SlotChannel[2] = Slot12.DP_1; __SlotChannel[3] = Slot12.DP_2; __SlotChannel[4] = Slot12.DP_3; 
            __SlotChannel[5] = Slot13.DP_0; __SlotChannel[6] = Slot12.DP_11; __SlotChannel[7] = Slot13.DP_2; __SlotChannel[8] = Slot13.DP_3; 
            __SlotChannel[9] = Slot14.DP_0; __SlotChannel[10] = Slot14.DP_1; __SlotChannel[11] = Slot14.DP_2; __SlotChannel[12] = Slot14.DP_3; 
            __SlotChannel[13] = Slot15.DP_0; __SlotChannel[14] = Slot15.DP_1; __SlotChannel[15] = Slot15.DP_2; __SlotChannel[16] = Slot15.DP_3; }
    }
    __Pin { __Name = P1; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot12.DP_20; __SlotChannel[2] = Slot12.DP_21; __SlotChannel[3] = Slot12.DP_22; __SlotChannel[4] = Slot12.DP_23; 
            __SlotChannel[5] = Slot13.DP_20; __SlotChannel[6] = Slot13.DP_21; __SlotChannel[7] = Slot13.DP_22; __SlotChannel[8] = Slot13.DP_23; 
            __SlotChannel[9] = Slot14.DP_20; __SlotChannel[10] = Slot14.DP_21; __SlotChannel[11] = Slot14.DP_22; __SlotChannel[12] = Slot14.DP_23; 
            __SlotChannel[13] = Slot15.DP_20; __SlotChannel[14] = Slot15.DP_21; __SlotChannel[15] = Slot15.DP_22; __SlotChannel[16] = Slot15.DP_23; }
    }
    __Pin { __Name = P2; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = nullPin; 
        __Connection[0] { }
    }
	__Pin { __Name = SysTrig1; __Ppid = "SysTrig_1"; __XCoord = (360,600); __Shape = 16; __PinType = resourcePin; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
	}
    __InstanceMap {
        __Sites = 1..4;
        __Sites = 5,6,7,8;
        __Sites = 11,12,10,9;
        __Sites = 13..15,16;
    }
    __MaxSite = 16;
}
__AdapterBoard FourInstanceSite6PinOnInst0_2 {
    __Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot14.DP_0; __SlotChannel[2] = Slot14.DP_1; __SlotChannel[3] = Slot14.DP_2; __SlotChannel[4] = Slot14.DP_3; 
            __SlotChannel[5] = Slot12.DP_0; __SlotChannel[6] = Slot14.DP_11; __SlotChannel[7] = Slot12.DP_2; __SlotChannel[8] = Slot12.DP_3; 
            __SlotChannel[9] = Slot13.DP_0; __SlotChannel[10] = Slot13.DP_1; __SlotChannel[11] = Slot13.DP_2; __SlotChannel[12] = Slot13.DP_3; 
            __SlotChannel[13] = Slot15.DP_0; __SlotChannel[14] = Slot15.DP_1; __SlotChannel[15] = Slot15.DP_2; __SlotChannel[16] = Slot15.DP_3; }
    }
    __Pin { __Name = P1; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot14.DP_20; __SlotChannel[2] = Slot14.DP_21; __SlotChannel[3] = Slot14.DP_22; __SlotChannel[4] = Slot14.DP_23; 
            __SlotChannel[5] = Slot12.DP_20; __SlotChannel[6] = Slot12.DP_21; __SlotChannel[7] = Slot12.DP_22; __SlotChannel[8] = Slot12.DP_23; 
            __SlotChannel[9] = Slot13.DP_20; __SlotChannel[10] = Slot13.DP_21; __SlotChannel[11] = Slot13.DP_22; __SlotChannel[12] = Slot13.DP_23; 
            __SlotChannel[13] = Slot15.DP_20; __SlotChannel[14] = Slot15.DP_21; __SlotChannel[15] = Slot15.DP_22; __SlotChannel[16] = Slot15.DP_23; }
    }
    __Pin { __Name = P2; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = nullPin; 
        __Connection[0] { }
    }
	__Pin { __Name = SysTrig1; __Ppid = "SysTrig_1"; __XCoord = (360,600); __Shape = 16; __PinType = resourcePin; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
	}
    __InstanceMap {
        __Sites = 1..4;
        __Sites = 5,6,7,8;
        __Sites = 11,12,10,9;
        __Sites = 13..15,16;
    }
    __MaxSite = 16;
}
__AdapterBoard FourInstanceSite6PinOnInst0_3 {
    __Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot15.DP_0; __SlotChannel[2] = Slot15.DP_1; __SlotChannel[3] = Slot15.DP_2; __SlotChannel[4] = Slot15.DP_3; 
            __SlotChannel[5] = Slot12.DP_0; __SlotChannel[6] = Slot15.DP_11; __SlotChannel[7] = Slot12.DP_2; __SlotChannel[8] = Slot12.DP_3; 
            __SlotChannel[9] = Slot14.DP_0; __SlotChannel[10] = Slot14.DP_1; __SlotChannel[11] = Slot14.DP_2; __SlotChannel[12] = Slot14.DP_3; 
            __SlotChannel[13] = Slot13.DP_0; __SlotChannel[14] = Slot13.DP_1; __SlotChannel[15] = Slot13.DP_2; __SlotChannel[16] = Slot13.DP_3; }
    }
    __Pin { __Name = P1; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot15.DP_20; __SlotChannel[2] = Slot15.DP_21; __SlotChannel[3] = Slot15.DP_22; __SlotChannel[4] = Slot15.DP_23; 
            __SlotChannel[5] = Slot12.DP_20; __SlotChannel[6] = Slot12.DP_21; __SlotChannel[7] = Slot12.DP_22; __SlotChannel[8] = Slot12.DP_23; 
            __SlotChannel[9] = Slot14.DP_20; __SlotChannel[10] = Slot14.DP_21; __SlotChannel[11] = Slot14.DP_22; __SlotChannel[12] = Slot14.DP_23; 
            __SlotChannel[13] = Slot13.DP_20; __SlotChannel[14] = Slot13.DP_21; __SlotChannel[15] = Slot13.DP_22; __SlotChannel[16] = Slot13.DP_23; }
    }
    __Pin { __Name = P2; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = nullPin; 
        __Connection[0] { }
    }
	__Pin { __Name = SysTrig1; __Ppid = "SysTrig_1"; __XCoord = (360,600); __Shape = 16; __PinType = resourcePin; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
	}
    __InstanceMap {
        __Sites = 1..4;
        __Sites = 5,6,7,8;
        __Sites = 11,12,10,9;
        __Sites = 13..15,16;
    }
    __MaxSite = 16;
}

__AdapterBoard TwoInstanceNull {
    __Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = nullPin; 
        __Connection[0] { }
    }
    __Pin { __Name = P1; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = nullPin; 
        __Connection[0] { }
    }
    __Pin { __Name = SysTrig1; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = nullPin; 
        __Connection[0] { }
    }
    __InstanceMap {
        __Sites = 1..8;
        __Sites = 9..16;
    }
    __MaxSite = 16;
}

__AdapterBoard NoInstanceNull {
    __Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = nullPin; 
        __Connection[0] { }
    }
    __Pin { __Name = P1; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = nullPin; 
        __Connection[0] { }
    }
    __Pin { __Name = SysTrig1; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = nullPin; 
        __Connection[0] { }
    }
    __MaxSite = 16;
}

// reduced board for reduced Advisory about missing hw
__AdapterBoard TwoInstanceFourSite {
    __Pin { __Name = P0; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot13.DP_0; __SlotChannel[2] = Slot13.DP_1; __SlotChannel[3] = Slot12.DP_0; __SlotChannel[4] = Slot12.DP_1; }
    }
    __Pin { __Name = P1; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot13.DP_20; __SlotChannel[2] = Slot13.DP_21; __SlotChannel[3] = Slot12.DP_20; __SlotChannel[4] = Slot12.DP_21; }
    }
    __Pin { __Name = P2; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = digPin; 
        __Connection[0] { __Resource = relayed; __Instrument { "GX1" }; 
            __SlotChannel[1] = Slot13.DP_30; __SlotChannel[2] = Slot13.DP_31; __SlotChannel[3] = Slot12.DP_30; __SlotChannel[4] = Slot12.DP_31; }
    }
	__Pin { __Name = SysTrig1; __Ppid = "SysTrig_1"; __XCoord = (360,600); __Shape = 16; __PinType = resourcePin; 
		__Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
	}
    __InstanceMap {
        __Sites = 1,2;
        __Sites = 3,4;
    }
    __MaxSite = 4;
}
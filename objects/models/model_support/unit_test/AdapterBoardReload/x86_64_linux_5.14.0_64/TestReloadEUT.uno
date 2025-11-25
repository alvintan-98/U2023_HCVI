Unison:U1.0:S3.6; 

__PinType NoPin {
    __Type = NullPin;
}
__PinType DigPin {
    __Type = DigitalPin;
}
__PinType my_res_pt {
__Type = ResourcePin;
}

__AdapterBoard my_lb_Null {
    __Pin { __Name = port1_T1p; __XCoord = (480,0); __Shape = 16; __PinType = NoPin;
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[ 1] = @Slot0.DP_0; }
    }
    __Pin { __Name = port1_T1n; __XCoord = (480,0); __Shape = 16; __PinType = NoPin;
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[ 1] = @Slot0.DP_0; }
    }
    __Pin { __Name = port1_R1p; __XCoord = (480,0); __Shape = 16; __PinType = NoPin;
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[ 1] = @Slot0.DP_0; }
    }
    __Pin { __Name = port1_R1n; __XCoord = (480,0); __Shape = 16; __PinType = NoPin;
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[ 1] = @Slot0.DP_0; }
    }
    __Pin { __Name = port2_T1p; __XCoord = (480,0); __Shape = 16; __PinType = NoPin;
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[ 1] = @Slot0.DP_0; }
    }
    __Pin { __Name = port2_T1n; __XCoord = (480,0); __Shape = 16; __PinType = NoPin;
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[ 1] = @Slot0.DP_0; }
    }
    __Pin { __Name = port2_R1p; __XCoord = (480,0); __Shape = 16; __PinType = NoPin;
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[ 1] = @Slot0.DP_0; }
    }
    __Pin { __Name = port2_R1n; __XCoord = (480,0); __Shape = 16; __PinType = NoPin;
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[ 1] = @Slot0.DP_0; }
    }

    __Pin { __Name = dvmPin; __XCoord = (480,0); __Shape = 16; __PinType = NoPin;
        __Connection[0] { __Instrument { "DMM34401A,DMM3458A" }; __Resource = shared; __SlotChannel[1] = Slot208.DMM_1; }
    }
    __Pin { __Name = trigpin; __XCoord = (0,0); __Shape = 0; __PinType = NoPin; 
	    __Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_1; }
    }

    __MaxSite = 1;
	__SyncToConfig = __True;
}

__AdapterBoard my_lb_1Site_MP1 {
    __Pin { __Name = port1_T1p; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[ 1] = @Slot0.DP_0_D0; }
    }
    __Pin { __Name = port1_T1n; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[ 1] = @Slot0.DP_0_D1; }
    }
    __Pin { __Name = port1_R1p; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[ 1] = @Slot0.DP_0_D2; }
    }
    __Pin { __Name = port1_R1n; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[ 1] = @Slot0.DP_0_D3; }
    }
    __Pin { __Name = port2_T1p; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[ 1] = @Slot0.DP_1_D0; }
    }
    __Pin { __Name = port2_T1n; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[ 1] = @Slot0.DP_1_D1; }
    }
    __Pin { __Name = port2_R1p; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[ 1] = @Slot0.DP_1_D2; }
    }
    __Pin { __Name = port2_R1n; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[ 1] = @Slot0.DP_1_D3; }
    }

    __Pin { __Name = dvmPin; __XCoord = (480,0); __Shape = 16; __PinType = my_res_pt;
        __Connection[0] { __Instrument { "DMM34401A,DMM3458A" }; __Resource = shared; __SlotChannel[1] = Slot208.DMM_1; }
    }
    __Pin { __Name = trigpin; __XCoord = (0,0); __Shape = 0; __PinType = my_res_pt; 
	    __Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_1; }
    }

    __MaxSite = 1;
	__SyncToConfig = __True;
}

__AdapterBoard my_lb_2Site_MP1 {
    __Pin { __Name = port1_T1p; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[ 1] = @Slot0.DP_1_D4; __SlotChannel[ 2] = @Slot1.DP_2_D4; }
    }
    __Pin { __Name = port1_T1n; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[ 1] = @Slot0.DP_1_D5; __SlotChannel[ 2] = @Slot1.DP_2_D5; }
    }
    __Pin { __Name = port1_R1p; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[ 1] = @Slot0.DP_1_D6; __SlotChannel[ 2] = @Slot1.DP_2_D6; }
    }
    __Pin { __Name = port1_R1n; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[ 1] = @Slot0.DP_1_D7; __SlotChannel[ 2] = @Slot1.DP_2_D7; }
    }
    __Pin { __Name = port2_T1p; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[ 1] = @Slot0.DP_5_D4; __SlotChannel[ 2] = @Slot1.DP_6_D4; }
    }
    __Pin { __Name = port2_T1n; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[ 1] = @Slot0.DP_5_D5; __SlotChannel[ 2] = @Slot1.DP_6_D5; }
    }
    __Pin { __Name = port2_R1p; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[ 1] = @Slot0.DP_5_D6; __SlotChannel[ 2] = @Slot1.DP_6_D6; }
    }
    __Pin { __Name = port2_R1n; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[ 1] = @Slot0.DP_5_D7; __SlotChannel[ 2] = @Slot1.DP_6_D7; }
    }

    __Pin { __Name = dvmPin; __XCoord = (480,0); __Shape = 16; __PinType = my_res_pt;
        __Connection[0] { __Instrument { "DMM34401A,DMM3458A" }; __Resource = shared; __SlotChannel[1] = Slot208.DMM_1; }
    }
    __Pin { __Name = trigpin; __XCoord = (0,0); __Shape = 0; __PinType = my_res_pt; 
	    __Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_1; }
    }

    __MaxSite = 2;
	__SyncToConfig = __True;
}

__AdapterBoard my_lb_1Site_GX1 {
    __Pin { __Name = port1_T1p; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[ 1] = @Slot0.DP_0; }
    }
    __Pin { __Name = port1_T1n; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[ 1] = @Slot0.DP_1; }
    }
    __Pin { __Name = port1_R1p; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[ 1] = @Slot0.DP_2; }
    }
    __Pin { __Name = port1_R1n; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[ 1] = @Slot0.DP_3; }
    }
    __Pin { __Name = port2_T1p; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[ 1] = @Slot0.DP_4; }
    }
    __Pin { __Name = port2_T1n; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[ 1] = @Slot0.DP_5; }
    }
    __Pin { __Name = port2_R1p; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[ 1] = @Slot0.DP_6; }
    }
    __Pin { __Name = port2_R1n; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[ 1] = @Slot0.DP_7; }
    }

    __Pin { __Name = dvmPin; __XCoord = (480,0); __Shape = 16; __PinType = my_res_pt;
        __Connection[0] { __Instrument { "DMM34401A,DMM3458A" }; __Resource = shared; __SlotChannel[1] = Slot208.DMM_1; }
    }
    __Pin { __Name = trigpin; __XCoord = (0,0); __Shape = 0; __PinType = my_res_pt; 
	    __Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_1; }
    }

    __MaxSite = 1;
	__SyncToConfig = __True;
}

__AdapterBoard my_lb_2Site_GX1 {
    __Pin { __Name = port1_T1p; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[ 1] = @Slot0.DP_10; __SlotChannel[ 2] = @Slot1.DP_0; }
    }
    __Pin { __Name = port1_T1n; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[ 1] = @Slot0.DP_11; __SlotChannel[ 2] = @Slot1.DP_1; }
    }
    __Pin { __Name = port1_R1p; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[ 1] = @Slot0.DP_12; __SlotChannel[ 2] = @Slot1.DP_2; }
    }
    __Pin { __Name = port1_R1n; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[ 1] = @Slot0.DP_13; __SlotChannel[ 2] = @Slot1.DP_3; }
    }
    __Pin { __Name = port2_T1p; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[ 1] = @Slot0.DP_14; __SlotChannel[ 2] = @Slot1.DP_4; }
    }
    __Pin { __Name = port2_T1n; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[ 1] = @Slot0.DP_15; __SlotChannel[ 2] = @Slot1.DP_5; }
    }
    __Pin { __Name = port2_R1p; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[ 1] = @Slot0.DP_16; __SlotChannel[ 2] = @Slot1.DP_6; }
    }
    __Pin { __Name = port2_R1n; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[ 1] = @Slot0.DP_17; __SlotChannel[ 2] = @Slot1.DP_7; }
    }

    __Pin { __Name = dvmPin; __XCoord = (480,0); __Shape = 16; __PinType = my_res_pt;
        __Connection[0] { __Instrument { "DMM34401A,DMM3458A" }; __Resource = shared; __SlotChannel[1] = Slot208.DMM_1; }
    }
    __Pin { __Name = trigpin; __XCoord = (0,0); __Shape = 0; __PinType = my_res_pt; 
	    __Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_1; }
    }

    __MaxSite = 2;
	__SyncToConfig = __True;
}

__AdapterBoard my_lb_Mix2Site {
    __Pin { __Name = port1_T1p; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[ 1] = @Slot0.DP_20; __SlotChannel[ 2] = @Slot0.DP_30; }
    }
    __Pin { __Name = port1_T1n; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[ 1] = @Slot0.DP_21; __SlotChannel[ 2] = @Slot0.DP_31; }
    }
    __Pin { __Name = port1_R1p; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[ 1] = @Slot0.DP_22; __SlotChannel[ 2] = @Slot0.DP_32; }
    }
    __Pin { __Name = port1_R1n; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "GX1" }; __SlotChannel[ 1] = @Slot0.DP_23; __SlotChannel[ 2] = @Slot0.DP_33; }
    }
    __Pin { __Name = port2_T1p; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[ 1] = @Slot0.DP_2_D0; __SlotChannel[ 2] = @Slot0.DP_3_D0; }
    }
    __Pin { __Name = port2_T1n; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[ 1] = @Slot0.DP_2_D1; __SlotChannel[ 2] = @Slot0.DP_3_D1; }
    }
    __Pin { __Name = port2_R1p; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[ 1] = @Slot0.DP_2_D2; __SlotChannel[ 2] = @Slot0.DP_3_D2; }
    }
    __Pin { __Name = port2_R1n; __XCoord = (480,0); __Shape = 16; __PinType = DigPin;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[ 1] = @Slot0.DP_2_D3; __SlotChannel[ 2] = @Slot0.DP_3_D3; }
    }

    __Pin { __Name = dvmPin; __XCoord = (480,0); __Shape = 16; __PinType = my_res_pt;
        __Connection[0] { __Instrument { "DMM34401A,DMM3458A" }; __Resource = shared; __SlotChannel[1] = Slot208.DMM_1; }
    }
    __Pin { __Name = trigpin; __XCoord = (0,0); __Shape = 0; __PinType = my_res_pt; 
	    __Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_1; }
    }

    __MaxSite = 2;
	__SyncToConfig = __True;
}

__PinGroup port1_TXp
{
    __Group = __Expression { __String = "port1_T1p"; }
}
__PinGroup port1_TXn
{
    __Group = __Expression { __String = "port1_T1n"; }
}
__PinGroup port1_RXp
{
    __Group = __Expression { __String = "port1_R1p"; }
}
__PinGroup port1_RXn
{
    __Group = __Expression { __String = "port1_R1n"; }
}
__PinGroup port2_TXp
{
    __Group = __Expression { __String = "port2_T1p"; }
}
__PinGroup port2_TXn
{
    __Group = __Expression { __String = "port2_T1n"; }
}
__PinGroup port2_RXp
{
    __Group = __Expression { __String = "port2_R1p"; }
}
__PinGroup port2_RXn
{
    __Group = __Expression { __String = "port2_R1n"; }
}
__PinGroup port1_TX
{
    __Group = __Expression { __String = "port1_TXp+port1_TXn"; }
}
__PinGroup port1_RX
{
    __Group = __Expression { __String = "port1_RXp+port1_RXn"; }
}
__PinGroup port2_TX
{
    __Group = __Expression { __String = "port2_TXp+port2_TXn"; }
}
__PinGroup port2_RX
{
    __Group = __Expression { __String = "port2_RXp+port2_RXn"; }
}
__PinGroup AllPort1
{
    __Group = __Expression { __String = "port1_TX+port1_RX"; }
}
__PinGroup AllPort2
{
    __Group = __Expression { __String = "port2_TX+port2_RX"; }
}
__PinGroup All_TXp
{
    __Group = __Expression { __String = "port1_TXp+port2_TXp"; }
}
__PinGroup All_TXn
{
    __Group = __Expression { __String = "port1_TXn+port2_TXn"; }
}
__PinGroup All_TX
{
    __Group = __Expression { __String = "port1_TX+port2_TX"; }
}
__PinGroup All_RXp
{
    __Group = __Expression { __String = "port1_RXp+port2_RXp"; }
}
__PinGroup All_RXn
{
    __Group = __Expression { __String = "port1_RXn+port2_RXn"; }
}
__PinGroup All_RX
{
    __Group = __Expression { __String = "port1_RX+port2_RX"; }
}
__PinGroup AllPins
{
    __Group = __Expression { __String = "All_TX+All_RX"; }
}

__TestProg my_test {
    __ParamCheck = 1;
	__AdapterBoard = my_lb_Null;
}

__SyncTable SerdesSyncTable {
    __SyncRow SysTrigTxRef {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "SysTrigTx"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "port1_T1p"; __Type = PIN; }
    }
    __SyncRow SysTrigRxRef {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "SysTrigRx"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "port2_R4p"; __Type = PIN; }
    }
    __SyncRow SysTrigBothRef {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "SysTrigBoth"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "AllPins"; __Type = PIN; }
    }
}

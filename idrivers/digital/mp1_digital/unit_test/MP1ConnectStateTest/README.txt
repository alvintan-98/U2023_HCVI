
List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. MP1ConnectStateHUT.ut

   Purpose: Test FPGA DUT Safe States for MP1 PMU and DCL (connect and disconnect).
   Owner:   Anthony Thongkham
   Created: 03/25/15

   History:
   Date:    Name     Description of change
   ================================================
   03/25/15 athongkh Created

   Supported Tester: Phoenix
   Required HW: MP1 on first slot if tester has 1 MP1 stot; otherwise,
                first 2 MP1 slots.

   Supported Tester Models: DMDx
   Required Load Board: Tornado Loopback Adapter
     Associated Adapter Board(s): using "AdapterBoard_MP1"

   Channels, pins, and pin groups

     Pins                                 Unison Channels
     --------------------------------------------------------------------------------
     P0D0                                 DP_0_D0
     P0D1                                 DP_0_D1
     P0D2                                 DP_0_D2
     P0D3                                 DP_0_D3
     P0D4                                 DP_0_D4
     P0D5                                 DP_0_D5
     P0D6                                 DP_0_D6
     P0D7                                 DP_0_D7
     P0D8                                 DP_0_D8
     P0D9                                 DP_0_D9
     P0CP                                 DP_0_CP
     P0CN                                 DP_0_CN

     P1D0                                 DP_1_D0
     P1D1                                 DP_1_D1
     P1D2                                 DP_1_D2
     P1D3                                 DP_1_D3
     P1D4                                 DP_1_D4
     P1D5                                 DP_1_D5
     P1D6                                 DP_1_D6
     P1D7                                 DP_1_D7
     P1D8                                 DP_1_D8
     P1D9                                 DP_1_D9
     P1CP                                 DP_1_CP
     P1CN                                 DP_1_CN

     P2D0                                 DP_2_D0
     P2D1                                 DP_2_D1
     P2D2                                 DP_2_D2
     P2D3                                 DP_2_D3
     P2D4                                 DP_2_D4
     P2D5                                 DP_2_D5
     P2D6                                 DP_2_D6
     P2D7                                 DP_2_D7
     P2D8                                 DP_2_D8
     P2D9                                 DP_2_D9
     P2CP                                 DP_2_CP
     P2CN                                 DP_2_CN

     P3D0                                 DP_3_D0
     P3D1                                 DP_3_D1
     P3D2                                 DP_3_D2
     P3D3                                 DP_3_D3
     P3D4                                 DP_3_D4
     P3D5                                 DP_3_D5
     P3D6                                 DP_3_D6
     P3D7                                 DP_3_D7
     P3D8                                 DP_3_D8
     P3D9                                 DP_3_D9
     P3CP                                 DP_3_CP
     P3CN                                 DP_3_CN

     PinGroups         Pins
     --------------------------------------------------------------------------------
     Port0_Data        "P0D0+P0D1+P0D2+P0D3+P0D4+P0D5+P0D6+P0D7+P0D8"
     Port1_Data        "P1D0+P1D1+P1D2+P1D3+P1D4+P1D5+P1D6+P1D7+P1D8"
     Port2_Data        "P3D0+P3D1+P3D2+P3D3+P3D4+P3D5+P3D6+P3D7+P3D8"
     Port3_Data        "P3D0+P3D1+P3D2+P3D3+P3D4+P3D5+P3D6+P3D7+P3D8"

   API's Tested:
     Connect (DCL and PMU)
        DIGITAL.Connect
        DIGITAL.Disconnect
        DIGITAL.GetConnectState
        VI.Connect
        VI.Disconnect
        VI.ConnectDZ
        VI.Gate
        VI.GetConnectPath
        VI.GetConnectMode
      Levels (DCL)
        DIGITAL.SetVih
        DIGITAL.SetVil
        DIGITAL.SetVref
        DIGITAL.SetDriveMode
        DIGITAL.SetLoadMode
        DIGITAL.GetVih
        DIGITAL.GetVil
        DIGITAL.GetVref
        DIGITAL.GetDriveMode
        DIGITAL.GetLoadMode
      Force (PMU)
        VI.Force
        VI.ForceV
        VI.GetForceV
      Measure (PMU)
        VI.StartMeasure
        VI.ReadMeasureAverage
        VI.InitializeMeasure
        VI.ClearMeasurements
        VI.SetMeasureMethod

AUT's
-----
None

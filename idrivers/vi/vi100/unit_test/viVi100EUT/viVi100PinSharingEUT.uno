Unison:SyntaxRevision1909.12;

__TestProg viVi100PinSharingEUT {
    __ParamCheck = 1;
    __OperatorVariable[0] = Verbose;
    __OperatorVariable[1] = VerboseCount;
    __OperatorVariable[2] = GangMultiplier;
    __AdapterBoard = AdapterBoard_resource_sharing_lb;
    __BinMap = __BinMap {
    }
    __Mode = 0x00000000, 0x00000000, 0xc0000000;
    __CollectTestSummaryInfo = __True;
    __FunctionalFails = 1;
    __CalMethod = __Expression { __String = "CalMethod:Standard"; }
    __IOStreamList[0] {
        __IOStreamType = DataViewIO;
        __IOStreamCode = 0x000019fb;
    }
    __LotTypeSummary = "Lot";
    __ReportSummary = "Final";
    __ShowAllExecTime = __False;
}

__PinType ResourcePinType {
    __Type = ResourcePin;
}
// FIXME: revisit the constraints of pin types once we get the formula
__PinType VIPinType {
    __Type = VIPin;
}
__PinType VIPinTypeAlias {
    __Type = VIPin;
}
__PinType VIPinType2 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinVoltage = __Expression { __String = "90V"; }
    }
}
__PinType VIGang2PinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-0.6764A"; }
        PinVoltage = __Expression { __String = "-2.4V"; }
    }
    Max {
        PinCurrent = __Expression { __String = "0.6764A"; }
        PinVoltage = __Expression { __String = "2.4V"; }
    }
}
__PinType VIGang3PinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-0.1038A"; }
        PinVoltage = __Expression { __String = "-30.0V"; }
    }
    Max {
        PinCurrent = __Expression { __String = "0.1038A"; }
        PinVoltage = __Expression { __String = "45.0V"; }
    }
}
__PinType VIGang4PinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-0.2131A"; }
        PinVoltage = __Expression { __String = "-25.0V"; }
    }
    Max {
        PinCurrent = __Expression { __String = "0.2131A"; }
        PinVoltage = __Expression { __String = "25.0V"; }
    }
}
__PinType VIGangablePinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
}

__AdapterBoard AdapterBoard_resource_sharing_lb {
    __Pin { __Name = VI100_16_pinsalias1_pin_1; __XCoord = (0,0); __Shape = 0; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_1_A; __SlotChannel[2] = Slot33.VI_1_A; __SlotChannel[3] = Slot33.VI_11_A; }
    }
    __Pin { __Name = VI100_16_pinsalias2_pin_1; __XCoord = (0,0); __Shape = 0; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_1_A; __SlotChannel[2] = Slot33.VI_1_A; __SlotChannel[3] = Slot33.VI_11_A; }
    }
    __Pin { __Name = VI100_32_pinsalias1_pin_1; __XCoord = (0,0); __Shape = 0; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_1_A; __SlotChannel[2] = Slot34.VI_1_A; __SlotChannel[3] = Slot34.VI_11_A; }
    }
    __Pin { __Name = VI100_32_pinsalias2_pin_1; __XCoord = (0,0); __Shape = 0; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_1_A; __SlotChannel[2] = Slot34.VI_1_A; __SlotChannel[3] = Slot34.VI_11_A; }
    }
     __Pin { __Name = VI100_16_pinsalias3_pin_1; __XCoord = (0,0); __Shape = 0; __PinType = VIPinTypeAlias; 
         __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_1_A; __SlotChannel[2] = Slot33.VI_1_A; __SlotChannel[3] = Slot33.VI_11_A; }
     }
     __Pin { __Name = VI100_32_pinsalias3_pin_1; __XCoord = (0,0); __Shape = 0; __PinType = VIPinTypeAlias; 
         __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_1_A; __SlotChannel[2] = Slot34.VI_1_A; __SlotChannel[3] = Slot34.VI_11_A; }
     }
    __Pin { __Name = VI100_16_full_sites_sharing_pin_3_A; __XCoord = (0,0); __Shape = 0; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_3_A; __SlotChannel[2] = Slot3.VI_3_A; __SlotChannel[3] = Slot3.VI_3_A; }
    }
    __Pin { __Name = VI100_32_full_sites_sharing_pin_3_A; __XCoord = (0,0); __Shape = 0; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_3_A; __SlotChannel[2] = Slot4.VI_3_A; __SlotChannel[3] = Slot4.VI_3_A; }
    }
    __Pin { __Name = VI100_16_full_sites_sharing_pin_3_B; __XCoord = (0,0); __Shape = 0; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_3_B; __SlotChannel[2] = Slot3.VI_3_B; __SlotChannel[3] = Slot3.VI_3_B; }
    }
    __Pin { __Name = VI100_32_full_sites_sharing_pin_3_B; __XCoord = (0,0); __Shape = 0; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_3_B; __SlotChannel[2] = Slot4.VI_3_B; __SlotChannel[3] = Slot4.VI_3_B; }
    }
    __Pin { __Name = VI100_16_full_sites_sharing_pin_4_A; __XCoord = (0,0); __Shape = 0; __PinType = VIPinType; 
        __Connection[0] { __Resource = shared; __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_4_A; }
    }
    __Pin { __Name = VI100_32_full_sites_sharing_pin_4_A; __XCoord = (0,0); __Shape = 0; __PinType = VIPinType; 
        __Connection[0] { __Resource = shared; __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_4_A; }
    }
    __Pin { __Name = VI100_16_full_sites_sharing_pin_4_B; __XCoord = (0,0); __Shape = 0; __PinType = VIPinType; 
        __Connection[0] { __Resource = shared; __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_4_B; }
    }
    __Pin { __Name = VI100_32_full_sites_sharing_pin_4_B; __XCoord = (0,0); __Shape = 0; __PinType = VIPinType; 
        __Connection[0] { __Resource = shared; __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_4_B; }
    }
    __Pin { __Name = VI100_16_sharing_across_pins_pin_5; __XCoord = (0,0); __Shape = 0; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_5_A; __SlotChannel[2] = Slot33.VI_5_A; __SlotChannel[3] = Slot33.VI_4_A; }
    }
    __Pin { __Name = VI100_16_sharing_across_pins_pin_6; __XCoord = (0,0); __Shape = 0; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_6_A; __SlotChannel[2] = Slot33.VI_6_A; __SlotChannel[3] = Slot33.VI_4_A; }
    }
    __Pin { __Name = VI100_32_sharing_across_pins_pin_5; __XCoord = (0,0); __Shape = 0; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_5_A; __SlotChannel[2] = Slot34.VI_5_A; __SlotChannel[3] = Slot34.VI_4_A; }
    }
    __Pin { __Name = VI100_32_sharing_across_pins_pin_6; __XCoord = (0,0); __Shape = 0; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_6_A; __SlotChannel[2] = Slot34.VI_6_A; __SlotChannel[3] = Slot34.VI_4_A; }
    }

    __Pin { __Name = VI100_16_full_sites_sharing_gangable_pin3_A; __XCoord = (480,0); __Shape = 0; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot13.VI_3_A; __SlotChannel[2] = Slot13.VI_3_A; __SlotChannel[3] = Slot13.VI_3_A; }
    }
    __Pin { __Name = VI100_16_full_sites_sharing_gangable_pin3_B; __XCoord = (480,0); __Shape = 0; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot13.VI_3_B; __SlotChannel[2] = Slot13.VI_3_B; __SlotChannel[3] = Slot13.VI_3_B; }
    }
    __Pin { __Name = VI100_16_full_sites_sharing_gangable_pin4_A; __XCoord = (480,0); __Shape = 0; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot13.VI_4_A; __SlotChannel[2] = Slot13.VI_4_A; __SlotChannel[3] = Slot13.VI_4_A; }
    }
    __Pin { __Name = VI100_16_full_sites_sharing_gangable_pin4_B; __XCoord = (480,0); __Shape = 0; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot13.VI_4_B; __SlotChannel[2] = Slot13.VI_4_B; __SlotChannel[3] = Slot13.VI_4_B; }
    }
    __Pin { __Name = VI100_32_full_sites_sharing_gangable_pin3_A; __XCoord = (480,0); __Shape = 0; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot14.VI_3_A; __SlotChannel[2] = Slot14.VI_3_A; __SlotChannel[3] = Slot14.VI_3_A; }
    }
    __Pin { __Name = VI100_32_full_sites_sharing_gangable_pin3_B; __XCoord = (480,0); __Shape = 0; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot14.VI_3_B; __SlotChannel[2] = Slot14.VI_3_B; __SlotChannel[3] = Slot14.VI_3_B; }
    }
    __Pin { __Name = VI100_32_full_sites_sharing_gangable_pin4_A; __XCoord = (480,0); __Shape = 0; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot14.VI_4_A; __SlotChannel[2] = Slot14.VI_4_A; __SlotChannel[3] = Slot14.VI_4_A; }
    }
    __Pin { __Name = VI100_32_full_sites_sharing_gangable_pin4_B; __XCoord = (480,0); __Shape = 0; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot14.VI_4_B; __SlotChannel[2] = Slot14.VI_4_B; __SlotChannel[3] = Slot14.VI_4_B; }
    }

    __Pin { __Name = VI100_32_sharing_across_g2_pin_1; __XCoord = (0,0); __Shape = 0; __PinType = VIGang2PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot14.VI_1_A; __SlotChannel[2] = Slot36.VI_1_A; __SlotChannel[3] = Slot36.VI_21_A; }
    }
    __Pin { __Name = VI100_32_sharing_across_g3_pins_pin_5; __XCoord = (0,0); __Shape = 0; __PinType = VIGang3PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot14.VI_5_A; __SlotChannel[2] = Slot36.VI_5_A; __SlotChannel[3] = Slot36.VI_29_A; }
    }
    __Pin { __Name = VI100_32_sharing_across_g4_pins_pin_9; __XCoord = (0,0); __Shape = 0; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot14.VI_9_A; __SlotChannel[2] = Slot36.VI_9_A; __SlotChannel[3] = Slot36.VI_25_A; }
    }

    
    __MaxSite = 3;
}

__AdapterBoard AdapterBoard_bad_resource_sharing_lb {
    __Pin { __Name = VI100_16_pinsalias1_pin_1; __XCoord = (0,0); __Shape = 0; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_1_A; __SlotChannel[2] = Slot33.VI_1_A; __SlotChannel[3] = Slot33.VI_11_A; }
    }
    __Pin { __Name = VI100_16_pinsalias2_pin_1; __XCoord = (0,0); __Shape = 0; __PinType = VIPinType2; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_1_A; __SlotChannel[2] = Slot33.VI_1_A; __SlotChannel[3] = Slot33.VI_11_A; }
    }
    __Pin { __Name = VI100_32_pinsalias1_pin_1; __XCoord = (0,0); __Shape = 0; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_1_A; __SlotChannel[2] = Slot34.VI_1_A; __SlotChannel[3] = Slot34.VI_11_A; }
    }
    __Pin { __Name = VI100_32_pinsalias2_pin_1; __XCoord = (0,0); __Shape = 0; __PinType = VIPinType2; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_1_A; __SlotChannel[2] = Slot34.VI_1_A; __SlotChannel[3] = Slot34.VI_11_A; }
    }
    __Pin { __Name = VI100_16_pin_2; __XCoord = (0,0); __Shape = 0; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_2_A; __SlotChannel[2] = Slot3.VI_2_A; __SlotChannel[3] = Slot3.VI_2_A; }
    }
    __Pin { __Name = VI100_16_partial_sites_sharing_pin_3; __XCoord = (0,0); __Shape = 0; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_3_A; __SlotChannel[2] = Slot3.VI_2_A; __SlotChannel[3] = Slot33.VI_3_A; }
    }
    __Pin { __Name = VI100_32_pin_2; __XCoord = (0,0); __Shape = 0; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_2_A; __SlotChannel[2] = Slot4.VI_2_A; __SlotChannel[3] = Slot4.VI_2_A; }
    }
    __Pin { __Name = VI100_32_partial_sites_sharing_pin_3; __XCoord = (0,0); __Shape = 0; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_3_A; __SlotChannel[2] = Slot4.VI_2_A; __SlotChannel[3] = Slot34.VI_3_A; }
    }
    __Pin { __Name = VI100_16_partial_sites_sharing_pin_4; __XCoord = (0,0); __Shape = 0; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_4_A; __SlotChannel[2] = Slot3.VI_4_A; __SlotChannel[3] = Slot3.VI_4_B; }
    }
    __Pin { __Name = VI100_16_partial_sites_sharing_pin_5; __XCoord = (0,0); __Shape = 0; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_5_A; __SlotChannel[2] = Slot33.VI_6_A; __SlotChannel[3] = Slot3.VI_5_A; }
    }
    __Pin { __Name = VI100_32_partial_sites_sharing_pin_4; __XCoord = (0,0); __Shape = 0; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_4_A; __SlotChannel[2] = Slot4.VI_4_A; __SlotChannel[3] = Slot4.VI_4_B; }
    }
    __Pin { __Name = VI100_32_partial_sites_sharing_pin_5; __XCoord = (0,0); __Shape = 0; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_5_A; __SlotChannel[2] = Slot34.VI_6_A; __SlotChannel[3] = Slot4.VI_5_A; }
    }
    __Pin { __Name = VI100_16_pin_7; __XCoord = (0,0); __Shape = 0; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_7_A; __SlotChannel[2] = Slot33.VI_7_A; __SlotChannel[3] = Slot33.VI_9_A; }
    }
    __Pin { __Name = VI100_16_sharing_across_pins_pin_8; __XCoord = (0,0); __Shape = 0; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_8_A; __SlotChannel[2] = Slot33.VI_8_A; __SlotChannel[3] = Slot33.VI_7_A; }
    }
    __Pin { __Name = VI100_32_pin_7; __XCoord = (0,0); __Shape = 0; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_7_A; __SlotChannel[2] = Slot34.VI_7_A; __SlotChannel[3] = Slot34.VI_9_A; }
    }
    __Pin { __Name = VI100_32_sharing_across_pins_pin_8; __XCoord = (0,0); __Shape = 0; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_8_A; __SlotChannel[2] = Slot34.VI_8_A; __SlotChannel[3] = Slot34.VI_7_A; }
    }
    __Pin { __Name = VI100_16_sharing_across_pins_pin_10; __XCoord = (0,0); __Shape = 0; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100,FPVI" }; __SlotChannel[1] = Slot3.VI_10_A; __SlotChannel[2] = Slot3.VI_10_A; __SlotChannel[3] = Slot18.VI_1_A_LF; }
    }
    __Pin { __Name = VI100_32_sharing_across_pins_pin_10; __XCoord = (0,0); __Shape = 0; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100,FPVI" }; __SlotChannel[1] = Slot4.VI_10_A; __SlotChannel[2] = Slot4.VI_10_A; __SlotChannel[3] = Slot18.VI_2_A_LF; }
    }    
    __MaxSite = 3;
}

__PinGroup full_sharing_pin_A {
    __Group = __Expression { __String = "VI100_16_full_sites_sharing_pin_3_A + VI100_16_full_sites_sharing_pin_4_A + VI100_32_full_sites_sharing_pin_3_A + VI100_32_full_sites_sharing_pin_4_A"; }
}

__PinGroup full_sharing_pin_B {
    __Group = __Expression { __String = "VI100_16_full_sites_sharing_pin_3_B + VI100_16_full_sites_sharing_pin_4_B + VI100_32_full_sites_sharing_pin_3_B + VI100_32_full_sites_sharing_pin_4_B"; }
}

__PinGroup All_full_sharing_pin {
    __Group = __Expression { __String = "full_sharing_pin_A + full_sharing_pin_B"; }
}

__PinGroup GangableMaster_A {
    __Group = __Expression { __String = "VI100_16_full_sites_sharing_gangable_pin3_A + VI100_32_full_sites_sharing_gangable_pin3_A"; }
}

__PinGroup GangableMaster_B {
    __Group = __Expression { __String = "VI100_16_full_sites_sharing_gangable_pin3_B + VI100_32_full_sites_sharing_gangable_pin3_B"; }
}

__PinGroup GangableMaster_AB {
    __Group = __Expression { __String = "GangableMaster_A+GangableMaster_B"; }
}

__PinGroup GangableSlave_A {
    __Group = __Expression { __String = "VI100_16_full_sites_sharing_gangable_pin4_A + VI100_32_full_sites_sharing_gangable_pin4_A"; }
}

__PinGroup GangableSlave_B {
    __Group = __Expression { __String = "VI100_16_full_sites_sharing_gangable_pin4_B + VI100_32_full_sites_sharing_gangable_pin4_B"; }
}

__PinGroup GangableSlave_AB {
    __Group = __Expression { __String = "GangableSlave_A+GangableSlave_B"; }
}

__Levels VI100_levels_1p5V_500uA {
    __AlwaysExec = __Expression { __String = "FALSE"; __Type = BOOLEAN; }
    __Column[0] {
        __LevelsColumnType = __VIType;
        __Group = __Expression { __String = "full_sharing_pin_A"; }
        __ForceValue = __Expression { __String = "1.5V"; }
        __ForceRange = __Expression { __String = "2.5V"; }
        __MeasureRange = __Expression { __String = "500uA"; }
        __LowClamp = __Expression { __String = "0.0A"; }
        __HighClamp = __Expression { __String = "0.0A"; }
    }
}

__Levels VI100_levels_500uA {
    __AlwaysExec = __Expression { __String = "FALSE"; __Type = BOOLEAN; }
    __Column[0] {
        __LevelsColumnType = __VIType;
        __Group = __Expression { __String = "full_sharing_pin_A"; }
        __ForceValue = __Expression { __String = "500uA"; }
        __ForceRange = __Expression { __String = "500uA"; }
        __MeasureRange = __Expression { __String = "2.5V"; }
        __LowClamp = __Expression { __String = "0.0V"; }
        __HighClamp = __Expression { __String = "0.0V"; }
    }
}

__Levels VI100_levels_1p5V_500uA_gang_by_2 {
    __AlwaysExec = __Expression { __String = "FALSE"; __Type = BOOLEAN; }
    __Column[0] {
        __LevelsColumnType = __VIType;
        __Group = __Expression { __String = "GangableMaster_A"; }
        __ForceValue = __Expression { __String = "1.5V"; }
        __ForceRange = __Expression { __String = "2.5V"; }
        __MeasureRange = __Expression { __String = "500uA"; }
        __LowClamp = __Expression { __String = "0.0A"; }
        __HighClamp = __Expression { __String = "0.0A"; }
    }
}

__Levels VI100_levels_500uA_gang_by_2 {
    __AlwaysExec = __Expression { __String = "FALSE"; __Type = BOOLEAN; }
    __Column[0] {
        __LevelsColumnType = __VIType;
        __Group = __Expression { __String = "GangableMaster_A"; }
        __ForceValue = __Expression { __String = "500uA"; }
        __ForceRange = __Expression { __String = "500uA"; }
        __MeasureRange = __Expression { __String = "2.5V"; }
        __LowClamp = __Expression { __String = "0.0V"; }
        __HighClamp = __Expression { __String = "0.0V"; }
    }
}

__OperatorVariable Verbose {
    __Comment = "Verbose Level 0 - 10";
    __Expression = __Expression { __String = "1"; __Type = INTEGER; }
    __UserMode = Production;
}

__OperatorVariable VerboseCount {
    __Comment = "Number of records to display from first fail or pass if Verbose level is >= 5";
    __Expression = __Expression { __String = "5"; __Type = INTEGER; }
    __UserMode = Production;
}

__OperatorVariable GangMultiplier {
    __Comment = "The multiplier of ganging";
    __Expression = __Expression { __String = "1"; __Type = SCALAR; }
    __UserMode = Production;
}

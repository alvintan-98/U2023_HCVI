Unison:SyntaxRevision1909.12;

__TestProg viVi100EUT {
    __ParamCheck = 1;
    __OperatorVariable[0] = Verbose;
    __OperatorVariable[1] = VerboseCount;
    __OperatorVariable[2] = GangMultiplier;
    __AdapterBoard = AdapterBoard_vi100;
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

__PinType VIPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __False;
}

__PinType VIGangablePinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
}

__PinType VIGang2PinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-1A"; }
    }
    Max {
        PinCurrent = __Expression { __String = "1A"; }
    }
}

__PinType VIGang3PinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-1.5A"; }
    }
    Max {
        PinCurrent = __Expression { __String = "1.5A"; }
    }
}

__PinType VIGang4PinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-2A"; }
    }
    Max {
        PinCurrent = __Expression { __String = "2A"; }
    }
}

__PinType VI20V80mAPinType { // unganged
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "80mA"; }
        PinVoltage = __Expression { __String = "20V"; }
    }
}

__PinType VI20V750mAPinType { // gang by 2
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "750mA"; }
        PinVoltage = __Expression { __String = "20V"; }
    }
}

__PinType VI_15V1300mAPinType { // gang by 3
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinVoltage = __Expression { __String = "-15V"; }
    }
    Max {
        PinCurrent = __Expression { __String = "1.3A"; }
    }
}

__PinType VI10V_15V1600mA_1200mAPinType { // gang by 4
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-1.2A"; }
        PinVoltage = __Expression { __String = "-15V"; }
    }
    Max {
        PinCurrent = __Expression { __String = "1.6A"; }
        PinVoltage = __Expression { __String = "10V"; }
    }
}

// FIXME: revisit the constraints of each bad pin types once we get the formula
__PinType BadMaxVoltageConstraintVIGangPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinVoltage = __Expression { __String = "100.0V+1e-12V"; }
    }
}

__PinType BadMinVoltageConstraintVIGangPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinVoltage = __Expression { __String = "-45.0V-1e-12V"; }
    }
}

__PinType BadMaxCurrentConstraintVIGangPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "2.0A+1e-12A"; }
        // FIXME: is this necessary? PinVoltage = __Expression { __String = "3.0V"; }
    }
}

__PinType BadMinCurrentConstraintVIGangPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-2.0A-1e-12A"; }
        // FIXME: is this necessary? PinVoltage = __Expression { __String = "-3.0V"; }
    }
}

__PinType BadConstraintVIQ1V3GangPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "2.03434A+1e-12A"; }
        PinVoltage = __Expression { __String = "3.0V"; }
    }
}

__PinType BadConstraintVIQ1V6GangPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "1.34956A+1e-12A"; }
        PinVoltage = __Expression { __String = "6.0V"; }
    }
}

__PinType BadConstraintVIQ1V8GangPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "1.10056A+1e-12A"; }
        PinVoltage = __Expression { __String = "8.0V"; }
    }
}

__PinType BadConstraintVIQ1V12GangPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "0.80174A+1e-12A"; }
        PinVoltage = __Expression { __String = "12.0V"; }
    }
}

__PinType BadConstraintVIQ1V30GangPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "0.35352A+1e-12A"; }
        PinVoltage = __Expression { __String = "30.0V"; }
    }
}

__PinType BadConstraintVIQ1V100GangPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "0.09206A+1e-12A"; }
        PinVoltage = __Expression { __String = "100.0V"; }
    }
}

__PinType BadConstraintVIQ2V3GangPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinVoltage = __Expression { __String = "-3.0V"; }
    }
    Max {
        PinCurrent = __Expression { __String = "1.62747A+1e-12A"; }
    }
}

__PinType BadConstraintVIQ2V6GangPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinVoltage = __Expression { __String = "-6.0V"; }
    }
    Max {
        PinCurrent = __Expression { __String = "1.65677A+1e-12A"; }
    }
}

__PinType BadConstraintVIQ2V8GangPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinVoltage = __Expression { __String = "-8.0V"; }
    }
    Max {
        PinCurrent = __Expression { __String = "0.96849A+1e-12A"; }
    }
}

__PinType BadConstraintVIQ2V12GangPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinVoltage = __Expression { __String = "-12.0V"; }
    }
    Max {
        PinCurrent = __Expression { __String = "0.72885A+1e-12A"; }
    }
}

__PinType BadConstraintVIQ2V30GangPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinVoltage = __Expression { __String = "-30.0V"; }
    }
    Max {
        PinCurrent = __Expression { __String = "0.33815A+1e-12A"; }
    }
}

__PinType BadConstraintVIQ2V45GangPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinVoltage = __Expression { __String = "-45.0V"; }
    }
    Max {
        PinCurrent = __Expression { __String = "0.22962A+1e-12A"; } // FIXME: the current limit
    }
}

__PinType BadConstraintVIQ3V3GangPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-2.03434A-1e-12A"; }
        PinVoltage = __Expression { __String = "-3.0V"; }
    }
}

__PinType BadConstraintVIQ3V6GangPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-1.34956A-1e-12A"; }
        PinVoltage = __Expression { __String = "-6.0V"; }
    }
}

__PinType BadConstraintVIQ3V8GangPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-1.1055A-1e-12A"; }
        PinVoltage = __Expression { __String = "-8.0V"; }
    }
}

__PinType BadConstraintVIQ3V12GangPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-0.80174A-1e-12A"; }
        PinVoltage = __Expression { __String = "-12.0V"; }
    }
}

__PinType BadConstraintVIQ3V30GangPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-0.35352A-1e-12A"; }
        PinVoltage = __Expression { __String = "-30.0V"; }
    }
}

__PinType BadConstraintVIQ3V45GangPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-0.23680A-1e-12A"; } // FIXME: the current limit
        PinVoltage = __Expression { __String = "-45.0V"; }
    }
}

__PinType BadConstraintVIQ4V3GangPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-1.62747A-1e-12A"; }
    }
    Max {
        PinVoltage = __Expression { __String = "3.0V"; }
    }
}

__PinType BadConstraintVIQ4V6GangPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-1.15677A-1e-12A"; }
    }
    Max {
        PinVoltage = __Expression { __String = "6.0V"; }
    }
}

__PinType BadConstraintVIQ4V8GangPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-0.96849A-1e-12A"; }
    }
    Max {
        PinVoltage = __Expression { __String = "8.0V"; }
    }
}

__PinType BadConstraintVIQ4V12GangPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-0.72885A-1e-12A"; }
    }
    Max {
        PinVoltage = __Expression { __String = "12.0V"; }
    }
}

__PinType BadConstraintVIQ4V30GangPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-0.33815A-1e-12A"; }
    }
    Max {
        PinVoltage = __Expression { __String = "30.0V"; }
    }
}

__PinType BadConstraintVIQ4V100GangPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-0.09691A-1e-12A"; }
    }
    Max {
        PinVoltage = __Expression { __String = "100.0V"; }
    }
}

__PinType GoodMinConstraintCloadPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        LoadCapacitance = __Expression { __String = "10e-6F"; }
    }
}

__PinType BadMinConstraintCloadPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        LoadCapacitance = __Expression { __String = "-1e-6F"; }
    }
}

__PinType GoodMaxConstraintCloadPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        LoadCapacitance = __Expression { __String = "50e-6F"; }
    }
}

__PinType GoodHigherHWMaxConstraintCloadPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        LoadCapacitance = __Expression { __String = "101e-6F"; }
    }
}

__PinType GoodMinMaxConstraintCloadPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        LoadCapacitance = __Expression { __String = "5e-6F"; }
    }
    Max {
        LoadCapacitance = __Expression { __String = "10e-6F"; }
    }
}

__PinType GoodMinEqualMax0FConstraintCloadPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        LoadCapacitance = __Expression { __String = "0F"; }
    }
    Max {
        LoadCapacitance = __Expression { __String = "0F"; }
    }
}

__PinType GoodMinEqualMax5uFConstraintCloadPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        LoadCapacitance = __Expression { __String = "5e-6F"; }
    }
    Max {
        LoadCapacitance = __Expression { __String = "5e-6F"; }
    }
}

__PinType BadMinHigherHWMaxConstraintCloadPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        LoadCapacitance = __Expression { __String = "-1e-6F"; }
    }
    Max {
        LoadCapacitance = __Expression { __String = "101e-6F"; }
    }
}

__PinType GoodMinHigherHWMaxConstraintCloadPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        LoadCapacitance = __Expression { __String = "5e-6F"; }
    }
    Max {
        LoadCapacitance = __Expression { __String = "101e-6F"; }
    }
}

__PinType BadMinCrossMaxConstraintCloadPinType {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        LoadCapacitance = __Expression { __String = "10e-6F"; }
    }
    Max {
        LoadCapacitance = __Expression { __String = "5e-6F"; }
    }
}

__AdapterBoard bad_lb {
    __Pin { __Name = bad_16_max_v_constraint_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadMaxVoltageConstraintVIGangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_1_A; __SlotChannel[2] = Slot33.VI_1_A; }
    }
    __Pin { __Name = bad_16_max_v_constraint_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadMaxVoltageConstraintVIGangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_1_B; __SlotChannel[2] = Slot33.VI_1_B; }
    }
    __Pin { __Name = bad_16_min_v_constraint_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadMinVoltageConstraintVIGangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_5_A; __SlotChannel[2] = Slot33.VI_5_A; }
    }
    __Pin { __Name = bad_16_min_v_constraint_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadMinVoltageConstraintVIGangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_5_B; __SlotChannel[2] = Slot33.VI_5_B; }
    }
    __Pin { __Name = bad_16_max_i_constraint_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadMaxCurrentConstraintVIGangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_9_A; __SlotChannel[2] = Slot33.VI_9_A; }
    }
    __Pin { __Name = bad_16_max_i_constraint_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadMaxCurrentConstraintVIGangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_9_B; __SlotChannel[2] = Slot33.VI_9_B; }
    }
    __Pin { __Name = bad_16_min_i_constraint_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadMinCurrentConstraintVIGangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_13_A; __SlotChannel[2] = Slot33.VI_13_A; }
    }
    __Pin { __Name = bad_16_min_i_constraint_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadMinCurrentConstraintVIGangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_13_B; __SlotChannel[2] = Slot33.VI_13_B; }
    }
    __Pin { __Name = bad_16_constraint_q1_v3_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ1V3GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_1_A; __SlotChannel[2] = Slot35.VI_1_A; }
    }
    __Pin { __Name = bad_16_constraint_q1_v3_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ1V3GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_1_B; __SlotChannel[2] = Slot35.VI_1_B; }
    }
    __Pin { __Name = bad_16_constraint_q1_v6_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ1V6GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_5_A; __SlotChannel[2] = Slot35.VI_5_A; }
    }
    __Pin { __Name = bad_16_constraint_q1_v6_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ1V6GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_5_B; __SlotChannel[2] = Slot35.VI_5_B; }
    }
    __Pin { __Name = bad_16_constraint_q1_v8_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ1V8GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_9_A; __SlotChannel[2] = Slot35.VI_9_A; }
    }
    __Pin { __Name = bad_16_constraint_q1_v8_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ1V8GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_9_B; __SlotChannel[2] = Slot35.VI_9_B; }
    }
    __Pin { __Name = bad_16_constraint_q1_v12_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ1V12GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_13_A; __SlotChannel[2] = Slot35.VI_13_A; }
    }
    __Pin { __Name = bad_16_constraint_q1_v12_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ1V12GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_13_B; __SlotChannel[2] = Slot35.VI_13_B; }
    }
    __Pin { __Name = bad_16_constraint_q1_v30_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ1V30GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot7.VI_1_A; __SlotChannel[2] = Slot37.VI_1_A; }
    }
    __Pin { __Name = bad_16_constraint_q1_v30_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ1V30GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot7.VI_1_B; __SlotChannel[2] = Slot37.VI_1_B; }
    }
    __Pin { __Name = bad_16_constraint_q1_v100_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ1V100GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot7.VI_5_A; __SlotChannel[2] = Slot37.VI_5_A; }
    }
    __Pin { __Name = bad_16_constraint_q1_v100_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ1V100GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot7.VI_5_B; __SlotChannel[2] = Slot37.VI_5_B; }
    }
    __Pin { __Name = bad_16_constraint_q2_v3_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ2V3GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot7.VI_9_A; __SlotChannel[2] = Slot37.VI_9_A; }
    }
    __Pin { __Name = bad_16_constraint_q2_v3_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ2V3GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot7.VI_9_B; __SlotChannel[2] = Slot37.VI_9_B; }
    }
    __Pin { __Name = bad_16_constraint_q2_v6_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ2V6GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot7.VI_13_A; __SlotChannel[2] = Slot37.VI_13_A; }
    }
    __Pin { __Name = bad_16_constraint_q2_v6_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ2V6GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot7.VI_13_B; __SlotChannel[2] = Slot37.VI_13_B; }
    }
    __Pin { __Name = bad_16_constraint_q2_v8_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ2V8GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot9.VI_1_A; __SlotChannel[2] = Slot39.VI_1_A; }
    }
    __Pin { __Name = bad_16_constraint_q2_v8_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ2V8GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot9.VI_1_B; __SlotChannel[2] = Slot39.VI_1_B; }
    }
    __Pin { __Name = bad_16_constraint_q2_v12_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ2V12GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot9.VI_5_A; __SlotChannel[2] = Slot39.VI_5_A; }
    }
    __Pin { __Name = bad_16_constraint_q2_v12_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ2V12GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot9.VI_5_B; __SlotChannel[2] = Slot39.VI_5_B; }
    }
    __Pin { __Name = bad_16_constraint_q2_v30_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ2V30GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot9.VI_9_A; __SlotChannel[2] = Slot39.VI_9_A; }
    }
    __Pin { __Name = bad_16_constraint_q2_v30_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ2V30GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot9.VI_9_B; __SlotChannel[2] = Slot39.VI_9_B; }
    }
    __Pin { __Name = bad_16_constraint_q2_v45_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ2V45GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot9.VI_13_A; __SlotChannel[2] = Slot39.VI_13_A; }
    }
    __Pin { __Name = bad_16_constraint_q2_v45_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ2V45GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot9.VI_13_B; __SlotChannel[2] = Slot39.VI_13_B; }
    }
    __Pin { __Name = bad_16_constraint_q3_v3_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ3V3GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot11.VI_1_A; __SlotChannel[2] = Slot41.VI_1_A; }
    }
    __Pin { __Name = bad_16_constraint_q3_v3_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ3V3GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot11.VI_1_B; __SlotChannel[2] = Slot41.VI_1_B; }
    }
    __Pin { __Name = bad_16_constraint_q3_v6_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ3V6GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot11.VI_5_A; __SlotChannel[2] = Slot41.VI_5_A; }
    }
    __Pin { __Name = bad_16_constraint_q3_v6_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ3V6GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot11.VI_5_B; __SlotChannel[2] = Slot41.VI_5_B; }
    }
    __Pin { __Name = bad_16_constraint_q3_v8_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ3V8GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot11.VI_9_A; __SlotChannel[2] = Slot41.VI_9_A; }
    }
    __Pin { __Name = bad_16_constraint_q3_v8_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ3V8GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot11.VI_9_B; __SlotChannel[2] = Slot41.VI_9_B; }
    }
    __Pin { __Name = bad_16_constraint_q3_v12_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ3V12GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot11.VI_13_A; __SlotChannel[2] = Slot41.VI_13_A; }
    }
    __Pin { __Name = bad_16_constraint_q3_v12_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ3V12GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot11.VI_13_B; __SlotChannel[2] = Slot41.VI_13_B; }
    }
    __Pin { __Name = bad_16_constraint_q3_v30_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ3V30GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot13.VI_1_A; __SlotChannel[2] = Slot43.VI_1_A; }
    }
    __Pin { __Name = bad_16_constraint_q3_v30_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ3V30GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot13.VI_1_B; __SlotChannel[2] = Slot43.VI_1_B; }
    }
    __Pin { __Name = bad_16_constraint_q3_v45_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ3V45GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot13.VI_5_A; __SlotChannel[2] = Slot43.VI_5_A; }
    }
    __Pin { __Name = bad_16_constraint_q3_v45_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ3V45GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot13.VI_5_B; __SlotChannel[2] = Slot43.VI_5_B; }
    }
    __Pin { __Name = bad_16_constraint_q4_v3_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ4V3GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot13.VI_9_A; __SlotChannel[2] = Slot43.VI_9_A; }
    }
    __Pin { __Name = bad_16_constraint_q4_v3_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ4V3GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot13.VI_9_B; __SlotChannel[2] = Slot43.VI_9_B; }
    }
    __Pin { __Name = bad_16_constraint_q4_v6_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ4V6GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot13.VI_13_A; __SlotChannel[2] = Slot43.VI_13_A; }
    }
    __Pin { __Name = bad_16_constraint_q4_v6_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ4V6GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot13.VI_13_B; __SlotChannel[2] = Slot43.VI_13_B; }
    }
    __Pin { __Name = bad_16_constraint_q4_v8_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ4V8GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot15.VI_1_A; __SlotChannel[2] = Slot45.VI_1_A; }
    }
    __Pin { __Name = bad_16_constraint_q4_v8_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ4V8GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot15.VI_1_B; __SlotChannel[2] = Slot45.VI_1_B; }
    }
    __Pin { __Name = bad_16_constraint_q4_v12_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ4V12GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot15.VI_5_A; __SlotChannel[2] = Slot45.VI_5_A; }
    }
    __Pin { __Name = bad_16_constraint_q4_v12_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ4V12GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot15.VI_5_B; __SlotChannel[2] = Slot45.VI_5_B; }
    }
    __Pin { __Name = bad_16_constraint_q4_v30_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ4V30GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot15.VI_9_A; __SlotChannel[2] = Slot45.VI_9_A; }
    }
    __Pin { __Name = bad_16_constraint_q4_v30_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ4V30GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot15.VI_9_B; __SlotChannel[2] = Slot45.VI_9_B; }
    }
    __Pin { __Name = bad_16_constraint_q4_v100_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ4V100GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot15.VI_13_A; __SlotChannel[2] = Slot45.VI_13_A; }
    }
    __Pin { __Name = bad_16_constraint_q4_v100_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ4V100GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot15.VI_13_B; __SlotChannel[2] = Slot45.VI_13_B; }
    }
    __Pin { __Name = good_16_cload_constraint_min_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = GoodMinConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot17.VI_1_A; __SlotChannel[2] = Slot47.VI_1_A; }
    }
    __Pin { __Name = good_16_cload_constraint_min_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = GoodMinConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot17.VI_1_B; __SlotChannel[2] = Slot47.VI_1_B; }
    }
    __Pin { __Name = bad_16_cload_constraint_min_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadMinConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot17.VI_2_A; __SlotChannel[2] = Slot47.VI_2_A; }
    }
    __Pin { __Name = bad_16_cload_constraint_min_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadMinConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot17.VI_2_B; __SlotChannel[2] = Slot47.VI_2_B; }
    }
    __Pin { __Name = good_16_cload_constraint_max_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = GoodMaxConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot17.VI_3_A; __SlotChannel[2] = Slot47.VI_3_A; }
    }
    __Pin { __Name = good_16_cload_constraint_max_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = GoodMaxConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot17.VI_3_B; __SlotChannel[2] = Slot47.VI_3_B; }
    }
    __Pin { __Name = good_16_cload_constraint_higher_HW_max_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = GoodHigherHWMaxConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot17.VI_4_A; __SlotChannel[2] = Slot47.VI_4_A; }
    }
    __Pin { __Name = good_16_cload_constraint_higher_HW_max_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = GoodHigherHWMaxConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot17.VI_4_B; __SlotChannel[2] = Slot47.VI_4_B; }
    }
    __Pin { __Name = good_16_cload_constraint_minmax_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = GoodMinMaxConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot17.VI_5_A; __SlotChannel[2] = Slot47.VI_5_A; }
    }
    __Pin { __Name = good_16_cload_constraint_minmax_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = GoodMinMaxConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot17.VI_5_B; __SlotChannel[2] = Slot47.VI_5_B; }
    }
    __Pin { __Name = good_16_cload_constraint_minEqualmax_0F_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = GoodMinEqualMax0FConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot17.VI_6_A; __SlotChannel[2] = Slot47.VI_6_A; }
    }
    __Pin { __Name = good_16_cload_constraint_minEqualmax_0F_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = GoodMinEqualMax0FConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot17.VI_6_B; __SlotChannel[2] = Slot47.VI_6_B; }
    }
    __Pin { __Name = good_16_cload_constraint_minEqualmax_5uF_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = GoodMinEqualMax5uFConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot17.VI_7_A; __SlotChannel[2] = Slot47.VI_7_A; }
    }
    __Pin { __Name = good_16_cload_constraint_minEqualmax_5uF_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = GoodMinEqualMax5uFConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot17.VI_7_B; __SlotChannel[2] = Slot47.VI_7_B; }
    }
    __Pin { __Name = bad_16_cload_constraint_bad_min_higher_HW_max_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadMinHigherHWMaxConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot17.VI_8_A; __SlotChannel[2] = Slot47.VI_8_A; }
    }
    __Pin { __Name = bad_16_cload_constraint_bad_min_higher_HW_max_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadMinHigherHWMaxConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot17.VI_8_B; __SlotChannel[2] = Slot47.VI_8_B; }
    }
    __Pin { __Name = good_16_cload_constraint_good_min_higher_HW_max_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = GoodMinHigherHWMaxConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot17.VI_9_A; __SlotChannel[2] = Slot47.VI_9_A; }
    }
    __Pin { __Name = good_16_cload_constraint_good_min_higher_HW_max_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = GoodMinHigherHWMaxConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot17.VI_9_B; __SlotChannel[2] = Slot47.VI_9_B; }
    }
    __Pin { __Name = bad_16_cload_constraint_minCrossmax_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadMinCrossMaxConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot17.VI_10_A; __SlotChannel[2] = Slot47.VI_10_A; }
    }
    __Pin { __Name = bad_16_cload_constraint_minCrossmax_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadMinCrossMaxConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot17.VI_10_B; __SlotChannel[2] = Slot47.VI_10_B; }
    }

    __Pin { __Name = bad_32_max_v_constraint_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadMaxVoltageConstraintVIGangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_1_A; __SlotChannel[2] = Slot34.VI_1_A; }
    }
    __Pin { __Name = bad_32_max_v_constraint_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadMaxVoltageConstraintVIGangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_1_B; __SlotChannel[2] = Slot34.VI_1_B; }
    }
    __Pin { __Name = bad_32_min_v_constraint_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadMinVoltageConstraintVIGangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_5_A; __SlotChannel[2] = Slot34.VI_5_A; }
    }
    __Pin { __Name = bad_32_min_v_constraint_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadMinVoltageConstraintVIGangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_5_B; __SlotChannel[2] = Slot34.VI_5_B; }
    }
    __Pin { __Name = bad_32_max_i_constraint_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadMaxCurrentConstraintVIGangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_9_A; __SlotChannel[2] = Slot34.VI_9_A; }
    }
    __Pin { __Name = bad_32_max_i_constraint_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadMaxCurrentConstraintVIGangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_9_B; __SlotChannel[2] = Slot34.VI_9_B; }
    }
    __Pin { __Name = bad_32_min_i_constraint_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadMinCurrentConstraintVIGangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_13_A; __SlotChannel[2] = Slot34.VI_13_A; }
    }
    __Pin { __Name = bad_32_min_i_constraint_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadMinCurrentConstraintVIGangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_13_B; __SlotChannel[2] = Slot34.VI_13_B; }
    }
    __Pin { __Name = bad_32_constraint_q1_v3_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ1V3GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_17_A; __SlotChannel[2] = Slot34.VI_17_A; }
    }
    __Pin { __Name = bad_32_constraint_q1_v3_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ1V3GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_17_B; __SlotChannel[2] = Slot34.VI_17_B; }
    }
    __Pin { __Name = bad_32_constraint_q1_v6_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ1V6GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_21_A; __SlotChannel[2] = Slot34.VI_21_A; }
    }
    __Pin { __Name = bad_32_constraint_q1_v6_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ1V6GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_21_B; __SlotChannel[2] = Slot34.VI_21_B; }
    }
    __Pin { __Name = bad_32_constraint_q1_v8_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ1V8GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_25_A; __SlotChannel[2] = Slot34.VI_25_A; }
    }
    __Pin { __Name = bad_32_constraint_q1_v8_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ1V8GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_25_B; __SlotChannel[2] = Slot34.VI_25_B; }
    }
    __Pin { __Name = bad_32_constraint_q1_v12_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ1V12GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_29_A; __SlotChannel[2] = Slot34.VI_29_A; }
    }
    __Pin { __Name = bad_32_constraint_q1_v12_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ1V12GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_29_B; __SlotChannel[2] = Slot34.VI_29_B; }
    }
    __Pin { __Name = bad_32_constraint_q1_v30_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ1V30GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_1_A; __SlotChannel[2] = Slot36.VI_1_A; }
    }
    __Pin { __Name = bad_32_constraint_q1_v30_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ1V30GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_1_B; __SlotChannel[2] = Slot36.VI_1_B; }
    }
    __Pin { __Name = bad_32_constraint_q1_v100_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ1V100GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_5_A; __SlotChannel[2] = Slot36.VI_5_A; }
    }
    __Pin { __Name = bad_32_constraint_q1_v100_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ1V100GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_5_B; __SlotChannel[2] = Slot36.VI_5_B; }
    }
    __Pin { __Name = bad_32_constraint_q2_v3_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ2V3GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_9_A; __SlotChannel[2] = Slot36.VI_9_A; }
    }
    __Pin { __Name = bad_32_constraint_q2_v3_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ2V3GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_9_B; __SlotChannel[2] = Slot36.VI_9_B; }
    }
    __Pin { __Name = bad_32_constraint_q2_v6_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ2V6GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_13_A; __SlotChannel[2] = Slot36.VI_13_A; }
    }
    __Pin { __Name = bad_32_constraint_q2_v6_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ2V6GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_13_B; __SlotChannel[2] = Slot36.VI_13_B; }
    }
    __Pin { __Name = bad_32_constraint_q2_v8_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ2V8GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_17_A; __SlotChannel[2] = Slot36.VI_17_A; }
    }
    __Pin { __Name = bad_32_constraint_q2_v8_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ2V8GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_17_B; __SlotChannel[2] = Slot36.VI_17_B; }
    }
    __Pin { __Name = bad_32_constraint_q2_v12_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ2V12GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_21_A; __SlotChannel[2] = Slot36.VI_21_A; }
    }
    __Pin { __Name = bad_32_constraint_q2_v12_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ2V12GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_21_B; __SlotChannel[2] = Slot36.VI_21_B; }
    }
    __Pin { __Name = bad_32_constraint_q2_v30_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ2V30GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_25_A; __SlotChannel[2] = Slot36.VI_25_A; }
    }
    __Pin { __Name = bad_32_constraint_q2_v30_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ2V30GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_25_B; __SlotChannel[2] = Slot36.VI_25_B; }
    }
    __Pin { __Name = bad_32_constraint_q2_v45_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ2V45GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_29_A; __SlotChannel[2] = Slot36.VI_29_A; }
    }
    __Pin { __Name = bad_32_constraint_q2_v45_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ2V45GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_29_B; __SlotChannel[2] = Slot36.VI_29_B; }
    }
    __Pin { __Name = bad_32_constraint_q3_v3_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ3V3GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot8.VI_1_A; __SlotChannel[2] = Slot38.VI_1_A; }
    }
    __Pin { __Name = bad_32_constraint_q3_v3_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ3V3GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot8.VI_1_B; __SlotChannel[2] = Slot38.VI_1_B; }
    }
    __Pin { __Name = bad_32_constraint_q3_v6_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ3V6GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot8.VI_5_A; __SlotChannel[2] = Slot38.VI_5_A; }
    }
    __Pin { __Name = bad_32_constraint_q3_v6_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ3V6GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot8.VI_5_B; __SlotChannel[2] = Slot38.VI_5_B; }
    }
    __Pin { __Name = bad_32_constraint_q3_v8_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ3V8GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot8.VI_9_A; __SlotChannel[2] = Slot38.VI_9_A; }
    }
    __Pin { __Name = bad_32_constraint_q3_v8_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ3V8GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot8.VI_9_B; __SlotChannel[2] = Slot38.VI_9_B; }
    }
    __Pin { __Name = bad_32_constraint_q3_v12_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ3V12GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot8.VI_13_A; __SlotChannel[2] = Slot38.VI_13_A; }
    }
    __Pin { __Name = bad_32_constraint_q3_v12_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ3V12GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot8.VI_13_B; __SlotChannel[2] = Slot38.VI_13_B; }
    }
    __Pin { __Name = bad_32_constraint_q3_v30_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ3V30GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot8.VI_17_A; __SlotChannel[2] = Slot38.VI_17_A; }
    }
    __Pin { __Name = bad_32_constraint_q3_v30_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ3V30GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot8.VI_17_B; __SlotChannel[2] = Slot38.VI_17_B; }
    }
    __Pin { __Name = bad_32_constraint_q3_v45_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ3V45GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot8.VI_21_A; __SlotChannel[2] = Slot38.VI_21_A; }
    }
    __Pin { __Name = bad_32_constraint_q3_v45_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ3V45GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot8.VI_21_B; __SlotChannel[2] = Slot38.VI_21_B; }
    }
    __Pin { __Name = bad_32_constraint_q4_v3_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ4V3GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot8.VI_25_A; __SlotChannel[2] = Slot38.VI_25_A; }
    }
    __Pin { __Name = bad_32_constraint_q4_v3_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ4V3GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot8.VI_25_B; __SlotChannel[2] = Slot38.VI_25_B; }
    }
    __Pin { __Name = bad_32_constraint_q4_v6_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ4V6GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot8.VI_29_A; __SlotChannel[2] = Slot38.VI_29_A; }
    }
    __Pin { __Name = bad_32_constraint_q4_v6_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ4V6GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot8.VI_29_B; __SlotChannel[2] = Slot38.VI_29_B; }
    }
    __Pin { __Name = bad_32_constraint_q4_v8_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ4V8GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot10.VI_1_A; __SlotChannel[2] = Slot40.VI_1_A; }
    }
    __Pin { __Name = bad_32_constraint_q4_v8_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ4V8GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot10.VI_1_B; __SlotChannel[2] = Slot40.VI_1_B; }
    }
    __Pin { __Name = bad_32_constraint_q4_v12_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ4V12GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot10.VI_5_A; __SlotChannel[2] = Slot40.VI_5_A; }
    }
    __Pin { __Name = bad_32_constraint_q4_v12_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ4V12GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot10.VI_5_B; __SlotChannel[2] = Slot40.VI_5_B; }
    }
    __Pin { __Name = bad_32_constraint_q4_v30_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ4V30GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot10.VI_9_A; __SlotChannel[2] = Slot40.VI_9_A; }
    }
    __Pin { __Name = bad_32_constraint_q4_v30_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ4V30GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot10.VI_9_B; __SlotChannel[2] = Slot40.VI_9_B; }
    }
    __Pin { __Name = bad_32_constraint_q4_v100_ganged_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ4V100GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot10.VI_13_A; __SlotChannel[2] = Slot40.VI_13_A; }
    }
    __Pin { __Name = bad_32_constraint_q4_v100_ganged_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadConstraintVIQ4V100GangPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot10.VI_13_B; __SlotChannel[2] = Slot40.VI_13_B; }
    }
    __Pin { __Name = good_32_cload_constraint_min_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = GoodMinConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot12.VI_1_A; __SlotChannel[2] = Slot42.VI_1_A; }
    }
    __Pin { __Name = good_32_cload_constraint_min_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = GoodMinConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot12.VI_1_B; __SlotChannel[2] = Slot42.VI_1_B; }
    }
    __Pin { __Name = bad_32_cload_constraint_min_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadMinConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot12.VI_2_A; __SlotChannel[2] = Slot42.VI_2_A; }
    }
    __Pin { __Name = bad_32_cload_constraint_min_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadMinConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot12.VI_2_B; __SlotChannel[2] = Slot42.VI_2_B; }
    }
    __Pin { __Name = good_32_cload_constraint_max_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = GoodMaxConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot12.VI_3_A; __SlotChannel[2] = Slot42.VI_3_A; }
    }
    __Pin { __Name = good_32_cload_constraint_max_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = GoodMaxConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot12.VI_3_B; __SlotChannel[2] = Slot42.VI_3_B; }
    }
    __Pin { __Name = good_32_cload_constraint_higher_hw_max_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = GoodHigherHWMaxConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot12.VI_4_A; __SlotChannel[2] = Slot42.VI_4_A; }
    }
    __Pin { __Name = good_32_cload_constraint_higher_hw_max_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = GoodHigherHWMaxConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot12.VI_4_B; __SlotChannel[2] = Slot42.VI_4_B; }
    }
    __Pin { __Name = good_32_cload_constraint_minmax_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = GoodMinMaxConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot12.VI_5_A; __SlotChannel[2] = Slot42.VI_5_A; }
    }
    __Pin { __Name = good_32_cload_constraint_minmax_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = GoodMinMaxConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot12.VI_5_B; __SlotChannel[2] = Slot42.VI_5_B; }
    }
    __Pin { __Name = good_32_cload_constraint_minEqualmax_0F_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = GoodMinEqualMax0FConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot12.VI_6_A; __SlotChannel[2] = Slot42.VI_6_A; }
    }
    __Pin { __Name = good_32_cload_constraint_minEqualmax_0F_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = GoodMinEqualMax0FConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot12.VI_6_B; __SlotChannel[2] = Slot42.VI_6_B; }
    }
    __Pin { __Name = good_32_cload_constraint_minEqualmax_5uF_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = GoodMinEqualMax5uFConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot12.VI_7_A; __SlotChannel[2] = Slot42.VI_7_A; }
    }
    __Pin { __Name = good_32_cload_constraint_minEqualmax_5uF_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = GoodMinEqualMax5uFConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot12.VI_7_B; __SlotChannel[2] = Slot42.VI_7_B; }
    }
    __Pin { __Name = bad_32_cload_constraint_bad_min_higher_HW_max_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadMinHigherHWMaxConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot12.VI_8_A; __SlotChannel[2] = Slot42.VI_8_A; }
    }
    __Pin { __Name = bad_32_cload_constraint_bad_min_higher_HW_max_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadMinHigherHWMaxConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot12.VI_8_B; __SlotChannel[2] = Slot42.VI_8_B; }
    }
    __Pin { __Name = good_32_cload_constraint_good_min_higher_HW_max_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = GoodMinHigherHWMaxConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot12.VI_9_A; __SlotChannel[2] = Slot42.VI_9_A; }
    }
    __Pin { __Name = good_32_cload_constraint_good_min_higher_HW_max_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = GoodMinHigherHWMaxConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot12.VI_9_B; __SlotChannel[2] = Slot42.VI_9_B; }
    }
    __Pin { __Name = bad_32_cload_constraint_minCrossmax_pin_A; __XCoord = (480,0); __Shape = 16; __PinType = BadMinCrossMaxConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot12.VI_10_A; __SlotChannel[2] = Slot42.VI_10_A; }
    }
    __Pin { __Name = bad_32_cload_constraint_minCrossmax_pin_B; __XCoord = (480,0); __Shape = 16; __PinType = BadMinCrossMaxConstraintCloadPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot12.VI_10_B; __SlotChannel[2] = Slot42.VI_10_B; }
    }
    __MaxSite = 2;
}

__AdapterBoard AdapterBoard_vi100 {
    __Pin { __Name = trigpin; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
        __Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
    }
    __Pin { __Name = vi100_16_pin1_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_1_A; __SlotChannel[2] = Slot33.VI_1_A; }
    }
    __Pin { __Name = vi100_16_pin2_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_2_A; __SlotChannel[2] = Slot33.VI_2_A; }
    }
    __Pin { __Name = vi100_16_pin3_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_3_A; __SlotChannel[2] = Slot33.VI_3_A; }
    }
    __Pin { __Name = vi100_16_pin4_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_4_A; __SlotChannel[2] = Slot33.VI_4_A; }
    }
    __Pin { __Name = vi100_16_pin5_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_5_A; __SlotChannel[2] = Slot33.VI_5_A; }
    }
    __Pin { __Name = vi100_16_pin6_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_6_A; __SlotChannel[2] = Slot33.VI_6_A; }
    }
    __Pin { __Name = vi100_16_pin7_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_7_A; __SlotChannel[2] = Slot33.VI_7_A; }
    }
    __Pin { __Name = vi100_16_pin8_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_8_A; __SlotChannel[2] = Slot33.VI_8_A; }
    }
    __Pin { __Name = vi100_16_pin9_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_9_A; __SlotChannel[2] = Slot33.VI_9_A; }
    }
    __Pin { __Name = vi100_16_pin10_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_10_A; __SlotChannel[2] = Slot33.VI_10_A; }
    }
    __Pin { __Name = vi100_16_pin11_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_11_A; __SlotChannel[2] = Slot33.VI_11_A; }
    }
    __Pin { __Name = vi100_16_pin12_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_12_A; __SlotChannel[2] = Slot33.VI_12_A; }
    }
    __Pin { __Name = vi100_16_pin13_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_13_A; __SlotChannel[2] = Slot33.VI_13_A; }
    }
    __Pin { __Name = vi100_16_pin14_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_14_A; __SlotChannel[2] = Slot33.VI_14_A; }
    }
    __Pin { __Name = vi100_16_pin15_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_15_A; __SlotChannel[2] = Slot33.VI_15_A; }
    }
    __Pin { __Name = vi100_16_pin16_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_16_A; __SlotChannel[2] = Slot33.VI_16_A; }
    }
    __Pin { __Name = vi100_16_pin1_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_1_B; __SlotChannel[2] = Slot33.VI_1_B; }
    }
    __Pin { __Name = vi100_16_pin2_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_2_B; __SlotChannel[2] = Slot33.VI_2_B; }
    }
    __Pin { __Name = vi100_16_pin3_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_3_B; __SlotChannel[2] = Slot33.VI_3_B; }
    }
    __Pin { __Name = vi100_16_pin4_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_4_B; __SlotChannel[2] = Slot33.VI_4_B; }
    }
    __Pin { __Name = vi100_16_pin5_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_5_B; __SlotChannel[2] = Slot33.VI_5_B; }
    }
    __Pin { __Name = vi100_16_pin6_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_6_B; __SlotChannel[2] = Slot33.VI_6_B; }
    }
    __Pin { __Name = vi100_16_pin7_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_7_B; __SlotChannel[2] = Slot33.VI_7_B; }
    }
    __Pin { __Name = vi100_16_pin8_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_8_B; __SlotChannel[2] = Slot33.VI_8_B; }
    }
    __Pin { __Name = vi100_16_pin9_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_9_B; __SlotChannel[2] = Slot33.VI_9_B; }
    }
    __Pin { __Name = vi100_16_pin10_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_10_B; __SlotChannel[2] = Slot33.VI_10_B; }
    }
    __Pin { __Name = vi100_16_pin11_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_11_B; __SlotChannel[2] = Slot33.VI_11_B; }
    }
    __Pin { __Name = vi100_16_pin12_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_12_B; __SlotChannel[2] = Slot33.VI_12_B; }
    }
    __Pin { __Name = vi100_16_pin13_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_13_B; __SlotChannel[2] = Slot33.VI_13_B; }
    }
    __Pin { __Name = vi100_16_pin14_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_14_B; __SlotChannel[2] = Slot33.VI_14_B; }
    }
    __Pin { __Name = vi100_16_pin15_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_15_B; __SlotChannel[2] = Slot33.VI_15_B; }
    }
    __Pin { __Name = vi100_16_pin16_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_16_B; __SlotChannel[2] = Slot33.VI_16_B; }
    }
    __Pin { __Name = vi100_32_pin1_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_1_A; __SlotChannel[2] = Slot34.VI_1_A; }
    }
    __Pin { __Name = vi100_32_pin2_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_2_A; __SlotChannel[2] = Slot34.VI_2_A; }
    }
    __Pin { __Name = vi100_32_pin3_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_3_A; __SlotChannel[2] = Slot34.VI_3_A; }
    }
    __Pin { __Name = vi100_32_pin4_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_4_A; __SlotChannel[2] = Slot34.VI_4_A; }
    }
    __Pin { __Name = vi100_32_pin5_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_5_A; __SlotChannel[2] = Slot34.VI_5_A; }
    }
    __Pin { __Name = vi100_32_pin6_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_6_A; __SlotChannel[2] = Slot34.VI_6_A; }
    }
    __Pin { __Name = vi100_32_pin7_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_7_A; __SlotChannel[2] = Slot34.VI_7_A; }
    }
    __Pin { __Name = vi100_32_pin8_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_8_A; __SlotChannel[2] = Slot34.VI_8_A; }
    }
    __Pin { __Name = vi100_32_pin9_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_9_A; __SlotChannel[2] = Slot34.VI_9_A; }
    }
    __Pin { __Name = vi100_32_pin10_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_10_A; __SlotChannel[2] = Slot34.VI_10_A; }
    }
    __Pin { __Name = vi100_32_pin11_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_11_A; __SlotChannel[2] = Slot34.VI_11_A; }
    }
    __Pin { __Name = vi100_32_pin12_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_12_A; __SlotChannel[2] = Slot34.VI_12_A; }
    }
    __Pin { __Name = vi100_32_pin13_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_13_A; __SlotChannel[2] = Slot34.VI_13_A; }
    }
    __Pin { __Name = vi100_32_pin14_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_14_A; __SlotChannel[2] = Slot34.VI_14_A; }
    }
    __Pin { __Name = vi100_32_pin15_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_15_A; __SlotChannel[2] = Slot34.VI_15_A; }
    }
    __Pin { __Name = vi100_32_pin16_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_16_A; __SlotChannel[2] = Slot34.VI_16_A; }
    }
    __Pin { __Name = vi100_32_pin17_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_17_A; __SlotChannel[2] = Slot34.VI_17_A; }
    }
    __Pin { __Name = vi100_32_pin18_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_18_A; __SlotChannel[2] = Slot34.VI_18_A; }
    }
    __Pin { __Name = vi100_32_pin19_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_19_A; __SlotChannel[2] = Slot34.VI_19_A; }
    }
    __Pin { __Name = vi100_32_pin20_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_20_A; __SlotChannel[2] = Slot34.VI_20_A; }
    }
    __Pin { __Name = vi100_32_pin21_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_21_A; __SlotChannel[2] = Slot34.VI_21_A; }
    }
    __Pin { __Name = vi100_32_pin22_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_22_A; __SlotChannel[2] = Slot34.VI_22_A; }
    }
    __Pin { __Name = vi100_32_pin23_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_23_A; __SlotChannel[2] = Slot34.VI_23_A; }
    }
    __Pin { __Name = vi100_32_pin24_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_24_A; __SlotChannel[2] = Slot34.VI_24_A; }
    }
    __Pin { __Name = vi100_32_pin25_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_25_A; __SlotChannel[2] = Slot34.VI_25_A; }
    }
    __Pin { __Name = vi100_32_pin26_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_26_A; __SlotChannel[2] = Slot34.VI_26_A; }
    }
    __Pin { __Name = vi100_32_pin27_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_27_A; __SlotChannel[2] = Slot34.VI_27_A; }
    }
    __Pin { __Name = vi100_32_pin28_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_28_A; __SlotChannel[2] = Slot34.VI_28_A; }
    }
    __Pin { __Name = vi100_32_pin29_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_29_A; __SlotChannel[2] = Slot34.VI_29_A; }
    }
    __Pin { __Name = vi100_32_pin30_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_30_A; __SlotChannel[2] = Slot34.VI_30_A; }
    }
    __Pin { __Name = vi100_32_pin31_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_31_A; __SlotChannel[2] = Slot34.VI_31_A; }
    }
    __Pin { __Name = vi100_32_pin32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_32_A; __SlotChannel[2] = Slot34.VI_32_A; }
    }
    __Pin { __Name = vi100_32_pin1_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_1_B; __SlotChannel[2] = Slot34.VI_1_B; }
    }
    __Pin { __Name = vi100_32_pin2_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_2_B; __SlotChannel[2] = Slot34.VI_2_B; }
    }
    __Pin { __Name = vi100_32_pin3_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_3_B; __SlotChannel[2] = Slot34.VI_3_B; }
    }
    __Pin { __Name = vi100_32_pin4_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_4_B; __SlotChannel[2] = Slot34.VI_4_B; }
    }
    __Pin { __Name = vi100_32_pin5_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_5_B; __SlotChannel[2] = Slot34.VI_5_B; }
    }
    __Pin { __Name = vi100_32_pin6_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_6_B; __SlotChannel[2] = Slot34.VI_6_B; }
    }
    __Pin { __Name = vi100_32_pin7_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_7_B; __SlotChannel[2] = Slot34.VI_7_B; }
    }
    __Pin { __Name = vi100_32_pin8_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_8_B; __SlotChannel[2] = Slot34.VI_8_B; }
    }
    __Pin { __Name = vi100_32_pin9_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_9_B; __SlotChannel[2] = Slot34.VI_9_B; }
    }
    __Pin { __Name = vi100_32_pin10_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_10_B; __SlotChannel[2] = Slot34.VI_10_B; }
    }
    __Pin { __Name = vi100_32_pin11_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_11_B; __SlotChannel[2] = Slot34.VI_11_B; }
    }
    __Pin { __Name = vi100_32_pin12_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_12_B; __SlotChannel[2] = Slot34.VI_12_B; }
    }
    __Pin { __Name = vi100_32_pin13_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_13_B; __SlotChannel[2] = Slot34.VI_13_B; }
    }
    __Pin { __Name = vi100_32_pin14_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_14_B; __SlotChannel[2] = Slot34.VI_14_B; }
    }
    __Pin { __Name = vi100_32_pin15_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_15_B; __SlotChannel[2] = Slot34.VI_15_B; }
    }
    __Pin { __Name = vi100_32_pin16_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_16_B; __SlotChannel[2] = Slot34.VI_16_B; }
    }
    __Pin { __Name = vi100_32_pin17_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_17_B; __SlotChannel[2] = Slot34.VI_17_B; }
    }
    __Pin { __Name = vi100_32_pin18_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_18_B; __SlotChannel[2] = Slot34.VI_18_B; }
    }
    __Pin { __Name = vi100_32_pin19_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_19_B; __SlotChannel[2] = Slot34.VI_19_B; }
    }
    __Pin { __Name = vi100_32_pin20_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_20_B; __SlotChannel[2] = Slot34.VI_20_B; }
    }
    __Pin { __Name = vi100_32_pin21_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_21_B; __SlotChannel[2] = Slot34.VI_21_B; }
    }
    __Pin { __Name = vi100_32_pin22_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_22_B; __SlotChannel[2] = Slot34.VI_22_B; }
    }
    __Pin { __Name = vi100_32_pin23_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_23_B; __SlotChannel[2] = Slot34.VI_23_B; }
    }
    __Pin { __Name = vi100_32_pin24_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_24_B; __SlotChannel[2] = Slot34.VI_24_B; }
    }
    __Pin { __Name = vi100_32_pin25_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_25_B; __SlotChannel[2] = Slot34.VI_25_B; }
    }
    __Pin { __Name = vi100_32_pin26_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_26_B; __SlotChannel[2] = Slot34.VI_26_B; }
    }
    __Pin { __Name = vi100_32_pin27_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_27_B; __SlotChannel[2] = Slot34.VI_27_B; }
    }
    __Pin { __Name = vi100_32_pin28_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_28_B; __SlotChannel[2] = Slot34.VI_28_B; }
    }
    __Pin { __Name = vi100_32_pin29_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_29_B; __SlotChannel[2] = Slot34.VI_29_B; }
    }
    __Pin { __Name = vi100_32_pin30_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_30_B; __SlotChannel[2] = Slot34.VI_30_B; }
    }
    __Pin { __Name = vi100_32_pin31_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_31_B; __SlotChannel[2] = Slot34.VI_31_B; }
    }
    __Pin { __Name = vi100_32_pin32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_32_B; __SlotChannel[2] = Slot34.VI_32_B; }
    }

    __Pin { __Name = gangable_16_pin1_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_1_A; __SlotChannel[2] = Slot35.VI_1_A; }
    }
    __Pin { __Name = gangable_16_pin2_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_2_A; __SlotChannel[2] = Slot35.VI_2_A; }
    }
    __Pin { __Name = gangable_16_pin3_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_3_A; __SlotChannel[2] = Slot35.VI_3_A; }
    }
    __Pin { __Name = gangable_16_pin4_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_4_A; __SlotChannel[2] = Slot35.VI_4_A; }
    }
    __Pin { __Name = gangable_32_pin1_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_1_A; __SlotChannel[2] = Slot36.VI_1_A; }
    }
    __Pin { __Name = gangable_32_pin2_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_2_A; __SlotChannel[2] = Slot36.VI_2_A; }
    }
    __Pin { __Name = gangable_32_pin3_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_3_A; __SlotChannel[2] = Slot36.VI_3_A; }
    }
    __Pin { __Name = gangable_32_pin4_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_4_A; __SlotChannel[2] = Slot36.VI_4_A; }
    }
    __Pin { __Name = gangable_32_pin5_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_5_A; __SlotChannel[2] = Slot36.VI_5_A; }
    }
    __Pin { __Name = gangable_32_pin6_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_6_A; __SlotChannel[2] = Slot36.VI_6_A; }
    }
    __Pin { __Name = gangable_32_pin7_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_7_A; __SlotChannel[2] = Slot36.VI_7_A; }
    }
    __Pin { __Name = gangable_32_pin8_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_8_A; __SlotChannel[2] = Slot36.VI_8_A; }
    }

    __Pin { __Name = gangable_16_pin1_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_1_B; __SlotChannel[2] = Slot35.VI_1_B; }
    }
    __Pin { __Name = gangable_16_pin2_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_2_B; __SlotChannel[2] = Slot35.VI_2_B; }
    }
    __Pin { __Name = gangable_16_pin3_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_3_B; __SlotChannel[2] = Slot35.VI_3_B; }
    }
    __Pin { __Name = gangable_16_pin4_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_4_B; __SlotChannel[2] = Slot35.VI_4_B; }
    }
    __Pin { __Name = gangable_32_pin1_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_1_B; __SlotChannel[2] = Slot36.VI_1_B; }
    }
    __Pin { __Name = gangable_32_pin2_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_2_B; __SlotChannel[2] = Slot36.VI_2_B; }
    }
    __Pin { __Name = gangable_32_pin3_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_3_B; __SlotChannel[2] = Slot36.VI_3_B; }
    }
    __Pin { __Name = gangable_32_pin4_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_4_B; __SlotChannel[2] = Slot36.VI_4_B; }
    }
    __Pin { __Name = gangable_32_pin5_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_5_B; __SlotChannel[2] = Slot36.VI_5_B; }
    }
    __Pin { __Name = gangable_32_pin6_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_6_B; __SlotChannel[2] = Slot36.VI_6_B; }
    }
    __Pin { __Name = gangable_32_pin7_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_7_B; __SlotChannel[2] = Slot36.VI_7_B; }
    }
    __Pin { __Name = gangable_32_pin8_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_8_B; __SlotChannel[2] = Slot36.VI_8_B; }
    }

    __Pin { __Name = ch34ganged_ch1_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_9_A; __SlotChannel[2] = Slot36.VI_9_A; }
    }
    __Pin { __Name = ch34ganged_ch2_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_10_A; __SlotChannel[2] = Slot36.VI_10_A; }
    }
    __Pin { __Name = gang2_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang2PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_11_A; __SlotChannel[2] = Slot36.VI_11_A; }
    }
    __Pin { __Name = gang3_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang3PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_13_A; __SlotChannel[2] = Slot36.VI_13_A; }
    }
    __Pin { __Name = ch124ganged_ch3_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGangablePinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_15_A; __SlotChannel[2] = Slot36.VI_15_A; }
    }
    __Pin { __Name = gang4_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang3PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_17_A; __SlotChannel[2] = Slot36.VI_17_A; }
    }

    __Pin { __Name = constrainted20V80mA_1_A; __XCoord = (480,0); __Shape = 16; __PinType = VI20V80mAPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot8.VI_1_A; __SlotChannel[2] = Slot38.VI_1_A; }
    }
    __Pin { __Name = constrainted20V80mA_2_B; __XCoord = (480,0); __Shape = 16; __PinType = VI20V80mAPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot8.VI_2_B; __SlotChannel[2] = Slot38.VI_2_B; }
    }
    __Pin { __Name = constrainted20V80mA_3_A; __XCoord = (480,0); __Shape = 16; __PinType = VI20V80mAPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot8.VI_3_A; __SlotChannel[2] = Slot38.VI_3_A; }
    }
    __Pin { __Name = constrainted20V80mA_4_B; __XCoord = (480,0); __Shape = 16; __PinType = VI20V80mAPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot8.VI_4_B; __SlotChannel[2] = Slot38.VI_4_B; }
    }

    __Pin { __Name = constrainted20V750mA_5_A; __XCoord = (480,0); __Shape = 16; __PinType = VI20V750mAPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot8.VI_5_A; __SlotChannel[2] = Slot38.VI_5_A; }
    }
    __Pin { __Name = constrainted20V750mA_7_B; __XCoord = (480,0); __Shape = 16; __PinType = VI20V750mAPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot8.VI_7_B; __SlotChannel[2] = Slot38.VI_7_B; }
    }

    __Pin { __Name = constrainted_15V1300mA_9_A; __XCoord = (480,0); __Shape = 16; __PinType = VI_15V1300mAPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot8.VI_9_A; __SlotChannel[2] = Slot38.VI_9_A; }
    }
    __Pin { __Name = constrainted_15V1300mA_13_B; __XCoord = (480,0); __Shape = 16; __PinType = VI_15V1300mAPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot8.VI_13_B; __SlotChannel[2] = Slot38.VI_13_B; }
    }

    __Pin { __Name = constrainted10V_15V1600mA_1200mA_17_A; __XCoord = (480,0); __Shape = 16; __PinType = VI10V_15V1600mA_1200mAPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot8.VI_17_A; __SlotChannel[2] = Slot38.VI_17_A; }
    }
    __Pin { __Name = constrainted10V_15V1600mA_1200mA_21_B; __XCoord = (480,0); __Shape = 16; __PinType = VI10V_15V1600mA_1200mAPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot8.VI_21_B; __SlotChannel[2] = Slot38.VI_21_B; }
    }
    

    __Pin { __Name = site_serialization_pin1_AB; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot17.VI_1_A; __SlotChannel[2] = Slot47.VI_1_B; }
    }
    __Pin { __Name = site_serialization_pin2_4_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot17.VI_2_A; __SlotChannel[2] = Slot47.VI_4_A; }
    }
    __Pin { __Name = site_serialization_pin4_2_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot17.VI_4_B; __SlotChannel[2] = Slot47.VI_2_B; }
    }
    __MaxSite = 2;
}

__AdapterBoard AdapterBoard_vi100_MixedGanging {
    __Pin { __Name = trigpin; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
        __Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
    }
    __Pin { __Name = gang2114_pin1_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang2PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_1_A; __SlotChannel[2] = Slot33.VI_1_A; }
    }
    __Pin { __Name = gang2114_pin1_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang2PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_1_B; __SlotChannel[2] = Slot33.VI_1_B; }
    }
    __Pin { __Name = gang2114_pin3_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_3_A; __SlotChannel[2] = Slot33.VI_3_A; }
    }
    __Pin { __Name = gang2114_pin3_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_3_B; __SlotChannel[2] = Slot33.VI_3_B; }
    }
    __Pin { __Name = gang2114_pin4_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_4_A; __SlotChannel[2] = Slot33.VI_4_A; }
    }
    __Pin { __Name = gang2114_pin4_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_4_B; __SlotChannel[2] = Slot33.VI_4_B; }
    }
    __Pin { __Name = gang2114_pin5_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_5_A; __SlotChannel[2] = Slot33.VI_5_A; }
    }
    __Pin { __Name = gang2114_pin5_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_5_B; __SlotChannel[2] = Slot33.VI_5_B; }
    }
    __Pin { __Name = gang31211_pin1_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang3PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_1_A; __SlotChannel[2] = Slot35.VI_1_A; }
    }
    __Pin { __Name = gang31211_pin1_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang3PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_1_B; __SlotChannel[2] = Slot35.VI_1_B; }
    }
    __Pin { __Name = gang31211_pin3_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_3_A; __SlotChannel[2] = Slot35.VI_3_A; }
    }
    __Pin { __Name = gang31211_pin3_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_3_B; __SlotChannel[2] = Slot35.VI_3_B; }
    }
    __Pin { __Name = gang31211_pin5_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang2PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_5_A; __SlotChannel[2] = Slot35.VI_5_A; }
    }
    __Pin { __Name = gang31211_pin5_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang2PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_5_B; __SlotChannel[2] = Slot35.VI_5_B; }
    }
    __Pin { __Name = gang31211_pin7_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_7_A; __SlotChannel[2] = Slot35.VI_7_A; }
    }
    __Pin { __Name = gang31211_pin7_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_7_B; __SlotChannel[2] = Slot35.VI_7_B; }
    }
    __Pin { __Name = gang31211_pin8_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_8_A; __SlotChannel[2] = Slot35.VI_8_A; }
    }
    __Pin { __Name = gang31211_pin8_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_8_B; __SlotChannel[2] = Slot35.VI_8_B; }
    }
    __Pin { __Name = gang311111_pin1_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang3PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_1_A; __SlotChannel[2] = Slot36.VI_1_A; }
    }
    __Pin { __Name = gang311111_pin1_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang3PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_1_B; __SlotChannel[2] = Slot36.VI_1_B; }
    }
    __Pin { __Name = gang311111_pin3_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_3_A; __SlotChannel[2] = Slot36.VI_3_A; }
    }
    __Pin { __Name = gang311111_pin3_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_3_B; __SlotChannel[2] = Slot36.VI_3_B; }
    }
    __Pin { __Name = gang311111_pin5_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_5_A; __SlotChannel[2] = Slot36.VI_5_A; }
    }
    __Pin { __Name = gang311111_pin5_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_5_B; __SlotChannel[2] = Slot36.VI_5_B; }
    }
    __Pin { __Name = gang311111_pin6_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_6_A; __SlotChannel[2] = Slot36.VI_6_A; }
    }
    __Pin { __Name = gang311111_pin6_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_6_B; __SlotChannel[2] = Slot36.VI_6_B; }
    }
    __Pin { __Name = gang311111_pin7_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_7_A; __SlotChannel[2] = Slot36.VI_7_A; }
    }
    __Pin { __Name = gang311111_pin7_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_7_B; __SlotChannel[2] = Slot36.VI_7_B; }
    }
    __Pin { __Name = gang311111_pin8_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_8_A; __SlotChannel[2] = Slot36.VI_8_A; }
    }
    __Pin { __Name = gang311111_pin8_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_8_B; __SlotChannel[2] = Slot36.VI_8_B; }
    }
    __Pin { __Name = gang111131_pin1_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot7.VI_1_A; __SlotChannel[2] = Slot37.VI_1_A; }
    }
    __Pin { __Name = gang111131_pin1_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot7.VI_1_B; __SlotChannel[2] = Slot37.VI_1_B; }
    }
    __Pin { __Name = gang111131_pin2_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot7.VI_2_A; __SlotChannel[2] = Slot37.VI_2_A; }
    }
    __Pin { __Name = gang111131_pin2_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot7.VI_2_B; __SlotChannel[2] = Slot37.VI_2_B; }
    }
    __Pin { __Name = gang111131_pin3_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot7.VI_3_A; __SlotChannel[2] = Slot37.VI_3_A; }
    }
    __Pin { __Name = gang111131_pin3_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot7.VI_3_B; __SlotChannel[2] = Slot37.VI_3_B; }
    }
    __Pin { __Name = gang111131_pin4_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot7.VI_4_A; __SlotChannel[2] = Slot37.VI_4_A; }
    }
    __Pin { __Name = gang111131_pin4_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot7.VI_4_B; __SlotChannel[2] = Slot37.VI_4_B; }
    }
    __Pin { __Name = gang111131_pin5_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang3PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot7.VI_5_A; __SlotChannel[2] = Slot37.VI_5_A; }
    }
    __Pin { __Name = gang111131_pin5_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang3PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot7.VI_5_B; __SlotChannel[2] = Slot37.VI_5_B; }
    }
    __Pin { __Name = gang111131_pin7_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot7.VI_7_A; __SlotChannel[2] = Slot37.VI_7_A; }
    }
    __Pin { __Name = gang111131_pin7_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot7.VI_7_B; __SlotChannel[2] = Slot37.VI_7_B; }
    }
    __Pin { __Name = gang41111_pin1_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot8.VI_1_A; __SlotChannel[2] = Slot38.VI_1_A; }
    }
    __Pin { __Name = gang41111_pin1_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot8.VI_1_B; __SlotChannel[2] = Slot38.VI_1_B; }
    }
    __Pin { __Name = gang41111_pin5_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot8.VI_5_A; __SlotChannel[2] = Slot38.VI_5_A; }
    }
    __Pin { __Name = gang41111_pin5_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot8.VI_5_B; __SlotChannel[2] = Slot38.VI_5_B; }
    }
    __Pin { __Name = gang41111_pin6_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot8.VI_6_A; __SlotChannel[2] = Slot38.VI_6_A; }
    }
    __Pin { __Name = gang41111_pin6_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot8.VI_6_B; __SlotChannel[2] = Slot38.VI_6_B; }
    }
    __Pin { __Name = gang41111_pin7_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot8.VI_7_A; __SlotChannel[2] = Slot38.VI_7_A; }
    }
    __Pin { __Name = gang41111_pin7_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot8.VI_7_B; __SlotChannel[2] = Slot38.VI_7_B; }
    }
    __Pin { __Name = gang41111_pin8_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot8.VI_8_A; __SlotChannel[2] = Slot38.VI_8_A; }
    }
    __Pin { __Name = gang41111_pin8_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot8.VI_8_B; __SlotChannel[2] = Slot38.VI_8_B; }
    }
    __Pin { __Name = gang4211_pin1_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot9.VI_1_A; __SlotChannel[2] = Slot39.VI_1_A; }
    }
    __Pin { __Name = gang4211_pin1_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot9.VI_1_B; __SlotChannel[2] = Slot39.VI_1_B; }
    }
    __Pin { __Name = gang4211_pin5_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang2PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot9.VI_5_A; __SlotChannel[2] = Slot39.VI_5_A; }
    }
    __Pin { __Name = gang4211_pin5_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang2PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot9.VI_5_B; __SlotChannel[2] = Slot39.VI_5_B; }
    }
    __Pin { __Name = gang4211_pin7_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot9.VI_7_A; __SlotChannel[2] = Slot39.VI_7_A; }
    }
    __Pin { __Name = gang4211_pin7_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot9.VI_7_B; __SlotChannel[2] = Slot39.VI_7_B; }
    }
    __Pin { __Name = gang4211_pin8_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot9.VI_8_A; __SlotChannel[2] = Slot39.VI_8_A; }
    }
    __Pin { __Name = gang4211_pin8_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot9.VI_8_B; __SlotChannel[2] = Slot39.VI_8_B; }
    }
    __Pin { __Name = gang431_pin1_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot10.VI_1_A; __SlotChannel[2] = Slot40.VI_1_A; }
    }
    __Pin { __Name = gang431_pin1_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot10.VI_1_B; __SlotChannel[2] = Slot40.VI_1_B; }
    }
    __Pin { __Name = gang431_pin5_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang3PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot10.VI_5_A; __SlotChannel[2] = Slot40.VI_5_A; }
    }
    __Pin { __Name = gang431_pin5_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang3PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot10.VI_5_B; __SlotChannel[2] = Slot40.VI_5_B; }
    }
    __Pin { __Name = gang431_pin7_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot10.VI_7_A; __SlotChannel[2] = Slot40.VI_7_A; }
    }
    __Pin { __Name = gang431_pin7_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot10.VI_7_B; __SlotChannel[2] = Slot40.VI_7_B; }
    }
    __Pin { __Name = gang1124_pin1_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot11.VI_1_A; __SlotChannel[2] = Slot41.VI_1_A; }
    }
    __Pin { __Name = gang1124_pin1_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot11.VI_1_B; __SlotChannel[2] = Slot41.VI_1_B; }
    }
    __Pin { __Name = gang1124_pin2_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot11.VI_2_A; __SlotChannel[2] = Slot41.VI_2_A; }
    }
    __Pin { __Name = gang1124_pin2_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot11.VI_2_B; __SlotChannel[2] = Slot41.VI_2_B; }
    }
    __Pin { __Name = gang1124_pin3_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang2PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot11.VI_3_A; __SlotChannel[2] = Slot41.VI_3_A; }
    }
    __Pin { __Name = gang1124_pin3_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang2PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot11.VI_3_B; __SlotChannel[2] = Slot41.VI_3_B; }
    }
    __Pin { __Name = gang1124_pin5_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot11.VI_5_A; __SlotChannel[2] = Slot41.VI_5_A; }
    }
    __Pin { __Name = gang1124_pin5_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot11.VI_5_B; __SlotChannel[2] = Slot41.VI_5_B; }
    }
    __Pin { __Name = gang314_pin1_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang3PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot12.VI_1_A; __SlotChannel[2] = Slot42.VI_1_A; }
    }
    __Pin { __Name = gang314_pin1_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang3PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot12.VI_1_B; __SlotChannel[2] = Slot42.VI_1_B; }
    }
    __Pin { __Name = gang314_pin3_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot12.VI_3_A; __SlotChannel[2] = Slot42.VI_3_A; }
    }
    __Pin { __Name = gang314_pin3_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot12.VI_3_B; __SlotChannel[2] = Slot42.VI_3_B; }
    }
    __Pin { __Name = gang314_pin5_A; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot12.VI_5_A; __SlotChannel[2] = Slot42.VI_5_A; }
    }
    __Pin { __Name = gang314_pin5_B; __XCoord = (480,0); __Shape = 16; __PinType = VIGang4PinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot12.VI_5_B; __SlotChannel[2] = Slot42.VI_5_B; }
    }
    __MaxSite = 2;
}

__AdapterBoard AdapterBoard_vi100_TwoSitesInOneBoard {
    __Pin { __Name = trigpin; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
        __Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
    }
    __Pin { __Name = vi100_16_pin1_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_1_A; __SlotChannel[2] = Slot3.VI_9_A; }
    }
    __Pin { __Name = vi100_16_pin2_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_2_A; __SlotChannel[2] = Slot3.VI_10_A; }
    }
    __Pin { __Name = vi100_16_pin3_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_3_A; __SlotChannel[2] = Slot3.VI_11_A; }
    }
    __Pin { __Name = vi100_16_pin4_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_4_A; __SlotChannel[2] = Slot3.VI_12_A; }
    }
    __Pin { __Name = vi100_16_pin5_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_5_A; __SlotChannel[2] = Slot3.VI_13_A; }
    }
    __Pin { __Name = vi100_16_pin6_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_6_A; __SlotChannel[2] = Slot3.VI_14_A; }
    }
    __Pin { __Name = vi100_16_pin7_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_7_A; __SlotChannel[2] = Slot3.VI_15_A; }
    }
    __Pin { __Name = vi100_16_pin8_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_8_A; __SlotChannel[2] = Slot3.VI_16_A; }
    }
    __Pin { __Name = vi100_16_pin9_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot33.VI_1_A; __SlotChannel[2] = Slot33.VI_9_A; }
    }
    __Pin { __Name = vi100_16_pin10_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot33.VI_2_A; __SlotChannel[2] = Slot33.VI_10_A; }
    }
    __Pin { __Name = vi100_16_pin11_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot33.VI_3_A; __SlotChannel[2] = Slot33.VI_11_A; }
    }
    __Pin { __Name = vi100_16_pin12_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot33.VI_4_A; __SlotChannel[2] = Slot33.VI_12_A; }
    }
    __Pin { __Name = vi100_16_pin13_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot33.VI_5_A; __SlotChannel[2] = Slot33.VI_13_A; }
    }
    __Pin { __Name = vi100_16_pin14_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot33.VI_6_A; __SlotChannel[2] = Slot33.VI_14_A; }
    }
    __Pin { __Name = vi100_16_pin15_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot33.VI_7_A; __SlotChannel[2] = Slot33.VI_15_A; }
    }
    __Pin { __Name = vi100_16_pin16_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot33.VI_8_A; __SlotChannel[2] = Slot33.VI_16_A; }
    }
    __Pin { __Name = vi100_32_pin1_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_1_A; __SlotChannel[2] = Slot4.VI_17_A; }
    }
    __Pin { __Name = vi100_32_pin2_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_2_A; __SlotChannel[2] = Slot4.VI_18_A; }
    }
    __Pin { __Name = vi100_32_pin3_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_3_A; __SlotChannel[2] = Slot4.VI_19_A; }
    }
    __Pin { __Name = vi100_32_pin4_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_4_A; __SlotChannel[2] = Slot4.VI_20_A; }
    }
    __Pin { __Name = vi100_32_pin5_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_5_A; __SlotChannel[2] = Slot4.VI_21_A; }
    }
    __Pin { __Name = vi100_32_pin6_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_6_A; __SlotChannel[2] = Slot4.VI_22_A; }
    }
    __Pin { __Name = vi100_32_pin7_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_7_A; __SlotChannel[2] = Slot4.VI_23_A; }
    }
    __Pin { __Name = vi100_32_pin8_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_8_A; __SlotChannel[2] = Slot4.VI_24_A; }
    }
    __Pin { __Name = vi100_32_pin9_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_9_A; __SlotChannel[2] = Slot4.VI_25_A; }
    }
    __Pin { __Name = vi100_32_pin10_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_10_A; __SlotChannel[2] = Slot4.VI_26_A; }
    }
    __Pin { __Name = vi100_32_pin11_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_11_A; __SlotChannel[2] = Slot4.VI_27_A; }
    }
    __Pin { __Name = vi100_32_pin12_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_12_A; __SlotChannel[2] = Slot4.VI_28_A; }
    }
    __Pin { __Name = vi100_32_pin13_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_13_A; __SlotChannel[2] = Slot4.VI_29_A; }
    }
    __Pin { __Name = vi100_32_pin14_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_14_A; __SlotChannel[2] = Slot4.VI_30_A; }
    }
    __Pin { __Name = vi100_32_pin15_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_15_A; __SlotChannel[2] = Slot4.VI_31_A; }
    }
    __Pin { __Name = vi100_32_pin16_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_16_A; __SlotChannel[2] = Slot4.VI_32_A; }
    }
    __Pin { __Name = vi100_32_pin17_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot34.VI_1_A; __SlotChannel[2] = Slot34.VI_17_A; }
    }
    __Pin { __Name = vi100_32_pin18_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot34.VI_2_A; __SlotChannel[2] = Slot34.VI_18_A; }
    }
    __Pin { __Name = vi100_32_pin19_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot34.VI_3_A; __SlotChannel[2] = Slot34.VI_19_A; }
    }
    __Pin { __Name = vi100_32_pin20_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot34.VI_4_A; __SlotChannel[2] = Slot34.VI_20_A; }
    }
    __Pin { __Name = vi100_32_pin21_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot34.VI_5_A; __SlotChannel[2] = Slot34.VI_21_A; }
    }
    __Pin { __Name = vi100_32_pin22_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot34.VI_6_A; __SlotChannel[2] = Slot34.VI_22_A; }
    }
    __Pin { __Name = vi100_32_pin23_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot34.VI_7_A; __SlotChannel[2] = Slot34.VI_23_A; }
    }
    __Pin { __Name = vi100_32_pin24_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot34.VI_8_A; __SlotChannel[2] = Slot34.VI_24_A; }
    }
    __Pin { __Name = vi100_32_pin25_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot34.VI_9_A; __SlotChannel[2] = Slot34.VI_25_A; }
    }
    __Pin { __Name = vi100_32_pin26_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot34.VI_10_A; __SlotChannel[2] = Slot34.VI_26_A; }
    }
    __Pin { __Name = vi100_32_pin27_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot34.VI_11_A; __SlotChannel[2] = Slot34.VI_27_A; }
    }
    __Pin { __Name = vi100_32_pin28_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot34.VI_12_A; __SlotChannel[2] = Slot34.VI_28_A; }
    }
    __Pin { __Name = vi100_32_pin29_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot34.VI_13_A; __SlotChannel[2] = Slot34.VI_29_A; }
    }
    __Pin { __Name = vi100_32_pin30_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot34.VI_14_A; __SlotChannel[2] = Slot34.VI_30_A; }
    }
    __Pin { __Name = vi100_32_pin31_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot34.VI_15_A; __SlotChannel[2] = Slot34.VI_31_A; }
    }
    __Pin { __Name = vi100_32_pin32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot34.VI_16_A; __SlotChannel[2] = SlSlot34ot6.VI_32_A; }
    }
    __Pin { __Name = vi100_16_pin1_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_1_B; __SlotChannel[2] = Slot3.VI_9_B; }
    }
    __Pin { __Name = vi100_16_pin2_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_2_B; __SlotChannel[2] = Slot3.VI_10_B; }
    }
    __Pin { __Name = vi100_16_pin3_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_3_B; __SlotChannel[2] = Slot3.VI_11_B; }
    }
    __Pin { __Name = vi100_16_pin4_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_4_B; __SlotChannel[2] = Slot3.VI_12_B; }
    }
    __Pin { __Name = vi100_16_pin5_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_5_B; __SlotChannel[2] = Slot3.VI_13_B; }
    }
    __Pin { __Name = vi100_16_pin6_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_6_B; __SlotChannel[2] = Slot3.VI_14_B; }
    }
    __Pin { __Name = vi100_16_pin7_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_7_B; __SlotChannel[2] = Slot3.VI_15_B; }
    }
    __Pin { __Name = vi100_16_pin8_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_8_B; __SlotChannel[2] = Slot3.VI_16_B; }
    }
    __Pin { __Name = vi100_16_pin9_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot33.VI_1_B; __SlotChannel[2] = Slot33.VI_9_B; }
    }
    __Pin { __Name = vi100_16_pin10_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot33.VI_2_B; __SlotChannel[2] = Slot33.VI_10_B; }
    }
    __Pin { __Name = vi100_16_pin11_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot33.VI_3_B; __SlotChannel[2] = Slot33.VI_11_B; }
    }
    __Pin { __Name = vi100_16_pin12_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot33.VI_4_B; __SlotChannel[2] = Slot33.VI_12_B; }
    }
    __Pin { __Name = vi100_16_pin13_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot33.VI_5_B; __SlotChannel[2] = Slot33.VI_13_B; }
    }
    __Pin { __Name = vi100_16_pin14_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot33.VI_6_B; __SlotChannel[2] = Slot33.VI_14_B; }
    }
    __Pin { __Name = vi100_16_pin15_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot33.VI_7_B; __SlotChannel[2] = Slot33.VI_15_B; }
    }
    __Pin { __Name = vi100_16_pin16_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot33.VI_8_B; __SlotChannel[2] = Slot33.VI_16_B; }
    }
    __Pin { __Name = vi100_32_pin1_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_1_B; __SlotChannel[2] = Slot4.VI_17_B; }
    }
    __Pin { __Name = vi100_32_pin2_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_2_B; __SlotChannel[2] = Slot4.VI_18_B; }
    }
    __Pin { __Name = vi100_32_pin3_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_3_B; __SlotChannel[2] = Slot4.VI_19_B; }
    }
    __Pin { __Name = vi100_32_pin4_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_4_B; __SlotChannel[2] = Slot4.VI_20_B; }
    }
    __Pin { __Name = vi100_32_pin5_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_5_B; __SlotChannel[2] = Slot4.VI_21_B; }
    }
    __Pin { __Name = vi100_32_pin6_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_6_B; __SlotChannel[2] = Slot4.VI_22_B; }
    }
    __Pin { __Name = vi100_32_pin7_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_7_B; __SlotChannel[2] = Slot4.VI_23_B; }
    }
    __Pin { __Name = vi100_32_pin8_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_8_B; __SlotChannel[2] = Slot4.VI_24_B; }
    }
    __Pin { __Name = vi100_32_pin9_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_9_B; __SlotChannel[2] = Slot4.VI_25_B; }
    }
    __Pin { __Name = vi100_32_pin10_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_10_B; __SlotChannel[2] = Slot4.VI_26_B; }
    }
    __Pin { __Name = vi100_32_pin11_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_11_B; __SlotChannel[2] = Slot4.VI_27_B; }
    }
    __Pin { __Name = vi100_32_pin12_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_12_B; __SlotChannel[2] = Slot4.VI_28_B; }
    }
    __Pin { __Name = vi100_32_pin13_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_13_B; __SlotChannel[2] = Slot4.VI_29_B; }
    }
    __Pin { __Name = vi100_32_pin14_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_14_B; __SlotChannel[2] = Slot4.VI_30_B; }
    }
    __Pin { __Name = vi100_32_pin15_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_15_B; __SlotChannel[2] = Slot4.VI_31_B; }
    }
    __Pin { __Name = vi100_32_pin16_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_16_B; __SlotChannel[2] = Slot4.VI_32_B; }
    }

     __Pin { __Name = vi100_32_pin17_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot34.VI_1_B; __SlotChannel[2] = Slot34.VI_17_B; }
    }
    __Pin { __Name = vi100_32_pin18_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot34.VI_2_B; __SlotChannel[2] = Slot34.VI_18_B; }
    }
    __Pin { __Name = vi100_32_pin19_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot34.VI_3_B; __SlotChannel[2] = Slot34.VI_19_B; }
    }
    __Pin { __Name = vi100_32_pin20_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot34.VI_4_B; __SlotChannel[2] = Slot34.VI_20_B; }
    }
    __Pin { __Name = vi100_32_pin21_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot34.VI_5_B; __SlotChannel[2] = Slot34.VI_21_B; }
    }
    __Pin { __Name = vi100_32_pin22_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot34.VI_6_B; __SlotChannel[2] = Slot34.VI_22_B; }
    }
    __Pin { __Name = vi100_32_pin23_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot34.VI_7_B; __SlotChannel[2] = Slot34.VI_23_B; }
    }
    __Pin { __Name = vi100_32_pin24_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot34.VI_8_B; __SlotChannel[2] = Slot34.VI_24_B; }
    }
    __Pin { __Name = vi100_32_pin25_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot34.VI_9_B; __SlotChannel[2] = Slot34.VI_25_B; }
    }
    __Pin { __Name = vi100_32_pin26_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot34.VI_10_B; __SlotChannel[2] = Slot34.VI_26_B; }
    }
    __Pin { __Name = vi100_32_pin27_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot34.VI_11_B; __SlotChannel[2] = Slot34.VI_27_B; }
    }
    __Pin { __Name = vi100_32_pin28_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot34.VI_12_B; __SlotChannel[2] = Slot34.VI_28_B; }
    }
    __Pin { __Name = vi100_32_pin29_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot34.VI_13_B; __SlotChannel[2] = Slot34.VI_29_B; }
    }
    __Pin { __Name = vi100_32_pin30_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot34.VI_14_B; __SlotChannel[2] = Slot34.VI_30_B; }
    }
    __Pin { __Name = vi100_32_pin31_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot34.VI_15_B; __SlotChannel[2] = Slot34.VI_31_B; }
    }
    __Pin { __Name = vi100_32_pin32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot34.VI_16_B; __SlotChannel[2] = Slot34.VI_32_B; }
    }

    __MaxSite = 2;
}

__AdapterBoard AdapterBoard_vi100_SiteSharingSegment {
    __Pin { __Name = trigpin; __XCoord = (0,0); __Shape = 0; __PinType = ResourcePinType; 
        __Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; }
    }
    __Pin { __Name = vi100_16_pin1_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_1_A; __SlotChannel[2] = Slot3.VI_9_A; __SlotChannel[3] = Slot33.VI_1_A; __SlotChannel[4] = Slot33.VI_9_A; }
    }
    __Pin { __Name = vi100_16_pin2_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_2_A; __SlotChannel[2] = Slot3.VI_10_A; __SlotChannel[3] = Slot33.VI_2_A; __SlotChannel[4] = Slot33.VI_10_A; }
    }
    __Pin { __Name = vi100_16_pin3_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_3_A; __SlotChannel[2] = Slot3.VI_11_A; __SlotChannel[3] = Slot33.VI_3_A; __SlotChannel[4] = Slot33.VI_11_A; }
    }
    __Pin { __Name = vi100_16_pin4_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_4_A; __SlotChannel[2] = Slot3.VI_12_A; __SlotChannel[3] = Slot33.VI_4_A; __SlotChannel[4] = Slot33.VI_12_A; }
    }
    __Pin { __Name = vi100_16_pin5_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_5_A; __SlotChannel[2] = Slot3.VI_13_A; __SlotChannel[3] = Slot33.VI_5_A; __SlotChannel[4] = Slot33.VI_13_A; }
    }
    __Pin { __Name = vi100_16_pin6_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_6_A; __SlotChannel[2] = Slot3.VI_14_A; __SlotChannel[3] = Slot33.VI_6_A; __SlotChannel[4] = Slot33.VI_14_A; }
    }
    __Pin { __Name = vi100_16_pin7_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_7_A; __SlotChannel[2] = Slot3.VI_15_A; __SlotChannel[3] = Slot33.VI_7_A; __SlotChannel[4] = Slot33.VI_15_A; }
    }
    __Pin { __Name = vi100_16_pin8_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_8_A; __SlotChannel[2] = Slot3.VI_16_A; __SlotChannel[3] = Slot33.VI_8_A; __SlotChannel[4] = Slot33.VI_16_A; }
    }

    __Pin { __Name = vi100_16_pin9_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_1_A; __SlotChannel[2] = Slot5.VI_9_A; __SlotChannel[3] = Slot35.VI_1_A; __SlotChannel[4] = Slot35.VI_9_A; }
    }
    __Pin { __Name = vi100_16_pin10_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_2_A; __SlotChannel[2] = Slot5.VI_10_A; __SlotChannel[3] = Slot35.VI_2_A; __SlotChannel[4] = Slot35.VI_10_A; }
    }
    __Pin { __Name = vi100_16_pin11_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_3_A; __SlotChannel[2] = Slot5.VI_11_A; __SlotChannel[3] = Slot35.VI_3_A; __SlotChannel[4] = Slot35.VI_11_A; }
    }
    __Pin { __Name = vi100_16_pin12_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_4_A; __SlotChannel[2] = Slot5.VI_12_A; __SlotChannel[3] = Slot35.VI_4_A; __SlotChannel[4] = Slot35.VI_12_A; }
    }
    __Pin { __Name = vi100_16_pin13_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_5_A; __SlotChannel[2] = Slot5.VI_13_A; __SlotChannel[3] = Slot35.VI_5_A; __SlotChannel[4] = Slot35.VI_13_A; }
    }
    __Pin { __Name = vi100_16_pin14_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_6_A; __SlotChannel[2] = Slot5.VI_14_A; __SlotChannel[3] = Slot35.VI_6_A; __SlotChannel[4] = Slot35.VI_14_A; }
    }
    __Pin { __Name = vi100_16_pin15_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_7_A; __SlotChannel[2] = Slot5.VI_15_A; __SlotChannel[3] = Slot35.VI_7_A; __SlotChannel[4] = Slot35.VI_15_A; }
    }
    __Pin { __Name = vi100_16_pin16_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_8_A; __SlotChannel[2] = Slot5.VI_16_A; __SlotChannel[3] = Slot35.VI_8_A; __SlotChannel[4] = Slot35.VI_16_A; }
    }

    __Pin { __Name = vi100_16_pin1_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_1_B; __SlotChannel[2] = Slot3.VI_9_B; __SlotChannel[3] = Slot33.VI_1_B; __SlotChannel[4] = Slot33.VI_9_B; }
    }
    __Pin { __Name = vi100_16_pin2_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_2_B; __SlotChannel[2] = Slot3.VI_10_B; __SlotChannel[3] = Slot33.VI_2_B; __SlotChannel[4] = Slot33.VI_10_B; }
    }
    __Pin { __Name = vi100_16_pin3_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_3_B; __SlotChannel[2] = Slot3.VI_11_B; __SlotChannel[3] = Slot33.VI_3_B; __SlotChannel[4] = Slot33.VI_11_B; }
    }
    __Pin { __Name = vi100_16_pin4_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_4_B; __SlotChannel[2] = Slot3.VI_12_B; __SlotChannel[3] = Slot33.VI_4_B; __SlotChannel[4] = Slot33.VI_12_B; }
    }
    __Pin { __Name = vi100_16_pin5_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_5_B; __SlotChannel[2] = Slot3.VI_13_B; __SlotChannel[3] = Slot33.VI_5_B; __SlotChannel[4] = Slot33.VI_13_B; }
    }
    __Pin { __Name = vi100_16_pin6_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_6_B; __SlotChannel[2] = Slot3.VI_14_B; __SlotChannel[3] = Slot33.VI_6_B; __SlotChannel[4] = Slot33.VI_14_B; }
    }
    __Pin { __Name = vi100_16_pin7_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_7_B; __SlotChannel[2] = Slot3.VI_15_B; __SlotChannel[3] = Slot33.VI_7_B; __SlotChannel[4] = Slot33.VI_15_B; }
    }
    __Pin { __Name = vi100_16_pin8_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot3.VI_8_B; __SlotChannel[2] = Slot3.VI_16_B; __SlotChannel[3] = Slot33.VI_8_B; __SlotChannel[4] = Slot33.VI_16_B; }
    }

    __Pin { __Name = vi100_16_pin9_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_1_B; __SlotChannel[2] = Slot5.VI_9_B; __SlotChannel[3] = Slot35.VI_1_B; __SlotChannel[4] = Slot35.VI_9_B; }
    }
    __Pin { __Name = vi100_16_pin10_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_2_B; __SlotChannel[2] = Slot5.VI_10_B; __SlotChannel[3] = Slot35.VI_2_B; __SlotChannel[4] = Slot35.VI_10_B; }
    }
    __Pin { __Name = vi100_16_pin11_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_3_B; __SlotChannel[2] = Slot5.VI_11_B; __SlotChannel[3] = Slot35.VI_3_B; __SlotChannel[4] = Slot35.VI_11_B; }
    }
    __Pin { __Name = vi100_16_pin12_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_4_B; __SlotChannel[2] = Slot5.VI_12_B; __SlotChannel[3] = Slot35.VI_4_B; __SlotChannel[4] = Slot35.VI_12_B; }
    }
    __Pin { __Name = vi100_16_pin13_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_5_B; __SlotChannel[2] = Slot5.VI_13_B; __SlotChannel[3] = Slot35.VI_5_B; __SlotChannel[4] = Slot35.VI_13_B; }
    }
    __Pin { __Name = vi100_16_pin14_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_6_B; __SlotChannel[2] = Slot5.VI_14_B; __SlotChannel[3] = Slot35.VI_6_B; __SlotChannel[4] = Slot35.VI_14_B; }
    }
    __Pin { __Name = vi100_16_pin15_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_7_B; __SlotChannel[2] = Slot5.VI_15_B; __SlotChannel[3] = Slot35.VI_7_B; __SlotChannel[4] = Slot35.VI_15_B; }
    }
    __Pin { __Name = vi100_16_pin16_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot5.VI_8_B; __SlotChannel[2] = Slot5.VI_16_B; __SlotChannel[3] = Slot35.VI_8_B; __SlotChannel[4] = Slot35.VI_16_B; }
    }

    __Pin { __Name = vi100_32_pin1_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_1_A; __SlotChannel[2] = Slot4.VI_9_A; __SlotChannel[3] = Slot34.VI_1_A; __SlotChannel[4] = Slot34.VI_9_A; }
    }
    __Pin { __Name = vi100_32_pin2_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_2_A; __SlotChannel[2] = Slot4.VI_10_A; __SlotChannel[3] = Slot34.VI_2_A; __SlotChannel[4] = Slot34.VI_10_A; }
    }
    __Pin { __Name = vi100_32_pin3_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_3_A; __SlotChannel[2] = Slot4.VI_11_A; __SlotChannel[3] = Slot34.VI_3_A; __SlotChannel[4] = Slot34.VI_11_A; }
    }
    __Pin { __Name = vi100_32_pin4_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_4_A; __SlotChannel[2] = Slot4.VI_12_A; __SlotChannel[3] = Slot34.VI_4_A; __SlotChannel[4] = Slot34.VI_12_A; }
    }
    __Pin { __Name = vi100_32_pin5_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_5_A; __SlotChannel[2] = Slot4.VI_13_A; __SlotChannel[3] = Slot34.VI_5_A; __SlotChannel[4] = Slot34.VI_13_A; }
    }
    __Pin { __Name = vi100_32_pin6_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_6_A; __SlotChannel[2] = Slot4.VI_14_A; __SlotChannel[3] = Slot34.VI_6_A; __SlotChannel[4] = Slot34.VI_14_A; }
    }
    __Pin { __Name = vi100_32_pin7_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_7_A; __SlotChannel[2] = Slot4.VI_15_A; __SlotChannel[3] = Slot34.VI_7_A; __SlotChannel[4] = Slot34.VI_15_A; }
    }
    __Pin { __Name = vi100_32_pin8_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_8_A; __SlotChannel[2] = Slot4.VI_16_A; __SlotChannel[3] = Slot34.VI_8_A; __SlotChannel[4] = Slot34.VI_16_A; }
    }

    __Pin { __Name = vi100_32_pin9_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_1_A; __SlotChannel[2] = Slot6.VI_9_A; __SlotChannel[3] = Slot36.VI_1_A; __SlotChannel[4] = Slot36.VI_9_A; }
    }
    __Pin { __Name = vi100_32_pin10_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_2_A; __SlotChannel[2] = Slot6.VI_10_A; __SlotChannel[3] = Slot36.VI_2_A; __SlotChannel[4] = Slot36.VI_10_A; }
    }
    __Pin { __Name = vi100_32_pin11_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_3_A; __SlotChannel[2] = Slot6.VI_11_A; __SlotChannel[3] = Slot36.VI_3_A; __SlotChannel[4] = Slot36.VI_11_A; }
    }
    __Pin { __Name = vi100_32_pin12_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_4_A; __SlotChannel[2] = Slot6.VI_12_A; __SlotChannel[3] = Slot36.VI_4_A; __SlotChannel[4] = Slot36.VI_12_A; }
    }
    __Pin { __Name = vi100_32_pin13_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_5_A; __SlotChannel[2] = Slot6.VI_13_A; __SlotChannel[3] = Slot36.VI_5_A; __SlotChannel[4] = Slot36.VI_13_A; }
    }
    __Pin { __Name = vi100_32_pin14_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_6_A; __SlotChannel[2] = Slot6.VI_14_A; __SlotChannel[3] = Slot36.VI_6_A; __SlotChannel[4] = Slot36.VI_14_A; }
    }
    __Pin { __Name = vi100_32_pin15_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_7_A; __SlotChannel[2] = Slot6.VI_15_A; __SlotChannel[3] = Slot36.VI_7_A; __SlotChannel[4] = Slot36.VI_15_A; }
    }
    __Pin { __Name = vi100_32_pin16_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_8_A; __SlotChannel[2] = Slot6.VI_16_A; __SlotChannel[3] = Slot36.VI_8_A; __SlotChannel[4] = Slot36.VI_16_A; }
    }

    __Pin { __Name = vi100_32_pin17_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_17_A; __SlotChannel[2] = Slot4.VI_25_A; __SlotChannel[3] = Slot34.VI_17_A; __SlotChannel[4] = Slot34.VI_25_A; }
    }
    __Pin { __Name = vi100_32_pin18_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_18_A; __SlotChannel[2] = Slot4.VI_26_A; __SlotChannel[3] = Slot34.VI_18_A; __SlotChannel[4] = Slot34.VI_26_A; }
    }
    __Pin { __Name = vi100_32_pin19_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_19_A; __SlotChannel[2] = Slot4.VI_27_A; __SlotChannel[3] = Slot34.VI_19_A; __SlotChannel[4] = Slot34.VI_27_A; }
    }
    __Pin { __Name = vi100_32_pin20_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_20_A; __SlotChannel[2] = Slot4.VI_28_A; __SlotChannel[3] = Slot34.VI_20_A; __SlotChannel[4] = Slot34.VI_28_A; }
    }
    __Pin { __Name = vi100_32_pin21_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_21_A; __SlotChannel[2] = Slot4.VI_29_A; __SlotChannel[3] = Slot34.VI_21_A; __SlotChannel[4] = Slot34.VI_29_A; }
    }
    __Pin { __Name = vi100_32_pin22_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_22_A; __SlotChannel[2] = Slot4.VI_30_A; __SlotChannel[3] = Slot34.VI_22_A; __SlotChannel[4] = Slot34.VI_30_A; }
    }
    __Pin { __Name = vi100_32_pin23_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_23_A; __SlotChannel[2] = Slot4.VI_31_A; __SlotChannel[3] = Slot34.VI_23_A; __SlotChannel[4] = Slot34.VI_31_A; }
    }
    __Pin { __Name = vi100_32_pin24_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_24_A; __SlotChannel[2] = Slot4.VI_32_A; __SlotChannel[3] = Slot34.VI_24_A; __SlotChannel[4] = Slot34.VI_32_A; }
    }

    __Pin { __Name = vi100_32_pin25_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_17_A; __SlotChannel[2] = Slot6.VI_25_A; __SlotChannel[3] = Slot36.VI_17_A; __SlotChannel[4] = Slot36.VI_25_A; }
    }
    __Pin { __Name = vi100_32_pin26_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_18_A; __SlotChannel[2] = Slot6.VI_26_A; __SlotChannel[3] = Slot36.VI_18_A; __SlotChannel[4] = Slot36.VI_26_A; }
    }
    __Pin { __Name = vi100_32_pin27_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_19_A; __SlotChannel[2] = Slot6.VI_27_A; __SlotChannel[3] = Slot36.VI_19_A; __SlotChannel[4] = Slot36.VI_27_A; }
    }
    __Pin { __Name = vi100_32_pin28_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_20_A; __SlotChannel[2] = Slot6.VI_28_A; __SlotChannel[3] = Slot36.VI_20_A; __SlotChannel[4] = Slot36.VI_28_A; }
    }
    __Pin { __Name = vi100_32_pin29_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_21_A; __SlotChannel[2] = Slot6.VI_29_A; __SlotChannel[3] = Slot36.VI_21_A; __SlotChannel[4] = Slot36.VI_29_A; }
    }
    __Pin { __Name = vi100_32_pin30_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_22_A; __SlotChannel[2] = Slot6.VI_30_A; __SlotChannel[3] = Slot36.VI_22_A; __SlotChannel[4] = Slot36.VI_30_A; }
    }
    __Pin { __Name = vi100_32_pin31_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_23_A; __SlotChannel[2] = Slot6.VI_31_A; __SlotChannel[3] = Slot36.VI_23_A; __SlotChannel[4] = Slot36.VI_31_A; }
    }
    __Pin { __Name = vi100_32_pin32_A; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_24_A; __SlotChannel[2] = Slot6.VI_32_A; __SlotChannel[3] = Slot36.VI_24_A; __SlotChannel[4] = Slot36.VI_32_A; }
    }

    __Pin { __Name = vi100_32_pin1_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_1_B; __SlotChannel[2] = Slot4.VI_9_B; __SlotChannel[3] = Slot34.VI_1_B; __SlotChannel[4] = Slot34.VI_9_B; }
    }
    __Pin { __Name = vi100_32_pin2_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_2_B; __SlotChannel[2] = Slot4.VI_10_B; __SlotChannel[3] = Slot34.VI_2_B; __SlotChannel[4] = Slot34.VI_10_B; }
    }
    __Pin { __Name = vi100_32_pin3_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_3_B; __SlotChannel[2] = Slot4.VI_11_B; __SlotChannel[3] = Slot34.VI_3_B; __SlotChannel[4] = Slot34.VI_11_B; }
    }
    __Pin { __Name = vi100_32_pin4_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_4_B; __SlotChannel[2] = Slot4.VI_12_B; __SlotChannel[3] = Slot34.VI_4_B; __SlotChannel[4] = Slot34.VI_12_B; }
    }
    __Pin { __Name = vi100_32_pin5_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_5_B; __SlotChannel[2] = Slot4.VI_13_B; __SlotChannel[3] = Slot34.VI_5_B; __SlotChannel[4] = Slot34.VI_13_B; }
    }
    __Pin { __Name = vi100_32_pin6_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_6_B; __SlotChannel[2] = Slot4.VI_14_B; __SlotChannel[3] = Slot34.VI_6_B; __SlotChannel[4] = Slot34.VI_14_B; }
    }
    __Pin { __Name = vi100_32_pin7_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_7_B; __SlotChannel[2] = Slot4.VI_15_B; __SlotChannel[3] = Slot34.VI_7_B; __SlotChannel[4] = Slot34.VI_15_B; }
    }
    __Pin { __Name = vi100_32_pin8_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_8_B; __SlotChannel[2] = Slot4.VI_16_B; __SlotChannel[3] = Slot34.VI_8_B; __SlotChannel[4] = Slot34.VI_16_B; }
    }

    __Pin { __Name = vi100_32_pin9_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_1_B; __SlotChannel[2] = Slot6.VI_9_B; __SlotChannel[3] = Slot36.VI_1_B; __SlotChannel[4] = Slot36.VI_9_B; }
    }
    __Pin { __Name = vi100_32_pin10_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_2_B; __SlotChannel[2] = Slot6.VI_10_B; __SlotChannel[3] = Slot36.VI_2_B; __SlotChannel[4] = Slot36.VI_10_B; }
    }
    __Pin { __Name = vi100_32_pin11_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_3_B; __SlotChannel[2] = Slot6.VI_11_B; __SlotChannel[3] = Slot36.VI_3_B; __SlotChannel[4] = Slot36.VI_11_B; }
    }
    __Pin { __Name = vi100_32_pin12_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_4_B; __SlotChannel[2] = Slot6.VI_12_B; __SlotChannel[3] = Slot36.VI_4_B; __SlotChannel[4] = Slot36.VI_12_B; }
    }
    __Pin { __Name = vi100_32_pin13_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_5_B; __SlotChannel[2] = Slot6.VI_13_B; __SlotChannel[3] = Slot36.VI_5_B; __SlotChannel[4] = Slot36.VI_13_B; }
    }
    __Pin { __Name = vi100_32_pin14_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_6_B; __SlotChannel[2] = Slot6.VI_14_B; __SlotChannel[3] = Slot36.VI_6_B; __SlotChannel[4] = Slot36.VI_14_B; }
    }
    __Pin { __Name = vi100_32_pin15_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_7_B; __SlotChannel[2] = Slot6.VI_15_B; __SlotChannel[3] = Slot36.VI_7_B; __SlotChannel[4] = Slot36.VI_15_B; }
    }
    __Pin { __Name = vi100_32_pin16_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_8_B; __SlotChannel[2] = Slot6.VI_16_B; __SlotChannel[3] = Slot36.VI_8_B; __SlotChannel[4] = Slot36.VI_16_B; }
    }

    __Pin { __Name = vi100_32_pin17_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_17_B; __SlotChannel[2] = Slot4.VI_25_B; __SlotChannel[3] = Slot34.VI_17_B; __SlotChannel[4] = Slot34.VI_25_B; }
    }
    __Pin { __Name = vi100_32_pin18_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_18_B; __SlotChannel[2] = Slot4.VI_26_B; __SlotChannel[3] = Slot34.VI_18_B; __SlotChannel[4] = Slot34.VI_26_B; }
    }
    __Pin { __Name = vi100_32_pin19_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_19_B; __SlotChannel[2] = Slot4.VI_27_B; __SlotChannel[3] = Slot34.VI_19_B; __SlotChannel[4] = Slot34.VI_27_B; }
    }
    __Pin { __Name = vi100_32_pin20_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_20_B; __SlotChannel[2] = Slot4.VI_28_B; __SlotChannel[3] = Slot34.VI_20_B; __SlotChannel[4] = Slot34.VI_28_B; }
    }
    __Pin { __Name = vi100_32_pin21_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_21_B; __SlotChannel[2] = Slot4.VI_29_B; __SlotChannel[3] = Slot34.VI_21_B; __SlotChannel[4] = Slot34.VI_29_B; }
    }
    __Pin { __Name = vi100_32_pin22_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_22_B; __SlotChannel[2] = Slot4.VI_30_B; __SlotChannel[3] = Slot34.VI_22_B; __SlotChannel[4] = Slot34.VI_30_B; }
    }
    __Pin { __Name = vi100_32_pin23_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_23_B; __SlotChannel[2] = Slot4.VI_31_B; __SlotChannel[3] = Slot34.VI_23_B; __SlotChannel[4] = Slot34.VI_31_B; }
    }
    __Pin { __Name = vi100_32_pin24_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot4.VI_24_B; __SlotChannel[2] = Slot4.VI_32_B; __SlotChannel[3] = Slot34.VI_24_B; __SlotChannel[4] = Slot34.VI_32_B; }
    }

    __Pin { __Name = vi100_32_pin25_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_17_B; __SlotChannel[2] = Slot6.VI_25_B; __SlotChannel[3] = Slot36.VI_17_B; __SlotChannel[4] = Slot36.VI_25_B; }
    }
    __Pin { __Name = vi100_32_pin26_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_18_B; __SlotChannel[2] = Slot6.VI_26_B; __SlotChannel[3] = Slot36.VI_18_B; __SlotChannel[4] = Slot36.VI_26_B; }
    }
    __Pin { __Name = vi100_32_pin27_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_19_B; __SlotChannel[2] = Slot6.VI_27_B; __SlotChannel[3] = Slot36.VI_19_B; __SlotChannel[4] = Slot36.VI_27_B; }
    }
    __Pin { __Name = vi100_32_pin28_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_20_B; __SlotChannel[2] = Slot6.VI_28_B; __SlotChannel[3] = Slot36.VI_20_B; __SlotChannel[4] = Slot36.VI_28_B; }
    }
    __Pin { __Name = vi100_32_pin29_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_21_B; __SlotChannel[2] = Slot6.VI_29_B; __SlotChannel[3] = Slot36.VI_21_B; __SlotChannel[4] = Slot36.VI_29_B; }
    }
    __Pin { __Name = vi100_32_pin30_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_22_B; __SlotChannel[2] = Slot6.VI_30_B; __SlotChannel[3] = Slot36.VI_22_B; __SlotChannel[4] = Slot36.VI_30_B; }
    }
    __Pin { __Name = vi100_32_pin31_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_23_B; __SlotChannel[2] = Slot6.VI_31_B; __SlotChannel[3] = Slot36.VI_23_B; __SlotChannel[4] = Slot36.VI_31_B; }
    }
    __Pin { __Name = vi100_32_pin32_B; __XCoord = (480,0); __Shape = 16; __PinType = VIPinType; 
        __Connection[0] { __Instrument { "VI100" }; __SlotChannel[1] = Slot6.VI_24_B; __SlotChannel[2] = Slot6.VI_32_B; __SlotChannel[3] = Slot36.VI_24_B; __SlotChannel[4] = Slot36.VI_32_B; }
    }

    __MaxSite = 4;
}

__PinGroup MainPins_A {
    __Group = __Expression { __String = "vi100_16_pin1_A+vi100_16_pin2_A+vi100_16_pin3_A+vi100_16_pin4_A+vi100_16_pin5_A+vi100_16_pin6_A+vi100_16_pin7_A+vi100_16_pin8_A+vi100_16_pin9_A+vi100_16_pin10_A+vi100_16_pin11_A+vi100_16_pin12_A+vi100_16_pin13_A+vi100_16_pin14_A+vi100_16_pin15_A+vi100_16_pin16_A+vi100_32_pin1_A+vi100_32_pin2_A+vi100_32_pin3_A+vi100_32_pin4_A+vi100_32_pin5_A+vi100_32_pin6_A+vi100_32_pin7_A+vi100_32_pin8_A+vi100_32_pin9_A+vi100_32_pin10_A+vi100_32_pin11_A+vi100_32_pin12_A+vi100_32_pin13_A+vi100_32_pin14_A+vi100_32_pin15_A+vi100_32_pin16_A+vi100_32_pin17_A+vi100_32_pin18_A+vi100_32_pin19_A+vi100_32_pin20_A+vi100_32_pin21_A+vi100_32_pin22_A+vi100_32_pin23_A+vi100_32_pin24_A+vi100_32_pin25_A+vi100_32_pin26_A+vi100_32_pin27_A+vi100_32_pin28_A+vi100_32_pin29_A+vi100_32_pin30_A+vi100_32_pin31_A+vi100_32_pin32_A"; }
}

__PinGroup MainPins_B {
    __Group = __Expression { __String = "vi100_16_pin1_B+vi100_16_pin2_B+vi100_16_pin3_B+vi100_16_pin4_B+vi100_16_pin5_B+vi100_16_pin6_B+vi100_16_pin7_B+vi100_16_pin8_B+vi100_16_pin9_B+vi100_16_pin10_B+vi100_16_pin11_B+vi100_16_pin12_B+vi100_16_pin13_B+vi100_16_pin14_B+vi100_16_pin15_B+vi100_16_pin16_B+vi100_32_pin1_B+vi100_32_pin2_B+vi100_32_pin3_B+vi100_32_pin4_B+vi100_32_pin5_B+vi100_32_pin6_B+vi100_32_pin7_B+vi100_32_pin8_B+vi100_32_pin9_B+vi100_32_pin10_B+vi100_32_pin11_B+vi100_32_pin12_B+vi100_32_pin13_B+vi100_32_pin14_B+vi100_32_pin15_B+vi100_32_pin16_B+vi100_32_pin17_B+vi100_32_pin18_B+vi100_32_pin19_B+vi100_32_pin20_B+vi100_32_pin21_B+vi100_32_pin22_B+vi100_32_pin23_B+vi100_32_pin24_B+vi100_32_pin25_B+vi100_32_pin26_B+vi100_32_pin27_B+vi100_32_pin28_B+vi100_32_pin29_B+vi100_32_pin30_B+vi100_32_pin31_B+vi100_32_pin32_B"; }
}

__PinGroup MainPins_AB {
    __Group = __Expression { __String = "MainPins_A+MainPins_B"; }
}

// assume they will be ganged by 2
__PinGroup GangableMaster_A {
    __Group = __Expression { __String = "gangable_16_pin1_A+gangable_16_pin3_A+gangable_32_pin1_A+gangable_32_pin3_A+gangable_32_pin5_A+gangable_32_pin7_A"; }
}

// assume they will be ganged by 2
__PinGroup GangableMaster_B {
    __Group = __Expression { __String = "gangable_16_pin1_B+gangable_16_pin3_B+gangable_32_pin1_B+gangable_32_pin3_B+gangable_32_pin5_B+gangable_32_pin7_B"; }
}

// assume they will be ganged by 2
__PinGroup GangableMaster_AB {
    __Group = __Expression { __String = "GangableMaster_A+GangableMaster_B"; }
}

// assume they will be ganged by 2
__PinGroup GangableSlave_A {
    __Group = __Expression { __String = "gangable_16_pin2_A+gangable_16_pin4_A+gangable_32_pin2_A+gangable_32_pin4_A+gangable_32_pin6_A+gangable_32_pin8_A"; }
}

// assume they will be ganged by 2
__PinGroup GangableSlave_B {
    __Group = __Expression { __String = "gangable_16_pin2_B+gangable_16_pin4_B+gangable_32_pin2_B+gangable_32_pin4_B+gangable_32_pin6_B+gangable_32_pin8_B"; }
}

// assume they will be ganged by 2
__PinGroup GangableSlave_AB {
    __Group = __Expression { __String = "GangableSlave_A+GangableSlave_B"; }
}

__PinGroup GoodHigherHWMaxConstraintCload_A {
    __Group = __Expression { __String = "good_16_cload_constraint_higher_HW_max_pin_A+good_32_cload_constraint_higher_hw_max_pin_A"; }
}

__PinGroup GoodHigherHWMaxConstraintCload_B {
    __Group = __Expression { __String = "good_16_cload_constraint_higher_HW_max_pin_B+good_32_cload_constraint_higher_hw_max_pin_B"; }
}

__PinGroup GoodHigherHWMaxConstraintCload_AB {
    __Group = __Expression { __String = "GoodHigherHWMaxConstraintCload_A+GoodHigherHWMaxConstraintCload_B"; }
}

__PinGroup GoodMinHigherHWMaxConstraintCload_A {
    __Group = __Expression { __String = "good_16_cload_constraint_good_min_higher_HW_max_pin_A+good_32_cload_constraint_good_min_higher_HW_max_pin_A"; }
}

__PinGroup GoodMinHigherHWMaxConstraintCload_B {
    __Group = __Expression { __String = "good_16_cload_constraint_good_min_higher_HW_max_pin_B+good_32_cload_constraint_good_min_higher_HW_max_pin_B"; }
}

__PinGroup GoodMinHigherHWMaxConstraintCload_AB {
    __Group = __Expression { __String = "GoodMinHigherHWMaxConstraintCload_A+GoodMinHigherHWMaxConstraintCload_B"; }
}

__PinGroup AllVi100 {
    __Group = __Expression { __String = "MainPins_AB+GangableMaster_AB"; }
}

__Bin evDefaultBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}

__SyncTable MySyncTable {
    __SyncRow MySyncRef1 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "trigpin"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "AllVi100"; __Type = PIN; }
    }
    __SyncRow MySyncRefMeasTrigger {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "trigpin"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "AllVi100"; __Type = PIN; }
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

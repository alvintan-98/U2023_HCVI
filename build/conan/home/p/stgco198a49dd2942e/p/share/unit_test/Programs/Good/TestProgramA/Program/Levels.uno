Unison:SyntaxRevision1909.3;

__Levels Level_1 {
    __AlwaysExec = __Expression { __String = "FALSE"; __Type = BOOLEAN; }
    __Column[0] {
        __LevelsColumnType = __VIType;
        __Title = LevelsObj;
        __Group = __Expression { __String = "VIN_3P3"; }
        __ForceValue = __Expression { __String = "vdd_3p3_spec*Vcoef"; }
        __ForceRange = __Expression { __String = "6V"; }
        __MeasureRange = __Expression { __String = "500mA"; }
        __HighClamp = __Expression { __String = "500mA"; }
    }
    __Column[1] {
        __LevelsColumnType = __VIType;
        __Group = __Expression { __String = "VIN_1P2"; }
        __ForceValue = __Expression { __String = "vdd_1p2_spec*Vcoef"; }
        __ForceRange = __Expression { __String = "5V"; }
        __MeasureRange = __Expression { __String = "500mA"; }
        __HighClamp = __Expression { __String = "500mA"; }
    }
    __Column[2] {
        __LevelsColumnType = __VIType;
        __Group = __Expression { __String = "VIN_2P15"; }
        __ForceValue = __Expression { __String = "vdd_2p15_spec*Vcoef"; }
        __ForceRange = __Expression { __String = "6V"; }
        __MeasureRange = __Expression { __String = "500mA"; }
        __HighClamp = __Expression { __String = "500mA"; }
    }
    __Column[3] {
        __LevelsColumnType = __DigitalType;
        __Group = __Expression { __String = "allDigitalPins"; }
        Vil = __Expression { __String = "0V"; }
        Vih = __Expression { __String = "vdd_1p5_spec*Vcoef"; }
        Vol = __Expression { __String = "0.45V"; }
        Voh = __Expression { __String = "vdd_1p5_spec*Vcoef-0.45V"; }
        Vref = __Expression { __String = "vdd_1p5_spec*0.5*Vcoef"; }
        Rlv = __Expression { __String = "175Ohm"; }
        Delay = __Expression { __String = "1ms"; }
    }
}
__Levels Level_2 {
    __AlwaysExec = __Expression { __String = "FALSE"; __Type = BOOLEAN; }
    __Column[0] {
        __LevelsColumnType = __VIType;
        __Group = __Expression { __String = "VIN_3P3"; }
        __ForceValue = __Expression { __String = "vdd_3p3_spec*Vcoef"; }
        __ForceRange = __Expression { __String = "6V"; }
        __MeasureRange = __Expression { __String = "500mA"; }
        __HighClamp = __Expression { __String = "500mA"; }
    }
    __Column[1] {
        __LevelsColumnType = __VIType;
        __Group = __Expression { __String = "VIN_1P2"; }
        __ForceValue = __Expression { __String = "vdd_1p2_spec*Vcoef"; }
        __ForceRange = __Expression { __String = "5V"; }
        __MeasureRange = __Expression { __String = "500mA"; }
        __HighClamp = __Expression { __String = "500mA"; }
    }
    __Column[2] {
        __LevelsColumnType = __VIType;
        __Group = __Expression { __String = "VIN_2P15"; }
        __ForceValue = __Expression { __String = "vdd_2p15_spec*Vcoef"; }
        __ForceRange = __Expression { __String = "6V"; }
        __MeasureRange = __Expression { __String = "500mA"; }
        __HighClamp = __Expression { __String = "500mA"; }
    }
    __Column[3] {
        __LevelsColumnType = __DigitalType;
        __Group = __Expression { __String = "allDigitalPins"; }
        Vil = __Expression { __String = "0V"; }
        Vih = __Expression { __String = "vdd_1p5_spec*Vcoef"; }
        Vol = __Expression { __String = "0.45V"; }
        Voh = __Expression { __String = "vdd_1p5_spec*Vcoef-0.45V"; }
        Vref = __Expression { __String = "vdd_1p5_spec*0.5*Vcoef"; }
        Rlv = __Expression { __String = "175Ohm"; }
        Delay = __Expression { __String = "1ms"; }
    }
}
__Levels Level_3 {
    __AlwaysExec = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
    __Column[0] {
        __LevelsColumnType = __VIType;
        __Group = __Expression { __String = "VIN_3P3"; }
        __ForceValue = __Expression { __String = "vdd_3p3_spec*Vcoef"; }
        __ForceRange = __Expression { __String = "6V"; }
        __MeasureRange = __Expression { __String = "500mA"; }
        __HighClamp = __Expression { __String = "500mA"; }
    }
    __Column[1] {
        __LevelsColumnType = __VIType;
        __Group = __Expression { __String = "VIN_1P2"; }
        __ForceValue = __Expression { __String = "vdd_1p2_spec*Vcoef"; }
        __ForceRange = __Expression { __String = "5V"; }
        __MeasureRange = __Expression { __String = "500mA"; }
        __HighClamp = __Expression { __String = "500mA"; }
    }
    __Column[2] {
        __LevelsColumnType = __DigitalType;
        __Group = __Expression { __String = "allDigitalPins"; }
        Vil = __Expression { __String = "0V"; }
        Vih = __Expression { __String = "vdd_1p5_spec*Vcoef"; }
        Vol = __Expression { __String = "0.45V"; }
        Voh = __Expression { __String = "vdd_1p5_spec*Vcoef-0.45V"; }
        Vref = __Expression { __String = "vdd_1p5_spec*0.5*Vcoef"; }
        Rlv = __Expression { __String = "175Ohm"; }
        Delay = __Expression { __String = "1ms"; }
    }
    __Column[3] {
        __LevelsColumnType = __DCTestType;
        __Title = Force_10V_Meas_5mA;
        __Group = __Expression { __String = "HPVIx_CH_3B_4B { 15.8mA MAX } "; }
        __ForceValue = __Expression { __String = "specV10Val"; }
        __ForceRange = __Expression { __String = "specV10Val"; }
        __MeasureRange = __Expression { __String = "specV10Val/specRChB { MAX 15mA }"; }
        __HighClamp = __Expression { __String = "(specV10Val/specRChB)*MeasRangeMult"; }
        __LowLimit = __Expression { __String = "specV10Val.Min/specRChB.Max - (specI5mRng*Acc_0p1_pct + (specV10Val.Min/specRChB.Max)*Acc_0p1_pct)"; }
        __HighLimit = __Expression { __String = "specV10Val.Max/specRChB.Min + (specI5mRng*Acc_0p1_pct + (specV10Val.Max/specRChB.Min)*Acc_0p1_pct)"; }
    }
}
__Levels Level_4 {
    __AlwaysExec = __Expression { __String = "FALSE"; __Type = BOOLEAN; }
    __Column[0] {
        __LevelsColumnType = __VIType;
        __Group = __Expression { __String = "VIN_3P3"; }
        __ForceValue = __Expression { __String = "vdd_3p3_spec*Vcoef"; }
        __ForceRange = __Expression { __String = "6V"; }
        __MeasureRange = __Expression { __String = "500mA"; }
        __HighClamp = __Expression { __String = "500mA"; }
    }
    __Column[1] {
        __LevelsColumnType = __VIType;
        __Group = __Expression { __String = "VIN_1P2"; }
        __ForceValue = __Expression { __String = "vdd_1p2_spec*Vcoef"; }
        __ForceRange = __Expression { __String = "5V"; }
        __MeasureRange = __Expression { __String = "500mA"; }
        __HighClamp = __Expression { __String = "500mA"; }
    }
    __Column[2] {
        __LevelsColumnType = __VIType;
        __Group = __Expression { __String = "VIN_2P15"; }
        __ForceValue = __Expression { __String = "vdd_2p15_spec*Vcoef"; }
        __ForceRange = __Expression { __String = "6V"; }
        __MeasureRange = __Expression { __String = "500mA"; }
        __HighClamp = __Expression { __String = "500mA"; }
    }
    __Column[3] {
        __LevelsColumnType = __DigitalType;
        __Group = __Expression { __String = "allDigitalPins"; }
        Vil = __Expression { __String = "0V"; }
        Vih = __Expression { __String = "vdd_1p5_spec*Vcoef"; }
        Vol = __Expression { __String = "0.45V"; }
        Voh = __Expression { __String = "vdd_1p5_spec*Vcoef-0.45V"; }
        Vref = __Expression { __String = "vdd_1p5_spec*0.5*Vcoef"; }
        Rlv = __Expression { __String = "175Ohm"; }
        Delay = __Expression { __String = "1ms"; }
    }
}
__Levels Level_5 {
    __AlwaysExec = __Expression { __String = "FALSE"; __Type = BOOLEAN; }
    __Column[0] {
        __LevelsColumnType = __VIType;
        __Group = __Expression { __String = "VIN_3P3"; }
        __ForceValue = __Expression { __String = "vdd_3p3_spec*Vcoef"; }
        __ForceRange = __Expression { __String = "6V"; }
        __MeasureRange = __Expression { __String = "500mA"; }
        __HighClamp = __Expression { __String = "500mA"; }
    }
    __Column[1] {
        __LevelsColumnType = __VIType;
        __Group = __Expression { __String = "VIN_1P2"; }
        __ForceValue = __Expression { __String = "vdd_1p2_spec*Vcoef"; }
        __ForceRange = __Expression { __String = "5V"; }
        __MeasureRange = __Expression { __String = "500mA"; }
        __HighClamp = __Expression { __String = "500mA"; }
    }
    __Column[2] {
        __LevelsColumnType = __VIType;
        __Group = __Expression { __String = "VIN_2P15"; }
        __ForceValue = __Expression { __String = "vdd_2p15_spec*Vcoef"; }
        __ForceRange = __Expression { __String = "6V"; }
        __MeasureRange = __Expression { __String = "500mA"; }
        __HighClamp = __Expression { __String = "500mA"; }
    }
    __Column[3] {
        __LevelsColumnType = __DigitalType;
        __Group = __Expression { __String = "allDigitalPins"; }
        Vil = __Expression { __String = "0V"; }
        Vih = __Expression { __String = "vdd_1p5_spec*Vcoef"; }
        Vol = __Expression { __String = "0.45V"; }
        Delay = __Expression { __String = "1ms"; }
    }
    __Column[4] {
        __LevelsColumnType = __CalibrationType;
        __Title = cal1;
        __Group = __Expression { __String = "P00+P12"; }
        Cal_Vref_Vih = __Expression { __String = "2V"; }
        Cal_Vref_Vil = __Expression { __String = "1V"; }
        Cal_Vih_Vref = __Expression { __String = "2.5V"; }
        Cal_Vil_Vref = __Expression { __String = "500mV"; }
        Cal_Vil_Vih = __Expression { __String = "1.4V"; }
        Cal_Vih_Vil = __Expression { __String = "1.6V"; }
    }
}


__Levels PowerSeqMSLevels {
    __AlwaysExec = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
    __Column[0] {
        __LevelsColumnType = __VIType;
        __Group = __Expression { __String = "P03"; }
        __ForceValue = __Expression { __String = "Site(4V, 3V)"; }
    }
    __Column[1] {
        __LevelsColumnType = __VIType;
        __Group = __Expression { __String = "P04+P05"; }
        ExecSeq = __Expression { __String = "0"; }
        __ForceValue = __Expression { __String = ".5V"; }
        Delay = __Expression { __String = "5ms"; }
    }
    __Column[2] {
        __LevelsColumnType = __SeqPowerType;
        __Group = __Expression { __String = "P06"; }
        ExecSeq = __Expression { __String = "1"; }
        PowerSupply = __Expression { __String = "Site(2V, 1V)"; }
        StepSize = __Expression { __String = ".2V"; }
        StepDelay = __Expression { __String = "3ms"; }
        Delay = __Expression { __String = "6ms"; }
    }
}

__Levels LevelsSerdes {
    __AlwaysExec = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
    __Column[0] {
        __LevelsColumnType = __SerDesType;
        __Title = lv_norm1;
        __Group = __Expression { __String = "All_TX"; }
        Vswing = __Expression { __String = "0.67V"; }
        Vcom = __Expression { __String = "0.5V"; }
    }
}

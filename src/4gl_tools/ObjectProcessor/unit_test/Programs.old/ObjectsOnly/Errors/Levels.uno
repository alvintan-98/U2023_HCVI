Unison:SyntaxRevision1909.3;

__Levels Level_1 {
    __AlwaysExec = __Expression { __String = "FALSE"; __Type = BOOLEAN; }
    __AlwaysExec = __Expression { __String = "FALSE"; __Type = BOOLEAN; }
    __Column[0] {
        __LevelsColumnType = __VIType;
        __Title = Name;
        __Title = Name;
        __Group = __Expression { __String = "VIN_3P3"; }
        __Group = __Expression { __String = "VIN_3P3"; }
        __ForceValue = __Expression { __String = "vdd_3p3_spec*Vcoef"; }
        __ForceValue = __Expression { __String = "vdd_3p3_spec*Vcoef"; }
        __ForceRange = __Expression { __String = "6V"; }
        __ForceRange = __Expression { __String = "6V"; }
        __MeasureRange = __Expression { __String = "500mA"; }
        __MeasureRange = __Expression { __String = "500mA"; }
        __LowLimit = __Expression { __String = "101"; }
        __HighLimit = __Expression { __String = "202"; }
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
         __LevelsColumnType = __VIType;
        __Group = __Expression { __String = "VIN_2P15"; }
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
}

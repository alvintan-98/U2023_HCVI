Unison:SyntaxRevisionU1909.12;
__DeviceSetup Setup1 {
    __Row DS1 {
        __Task = DeviceSetup;
        __Value = __Expression { __String = "&pwr_up_levels"; __Type = EXPR_OBJECT_REF<DeviceSetup>; }
        __Comment = "power up tester levels";
    }
    __Row DS2 {
        __Task = DeviceSetup;
        __Value = __Expression { __String = "&wake_up_routine"; __Type = EXPR_OBJECT_REF<DeviceSetup>; }
        __Comment = "wake up device";
    }
}
__DeviceSetup pwr_up_levels {
    __Row SR1 {
        __Task = SetVoltage;
        __Pins = __Expression { __String = "PwrPins"; __Type = PIN; }
        __Value = __Expression { __String = "2.2V"; __Type = V; }
    }
    __Row SR2 {
        __Task = MaxExpectedVoltage;
        __Pins = __Expression { __String = "PwrPins"; __Type = PIN; }
        __Value = __Expression { __String = "2.5V"; __Type = V; }
    }
    __Row SR3 {
        __Task = MinAllowedCurrent;
        __Pins = __Expression { __String = "PwrPins"; __Type = PIN; }
        __Value = __Expression { __String = "0mA"; __Type = A; }
    }
    __Row SR4 {
        __Task = MaxAllowedCurrent;
        __Pins = __Expression { __String = "PwrPins"; __Type = PIN; }
        __Value = __Expression { __String = "300mA"; __Type = A; }
    }
    __Row SR5 {
        __Task = Vil;
        __Pins = __Expression { __String = "LogicPins"; __Type = PIN; }
        __Value = __Expression { __String = "100mV"; __Type = V; }
    }
    __Row SR6 {
        __Task = Vih;
        __Pins = __Expression { __String = "LogicPins"; __Type = PIN; }
        __Value = __Expression { __String = "2V"; __Type = V; }
    }
    __Row SR7 {
        __Task = Vol;
        __Pins = __Expression { __String = "LogicPins"; __Type = PIN; }
        __Value = __Expression { __String = "500mV"; __Type = V; }
    }
    __Row SR8 {
        __Task = Voh;
        __Pins = __Expression { __String = "LogicPins"; __Type = PIN; }
        __Value = __Expression { __String = "1500mV"; __Type = V; }
    }
    __Row SR11 {
        __Task = Vref;
        __Pins = __Expression { __String = "LogicPins"; __Type = PIN; }
        __Value = __Expression { __String = "1V"; __Type = V; }
    }
    __Row SR12 {
        __Task = Delay;
        __Value = __Expression { __String = "100uS"; __Type = s; }
    }
}
/*
__DeviceSetup wake_up_routine {
    __Row SR1 {
        __Task = RegWrite;
        __Pins = __Expression { __String = "port_1"; __Type = PIN; }
        __Value = __Expression { __String = "'0x44, 0x12, 0x11, 0x10, 0x9'"; }
    }
    __Row SR2 {
        __Task = RegWrite;
        __Pins = __Expression { __String = "port_1"; __Type = PIN; }
        __Value = __Expression { __String = "'0x11, 0x13'"; }
    }
    __Row SR3 {
        __Task = RegWrite;
        __Pins = __Expression { __String = "port_1"; __Type = PIN; }
        __Value = __Expression { __String = "'0x11, 0x10'"; }
    }
    __Row SR4 {
        __Task = RegWrite;
        __Pins = __Expression { __String = "port_2"; __Type = PIN; }
        __Value = __Expression { __String = "'0x08, 0x13'"; }
    }
    __Row SR5 {
        __Task = RegWrite;
        __Pins = __Expression { __String = "port_2"; __Type = PIN; }
        __Value = __Expression { __String = "'0x07, 0x13'"; }
    }
}
*/
__DeviceSetup wake_up_routine {
}
__DeviceSetup Setup2 {
    __Row SR1 {
        __Task = SetVoltage;
        __Pins = __Expression { __String = "PwrPins"; __Type = PIN; }
        __Value = __Expression { __String = "1V"; __Type = V; }
    }
}

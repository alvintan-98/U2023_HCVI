Unison:SyntaxRevisionU1909.12;
__DeviceSetup DeviceSetup_1 {
    __Row SR1 {
        __Task = Vil;
        __Pins = __Expression { __String = "P001"; __Type = PIN; }
        __Value = __Expression { __String = "0V"; __Type = V; }
        __Comment = "Row comment";
    }
    __Row SR2 {
        __Task = Vih;
        __Pins = __Expression { __String = "P001"; __Type = PIN; }
        __Value = __Expression { __String = "3V"; __Type = V; }
    }
    __Row SR3 {
        __Task = Vol;
        __Pins = __Expression { __String = "P001"; __Type = PIN; }
        __Value = __Expression { __String = "0V"; __Type = V; }
    }
    __Row SR4 {
        __Task = Iol;
        __Pins = __Expression { __String = "P001"; __Type = PIN; }
        __Value = __Expression { __String = "0mA"; __Type = A; }
    }
    __Row SR5 {
        __Task = Ioh;
        __Pins = __Expression { __String = "P001"; __Type = PIN; }
        __Value = __Expression { __String = "0mA"; __Type = A; }
    }
}
__DeviceSetup DeviceSetup_2 {
    __Row Tag_1 {
        __Task = DeviceSetup;
        __Value = __Expression { __String = "&DeviceSetup_1"; __Type = EXPR_OBJECT_REF<DeviceSetup>; }
    }
    __Row Tag_2 {
        __Task = Voh;
        __Pins = __Expression { __String = "P001"; __Type = PIN; }
        __Value = __Expression { __String = "2V"; __Type = V; }
    }
}
__DeviceSetup DeviceSetup_3 {
    __Row DS1 {
        __Task = DeviceSetup;
        __Value = __Expression { __String = "&DeviceSetup_2"; __Type = EXPR_OBJECT_REF<DeviceSetup>; }
    }
}
__DeviceSetup DeviceSetup_4 {
    __Row DS1 {
        __Task = DeviceSetup;
        __Value = __Expression { __String = "&DeviceSetup_3"; __Type = EXPR_OBJECT_REF<DeviceSetup>; }
    }
}

__DeviceSetup DeviceSetup_5 {
    __Row DS1 {
        __Task = DeviceSetup;
        __Value = __Expression { __String = "&pwr_up_levels"; __Type = EXPR_OBJECT_REF<DeviceSetup>; }
        __Comment = "power up tester levels";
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
__DeviceSetup DeviceSetup_6 {
    __Row DS1 {
        __Task = DeviceSetup;
        __Value = __Expression { __String = "&pwr_up_levels_with_redundancy"; __Type = EXPR_OBJECT_REF<DeviceSetup>; }
        __Comment = "power up tester levels with redundancy";
    }
    __Row DS3 {
        __Task = DeviceSetup;
        __Value = __Expression { __String = "&pwr_up_levels"; __Type = EXPR_OBJECT_REF<DeviceSetup>; }
        __Comment = "power up tester levels";
    }
}
__DeviceSetup DeviceSetup_7 {
    __Row DS1 {
        __Task = DeviceSetup;
        __Value = __Expression { __String = "&pwr_up_levels_with_function_call"; __Type = EXPR_OBJECT_REF<DeviceSetup>; }
        __Comment = "power up tester levels with redundancy";
    }
    __Row DS3 {
        __Task = DeviceSetup;
        __Value = __Expression { __String = "&pwr_up_levels"; __Type = EXPR_OBJECT_REF<DeviceSetup>; }
        __Comment = "power up tester levels";
    }
    __Row SRY {
        __Task = RemoveSupply;
        __Pins = __Expression { __String = "P001"; __Type = PIN; }
    }
}
__DeviceSetup DeviceSetup_8 {
    __Row DS1 {
        __Task = DeviceSetup;
        __Value = __Expression { __String = "&pwr_up_levels_with_function_call"; __Type = EXPR_OBJECT_REF<DeviceSetup>; }
        __Comment = "power up tester levels with redundancy";
    }
    __Row DS3 {
        __Task = DeviceSetup;
        __Value = __Expression { __String = "&pwr_up_levels"; __Type = EXPR_OBJECT_REF<DeviceSetup>; }
        __Comment = "power up tester levels";
    }
    __Row SRY {
        __Task = RemoveSupply;
        __Pins = __Expression { __String = "P001"; __Type = PIN; }
    }
}
__DeviceSetup pwr_up_levels_with_redundancy {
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
        __Task = SetVoltage;
        __Pins = __Expression { __String = "PwrPins"; __Type = PIN; }
        __Value = __Expression { __String = "2.4V"; __Type = V; }
    }
    __Row SR13 {
        __Task = MaxAllowedCurrent;
        __Pins = __Expression { __String = "PwrPins"; __Type = PIN; }
        __Value = __Expression { __String = "150mA"; __Type = A; }
    }
    __Row SR14 {
        __Task = Vol;
        __Pins = __Expression { __String = "LogicPins"; __Type = PIN; }
        __Value = __Expression { __String = "250mV"; __Type = V; }
    }
    __Row SRX {
        __Task = Delay;
        __Value = __Expression { __String = "100uS"; __Type = s; }
    }
}
__DeviceSetup pwr_up_levels_with_overlap {
    __Row SR1 {
        __Task = SetVoltage;
        __Pins = __Expression { __String = "PwrPins"; __Type = PIN; }
        __Value = __Expression { __String = "2.2V"; __Type = V; }
    }
    __Row SR2 {
        __Task = MaxExpectedCurrent;
        __Pins = __Expression { __String = "PwrPins"; __Type = PIN; }
        __Value = __Expression { __String = "2.5V"; __Type = A; }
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
        __Task = SetVoltage;
        __Pins = __Expression { __String = "PwrPins"; __Type = PIN; }
        __Value = __Expression { __String = "2.4V"; __Type = V; }
    }
    __Row SR13 {
        __Task = MaxExpectedCurrent;
        __Pins = __Expression { __String = "PwrPins"; __Type = PIN; }
        __Value = __Expression { __String = "150mA"; __Type = A; }
    }
    __Row SR14 {
        __Task = Vol;
        __Pins = __Expression { __String = "LogicPins"; __Type = PIN; }
        __Value = __Expression { __String = "250mV"; __Type = V; }
    }
    __Row SR12_temp {
        __Task = MaxExpectedVoltage;
        __Pins = __Expression { __String = "PwrPins"; __Type = PIN; }
        __Value = __Expression { __String = "2.4V"; __Type = V; }
    }
    __Row SRX {
        __Task = Delay;
        __Value = __Expression { __String = "100uS"; __Type = s; }
    }
}
__DeviceSetup pwr_up_levels_with_function_call {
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
        __Task = SetVoltage;
        __Pins = __Expression { __String = "PwrPins"; __Type = PIN; }
        __Value = __Expression { __String = "2.4V"; __Type = V; }
    }
    __Row SR13 {
        __Task = MaxAllowedCurrent;
        __Pins = __Expression { __String = "PwrPins"; __Type = PIN; }
        __Value = __Expression { __String = "150mA"; __Type = A; }
    }
    __Row SR14 {
        __Task = Vol;
        __Pins = __Expression { __String = "LogicPins"; __Type = PIN; }
        __Value = __Expression { __String = "250mV"; __Type = V; }
    }
    __Row SRX {
        __Task = FunctionCall;
        __Value = __Expression { __String = "&MyFunctionCall"; __Type = EXPR_OBJECT_REF<FunctionCall>; }
    }
}
__DeviceSetup pwr_up_levels_with_bad_function_call {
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
        __Task = SetVoltage;
        __Pins = __Expression { __String = "PwrPins"; __Type = PIN; }
        __Value = __Expression { __String = "2.4V"; __Type = V; }
    }
    __Row SR13 {
        __Task = MaxAllowedCurrent;
        __Pins = __Expression { __String = "PwrPins"; __Type = PIN; }
        __Value = __Expression { __String = "150mA"; __Type = A; }
    }
    __Row SR14 {
        __Task = Vol;
        __Pins = __Expression { __String = "LogicPins"; __Type = PIN; }
        __Value = __Expression { __String = "250mV"; __Type = V; }
    }
    __Row SRX {
        __Task = FunctionCall;
        __Value = __Expression { __String = "MyFunctionCall"; __Type = STRING; }
    }
}
__DeviceSetup DeviceSetup_9 {
    __Row SR1 {
        __Task = Delay;
        __Pins = __Expression { __String = "P001"; __Type = PIN; }
        __Value = __Expression { __String = "0s"; __Type = S; }
        __Comment = "Row comment";
    }
    __Row SR2 {
        __Task = Delay;
        __Value = __Expression { __String = "3s"; __Type = S; }
    }
    __Row SR3 {
        __Task = Delay;
        __Value = __Expression { __String = "0s"; __Type = S; }
    }
}
__DeviceSetup DeviceSetup_10 {
    __Row Tag_1 {
        __Task = DeviceSetup;
        __Value = __Expression { __String = "&DeviceSetup_9"; __Type = EXPR_OBJECT_REF<DeviceSetup>; }
    }
    __Row Tag_2 {
        __Task = Delay;
        __Value = __Expression { __String = "2s"; __Type = S; }
    }
}
__DeviceSetup DeviceSetup_11 {
    __Row SR1 {
        __Task = SetVoltage;
        __Value = __Expression { __String = "2.2V"; __Type = V; }
    }
    __Row SR2 {
        __Task = MaxExpectedVoltage;
        __Value = __Expression { __String = "2.5V"; __Type = V; }
    }
    __Row SR3 {
        __Task = MinAllowedCurrent;
        __Value = __Expression { __String = "0mA"; __Type = A; }
    }
    __Row SR4 {
        __Task = MaxAllowedCurrent;
        __Value = __Expression { __String = "300mA"; __Type = A; }
    }
    __Row SR5 {
        __Task = Vil;
        __Value = __Expression { __String = "100mV"; __Type = V; }
    }
    __Row SR6 {
        __Task = Vih;
        __Value = __Expression { __String = "2V"; __Type = V; }
    }
    __Row SR7 {
        __Task = Vol;
        __Value = __Expression { __String = "500mV"; __Type = V; }
    }
}
__DeviceSetup DeviceSetup_12 {
    __Row SR8 {
        __Task = Voh;
        __Pins = __Expression { __String = "LogicPins"; __Type = PIN; }
    }
    __Row SR11 {
        __Task = Vref;
        __Pins = __Expression { __String = "LogicPins"; __Type = PIN; }
    }
    __Row SR12 {
        __Task = SetVoltage;
        __Pins = __Expression { __String = "PwrPins"; __Type = PIN; }
    }
    __Row SR13 {
        __Task = MaxAllowedCurrent;
        __Pins = __Expression { __String = "PwrPins"; __Type = PIN; }
    }
    __Row SR14 {
        __Task = Vol;
        __Pins = __Expression { __String = "LogicPins"; __Type = PIN; }
    }
    __Row SR12_temp {
        __Task = MaxExpectedVoltage;
        __Pins = __Expression { __String = "PwrPins"; __Type = PIN; }
        __Value = __Expression { __String = "2V"; __Type = V; }
    }
}
__DeviceSetup DeviceSetup_13 {
    __Row SR13 {
        __Task = KeepAlivePattern;
        __Pins = __Expression { __String = ""; __Type = PIN; }
        __Value = __Expression { __String = "'KspPattern1'"; __Type = STRING; }
    }
    __Row SR14 {
        __Task = ExecutePattern;
        __Pins = __Expression { __String = ""; __Type = PIN; }
        __Value = __Expression { __String = "'Pattern1'"; __Type = STRING; }
    }
    __Row SR15 {
        __Task = HaltPattern;
        __Pins = __Expression { __String = ""; __Type = PIN; }
        __Value = __Expression { __String = ""; __Type = V; }
    }
}
__DeviceSetup DeviceSetup_A {
    __Row AR1 {
        __Task = Vil;
        __Pins = __Expression { __String = "AllIns"; __Type = PIN; }
        __Value = __Expression { __String = "vil"; __Type = V; }
        __Comment = "Row comment";
    }
    __Row AR2 {
        __Task = Vih;
        __Pins = __Expression { __String = "AllIns"; __Type = PIN; }
        __Value = __Expression { __String = "vih"; __Type = V; }
    }
    __Row AR3 {
        __Task = Vol;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __Value = __Expression { __String = "vol"; __Type = V; }
    }
}
__DeviceSetup DeviceSetup_B {
    __Row BR1 {
        __Task = DeviceSetup;
        __Value = __Expression { __String = "&DeviceSetup_A"; __Type = EXPR_OBJECT_REF<DeviceSetup>; }
    }
    __Row BR2 {
        __Task = DriveMode;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __Value = __Expression { __String = "DS_DriveMode:Pattern"; __Type = DS_DriveMode:; }
    }
    __Row BR3 {
        __Task = LoadMode;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __Value = __Expression { __String = "DS_LoadMode:Off"; __Type = DS_LoadMode:; }
    }
}
__DeviceSetup DeviceSetup_C {
    __Row BR1 {
        __Task = DeviceSetup;
        __Value = __Expression { __String = "&DeviceSetup_B"; __Type = EXPR_OBJECT_REF<DeviceSetup>; }
    }
    __Row BR2 {
        __Task = DriveMode;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __Value = __Expression { __String = "DS_DriveMode:Pattern"; __Type = DS_DriveMode:; }
    }
    __Row BR3 {
        __Task = LoadMode;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __Value = __Expression { __String = "DS_LoadMode:Off"; __Type = DS_LoadMode:; }
    }
}
__DeviceSetup DeviceSetup_ViFaults {
    __Row SR0 {
        __Task = RemoveSupply;
        __Pins = __Expression { __String = "P000"; __Type = PIN; }
        __Comment = "RemoveSupply to conflict with SetVoltage.";
    }
    __Row SR1 {
        __Task = SetVoltage;
        __Pins = __Expression { __String = "P000"; __Type = PIN; }
        __Value = __Expression { __String = "0V"; }
        __Comment = "SetVoltage to conflict with RemoveSupply.";
    }
    __Row SR2 {
        __Task = SetVoltage;
        __Pins = __Expression { __String = "P001"; __Type = PIN; }
        __Value = __Expression { __String = "0V"; }
        __Comment = "SetVoltage to conflict with RemoveSupply.";
    }
    __Row SR3 {
        __Task = RemoveSupply;
        __Pins = __Expression { __String = "P001"; __Type = PIN; }
        __Comment = "RemoveSupply to conflict with SetVoltage.";
    }
    __Row SR4 {
        __Task = RemoveSupply;
        __Pins = __Expression { __String = "P002"; __Type = PIN; }
        __Comment = "RemoveSupply to conflict with SetCurrent.";
    }
    __Row SR5 {
        __Task = SetCurrent;
        __Pins = __Expression { __String = "P002"; __Type = PIN; }
        __Value = __Expression { __String = "0A"; }
        __Comment = "SetCurrent to conflict with RemoveSupply.";
    }
    __Row SR6 {
        __Task = SetCurrent;
        __Pins = __Expression { __String = "P003"; __Type = PIN; }
        __Value = __Expression { __String = "0A"; }
        __Comment = "SetCurrent to conflict with RemoveSupply.";
    }
    __Row SR7 {
        __Task = RemoveSupply;
        __Pins = __Expression { __String = "P003"; __Type = PIN; }
        __Comment = "RemoveSupply to conflict with SetCurrent.";
    }
    __Row SR8 {
        __Task = RemoveSupply;
        __Pins = __Expression { __String = "P004"; __Type = PIN; }
        __Comment = "RemoveSupply to conflict with ChangeVoltage.";
    }
    __Row SR11 {
        __Task = RemoveSupply;
        __Pins = __Expression { __String = "P005"; __Type = PIN; }
        __Comment = "RemoveSupply to conflict with ChangeVoltage.";
    }
    __Row SR12 {
        __Task = RemoveSupply;
        __Pins = __Expression { __String = "P006"; __Type = PIN; }
        __Comment = "RemoveSupply to conflict with ChangeCurrent.";
    }
    __Row SR15 {
        __Task = RemoveSupply;
        __Pins = __Expression { __String = "P007"; __Type = PIN; }
        __Comment = "RemoveSupply to conflict with ChangeCurrent.";
    }
    __Row SR16 {
        __Task = SetVoltage;
        __Pins = __Expression { __String = "P008"; __Type = PIN; }
        __Value = __Expression { __String = "0V"; }
        __Comment = "SetVoltage to conflict with ChangeVoltage.";
    }
    __Row SR19 {
        __Task = SetVoltage;
        __Pins = __Expression { __String = "P009"; __Type = PIN; }
        __Value = __Expression { __String = "0V"; }
        __Comment = "SetVoltage to conflict with ChangeVoltage.";
    }
    __Row SR20 {
        __Task = SetVoltage;
        __Pins = __Expression { __String = "P010"; __Type = PIN; }
        __Value = __Expression { __String = "0V"; }
        __Comment = "SetVoltage to conflict with ChangeCurrent.";
    }
    __Row SR23 {
        __Task = SetVoltage;
        __Pins = __Expression { __String = "P011"; __Type = PIN; }
        __Value = __Expression { __String = "0V"; }
        __Comment = "SetVoltage to conflict with ChangeCurrent.";
    }
    __Row SR24 {
        __Task = SetCurrent;
        __Pins = __Expression { __String = "P012"; __Type = PIN; }
        __Value = __Expression { __String = "0A"; }
        __Comment = "SetCurrent to conflict with ChangeVoltage.";
    }
    __Row SR27 {
        __Task = SetCurrent;
        __Pins = __Expression { __String = "P013"; __Type = PIN; }
        __Value = __Expression { __String = "0A"; }
        __Comment = "SetCurrent to conflict with ChangeVoltage.";
    }
    __Row SR28 {
        __Task = SetCurrent;
        __Pins = __Expression { __String = "P014"; __Type = PIN; }
        __Value = __Expression { __String = "0A"; }
        __Comment = "SetCurrent to conflict with ChangeCurrent.";
    }
    __Row SR31 {
        __Task = SetCurrent;
        __Pins = __Expression { __String = "P015"; __Type = PIN; }
        __Value = __Expression { __String = "0A"; }
        __Comment = "SetCurrent to conflict with ChangeCurrent.";
    }
    __Row SR32 {
        __Task = MaxExpectedCurrent;
        __Pins = __Expression { __String = "P016"; __Type = PIN; }
        __Value = __Expression { __String = "0A"; }
        __Comment = "MaxExpectedCurrent to conflict with SetVoltage.";
    }
    __Row SR33 {
        __Task = SetVoltage;
        __Pins = __Expression { __String = "P016"; __Type = PIN; }
        __Value = __Expression { __String = "0V"; }
        __Comment = "SetVoltage to conflict with MaxExpectedCurrent.";
    }
    __Row SR34 {
        __Task = SetVoltage;
        __Pins = __Expression { __String = "P017"; __Type = PIN; }
        __Value = __Expression { __String = "0V"; }
        __Comment = "SetVoltage to conflict with MaxExpectedCurrent.";
    }
    __Row SR35 {
        __Task = MaxExpectedCurrent;
        __Pins = __Expression { __String = "P017"; __Type = PIN; }
        __Value = __Expression { __String = "0A"; }
        __Comment = "MaxExpectedCurrent to conflict with SetVoltage.";
    }
    __Row SR36 {
        __Task = MaxExpectedCurrent;
        __Pins = __Expression { __String = "P018"; __Type = PIN; }
        __Value = __Expression { __String = "0A"; }
        __Comment = "MaxExpectedCurrent to conflict with ChangeVoltage.";
    }
    __Row SR39 {
        __Task = MaxExpectedCurrent;
        __Pins = __Expression { __String = "P019"; __Type = PIN; }
        __Value = __Expression { __String = "0A"; }
        __Comment = "MaxExpectedCurrent to conflict with ChangeVoltage.";
    }
    __Row SR40 {
        __Task = MaxExpectedVoltage;
        __Pins = __Expression { __String = "P020"; __Type = PIN; }
        __Value = __Expression { __String = "0V"; }
        __Comment = "MaxExpectedVoltage to conflict with SetCurrent.";
    }
    __Row SR41 {
        __Task = SetCurrent;
        __Pins = __Expression { __String = "P020"; __Type = PIN; }
        __Value = __Expression { __String = "0A"; }
        __Comment = "SetCurrent to conflict with MaxExpectedVoltage.";
    }
    __Row SR42 {
        __Task = SetCurrent;
        __Pins = __Expression { __String = "P021"; __Type = PIN; }
        __Value = __Expression { __String = "0A"; }
        __Comment = "SetCurrent to conflict with MaxExpectedVoltage.";
    }
    __Row SR43 {
        __Task = MaxExpectedVoltage;
        __Pins = __Expression { __String = "P021"; __Type = PIN; }
        __Value = __Expression { __String = "0V"; }
        __Comment = "MaxExpectedVoltage to conflict with SetCurrent.";
    }
    __Row SR44 {
        __Task = MaxExpectedVoltage;
        __Pins = __Expression { __String = "P022"; __Type = PIN; }
        __Value = __Expression { __String = "0V"; }
        __Comment = "MaxExpectedVoltage to conflict with ChangeCurrent.";
    }
    __Row SR47 {
        __Task = MaxExpectedVoltage;
        __Pins = __Expression { __String = "P023"; __Type = PIN; }
        __Value = __Expression { __String = "0V"; }
        __Comment = "MaxExpectedVoltage to conflict with ChangeCurrent.";
    }
    __Row SR48 {
        __Task = SetVoltage;
        __Pins = __Expression { __String = "P024"; __Type = PIN; }
        __Value = __Expression { __String = "0V"; }
        __Comment = "SetVoltage to conflict with SetCurrent.";
    }
    __Row SR49 {
        __Task = SetCurrent;
        __Pins = __Expression { __String = "P024"; __Type = PIN; }
        __Value = __Expression { __String = "0A"; }
        __Comment = "SetCurrent to conflict with SetVoltage.";
    }
    __Row SR50 {
        __Task = SetCurrent;
        __Pins = __Expression { __String = "P025"; __Type = PIN; }
        __Value = __Expression { __String = "0A"; }
        __Comment = "SetCurrent to conflict with SetVoltage.";
    }
    __Row SR51 {
        __Task = SetVoltage;
        __Pins = __Expression { __String = "P025"; __Type = PIN; }
        __Value = __Expression { __String = "0V"; }
        __Comment = "SetVoltage to conflict with SetCurrent.";
    }
    __Row SR52_temp {
        __Task = MaxExpectedVoltage;
        __Pins = __Expression { __String = "P000+P001+P008+P009+P010+P011+P016+P017"; __Type = PIN; }
        __Value = __Expression { __String = "0V"; }
        __Comment = "To not get error on SetVoltage missing MaxExpectedVoltage. Error for P024+P0025 only.";
    }
    __Row SR53_temp {
        __Task = MaxExpectedCurrent;
        __Pins = __Expression { __String = "P002+P003+P012+P013+P014+P015+P020+P021"; __Type = PIN; }
        __Value = __Expression { __String = "0A"; }
        __Comment = "To not get error on SetCurrent missing MaxExpectedCurrent. Error for P0024+P025 only.";
    }
}

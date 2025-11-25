Unison:SyntaxRevisionU1909.15;
__DeviceSetup DeviceSetup_1 {
    __Row SR1 {
        __Task = SetVoltage;
        __Pins = __Expression { __String = "Pin_1"; __Type = PIN; }
        __Value = __Expression { __String = "0V"; }
        __Comment = "Row comment";
    }
    __Row SR2 {
        __Task = SetVoltage;
        __Pins = __Expression { __String = "PwrPins"; __Type = PIN; }
        __Value = __Expression { __String = "2.2V"; }
    }
    __Row SR3 {
        __Task = MaxExpectedVoltage;
        __Pins = __Expression { __String = "PwrPins"; __Type = PIN; }
        __Value = __Expression { __String = "2.5V"; }
    }
}

__DeviceSetup DeviceSetup_2 {
    __Row Tag_1 {
        __Task = DeviceSetup;
        __Value = __Expression { __String = "&DeviceSetup_1"; }
        __Comment = "Reference DeviceSetup_1";
    }
}

__DeviceSetup DeviceSetup_3 {
    __Row DS1 {
        __Task = DeviceSetup;
        __Value = __Expression { __String = "&DeviceSetup_2"; }
    }
}

__DeviceSetup DeviceSetup_4 {
    __Row DS1 {
        __Task = DeviceSetup;
        __Value = __Expression { __String = "&DeviceSetup_3"; }
    }
}

__DeviceSetup DeviceSetup_5 {
    __Row DS1 {
        __Task = DeviceSetup;
        __Value = __Expression { __String = "&pwr_up_levels"; }
        __Comment = "power up tester levels";
    }
    __Row DS2 {
        __Task = DeviceSetup;
        __Value = __Expression { __String = "&wake_up_routine"; }
        __Comment = "wake up device";
    }
}
__DeviceSetup pwr_up_levels {
    __Row SR1 {
        __Task = SetVoltage;
        __Pins = __Expression { __String = "PwrPins"; __Type = PIN; }
        __Value = __Expression { __String = "'2.2V'"; }
        __Comment = "Comment1";
    }
    __Row SR2 {
        __Task = MaxExpectedVoltage;
        __Pins = __Expression { __String = "PwrPins"; __Type = PIN; }
        __Value = __Expression { __String = "'2.5V'"; }
    }
    __Row SR3 {
        __Task = MinAllowedCurrent;
        __Pins = __Expression { __String = "PwrPins"; __Type = PIN; }
        __Value = __Expression { __String = "'0mA'"; }
        __Comment = "Comment2";
    }
    __Row SR4 {
        __Task = MaxAllowedCurrent;
        __Pins = __Expression { __String = "PwrPins"; __Type = PIN; }
        __Value = __Expression { __String = "'300mA'"; }
    }
    __Row SR5 {
        __Task = Vil;
        __Pins = __Expression { __String = "LogicPins"; __Type = PIN; }
        __Value = __Expression { __String = "'100mV'"; }
        __Comment = "Comment3";
    }
    __Row SR6 {
        __Task = Vih;
        __Pins = __Expression { __String = "LogicPins"; __Type = PIN; }
        __Value = __Expression { __String = "'2V'"; }
    }
    __Row SR7 {
        __Task = Vol;
        __Pins = __Expression { __String = "LogicPins"; __Type = PIN; }
        __Value = __Expression { __String = "'500mV'"; }
        __Comment = "Comment4";
    }
    __Row SR8 {
        __Task = Voh;
        __Pins = __Expression { __String = "LogicPins"; __Type = PIN; }
        __Value = __Expression { __String = "'1500mV'"; }
    }
    __Row SR11 {
        __Task = Vref;
        __Pins = __Expression { __String = "LogicPins"; __Type = PIN; }
        __Value = __Expression { __String = "'1V'"; }
        __Comment = "Comment6";
    }
}
__DeviceSetup wake_up_routine {
    __Row SR1 {
        __Task = SetVoltage;
        __Pins = __Expression { __String = "port_1"; __Type = PIN; }
        __Value = __Expression { __String = "0V"; }
    }
    __Row SR2 {
        __Task = SetVoltage;
        __Pins = __Expression { __String = "port_1"; __Type = PIN; }
        __Value = __Expression { __String = "0V"; }
    }
    __Row SR3 {
        __Task = SetVoltage;
        __Pins = __Expression { __String = "port_1"; __Type = PIN; }
        __Value = __Expression { __String = "0V"; }
    }
    __Row SR4 {
        __Task = SetVoltage;
        __Pins = __Expression { __String = "port_2"; __Type = PIN; }
        __Value = __Expression { __String = "0V"; }
    }
    __Row SR5 {
        __Task = SetVoltage;
        __Pins = __Expression { __String = "port_2"; __Type = PIN; }
        __Value = __Expression { __String = "0V"; }
    }
    __Row SR6 {
        __Task = DeviceSetup;
        __Value = __Expression { __String = "&DeviceSetup_1"; }
    }
}
__FunctionCall Execute_Test_Pass {
    __Function = functionCall;
    param = __Expression { __String = "1234"; }
}
__FunctionCall Execute_Test_Fail {
    __Function = functionCall;
    param = __Expression { __String = "-1234"; }
}
__DeviceSetup DS_Function_Call_Test {
    __Row DS0 {
        __Task = FunctionCall;
        __Value = __Expression { __String = "&Execute_Test_Pass"; __Type = EXPR_OBJECT_REF<FunctionCall>; }
        __Comment = "Execute Test";
    }
    __Row DS1 {
        __Task = FunctionCall;
        __Value = __Expression { __String = "&Execute_Test_Fail"; __Type = EXPR_OBJECT_REF<FunctionCall>; }
        __Comment = "Execute Test Fail";
    }
}
__PinType Null_PinType {
    __Type = NullPin;
}
__AdapterBoard BinBoard {
    __Pin { __Name = Pin_1; __XCoord = (0,0); __Shape = 0; __PinType = Null_PinType; 
		__Connection[0] { }
    }
    __Pin { __Name = Pin_2; __XCoord = (0,0); __Shape = 0; __PinType = Null_PinType; 
        __Connection[0] { }
    }
    __Pin { __Name = PwrPins; __XCoord = (0,0); __Shape = 0; __PinType = Null_PinType; 
        __Connection[0] { }
    }
    __Pin { __Name = LogicPins; __XCoord = (0,0); __Shape = 0; __PinType = Null_PinType; 
        __Connection[0] { }
    }
    __Pin { __Name = port_1; __XCoord = (0,0); __Shape = 0; __PinType = Null_PinType; 
        __Connection[0] { }
    }
    __Pin { __Name = port_2; __XCoord = (0,0); __Shape = 0; __PinType = Null_PinType; 
        __Connection[0] { }
    }
}
__TestProg BinInterfaceTest {
    __ParamCheck = 0;
    __AdapterBoard = BinBoard;
    __CollectTestSummaryInfo = __True;
    __FunctionalFails = 1;
    __LotTypeSummary = "Lot";
    __ReportSummary = "Final";
    __ShowAllExecTime = __False;
}

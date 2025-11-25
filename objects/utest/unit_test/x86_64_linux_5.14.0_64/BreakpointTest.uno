Unison:SyntaxRevisionU1909.12;

// diana, 2/23/10
// I originally had a 5 site AdapterBoard that I copied out of C8086, but that caused 
// a warning at load time. I replacee the entire contents of this file with 
// an AdapterBoard I got from one of Mark's demo programs that I then modifed to reduce
// it to 5 sites.


__PinType null_pt {
    __Type = NullPin;
}
__PinType pit_pt {
    __Type = VIPin;
}
__PinType pwt_pt {
    __Type = DigitalPin;
}
__PinGroup PwrPins {
    __Group = __Expression { __String = "P000+P001"; }
}
__PinGroup LogicPins {
    __Group = __Expression { __String = "P002+P003"; }
}
__AdapterBoard Site5 {
    __Pin { __Name = P000; __XCoord = (600,120); __Shape = 16; __PinType = pit_pt; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_1; __SlotChannel[2] = Slot2.VI_2; __SlotChannel[3] = Slot2.VI_6; }
    }
    __Pin { __Name = P001; __XCoord = (600,120); __Shape = 16; __PinType = pit_pt; 
        __Connection[0] { __Instrument { "OVI" }; __SlotChannel[1] = Slot2.VI_3; __SlotChannel[2] = Slot2.VI_4; __SlotChannel[3] = Slot2.VI_5; }
    }
    __Pin { __Name = P002; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; __SlotChannel[2] = Slot19.DP_1; __SlotChannel[3] = Slot20.DP_2; }
    }
    __Pin { __Name = P003; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_3; __SlotChannel[2] = Slot19.DP_4; __SlotChannel[3] = Slot20.DP_5; }
    }
    __MaxSite = 3;
}
__TestProg NeedToSpecifyActive {
        __AdapterBoard = Site5;
}
__SubFlow PassSubFlow {
    __TestGroup PassingTest {
        __XCoord = (437,59);
        __Port[0] {
            __PortPosition = 90;
        }
        __Port[1] {
            __PortPosition = 181;
        }
        __InputPosition = 277;
        __TestID = "2000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = InstalledSureTestMid;
                    __ArrayOfGroup {
                        __ArrayOf = Enable;
                        __ArrayOf = Pins;
                        __ArrayOf = NumAverages;
                        __ArrayOf = RpResults;
                        __ArrayOf = Value;
                        __ArrayOf = Result;
                        __ArrayOf = Comments;
                        __Row MyRow {
                            Enable = __Expression { __String = "TRUE"; }
                            NumAverages = __Expression { __String = "2"; }
                            Comments = __Expression { __String = "'My RP1'"; }
                            Enable = __Expression { __String = ""; }
                        }
                        __Row MyOtherRow {
                            Enable = __Expression { __String = "TRUE"; }
                            NumAverages = __Expression { __String = "4"; }
                            Comments = __Expression { __String = "'Blank row'"; }
                            Enable = __Expression { __String = ""; }
                        }
                    }
                }
            }
        }
    }
    __Node FlowNode_0 {
        __XCoord = (633,85);
        __InputPosition = 275;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = PassBin;
    }
    __Node FlowNode_1 {
        __XCoord = (526,203);
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = FailBin;
    }
    __StartNode = PassingTest;
    __PortConnections {
        PassingTest __Port[0] = FlowNode_0;
        PassingTest __Port[1] = FlowNode_1;
    }
}

__DeviceSetup pwr_up_levels {
    __Row SR1 {
        __Task = SetVoltage;
        __Pins = __Expression { __String = "PwrPins"; __Type = PIN; }
        __Value = __Expression { __String = "2.2V"; }
    }
    __Row SR2 {
        __Task = MaxExpectedVoltage;
        __Pins = __Expression { __String = "PwrPins"; __Type = PIN; }
        __Value = __Expression { __String = "2.5V"; }
    }
    __Row SR3 {
        __Task = MinAllowedCurrent;
        __Pins = __Expression { __String = "PwrPins"; __Type = PIN; }
        __Value = __Expression { __String = "0mA"; }
    }
    __Row SR4 {
        __Task = MaxAllowedCurrent;
        __Pins = __Expression { __String = "PwrPins"; __Type = PIN; }
        __Value = __Expression { __String = "300mA"; }
    }
    __Row SR5 {
        __Task = Vil;
        __Pins = __Expression { __String = "LogicPins"; __Type = PIN; }
        __Value = __Expression { __String = "100mV"; }
    }
    __Row SR12 {
        __Task = Delay;
        __Value = __Expression { __String = "100uS"; }
    }
    __Row SR6 {
        __Task = Vih;
        __Pins = __Expression { __String = "LogicPins"; __Type = PIN; }
        __Value = __Expression { __String = "2V"; }
    }
    __Row SR7 {
        __Task = Vol;
        __Pins = __Expression { __String = "LogicPins"; __Type = PIN; }
        __Value = __Expression { __String = "500mV"; }
    }
    __Row SR8 {
        __Task = Voh;
        __Pins = __Expression { __String = "LogicPins"; __Type = PIN; }
        __Value = __Expression { __String = "1500mV"; }
    }
    __Row SR11 {
        __Task = Vref;
        __Pins = __Expression { __String = "LogicPins"; __Type = PIN; }
        __Value = __Expression { __String = "1V"; }
    }
}

__DeviceSetup DeviceSetup_7 {
    __Row DS3 {
        __Task = DeviceSetup;
        __Value = __Expression { __String = "&pwr_up_levels"; }
        __Comment = "power up tester levels";
    }
    __Row SRY {
        __Task = RemoveSupply;
        __Pins = __Expression { __String = "P001"; __Type = PIN; }
    }
}

__Flow DeviceSetupTestFlow {
    OnStart = DeviceSetupTestSubFlow;
    OnReset = evDefaultReset;
    __LoopNotify = __False;
}

__SubFlow DeviceSetupTestSubFlow {
    __TestGroup DeviceSetupTestGroup {
        __XCoord = (404,325);
        __Port[0] {
            __PortPosition = 90;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 277;
        __TestID = "6000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = InstalledSureTestMid;
                    __ArrayOfGroup {
                        __ArrayOf = Enable;
                        __ArrayOf = Pins;
                        __ArrayOf = NumAverages;
                        __ArrayOf = RpResults;
                        __ArrayOf = Value;
                        __ArrayOf = Result;
                        __ArrayOf = Comments;
                        __Row MyRow {
                            Enable = __Expression { __String = "TRUE"; }
                            NumAverages = __Expression { __String = "2"; }
                            Comments = __Expression { __String = "'My RP1'"; }
                            Enable = __Expression { __String = ""; }
                        }
                        __Row MyOtherRow {
                            Enable = __Expression { __String = "TRUE"; }
                            NumAverages = __Expression { __String = "4"; }
                            Comments = __Expression { __String = "'Blank row'"; }
                            Enable = __Expression { __String = ""; }
                        }
                    }
                }
                __Setup = __DeviceSetup {
                    __Row DS1 {
                        __Task = DeviceSetup;
                        __Value = __Expression { __String = "&pwr_up_levels"; }
                    }
                }

                __ExitSetup = __DeviceSetup {
                    __Row DS1 {
                        __Task = DeviceSetup;
                        __Value = __Expression { __String = "&DeviceSetup_7"; }
                    }
                }

            }
        }
    }
    __StartNode = DeviceSetupTestGroup;
}

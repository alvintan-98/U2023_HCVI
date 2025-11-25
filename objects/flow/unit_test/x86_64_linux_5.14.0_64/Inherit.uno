Unison:SyntaxRevisionU1909.12;
__SubFlow Start {
    __TestGroup UTest3 {
        __XCoord = (120,120);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __TestID = "7000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Inherit = UTest2;
            __PortAction[0] = __Expression { __String = "ResetCounter(0)"; }
            __Block[1] = {
                __Title = Block_1;
                __TestMethod {
                    __Name = Method1;
                    FVal = __Expression { __String = "3V"; }
                }
                __ResultsProcessing {
                }
            }
        }
    }
    __TestGroup UTest2 {
        __XCoord = (20,120);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __TestID = "6000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Inherit = UTest1;
            __Entry[0] = EntryFunc2;
            __PortExpression[1] = __Expression { __String = "FALSE"; }
            __Block[1] = {
                __Title = Block_1;
                __TestMethod {
                    __Name = Method1;
                    FVal = __Expression { __String = "2V"; }
                }
                __ResultsProcessing {
                }
            }
        }
    }
    __TestGroup UTest1 {
        __XCoord = (20,20);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __TestID = "5000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Entry[0] = EntryFunc1;
            __Exit[0] = ExitFunc1;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __PortAction[0] = __Expression { __String = "ResetCounter(1)"; }
            __GlobalResult = __Expression { __String = "TM_RESULT:TM_PASS"; __Type = TM_RESULT:; }
            __Block[0] = {
                __Title = Block_0;
                __TestMethod {
                    __Name = Method0;
                    Val = __Expression { __String = "0"; }
                }
            }
            __Block[1] = {
                __Title = Block_1;
                __TestMethod {
                    __Name = Method1;
                    FVal = __Expression { __String = "1V"; }
                    BVal = __Expression { __String = "TRUE"; }
                }
                __ResultsProcessing RP1 {
                    __Name = resultsProcessingFunction;
                    myFloat = __Expression { __String = "4"; }
                    myInt = __Expression { __String = "8"; }
                    __Comment = "ResultsProcessing function.";
                }
            }
        }
    }
    __Node GoodDUT {
        __XCoord = (181,202);
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = Pass;
    }
    __Node BadDUT {
        __XCoord = (45,200);
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = Fail;
    }
    __TestGroup DianaTest1 {
        __XCoord = (20,20);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __TestID = "5000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Entry[0] = EntryFunc1;
            __Exit[0] = ExitFunc1;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block_0;
                __TestMethod {
                    __Name = DianaMethod1;
                    Float1 = __Expression { __String = "100V"; }
                    Bool1 = __Expression { __String = "TRUE"; }
                    String1 = __Expression { __String = "'foo'"; }
                    __ArrayOfGroup {
                        __ArrayOf = FloatArrayOf;
                        __Row  {
                            FloatArrayOf = __Expression { __String = "100.1"; }
                        }
                        __Row  {
                            FloatArrayOf = __Expression { __String = "200.2"; }
                        }
                        __Row  {
                            FloatArrayOf = __Expression { __String = "300.3"; }
                        }
                    }
                    IntArray = __Expression { __String = "IntArray(10,20,30,40,50)"; }
                    OutInt = __Expression { __String = "#->IntParam"; __Mode = Output; }
                }
            }
        }
    }
    __TestGroup DianaTest2 {
        __XCoord = (20,20);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __TestID = "5000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Entry[0] = EntryFunc1;
            __Exit[0] = ExitFunc1;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block_0;
                __TestMethod {
                    __Name = DianaMethod2;
                    Float1 = __Expression { __String = "100V"; }
                    __ArrayOfGroup {
                        __ArrayOf = FloatArrayOf1;
                        __ArrayOf = FloatArrayOf2;
                        __Row tag1 {
                            FloatArrayOf1 = __Expression { __String = "100.1"; }
                            FloatArrayOf2 = __Expression { __String = "100.2"; }
                        }
                        __Row tag2 {
                            FloatArrayOf1 = __Expression { __String = "200.2"; }
                            FloatArrayOf2 = __Expression { __String = "200.4"; }
                        }
                        __Row tag3 {
                            FloatArrayOf1 = __Expression { __String = "300.3"; }
                            FloatArrayOf2 = __Expression { __String = "300.6"; }
                        }
                    }
                    Int1 = __Expression { __String = "42"; }
                }
            }
            __Block[1] = {
                __Title = Block_1;
                __TestMethod {
                    __Name = DianaMethod2;
                    Float1 = __Expression { __String = "200V"; }
                    __ArrayOfGroup {
                        __ArrayOf = FloatArrayOf1;
                        __ArrayOf = FloatArrayOf2;
                        __Row  {
                            FloatArrayOf1 = __Expression { __String = "101.1"; }
                            FloatArrayOf2 = __Expression { __String = "101.2"; }
                        }
                        __Row  {
                            FloatArrayOf1 = __Expression { __String = "202.2"; }
                            FloatArrayOf2 = __Expression { __String = "202.4"; }
                        }
                        __Row  {
                            FloatArrayOf1 = __Expression { __String = "303.3"; }
                            FloatArrayOf2 = __Expression { __String = "303.6"; }
                        }
                    }
                    Int1 = __Expression { __String = "24"; }
                }
            }
        }
    }
    __TestGroup DianaTest3 {
        __XCoord = (20,20);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __TestID = "5000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Entry[0] = EntryFunc1;
            __Exit[0] = ExitFunc1;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block_0;
                __TestMethod {
                    __Name = DianaMethod2;
                    Float1 = __Expression { __String = "100V"; }
                    __ArrayOfGroup {
                        __ArrayOf = FloatArrayOf1;
                        __ArrayOf = FloatArrayOf2;
                        __Row  {
                            FloatArrayOf1 = __Expression { __String = "100.1"; }
                            FloatArrayOf2 = __Expression { __String = "100.2"; }
                        }
                        __Row  {
                            FloatArrayOf1 = __Expression { __String = "200.2"; }
                            FloatArrayOf2 = __Expression { __String = "200.4"; }
                        }
                        __Row  {
                            FloatArrayOf1 = __Expression { __String = "300.3"; }
                            FloatArrayOf2 = __Expression { __String = "300.6"; }
                        }
                    }
                    Int1 = __Expression { __String = "42"; }
                }
            }
            __Block[1] = {
                __Title = Block_1;
                __TestMethod {
                    __Name = DianaMethod2;
                    Float1 = __Expression { __String = "200V"; }
                    __ArrayOfGroup {
                        __ArrayOf = FloatArrayOf1;
                        __ArrayOf = FloatArrayOf2;
                        __Row  {
                            FloatArrayOf1 = __Expression { __String = "101.1"; }
                            FloatArrayOf2 = __Expression { __String = "101.2"; }
                        }
                        __Row  {
                            FloatArrayOf1 = __Expression { __String = "202.2"; }
                            FloatArrayOf2 = __Expression { __String = "202.4"; }
                        }
                        __Row  {
                            FloatArrayOf1 = __Expression { __String = "303.3"; }
                            FloatArrayOf2 = __Expression { __String = "303.6"; }
                        }
                    }
                    Int1 = __Expression { __String = "24"; }
                }
            }
        }
    }
    __TestGroup DianaTest4 {
        __XCoord = (20,20);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __TestID = "5000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Entry[0] = EntryFunc1;
            __Exit[0] = ExitFunc1;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block_0;
                __TestMethod {
                    __Name = DianaMethod1;
                    Float1 = __Expression { __String = "100V"; }
                    Bool1 = __Expression { __String = "TRUE"; }
                    String1 = __Expression { __String = "'foo'"; }
                    __ArrayOfGroup {
                        __ArrayOf = FloatArrayOf;
                        __Row  {
                            FloatArrayOf = __Expression { __String = "100.1"; }
                        }
                        __Row  {
                            FloatArrayOf = __Expression { __String = "200.2"; }
                        }
                        __Row  {
                            FloatArrayOf = __Expression { __String = "300.3"; }
                        }
                    }
                    IntArray = __Expression { __String = "IntArray(10,20,30,40,50)"; }
                    OutInt = __Expression { __String = "#->IntParam"; __Mode = Output; }
                }
            }
        }
    }
    __TestGroup DianaTest5 {
        __XCoord = (20,20);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __TestID = "5000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Entry[0] = EntryFunc1;
            __Exit[0] = ExitFunc1;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block_0;
                __TestMethod {
                    __Name = DianaMethod2;
                    Float1 = __Expression { __String = "100V"; }
                    __ArrayOfGroup {
                        __ArrayOf = FloatArrayOf1;
                        __ArrayOf = FloatArrayOf2;
                        __Row tag1 {
                            FloatArrayOf1 = __Expression { __String = "100.1"; }
                            FloatArrayOf2 = __Expression { __String = "100.2"; }
                        }
                        __Row tag2 {
                            FloatArrayOf1 = __Expression { __String = "200.2"; }
                            FloatArrayOf2 = __Expression { __String = "200.4"; }
                        }
                        __Row tag3 {
                            FloatArrayOf1 = __Expression { __String = "300.3"; }
                            FloatArrayOf2 = __Expression { __String = "300.6"; }
                        }
                    }
                    Int1 = __Expression { __String = "42"; }
                }
            }
        }
    }
    __TestGroup DianaTestForClone {
        __XCoord = (20,20);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __TestID = "5000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Inherit = DianaTest2;
            __Block[1] = {
                __Title = Block_1;
                __TestMethod {
                    __Name = DianaMethod2;
                    Float1 = __Expression { __String = "42V"; }
                }
            }
        }
    }
    __TestGroup DianaTestForCopy {
        __XCoord = (20,20);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __TestID = "5000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Inherit = DianaTest2;
            __Block[1] = {
                __Title = Block_1;
                __TestMethod {
                    __Name = DianaMethod2;
                    Float1 = __Expression { __String = "42V"; }
                }
            }
        }
    }
    __TestGroup DianaTestForRecompile {
        __XCoord = (20,20);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __TestID = "5000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Inherit = DianaTest2;
            __Block[1] = {
                __Title = Block_1;
                __TestMethod {
                    __Name = DianaMethod2;
                    Float1 = __Expression { __String = "42V"; }
                }
            }
        }
    }
    __TestGroup DianaTestForRecompile2 {
        __XCoord = (20,20);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __TestID = "5000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Inherit = DianaTest5;
        }
    }
    __TestGroup DianaTestForInsertDeleteBlock {
        __XCoord = (20,20);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __TestID = "5000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Inherit = DianaTest3;
            __Block[1] = {
                __Title = Block_1;
                __TestMethod {
                    __Name = DianaMethod2;
                    Float1 = __Expression { __String = "42V"; }
                }
            }
        }
    }
    __TestGroup DianaTestForMakeLocalTest {
        __Comment = "This test is exactly like DianaTest2 -- I just wanted a different copy so I could change DianaTest2 and not effect the make local tests";
        __XCoord = (20,20);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __TestID = "5000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Entry[0] = EntryFunc1;
            __Exit[0] = ExitFunc1;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block_0;
                __TestMethod {
                    __Name = DianaMethod2;
                    Float1 = __Expression { __String = "100V"; }
                    __ArrayOfGroup {
                        __ArrayOf = FloatArrayOf1;
                        __ArrayOf = FloatArrayOf2;
                        __Row  {
                            FloatArrayOf1 = __Expression { __String = "100.1"; }
                            FloatArrayOf2 = __Expression { __String = "100.2"; }
                        }
                        __Row  {
                            FloatArrayOf1 = __Expression { __String = "200.2"; }
                            FloatArrayOf2 = __Expression { __String = "200.4"; }
                        }
                        __Row  {
                            FloatArrayOf1 = __Expression { __String = "300.3"; }
                            FloatArrayOf2 = __Expression { __String = "300.6"; }
                        }
                    }
                    Int1 = __Expression { __String = "42"; }
                }
            }
            __Block[1] = {
                __Title = Block_1;
                __TestMethod {
                    __Name = DianaMethod2;
                    Float1 = __Expression { __String = "200V"; }
                    __ArrayOfGroup {
                        __ArrayOf = FloatArrayOf1;
                        __ArrayOf = FloatArrayOf2;
                        __Row  {
                            FloatArrayOf1 = __Expression { __String = "101.1"; }
                            FloatArrayOf2 = __Expression { __String = "101.2"; }
                        }
                        __Row  {
                            FloatArrayOf1 = __Expression { __String = "202.2"; }
                            FloatArrayOf2 = __Expression { __String = "202.4"; }
                        }
                        __Row  {
                            FloatArrayOf1 = __Expression { __String = "303.3"; }
                            FloatArrayOf2 = __Expression { __String = "303.6"; }
                        }
                    }
                    Int1 = __Expression { __String = "24"; }
                }
            }
        }
    }
    __StartNode = UTest1;
    __PortConnections {
        UTest1 __Port[0] = GoodDUT;
        UTest1 __Port[1] = BadDUT;
    }
}
__TestGroup UTest4 {
    __XCoord = (20,220);
    __Port[0] {
        __PortPosition = 160;
    }
    __Port[1] {
        __PortPosition = 180;
    }
    __TestID = "8000000";
    __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
    __Exec = __Test {
        __Entry[0] = EntryFunc2;
        __Exit[0] = ExitFunc2;
        __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
        __PortExpression[1] = __Expression { __String = "TRUE"; }
        __GlobalResult = __Expression { __String = "TM_RESULT:TM_PASS"; __Type = TM_RESULT:; }
        __Block[0] = {
            __Title = Block_0;
            __TestMethod {
                __Name = Method1;
                FVal = __Expression { __String = "4V"; }
                BVal = __Expression { __String = "TRUE"; }
            }
            __ResultsProcessing RP1 {
                __Name = resultsProcessingFunction;
                __Comment = "ResultsProcessing function.";
            }
        }
    }
}
__SubFlow AllLocal {
    __TestGroup TestGrp_10 {
        __XCoord = (20,20);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __TestID = "5100000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Entry[0] = EntryFunc1;
            __Exit[0] = ExitFunc1;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __PortAction[0] = __Expression { __String = "ResetCounter(1)"; }
            __GlobalResult = __Expression { __String = "TM_RESULT:TM_PASS"; __Type = TM_RESULT:; }
            __Block[0] = {
                __Title = Block_0;
                __TestMethod {
                    __Name = Method0;
                    Val = __Expression { __String = "0"; }
                }
            }
            __Block[1] = {
                __Title = Block_1;
                __TestMethod {
                    __Name = Method1;
                    FVal = __Expression { __String = "1V"; }
                    BVal = __Expression { __String = "TRUE"; }
                }
            }
        }
    }
    __TestGroup TestGrp_11 {
        __XCoord = (20,120);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __TestID = "6100000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Inherit = TestGrp_10;
            __AllBlocksLocal = __True;
            __AllPortDefinitionsLocal = __True;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_FAIL"; }
            __PortExpression[1] = __Expression { __String = "FALSE"; }
            __Block[0] = {
                __Title = Block_1;
                __TestMethod {
                    __Name = Method1;
                    FVal = __Expression { __String = "2V"; }
                }
            }
        }
    }
}

__FunctionCall EntryFunc1 {
    __WrapCells = __True;
    __Function = EntryExitFunc;
    Name = __Expression { __String = "'Entry1'"; }
}
__FunctionCall EntryFunc2 {
    __WrapCells = __True;
    __Function = EntryExitFunc;
    Name = __Expression { __String = "'Entry2'"; }
}
__FunctionCall ExitFunc1 {
    __WrapCells = __True;
    __Function = EntryExitFunc;
    Name = __Expression { __String = "'Exit1'"; }
}
__FunctionCall ExitFunc2 {
    __WrapCells = __True;
    __Function = EntryExitFunc;
    Name = __Expression { __String = "'Exit2'"; }
}


__Spec DianaSpec {
    __Category  {
        IntParam = "int(5)";
    }
    __ParamGlobals {
        IntParam { __Type = INTEGER; }
    }
}
__Mask DianaMask {
    IntParam = Meas;
}
__DeviceSetup wake_up_routine {
    __Row SR1 {
        __Task = Vref;
        __Value = __Expression { __String = "5.55V"; __Type = V; }
        __Comment = "wake up device1";
    }
    __Row DS3 {
        __Task = DriveMode;
        __Value = __Expression { __String = "DS_DriveMode:High"; __Type = DS_DriveMode:; }
        __Comment = "wake up device2";
    }
    __Row SR4 {
        __Task = DriveState;
        __Value = __Expression { __String = "DS_DriveState:Low"; __Type = DS_DriveState:; }
        __Comment = "wake up device3";
    }
    __Row DS4 {
        __Task = Vref;
        __Value = __Expression { __String = "5.55V"; __Type = V; }
    }
}
__TestGroup TG_DeviceSetupParent {
    __XCoord = (-1,-1);
    __Port[0] {
    }
    __Port[1] {
    }
    __TestID = "9000000";
    __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
    __Exec = __Test {
        __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
        __PortExpression[1] = __Expression { __String = "TRUE"; }
        __Block[0] = {
            __Title = S_IDD;
            __TestMethod {
                __Name = UTL::SureTest::StaticIDD;
            }
            __Setup = __DeviceSetup {
                __Row DS0 {
                    __Task = CBit;
                    __Value = __Expression { __Type = DS_CBit:; }
                }
                __Row DS2 {
                    __Task = DriveMode;
                    __Value = __Expression { __String = "DS_DriveMode:High"; __Type = DS_DriveMode:; }
                    __Comment = "testtest";
                }
                __Row DS3 {
                    __Task = DriveState;
                    __Value = __Expression { __String = "DS_DriveState:Low"; __Type = DS_DriveState:; }
                }
                __Row DS4 {
                    __Task = Vref;
                    __Value = __Expression { __String = "1.1V"; __Type = V; }
                    __Comment = "Parent Row";
                }
            }
            __ExitSetup = __DeviceSetup {
                __Row ES0 {
                    __Task = CBit;
                    __Value = __Expression { __String = "DS_CBit:Open"; __Type = DS_CBit:; }
                    __Comment = "123";
                }
                __Row ES2 {
                    __Task = DriveMode;
                    __Value = __Expression { __String = "DS_DriveMode:High"; __Type = DS_DriveMode:; }
                    __Comment = "321";
                }
                __Row ES3 {
                    __Task = CBit;
                    __Value = __Expression { __Type = DS_CBit:; }
                    __Comment = "CBit";
                }
                __Row ES1 {
                    __Task = DeviceSetup;
                    __Value = __Expression { __String = "&wake_up_routine"; __Type = EXPR_OBJECT_REF<DeviceSetup>; }
                }
                __Row ES4 {
                    __Task = Vref;
                    __Value = __Expression { __String = "2.5V"; __Type = V; }
                }
            }
        }
        __Block[1] = {
            __Title = S_IDD2;
            __TestMethod {
                __Name = UTL::SureTest::StaticIDD;
            }
            __Setup = __DeviceSetup {
                __Row DS0 {
                    __Task = CBit;
                    __Value = __Expression { __Type = DS_CBit:; }
                }
                __Row DS1 {
                    __Task = DeviceSetup;
                    __Value = __Expression { __String = "&wake_up_routine"; __Type = EXPR_OBJECT_REF<DeviceSetup>; }
                }
                __Row DS2 {
                    __Task = Vref;
                    __Value = __Expression { __Type = V; }
                }
            }
            __ExitSetup = __DeviceSetup {
                __Row ES1 {
                    __Task = DeviceSetup;
                    __Value = __Expression { __String = "&wake_up_routine"; __Type = EXPR_OBJECT_REF<DeviceSetup>; }
                }
                __Row ES2 {
                    __Task = Vref;
                    __Value = __Expression { __String = "3.5V"; __Type = V; }
                    __Comment = "ExitParentComment";
                }
            }
        }
    }
}
__TestGroup TG_MakeDeviceSetupLocal {
    __XCoord = (-1,-1);
    __Port[0] {
    }
    __Port[1] {
    }
    __TestID = "9000001";
    __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
    __Exec = __Test {
        __Inherit = TG_DeviceSetupParent;
        __Block[0] = {
            __Title = S_IDD;
            __TestMethod {
                __Name = UTL::SureTest::StaticIDD;
            }
            __ExitSetup = __DeviceSetup {
                __Row ES1 {
                    __Task = DeviceSetup;
                    __Value = __Expression { __String = "&wake_up_routine"; __Type = EXPR_OBJECT_REF<DeviceSetup>; }
                }
                __Row ES2 {
                    __Task = Vref;
                    __Value = __Expression { __String = "3.35V"; __Type = V; }
                    __Comment = "321";
                }
            }
        }
        __Block[1] = {
            __Title = S_IDD2;
            __TestMethod {
                __Name = UTL::SureTest::StaticIDD;
            }
            __Setup = __DeviceSetup {
                __Row QR0 {
                    __Task = Vref;
                    __Value = __Expression { __String = "1.25V"; __Type = V; }
                    __Comment = "fff";
                }
                __Row QR1 {
                    __Task = DeviceSetup;
                    __Value = __Expression { __String = "&wake_up_routine"; __Type = EXPR_OBJECT_REF<DeviceSetup>; }
                }
                __Row QR2 {
                    __Task = Vref;
                    __Value = __Expression { __String = "3.12V"; __Type = V; }
                    __Comment = "dsvsd";
                }
            }
        }
    }
}
__TestGroup TG_ResultsProcessingParent {
    __XCoord = (-1,-1);
    __Port[0] {
    }
    __Port[1] {
    }
    __TestID = "9000000";
    __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
    __Exec = __Test {
        __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
        __PortExpression[1] = __Expression { __String = "TRUE"; }
        __Block[0] = {
            __Title = S_IDD;
            __TestMethod {
                __Name = UTL::SureTest::StaticIDD;
            }
            __ResultsProcessing RP0 {
                __Name = resultsProcessingFunction;
                myFloat = __Expression { __String = "2"; }
                myInt = __Expression { __String = "4"; }
                __Comment = "Test Comment 1";
            }
        }
        __Block[1] = {
            __Title = S_IDD2;
            __TestMethod {
                __Name = UTL::SureTest::StaticIDD;
            }
            __ResultsProcessing RP1 {
                __Name = resultsProcessingFunction;
                myFloat = __Expression { __String = "6"; }
                myInt = __Expression { __String = "8"; }
                __Comment = "Test Comment 2";
            }
        }
    }
}
__TestGroup TG_ResultsProcessingInherit {
    __XCoord = (-1,-1);
    __Port[0] {
    }
    __Port[1] {
    }
    __TestID = "9000001";
    __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
    __Exec = __Test {
        __Inherit = TG_ResultsProcessingParent;
    }
}

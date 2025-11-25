Unison:U1.0b:S5.1;
__TestProg CTestExec {
    __AdapterBoard = OneToOne;
    __Flow = MainFlow;
    __BinMap = PWTDemo_BM;
}
__PinType pwt_pt {
__Type = DigitalPin;
}
__AdapterBoard OneToOne {
	__Pin { __Name = P00; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_0; __SlotChannel[2] = Slot1.DP_48; __SlotChannel[3] = Slot1.DP_18; __SlotChannel[4] = Slot1.DP_68; }
	}
	__Pin { __Name = P01; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_1; __SlotChannel[2] = Slot1.DP_49; __SlotChannel[3] = Slot1.DP_19; __SlotChannel[4] = Slot1.DP_69; }
	}
	__MaxSite = 4;
}
__BinMap PWTDemo_BM {
    __Bin PassBin = 1;
    __Bin FailBin = 2;
    __Bin evResetBin = 0;
    __Bin evDefaultBin = 0;
}
__Bin PassBin {
    __Number = 1;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin FailBin {
    __Number = 2;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Flow MainFlow {
    OnStart = CTestWaitTest_Flow;
    OnReset = evDefaultReset;
    __LoopNotify = __False;
}
__SubFlow CTestWaitTest_Flow {
    __TestGroup UPTests1 {
        __XCoord = (80,100);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "40000000";
        __Exec = __Test {
            __Entry[0] = UPTests1_EntrySetup_Wait2mS;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Core1;
                __TestMethod {
                    __Name = CTestWait3TM;
                    DelayName = __Expression { __String = "'UPTests1_Core1'"; }
                    P1Duration = __Expression { __String = "2mS"; }
                    P2Wait = __Expression { __String = "80mS"; }
                    P3Duration = __Expression { __String = "3mS"; }
                }
            }
            __Block[1] = {
                __Title = Core2;
                __TestMethod {
                    __Name = CTestWait3TM;
                    DelayName = __Expression { __String = "'UPTests1_Core2'"; }
                    P1Duration = __Expression { __String = "2mS"; }
                    P2Wait = __Expression { __String = "100mS"; }
                    P3Duration = __Expression { __String = "3mS"; }
                }
            }
            __Block[2] = {
                __Title = Core3;
                __TestMethod {
                    __Name = CTestWait3TM;
                    DelayName = __Expression { __String = "'UPTests1_Core3'"; }
                    P1Duration = __Expression { __String = "1mS"; }
                    P2Wait = __Expression { __String = "120mS"; }
                    P3Duration = __Expression { __String = "2mS"; }
                }
            }
            __Block[3] = {
                __Title = Core4;
                __TestMethod {
                    __Name = CTestWait3TM;
                    DelayName = __Expression { __String = "'UPTests1_Core4'"; }
                    P1Duration = __Expression { __String = "1mS"; }
                    P2Wait = __Expression { __String = "140mS"; }
                    P3Duration = __Expression { __String = "3mS"; }
                }
            }
        }
    }
    __TestGroup CacheTests1 {
        __XCoord = (210,100);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 275;
        __TestID = "46000000";
        __Exec = __Test {
            __Entry[0] = CacheTests1_EntrySetup_Wait3mS;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Mem1;
                __TestMethod {
                    __Name = CTestWait3TM;
                    DelayName = __Expression { __String = "'CacheTests1_Mem1'"; }
                    P1Duration = __Expression { __String = "1mS"; }
                    P2Wait = __Expression { __String = "150mS"; }
                    P3Duration = __Expression { __String = "2mS"; }
                }
            }
            __Block[1] = {
                __Title = Mem2;
                __TestMethod {
                    __Name = CTestWait3TM;
                    DelayName = __Expression { __String = "'CacheTests1_Mem2'"; }
                    P1Duration = __Expression { __String = "1mS"; }
                    P2Wait = __Expression { __String = "200mS"; }
                    P3Duration = __Expression { __String = "1mS"; }
                }
            }
            __Block[2] = {
                __Title = Mem3;
                __TestMethod {
                    __Name = CTestWait3TM;
                    DelayName = __Expression { __String = "'CacheTests1_Mem3'"; }
                    P1Duration = __Expression { __String = "2mS"; }
                    P2Wait = __Expression { __String = "150mS"; }
                    P3Duration = __Expression { __String = "2mS"; }
                }
            }
        }
    }
    __TestGroup Codecs1 {
        __XCoord = (340,100);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 270;
        __TestID = "47000000";
        __Exec = __Test {
            __Entry[0] = Codecs1_EntrySetup_Wait4mS;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Linearity;
                __TestMethod {
                    __Name = CTestWait3TM;
                    DelayName = __Expression { __String = "'Codecs1_Linearity'"; }
                    P1Duration = __Expression { __String = "4mS"; }
                    P2Wait = __Expression { __String = "400mS"; }
                    P3Duration = __Expression { __String = "12mS"; }
                }
            }
        }
    }
    __ConcurrentTestGroup CTest_DigitalDominate_NonSorted {
        __XCoord = (550,100);
        __Port[0] {
            __PortPosition = 156;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 259;
        __TestID = "48000000";
        __Exec = __ConcurrentTest {
            __Entry[0] = CTest1_EntrySetup_Wait2mS;
            __Exit[0] = CTest1_ExitSetup_Wait2mS;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Section Logic { 
                __TestGroup = UPTests1;
            } 
            __Section Memory { 
                __TestGroup = CacheTests1;
            } 
            __Section Codecs { 
                __TestGroup = Codecs1;
            } 
            __DisplayPeriod = __True;
            __Execution { 
                __Phase = UPTests1.Core1 1;
                __Phase = UPTests1.Core1 3;
                __Phase = UPTests1.Core2 1;
                __Phase = UPTests1.Core2 3;
                __Phase = UPTests1.Core3 1;
                __Phase = UPTests1.Core3 3;
                __Phase = UPTests1.Core4 1;
                __Phase = UPTests1.Core4 3;
                __Phase = CacheTests1.Mem1 1;
                __Phase = CacheTests1.Mem1 3;
                __Phase = CacheTests1.Mem2 1;
                __Phase = CacheTests1.Mem2 3;
                __Phase = CacheTests1.Mem3 1;
                __Phase = CacheTests1.Mem3 3;
                __Phase = Codecs1.Linearity 1;
                __Phase = Codecs1.Linearity 3;
            }
        }
    }
    __TestGroup EnablePrint {
        __XCoord = (400,100);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 270;
        __TestID = "50000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __TestMethod {
                    __Name = SetupPrint;
                    Enable = __Expression { __String = "TRUE"; }
                }
            }
        }
    }
    __TestGroup DisablePrint {
        __XCoord = (480,100);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 270;
        __TestID = "51000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __TestMethod {
                    __Name = SetupPrint;
                    Enable = __Expression { __String = "FALSE"; }
                }
            }
        }
    }
    __Node FailBin_166 {
        __XCoord = (160,270);
        __InputPosition = 0;
        __TestID = "";
        __Exec = FailBin;
    }
    __Node PassBin_166 {
        __XCoord = (80,270);
        __InputPosition = 0;
        __TestID = "";
        __Exec = PassBin;
    }
    __StartNode = CTest_DigitalDominate_NonSorted;
    __PortConnections {
        CTest_DigitalDominate_NonSorted __Port[0] = PassBin_166;
        CTest_DigitalDominate_NonSorted __Port[1] = FailBin_166;
    }
}
__FunctionCall CTest1_EntrySetup_Wait2mS {
    __WrapCells = __True;
    __Function = CTestWait0TM;
    P0Duration = __Expression { __String = "2mS"; }
    Func = __Expression { __String = "'CTest1_Entry'"; }
}
__FunctionCall CTest1_ExitSetup_Wait2mS {
    __WrapCells = __True;
    __Function = CTestWait0TM;
    P0Duration = __Expression { __String = "2mS"; }
    Func = __Expression { __String = "'CTest1_Exit'"; }
}
__FunctionCall UPTests1_EntrySetup_Wait2mS {
    __WrapCells = __True;
    __Function = CTestWait0TM;
    P0Duration = __Expression { __String = "2mS"; }
    Func = __Expression { __String = "'UPTests1_Entry'"; }
}
__FunctionCall CacheTests1_EntrySetup_Wait3mS {
    __WrapCells = __True;
    __Function = CTestWait0TM;
    P0Duration = __Expression { __String = "3mS"; }
    Func = __Expression { __String = "'CacheTests1_Entry'"; }
}
__FunctionCall Codecs1_EntrySetup_Wait4mS {
    __WrapCells = __True;
    __Function = CTestWait0TM;
    P0Duration = __Expression { __String = "4mS"; }
    Func = __Expression { __String = "'Codecs1_Entry'"; }
}

__SubFlow MultiSiteTest_Flow {
    __TestGroup UPTests2 {
        __XCoord = (80,100);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "4000000";
        __Exec = __Test {
            __Entry[0] = UPTests2_Entry;
            __Exit[0] = UPTests2_Exit;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Core1;
                __TestMethod {
                    __Name = MultiSiteTest;
                    TestName = __Expression { __String = "'UPTests2'"; }
                    FailSiteNum = __Expression { __String = "1"; }
                }
            }
        }
    }
    __TestGroup UPTests3 {
        __XCoord = (160,100);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "4100000";
        __Exec = __Test {
            __Entry[0] = UPTests3_Entry;
            __Exit[0] = UPTests3_Exit;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Core1;
                __TestMethod {
                    __Name = MultiSiteTest;
                    TestName = __Expression { __String = "'UPTests3'"; }
                    FailSiteNum = __Expression { __String = "3"; }
                }
            }
        }
    }
    __TestGroup Codecs2 {
        __XCoord = (340,100);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 270;
        __TestID = "4700000";
        __Exec = __Test {
            __Entry[0] = Codecs2_Entry;
            __Exit[0] = Codecs2_Exit;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Linearity;
                __TestMethod {
                    __Name = MultiSiteTest;
                    TestName = __Expression { __String = "'Codecs2'"; }
                    FailSiteNum = __Expression { __String = "4"; }
                }
            }
        }
    }
    __TestGroup Codecs3 {
        __XCoord = (420,100);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 270;
        __TestID = "4710000";
        __Exec = __Test {
            __Entry[0] = Codecs3_Entry;
            __Exit[0] = Codecs3_Exit;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Linearity;
                __TestMethod {
                    __Name = MultiSiteTest;
                    TestName = __Expression { __String = "'Codecs3'"; }
                    FailSiteNum = __Expression { __String = "0"; }
                }
            }
        }
    }
    __ConcurrentTestGroup CTest_MultiSite {
        __XCoord = (550,100);
        __Port[0] {
            __PortPosition = 156;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 259;
        __TestID = "4800000";
        __Exec = __ConcurrentTest {
            __Entry[0] = CTest_Entry;
            __Exit[0] = CTest_Exit;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Section Logic { 
                __TestGroup = UPTests2;
                __TestGroup = UPTests3;
            } 
            __Section Codecs { 
                __TestGroup = Codecs2;
                __TestGroup = Codecs3;
            } 
            __DisplayPeriod = __True;
            __Execution { 
                __Phase = UPTests2.Core1 1;
                __Phase = Codecs2.Linearity 1;
                __Phase = UPTests2.Core1 3;
                __Phase = UPTests3.Core1 1;
                __Phase = Codecs2.Linearity 3;
                __Phase = Codecs3.Linearity 1;
                __Phase = Codecs3.Linearity 3;
                __Phase = UPTests3.Core1 3;
            }
        }
    }
    __TestGroup Codecs4 {
        __XCoord = (500,100);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 270;
        __TestID = "5700000";
        __Exec = __Test {
            __Entry[0] = Codecs4_Entry;
            __Exit[0] = Codecs4_Exit;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Linearity;
                __TestMethod {
                    __Name = MultiSiteTest;
                    TestName = __Expression { __String = "'Codecs4'"; }
                    FailSiteNum = __Expression { __String = "-1"; }
                }
            }
        }
    }
    __TestGroup Codecs5 {
        __XCoord = (580,100);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 270;
        __TestID = "5710000";
        __Exec = __Test {
            __Entry[0] = Codecs5_Entry;
            __Exit[0] = Codecs5_Exit;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Linearity;
                __TestMethod {
                    __Name = MultiSiteTest;
                    TestName = __Expression { __String = "'Codecs5'"; }
                    FailSiteNum = __Expression { __String = "0"; }
                }
            }
        }
    }
    __ConcurrentTestGroup CTest_AllSiteFail {
        __XCoord = (650,100);
        __Port[0] {
            __PortPosition = 156;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 259;
        __TestID = "5800000";
        __Exec = __ConcurrentTest {
            __Entry[0] = CTest2_Entry;
            __Exit[0] = CTest2_Exit;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Section Logic { 
                __TestGroup = UPTests2;
                __TestGroup = UPTests3;
            } 
            __Section Codecs { 
                __TestGroup = Codecs4;
                __TestGroup = Codecs5;
            } 
            __DisplayPeriod = __True;
            __Execution { 
                __Phase = UPTests2.Core1 1;
                __Phase = Codecs4.Linearity 1;
                __Phase = UPTests2.Core1 3;
                __Phase = UPTests3.Core1 1;
                __Phase = Codecs4.Linearity 3;
                __Phase = Codecs5.Linearity 1;
                __Phase = Codecs5.Linearity 3;
                __Phase = UPTests3.Core1 3;
            }
        }
    }
    __Node FailBin_266 {
        __XCoord = (160,270);
        __InputPosition = 0;
        __TestID = "";
        __Exec = FailBin;
    }
    __Node PassBin_266 {
        __XCoord = (80,270);
        __InputPosition = 0;
        __TestID = "";
        __Exec = PassBin;
    }
    __StartNode = CTest_MultiSite;
    __PortConnections {
        CTest_MultiSite __Port[0] = PassBin_266;
        CTest_MultiSite __Port[1] = FailBin_266;
    }
}
__FunctionCall CTest_Entry {
    __Function = EntryExitFunc;
    str = __Expression { __String = "'CTest_MultiSite_Entry'"; }
}
__FunctionCall CTest_Exit {
    __Function = EntryExitFunc;
    str = __Expression { __String = "'CTest_MultiSite_Exit'"; }
}
__FunctionCall UPTests2_Entry {
    __Function = EntryExitFunc;
    str = __Expression { __String = "'UPTests2_Entry'"; }
}
__FunctionCall UPTests2_Exit {
    __Function = EntryExitFunc;
    str = __Expression { __String = "'UPTests2_Exit'"; }
}
__FunctionCall UPTests3_Entry {
    __Function = EntryExitFunc;
    str = __Expression { __String = "'UPTests3_Entry'"; }
}
__FunctionCall UPTests3_Exit {
    __Function = EntryExitFunc;
    str = __Expression { __String = "'UPTests3_Exit'"; }
}
__FunctionCall Codecs2_Entry {
    __Function = EntryExitFunc;
    str = __Expression { __String = "'Codecs2_Entry'"; }
}
__FunctionCall Codecs2_Exit {
    __Function = EntryExitFunc;
    str = __Expression { __String = "'Codecs2_Exit'"; }
}
__FunctionCall CTest2_Entry {
    __Function = EntryExitFunc;
    str = __Expression { __String = "'CTest_AllSiteFail_Entry'"; }
}
__FunctionCall CTest2_Exit {
    __Function = EntryExitFunc;
    str = __Expression { __String = "'CTest_AllSiteFail_Exit'"; }
}
__FunctionCall Codecs3_Entry {
    __Function = EntryExitFunc;
    str = __Expression { __String = "'Codecs3_Entry'"; }
}
__FunctionCall Codecs3_Exit {
    __Function = EntryExitFunc;
    str = __Expression { __String = "'Codecs3_Exit'"; }
}
__FunctionCall Codecs4_Entry {
    __Function = EntryExitFunc;
    str = __Expression { __String = "'Codecs4_Entry'"; }
}
__FunctionCall Codecs4_Exit {
    __Function = EntryExitFunc;
    str = __Expression { __String = "'Codecs4_Exit'"; }
}
__FunctionCall Codecs5_Entry {
    __Function = EntryExitFunc;
    str = __Expression { __String = "'Codecs5_Entry'"; }
}
__FunctionCall Codecs5_Exit {
    __Function = EntryExitFunc;
    str = __Expression { __String = "'Codecs5_Exit'"; }
}

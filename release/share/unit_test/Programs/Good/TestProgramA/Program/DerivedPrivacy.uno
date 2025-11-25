Unison:SyntaxRevision1909.3;
__Flow Flow_Derived {
    __Privacy = Private;
    OnStart = SubFlow_Derived1;
    __LoopNotify = __False;
}
__SubFlow SubFlow_Derived1 {
    __Privacy = Private;
    __TestGroup Sub1_TestGroup1 {
        __XCoord = (719,208);
        __Port[0] {
            __PortPosition = 89;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 278;
        __SpecPairs {
            TGLevelSpec = __Expression { __String = "TGLevelSpec.HV"; __Type = INTEGER; }
            TGTimingSpec = __Expression { __String = "TGTimingSpec.TGTimingSpec_all"; __Type = INTEGER; }
        }
        __TestID = "3701000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Mask[0] = TGLevelMask;
            __Mask[1] = TGTimingMask;
            __Entry[0] = PSetupNonExistingInOther_B;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = UTL::SureTest::StaticIDD;
                }
                __Setup = __DeviceSetup {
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
            }
        }
    }
    __Node Sub1_FlowNode1 {
        __XCoord = (1044,212);
        __InputPosition = 265;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
        __PortNumber = 0;
    }
    __Node Sub1_FlowNode2 {
        __XCoord = (716,413);
        __Port[0] {
            __PortPosition = 36;
        }
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = DC_IDDQ_MENTAL_BRIDGE1_failed;
    }
    __TestGroup Sub1_TestGroup2 {
        __XCoord = (854,206);
        __Port[0] {
            __PortPosition = 91;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 270;
        __SpecPairs {
            TGLevelSpec = __Expression { __String = "TGLevelSpec.HV"; __Type = INTEGER; }
            TGTimingSpec = __Expression { __String = "TGTimingSpec.TGTimingSpec_all"; __Type = INTEGER; }
        }
        __TestID = "3702000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Mask[0] = TGLevelMask;
            __Mask[1] = TGTimingMask;
            __Entry[0] = PatSeq_DFT_PatSetup;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = Func_IDDQ_Bridge2_Test;
                }
            }
        }
    }
    __Node Sub1_SubFlowNode1 {
        __XCoord = (58,215);
        __Port[0] {
            __PortPosition = 88;
        }
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = SubFlow_Drived2;
    }
    __Node Sub1_SubFlowNode2 {
        __XCoord = (227,210);
        __Port[0] {
            __PortPosition = 92;
        }
        __InputPosition = 264;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = SubFlow_FC_CHAIN_TEST;
    }
    __StartNode = Sub1_SubFlowNode1;
    __PortConnections {
        Sub1_TestGroup1 __Port[0] = Sub1_TestGroup2;
        Sub1_TestGroup1 __Port[1] = Sub1_FlowNode2;
        Sub1_FlowNode2 __Port[0] = Sub1_TestGroup2;
        Sub1_TestGroup2 __Port[0] = Sub1_FlowNode1;
        Sub1_TestGroup2 __Port[1] = Sub1_FlowNode1;
        Sub1_SubFlowNode1 __Port[0] = Sub1_SubFlowNode2;
        Sub1_SubFlowNode2 __Port[0] = Sub1_TestGroup1;
    }
}
__SubFlow SubFlow_Drived2 {
    __TestGroup Sub2_TestGroup1 {
        __XCoord = (139,99);
        __Port[0] {
            __PortPosition = 90;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __SpecPairs {
            TGLevelSpec = __Expression { __String = "TGLevelSpec.NV"; __Type = INTEGER; }
            TGTimingSpec = __Expression { __String = "TGTimingSpec.TGTimingSpec_all"; __Type = INTEGER; }
        }
        __TestID = "4000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Mask[0] = TGLevelMask;
            __Mask[1] = TGTimingMask;
            __Entry[0] = PSetupNonExistingInOther_B;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = FC_BSCAN;
                __TestMethod {
                    __Name = Func_FC_JTAG;
                    testname = __Expression { __String = "' '"; }
                }
            }
            __Block[1] = {
                __Title = FC_BSCAN2;
                __TestMethod {
                    __Name = Func_FC_JTAG;
                    testname = __Expression { __String = "' '"; }
                }
            }
        }
    }
    __Node Sub2_FlowNode1 {
        __XCoord = (139,419);
        __Port[0] {
            __PortPosition = 43;
        }
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = FC_BSCAN_RPT1_failed;
    }
    __Node Sub2_FlowNode2 {
        __XCoord = (408,252);
        __InputPosition = 259;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
        __PortNumber = 0;
    }
    __StartNode = Sub2_TestGroup1;
    __PortConnections {
        Sub2_TestGroup1 __Port[0] = Sub2_FlowNode1;
        Sub2_TestGroup1 __Port[1] = Sub2_FlowNode2;
        Sub2_FlowNode1 __Port[0] = Sub2_FlowNode2;
    }
}

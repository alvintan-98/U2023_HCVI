Unison:SyntaxRevision7.100000;

__SubFlow UsrCalSubFlow {
    __TestGroup FocusCalibration_0 {
        __XCoord = (80,80);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "1000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = FixtureCalTest;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __Value = __Expression { __String = "#"; __Mode = Output; }
                __Result = __Expression { __String = "#"; __Mode = Output; }
                __ContinueOnFail = __Expression { __String = "FALSE"; }
                __TestMethod {
                    __Name = LTXC::FocusCalibration;
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    TestPins = __Expression { __String = "allpins"; }
                    CalibrationType = __Expression { __String = "FOCUS_CAL_TYPE_ENUM:CALIBRATE_TIMING"; }
                    FixtureCalFileName = __Expression { __String = "CalFile1"; }
                    LoadFromFile = __Expression { __String = "TRUE"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                }
            }
        }
    }
    __TestGroup FocusCalibration_1 {
        __XCoord = (646,72);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "23000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Inherit = FocusCalibration_0;
            __Block[0] = {
                __Title = FixtureCalTest;
                __TestMethod {
                    __Name = LTXC::FocusCalibration;
                    FixtureCalFileName = __Expression { __String = "CalFile2"; }
                }
            }
        }
    }
}

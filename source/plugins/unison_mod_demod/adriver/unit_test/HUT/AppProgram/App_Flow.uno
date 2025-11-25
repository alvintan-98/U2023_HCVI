Unison:SyntaxRevision1909.12;

__Flow ProgramFlow {
    OnStart = Start;
    OnLoad = Load;
    OnReset = evDefaultReset;
    __LoopNotify = __False;
}

__SubFlow Load {
    __Node OnLoadPass_50 {
        __XCoord = (47,41);
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = OnLoadPass;
    }
    __StartNode = OnLoadPass_50;
}

__SubFlow Start {
    __Node OnStartPass_49 {
        __XCoord = (78,197);
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = OnStartPass;
    }
    __TestGroup HUT_Tests_RfPowerSweep {
        __XCoord = (62,24);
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
            __Entry[0] = RFSync;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block2;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = OpenAutocal;
                }
            }
            __Block[1] = {
                __Title = Block3;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = ConnectAutoCal;
                }
            }
            __Block[2] = {
                __Title = Block1;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = RfPowerSweep_Envelope;
                }
            }
            __Block[3] = {
                __Title = Block4;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = RfPowerSweep_Groups_1;
                }
            }
            __Block[4] = {
                __Title = Block5;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = RfPowerSweep_Spectrum;
                }
            }
            __Block[5] = {
                __Title = Block7;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = RfPowerSweep_Envelope_Modulated;
                }
            }
            __Block[6] = {
                __Title = Block8;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = RfPowerSweep_Spectrum_Modulated;
                }
            }
            __Block[7] = {
                __Title = Block10;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = RfPowerSweep_PinML;
                }
            }
            __Block[8] = {
                __Title = Block9;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = RfPowerSweep_Envelope_SoftwareTrig;
                }
            }
            __Block[9] = {
                __Title = Block11;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = RfPowerSweep_PinML_SW_Trig;
                }
            }
        }
    }
    __TestGroup HUT_Tests_RfPowerSpectrum {
        __XCoord = (161,28);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "3000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Entry[0] = RFSync;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block2;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = OpenAutocal;
                }
            }
            __Block[1] = {
                __Title = Block3;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = ConnectAutoCal;
                }
            }
            __Block[2] = {
                __Title = Block4;
                __TestMethod {
                    __Name = Test_ModDemodHw_RfPowerSpectrum;
                }
            }
        }
    }
    __TestGroup HUT_Tests_LteMeasurement {
        __XCoord = (292,39);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "4000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Entry[0] = RFSync;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block8;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = OpenAutocal;
                }
            }
            __Block[1] = {
                __Title = Block9;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = ConnectAutoCal;
                }
            }
            __Block[2] = {
                __Title = Block1;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LteMeasurement_EVM;
                }
            }
            __Block[3] = {
                __Title = Block11;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LteMeasurement_EVM_USER;
                }
            }
            __Block[4] = {
                __Title = Block2;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LteMeasurement_POWER;
                }
            }
            __Block[5] = {
                __Title = Block3;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LteMeasurement_EUTRA;
                }
            }
            __Block[6] = {
                __Title = Block4;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LteMeasurement_ACLR_UTRA1;
                }
            }
            __Block[7] = {
                __Title = Block5;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LteMeasurement_ACLR_UTRA2;
                }
            }
            __Block[8] = {
                __Title = Block6;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LteMeasurement_ALL;
                }
            }
            __Block[9] = {
                __Title = Block7;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LteMeasurement_MULTI_MEAS;
                }
            }
            __Block[10] = {
                __Title = Block10;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LteMeasurement_TRIG;
                }
            }
            __Block[11] = {
                __Title = Block13;
                __TestMethod {
                    __Name = LteMeasurement_TRIG_2;
                }
            }
            __Block[12] = {
                __Title = Block12;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = LteMeasurement_TRIG_ENV;
                }
            }
        }
    }
    __TestGroup HUT_Tests_HarmonicMeasurement {
        __XCoord = (412,44);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "2000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block2;
                __TestMethod {
                    __Name = OpenAutocal;
                }
            }
            __Block[1] = {
                __Title = Block3;
                __TestMethod {
                    __Name = ConnectAutoCal;
                }
            }
            __Block[2] = {
                __Title = Block1;
                __TestMethod {
                    __Name = HarmMeasurement_LTE;
                }
            }
        }
    }
    __TestGroup HUT_Tests_RFSource {
        __XCoord = (604,63);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "5000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Entry[0] = RFSync;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block2;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = OpenAutocal;
                }
            }
            __Block[1] = {
                __Title = Block3;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = ConnectAutoCal;
                }
            }
            __Block[2] = {
                __Title = Block1;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = Source_CW;
                }
            }
            __Block[3] = {
                __Title = Block4;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = Source_MODULATED;
                }
            }
            __Block[4] = {
                __Title = Block5;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = Source_MODULATED_EXT;
                }
            }
            __Block[5] = {
                __Title = Block6;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = Source_MULTI;
                }
            }
            __Block[6] = {
                __Title = Block7;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = Source_Trigger;
                }
            }
            __Block[7] = {
                __Title = Block8;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = Source_Trigger_2;
                }
            }
        }
    }
    __TestGroup HUT_Tests_MeasureGroup {
        __XCoord = (719,77);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "6000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Entry[0] = RFSync;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block2;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = OpenAutocal;
                }
            }
            __Block[1] = {
                __Title = Block1;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = ConnectAutoCal;
                }
            }
            __Block[2] = {
                __Title = Block3;
                __TestMethod {
                    __Name = MeasureGroup_Basic;
                }
            }
        }
    }
    __StartNode = HUT_Tests_MeasureGroup;
    __PortConnections {
        HUT_Tests_RfPowerSweep __Port[0] = OnStartPass_49;
        HUT_Tests_RfPowerSpectrum __Port[0] = OnStartPass_49;
        HUT_Tests_LteMeasurement __Port[0] = OnStartPass_49;
        HUT_Tests_HarmonicMeasurement __Port[0] = OnStartPass_49;
        HUT_Tests_RFSource __Port[0] = OnStartPass_49;
        HUT_Tests_MeasureGroup __Port[0] = OnStartPass_49;
    }
}

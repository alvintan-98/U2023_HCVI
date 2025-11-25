Unison:SyntaxRevision1909.10;
__TestProg TestProg1 {
    __ParamCheck = 0;
    __ResolveAndLoad __OnProgramLoad;
        __AdapterBoard = AdapterBoard1;
        __Flow = Main_Flow;
        __BinMap = BinMap1;
        __Mode = 0x00000000, 0x00000000, 0xc0000000;
        __CollectTestSummaryInfo = __True;
        __FunctionalFails = 50;
        __LotTypeSummary = "Sublot";
        __ReportSummary = "Final";
        __ShowAllExecTime = __False;
}
__ApplicationLibrary SpecSource {
   __Source = "SpecSource.cpp";
}
__AdapterBoard AdapterBoard1 {
    	__Pin { __Name = Data0; __XCoord = (0,0); __Shape = 0; __PinType = DPIN_BIDI_Type; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; __SlotChannel[2] = Slot16.DP_10; __SlotChannel[3] = Slot18.DP_4; __SlotChannel[4] = Slot18.DP_14; }
	}
	__Pin { __Name = Data1; __XCoord = (0,0); __Shape = 0; __PinType = DPIN_BIDI_Type; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; __SlotChannel[2] = Slot16.DP_11; __SlotChannel[3] = Slot18.DP_5; __SlotChannel[4] = Slot18.DP_15; }
	}
	__Pin { __Name = Data2; __XCoord = (0,0); __Shape = 0; __PinType = DPIN_BIDI_Type; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; __SlotChannel[2] = Slot16.DP_12; __SlotChannel[3] = Slot18.DP_6; __SlotChannel[4] = Slot15.DP_0; }
	}
	__Pin { __Name = Data3; __XCoord = (0,0); __Shape = 0; __PinType = DPIN_BIDI_Type; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; __SlotChannel[2] = Slot16.DP_13; __SlotChannel[3] = Slot18.DP_7; __SlotChannel[4] = Slot15.DP_1; }
	}
	__MaxSite = 4;
}

__PinType DPIN_BIDI_Type {
    __Type = DigitalPin;
}
__BinMap BinMap1 {
    __Bin GOOD_Version1 = 1;
    __Bin RESET = 2;
}
__Bin GOOD_Version1 {
    __Number = 1;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin RESET {
    __Number = 2;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 8;
}
__Bin evDefaultBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Flow Main_Flow {
    OnStart = OnStartSiteSerial_S;
    OnReset = OnResetFlow;
    __LoopNotify = __False;
}
__SubFlow OnResetFlow {
    __Node RESET_4 {
        __XCoord = (50,200);
        __InputPosition = 0;
        __TestID = "0";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = RESET;
    }
    __StartNode = RESET_4;
}
__SubFlow OnStartSiteSerial_S {
    __Node FUNCTIONAL_S_53 {
        __XCoord = (273,182);
        __Port[0] {
            __PortPosition = 160;
        }
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = FUNCTIONAL_S;
    }
    __Node PARAMETRIC_POST_OTP_S_54 {
        __XCoord = (484,161);
        __Port[0] {
            __PortPosition = 160;
        }
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = PARAMETRIC_POST_OTP_S;
    }
    __Node FlowNode_289 {
        __XCoord = (82,97);
        __Port[0] {
            __PortPosition = 77;
        }
        __Port[1] {
            __PortPosition = 116;
        }
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "Site(0,0,1,0)";
    }
    __Node GOOD_UNIT_307 {
        __XCoord = (436,331);
        __InputPosition = 0;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = GOOD_Version1;
    }
    __StartNode = FlowNode_289;
    __PortConnections {
        FlowNode_289 __Port[0] = FUNCTIONAL_S_53;
        FlowNode_289 __Port[1] = FUNCTIONAL_S_53;
        FUNCTIONAL_S_53 __Port[0] = PARAMETRIC_POST_OTP_S_54;
        PARAMETRIC_POST_OTP_S_54 __Port[0] = GOOD_UNIT_307;
    }
}
__SubFlow FUNCTIONAL_S {
    __Node FlowNode_662 {
        __XCoord = (349,222);
        __Port[0] {
            __PortPosition = 160;
        }
        __InputPosition = 271;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
        __PortNumber = 0;
    }
    __TestGroup Chip_ID_T {
        __XCoord = (76,75);
        __Port[0] {
            __PortPosition = 87;
        }
        __Port[1] {
            __PortPosition = 122;
        }
        __InputPosition = 271;
        __SpecPairs {
            PowerSupply_Spec = __Expression { __String = "PowerSupply_Spec.VNom_Cat"; __Type = INTEGER; }
        }
        __TestID = "33000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = "device_type_saved = 1"; }
            __PortExpression[1] = __Expression { __String = "device_type_saved = 2"; }
            __Block[0] = {
                __Title = ChipID_V10;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __ContinueOnFail = __Expression { __String = "NOT TestProgData.evFastBinning"; }
                __TestMethod {
                    __Name = Check_CHIP_ID;
                }
            }
        }
    }
    __StartNode = Chip_ID_T;
    __PortConnections {
        Chip_ID_T __Port[0] = FlowNode_662;
        Chip_ID_T __Port[1] = FlowNode_662;
    }
}
__SubFlow PARAMETRIC_POST_OTP_S {
    __Node FlowNode_236 {
        __XCoord = (501,216);
        __Port[0] {
            __PortPosition = 160;
        }
        __InputPosition = 5;
        __TestID = "";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __PortSelect = "0";
        __PortNumber = 0;
    }
    __TestGroup PowerOn_MinVoltage_T {
        __XCoord = (213,86);
        __Port[0] {
            __PortPosition = 87;
        }
        __InputPosition = 264;
        __SpecPairs {
            PowerSupply_Spec = __Expression { __String = "PowerSupply_Spec.VMin_Cat"; __Type = INTEGER; }
        }
        __TestID = "0";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Entry[0] = IO_Levels;
            __PortExpression[0] = __Expression { __String = "PassingSites() OR NOT TestProgData.evFastBinning"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Burst_pat_VerA;
                __EnableExpression = __Expression { __String = "device_type_saved=1"; }
                __TestMethod {
                    __Name = SimpleTest;
                }
            }
            __Block[1] = {
                __Title = Burst_pat_VerB;
                __EnableExpression = __Expression { __String = "device_type_saved=2"; }
                __TestMethod {
                    __Name = SimpleTest;
                }
            }
            __Block[2] = {
                __Title = Burst_pat_VerKA;
                __EnableExpression = __Expression { __String = "device_type_saved=4"; }
                __TestMethod {
                    __Name = SimpleTest;
                }
            }
        }
    }
    __StartNode = PowerOn_MinVoltage_T;
    __PortConnections {
        PowerOn_MinVoltage_T __Port[0] = FlowNode_236;
    }
}
__Mask DeviceInfo_SpecMask {
    device_type_saved = Meas;
}
__Spec DeviceInfo_Spec {
    __Category  {
        device_type_saved = "0";
    }
    __ParamGlobals {
            device_type_saved { __Type = SCALAR; }
    }
}
__Mask PowerSupply_SpecMask {
    VH_Voltage = Typ;
}
__Spec PowerSupply_Spec {
    __Category VNom_Cat {
        VH_Voltage = "1.8V";
    }
    __Category VMin_Cat {
        __Inherit VNom_Cat;
        VH_Voltage = "1.71V";
    }
    __ParamGlobals {
            VH_Voltage { __Type = V; }
    }
}
__Mask DC_Level_SpecMask {
    RFIO_VIL = Typ;
    RFIO_VIH = Typ;
    GPIO_VIL = Typ;
    GPIO_VIH = Typ;
    GPIO_VOL = Typ;
    GPIO_VOH = Typ;
    GPIO_VTT = Typ;
    GPIO_IOL = Typ;
    GPIO_IOH = Typ;
}
__Spec DC_Level_Spec {
    __Category Default_Cat {
        RFIO_VIL = "0V";
        RFIO_VIH = "VH_Voltage>1V?1V:VH_Voltage";
        GPIO_VIL = "0V";
        GPIO_VIH = "VH_Voltage";
        GPIO_VOL = "VH_Voltage/(GPIO_VTT?4:2)-25mV";
        GPIO_VOH = "VH_Voltage/(GPIO_VTT?4:2)+25mV";
        GPIO_VTT = "FALSE";
        GPIO_IOL = "2mA";
        GPIO_IOH = "-2mA";
    }
    __ParamGlobals {
            RFIO_VIL { __Type = V; }
            RFIO_VIH { __Type = V; }
            GPIO_VIL { __Type = V; }
            GPIO_VIH { __Type = V; }
            GPIO_VOL { __Type = V; }
            GPIO_VOH { __Type = V; }
            GPIO_VTT { __Type = BOOLEAN; }
            GPIO_IOL { __Type = A; }
            GPIO_IOH { __Type = A; }
    }
}
__Levels IO_Levels {
    __AlwaysExec = __Expression { __String = "FALSE"; __Type = BOOLEAN; }
    __Column[0] {
        __LevelsColumnType = __DigitalType;
        __Group = __Expression { __String = "Data2"; }
        Vil = __Expression { __String = "RFIO_VIL"; }
        Vih = __Expression { __String = "RFIO_VIH"; }
    }
    __Column[1] {
        __LevelsColumnType = __DigitalType;
        __Group = __Expression { __String = "Data0"; }
        Vil = __Expression { __String = "GPIO_VIL"; }
        Vih = __Expression { __String = "GPIO_VIH"; }
        Vol = __Expression { __String = "GPIO_VOL"; }
        Voh = __Expression { __String = "GPIO_VOH"; }
    }
    __Column[2] {
        __LevelsColumnType = __DigitalType;
        __Group = __Expression { __String = "Data2"; }
        Vil = __Expression { __String = "GPIO_VIL"; }
        Vih = __Expression { __String = "GPIO_VIH"; }
        Vol = __Expression { __String = "GPIO_VOL"; }
        Voh = __Expression { __String = "GPIO_VOH"; }
    }
}

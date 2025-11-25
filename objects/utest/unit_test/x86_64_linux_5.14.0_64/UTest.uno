Unison:U1.0:S4.3;

// diana, 2/23/10
// I originally had a 5 site AdapterBoard that I copied out of C8086, but that caused 
// a warning at load time. I replacee the entire contents of this file with 
// an AdapterBoard I got from one of Mark's demo programs that I then modifed to reduce
// it to 5 sites.


__PinType null_pt {
    __Type = NullPin;
}
__PinType pwt_pt {
__Type = DigitalPin;
    __Mux = __False;
}

__PinType vi_pt {
__Type = DSPPin;
}
__AdapterBoard Site5 {
    __Pin { __Name = P00; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; __SlotChannel[2] = Slot15.DP_0; __SlotChannel[3] = Slot14.DP_0; __SlotChannel[4] = Slot13.DP_0; __SlotChannel[5] = Slot16.DP_1; }
    }
    __Pin { __Name = P01; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; __SlotChannel[2] = Slot15.DP_8; __SlotChannel[3] = Slot14.DP_8; __SlotChannel[4] = Slot13.DP_8; __SlotChannel[5] = Slot16.DP_9; }
    }
    __Pin { __Name = P02; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; __SlotChannel[2] = Slot19.DP_0; __SlotChannel[3] = Slot20.DP_0; __SlotChannel[4] = Slot21.DP_0; __SlotChannel[5] = Slot18.DP_1; }
    }
    __Pin { __Name = P03; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; __SlotChannel[2] = Slot19.DP_8; __SlotChannel[3] = Slot20.DP_8; __SlotChannel[4] = Slot21.DP_8; __SlotChannel[5] = Slot18.DP_9; }
    }
    __MaxSite = 5;
}

__PinGroup pinGroup1
{
    __Group = __Expression { __String = "P00+P01+P02+P03"; }
}

__TestProg NeedToSpecifyActive {
        __AdapterBoard = Site5;
}


//SPR131238
__Spec SendCaptSpec {
    __Category Cat_Main {
        Parallel_1pin_AllSites_Array = "IntArray(0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1)";
        Parallel_2pins_AllSites_Array = "IntArray(0,1,2,3,0,1,2,3,0,1,2,3,0,1,2,3)";
        Parallel_4pins_AllSites_Array = "int(Ramp(16,0,15,1))";
        Parallel_8pins_AllSites_Array = "int(Ramp(256,0,255,1))";
        Parallel_16pins_AllSites_Array = "int(Ramp(1024,0,65535,64))";
        Parallel_1pin_PerSite_Array = "Site(IntArray(0,1,0,1),IntArray(0,0,1,1),IntArray(0,1,0,1),IntArray(0,0,1,1),IntArray(0,1,0,1))";
        Parallel_8pins_PerSite_Array = "Site(int(Ramp(256,0,127,1)),int(Ramp(256,128,255,1)))";
        Parallel_8pins_Interleaved_Array = "int(Ramp(256,0,255,1))";
        Parallel_8pins_DataNotStuck_Array = "SimpleIntArray(256,fmod(rand(),255))";
        Serial_8bits_AllSites_MSB_Array = "int(Ramp(256,0,255,1))";
        Serial_8bits_AllSites_LSB_Array = "int(Ramp(256,0,255,1))";
        Serial_32bits_AllSites_MSB_Array = "int(Ramp(64,0,2E32-1,64*65536))";
        Serial_8bits_PerSite_MSB_Array = "Site(int(Ramp(256,0,127,1)),int(Ramp(256,128,255,1)),int(Ramp(256,0,127,1)),int(Ramp(256,128,255,1)),int(Ramp(256,0,127,1)))";
        Serial_8bits_PerSite_by4_MSB_Array = "Site(int(Ramp(256,0,127,1)),int(Ramp(256,128,255,1)),int(Ramp(256,0,127,1)),int(Ramp(256,128,255,1)),int(Ramp(256,0,127,1)))";
        Serial_8bits_DataNotStuck_MSB_Array = "SimpleIntArray(256,fmod(rand(),255))";
    }
    __ParamGlobals {
            Parallel_1pin_AllSites_Array { __Type = SCALAR[INTEGER]; }
            Parallel_2pins_AllSites_Array { __Type = SCALAR[INTEGER]; }
            Parallel_4pins_AllSites_Array { __Type = SCALAR[INTEGER]; }
            Parallel_8pins_AllSites_Array { __Type = SCALAR[INTEGER]; }
            Parallel_16pins_AllSites_Array { __Type = SCALAR[INTEGER]; }
            Parallel_1pin_PerSite_Array { __Type = SCALAR[INTEGER]; }
            Parallel_8pins_PerSite_Array { __Type = SCALAR[INTEGER]; }
            Parallel_8pins_Interleaved_Array { __Type = SCALAR[INTEGER]; }
            Parallel_8pins_DataNotStuck_Array { __Type = INTEGER[INTEGER]; }
            Serial_8bits_AllSites_MSB_Array { __Type = SCALAR[INTEGER]; }
            Serial_8bits_AllSites_LSB_Array { __Type = SCALAR[INTEGER]; }
            Serial_32bits_AllSites_MSB_Array { __Type = SCALAR[INTEGER]; }
            Serial_8bits_PerSite_MSB_Array { __Type = SCALAR[INTEGER]; }
            Serial_8bits_PerSite_by4_MSB_Array { __Type = SCALAR[INTEGER]; }
            Serial_8bits_DataNotStuck_MSB_Array { __Type = SCALAR[INTEGER]; }
    }
}

__LimitTable LimitTable1 {
    __GBSetting = __Off;
    __LimitStruct 10 {
        __Limits[0] {
            __LowLimit = __Expression { __String = "-1.0"; }
            __HighLimit = __Expression { __String = "2.0"; }
        }
        __Name = LimitStruct_10;
    }
    __LimitStruct 20 {
        __Limits[0] {
            __LowLimit = __Expression { __String = "0"; }
            __HighLimit = __Expression { __String = "3"; }
        }
    }
    __LimitStruct 100 {
        __Limits[0] {
            __LowLimit = __Expression { __String = "0"; }
            __HighLimit = __Expression { __String = "1"; }
        }
        __Name = LimitStruct_100;
    }
    __LimitStruct 200 {
        __Limits[0] {
            __LowLimit = __Expression { __String = "1"; }
            __HighLimit = __Expression { __String = "2"; }
        }
        __Name = LimitStruct_200;
    }
}

__LimitTable LimitTable2 {
    __GBSetting = __Off;
    __LimitStruct 10 {
        __Limits[0] {
            __LowLimit = __Expression { __String = "-1.0"; }
            __HighLimit = __Expression { __String = "2.0"; }
        }
        __Name = LimitStruct_10;
    }
    __LimitStruct 20 {
        __Limits[0] {
            __LowLimit = __Expression { __String = "0"; }
            __HighLimit = __Expression { __String = "3"; }
        }
    }
    __LimitStruct 100 {
        __Limits[0] {
            __LowLimit = __Expression { __String = "0"; }
            __HighLimit = __Expression { __String = "1"; }
        }
        __Name = LimitStruct_100;
    }
    __LimitStruct 200 {
        __Limits[0] {
            __LowLimit = __Expression { __String = "1"; }
            __HighLimit = __Expression { __String = "2"; }
        }
        __Name = LimitStruct_200;
    }
}

__Flow RunTimeVariantFlow {
    OnStart = RunTimeVariantSubFlow;
    __LoopNotify = __False;
}
__SubFlow RunTimeVariantSubFlow {
    __TestGroup TestGroupHasRunTimeVariant {
        __XCoord = (-1,-1);
        __Port[0] {
        }
        __Port[1] {
        }
        __InputPosition = 0;
        __TestID = "3000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = BlockHasOutParam;
                __TestMethod {
                    __Name = TestMethodHasOutParam;
                    Param1 = __Expression { __String = "3"; }
                }
            }
            __Block[1] = {
                __Title = BlockHasRTVariant;
                __TestMethod {
                    __Name = TestMethodReferenceOutParam;
                    Param1 = __Expression { __String = "4"; }
                    RunTimeParam = __Expression { __String = "TestGroupHasRunTimeVariant.BlockHasOutParam.OutParam1"; }
                }
            }
        }
    }
    __StartNode = TestGroupHasRunTimeVariant;
    __PortConnections {
    }
}
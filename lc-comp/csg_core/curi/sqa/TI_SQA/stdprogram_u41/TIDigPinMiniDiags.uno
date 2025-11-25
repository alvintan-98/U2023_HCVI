Unison:U1.0b:S5.1;

                                    /* 5.7 */

/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIDigPinMiniDiags.evo                
        VERSION NO.     : U1.0
        FILE CREATED    : 02/18/11 14:03:56
        PREVIOUS DELTA  : 12/21/10 07:51:00
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIDigPinMiniDiags.evo
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIDigPinMiniDiags.evo            ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  lah   1.1     05/28/04    First release of TIDigPinMiniDiags   ***/
/***  lah   1.2     06/02/04    Clamp changes in exit object         ***/
/***  lah   1.3     06/02/04                                         ***/
/***  lah   1.4     06/29/04    bypassed vx5 in prog_load test       ***/
/***                            changed vil_vih limit to vx5 levels  ***/
/***                            set loll microflow to false for vx5  ***/
/***  lah   1.5     07/20/04    change level1 clamphi from 200mv to  ***/
/***                            1v				     ***/ 
/***  lah   1.6     07/23/04    changed 20mV to 27mV limit in vi_vih ***/
/***  lah   1.7     08/11/04    open up clamps in beginning of test  ***/      
/***  dvo   1.8     04/01/05    Log each test complete to Dataviewer ***/
/***  lah   1.9     04/22/05    hi/lo clamp spec changed to tester   ***/
/***                            type, changed vil_vih test 1V to 4V  ***/
/***  lah   1.10    06/22/05                                         ***/
/***  rhq   1.11    08/15/05    Major change to Etests / DC test for ***/
/***                            EX compatibility                     ***/
/***  dvo   1.12    08/28/05    Fail for failed Etests               ***/
/***  rhq   1.13    09/06/05    Fix for NULL Pins in ALLPINS         ***/
/***  dvo   1.14    09/09/05    Remove TestIds                       ***/
/***  dvo   1.15    09/27/05    Add leakage test to limit MiniDiag   ***/
/***                            pins with L/B components             ***/
/***  dvo   1.16    09/27/05    Fully qualify TIDigPinLeakTest path  ***/
/***  rhq   1.17    01/02/06    MiniDiags stability and datalog fixes***/
/***  rhq   1.18    01/04/06    Set devpins with NonNullPins function***/
/***  rhq   1.19    01/16/06    Correct LoadTime MiniDiags fails on  ***/
/***                            some parts with init of IOL/IOH/VREF ***/
/***  rhq   1.20    04/27/06    Add negative ForceV leak test        ***/
/***  rhq   1.21    07/04/06    Support different limits for NewLot  ***/
/***                            vs EndLot                            ***/
/***  rhq   1.22    05/31/07    Update TISetMiniDiagPins for         ***/
/***                            TIDigPinLeakTest.tmod; Update        ***/
/***                            DigitalPinMiniDiags for              ***/
/***                            TISetMiniDiagPins Test               ***/
/***  rhq   1.23    01/15/08    Add GetPowerPins to initialization   ***/
/***  rhq   1.24    01/27/08    Fix zero pins tested bug; Add        ***/
/***                            RMMiniDiagSupply, GetMiniDiagSupply  ***/
/***                            MicroFlows; Remove unused tests      ***/
/***  rhq   1.25    01/14/08    Use fully qualified pathname for     ***/
/***                            MiniDiagsLimits                      ***/
/***  rhq   1.26    06/17/08    Removed open_clamp dcsetup in        ***/
/***                            mini_connections test;PEC tests now  ***/
/***                            use the right pin group instead of   ***/
/***                            ALLPINS;                             ***/
/***                            Enhance MiniDiagsGetPinType_MF and   ***/
/***                            MiniDiagsGetPwrType_MF;              ***/
/***                            Add GetMiniDiagPins_MF               ***/
/*** rhq    1.27    06/23/08    Removed open_clamp dcsetup in        ***/
/***                            mini_connections test; PEC tests now ***/
/***                            use the right pin group instead of   ***/
/***                            ALLPINS; MiniDiagsGetPinType_MF and  ***/
/**                             MiniDiagsGetPwrType_MF ehhanced;     ***/
/***                            Add GetMiniDiagPins_MF               ***/
/*** rhq    1.28    07/30/08    Fix ALLINS/ALLOUTS/ALLIOS bug; Fix   ***/
/***                            ROCK CPS MiniDiag bug                ***/
/*** rhq    1.29    08/08/08    Remove clamps in open_clamps         ***/
/*** rhq    1.30    02/27/09    Fixed annoying error message when    ***/
/***                            MINIDIAGSALLOUTS has no pins         ***/
/*** rhq    1.31    04/10/09    HCOVI fix in RMMiniDiagSupply_MF     ***/
/*** rhq    1.32    04/16/09    Remove commented lines in open_clams;***/
/***                            Force drivers to normal mode before  ***/
/***                            running MiniDiags on HF/HFi          ***/
/*** rhq    1.33    04/23/09    Fully qualify DriveLevelsTest path   ***/
/*** rhq    1.34    07/28/09    Set result to PASS if no pins tested ***/
/*** rhq    1.35    10/14/09    prevent PEC_Vtt_Test and             ***/
/***                            PEC_50_ohm_Test to run if total pins ***/
/***                            on MINIDIAGALLOUTS is zero to fix    ***/
/***                            FX1 Baseline 4 hangups               ***/
/*** rhq    1.36    10/26/09    Add ONEMINIDIAGTCHAN control         ***/
/*** rhq    1.37    04/28/10    Add support for DCL test             ***/
/*** rhq    1.38    12/21/10    Include MINIDIAGALLIOS in microflow  ***/
/***                            MiniDiagsClearDriveMode_MF           ***/
/*** cac    U1.0    03/10/11    Translated the evo file to Unison    ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/

/************************     Vtt voltage test    *************************/
/************************     Vtt voltage test    *************************/
/************************     Vtt voltage test    *************************/
/************************     Vtt voltage test    *************************/


__FunctionCall Use_Vtt_Load_MF {
    __WrapCells = __True;
}




/************************ 50 ohm termination test *************************/
/************************ 50 ohm termination test *************************/
/************************ 50 ohm termination test *************************/
/************************ 50 ohm termination test *************************/


__Levels level1 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "1V"; }
    	Vol = __Expression { __String = "1V"; }
    	Voh = __Expression { __String = "2V"; }
    	Iol = __Expression { __String = "0mA"; }
    	Ioh = __Expression { __String = "0mA"; }
    	Vref = __Expression { __String = "0V  "; }
    	ClampLo = __Expression { __String = "-2V"; }
    	ClampHi = __Expression { __String = "5.25V"; }
    }
}

__FunctionCall high {
    __WrapCells = __True;
}

/*
MicroFlow gg {
    Event[0] {
        Value = Expr { String = "#"; Mode = Output; }
        Index = Expr { String = "1"; Type = INTEGER; }
        Method {
                MicroFlowMid = Pin_connections;
                Pins = Expr { String = "NonNullPins(MINIDIAGPINS)"; }
                Control_mode = Expr { String = "Operation:DISCONNECT_FROM_DUT"; }
                Connection = Expr { String = "Connect:CENTRAL_PARAMETRIC_UNIT"; }
        }
    }
}
*/

/*********************** test for vil and vih and levels *******************/
/*********************** test for vil and vih and levels *******************/
/*********************** test for vil and vih and levels *******************/
/*********************** test for vil and vih and levels *******************/

__Test PEC_Levels_Test {
    __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
    __PortExpression[1] = __Expression { __String = "TRUE"; }
}


__Levels vil_1 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "1V"; }
    	Vih = __Expression { __String = "4V"; }
    }
}
__Levels vil_2 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "2V"; }
    	Vih = __Expression { __String = "4V"; }
    }
}
__Levels vil_3 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "3V"; }
    	Vih = __Expression { __String = "4V"; }
    }
}
__Levels vih_6 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "3V"; }
    	Vih = __Expression { __String = "6V"; }
    }
}
__Levels vih_5 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "3V"; }
    	Vih = __Expression { __String = "5V"; }
    }
}
__Levels vih_4 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "3V"; }
    	Vih = __Expression { __String = "4V"; }
    }
}
__Levels vil_2_ {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "-1V"; }
    	Vih = __Expression { __String = "4V"; }
    }
}

__Levels vil_0 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "2V"; }
    	Iol = __Expression { __String = "0uA"; }
    	Ioh = __Expression { __String = "0uA"; }
    	Vref = __Expression { __String = "0V"; }
    }
}
__Levels vil_250 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "250mV"; }
    	Vih = __Expression { __String = "4V"; }
    }
}
__Levels vil_500 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "500mV"; }
    	Vih = __Expression { __String = "4V"; }
    }
}

__Levels vil_1_500 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "1.5V"; }
    	Vih = __Expression { __String = "4V"; }
    }
}
__Levels vil_2_500 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "2.5V"; }
    	Vih = __Expression { __String = "4V"; }
    }
}
__Levels vil_3_500 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "3.5"; }
    	Vih = __Expression { __String = "4V"; }
    }
}
__Levels vil_4_500 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "4.5V"; }
    	Vih = __Expression { __String = "4.75V"; }
    }
}
__Levels vil_4 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "4V"; }
    	Vih = __Expression { __String = "4.75V"; }
    }
}


__Levels vil_750 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "750mV"; }
    	Vih = __Expression { __String = "4V"; }
    }
}
__Levels vil_1_750 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "1.750V"; }
    	Vih = __Expression { __String = "4V"; }
    }
}
__Levels vil_2_750 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "2.750V"; }
    	Vih = __Expression { __String = "4V"; }
    }
}
__Levels vil_3_750 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "3.750V"; }
    	Vih = __Expression { __String = "4V"; }
    }
}

__Levels vil_1_250 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "1.25V"; }
    	Vih = __Expression { __String = "4V"; }
    }
}
__Levels vil_2_250 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "2.25V"; }
    	Vih = __Expression { __String = "4V"; }
    }
}

__Levels vil_3_250 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "3.25V"; }
    	Vih = __Expression { __String = "4V"; }
    }
}
__Levels vil_4_250 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "4.25V"; }
    	Vih = __Expression { __String = "4.75V"; }
    }
}
__Levels vih_250 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "250mV"; }
    }
}
__Levels vih_2 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "2V"; }
    }
}

__Levels vih_500 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "500mV"; }
    }
}

__Levels vih_1_500 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "1.5V"; }
    }
}
__Levels vih_2_500 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "2.5V"; }
    }
}
__Levels vih_3_500 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "3.5V"; }
    }
}
__Levels vih_4_500 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "4.5V"; }
    }
}

__Levels vih_750 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "750mV"; }
    }
}
__Levels vih_1_750 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "1.75V"; }
    }
}
__Levels vih_2_750 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "2.750V"; }
    }
}
__Levels vih_3_750 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "3.750V"; }
    }
}

__Levels vih_1_250 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "1.250V"; }
    }
}
__Levels vih_2_250 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "2.250V"; }
    }
}
__Levels vih_3_250 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "3.250V"; }
    }
}
__Levels vih_3 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "3V"; }
    }
}

__Levels vih_4_250 {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = vil1;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "4.25V"; }
    }
}
/**********programmable load test and levels ***************/
/**********programmable load test and levels ***************/
/**********programmable load test and levels ***************/
/**********programmable load test and levels ***************/

__Test PEC_Loads_Test {
    __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
    __PortExpression[1] = __Expression { __String = "TRUE"; }
}



__FunctionCall loll {
    __WrapCells = __True;
}


__Levels iol_ioh_2m {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Iol = __Expression { __String = "2mA"; }
    	Ioh = __Expression { __String = "-2mA"; }
    	Vref = __Expression { __String = "0V"; }
    }
}

__Levels iol_ioh_1m {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Iol = __Expression { __String = "1mA"; }
    	Ioh = __Expression { __String = "-1mA"; }
    	Vref = __Expression { __String = "0V"; }
    }
}
__Levels iol_ioh_300n {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Iol = __Expression { __String = "300nA"; }
    	Ioh = __Expression { __String = "-300nA"; }
    	Vref = __Expression { __String = "0V"; }
    }
}
__Levels iol_ioh_4m {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Iol = __Expression { __String = "4mA"; }
    	Ioh = __Expression { __String = "-4mA"; }
    	Vref = __Expression { __String = "0V"; }
    }
}
__Levels iol_ioh_600u {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Iol = __Expression { __String = "600.0uA"; }
    	Ioh = __Expression { __String = "-600.0uA"; }
    	Vref = __Expression { __String = "0V"; }
    }
}
__Levels resetlevels {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Group = __Expression { __String = "ALLPINS"; }
    	Vref = __Expression { __String = "0V"; }
    	ClampLo = __Expression { __String = "-3V"; }
    	ClampHi = __Expression { __String = "3V"; }
    }
}



/****************** test connections of ALLPINS ******************/
__Test mini_connections {
    __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
    __PortExpression[1] = __Expression { __String = "TRUE"; }
    __PortAction[0] = __Expression { __String = "if (TICheckMiniDiagPins, NonNullPins(ALLPINS) -> MINIDIAGPINS, MINIDIAGPINS)"; }
    __PortAction[1] = __Expression { __String = "if (TICheckMiniDiagPins, NonNullPins(ALLPINS) -> MINIDIAGPINS, MINIDIAGPINS)"; }
    __Block[0] = {
        __Title = MyBlock0;
        __EnableExpression = __Expression { __String = "TRUE"; }
        __TestMethod {
            __Name = LTXC::Connections;
            TestPins = __Expression { __String = "ALLPINS"; }
            PinControl = __Expression { __String = "CONNECTION_ENUM:CONNECT_TO_DUT"; }
            SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
            ExecuteSitesSerially = __Expression { __String = "FALSE"; }
        }
    }
}


/******************* subflow control *************************/
/******************* subflow control *************************/
/******************* subflow control *************************/
/******************* subflow control *************************/

__SubFlow DigitalPinMiniDiags {
    __TestGroup CONNECTION {
        __XCoord = (80,99);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "5000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = LTXC::Connections;
                    ShowAdditionalArgs = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    TestPins = __Expression { __String = "ALLPINS"; }
                    PinControl = __Expression { __String = "CONNECTION_ENUM:CONNECT_TO_DUT"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                }
            }
        }
    }
    __TestGroup TISetMiniDiagPins {
        __XCoord = (215,101);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "6000000";
        __Exec = __Test {
            __Mask[0] = TIGlobalsMask;
            __Entry[0] = MDPinLeakTest;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __EnableExpression = __Expression { __String = "FALSE"; }
            }
        }
    }
    __TestGroup TIDigPinMiniDiagLimitsTest {
        __XCoord = (360,110);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "1000000";
        __Exec = __Test {
            __Mask[0] = TIGlobalsMask;
            __Entry[0] = TIDigPinMDLimits;
            __Entry[1] = GetMiniDiagPins_ALLINS_F;
            __Entry[2] = GetMiniDiagPins_ALLOUTS_F;
            __Entry[3] = GetMiniDiagPins_ALLIOS_F;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __EnableExpression = __Expression { __String = "FALSE"; }
            }
        }
    }
    __TestGroup PEC_LEVELS_TEST {
        __XCoord = (527,108);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "10000000";
        __Exec = __Test {
            __Mask[0] = TIGlobalsMask;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block2;
                __TestMethod {
                    __Name = TIDigPinDriveLevelsTest;
                    devpins = __Expression { __String = "MINIDIAGPINS.Meas"; }
                }
            }
            __Block[1] = {
                __Title = Block1;
                __EnableExpression = __Expression { __String = "FALSE"; }
            }
        }
    }
    __TestGroup DCL_Test {
        __XCoord = (720,70);
        __InputPosition = 0;
        __TestID = "2000000";
        __Exec = __Test {
            __Mask[0] = TIGlobalsMask;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = GetDateTime;
                }
            }
            __Block[1] = {
                __Title = Block2;
                __TestMethod {
                    __Name = DriverTest;
                    ALL_pins = __Expression { __String = "MINIDIAGPINS"; }
                    datetime = __Expression { __String = "DCL_Test.Block1.Value"; }
                }
            }
            __Block[2] = {
                __Title = Block3;
                __TestMethod {
                    __Name = LoadVTest;
                    ALL_pins = __Expression { __String = "MINIDIAGPINS"; }
                    datetime = __Expression { __String = "DCL_Test.Block1.Value"; }
                }
            }
        }
    }
    __TestGroup PEC_Vtt_Test {
        __XCoord = (666,219);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "7000000";
        __Exec = __Test {
            __Mask[0] = TIGlobalsMask;
            __Entry[0] = Use_VTT_Loads_Normal;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = TIDigPinVttTest;
                    devpins = __Expression { __String = "MINIDIAGALLOUTS"; }
                }
            }
        }
    }
    __TestGroup PEC_50_ohm_Test {
        __XCoord = (462,311);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "4000000";
        __Exec = __Test {
            __Mask[0] = TIGlobalsMask;
            __Entry[0] = Use_VTT_Loads_Normal;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = TIDigPin50ohmTest;
                    devpins = __Expression { __String = "MINIDIAGALLOUTS"; }
                }
            }
        }
    }
    __Node FlowNode_69 {
        __XCoord = (597,402);
        __InputPosition = 271;
        __TestID = "";
        __PortSelect = "0";
        __PortNumber = 0;
    }
    __StartNode = CONNECTION;
    __PortConnections {
        CONNECTION __Port[0] = TISetMiniDiagPins;
        TISetMiniDiagPins __Port[0] = TIDigPinMiniDiagLimitsTest;
        TISetMiniDiagPins __Port[1] = TIDigPinMiniDiagLimitsTest;
        TIDigPinMiniDiagLimitsTest __Port[0] = PEC_LEVELS_TEST;
        TIDigPinMiniDiagLimitsTest __Port[1] = PEC_LEVELS_TEST;
        PEC_LEVELS_TEST __Port[0] = PEC_Vtt_Test;
        PEC_LEVELS_TEST __Port[1] = PEC_Vtt_Test;
        PEC_Vtt_Test __Port[0] = PEC_50_ohm_Test;
        PEC_Vtt_Test __Port[1] = PEC_50_ohm_Test;
        PEC_50_ohm_Test __Port[0] = FlowNode_69;
        PEC_50_ohm_Test __Port[1] = FlowNode_69;
    }
}

__FunctionCall SetMiniDIAGPins {
    __WrapCells = __True;
    __Function = TIDigPinDriveLevelsTest;
}
__FunctionCall MiniDGetPinType {
    __WrapCells = __True;
}
__FunctionCall DigPinDriveLevelsTest {
    __WrapCells = __True;
    __Function = TIDigPinDriveLevelsTest;
    devpins = __Expression { __String = "MINIDIAGPINS.Meas"; }
}
__FunctionCall MDPinLeakTest {
    __WrapCells = __True;
    __Function = TIDigPinLeakTest;
    ALL_pins = __Expression { __String = "ALLPINS"; }
}
__FunctionCall TIDigPinMDLimits {
    __WrapCells = __True;
    __Function = TIDigPinMiniDiagLimits;
    devpins = __Expression { __String = "MINIDIAGPINS"; }
    sim_value = __Expression { __String = "TM_RESULT:TM_PASS"; }
}
__FunctionCall GetMiniDiagSupply_MF {
    __WrapCells = __True;
    __Function = GetMiniDiagSupply;
}
__FunctionCall GetMiniDiagPins_ALLINS_F {
    __WrapCells = __True;
    __Function = GetMiniDiagPins_ALLINS;
}
__FunctionCall GetMiniDiagPins_ALLOUTS_F {
    __WrapCells = __True;
    __Function = GetMiniDiagPins_ALLOUTS;
}
__FunctionCall GetMiniDiagPins_ALLIOS_F {
    __WrapCells = __True;
    __Function = GetMiniDiagPins_ALLIOS;
}
__FunctionCall Use_VTT_Loads_Normal {
    __WrapCells = __True;
    __Function = Use_Vtt_Load;
    allouts = __Expression { __String = "MINIDIAGALLOUTS"; }
}

/**********added open clamps to last test in minidiag to prevent clamp error************/
/***************************************************************************************/
__Levels open_clamps {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Group = __Expression { __String = "MINIDIAGALLOUTS"; }
    	Vref = __Expression { __String = "0V"; }
    }
    __Column[1] {
    	__LevelsColumnType = evDigitalType;
    	__Group = __Expression { __String = "MINIDIAGALLINS"; }
    }
}


/*************************************/
/***       set minidiag pins       ***/
/*************************************/


__Test TISetMiniDiagPins2 {
    __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
    __PortExpression[1] = __Expression { __String = "TRUE"; }
}

__FunctionCall TISetMiniDiagPins2_MF {
    __WrapCells = __True;
}


__FunctionCall TISetMiniDiagPins_MF {
    __WrapCells = __True;
}


__FunctionCall MiniDiagsGetPinType_MF {
    __WrapCells = __True;
}


__FunctionCall MiniDiagsGetSupplyType_MF {
    __WrapCells = __True;
}


__FunctionCall MiniDiagsGetPwrType_MF {
    __WrapCells = __True;
}



/*************************************/
/***       set minidiag limits     ***/
/*************************************/
__Test SetMiniDiagDigLimits {
    __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
    __PortExpression[1] = __Expression { __String = "TRUE"; }
}


__FunctionCall RMMiniDiagSupply_MF {
    __WrapCells = __True;
}



__FunctionCall GetMiniDiagPins_MF {
    __WrapCells = __True;
}



__FunctionCall MiniDiagsClearDriveMode_MF {
    __WrapCells = __True;
}




__Test DCLTest {
    __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
    __PortExpression[1] = __Expression { __String = "TRUE"; }
}

Unison:U1.0b:S5.1;

                                     /* 5.7 */

 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIAnalogInstrumentMiniDiags.evo                
        VERSION NO.     : U1.0
        FILE CREATED    : 02/18/11 14:03:57
        PREVIOUS DELTA  : 07/13/10 09:14:05
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIAnalogInstrumentMiniDiags.evo
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIAnalogInstrumentMiniDiags.evo  ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     03/29/05    First release of TIAnalogInstrumentMD***/
/***  dvo   1.2     03/29/05    Change names of MiniDiag tmod files  ***/
/***  dvo   1.3     03/29/05    Correct names of ETests              ***/
/***  dvo   1.4     03/29/05    Complete initial integration of M/S  ***/
/***                            MiniDiags tests                      ***/
/***  dvo   1.5     04/01/05    Change logic in tests to default to  ***/
/***                            PASS, fail only on a FAIL result     ***/
/***  dvo   1.6     04/01/05    Log each test complete to Dataviewer ***/
/***  dvo   1.7     04/12/05    Fully qualify pathnames of tmod files***/
/***  dvo   1.8     05/07/05    Add TISMSInitTest                    ***/
/***  rhq   1.9     01/15/08    CPS MiniDiags only on non-FX1 systems***/
/***  dvo   1.10    09/22/08    CPS MiniDiags set to generate fails  ***/
/***                            in MiniDiags if it fails             ***/
/***  rhq   1.11    03/26/09    Enable HCOVI MiniDiags               ***/
/***  rhq   1.12    04/16/09    Fix expression typo                  ***/
/***  rhq   1.13    07/09/10    Return result from TICPSMiniDiagTest ***/
/***  rhq   1.14    07/13/10    Fix for NonNullPins                  ***/
/***  cac  U1.0     03/10/11    Translated the evo file to Unison    ***/
/***                                                                 ***/
/***********************************************************************/


__Test TICPSMiniDiagTest {
    __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
    __PortExpression[1] = __Expression { __String = "TRUE"; }
}

__Test TISMSInitTest {
    __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
    __PortExpression[1] = __Expression { __String = "TRUE"; }
}

__Test TISMSMiniDiagTest {
    __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
    __PortExpression[1] = __Expression { __String = "TRUE"; }
}

Unison:U1.0b:S5.1;
                            
                           /* 5.7 */

/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIDCTable.evo                
        VERSION NO.     : U1.0
        FILE CREATED    : 02/18/11 14:03:54
        PREVIOUS DELTA  : 08/12/04 13:28:33
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIDCTable.evo
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIDCTable.evo                    ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     10/07/00    First release of TIDCTable           ***/
/***  cac  U1.0     03/10/11    Translated the evo file to Unison    ***/
/***                                                                 ***/
/***********************************************************************/

__Levels TIZSetupDC {
    __Column[0] {
    	__LevelsColumnType = evDigitalType;
    	__Title = TIZSetupPinsDC;
    	__Group = __Expression { __String = "TIZSetupPins"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "300mV"; }
    	Vol = __Expression { __String = "0V"; }
    	Voh = __Expression { __String = "0V"; }
    	Iol = __Expression { __String = "0mA"; }
    	Ioh = __Expression { __String = "0mA"; }
    	Vref = __Expression { __String = "0V"; }
    }
}

Unison:U0.2:S4.3;

                            /* 5.7 */

/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIstandards.evo                
        VERSION NO.     : U.1.0
        FILE CREATED    : 02/18/11 14:03:46
        PREVIOUS DELTA  : 04/27/00 16:33:08
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIstandards.evo
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIstandards.evo                  ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     04/27/00    First SCCS release of Fusion stdprog ***/
/***        1.2 dvo 04/27/00    Remove "C" SCCS string               ***/
/***  cac  U1.0     03/10/11    Translated the evo file to Unison    ***/
/***                                                                 ***/
/***********************************************************************/




__Spec TIGlobals {
    __Category TIGlobalTypes {
      Mode125MHz = "16ns";
      Mode250MHz = "8ns";
    }
    __ParamGlobals {
      Mode125MHz { Type = s;        Comment = "Used to select tester mode in Default WF Tables"; }
      Mode250MHz { Type = s;        Comment = "Used to select tester mode in Default WF Tables"; }
    }
}
__Mask TIGlobalsMask {
    __MaskDefault = Typ;
    __Mode125MHz  = Typ;
    
}
__ExtInterface Manual_Qterm {
    	__Name[0] = Qterm;
}
__ExtInterface Manual_TFCD20 {
    	__Name[0] = TFCD20;
}
__ExtInterface Manual_ST2000 {
    	__Name[0] = ST2000;
}

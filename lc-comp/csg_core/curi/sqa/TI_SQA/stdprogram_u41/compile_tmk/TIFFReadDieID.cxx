/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIFFReadDieID.cxx                
        VERSION NO.     : 1.65
        FILE CREATED    : 11/29/12 14:31:35
        PREVIOUS DELTA  : 02/16/11 13:39:07
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIFFReadDieID.cxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/
     
/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIFFReadDieID.cxx                ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     03/10/04    First release of TIFFReadDieID       ***/
/***  dvo   1.2     03/29/04    Fixes for R6 compiler                ***/
/***  dvo   1.3     04/01/04    Change loop variable decs to maintain***/
/***                            R6 and pre-R6 compatibility          ***/
/***  hho   1.4     04/06/04    Add verbose msg in the               ***/
/***                            EVe_ResponseDataReceive function.    ***/
/***                            Add BitOrder argument to             ***/
/***                            UpdateFinalString & UpdateZeroString ***/
/***                            functions.                           ***/ 
/***  hho   1.5     04/12/04    Define DieID_DEBUG variable          ***/ 
/***  hho   1.6     04/20/04    Update DieID spec R1p3 to R1p33.     ***/  
/***                            Add variables RESERVED3 & RESERVED4. ***/
/***  hho   1.7     05/04/04    Update the FabCode format and use    ***/ 
/***                            TWPDLDataLogC035DieID to decrease    ***/
/***                            test time.                           ***/
/***  hho   1.8     05/06/04    Update the Fabcode XRef to DieID     ***/
/***                            spec 1.33.                           ***/
/***  hho   1.9     06/10/04    Update the ParamCheck function.      ***/
/***  hho   1.10    06/11/04    Added the capability to read the     ***/ 
/***                            additional reserved repaired rows.   ***/
/***  hho   1.11    06/18/04    Remove unused functions & comments.  ***/ 
/***  hho   1.12    07/07/04    Changed Threads == NULL to TR_NO_INT.***/ 
/***  hho   1.13    07/27/04    Added the local FlipString function. ***/ 
/***                            Add the BitOrder case handling.      ***/
/***  hho   1.14    07/29/04    Comment out the testcase.            ***/ 
/***  hho   1.15    08/16/04    Move the FuseFarmGet prior to the    ***/ 
/***                            GetProtectBits function.             ***/
/***                            Move Initialization outside Site loop.**/
/***  hho   1.16    09/07/04    Modify to test multisite in parallel.***/ 
/***  hho   1.17    09/07/04    Update comment.                      ***/ 
/***  dvo   1.18    09/15/04    Modify declaration of EVs_site to be ***/
/***                            compatible with R11 and R12 C compile***/
/***  hho   1.19    09/30/04    Added the option to use the          ***/ 
/***                            Hardcoded RowAddr DieID pattern to   ***/ 
/***                            avoid pattern update and reload for  ***/
/***                            test time reduction.                 ***/
/***                            Use LogData function in TWDatalog    ***/
/***                            section to send multi-site DieID data***/
/***                            to testware.                         ***/
/***  hho   1.20    10/04/04    Remove the strcpy in the TWDatalog   ***/ 
/***                            section since the TWPDLexterns.cxx is***/
/***                            updated to use constant char* logval.***/
/***  hho   1.21    10/04/04    Remove tbuf variables in TWDatalog.  ***/ 
/***  hho   1.22    10/25/04    Change RESERV2*, RESERV3*, RESERV4*  ***/
/***                            to RESERV4*, RESERV2*, RESERV3*.     ***/ 
/***  hho   1.23    04/01/05    Add Fabsites FS_SMIC12E & FS_SMIC8A. ***/
/***  hho   1.24    04/21/05    Add Fabsites FS_TSMC14.              ***/
/***                            Reverse the order of WP & RP arguments**/ 
/***                            in the GetProtectBits function call. ***/ 
/***  hho   1.25    09/21/05    This version is supported by         ***/
/***                            R12.2.x OS and later only.           ***/
/***                            Remove the include of                ***/
/***                            TWPDLGlobals.hxx & TWPDLexterns.cxx. ***/
/***                            Add the include of TWPDLexterns.hxx. ***/
/***                            Remove PSDelay & use PSDelay value   ***/
/***                            sets in TIFuseFarmSupport.hxx.       ***/
/***  dvo   1.26    09/27/05    Include TWPDLGlobals.hxx             ***/
/***  hho   1.27    12/21/05    Change Parity to RepairBit           ***/
/***                            Update VddVolts levels.              ***/
/***  hho   1.28    02/03/06    Add TW send of actual programmed     ***/
/***                            DEVREG & DEVSUCCESS = '0' when       ***/
/***                            DieID fails.                         ***/
/***                            Initialize DEV param to -1 or '-1'.  ***/
/***  hho   1.29    03/06/06    Correct the returns of BadRepRow &   ***/
/***                            data from ReadUpdateRowAddrBlk fnc.  ***/
/***  dvo   1.30    05/19/06    Updates for Linux                    ***/
/***  hho   1.31    05/19/06    Check for the execution error on     ***/
/***                            ReadUpdateRowAddrBlk/FuseFarmSet/    ***/ 
/***                            FuseFarmGet func. & return FAIL if   ***/ 
/***                            this execution fails.                ***/ 
/***                            Change ReadUpdateRowAddrBlk fnc.type ***/ 
/***                            from void to boolean &               ***/ 
/***                            add return TRUE.                     ***/
/***                            Use switch function to determine the ***/ 
/***                            repair row.                          ***/ 
/***                            Add VirginDie argument.              ***/
/***  hho   1.32    07/12/06    Updates for Linux                    ***/
/***  hho   1.33    07/13/06    Update the Checksum check algorithm. ***/
/***  hho   1.34    09/19/06    Add C021 DieID support               ***/
/***                            Add FS_CSM7 FabCode                  ***/
/***  hho   1.35    10/02/06    No update                            ***/
/***  hho   1.36    10/04/06    Prefix DEVRESERVED(1,2,3,4), DEVCB & ***/
/***                            DEVREG with '0b'.                    ***/
/***                            Update method to use concatSprintf   ***/
/***                            and Switch func.                     ***/
/***  hho   1.37    10/27/06    Change the initialization for DEVCB, ***/
/***                            DEVREG, DEVRESERVED(1,2,3,4) from    ***/
/***                            "0b" to "-1".                        ***/
/***                            Add testware variables DEVCBTW,      ***/
/***                            DEVREGTW & DEVRESERVED(1,2,3,4)TW.   ***/
/***                            Prefix testware variables w/ "0b".   ***/
/***  hho   1.38    11/01/06    Turn off SIMULATION                  ***/
/***                            Move DEVRESERVED2,3,4 initialization ***/
/***                            inside the if condition.             ***/
/***  hho   1.39    01/05/07    Remove LBE-defined bits 64-95 &      ***/
/***                            Make_defined bits 102-112 from C021  ***/
/***                            Checksum calculation.                ***/
/***                            Create a seperate Checksum calc. for ***/
/***                            C021 Technology.                     ***/
/***  hho   1.40    01/12/07    Update C021 cksum calculation to     ***/
/***                            exclude LBE or Make defined bits.    ***/
/***                            Add C021_LBEBITS cksum calculation   ***/
/***                            with LBE defined bits.               ***/
/***                            Add C021_MAKEBITS cksum calculation  ***/
/***                            with Make defined bits.              ***/
/***  hho   1.41    01/19/07    Add C021_ALLBITS (tech 5) to include ***/
/***                            LBE or Make defined bits in cksum    ***/
/***                            calculation same as C027.            ***/
/***  hho   1.42    02/20/07    Remove the local FlipString func. &  ***/
/***                            use the global FlipString func. from ***/
/***                            TIFuseFarmSupport.                   ***/
/***                            Change the initial DieID pattern     ***/
/***                            execution from setup_execute_patterns***/
/***                            to execute_patterns.                 ***/
/***  hho   1.43    03/16/07    Add the check for 7 digit LotID.     ***/
/***                            Pad 0's when LotID < 7 digits.       ***/
/***                            Print error msg when LotID > 7 digits.**/
/***  hho   1.44    04/19/07    Set RepairRow to 0 when              ***/ 
/***                            CurrentRowAddr < StartRowNum.        ***/ 
/***  hho   1.45    05/30/07    Remove 0V PS setup for DieIDThrd &   ***/
/***                            Threads initial pattern executions.  ***/
/***  hho   1.46    05/31/07    Add get_voltage_ps of VppPin         ***/
/***                            from level object & re-setup this    ***/
/***                            level before exit test method.       ***/
/***  hho   1.47    06/12/07    Restore power supply with all initial***/
/***                            PS parameters: level, current range &***/
/***                            clamp, control mode and delay.       ***/
/***  hho   1.48    06/12/07    Restore power supply current range   ***/
/***                            with current clamp.                  ***/
/***  hho   1.49    07/16/07    Use pin counter loop to store the    ***/
/***                            voltage level & current clamp/range  ***/
/***                            for each supply pin defined in VddPin***/
/***                            argument. Restore these supply pins  ***/
/***                            to its own initial voltage level.    ***/
/***  hho   1.50    09/06/07    Use VDD level from LevelTool for     ***/
/***                            default VddVoltages.                 ***/
/***                            Add the error check for initial power***/
/***                            supply level.                        ***/
/***                            Remove SIMULATION variable.          ***/
/***  hho   1.51    09/10/07    Add multi-site loop for              ***/
/***                            initial_supply_value.                ***/
/***  hho   1.52    10/05/07    Add the printout of LotID # & DieID  ***/
/***                            Register when LotID > 7 digits.      ***/
/***                            Add CheckSumInc argument.            ***/
/***                            Use CheckSumInc & Technology enums to***/
/***                            determine if MAKE and/or LBE bits    ***/
/***                            will be included in checksum calc.   ***/
/***  hho   1.53    11/08/07    Use FuseFarmGetDieID function which  ***/
/***                            contains custom etic                 ***/
/***                            Eve_ResponseDataReceive to capture   ***/
/***                            DieID data instead of FuseFarmGet    ***/
/***                            function on all tester types except  ***/
/***                            VX6 or EX tester.                    ***/
/***  hho   1.54    11/08/07    Updated # defined                    ***/
/***  hho   1.55    02/19/08    Modified to use FuseFarmGetDieID fnc.***/
/***                            which contains custom etic           ***/
/***                            Eve_ResponseDataReceive to capture   ***/
/***                            DieID data instead of FuseFarmGet    ***/
/***                            function on VX500.  All tester types ***/
/***                            use enVision etic capture_all_cycles.***/
/***  hho   1.56    05/05/08    Correct switch (intfabbe)            ***/
/***  hho   1.57    05/07/08    Update for safe string handling.     ***/
/***  hho   1.58    07/31/08    Modified to use FuseFarmGetDieID fnc.***/
/***                            which contains custom etic           ***/
/***                            Eve_ResponseDataReceive to capture   ***/
/***                            DieID data instead of FuseFarmGet    ***/
/***                            function on VX250 and VX500.  All    ***/
/***                            other tester types use enVision etic ***/
/***                            capture_all_cycles.                  ***/
/***  hho   1.59    09/03/09    Add FS_SAMSUNG1 FabCode N-           ***/
/***  hho   1.60    02/08/10    Remove FuseFarmGetDieID function     ***/
/***                            calls and to use enVision etic       ***/
/***                            capture_all_cycles to capture DieID  ***/
/***                            data on all tester types.            ***/
/***  hho   1.61    02/09/10    Add C014_SR70 technology.            ***/
/***                            Update ParamCheck for DieIDStartRow. ***/
/***                            If Technology = 8 (C014_SR70),       ***/
/***                             the valid DieIDStartRow = 1,3 & 5.  ***/
/***                            If Technology != 8 (non-C014_SR70),  ***/
/***                             the valid DieIDStartRow = 1,3,5 & 9.***/
/***                            Use GetControlBits for C014_SR70     ***/
/***                            instead of GetProtectBits to obtain  ***/
/***                            bits 32 & 33.                        ***/
/***                            If both bits 32 & 33 are TRUE,       ***/
/***                             then Row is repaired.               ***/
/***  hho   1.62    03/03/10    Correct syntax error on Param Check. ***/
/***  hho   1.63    04/29/10    Add PartialDieID capability for all  ***/
/***                            FuseFarm technologies.               ***/
/***  rhq   1.64    04/24/10    Add C014_SR70 (Technology = 8) in    ***/
/***                            ReadUpdateRowAddrBlk                 ***/
/***  jdj   1.65    11/03/10    Add FS_RFAB FabCode 8-               ***/
/***                                                                 ***/
/***********************************************************************/

// ****************************************************************************
// * This routine is supported by enVision R12.2.x OS and later
// * Module : TIFFReadDieID.cxx
// * Purpose: Microflow method for programming C027 FuseFarm register
// * TESTER MODEL: LTX FUSION VX250 / VX3 / VX4 / EX
// *   
// * Revision History:
// * HongHo     03/10/04       First release of TIFFReadDieID 
// * dvo        03/29/04       Corrections for R6 compiler
// * dvo        04/01/04       Change loop variable decs to maintain R6 
// *                           and pre-R6 compatibility
// * HongHo     04/06/04       Add BitOrder argument to UpdateFinalString 
// *                           & UpdateZeroString functions. 
// * HongHo     04/12/04       Define DieID_DEBUG variable 
// * HongHo     04/20/04       Update DieID spec R1p3 to R1p33. 
// *                           Add variables RESERVED3 & RESERVED4. 
// * HongHo     05/04/04       Update the FabCode format & use  
// *                           TWPDLDataLogC035DieID to decrease test time.
// * HongHo     05/06/04       Update the Fabcode XRef to DieID spec 1.33. 
// * HongHo     06/10/04       Update the ParamCheck function. 
// * HongHo     06/11/04       Added the capability to read the additional reserved 
// *                           repaired rows.  Use the following algorithm to
// *                           determine which reserved repair row is used to replace
// *                           the bad DieID row:
// *                           If Repair bit (bit 32) on the bad DieID row is blown and
// *                           1. Data starts @ row 3,  
// *                              129 <= # data fuses <= 320 (5 to 10 rows of data fuses): 
// *                              - Bad row is odd  -> repaired by row 2.   
// *                              - Bad row is even -> repaired by row 1.   
// *                           2. Data starts @ row 5, 
// *                              321 <= # data fuses <=736 (11 to 23 rows of data fuses): 
// *                              - Bad row mod 4 = 3 -> repaired by row 4.   
// *                              - Bad row mod 4 = 2 -> repaired by row 3.   
// *                              - Bad row mod 4 = 1 -> repaired by row 2.   
// *                              - Bad row mod 4 = 0 -> repaired by row 1.   
// *                           3. Data starts @ row 9,
// *                              737 <= # data fuses (24 to 55 rows of data fuses): 
// *                              - Bad row mod 8 = 7 -> repaired by row 8.   
// *                              - Bad row mod 8 = 6 -> repaired by row 7.   
// *                              - Bad row mod 8 = 5 -> repaired by row 6.   
// *                              - Bad row mod 8 = 4 -> repaired by row 5.   
// *                              - Bad row mod 8 = 3 -> repaired by row 4.   
// *                              - Bad row mod 8 = 2 -> repaired by row 3.   
// *                              - Bad row mod 8 = 1 -> repaired by row 2.   
// *                              - Bad row mod 8 = 0 -> repaired by row 1.   
// *                           If the DieID row starts @ row 1 (4 rows of data fuses):
// *                           redundant row 0 will be used to repair the bad DieID 
// *                           row. The bad DieID row's Repair bit will be 
// *                           blown.  The 1st 6 bits on redundant row 0 will be    
// *                           blown with the address of the bad row.  
// * HongHo     06/18/04       Remove unused functions & comments. 
// * HongHo     07/07/04       Changed Threads == NULL to TR_NO_INT since Threads 
// *                           is of type integer.  
// * HongHo     07/27/04       Added the static FlipString function to handle 
// *                           BitOrder case locally instead of in the TIFuseFarmSupport files. 
// * HongHo     07/29/04       Comment out the testcase. 
// * HongHo     09/07/04       Modify to test multisite in parallel. 
// * HongHo     09/30/04       Added the option to use the Hardcoded RowAddr DieID pattern to  
// *                           avoid pattern update and reload for test time reduction. 
// *                           The test method now has the following flows:
// *                           Flow #1:
// *                           - If Hardcoded RowAddr DieID pattern from the DieIDThrd argument & 
// *                             Programmable RowAddr pattern from the Threads argument is not available,
// *                             issue an error message. 
// *                           Flow #2 is useful when the device DieID starts from row 1 and no 
// *                           repaired row data needed to be read from the reserved repaired rows or
// *                           when there is no repaired was done on the DieID rows.  This flow has the lowest
// *                           test time since no pattern update and reload is needed: 
// *                           - If Hardcoded RowAddr DieID pattern from the DieIDThrd argument is available, 
// *                               - Use FuseFarmGet to read the Row Data @ following pattern labels
// *                                 for all sites in parallel:  
// *                                    Read_RowData1, Read_RowData2, Read_RowData3, Read_RowData4
// *                               - Use GetProtectBits to read the Repair bit for each site.
// *                               - If the Repair bit > 0 to indicate the row contains bad data,
// *                                 - Remove the failed site(s).
// *                                 - If Programmable RowAddr pattern is not available,
// *                                   - No further data analysis on the failed site(s) will be done
// *                                   - Return a FAIL.
// *                               - If the Repair bit < 0 to indicate the row contains good data,
// *                                   - Save the Row Data to the DEVREG for further analysis.
// *                               - If Programmable RowAddr pattern is available and  
// *                                 there are site(s) were removed due to RepairBit > 0,
// *                                 - Use the ReadUpdateRowAddrBlk function to re-test 
// *                                   the removed site(s) with RepairBit > 0. 
// *                                 - Use the algorithm to determine and read the repaired DieID row(s).  
// *                                   the the read the repaired DieID row(s).
// *                                 - Save these Row Data to the DEVREG for further analysis.
// *                           Flow #3 is useful when there is the Hardcoded RowAddr DieID pattern is not 
// *                           available; and the DieID starts from row 3, 5 or 7 which allow the device
// *                           with more flexibility to repair the bad DieID rows with the reserved repaired
// *                           rows from row 0 - 6. This flow requires the pattern update and reload.  
// *                           Therefore, the test time on this flow will be longer than Flow #2. 
// *                           - If only Programmable RowAddr pattern from the Threads argument is available, 
// *                             use the ReadUpdateRowAddrBlk function to test the DieID.
// *                              - Save these Row Data to the DEVREG for further analysis.
// *                           Use LogData function in TWDatalog section to send multi-site DieID data
// *                           to testware.  The test method will only send DieID data from site(s) 
// *                           with DEVSUCCESS = 1 (PASS DieID test) to testware database.
// * HongHo     10/04/04       Remove the strcpy in the TWDatalog section since the TWPDLexterns.cxx is 
// *                           updated to use constant char* logval.
// *                           Remove tbuf variables in TWDatalog.
// * HongHo     10/25/04       Change RESERV2*, RESERV3*, RESERV4* to RESERV4*, RESERV2*, RESERV3*. 
// * HongHo     04/01/05       Add Fabsites FS_SMIC12E & FS_SMIC8A. 
// * HongHo     04/21/05       Add Fabsites FS_TSMC14. 
// *                           Reverse the order of WP & RP arguments in the GetProtectBits function call. 
// * HongHo     09/21/05       This version is supported by R12.2.x OS and later only. 
// *                           Remove the include of TWPDLGlobals.hxx & TWPDLexterns.cxx. 
// *                           Add the include of TWPDLexterns.hxx. 
// *                           Remove PSDelay & use PSDelay value sets in TIFuseFarmSupport.hxx.
// * HongHo     12/21/05       Change Parity to RepairBit 
// *                           Update VddVolts levels.    
// * HongHo     02/03/06       Add TW send of actual programmed DEVREG & DEVSUCCESS = '0' when
// *                           DieID fails.
// *                           Initialize DEV param to -1 or '-1'.
// * HongHo     03/06/06       Correct the returns of BadRepRow & data from ReadUpdateRowAddrBlk fnc.
// * HongHo     05/19/06       Updates for Linux
// * HongHo     05/19/06       Check for the execution error on ReadUpdateRowAddrBlk/FuseFarmSet/    
// *                           FuseFarmGet func. & return FAIL if this execution fails.  
// *                           Change ReadUpdateRowAddrBlk fnc.type from void to boolean &
// *                           add return TRUE.                     
// *                           Use switch function to determine the repair row.                          
// *                           Add VirginDie argument.
// * HongHo     07/13/06       Update the Checksum check algorithm.
// * HongHo     09/19/06       Add C021 DieID support    
// *                           Add FS_CSM7 FabCode.  
// * HongHo     10/04/06       Prefix DEVRESERVED(1,2,3,4), DEVCB & DEVREG with '0b'    
// *                           Update method to use concatSprintf and Switch func.  
// * HongHo     10/27/06       Change the initialization for DEVCB, DEVREG, DEVRESERVED(1,2,3,4) 
// *                           from "0b" to "-1".
// *                           Add testware variables DEVCBTW, DEVREGTW & DEVRESERVED(1,2,3,4)TW.
// *                           Prefix testware variables w/ "0b".
// * HongHo     11/01/06       Turn off SIMULATION  
// *                           Move DEVRESERVED2,3,4 initialization inside the if condition.
// * HongHo     01/05/07       Remove LBE-defined bits 64-95 & Make_defined  
// *                           bits 102-112 from C021 Checksum calculation.
// *                           Create a seperate Checksum calc. for C021 Technology.
// * HongHo     01/12/07       Update C021 cksum calculation to exclude LBE or Make defined bits.
// *                           Add C021_LBEBITS cksum calculation with LBE defined bits.
// * HongHo     01/19/07       Add C021_ALLBITS (tech 5) to include LBE or Make defined bits 
// *                           in cksum calculation same as C027.
// * HongHo     02/20/07       Remove the local FlipString func. & use the global FlipString 
// *                           func. from TIFuseFarmSupport.
// *                           Change the initial DieID pattern execution from
// *                           setup_execute_patterns to execute_patterns.
// * HongHo     03/16/07       Add the check for 7 digit LotID.
// *                           Pad 0's when LotID < 7 digits.
// *                           Print error msg when LotID > 7 digits.
// * HongHo     04/19/07       Set RepairRow to 0 when CurrentRowAddr < StartRowNum. 
// * HongHo     05/30/07       Remove 0V PS setup for DieIDThrd & Threads initial pattern executions.
// * HongHo     05/31/07       Add get_voltage_ps of VppPin from level object & re-setup this
// *                           level before exit test method.   
// * HongHo     06/12/07       Restore power supply with all initial PS parameters: 
// *                           level, current range & clamp, control mode and delay.
// *                           Restore power supply current range with current clamp.
// * HongHo     07/16/07       Use pin counter loop to store the voltage level & 
// *                           current clamp/range for each supply pin defined in VddPin
// *                           argument. Restore these supply pins to its own initial voltage level.
// *                           This change is needed to handle with case of more than one 
// *                           power supply pin used in VddPin having the different IccMax.
// * HongHo     09/06/07       Use VDD level from LevelTool for default VddVoltages.
// *                           Add the error check for initial power supply level.
// *                           Remove SIMULATION variable.
// * HongHo     09/10/07       Add multi-site loop for initial_supply_value.
// * HongHo     10/05/07       Add the printout of LotID # & DieID Register when LotID > 7 digits.      
// *                           Add CheckSumInc argument.            
// *                           Use CheckSumInc & Technology enums to determine if     
// *                           MAKE and/or LBE bits will be included in checksum calc.   
// * HongHo     11/08/07       Use FuseFarmGetDieID function which contains custom etic
// *                           Eve_ResponseDataReceive to capture DieID data instead of  
// *                           FuseFarmGet function on all tester types except VX6 or EX tester.
// *                           Update # defined
// * HongHo     02/19/08       Modified to support multi-site test programs.  Use FuseFarmGetDieID  
// *                           fnc. which contains custom etic Eve_ResponseDataReceive to capture
// *                           DieID data instead of FuseFarmGet function on VX500.  
// *                           All tester types use enVision etic capture_all_cycles.
// * HongHo     05/05/08       Correct switch (intfabbe).  
// * HongHo     05/07/08       Update for safe string handling.
// * HongHo     07/31/08       Modified to use FuseFarmGetDieID fnc. which contains custom etic
// *                           Eve_ResponseDataReceive to capture DieID data instead of 
// *                           FuseFarmGet function on VX250 and VX500.  All other tester 
// *                           types use enVision etic capture_all_cycles.
// * HongHo     09/03/09       Add FS_SAMSUNG1 fabcode N-
// * HongHo     02/08/10       Remove FuseFarmGetDieID function calls and use enVision etic capture_all_cycles 
// *                           to capture DieID data on all tester types.
// * HongHo     02/09/10       Add C014_SR70 technology.          
// *                           Update ParamCheck for DieIDStartRow.
// *                           If Technology = 8 (C014_SR70), the valid DieIDStartRow = 1,3 & 5.
// *                           If Technology != 8 (non-C014_SR70), the valid DieIDStartRow = 1,3,5 & 9.
// *                           Use GetControlBits for C014_SR70 instead of GetProtectBits to obtain bits 32 & 33.
// *                           If both bits 32 & 33 are TRUE, then Row is repaired.
// * HongHo     03/03/10       Correct syntax error on Param Check.          
// * HongHo     04/29/10       Add PartialDieID capability for all FuseFarm technologies.
// *                           With PartialDieID argument sets to TRUE, the XCoord, YCoord and wafer # are  
// *                           the only bits are supposed to be programmed on the 4th DieID row of  
// *                           the FuseROM block.  The remaining bits supposed be all 0's. 
// *                           This test method will calculate the integer values of 
// *                           XCoord, YCoord and wafer # on the 4th DieID row.  
// *                           Then compare these values to the TIGlobals values STPTWX, STPTWY and integer value of 
// *                           wafer number extracted from TIWaferID string.   
// *                           If STPTWX = the programmed XCoord value, STPTWY = the programmed YCoord value and   
// *                           the extracted wafer number from TIWaferID = the programmed wafer number,
// *                           then TIFFReadDieID will return PASS result, else return a FAIL result.   
// * ReneQ      05/20/10       Add C014_SR70 (Technology = 8) in ReadUpdateRowAddrBlk
// * JojodJ     11/03/10       Add FS_RFAB fabcode 8-
//******************************************************************************
     
#include "TIFFReadDieID.hxx"
#include "TIFFReadDieID.mid"
#include "TIFuseFarmSupport.hxx"
#include "TWPDLGlobals.hxx"
#include "TWPDLexterns.hxx"

#define DieID_DEBUG 0  
static int32 FF_RunTimeParamChk = 0;
static int32 InitialExecution = 1;
char TIFFReadDieIDErrStr[BIGBUFSIZE] = "";

  
//###################  Stand Alone Function ######################### 

static int ReadGlobSpecInt(const char *Flag) {
    char ExprToRecieve[BUFSIZE];
    double result;

    if (InstantExpr((const char *)Flag, EXPR_ANY, result, ExprToRecieve, BUFSIZE)) {
       return (int)result;
    }
    else return (int)-1.0;
}

static int ReadGlobSpecChar(const char * Flag, char * OutputStr) {
   char ExprToRecieve[BUFSIZE];
   double result = 0.0;
   if (!TR_SymbolExists(Flag)) {
      strcpy(OutputStr, "0");
      return (int)0.0;
   }   
   else if (InstantExpr((const char *)Flag, EXPR_ANY, result, ExprToRecieve, BUFSIZE)) {
       if( strcmp(ExprToRecieve, "???") == 0 || strcmp(ExprToRecieve, "") == 0 )
          strcpy(OutputStr, "0");
       else
          strcpy(OutputStr, ExprToRecieve);
       return (int)result;
   }
   else {
      strcpy(OutputStr, "0");
      return (int)0.0;
   }
}

static boolean ReadUpdateRowAddrBlk(int StartRowNum, int32 BlockNum, int32 Threads, evc_Pgid InPin, evc_Pgid OutPin, 
                          boolean Datalog, ev_multi_str &DevReg, ev_multi_int32 &MF_result, 
                          ev_SiteInfo &EnabledSites, ev_multi_int &BadRepRow, int Technology) {
 

 MF_result = PASS;
 EV_String RetStr = "";
 char buff[BUFSIZE] = "";
 int32 RowAddr = 1;
 EV_String ParityBits("");
 int GoodRow = 0;
 ev_multi_int32 OddRepaired = 0;
 ev_multi_int32 EvenRepaired = 0;
 BadRepRow = 0;
 ev_SiteNumber EVs_site;

 //Instantiate our local class Objects.  Assures all data is scoped to this function.
 FuseFarmVectorOps FFOper;
 MultiSiteFuseFarmBlockImage MSBlockImageToWrite;
 MultiSiteFuseFarmRowImage MSRowImageFromRead; 
 ev_SiteInfo ActiveSites = EnabledSites;
 
  //Read the current state of fuses in each row in the device
  for (RowAddr = StartRowNum; RowAddr < (StartRowNum+(MAXNUMBITS/NUMBITSINROW)); RowAddr++) {

      //creates FFOper.RowBlockAddr string 
      FFOper.BuildRowBlockAddr(BlockNum, RowAddr);  

      //Modifies a thread, starting at label Read_RowAddr, with RowBlockAddrdata, for the 
      //length of RowBlockAddrdata, serially on InPin 
      if (!FFOper.FuseFarmSet(Threads, "Read_RowAddr", FFOper.RowBlockAddr, InPin)) { 
        EVm_error("TIFFReadDieID::ERROR - FuseFarmSet execution failed.\n", __FILE__, __LINE__);
        return(FALSE);
      }  

      //Runs a thread, pulls serial capture data from OutPin, starting at label Read_RowData, 
      //for Each Active Site, and stores it in RowImageFromRead.  

      if (!FFOper.FuseFarmGet( Threads, "Read_RowData", MSRowImageFromRead, OutPin, RowAddr)) {
         EVm_error("TIFFReadDieID::ERROR - FuseFarmGet execution failed.\n", __FILE__, __LINE__); 
         return(FALSE);
      }  

      if (Datalog) printf("\n\nReading from ROW %d: ", RowAddr);

      ev_SiteIterator Iter (EnabledSites);
      for (EVs_site = Iter.Start (); !Iter.Done (); EVs_site = Iter.Next ()) {

           FuseFarmBlockImage &BlockImageToWrite = MSBlockImageToWrite[EVs_site];
           FuseFarmRowImage &RowImageFromRead = MSRowImageFromRead[EVs_site];

           RowImageFromRead.GetProtectBits(Technology, ParityBits);
           if (Datalog) {
             if (Technology == 8)
                sprintf(buff, "\n  Site %d - [D33:D32]:[D0:D31] => %s", EVs_site, ParityBits.getSafeString());
             else 
                sprintf(buff, "\n  Site %d - [WP:RP:Repr]:[D0:D31] => %s", EVs_site, ParityBits.getSafeString());
             RowImageFromRead.Print((const char*)buff);
           } // Datalog

           int CurrentRowAddr = RowAddr;
           int Remain = 0;
           int RepairRow = 0;
           int RowRepaired = 0;
           
           if (Technology == 8) 
              RowRepaired = (strcmp(ParityBits.getSafeString(), "11")) ? 0 : 1;
           else 
              RowRepaired = (ParityBits[2] == '1') ? 1 : 0;
           
           if (RowRepaired) {
             switch (StartRowNum) {
               case 1    : if (Technology == 8) 
                             RepairRow = RowAddr;
                           else 
                             RepairRow = 0;                          
                           break;      
               case 3    : if (CurrentRowAddr < StartRowNum) {
                             if (Technology == 8)
                               RepairRow = RowAddr;
                             else
                               RepairRow = 0;
                           }
                           else {
                               Remain = CurrentRowAddr % 2; 
                               if (Remain == 1) {
                                  if (OddRepaired[EVs_site] > 0) {
                                     BadRepRow[EVs_site] = 1;
                                  }
                                  else {RepairRow = 2; OddRepaired[EVs_site] = OddRepaired[EVs_site]++;}
                               }
                               else {
                                  if (EvenRepaired[EVs_site] > 0) {
                                     BadRepRow[EVs_site] = 1;
                                  }
                                  else {RepairRow = 1; EvenRepaired[EVs_site] = EvenRepaired[EVs_site]++;}
                               }
                           }
                           break;
               case 5    : if (CurrentRowAddr < StartRowNum) {
                             if (Technology == 8)
                               RepairRow = RowAddr;
                             else
                               RepairRow = 0;
                           }
                           else RepairRow = (CurrentRowAddr % 4) + 1;
                           break;                  
               case 9    : if (CurrentRowAddr < StartRowNum) {
                             if (Technology == 8)
                               RepairRow = RowAddr;
                             else
                               RepairRow = 0;
                           }
                           else 
                             RepairRow = (CurrentRowAddr % 8) + 1;
                           break;                  
             }
             
             
             if (BadRepRow[EVs_site] == 1) {
               MF_result[EVs_site] = FAIL;
               if (Datalog) {
                      printf("\t    More Bad DieID Rows than Controller-based Rows. "
                             "Store the actual programmed data on row %d into DEVREG.\n", CurrentRowAddr);
               }
             }
             else {
               if (Datalog) printf("    Row %d is a bad row.  Read Controller-based Row %d.\n", CurrentRowAddr, RepairRow);
               FFOper.BuildRowBlockAddr(BlockNum, RepairRow); 
               if (!FFOper.FuseFarmSet(Threads, "Read_RowAddr", FFOper.RowBlockAddr, InPin)) { 
                   EVm_error("TIFFReadDieID::ERROR - FuseFarmSet execution failed.\n", __FILE__, __LINE__); 
                   return(FALSE);
               }  

               if (!FFOper.FuseFarmGet(Threads, "Read_RowData", RowImageFromRead, OutPin, RepairRow, EVs_site)) { 
                   EVm_error("TIFFReadDieID::ERROR - FuseFarmGet execution failed.\n", __FILE__, __LINE__); 
                   return(FALSE);
               }  
             }
     
             RowImageFromRead.GetProtectBits(Technology, ParityBits);

             if (RowRepaired) 
                   GoodRow = RepairRow; 
             else  GoodRow = RowAddr; 
           
             if (Datalog) {
                 if (Technology == 8) 
                    sprintf(buff, "       Site %d - [D33:D32]:[D0:D31] => %s", EVs_site, ParityBits.getSafeString());
                 else 
                    sprintf(buff, "       Site %d - [WP:RP:Repr]:[D0:D31] => %s", EVs_site, ParityBits.getSafeString());
                 RowImageFromRead.Print((const char*)buff);
             }
           }  // end RowRepaired
           
           //Updates the block image with the row image. 
           BlockImageToWrite.UpdateFinalString(RowImageFromRead, DieID_DEBUG);

      } //end site loop
  } // end for RowAddr loop

  EnabledSites = ActiveSites;
  ev_SiteIterator Iter (EnabledSites);
  for (EVs_site = Iter.Start (); !Iter.Done (); EVs_site = Iter.Next ()) {
    //very important to clear these global values and set the outputs before leaving.  
    //To make sure this previous data is not around to accidentally be used for next
    //Call to this method.
    FuseFarmBlockImage &BlockImageToWrite = MSBlockImageToWrite[EVs_site];
    BlockImageToWrite.CleanupBeforeExit(RetStr);
    DevReg[EVs_site]   = "";
    DevReg[EVs_site]   = RetStr.getSafeString();
  }
  
  return (TRUE);
} // end ReadUpdateRowAddrBlk  

//###################################################################
        
//************************** METHOD FUNCTIONS **********************************
//------------------------------------------------------------------------------
ev_multi_int32 TIFFReadDieID::Execute( void ){
if (!EVt_MF_initialization((evm_BaseMFMethod*)this, TM_FUNCTIONAL, "TIFFReadDieID")) 
    return(PARAM_FAIL);

   /******************************************************************************************************************
  *  DieID Register Format:  Q127-Q0                                                                                 *
  *                                                                                                                  *
  *                        C027 R1.21                     C027 R1.33                        C021 & C014              *
  *  Name               Q       i   # Values           Q       i   # Values             Q       i   # Values         *
  *  -------------     ----- ----- -- ----------      ----- ----- -- ----------        ----- ----- -- ----------     *
  *  DEVX             11:0        12 0-4095          11:0        12 0-4095            11:0        12 0-4095          *
  *  DEVY             23:12       12 0-4095          23:12       12 0-4095            23:12       12 0-4095          *
  *  DEVWAF           31:24        8 0-255           29:24        6 0-63              29:24        6 0-63            *
  *  DEVLOT           55:32       24 0-16777215      55:32       24 0-16777215        55:32       24 0-16777215      *
  *  DEVFAB           59:56        4 0-15            59:56        4 0-15              60:56        5 0-31            *
  *  DEVFABBE        N/A:N/A                         69:66        4 0-15              63:61        3 0-7             *
  *  DEVDESREV        63:60        4 0-15            64:60        5 0-31             100:96        5 0-31            *
  *  DEVTESTCODE      64           1 0-1            N/A:N/A                          N/A:N/A                         *
  *  DEVMEMREPAIR     65           1 0-1             65           1 0-1                101         1 0-1             *
  *  DEVRESERVED     112:66       47 0-1073741823    31:30        2 0-3               31:30        2 0-3             *
  *  DEVRESERVED3                                    70           1 0-1              112:102      11 0-2047          *
  *  DEVRESERVED4                                    71           1 0-1              N/A:N/A                         *
  *  DEVRESERVED2    N/A:N/A                        112:72       41 0-2199023255552   95:64       32 0-4294967295    *
  *  DEVCB           126:113      14 0-16383        126:113      14 0-16383          126:113      14 0-16383         *
  *  DEVMISC         127:127       1 0-1            127:127       1 0-1              127:127       1 0-1             *
  *******************************************************************************************************************/

 // DieID Definition per C027 DieID Definition Rev. 1.21 (Technology = 0)
 int CHECKSUMWIDTH =  14;
 int XEnd          =  11;  int XStart        =   0;
 int YEnd          =  23;  int YStart        =  12;
 int WAFEREnd      =  31;  int WAFERStart    =  24;
 int LOTEnd        =  55;  int LOTStart      =  32;
 int FABFEEnd      =  59;  int FABFEStart    =  56;
 int FABBEEnd      =  -1;  int FABBEStart    =  -1;
 int DESREVEnd     =  63;  int DESREVStart   =  60;
 int TSTCODEEnd    =  64;  int TSTCODEStart  =  64;
 int MEMRPEnd      =  65;  int MEMRPStart    =  65;
 int RESERV1End    = 112;  int RESERV1Start  =  66;
 int RESERV2End    =  -1;  int RESERV2Start  =  -1;
 int RESERV3End    =  -1;  int RESERV3Start  =  -1;
 int RESERV4End    =  -1;  int RESERV4Start  =  -1;
 int CKSUMEnd      = 126;  int CKSUMStart    = 113;
 int UNUSEDEnd     = 127;  int UNUSEDStart   = 127;

 // DieID Definition per C027 DieID Definition Rev. 1.33 (Technology = 1)
 if (Technology == 1) {
     WAFEREnd      =  29;  WAFERStart    =  24;
     RESERV1End    =  31;  RESERV1Start  =  30;
     DESREVEnd     =  64;  DESREVStart   =  60;
     TSTCODEEnd    =  -1;  TSTCODEStart  =  -1;
     FABBEEnd      =  69;  FABBEStart    =  66;
     RESERV3End    =  70;  RESERV3Start  =  70;
     RESERV4End    =  71;  RESERV4Start  =  71;
     RESERV2End    = 112;  RESERV2Start  =  72;
 }
 // DieID Definition for C021 & C14  (Technology = 2-8)
 if ((Technology >= 2) && (Technology <= 8)) {
     WAFEREnd      =  29;  WAFERStart    =  24;
     FABFEEnd      =  60;  FABFEStart    =  56;
     FABBEEnd      =  63;  FABBEStart    =  61;
     DESREVEnd     = 100;  DESREVStart   =  96;
     TSTCODEEnd    =  -1;  TSTCODEStart  =  -1;
     MEMRPEnd      = 101;  MEMRPStart    = 101;
     RESERV1End    =  31;  RESERV1Start  =  30;
     RESERV3End    = 112;  RESERV3Start  = 102;
     RESERV4End    =  -1;  RESERV4Start  =  -1;
     RESERV2End    =  95;  RESERV2Start  =  64;
 }


 // Initialize variables within Execute():
 ev_multi_int32 MF_result = (ev_multi_int32)PASS;
 ev_multi_int BadRepRow = 0;
 EV_String ReturnString("");  
 ev_multi_str DevReg;  
 char buff[BUFSIZE] = "";
 int32 RowAddr;
 EV_String ParityBits("");
 int RowRepaired = 0;
 ev_SiteInfo EnabledSites = EV_CURTP->GetActiveSites();
 ev_SiteInfo DieIDThrSites = EV_CURTP->GetActiveSites();
 ev_SiteInfo UpdateVectorSites = EV_CURTP->GetActiveSites();
 ev_SiteNumber EVs_site;
 VirginDie = FALSE;

 //Instantiate our local class Objects.  Assures all data is scoped to this execution.
 FuseFarmVectorOps FFOper;
 MultiSiteFuseFarmBlockImage MSBlockImageToWrite;
 MultiSiteFuseFarmRowImage MSRowImageFromRead; 

 //Run-time ParamCheck checks are ONLY for things critical to operation that are NOT Arguments
 if ( EVt_PARAM_CHECK_ON ) {
   //Be careful with EVt_PARAM_CHECK_ON.  It can be unknowingly Set by user in the performance menu of optool.  
   //It is Often used to reduce test time in production progs. Left here because of legacy.  SivaP 063003
   FF_RunTimeParamChk = 1; //Enable Run-Time ParamCheck().
   if (!ParamCheck()) {
     FF_RunTimeParamChk = 0; //Set back to zero... 
     MSBlockImageToWrite.CleanupBeforeExit();
     return(PARAM_FAIL);  
   }
   FF_RunTimeParamChk = 0; //Set back to zero...
 }

 if ((DieIDThrd == TR_NO_INT) && (Threads == TR_NO_INT)) { 
   EVm_error("Couldn't read data from DieIDThrd or Threads argument.  Make sure you enter a valid thread.\n", __FILE__, __LINE__);
   MSBlockImageToWrite.CleanupBeforeExit();
   return(PARAM_FAIL);  
 }

 //Check number of pins.  Support only one Inpin / Outpin.
 if ((InPin.NumPins() != 1) || (OutPin.NumPins() != 1)) {
   EVm_error("TIFFReadDieID::ERROR - Need to specify only one pin for InPin/OutPin argument.\n", __FILE__, __LINE__);
   return (PARAM_FAIL);     
 }   

 //Check for valid Row Num 
 if (Technology == 8) {
   if ((!((StartRowNum == 1) || (StartRowNum == 3) || (StartRowNum == 5)))) {
      sprintf(TIFFReadDieIDErrStr, "TIFFReadDieID::ERROR - %d is an invalid StartRowNum !!!\n"
              "A valid StartRowNum for C014_SR70 controller is 1,3 or 5.\n", StartRowNum);
      EVm_error(TIFFReadDieIDErrStr, __FILE__, __LINE__);
      return (FALSE);  
   }
 }
 else { // (Technology != 8)   
   if ((!((StartRowNum == 1) || (StartRowNum == 3) 
       || (StartRowNum == 5) || (StartRowNum == 9)))) {
      sprintf(TIFFReadDieIDErrStr, "TIFFReadDieID::ERROR - %d is an invalid StartRowNum !!!\n"
              "A valid StartRowNum for Non-C014_SR70 controller is 1,3,5 or 9.\n", StartRowNum);
      EVm_error(TIFFReadDieIDErrStr, __FILE__, __LINE__);
      return(FALSE);  
   }
 } // end else


 // Read & Save the initial voltage level for each power supply
 int num_vdd_pins = VddPin.NumPins();
 evc_Pgid  Pin;
 float *present_vdd_value = new float [num_vdd_pins];
 float iclamp;
 float irange;
 float delay;
 ev_RTLS_on_off state;
 ev_multi_float initial_supply_value;

 for (int pin_counter = 0; pin_counter < VddPin.NumPins(); pin_counter++) {
   Pin = VddPin.GetPgid(pin_counter);
   get_voltage_ps(Pin, initial_supply_value, irange, iclamp, state, delay);
   ev_SiteIterator EVs_ActiveIter(&EV_CURTP->GetActiveSites());
   for (ev_SiteNumber active_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); active_site = EVs_ActiveIter.Next())
   {
     present_vdd_value[pin_counter] = initial_supply_value;
     if ((EVt_CONNECTED_TO_TESTER) && (initial_supply_value[active_site] == (float) 0.0)) {
       sprintf(TIFFReadDieIDErrStr, "TIFFRead::ERROR - VDD level measures from tester's VDD supply = 0.0V.\n"
                                    "Please check VDD supply level for Site %d.\n", active_site);
       EVm_error(TIFFReadDieIDErrStr, __FILE__, __LINE__);
       return PARAM_FAIL;
     }     
   }     
 }
   
 //Set Default VDD level: 
 if (VddVoltages == TR_NO_FLOAT) 
    VddVoltages = initial_supply_value;  

 if(!FFOper.SetSupply(VddPin, VddVoltages)) return FAIL;
 FFOper.Wait(PSDelay); 

 //Need to run all the patterns once to guarantee they are loaded into the hardware.
 if (InitialExecution) {
   if (DieIDThrd != TR_NO_INT) execute_patterns(DieIDThrd, TRUE, "Step to failing vector", __FILE__, __LINE__);
   if (Threads != TR_NO_INT) execute_patterns(Threads, TRUE, "Step to failing vector", __FILE__, __LINE__); 
   InitialExecution = 0;
 }

    
       /************************************************************
      *  If BitOrder = FALSE  (Standard DieID) (MSB:LSB)           *
      *     Row N     : Unused Bit, Checksum, Reserved Bits        *
      *     Row N + 1 : Reserved Bits, Mem_Repaired, Test Code     *
      *     Row N + 2 : DesignRev, FABCode, Lot #                  *
      *     Row N + 3 : Wafer #, Y Coordinate, X Coordinate        *         
      *                                                            *
      *  If BitOrder = TRUE  (Custom DieID)  (LSB:MSB)             *
      *     Row N     : X Coordinate, Y Coordinate, Wafer #        *
      *     Row N + 1 : Lot #, FABCode, DesignRev                  *
      *     Row N + 2 : Test Code, Mem_Repaired, Reserved Bits     *
      *     Row N + 3 : Reserved Bits, Checksum, Unused Bit        *         
      *************************************************************/

 if (Datalog) printf("\n\n.................... TIFFReadDieID: STARTING NEW DIEID from Block %d ....................\n", BlockNum);

 if (DieIDThrd != TR_NO_INT) {  //Hard Coded RowAddr DieID pattern is available
   
  
     if (Datalog) printf("\n\t Using Hardcoded RowAddr DieID pattern from DieIDThrd argument.");  
     for (RowAddr = StartRowNum; 
                    ((RowAddr < StartRowNum+(MAXNUMBITS/NUMBITSINROW)) && (DieIDThrSites.NumberOfSites() > 0)); 
                    RowAddr++) {


       if (RowAddr == StartRowNum) {
         if (!FFOper.FuseFarmGet( DieIDThrd, "Read_RowData1", MSRowImageFromRead, OutPin, RowAddr)) {
            EVm_error("TIFFReadDieID::ERROR - FuseFarmGet execution failed.\n", __FILE__, __LINE__);
            return(FAIL);
         }
       }
       if (RowAddr == (StartRowNum + 1)) {
         if (!FFOper.FuseFarmGet( DieIDThrd, "Read_RowData2", MSRowImageFromRead, OutPin, RowAddr)) {
            EVm_error("TIFFReadDieID::ERROR - FuseFarmGet execution failed.\n", __FILE__, __LINE__);
            return(FAIL);
         }
       }
       if (RowAddr == (StartRowNum + 2)) {
         if (!FFOper.FuseFarmGet( DieIDThrd, "Read_RowData3", MSRowImageFromRead, OutPin, RowAddr)) {
            EVm_error("TIFFReadDieID::ERROR - FuseFarmGet execution failed.\n", __FILE__, __LINE__);
            return(FAIL);
         }
       }
       if (RowAddr == (StartRowNum + 3)) {
         if (!FFOper.FuseFarmGet( DieIDThrd, "Read_RowData4", MSRowImageFromRead, OutPin, RowAddr)) {
            EVm_error("TIFFReadDieID::ERROR - FuseFarmGet execution failed.\n", __FILE__, __LINE__);
            return(FAIL);
         }
       }

       if (Datalog) printf("\n\nReading from ROW %d: ", RowAddr);

       ev_SiteIterator Iter (DieIDThrSites);
       for (EVs_site = Iter.Start (); !Iter.Done (); EVs_site = Iter.Next ()) {

          FuseFarmBlockImage &BlockImageToWrite = MSBlockImageToWrite[EVs_site];
          FuseFarmRowImage &RowImageFromRead = MSRowImageFromRead[EVs_site];
        
          RowImageFromRead.GetProtectBits(Technology, ParityBits);
          if (Datalog) {
             if (Technology == 8)
                sprintf(buff, "\n  Site %d - [D33:D32]:[D0:D31] => %s", EVs_site, ParityBits.getSafeString());
             else 
                sprintf(buff, "\n  Site %d - [WP:RP:Repr]:[D0:D31] => %s", EVs_site, ParityBits.getSafeString());
             RowImageFromRead.Print((const char*)buff);
          } // Datalog
         
          if (Technology == 8) 
             RowRepaired = (strcmp(ParityBits.getSafeString(), "11")) ? 0 : 1;
          else 
             RowRepaired = (ParityBits[2] == '1') ? 1 : 0;
           
          if (RowRepaired) {
             //This site will have to be read by programmable RowAddr Pattern. 
             if (Datalog) printf("       Row %d contains unsuccessful programmed DieID data. \n", RowAddr);
             MF_result[EVs_site] = FAIL;
             if (Threads == TR_NO_INT) {
               //This site *can't* be read by programmable RowAddr Pattern. 
               if (Datalog) printf("       No programmable RowAddr Pattern. "
                                   "Store the actual programmed data into DEVREG.\n");
             }
             else  DieIDThrSites.RemoveSite (EVs_site); //Remove the site.
          }  // end if (RowRepaired)

          //Updates the block image with the row image. 
          BlockImageToWrite.UpdateFinalString(RowImageFromRead, DieID_DEBUG);

       } //end site loop

     } // end for RowAddr loop

     
     ev_SiteIterator Iter (UpdateVectorSites);
     for (EVs_site = Iter.Start (); !Iter.Done (); EVs_site = Iter.Next ()) {

       //Update DEVREG for all sites 
       FuseFarmBlockImage &BlockImageToWrite = MSBlockImageToWrite[EVs_site];
       BlockImageToWrite.CleanupBeforeExit(ReturnString);
       DevReg[EVs_site] = "";
       DevReg[EVs_site] = ReturnString.getSafeString(); 

       if (MF_result[EVs_site] == PASS) {
         UpdateVectorSites.RemoveSite (EVs_site); // Get the list of failed sites
       }

     } // end Site loop

     //Update DEVREG with the remaining Sites...
     if ((Threads != TR_NO_INT) && (UpdateVectorSites.NumberOfSites() > 0)) {
       if (Datalog) { 
             printf("\n\n");
             printf("\t         -------------- ************** ------------- \n");
             printf("\t Using the Programmable RowAddrBlk pattern from Threads argument \n");
             printf("\t            to run the site(s) with RowRepaired.\n");  
             printf("\t         -------------- ************** ------------- \n");
       }
       if (!ReadUpdateRowAddrBlk(StartRowNum, BlockNum, Threads, InPin, OutPin, Datalog, 
                                 DevReg, MF_result, UpdateVectorSites, BadRepRow, Technology)) { 
          EVm_error("TIFFReadDieID::ERROR - FuseFarmGet execution failed.\n", __FILE__, __LINE__); 
          return(FAIL);
       }  
     }

       
 } 
 else { // else if (DieIDThrd == TR_NO_INT)     
  
     if (Datalog) printf("\n\t Using the Programmable RowAddrBlk pattern from Threads argument.");  
     if (!ReadUpdateRowAddrBlk(StartRowNum, BlockNum, Threads, InPin, OutPin, Datalog, 
                               DevReg, MF_result, EnabledSites, BadRepRow, Technology)) { 
          EVm_error("TIFFReadDieID::ERROR - FuseFarmGet execution failed.\n", __FILE__, __LINE__); 
          return(FAIL);
     }  

 } // end Hardcoded RowAddr DieID pattern is not avail.

 
 // restore the initial voltage level for each power supply
 for (int pin_counter = 0; pin_counter < VddPin.NumPins(); pin_counter++) {
   Pin = VddPin.GetPgid(pin_counter);
   voltage_ps(Pin, present_vdd_value[pin_counter], (tr_float_t)TR_NO_FLOAT, (tr_float_t)TR_NO_FLOAT, OO_NC, (tr_float_t)TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__);   
 }

 delete [] present_vdd_value;
 
 ev_multi_str DEVRESERVEDTW;     
 ev_multi_str DEVRESERVED2TW;
 ev_multi_str DEVRESERVED3TW;
 ev_multi_str DEVRESERVED4TW;
 ev_multi_str DEVCBTW;
 ev_multi_str DEVREGTW;

 
 ev_SiteIterator Iter (EnabledSites);
 for (EVs_site = Iter.Start (); !Iter.Done (); EVs_site = Iter.Next ()) {

  DEVX[EVs_site] = -1;
  DEVY[EVs_site] = -1;
  DEVWAF[EVs_site] = -1;
  DEVLOT[EVs_site] = "-1";
  DEVFAB[EVs_site] = "-1";
  DEVFABBE[EVs_site] = "-1";
  DEVDESREV[EVs_site] = "-1";
  DEVTESTCODE[EVs_site] = "-1";
  DEVMEMREPAIR[EVs_site] = "-1";
  DEVRESERVED[EVs_site] = "-1";     
  DEVRESERVED2[EVs_site] = "-1";
  DEVRESERVED3[EVs_site] = "-1";
  DEVRESERVED4[EVs_site] = "-1";
  DEVMISC[EVs_site] = "-1";
  DEVWAFID[EVs_site] = "-1";   
  DEVCB[EVs_site] = "-1";
  DEVSUCCESS[EVs_site] = "-1";   
  DEVREG[EVs_site] = "-1";
  ReturnStartRow = StartRowNum;

  DEVRESERVEDTW[EVs_site] = "0b";     
  DEVRESERVED2TW[EVs_site] = "0b";
  DEVRESERVED3TW[EVs_site] = "0b";
  DEVRESERVED4TW[EVs_site] = "0b";
  DEVCBTW[EVs_site] = "0b";
  DEVREGTW[EVs_site] = "0b";

  // DieID is not programmed
  if ( (BadRepRow[EVs_site] == 1) ||
       (strncmp(DevReg[EVs_site], "00000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000", 128) == 0) )
  {
      VirginDie[EVs_site] = TRUE;
      MF_result[EVs_site] = FAIL;
  }

  if (MF_result[EVs_site] == FAIL) {
    DEVSUCCESS[EVs_site] = "0";
    DEVREG[EVs_site].sprintf("%s", DevReg[EVs_site].getSafeString());  
    DEVREGTW[EVs_site].concatSprintf("%s", DevReg[EVs_site].getSafeString());  
       
    if (Datalog) {
      printf("\n\nSite #%d DieID: \n", EVs_site);
      printf("--------------\n");
      printf("DieID Register   : %s\n", DEVREGTW[EVs_site].getSafeString());
      printf("                   (Misc bit, chksum,.................................................................................................,wafer, y, x) \n");
      printf("DEVSUCCESS       : %s\n", DEVSUCCESS[EVs_site].getSafeString());
      printf("ReturnStartRow   : %d\n", ReturnStartRow);

      printf("This Die has BAD DIEID. No other data processing will be done for this site.\n");
    }
  }
  else { // (MF_result[EVs_site] == PASS)

      // Convert DevReg format from character array into integer array
      int   bitcntr = 0;
      int32 d[MAXNUMBITS];
      for (bitcntr = (MAXNUMBITS-1); bitcntr > -1; bitcntr--) {
        if (DevReg[EVs_site][bitcntr] == '0') d[bitcntr] = 0;
        else d[bitcntr] = 1;
        if (DieID_DEBUG) printf("dbit%d = %d\n",bitcntr,d[bitcntr]);
      }

      if (BitOrder == 0) {  // Flip the DevReg array to match the DieID array
        int bit = 0;
        for (int swapbit = (MAXNUMBITS - 1); swapbit >= (MAXNUMBITS / 2); swapbit--, bit++) {
            int tmpDieIdReg =  d[swapbit];
            int tmpDieIdReg2 = d[bit];
            d[bit] = tmpDieIdReg;
            d[swapbit] = tmpDieIdReg2;
        }
        if (DieID_DEBUG) {
            for (int cntr = 0; cntr < MAXNUMBITS; cntr++) { printf("swapped dbit%d = %d\n",cntr,d[cntr]); }
        }
      }


      //***********************   Get DEVREG   ***********************//
      if (BitOrder) {
          FlipString((char *)DevReg[EVs_site].getSafeString());
      }
      DEVREG[EVs_site].sprintf("%s", DevReg[EVs_site].getSafeString());
      DEVREGTW[EVs_site].concatSprintf("%s", DevReg[EVs_site].getSafeString());

      //********************* Get x Coordinate *********************//
      DEVX[EVs_site] = 0;
      for (int xbit_cntr = XEnd; xbit_cntr >= XStart; xbit_cntr--) {
          DEVX[EVs_site] = DEVX[EVs_site]*2 + d[xbit_cntr];
      }

      //********************* Get y Coordinate *********************//
      DEVY[EVs_site] = 0;
      for (int ybit_cntr = YEnd; ybit_cntr >= YStart; ybit_cntr--) {
          DEVY[EVs_site] = DEVY[EVs_site]*2 + d[ybit_cntr];
      }

      //********************* Get wafer Coordinate *****************//
      DEVWAF[EVs_site] = 0;
      char DEVWAFstr[5] = "";

      for (int wbit_cntr = WAFEREnd; wbit_cntr >= WAFERStart; wbit_cntr--) {
          DEVWAF[EVs_site] = DEVWAF[EVs_site]*2 + d[wbit_cntr];
      }
      if (DEVWAF[EVs_site] < 10) { sprintf(DEVWAFstr, "0%d", DEVWAF[EVs_site]); }
      else sprintf(DEVWAFstr, "%d", DEVWAF[EVs_site]);


      if (PartialDieID) {

        int32 TIGlobalSTPTWX = ReadGlobSpecInt("STPTWX");
        int32 TIGlobalSTPTWY = ReadGlobSpecInt("STPTWY");

        char WaferId[BUFSIZE] = "";
        char FabCode[3]= "Z";
        char LotNum[10]="0";
        char Wafer[4]="0";
        char buf[BUFSIZE] = "";
      
        ReadGlobSpecChar("TIWaferID", WaferId);

        strcpy(buf, WaferId); 
        if (strstr(buf,"-")) {
           strcpy(FabCode,strtok(buf,"-")); //Get pointers
           strcpy(LotNum , strtok(NULL,"-"));
           strcpy(Wafer , strtok(NULL,"-"));
        } 
        else { 
           sprintf(TIFFReadDieIDErrStr, "TIFFReadDieID::ERROR - Site %d: didn't have a valid Wafer Scribe ID\n", EVs_site);
	       EVm_error(TIFFReadDieIDErrStr, __FILE__, __LINE__);
           MF_result[EVs_site] = PARAM_FAIL;
           continue;
        }
        int32 TIWaferNum = atoi(Wafer);
      
      
        boolean DEVXmatch = FALSE;
        boolean DEVYmatch = FALSE;
        boolean DEVWAFmatch = FALSE;
      
        if (DEVX[EVs_site] == TIGlobalSTPTWX) 
           DEVXmatch = TRUE;
        if (DEVY[EVs_site] == TIGlobalSTPTWY) 
           DEVYmatch = TRUE;
        if (DEVWAF[EVs_site] == TIWaferNum) 
           DEVWAFmatch = TRUE;
          
        if (DEVXmatch && DEVYmatch && DEVWAFmatch)
             MF_result[EVs_site] = PASS;
        else MF_result[EVs_site] = FAIL;

      } // end if (PartialDieID)
      else { // if !(PartialDieID)

        //********************* Get Lot Number ***********************//
        unsigned32 intlot = 0;
        EV_String lotstr("");
        int maxlotdigit = 7;

        for (int lbit_cntr = LOTEnd; lbit_cntr >= LOTStart; lbit_cntr--) {
           intlot = intlot*2 + d[lbit_cntr];
        }
        lotstr.sprintf("%ld", intlot);
        if (lotstr.length() > maxlotdigit) {
           printf("\nTIFFReadDieID::ERROR - Site %d: Lot ID %d contains "
                  "more than maximum %d digits for TI LotID.\n", EVs_site, intlot, maxlotdigit);
           printf("DieID register: %s \n", DEVREG[EVs_site].getSafeString());
           MF_result[EVs_site] = FAIL;
           continue;
        }
        else {
           while (lotstr.length() < maxlotdigit) {
             lotstr.sprintf("0%s", lotstr.getSafeString());
           }
        }

        DEVLOT[EVs_site].sprintf("%s",lotstr.getSafeString());

        //*********************** Get Fab Code ***********************//
        int intfabfe = 0;
        int fbit_cntr;

        for ( fbit_cntr = FABFEEnd; fbit_cntr >= FABFEStart; fbit_cntr--) {
           intfabfe = intfabfe*2 + d[fbit_cntr];
        }

        switch (intfabfe) {
           case 0 :      DEVFAB[EVs_site] = "S-"; break;   /* FS_UMCI    UMCi       (300mm)          */
           case 1 :      DEVFAB[EVs_site] = "K-"; break;   /* FS_UMC12A  UMCFAB12A  (300mm)          */
           case 2 :      DEVFAB[EVs_site] = "E-"; break;   /* FS_SMIC12E SMIC       (300mm)          */
           case 3 :      DEVFAB[EVs_site] = "D-"; break;   /* KFAB       KFAB       (200mm)          */
           case 4 :      DEVFAB[EVs_site] = "N-"; break;   /* FS_TSMC12  TSMCFAB12  (300mm)          */
           case 5 :      DEVFAB[EVs_site] = "A-"; break;   /* FS_SMIC8A  SMIC       (200mm)          */
           case 6 :      DEVFAB[EVs_site] = "4-"; break;   /* DM6FAB     DMOS6      (300mm)          */
           case 7 :      DEVFAB[EVs_site] = "Q-"; break;   /* FS_UMC     UMCFAB8D   (200mm)          */
           case 8 :      DEVFAB[EVs_site] = "P-"; break;   /* FS_TSMC14  TSMCFAB14  (300mm)          */
           case 9 :      DEVFAB[EVs_site] = "7-"; break;   /* FS_CSM7     CSM7       Chartered Fab 7 */
           case 10:      DEVFAB[EVs_site] = "N-"; break;   /* FS_SAMSUNG1 SAMSUNG                    */
           case 11:      DEVFAB[EVs_site] = "8-"; break;   /* FS_RFAB    RFAB                        */
           default:      DEVFAB[EVs_site] = "--"; break;   /* OPEN                                   */
        }

        if (Technology != 0) {
           int intfabbe = 0;
           for ( fbit_cntr = FABBEEnd; fbit_cntr >= FABBEStart; fbit_cntr--) {
              intfabbe = intfabbe*2 + d[fbit_cntr];
           }
           switch (intfabbe) {
             case 1 :      DEVFABBE[EVs_site] = "K-"; break; /* FS_UMC12A  UMCFAB12A  (300mm)          */
             case 2 :      DEVFABBE[EVs_site] = "E-"; break; /* FS_SMIC12E SMIC       (300mm)          */
             case 3 :      DEVFABBE[EVs_site] = "D-"; break; /* KFAB       KFAB       (200mm)          */
             case 4 :      DEVFABBE[EVs_site] = "N-"; break; /* FS_TSMC12  TSMCFAB12  (300mm)          */
             case 5 :      DEVFABBE[EVs_site] = "A-"; break; /* FS_SMIC8A  SMIC       (200mm)          */
             case 6 :      DEVFABBE[EVs_site] = "4-"; break; /* DM6FAB     DMOS6      (300mm)          */
             case 7 :      DEVFABBE[EVs_site] = "Q-"; break; /* FS_UMC     UMCFAB8D   (200mm)          */
             case 8 :      DEVFABBE[EVs_site] = "P-"; break; /* FS_TSMC14  TSMCFAB14  (300mm)          */
             case 9 :      DEVFABBE[EVs_site] = "7-"; break; /* FS_CSM7     CSM7       Chartered Fab 7 */
             case 10:      DEVFABBE[EVs_site] = "N-"; break; /* FS_SAMSUNG1 SAMSUNG                    */
             case 11:      DEVFABBE[EVs_site] = "8-"; break; /* FS_RFAB    RFAB                        */
             default:      DEVFABBE[EVs_site] = "--"; break; /* OPEN                                   */
           }
        }

        //***********************    Get Wafer ID   ***********************//
        DEVWAFID[EVs_site].sprintf("%s%s-%s", DEVFAB[EVs_site].getSafeString(),
                                 DEVLOT[EVs_site].getSafeString(), DEVWAFstr);

        //*********************** Get Revision Code ***********************//
        unsigned32 intdesrev = 0;

        for (int revcode_cntr = DESREVEnd; revcode_cntr >= DESREVStart; revcode_cntr--) {
           intdesrev = intdesrev*2 + d[revcode_cntr];
        }
        DEVDESREV[EVs_site].sprintf("%c",((intdesrev != 0) ? (intdesrev+64) : 'Z'));
 
        //************** Get Test Code / Memory Fail *********************//
        unsigned32 inttstcode = 0;

        if (Technology == 0) {
           for (int tbit_cntr = TSTCODEEnd; tbit_cntr >= TSTCODEStart; tbit_cntr--) {
              inttstcode = inttstcode*2 + d[tbit_cntr];
           }
           DEVTESTCODE[EVs_site].sprintf("%d",inttstcode);
        }

        //*********************** Get Mem Repair Code ***********************//
        unsigned32 intmemrp = 0;

        for (int rambit_cntr = MEMRPEnd; rambit_cntr >= MEMRPStart; rambit_cntr--) {
           intmemrp = intmemrp*2 + d[rambit_cntr];
        }
        DEVMEMREPAIR[EVs_site].sprintf("%d",intmemrp);

        //*********************** Get Reserved Number ***********************//
        int rbit_cntr = 0;
        DEVRESERVED[EVs_site] = "";

        for ( rbit_cntr = RESERV1End; rbit_cntr >= RESERV1Start; rbit_cntr--) {
           DEVRESERVED[EVs_site].concatSprintf("%d",d[rbit_cntr]);
        }
        DEVRESERVEDTW[EVs_site].concatSprintf("%s", DEVRESERVED[EVs_site].getSafeString());

        if (Technology != 0) {
           DEVRESERVED2[EVs_site] = "";
           DEVRESERVED3[EVs_site] = "";
           for (rbit_cntr = RESERV2End; rbit_cntr >= RESERV2Start; rbit_cntr--) {
              DEVRESERVED2[EVs_site].concatSprintf("%d",d[rbit_cntr]);
           }
           DEVRESERVED2TW[EVs_site].concatSprintf("%s", DEVRESERVED2[EVs_site].getSafeString());

           for (rbit_cntr = RESERV3End; rbit_cntr >= RESERV3Start; rbit_cntr--) {
              DEVRESERVED3[EVs_site].concatSprintf("%d",d[rbit_cntr]);
           }
           DEVRESERVED3TW[EVs_site].concatSprintf("%s", DEVRESERVED3[EVs_site].getSafeString());
        }
 
        if (Technology == 1) {
           DEVRESERVED4[EVs_site] = "";
           for (rbit_cntr = RESERV4End; rbit_cntr >= RESERV4Start; rbit_cntr--) {
              DEVRESERVED4[EVs_site].concatSprintf("%d",d[rbit_cntr]);
           }
           DEVRESERVED4TW[EVs_site].concatSprintf("%s", DEVRESERVED4[EVs_site].getSafeString());
        }
 
        //*********************** Get Unused string  ***********************//
        EV_String unusedstr("");

        for (int ubit_cntr = UNUSEDEnd; ubit_cntr >= UNUSEDStart; ubit_cntr--) {
           unusedstr.concatSprintf("%d",d[ubit_cntr]);
        }
        DEVMISC[EVs_site].sprintf("%s",unusedstr.getSafeString());
 
        // Calculate checksum using Hamming Code
        int chkbits[MAXNUMBITS];

        if ((Technology == 2) || ((ChkSumInc == 0) && ((Technology >= 6) && (Technology <= 8)))) {
          // C021 or C021_GS60 & C014 without LBE & MAKE bits
          chkbits[113]= 0^d[  0]^d[  2]^d[  4]^d[  5]^d[  7]^d[  8]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 19]^d[ 20]
                         ^d[ 24]^d[ 26]^d[ 31]^d[ 32]^d[ 34]^d[ 35]^d[ 37]^d[ 40]^d[ 42]^d[ 44]^d[ 46]^d[ 48]
                         ^d[ 51]^d[ 53]^d[ 55]^d[ 59]^d[ 61]^d[ 62]^d[ 97]^d[ 98]^d[ 99];
          chkbits[114]= 0^d[  0]^d[  1]^d[  2]^d[  3]^d[  5]^d[  6]^d[ 12]^d[ 18]^d[ 20]^d[ 23]^d[ 24]^d[ 25]
                         ^d[ 26]^d[ 30]^d[ 32]^d[ 33]^d[ 35]^d[ 36]^d[ 37]^d[ 39]^d[ 40]^d[ 41]^d[ 42]^d[ 43]
                         ^d[ 44]^d[ 45]^d[ 46]^d[ 47]^d[ 48]^d[ 50]^d[ 51]^d[ 52]^d[ 53]^d[ 54]^d[ 55]^d[ 58]
                         ^d[ 59]^d[ 60]^d[ 62]^d[ 63]^d[ 96]^d[ 99];
          chkbits[115]= 0^d[  1]^d[  7]^d[  8]^d[  9]^d[ 10]^d[ 12]^d[ 17]^d[ 20]^d[ 22]^d[ 23]^d[ 25]^d[ 26]
                         ^d[ 29]^d[ 36]^d[ 37]^d[ 38]^d[ 39]^d[ 41]^d[ 43]^d[ 45]^d[ 47]^d[ 48]^d[ 49]^d[ 50]
                         ^d[ 52]^d[ 54]^d[ 55]^d[ 57]^d[ 58]^d[ 63]^d[ 97]^d[ 99]^d[101];
          chkbits[116]= 0^d[  0]^d[  6]^d[  7]^d[  8]^d[  9]^d[ 11]^d[ 16]^d[ 19]^d[ 21]^d[ 22]^d[ 24]^d[ 25]
                         ^d[ 28]^d[ 35]^d[ 36]^d[ 37]^d[ 38]^d[ 40]^d[ 42]^d[ 44]^d[ 46]^d[ 47]^d[ 48]^d[ 49]
                         ^d[ 51]^d[ 53]^d[ 54]^d[ 56]^d[ 57]^d[ 62]^d[ 96]^d[ 98]^d[100];
          chkbits[117]= 0^d[  0]^d[  2]^d[  4]^d[  6]^d[  9]^d[ 11]^d[ 12]^d[ 15]^d[ 18]^d[ 19]^d[ 21]^d[ 23]
                         ^d[ 26]^d[ 27]^d[ 31]^d[ 32]^d[ 36]^d[ 39]^d[ 40]^d[ 41]^d[ 42]^d[ 43]^d[ 44]^d[ 45]
                         ^d[ 47]^d[ 50]^d[ 51]^d[ 52]^d[ 56]^d[ 59]^d[ 62]^d[ 98];
          chkbits[118]= 0^d[  0]^d[  1]^d[  2]^d[  3]^d[  4]^d[  7]^d[  9]^d[ 12]^d[ 14]^d[ 17]^d[ 18]^d[ 19]
                         ^d[ 22]^d[ 24]^d[ 25]^d[ 30]^d[ 32]^d[ 34]^d[ 37]^d[ 38]^d[ 39]^d[ 41]^d[ 43]^d[ 48]
                         ^d[ 49]^d[ 50]^d[ 53]^d[ 58]^d[ 59]^d[ 62]^d[ 98]^d[ 99];
          chkbits[119]= 0^d[  1]^d[  3]^d[  4]^d[  5]^d[  6]^d[  7]^d[  9]^d[ 10]^d[ 12]^d[ 13]^d[ 16]^d[ 17]
                         ^d[ 18]^d[ 19]^d[ 20]^d[ 21]^d[ 23]^d[ 26]^d[ 29]^d[ 32]^d[ 33]^d[ 34]^d[ 35]^d[ 36]
                         ^d[ 38]^d[ 44]^d[ 46]^d[ 47]^d[ 49]^d[ 51]^d[ 52]^d[ 53]^d[ 55]^d[ 57]^d[ 58]^d[ 59]
                         ^d[ 62]^d[ 99]^d[101];
          chkbits[120]= 0^d[  0]^d[  2]^d[  3]^d[  4]^d[  5]^d[  6]^d[  8]^d[  9]^d[ 11]^d[ 12]^d[ 15]^d[ 16]
                         ^d[ 17]^d[ 18]^d[ 19]^d[ 20]^d[ 22]^d[ 25]^d[ 28]^d[ 31]^d[ 32]^d[ 33]^d[ 34]^d[ 35]
                         ^d[ 37]^d[ 43]^d[ 45]^d[ 46]^d[ 48]^d[ 50]^d[ 51]^d[ 52]^d[ 54]^d[ 56]^d[ 57]^d[ 58]
                         ^d[ 61]^d[ 98]^d[100];
          chkbits[121]= 1^d[  0]^d[  1]^d[  3]^d[  9]^d[ 12]^d[ 14]^d[ 15]^d[ 16]^d[ 17]^d[ 18]^d[ 20]^d[ 21]
                         ^d[ 26]^d[ 27]^d[ 30]^d[ 33]^d[ 35]^d[ 36]^d[ 37]^d[ 40]^d[ 45]^d[ 46]^d[ 47]^d[ 48]
                         ^d[ 49]^d[ 50]^d[ 56]^d[ 57]^d[ 59]^d[ 60]^d[ 61]^d[ 62]^d[ 63]^d[ 98]^d[101];
          chkbits[122]= 1^d[  4]^d[  5]^d[  7]^d[  9]^d[ 10]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 16]^d[ 17]^d[ 24]
                         ^d[ 25]^d[ 29]^d[ 31]^d[ 36]^d[ 37]^d[ 39]^d[ 40]^d[ 42]^d[ 45]^d[ 47]^d[ 49]^d[ 51]
                         ^d[ 53]^d[ 56]^d[ 58]^d[ 60]^d[ 98]^d[ 99]^d[100];
          chkbits[123]= 1^d[  3]^d[  4]^d[  6]^d[  8]^d[  9]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 16]^d[ 23]
                         ^d[ 24]^d[ 28]^d[ 30]^d[ 35]^d[ 36]^d[ 38]^d[ 39]^d[ 41]^d[ 44]^d[ 46]^d[ 48]^d[ 50]
                         ^d[ 52]^d[ 55]^d[ 57]^d[ 59]^d[ 63]^d[ 97]^d[ 98]^d[ 99]^d[101];
          chkbits[124]= 1^d[  2]^d[  3]^d[  5]^d[  7]^d[  8]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 22]
                         ^d[ 23]^d[ 27]^d[ 29]^d[ 34]^d[ 35]^d[ 37]^d[ 38]^d[ 40]^d[ 43]^d[ 45]^d[ 47]^d[ 49]
                         ^d[ 51]^d[ 54]^d[ 56]^d[ 58]^d[ 62]^d[ 96]^d[ 97]^d[ 98]^d[100]^d[101];
          chkbits[125]= 1^d[  1]^d[  2]^d[  4]^d[  6]^d[  7]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 21]
                         ^d[ 22]^d[ 26]^d[ 28]^d[ 33]^d[ 34]^d[ 36]^d[ 37]^d[ 39]^d[ 42]^d[ 44]^d[ 46]^d[ 48]
                         ^d[ 50]^d[ 53]^d[ 55]^d[ 57]^d[ 61]^d[ 63]^d[ 96]^d[ 97]^d[ 99]^d[100]^d[101];
          chkbits[126]= 1^d[  0]^d[  1]^d[  3]^d[  5]^d[  6]^d[  8]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 20]
                         ^d[ 21]^d[ 25]^d[ 27]^d[ 32]^d[ 33]^d[ 35]^d[ 36]^d[ 38]^d[ 41]^d[ 43]^d[ 45]^d[ 47]
                         ^d[ 49]^d[ 52]^d[ 54]^d[ 56]^d[ 60]^d[ 62]^d[ 63]^d[ 96]^d[ 98]^d[ 99]^d[100];
        } // end C021 or C021_GS60 & C014 without LBE & MAKE bits
        else if ((Technology == 3) || ((ChkSumInc == 1) && ((Technology >= 6) && (Technology <= 8)))) {
          // C021_LBEBITS or C021_GS60 & C014 with LBE bits only
          chkbits[113]= 0^d[  0]^d[  2]^d[  4]^d[  5]^d[  7]^d[  8]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 19]^d[ 20]
                         ^d[ 24]^d[ 26]^d[ 31]^d[ 32]^d[ 34]^d[ 35]^d[ 37]^d[ 40]^d[ 42]^d[ 44]^d[ 46]^d[ 48]
                         ^d[ 51]^d[ 53]^d[ 55]^d[ 59]^d[ 61]^d[ 62]^d[ 64]^d[ 66]^d[ 67]^d[ 68]^d[ 69]^d[ 73]
                         ^d[ 75]^d[ 78]^d[ 79]^d[ 82]^d[ 83]^d[ 84]^d[ 85]^d[ 90]^d[ 93]^d[ 94]^d[ 95]^d[ 97]
                         ^d[ 98]^d[ 99];
          chkbits[114]= 0^d[  0]^d[  1]^d[  2]^d[  3]^d[  5]^d[  6]^d[ 12]^d[ 18]^d[ 20]^d[ 23]^d[ 24]^d[ 25]
                         ^d[ 26]^d[ 30]^d[ 32]^d[ 33]^d[ 35]^d[ 36]^d[ 37]^d[ 39]^d[ 40]^d[ 41]^d[ 42]^d[ 43]
                         ^d[ 44]^d[ 45]^d[ 46]^d[ 47]^d[ 48]^d[ 50]^d[ 51]^d[ 52]^d[ 53]^d[ 54]^d[ 55]^d[ 58]
                         ^d[ 59]^d[ 60]^d[ 62]^d[ 63]^d[ 64]^d[ 65]^d[ 69]^d[ 72]^d[ 73]^d[ 74]^d[ 75]^d[ 77]
                         ^d[ 79]^d[ 81]^d[ 85]^d[ 89]^d[ 90]^d[ 92]^d[ 95]^d[ 96]^d[ 99];
          chkbits[115]= 0^d[  1]^d[  7]^d[  8]^d[  9]^d[ 10]^d[ 12]^d[ 17]^d[ 20]^d[ 22]^d[ 23]^d[ 25]^d[ 26]
                         ^d[ 29]^d[ 36]^d[ 37]^d[ 38]^d[ 39]^d[ 41]^d[ 43]^d[ 45]^d[ 47]^d[ 48]^d[ 49]^d[ 50]
                         ^d[ 52]^d[ 54]^d[ 55]^d[ 57]^d[ 58]^d[ 63]^d[ 66]^d[ 67]^d[ 69]^d[ 71]^d[ 72]^d[ 74]
                         ^d[ 75]^d[ 76]^d[ 79]^d[ 80]^d[ 82]^d[ 83]^d[ 85]^d[ 88]^d[ 89]^d[ 90]^d[ 91]^d[ 93]
                         ^d[ 97]^d[ 99]^d[101];
          chkbits[116]= 0^d[  0]^d[  6]^d[  7]^d[  8]^d[  9]^d[ 11]^d[ 16]^d[ 19]^d[ 21]^d[ 22]^d[ 24]^d[ 25]
                         ^d[ 28]^d[ 35]^d[ 36]^d[ 37]^d[ 38]^d[ 40]^d[ 42]^d[ 44]^d[ 46]^d[ 47]^d[ 48]^d[ 49]
                         ^d[ 51]^d[ 53]^d[ 54]^d[ 56]^d[ 57]^d[ 62]^d[ 65]^d[ 66]^d[ 68]^d[ 70]^d[ 71]^d[ 73]
                         ^d[ 74]^d[ 75]^d[ 78]^d[ 79]^d[ 81]^d[ 82]^d[ 84]^d[ 87]^d[ 88]^d[ 89]^d[ 90]^d[ 92]
                         ^d[ 96]^d[ 98]^d[100];
          chkbits[117]= 0^d[  0]^d[  2]^d[  4]^d[  6]^d[  9]^d[ 11]^d[ 12]^d[ 15]^d[ 18]^d[ 19]^d[ 21]^d[ 23]
                         ^d[ 26]^d[ 27]^d[ 31]^d[ 32]^d[ 36]^d[ 39]^d[ 40]^d[ 41]^d[ 42]^d[ 43]^d[ 44]^d[ 45]
                         ^d[ 47]^d[ 50]^d[ 51]^d[ 52]^d[ 56]^d[ 59]^d[ 62]^d[ 65]^d[ 66]^d[ 68]^d[ 70]^d[ 72]
                         ^d[ 74]^d[ 75]^d[ 77]^d[ 79]^d[ 80]^d[ 81]^d[ 82]^d[ 84]^d[ 85]^d[ 86]^d[ 87]^d[ 88]
                         ^d[ 89]^d[ 90]^d[ 91]^d[ 93]^d[ 94]^d[ 98];
          chkbits[118]= 0^d[  0]^d[  1]^d[  2]^d[  3]^d[  4]^d[  7]^d[  9]^d[ 12]^d[ 14]^d[ 17]^d[ 18]^d[ 19]
                         ^d[ 22]^d[ 24]^d[ 25]^d[ 30]^d[ 32]^d[ 34]^d[ 37]^d[ 38]^d[ 39]^d[ 41]^d[ 43]^d[ 48]
                         ^d[ 49]^d[ 50]^d[ 53]^d[ 58]^d[ 59]^d[ 62]^d[ 65]^d[ 66]^d[ 68]^d[ 71]^d[ 74]^d[ 75]
                         ^d[ 76]^d[ 80]^d[ 81]^d[ 82]^d[ 86]^d[ 87]^d[ 88]^d[ 89]^d[ 92]^d[ 94]^d[ 95]^d[ 98]
                         ^d[ 99];
          chkbits[119]= 0^d[  1]^d[  3]^d[  4]^d[  5]^d[  6]^d[  7]^d[  9]^d[ 10]^d[ 12]^d[ 13]^d[ 16]^d[ 17]
                         ^d[ 18]^d[ 19]^d[ 20]^d[ 21]^d[ 23]^d[ 26]^d[ 29]^d[ 32]^d[ 33]^d[ 34]^d[ 35]^d[ 36]
                         ^d[ 38]^d[ 44]^d[ 46]^d[ 47]^d[ 49]^d[ 51]^d[ 52]^d[ 53]^d[ 55]^d[ 57]^d[ 58]^d[ 59]
                         ^d[ 62]^d[ 65]^d[ 66]^d[ 68]^d[ 69]^d[ 70]^d[ 74]^d[ 78]^d[ 80]^d[ 81]^d[ 82]^d[ 83]
                         ^d[ 84]^d[ 86]^d[ 87]^d[ 88]^d[ 90]^d[ 91]^d[ 95]^d[ 99]^d[101];
          chkbits[120]= 0^d[  0]^d[  2]^d[  3]^d[  4]^d[  5]^d[  6]^d[  8]^d[  9]^d[ 11]^d[ 12]^d[ 15]^d[ 16]
                         ^d[ 17]^d[ 18]^d[ 19]^d[ 20]^d[ 22]^d[ 25]^d[ 28]^d[ 31]^d[ 32]^d[ 33]^d[ 34]^d[ 35]
                         ^d[ 37]^d[ 43]^d[ 45]^d[ 46]^d[ 48]^d[ 50]^d[ 51]^d[ 52]^d[ 54]^d[ 56]^d[ 57]^d[ 58]
                         ^d[ 61]^d[ 64]^d[ 65]^d[ 67]^d[ 68]^d[ 69]^d[ 73]^d[ 77]^d[ 79]^d[ 80]^d[ 81]^d[ 82]
                         ^d[ 83]^d[ 85]^d[ 86]^d[ 87]^d[ 89]^d[ 90]^d[ 94]^d[ 98]^d[100];
          chkbits[121]= 1^d[  0]^d[  1]^d[  3]^d[  9]^d[ 12]^d[ 14]^d[ 15]^d[ 16]^d[ 17]^d[ 18]^d[ 20]^d[ 21]
                         ^d[ 26]^d[ 27]^d[ 30]^d[ 33]^d[ 35]^d[ 36]^d[ 37]^d[ 40]^d[ 45]^d[ 46]^d[ 47]^d[ 48]
                         ^d[ 49]^d[ 50]^d[ 56]^d[ 57]^d[ 59]^d[ 60]^d[ 61]^d[ 62]^d[ 63]^d[ 69]^d[ 72]^d[ 73]
                         ^d[ 75]^d[ 76]^d[ 80]^d[ 81]^d[ 83]^d[ 86]^d[ 88]^d[ 89]^d[ 90]^d[ 94]^d[ 95]^d[ 98]
                         ^d[101];
          chkbits[122]= 1^d[  4]^d[  5]^d[  7]^d[  9]^d[ 10]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 16]^d[ 17]^d[ 24]
                         ^d[ 25]^d[ 29]^d[ 31]^d[ 36]^d[ 37]^d[ 39]^d[ 40]^d[ 42]^d[ 45]^d[ 47]^d[ 49]^d[ 51]
                         ^d[ 53]^d[ 56]^d[ 58]^d[ 60]^d[ 64]^d[ 66]^d[ 67]^d[ 69]^d[ 71]^d[ 72]^d[ 73]^d[ 74]
                         ^d[ 78]^d[ 80]^d[ 83]^d[ 84]^d[ 87]^d[ 88]^d[ 89]^d[ 90]^d[ 95]^d[ 98]^d[ 99]^d[100];
          chkbits[123]= 1^d[  3]^d[  4]^d[  6]^d[  8]^d[  9]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 16]^d[ 23]
                         ^d[ 24]^d[ 28]^d[ 30]^d[ 35]^d[ 36]^d[ 38]^d[ 39]^d[ 41]^d[ 44]^d[ 46]^d[ 48]^d[ 50]
                         ^d[ 52]^d[ 55]^d[ 57]^d[ 59]^d[ 63]^d[ 65]^d[ 66]^d[ 68]^d[ 70]^d[ 71]^d[ 72]^d[ 73]
                         ^d[ 77]^d[ 79]^d[ 82]^d[ 83]^d[ 86]^d[ 87]^d[ 88]^d[ 89]^d[ 94]^d[ 97]^d[ 98]^d[ 99]
                         ^d[101];
          chkbits[124]= 1^d[  2]^d[  3]^d[  5]^d[  7]^d[  8]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 22]
                         ^d[ 23]^d[ 27]^d[ 29]^d[ 34]^d[ 35]^d[ 37]^d[ 38]^d[ 40]^d[ 43]^d[ 45]^d[ 47]^d[ 49]
                         ^d[ 51]^d[ 54]^d[ 56]^d[ 58]^d[ 62]^d[ 64]^d[ 65]^d[ 67]^d[ 69]^d[ 70]^d[ 71]^d[ 72]
                         ^d[ 76]^d[ 78]^d[ 81]^d[ 82]^d[ 85]^d[ 86]^d[ 87]^d[ 88]^d[ 93]^d[ 96]^d[ 97]^d[ 98]
                         ^d[100]^d[101];
          chkbits[125]= 1^d[  1]^d[  2]^d[  4]^d[  6]^d[  7]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 21]
                         ^d[ 22]^d[ 26]^d[ 28]^d[ 33]^d[ 34]^d[ 36]^d[ 37]^d[ 39]^d[ 42]^d[ 44]^d[ 46]^d[ 48]
                         ^d[ 50]^d[ 53]^d[ 55]^d[ 57]^d[ 61]^d[ 63]^d[ 64]^d[ 66]^d[ 68]^d[ 69]^d[ 70]^d[ 71]
                         ^d[ 75]^d[ 77]^d[ 80]^d[ 81]^d[ 84]^d[ 85]^d[ 86]^d[ 87]^d[ 92]^d[ 95]^d[ 96]^d[ 97]
                         ^d[ 99]^d[100]^d[101];
          chkbits[126]= 1^d[  0]^d[  1]^d[  3]^d[  5]^d[  6]^d[  8]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 20]
                         ^d[ 21]^d[ 25]^d[ 27]^d[ 32]^d[ 33]^d[ 35]^d[ 36]^d[ 38]^d[ 41]^d[ 43]^d[ 45]^d[ 47]
                         ^d[ 49]^d[ 52]^d[ 54]^d[ 56]^d[ 60]^d[ 62]^d[ 63]^d[ 65]^d[ 67]^d[ 68]^d[ 69]^d[ 70]
                         ^d[ 74]^d[ 76]^d[ 79]^d[ 80]^d[ 83]^d[ 84]^d[ 85]^d[ 86]^d[ 91]^d[ 94]^d[ 95]^d[ 96]
                         ^d[ 98]^d[ 99]^d[100];
        } // end C021_LBEBITS or C021_GS60 & C014 with LBE bits only
        else if ((Technology == 4) || ((ChkSumInc == 2) && ((Technology >= 6) && (Technology <= 8)))) {
          // C021_MAKEBITS or C021_GS60 & C014 with MAKE bits only
          chkbits[113]= 0^d[  0]^d[  2]^d[  4]^d[  5]^d[  7]^d[  8]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 19]^d[ 20]
                         ^d[ 24]^d[ 26]^d[ 31]^d[ 32]^d[ 34]^d[ 35]^d[ 37]^d[ 40]^d[ 42]^d[ 44]^d[ 46]^d[ 48]
                         ^d[ 51]^d[ 53]^d[ 55]^d[ 59]^d[ 61]^d[ 62]^d[ 97]^d[ 98]^d[ 99]^d[103]^d[104]^d[106]
                         ^d[107]^d[112];
          chkbits[114]= 0^d[  0]^d[  1]^d[  2]^d[  3]^d[  5]^d[  6]^d[ 12]^d[ 18]^d[ 20]^d[ 23]^d[ 24]^d[ 25]
                         ^d[ 26]^d[ 30]^d[ 32]^d[ 33]^d[ 35]^d[ 36]^d[ 37]^d[ 39]^d[ 40]^d[ 41]^d[ 42]^d[ 43]
                         ^d[ 44]^d[ 45]^d[ 46]^d[ 47]^d[ 48]^d[ 50]^d[ 51]^d[ 52]^d[ 53]^d[ 54]^d[ 55]^d[ 58]
                         ^d[ 59]^d[ 60]^d[ 62]^d[ 63]^d[ 96]^d[ 99]^d[102]^d[104]^d[105]^d[107]^d[111]^d[112];
          chkbits[115]= 0^d[  1]^d[  7]^d[  8]^d[  9]^d[ 10]^d[ 12]^d[ 17]^d[ 20]^d[ 22]^d[ 23]^d[ 25]^d[ 26]
                         ^d[ 29]^d[ 36]^d[ 37]^d[ 38]^d[ 39]^d[ 41]^d[ 43]^d[ 45]^d[ 47]^d[ 48]^d[ 49]^d[ 50]
                         ^d[ 52]^d[ 54]^d[ 55]^d[ 57]^d[ 58]^d[ 63]^d[ 97]^d[ 99]^d[101]^d[107]^d[110]^d[111]
                         ^d[112];
          chkbits[116]= 0^d[  0]^d[  6]^d[  7]^d[  8]^d[  9]^d[ 11]^d[ 16]^d[ 19]^d[ 21]^d[ 22]^d[ 24]^d[ 25]
                         ^d[ 28]^d[ 35]^d[ 36]^d[ 37]^d[ 38]^d[ 40]^d[ 42]^d[ 44]^d[ 46]^d[ 47]^d[ 48]^d[ 49]
                         ^d[ 51]^d[ 53]^d[ 54]^d[ 56]^d[ 57]^d[ 62]^d[ 96]^d[ 98]^d[100]^d[106]^d[109]^d[110]
                         ^d[111];
          chkbits[117]= 0^d[  0]^d[  2]^d[  4]^d[  6]^d[  9]^d[ 11]^d[ 12]^d[ 15]^d[ 18]^d[ 19]^d[ 21]^d[ 23]
                         ^d[ 26]^d[ 27]^d[ 31]^d[ 32]^d[ 36]^d[ 39]^d[ 40]^d[ 41]^d[ 42]^d[ 43]^d[ 44]^d[ 45]
                         ^d[ 47]^d[ 50]^d[ 51]^d[ 52]^d[ 56]^d[ 59]^d[ 62]^d[ 98]^d[103]^d[104]^d[105]^d[106]
                         ^d[107]^d[108]^d[109]^d[110]^d[112];
          chkbits[118]= 0^d[  0]^d[  1]^d[  2]^d[  3]^d[  4]^d[  7]^d[  9]^d[ 12]^d[ 14]^d[ 17]^d[ 18]^d[ 19]
                         ^d[ 22]^d[ 24]^d[ 25]^d[ 30]^d[ 32]^d[ 34]^d[ 37]^d[ 38]^d[ 39]^d[ 41]^d[ 43]^d[ 48]
                         ^d[ 49]^d[ 50]^d[ 53]^d[ 58]^d[ 59]^d[ 62]^d[ 98]^d[ 99]^d[102]^d[105]^d[108]^d[109]
                         ^d[111]^d[112];
          chkbits[119]= 0^d[  1]^d[  3]^d[  4]^d[  5]^d[  6]^d[  7]^d[  9]^d[ 10]^d[ 12]^d[ 13]^d[ 16]^d[ 17]
                         ^d[ 18]^d[ 19]^d[ 20]^d[ 21]^d[ 23]^d[ 26]^d[ 29]^d[ 32]^d[ 33]^d[ 34]^d[ 35]^d[ 36]
                         ^d[ 38]^d[ 44]^d[ 46]^d[ 47]^d[ 49]^d[ 51]^d[ 52]^d[ 53]^d[ 55]^d[ 57]^d[ 58]^d[ 59]
                         ^d[ 62]^d[ 99]^d[101]^d[103]^d[106]^d[108]^d[110]^d[111]^d[112];
          chkbits[120]= 0^d[  0]^d[  2]^d[  3]^d[  4]^d[  5]^d[  6]^d[  8]^d[  9]^d[ 11]^d[ 12]^d[ 15]^d[ 16]
                         ^d[ 17]^d[ 18]^d[ 19]^d[ 20]^d[ 22]^d[ 25]^d[ 28]^d[ 31]^d[ 32]^d[ 33]^d[ 34]^d[ 35]
                         ^d[ 37]^d[ 43]^d[ 45]^d[ 46]^d[ 48]^d[ 50]^d[ 51]^d[ 52]^d[ 54]^d[ 56]^d[ 57]^d[ 58]
                         ^d[ 61]^d[ 98]^d[100]^d[102]^d[105]^d[107]^d[109]^d[110]^d[111];
          chkbits[121]= 1^d[  0]^d[  1]^d[  3]^d[  9]^d[ 12]^d[ 14]^d[ 15]^d[ 16]^d[ 17]^d[ 18]^d[ 20]^d[ 21]
                         ^d[ 26]^d[ 27]^d[ 30]^d[ 33]^d[ 35]^d[ 36]^d[ 37]^d[ 40]^d[ 45]^d[ 46]^d[ 47]^d[ 48]
                         ^d[ 49]^d[ 50]^d[ 56]^d[ 57]^d[ 59]^d[ 60]^d[ 61]^d[ 62]^d[ 63]^d[ 98]^d[101]^d[103]
                         ^d[107]^d[108]^d[109]^d[110]^d[112];
          chkbits[122]= 1^d[  4]^d[  5]^d[  7]^d[  9]^d[ 10]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 16]^d[ 17]^d[ 24]
                         ^d[ 25]^d[ 29]^d[ 31]^d[ 36]^d[ 37]^d[ 39]^d[ 40]^d[ 42]^d[ 45]^d[ 47]^d[ 49]^d[ 51]
                         ^d[ 53]^d[ 56]^d[ 58]^d[ 60]^d[ 98]^d[ 99]^d[100]^d[102]^d[103]^d[104]^d[108]^d[109]
                         ^d[111]^d[112];
          chkbits[123]= 1^d[  3]^d[  4]^d[  6]^d[  8]^d[  9]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 16]^d[ 23]
                         ^d[ 24]^d[ 28]^d[ 30]^d[ 35]^d[ 36]^d[ 38]^d[ 39]^d[ 41]^d[ 44]^d[ 46]^d[ 48]^d[ 50]
                         ^d[ 52]^d[ 55]^d[ 57]^d[ 59]^d[ 63]^d[ 97]^d[ 98]^d[ 99]^d[101]^d[102]^d[103]^d[107]
                         ^d[108]^d[110]^d[111];
          chkbits[124]= 1^d[  2]^d[  3]^d[  5]^d[  7]^d[  8]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 22]
                         ^d[ 23]^d[ 27]^d[ 29]^d[ 34]^d[ 35]^d[ 37]^d[ 38]^d[ 40]^d[ 43]^d[ 45]^d[ 47]^d[ 49]
                         ^d[ 51]^d[ 54]^d[ 56]^d[ 58]^d[ 62]^d[ 96]^d[ 97]^d[ 98]^d[100]^d[101]^d[102]^d[106]
                         ^d[107]^d[109]^d[110];
          chkbits[125]= 1^d[  1]^d[  2]^d[  4]^d[  6]^d[  7]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 21]
                         ^d[ 22]^d[ 26]^d[ 28]^d[ 33]^d[ 34]^d[ 36]^d[ 37]^d[ 39]^d[ 42]^d[ 44]^d[ 46]^d[ 48]
                         ^d[ 50]^d[ 53]^d[ 55]^d[ 57]^d[ 61]^d[ 63]^d[ 96]^d[ 97]^d[ 99]^d[100]^d[101]^d[105]
                         ^d[106]^d[108]^d[109];
          chkbits[126]= 1^d[  0]^d[  1]^d[  3]^d[  5]^d[  6]^d[  8]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 20]
                         ^d[ 21]^d[ 25]^d[ 27]^d[ 32]^d[ 33]^d[ 35]^d[ 36]^d[ 38]^d[ 41]^d[ 43]^d[ 45]^d[ 47]
                         ^d[ 49]^d[ 52]^d[ 54]^d[ 56]^d[ 60]^d[ 62]^d[ 63]^d[ 96]^d[ 98]^d[ 99]^d[100]^d[104]
                         ^d[105]^d[107]^d[108];
        } // end C021_MAKEBITS or C021_GS60 & C014 with MAKE bits only
        else { // C027_R1p21, C027_R1p33 & C021 ALLBITS Tech
          chkbits[113]= 0^d[  0]^d[  2]^d[  4]^d[  5]^d[  7]^d[  8]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 19]^d[ 20]
                         ^d[ 24]^d[ 26]^d[ 31]^d[ 32]^d[ 34]^d[ 35]^d[ 37]^d[ 40]^d[ 42]^d[ 44]^d[ 46]^d[ 48]
                         ^d[ 51]^d[ 53]^d[ 55]^d[ 59]^d[ 61]^d[ 62]^d[ 64]^d[ 66]^d[ 67]^d[ 68]^d[ 69]^d[ 73]
                         ^d[ 75]^d[ 78]^d[ 79]^d[ 82]^d[ 83]^d[ 84]^d[ 85]^d[ 90]^d[ 93]^d[ 94]^d[ 95]^d[ 97]
                         ^d[ 98]^d[ 99]^d[103]^d[104]^d[106]^d[107]^d[112];
          chkbits[114]= 0^d[  0]^d[  1]^d[  2]^d[  3]^d[  5]^d[  6]^d[ 12]^d[ 18]^d[ 20]^d[ 23]^d[ 24]^d[ 25]
                         ^d[ 26]^d[ 30]^d[ 32]^d[ 33]^d[ 35]^d[ 36]^d[ 37]^d[ 39]^d[ 40]^d[ 41]^d[ 42]^d[ 43]
                         ^d[ 44]^d[ 45]^d[ 46]^d[ 47]^d[ 48]^d[ 50]^d[ 51]^d[ 52]^d[ 53]^d[ 54]^d[ 55]^d[ 58]
                         ^d[ 59]^d[ 60]^d[ 62]^d[ 63]^d[ 64]^d[ 65]^d[ 69]^d[ 72]^d[ 73]^d[ 74]^d[ 75]^d[ 77]
                         ^d[ 79]^d[ 81]^d[ 85]^d[ 89]^d[ 90]^d[ 92]^d[ 95]^d[ 96]^d[ 99]^d[102]^d[104]^d[105]
                         ^d[107]^d[111]^d[112];
          chkbits[115]= 0^d[  1]^d[  7]^d[  8]^d[  9]^d[ 10]^d[ 12]^d[ 17]^d[ 20]^d[ 22]^d[ 23]^d[ 25]^d[ 26]
                         ^d[ 29]^d[ 36]^d[ 37]^d[ 38]^d[ 39]^d[ 41]^d[ 43]^d[ 45]^d[ 47]^d[ 48]^d[ 49]^d[ 50]
                         ^d[ 52]^d[ 54]^d[ 55]^d[ 57]^d[ 58]^d[ 63]^d[ 66]^d[ 67]^d[ 69]^d[ 71]^d[ 72]^d[ 74]
                         ^d[ 75]^d[ 76]^d[ 79]^d[ 80]^d[ 82]^d[ 83]^d[ 85]^d[ 88]^d[ 89]^d[ 90]^d[ 91]^d[ 93]
                         ^d[ 97]^d[ 99]^d[101]^d[107]^d[110]^d[111]^d[112];
          chkbits[116]= 0^d[  0]^d[  6]^d[  7]^d[  8]^d[  9]^d[ 11]^d[ 16]^d[ 19]^d[ 21]^d[ 22]^d[ 24]^d[ 25]
                         ^d[ 28]^d[ 35]^d[ 36]^d[ 37]^d[ 38]^d[ 40]^d[ 42]^d[ 44]^d[ 46]^d[ 47]^d[ 48]^d[ 49]
                         ^d[ 51]^d[ 53]^d[ 54]^d[ 56]^d[ 57]^d[ 62]^d[ 65]^d[ 66]^d[ 68]^d[ 70]^d[ 71]^d[ 73]
                         ^d[ 74]^d[ 75]^d[ 78]^d[ 79]^d[ 81]^d[ 82]^d[ 84]^d[ 87]^d[ 88]^d[ 89]^d[ 90]^d[ 92]
                         ^d[ 96]^d[ 98]^d[100]^d[106]^d[109]^d[110]^d[111];
          chkbits[117]= 0^d[  0]^d[  2]^d[  4]^d[  6]^d[  9]^d[ 11]^d[ 12]^d[ 15]^d[ 18]^d[ 19]^d[ 21]^d[ 23]
                         ^d[ 26]^d[ 27]^d[ 31]^d[ 32]^d[ 36]^d[ 39]^d[ 40]^d[ 41]^d[ 42]^d[ 43]^d[ 44]^d[ 45]
                         ^d[ 47]^d[ 50]^d[ 51]^d[ 52]^d[ 56]^d[ 59]^d[ 62]^d[ 65]^d[ 66]^d[ 68]^d[ 70]^d[ 72]
                         ^d[ 74]^d[ 75]^d[ 77]^d[ 79]^d[ 80]^d[ 81]^d[ 82]^d[ 84]^d[ 85]^d[ 86]^d[ 87]^d[ 88]
                         ^d[ 89]^d[ 90]^d[ 91]^d[ 93]^d[ 94]^d[ 98]^d[103]^d[104]^d[105]^d[106]^d[107]^d[108]
                         ^d[109]^d[110]^d[112];
          chkbits[118]= 0^d[  0]^d[  1]^d[  2]^d[  3]^d[  4]^d[  7]^d[  9]^d[ 12]^d[ 14]^d[ 17]^d[ 18]^d[ 19]
                         ^d[ 22]^d[ 24]^d[ 25]^d[ 30]^d[ 32]^d[ 34]^d[ 37]^d[ 38]^d[ 39]^d[ 41]^d[ 43]^d[ 48]
                         ^d[ 49]^d[ 50]^d[ 53]^d[ 58]^d[ 59]^d[ 62]^d[ 65]^d[ 66]^d[ 68]^d[ 71]^d[ 74]^d[ 75]
                         ^d[ 76]^d[ 80]^d[ 81]^d[ 82]^d[ 86]^d[ 87]^d[ 88]^d[ 89]^d[ 92]^d[ 94]^d[ 95]^d[ 98]
                         ^d[ 99]^d[102]^d[105]^d[108]^d[109]^d[111]^d[112];
          chkbits[119]= 0^d[  1]^d[  3]^d[  4]^d[  5]^d[  6]^d[  7]^d[  9]^d[ 10]^d[ 12]^d[ 13]^d[ 16]^d[ 17]
                         ^d[ 18]^d[ 19]^d[ 20]^d[ 21]^d[ 23]^d[ 26]^d[ 29]^d[ 32]^d[ 33]^d[ 34]^d[ 35]^d[ 36]
                         ^d[ 38]^d[ 44]^d[ 46]^d[ 47]^d[ 49]^d[ 51]^d[ 52]^d[ 53]^d[ 55]^d[ 57]^d[ 58]^d[ 59]
                         ^d[ 62]^d[ 65]^d[ 66]^d[ 68]^d[ 69]^d[ 70]^d[ 74]^d[ 78]^d[ 80]^d[ 81]^d[ 82]^d[ 83]
                         ^d[ 84]^d[ 86]^d[ 87]^d[ 88]^d[ 90]^d[ 91]^d[ 95]^d[ 99]^d[101]^d[103]^d[106]^d[108]
                         ^d[110]^d[111]^d[112];
          chkbits[120]= 0^d[  0]^d[  2]^d[  3]^d[  4]^d[  5]^d[  6]^d[  8]^d[  9]^d[ 11]^d[ 12]^d[ 15]^d[ 16]
                         ^d[ 17]^d[ 18]^d[ 19]^d[ 20]^d[ 22]^d[ 25]^d[ 28]^d[ 31]^d[ 32]^d[ 33]^d[ 34]^d[ 35]
                         ^d[ 37]^d[ 43]^d[ 45]^d[ 46]^d[ 48]^d[ 50]^d[ 51]^d[ 52]^d[ 54]^d[ 56]^d[ 57]^d[ 58]
                         ^d[ 61]^d[ 64]^d[ 65]^d[ 67]^d[ 68]^d[ 69]^d[ 73]^d[ 77]^d[ 79]^d[ 80]^d[ 81]^d[ 82]
                         ^d[ 83]^d[ 85]^d[ 86]^d[ 87]^d[ 89]^d[ 90]^d[ 94]^d[ 98]^d[100]^d[102]^d[105]^d[107]
                         ^d[109]^d[110]^d[111];
          chkbits[121]= 1^d[  0]^d[  1]^d[  3]^d[  9]^d[ 12]^d[ 14]^d[ 15]^d[ 16]^d[ 17]^d[ 18]^d[ 20]^d[ 21]
                         ^d[ 26]^d[ 27]^d[ 30]^d[ 33]^d[ 35]^d[ 36]^d[ 37]^d[ 40]^d[ 45]^d[ 46]^d[ 47]^d[ 48]
                         ^d[ 49]^d[ 50]^d[ 56]^d[ 57]^d[ 59]^d[ 60]^d[ 61]^d[ 62]^d[ 63]^d[ 69]^d[ 72]^d[ 73]
                         ^d[ 75]^d[ 76]^d[ 80]^d[ 81]^d[ 83]^d[ 86]^d[ 88]^d[ 89]^d[ 90]^d[ 94]^d[ 95]^d[ 98]
                         ^d[101]^d[103]^d[107]^d[108]^d[109]^d[110]^d[112];
          chkbits[122]= 1^d[  4]^d[  5]^d[  7]^d[  9]^d[ 10]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 16]^d[ 17]^d[ 24]
                         ^d[ 25]^d[ 29]^d[ 31]^d[ 36]^d[ 37]^d[ 39]^d[ 40]^d[ 42]^d[ 45]^d[ 47]^d[ 49]^d[ 51]
                         ^d[ 53]^d[ 56]^d[ 58]^d[ 60]^d[ 64]^d[ 66]^d[ 67]^d[ 69]^d[ 71]^d[ 72]^d[ 73]^d[ 74]
                         ^d[ 78]^d[ 80]^d[ 83]^d[ 84]^d[ 87]^d[ 88]^d[ 89]^d[ 90]^d[ 95]^d[ 98]^d[ 99]^d[100]
                         ^d[102]^d[103]^d[104]^d[108]^d[109]^d[111]^d[112];
          chkbits[123]= 1^d[  3]^d[  4]^d[  6]^d[  8]^d[  9]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 16]^d[ 23]
                         ^d[ 24]^d[ 28]^d[ 30]^d[ 35]^d[ 36]^d[ 38]^d[ 39]^d[ 41]^d[ 44]^d[ 46]^d[ 48]^d[ 50]
                         ^d[ 52]^d[ 55]^d[ 57]^d[ 59]^d[ 63]^d[ 65]^d[ 66]^d[ 68]^d[ 70]^d[ 71]^d[ 72]^d[ 73]
                         ^d[ 77]^d[ 79]^d[ 82]^d[ 83]^d[ 86]^d[ 87]^d[ 88]^d[ 89]^d[ 94]^d[ 97]^d[ 98]^d[ 99]
                         ^d[101]^d[102]^d[103]^d[107]^d[108]^d[110]^d[111];
          chkbits[124]= 1^d[  2]^d[  3]^d[  5]^d[  7]^d[  8]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 22]
                         ^d[ 23]^d[ 27]^d[ 29]^d[ 34]^d[ 35]^d[ 37]^d[ 38]^d[ 40]^d[ 43]^d[ 45]^d[ 47]^d[ 49]
                         ^d[ 51]^d[ 54]^d[ 56]^d[ 58]^d[ 62]^d[ 64]^d[ 65]^d[ 67]^d[ 69]^d[ 70]^d[ 71]^d[ 72]
                         ^d[ 76]^d[ 78]^d[ 81]^d[ 82]^d[ 85]^d[ 86]^d[ 87]^d[ 88]^d[ 93]^d[ 96]^d[ 97]^d[ 98]
                         ^d[100]^d[101]^d[102]^d[106]^d[107]^d[109]^d[110];
          chkbits[125]= 1^d[  1]^d[  2]^d[  4]^d[  6]^d[  7]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 21]
                         ^d[ 22]^d[ 26]^d[ 28]^d[ 33]^d[ 34]^d[ 36]^d[ 37]^d[ 39]^d[ 42]^d[ 44]^d[ 46]^d[ 48]
                         ^d[ 50]^d[ 53]^d[ 55]^d[ 57]^d[ 61]^d[ 63]^d[ 64]^d[ 66]^d[ 68]^d[ 69]^d[ 70]^d[ 71]
                         ^d[ 75]^d[ 77]^d[ 80]^d[ 81]^d[ 84]^d[ 85]^d[ 86]^d[ 87]^d[ 92]^d[ 95]^d[ 96]^d[ 97]
                         ^d[ 99]^d[100]^d[101]^d[105]^d[106]^d[108]^d[109];
          chkbits[126]= 1^d[  0]^d[  1]^d[  3]^d[  5]^d[  6]^d[  8]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 20]
                         ^d[ 21]^d[ 25]^d[ 27]^d[ 32]^d[ 33]^d[ 35]^d[ 36]^d[ 38]^d[ 41]^d[ 43]^d[ 45]^d[ 47]
                         ^d[ 49]^d[ 52]^d[ 54]^d[ 56]^d[ 60]^d[ 62]^d[ 63]^d[ 65]^d[ 67]^d[ 68]^d[ 69]^d[ 70]
                         ^d[ 74]^d[ 76]^d[ 79]^d[ 80]^d[ 83]^d[ 84]^d[ 85]^d[ 86]^d[ 91]^d[ 94]^d[ 95]^d[ 96]
                         ^d[ 98]^d[ 99]^d[100]^d[104]^d[105]^d[107]^d[108];
        } // end C027_R1p21, C027_R1p33 & C021 ALLBITS Tech
        //*********************** Get Checksum string ***********************//
        int cksum_cntr;
        DEVCB[EVs_site] = "";

        for (cksum_cntr = CKSUMEnd; cksum_cntr >= CKSUMStart; cksum_cntr--) {
           DEVCB[EVs_site].concatSprintf("%d", d[cksum_cntr]);
        }
        DEVCBTW[EVs_site].concatSprintf("%s",DEVCB[EVs_site].getSafeString()) ;

        //***********************   Get DEVSUCCESS   ***********************//
        EV_String chksumbits("");

        for (cksum_cntr = CKSUMEnd; cksum_cntr >= CKSUMStart; cksum_cntr--) {
           chksumbits.concatSprintf("%d",chkbits[cksum_cntr]);
        }

        if ((strcmp(DEVCB[EVs_site], chksumbits)) != 0) {
           DEVSUCCESS[EVs_site] = "0";
           MF_result[EVs_site] = FAIL;
        }
        else {
           DEVSUCCESS[EVs_site] = "1";
           MF_result[EVs_site] = PASS;
        }
        
      } // end if !(PartialDieID)
    
      //*********************************************************
    
      // Print to Dataviewer
      if (Datalog) {

        printf("\n\n");
        printf("Site #%d DieID:\n", EVs_site);
        printf("--------------\n");
        printf("DieID X          : %d\n", DEVX[EVs_site]);
        printf("DieID Y          : %d\n", DEVY[EVs_site]);
        printf("DieID Wafer      : %d\n", DEVWAF[EVs_site]);

        if (!(PartialDieID)) {
          printf("DieID Lot        : %s\n", DEVLOT[EVs_site].getSafeString());
          printf("DieID FabFE      : %s\n", DEVFAB[EVs_site].getSafeString());
          printf("DieID WaferID    : %s\n", DEVWAFID[EVs_site].getSafeString());
          if (Technology != 0) {
            printf("DieID FabBE      : %s\n", DEVFABBE[EVs_site].getSafeString());
            printf("DieID Reserved2  : %s\n", DEVRESERVED2TW[EVs_site].getSafeString());
            printf("DieID Reserved3  : %s\n", DEVRESERVED3TW[EVs_site].getSafeString());
          }
          if (Technology == 1)
            printf("DieID Reserved4  : %s\n", DEVRESERVED4TW[EVs_site].getSafeString());
          printf("DieID Reserved   : %s\n", DEVRESERVEDTW[EVs_site].getSafeString());
          if (Technology == 0)
            printf("DieID Test Code  : %s\n", DEVTESTCODE[EVs_site].getSafeString());
          printf("DieID MemRepair  : %s\n", DEVMEMREPAIR[EVs_site].getSafeString());
          printf("DieID Unused Bit : %s\n", DEVMISC[EVs_site].getSafeString());
          printf("DieID Design Rev.: %s\n", DEVDESREV[EVs_site].getSafeString());
          printf("DEVSUCCESS       : %s\n", DEVSUCCESS[EVs_site].getSafeString());
          printf("DieID CheckSum   : %s\n", DEVCBTW[EVs_site].getSafeString());
        } // end if (!(PartialDieID))

        printf("DieID Register   : %s\n", DEVREGTW[EVs_site].getSafeString());
        printf("                   (Misc bit, chksum,.................................................................................................,wafer, y, x) \n");
        printf("ReturnStartRow   : %d\n", ReturnStartRow);

      } // end if (Datalog)

  } // end else (MF_result[EVs_site] == PASS)

 } // End of site loop


 if (TWDatalog) {

   int rowindexoffset = (int) lastTWDataType;       /* Number of TWDataTypes in list, will point to row numbers of "OK" values */
   evc_Log ControlLog (TWPDLControlName, TRUE);    /* get a pointer to the control record             */
   TWPDLControlData = &ControlLog;
   evc_Log Log (TWPDLRecordName, TRUE);           /* get a pointer to the data record                */
   TWPDLData = &Log;
   unsigned32 ErrorRslt = 0;

   ev_SiteIterator Iter (EnabledSites);
   for (EVs_site = Iter.Start (); !Iter.Done (); EVs_site = Iter.Next ()) {

     //Log Testware Data
     if (TWPDLData->GetMaxColumnIndex() >= evLogDataValue) {  /* If columns are built, record is ready for use */
       if (atoi(EV_NS(TWPDLControlData->GetValue(evLogDataValue, TWMinimumData+rowindexoffset, EVs_site))) == 1) { /* OK to log */
          const char *Units = NULL; int N = 0;
          boolean r[32]; 

          if (PartialDieID) {
              r[N++] = LogData(TWPDLData, "ReturnStartRow", ReturnStartRow, TWMinimumData, Units, EVs_site); 
              r[N++] = LogData(TWPDLData, "DEVX",           DEVX[EVs_site], TWMinimumData, Units, EVs_site);
              r[N++] = LogData(TWPDLData, "DEVY",           DEVY[EVs_site], TWMinimumData, Units, EVs_site);
              r[N++] = LogData(TWPDLData, "DEVWAF",         DEVWAF[EVs_site], TWMinimumData, Units, EVs_site);
              r[N++] = LogData(TWPDLData, "DEVREG",         DEVREGTW[EVs_site].getSafeString(), TWMinimumData, Units, EVs_site);
          } // if PartialDieID
          else { // if !(PartialDieID)
          
            if (strncmp(DEVSUCCESS[EVs_site], "1", 1) == 0) {
                                                             //Warning: ReturnStartRow is not site specific
              r[N++] = LogData(TWPDLData, "ReturnStartRow", ReturnStartRow, TWMinimumData, Units, EVs_site); 
              r[N++] = LogData(TWPDLData, "DEVX",           DEVX[EVs_site], TWMinimumData, Units, EVs_site);
              r[N++] = LogData(TWPDLData, "DEVY",           DEVY[EVs_site], TWMinimumData, Units, EVs_site);
              r[N++] = LogData(TWPDLData, "DEVWAF",         DEVWAF[EVs_site], TWMinimumData, Units, EVs_site);
              r[N++] = LogData(TWPDLData, "DEVLOT",         DEVLOT[EVs_site].getSafeString(), TWMinimumData, Units, EVs_site);
              r[N++] = LogData(TWPDLData, "DEVFAB",         DEVFAB[EVs_site].getSafeString(), TWMinimumData, Units, EVs_site);
              r[N++] = LogData(TWPDLData, "DEVWAFID",       DEVWAFID[EVs_site].getSafeString(), TWMinimumData, Units, EVs_site);
              r[N++] = LogData(TWPDLData, "DEVDESREV",      DEVDESREV[EVs_site].getSafeString(), TWMinimumData, Units, EVs_site);
              r[N++] = LogData(TWPDLData, "DEVMEMREPAIR",   DEVMEMREPAIR[EVs_site].getSafeString(), TWMinimumData, Units, EVs_site);
              r[N++] = LogData(TWPDLData, "DEVRESERVED",    DEVRESERVEDTW[EVs_site].getSafeString(), TWMinimumData, Units, EVs_site);
              r[N++] = LogData(TWPDLData, "DEVCB",          DEVCBTW[EVs_site].getSafeString(), TWMinimumData, Units, EVs_site);
              r[N++] = LogData(TWPDLData, "DEVMISC",        DEVMISC[EVs_site].getSafeString(), TWMinimumData, Units, EVs_site);
              r[N++] = LogData(TWPDLData, "DEVREG",         DEVREGTW[EVs_site].getSafeString(), TWMinimumData, Units, EVs_site);
              r[N++] = LogData(TWPDLData, "DEVSUCCESS",     DEVSUCCESS[EVs_site].getSafeString(), TWMinimumData, Units, EVs_site);
              if (Technology == 0) 
                  r[N++] = LogData(TWPDLData, "DEVTESTCODE",    DEVTESTCODE[EVs_site].getSafeString(), TWMinimumData, Units, EVs_site);
              if (Technology != 0) {
                  r[N++] = LogData(TWPDLData, "DEVFABBE",       DEVFABBE[EVs_site].getSafeString(), TWMinimumData, Units, EVs_site);
                  r[N++] = LogData(TWPDLData, "DEVRESERVED2",   DEVRESERVED2TW[EVs_site].getSafeString(), TWMinimumData, Units, EVs_site);
                  r[N++] = LogData(TWPDLData, "DEVRESERVED3",   DEVRESERVED3TW[EVs_site].getSafeString(), TWMinimumData, Units, EVs_site);
              }
              if (Technology == 1) 
                  r[N++] = LogData(TWPDLData, "DEVRESERVED4",   DEVRESERVED4TW[EVs_site].getSafeString(), TWMinimumData, Units, EVs_site);

            } // end if (DEVSUCCESS[EVs_site] == "1")
            else {  // if (DEVSUCCESS[EVs_site] == "0") 

              r[N++] = LogData(TWPDLData, "DEVREG",         DEVREGTW[EVs_site].getSafeString(), TWMinimumData, Units, EVs_site);
              r[N++] = LogData(TWPDLData, "DEVSUCCESS",     DEVSUCCESS[EVs_site].getSafeString(), TWMinimumData, Units, EVs_site);    

            } // end else (DEVSUCCESS[EVs_site] == "0")
          } // end else !(PartialDieID) 
       } // end if
     } // end if 

   } // end EVs_site loop

 } // end if (TWDatalog)

 //----- Successful completion:
 EVm_MF_conclusion();
 return(MF_result);

} // end TIFFReadDieID::Execute */

//------------------------------------------------------------------------------
void TIFFReadDieID::StartUp( void )
{ } // TIFFReadDieID::StartUp */

//------------------------------------------------------------------------------
boolean TIFFReadDieID::ParamCheck( void ) {

 //This ParamCheck can be entered three different ways.  It is called automatically when
 //The program loads, and when the user changes an argument.  At these times, 
 //FF_RunTimeParamChk is zero.  We can call it ourselves during run-time, with 
 //FF_RunTimeParamChk set high.  Since RunTimeParamCheck is called each time 
 //the method is executed, use it sparingly for things that the user can change outside of
 //the arguments to this method. 

   //First let's check Threads Array.  Make sure we can read the values.
   //check existence of threads at run-time, when there is an active pattern sequence. 
   if ((DieIDThrd == TR_NO_INT) && (Threads == TR_NO_INT)) { 
        EVm_error("TIFFReadDieID::ERROR - Couldn't read data from DieIDThrd or Threads argument.  Make sure you enter an valid thread.\n", __FILE__, __LINE__);
        return (FALSE);  
   }

   if  (DieIDThrd != TR_NO_INT) {
        if ((DieIDThrd > 8192) || (DieIDThrd < 0)) {
          EVm_error("TIFFReadDieID::ERROR - Invalid Threads Argument.\n Please enter a valid DieIDThrd index in your pattern sequence.\n", __FILE__, __LINE__);
          return (FALSE);  
        }   
   }

   if  (Threads != TR_NO_INT) {
        if ((Threads > 8192) || (Threads < 0)) {
          EVm_error("TIFFReadDieID::ERROR - Invalid Threads Argument.\n Please enter a valid Threads index in your pattern sequence.\n", __FILE__, __LINE__);
          return (FALSE);  
        }   
   }

   if ((VddVoltages == TR_NO_FLOAT) && ( Technology == TR_NO_INT )) {
        EVm_error("TIFFReadDieID::ERROR - Need to define Technology or enter the VddVoltages real value.\n", __FILE__, __LINE__);
        return (FALSE);     
   }    

   //Check BlockNum Number
   if ((BlockNum == TR_NO_INT) || (BlockNum < 0) || (BlockNum > MAXBLOCKNUM )) {
        sprintf(TIFFReadDieIDErrStr, "TIFFReadDieID::ERROR - Invalid controller num Argument -> %d.\n"
             "Should be from %d - %d\n",BlockNum, 0, MAXBLOCKNUM );
        EVm_error(TIFFReadDieIDErrStr, __FILE__, __LINE__);
        return (FALSE);     
   }

   //Check for valid Row Num 
   if (Technology == 8) {
     if ((!((StartRowNum == 1) || (StartRowNum == 3) || (StartRowNum == 5)))) {
        sprintf(TIFFReadDieIDErrStr, "TIFFReadDieID::ERROR - %d is an invalid StartRowNum !!!\n"
                "A valid StartRowNum for C014_SR70 controller is 1,3 or 5.\n", StartRowNum);
        EVm_error(TIFFReadDieIDErrStr, __FILE__, __LINE__);
        return (FALSE);  
     }
   }
   else { // (Technology != 8)   
     if ((!((StartRowNum == 1) || (StartRowNum == 3) 
         || (StartRowNum == 5) || (StartRowNum == 9)))) {
        sprintf(TIFFReadDieIDErrStr, "TIFFReadDieID::ERROR - %d is an invalid StartRowNum !!!\n"
                "A valid StartRowNum for Non-C014_SR70 controller is 1,3,5 or 9.\n", StartRowNum);
        EVm_error(TIFFReadDieIDErrStr, __FILE__, __LINE__);
        return(FALSE);  
     }
   } // end else

   //Check number of pins.  Support multiple pins for Vdd
   if (VddPin.NumPins() < 1) {
        EVm_error("TIFFReadDieID::ERROR - Need to specify at least one pin each \n"
          "for VddPin argument.\n", __FILE__, __LINE__);
        return (FALSE);     
   }   
   //Check number of pins.  Support only one Inpin / Outpin.
   if ((InPin.NumPins() != 1) || (OutPin.NumPins() != 1)) {
        EVm_error("TIFFReadDieID::ERROR - Need to specify at only one pin \n"
          "for InPin/OutPin argument.\n", __FILE__, __LINE__);
        return (FALSE);     
   }   

   return ((boolean)TRUE);

} // TIFFReadDieID::ParamCheck */

//------------------------------------------------------------------------------
void TIFFReadDieID::Reset( void )
{ } // TIFFReadDieID::Reset */

//------------------------------------------------------------------------------
const char* TIFFReadDieID::CompileDate( void ) 
{
   return( __DATE__ " " __TIME__ );
} // TIFFReadDieID::CompileDate */







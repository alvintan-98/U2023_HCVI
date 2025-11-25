/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIReadDieIDTW.cxx                
        VERSION NO.     : 1.47
        FILE CREATED    : 11/29/12 14:31:35
        PREVIOUS DELTA  : 03/20/12 10:19:49
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIReadDieIDTW.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/
             
/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIReadDieIDTW.cxx                ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     04/23/04    First release of TIReadDieIDTW       ***/
/***  hho   1.2     04/29/04    Updated Testware send using          ***/
/***                            TWPDLDataLogC035DieID instead of     ***/
/***                            TWPDLDataLogVariable/Text.           ***/
/***                            Added -1 to the argument             ***/
/***                            StartCyc_SecondWordThrd in the       ***/ 
/***                            EVe_ResponseDataReceive call.        ***/
/***  hho   1.3     04/30/04    Updated the FabCode Xref;            ***/
/***                            Assign DEVDESREV to NULL for C05 tech***/
/***  hho   1.4     05/10/04    Change C035 Fab Xref to add TIFabSite***/
/***                            dependency.                          ***/
/***  hho   1.5     05/11/04    Add TW Send for C05 Technology.      ***/
/***  hho   1.6     09/06/04    Add C027 Tech using JTAG pattern.    ***/
/***  hho   1.7     09/08/04    Correct C027 TWDatalogging condition.***/
/***  hho   1.8     10/04/04    Use LogData function in TWDatalog    ***/
/***                            section to send multi-site DieID data***/
/***                            to testware.                         ***/ 
/***  hho   1.9     10/04/04    Turn off SIMULATION mode.            ***/
/***  hho   1.10    01/28/05    Initialize the int variable assigned ***/
/***                            to the GetFloatValue to prevent      ***/
/***                            crashes when Data is empty.          ***/
/***  hho   1.11    02/01/05    Correct Checksum GetFloatValue counter**/
/***  hho   1.12    03/09/05    Add FS_SMIC8A FabSite to the C027    ***/
/***                            Technology with Fabcode "A' & Fab    ***/
/***                            value is binary '101'.               ***/
/***  hho   1.13    04/01/05    Add FS_SMIC12E FabSite to the C027   ***/
/***                            Technology with Fabcode "E' & Fab    ***/
/***                            value is binary '010'.               ***/
/***  hho   1.14    04/21/05    Add Fabsites FS_TSMC14 to the C027   ***/
/***                            Technology with Fabcode "P' & Fab    ***/
/***                            value is binary '1000'.              ***/
/***  hho   1.15    06/15/05    Change DEVSUCCESS value in simulation***/
/***                            to '1' to allow test to pass at sim. ***/
/***  hho   1.16    09/21/05    This version is supported by         ***/
/***                            R12.2.x OS and later only.           ***/
/***                            Remove the include of                ***/
/***                            TWPDLGlobals.hxx & TWPDLexterns.cxx. ***/
/***                            Add the include of TWPDLexterns.hxx &***/
/***                            & EVe_CaptureFails.hxx.              ***/
/***                            Remove the declaration of            ***/
/***                            EVe_UpdateVectors function.          ***/
/***                            Add capture_all_cycles call for      ***/
/***                            VX4 & EX support.                    ***/
/***                            Use EVeResponseDataReceive call only ***/
/***                            on VX250 and VX500 testers.          ***/
/***  dvo   1.17    09/27/05    Include TWPDLGlobals.hxx             ***/
/***  hho   1.18    01/18/06    Add TW send of DEVREG & DEVSUCCESS   ***/
/***                            when DEVSUCCESS = 0.                 ***/
/***  dvo   1.19    01/19/06    Update for Linux                     ***/
/***  hho   1.20    07/13/06    Update the Checksum check algorithm. ***/
/***  hho   1.21    10/04/06    Add C021 DieID support               ***/
/***                            Add FS_CSM7 FabCode                  ***/
/***                            Prefix DEVRESERVED(1,2,3,4), DEVCB & ***/
/***                            DEVREG with '0b'.                    ***/
/***                            Update method to use concatSprintf   ***/
/***                            and Switch func.                     ***/
/***  hho   1.22    10/16/06    Add seperate FabCode calculation for ***/
/***                            all technologies of UPP devices.     ***/
/***  hho   1.23    10/27/06    Change the initialization for DEVCB, ***/
/***                            DEVREG, DEVRESERVED(1,2,3,4) from    ***/
/***                            "0b" to "-1".                        ***/
/***                            Add testware variables DEVCBTW,      ***/
/***                            DEVREGTW & DEVRESERVED(1,2,3,4)TW.   ***/
/***                            Prefix testware variables w/ "0b".   ***/
/***  hho   1.24    11/01/06    Move DEVRESERVED2,3,4 initialization ***/
/***                            inside the if condition.             ***/
/***  hho   1.25    12/07/06    Add UPP technology to 64 Maxbit &    ***/
/***                            64-bit HammingCode calculation.      ***/
/***                            Change Bit55 as MSB for UPP tech's   ***/
/***                            Fabcode calculation.                 ***/
/***  hho   1.26    01/05/07    Remove LBE-defined bits 64-95 &      ***/
/***                            Make_defined bits 102-112 from C021  ***/
/***                            Checksum calculation.                ***/
/***                            Create a seperate Checksum calc. for ***/
/***                            C021 Technology.                     ***/
/***  hho   1.27    01/12/07    Update C021 cksum calculation to     ***/
/***                            exclude LBE or Make defined bits.    ***/
/***                            Add C021_LBEBITS cksum calculation   ***/
/***                            with LBE defined bits.               ***/
/***                            Add C021_MAKEBITS cksum calculation  ***/
/***                            with Make defined bits.              ***/
/***                            Change UPP enum from Tech 5 to 7.    ***/
/***  hho   1.28    01/19/07    Change UPP enum from Tech 7 to 8.    ***/
/***                            If C021_ALLBITS enum is selected,    ***/
/***                            Cksum calc. includes LBE_defined &   ***/
/***                            Make defined bits.                   ***/
/***  hho   1.29    02/08/07    Add execute_pattern prior to data    ***/
/***                            capture to make sure pattern is      ***/
/***                            loaded into pattern memory.          ***/
/***  hho   1.30    02/20/07    Add #include TIFuseFarmSupport.hxx   ***/
/***                            Remove unused #define DEBUG & BUFSIZE***/
/***                            Use BIGBUFSIZE from TIFuseFarmSupport***/
/***                            Remove local FlipString func. & use  ***/
/***                            FlipString func. from TIFuseFarmSupport*/
/***                            Remove extern func. calls of:        ***/
/***                               EVe_ResponseDataReceive           ***/
/***                               EVe_GetLabelInfo                  ***/
/***                            Add initial pattern execution to     ***/
/***                            parallel patterns test.              ***/
/***  hho   1.31    03/01/07    Remove EVe_ResponseDataReceive func. ***/
/***                            call & use capture_all_cycles etic   ***/
/***                            for all tester types.                ***/
/***                            This version supports R14 OS & later.***/        
/***  hho   1.32    03/16/07    Add the check for 7 digit LotID.     ***/
/***                            Pad 0's when LotID < 7 digits.       ***/
/***                            Print error msg when LotID > 7 digits.**/
/***  hho   1.33    09/14/07    Add the printout of LotID # & DieID  ***/
/***                            Register when LotID > 7 digits.      ***/
/***                            Remove simulation code.              ***/
/***  hho   1.34    10/12/07    Add CheckSumInc argument.            ***/
/***                            Use CheckSumInc & Technology enums to***/
/***                            determine if MAKE and/or LBE bits    ***/
/***                            will be included in checksum calc.   ***/
/***  hho   1.35    11/08/07    Use EVe_ResponseDataReceive          ***/
/***                            custom etic to capture DieID data    ***/
/***                            from response log for all tester     ***/
/***                            types except VX6 or EX tester.       ***/
/***  hho   1.36    02/29/08    Modified to use custom etic          ***/
/***                            Eve_ResponseDataReceive to capture   ***/
/***                            DieID data on VX500. All other tester***/
/***                            types use enVision etic              ***/
/***                            capture_all_cycles.                  ***/
/***  hho   1.37    05/02/08    Correct the defined Start values for ***/
/***                            Reserved2,3,4 bits.                  ***/
/***  hho   1.38    05/05/08    Update DieID calculation & printout. ***/
/***  hho   1.39    05/06/08    Update for safe string handling.     ***/
/***  dvo   1.40    09/04/08    Changes for R15.2.0 compatibility    ***/
/***  hho   1.41    09/08/08    Add CalcCheckSum output argument and ***/
/***                            print this result on the dataviewer. ***/
/***  hho   1.42    09/19/08    To properly handle the single pin    ***/
/***                            pingroup in R15.2 OS, change         ***/
/***                            serial_scan = OutPin.IsPin() to      ***/
/***                            serial_scan = (OutPin.NumPins() == 1)***/
/***  hho   1.43    09/04/09    Add TIFabsite FS_SAMSUNG1.           ***/
/***  hho   1.44    02/09/10    Remove the use of custom etic        ***/
/***                            Eve_ResponseDataReceive to capture   ***/
/***                            DieID data on VX500.                 ***/
/***                            All tester types will use enVision   ***/
/***                            etic capture_all_cycles.             ***/
/***  hho   1.45    04/21/10    Add TW send of DEVX, DEVY, DEVWAF,   ***/
/***                            DEVFAB, DEVLOT, DEVWAFID for C05 tech***/
/***  hho   1.46    04/22/10    Add TW send of DEVSUCCESS for C05 tech**/
/***  rhq   1.47    03/13/12    add StartCyc_Parallel to assign last  **/
/***                            cycle in parallel mode.               **/
/***********************************************************************/


//******************************************************************************
// *
// * Author : Hong Ho, 04-23-04 
// * Purpose: TI standard method to read DieID using JTAG pattern.  This method returns 
// *          DieID parameters in the types required by Testware. 
// *
// * This routine is supported by enVision R14.x.x OS and later
// * Module : TIReadDieIDTW.cxx
// * Purpose: Microflow method for reading C05/C035/C027/C021 DieID
// * TESTER MODEL: LTX FUSION VX250 / VX3 / VX4 / EX
// *          
// * History:
// *   04-23-04   -HH-   First release of TIReadDieIDTW.
// *                     Uses the tester independent stand alone function, 
// *                     TIFuseFarmSupport.
// *   04-29-04   -HH-   Updated Testware send using TWPDLDataLogC035DieID instead of
// *                     TWPDLDataLogVariable/Text. 
// *                     Added -1 to the argument StartCyc_SecondWordThrd in the 
// *                     EVe_ResponseDataReceive call.
// *   04-30-04   -HH-   Updated the FabCode Xref; Assign DEVDESREV to NULL for C05 tech.
// *   05-10-04   -HH-   Change C035 Fab Xref to add TIFabSite dependency.
// *   05-11-04   -HH-   Add TW Send for C05 Technology.
// *   09-06-04   -HH-   Add C027 Tech using JTAG pattern.
// *   09-08-04   -HH-   Correct C027 TWDatalogging condition.
// *   10-04-04   -HH-   Use LogData function in TWDatalog section to send multi-site DieID data
// *                     to testware.  The test method will only send DieID data from site(s) 
// *                     with DEVSUCCESS = 1 (PASS DieID test) to testware database.
// *   10-04-04   -HH-   Use LogData function in TWDatalog section to send multi-site DieID data
// *                     Turn off SIMULATION mode.
// *   01-28-05   -HH-   Initialize the int variable assigned to the GetFloatValue to prevent 
// *                     crashes when Data is empty.
// *   02-01-05   -HH-   Correct Checksum GetFloatValue counter.
// *   03-09-05   -HH-   Add FS_SMIC8A FabSite to the C027 Technology with Fabcode 'A' & 
// *                     Fab value is '101'.
// *   04-01-05   -HH-   Add FS_SMIC12E FabSite to the C027 Technology with Fabcode 'E' & 
// *                     Fab value is '010'.
// *   04-21-05   -HH-   Add FS_TSMC14 FabSite to the C027 Technology with Fabcode 'P' & 
// *                     Fab value is '1000'.
// *   05-15-05   -HH-   Change DEVSUCCESS in simulation to '1' to allow test to pass at sim.
// *   09-21-05   -HH-   This version is supported by R12.2.x OS and later only.
// *                     Remove the include of TWPDLGlobals.hxx & TWPDLexterns.cxx. 
// *                     Add the include of TWPDLexterns.hxx & EVe_CaptureFails.hxx. 
// *                     Remove the declaration of EVe_UpdateVectors function.
// *                     Add capture_all_cycles call for VX4 & EX support.                 
// *                     Use EVeResponseDataReceive call only on VX250 and VX500 testers.
// *   01-18-06   -HH-   Add TW send of DEVREG & DEVSUCCESS when DEVSUCCESS = 0.
// *   07-13-06   -HH-   Update the Checksum check algorithm.
// *   10-04-06   -HH-   Add C021 DieID support    
// *                     Add FS_CSM7 FabCode.  
// *                     Prefix DEVRESERVED(1,2,3,4), DEVCB & DEVREG with '0b'    
// *                     Update method to use concatSprintf and Switch func.  
// *   10-16-06   -HH-   Add seperate FabCode calculation for all technologies of UPP devices.    
// *   10-27-06   -HH-   Change the initialization for DEVCB, DEVREG, DEVRESERVED(1,2,3,4) 
// *                     from "0b" to "-1".
// *                     Add testware variables DEVCBTW, DEVREGTW & DEVRESERVED(1,2,3,4)TW.
// *                     Prefix testware variables w/ "0b".
// *   11-01-06   -HH-   Move DEVRESERVED2,3,4 initialization inside the if condition.
// *   12-07-06   -HH-   Add UPP technology to 64 Maxbit & 64-bit HammingCode calculation.
// *                     Change Bit55 as MSB for UPP tech's Fabcode calculation.
// *   01-05-07   -HH-   Remove LBE-defined bits 64-95 & Make_defined 
// *                     bits 102-112 from C021 Checksum calculation.
// *                     Create a seperate Checksum calc. for C021 Technology.
// *   01-12-07   -HH-   Update C021 cksum calculation to exclude LBE or Make defined bits.
// *                     Add C021_LBEBITS cksum calculation with LBE defined bits.
// *                     Add C021_MAKEBITS cksum calculation with Make defined bits.
// *                     Change UPP enum from Tech 5 to 7.
// *   01-19-07   -HH-   Change UPP enum from Tech 7 to 8.
// *                     If C021_ALLBITS enum is selected, Cksum calc. includes LBE_defined &
// *                     Make defined bits.
// *   02-08-07   -HH-   Add execute_pattern prior to data capture to make sure pattern is
// *                     loaded into pattern memory.
// *   02-20-07   -HH-   Add #include TIFuseFarmSupport.hxx
// *                     Remove unused #define DEBUG & BUFSIZE, use BIGBUFSIZE from TIFuseFarmSupport
// *                     Remove local FlipString func. & use FlipString func. from TIFuseFarmSupport
// *                     Remove extern func. calls of: EVe_ResponseDataReceive & EVe_GetLabelInfo            
// *                     Add initial pattern execution to parallel patterns test.
// *   03-01-07   -HH-   Remove EVe_ResponseDataReceive func. call & use capture_all_cycles etic.
// *                     This version supports R14 OS & later.
// *   03-16-07   -HH-   Add the check for 7 digit LotID.
// *                     Pad 0's when LotID < 7 digits.
// *                     Print error msg when LotID > 7 digits.
// *   09-14-07   -HH-   Add the printout of LotID # & DieID Register when LotID > 7 digits. 
// *                     Remove simulation code.
// *   10-12-07   -HH-   Add CheckSumInc argument.            
// *                     Use CheckSumInc & Technology enums to determine if     
// *                     MAKE and/or LBE bits will be included in checksum calc.   
// *   11-08-07   -HH-   Use EVe_ResponseDataReceive custom etic to capture DieID data
// *                     from response log for all tester types except VX6 or EX tester.
// *   02-29-08   -HH-   Modified to use custom etic Eve_ResponseDataReceive to capture
// *                     DieID data on VX500. All other tester types use enVision etic
// *                     capture_all_cycles.
// *   05-02-08   -HH-   Correct the defined Start values for Reserved2,3,4 bits.
// *   05-05-08   -HH-   Update DieID calculation & printout.
// *   05-06-08   -HH-   Update for safe string handling.
// *   09-08-08   -HH-   Add CalcCheckSum output argument and print this result
// *                     on the dataviewer.
// *   09-19-08   -HH-   To properly handle the single pin pingroup in R15.2 OS, change
// *                     serial_scan = OutPin.IsPin() to serial_scan = (OutPin.NumPins() == 1).
// *   09-04-09   -HH-   Add TIFabsite FS_SAMSUNG1.
// *   02-09-10   -HH-   Remove the use of custom etic Eve_ResponseDataReceive to
// *                     capture DieID data on VX500.  All tester types will use enVision
// *                     etic capture_all_cycles.
// *   04-21-10   -HH-   Add TW send of DEVX, DEVY, DEVWAF, DEVFAB, DEVLOT, DEVWAFID  
// *                     for C05 technology.
// *   04-22-10   -HH-   Add TW send of DEVSUCCESS for C05 technology.  
// *
// *   03-13-12   -RQ-   add StartCyc_Parallel to assign last cycle in parallel mode.
// *
//******************************************************************************

#include "TIReadDieIDTW.hxx"
#include "TIReadDieIDTW.mid"
#include "TIFuseFarmSupport.hxx"
#include "TITypes.hxx"
#include "TWPDLGlobals.hxx"
#include "TWPDLexterns.hxx"
#include <etic/EVe_CaptureFails.hxx>


//################################################################# Execute
//#                                                                       #
//#  This is the actual main MicroFlowMethod function.                    #
//#                                                                       #
//#########################################################################
  
ev_multi_int32 TIReadDieIDTW::Execute(void) {
    
//############## Run common initialization routine:
    if (!EVt_MF_initialization((evm_BaseMFMethod*)this, TM_FUNCTIONAL, "TIReadDieIDTW"))
	return(PARAM_FAIL);

    //Determine Running mode of this microflow.. Needed for ParamCheck
	boolean serial_scan = (boolean) (OutPin.NumPins() == 1);

    if (EVt_PARAM_CHECK_ON) {

	  if (EVt_NUMBER_OF_PATTERN_STOPS == 0) {
	    EVm_error("Pattern Sequence entry object is not specified.\n\tIt is required to perform this test.", __FILE__, __LINE__);
	    return(PARAM_FAIL);
	  }
  
	  //----- Check pattern indexes://Parameter check needs to be done after MF initialization 
      if ( EVm_invalid_pattern_index(FirstWordThrd, TRUE,__FILE__,__LINE__)
	     || !serial_scan && EVm_invalid_pattern_index(StartCyc_SecondWordThrd, TRUE,__FILE__,__LINE__)
	     || !serial_scan && EVm_invalid_pattern_index(ThirdWordThrd, TRUE,__FILE__,__LINE__)
	     || !serial_scan &&  EVm_invalid_pattern_index(FourthWordThrd, TRUE,__FILE__,__LINE__))
	     return(PARAM_FAIL); 

	  //----- Check additional errors, if enabled:
	  if (serial_scan && (StartCyc_SecondWordThrd == TR_NO_INT )) {
         EVm_error("Starting cycle is not specified.\n\tIt is required to perform this test.", __FILE__, __LINE__);
	     return(PARAM_FAIL); 
	  }

	  //----- Check additional errors, if enabled:
	  if (!serial_scan && (StartCyc_Parallel == TR_NO_INT )) {
         EVm_error("Starting cycle is not specified.\n\tPlease specify start cycle in StartCyc_Parallel.", __FILE__, __LINE__);
	     return(PARAM_FAIL); 
	  }

	  //----- Check limit pairs:
	  if (!(OutPin.Valid())) {
	    EVm_error("No OutPin specified.  They are required.", __FILE__, __LINE__);
	    return(PARAM_FAIL);
	  }

    }  //end run-time param-check
    

//############## Start the actual execution...
    int Maxbit;
    
    if ((Technology == 0) || (Technology == 1) || (Technology == 10)) { Maxbit = 64; }
    else { Maxbit = 128; }

    ev_multi_evc_ArrayId  Die_Id_data;
    ev_multi_int32  MF_result = (ev_multi_int32)PASS;
    ev_SiteIterator EVs_ActiveIter(&EVs_ACTIVE_SITES); //Allocate an iterator
    ev_SiteInfo     present_sites = EVs_ACTIVE_SITES; //Cache Currently active sites
    ev_SiteNumber   EVs_site;

    (void)Die_Id_data.SetNumPoints(Maxbit);

    int word = 0;       
    int maxword = 4;
    int address;

    EV_Pgid MyOutPin(OutPin);
    int32 numexecs = 1;
    EVe_CaptureFails::CFailPacking pack = EVe_CaptureFails::ByPin;
    ev_ArrayId MyData;
    ev_multi_int32 nfails = 0;
    
    //----  Loop through the 3 locations and extract the data:
    while (word < maxword && EVt_CONNECTED_TO_TESTER) {
        switch (word) {
            case 0:address=FirstWordThrd;break;
            case 1:address=StartCyc_SecondWordThrd;break;
            case 2:address=ThirdWordThrd;break;
            case 3:address=FourthWordThrd;break;
        }

        //---- Read log memory for fails:
        if (serial_scan) {

         // Initial execution to load pattern into hardware memory.
         execute_patterns(FirstWordThrd, TRUE, "Step to failing vector", __FILE__, __LINE__);

         if (capture_all_cycles(MyOutPin, FirstWordThrd, numexecs, pack, 
                                StartCyc_SecondWordThrd, Maxbit, nfails, &MyData) < 0) {
            EVm_error("Call to capture_all_cycles etic failed.\n", __FILE__, __LINE__);
            return(FAIL);
         }

         for (EVs_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); EVs_site = EVs_ActiveIter.Next()) {

           int len = ( &MyData != NULL) ? MyData.GetNumPoints () : 0; 
           ev_ArrayInt *data = ( &MyData!= NULL) ? MyData.GetIntArray (EVs_site) : NULL;

           if (len = 0 || data == NULL) {
              EVm_error("Error with data array.\n", __FILE__, __LINE__);
              return(FAIL);
           }
         
           for (int32 Pin = 0 ; Pin <  OutPin.NumPins();  Pin++) {
             int32 NumWordsPerPin = (Maxbit+31)>>5;
             for (int32 Word = 0 ; Word < NumWordsPerPin ; Word++) {
               for (int32 bit_cntr = 0; (bit_cntr < 32) && (((Word<<5)+bit_cntr) < Maxbit ); bit_cntr++) {
                 if ((data[(Pin*NumWordsPerPin) + Word])  &  (0x80000000>>bit_cntr)) 
                       Die_Id_data.SetIntValue(1, bit_cntr+(Word*32), EVs_site);
                 else  Die_Id_data.SetIntValue(0, bit_cntr+(Word*32), EVs_site);
               } 
             }
           }

         } //for site

         // Only runs the pattern once. Breaks the while loop.
         break;  

       } else {  //if NOT serial_scan

         int32 startcyc = StartCyc_Parallel;  
         int32 numcyc  = 1;

         // Initial execution to load patterns into hardware memory.
         execute_patterns(FirstWordThrd, TRUE, "Step to failing vector", __FILE__, __LINE__);
         execute_patterns(StartCyc_SecondWordThrd, TRUE, "Step to failing vector", __FILE__, __LINE__);
         execute_patterns(ThirdWordThrd, TRUE, "Step to failing vector", __FILE__, __LINE__);
         execute_patterns(FourthWordThrd, TRUE, "Step to failing vector", __FILE__, __LINE__);

         if (capture_all_cycles(MyOutPin, address, numexecs, pack, 
                                 startcyc, numcyc, nfails, &MyData) < 0) {
            EVm_error("Call to capture_all_cycles etic failed.\n", __FILE__, __LINE__);
            return(FAIL);
         }

         for (EVs_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); EVs_site = EVs_ActiveIter.Next()) {
 
           //Parse through the Data Returned by capture_all_cycles
           int len = ( &MyData != NULL) ? MyData.GetNumPoints () : 0; 
           ev_ArrayInt *data = ( &MyData!= NULL) ? MyData.GetIntArray (EVs_site) : NULL;
           if (len = 0 || data == NULL) {
              EVm_error("Data array came back empty.\n", __FILE__, __LINE__);
              return(FAIL);
           }
 
           for (int32 Pin = 0 ; Pin <  OutPin.NumPins();  Pin++) {
             int32 NumWordsPerPin = (numcyc+31)>>5;
             for (int32 Word = 0 ; Word < NumWordsPerPin ; Word++) {
               for (int32 bit_cntr = 0; (bit_cntr < 32) && (((Word<<5)+bit_cntr) < numcyc ); bit_cntr++) {
                 if ((data[(Pin*NumWordsPerPin) + Word])  &  (0x80000000>>bit_cntr))
                       Die_Id_data.SetIntValue(1, Pin+word*(Maxbit/maxword), EVs_site);
     	         else  Die_Id_data.SetIntValue(0, Pin+word*(Maxbit/maxword), EVs_site);
               }
             }
           }

         } // for Site

         // runs the pattern four times. While loop continues. 
         word++;

       } //else NOT serial_scan
    } // End of while.

    ev_multi_str DEVRESERVEDTW;     
    ev_multi_str DEVRESERVED2TW;
    ev_multi_str DEVRESERVED3TW;
    ev_multi_str DEVRESERVED4TW;
    ev_multi_str DEVCBTW;
    ev_multi_str DEVREGTW;

    for (EVs_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); EVs_site = EVs_ActiveIter.Next()) {

      if (EVt_CONNECTED_TO_TESTER) {    


        /****************************************************************************************************
        *      C035 DieID Register Format:  Q63-Q0                                                           *
        *                                                                                                    * 
        *                         C05 DieID Spec                C035 DieID Spec               UPP            *
        *      Name               Q    # bits   Values         Q   # bits Values        Q   # bits Values    *
        *      -------------     ----- ----- ------------    ----- ----- ------------ ----- ----- ---------- *
        *      X-Coordinate        7:0     8 0-255            7:0     8  0-255         7:0     8  0-255      *
        *      Y-Coordinate       15:8     8 0-255           15:8     8  0-255        15:8     8  0-255      *
        *      Wafer Number       21:16    6 0-63            21:16    6  0-63         21:16    6  0-63       *
        *      Lot Number         45:22   24 0-16777215      45:22   24  0-16777215   45:22   24  0-16777215 *
        *      FabFE              48:46    3 0-7             48:46    3  0-7          55,48:46 4  0-15       *
        *      DesignRev         N/A:N/A   0                 52:49    4  0-15         52:49    4  0-15       *
        *      Test Code          52:51    2 0-3             53:53    1  0-1          53:53    1  0-1        *
        *      Mem_Repaired       55:53    3 0-7             54:54    1  0-1          54:54    1  0-1        *
        *      Reserved1          50:49    2 0-3             55:55    1  0-1           N/A                   *
        *      checksum           63:56    8 0-255           63:56    8  0-255        63:56    8  0-255      *
        *****************************************************************************************************/

        /**************************************************************************************************************************
        *      C027, C021 & C014 DieID Register Format:  Q127-Q0                                                                  *
        *                                                                                                                         *
        *                         C027 DieID Spec R1.21            C027 DieID Spec R1.33                C021 & C014               *
        *      Name               Q      # bits  Values             Q      # bits  Values           Q     # bits  Values          *
        *      -------------     -----    ----- ----------        -----    ----- ----------         ----- ------- ----------      *
        *      X-Coordinate      11:0        12 0-4095            11:0        12 0-4095            11:0        12 0-4095          *
        *      Y-Coordinate      23:12       12 0-4095            23:12       12 0-4095            23:12       12 0-4095          *
        *      Wafer Number      31:24        8 0-255             29:24        6 0-63              29:24        6 0-63            *
        *      Lot Number        55:32       24 0-16777215        55:32       24 0-16777215        55:32       24 0-16777215      *
        *      FabFE             59:56        4 0-15              59:56        4 0-15              60:56        5 0-31            *
        *      FabBE            N/A:N/A                           69:66        4 0-15              63:61        3 0-7             *
        *      DesignRev         63:60        4 0-15              64:60        5 0-31             100:96        5 0-31            *
        *      Test Code         64           1 0-1              N/A:N/A                          N/A:N/A                         *
        *      Mem_Repaired      65           1 0-1               65           1 0-1                101         1 0-1             *
        *      Reserved1        112:66       47 0-1073741823      31:30        2 0-3               31:30        2 0-3             *
        *      Reserved2        N/A:N/A                          112:72       41 0-2199023255552   95:64       32 0-4294967295    *
        *      Reserved3        N/A:N/A                           70           1 0-1              112:102      11 0-2047          *
        *      Reserved4        N/A:N/A                           71           1 0-1              N/A:N/A                         *
        *      Checksum         126:113      14 0-16383          126:113      14 0-16383          126:113      14 0-16383         *
        *      Not Used         127:127       1 0-1              127:127       1 0-1              127:127       1 0-1             *
        **************************************************************************************************************************/

         // DieID Definition per C05 DieID Definition (Technology = 0)
         int CHECKSUMWIDTH =   8;
         int XEnd          =   7;  int XStart        =   0;
         int YEnd          =  15;  int YStart        =   8;
         int WAFEREnd      =  21;  int WAFERStart    =  16;
         int LOTEnd        =  45;  int LOTStart      =  22;
         int FABFEEnd      =  48;  int FABFEStart    =  46;
         int FABBEEnd      =  -1;  int FABBEStart    =  -1;
         int DESREVEnd     =  -1;  int DESREVStart   =  -1;
         int TSTCODEEnd    =  52;  int TSTCODEStart  =  51;
         int MEMRPEnd      =  55;  int MEMRPStart    =  53;
         int RESERV1End    =  50;  int RESERV1Start  =  49;
         int RESERV2End    =  -1;  int RESERV2Start  =  -1;
         int RESERV3End    =  -1;  int RESERV3Start  =  -1;
         int RESERV4End    =  -1;  int RESERV4Start  =  -1;
         int CKSUMEnd      =  63;  int CKSUMStart    =  56;
         int UNUSEDEnd     =  -1;  int UNUSEDStart   =  -1;
 
         // DieID Definition per C035 DieID Definition (Technology = 1) & all Technologies for UPP devices
         if ((Technology == 1) || (Technology == 10)) {
            DESREVEnd     =  52;  DESREVStart   =  49;
            TSTCODEEnd    =  53;  TSTCODEStart  =  53;
            MEMRPEnd      =  54;  MEMRPStart    =  54;
            RESERV1End    =  55;  RESERV1Start  =  55;
         }

         // DieID Definition per C027 DieID Definition Rev. 1.21 (Technology = 2)
         if (Technology == 2) {
            CHECKSUMWIDTH =  14;
            XEnd          =  11;  XStart        =   0;
            YEnd          =  23;  YStart        =  12;
            WAFEREnd      =  31;  WAFERStart    =  24;
            LOTEnd        =  55;  LOTStart      =  32;
            FABFEEnd      =  59;  FABFEStart    =  56;
            DESREVEnd     =  63;  DESREVStart   =  60;
            TSTCODEEnd    =  64;  TSTCODEStart  =  64;
            MEMRPEnd      =  65;  MEMRPStart    =  65;
            RESERV1End    = 112;  RESERV1Start  =  66;
            CKSUMEnd      = 126;  CKSUMStart    = 113;
            UNUSEDEnd     = 127;  UNUSEDStart   = 127;
         }

         // DieID Definition per C027 DieID Definition Rev. 1.33 (Technology = 3)
         if (Technology == 3) {
            CHECKSUMWIDTH =  14;
            XEnd          =  11;  XStart        =   0;
            YEnd          =  23;  YStart        =  12;
            WAFEREnd      =  29;  WAFERStart    =  24;
            LOTEnd        =  55;  LOTStart      =  32;
            FABFEEnd      =  59;  FABFEStart    =  56;
            FABBEEnd      =  69;  FABBEStart    =  66;
            DESREVEnd     =  64;  DESREVStart   =  60;
            TSTCODEEnd    =  -1;  TSTCODEStart  =  -1;
            MEMRPEnd      =  65;  MEMRPStart    =  65;
            RESERV1End    =  31;  RESERV1Start  =  30;
            RESERV2End    = 112;  RESERV2Start  =  72;
            RESERV3End    =  70;  RESERV3Start  =  70;
            RESERV4End    =  71;  RESERV4Start  =  71;
            CKSUMEnd      = 126;  CKSUMStart    = 113;
            UNUSEDEnd     = 127;  UNUSEDStart   = 127;
         }
      
         // DieID Definition for C021 & C014 (Technology = 4,5,6,7,8,9)
         if ((Technology >= 4) && (Technology <= 9)) {
            CHECKSUMWIDTH =  14;
            XEnd          =  11;  XStart        =   0;
            YEnd          =  23;  YStart        =  12;
            WAFEREnd      =  29;  WAFERStart    =  24;
            LOTEnd        =  55;  LOTStart      =  32;
            FABFEEnd      =  60;  FABFEStart    =  56;
            FABBEEnd      =  63;  FABBEStart    =  61;
            DESREVEnd     = 100;  DESREVStart   =  96;
            TSTCODEEnd    =  -1;  TSTCODEStart  =  -1;
            MEMRPEnd      = 101;  MEMRPStart    = 101;
            RESERV1End    =  31;  RESERV1Start  =  30;
            RESERV2End    =  95;  RESERV2Start  =  64;
            RESERV3End    = 112;  RESERV3Start  = 102;
            CKSUMEnd      = 126;  CKSUMStart    = 113;
            UNUSEDEnd     = 127;  UNUSEDStart   = 127;
         }
 
 
         if (UsrDieIDOrder.IsValid()) {
            int temp_Die_Id_data1 = 0;
            ev_multi_evc_ArrayId  Mod_Die_Id_data;
            (void) Mod_Die_Id_data.SetNumPoints(Maxbit); 
            
            int i;
            for (i = 0; i < Maxbit; i++) {
                temp_Die_Id_data1 = (int) Die_Id_data.GetFloatValue((int)UsrDieIDOrder.GetDisplayValue(i,EVs_site),EVs_site);
                Mod_Die_Id_data.SetIntValue(temp_Die_Id_data1,i,EVs_site);
            }
            Die_Id_data = Mod_Die_Id_data;
         }
         else {
            if (BitOrder == 1) { //* If BitOrder is MSB else BitOrder is default to LSB. LSB bitOrder is 0. MSB bitOrder is 1. 
               int bit = 0;
               for (int swapbit = (Maxbit-1); swapbit >= (Maxbit/2); swapbit--, bit++) { 
                   int temp_Die_Id_data = (int) Die_Id_data.GetFloatValue(swapbit, EVs_site);
                   int temp_Die_Id_data2 = (int) Die_Id_data.GetFloatValue(bit, EVs_site);
                   Die_Id_data.SetIntValue(temp_Die_Id_data, bit, EVs_site); 
                   Die_Id_data.SetIntValue(temp_Die_Id_data2, swapbit, EVs_site); 
               }
            }    
         }
         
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
         CalcCheckSum[EVs_site] = "-1";

         DEVRESERVEDTW[EVs_site] = "0b";     
         DEVRESERVED2TW[EVs_site] = "0b";
         DEVRESERVED3TW[EVs_site] = "0b";
         DEVRESERVED4TW[EVs_site] = "0b";
         DEVCBTW[EVs_site] = "0b";
         DEVREGTW[EVs_site] = "0b";


         //********************* Get DieID Register  ******************//
         char dieidbit[10]  = "";
         char dieidreg[150] = "";
         int  bit = 0;
          
         for (int i = 0; i < Maxbit; i++) {
            bit = (int)Die_Id_data.GetFloatValue(i, EVs_site);
            sprintf(dieidbit,"%d",bit);
            strcat(dieidreg,dieidbit);
            sprintf(dieidbit,"");
         }
         FlipString(dieidreg);
         DEVREG[EVs_site].sprintf("%s", dieidreg);  
         DEVREGTW[EVs_site].concatSprintf("%s", dieidreg);  

         //********************* Get x Coordinate *********************//
         DEVX[EVs_site] = 0;

         for (int xbit_cntr = XEnd; xbit_cntr >= XStart; xbit_cntr--) {
            DEVX[EVs_site] = (int)(DEVX[EVs_site]*2 + Die_Id_data.GetFloatValue(xbit_cntr, EVs_site));
         }
		
         //********************* Get y Coordinate *********************//
         DEVY[EVs_site] = 0;

         for (int ybit_cntr = YEnd; ybit_cntr >= YStart; ybit_cntr--) {
            DEVY[EVs_site] = (int)(DEVY[EVs_site]*2 + Die_Id_data.GetFloatValue(ybit_cntr, EVs_site));
         }
		
         //********************** Get Wafer Number *******************//
         DEVWAF[EVs_site] = 0;
         char DEVWAFstr[5] = "";
        
         for (int wbit_cntr = WAFEREnd; wbit_cntr >= WAFERStart; wbit_cntr--) {
            DEVWAF[EVs_site] = (int)(DEVWAF[EVs_site]*2 + Die_Id_data.GetFloatValue(wbit_cntr, EVs_site));
         }
         if (DEVWAF[EVs_site] < 10) { sprintf(DEVWAFstr, "0%d", DEVWAF[EVs_site]); } 
         else sprintf(DEVWAFstr, "%d", DEVWAF[EVs_site]);
		
         //********************* Get Lot Number *********************//
         unsigned32 intlot = 0;
         EV_String lotstr("");
         int maxlotdigit = 7;

         for (int lbit_cntr = LOTEnd; lbit_cntr >= LOTStart; lbit_cntr--) {
            intlot = intlot*2 + (int)Die_Id_data.GetFloatValue(lbit_cntr, EVs_site);
         }

         lotstr.sprintf("%ld", intlot);
         if (lotstr.length() > maxlotdigit) {
             printf("\nTIReadDieIDTW::ERROR - Site %d: Lot ID %d contains "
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
		
         //*********************** Get Fab Code ********************//
         int intfabfe = 0;
         int fbit_cntr = 0;     
         
         if (Technology == 10)  // all technologies for UPP devices
            intfabfe = intfabfe*2 + (int)Die_Id_data.GetFloatValue(RESERV1End, EVs_site);
         
         for (fbit_cntr = FABFEEnd; fbit_cntr >= FABFEStart; fbit_cntr--) {
            intfabfe = intfabfe*2 + (int)Die_Id_data.GetFloatValue(fbit_cntr, EVs_site);
         }
         
         if (!UsrFabCode.isEmpty()) {
	        int usrfabnum = strlen(UsrFabCode);
	        for (int fabnum=0; fabnum < usrfabnum; fabnum++) {
               if (intfabfe == fabnum)     DEVFAB[EVs_site].sprintf("%c-",UsrFabCode[fabnum]);   
	        }  
         } // end if UsrFabCode is not empty for DEVFAB
         else {
            switch (Technology) {
              case 0:    // C05 Technology
                 switch (intfabfe) {
                   case  1 :       DEVFAB[EVs_site] = "AK"; break;    /* ANAMSC     AFB1 Anam Fab         */
                   case  3 :       DEVFAB[EVs_site] = "D-"; break;    /* KFAB       KFAB       (200mm)    */
                   case  4 :       DEVFAB[EVs_site] = "E-"; break;    /* DM4FAB     DMOS4                 */
                   case  5 :       DEVFAB[EVs_site] = "C-"; break;    /* DM5FAB     DMOS5                 */
                   case  6 :       DEVFAB[EVs_site] = "4-"; break;    /* DM6FAB     DMOS6      (300mm)    */
                   case  7 :       DEVFAB[EVs_site] = "H-"; break;    /* MIHO6      MIHO6                 */
                   default :       DEVFAB[EVs_site] = "--"; break;    /* OPEN                             */
                 }
                 break;
              case 1:    // C035 Technology
                 switch (intfabfe) {
                   case  0 :       DEVFAB[EVs_site] = "S-"; break;    /* FS_UMCI    UMCi       (300mm)    */
                   case  1 :       DEVFAB[EVs_site] = "K-"; break;    /* FS_UMC12A  UMCFAB12A  (300mm)    */
                   case  2 :       DEVFAB[EVs_site] = "G-"; break;    /* TSMC       TSMC Fab 6 (200mm)    */
                   case  3 :       DEVFAB[EVs_site] = "D-"; break;    /* KFAB       KFAB       (200mm)    */
                   case  4 : 
                   case  5 :  if (FabSite == DM4FAB)
                                   DEVFAB[EVs_site] = "E-";           /* DM4FAB     DMOS4                 */
                              else DEVFAB[EVs_site] = "C-";           /* DM5FAB     DMOS5                 */
                              break;
                   case  6 :       DEVFAB[EVs_site] = "4-"; break;    /* DM6FAB     DMOS6      (300mm)    */
                   case  7 :       DEVFAB[EVs_site] = "Q-"; break;    /* FS_UMC     UMCFAB8D   (200mm)    */
                   default :       DEVFAB[EVs_site] = "--"; break;    /* OPEN                             */
                 }
                 break;
              case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10:
              // C027 Rev 1.21, C027 Rev 1.33, C021 & C104 and all Technologies for UPP devices.
                 switch (intfabfe) {
                   case  0 :       DEVFAB[EVs_site] = "S-"; break;    /* FS_UMCI    UMCi       (300mm)    */
                   case  1 :       DEVFAB[EVs_site] = "K-"; break;    /* FS_UMC12A  UMCFAB12A  (300mm)    */
                   case  2 :       DEVFAB[EVs_site] = "E-"; break;    /* FS_SMIC12E SMIC       (300mm)    */
                   case  3 :       DEVFAB[EVs_site] = "D-"; break;    /* KFAB       KFAB       (200mm)    */
                   case  4 :       DEVFAB[EVs_site] = "N-"; break;    /* FS_TSMC12  TSMCFAB12  (300mm)    */
                   case  5 :       DEVFAB[EVs_site] = "A-"; break;    /* FS_SMIC8A  SMIC       (200mm)    */
                   case  6 :       DEVFAB[EVs_site] = "4-"; break;    /* DM6FAB     DMOS6      (300mm)    */
                   case  7 :       DEVFAB[EVs_site] = "Q-"; break;    /* FS_UMC     UMCFAB8D   (200mm)    */
                   case  8 :       DEVFAB[EVs_site] = "P-"; break;    /* FS_TSMC14  TSMCFAB14  (300mm)    */
                   case  9 :       DEVFAB[EVs_site] = "7-"; break;    /* FS_CSM7    CSM7  chartered Fab 7 */
                   case  10:       DEVFAB[EVs_site] = "N-"; break;    /* FS_SAMSUNG1 SAMSUNG              */
                   default :       DEVFAB[EVs_site] = "--"; break;    /* OPEN                             */  
                 }
            } // end switch Technology
         }  // end else UsrFabCode is empty for DEVFAB

         if ((Technology >= 3) && (Technology <= 10)) {
            // C027 Rev 1.33, C021 & C104 and all Technologies for UPP devices.
            int intfabbe = 0;
            for (fbit_cntr = FABBEEnd; fbit_cntr >= FABBEStart; fbit_cntr--) {
                 intfabbe = intfabbe*2 + (int)Die_Id_data.GetFloatValue(fbit_cntr, EVs_site);
            }
            switch (intfabbe) {
              case  1 :       DEVFABBE[EVs_site] = "K-"; break;  /* FS_UMC12A  UMCFAB12A  (300mm)    */
              case  2 :       DEVFABBE[EVs_site] = "E-"; break;  /* FS_SMIC12E SMIC       (300mm)    */
              case  3 :       DEVFABBE[EVs_site] = "D-"; break;  /* KFAB       KFAB       (200mm)    */
              case  4 :       DEVFABBE[EVs_site] = "N-"; break;  /* FS_TSMC12  TSMCFAB12  (300mm)    */
              case  5 :       DEVFABBE[EVs_site] = "A-"; break;  /* FS_SMIC8A  SMIC       (200mm)    */
              case  6 :       DEVFABBE[EVs_site] = "4-"; break;  /* DM6FAB     DMOS6      (300mm)    */
              case  7 :       DEVFABBE[EVs_site] = "Q-"; break;  /* FS_UMC     UMCFAB8D   (200mm)    */
              case  8 :       DEVFABBE[EVs_site] = "P-"; break;  /* FS_TSMC14  TSMCFAB14  (300mm)    */
              case  9 :       DEVFABBE[EVs_site] = "7-"; break;  /* FS_CSM7    CSM7  Chartered Fab 7 */
              case  10:       DEVFABBE[EVs_site] = "N-"; break;  /* FS_SAMSUNG1 SAMSUNG              */
              default :       DEVFABBE[EVs_site] = "--"; break;  /* OPEN                             */
            }
         } // end if ((Technology >= 3) && (Technology <= 10)) for DEVFABBE

        
         //*********************** Get Revision Code *****************//
         DEVDESREV[EVs_site] = "";
         unsigned32 intdesrev  = 0;

         for (int revcode_cntr = DESREVEnd; revcode_cntr >= DESREVStart; revcode_cntr--) {
            intdesrev = intdesrev*2 + (int)Die_Id_data.GetFloatValue(revcode_cntr, EVs_site);
         }

         if (Technology == 0) 
              DEVDESREV[EVs_site] = "";
         else DEVDESREV[EVs_site].sprintf("%c",((intdesrev != 0) ? (intdesrev+64) : 'Z'));
         
         //************** Get Test Code / Memory Fail ****************//
         DEVTESTCODE[EVs_site] = "";
         unsigned32 inttstcode =  0;
        
         if (((Technology >= 0) && (Technology <= 2)) || (Technology == 10)) {     
            for (int tbit_cntr = TSTCODEEnd; tbit_cntr >= TSTCODEStart; tbit_cntr--) {
              inttstcode = inttstcode*2 + (int)Die_Id_data.GetFloatValue(tbit_cntr,EVs_site);
            }
         }
         DEVTESTCODE[EVs_site].sprintf("%d",inttstcode);
		
         //*********************** Get Mem Repair Code ***************//
         DEVMEMREPAIR[EVs_site] = "";
         unsigned32 intmemrp = 0;

         for (int rambit_cntr = MEMRPEnd; rambit_cntr >= MEMRPStart; rambit_cntr--) {
            intmemrp = intmemrp*2 + (int)Die_Id_data.GetFloatValue(rambit_cntr,EVs_site);
         }  
         DEVMEMREPAIR[EVs_site].sprintf("%d",intmemrp);
		
         //*********************** Get Reserved Code *****************//
         int  intresrv  = 0;
         int  rbit_cntr = 0;
         int  RBitValue = 0;
         DEVRESERVED[EVs_site]  = "";
 

         for (rbit_cntr = RESERV1End; rbit_cntr >= RESERV1Start; rbit_cntr--) {
            RBitValue = (int)Die_Id_data.GetFloatValue(rbit_cntr,EVs_site);
            DEVRESERVED[EVs_site].concatSprintf("%d", RBitValue);
         }
         DEVRESERVEDTW[EVs_site].concatSprintf("%s", DEVRESERVED[EVs_site].getSafeString());

         if ((Technology >= 3) && (Technology <= 9)) {
           DEVRESERVED2[EVs_site] = "";
           DEVRESERVED3[EVs_site] = "";
           for (rbit_cntr = RESERV2End; rbit_cntr >= RESERV2Start; rbit_cntr--) {
              RBitValue = (int)Die_Id_data.GetFloatValue(rbit_cntr,EVs_site);
              DEVRESERVED2[EVs_site].concatSprintf("%d", RBitValue);
           }
           DEVRESERVED2TW[EVs_site].concatSprintf("%s", DEVRESERVED2[EVs_site].getSafeString());

           for (rbit_cntr = RESERV3End; rbit_cntr >= RESERV3Start; rbit_cntr--) {
              RBitValue = (int)Die_Id_data.GetFloatValue(rbit_cntr,EVs_site);
              DEVRESERVED3[EVs_site].concatSprintf("%d", RBitValue);
           }
           DEVRESERVED3TW[EVs_site].concatSprintf("%s", DEVRESERVED3[EVs_site].getSafeString());
         }
           
         if (Technology == 3) {
           DEVRESERVED4[EVs_site] = "";
           for (rbit_cntr = RESERV4End; rbit_cntr >= RESERV4Start; rbit_cntr--) {
              RBitValue = (int)Die_Id_data.GetFloatValue(rbit_cntr,EVs_site);
              DEVRESERVED4[EVs_site].concatSprintf("%d", RBitValue);
           }
           DEVRESERVED4TW[EVs_site].concatSprintf("%s", DEVRESERVED4[EVs_site].getSafeString());
         }

         //*********************** Get Unused string  ***********************//
         if ((Technology >= 2) && (Technology <= 9)) {
           EV_String unusedstr("");
           int UBitValue = 0;

           for (int ubit_cntr = UNUSEDEnd; ubit_cntr >= UNUSEDStart; ubit_cntr--) {
              UBitValue = (int)Die_Id_data.GetFloatValue(ubit_cntr,EVs_site);
              unusedstr.concatSprintf("%d", UBitValue);
           }
           DEVMISC[EVs_site].sprintf("%s",unusedstr.getSafeString());
         }   
    
         //***********************    Get Wafer ID   *****************//
         DEVWAFID[EVs_site].sprintf("%s%s-%s", DEVFAB[EVs_site].getSafeString(), 
                                    DEVLOT[EVs_site].getSafeString(), DEVWAFstr); 

         //********************* Calculate Chksum *********************//
         int d[128]; int chkbits[128];
         
         for (int DataBit = 0; DataBit < Maxbit; DataBit++) {
            d[DataBit] = (int)Die_Id_data.GetFloatValue(DataBit, EVs_site);
         }

         if ((Technology == 0) || (Technology == 1) || (Technology == 10)) {  // Tech. C05, C035 & UPP
           chkbits[56] = (0^d[21]^d[22]^d[23]^d[24]^d[25]^d[26]^d[27]^d[28]^d[29]^d[30]^d[31]^d[32]^d[33]^d[34]
                           ^d[35]^d[36]^d[37]^d[38]^d[39]^d[40]^d[41]^d[42]^d[43]^d[44]^d[45]^d[46]^d[47]^d[48]
                           ^d[49]^d[50]^d[51]^d[52]^d[53]^d[54]^d[55]);
           chkbits[57] = (0^d[ 6]^d[ 7]^d[ 8]^d[ 9]^d[10]^d[11]^d[12]^d[13]^d[14]^d[15]^d[16]^d[17]^d[18]^d[19]
                           ^d[20]^d[36]^d[37]^d[38]^d[39]^d[40]^d[41]^d[42]^d[43]^d[44]^d[45]^d[46]^d[47]^d[48]
                           ^d[49]^d[50]^d[51]^d[52]^d[53]^d[54]^d[55]);
           chkbits[58] = (0^d[ 1]^d[ 2]^d[ 3]^d[ 4]^d[ 5]^d[11]^d[12]^d[13]^d[14]^d[15]^d[16]^d[17]^d[18]^d[19]
                           ^d[20]^d[26]^d[27]^d[28]^d[29]^d[30]^d[31]^d[32]^d[33]^d[34]^d[35]^d[46]^d[47]^d[48]
                           ^d[49]^d[50]^d[51]^d[52]^d[53]^d[54]^d[55]);
           chkbits[59] = (0^d[ 0]^d[ 2]^d[ 3]^d[ 4]^d[ 5]^d[ 7]^d[ 8]^d[ 9]^d[10]^d[15]^d[16]^d[17]^d[18]^d[19]
                           ^d[20]^d[22]^d[23]^d[24]^d[25]^d[30]^d[31]^d[32]^d[33]^d[34]^d[35]^d[40]^d[41]^d[42]
                           ^d[43]^d[44]^d[45]^d[52]^d[53]^d[54]^d[55]);
           chkbits[60] = (0^d[ 0]^d[ 1]^d[ 3]^d[ 4]^d[ 5]^d[ 6]^d[ 8]^d[ 9]^d[10]^d[12]^d[13]^d[14]^d[18]^d[19]
                           ^d[20]^d[21]^d[23]^d[24]^d[25]^d[27]^d[28]^d[29]^d[33]^d[34]^d[35]^d[37]^d[38]^d[39]
                           ^d[43]^d[44]^d[45]^d[49]^d[50]^d[51]^d[55]);
           chkbits[61] = (1^d[ 0]^d[ 1]^d[ 2]^d[ 4]^d[ 5]^d[ 6]^d[ 7]^d[ 9]^d[10]^d[11]^d[13]^d[14]^d[16]^d[17]
                           ^d[20]^d[21]^d[22]^d[24]^d[25]^d[26]^d[28]^d[29]^d[31]^d[32]^d[35]^d[36]^d[38]^d[39]
                           ^d[41]^d[42]^d[45]^d[47]^d[48]^d[51]^d[54]);
           chkbits[62] = (1^d[ 0]^d[ 1]^d[ 2]^d[ 3]^d[ 5]^d[ 6]^d[ 7]^d[ 8]^d[10]^d[11]^d[12]^d[14]^d[15]^d[17]
                           ^d[19]^d[21]^d[22]^d[23]^d[25]^d[26]^d[27]^d[29]^d[30]^d[32]^d[34]^d[36]^d[37]^d[39]
                           ^d[40]^d[42]^d[44]^d[46]^d[48]^d[50]^d[53]);
           chkbits[63] = (1^d[ 0]^d[ 1]^d[ 2]^d[ 3]^d[ 4]^d[ 6]^d[ 7]^d[ 8]^d[ 9]^d[11]^d[12]^d[13]^d[15]^d[16]
                           ^d[18]^d[21]^d[22]^d[23]^d[24]^d[26]^d[27]^d[28]^d[30]^d[31]^d[33]^d[36]^d[37]^d[38]
                           ^d[40]^d[41]^d[43]^d[46]^d[47]^d[49]^d[52]);
         } // end Tech. C05, C035 & UPP
         else if ((Technology == 4) || ((ChkSumInc == 0) && ((Technology == 8) || (Technology == 9)))) {  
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
         } // C021 or C021_GS60 & C014 without LBE & MAKE bits
         else if ((Technology == 5) || ((ChkSumInc == 1) && ((Technology == 8) || (Technology == 9)))) { 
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
         else if ((Technology == 6) || ((ChkSumInc == 2) && ((Technology == 8) || (Technology == 9)))) { 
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
         else { // C027_R1p21, C027_R1p33, C021 & C014 ALLBITS Tech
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
         } // end C027_R1p21, C027_R1p33, C021 & C14 ALLBITS Tech
         
         //*********************** Get Checksum string ***********************//
         int  cksum_cntr;
         DEVCB[EVs_site] = "";

         for (cksum_cntr = CKSUMEnd; cksum_cntr >= CKSUMStart; cksum_cntr--) {
             DEVCB[EVs_site].concatSprintf("%d", d[cksum_cntr]);
         }
         DEVCBTW[EVs_site].concatSprintf("%s", DEVCB[EVs_site].getSafeString()) ;
		
         //***********************   Get DEVSUCCESS   ***********************//
         CalcCheckSum[EVs_site] = "";

         for (cksum_cntr = CKSUMEnd; cksum_cntr >= CKSUMStart; cksum_cntr--) {
             CalcCheckSum[EVs_site].concatSprintf("%d", chkbits[cksum_cntr]);
         }

         if ((strcmp(DEVCB[EVs_site], CalcCheckSum[EVs_site])) != 0) {
             DEVSUCCESS[EVs_site] = "0";
             MF_result[EVs_site] = FAIL;
         }
         else {
             DEVSUCCESS[EVs_site] = "1";
             MF_result[EVs_site] = PASS;
         }
  
         //*****************************************************************//
       
      } // EVt_CONNECTED_TO_TESTER
      else { // Simulation Mode
         DEVX        = 255;
         DEVY        = 255;
         DEVWAF      = 63;
         DEVLOT      = "1234567";
         DEVFAB      = "E-";
         DEVWAFID    = "E-1234567-63";
         DEVMEMREPAIR= "1";
         DEVSUCCESS  = "1";
         if (Technology != 0) DEVDESREV   = "Z";
         if (((Technology >= 0) && (Technology <= 2)) || (Technology == 10)) 
            DEVTESTCODE = "0";
         if ((Technology >= 3) && (Technology <= 9)) 
            DEVFABBE = "N-";
         if (Technology == 3) {
            DEVRESERVED4   = "0b0";
            DEVRESERVED4TW = "0b0";
         }
         if ((Technology == 0) || (Technology == 1) || (Technology == 10)) {
            DEVRESERVED   = "0b0";
            DEVRESERVEDTW = "0b0";
            DEVREG      = "0b0010100101000001010001001011010110100001111111111111111111111111";
            DEVREGTW    = "0b0010100101000001010001001011010110100001111111111111111111111111";
            DEVCB       = "0b00101001";
            DEVCBTW     = "0b00101001";
            CalcCheckSum   = "0b00101001";
         } 
         else {
            DEVRESERVED    = "0b00001111000011110000111100001111000011110000111";
            DEVRESERVEDTW  = "0b00001111000011110000111100001111000011110000111";
            DEVRESERVED2   = "0b0";
            DEVRESERVED2TW = "0b0";
            DEVRESERVED3   = "0b1";
            DEVRESERVED3TW = "0b1";
            DEVREG      = "0b00001111000011110000111100001111000011110000111100001111000011110000111100001111000011110000111100001111000011110000111100001111";
            DEVREGTW    = "0b00001111000011110000111100001111000011110000111100001111000011110000111100001111000011110000111100001111000011110000111100001111";
            DEVCB       = "0b00011110000111";
            DEVCBTW     = "0b00011110000111";
            DEVMISC     = "0";
            ReturnStartRow = 0;     
            CalcCheckSum   = "0b00011110000111";
         }
         MF_result[EVs_site] = PASS;

      }    
      
      set_active_sites(present_sites, __FILE__, __LINE__, "Imeas_reset");
       
      // Print to Dataviewer
      if (Datalog) {
         printf("\n\n");
         printf("Site #%d DieID:\n", EVs_site);
         printf("--------------\n");
         printf("  XCoord          : %d\n", DEVX[EVs_site]);
         printf("  YCoord          : %d\n", DEVY[EVs_site]);
         printf("  Wafer #         : %d\n", DEVWAF[EVs_site]);
         printf("  Lot #           : %s\n", DEVLOT[EVs_site].getSafeString());
         printf("  FabFE Code      : %s\n", DEVFAB[EVs_site].getSafeString());
         if ((Technology >= 3) && (Technology <= 9)) {
            printf("  FabBE Code      : %s\n", DEVFABBE[EVs_site].getSafeString());
            printf("  Reserved2 Bits  : %s\n", DEVRESERVED2TW[EVs_site].getSafeString());
            printf("  Reserved3 Bits  : %s\n", DEVRESERVED3TW[EVs_site].getSafeString());
         }
         if (Technology == 3)
            printf("  Reserved4 Bits  : %s\n", DEVRESERVED4TW[EVs_site].getSafeString());
         printf("  Reserved  Bits  : %s\n", DEVRESERVEDTW[EVs_site].getSafeString());
         if (((Technology >= 0) && (Technology <= 2)) || (Technology == 10))  
            printf("  Test Code       : %s\n", DEVTESTCODE[EVs_site].getSafeString());
         printf("  MemRepair Bits  : %s\n", DEVMEMREPAIR[EVs_site].getSafeString());
         if (Technology != 0) {
            printf("  Design Rev.     : %s\n", DEVDESREV[EVs_site].getSafeString());
            printf("  DEVSUCCESS      : %s\n", DEVSUCCESS[EVs_site].getSafeString());
         }
         printf("  WaferID         : %s\n", DEVWAFID[EVs_site].getSafeString());
         printf("  CheckSum        : %s\n", DEVCBTW[EVs_site].getSafeString());
         printf("  Register        : %s\n", DEVREGTW[EVs_site].getSafeString());
         if ((Technology >= 2) && (Technology <= 9)) {
            printf("  Unused Bit      : %s\n", DEVMISC[EVs_site].getSafeString());
            printf("  ReturnStartRow  : %d\n", ReturnStartRow[EVs_site]);
         }
         printf("  Calculated CheckSum Bits: %s\n", CalcCheckSum[EVs_site].getSafeString());
      }  // if Datalog
    } // End of site loop

       
    if (TWDatalog) { // DieID's TWPDL statement

      int rowindexoffset = (int) lastTWDataType;      /* Number of TWDataTypes in list, will point to row numbers of "OK" values */
      evc_Log ControlLog (TWPDLControlName, TRUE);    /* get a pointer to the control record             */
      TWPDLControlData = &ControlLog;
      evc_Log Log (TWPDLRecordName, TRUE);            /* get a pointer to the data record                */
      TWPDLData = &Log;
  

      for (EVs_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); EVs_site = EVs_ActiveIter.Next()) {

          //Log Testware Data
          if (TWPDLData->GetMaxColumnIndex() >= evLogDataValue) {  /* If columns are built, record is ready for use */
             if (atoi(EV_NS(TWPDLControlData->GetValue(evLogDataValue, TWMinimumData+rowindexoffset, EVs_site))) == 1) { /* OK to log */
               const char *Units = NULL; int N = 0;
               boolean r[32]; 

               if (DEVSUCCESS[EVs_site].operator == ("1")) {

                 r[N++] = LogData(TWPDLData, "DEVX",           DEVX[EVs_site], TWMinimumData, Units, EVs_site);
                 r[N++] = LogData(TWPDLData, "DEVY",           DEVY[EVs_site], TWMinimumData, Units, EVs_site);
                 r[N++] = LogData(TWPDLData, "DEVWAF",         DEVWAF[EVs_site], TWMinimumData, Units, EVs_site);
                 r[N++] = LogData(TWPDLData, "DEVLOT",         DEVLOT[EVs_site].getSafeString(), TWMinimumData, Units, EVs_site);
                 r[N++] = LogData(TWPDLData, "DEVFAB",         DEVFAB[EVs_site].getSafeString(), TWMinimumData, Units, EVs_site);
                 r[N++] = LogData(TWPDLData, "DEVWAFID",       DEVWAFID[EVs_site].getSafeString(), TWMinimumData, Units, EVs_site);
                 r[N++] = LogData(TWPDLData, "DEVMEMREPAIR",   DEVMEMREPAIR[EVs_site].getSafeString(), TWMinimumData, Units, EVs_site);
                 r[N++] = LogData(TWPDLData, "DEVRESERVED",    DEVRESERVEDTW[EVs_site].getSafeString(), TWMinimumData, Units, EVs_site);
                 r[N++] = LogData(TWPDLData, "DEVCB",          DEVCBTW[EVs_site].getSafeString(), TWMinimumData, Units, EVs_site);
                 r[N++] = LogData(TWPDLData, "DEVREG",         DEVREGTW[EVs_site].getSafeString(), TWMinimumData, Units, EVs_site);

                 if (Technology != 0) {
                   r[N++] = LogData(TWPDLData, "DEVDESREV",      DEVDESREV[EVs_site].getSafeString(), TWMinimumData, Units, EVs_site);
                   r[N++] = LogData(TWPDLData, "DEVSUCCESS",     DEVSUCCESS[EVs_site].getSafeString(), TWMinimumData, Units, EVs_site);
                 }
                
                 if (((Technology >= 0) && (Technology <= 2)) || (Technology == 10)) {
                   r[N++] = LogData(TWPDLData, "DEVTESTCODE",      DEVTESTCODE[EVs_site].getSafeString(), TWMinimumData, Units, EVs_site);
                 }
               
                 if ((Technology >= 3) && (Technology <= 9)) {
                   r[N++] = LogData(TWPDLData, "DEVFABBE",         DEVFABBE[EVs_site].getSafeString(), TWMinimumData, Units, EVs_site);
                   r[N++] = LogData(TWPDLData, "DEVRESERVED2",     DEVRESERVED2TW[EVs_site].getSafeString(), TWMinimumData, Units, EVs_site);
                   r[N++] = LogData(TWPDLData, "DEVRESERVED3",     DEVRESERVED3TW[EVs_site].getSafeString(), TWMinimumData, Units, EVs_site);
                 }  

                 if (Technology == 3) {
                   r[N++] = LogData(TWPDLData, "DEVRESERVED4",     DEVRESERVED4TW[EVs_site].getSafeString(), TWMinimumData, Units, EVs_site);               
                 }

                 if ((Technology >= 2) && (Technology <= 9)) {
                   r[N++] = LogData(TWPDLData, "DEVMISC",          DEVMISC[EVs_site].getSafeString(), TWMinimumData, Units, EVs_site);
                   r[N++] = LogData(TWPDLData, "ReturnStartRow",   ReturnStartRow, TWMinimumData, Units, EVs_site); 
                 }  

               } // end if(DEVSUCCESS[EVs_site] == "1")
               else { // else (DEVSUCCESS[EVs_site] == "0")
         
                 r[N++] = LogData(TWPDLData, "DEVREG",        DEVREGTW[EVs_site].getSafeString(), TWMinimumData, Units, EVs_site);
                 r[N++] = LogData(TWPDLData, "DEVSUCCESS",    DEVSUCCESS[EVs_site].getSafeString(), TWMinimumData, Units, EVs_site);
                 if (Technology == 0) { // C05 tech.
                   r[N++] = LogData(TWPDLData, "DEVX",           DEVX[EVs_site], TWMinimumData, Units, EVs_site);
                   r[N++] = LogData(TWPDLData, "DEVY",           DEVY[EVs_site], TWMinimumData, Units, EVs_site);
                   r[N++] = LogData(TWPDLData, "DEVWAF",         DEVWAF[EVs_site], TWMinimumData, Units, EVs_site);
                   r[N++] = LogData(TWPDLData, "DEVLOT",         DEVLOT[EVs_site].getSafeString(), TWMinimumData, Units, EVs_site);
                   r[N++] = LogData(TWPDLData, "DEVFAB",         DEVFAB[EVs_site].getSafeString(), TWMinimumData, Units, EVs_site);
                   r[N++] = LogData(TWPDLData, "DEVWAFID",       DEVWAFID[EVs_site].getSafeString(), TWMinimumData, Units, EVs_site);
                 } // end if C05 tech.

               } // end else (DEVSUCCESS[EVs_site] == "0")

             } // end if 
          } // end if
      } // end EVs_site loop
    } // end if (TWDatalog)
       
    //----- Successful completion:
    EVm_MF_conclusion();
    return(MF_result);

} // TIReadDieIDTW::Execute


//############################################################## ParamCheck
//#                                                                       #
//#  Parameter check function, to check integrity of user inputs.         #
//#                                                                       #
//#########################################################################
boolean TIReadDieIDTW::ParamCheck(void) {

    int  Maxbit;
    char ErrStr[BIGBUFSIZE] = "";
    
    if ((Technology == 0) || (Technology == 1) || (Technology == 10)) { Maxbit = 64; }
    else { Maxbit = 128; }


    if (UsrDieIDOrder.IsValid()) {
	    if(UsrDieIDOrder.GetNumPoints() > Maxbit) {
            sprintf(ErrStr, "TIReadDieIDTW::ERROR - User dieID array has more than %d. \n"
             "It should be exactly %d cells. \n", Maxbit, Maxbit );
	        EVm_error(ErrStr, __FILE__, __LINE__);
	        return(PARAM_FAIL);
	    }	
	    else if (UsrDieIDOrder.GetNumPoints() < Maxbit) {
            sprintf(ErrStr, "TIReadDieIDTW::ERROR - User dieID array has less than %d. \n"
             "It should be exactly %d cells. \n", Maxbit, Maxbit );
	        EVm_error(ErrStr, __FILE__, __LINE__);
	        return(PARAM_FAIL);
	    }
    }

    return(TRUE);
    
} // TIReadDieIDTW::ParamCheck

//############################################################# CompileDate
//#                                                                       #
//#  The compile time stamp routine.  This function SHOULD not me modfied.#
//#                                                                       #
//#########################################################################
const char* TIReadDieIDTW::CompileDate(void) {
    return( __DATE__ " " __TIME__ );
} // TIReadDieIDTW::CompileDate


/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIEfuseProg.cxx                
        VERSION NO.     : 1.22
        FILE CREATED    : 11/29/12 14:31:35
        PREVIOUS DELTA  : 09/24/08 20:40:33
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIEfuseProg.cxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/
   
/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIEfuseProg.cxx                  ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     12/01/03    First release of TIEfuseProg to      ***/
/***                            standard program.                    ***/
/***  hho   1.2     12/01/03    Update the default Vdd and Vpp levels***/
/***                            to C035EfusePgmSpec_V3p0.            ***/
/***  dvo   1.3     03/29/04    Fixes for R6 compiler                ***/
/***  hho   1.4     04/07/04    Modify to print out verbose msg to   ***/
/***                            Dataviewer only when Datalog input   ***/
/***                            argument is set to TRUE.             ***/
/***                            Change PSDelay from 0.5 to 0.01      ***/
/***                            Update the VX4 support using etic in ***/
/***                            the stand-alone function.            ***/
/***                            Remove the requirement of divisible  ***/
/***                            by 8.                                ***/
/***                            Pattern can be either CPM or DPM.    ***/
/***                            This function is using LVPat version ***/
/***                            support in R11.1.x OS and later.     ***/
/***                            Change the Print function from       ***/
/***                            "...,word,word-1);" to               ***/
/***                            "...,word+1,word);"                  ***/
/***  hho   1.5     04/08/04    Change MAXNUMBITS in the             ***/
/***                            EVe_ResponseDataReceive call to      ***/
/***                            NumBitsInChain.                      ***/
/***                            Add NumBitsInChain argument to the   ***/
/***                            ReadChain function.                  ***/
/***  hho   1.6     04/29/04    Added the strsize argument to the    ***/
/***                            PrintToStr function;                 ***/
/***                            Updated the ReadChain function to copy**/
/***                            correct data into the image.         ***/
/***                            Delete unused variable, MAXWORDS.    ***/
/***  hho   1.7     01/27/05    Add the multi-site capability and    ***/
/***                            change the TWDatalog codes to support***/
/***                            multi-site testware datalogging.     ***/
/***  hho   1.8     01/31/05    Change the "continue" statement in   ***/
/***                            the while loop to "break".           ***/
/***  dvo   1.9     02/09/05    Correct R12.0.4.1 compile errors     ***/
/***  hho   1.10    02/14/05    Remove NumBitsInChain from           ***/
/***                            BuildImageFromStr function.          ***/
/***  hho   1.11    05/08/05    Add Datalog switch to control the    ***/
/***                            Dataviewer printout.                 ***/
/***  hho   1.12    09/07/05    Use EV_String instead of char to     ***/
/***                            define Efuse variables, str variables***/
/***                            in PrintToHexStr and PrintToStr.     ***/
/***                            Add NumBitsInChain argument to the   ***/
/***                            UpdateVectors function.              ***/
/***                            Use NumBitsInChain to define the size***/
/***                            of the fuse images.                  ***/
/***                            Use for loop instead of memset to    ***/
/***                            initialize the FuseImages.           ***/
/***                            Remove TWString function.            ***/
/***  hho   1.13    09/21/05    This version is supported by         ***/
/***                            R12.2.x OS and later only.           ***/
/***                            Remove the include of                ***/
/***                            TWPDLGlobals.hxx & TWPDLexterns.cxx. ***/
/***                            Remove the extern functions and      ***/
/***                            include TIFuseFarmSupport.hxx.       ***/
/***                            Add the include of TWPDLexterns.hxx, ***/
/***                            EVe_UpdateVectors.hxx                ***/
/***                            & EVe_CaptureFails.hxx.              ***/
/***                            Add enVision built-in etic           ***/
/***                            ev_update_vectors to UpdateVector func.*/
/***                            Use the local GetPLID function to get***/
/***                            the PLID data for ev_update_vectors  ***/
/***                            input argument.                      ***/
/***                            Hardcode the start_label with        ***/
/***                            "Start_eFuse". This change requires  ***/
/***                            Efuse pattern used in the            ***/
/***                            ev_update_vectors to have            ***/
/***                            "Start_eFuse" label.                 ***/
/***                            Remove LOAD_REF_VEC variable.        ***/
/***                            Update UpdateVectors func to use     ***/
/***                            ev_update_vector etic.               ***/
/***                            Add capture_all_cycles call for      ***/
/***                            VX4 & EX support in ReadChain func.  ***/
/***                            Use EVeResponseDataReceive call only ***/
/***                            on VX250 and VX500 testers in        ***/
/***                            ReadChain func.                      ***/   
/***                            Update PrintToHexStr function.       ***/   
/***  dvo   1.14    09/27/05    Include TWPDLGlobals.hxx             ***/
/***  hho   1.15    11/22/06    Update ReadChain & UpdateVectors func.**/
/***                            to check for PLID results & use      ***/
/***                            DefRowInThrd value in FuseFarmSupport.**/
/***                            Add the check if ReadChain or        ***/
/***                            UpdateVectors execution fails, return***/
/***                            tm_rslt FAIL.                        ***/
/***                            Make LocalErrStr a Global variable.  ***/
/***                            Add the initial setup_pattern_execution*/
/***                            for NReadThrd & MReadThrd.           ***/
/***  hho   1.16    03/01/07    Remove LocalErrStr & use EfuseRepError**/
/***                            Remove FirstCycle argument from the  ***/
/***                            ReadChain function.                  ***/
/***                            Update BuildImageFromStr func.       ***/
/***                            Replace initial pattern execution    ***/
/***                            from using setup_execute_patterns to ***/
/***                            use RunPat.                          ***/
/***                            Combine default voltages of C035.1 & ***/
/***                            C035.1Notch.                         ***/
/***                            Remove EVe_ResponseDataReceive etic &***/
/***                            calls. Use enVision capture_all_cycles**/
/***                            for all tester types.                ***/
/***                            Update the string handling in funcs. ***/
/***                            PrintToImageStr, PrintToHexStr &     ***/
/***                            PrintToStr.  Use concatSprintf instead**/
/***                            of "+=".                             ***/
/***                            This version support R14 OS & later. ***/
/***  hho   1.17    03/02/07    Add getSafeString to concatSprintf & ***/
/***                            use %s instead of %c in              ***/
/***                            PrintToImageStr & PrintToStr func.   ***/
/***  hho   1.18    05/30/07    Remove 0V PS setup for NRead & MRead ***/
/***                            initial pattern executions.          ***/
/***  hho   1.19    05/31/07    Add get_voltage_ps of VDDPin & VPPPin***/
/***                            from level object & re-setup these   ***/
/***                            levels before exit test method.      ***/
/***  hho   1.20    05/31/07    Correct the SetSupply function call  ***/
/***                            before exit test method.             ***/
/***  hho   1.21    07/31/07    Use pin counter loop to store the    ***/
/***                            voltage level & current clamp/range  ***/
/***                            for each supply pin defined in VddPin***/
/***                            argument. Restore these supply pins  ***/
/***                            to its own initial voltage level.    ***/
/***  hho   1.22    09/24/08    To properly handle the single-pin    ***/
/***                            pingroup in R15.2 OS, use NumPins()  ***/
/***                            to determine number of pin(s) & use  ***/
/***                            EVt_next_pin to get 1st pin in a     ***/
/***                            single-pin pingroup for InPin &      ***/
/***                            OutPin arguments.                    ***/
/***********************************************************************/

// ****************************************************************************
// * This routine is supported by enVision R14.x.x OS and later
// *
// * Module : TIEfuseProg.cxx
// * Purpose: Used for Programming Efuse chains on a device.  
// * TESTER MODEL: LTX FUSION VX250/VX500/VX4/EX 
// *
// * Revision History:
// *   12-01-03   -HH-    First release of TIEfuseProg.
// *   12-01-03   -HH-    Update the default Vdd and Vpp levels to 
// *                      C035EfusePgmSpec_V3p0.
// *   03-29-04   -DO-    Fixes for R6 compiler. 
// *   04-07-04   -HH-    Modify to print out verbose msg to Dataviewer only  
// *                      when Datalog input argument is set to TRUE.
// *                      Change PSDelay from 0.5 to 0.01.
// *                      Update the VX4 support using etic in the stand-alone 
// *                      function. 
// *                      Remove the requirement of divisible by 8. 
// *                      Pattern can be either CPM or DPM. 
// *                      This function is using LVPat version support in 
// *                      R11.1.x OS and later. 
// *                      Change the Print function from "...,word,word-1);" to 
// *                      "...,word+1,word);".
// *   04/08/04   -HH-    Change MAXNUMBITS in the EVe_ResponseDataReceive call to NumBitsInChain.  
// *                      Add NumBitsInChain argument to the ReadChain function. 
// *   04/29/04   -HH-    Added the strsize argument to the PrintToStr function.
// *                      Updated the ReadChain function to copy correct data into the image.
// *                      Delete unused variable, MAXWORDS.
// *   01/27/05   -HH-    Add the multi-site capability and change the TWDatalog codes to
// *                      support multi-site testware datalogging.
// *   01/31/05   -HH-    Change the "continue" statement in the while loop to "break". 
// *   02/14/05   -HH-    Remove NumBitsInChain from BuildImageFromStr function. 
// *   05/08/05   -HH-    Add Datalog switch to control the Dataviewer printout. 
// *   09/07/05   -HH-    Use EV_String instead of char to define Efuse variables, 
// *                      str variables in PrintToHexStr and PrintToStr. 
// *                      Add NumBitsInChain argument to the UpdateVectors function.  
// *                      Use NumBitsInChain to define the size of the fuse images. 
// *                      Use for loop instead of memset to initialize the FuseImages.
// *                      Remove TWString function.
// *   09/21/05   -HH-    This version is supported by R12.2.x OS and later only.           
// *                      Remove the include of TWPDLGlobals.hxx & TWPDLexterns.cxx. 
// *                      Remove the extern functions and include TIFuseFarmSupport.hxx.       
// *                      Add the include of TWPDLexterns.hxx, EVe_UpdateVectors.hxx                
// *                      & EVe_CaptureFails.hxx.              
// *                      Add enVision built-in etic ev_update_vectors to UpdateVector func.
// *                      Use the local GetPLID function to get the PLID data   
// *                      for ev_update_vectors input argument.                      
// *                      Hardcode the start_label with "Start_eFuse". This change requires  
// *                      Efuse pattern used in the ev_update_vectors to have "Start_eFuse" label.                 
// *                      Remove LOAD_REF_VEC variable.        
// *                      Update UpdateVectors func to use ev_update_vector etic.               
// *                      Add capture_all_cycles call for VX4 & EX support in ReadChain func.  
// *                      Use EVeResponseDataReceive call only on VX250 and VX500 testers in        
// *                      ReadChain func.
// *                      Update PrintToHexStr function.
// *   11/22/06   -HH-    Update ReadDieID & UpdateVectors func.to check for PLID 
// *                      results & use DefRowInThrd value in FuseFarmSupport.
// *                      Add the check if ReadDieID or UpdateVectors execution fails, 
// *                      return tm_rslt FAIL.                        
// *                      Make LocalErrStr a Global variable.
// *                      Add the initial setup_pattern_execution for NReadThrd & MReadThrd.   
// *   03/01/07   -HH-    Remove LocalErrStr & use EfuseRepError 
// *                      Remove FirstCycle argument from the ReadChain function. 
// *                      Update BuildImageFromStr func. 
// *                      Replace initial pattern execution from using 
// *                      setup_execute_patterns to use RunPat. 
// *                      Combine default voltages of C035.1 & C035.1Notch.  
// *                      Remove EVe_ResponseDataReceive etic & calls. 
// *                      Use enVision capture_all_cycles for all tester types.  
// *                      Update the string handling in funcs.: 
// *                         PrintToImageStr, PrintToHexStr & PrintToStr.  
// *                      Use concatSprintf instead of "+=".  
// *                      This version support R14 OS & later. 
// *   03/02/07   -HH-    Add getSafeString to concatSprintf & use %s instead of %c in 
// *                      PrintToImageStr & PrintToStr functions.
// *   05/30/07   -HH-    Remove 0V PS setup for NRead & MRead initial pattern executions.
// *   05/31/07   -HH-    Add get_voltage_ps of VDDPin & VPPPin from level object &
// *                      re-setup these levels before exit test method.
// *                      Correct the SetSupply function call before exit test method.           
// *   07/31/07   -HH-    Use pin counter loop to store the voltage level & 
// *                      current clamp/range for each supply pin defined in VddPin
// *                      argument. Restore these supply pins to its own initial voltage level.
// *                      This change is needed to handle with case of more than one 
// *                      power supply pin used in VddPin having the different IccMax.
// *   09/24/08   -HH-    To properly handle the single-pin pingroup in R15.2 OS, use NumPins()
// *                      to determine number of pin(s) & use EVt_next_pin to get 1st pin in a
// *                      single-pin pingroup for InPin & OutPin arguments.
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "TIEfuseProg.hxx"
#include "TIEfuseProg.mid"
#include "TWPDLGlobals.hxx"
#include "TWPDLexterns.hxx"
#include "TIFuseFarmSupport.hxx"
#include <sys/stat.h>
#include <etic/EVe_TestPatterns.hxx>
#include <etic/EVe_PinTypeMix.hxx>
#include <etic/EVe_VoltagePs.hxx>
#include <etic/EVe_ExecutePatterns.hxx>
#include <etic/EVe_UpdateVectors.hxx>
#include <etic/EVe_CaptureFails.hxx>
#include <PSeq.hxx>

#define SIMULATION 0
#undef  BUFSIZE  
#define BUFSIZE  2048
#define TRUTH(A,B)
#define TOKENS                  " |'`\n\r\t,"


#undef  MAXNUMBITS 
#define MAXNUMBITS 1024 // Maximum # of bits in a chain
#define start_label "Start_eFuse"  

char EfuseRepError[BIGBUFSIZE];
EV_String EfuseImage;
EV_String EfuseGoldenImage;
EV_String EfuseInitialImage;
char EfuseReadImage[MAXATTEMPTS][BUFSIZE];
int32 NumOfFusesBlown[MAXATTEMPTS];
int32 NumOfFuseToBlow = 0;
typedef int32 EfuseThreads;


//-----------------------Local Object declarations----------------------------------------


class FuseImage {
  public:
   //Constructors and Destructor
    FuseImage ();
    FuseImage (int32 size);
   ~FuseImage ();

    FuseImage &operator = (const FuseImage &other);
    int32 &operator [] (int index);

    void  Resize(int32 newsize);
    int32 GetSize();
    int32 NumberOfFuse() ;
    void  Write(int32 *intarray, int32 numwords);
    void  Read(int32 *intarray, int32 numwords);
    void  Set(int32 intval);
    void  PrintToImageStr(EV_String& str);
    void  Print();
    void  PrintToHexStr(EV_String &str, int32 strlngth);
    void  PrintToStr(EV_String &str, int strsize);
    void  Clear();
    void  Swizzle(int32 NumBits);
    void  Flip();
    
  private:
    int32 *Word;
    int32 Size;
};


class TIEfuseData {
  public:

      TIEfuseData ();
     ~TIEfuseData ();

      boolean Wait(float delay_value);
      boolean SetSupply(evc_Pgid Pin, float value) ;
      boolean RunPat(EfuseThreads Pattern_index, boolean Override_fails = TRUE, int32 Ignore_fail_count = 0);
      void split4vecs(int32 *vec, int32 &tmpint);
      void join4vecs(int32 *vec, int32 &tmpint);
      void split8vecs(int32 *vec, int32 &tmpint);
      void join8vecs(int32 *vec, int32 &tmpint);
      void CompareImages(FuseImage &Image_golden, FuseImage &Image, int32 &result);
      int32 UpdateWriteImage(FuseImage &Image_golden, FuseImage &Image_read, FuseImage &Image_write);
      boolean ReadChain(FuseImage &Image, EfuseThreads ReadThread, int32 NumBitsInChain, evc_Pgid OutPin, int32 site);
      boolean UpdateVectors(FuseImage &Image, EfuseThreads ThreadToUpdate, evc_Pgid InPin);
      boolean ParamCheckPatterns(EfuseThreads NReadThrd, EfuseThreads MReadThrd, EfuseThreads LoadThrd, EfuseThreads ProgThrd);

};  


boolean BuildImageFromStr (FuseImage &Image, const char *InString) {

    int Data[1024];  //Huge.  Bigger than ever needed.
    int len = strlen(InString);
    
    for (int ii = 0 ; ii < len ; ii++) {
        if ( (InString[ii] != '0') && (InString[ii] != '1') ) 
           return FALSE;
        Data[ii] = (InString[ii] == '0') ? 0 : 1;
    }

    /* Update the Image */
    Image.Write(Data,len);

    return TRUE;
  
}


boolean TWPDLDevParm (int32 NumBitsInChain, char* Chainstr, int AFUSE, int NFUSE, int GFUSE, boolean Datalog,
                      boolean TWDatalog, int EFUSE, FuseImage &PREXParray, FuseImage &PRERDarray, 
                      FuseImage &PSTXParray, FuseImage &PSTRDarray, FuseImage &PSTMGarray, ev_SiteNumber &site) {

  EV_String PREXP;
  EV_String PRERD;
  EV_String PSTXP;
  EV_String PSTMG;
  EV_String PSTRD;
  char PREXPVar[BUFSIZE] = "";
  char PRERDVar[BUFSIZE] = "";
  char PSTXPVar[BUFSIZE] = "";
  char PSTMGVar[BUFSIZE] = "";
  char PSTRDVar[BUFSIZE] = "";
  char EFUSEVar[BUFSIZE] = "";
  char AFUSEVar[BUFSIZE] = "";
  char NFUSEVar[BUFSIZE] = "";
  char GFUSEVar[BUFSIZE] = "";
  

  if (NumBitsInChain > 120) {  // convert Efuse Images to Hex arrays
        PREXParray.PrintToHexStr(PREXP, NumBitsInChain);
        PRERDarray.PrintToHexStr(PRERD, NumBitsInChain);
        PSTXParray.PrintToHexStr(PSTXP, NumBitsInChain);
        PSTMGarray.PrintToHexStr(PSTMG, NumBitsInChain);
        PSTRDarray.PrintToHexStr(PSTRD, NumBitsInChain);
  }
  else {    // convert Efuse Images to string arrays
        PREXParray.PrintToStr(PREXP, NumBitsInChain);
        PRERDarray.PrintToStr(PRERD, NumBitsInChain);
        PSTXParray.PrintToStr(PSTXP, NumBitsInChain);
        PSTMGarray.PrintToStr(PSTMG, NumBitsInChain);
        PSTRDarray.PrintToStr(PSTRD, NumBitsInChain);  
  }  // end else  

  sprintf(PREXPVar,"EFUSE%sPREXP",Chainstr); 
  sprintf(PRERDVar,"EFUSE%sPRERD",Chainstr); 
  sprintf(PSTXPVar,"EFUSE%sPSTXP",Chainstr); 
  sprintf(PSTMGVar,"EFUSE%sPSTMG",Chainstr); 
  sprintf(PSTRDVar,"EFUSE%sPSTRD",Chainstr); 
  sprintf(EFUSEVar,"EFUSE%s",Chainstr); 
  sprintf(AFUSEVar,"AFUSE%s",Chainstr); 
  sprintf(NFUSEVar,"NFUSE%s",Chainstr); 
  sprintf(GFUSEVar,"GFUSE%s",Chainstr); 
  
  // Print to Dataviewer
  if (Datalog) {
      printf("\n\n");
      if (TWDatalog) {
           printf("EFUSE%sPREXP:    %s\n",Chainstr,PREXP.getSafeString());
           printf("EFUSE%sPRERD:    %s\n",Chainstr,PRERD.getSafeString());
           printf("EFUSE%sPSTXP:    %s\n",Chainstr,PSTXP.getSafeString()); 
           printf("EFUSE%sPSTMG:    %s\n",Chainstr,PSTMG.getSafeString());
           printf("EFUSE%sPSTRD:    %s\n",Chainstr,PSTRD.getSafeString());
           printf("%s:         %d\n",EFUSEVar,EFUSE);
      }
      printf("AFUSE%s:         %d\n",Chainstr,AFUSE);
      printf("NFUSE%s:         %d\n",Chainstr,NFUSE);
      printf("GFUSE%s:         %d\n",Chainstr,GFUSE);
  }
   

   int rowindexoffset = (int) lastTWDataType;     /* Number of TWDataTypes in list, will point to row numbers of "OK" values */
   evc_Log ControlLog (TWPDLControlName, TRUE);   /* get a pointer to the control record             */
   TWPDLControlData = &ControlLog;
   evc_Log Log (TWPDLRecordName, TRUE);           /* get a pointer to the data record                */
   TWPDLData = &Log;

   //Log Testware Data
   if (TWPDLData->GetMaxColumnIndex() >= evLogDataValue) {  /* If columns are built, record is ready for use */
      if (atoi(EV_NS(TWPDLControlData->GetValue(evLogDataValue, TWMinimumData+rowindexoffset, site))) == 1) { /* OK to log */
       const char *Units = NULL; int N = 0;
       boolean r[32]; 
        
       if(TWDatalog) { 
        r[N++] = LogData(TWPDLData, PREXPVar, PREXP, TWMinimumData, Units, site);
        r[N++] = LogData(TWPDLData, PRERDVar, PRERD, TWMinimumData, Units, site);
        r[N++] = LogData(TWPDLData, PSTXPVar, PSTXP, TWMinimumData, Units, site);
        r[N++] = LogData(TWPDLData, PSTMGVar, PSTMG, TWMinimumData, Units, site);
        r[N++] = LogData(TWPDLData, PSTRDVar, PSTRD, TWMinimumData, Units, site);
        r[N++] = LogData(TWPDLData, EFUSEVar, EFUSE, TWMinimumData, Units, site);
       }
        r[N++] = LogData(TWPDLData, AFUSEVar, AFUSE, TWMinimumData, Units, site);
        r[N++] = LogData(TWPDLData, NFUSEVar, NFUSE, TWMinimumData, Units, site);
        r[N++] = LogData(TWPDLData, GFUSEVar, GFUSE, TWMinimumData, Units, site);

      } // end if
   } // end if 
  return TRUE;
}  // end TWPDLDevParm    

//------------------------------------------------------------------------------
ev_multi_int32 TIEfuseProg::Execute( void ){

if (!EVt_MF_initialization((evm_BaseMFMethod*)this, TM_FUNCTIONAL, "TIEfuseProg")) 
    return(PARAM_FAIL);


 ev_multi_int32 MF_result = (ev_multi_int32)PASS;
 int32 comp_result, zero_comp_result;
 float NReadV, MReadV, LoadVdd, ProgVdd; 
 float LoadVpp, ProgVpp; 
 ev_ArrayFloat* VddInput = VddVoltages.GetFloatArray();
 ev_ArrayFloat* VppInput = VppVoltages.GetFloatArray();
 float MinVoltageLimit = 0.5;
 float MaxVoltageLimit = 4.0;
 int   iteration = 0;  
 boolean result = TRUE;    
 TIEfuseData efusedata;

 /* Finish Parameter checking.  Patterns can only be checked at run time */
 if (efusedata.ParamCheckPatterns(NReadThrd, MReadThrd, LoadThrd, ProgThrd) == FALSE) {
     EVm_error("ParamCheckPatterns Failed\n", __FILE__, __LINE__);
     return (tm_rslt)PARAM_FAIL;
 }

 //Need to run all the patterns once to guarantee they are loaded into the hardware.
 if (NReadThrd != TR_NO_INT) {
      result = efusedata.RunPat(NReadThrd, TRUE);
      if (!result) {
         EVm_error("TIEfuseProg::ERROR while running the Efuse Normal Read Pattern\n", __FILE__, __LINE__);
         return (tm_rslt)FAIL;
      }
 }
 if (MReadThrd != TR_NO_INT) {
      result = efusedata.RunPat(MReadThrd, TRUE);
      if (!result) {
         EVm_error("TIEfuseProg::ERROR while running the Efuse Margin Read Pattern\n", __FILE__, __LINE__);
         return (tm_rslt)FAIL;
      }
 }

 if ( !(InPin.Valid())  || (InPin.NumPins() != 1) ) {
      sprintf(EfuseRepError, "TIEfuseProg::ERROR - Currently only Serial Efuse circuit is supported. \n"
                             "Please supply only one pin for InPin. \n");
      EVm_error(EfuseRepError, __FILE__, __LINE__);
      return (tm_rslt)FAIL;
 }

 if ( !(OutPin.Valid())  || (OutPin.NumPins() != 1) ) {
      sprintf(EfuseRepError, "TIEfuseProg::ERROR - Currently only Serial Efuse circuit is supported. \n"
                             "Please supply only one pin for OutPin. \n");
      EVm_error(EfuseRepError, __FILE__, __LINE__);
      return (tm_rslt)FAIL;
  }


 // Read & Save the initial voltage level for each power supply
 int num_vdd_pins = VddPin.NumPins();
 int num_vpp_pins = VppPin.NumPins();
 evc_Pgid  Pin;
 float *present_vdd_value = new float [num_vdd_pins];
 float *present_vpp_value = new float [num_vpp_pins];
 float irange;
 float iclamp;
 float delay;
 ev_RTLS_on_off state;

 for (int pin_counter = 0; pin_counter < VddPin.NumPins(); pin_counter++) {
   ev_multi_float initial_supply_value;
   Pin = VddPin.GetPgid(pin_counter);
   get_voltage_ps(Pin, initial_supply_value, irange, iclamp, state, delay);
   present_vdd_value[pin_counter] = initial_supply_value;
 }

 for (int pin_counter = 0; pin_counter < VppPin.NumPins(); pin_counter++) {
   ev_multi_float initial_supply_value;
   Pin = VppPin.GetPgid(pin_counter);
   get_voltage_ps(Pin, initial_supply_value, irange, iclamp, state, delay);
   present_vpp_value[pin_counter] = initial_supply_value;
 }
   
   
 //Check for input voltage levels. If there is no input voltage levels, use the following defaults:
 if (VddVoltages.GetNumPoints()== 0) { 
     if ( (Technology == 0) || (Technology == 1)) {   // C035.1 or C035.1Notch
            NReadV    = 2.0; 
            MReadV    = 1.2;
            LoadVdd   = 1.5;
            ProgVdd   = 2.5;
     }
     else  {                                         // C035.A   
            NReadV    = 1.8;                                          
            MReadV    = 1.0;
            LoadVdd   = 1.2;
            ProgVdd   = 2.0;
     } 
 }      
 else {                           // Inputed VddVoltages   
     NReadV    = VddInput[0];                                          
     MReadV    = VddInput[1];
     LoadVdd   = VddInput[2];
     ProgVdd   = VddInput[3];

     for (int VddIndex = 0; VddIndex < 4; VddIndex++) {
         if ((VddInput[VddIndex] < MinVoltageLimit) || (VddInput[VddIndex] > MaxVoltageLimit)) { 
            sprintf(EfuseRepError, "TIEfuseProg::ERROR - VddVoltages should be within %fV and %fV.\n"
                                   "Check the input voltages.\n", MinVoltageLimit, MaxVoltageLimit);  
            EVm_error(EfuseRepError, __FILE__, __LINE__);
            return (tm_rslt)PARAM_FAIL;
         }
     }
 }         

 if (VppVoltages.GetNumPoints()== 0) { 
     if (Technology == 0) {       // C035.1
            NReadV    = 2.0; 
            MReadV    = 1.2;
            LoadVpp   = 1.5;
            ProgVpp   = 3.1;
     }
     else if (Technology == 1) {  // C035.1Notch   
            NReadV    = 2.0; 
            MReadV    = 1.2;
            LoadVpp   = 1.5;
            ProgVpp   = 3.2;
     }
     else {                      // C035.A
            NReadV    = 1.8;                                          
            MReadV    = 1.0;
            LoadVpp   = 1.2;
            ProgVpp   = 3.1;
     }
 }
 else {                          // Inputed VppVoltages
     NReadV    = VppInput[0];
     MReadV    = VppInput[1];
     LoadVpp   = VppInput[2];
     ProgVpp   = VppInput[3];
     for (int VppIndex = 0; VppIndex < 4; VppIndex++) {
         if ((VppInput[VppIndex] < MinVoltageLimit) || (VppInput[VppIndex] > MaxVoltageLimit)) {
             sprintf(EfuseRepError, "TIEfuseProg::ERROR - VppVoltages should be within %fV and %fV. \n"
                                    "Check the input voltages.\n", MinVoltageLimit, MaxVoltageLimit);  
             EVm_error(EfuseRepError, __FILE__, __LINE__);
             return (tm_rslt)PARAM_FAIL;
         }
     }   
 }
            

 ev_SiteInfo EnabledSites = EV_CURTP->GetActiveSites();
 ev_SiteIterator Iter (EnabledSites);
 ev_SiteNumber   site;
 evc_Pgid Serial_InPin = EVt_next_pin(InPin, 0);
 evc_Pgid Serial_OutPin = EVt_next_pin(OutPin, 0);

 for (site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
   set_active_sites(site, __FILE__, __LINE__, "Imeas_reset");

   FuseImage ZeroImage(NumBitsInChain[site]), ImageFromRead(NumBitsInChain[site]),
             ImageToWrite(NumBitsInChain[site]), ImageToWrite_golden(NumBitsInChain[site]),
             PREXParray(NumBitsInChain[site]), PRERDarray(NumBitsInChain[site]), 
             PSTXParray(NumBitsInChain[site]), PSTRDarray(NumBitsInChain[site]), 
             PSTMGarray(NumBitsInChain[site]), PSTPGarray(NumBitsInChain[site]);

   char Chainstr[5] = "";  
   if (Chain < 10) sprintf(Chainstr,"0%d",Chain);
   else sprintf(Chainstr,"%d",Chain);

   /* Need an image with all zeroes. ZeroImage should have been clear */
   /* upon initialization, but someone may have messed with it since then*/ 
   ZeroImage.Clear();

   // Initialize efuse arrays
   int PRENR = 0;
   int PREMR = 0;
   int PSTNR = 0;
   int PSTMR = 0;
   int EFUSE = 0;
   PREXParray.Set(0);
   PRERDarray.Set(0);
   PSTXParray.Set(0);
   PSTRDarray.Set(0);
   PSTMGarray.Set(0);
   PSTPGarray.Set(0);

   if (Datalog) printf("\n\n................ TIEfuseProg :: STARTING NEW EFUSE CHAIN for Site %d ............................\n", site);

   // ParamCheck of the input parameters
   if (InString[site].getSafeString() == NULL) {
       EVm_error("TIEfuseProg::ERROR - Enter the InString.", __FILE__, __LINE__);
       printf("  \nTIEfuseProg::ERROR - Enter the InString.");
       MF_result[site] = PARAM_FAIL;
       continue;   
   }

   if (strlen(InString[site].getSafeString()) != NumBitsInChain[site]) {
       EVm_error("TIEfuseProg::ERROR - NumBitsInChain is not equal to the length of InString.", __FILE__, __LINE__);    
       printf("  \nTIEfuseProg::ERROR - NumBitsInChain is not equal to the length of InString.");
       MF_result[site] = PARAM_FAIL;
       continue;
   }

   if (strlen(InString[site].getSafeString()) > MAXNUMBITS) { 
       EVm_error("TIEfuseProg::ERROR - The length of InString should be equal or less than MAXNUMBITS (1024).", __FILE__, __LINE__);        
       printf("  \nTIEfuseProg::ERROR - The length of InString should be equal or less than MAXNUMBITS (1024).");
       MF_result[site] = PARAM_FAIL;
       continue;   
   }

   if ((NumBitsInChain[site] != TR_NO_INT) && (NumBitsInChain[site] > MAXNUMBITS)) {
       sprintf(EfuseRepError,"TIEfuseProg::ERROR - This method currently only supports up to %d bit "
	                         "efuse chain.  If you need longer chain length, this method will need to be modified.\n", MAXNUMBITS);
       EVm_error(EfuseRepError, __FILE__, __LINE__);
       printf("  \nTIEfuseProg::ERROR - This method currently only supports up to \n");
       printf("\t\t%d bit efuse chain.  If you need longer chain length, \n");
       printf("\t\tthis method will need to be modified.\n", MAXNUMBITS);
       MF_result[site] = PARAM_FAIL;
       continue;
   }

   result = BuildImageFromStr(ImageToWrite, InString[site].getSafeString());
   if (!result) {
       //If we couldn't build and image, then we failed.
       printf("  \nTIEfuseProg::ERROR - Failed to Build the Golden Image from Input String. \n");
       MF_result[site] = FAIL;
       continue;
   }
  
   // GOLDEN IMAGE 
   ImageToWrite_golden = ImageToWrite;
   ImageToWrite_golden.PrintToHexStr(EfuseGoldenImage, NumBitsInChain[site]);

   //COMPARE GOLDEN IMAGE to ZERO IMAGE
   efusedata.CompareImages(ZeroImage, ImageToWrite_golden, zero_comp_result);
   if (!zero_comp_result) {
       printf("\nERROR: There is no information to program !!!!"); 
       MF_result[site] = FAIL;
       continue;
   }


   // PRE NORMAL READ IMAGE
   if(!efusedata.SetSupply(VddPin, NReadV)) return((tm_rslt)FAIL);
   if(!efusedata.SetSupply(VppPin, NReadV)) return((tm_rslt)FAIL);
   efusedata.Wait(PSDelay);   

   if (!efusedata.ReadChain(ImageFromRead, NReadThrd, NumBitsInChain[site], Serial_OutPin, site))
     return((tm_rslt)FAIL);
   ImageFromRead.PrintToHexStr(EfuseInitialImage,NumBitsInChain[site]);

   // ReadOnly Argument = TRUE
   if(ReadOnly) {
     if (Datalog) {
       printf("\n****************************** Golden Image calculated from solution ***************");
       ImageToWrite_golden.Print();
       printf("\n*********************************** Image Read From eFuse Chain ********************");
       ImageFromRead.Print();
     }
     MF_result[site] = PASS;
   }   
   else { 
    //COMPARE PRE NORMAL READ IMAGE TO ZERO IMAGE
    efusedata.CompareImages(ZeroImage, ImageFromRead, comp_result);
    if (comp_result) {
      PRENR = 20;        
      if (Datalog) {
            printf("\n\nFAIL: Some bits have already been programmed on Efuse Chain %d at PRE-NORMAL READ !!!\n",Chain );
            printf("\nGolden Image in binary:");ImageToWrite_golden.Print();
            printf("Golden Image in Hex: %s\n", EfuseGoldenImage.getSafeString());
            printf("\nNormal Read Image in binary:");ImageFromRead.Print();
            printf("Normal Read Image in Hex: %s\n", EfuseInitialImage.getSafeString());
            printf("\n**************************  Proceed to PRE-MARGIN READ  *************************** \n");
      }
    }  
    else {
      if (Datalog) {
            printf("\n\n*********** No eFuse has been programmed on Efuse Chain %d at PRE-NORMAL READ !!! \n",Chain );
            printf("\nGolden Image in binary:");ImageToWrite_golden.Print();
            printf("Golden Image in Hex: %s\n", EfuseGoldenImage.getSafeString());
            printf("\nNormal Read Image in binary:");ImageFromRead.Print();
            printf("Normal Read Image in Hex: %s\n", EfuseInitialImage.getSafeString());
            printf("\n**************************  Proceed to PRE-MARGIN READ  *************************** \n");
      }    
    }
       
    // PRE-MARGIN READ IMAGE & COMPARE TO ZERO IMAGE 
    if(!efusedata.SetSupply(VddPin, MReadV)) return((tm_rslt)FAIL);
    if(!efusedata.SetSupply(VppPin, MReadV)) return((tm_rslt)FAIL);
    efusedata.Wait(PSDelay);   

    if (!efusedata.ReadChain(ImageFromRead, MReadThrd, NumBitsInChain[site], Serial_OutPin, site))
       return((tm_rslt)FAIL);
    efusedata.CompareImages(ZeroImage, ImageFromRead, comp_result);
    ImageFromRead.PrintToHexStr(EfuseInitialImage, NumBitsInChain[site]);
    PREXParray = ImageToWrite_golden;
    PRERDarray = ImageFromRead;
    NumOfFuseToBlow = ImageToWrite_golden.NumberOfFuse();
    NumOfFusesBlown[iteration] = ImageFromRead.NumberOfFuse();

    if (Datalog) {
      printf("\nGolden Image in binary:");ImageToWrite_golden.Print();
      printf("Golden Image in Hex: %s\n", EfuseGoldenImage.getSafeString());
      printf("Num of eFuses in the Golden Image: %d\n", NumOfFuseToBlow);
      printf("\nMargin Read Image in binary:");ImageFromRead.Print();
      printf("Margin Read Image in Hex: %s\n", EfuseInitialImage.getSafeString());
      printf("Num of eFuses in the Read Image: %d\n", NumOfFusesBlown[iteration]);
    }

    if (comp_result) {  
      PREMR = 21; 
      if (Datalog) printf("\n\nWarning: Some bits have already been programmed on Efuse Chain %d at PRE-MARGIN READ !!! \n", Chain );
    } 
    else {   
      if (Datalog) printf("\n*********** No eFuse has been programmed on Efuse Chain %d at PRE-MARGIN READ !!! \n",Chain );
    }

    if ((PRENR == 20) && (PREMR ==  0)) {EFUSE = 20;} 
    if ((PRENR ==  0) && (PREMR == 21)) {EFUSE = 21;} 
    if ((PRENR == 20) && (PREMR == 21)) {EFUSE = 22;} 

    if (((EFUSE == 20) || (EFUSE == 21) || (EFUSE == 22)) && (ReProg == FALSE)) { 

        if (Datalog) printf("\n\n*************************** FAILED EFUSE PRE-READ !!! ***************************\n" );
        TWPDLDevParm(NumBitsInChain[site], Chainstr, iteration, 
                     NumOfFuseToBlow, NumOfFusesBlown[iteration], 
                     Datalog, TWDatalog, EFUSE, PREXParray, 
                     PRERDarray, PSTXParray, PSTRDarray, PSTMGarray, site);
        MF_result[site] = FAIL;
        continue;

    }   
    else {  
      if (Datalog) printf("\n\n*********************     Proceed to PROGRAM Efuse Chain %d     *********************\n", Chain ); 

        iteration = 1;
            
        while (iteration <= MAXATTEMPTS) {

                /*UpdateWriteImage now returns an int.  -1=error, 0=success, >1 = number of alreadyblownbits - SivaP 01/22/03*/
                int32 returnval = efusedata.UpdateWriteImage( ImageToWrite_golden, ImageFromRead, ImageToWrite);
                NumOfFusesBlown[iteration] = ImageFromRead.NumberOfFuse();

	            if ( returnval != 0) {
	                if (Datalog) printf("\nFAIL:  Couldn't update the write image.  Probably caused\n"
		                                "       by a bit that needs to be a zero, but is already blown.\n"
		                                "                  Exit programming loop !!! \n");
       	            PREMR = 21;
                    if ((PRENR ==  0) && (PREMR == 21)) {EFUSE = 21;} 
                    if ((PRENR == 20) && (PREMR == 21)) {EFUSE = 22;} 
                    TWPDLDevParm(NumBitsInChain[site], Chainstr, (iteration-1), NumOfFuseToBlow, 
                                 NumOfFusesBlown[iteration], Datalog, TWDatalog, EFUSE, 
                                 PREXParray, PRERDarray, PSTXParray, PSTRDarray, PSTMGarray, site);
                    MF_result[site] = FAIL;
                    break;
                }		

                if (!efusedata.UpdateVectors( ImageToWrite, LoadThrd, Serial_InPin)) return((tm_rslt)FAIL);
                // Getting number of Fuses Blown             
                NumOfFusesBlown[iteration] = ImageFromRead.NumberOfFuse();

                if (Datalog) {
                    printf("\n************************************** #of Efuse Try: %d ****************************",iteration);
                    printf("\nImageToWrite_golden:");ImageToWrite_golden.Print();
                    printf("\nImageFromRead:");ImageFromRead.Print();
                    printf("\nImageToWrite:");ImageToWrite.Print();
                    printf("%d of %d Fuses are programmed!!\n",NumOfFusesBlown[iteration], ImageToWrite_golden.NumberOfFuse());
                } 

                // Set VDD and VPP for Loading
                if(!efusedata.SetSupply(VddPin, LoadVdd)) return((tm_rslt)FAIL);
                if(!efusedata.SetSupply(VppPin, LoadVpp)) return((tm_rslt)FAIL);
                efusedata.Wait(PSDelay);  

                result = efusedata.RunPat(LoadThrd);
                if (!result) {
                    EVm_error("TIEfuseProg::ERROR - Running the Efuse Load Pattern\n", __FILE__, __LINE__);
                    MF_result[site] = FAIL;
                    break;
                }

                //Before Program Efuse cell, need to set the VPP to program voltage 
                if(!efusedata.SetSupply(VddPin, ProgVdd)) return((tm_rslt)FAIL);
                if(!efusedata.SetSupply(VppPin, ProgVpp)) return((tm_rslt)FAIL);
                efusedata.Wait(PSDelay);   
          
	            result = efusedata.RunPat(ProgThrd);
                if (!result) {
                    EVm_error("TIEfuseProg::ERROR - Running the Efuse Program Pattern\n", __FILE__, __LINE__);
                    MF_result[site] = FAIL;
                    break;
                }

                //Before Read the Repair Chain, need to set the VDD and VPP to Margin Read Voltage
	            if(!efusedata.SetSupply(VddPin, MReadV)) return((tm_rslt)FAIL);
	            if(!efusedata.SetSupply(VppPin, MReadV)) return((tm_rslt)FAIL);
                efusedata.Wait(PSDelay);   


                result = efusedata.ReadChain(ImageFromRead, MReadThrd, NumBitsInChain[site], Serial_OutPin, site);
                if (!result) {
                    EVm_error("TIEfuseProg::ERROR - Reading value out of chain\n", __FILE__, __LINE__);
                    MF_result[site] = FAIL;
                    break;
                }

if (SIMULATION) { 
   int32 sim[5] = {1,0,1,0,0};
   if (site == 1) ImageFromRead.Write(sim, 5);
}
                efusedata.CompareImages(ImageToWrite_golden, ImageFromRead, comp_result);
                NumOfFuseToBlow = ImageToWrite_golden.NumberOfFuse();
                NumOfFusesBlown[iteration] = ImageFromRead.NumberOfFuse();
                PSTXParray = ImageToWrite_golden;
                PSTPGarray = ImageFromRead; 
  
                if (TWDatalog) {
         
                    EV_String PSTPG;

                    if (NumBitsInChain[site] > 120) {  // convert Efuse Image to Hex arrays
                        PSTPGarray.PrintToHexStr(PSTPG, NumBitsInChain[site]);
                    }
                    else {  // convert Efuse images to string arrays
                        PSTPGarray.PrintToStr(PSTPG, NumBitsInChain[site]);
                    }               
                    
                    char numattempt[5] = "";
                    if (iteration < 10) sprintf(numattempt,"0%d",iteration);
                    else sprintf(numattempt,"%d",iteration); 
                
                    char PSTPGVar[BUFSIZE] = "";
                    sprintf(PSTPGVar,"EFUSE%sPSTPG%s",Chainstr, numattempt); 

                    if (Datalog) printf("EFUSE%sPSTPG%s: %s\n",Chainstr, numattempt, PSTPG.getSafeString()); 

                    int rowindexoffset = (int) lastTWDataType;    
                    evc_Log ControlLog (TWPDLControlName, TRUE);  
                    TWPDLControlData = &ControlLog;
                    evc_Log Log (TWPDLRecordName, TRUE);          
                    TWPDLData = &Log;

                    //Log Testware Data
                    if (TWPDLData->GetMaxColumnIndex() >= evLogDataValue) {  
                       if (atoi(EV_NS(TWPDLControlData->GetValue(evLogDataValue, TWMinimumData+rowindexoffset, site))) == 1) {
                          const char *Units = NULL; int N = 0;
                          boolean r[32]; 

                          r[N++] = LogData(TWPDLData, PSTPGVar, PSTPG.getSafeString(), TWMinimumData, Units, site);

                       } // end if
                    } // end if 

                }  // end TWDatalog
            
                /*UpdateWriteImage now returns an int.  -1=error, 0=success, >1 = number of alreadyblownbits - SivaP 01/22/03*/
                returnval = efusedata.UpdateWriteImage( ImageToWrite_golden, ImageFromRead, ImageToWrite);
	            if ( returnval != 0) {
                    if (Datalog) {        
	                    printf("\nFAIL:  Couldn't update the write image.  Probably caused\n"
		                       "         by a bit that needs to be a zero, but is already blown.\n"
		                       "                    Exit programming loop !!!\n");
                        printf("\nImageFromGolden:");ImageToWrite_golden.Print();
                        printf("ImageFromRead:");ImageFromRead.Print();
                    }
                    EFUSE = 34;
                    TWPDLDevParm(NumBitsInChain[site], Chainstr, iteration, NumOfFuseToBlow, 
                                 NumOfFusesBlown[iteration], Datalog, TWDatalog, EFUSE, 
                                 PREXParray, PRERDarray, PSTXParray, PSTRDarray, PSTMGarray, site);
                    MF_result[site] = FAIL;
                    break;
                }		

                if (comp_result == 0) { 
                    if (Datalog) {        
	                    printf("\n\nPASS:  Read Image from eFuse Chain matches the Golden Image.  Exit programming loop !!!\n");
                        printf("\nImageFromGolden:");ImageToWrite_golden.Print();
                        printf("ImageFromRead:");ImageFromRead.Print();
                    }
                    iteration++; 
                    break; 
                }

                iteration++;

        } // end while loop
    }  // end else 
        

    // POST MARGIN READ & COMPARE TO GOLDEN IMAGE
    if(!efusedata.SetSupply(VddPin, MReadV)) return ((tm_rslt)FAIL);
    if(!efusedata.SetSupply(VppPin, MReadV)) return ((tm_rslt)FAIL);
    efusedata.Wait(PSDelay);   

    if (!efusedata.ReadChain(ImageFromRead, MReadThrd, NumBitsInChain[site], Serial_OutPin, site))
       return((tm_rslt)FAIL); 

if (SIMULATION) {
   int32 sim[5] = {1,1,1,1,0};
   if (site == 1) ImageFromRead.Write(sim, 5);
}

    ImageFromRead.PrintToHexStr(EfuseImage, NumBitsInChain[site]);

    if (Datalog) {
        printf("\n\n***********************  Proceed to POST-MARGIN READ  ***********************\n\n");
        printf("Golden Image in binary:");ImageToWrite_golden.Print();
        printf("Golden Image in Hex: %s\n",EfuseGoldenImage.getSafeString());
        printf("\nPost-Margin Read Image in binary:");ImageFromRead.Print();
        printf("Post-Margin Read Image in Hex: %s\n",EfuseImage.getSafeString());
    }

    efusedata.CompareImages(ImageToWrite_golden, ImageFromRead, comp_result);
    PSTMGarray = ImageFromRead;

    if (comp_result) {
      if (Datalog) printf("\n*********** FAIL: Failed POST-MARGIN READ !!! **************\n\n");
      PSTMR = 31;
    } 
    else {
      if (Datalog) printf("\n*********** PASS: Efuse passed POST-MARGIN READ !!!*********** \n\n" );
    }
        
        
    // POST NORMAL READ  & COMPARE TO GOLDEN IMAGE
    if(!efusedata.SetSupply(VddPin, NReadV)) return ((tm_rslt)FAIL);
    if(!efusedata.SetSupply(VppPin, NReadV)) return ((tm_rslt)FAIL);
    efusedata.Wait(PSDelay);   

    if (!efusedata.ReadChain(ImageFromRead, NReadThrd, NumBitsInChain[site], Serial_OutPin, site))
       return((tm_rslt)FAIL); 

if (SIMULATION) {
   int32 sim[5] = {1,1,1,1,0};
   if (site == 1) ImageFromRead.Write(sim, 5);
}

    ImageFromRead.PrintToHexStr(EfuseImage, NumBitsInChain[site]);

    if (Datalog) {
      printf("\n\n***********************  Proceed to POST-NORMAL READ ***********************\n\n");
      printf("Golden Image in binary:");ImageToWrite_golden.Print();
      printf("Golden Image in Hex: %s\n",EfuseGoldenImage.getSafeString());
      printf("\nPost-Normal Read in binary:");ImageFromRead.Print();
      printf("Post-Normal Read in Hex: %s\n",EfuseImage.getSafeString());
    }
    efusedata.CompareImages(ImageToWrite_golden, ImageFromRead, comp_result);
    NumOfFuseToBlow = ImageToWrite_golden.NumberOfFuse();
    NumOfFusesBlown[iteration-1] = ImageFromRead.NumberOfFuse();
    PSTRDarray = ImageFromRead;

    if (comp_result) {
      PSTNR = 30; 
      if (Datalog) printf("\n*********** FAIL: Failed POST-NORMAL READ !!! **************\n\n");
      if ((PSTNR == 30) && (PSTMR ==  0)) {EFUSE = 30;} 
      if ((PSTNR == 30) && (PSTMR == 31)) {EFUSE = 32;} 
      TWPDLDevParm(NumBitsInChain[site], Chainstr, (iteration-1), NumOfFuseToBlow, 
                   NumOfFusesBlown[iteration-1], Datalog, TWDatalog, EFUSE, 
                   PREXParray, PRERDarray, PSTXParray, PSTRDarray, PSTMGarray, site);
      MF_result[site] = FAIL;
    } 
    else {
      if (Datalog) printf("\n*********** PASS: Passed POST-NORMAL READ !!! ****************\n\n");
      if ((PSTNR ==  0) && (PSTMR == 31)) {
          EFUSE = 31;
          TWPDLDevParm(NumBitsInChain[site], Chainstr, (iteration-1), NumOfFuseToBlow, 
                       NumOfFusesBlown[iteration-1], Datalog, TWDatalog, EFUSE, 
                       PREXParray, PRERDarray, PSTXParray, PSTRDarray, PSTMGarray, site);
          if (Datalog) printf("\n\n********************** FAIL EFUSE POST-READ !!! **********************\n\n" );
          MF_result[site] = FAIL;
      } 
      else {
          TWPDLDevParm(NumBitsInChain[site], Chainstr, (iteration-1), NumOfFuseToBlow, 
                       NumOfFusesBlown[iteration-1], Datalog, TWDatalog, EFUSE, 
                       PREXParray, PRERDarray, PSTXParray, PSTRDarray, PSTMGarray, site);
                       
          if (Datalog) {
              printf("\n\n********************** PASS EFUSE POST-READ !!! **********************" );
              printf("\n\n***** PASS: Efuse Chain %d is successfully programmed at %d iterations !!! ***** \n\n",Chain,(iteration-1));
          }
          MF_result[site] = PASS;
      } // end else   
    } // end else  
   } // end if (ReadOnly)   
 } //Site iterator

 // restore the initial voltage level for each power supply
 for (int pin_counter = 0; pin_counter < VddPin.NumPins(); pin_counter++) {
   Pin = VddPin.GetPgid(pin_counter);
   voltage_ps(Pin, present_vdd_value[pin_counter], (tr_float_t)TR_NO_FLOAT, (tr_float_t)TR_NO_FLOAT, OO_NC, (tr_float_t)TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__);
 }

 // restore the initial voltage level for each power supply
 for (int pin_counter = 0; pin_counter < VppPin.NumPins(); pin_counter++) {
   Pin = VppPin.GetPgid(pin_counter);
   voltage_ps(Pin, present_vpp_value[pin_counter], (tr_float_t)TR_NO_FLOAT, (tr_float_t)TR_NO_FLOAT, OO_NC, (tr_float_t)TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__);
 }

 delete [] present_vdd_value;
 delete [] present_vpp_value;

 //----- Successful completion:
 set_active_sites(EnabledSites, __FILE__, __LINE__, "Imeas_reset");
 EVm_MF_conclusion();
 return(MF_result);

} // TIEfuseProg::Execute */

//------------------------------------------------------------------------------

void TIEfuseProg::StartUp( void ) { } 
// TIEfuseProg::StartUp */

//------------------------------------------------------------------------------
boolean TIEfuseProg::ParamCheck( void )
{

    //Check that we have one and only one inpin, and one and and only one outpin.
    if ((InPin.NumPins() < 1) || (OutPin.NumPins() < 1) || (VddPin.NumPins() < 1) || (VppPin.NumPins() < 1)) {
    	sprintf(EfuseRepError,"TIEfuseProg::ERROR - Need to specify a pin for InPin/OutPin/VddPin/VppPin\n");
	    EVm_error(EfuseRepError, __FILE__, __LINE__);
	    return ((boolean)FALSE);
    }
    if ((InPin.NumPins() > 1) || (OutPin.NumPins() > 1)) {
        sprintf(EfuseRepError,"TIEfuseProg::ERROR - Currently only Serial Efuse circuit is supported.\n"
	                            "Please supply only one pin for InPin and only one pin for OutPin\n");
	    EVm_error(EfuseRepError, __FILE__, __LINE__);
	    return ((boolean)FALSE);
    }
    //Currently compiled for Chain Number.
    if (Chain  == TR_NO_INT) {
	    EVm_error("TIEfuseProg::ERROR - Need to enter Chain Number", __FILE__, __LINE__);
	    return ((boolean)FALSE);
    }

    //Check for Technology aurgument if no power supply levels are entered.   
    if (((VddVoltages.GetNumPoints()== 0) || (VppVoltages.GetNumPoints()== 0)) && (Technology == TR_NO_INT ))
    {
	    EVm_error("TIEfuseProg::ERROR - Need to define Technology or enter the VddVoltages or VppVoltages.", __FILE__, __LINE__);
        return (FALSE);     
    }    

    return ((boolean)TRUE);  

} // TIEfuseProg::ParamCheck */


//------------------------------------------------------------------------------
void TIEfuseProg::Reset( void )
{ } // TIEfuseProg::Reset */

const char* TIEfuseProg::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TIEfuseProg::CompileDate */

//-----------------------TIEfuseData Functions----------------------------------------
TIEfuseData::TIEfuseData ()  { }

//Destructor
TIEfuseData::~TIEfuseData () { }


boolean TIEfuseData::Wait(float delay_value) {
    if (delay_value > 1e-6)  // 1uS or less is less than overhead.
        EVt_delay(delay_value, "", __FILE__, __LINE__);

    // dummy read to force a wait for time delay on the TPA server
    //float time_delay_value = read_float(TTDLY, "YYY", __FILE__, __LINE__);

    return(TRUE);
}


boolean TIEfuseData::SetSupply(evc_Pgid Pin, float value) {

    ev_pintype_states_t types_used;

    (void)pin_type_mix(Pin, types_used,  "Voltage_read_types", __FILE__, __LINE__);
    //ev_multi_float progvalue = value;

    if (types_used.Power) {
        voltage_ps(Pin, (ev_multi_float)value, (tr_float_t)TR_NO_FLOAT, (tr_float_t)TR_NO_FLOAT, OO_NC, (tr_float_t)TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__);
    } else {
	    printf("SetSupply: ERROR - Need to supply a power pin for 'VddPin' and 'VppPin' arguments\n"); 
	    return FALSE;
    }
    return TRUE;
}


boolean TIEfuseData::RunPat(EfuseThreads Pattern_index, boolean Override_fails, int32 Ignore_fail_count) {
//----- Check that A pattern sequence is specified 
        if (EVt_NUMBER_OF_PATTERN_STOPS == 0) {
            EVm_error("PatternSeq entry object is not specified.\n\tYou need to put a valid Pattern Sequence in the entry object", __FILE__, __LINE__);
            return(FALSE);
        }
//----- Check pattern indexes:
        if (EVm_invalid_pattern_index((int32) Pattern_index, TRUE, __FILE__, __LINE__)) {
            EVm_error("This pattern index is not specified.\n", __FILE__, __LINE__);
            return(FALSE);
	    }
        if (!Override_fails) {
            ev_multi_boolean  EVt_test_result = test_patterns((int32) Pattern_index, EV_PATT_NORM, EV_EX_PASS, Ignore_fail_count, TR_NO_FLOAT, evc_RunTime::GetActiveMicroFlowRow(), __FILE__, __LINE__);

        } else {
	        execute_patterns((int32)Pattern_index, TRUE, "Execute", __FILE__, __LINE__);
        }
        return(TRUE);
}


void TIEfuseData::split4vecs(int32 *vec, int32 &tmpint) {
	for (int ii = 0; ii < 4; ii++) vec[ii] = (tmpint >> ((3-ii)*8)) & 0x000000ff;
}
void TIEfuseData::join4vecs(int32 *vec, int32 &tmpint) {
	tmpint = 0;
	for (int ii = 0; ii < 4; ii++) tmpint |= (vec[ii] &0x000000ff) << ((3-ii)*8);
}
void TIEfuseData::split8vecs(int32 *vec, int32 &tmpint) {
	for (int ii = 0; ii < 8; ii++) vec[ii] = (tmpint >> (ii*4)) & 0x0000000f;
}
void TIEfuseData::join8vecs(int32 *vec, int32 &tmpint) {
	tmpint = 0;
	for (int ii = 0; ii < 8; ii++) tmpint |= (vec[ii] &0x0000000f) << (ii*4);
}



void TIEfuseData::CompareImages(FuseImage &Image_golden, FuseImage &Image, int32 &result) 
{
   result = 0; // return match unless we find a bit that doesn't

   for (int32 bit = 0; bit < Image.GetSize(); bit++) { 
     if ((!(Image_golden[bit] & 0x00000001)) && (Image[bit] &  0x00000001)) 
	    result = 1;
     if ((Image_golden[bit] & 0x00000001) && (!(Image[bit] &  0x00000001))) 
	    result = 1;
   }
}
 
 
 
int32 TIEfuseData::UpdateWriteImage(FuseImage &Image_golden, FuseImage &Image_read, FuseImage &Image_write) 
{

  /* Return a 0 if successful, return a -1 if error. */
  /* Otherwise return number of bits that should be low, but are already blown */

  if (Image_golden.GetSize() != Image_read.GetSize() || Image_read.GetSize() != Image_write.GetSize()) {
    sprintf(EfuseRepError, "UpdateWriteImage::ERROR - Not all your fuse images are the same size.\n");
    EVm_error(EfuseRepError, __FILE__, __LINE__);          
    return -1;
  }

  Image_write.Clear(); //Set to all zeroes
 
  int32 size = Image_golden.GetSize();
  int32 alreadyblownbit = 0;
  for (int32 ii= 0; ii < size; ii++) {
    if (!(Image_read[ii] & 0x00000001) && (Image_golden[ii] & 0x00000001)) 
      Image_write[ii] = 0x00000001; 
    if ((Image_read[ii] & 0x00000001) && !(Image_golden[ii] & 0x00000001))
      alreadyblownbit++; //Don't set Image_write, and continue
  }
  return alreadyblownbit;
}


boolean  TIEfuseData::ReadChain(FuseImage &Image, EfuseThreads ReadThread, int32 NumBitsInChain, evc_Pgid OutPin, int32 site) {

  //Check Args 
  if ((&Image == NULL) || (ReadThread < 0) || (ReadThread > EVt_NUMBER_OF_PATTERN_STOPS)) 
    return FALSE;

  EV_Pgid MyOutPin(OutPin);
  ev_ArrayId MyData;
  int32 numexecs = 1;
  ev_multi_int32 nfails = 0;
  EVe_CaptureFails::CFailPacking pack = EVe_CaptureFails::ByPin;

  EV_String PatternName;
  EV_String LabelName(start_label);
  EV_Plid PLID = GetPLID (ReadThread, DefRowInThread, LabelName, PatternName);

  if (PatternName.isEmpty()) {
     sprintf(EfuseRepError,"ReadChain::ERROR - Couldn't find pattern in row %d of thread %d \n"
                           "in the current active pattern sequence.", DefRowInThread, ReadThread);
     EVm_error(EfuseRepError, __FILE__, __LINE__);
     return FALSE; 
  }

  if (!(PLID.Valid())) {
     sprintf(EfuseRepError,"ReadChain::ERROR - Couldn't find label %s in the pattern ' %s ',\n"
                           "in row %d of thread %d in the current active pattern sequence.", 
                           EV_NS(start_label), PatternName.getSafeString(), DefRowInThread, ReadThread);
     EVm_error(EfuseRepError, __FILE__, __LINE__);
     return FALSE; 
  } 

  int32 startcycle = PLID.Cycles();  

  if (capture_all_cycles(MyOutPin, ReadThread, numexecs, pack, 
                         startcycle, NumBitsInChain, nfails, &MyData) < 0) {
     EVm_error("ReadChain:: Call to capture_all_cycles etic failed.\n", __FILE__, __LINE__);
     return(FAIL);
  }

  Image.Set(0); // Sets all words of Image to zero
  
  int len = ( &MyData != NULL) ? MyData.GetNumPoints () : 0; 
  ev_ArrayInt *data = ( &MyData!= NULL) ? MyData.GetIntArray (site) : NULL;
  if (len == 0 || data == NULL) {
      EVm_error("ReadChain:: Length of returned data OR the returned data is empty.\n", __FILE__, __LINE__);
      return FALSE;
  }

  //Copy the data into Image
  int32 numwords = (NumBitsInChain+31)/32;
  for (int32 pin = 0; pin < OutPin.NumPins(); pin++) {
    for (int32 bit = 0; bit < NumBitsInChain; bit++) {
      unsigned32 mask = 0x80000000 >> (bit & 0x1f);
      if (data[((pin*numwords)+(bit>>5))] & mask)
        Image[(pin*NumBitsInChain)+bit] = 1; //If first cycle in pattern is MSB of Image
        //Image[(pin*NumBitsInChain)+(NumBitsInChain-1-bit)] = 1; //If first cycle in pattern is LSB of Image
    }
  }

  return TRUE;
} // TIEfuseData::ReadChain

   

boolean  TIEfuseData::UpdateVectors(FuseImage &Image, EfuseThreads ThreadToUpdate, evc_Pgid InPin) {

  //Check Args 
  if ((&Image == NULL) || (ThreadToUpdate < 0) || (ThreadToUpdate > EVt_NUMBER_OF_PATTERN_STOPS)) 
    return FALSE;

  // Use enVision built-in ev_update_vectors for R12.2 OS and later
  // Get needed info about the pattern 
  EV_String PatternName;
  EV_String LabelName(start_label);
  EV_Plid PLID = GetPLID (ThreadToUpdate, DefRowInThread, LabelName, PatternName);

  if (PatternName.isEmpty()) {
      sprintf(EfuseRepError,"UpdateVectors::ERROR - Couldn't find pattern in row %d of thread %d \n"
                          "in the current active pattern sequence.", DefRowInThread, ThreadToUpdate);
      EVm_error(EfuseRepError, __FILE__, __LINE__);
      return FALSE; 
  }

  if (!(PLID.Valid())) {
      sprintf(EfuseRepError,"UpdateVectors::ERROR - Couldn't find label %s in the pattern ' %s ',\n"
                          "in row %d of thread %d in the current active pattern sequence.", 
                           EV_NS(start_label), PatternName.getSafeString(), DefRowInThread, ThreadToUpdate);
      EVm_error(EfuseRepError, __FILE__, __LINE__);
      return FALSE; 
  } 

  //Copy same data to all sites.
  EV_String StringData;
  Image.PrintToImageStr(StringData);
  ev_multi_int BitsUpdated = -1;
  ev_multi_str ms_data;
  ms_data = StringData;

  //Call the Etic
  ev_multi_boolean retval = ev_update_vectors(ThreadToUpdate, ms_data, PLID, InPin, BitsUpdated);
  ev_SiteIterator Iter (EV_CURTP -> GetActiveSites ());
  for (int32 site = Iter.Start (); !Iter.Done (); site = Iter.Next ())  {
    if (EVt_CONNECTED_TO_TESTER) {
//      7/13/05 - ev_update_vectors returns incorrect BitsUpdated.  
//                Comment out this condition until the ev_update_vectors is fixed.
//      if (BitsUpdated[site] != ms_data[site].length() || (retval[site] == FALSE) ) { 
      if (retval[site] == FALSE) { 
         sprintf(EfuseRepError,"UpdateVectors::ERROR - ev_update_vectors modified %d bits "
                               "in pattern %s. This should be equal to length of data input %d.\n"
                               "Data input was %s.\n", BitsUpdated[site], PatternName.getSafeString(), 
                               ms_data[site].length(), ms_data[site].getSafeString()); 
         EVm_error(EfuseRepError, __FILE__, __LINE__);
         return FALSE;
      }
    }
  }

  return TRUE;
}


boolean TIEfuseData::ParamCheckPatterns(EfuseThreads NReadThrd, EfuseThreads MReadThrd, EfuseThreads LoadThrd, EfuseThreads ProgThrd) {
    //Get the Current Pattern Sequence Object and check that all patterns exist.
    EVO_TIPattern* pat_LV = NULL ;
    EVO_Thread*    thread;
    EVO_PSeq*      PSeq ;

    //char * pseq;
    //pseq = evc_RunTime::GetPatternSequenceName();
    //PSeq = (EVO_PSeq*) TR_FindSymbol(pseq,EV_PAT_SEQ);
    PSeq = EV_CURTP->GetActivePSeq();
    if (PSeq==NULL) {
	   sprintf(EfuseRepError,"TIEfuseData::ERROR - Couldn't find a Default pattern sequence object\n");
	   EVm_error(EfuseRepError, __FILE__, __LINE__);
	   return ((boolean)FALSE);
    }

    //Check NReadThrd
    thread = PSeq->GetThread(NReadThrd);
    if (thread == NULL) {
	   sprintf(EfuseRepError,"TIEfuseData::ERROR - Couldn't find the thread that you specified for normal read\n");
	   EVm_error(EfuseRepError, __FILE__, __LINE__);
	   return ((boolean)FALSE);
    }

    //Check MReadThrd
    thread = PSeq->GetThread(MReadThrd);
    if (thread == NULL) {
	   sprintf(EfuseRepError,"TIEfuseData::ERROR - Couldn't find the thread that you specified for margin read\n");
	   EVm_error(EfuseRepError, __FILE__, __LINE__);
	   return ((boolean)FALSE);
    }
		
    //Check LoadThrd
    thread = PSeq->GetThread(LoadThrd);
    if (thread == NULL) {
	   sprintf(EfuseRepError,"TIEfuseData::ERROR - Couldn't find the thread that you specified for load\n");
	   EVm_error(EfuseRepError, __FILE__, __LINE__);
	   return ((boolean)FALSE);
    }
	
    //Check ProgThrd
    thread = PSeq->GetThread(ProgThrd);
    if (thread == NULL) {
	   sprintf(EfuseRepError,"TIEfuseData::ERROR - Couldn't find the thread that you specified for program\n");
	   EVm_error(EfuseRepError, __FILE__, __LINE__);
	   return ((boolean)FALSE);
    }
    return((boolean)TRUE);
}

          
//-----------------------FuseImage Functions----------------------------------------

//constructor 
FuseImage::FuseImage ()
{
    //minimum size is one, so Word is never NULL
    int32 size = 1;
    Size = size;
    Word = new int32[size];
    for(int ii=0; ii<Size; ++ii) Word[ii] = 0;
}

FuseImage::FuseImage (int32 size)
{
    //minimum size is one, so Word is never NULL
    if (size <= 0) size = 1;
    Size = size;
    Word = new int32[size];
    for(int ii=0; ii<Size; ++ii) Word[ii] = 0; 
}

//Destructor
FuseImage::~FuseImage () 
{ 
    Size = 0;
    delete[] Word;
    Word = NULL;
}

//Re-define (overload) the = operator for FuseImage.  
//Now you can copy entire Fuse Images using 'FuseImage=FuseImage'
FuseImage &FuseImage::operator = (const FuseImage &other)
{
   //If the sizes of the arrays are not identical, make ours the same as the other	
   if (Size != other.Size) {
     Resize(other.Size);
   } 
   int ii;
   for (ii = 0; ii< other.Size; ii++)
        Word[ii] = other.Word[ii];
   return *this;
}

//Re-define (overload) the [] operator for FuseImage.  
//Now you can safely do array operations on FuseImage.  
int32& FuseImage::operator [] (int index)
{
   //Return safe values if a out-of-bounds index is requested.
   int32 safeindex = index;
   if (index > Size) {
      safeindex = Size;
   } else if (index < 0) {
      safeindex = 0;
   } 
   return  Word[safeindex];
}

//Resize is Destructive.  Will clear all existing data
void FuseImage::Resize(int32 newsize) 
{
   if (Size != newsize) {
     if (Word != NULL) {
	    delete [] Word;
	    Word = NULL;
     }
     Size = newsize;
     Word = new int32[Size];
     for(int ii=0; ii<Size; ++ii) Word[ii] = 0; 
   }
}    

int32 FuseImage::GetSize()
{
   return Size;
}

int32 FuseImage::NumberOfFuse() 
{
  int32 NumberOfFusesProgramed =0;
  for (int ii=0; ii<Size; ii++) {
    if(Word[ii] & 0x00000001) {
      NumberOfFusesProgramed++;
    } 
  } 
  return NumberOfFusesProgramed;
}

void FuseImage::Write(int32 *intarray, int32 numwords) 
{
   int32 wordstocopy = (numwords<Size) ? numwords : Size;
   for (int ii=0; ii<wordstocopy; ii++)
     Word[ii]=intarray[ii];
}
void FuseImage::Read(int32 *intarray, int32 numwords) 
{
   int32 wordstocopy = (numwords<Size) ? numwords : Size;
   for (int ii=0; ii<wordstocopy; ii++)
     intarray[ii]=Word[ii];
}
void FuseImage::Set(int32 intval) 
{
   for (int ii=0; ii<Size; ii++)
     Word[ii]=intval;
}

void FuseImage::PrintToImageStr(EV_String& str) {
    EV_String buff;
    for (int ii=0; ii<Size; ++ii) {
        buff = (Word[ii] & 0x1) ? "H" : "L";
        str.concatSprintf("%s", buff.getSafeString());
    }
}

void FuseImage::Print() {
     
   int32 numbits = ((Size+63)/64)*64; //Round up
   for (int ii=0; ii<numbits; ii++) {
     int word = ((((numbits/64)-1)-(ii/64))*2);
     if (!(ii%64)) fprintf(stdout, "\nWord[%2.2d | %2.2d]:\t ",word+1, word);
     else if (!(ii%32)) fprintf(stdout," - ");
     if ((numbits-ii) > Size)
	fprintf(stdout,"%c", 'x');
     else 
	fprintf(stdout,"%1.1x", ((Word[Size-(numbits-ii)] & 0x00000001)));
   }
   fprintf(stdout,"\n");
}

void FuseImage::PrintToHexStr(EV_String& str, int32 strlngth) {
  int32 tmpword = 0;
  if (strlngth > 0) {
    int32 numbits = ((Size+63)/64)*64; //Round up
    str = "";
    for (int ii=0;ii<numbits;tmpword=0) {
      for (int jj=0;jj<32;jj++,ii++) { 
	    if ((numbits-ii) <= Size) {
            tmpword |= (Word[Size-(numbits-ii)] & 0x00000001) << (31-jj);
        }
      }
      str.concatSprintf("%x-", tmpword);
    }
    //Remove the trailing '-' and add a '\n'
    int pos = str.locate('-', 0, 1);
    if(pos >= 0) str.truncate(pos);
  }
}

void FuseImage::PrintToStr(EV_String& str, int strsize) {
  int ii = 0;
  EV_String buff;
  
  for (ii=0; ((ii<Size) && (ii<strsize)); ii++) {
    buff = (Word[ii] & 0x1) ? "1" : "0";
    str.concatSprintf("%s", buff.getSafeString());
  }
}

void FuseImage::Clear() 
{
  for (int ii=0;ii<Size;ii++) Word[ii]=0;
}

void FuseImage::Swizzle(int32 NumBits) {

  if (!NumBits) return;

  int32 *other = new int32[Size];
  int32 index, ii;
  for (ii=0;ii<Size;ii++) {
    if ((ii+NumBits) < 0) 
      index = Size+(ii+NumBits);
    else if ((ii+NumBits) > Size-1) 
      index = (ii+NumBits)-Size;
    else  
      index = (ii+NumBits);

    other[index] = Word[ii];
  }
  for (ii=0;ii<Size;ii++) {
    Word[ii] = other[ii];
  }
  delete[] other;
}

      
void FuseImage::Flip() {
  int32 *other = new int32[Size];
  int32 ii;
  for (ii=0;ii<Size;ii++) {
    other[Size-1-ii] = Word[ii];
  }
  for (ii=0;ii<Size;ii++) {
    Word[ii] = other[ii];
  }
  delete[] other;
}



//-------------------End Local Functions----------------------------------------

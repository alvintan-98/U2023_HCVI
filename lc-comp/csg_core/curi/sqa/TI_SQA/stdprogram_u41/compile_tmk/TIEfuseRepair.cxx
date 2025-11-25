/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIEfuseRepair.cxx                
        VERSION NO.     : 1.30
        FILE CREATED    : 11/29/12 14:31:34
        PREVIOUS DELTA  : 09/26/08 14:39:18
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIEfuseRepair.cxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIEfuseRepair.cxx                ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     04/09/03    First release of TIEfuseRepair to    ***/
/***                            standard program.                    ***/
/***  hho   1.2     05/22/03    Add the declarations for InPin in    ***/
/***                            UpdateVectors function and Outpin in ***/
/***                            ReadChain function.                  ***/
/***  hho   1.3     05/30/03    Change the input argument variable   ***/
/***                            names:                               ***/
/***                              From                To             ***/
/***                        NumberOfBitsInChain       NumBitsInChain ***/
/***                        FuseChainConfigFile       ChainInfoFile  ***/
/***                        PatternForRead            NReadThrd      ***/
/***                        StartVectorForRead        NReadStCycle   ***/
/***                        PatternForMarginRead      MReadThrd      ***/
/***                        StartVectorForMarginRead  MReadStCycle   ***/
/***                        PatternForLoad            LoadThrd       ***/
/***                        StartVectorForLoad        LoadStVec      ***/
/***                        PatternForProg            ProgThrd       ***/
/***                        InPin                     InPin          ***/
/***                        OutPin                    OutPin         ***/
/***                        VddPin                    VddPin         ***/
/***                        VppPin                    VppPin         ***/
/***                        MReadVdd                  MReadV         ***/
/***                        MReadVpp                  NReadV         ***/
/***                        ReadVdd                   LoadVdd        ***/
/***                        ReadVpp                   LoadVpp        ***/
/***                        LoadVdd                   ProgVdd        ***/
/***                        LoadVpp                   ProgVpp        ***/
/***                        ProgVdd                   ReadOnly       ***/
/***                        ProgVpp                   Datalog        ***/
/***                        Read_Only                                ***/
/***                        Data_Log                                 ***/
/***  hho   1.4     06/30/03    In the ReadChain, UpdateWriteImage,  ***/
/***                            and ParamCheck function:             ***/
/***                            1. Add "-1" to bring the odd         ***/
/***                            FirstVector to an even number and    ***/ 
/***                            divisible by 8 due to the offset by 1***/
/***                            in the FALOG and cycle number. Note: ***/
/***                            FALOG starts at 0 where cycle number ***/
/***                            starts at 1.                         ***/
/***                            2. Change to make all the firstvector***/
/***                            divisible by 8.                      ***/ 
/***  hho   1.5     08/06/03    Update the flow of the Efuse         ***/
/***                            Pre-Read, programming and post-read. ***/ 
/***                            Add TWPDL sends in order to send     ***/ 
/***                            efuse images and data to testware    ***/ 
/***                            Add TWDatalog to enable testware send***/ 
/***                            when TWDatalog = TRUE.               ***/ 
/***                            If num of bits in chain > 120, send  ***/ 
/***                            efuse images to testware in HexStr   ***/ 
/***                            otherwise send efuse image in form of***/ 
/***                            0 or 1 strings.                      ***/ 
/***                            Add inttostr and PrintoStr functions ***/ 
/***                            Add Technology's default power       ***/ 
/***                            supply levels.                       ***/ 
/***                            Add Chain number                     ***/ 
/***                            Remove unused UpdateSpec function    ***/ 
/***  hho   1.6     11/21/03    Remove inttostr function and use the ***/
/***                            sprintf function instead.            ***/
/***                            Initialize the Efuse array with empty***/
/***                            strings to prevent the junk outputs  ***/
/***                            during simulation.                   ***/
/***  hho   1.7     12/01/03    Update the default Vdd and Vpp levels***/
/***                            to C035EfusePgmSpec_V3p0.            ***/
/***  dvo   1.8     03/29/04    Fixes for R6 compiler                ***/
/***  dvo   1.9     04/01/04    Change loop variable decs to maintain***/
/***                            R6 and pre-R6 compatibility          ***/
/***  hho   1.10    04/06/04    Modify to print out verbose msg to   ***/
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
/***  hho   1.11    04/08/04    Change MAXNUMBITS in the             ***/
/***                            EVe_ResponseDataReceive call to      ***/
/***                            NumBitsInChain.                      ***/
/***                            Add NumCycles argument to the        ***/
/***                            ReadChain function.                  ***/
/***  hho   1.12    04/08/04    Change NumCycles in ReadChain function */
/***                            to NumBitsInChain.                   ***/
/***  hho   1.13    04/29/04    Added the strsize argument to the    ***/
/***                            PrintToStr function;                 ***/
/***                            Updated the ReadChain function to copy */
/***                            correct data into the image;         ***/
/***                            Delete unused variable, MAXWORDS.    ***/
/***  hho   1.14    07/20/04    Added "break" to EV_Repairable case &***/
/***                            correct the printout of REPAIRABLE to***/
/***                            NON-REPAIRABLE in the                ***/
/***                            AssignRepairElements function.       ***/
/***  hho   1.15    07/20/04    Correct the error msg in the         ***/   
/***                            ReadChainInfoFile.                   ***/
/***  hho   1.16    08/02/05    Use TWPDL functions to send data to  ***/   
/***                            testware.                            ***/
/***                            Use EV_String instead of char to     ***/
/***                            define Efuse variables, str variables***/
/***                            in PrintToHexStr and PrintToStr.     ***/
/***                            Add NumBitsInChain argument to the   ***/
/***                            UpdateVectors function.              ***/
/***                            Use NumBitsInChain to define the size***/
/***                            of the fuse images.                  ***/
/***                            Correct iteration in AFUSE.          ***/
/***                            Use for loop instead of memset to    ***/
/***                            initialize the FuseImages.           ***/
/***  hho   1.17    08/16/05    Correct the # of sprintf arguments   ***/   
/***                            within the UpdateVectors function.   ***/
/***  hho   1.18    08/23/05    Add getSafeString to where the printf***/   
/***                            statements with EV_String variables. ***/
/***  hho   1.19    09/07/05    Change the use of DATALOG to Datalog.***/   
/***  hho   1.20    09/21/05    This version is supported by         ***/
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
/***                            Add PrintToImageStr function.        ***/   
/***  dvo   1.21    09/27/05    Include TWPDLGlobals.hxx             ***/
/***  hho   1.22    03/01/07    Remove EVe_ResponseDataReceive func. ***/
/***                            call & use capture_all_cycles etic   ***/
/***                            for all tester types.                ***/
/***                            Remove FirstCycle argument from the  ***/
/***                            ReadChain function.                  ***/
/***                            Add initial pattern execution for    ***/
/***                            Pre-Normal & Pre_Margin read patterns***/
/***                            Update the string handling in funcs. ***/
/***                            PrintToImageStr, PrintToHexStr &     ***/
/***                            PrintToStr.  Use concatSprintf instead**/
/***                            of "+=".                             ***/
/***                            This version support R14 OS & later. ***/
/***  hho   1.23    03/02/07    Add getSafeString to concatSprintf & ***/
/***                            use %s instead of %c in              ***/
/***                            PrintToImageStr & PrintToStr func.   ***/
/***  hho   1.24    04/13/07    Add error messages when expected     ***/ 
/***                            label is missing from test pattern.  ***/ 
/***  hho   1.25    04/16/07    Declare & Initialize RowInThread var ***/ 
/***                            in ReadChain function.               ***/ 
/***  hho   1.26    05/30/07    Remove 0V PS setup for NRead & MRead ***/
/***                            initial pattern executions.          ***/
/***  hho   1.27    05/31/07    Add get_voltage_ps of VDDPin & VPPPin***/
/***                            from level object & re-setup these   ***/
/***                            levels before exit test method.      ***/
/***  hho   1.28    05/31/07    Correct the SetSupply function call  ***/
/***                            before exit test method.             ***/
/***  hho   1.29    07/31/07    Use pin counter loop to store the    ***/
/***                            voltage level & current clamp/range  ***/
/***                            for each supply pin defined in VddPin***/
/***                            & VppPin arguments. Restore these    ***/
/***                            supply pins to their own initial     ***/
/***                            voltage levels.                      ***/
/***  hho   1.30    09/26/08    To properly handle the single-pin    ***/
/***                            pingroup in R15.2 OS, use NumPins()  ***/
/***                            to determine number of pin(s) & use  ***/
/***                            EVt_next_pin to get 1st pin in a     ***/
/***                            single-pin pingroup for InPin &      ***/
/***                            OutPin arguments.                    ***/
/***********************************************************************/
  
// ****************************************************************************
// * This routine is supported by enVision R14.x.x OS and later
// *
// * Module : TIEfuseRepair.cxx
// * Purpose: Used for Programming Efuse chains associated with repairing memories.
// *          on a device.  
// * Dependencies: Requires evS_RedundancyContainer RedundancyInfo which contains
// *               redundancy solutions.
// * TESTER MODEL: LTX FUSION VX250/VX500/VX4/EX 
// *
// * Revision History:
// * SivaP       01/30/02        Created for TI By LTX 
// * SivaP       12/19/02        Prepped for release to TIStdprogram
// * HongHo      05/22/03        Add the declarations for InPin in UpdateVectors 
// *                             function and Outpin in ReadChain function.
// * HongHo      05/30/03        Change the input argument variable names.
// * HongHo      06/30/03        In the ReadChain, UpdateWriteImage, and 
// *                             ParamCheck function: 
// *                             1. Add "-1" to bring the odd FirstVector to 
// *                             an even number and divisible by 8 due to the 
// *                             offset by 1 in the FALOG and cycle number. 
// *                             Note: FALOG starts at 0 where cycle number 
// *                             starts at 1.  
// *                             2. Change to make all the firstvector divisible by 8.                               
// * HongHo      08/06/03        Update the flow of the Efuse Pre-Read, programming 
// *                             and post-read. 
// *                             Add TWPDL sends in order to send efuse images 
// *                             and data to testware.
// *                             Add TWDatalog to enable testware send when TWDatalog = TRUE.  
// *                             If num of bits in chain > 120, send efuse images to 
// *                             testware in HexStr otherwise send efuse image in form of 
// *                             0 or 1 strings. 
// *                             Add inttostr and PrintoStr functions 
// *                             Add Technology's default power supply levels.  
// *                             Add Chain number   
// *                             Remove unused UpdateSpec function.
// * HongHo      11/21/03        Remove inttostr function and use the sprintf function instead.
// *                             Initialize the Efuse array with empty strings to prevent the 
// *                             junk outputs during simulation. 
// * HongHo      12/01/03        Update the default Vdd and Vpp levels to C035EfusePgmSpec_V3p0.
// * dvo         03/29/04        Fixes for R6 compiler    
// * dvo         04/01/04        Change loop variable decs to maintain R6 and pre-R6 compatibility
// * HongHo      04/06/04        Modify to print out verbose msg to Dataviewer only  
// *                             when Datalog input argument is set to TRUE.
// *                             Change PSDelay from 0.5 to 0.01.
// *                             Update the VX4 support using etic in the stand-alone function. 
// *                             Remove the requirement of divisible by 8. 
// *                             Pattern can be either CPM or DPM. 
// *                             This function is using LVPat version support in 
// *                             R11.1.x OS and later. 
// *                             Change the Print function from "...,word,word-1);" to 
// *                             "...,word+1,word);".
// * HongHo      04/08/04        Change MAXNUMBITS in the EVe_ResponseDataReceive call to NumBitsInChain.  
// *                             Add NumCycles argument to the ReadChain function. 
// * HongHo      04/08/04        Change NumCycles in ReadChain function to NumBitsInChain.  
// * HongHo      04/29/04        Added the strsize argument to the PrintToStr function.
// *                             Updated the ReadChain function to copy correct data into the image.
// *                             Delete unused variable, MAXWORDS.
// * HongHo      07/20/04        Added "break" to EV_Repairable case & correct the printout of 
// *                             REPAIRABLE to NON-REPAIRABLE in the AssignRepairElements function.  
// * HongHo      08/02/05        Use TWPDL functions to send data to testware. 
// *                             Use EV_String instead of char to define Efuse variables, 
// *                             str variables in PrintToHexStr and PrintToStr. 
// *                             Add NumBitsInChain argument to the UpdateVectors function.  
// *                             Use NumBitsInChain to define the size of the fuse images. 
// *                             Correct iteration in AFUSE. 
// *                             Use for loop instead of memset to initialize the FuseImages. 
// * HongHo      08/16/05        Correct the # of sprintf arguments within the UpdateVectors function. 
// * HongHo      08/23/05        Add getSafeString to where the printf statements with EV_String 
// *                             variables. 
// * HongHo      09/07/05        Change the use of DATALOG to Datalog.
// * HongHo      09/21/05        This version is supported by R12.2.x OS and later only.           
// *                             Remove the include of TWPDLGlobals.hxx & TWPDLexterns.cxx. 
// *                             Remove the extern functions and include TIFuseFarmSupport.hxx.       
// *                             Add the include of TWPDLexterns.hxx, EVe_UpdateVectors.hxx                
// *                             & EVe_CaptureFails.hxx.              
// *                             Add enVision built-in etic ev_update_vectors to UpdateVector func.
// *                             Use the local GetPLID function to get the PLID data for ev_update_vectors  
// *                             input argument.                      
// *                             Hardcode the start_label with "Start_eFuse". This change requires  
// *                             Efuse pattern used in the ev_update_vectors to have "Start_eFuse" label.                 
// *                             Remove LOAD_REF_VEC variable.        
// *                             Update UpdateVectors func to use ev_update_vector etic.               
// *                             Add capture_all_cycles call for VX4 & EX support in ReadChain func.  
// *                             Use EVeResponseDataReceive call only on VX250 and VX500 testers in        
// *                             ReadChain func.
// *                             Update PrintToHexStr function.
// *                             Add PrintToImageStr function.
// * HongHo      03/01/07        Remove EVe_ResponseDataReceive func. call & use 
// *                             capture_all_cycles etic for all tester types.
// *                             Remove FirstCycle argument from the ReadChain function.
// *                             Add initial pattern execution for 
// *                             Pre-Normal & Pre_Margin read patterns.
// *                             Update the string handling in funcs. PrintToImageStr,
// *                             PrintToHexStr & PrintToStr.  Use concatSprintf instead of "+=".
// *                             This version support R14 OS & later.
// * HongHo      03/02/07        Add getSafeString to concatSprintf & use %s instead of %c 
// *                             in PrintToImageStr & PrintToStr functions.
// * HongHo      04/13/07        Add error messages when expected label is missing
// *                             from test pattern.
// * HongHo      04/16/07        Declare & Initialize RowInThread var in ReadChain function.
// * HongHo      05/30/07        Remove 0V PS setup for NRead & MRead initial pattern executions.
// * HongHo      05/31/07        Add get_voltage_ps of VDDPin & VPPPin from level object & 
// *                             re-setup these levels before exit test method.
// *                             Correct the SetSupply function call before exit test method.           
// * HongHo      07/31/07        Use pin counter loop to store the voltage level & 
// *                             current clamp/range for each supply pin defined in VddPin
// *                             & VppPin arguments. Restore these supply pins to their own 
// *                             initial voltage levels.
// *                             This change is needed to handle with case of more than one 
// *                             power supply pin used in VddPin & VppPin having different IccMax.
// * HongHo      09/26/08        To properly handle the single-pin pingroup in R15.2 OS, use NumPins()
// *                             to determine number of pin(s) & use EVt_next_pin to get 1st pin in a
// *                             single-pin pingroup for InPin & OutPin arguments.
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "TIEfuseRepair.hxx"
#include "TIEfuseRepair.mid"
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

#undef  BUFSIZE  
#define BUFSIZE  2048
#define TRUTH(A,B)
#define TOKENS                  " |'`\n\r\t,"


#undef  MAXNUMBITS 
#define MAXNUMBITS 1024 // Maximum # of bits in a chain
#define start_label "Start_eFuse"  
#define MAXELEMENTS 1024 //Assume at least three bits to represent and element 
			 //And one for the e3nable bit, this would be a 4K efuse chain...

char EfuseRepError[BIGBUFSIZE];
EV_String EfuseImage;
EV_String EfuseGoldenImage;
EV_String EfuseInitialImage;
char EfuseReadImage[MAXATTEMPTS][BUFSIZE];
int32 NumOfFusesBlown[MAXATTEMPTS];
int32 NumOfFuseToBlow = 0;
typedef int32 EfuseThreads;


//Here's how we get our repair info. This Container is filled during redundancy 
//Executions, and read here.  We will use this info to feed the chain.          
extern evS_RedundancyContainer RedundancyInfo;

//-----------------------Local Object declarations----------------------------------------

struct Element {
        int32 bmid;
        int32 block;
        int32 bits;
        EV_RedunSolType type;
        int32 value;
        int32 orderofenable;

        //Constructor  - clears itself upon declaration
        Element(): bmid(-1), value(-1), bits(0), type(EVM_ColSoln), block(-1), orderofenable(1) { };
 
        //Also we can manually clear it ourselves
        void Zap() {
	        bmid = -1, value = -1; bits=0; type=EVM_ColSoln; block=-1; orderofenable=1;
	    };

        //Keep config info, and just clear the assigned soln
        void ClearSoln() {
            value = -1;
        };
};

class FuseImage 
{
  public:
   //Constructors and Destructor
    FuseImage ();
    FuseImage (int32 size);
   ~FuseImage () ;

    FuseImage &operator = (const FuseImage &other);
    int32 &operator [] (int index);

    void  Resize(int32 newsize) ;
    int32 GetSize();
    int32 NumberOfFuse() ;
    void  Write(int32 *intarray, int32 numwords) ;
    void  Read(int32 *intarray, int32 numwords) ;
    void  Set(int32 intval) ;
    void  PrintToImageStr(EV_String& str);
    void  Print() ;
    void  PrintToHexStr(EV_String &str, int32 strlngth);
    void  PrintToStr(EV_String &str, int strsize);
    void  Clear() ;
    void  Swizzle(int32 NumBits) ;
    void  Flip() ;
    
  private:
    int32 *Word;
    int32 Size;
};

class TIEfuseData
{
   public:

      TIEfuseData ();
      ~TIEfuseData () ;

      boolean Wait(float delay_value);
      boolean SetSupply(evc_Pgid Pin, float value) ;
      boolean RunPat(EfuseThreads Pattern_index, boolean Override_fails = TRUE, int32 Ignore_fail_count = 0) ;
      void split4vecs(int32 *vec, int32 &tmpint) ;
      void join4vecs(int32 *vec, int32 &tmpint) ;
      void split8vecs(int32 *vec, int32 &tmpint) ;
      void join8vecs(int32 *vec, int32 &tmpint) ;
      void CompareImages(FuseImage &Image_golden, FuseImage &Image, int32 &result) ;
      int32 UpdateWriteImage(FuseImage &Image_golden, FuseImage &Image_read, FuseImage &Image_write) ;
      boolean ReadChain(FuseImage &Image, EfuseThreads ReadThread, int32 NumBitsInChain, evc_Pgid OutPin, int32 site) ;
      boolean UpdateVectors(FuseImage &Image, EfuseThreads ThreadToUpdate, int32 RowInThread, evc_Pgid InPin, int32 NumBitsInChain) ;
      int32 ReadChainInfoFile(char * ChainInfoFile, Element * ElementInfo, int32 maxelems, int32 bitsinchain, boolean Datalog) ;
      int32 CheckForChange () const;
      int32 FindBitMapId (const char *name);
      boolean ParamCheckPatterns(EfuseThreads NReadThrd, EfuseThreads MReadThrd, EfuseThreads LoadThrd, EfuseThreads ProgThrd) ;
      boolean AssignRepairElements(int32 site, Element * ElementInfo, boolean Datalog) ;
      boolean BuildImage(FuseImage &Image, Element * ElementInfo) ;

   private:

      int			      NumCols;
      int			      NumRows;
      int			      NumBitsForColRep;
      int			      NumBitsForRowRep;
      int32			      NumElems;
      int32			      MaxColGroup;
      int32			      MaxRowGroup;
      int32			      BId;
      char			      FullPath[BUFSIZE];
      int32			      TimeStamp;
      int32			      slicecoldim;
      int32			      slicerowdim;
      int32			      colspercolrep;
      int32			      rowsperrowrep;
};  

boolean TWPDLDevParm (int NumBitsInChain, char* Chainstr, int AFUSE, int NFUSE, int GFUSE, boolean Datalog,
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
tm_rslt TIEfuseRepair::Execute( void ){    
       
if (!EVt_MF_initialization((evm_BaseMFMethod*)this, TM_FUNCTIONAL, "TIEfuseRepair")) 
    return(PARAM_FAIL);

 int32 comp_result, zero_comp_result;
 int32 *error_flag = NULL;
 // TWPDL variables
 int   PRENR   = 0;
 int   PREMR   = 0;
 int   PSTNR   = 0;
 int   PSTMR   = 0;
 int   EFUSE   = 0;
 int   iteration = 0;      
 boolean result = TRUE;    
 TIEfuseData efusedata;

    FuseImage ZeroImage(NumBitsInChain) , ImageFromRead(NumBitsInChain),
           ImageToWrite(NumBitsInChain), ImageToWrite_golden(NumBitsInChain),
           PREXParray(NumBitsInChain), PRERDarray(NumBitsInChain), PSTXParray(NumBitsInChain), 
           PSTRDarray(NumBitsInChain), PSTMGarray(NumBitsInChain), PSTPGarray(NumBitsInChain);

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
 

    /* Parse the Image file and configure ElementInfo Array      */ 
    /* With Available Element information and where each element */ 
    /* maps into the Fuse Chain                                  */ 
    Element ElementInfo[MAXELEMENTS]; //Should be way more than enough.
    if (efusedata.ReadChainInfoFile(ChainInfoFile, ElementInfo, MAXELEMENTS, NumBitsInChain, Datalog) == -1) {
	    EVm_error("ReadChainInfoFile Failed\n", __FILE__, __LINE__);
	    return (tm_rslt)PARAM_FAIL; 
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
    if (NReadV==TR_NO_FLOAT) { 
        if ((Technology == 0) || (Technology == 1)) NReadV = 2;     // C035.1 and C035.1Notch
        else NReadV = 1.8;                                          // C035.A
    }         
    if (MReadV==TR_NO_FLOAT) { 
	    if ((Technology == 0) || (Technology == 1)) MReadV = 1.2;   // C035.1 and C035.1Notch
        else MReadV = 1.0;                                          // C035.A
    }
    if (LoadVdd==TR_NO_FLOAT) { 
        if ((Technology == 0) || (Technology == 1)) LoadVdd = 1.5;  // C035.1 and C035.1Notch
        else LoadVdd = 1.2;                                         // C035.A
    }
    if (LoadVpp==TR_NO_FLOAT) { 
        if ((Technology == 0) || (Technology == 1)) LoadVpp = 1.5;  // C035.1 and C035.1Notch
        else LoadVpp = 1.2;                                         // C035.A
    }   
    if (ProgVdd==TR_NO_FLOAT) { 
        if ((Technology == 0) || (Technology == 1)) ProgVdd = 2.5;  // C035.1 and C035.1Notch
        else ProgVdd = 2.0;                                         // C035.A
    }
    if (ProgVpp==TR_NO_FLOAT) { 
        if ((Technology == 0) || (Technology == 2)) ProgVpp = 3.1;  // C035.1 and C035.A
        else ProgVpp = 3.2;                                         // C035.1Notch 
    }              


    /* We'll have to do all this once per site.                                    */
    ev_SiteInfo EnabledSites = EV_CURTP->GetActiveSites();
    ev_SiteIterator Iter (EnabledSites);
    ev_SiteNumber   site;
    evc_Pgid Serial_InPin = EVt_next_pin(InPin, 0);
    evc_Pgid Serial_OutPin = EVt_next_pin(OutPin, 0);

    for (site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {

     char Chainstr[5] = "";  
     if (Chain < 10) sprintf(Chainstr,"0%d",Chain);
     else sprintf(Chainstr,"%d",Chain);


     /* Need an image with all zeroes. ZeroImage should have been clear */
     /* upon initialization, but someone may have messed with it since then*/ 
     ZeroImage.Clear();

     // Initialize efuse arrays
     PREXParray.Set(0);
     PRERDarray.Set(0);
     PSTXParray.Set(0);
     PSTRDarray.Set(0);
     PSTMGarray.Set(0);
     PSTPGarray.Set(0);

     if (Datalog) printf("\n\n............... TIEfuseRepair :: STARTING EFUSE REPAIR for Site %d ......................\n", site);

      /* Assign the proper repairs to the proper repair elements */
      if (efusedata.AssignRepairElements(site, ElementInfo, Datalog) == FALSE) {
      //Method executed fine.  Just that this die is not-repairable, or it's nominal
        if (Datalog) printf("Couldn't get repair data.  Perhaps this die/site not-repairable or nominal\n");
        return (tm_rslt)PASS; 
      }

      /* Build the image to write from the assigned elements above*/
      if (efusedata.BuildImage(ImageToWrite, ElementInfo) == FALSE) {
        //If we couldn't build and image, then we failed.
        return (tm_rslt)FAIL;
      }

      // GOLDEN IMAGE 
      ImageToWrite_golden = ImageToWrite;
//ImageToWrite_golden.Set(15);  
      ImageToWrite_golden.PrintToHexStr(EfuseGoldenImage, NumBitsInChain);


      // PRE NORMAL READ IMAGE
      if(!efusedata.SetSupply(VddPin, NReadV)) return((tm_rslt)FAIL);
      if(!efusedata.SetSupply(VppPin, NReadV)) return((tm_rslt)FAIL);
      efusedata.Wait(PSDelay);   

      efusedata.ReadChain(ImageFromRead, NReadThrd, NumBitsInChain, Serial_OutPin, site);
// ImageFromRead.Set(15);    
      ImageFromRead.PrintToHexStr(EfuseInitialImage, NumBitsInChain);

      if (ReadOnly) {
         if (Datalog) {
             printf("\n****************************** Golden Image calculated from solution ***************");
             ImageToWrite_golden.Print();
             printf("\n*************************************** Image Read From Fuses **********************");
             ImageFromRead.Print();
         }
         return (tm_rslt)PASS;
      }   

      if (Datalog) {
          printf("After processing repair data from Redundancy, came up with the following image to blow...\n");
          printf("\nGolden Image in binary:");ImageToWrite_golden.Print();
          printf("Golden Image in Hex: %s\n", EfuseGoldenImage.getSafeString());
          printf("\nNormal Read Image in binary:");ImageFromRead.Print();
          printf("Normal Read Image in Hex: %s\n", EfuseInitialImage.getSafeString());
      }

      //COMPARE GOLDEN IMAGE to ZERO IMAGE
      efusedata.CompareImages(ZeroImage, ImageToWrite_golden, zero_comp_result);
      if (!zero_comp_result) {
        if (Datalog) printf("\nWARNING: There is no information to program. Must be a Nominal Die!!!!"); 
        return (tm_rslt)PASS;
      }

      //COMPARE PRE NORMAL READ IMAGE TO ZERO IMAGE
      efusedata.CompareImages(ZeroImage, ImageFromRead, comp_result);
      if (comp_result) {
        if (Datalog) printf("\n\nFAIL: Some bits have already been programmed on this Die at PRE-NORMAL READ !!!\n" );
        PRENR = 20;
      }
      else {
        if (Datalog) printf("\n\n*********** No Fuse has been programmed at PRE-NORMAL READ --> Proceed to PRE_MARGIN READ *********** \n" );
      }    
        
      // PRE MARGIN READ IMAGE
	  if(!efusedata.SetSupply(VddPin, MReadV)) return((tm_rslt)FAIL);
	  if(!efusedata.SetSupply(VppPin, MReadV)) return((tm_rslt)FAIL);
      efusedata.Wait(PSDelay);   

      efusedata.ReadChain(ImageFromRead, MReadThrd, NumBitsInChain, Serial_OutPin, site);
// ImageFromRead.Set(15);    
      ImageFromRead.PrintToHexStr(EfuseInitialImage, NumBitsInChain);
      if (Datalog) {
        printf("\nMargin Read Image in binary:");ImageFromRead.Print();
        printf("Margin Read Image in Hex: %s\n", EfuseInitialImage.getSafeString());
      }

      PREXParray = ImageToWrite_golden;
      PRERDarray = ImageFromRead;
      NumOfFuseToBlow = ImageToWrite_golden.NumberOfFuse();
      NumOfFusesBlown[iteration] = ImageFromRead.NumberOfFuse();

      // COMPARE PRE MARGIN READ TO ZERO IMAGE
      efusedata.CompareImages(ZeroImage, ImageFromRead, comp_result);
      if ((!comp_result) && (PRENR == 20)) { 
        if (Datalog) { 
           printf("\n\nFAIL: Fuse Image is blank at PRE-MARGIN READ but some bits" 
                       " have already been programmed on this Die at PRE-NORMAL READ !!! ***********\n" );
           printf("********************** FAILED EFUSE PRE-READ !!! **********************\n" );
        }
        EFUSE = 20; 
        TWPDLDevParm(NumBitsInChain, Chainstr, iteration, NumOfFuseToBlow, 
                     NumOfFusesBlown[iteration], Datalog, TWDatalog, EFUSE, 
                     PREXParray, PRERDarray, PSTXParray, PSTRDarray, PSTMGarray, site);
        return (tm_rslt)FAIL;
      }   
      if (comp_result)  {
        if (Datalog) { 
           printf("\n\nFAIL: Some bits have already been programmed on this Die at PRE-MARGIN READ !!!!\n" );
           printf("\n********** FAIL EFUSE PRE NORMAL or MARGIN READ !!! ********** \n" );
        }
        PREMR = 21;
        if ((PRENR ==  0) && (PREMR == 21)) {EFUSE = 21;} 
        if ((PRENR == 20) && (PREMR == 21)) {EFUSE = 22;} 
        TWPDLDevParm(NumBitsInChain, Chainstr, iteration, NumOfFuseToBlow, NumOfFusesBlown[iteration], 
                     Datalog, TWDatalog, EFUSE, PREXParray, PRERDarray, PSTXParray,
                     PSTRDarray, PSTMGarray, site);
        return (tm_rslt)FAIL;     
      }                
      if ((!comp_result) && (PRENR == 0)) {  
        if (Datalog) printf("\n\n*********** No Fuse has been programmed at PRE-NORMAL/MARGIN READ --> Proceed to PROGRAM Efuses **********\n" );

        iteration = 1;
       
        while(iteration <= MAXATTEMPTS) {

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
                    TWPDLDevParm(NumBitsInChain, Chainstr, (iteration-1), NumOfFuseToBlow, 
                                 NumOfFusesBlown[iteration], Datalog, TWDatalog, EFUSE, 
                                 PREXParray, PRERDarray, PSTXParray, PSTRDarray, PSTMGarray, site);
                    return(tm_rslt) FAIL;
                }		

                efusedata.UpdateVectors( ImageToWrite, LoadThrd, DefRowInThread, Serial_InPin, NumBitsInChain);
                // Getting number of Fuses Blown             
                NumOfFusesBlown[iteration] = ImageFromRead.NumberOfFuse();

                if (Datalog){
                    printf("\n************************************** #of Efuse Try: %d ****************************",iteration);
                    printf("\nImageToWrite_golden:");ImageToWrite_golden.Print();
                    printf("\nImageFromRead:");ImageFromRead.Print();
                    printf("\nImageToWrite:");ImageToWrite.Print();
                    printf("%d of %d Fuses are programmed!!\n", NumOfFusesBlown[iteration], ImageToWrite_golden.NumberOfFuse());
                }  

                // Set VDD and VPP for Loading
                if(!efusedata.SetSupply(VddPin, LoadVdd)) return((tm_rslt)FAIL );
                if(!efusedata.SetSupply(VppPin, LoadVpp)) return((tm_rslt)FAIL );
                efusedata.Wait(PSDelay);  

                result = efusedata.RunPat(LoadThrd);
                if (!result) {
                    EVm_error("TIEfuseRepair::ERROR - Running the Efuse Load Pattern\n", __FILE__, __LINE__);
                    return (tm_rslt)FAIL;
                }

                //Before Program Efuse cell, need to set the VPP to program voltage 
	            if(!efusedata.SetSupply(VddPin, ProgVdd)) return((tm_rslt)FAIL);
	            if(!efusedata.SetSupply(VppPin, ProgVpp)) return((tm_rslt)FAIL);
                efusedata.Wait(PSDelay);   
          
	            result = efusedata.RunPat(ProgThrd);
                if (!result) {
	                EVm_error("TIEfuseRepair::ERROR - Running the Efuse Program Pattern\n", __FILE__, __LINE__);
	                return (tm_rslt)FAIL;
                }

                //Before Read the Repair Chain, need to set the VDD and VPP to Margin Read Voltage
                if(!efusedata.SetSupply(VddPin, MReadV)) return((tm_rslt)FAIL);
                if(!efusedata.SetSupply(VppPin, MReadV)) return((tm_rslt)FAIL);
                efusedata.Wait(PSDelay);   

                result = efusedata.ReadChain(ImageFromRead, MReadThrd, NumBitsInChain, Serial_OutPin, site);
                if (!result) {
	                EVm_error("TIEfuseRepair::ERROR - Reading value out of chain\n", __FILE__, __LINE__);
	                return (tm_rslt)FAIL;
                }

                efusedata.CompareImages(ImageToWrite_golden, ImageFromRead, comp_result);
                NumOfFuseToBlow = ImageToWrite_golden.NumberOfFuse();
                NumOfFusesBlown[iteration] = ImageFromRead.NumberOfFuse();
                PSTXParray = ImageToWrite_golden;
                PSTPGarray = ImageFromRead; 
  
                if (TWDatalog) {
         
                    EV_String PSTPG;

                    if (NumBitsInChain > 120) {  // convert Efuse Image to Hex arrays
                        PSTPGarray.PrintToHexStr(PSTPG, NumBitsInChain);
                    }
                    else {  // convert Efuse images to string arrays
                        PSTPGarray.PrintToStr(PSTPG, NumBitsInChain);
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
                returnval = efusedata.UpdateWriteImage(ImageToWrite_golden, ImageFromRead, ImageToWrite);
	            if ( returnval != 0) {
                    if (Datalog) {
	                    printf("\nFAIL:  Couldn't update the write image.  Probably caused\n"
		                       "         by a bit that needs to be a zero, but is already blown.\n"
		                       "                    Exit programming loop !!!\n");
                        printf("\nImageFromGolden:\n");ImageToWrite_golden.Print();
                        printf("ImageFromRead:\n");ImageFromRead.Print();
                    }
                    EFUSE = 34;
                    TWPDLDevParm(NumBitsInChain, Chainstr, iteration, NumOfFuseToBlow, 
                                 NumOfFusesBlown[iteration], Datalog, TWDatalog, EFUSE, 
                                 PREXParray, PRERDarray, PSTXParray, PSTRDarray, PSTMGarray, site);
                    return(tm_rslt) FAIL;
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
      }  // end if 
        

      // POST MARGIN READ & COMPARE TO GOLDEN IMAGE
      if(!efusedata.SetSupply(VddPin, MReadV)) return ((tm_rslt)FAIL);
      if(!efusedata.SetSupply(VppPin, MReadV)) return ((tm_rslt)FAIL);
      efusedata.Wait(PSDelay);   

      efusedata.ReadChain( ImageFromRead, MReadThrd, NumBitsInChain, Serial_OutPin, site); 
//          ImageToWrite_golden.Set(15);  
//          ImageFromRead.Set(15);    
      ImageFromRead.PrintToHexStr(EfuseImage, NumBitsInChain);
      if (Datalog) {
          printf("\n\n*********** POST-MARGIN READ IMAGE !!! **************\n\n");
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
        
        
      // POST NORMAL READ  &  COMPARE TO GOLDEN IMAGE
      if(!efusedata.SetSupply(VddPin, NReadV)) return((tm_rslt)FAIL);
      if(!efusedata.SetSupply(VppPin, NReadV)) return((tm_rslt)FAIL);
      efusedata.Wait(PSDelay);   

      efusedata.ReadChain(ImageFromRead, NReadThrd, NumBitsInChain, Serial_OutPin, site); 
//          ImageToWrite_golden.Set(1466744847);  
//          ImageFromRead.Set(1466744847);    
      ImageFromRead.PrintToHexStr(EfuseImage, NumBitsInChain);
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
        TWPDLDevParm(NumBitsInChain, Chainstr, (iteration-1), NumOfFuseToBlow, 
                     NumOfFusesBlown[iteration-1], Datalog, TWDatalog, EFUSE, 
                     PREXParray, PRERDarray, PSTXParray, PSTRDarray, PSTMGarray, site);
        return (tm_rslt)FAIL;
      } 
      else {
        if (Datalog) printf("\n*********** PASS: Passed POST-NORMAL READ !!! ****************\n\n");
        if ((PSTNR ==  0) && (PSTMR == 31)) {
            EFUSE = 31;
            TWPDLDevParm(NumBitsInChain, Chainstr, (iteration-1), NumOfFuseToBlow, 
                         NumOfFusesBlown[iteration-1], Datalog, TWDatalog, EFUSE, 
                         PREXParray, PRERDarray, PSTXParray, PSTRDarray, PSTMGarray, site);
            if (Datalog) printf("\n\n********************** FAIL EFUSE POST-READ !!! **********************\n\n" );
            return (tm_rslt)FAIL;
        } 
        else {
            TWPDLDevParm(NumBitsInChain, Chainstr, (iteration-1), NumOfFuseToBlow, 
                         NumOfFusesBlown[iteration-1], Datalog, TWDatalog, EFUSE, 
                         PREXParray, PRERDarray, PSTXParray, PSTRDarray, PSTMGarray, site);
            if (Datalog) {
                printf("\n\n********************** PASS EFUSE POST-READ !!! **********************" );
                printf("\n\n***** PASS: Efuse Chain %d is successfully programmed at %d iterations !!! ***** \n\n",Chain, (iteration-1));
            }
            return (tm_rslt)PASS;
        } // end else   
      } // end else  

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


} // TIEfuseRepair::Execute */

//------------------------------------------------------------------------------
void TIEfuseRepair::StartUp( void ) { } 

//------------------------------------------------------------------------------
boolean TIEfuseRepair::ParamCheck( void )
{
    //Check that we have one and only one inpin, and one and and only one outpin.
    if ((InPin.NumPins() < 1) || (OutPin.NumPins() < 1) || (VddPin.NumPins() < 1) || (VppPin.NumPins() < 1)) {
    	sprintf(EfuseRepError,"TIEfuseRepair::ERROR - Need to specify a pin for InPin/OutPin/VddPin/VppPin.\n");
	    EVm_error(EfuseRepError, __FILE__, __LINE__);
	    return ((boolean)FALSE);
    }
    if ((InPin.NumPins() > 1) || (OutPin.NumPins() > 1)) {
        sprintf(EfuseRepError,"TIEfuseRepair::ERROR - Currently only Serial Efuse circuits are supported.\n"
	                          "Please supply only one pin for InPin and only one pin for OutPin\n");
	    EVm_error(EfuseRepError, __FILE__, __LINE__);
	    return ((boolean)FALSE);
    }

    //Currently compiled for MAXNUMBITS bits or less.
    if ((NumBitsInChain != TR_NO_INT) && (NumBitsInChain > MAXNUMBITS)) {
        sprintf(EfuseRepError,"TIEfuseRepair::ERROR - This method currently only supports up to %d bit "
	                            "efuse chain.  If you need longer chain length, this method will need to be modified.\n", MAXNUMBITS);
	    EVm_error(EfuseRepError, __FILE__, __LINE__);
	    return ((boolean)FALSE);
    }

    //Currently compiled for Chain Number.
    if (Chain  == TR_NO_INT) {
	    EVm_error("TIEfuseRepair::ERROR - Need to enter Chain Number", __FILE__, __LINE__);
	    return ((boolean)FALSE);
    }

    //Check for Technology aurgument if no power supply levels are entered.   
    if (((NReadV==TR_NO_FLOAT) || (MReadV==TR_NO_FLOAT) || (LoadVdd==TR_NO_FLOAT) || (LoadVpp==TR_NO_FLOAT) 
       || (ProgVdd==TR_NO_FLOAT) || (ProgVpp==TR_NO_FLOAT)) && (Technology == TR_NO_INT ))
    {
	    EVm_error("TIEfuseRepair::ERROR - Need to define Technology or enter the Vdd & Vpp voltages.", __FILE__, __LINE__);
        return (FALSE);     
    }    

   //If we made it this far...
    return(( boolean )TRUE );  

} // TIEfuseRepair::ParamCheck */

//------------------------------------------------------------------------------
void TIEfuseRepair::Reset( void )
{ } // TIEfuseRepair::Reset */

const char* TIEfuseRepair::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TIEfuseRepair::CompileDate */

//-----------------------Local Objects Functions----------------------------------------
//constructor
//-----------------------TIEfuseData Functions----------------------------------------
TIEfuseData::TIEfuseData (): NumCols(-1), NumRows(-1),NumBitsForColRep(-1), NumBitsForRowRep(-1),
NumElems(-1), MaxColGroup(-1), MaxRowGroup(-1), BId(-1), TimeStamp(0), 
slicecoldim(-1), slicerowdim(-1), colspercolrep(-1), rowsperrowrep(-1)
{
    memset (FullPath, char (0), sizeof (FullPath)); 
}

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
          if ((!(Image_golden[bit] & 0x00000001)) && (Image[bit] & 0x00000001)) 
	         result = 1;
          if ((Image_golden[bit] & 0x00000001) && (!(Image[bit] & 0x00000001))) 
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
    for (int32 ii= 0; ii < size; ii++){
          if (!(Image_read[ii] & 0x00000001) && (Image_golden[ii] & 0x00000001)) 
          Image_write[ii] = 0x00000001; 
          if ((Image_read[ii] & 0x00000001) && !(Image_golden[ii] & 0x00000001))
          alreadyblownbit++; //Don't set Image_write, and continue
    }
    return alreadyblownbit;
}



boolean  TIEfuseData::ReadChain(FuseImage &Image, EfuseThreads ReadThread, int32 NumBitsInChain, evc_Pgid OutPin, int32 site) {
 //This Function now uses capture_all_cycles  etic to execute the pattern and collect data, and updates the new MultiSiteFuseImage
 
  //Check Args 
   if ((&Image == NULL) || (ReadThread < 0) || (ReadThread > EVt_NUMBER_OF_PATTERN_STOPS)) 
          return FALSE;
   if ( !(OutPin.Valid())  || !(OutPin.IsPin()) )
          return FALSE;

   int RowInThread = 0;
   EV_Pgid MyOutPin(OutPin);
   ev_ArrayId MyData;
   int32 numexecs = 1;
   ev_multi_int32 nfails = 0;
   EVe_CaptureFails::CFailPacking pack = EVe_CaptureFails::ByPin;

   EV_String PatternName;
   EV_String LabelName(start_label);
   EV_Plid PLID = GetPLID (ReadThread, RowInThread, LabelName, PatternName);
   if (!(PLID.Valid())) {
       sprintf(EfuseRepError,"ReadChain::ERROR - Couldn't find label %s in the pattern %s ,"
                             "on row %d of thread %d in the current active pattern sequence.\n",
                           LabelName.getSafeString(), PatternName.getSafeString(), RowInThread, ReadThread);
       EVm_error(EfuseRepError, __FILE__, __LINE__);
       return FALSE;
   }
   if (PatternName.isEmpty()) {
       sprintf(EfuseRepError,"ReadChain::ERROR - Couldn't find pattern on row %d of thread %d "
                             "in the current active pattern sequence.", RowInThread, ReadThread);
       EVm_error(EfuseRepError, __FILE__, __LINE__);
       return FALSE;
   }

   int32 startcycle = PLID.Cycles();  

   if (capture_all_cycles(MyOutPin, ReadThread, numexecs, pack, 
                          startcycle, NumBitsInChain, nfails, &MyData) < 0) {
      EVm_error("ReadChain:: Call to capture_all_cycles etic failed.\n", __FILE__, __LINE__);
      return(FALSE);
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
   for (int32 pin = 0 ; pin <  OutPin.NumPins();  pin++) {
     for (int32 bit = 0 ; bit < NumBitsInChain ; bit++) {
       unsigned32 mask = 0x80000000 >> (bit & 0x1f);
       if (data[((pin*numwords)+(bit>>5))] & mask)
         Image[(pin*NumBitsInChain)+bit] = 1; //If first cycle in pattern is MSB of Image
         //Image[(pin*NumBitsInChain)+(NumBitsInChain-1-bit)] = 1; //If first cycle in pattern is LSB of Image
     }
   }

   return TRUE;
} // TIEfuseData::ReadChain



boolean  TIEfuseData::UpdateVectors(FuseImage &Image, EfuseThreads ThreadToUpdate, 
                                    int32 RowInThread, evc_Pgid InPin, int32 NumBitsInChain) {

 //Check Args 
  if ((&Image == NULL) || (ThreadToUpdate < 0) || (ThreadToUpdate > EVt_NUMBER_OF_PATTERN_STOPS)) 
    return FALSE;
  if ( !(InPin.Valid())  || !(InPin.IsPin()) )
    return FALSE;

 
  // Use enVision built-in ev_update_vectors for R12.2 OS and later
  // Get needed info about the pattern 
  EV_String PatternName;
  EV_String LabelName(start_label);
  EV_Plid PLID = GetPLID (ThreadToUpdate, RowInThread, LabelName, PatternName);
  if (!(PLID.Valid())) {
      sprintf(EfuseRepError,"UpdateVectors::ERROR - Couldn't find label %s in the pattern %s,"
                            "on row %d of thread %d in the current active pattern sequence.\n", 
                            LabelName.getSafeString(), PatternName.getSafeString(), RowInThread, ThreadToUpdate);
      EVm_error(EfuseRepError, __FILE__, __LINE__);
      return FALSE; 
  } 
  if (PatternName.isEmpty()) {
      sprintf(EfuseRepError,"UpdateVectors::ERROR - Couldn't find pattern on row %d of thread %d "
                          "in the current active pattern sequence.", RowInThread, ThreadToUpdate);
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
  ev_SiteNumber   site;

  for (site = Iter.Start (); !Iter.Done (); site = Iter.Next ())  {
    if (EVt_CONNECTED_TO_TESTER) {
//      7/13/05 - ev_update_vectors returns incorrect BitsUpdated.  
//                Comment out this condition until the ev_update_vectors is fixed.
//      if (BitsUpdated[site] != ms_data[site].length() || (retval[site] == FALSE) ) { 
      if (retval[site] == FALSE) { 
         sprintf(EfuseRepError,"UpdateVectors::ERROR - ev_update_vectors modified %d bits "
                               "in pattern %s. This should be equal to length of data input %d.\n"
                               "Data input was %s\n", BitsUpdated[site], PatternName.getSafeString(), 
                                ms_data[site].length(), ms_data[site].getSafeString()); 
         EVm_error(EfuseRepError, __FILE__, __LINE__);
         return FALSE;
      }
    }
  }

  return TRUE;
}

int32 TIEfuseData::CheckForChange () const {
        if ((TimeStamp >= 0) && (strlen (FullPath) > 0)) {
                struct stat rec;
                if (stat (FullPath, &rec) == 0) {
                        if (TimeStamp < rec.st_mtim.tv_sec)
                                return TRUE;
                }
        }
        return FALSE;
}


int32 TIEfuseData::FindBitMapId (const char *name) {
    if ((name != NULL) && (strlen (name) > 0)) {
        EV_BitMapContainer *BMC = (EV_BitMapContainer *) TR_FindSymbol (name, EV_MEMORY_BITMAP);
        if (BMC != NULL)
            return BMC -> MemoryId ();
    }
    fprintf (stdout, "ERROR: Unable to find BitMap %s in shared memory\n", name);
    return -1;
};


int32 TIEfuseData::ReadChainInfoFile(char * ChainInfoFile, Element * ElementInfo, int32 maxelems, int32 bitsinchain, boolean Datalog) {
    char buff[sizeof (FullPath)];
    char bmname[sizeof (FullPath)];
    int totalbits = 0;

    //Pretend we're csh and resolve the user's file name into a full path.
    if ((strlen(FullPath) == 0) && (ChainInfoFile != NULL) && (strlen (ChainInfoFile) > 0)) {
        if ((ChainInfoFile[0] != '\0') && (ChainInfoFile[0] != '/') && (ChainInfoFile[0] != '~')) {
           strcpy (buff, EV_CURTP -> GetDir ());
           char *ptr = strrchr (buff, '/');
           if (ptr != NULL)  *(ptr + 1) = '\0';
           else  buff[0] = '\0';
           strcat (buff, ChainInfoFile);
        }
        else  sprintf (buff, "%s", ChainInfoFile);
	    strcpy (FullPath, buff);
    }

    //Check to see if the timestamp on the file has been changed before we load it.
    if ( CheckForChange() || DEBUG )  { 
        NumElems=0;
        char *tok, *chrptr;
	    int32 lineno = 0;
        FILE *fuseinfo = fopen(FullPath,"r");
	    fgets(buff,sizeof(buff),fuseinfo); lineno++;

	    while (!feof(fuseinfo) && (NumElems < maxelems)) {
	
	      if (buff[0] != '#')  { //line in not a comment

	        //****Determine whether it's a Row or Col elemement*/
	        tok = strtok(buff,TOKENS);
	        if (tok == NULL)  {
	            sprintf(EfuseRepError,"TIEfuseData::ReadChainInfoFile() - Error Couldn't parse \n"
		                                "line %d of file %s\n",lineno, FullPath);
	            EVm_error(EfuseRepError, __FILE__, __LINE__);
	            return -1;
	        }
            for (chrptr = tok; *chrptr != '\0'; chrptr++) *chrptr = toupper(*chrptr);
	        if (strstr (tok, "ROW"))        ElementInfo[NumElems].type = EVM_RowSoln;
	        else if (strstr (tok, "COL"))   ElementInfo[NumElems].type = EVM_ColSoln;
	        else {
                sprintf(EfuseRepError, "TIEfuseData::ReadChainInfoFile() - Error  near %s \n"
		                               "Couldn't determine whether this line is supposed to represent\n"
		                               "a COL or ROW element.  line %d of file %s\n", tok ,lineno, FullPath);
	            EVm_error(EfuseRepError, __FILE__, __LINE__);
	            return -1;
	        }

	        //****Get the bmid*/
	        tok = strtok(NULL,TOKENS);
	        if (tok == NULL)  {
	            sprintf(EfuseRepError,"TIEfuseData::ReadChainInfoFile() - Error Couldn't parse \n"
		                              "line %d of file %s\n",lineno, FullPath);
	            EVm_error(EfuseRepError, __FILE__, __LINE__);
	            return -1;
	        }
	        int bmid  = FindBitMapId ((const char *) tok);
	        if (bmid == -1) {
	            sprintf(EfuseRepError,"TIEfuseData::ReadChainInfoFile() - Error Couldn't \n"
		                              "find the bitmap %s. line %d of file %s\n",tok,lineno, FullPath);
	            EVm_error(EfuseRepError, __FILE__, __LINE__);
	            return -1;
	        }
   	        ElementInfo[NumElems].bmid = bmid;	
	        strcpy(bmname,tok); //Save the name for later
	   

	        //****Get the block number*/
	        tok = strtok(NULL,TOKENS);
	        if (tok == NULL)  {
	            sprintf(EfuseRepError,"TIEfuseData::ReadChainInfoFile() - Error Couldn't parse \n"
		                              "line %d of file %s\n",lineno, FullPath);
	            EVm_error(EfuseRepError, __FILE__, __LINE__);
	            return -1;
	        }
	        int32 block = atoi(tok);
	        if ((tok[0] < '0') || (tok[0] > '9'))  { //atoi() returns zero if error... which is a valid block number.
	            sprintf(EfuseRepError,"TIEfuseData::ReadChainInfoFile() - Error invalid block number near %s. \n"
		                              "line %d of file %s\n",tok,lineno, FullPath);
	            EVm_error(EfuseRepError, __FILE__, __LINE__);
	            return -1;
	        }
   	        ElementInfo[NumElems].block = block;	

	   
	        //****Get the number of bits for this element*/
	        //****WARNING... This Number does NOT include enable bit	*/
	        tok = strtok(NULL,TOKENS);
	        if (tok == NULL)  {
	            sprintf(EfuseRepError,"TIEfuseData::ReadChainInfoFile() - Error Couldn't parse \n"
		                              "line %d of file %s\n",lineno, FullPath);
	            EVm_error(EfuseRepError, __FILE__, __LINE__);
	            return -1;
	        }
	        int32 bits = atoi(tok);
	        if ((tok[0] < '0') || (tok[0] > '9'))  { //atoi() returns zero if error... which is a valid block number.
	            sprintf(EfuseRepError,"TIEfuseData::ReadChainInfoFile() - Error invalid number of bits near %s. \n"
		                              "line %d of file %s\n",tok,lineno, FullPath);
	            EVm_error(EfuseRepError, __FILE__, __LINE__);
	            return -1;
	        }
   	        ElementInfo[NumElems].bits = bits - 1;  //Subtract one for the enable bit	


	        //****Determin whether enable is LSB or MSB*/
	        tok = strtok(NULL,TOKENS);
	        if (tok == NULL)  {
	            sprintf(EfuseRepError,"TIEfuseData::ReadChainInfoFile() - Error Couldn't parse \n"
		                              "line %d of file %s\n",lineno, FullPath);
	            EVm_error(EfuseRepError, __FILE__, __LINE__);
	            return -1;
	        }
            for (chrptr = tok; *chrptr != '\0'; chrptr++) *chrptr = toupper(*chrptr);
	        if (strstr(tok,"LSB"))  	  ElementInfo[NumElems].orderofenable = 0;
	        else if (strstr(tok,"MSB"))   ElementInfo[NumElems].orderofenable = 1;
	        else  { 
	            sprintf(EfuseRepError,"TIEfuseData::ReadChainInfoFile() - Couldn't figure out where to put the enable \n"
		                              "bit for this element.  The entry %s should read either MSB or LSB \n"
                                      "on line %d of file %s\n",tok, lineno, FullPath);
	            EVm_error(EfuseRepError, __FILE__, __LINE__);
	            return -1;
	        }


	        //OK done parsing the line.  Skip the rest of line, and Take care of accounting
	        //totalbits += bits +1; //Add one for enable bit
	        totalbits += bits;      //Don't add one for enable bit

	        if (Datalog) {
		        printf("\n%s:Line %d, ", FullPath, lineno);
		        printf("Added element %d - bmid=%d, bmname = %s, ", NumElems, ElementInfo[NumElems].bmid, bmname);
		        printf("block=%d, bits=%d, ", ElementInfo[NumElems].block, ElementInfo[NumElems].bits);
		        printf("type=%s, ", (ElementInfo[NumElems].type == EVM_RowSoln) ? "EVM_RowSoln" : "EVM_ColSoln"); 
		        printf("totalbits = %d", totalbits);
	        }

            NumElems++;  //If we got this far, successfully added an element.
          } //Line is Not a comment

	      fgets(buff,sizeof(buff),fuseinfo); lineno++;
	    } //While

 	    fclose (fuseinfo);	
    	struct stat rec;
	    stat (FullPath, &rec);
	    TimeStamp = rec.st_mtim.tv_sec;
        if (!(NumElems < maxelems))  {
            sprintf(EfuseRepError, "TIEfuseData::ReadChainInfoFile() - ERROR.  Ran out of elements\n"
	                               "while loading FuseInfoFile.  If you really have (%d) repair elements \n"
	                               "then MAXELMENTS will need to be bumped up, and re-compile this method.\n",NumElems);
	        EVm_error(EfuseRepError, __FILE__, __LINE__);
	        return -1;
        }
	
        if (totalbits != bitsinchain) {
            sprintf(EfuseRepError, "TIEfuseData::ReadChainInfoFile() - ERROR.  The Total number of bits  \n"
	                               "calculated from the fuse chaininfofile (%d) didn't match the number  \n"
	                               "NumBitsInChain argument (%d) that was passed in.\n", totalbits, bitsinchain);
	        EVm_error(EfuseRepError, __FILE__, __LINE__);
	        return -1;
        }
        
        if (Datalog) {
	        printf ("\n\nTIEfuseRepair: Loaded ChainInfoFile - %s.",FullPath);
	        printf ("\nTIEfuseRepair: NumElems = %d, NumBitsInChain = %d\n\n",NumElems, totalbits);
        }
    } //CheckforChange
    return NumElems;

} // ReadChainInfoFile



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
    int32 numrows = thread->NumRows(EVS_InternalMode);
    if (numrows != 1) {
	   sprintf(EfuseRepError,"TIEfuseData::ERROR - You must have one pattern (row) in the normal read thread \n");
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
    numrows= thread->NumRows(EVS_InternalMode);
    if (numrows != 1) {
	   sprintf(EfuseRepError,"TIEfuseData::ERROR - You must have one pattern (row) in the margin read thread \n");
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
    numrows= thread->NumRows(EVS_InternalMode);
    if (numrows != 1) {
	   sprintf(EfuseRepError,"TIEfuseData::ERROR - You must have one pattern (row) in the load thread \n");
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
    numrows= thread->NumRows(EVS_InternalMode);
    if (numrows != 1) {
	   sprintf(EfuseRepError,"TIEfuseData::ERROR - You must have one pattern (row) in the load program \n");
	   EVm_error(EfuseRepError, __FILE__, __LINE__);
	   return ((boolean)FALSE);
    }
    return((boolean)TRUE);
}



boolean TIEfuseData::AssignRepairElements(int32 site, Element * ElementInfo, boolean Datalog) {

 /* Reset the solutions assigned from the previous iteration*/
 int32 elem;
 for (elem=0; elem < NumElems; elem++) {
    ElementInfo[elem].ClearSoln();
 }

 /* Get the number of Bitmaps We ran redundancy on.  */
 /* NOTE:  There is a minor issue here.  Whether we  */
 /* ran TIRedundancy microflow method zero times, or */
 /* one, we get a zero for largest defined.          */
 /* That's why we do the bit about making sure that  */
 /* That the solution info is valid befor continuing */

 int32 NumBid = RedundancyInfo.LargestDefined();
 
 for (int bid = 0 ; bid  <= NumBid ; bid++) { //if NumBid=0 is unclear.  Could mean one or no bitmaps...
  evS_VMRedContArray &RDC = RedundancyInfo[bid]; //Warning, will create a RedundancyInfo if there isn't one yet
  evS_VMRedContSite &SiteRedunInfo = RDC[site -1]; 
  // Since NumBid =0 is unclear (see above) we need to check for validity 
  if ((SiteRedunInfo.GetNumSlices()) && (SiteRedunInfo.GetBMId() > -1)) { 
      //Get the BID from the solution container.  
      BId = SiteRedunInfo.GetBMId();

   //Note:  These are dummy variables for the call below to GetRedunInfo.  The variables we really want 
   //       (slicecoldim, slicerowdim, colspercolrep, rowsperrowrep) are defined globally to the FUSEXX.
   int32 numslices, reprowsperslice, repcolsperslice, reprowsize, repcolsize, reprowmod,
          repcolmod, rowdomains, coldomains;

   SiteRedunInfo.GetRedunInfo(numslices, slicecoldim, slicerowdim, reprowsperslice, repcolsperslice, reprowsize, 
	  repcolsize, reprowmod, repcolmod, rowdomains, coldomains, colspercolrep, rowsperrowrep);


   EV_RepResult reslt = SiteRedunInfo.GetResult();

   /* Continue to the next BId quickly and quietly, if this BId */
   /* If repairable get the solution and assign to the proper */
   /* repair element. is Nominal. */	
   /* If it is Not Repairable set some flags and Continue on, */
   /* so that we can repair the repairable BIds anyhow. This */
   /* is done for more Repair success statistics (the die is */
   /* officially not repairable).  Bug out completely */	
   /* if there is an error in the redundancy solution.*/
   if (Datalog) printf("Pulled info for bitmap number %d : ",BId); 
   switch (reslt) {
	case EV_Nominal :
	  if (Datalog) printf ("NOMINAL\n");
	  continue;
	case EV_Repairable :
	  if (Datalog) printf ("REPAIRABLE\n");
	  break;
	case EV_NonRepairable :
	  if (Datalog) printf ("NON-REPAIRABLE\n");
	  continue;
	default :
	   if (Datalog) printf ("ERROR\n");
	   sprintf(EfuseRepError,"TIEfuseData: Error, Redundancy for BId %d Site %d\n"
	                          "returned an Unknown or error state.\n",BId,site-1);
	   EVm_error(EfuseRepError, __FILE__, __LINE__);
	   continue;
   }     
   
   EV_RedunSolType solntype; int32 solnvalue; int32 soln;

   /* For each valid solution... */ 

   int32 NumSolns = SiteRedunInfo.Largest_assigned();
   for (soln = 0; soln< NumSolns; soln++) {
    SiteRedunInfo.GetSoln(soln,solntype,solnvalue);  
    if (solnvalue > -1) {
     /* ...check each valid solution to each avalilable element, to see */
     /* if there's a match and if the element hasn't been used already. */
     /* If so, remove the block info from the solution, calculate       */
     /* the group number to blow (first group number must be a one),    */
     /* and store the result with the element.  		        */
     for (elem =0; elem < NumElems; elem++) {
      if  ((ElementInfo[elem].type == solntype)  && (ElementInfo[elem].value == -1)) {  //Match up solution types.
       if ( (ElementInfo[elem].bmid) == BId ) { //Make sure we have info from the right BId 
	    int32 block = (ElementInfo[elem].block); //Match up the right block
        if (solntype==EVM_RowSoln) {
	        if ((solnvalue >= slicecoldim*block) && (solnvalue < slicecoldim*(block+1))) {
	            ElementInfo[elem].value = ((solnvalue % slicecoldim) / rowsperrowrep);
	            if (Datalog) printf ("Assigning ROW element %d, BId = %d, block = %d value = %d\n",
		                            elem, ElementInfo[elem].bmid, ElementInfo[elem].block, ElementInfo[elem].value);
	        }
        } 
        else if (solntype==EVM_ColSoln) {
	        if ((solnvalue >= slicerowdim*block) && (solnvalue < slicerowdim*(block+1))) {
	            ElementInfo[elem].value = ((solnvalue % slicerowdim) / colspercolrep);
	            if (Datalog) printf ("Assigning COL element %d, BId = %d, block = %d value = %d\n",
		                            elem, ElementInfo[elem].bmid, ElementInfo[elem].block, ElementInfo[elem].value);
	        }
        } //else
       } // Matching BId  
      } //If soln type (row/col) matches and is not taken
     } //For each repair element
    } //If valid soln 
   } //For all solns
  } //If valid redundancy
 } //For all BIds
 return TRUE;
} // TIEfuseData::AssignRepairElements
		    
            
boolean TIEfuseData::BuildImage(FuseImage &Image, Element * ElementInfo) {

 int32 bitpos=0; int32 tmp;
 Image.Clear(); //Set the fuse image to zeroes
 int32 Size = Image.GetSize();

  for ( int32 elem = 0; elem < NumElems; elem++) {

    int32 value = ElementInfo[elem].value;
    if (value > -1) {  //Minus one indicates no data to program,
      /* hit the enable bit if it's LSB */
      if (ElementInfo[elem].orderofenable == 0) {
         Image[Size-1-bitpos] = 0x00000001;
         bitpos++;
      }
      for (int bit=0  ; bit < ElementInfo[elem].bits ; bit++) {
         /* build the image bit by bit.*/
         tmp = (value >> bit) & 0x00000001;
         if (tmp) Image[Size-1-bitpos] = tmp; 
         /* Increment absolute bitposition in image */ 
         bitpos++;
      }
      /* hit the enable bit if it's MSB*/
      if (ElementInfo[elem].orderofenable == 1) {
         Image[Size-1-bitpos] = 0x00000001; 
         bitpos++;
      }
      /* Now that we've extracted the solution info, */
      /* clear the element for re-use */ 
      ElementInfo[elem].ClearSoln();
    } 
    else {
      /*Skip the proper number of bits in image*/
      bitpos += ElementInfo[elem].bits + 1;  
    }
  } // For each element

  if ((bitpos) != Size) {
    sprintf(EfuseRepError, "Something went wrong while building the image to blow.\n"  
		                   "The size of the image calculated while building (%d)\n"
		                   "Doesn't match the size of the chain that you specified\n"
		                   "as an argument to the method (%d)\n", bitpos-1, Size);
    EVm_error(EfuseRepError, __FILE__, __LINE__);
    return ((boolean)FALSE);
  }
  return ((boolean)TRUE);
} // TIEfuseData::BuildImage

//-----------------------FuseImage Functions----------------------------------------

//constructor 
FuseImage::FuseImage () {
    //minimum size is one, so Word is never NULL
    int32 size = 1;
    Size = size;
    Word = new int32[size];
    for(int ii=0; ii<Size; ++ii) Word[ii] = 0;
}

FuseImage::FuseImage (int32 size) {
    //minimum size is one, so Word is never NULL
    if (size <= 0) size = 1;
    Size = size;
    Word = new int32[size];
    for(int ii=0; ii<Size; ++ii) Word[ii] = 0; 
}

//Destructor
FuseImage::~FuseImage () { 
    Size = 0;
    delete[] Word;
    Word = NULL;
}

//Re-define (overload) the = operator for FuseImage.  
//Now you can copy entire Fuse Images using 'FuseImage=FuseImage'
FuseImage &FuseImage::operator = (const FuseImage &other) {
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
int32& FuseImage::operator [] (int index) {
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
void FuseImage::Resize(int32 newsize) {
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

int32 FuseImage::GetSize() {
   return Size;
}

int32 FuseImage::NumberOfFuse() {
  int32 NumberOfFusesProgramed =0;
  for (int ii=0; ii<Size; ii++) {
    if(Word[ii] & 0x00000001) {
      NumberOfFusesProgramed++;
    } 
  } 
  return NumberOfFusesProgramed;
}

void FuseImage::Write(int32 *intarray, int32 numwords) {
   int32 wordstocopy = (numwords<Size) ? numwords : Size;
   for (int ii=0; ii<wordstocopy; ii++)
     Word[ii]=intarray[ii];
}
void FuseImage::Read(int32 *intarray, int32 numwords) {
   int32 wordstocopy = (numwords<Size) ? numwords : Size;
   for (int ii=0; ii<wordstocopy; ii++)
     intarray[ii]=Word[ii];
}
void FuseImage::Set(int32 intval) {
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
     else if (!(ii%32)) fprintf(stdout," | ");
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

void FuseImage::Clear() {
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

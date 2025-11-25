/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIFuseFarmSupport.hxx                
        VERSION NO.     : 1.21
        FILE CREATED    : 11/29/12 14:31:35
        PREVIOUS DELTA  : 02/16/11 13:35:29
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIFuseFarmSupport.hxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/
  
/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIFuseFarmSupport.hxx            ***/
/***                                                                 ***/
/***                     Revision History:                           ***/
/***  hho   1.1     03/08/04    First release of Efuse and FuseFarm  ***/
/***                            stand-alone tester independent       ***/
/***                            support functions.                   ***/
/***  dvo   1.2     03/29/04    Corrections for R6 compiler          ***/
/***  hho   1.3     04/06/04    Add BitOrder argument to             ***/
/***                            UpdateFinalString & UpdateZeroString ***/
/***                            functions.                           ***/
/***  hho   1.4     06/10/04    Update MAXBLOCKNUM, NUMBLKADDRBITS & ***/
/***                            NUMROWADDRBITS values.               ***/
/***  hho   1.5     07/26/04    Remove the BitOrder from             ***/
/***                            UpdateFinalString & UpdateZeroString ***/
/***                            functions.                           ***/
/***  hho   1.6     09/07/04    Add multisite FuseFarmRowImage,      ***/
/***                            FuseFarmBlockImage & FuseFarmGet func.**/
/***                            to enable the multisite testing in   ***/
/***                            parallel.                            ***/
/***  hho   1.7     04/21/05    Reverse the order of WP & RP arguments**/ 
/***                            in SetProtectBits, GetProtectBits    ***/
/***                            and BuildC027RepImage functions.     ***/ 
/***                            Add ParityChk, WP, RP and Parity     ***/ 
/***                            arguments to the BuildProgData func. ***/ 
/***  hho   1.8     09/21/05    This version is supported by         ***/
/***                            R12.2.x OS and later only.           ***/
/***                            Include etics EVe_UpdateVectors,     ***/ 
/***                            EVe_CaptureFails & PatternLabels .   ***/ 
/***                            Remove the unused WModNum & ModNum   ***/ 
/***                            variables.                           ***/ 
/***                            Add MAXATTEMPTS & PSDelay variables. ***/ 
/***                            Initialize SetProtectBits.           ***/
/***                            Change ZeroChar & OneChar characters ***/
/***                            from 0/1 to L/H in PrintToFFarmVecStr***/
/***                            and BuildVecStr functions.           ***/
/***                            Add ev_multi_boolean FuseFarmSet to  ***/
/***                            support for multi-sites.             ***/
/***                            Remove ParityChk argument from       ***/
/***                            BuildProgData function.              ***/
/***                            Add GetPLID function.                ***/
/***                            Remove UpdateVectors, EVe_UpdateVectors*/
/***                            & ReadFailInfo functions.            ***/
/***  hho   1.9,10  11/21/05    Change Delay from 10mS to 20mS.      ***/
/***  hho   1.11    05/18/06    Add MAXBITNUM variable in #define.   ***/
/***                            Change FuseFarmSet & FuseFarmGet func.**/
/***                            type from int32 to boolean.          ***/
/***                            Add CaptureData function.            ***/
/***  hho   1.12    11/10/06    Remove CaptureData function.         ***/
/***                            Remove MAXBITNUM variable in #define.***/ 
/***  hho   1.13    02/20/07    Add global FlipString function       ***/
/***  hho   1.14    03/01/07    Remove EVe_ResponseDataReceive func. ***/
/***                            This version support R14 OS & later. ***/
/***  hho   1.15    03/01/07    Update comment.                      ***/
/***  hho   1.16    11/08/07    Add EVe_ResponseDataReceive,         ***/
/***                            EVe_GetLabelInfo & FuseFarmGetDieID  ***/
/***                            functions.                           ***/
/***  hho   1.17    12/06/07    Change #define values:               ***/
/***                              MAXBLOCKNUM     from 31  to  32    ***/
/***                              MAXROWSINBLOCK  from 63  to  64    ***/
/***  hho   1.18    02/08/10    Remove functions: EVe_GetLabelInfo,  ***/
/***                            GetLabelInfo, FuseFarmGetDieID &     ***/
/***                            EVe_ResponseDataReceive              ***/
/***                            Use capture_all_cycles for all tester***/
/***                            types.                               ***/
/***  hho   1.19    05/04/10    Updated functions: BuildProgData and ***/
/***                            GetProtectBits to support            ***/
/***                            C014p technology.                    ***/
/***                            Increase MAXROWSINBLOCK to 128 to    ***/
/***                            support 4096 bits (32 data bits/row) ***/
/***                            SR70 TSMC memory.                    ***/
/***  hho   1.20    05/11/10    Change BIGBUFSIZE from 4096 to 8192  ***/
/***  law   1.21    02/11/11    Add Mask function and accessor funcs ***/
/***********************************************************************/


// ****************************************************************************
// * This routine is supported by enVision R14.x.x OS and later
// * Developed by Siva Paramanandam, LTX software engineer
// * Module : TIFuseFarmSupport.hxx
// * Purpose: Header file of Efuse and FuseFarm stand-alone tester independent 
// *          support functions.
// * TESTER MODEL: LTX FUSION VX250/VX500/VX4/EX
// *
// * Revision History before release to Fusion stdprogram:
// *
// * HongHo     03/08/04       First release of Efuse and FuseFarm stand-alone 
// *                           tester independent support functions.
// * dvo        03/29/04       Corrections for R6 compiler
// * HongHo     04/06/04       Add BitOrder argument to UpdateFinalString & 
// *                           UpdateZeroString functions. 
// * HongHo     06/10/04       Update MAXBLOCKNUM, NUMBLKADDRBITS & NUMROWADDRBITS values. 
// * HongHo     07/26/04       Remove the BitOrder from UpdateFinalString & 
// *                           UpdateZeroString functions.
// * HongHo     09/07/04       Add multisite FuseFarmRowImage, FuseFarmBlockImage
// *                           and FuseFarmGet functions to enable the multisite
// *                           testing in parallel. 
// * HongHo     04/21/05       Reverse the order of WP & RP arguments in SetProtectBits, 
// *                           GetProtectBits and BuildC027RepImage functions. 
// *                           Add ParityChk, WP, RP and Parity arguments to the BuildProgData func. 
// * HongHo     09/21/05       This version is supported by R12.2.x OS and later only.  
// *                           Include etics EVe_UpdateVectors, EVe_CaptureFails & PatternLabels .  
// *                           Remove the unused WModNum & ModNum variables.
// *                           Add MAXATTEMPTS & PSDelay variables.
// *                           Initialize SetProtectBits.
// *                           Change ZeroChar & OneChar characters from 0/1 to L/H in 
// *                           PrintToFFarmVecStr and BuildVecStr functions. 
// *                           Add ev_multi_boolean FuseFarmSet to support for multi-sites. 
// *                           Remove ParityChk argument from BuildProgData function. 
// *                           Add GetPLID function.
// *                           Remove UpdateVectors, EVe_UpdateVectors & ReadFailInfo functions.
// * HongHo     11/21/05       Change Delay from 10mS to 20mS to give better power supply stablelization.  
// * HongHo     05/18/06       Add MAXBITNUM variable in #define.   
// *                           Change FuseFarmSet & FuseFarmGet func. type from int32 to boolean.
// *                           Add CaptureData function.
// * HongHo     11/10/06       Remove CaptureData function.
// *                           Remove MAXBITNUM variable in #define.
// * HongHo     02/20/07       Add global FlipString function.
// * HongHo     03/01/07       Remove EVe_ResponseDataReceive func.
// *                           Use capture_all_cycles for all tester types.
// *                           This version support R14 OS & later. 
// * HongHo     03/01/07       Update comment.
// * HongHo     11/08/07       Add EVe_ResponseDataReceive,
// *                           EVe_GetLabelInfo & FuseFarmGetDieID functions.
// * HongHo     12/06/07       Change #define values:
// *                             MAXBLOCKNUM     from 31  to  32
// *                             MAXROWSINBLOCK  from 63  to  64
// * HongHo     02/08/10       Remove functions: EVe_GetLabelInfo, GetLabelInfo, 
// *                           FuseFarmGetDieID & EVe_ResponseDataReceive.
// *                           Use capture_all_cycles for all tester types.
// * HongHo     05/04/10       Updated functions: BuildProgData & GetProtectBits 
// *                           to support C014p technology. 
// *                           Increase MAXROWSINBLOCK to 128 to support 4096 bits 
// *                           (32 data bits/row) SR70 TSMC memory.
// * HongHo     05/10/10       Change BIGBUFSIZE from 4096 to 8192.
// * LanceW     02/11/11       Add Mask function and accessor functions
//******************************************************************************



#include "tm_globals.hxx"
#include "EV_FlexPath.hxx"
#include <etic/EVe_TestPatterns.hxx>
#include <etic/EVe_PinTypeMix.hxx>
#include <etic/EVe_VoltagePs.hxx>
#include <etic/EVe_ExecutePatterns.hxx>
#include <etic/EVe_UpdateVectors.hxx>
#include <etic/EVe_CaptureFails.hxx>
#include <PatternLabels.hxx>
#include <PSeq.hxx>
#include <TIPattern.hxx>
#include <evc_Objects.hxx>

#define DEBUG 0
#define EFUSE_DEBUG 0
#define MAXCONTROLLERNUM 1 
#define MAXBLOCKNUM 32
#define NUMBLKADDRBITS 5 //FROM Address register has NUMBLKADDRBITS bits reserved for Block Number
#define MAXROWSINBLOCK 128 //The FuseROM block can contain up to 128 rows to support 512x8 SR70 FuseRom                        
#define NUMROWADDRBITS 11 //FROM Address register has NUMROWADDRBITS bits reserved for Row Number
#define NUMBITSINROW 32 //FuseROM row has 32 data bits in it. Don't include 3 protect bits.   
#define FROMBLOCKSIZE   MAXROWSINBLOCK * NUMBITSINROW // 4096 maximum data bits for FuseROM to support 512x8 SR70 FuseRom
#define MAXWORDS (NUMBITSINROW+31)/32 // one 32 bit word for FuseROM
#define MAXNUMBITS 128  // C027, C021 & C014 DieID bits
#define NUMPARITYBITS 1  //Number of parity bit in each FROM row 
#define BUFSIZE  256+(32*MAXWORDS)  //Make sure this is always big enough
#define BIGBUFSIZE 8192  
#define ALLOWED_TOKENS  "LH10"
#define DefRowInThread 0
#define MAXATTEMPTS 7
#define PSDelay 0.02


// CLASS DECLARATION ***********************************************************

//----- Many of the parmeters to this methods will be passed in as arrays.  ------//
//----- Arrays can have different meanings based on technology.  Enums help ------//
//----- sort things out.  					            ------//
//This class contains Data to represent one row in FuseFarm block.
class FuseFarmRowImage {

    //Actual data
    unsigned32 Word[MAXWORDS];    //Image to blow in 32 bit words
    int32 Bit32;	              
    boolean Bit33;	              
    boolean Bit34;	      
    int32 RowNum;                 //FROM row number that this image represents

public:

    //Constructor 
    FuseFarmRowImage();
    FuseFarmRowImage(int32 row);

    //Overloaded operators
    unsigned32  &operator [] (int);
    FuseFarmRowImage &operator = (const FuseFarmRowImage &);

    //Methods to get data into and out of a  FuseFarmRowImage
    //And a few utility methods for use in preparing Data 
    //No action here, just data.
 
    int32  NumberOfFuse(boolean incPBits = FALSE);                    //Calculate number of fuses to be blown.
    void Write(unsigned32 *intarray, unsigned32 numwords = MAXWORDS); //Write to image with intarray
    void Read(unsigned32 *intarray, unsigned32 numwords = MAXWORDS);  //Read image to intarry
    void Set(unsigned32 intval);                                      //Set all words of image to int
    void Mask(unsigned32 *intarray, unsigned32 *mask, unsigned32 numwords = MAXWORDS ); //Mask programmed bits
    void Flip();                                                      //Flip the bitorder of the image
    void FlipString(char * str);                                      //Flip the bitorder of the image - Modifies str
    void GetProtectBits(int Technology, EV_String &str);              //Get Non-data bits
    void SetProtectBits(boolean bit34 = 0, boolean bit33 = 0, int32 bit32 = 0); //Set Non-data bits
    boolean GetBit34();
    boolean GetBit33();
    int32 GetBit32();
    int32 GetRowNum() { return RowNum; }                              //returns FROM row that this image represents
    void SetRowNum(int32 row);                                        //Set the FROM row that thhis image represents.
    void Print(const char * hdr = NULL);                              //Print Image in hex to screen W/ possible header
    void PrintToHexStr(char * str, const char * hdr = NULL );  
                                                                      //Print Image in hex to str W/ possible Header
    void PrintToStr(char * str,  const char * hdr = NULL );	      
                                                                      //Print Image in binary to str W/ possible Header
    int32 PrintToVecStr(char * str, const char* ZeroChar = "0", const char* OneChar = "1",  boolean incPBits = FALSE);
                                                                      //Print Image in binary to str using ZeroChar and OneChar
    int32 PrintToFFarmVecStr(char * str, const char* ZeroChar = "L", const char* OneChar = "H",  boolean incPBits = FALSE);
                                                                      //Same as PrintToVecStr, except strlen is NUMBITSINROW instead of the whole image
    int32 BuildVecStr(char * str, int32 value, int32 num_bits, const char* ZeroChar = "L", const char* OneChar = "H", boolean incPBits = FALSE);
                                                                      //Print num_bits of value to a Vector string using
                                                                      //ZeroChar and OneChar
    int32 UpdateWriteImage(FuseFarmRowImage Image_golden, FuseFarmRowImage Image_read);
                                                                      //Updates Image_write with difference between Image_golden and
                                                                      //image read.  Use to make sure we don't re-blow already blown 
                                                                      //bits. return 0 if successful, -1 if error. 
    int32 CompareImages(FuseFarmRowImage Image_golden, FuseFarmRowImage Image, boolean Debug = FALSE);
                                                                      //Compare Image Golden and Image.  Result is 0 if match, 1 if 
                                                                      //no match and reblow can be attempted, and -1 if we cannot attempt 
                                                                      //re-blow (cannot attempt reblow if a bit is already blown that needs
                                                                      //to remain un-blown - bit_not_correct).  
};

//This class contains Data to represent entire FuseFarm block.
class FuseFarmBlockImage {

   //service below depend on These members being stored LSB->MSB.  
   //If needed, use the FlipStr() service.
   char * FuseFarmInitialString;
   char * FuseFarmFinalString;
   char * FuseFarmZeroString;
   int32 BlockNum;
   int32 StartRow;

public: 

    //Constructor
    FuseFarmBlockImage (); //Normal constructor
    FuseFarmBlockImage (const char * str, int32 BlkNum = 0); //Can construct with one or two args.
    ~FuseFarmBlockImage ();
    FuseFarmBlockImage &operator = (const FuseFarmBlockImage &);

    //Methods to Manipulate FuseFarmInitialString and blow into device
    int32 SetInitString (const char * Instring, boolean flip = FALSE);   //User can set  FuseFarmInitialString with EV_String
    const char * GetInitString ();                                       //User can get a safe char * of FuseFarmInitialString
    int32 SetFinalString (const char * Instring, boolean flip = FALSE);  //User can set  FuseFarmFinalString with EV_String
    const char * GetFinalString ();                                      //User can get a safe char * of FuseFarmFinalString
    int32 SetZeroString (const char * Instring, boolean flip = FALSE);   //User can set  FuseFarmZeroString with EV_String
    const char * GetZeroString ();                                       //User can get a safe char * of FuseFarmZeroString
    void  SetStartRow (int32  value);                                    //User can set the Starting Row for Programming
    int32 GetStartRow ();                                                //User can get the Starting Row for Programming
    int32 CutRowString(int32 N, char * ReturnStr);                       //ReturnStr holds string a string image of Nth row in 
                                                                         //FuseFarmInitialString.  Row# is returned as output.
                                                                         //returns TR_NO_INT if no data. -1 if error.
    int32 CutRowImage(int32 rownum,FuseFarmRowImage& ReturnImage);       //A fully built FuseFarmRowImage is returned with
                                                                         //Data from the Nth row. Returns same as CutRowString()
    int FlipString (char * str);                                         //Flips the bitorder of str and reurns it in str.
    void UpdateFinalString(FuseFarmRowImage Image, boolean Debug=FALSE); //Adds string representation of Image to FuseFarmFinalString
    void UpdateZeroString(FuseFarmRowImage Image, boolean Debug=FALSE);  //Adds string representation of Image to FuseFarmZeroString
    void CleanupBeforeExit( EV_String &ReturnString);                    //Clears global variables, and assures other outputs are set.  
    void CleanupBeforeExit();                    
};

class MultiSiteFuseFarmRowImage {
    public:
	MultiSiteFuseFarmRowImage ();
	MultiSiteFuseFarmRowImage (const MultiSiteFuseFarmRowImage &);
	~MultiSiteFuseFarmRowImage ();

	MultiSiteFuseFarmRowImage &operator = (const MultiSiteFuseFarmRowImage &);

	FuseFarmRowImage &operator [] (int) const;

    private:
        FuseFarmRowImage **SiteArr;
};

class MultiSiteFuseFarmBlockImage {
    public:
	MultiSiteFuseFarmBlockImage ();
	MultiSiteFuseFarmBlockImage (const MultiSiteFuseFarmBlockImage &);
	~MultiSiteFuseFarmBlockImage ();

	MultiSiteFuseFarmBlockImage &operator = (const MultiSiteFuseFarmBlockImage &);

	FuseFarmBlockImage &operator [] (int) const;
        void CleanupBeforeExit();                    

    private:
        FuseFarmBlockImage **SiteArr;
};
 
/* Stuff used to interact with tester.  Some of it will   */
/* either go away because of etics, or will be a wrapper  */
/* function to call etics.                                */
struct FuseFarmVectorOps {

  public:

    //Small strings used to store parameters to pass data into vector modification routines.
    //These strings must be created LSB->MSB because that they go into the vectors
    
    char RowBlockAddr[NUMBITSINROW+NUMPARITYBITS+3];  // 3 = Read Protect + WriteProtect + string termination
    char ProgData[NUMBITSINROW+NUMPARITYBITS+3];      // Will always be the same size.  No need to hassle with 
    char ReadModeData[NUMBITSINROW+NUMPARITYBITS+3];  // new and delete...  Why risk a leak?
    char WriteModeData[NUMBITSINROW+NUMPARITYBITS+3];

    //Constructor & Destructor
    FuseFarmVectorOps ();  //Constructor clears strings

  public: 

    //These services support ReadFailInfo and UpdateVectors. They
    //Will end up being incorporated into these etics.
    static void split4vecs(int32 *vec, int32 &tmpint);  
    static void join4vecs(int32 *vec, int32 &tmpint);
    static void split8vecs(int32 *vec, int32 &tmpint);
    static void join8vecs(int32 *vec, int32 &tmpint);

    //Call this as many times as it takes to set up the vector for it's purpose(s)....
    ev_multi_boolean FuseFarmSet (int32 ThreadNum, const char* start_label, ev_multi_str ms_data, evc_Pgid Pin);
    boolean FuseFarmSet (int32 thread, const char * start_label, const char * data , evc_Pgid Pin); 

    //Run the pattern, and collect the fails with FuseFarmGet
    boolean FuseFarmGet (int32 thread, const char * start_label, FuseFarmRowImage &Image , evc_Pgid Pin, int32 rowaddr, int32 Site=1); 
    ev_multi_boolean FuseFarmGet (int32 thread, const char * start_label, MultiSiteFuseFarmRowImage &Image , evc_Pgid Pin, int32 rowaddr); 

    //Utility routines. Some set hardware, but mostly tester independent.
    boolean RunPat(int Pattern_index, boolean Override_fails = TRUE, int32 Ignore_fail_count = 0);
    boolean Wait(float delay_value);
    boolean SetSupply(evc_Pgid Pin, float value);

    //Data manipulation routines. 
    void BuildRowBlockAddr(int32 Block, int32 Row);
    void BuildProgData(FuseFarmRowImage Image, EV_String paritystr);
    void FlipString (char * str);			                         
    int32 BuildC027RepImage(FuseFarmRowImage &Image, int32 rowtorepair, boolean loadscanchain = FALSE, 
                            boolean WP_bit = FALSE, boolean RP_bit = FALSE, int32 parity = 0);
};
   

// BEGIN STANDALONE FUNCTIONS   *************************************************
EV_Plid GetPLID (int32 thread_index, int32 row_in_thread, EV_String start_label, EV_String &PatternName);
void FlipString (char * str);

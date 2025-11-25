/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIFuseFarmSupport.hxx                
        VERSION NO.     : 1.7
        FILE CREATED    : 10/11/05 14:41:11
        PREVIOUS DELTA  : 04/21/05 16:53:42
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
/***********************************************************************/


// ****************************************************************************
// * This routine is supported by enVision R11.1.x OS and later
// * Developed by Siva Paramanandam, LTX software engineer
// * Module : TIFuseFarmSupport.hxx
// * Purpose: Header file of Efuse and FuseFarm stand-alone tester independent 
// *          support functions.
// * TESTER MODEL: LTX FUSION VX250/VX500/VX4 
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
//******************************************************************************


#include "tm_globals.hxx"
#include "EV_FlexPath.hxx"
#include <etic/EVe_TestPatterns.hxx>
#include <etic/EVe_PinTypeMix.hxx>
#include <etic/EVe_VoltagePs.hxx>
#include <etic/EVe_ExecutePatterns.hxx>
#include <PSeq.hxx>
#include <TIPattern.hxx>
#include <evc_Objects.hxx>

#define DEBUG 0
#define EFUSE_DEBUG 0
#define MAXCONTROLLERNUM 1 
#define MAXBLOCKNUM 31
#define NUMBLKADDRBITS 5 //FROM Address register has NUMBLKADDRBITS bits reserved for Block Number
#define MAXROWSINBLOCK 63 //The C027FuseROM block can contain 63 rows. Don't include row 0                       
#define NUMROWADDRBITS 11 //FROM Address register has NUMROWADDRBITS bits reserved for Row Number
#define NUMBITSINROW 32 //The C027FuseROM row has 32 data bits in it. Don't include 3 protect bits.   
#define FROMBLOCKSIZE   MAXROWSINBLOCK * NUMBITSINROW // 2016 maximum data bits for C027
#define MAXWORDS (NUMBITSINROW+31)/32 // one 32 bit word for C027
#define MAXNUMBITS 128  
#define NUMPARITYBITS 1  //Number of parity bits in each FROM row 
#define BUFSIZE  256+(32*MAXWORDS)  //Make sure this is always big enough
#define BIGBUFSIZE 4096  
#define WModNum 4
#define ModNum 8
#define ALLOWED_TOKENS  "LH10"
#define DefRowInThread 0


// CLASS DECLARATION ***********************************************************

//----- Many of the parmeters to this methods will be passed in as arrays.  ------//
//----- Arrays can have different meanings based on technology.  Enums help ------//
//----- sort things out.  					            ------//
//This class contains Data to represent one row in FuseFarm block.
class FuseFarmRowImage {

    //Actual data
    unsigned32 Word[MAXWORDS];        //Image to blow in 32 bit words
    boolean ReadProtect;	      //Value to blow into read protect bit per row
    boolean WriteProtect;	      //Value to blow into write protect bit per row
    int32 Parity;	              //Parity value. Number of bits specified by NUMPARITYBITS
    int32 RowNum;                     //FROM row number that this image represents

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
    void Flip();                                                      //Flip the bitorder of the image
    void FlipString(char * str);                                      //Flip the bitorder of the image - Modifies str
    void GetProtectBits(boolean& WP_bit,boolean& RP_bit,int& parity); //Get Non-data bits
    void SetProtectBits(boolean WP_bit, boolean RP_bit, int32 parity = 0); //Set Non-data bits
    int32 GetRowNum() { return RowNum; }                              //returns FROM row that this image represents
    void SetRowNum(int32 row);                                        //Set the FROM row that thhis image represents.
    void Print(const char * hdr = NULL);                              //Print Image in hex to screen W/ possible header
    void PrintToHexStr(char * str, const char * hdr = NULL );  
                                                                      //Print Image in hex to str W/ possible Header
    void PrintToStr(char * str,  const char * hdr = NULL );	      
                                                                      //Print Image in binary to str W/ possible Header
    int32 PrintToVecStr(char * str, const char* ZeroChar = "0", const char* OneChar = "1",  boolean incPBits = FALSE);
                                                                      //Print Image in binary to str using ZeroChar and OneChar
    int32 PrintToFFarmVecStr(char * str, const char* ZeroChar = "0", const char* OneChar = "1",  boolean incPBits = FALSE);
                                                                      //Same as PrintToVecStr, except strlen is NUMBITSINROW instead of the whole image
    int32 BuildVecStr(char * str, int32 value, int32 num_bits, const char* ZeroChar = "0", const char* OneChar = "1", boolean incPBits = FALSE);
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
    //Will end up being incorporatedi into these etics.
    static void split4vecs(int32 *vec, int32 &tmpint);  
    static void join4vecs(int32 *vec, int32 &tmpint);
    static void split8vecs(int32 *vec, int32 &tmpint);
    static void join8vecs(int32 *vec, int32 &tmpint);

    //This Function will end up as an etic or as part of the evc_ library.  There may already be
    //Some code with this functionality there. 
    int32 GetLabelInfo( int32 ThreadNum, int32 RowInThread, const char * start_label, int32 &PatternOffset, 
                        int32 &PatternSize, int32 &label_start_addr, int32 &label_start_count); 

    //Call this as many times as it takes to set up the vector for it's purpose(s)....
    int32 FuseFarmSet (int32 thread, const char * start_label, const char * data , evc_Pgid Pin); 
    //int32 FuseFarmSet (const char * PatName, const char * start_label, const char * data , evc_Pgid Pin); 

    //Run the pattern, and collect the fails with FuseFarmGet
    int32 FuseFarmGet (int32 thread, const char * start_label, FuseFarmRowImage &Image , evc_Pgid Pin, int32 rowaddr, int32 Site=1); 
    int32 FuseFarmGet (int32 thread, const char * start_label, MultiSiteFuseFarmRowImage &Image , evc_Pgid Pin, int32 rowaddr); 
    //Utility routines. Some set hardware, but mostly tester independent.
    boolean RunPat(int Pattern_index, boolean Override_fails = TRUE, int32 Ignore_fail_count = 0);
    boolean Wait(float delay_value);
    boolean SetSupply(evc_Pgid Pin, float value);

    //Data manipulation routines. Some of these are C027 specific
    void BuildRowBlockAddr(int32 Block, int32 Row);
    void BuildProgData(FuseFarmRowImage Image, boolean ParityChk = FALSE, boolean WP_bit = FALSE , boolean RP_bit = FALSE , int32 parity = 0 );
    void FlipString (char * str);			                         
    int32 BuildC027RepImage(FuseFarmRowImage &Image, int32 rowtorepair, boolean loadscanchain = FALSE, boolean WP_bit = FALSE, boolean RP_bit = FALSE, int32 parity = 0);

    //This will eventually become an etic called ReadFailInfo(en_IntArray &data, int32 ReadThread, 
    //int32 FirstCycle, evc_Pgid OutPin);

    boolean ReadFailInfo(FuseFarmRowImage &Image, int ReadThread, int32 FirstCycle, int32 NumcyCles, evc_Pgid OutPin);

    //This will eventually become an etic called UpdatePattern(const char *data, int32 ,
    //int32 PatternOffset,  int32 FirstVector, int32 ZerosRefVec, //int32 OnesRefVec, evc_Pgid InPin);
    boolean UpdateVectors(const char * datatowrite, int32 PatternOffset, int32 ReferenceVector, int32 FirstVector, evc_Pgid InPin);

};
   

boolean EVe_ResponseDataReceive(int32 thread, int32 StartCycle, int32 NumCycles, evc_Pgid Pins, evc_ArrayId &Data, int32 &CyclesCollected);
boolean EVe_UpdateVectors( const char * PatName, int StartVector, int NumVectors, evc_Pgid Pins,  EV_String &Data, 
                          int &BitsUpdated , int ReferenceVector = TR_NO_INT);
boolean EVe_GetLabelInfo (int32 ThreadNum, int32 RowInThread, const char * start_label, const char * &PatternName, 
                          int32 &PatternAddress, int32 &PatternSize, int32 &PatternCount, int32 &labelAddrInPattern, 
                          int32 &labelCountInPattern, int32 &labelCountInThread);
boolean EVe_GetLabelInfo( int32 ThreadNum, int32 RowInThread, const char *& PatternName, 
                          int32 &PatternAddress, int32 &PatternSize, int32 &PatternCount);

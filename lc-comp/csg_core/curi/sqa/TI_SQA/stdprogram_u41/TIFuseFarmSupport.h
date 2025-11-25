/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name: TIFuseFarmSupport.h               ***/
/***                    Description : TIFuseFarmSupport include file ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/
#include <Unison.h>

//cac #define DEBUG 0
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
    unsigned int Word[MAXWORDS];    //Image to blow in 32 bit words
    int Bit32;	              
    bool Bit33;	              
    bool Bit34;	      
    int RowNum;                 //FROM row number that this image represents

public:

    //Constructor 
    FuseFarmRowImage();
    FuseFarmRowImage(int row);

    //Overloaded operators
    unsigned int  &operator [] (int);
    FuseFarmRowImage &operator = (const FuseFarmRowImage &);

    //Methods to get data into and out of a  FuseFarmRowImage
    //And a few utility methods for use in preparing Data 
    //No action here, just data.
 
    int  NumberOfFuse(bool incPBits = false);                    //Calculate number of fuses to be blown.
    void Write(unsigned int *intarray, unsigned int numwords = MAXWORDS); //Write to image with intarray
    void Read(unsigned int *intarray, unsigned int numwords = MAXWORDS);  //Read image to intarry
    void Set(unsigned int intval);                                      //Set all words of image to int
    void Mask(unsigned int *intarray, unsigned int *mask, unsigned int numwords = MAXWORDS ); //Mask programmed bits
    void Flip();                                                      //Flip the bitorder of the image
    void FlipString(char * str);                                      //Flip the bitorder of the image - Modifies str
    void GetProtectBits(int Technology, StringS &str);              //Get Non-data bits
    void SetProtectBits(bool bit34 = 0, bool bit33 = 0, int bit32 = 0); //Set Non-data bits
    bool GetBit34();
    bool GetBit33();
    int GetBit32();
    int GetRowNum() { return RowNum; }                              //returns FROM row that this image represents
    void SetRowNum(int row);                                        //Set the FROM row that thhis image represents.
    void Print(const char * hdr = NULL);                              //Print Image in hex to screen W/ possible header
    void PrintToHexStr(char * str, const char * hdr = NULL );  
                                                                      //Print Image in hex to str W/ possible Header
    void PrintToStr(char * str,  const char * hdr = NULL );	      
                                                                      //Print Image in binary to str W/ possible Header
    int PrintToVecStr(char * str, const char* ZeroChar = "0", const char* OneChar = "1",  bool incPBits = false);
                                                                      //Print Image in binary to str using ZeroChar and OneChar
    int PrintToFFarmVecStr(char * str, const char* ZeroChar = "L", const char* OneChar = "H",  bool incPBits = false);
                                                                      //Same as PrintToVecStr, except strlen is NUMBITSINROW instead of the whole image
    int BuildVecStr(char * str, int value, int num_bits, const char* ZeroChar = "L", const char* OneChar = "H", bool incPBits = false);
                                                                      //Print num_bits of value to a Vector string using
                                                                      //ZeroChar and OneChar
    int UpdateWriteImage(FuseFarmRowImage Image_golden, FuseFarmRowImage Image_read);
                                                                      //Updates Image_write with difference between Image_golden and
                                                                      //image read.  Use to make sure we don't re-blow already blown 
                                                                      //bits. return 0 if successful, -1 if error. 
    int CompareImages(FuseFarmRowImage Image_golden, FuseFarmRowImage Image, bool Debug = false);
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
   int BlockNum;
   int StartRow;

public: 

    //Constructor
    FuseFarmBlockImage (); //Normal constructor
    FuseFarmBlockImage (const char * str, int BlkNum = 0); //Can construct with one or two args.
    ~FuseFarmBlockImage ();
    FuseFarmBlockImage &operator = (const FuseFarmBlockImage &);

    //Methods to Manipulate FuseFarmInitialString and blow into device
    int SetInitString (const char * Instring, bool flip = false);   //User can set  FuseFarmInitialString with EV_String
    const char * GetInitString ();                                       //User can get a safe char * of FuseFarmInitialString
    int SetFinalString (const char * Instring, bool flip = false);  //User can set  FuseFarmFinalString with EV_String
    const char * GetFinalString ();                                      //User can get a safe char * of FuseFarmFinalString
    int SetZeroString (const char * Instring, bool flip = false);   //User can set  FuseFarmZeroString with EV_String
    const char * GetZeroString ();                                       //User can get a safe char * of FuseFarmZeroString
    void  SetStartRow (int  value);                                    //User can set the Starting Row for Programming
    int GetStartRow ();                                                //User can get the Starting Row for Programming
    int CutRowString(int N, char * ReturnStr);                       //ReturnStr holds string a string image of Nth row in 
                                                                         //FuseFarmInitialString.  Row# is returned as output.
                                                                         //returns TR_NO_INT if no data. -1 if error.
    int CutRowImage(int rownum,FuseFarmRowImage& ReturnImage);       //A fully built FuseFarmRowImage is returned with
                                                                         //Data from the Nth row. Returns same as CutRowString()
    int FlipString (char * str);                                         //Flips the bitorder of str and reurns it in str.
    void UpdateFinalString(FuseFarmRowImage Image, bool Debug=false); //Adds string representation of Image to FuseFarmFinalString
    void UpdateZeroString(FuseFarmRowImage Image, bool Debug=false);  //Adds string representation of Image to FuseFarmZeroString
    void CleanupBeforeExit( StringS &ReturnString);                    //Clears global variables, and assures other outputs are set.  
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
    static void split4vecs(int *vec, int &tmpint);  
    static void join4vecs(int *vec, int &tmpint);
    static void split8vecs(int *vec, int &tmpint);
    static void join8vecs(int *vec, int &tmpint);

    //Call this as many times as it takes to set up the vector for it's purpose(s)....
    BoolM FuseFarmSet (int ThreadNum, const char* start_label, StringM ms_data, PinML Pin);
    bool FuseFarmSet (int thread, const char * start_label, const char * data , PinML Pin); 

    //Run the pattern, and collect the fails with FuseFarmGet
    bool FuseFarmGet (int thread, const char * start_label, FuseFarmRowImage &Image , PinML Pin, int rowaddr, SITE Site=SITE_1); 
    BoolM FuseFarmGet (int thread, const char * start_label, MultiSiteFuseFarmRowImage &Image , PinML Pin, int rowaddr); 

    //Utility routines. Some set hardware, but mostly tester independent.
    TMResultM RunPat(int Pattern_index, bool Override_fails = true);
    bool Wait(float delay_value);
    bool SetSupply(PinML Pin, float value);
    bool SetSupply(PinML Pin, FloatM1D value);
    //Data manipulation routines. 
    void BuildRowBlockAddr(int Block, int Row);
    void BuildProgData(FuseFarmRowImage Image, StringS paritystr);
    void FlipString (char * str);			                         
    int BuildC027RepImage(FuseFarmRowImage &Image, int rowtorepair, bool loadscanchain = false, 
                            bool WP_bit = false, bool RP_bit = false, int parity = 0);
};

// BEGIN STANDALONE FUNCTIONS   *************************************************
void FlipString (char * str);

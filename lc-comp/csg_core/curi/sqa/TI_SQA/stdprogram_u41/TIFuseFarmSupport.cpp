/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIFuseFarmSupport.cpp            ***/
/***                    Description:  TIFuseFarmSupport source file  ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/

#include "TIFuseFarmSupport.h"
#include <ev_ns.hxx>

//Strings used for passing string image data among FuseFarmMethods, and to testware.
StringM FuseFarmGoldenString;
IntM FuseFarmGoldenStartRow = 0;

//Big String used for prepping error messages. 
char TIFuseFarmErrStr[BIGBUFSIZE] = "";

//This function only valid in this file.
static bool SetIntArrValue(SITE Site, IntM1D &Data, int pin_counter, int bit_counter, int NumCycles, int value) {

  if ((Site < 0) || (pin_counter < 0) || (bit_counter < 0) || (NumCycles < 0)) 
    return false;

  if (value) {
    int NumWordsPerPin = (NumCycles + 31) >> 5 ;
    int len = Data.GetSize() ; 
    //ev_ArrayInt *int_arr = Data.GetIntArray (Site); // not needed
    if ((len < (NumWordsPerPin * (pin_counter+1)))) 
     return false;
    Data[Site][(pin_counter*NumWordsPerPin) + (bit_counter>>5)] |= (0x80000000 >> (bit_counter & 0x1f));
    return true;
  }

  return true;
}

//This function only valid in this file.
static bool ZapData(SITE Site, IntM1D &Data, int numints) {
  int len = Data.GetSize() ; 
  //ev_ArrayInt *int_arr = Data.GetIntArray (Site);
  if (len < numints ) 
    return false;
  for (int ii = 0; ii < len ; ii++) 
    Data[Site][ii] = 0;
  return true;
}

static bool PresizeData(IntM1D &Data, int numints) {
  Data.Resize(numints);
  int len = Data.GetSize() ;  
  if (len < numints) 
     return false;
  return true;
}

static void join4vecs(int *vec, int &tmpint) {
  tmpint = 0;
  for (int ii = 0; ii < 4; ii++) tmpint |= (vec[ii] &0x000000ff) << ((3-ii)*8);
}
static void split8vecs(int *vec, int &tmpint) {
  for (int ii = 0; ii < 8; ii++) vec[ii] = (tmpint >> (ii*4)) & 0x0000000f;
}
static void join8vecs(int *vec, int &tmpint) {
  tmpint = 0;
  for (int ii = 0; ii < 8; ii++) tmpint |= (vec[ii] &0x0000000f) << (ii*4);
}

void FlipString (char * str) {
  if (str == NULL) return;
  int len = strlen(str);
  char *tmpstr = new char[len+2];
  int ii;
  for (ii = 0; ii < len; ii++)
    tmpstr[ii] = str[len-ii-1]; //Careful not include null terminate
  tmpstr[ii] = '\0'; //Null terminate string
  strcpy(str,tmpstr); //copy it back
  delete[] tmpstr; 
  return;
}


// END STANDALONE FUNCTIONS   *********************************************


// BEGIN CLASS DEFINITIONS     ********************************************

// class FuseFarmRowImage *************************************************

//Constructor  - clears itself
FuseFarmRowImage::
FuseFarmRowImage() : Bit32(0), Bit33(false), Bit34(false), RowNum(-1)
{ for (int ii=0; ii<MAXWORDS;ii++) Word[ii]=0; }

//Construct with row number 
FuseFarmRowImage::
FuseFarmRowImage(int row) : Bit32(0), Bit33(false), Bit34(false), RowNum(-1)
{ for (int ii=0;ii<MAXWORDS;ii++) Word[ii]=0; 
  SetRowNum(row);
}

//overload the [] operator to return a safe element.
unsigned int &FuseFarmRowImage::
operator [] (int word) 
{
  //Return a safe value;
  if (word < 0)
    return Word[0];
  if (word > MAXWORDS)
    return Word[MAXWORDS-1];
  return Word[word];
}

//overload the = operator to copy.
FuseFarmRowImage &FuseFarmRowImage::
operator = (const FuseFarmRowImage &other) 
{
  if (&other != NULL) {
    for (int ii=0;ii<MAXWORDS;ii++) 
      Word[ii]=other.Word[ii]; 
    Bit32 = other.Bit32;
    Bit33 = other.Bit33;
    Bit34 = other.Bit34;
    RowNum = other.RowNum;
  }
  return *this;
}

//Calculate number of fuses to be blown.
int FuseFarmRowImage::
NumberOfFuse(bool incPBits) {
  int NumberOfFusesProgrammed =0;
  int ii;
  for ( ii=0;ii<MAXWORDS;ii++) {
    for (int jj= 0; jj < 32; jj++)
      if(Word[ii] >> (31-jj) & 0x00000001 == 1) {NumberOfFusesProgrammed++;}
  }
  if (incPBits) { 
    NumberOfFusesProgrammed+= (int)Bit33 + (int)Bit34;
    for (int jj= 0; jj < NUMPARITYBITS ; jj++)
      if(Word[ii] >> (31-jj) & 0x00000001 == 1) {NumberOfFusesProgrammed++;}
  }
 
  return NumberOfFusesProgrammed;

}

//Write to image with intarray
void FuseFarmRowImage::
Write(unsigned int *intarray, unsigned int numwords) {
  if (numwords <= MAXWORDS)
   for (int ii=0;ii<numwords;ii++)
     Word[ii]=intarray[ii];
}

//Read image to intarray
void FuseFarmRowImage::
Read(unsigned int *intarray, unsigned int numwords) {
  if (numwords <= MAXWORDS)
   for (int ii=0;ii<numwords;ii++)
     intarray[ii]=Word[ii];
}

//Mask image - used for ASIC alert #820
//prevent multiple blowing of fuses on Technology 6 and 7
void FuseFarmRowImage::
Mask(unsigned int *intarray, unsigned int *mask, unsigned int numwords) {
    if(numwords <= MAXWORDS)
        for(int ii=0;ii<numwords;ii++) {
            if(mask[ii] == 0) //ones complement of 0 is 0 need to handle this
                Word[ii] = intarray[ii];// same as intarray[ii] &= 0xFFFFFFFF;
            else
                Word[ii] = intarray[ii] & ~mask[ii];
        }
}

//Set all words of image to int
void FuseFarmRowImage::
Set(unsigned int intval) {
  for (int ii=0;ii<MAXWORDS;ii++)
    Word[ii]=intval;
}

//Flip the bitorder of the image
void FuseFarmRowImage::
Flip() {
  unsigned int other[MAXWORDS];
  int ii = 0;
  for (ii = 0; ii < MAXWORDS; ii++) {
    other[MAXWORDS-ii-1] = 0;
    for (int jj=0; jj < 32; jj++)
      other[MAXWORDS-ii-1] |= ((Word[ii] & (0x80000000 >> jj)) << (jj - (31 - jj)));
  }
  for (ii=0;ii<MAXWORDS;ii++)
    Word[ii]=other[ii];
}

void FuseFarmRowImage::
FlipString (char * str) {
  if (str == NULL) 
    return ;
  int len = strlen(str);
  char *tmpstr = new char[len+2];
  int ii;
  for (ii = 0; ii < len; ii++)
    tmpstr[ii] = str[len-ii-1]; //Careful not include null terminate
  tmpstr[ii] = '\0'; //Null terminate string
  strcpy(str,tmpstr); //copy it back
  delete[] tmpstr; 
  return ;
}

//Get Non-data bits
void FuseFarmRowImage::
GetProtectBits(int Technology, StringS &str) {
  str = ""; 
  StringS temp_value;
  if (Technology == 8)
   IO.Print(temp_value,"%d%d", (BoolS)Bit33, (IntS)Bit32);     
  else
   IO.Print(temp_value,"%d%d%d", (BoolS)Bit34, (BoolS)Bit33, (IntS)Bit32);
  str += temp_value;  
}  

//Set Non-data bits
void FuseFarmRowImage::
SetProtectBits(bool bit34, bool bit33, int bit32) {
  if (Bit32 > -1)
    Bit32 = bit32;
  Bit33 = bit33; 
  Bit34 = bit34;
}		             

//accessor functions for bits 32, 33, 34
bool FuseFarmRowImage::GetBit34() 
{
    return Bit34;
}

bool FuseFarmRowImage::GetBit33()
{
    return Bit33;
}

int FuseFarmRowImage::GetBit32() 
{
    return Bit32;
}

//Set the FROM row that this image represents.
void FuseFarmRowImage::
SetRowNum(int row) { 
  RowNum = (row<0) ? 0:row;             
  RowNum = (RowNum>MAXROWSINBLOCK) ? MAXROWSINBLOCK:RowNum; 
}

//Print Image in hex to screen W/ header
//Result =  'Header: LSB -> MSB' 
void FuseFarmRowImage::
Print(const char * hdr) {
  if (hdr != NULL) 
     fprintf(stdout,"%s:\t", hdr);
  for (int ii=0;ii<MAXWORDS;ii++) {
    for (int jj=0;jj<32;jj++) 
      fprintf(stdout,"%1x", ((Word[ii] >> (31-jj)) & 0x0000000000000001));
    fprintf(stdout,"-");
  }
  fprintf(stdout,"\n");
}

//Print Image in hex to screen W/ header
//Result 'MSB->LSB'
void FuseFarmRowImage::
PrintToHexStr(char * str, const char * hdr) {
  char buff[10];
  sprintf(buff,"%x", Word[MAXWORDS-1]);

  //Start it properly
  if (hdr != NULL)  
    sprintf(str,"%s: %s", hdr, buff);   
  else 
    strcpy(str, buff);
  
  for (int ii=1;ii<MAXWORDS;ii++) {
    strcat(str,"-");
    sprintf(buff,"%x", Word[MAXWORDS-1-ii]);
    strcat(str,buff);
  }
}

//Print Image in hex to screen W/ header
//Result =  'Header: LSB -> MSB' 
void FuseFarmRowImage::
PrintToStr(char * str, const char * hdr) {
   if (str== NULL ) return;
   char buff[4];

   if (hdr != NULL)
     sprintf(str,"%s: ", hdr);
      
   for (int ii=0;ii<MAXWORDS;ii++) {
     for (int jj=0;jj<32;jj++) {
	    sprintf(buff,"%1x", ((Word[ii] >> (31-jj)) & 0x0000000000000001));
	    strcat(str,buff);  //NOTE - By nature of strcat, we're inverting bit order
     }
   }
}

//Print Image in binary to str using ZeroChar and OneChar
//Result =  'LSB -> MSB' 
int FuseFarmRowImage::
PrintToVecStr(char * str, const char * ZeroChar, const char * OneChar, bool incPBits ) {
   
   if (str == NULL || ZeroChar == NULL || OneChar == NULL)
     return -1;
   if (strlen(ZeroChar)!=1 || strlen(OneChar)!=1)
     return -1;

   strcpy(str,"");
   int ii;
   for ( ii=0;ii<MAXWORDS;ii++) {
     for (int jj=0;jj<32;jj++) {
       if ((Word[ii] >> (31-jj)) & 0x0000000000000001)  
         strcat(str, OneChar);  
       else 
         strcat(str, ZeroChar);  
     }
   }
   if (incPBits) { 
     for ( ii = 0; ii < NUMPARITYBITS; ii++) {
       if ((0x00000001 << ii) & Bit32) 
         strcat( str, OneChar); 
       else 
         strcat( str, ZeroChar); 
     }    
     if (Bit33) 
       strcat( str, OneChar); 
     else 
       strcat( str, ZeroChar); 

     if (Bit34) 
       strcat( str, OneChar); 
     else 
       strcat( str, ZeroChar); 
   }
   return 0;
}

int FuseFarmRowImage::
PrintToFFarmVecStr(char * str, const char * ZeroChar, const char * OneChar, bool incPBits ) {
   
   if (str == NULL || ZeroChar == NULL || OneChar == NULL)
     return -1;
   if (strlen(ZeroChar)!=1 || strlen(OneChar)!=1)
     return -1;

   strcpy(str,"");
   int ii;
   for ( ii=0;ii<NUMBITSINROW;ii++) {
     if ((Word[ii/32] >> (31 - ii%32)) & 0x00000001)
       strcat(str, OneChar);  
     else 
       strcat(str, ZeroChar);  
   }
   if (incPBits) { 
     for ( ii = 0; ii < NUMPARITYBITS; ii++) {
       if ((0x00000001 << ii) & Bit32) 
         strcat( str, OneChar); 
       else 
         strcat( str, ZeroChar); 
     }    
     if (Bit33) 
       strcat( str, OneChar); 
     else 
       strcat( str, ZeroChar); 

     if (Bit34) 
       strcat( str, OneChar); 
     else 
       strcat( str, ZeroChar); 
   }
   return 0;
}

//Print num_bits of value to a Vector string using ZeroChar and OneChar
//Result =  'LSB -> MSB' 
int FuseFarmRowImage::
BuildVecStr(char * str, int value, int num_bits, const char * ZeroChar,
            const char * OneChar, bool incPBits ) {

   if (str == NULL || ZeroChar == NULL || OneChar == NULL 
       || value < 0 || num_bits < 1) return -1;
   if (strlen(ZeroChar)!=1 || strlen(OneChar)!=1)
     return -1;

   strcpy(str,"");
   int ii;
   for ( ii=0;ii<MAXWORDS;ii++) {
     for (int jj=0;jj<num_bits;jj++) {
	if ((0x0000000000000001 << (jj)) & value )
	  strcat(str, OneChar);  
        else 
	  strcat(str, ZeroChar);  
     }
   }
   if (incPBits) { 
     for (ii = 0; ii < NUMPARITYBITS; ii++) {
       if ((0x00000001 << ii) & Bit32) 
         strcat( str, OneChar); 
       else 
         strcat( str,ZeroChar); 
     }    
     if (Bit33) 
       strcat( str, OneChar); 
     else 
       strcat( str,ZeroChar); 

     if (Bit34) 
       strcat( str, OneChar); 
     else 
       strcat( str,ZeroChar); 
   }
   return 0;
}

int FuseFarmRowImage::
CompareImages(FuseFarmRowImage Image_golden, FuseFarmRowImage Image, bool Debug) {
  int imagesnotequal = 0;
  int bit_not_correct = 0;
  char buff[BUFSIZE];

  if (Debug) {
    sprintf(buff, "Comparing images\n  Reference_Image - Row %d", Image_golden.GetRowNum());
    Image_golden.Print((const char*)buff);
    sprintf(buff, "  Image_from_read - Row %d", Image.GetRowNum());
    Image.Print((const char*)buff);
  }

  int imgword;
  for (imgword = 0  ; imgword < MAXWORDS  ; imgword++) { 
    if (Image_golden[imgword] ^ Image[imgword]) {
        imagesnotequal++;
        break; //breaks for loop to save time
    }
  }
  
  if (imagesnotequal == 0) 
    return 0;  //If they are equal, GREAT! no need to proceed.  

  // Check for the programmed bit "1" when the bit from the golden image is "0"     
  for (imgword = 0  ; imgword < MAXWORDS  ; imgword++) { 
    for (int ii= 0; ii < 32; ii++){
        if( ((Image_golden.Word[imgword] >> (31-ii) & 0x00000001)==0) && ((Image.Word[imgword] >> (31-ii) & 0x00000001)==1) ) {
             bit_not_correct = 1; 
             return -1;
        }  
    }
  }

  //if we got here, images are not identical, and there is 
  //a possibility Image can be reblown
  return 1;
}

int FuseFarmRowImage::
UpdateWriteImage(FuseFarmRowImage Image_golden, FuseFarmRowImage Image_read ) {
  int result[32],gold[32],read[32];

  FuseFarmRowImage NewImage_to_write; //new Image cleared as declared
  for (int imgword = 0; imgword < MAXWORDS; imgword++){
    for (int ii= 0; ii < 32; ii++){
      result[ii] = ((Image_golden[imgword] >> (31-ii) & 0x00000001) && !(Image_read[imgword] >> (31-ii) & 0x00000001)? 1:0);
      NewImage_to_write[imgword] |= (result[ii] & 0x00000001) <<(31- ii);

      if(EFUSE_DEBUG){
        gold[ii] = Image_golden[imgword] >> (31-ii) & 0x00000001;
        read[ii] = Image_read[imgword] >> (31-ii) & 0x000000001;
        printf("gold:%d, read:%d, result[%d] =%d\n",gold[ii], read[ii], ii, result[ii]);
      }
    } 
    Word[imgword] = NewImage_to_write[imgword]; // update the new words to write to efuse
  } 
  return 0;
}

// class MultiSiteFuseFarmRowImage *************************************************

//Keep this out of hxx so that it only affects this file
//Only sites 1 through MAX_NUM_SITES-1 are used.
#define MAX_NUM_SITES 32  

//Constructor  - allocate FuseFarmRows, one per Active site.
MultiSiteFuseFarmRowImage::
MultiSiteFuseFarmRowImage () 
{
   //Allocate and initialize array of pointers.
   SiteArr = (FuseFarmRowImage **) new int[MAX_NUM_SITES+1];
   memset (SiteArr, (char) 0, (sizeof (int) * (MAX_NUM_SITES+1)));

   //Allocate a FusFarmRow per active site and add it's pointer to the array.
   SiteIter site_iter = ActiveSites.Begin();
   for (site_iter.Begin(); !site_iter.End(); site_iter++) {
     SITE site = site_iter.GetValue();
     if ( ((site > MAX_NUM_SITES) || (site < 1))) { 
       sprintf(TIFuseFarmErrStr, "FuseFarmRowImage:: site %d not allowed.  Please update\n"
                                 "MAX_NUM_SITES in TIFuseFarmSupport.cxx.\n", site);
       ERR.ReportError(ERR_GENERIC_CRITICAL, TIFuseFarmErrStr, UTL_VOID, NO_SITES, UTL_VOID);
       continue; //Continue the site loop without allocating this site.
     } 
     SiteArr[site] = new FuseFarmRowImage();
   }
}

//Copy Constructor - Construct and copy info from other.
MultiSiteFuseFarmRowImage::
MultiSiteFuseFarmRowImage (const MultiSiteFuseFarmRowImage &other) 
{
   //Allocate and initialize array of pointers.
   SiteArr = (FuseFarmRowImage **) new int[MAX_NUM_SITES+1];
   memset (SiteArr, (char) 0, (sizeof (int) * (MAX_NUM_SITES+1)));


   //Allocate and copy site info from other.  Don't copy Site 0.
   for (int site = 1; site <= MAX_NUM_SITES; site++) {
     if (other.SiteArr[site] != NULL) {
       SiteArr[site] = new FuseFarmRowImage();
       *SiteArr[site] = *other.SiteArr[site];//Call 'operator =' on FuseFarmRow
     }
   }
}


//Destructor - release and clear all allocated memory
MultiSiteFuseFarmRowImage::
~MultiSiteFuseFarmRowImage ()
{
   //Clear out all sites
   for (int site = 0; site <= MAX_NUM_SITES; site++) {
     if (SiteArr[site] != NULL) {
       delete SiteArr[site];
       SiteArr[site] = NULL;
     }
   }
   //DeAllocate Array of pointers     
   delete []SiteArr;
   SiteArr = NULL;
}

//Overload = operator.  Same as Copy constructor without construction.
MultiSiteFuseFarmRowImage &MultiSiteFuseFarmRowImage::
operator = (const MultiSiteFuseFarmRowImage &other)
{
   if (&other != NULL) {
     for (int site = 1; site <= MAX_NUM_SITES; site++) {
       //If it exists already, release and clear.
       if (SiteArr[site] != NULL) {
         delete SiteArr[site];
         SiteArr[site] = NULL;
       }
       //Allocate and copy site info from other
       if (other.SiteArr[site] != NULL) {
         SiteArr[site] = new FuseFarmRowImage();
         *SiteArr[site] = *other.SiteArr[site]; //Call 'operator =' on FuseFarmRow
       }
     }
   }
   return *this;
}

FuseFarmRowImage &MultiSiteFuseFarmRowImage::
operator [] (int site) const
{
   if ( ((site > MAX_NUM_SITES) || (site < 1))) { 
     sprintf(TIFuseFarmErrStr, "FuseFarmRowImage::site %d not allowed.  Please update\n"
                               "MAX_NUM_SITES in TIFuseFarmSupport.cxx.\n", site);
     ERR.ReportError(ERR_GENERIC_CRITICAL, TIFuseFarmErrStr, UTL_VOID, NO_SITES, UTL_VOID);
     site = 0; //index zero reserved to make sure we don't return NULL
   }
   if (SiteArr[site] == NULL) 
     SiteArr[site] = new FuseFarmRowImage();
   return *(SiteArr[site]);
}

// ***** class FuseFarmBlockImage  *************************************************

//Constructor  
FuseFarmBlockImage::
FuseFarmBlockImage() : BlockNum(0), StartRow(0) {
  FuseFarmInitialString = new char[FROMBLOCKSIZE]; //Largest they'll need to be
  FuseFarmFinalString = new char[FROMBLOCKSIZE];
  FuseFarmZeroString = new char[FROMBLOCKSIZE];
  strcpy(FuseFarmInitialString,"");
  strcpy(FuseFarmFinalString,"");
  strcpy(FuseFarmZeroString,"");
}


//Constructor with args 
FuseFarmBlockImage::
FuseFarmBlockImage(const char * str, int BlkNum ) : BlockNum(BlkNum), StartRow(0) {
  FuseFarmInitialString = new char[FROMBLOCKSIZE+1]; //Largest they'll need to bei +1 for EOS char 
  FuseFarmFinalString = new char[FROMBLOCKSIZE+1];
  FuseFarmZeroString = new char[FROMBLOCKSIZE+1];
  strcpy(FuseFarmInitialString,"");
  strcpy(FuseFarmFinalString,"");
  strcpy(FuseFarmZeroString,"");
  if (str != NULL && strlen(str) < FROMBLOCKSIZE)
    strcpy(FuseFarmInitialString, str);
}

//Destructor  
FuseFarmBlockImage::
~FuseFarmBlockImage() {
  if (FuseFarmInitialString!=NULL) {
    delete[] FuseFarmInitialString;
    FuseFarmInitialString = NULL;
  }
  if (FuseFarmFinalString!=NULL) {
    delete[] FuseFarmFinalString;
    FuseFarmFinalString = NULL;
  }
  if (FuseFarmZeroString!=NULL) {
    delete[] FuseFarmZeroString;
    FuseFarmZeroString = NULL;
  }
}

//overload the = operator to copy.
FuseFarmBlockImage &FuseFarmBlockImage::
operator = (const FuseFarmBlockImage &other) 
{
  if (&other != NULL) {
    if (FuseFarmInitialString!=NULL) 
      strcpy(FuseFarmInitialString, EV_NS(other.FuseFarmInitialString));
    if (FuseFarmFinalString!=NULL) 
      strcpy(FuseFarmFinalString, EV_NS(other.FuseFarmFinalString));
    if (FuseFarmZeroString!=NULL)  
      strcpy(FuseFarmZeroString, EV_NS(other.FuseFarmZeroString));
    BlockNum = other.BlockNum;
    StartRow = other.StartRow;
  }
  return *this;
}


int FuseFarmBlockImage::
SetInitString (const char * Instring, bool flip) {
  if (Instring != NULL)
    if (strlen(Instring) <= FROMBLOCKSIZE) {
       strcpy (FuseFarmInitialString, Instring);
       if (flip) FlipString(FuseFarmInitialString);
       return strlen(FuseFarmInitialString);
    }
  return -1;
}


const char * FuseFarmBlockImage::
GetInitString () {
  return  (const char *)FuseFarmInitialString; 
}

int FuseFarmBlockImage::
SetFinalString (const char * Instring, bool flip) {
  if (Instring != NULL)
    if (strlen(Instring) <= FROMBLOCKSIZE) {
       strcpy (FuseFarmFinalString, Instring);
       if (flip) FlipString(FuseFarmFinalString);
       return strlen(FuseFarmFinalString);
    }
  return -1;
}

const char * FuseFarmBlockImage::
GetFinalString () {
  return  (const char *)FuseFarmFinalString; 
}


int FuseFarmBlockImage::
SetZeroString (const char * Instring, bool flip) {
  if (Instring != NULL)
    if (strlen(Instring) <= FROMBLOCKSIZE) {
       strcpy (FuseFarmZeroString, Instring);
       if (flip) FlipString(FuseFarmZeroString);
       return strlen(FuseFarmZeroString);
    }
  return -1;
}

const char * FuseFarmBlockImage::
GetZeroString () {
  return  (const char *)FuseFarmZeroString; 
}

int FuseFarmBlockImage::
GetStartRow () {
  return  StartRow; 
}

void FuseFarmBlockImage::
SetStartRow (int  value) {
  if (value <0 || value>MAXROWSINBLOCK)
     return;
  StartRow = value; 
}

int FuseFarmBlockImage::
CutRowString(int N, char * ReturnStr) {
  if (N>MAXROWSINBLOCK || N<0 || ReturnStr == NULL)
    return -1;
  if (sizeof(ReturnStr) < NUMBITSINROW + 1)
    return -1;
  if (strlen(FuseFarmInitialString) < 1)
    return -1;
  
  //This code relies on us storing FuseFarmInitialString LSB->MSB
  if ((N*NUMBITSINROW) > (strlen(FuseFarmInitialString)-1))
    return -1; //Nth word is beyond length of string

  int len = strlen(FuseFarmInitialString);
  int ii;
  for (ii = (N*NUMBITSINROW) ; ii<((N+1)*NUMBITSINROW); ii++) {
    if (ii <= len) 
      ReturnStr[ii%NUMBITSINROW]=FuseFarmInitialString[ii];
    else 
      ReturnStr[ii%NUMBITSINROW]='0';
  }
  ReturnStr[NUMBITSINROW+1];
  FlipString(ReturnStr);
  return N;
}


int FuseFarmBlockImage::
CutRowImage(int rownum,FuseFarmRowImage& ReturnImage) {
 
  int N = rownum - StartRow; 
  if (N>MAXROWSINBLOCK || N<0 )
    return 0;
  if (strlen(FuseFarmInitialString) < 1)
    return 0;
  
  for  (int jj = 0 ; jj < MAXWORDS ; jj++)
    ReturnImage[jj] = 0;
  
  //Make sure there's data left in the string for this row (even if its just one bit).
  if ((N*NUMBITSINROW) > (strlen(FuseFarmInitialString)-1))
    return 0; //Not enough data left in FuseFarmInitialString. 

  int len = strlen(FuseFarmInitialString);
  int offset = ((N+1)*NUMBITSINROW) ; //offset variable Prevents overstepping of ReturnImage as N
                                  //increases, but still allows for multi-word images in future
  for (int ii = offset ; (ii>= N*NUMBITSINROW && ii<=len && ii>-1); ii--) 
    if (FuseFarmInitialString[ii-1]=='1') ReturnImage[(offset-ii)/32] |= (0x00000001<<((offset-ii)%32));

  ReturnImage.SetRowNum(rownum);

  return 1;

}

int FuseFarmBlockImage::
FlipString (char * str) {
  if (str == NULL) 
    return -1;
  int len = strlen(str);
  char *tmpstr = new char[len+2];
  int ii;
  for (ii = 0; ii < len; ii++)
    tmpstr[ii] = str[len-ii-1]; //Careful not include null terminate
  tmpstr[ii] = '\0'; //Null terminate string
  strcpy(str,tmpstr); //copy it back
  delete[] tmpstr; 
  return 1;
}

void FuseFarmBlockImage::
UpdateFinalString(FuseFarmRowImage Image, bool Debug) {
  char buff[FROMBLOCKSIZE+1];
  Image.PrintToVecStr(buff);
  strcat(FuseFarmFinalString, buff); 
  if (Debug) printf ("\nFinalString Updated to: \n%s\n", EV_NS(FuseFarmFinalString));
}

void FuseFarmBlockImage::
UpdateZeroString(FuseFarmRowImage Image, bool Debug) {
  char buff[FROMBLOCKSIZE+1];
  Image.PrintToVecStr(buff);
  strcat(FuseFarmZeroString, buff);
  if (Debug) printf ("\nZeroString Updated to: \n%s\n", EV_NS(FuseFarmZeroString));
}

void FuseFarmBlockImage::
CleanupBeforeExit(StringS &ReturnString) {
  //very important to clear these global values and set the outputs before leaving.  
  //To make sure this previous data is not around to accidentally be used for next
  //Call to this method.
  if (strlen(FuseFarmFinalString)) ReturnString = FuseFarmFinalString;
  else ReturnString = FuseFarmZeroString;
 
  FuseFarmGoldenString = ""; 
  FuseFarmGoldenStartRow = 0;
}


void FuseFarmBlockImage::
CleanupBeforeExit() {
  //very important to clear these global values and set the outputs before leaving.  
  //To make sure this previous data is not around to accidentally be used for next
  //Call to this method.
  FuseFarmGoldenString = ""; 
  FuseFarmGoldenStartRow = 0;
}

// ***** class MultiSiteFuseFarmBlockImage  *************************************************

//Constructor  - allocate FuseFarmBlocks, one per Active site.
MultiSiteFuseFarmBlockImage::
MultiSiteFuseFarmBlockImage () 
{
   //Allocate and initialize array of pointers.
   SiteArr = (FuseFarmBlockImage **) new int[MAX_NUM_SITES+1];
   memset (SiteArr, (char) 0, (sizeof (int) * (MAX_NUM_SITES+1)));

   //Allocate a FusFarmBlock per active site and add it's pointer to the array.
   SiteIter site_iter = ActiveSites.Begin();
   for (site_iter.Begin(); !site_iter.End(); site_iter++) {
     SITE site = site_iter.GetValue();
     if ( ((site > MAX_NUM_SITES) || (site < 1))) { 
       sprintf(TIFuseFarmErrStr, "FuseFarmBlockImage::site %d not allowed.  Please update\n"
                                 "MAX_NUM_SITES in TIFuseFarmSupport.cxx.\n", site);
       ERR.ReportError(ERR_GENERIC_CRITICAL, TIFuseFarmErrStr, UTL_VOID, NO_SITES, UTL_VOID);
       continue; //Continue the site loop without allocating this site.
     } 
     SiteArr[site] = new FuseFarmBlockImage();
   }
}

//Copy Constructor - Construct and copy info from other.
MultiSiteFuseFarmBlockImage::
MultiSiteFuseFarmBlockImage (const MultiSiteFuseFarmBlockImage &other) 
{
   //Allocate and initialize array of pointers.
   SiteArr = (FuseFarmBlockImage **) new int[MAX_NUM_SITES+1];
   memset (SiteArr, (char) 0, (sizeof (int) * (MAX_NUM_SITES+1)));


   //Allocate and copy site info from other
   for (int site = 1; site <= MAX_NUM_SITES; site++) {
     if (other.SiteArr[site] != NULL) {
       SiteArr[site] = new FuseFarmBlockImage();
       *SiteArr[site] = *other.SiteArr[site]; //Call 'operator =' on FuseFarmBlock
     }
   }
}

//Destructor - release and clear all allocated memory
MultiSiteFuseFarmBlockImage::
~MultiSiteFuseFarmBlockImage ()
{
   //Clear out all sites
   for (int site = 0; site <= MAX_NUM_SITES; site++) {
     if (SiteArr[site] != NULL) {
       delete SiteArr[site];
       SiteArr[site] = NULL;
     }
   }
   //DeAllocate Array of pointers     
   delete []SiteArr;
   SiteArr = NULL;
}

//Overload = operator.  Same as Copy constructor without construction.
MultiSiteFuseFarmBlockImage &MultiSiteFuseFarmBlockImage::
operator = (const MultiSiteFuseFarmBlockImage &other)
{
   if (&other != NULL) {
     for (int site = 1; site <= MAX_NUM_SITES; site++) {
       //If it exists already, release and clear.
       if (SiteArr[site] != NULL) {
         delete SiteArr[site];
         SiteArr[site] = NULL;
       }
       //Allocate and copy site info from other
       if (other.SiteArr[site] != NULL) {
         SiteArr[site] = new FuseFarmBlockImage();
         *SiteArr[site] = *other.SiteArr[site];//Call 'operator =' on FuseFarmBlock
       }
     }
   }
   return *this;
}

FuseFarmBlockImage &MultiSiteFuseFarmBlockImage::
operator [] (int site) const
{
   if ( ((site > MAX_NUM_SITES) || (site < 1))) { 
     sprintf(TIFuseFarmErrStr, "FuseFarmBlockImage::site %d not allowed.  Please update\n"
                               "MAX_NUM_SITES in TIFuseFarmSupport.cxx.\n", site);
     ERR.ReportError(ERR_GENERIC_CRITICAL, TIFuseFarmErrStr, UTL_VOID, NO_SITES, UTL_VOID);
     site = 0; //index zero is reserved to make sure we don't return NULL
   }
   if (SiteArr[site] == NULL) 
     SiteArr[site] = new FuseFarmBlockImage();
   return *(SiteArr[site]);
}

void MultiSiteFuseFarmBlockImage::
CleanupBeforeExit() {
  for (int site = 0; site <= MAX_NUM_SITES; site++) 
    if (SiteArr[site] != NULL) 
      SiteArr[site] -> CleanupBeforeExit();
}

// ***** class FuseFarmVectorOps  *************************************************

//Constructor  
FuseFarmVectorOps::
FuseFarmVectorOps() {
  strcpy(RowBlockAddr,"");
  strcpy(ProgData,"");
  strcpy(ReadModeData,"");
  strcpy(WriteModeData,"");
}

void FuseFarmVectorOps::
split4vecs(int *vec, int &tmpint) {
  for (int ii = 0; ii < 4; ii++) vec[ii] = (tmpint >> ((3-ii)*8)) & 0x000000ff;
}
void FuseFarmVectorOps::
join4vecs(int *vec, int &tmpint) {
  tmpint = 0;
  for (int ii = 0; ii < 4; ii++) tmpint |= (vec[ii] &0x000000ff) << ((3-ii)*8);
}
void FuseFarmVectorOps::
split8vecs(int *vec, int &tmpint) {
  for (int ii = 0; ii < 8; ii++) vec[ii] = (tmpint >> (ii*4)) & 0x0000000f;
}
void FuseFarmVectorOps::
join8vecs(int *vec, int &tmpint) {
  tmpint = 0;
  for (int ii = 0; ii < 8; ii++) tmpint |= (vec[ii] &0x0000000f) << (ii*4);
}

BoolM FuseFarmVectorOps::
FuseFarmSet (int ThreadNum, const char* start_label, StringM ms_data, PinML MyOutPin) {

  BoolM retval = false;

  if (MyOutPin.GetNumPins() != 1) 
    return retval;
  if (strlen(start_label) < 1 ) 
    return retval;

  SiteIter site_iter = ActiveSites.Begin();
  SITE site;

  for (site_iter.Begin(); !site_iter.End(); site_iter++) { 
    site = site_iter.GetValue();        
    if ((ms_data[site] == "") || (ms_data[site] == UTL_VOID) || (strspn(ms_data[site],"LH") != strlen(ms_data[site]))) {
      sprintf(TIFuseFarmErrStr, "FuseFarmSet::ERROR - Data is empty \n\tor \n" 
                                "# of 01 / LH characters does not match the data length.");
      ERR.ReportError(ERR_GENERIC_CRITICAL, TIFuseFarmErrStr, UTL_VOID, site, UTL_VOID);
      return retval;
    }
  }

  
  // Note : start label should be in format <pattern name>.<label>.
  PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
  PatternBurst burst = pattern_setup.GetPatternBurst(ThreadNum);
  Pattern Pat = burst.GetPattern(DefRowInThread);  
  StringS LabelName;
  IO.Print(LabelName, "%s%s%s", Pat.GetName(),(StringS)".", (StringS)start_label);
  
  StringML vec_data;
  vec_data.PushBack(ms_data);
  
  //Call the Etic
/*cac
  UnsignedM BitsUpdated = DIGITAL.ModifyVectors( MyOutPin, pattern_setup.GetPatternBurst(ThreadNum).GetName(), LabelName, vec_data ); 
  for (site_iter.Begin(); !site_iter.End(); site_iter++) { 
    site = site_iter.GetValue();        
    if (RunTime.ConnectedToTester()) {
       if (BitsUpdated[site] != (int)(ms_data[site].Length())) { 
        sprintf(TIFuseFarmErrStr, "FuseFarmSet::ERROR - ModifyVectors modified %d bits "
                                  "in pattern. This should be equal to length of data input %d.\n"
                                  "Data input was %s\n", (int)BitsUpdated[site], 
                                  (int)ms_data[site].Length(), (const char*)ms_data[site]); 
        ERR.ReportError(ERR_GENERIC_CRITICAL, TIFuseFarmErrStr, UTL_VOID, site, UTL_VOID);
	return false;
      }
    }
  }
cac */
  return false; //cac changed to false
}

bool FuseFarmVectorOps::
FuseFarmSet (int ThreadNum, const char* start_label, const char* data , PinML MyOutPin) {

  bool retval = false;

  if (MyOutPin.GetNumPins() != 1) 
    return retval;
  if (strlen(start_label) < 1 || strlen(data) < 1 ) 
    return retval;
  //strspn returns the length of string data that is made 
  //up of L and H (should be the whole thing)
  if (strspn(data,"LH") != strlen(data)) {
    sprintf(TIFuseFarmErrStr, "FuseFarmSet::ERROR - # of 01/LH characters does not match the data length.");
    ERR.ReportError(ERR_GENERIC_CRITICAL, TIFuseFarmErrStr, UTL_VOID, NO_SITES, UTL_VOID);
    return retval;
  }
  
  // Note : start label should be in format <pattern name>.<label>.
  PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
  PatternBurst burst = pattern_setup.GetPatternBurst(ThreadNum);
  Pattern Pat = burst.GetPattern(DefRowInThread);  
  StringS LabelName;
  IO.Print(LabelName, "%s%s%s", Pat.GetName(),(StringS)".", (StringS)start_label);
  
  StringML vec_data;
  vec_data.PushBack(data);
  
  //Call the Etic
/*cac
  UnsignedM BitsUpdated = DIGITAL.ModifyVectors( MyOutPin, pattern_setup.GetPatternBurst(ThreadNum).GetName(), LabelName, vec_data );
  
  SiteIter site_iter = ActiveSites.Begin();
  SITE site;
 
  for (site_iter.Begin(); !site_iter.End(); site_iter++) { //This would run only once if FuseFarmSet was called for one site
    site = site_iter.GetValue(); 
    if (RunTime.ConnectedToTester()) {
       if (BitsUpdated[site] != strlen(data)) { 
        sprintf(TIFuseFarmErrStr, "FuseFarmSet::ERROR - ModifyVectors modified %d bits "
                                "in pattern. This should be equal to length of data input %d.\n"
                                "Data input was %s\n", (int)BitsUpdated[site],
                                strlen(data), data); 
        ERR.ReportError(ERR_GENERIC_CRITICAL, TIFuseFarmErrStr, UTL_VOID, NO_SITES, UTL_VOID);
        return false;

       }
    }
   }
cac */   return false; //cac changed to false

}


bool FuseFarmVectorOps::
FuseFarmGet (int ThreadNum, const char* start_label, FuseFarmRowImage &Image , PinML MyOutPin, int rowaddr, SITE Site) {

  if (MyOutPin.GetNumPins() != 1) 
    return false;

  int numexecs = 1;

  //int startcycle = PLID.Cycles(); // PLID not supported. May be need to get start cycle instead of label from user
  int startcycle;
  //Call the etic
  PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
  DigitalPackedFailsStruct MyData = DIGITAL.CaptureAllCycles( MyOutPin, pattern_setup.GetPatternBurst(ThreadNum).GetName(), numexecs, DIGITAL_PACK_BY_PINS, startcycle, (NUMBITSINROW+3) );
  UnsignedM len = MyData.CycleCount;
  UnsignedM1D data = MyData.Data; 
 
  if (len[Site] == 0)  {
      ERR.ReportError(ERR_GENERIC_CRITICAL, "FuseFarmGet:: Length of returned data OR the returned data is empty.\n", UTL_VOID, Site, UTL_VOID);
      return(false);
  }

  Image.Set(0); // Sets all words of Image to zero

  //Copy the data into an FFRowImage       
  for (int pin = 0 ; pin <  MyOutPin.GetNumPins();  pin++) {
    int Word;
    for (Word = 0; Word < MAXWORDS; Word++) 
      Image[(pin*MAXWORDS)+Word] = data[Site][(pin*MAXWORDS)+Word];
    int PWord = data[Site][(pin*MAXWORDS)+Word];
    Image.SetProtectBits((PWord & 0x20000000)>>29, (PWord & 0x40000000)>>30, (PWord & 0x80000000)>>31);  
  }

  //Set the rownumn into the image 
  Image.SetRowNum(rowaddr);
  
  return true;
} 

BoolM FuseFarmVectorOps::
FuseFarmGet (int ThreadNum, const char* start_label, MultiSiteFuseFarmRowImage &MultiSiteImage, PinML MyOutPin, int rowaddr) {

  if (MyOutPin.GetNumPins() != 1) 
    return false;

  int numexecs = 1;

  //int startcycle = PLID.Cycles(); // PLID not supported. May be need to get start cycle instead of label from user
  int startcycle;
  //Call the etic  
  PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
  DigitalPackedFailsStruct MyData = DIGITAL.CaptureAllCycles( MyOutPin, pattern_setup.GetPatternBurst(ThreadNum).GetName(), numexecs, DIGITAL_PACK_BY_PINS, startcycle, (NUMBITSINROW+3) );
  UnsignedM len = MyData.CycleCount;
  UnsignedM1D data = MyData.Data;  
  
  SiteIter site_iter = ActiveSites.Begin();
  SITE Site;

  for (site_iter.Begin(); !site_iter.End(); site_iter++) { 
      Site = site_iter.GetValue();        
      if (len[Site] == 0) 
      {
	 ERR.ReportError(ERR_GENERIC_CRITICAL, "FuseFarmGet:: Length of returned data OR the returned data is empty.\n", UTL_VOID, Site, UTL_VOID);
         return(false);
      }
      FuseFarmRowImage &Image = MultiSiteImage[Site];
      if (&Image == NULL) {
	 ERR.ReportError(ERR_GENERIC_CRITICAL, "Error with multi-site image.\n", UTL_VOID, Site, UTL_VOID);
         return(false);
      }

      Image.Set(0); // Sets all words of Image to zero

      //Copy the data into an FFRowImage       
      for (int pin = 0 ; pin <  MyOutPin.GetNumPins();  pin++) {
         int Word;
         for (Word = 0; Word < MAXWORDS; Word++) 
            Image[(pin*MAXWORDS)+Word] = data[Site][(pin*MAXWORDS)+Word];
            int PWord = data[Site][(pin*MAXWORDS)+Word];
            Image.SetProtectBits((PWord & 0x20000000)>>29, (PWord & 0x40000000)>>30, (PWord & 0x80000000)>>31);  
      }

      //Set the rownum into the image 
      Image.SetRowNum(rowaddr);
  }

  return true;

}

TMResultM FuseFarmVectorOps::
RunPat(int Pattern_index, bool Override_fails) {

  TMResultM  EVt_test_result = TM_PASS;
  PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
  if(!Override_fails){
    EVt_test_result = DIGITAL.TestPattern (pattern_setup.GetPatternBurst(Pattern_index).GetName());
  } 
  else {
    DIGITAL.ExecutePattern(pattern_setup.GetPatternBurst(Pattern_index).GetName());    
  }

  return(EVt_test_result);
}

bool FuseFarmVectorOps::
Wait(float delay_value) {
  if (delay_value > 1e-6)  // 1uS or less is less than overhead.
    TIME.Wait(delay_value);
  return(true);
}

bool FuseFarmVectorOps::
SetSupply(PinML Pin, float value) {

   bool all_power = true;   
   PintypeTypeS1D Pin_Type = Pin.GetBasicTypes();
   
   for (int pin_counter = 0 ; pin_counter <  Pin.GetNumPins();  pin_counter++) {
     if(Pin_Type[pin_counter] == PINTYPE_POWER_PIN)
       all_power = true;
     else{
       all_power = false;
       break;
     }
   }
   if(all_power == true)
     VI.ForceV(Pin,value);
   else {
     printf("TIFuseFarmProg::SetSupply: ERROR - Need to supply a power pin for 'VddPin' and 'VppPin' arguments\n"); 
     return(false);
   }
   
   return true;
}
bool FuseFarmVectorOps::
SetSupply(PinML Pin, FloatM1D value) {

   bool all_power = true;   
   PintypeTypeS1D Pin_Type = Pin.GetBasicTypes();
   
   for (int pin_counter = 0 ; pin_counter <  Pin.GetNumPins();  pin_counter++) {
     if(Pin_Type[pin_counter] == PINTYPE_POWER_PIN)
       all_power = true;
     else{
       all_power = false;
       break;
     }
   }
   if(all_power == true)
     VI.ForceV(Pin,value);
   else {
     printf("TIFuseFarmProg::SetSupply: ERROR - Need to supply a power pin for 'VddPin' and 'VppPin' arguments\n"); 
     return(false);
   }
   
   return true;
}

void FuseFarmVectorOps::
BuildRowBlockAddr(int Block, int Row) {
   char str[NUMBITSINROW+1] = "";
   int pad = (NUMBITSINROW - NUMROWADDRBITS - NUMBLKADDRBITS);
   if (pad < 0) return;

   //str ends up LSB->MSB
   int index =  0;
   int ii;

   for ( ii = 0; ii < NUMROWADDRBITS; ii++)
     str[index++] = ((0x00000001 << ii) & Row) ? 'H' : 'L';
   for ( ii = 0; ii < NUMBLKADDRBITS; ii++) 
     str[index++] = ((0x00000001 << ii) & Block) ? 'H' : 'L';
   for ( ii = 0; ii < pad; ii++) 
     str[index++] = 'L';
   str[index] = '\0'; //Null terminate the string

   if (strlen(str) == NUMBITSINROW) {
     strcpy( RowBlockAddr, str);
     if (DEBUG) printf("\nRowBlockAddr: %s",EV_NS(RowBlockAddr));    
   }
   return;
}

void FuseFarmVectorOps::
BuildProgData(FuseFarmRowImage Image, StringS paritystr) {

     char datastr[NUMBITSINROW+4];
     Image.PrintToFFarmVecStr(datastr); //Does not include Protect bits
     
     int i = 0;
     int paritylen = 0;
     paritylen = paritystr.Length();
   
     if (paritylen > 0) {
       for (i = (paritylen-1); i >= 0; i--) {
         if (paritystr[i] == '1') 
              strcat(datastr, "H"); 
         else strcat(datastr, "L");
       }
     }
       
     strcpy(ProgData, datastr); 

}

void FuseFarmVectorOps::
FlipString (char * str) {
  if (str == NULL) 
    return ;
  int len = strlen(str);
  char *tmpstr = new char[len+2];
  int ii;
  for (ii = 0; ii < len; ii++)
    tmpstr[ii] = str[len-ii-1]; //Careful not include null terminate
  tmpstr[ii] = '\0'; //Null terminate string
  strcpy(str,tmpstr); //copy it back
  delete[] tmpstr; 
  return ;
}

int FuseFarmVectorOps::
BuildC027RepImage(FuseFarmRowImage &Image, int rowtorepair, bool loadscanchain, 
                  bool bit34, bool bit33, int bit32) {

  //This function deals with C027 technologies.  Add more functions if needed for other technologies.
  //For C027, bits[0:5] = address of row to repair, bit[6] redundancy enable, bit[31] LoadFuseScanChain Disable.


  unsigned int tmpint = 0; 
  if (rowtorepair <1 || rowtorepair > MAXROWSINBLOCK )
     return -1;
  Image.Set(0); //Clear entire image
  tmpint = rowtorepair & 0x0000003f; //Grab the bottom six bits of current row num.
  tmpint |= 0x00000040; //Add the Redundancy enable bit
  if (loadscanchain)
    tmpint |= 0x80000000; //Add the LoadFuseScanChain disable bit
  Image[0] = tmpint; 
  Image.SetProtectBits(bit34, bit33, bit32);
  Image.SetRowNum(0);
  Image.Flip();
  return 0;
}

// END CLASS DEFINITIONS     ********************************************

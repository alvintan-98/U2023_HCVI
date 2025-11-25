/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name: TIFFBuildDieID.cpp                 ***/
/***                    Description: TIFFBuildDieID source file       ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/
#include <Unison.h>
#include "TITypes.hxx"
#include "TIFuseFarmSupport.h"
#include <mtplib/mtp_endian.hxx>

//cac #define DEBUG 0
#undef  BUFSIZE
#define BUFSIZE  256
#define CHECKSUMWIDTH 14  //Number of bits used for checksum
#undef  MAXWORDS
#define MAXWORDS MAXNUMBITS/32 
#define EVt_PARAM_CHECK_ON true

char ErrStr[BIGBUFSIZE] = "";

//declared in TIFFProg.cxx, we import them here.
//We use this to pass data to TIFFProg
extern StringM FuseFarmGoldenString;
extern IntM FuseFarmGoldenStartRow;

//enums imported from TIFFBuildDieID.hxx
enum FFTech { C027_R1p21 = 0,
	      C027_R1p33 = 1,
	      C021 = 2,
	      C021_LBEBITS = 3,
	      C021_MAKEBITS = 4,
	      C021_ALLBITS = 5,
	      C021_GS60 = 6,
	      C014 = 7,
	      C014_SR70 = 8
}; // enum FFTech
enum ChkSumBits { No_LBE_MAKE = 0,
		  LBEBITS = 1,
		  MAKEBITS = 2,
		  ALLBITS = 3
}; // enum ChkSumBits

// CLASS DECLARATION ***********************************************************


//Change if adding another fab to enum TIFabs;
const char UMCIFABCODE           = 'S';    /* FS_UMCI     UMCi       (300mm)           */
const char UMC12AFABCODE         = 'K';    /* FS_UMC12A   UMCFAB12A  (300mm)           */
const char SMIC12EFABCODE        = 'E';    /* FS_SMIC12E  SMIC       (300mm)           */
const char KFABFABCODE           = 'D';    /* KFAB        KFAB       (200mm)           */
const char TSMC12FABCODE         = 'N';    /* FS_TSMC12   TSMCFAB12  (300mm)           */
const char SMIC8AFABCODE         = 'A';    /* FS_SMIC8A   SMIC       (200mm)           */
const char DMOS6FABCODE          = '4';    /* DM6FAB      DMOS6      (300mm)           */
const char UMC8DFABCODE          = 'Q';    /* FS_UMC      UMCFAB8D   (200mm)           */
const char TSMC14FABCODE         = 'P';    /* FS_TSMC14   TSMCFAB14  (300mm)           */
const char CSM7FABCODE           = '7';    /* FS_CSM7     CSM7       Chartered Fab 7   */
const char SAMSUNG1FABCODE       = 'N';    /* FS_SAMSUNG1 SAMSUNG                      */
const char RFABFABCODE           = '8';    /* FS_RFAB     RFAB                         */

enum TIFabs {
	    UMCISITE        = 0,
	    UMC12ASITE      = 1,
	    SMIC12ESITE     = 2,
	    KFABSITE        = 3,
	    TSMC12SITE      = 4,
	    SMIC8ASITE      = 5,
	    DMOS6SITE       = 6,
	    UMC8DSITE       = 7,
	    TSMC14SITE      = 8,
	    CSM7SITE        = 9,
	    SAMSUNGSITE     = 10,
	    RFABSITE        = 11,
	    MAXNUMFABS      = 12  //Useful 'for(ii=0;ii<MAXTIFABS;ii++)' 
};
   /******************************************************************************************************************
  *  DieID Register Format:  Q127-Q0                                                                                 *
  *                                                                                                                  *
  *                        C027 R1.21                     C027 R1.33                         C021 & C014             *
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

class C027Tech1P21DieID {

 // total number of bits here SHOULD be <= MAXNUMBITS
 // If you add a field, add the appropriate methods to read and write to those fields
  
  private:

   BITFIELD3(   
    int  unused                 : 1,
    int  checksum               : 14,
    int  reserved2              : 17
   )
   BITFIELD3(   
    int  reserved1              : 30,
    int  memrepaired            : 1,
    int  testcode               : 1
   )
   BITFIELD3(   
    int  designrev              : 4,
    int  fabcode                : 4,
    int  lotnumber              : 24
   )
   BITFIELD3(   
    int  wafernumber            : 8,
    int  ycoord                 : 12,
    int  xcoord                 : 12
   )

  public:

  //Note These functions don't take up memory in a variable decared as TIDieIDbyfield.
  //The number of bytes associated with a variable of type TIDieIDbyfield is the 
  //sum of the field lengths in the private section of this class 
  //(IE 1+14+17+30+1+1+4+4+24+8+12+12 = 128 bits = four int32 words.
  //This is why the union below works.

  void  SetXcoord(int setval)    {if (setval>0 && setval<4096) xcoord = setval;}
  void  SetYcoord(int setval)    {if (setval>0 && setval<4096) ycoord = setval;}
  void  SetWafNumber(int setval) {if (setval>0 && setval<=255) wafernumber = setval;} 
  void  SetLotNumber(int setval) {if (setval>0 && setval<=16777215) lotnumber = setval;}
  void  SetFabcode(int fabtoset) {if (fabtoset <= MAXNUMFABS) fabcode = fabtoset;}
  void  SetFabcode(char codetowrite) { 
	    switch (codetowrite) {
            case UMCIFABCODE    : fabcode = UMCISITE;    break;
            case UMC12AFABCODE  : fabcode = UMC12ASITE;  break;
            case SMIC12EFABCODE : fabcode = SMIC12ESITE; break;
            case KFABFABCODE    : fabcode = KFABSITE;    break;
            case TSMC12FABCODE  : fabcode = TSMC12SITE;  break;
            case SMIC8AFABCODE  : fabcode = SMIC8ASITE;  break;
            case DMOS6FABCODE   : fabcode = DMOS6SITE;   break;
            case UMC8DFABCODE   : fabcode = UMC8DSITE;   break;
            case TSMC14FABCODE  : fabcode = TSMC14SITE;  break;
            case RFABFABCODE    : fabcode = RFABSITE;    break;
		} //end switch
  }
  void  SetDesignRev(int setval) {if (setval>0 && setval<=15) designrev = setval;}
  void  SetTestCode(int setval) {if (setval>0 && setval<=1) testcode = setval;} 
  void  SetMemRepaired(int setval) {if (setval>0 && setval<=1) memrepaired = setval;} 
  void  SetReservedNum(int setval1, int setval2) { 
            reserved2 = setval2;
            reserved1 = setval1;
  }
  void  AddChecksum (int chksum) { checksum = chksum; }
  void  SetUnused(int setval) {if (setval>0 && setval<=1) unused = setval;}  

  
  char  GetDesRev() {
        char devdesrev = (designrev != 0) ? (designrev+64) : 'Z';
        return devdesrev;
  }
  int GetReservedNum() {
        int ReservedNum = 0; 
        ReservedNum |= reserved1; 
        ReservedNum = ReservedNum << 30; 
        ReservedNum |= reserved2;
        return ReservedNum;  
  }
};
	
class C027Tech1P33DieID {

 // total number of bits here SHOULD be <= MAXNUMBITS
 // If you add a field, add the appropriate methods to read and write to those fields
  
  private:

   BITFIELD3(
    int  unused                 : 1,
    int  checksum               : 14,
    int  reserved22             : 17
   )
   BITFIELD6(
    int  reserved2              : 24,
    int  reserved4              : 1,
    int  reserved3              : 1,
    int  fabcodebe              : 4,
    int  memrepaired            : 1,
    int  designrev2             : 1
   ) 
   BITFIELD3( 
    int  designrev              : 4,
    int  fabcode                : 4,
    int  lotnumber              : 24
   )
   BITFIELD4( 
    int  reserved1              : 2,
    int  wafernumber            : 6,
    int  ycoord                 : 12,
    int  xcoord                 : 12
   )

  public:

  void  SetXcoord(int setval) {if (setval>0 && setval<4096) xcoord = setval;}
  void  SetYcoord(int setval) {if (setval>0 && setval<4096) ycoord = setval;}
  void  SetWafNumber(int setval) {if (setval>0 && setval<64) wafernumber = setval;} 
  void  SetReservedNum(int setval) {if (setval>0 && setval<=3) reserved1 = setval;} 
  void  SetLotNumber(int setval) {if (setval>0 && setval<=16777215) lotnumber = setval;}
  void  SetFabcode(int fabtoset) {if (fabtoset <= MAXNUMFABS) fabcode = fabtoset;}
  void  SetFabcode(char codetowrite) { 
        switch (codetowrite) {
            case UMCIFABCODE    : fabcode = UMCISITE;    break;
            case UMC12AFABCODE  : fabcode = UMC12ASITE;  break;
            case SMIC12EFABCODE : fabcode = SMIC12ESITE; break;
            case KFABFABCODE    : fabcode = KFABSITE;    break;
            case TSMC12FABCODE  : fabcode = TSMC12SITE;  break;
            case SMIC8AFABCODE  : fabcode = SMIC8ASITE;  break;
            case DMOS6FABCODE   : fabcode = DMOS6SITE;   break;
            case UMC8DFABCODE   : fabcode = UMC8DSITE;   break;
            case TSMC14FABCODE  : fabcode = TSMC14SITE;  break;
            case RFABFABCODE    : fabcode = RFABSITE;    break;
        } //end switch
  }
  void  SetDesignRev(int setval) {
        if (setval>0 && setval<=25) {
            designrev2  = (setval >> 4) & 0x1;
            designrev = setval & 0xf;
        }
  }
  void  SetMemRepaired(int setval) {if (setval>0 && setval<=1) memrepaired = setval;} 
  void  SetFabcodeBE(int fabtosetBE) { if (fabtosetBE <= MAXNUMFABS) fabcodebe = fabtosetBE;}
  void  SetFabcodeBE(char codetowriteBE) { 
	    switch (codetowriteBE) {
            case UMCIFABCODE    : fabcodebe = UMCISITE;    break;
            case UMC12AFABCODE  : fabcodebe = UMC12ASITE;  break;
            case SMIC12EFABCODE : fabcodebe = SMIC12ESITE; break;
            case KFABFABCODE    : fabcodebe = KFABSITE;    break;
            case TSMC12FABCODE  : fabcodebe = TSMC12SITE;  break;
            case SMIC8AFABCODE  : fabcodebe = SMIC8ASITE;  break;
            case DMOS6FABCODE   : fabcodebe = DMOS6SITE;   break;
            case UMC8DFABCODE   : fabcodebe = UMC8DSITE;   break;
            case TSMC14FABCODE  : fabcodebe = TSMC14SITE;  break;
		} //end switch
  }
  void  SetReserved3Num(int setval) {if (setval>0 && setval<=1) reserved3 = setval;} 
  void  SetReserved4Num(int setval) {if (setval>0 && setval<=1) reserved4 = setval;} 
  void  SetReserved2Num(int setval2, int setval22) { 
            reserved22 = setval22;
            reserved2 = setval2;
  }
  void  AddChecksum (int chksum) { checksum = chksum;}
  void  SetUnused(int setval) {if (setval>0 && setval<=1) unused = setval;}  

}; 

class C021DieID {

 // total number of bits here SHOULD be <= MAXNUMBITS
 // If you add a field, add the appropriate methods to read and write to those fields
  
  private:

   BITFIELD5(
    int  unused                 : 1,
    int  checksum               : 14,
    int  reserved3              : 11,
    int  memrepaired            : 1,
    int  designrev              : 5
   )
   BITFIELD1(
    int  reserved2              : 32
   )
   BITFIELD3(
    int  fabcodebe              : 3,
    int  fabcode                : 5,
    int  lotnumber              : 24
   )
   BITFIELD4(
    int  reserved1              : 2,
    int  wafernumber            : 6,
    int  ycoord                 : 12,
    int  xcoord                 : 12
   )

  public:
 
  void  SetXcoord(int setval) {if (setval>0 && setval<4096) xcoord = setval;}
  void  SetYcoord(int setval) {if (setval>0 && setval<4096) ycoord = setval;}
  void  SetWafNumber(int setval) {if (setval>0 && setval<64) wafernumber = setval;} 
  void  SetReservedNum(int setval) {if (setval>0 && setval<=3) reserved1 = setval;} 
  void  SetLotNumber(int setval) {if (setval>0 && setval<=16777215) lotnumber = setval;}
  void  SetFabcode(int fabtoset) {if (fabtoset <= MAXNUMFABS) fabcode = fabtoset;}
  void  SetFabcode(char codetowrite, int FabSite) { 
        switch (codetowrite) {
            case UMCIFABCODE    : fabcode = UMCISITE;    break;
            case UMC12AFABCODE  : fabcode = UMC12ASITE;  break;
            case SMIC12EFABCODE : fabcode = SMIC12ESITE; break;
            case KFABFABCODE    : fabcode = KFABSITE;    break;
            case TSMC12FABCODE  : if (FabSite==FS_TSMC12) 
                                                 fabcode = TSMC12SITE; 
                                           else  fabcode = SAMSUNGSITE; 
                                           break;
            case SMIC8AFABCODE  : fabcode = SMIC8ASITE;  break;
            case DMOS6FABCODE   : fabcode = DMOS6SITE;   break;
            case UMC8DFABCODE   : fabcode = UMC8DSITE;   break;
            case TSMC14FABCODE  : fabcode = TSMC14SITE;  break;
            case CSM7FABCODE    : fabcode = CSM7SITE;    break;
        } //end switch
  }
  void  SetFabcodeBE(int fabtosetBE) { if (fabtosetBE <= MAXNUMFABS) fabcodebe = fabtosetBE;}
  void  SetFabcodeBE(char codetowriteBE, int FabSite) { 
	    switch (codetowriteBE) {
            case UMCIFABCODE    : fabcodebe = UMCISITE;    break;
            case UMC12AFABCODE  : fabcodebe = UMC12ASITE;  break;
            case SMIC12EFABCODE : fabcodebe = SMIC12ESITE; break;
            case KFABFABCODE    : fabcodebe = KFABSITE;    break;
            case TSMC12FABCODE  : if (FabSite==FS_TSMC12) 
                                                 fabcodebe = TSMC12SITE; 
                                           else  fabcodebe = SAMSUNGSITE; 
                                           break;
            case SMIC8AFABCODE  : fabcodebe = SMIC8ASITE;  break;
            case DMOS6FABCODE   : fabcodebe = DMOS6SITE;   break;
            case UMC8DFABCODE   : fabcodebe = UMC8DSITE;   break;
            case TSMC14FABCODE  : fabcodebe = TSMC14SITE;  break;
            case CSM7FABCODE    : fabcodebe = CSM7SITE;    break;
		} //end switch
  }
  void  SetReserved2Num(int setval) { reserved2 = setval;}
  void  SetDesignRev(int setval) {if (setval>0 && setval<=25) designrev = setval;}
  void  SetMemRepaired(int setval) {if (setval>0 && setval<=1) memrepaired = setval;} 
  void  SetReserved3Num(int setval) {if (setval>0 && setval<=2047) reserved3 = setval;} 
  void  AddChecksum (int chksum) { checksum = chksum;}
  void  SetUnused(int setval) {if (setval>0 && setval<=1) unused = setval;}  

}; 
  
union FuseFarmDieIDImage {

  //this union Allows access to our DieIDImage either by fields 
  //(TIDieIDfields),or bulk - by reading and writing whole 32 bit words.
  //As long as the number of bits are the same, you can add another class
  //to this union, representing another technology

  unsigned int Word[MAXWORDS];
  C027Tech1P21DieID DieIDTech1P21;
  C027Tech1P33DieID DieIDTech1P33;
  C021DieID         DieIDTechC021;

  //Methods to get data into and out of a DieIDImage 
  //in Bulk (using complete words, not by fields)

  //Constructor  - clears itself
  FuseFarmDieIDImage () {
    for (int ii=0;ii<MAXWORDS;ii++) Word[ii]=0;
  }

  int NumberOfFuse() {
    int NumberOfFusesProgramed =0;
    for (int ii=0;ii<MAXWORDS;ii++) {
      for (int jj= 0; jj < 32; jj++){
        if(Word[ii] >> (31-jj) & 0x00000001 == 1){NumberOfFusesProgramed++;}
      }
    }
    return NumberOfFusesProgramed;
  }

  void Write(unsigned int *intarray, unsigned int numwords) {
    if (numwords <= MAXWORDS)
      for (int ii=0;ii<numwords;ii++)
        Word[ii]=intarray[ii];
  }
  void Read(unsigned int *intarray, unsigned int numwords) {
    if (numwords <= MAXWORDS)
      for (int ii=0;ii<numwords;ii++)
      intarray[ii]=Word[ii];
  }
  void Set(unsigned int intarray) {
    for (int ii=0;ii<MAXWORDS;ii++)
      Word[ii]=intarray;
  }
  void Print() {
    for (int ii=0;ii<MAXWORDS;ii++) {
      for (int jj=0;jj<32;jj++) 
        fprintf(stdout,"%1x", ((Word[ii] >> (31-jj)) & 0x0000000000000001));
        fprintf(stdout,"-");
    }
    fprintf(stdout,"\n");
  }

  void PrintToHexStr(char * str) {
    char buff[4];
    sprintf(buff,"%x", Word[0]);
    strcpy(str, buff);
    strcat(str,"-");
    for (int ii=1;ii<MAXWORDS;ii++) {
      sprintf(buff,"%x", Word[ii]);
      strcat(str,buff);
      if(ii< MAXWORDS -1) {strcat(str,"-");}
    }
  }

  void PrintToStr(char * str) {
	char buff[4];
	for (int ii=0;ii<MAXWORDS;ii++) {
	  for (int jj=0;jj<32;jj++) {
		sprintf(buff,"%1x", ((Word[ii] >> (31-jj)) & 0x0000000000000001));
		strcat(str,buff);
	  }
	}
  }

  int PrintToVecStr(char * str, const char * ZeroChar = "0", const char * OneChar = "1"){
   
    if (str == NULL || ZeroChar == NULL || OneChar == NULL)
      return -1;
    if (strlen(ZeroChar)!=1 || strlen(OneChar)!=1)
      return -1;

    strcpy(str,"");
    for (int ii=0;ii<MAXWORDS;ii++) {
      for (int jj=0;jj<32;jj++) {
	     if ((Word[ii] >> (31-jj)) & 0x0000000000000001)
	        strcat(str, OneChar);  
         else 
	        strcat(str, ZeroChar);  
      }
    }
    return 0;
  }

  void Flip() {
    int other[MAXWORDS];
    int ii=0;
    for (ii=0;ii<MAXWORDS;ii++) {
      other[MAXWORDS-ii-1]=0;
      for (int jj=0;jj<32;jj++)
        other[MAXWORDS-ii-1] |= ((Word[ii] & (0x80000000 >> jj)) << (31-jj));
    }
    for (ii=0;ii<MAXWORDS;ii++)
      Word[ii]=other[ii];
  }



  int CalcChecksum(int Technology, int ChkSumInc) {
    int d[MAXNUMBITS];
    int chkbit[MAXNUMBITS];
    int mask = 0x00000001;
    for (int jj=0;jj< MAXWORDS ;jj++) {
      for (int ii=0;ii< 32;ii++) {
        int tmp = (mask << (ii%32)) & Word[MAXWORDS-1-jj];
        if (tmp) d[(jj*32)+ii] = mask;
        else d[(jj*32)+ii] = 0;
      }
    }

   if ((Technology == 2) || ((ChkSumInc == 0) && ((Technology >= 6) && (Technology <= 8)))) {
    // C021 or C021_GS60 & C014 without LBE & MAKE bits
    chkbit[0]  = 0^d[  0]^d[  2]^d[  4]^d[  5]^d[  7]^d[  8]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 19]^d[ 20]
                  ^d[ 24]^d[ 26]^d[ 31]^d[ 32]^d[ 34]^d[ 35]^d[ 37]^d[ 40]^d[ 42]^d[ 44]^d[ 46]^d[ 48]
                  ^d[ 51]^d[ 53]^d[ 55]^d[ 59]^d[ 61]^d[ 62]^d[ 97]^d[ 98]^d[ 99];
    chkbit[1]  = 0^d[  0]^d[  1]^d[  2]^d[  3]^d[  5]^d[  6]^d[ 12]^d[ 18]^d[ 20]^d[ 23]^d[ 24]^d[ 25]
                  ^d[ 26]^d[ 30]^d[ 32]^d[ 33]^d[ 35]^d[ 36]^d[ 37]^d[ 39]^d[ 40]^d[ 41]^d[ 42]^d[ 43]
                  ^d[ 44]^d[ 45]^d[ 46]^d[ 47]^d[ 48]^d[ 50]^d[ 51]^d[ 52]^d[ 53]^d[ 54]^d[ 55]^d[ 58]
                  ^d[ 59]^d[ 60]^d[ 62]^d[ 63]^d[ 96]^d[ 99];
    chkbit[2]  = 0^d[  1]^d[  7]^d[  8]^d[  9]^d[ 10]^d[ 12]^d[ 17]^d[ 20]^d[ 22]^d[ 23]^d[ 25]^d[ 26]
                  ^d[ 29]^d[ 36]^d[ 37]^d[ 38]^d[ 39]^d[ 41]^d[ 43]^d[ 45]^d[ 47]^d[ 48]^d[ 49]^d[ 50]
                  ^d[ 52]^d[ 54]^d[ 55]^d[ 57]^d[ 58]^d[ 63]^d[ 97]^d[ 99]^d[101];
    chkbit[3]  = 0^d[  0]^d[  6]^d[  7]^d[  8]^d[  9]^d[ 11]^d[ 16]^d[ 19]^d[ 21]^d[ 22]^d[ 24]^d[ 25]
                  ^d[ 28]^d[ 35]^d[ 36]^d[ 37]^d[ 38]^d[ 40]^d[ 42]^d[ 44]^d[ 46]^d[ 47]^d[ 48]^d[ 49]
                  ^d[ 51]^d[ 53]^d[ 54]^d[ 56]^d[ 57]^d[ 62]^d[ 96]^d[ 98]^d[100];
    chkbit[4]  = 0^d[  0]^d[  2]^d[  4]^d[  6]^d[  9]^d[ 11]^d[ 12]^d[ 15]^d[ 18]^d[ 19]^d[ 21]^d[ 23]
                  ^d[ 26]^d[ 27]^d[ 31]^d[ 32]^d[ 36]^d[ 39]^d[ 40]^d[ 41]^d[ 42]^d[ 43]^d[ 44]^d[ 45]
                  ^d[ 47]^d[ 50]^d[ 51]^d[ 52]^d[ 56]^d[ 59]^d[ 62]^d[ 98]; 
    chkbit[5]  = 0^d[  0]^d[  1]^d[  2]^d[  3]^d[  4]^d[  7]^d[  9]^d[ 12]^d[ 14]^d[ 17]^d[ 18]^d[ 19]
                  ^d[ 22]^d[ 24]^d[ 25]^d[ 30]^d[ 32]^d[ 34]^d[ 37]^d[ 38]^d[ 39]^d[ 41]^d[ 43]^d[ 48]
                  ^d[ 49]^d[ 50]^d[ 53]^d[ 58]^d[ 59]^d[ 62]^d[ 98]^d[ 99]; 
    chkbit[6]  = 0^d[  1]^d[  3]^d[  4]^d[  5]^d[  6]^d[  7]^d[  9]^d[ 10]^d[ 12]^d[ 13]^d[ 16]^d[ 17]
                  ^d[ 18]^d[ 19]^d[ 20]^d[ 21]^d[ 23]^d[ 26]^d[ 29]^d[ 32]^d[ 33]^d[ 34]^d[ 35]^d[ 36]
                  ^d[ 38]^d[ 44]^d[ 46]^d[ 47]^d[ 49]^d[ 51]^d[ 52]^d[ 53]^d[ 55]^d[ 57]^d[ 58]^d[ 59]
                  ^d[ 62]^d[ 99]^d[101];
    chkbit[7]  = 0^d[  0]^d[  2]^d[  3]^d[  4]^d[  5]^d[  6]^d[  8]^d[  9]^d[ 11]^d[ 12]^d[ 15]^d[ 16]
                  ^d[ 17]^d[ 18]^d[ 19]^d[ 20]^d[ 22]^d[ 25]^d[ 28]^d[ 31]^d[ 32]^d[ 33]^d[ 34]^d[ 35]
                  ^d[ 37]^d[ 43]^d[ 45]^d[ 46]^d[ 48]^d[ 50]^d[ 51]^d[ 52]^d[ 54]^d[ 56]^d[ 57]^d[ 58]
                  ^d[ 61]^d[ 98]^d[100];
    chkbit[8]  = 1^d[  0]^d[  1]^d[  3]^d[  9]^d[ 12]^d[ 14]^d[ 15]^d[ 16]^d[ 17]^d[ 18]^d[ 20]^d[ 21]
                  ^d[ 26]^d[ 27]^d[ 30]^d[ 33]^d[ 35]^d[ 36]^d[ 37]^d[ 40]^d[ 45]^d[ 46]^d[ 47]^d[ 48]
                  ^d[ 49]^d[ 50]^d[ 56]^d[ 57]^d[ 59]^d[ 60]^d[ 61]^d[ 62]^d[ 63]^d[ 98]^d[101];
    chkbit[9]  = 1^d[  4]^d[  5]^d[  7]^d[  9]^d[ 10]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 16]^d[ 17]^d[ 24]
                  ^d[ 25]^d[ 29]^d[ 31]^d[ 36]^d[ 37]^d[ 39]^d[ 40]^d[ 42]^d[ 45]^d[ 47]^d[ 49]^d[ 51]
                  ^d[ 53]^d[ 56]^d[ 58]^d[ 60]^d[ 98]^d[ 99]^d[100];
    chkbit[10] = 1^d[  3]^d[  4]^d[  6]^d[  8]^d[  9]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 16]^d[ 23]
                  ^d[ 24]^d[ 28]^d[ 30]^d[ 35]^d[ 36]^d[ 38]^d[ 39]^d[ 41]^d[ 44]^d[ 46]^d[ 48]^d[ 50]
                  ^d[ 52]^d[ 55]^d[ 57]^d[ 59]^d[ 63]^d[ 97]^d[ 98]^d[ 99]^d[101]; 
    chkbit[11] = 1^d[  2]^d[  3]^d[  5]^d[  7]^d[  8]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 22]
                  ^d[ 23]^d[ 27]^d[ 29]^d[ 34]^d[ 35]^d[ 37]^d[ 38]^d[ 40]^d[ 43]^d[ 45]^d[ 47]^d[ 49]
                  ^d[ 51]^d[ 54]^d[ 56]^d[ 58]^d[ 62]^d[ 96]^d[ 97]^d[ 98]^d[100]^d[101]; 
    chkbit[12] = 1^d[  1]^d[  2]^d[  4]^d[  6]^d[  7]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 21]
                  ^d[ 22]^d[ 26]^d[ 28]^d[ 33]^d[ 34]^d[ 36]^d[ 37]^d[ 39]^d[ 42]^d[ 44]^d[ 46]^d[ 48]
                  ^d[ 50]^d[ 53]^d[ 55]^d[ 57]^d[ 61]^d[ 63]^d[ 96]^d[ 97]^d[ 99]^d[100]^d[101]; 
    chkbit[13] = 1^d[  0]^d[  1]^d[  3]^d[  5]^d[  6]^d[  8]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 20]
                  ^d[ 21]^d[ 25]^d[ 27]^d[ 32]^d[ 33]^d[ 35]^d[ 36]^d[ 38]^d[ 41]^d[ 43]^d[ 45]^d[ 47]
                  ^d[ 49]^d[ 52]^d[ 54]^d[ 56]^d[ 60]^d[ 62]^d[ 63]^d[ 96]^d[ 98]^d[ 99]^d[100];
   } // end C021 or C021_GS60 & C014 without LBE & MAKE bits
   else if ((Technology == 3) || ((ChkSumInc == 1) && ((Technology >= 6) && (Technology <= 8)))) { 
    // C021_LBEBITS or C021_GS60 & C014 with LBE bits only
    chkbit[0]  = 0^d[  0]^d[  2]^d[  4]^d[  5]^d[  7]^d[  8]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 19]^d[ 20]
                  ^d[ 24]^d[ 26]^d[ 31]^d[ 32]^d[ 34]^d[ 35]^d[ 37]^d[ 40]^d[ 42]^d[ 44]^d[ 46]^d[ 48]
                  ^d[ 51]^d[ 53]^d[ 55]^d[ 59]^d[ 61]^d[ 62]^d[ 64]^d[ 66]^d[ 67]^d[ 68]^d[ 69]^d[ 73]
                  ^d[ 75]^d[ 78]^d[ 79]^d[ 82]^d[ 83]^d[ 84]^d[ 85]^d[ 90]^d[ 93]^d[ 94]^d[ 95]^d[ 97]
                  ^d[ 98]^d[ 99];
    chkbit[1]  = 0^d[  0]^d[  1]^d[  2]^d[  3]^d[  5]^d[  6]^d[ 12]^d[ 18]^d[ 20]^d[ 23]^d[ 24]^d[ 25]
                  ^d[ 26]^d[ 30]^d[ 32]^d[ 33]^d[ 35]^d[ 36]^d[ 37]^d[ 39]^d[ 40]^d[ 41]^d[ 42]^d[ 43]
                  ^d[ 44]^d[ 45]^d[ 46]^d[ 47]^d[ 48]^d[ 50]^d[ 51]^d[ 52]^d[ 53]^d[ 54]^d[ 55]^d[ 58]
                  ^d[ 59]^d[ 60]^d[ 62]^d[ 63]^d[ 64]^d[ 65]^d[ 69]^d[ 72]^d[ 73]^d[ 74]^d[ 75]^d[ 77]
                  ^d[ 79]^d[ 81]^d[ 85]^d[ 89]^d[ 90]^d[ 92]^d[ 95]^d[ 96]^d[ 99];
    chkbit[2]  = 0^d[  1]^d[  7]^d[  8]^d[  9]^d[ 10]^d[ 12]^d[ 17]^d[ 20]^d[ 22]^d[ 23]^d[ 25]^d[ 26]
                  ^d[ 29]^d[ 36]^d[ 37]^d[ 38]^d[ 39]^d[ 41]^d[ 43]^d[ 45]^d[ 47]^d[ 48]^d[ 49]^d[ 50]
                  ^d[ 52]^d[ 54]^d[ 55]^d[ 57]^d[ 58]^d[ 63]^d[ 66]^d[ 67]^d[ 69]^d[ 71]^d[ 72]^d[ 74]
                  ^d[ 75]^d[ 76]^d[ 79]^d[ 80]^d[ 82]^d[ 83]^d[ 85]^d[ 88]^d[ 89]^d[ 90]^d[ 91]^d[ 93]
                  ^d[ 97]^d[ 99]^d[101];
    chkbit[3]  = 0^d[  0]^d[  6]^d[  7]^d[  8]^d[  9]^d[ 11]^d[ 16]^d[ 19]^d[ 21]^d[ 22]^d[ 24]^d[ 25]
                  ^d[ 28]^d[ 35]^d[ 36]^d[ 37]^d[ 38]^d[ 40]^d[ 42]^d[ 44]^d[ 46]^d[ 47]^d[ 48]^d[ 49]
                  ^d[ 51]^d[ 53]^d[ 54]^d[ 56]^d[ 57]^d[ 62]^d[ 65]^d[ 66]^d[ 68]^d[ 70]^d[ 71]^d[ 73]
                  ^d[ 74]^d[ 75]^d[ 78]^d[ 79]^d[ 81]^d[ 82]^d[ 84]^d[ 87]^d[ 88]^d[ 89]^d[ 90]^d[ 92]
                  ^d[ 96]^d[ 98]^d[100];
    chkbit[4]  = 0^d[  0]^d[  2]^d[  4]^d[  6]^d[  9]^d[ 11]^d[ 12]^d[ 15]^d[ 18]^d[ 19]^d[ 21]^d[ 23]
                  ^d[ 26]^d[ 27]^d[ 31]^d[ 32]^d[ 36]^d[ 39]^d[ 40]^d[ 41]^d[ 42]^d[ 43]^d[ 44]^d[ 45]
                  ^d[ 47]^d[ 50]^d[ 51]^d[ 52]^d[ 56]^d[ 59]^d[ 62]^d[ 65]^d[ 66]^d[ 68]^d[ 70]^d[ 72]
                  ^d[ 74]^d[ 75]^d[ 77]^d[ 79]^d[ 80]^d[ 81]^d[ 82]^d[ 84]^d[ 85]^d[ 86]^d[ 87]^d[ 88]
                  ^d[ 89]^d[ 90]^d[ 91]^d[ 93]^d[ 94]^d[ 98]; 
    chkbit[5]  = 0^d[  0]^d[  1]^d[  2]^d[  3]^d[  4]^d[  7]^d[  9]^d[ 12]^d[ 14]^d[ 17]^d[ 18]^d[ 19]
                  ^d[ 22]^d[ 24]^d[ 25]^d[ 30]^d[ 32]^d[ 34]^d[ 37]^d[ 38]^d[ 39]^d[ 41]^d[ 43]^d[ 48]
                  ^d[ 49]^d[ 50]^d[ 53]^d[ 58]^d[ 59]^d[ 62]^d[ 65]^d[ 66]^d[ 68]^d[ 71]^d[ 74]^d[ 75]
                  ^d[ 76]^d[ 80]^d[ 81]^d[ 82]^d[ 86]^d[ 87]^d[ 88]^d[ 89]^d[ 92]^d[ 94]^d[ 95]^d[ 98]
                  ^d[ 99]; 
    chkbit[6]  = 0^d[  1]^d[  3]^d[  4]^d[  5]^d[  6]^d[  7]^d[  9]^d[ 10]^d[ 12]^d[ 13]^d[ 16]^d[ 17]
                  ^d[ 18]^d[ 19]^d[ 20]^d[ 21]^d[ 23]^d[ 26]^d[ 29]^d[ 32]^d[ 33]^d[ 34]^d[ 35]^d[ 36]
                  ^d[ 38]^d[ 44]^d[ 46]^d[ 47]^d[ 49]^d[ 51]^d[ 52]^d[ 53]^d[ 55]^d[ 57]^d[ 58]^d[ 59]
                  ^d[ 62]^d[ 65]^d[ 66]^d[ 68]^d[ 69]^d[ 70]^d[ 74]^d[ 78]^d[ 80]^d[ 81]^d[ 82]^d[ 83]
                  ^d[ 84]^d[ 86]^d[ 87]^d[ 88]^d[ 90]^d[ 91]^d[ 95]^d[ 99]^d[101];
    chkbit[7]  = 0^d[  0]^d[  2]^d[  3]^d[  4]^d[  5]^d[  6]^d[  8]^d[  9]^d[ 11]^d[ 12]^d[ 15]^d[ 16]
                  ^d[ 17]^d[ 18]^d[ 19]^d[ 20]^d[ 22]^d[ 25]^d[ 28]^d[ 31]^d[ 32]^d[ 33]^d[ 34]^d[ 35]
                  ^d[ 37]^d[ 43]^d[ 45]^d[ 46]^d[ 48]^d[ 50]^d[ 51]^d[ 52]^d[ 54]^d[ 56]^d[ 57]^d[ 58]
                  ^d[ 61]^d[ 64]^d[ 65]^d[ 67]^d[ 68]^d[ 69]^d[ 73]^d[ 77]^d[ 79]^d[ 80]^d[ 81]^d[ 82]
                  ^d[ 83]^d[ 85]^d[ 86]^d[ 87]^d[ 89]^d[ 90]^d[ 94]^d[ 98]^d[100];
    chkbit[8]  = 1^d[  0]^d[  1]^d[  3]^d[  9]^d[ 12]^d[ 14]^d[ 15]^d[ 16]^d[ 17]^d[ 18]^d[ 20]^d[ 21]
                  ^d[ 26]^d[ 27]^d[ 30]^d[ 33]^d[ 35]^d[ 36]^d[ 37]^d[ 40]^d[ 45]^d[ 46]^d[ 47]^d[ 48]
                  ^d[ 49]^d[ 50]^d[ 56]^d[ 57]^d[ 59]^d[ 60]^d[ 61]^d[ 62]^d[ 63]^d[ 69]^d[ 72]^d[ 73]
                  ^d[ 75]^d[ 76]^d[ 80]^d[ 81]^d[ 83]^d[ 86]^d[ 88]^d[ 89]^d[ 90]^d[ 94]^d[ 95]^d[ 98]
                  ^d[101];
    chkbit[9]  = 1^d[  4]^d[  5]^d[  7]^d[  9]^d[ 10]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 16]^d[ 17]^d[ 24]
                  ^d[ 25]^d[ 29]^d[ 31]^d[ 36]^d[ 37]^d[ 39]^d[ 40]^d[ 42]^d[ 45]^d[ 47]^d[ 49]^d[ 51]
                  ^d[ 53]^d[ 56]^d[ 58]^d[ 60]^d[ 64]^d[ 66]^d[ 67]^d[ 69]^d[ 71]^d[ 72]^d[ 73]^d[ 74]
                  ^d[ 78]^d[ 80]^d[ 83]^d[ 84]^d[ 87]^d[ 88]^d[ 89]^d[ 90]^d[ 95]^d[ 98]^d[ 99]^d[100];
    chkbit[10] = 1^d[  3]^d[  4]^d[  6]^d[  8]^d[  9]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 16]^d[ 23]
                  ^d[ 24]^d[ 28]^d[ 30]^d[ 35]^d[ 36]^d[ 38]^d[ 39]^d[ 41]^d[ 44]^d[ 46]^d[ 48]^d[ 50]
                  ^d[ 52]^d[ 55]^d[ 57]^d[ 59]^d[ 63]^d[ 65]^d[ 66]^d[ 68]^d[ 70]^d[ 71]^d[ 72]^d[ 73]
                  ^d[ 77]^d[ 79]^d[ 82]^d[ 83]^d[ 86]^d[ 87]^d[ 88]^d[ 89]^d[ 94]^d[ 97]^d[ 98]^d[ 99]
                  ^d[101]; 
    chkbit[11] = 1^d[  2]^d[  3]^d[  5]^d[  7]^d[  8]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 22]
                  ^d[ 23]^d[ 27]^d[ 29]^d[ 34]^d[ 35]^d[ 37]^d[ 38]^d[ 40]^d[ 43]^d[ 45]^d[ 47]^d[ 49]
                  ^d[ 51]^d[ 54]^d[ 56]^d[ 58]^d[ 62]^d[ 64]^d[ 65]^d[ 67]^d[ 69]^d[ 70]^d[ 71]^d[ 72]
                  ^d[ 76]^d[ 78]^d[ 81]^d[ 82]^d[ 85]^d[ 86]^d[ 87]^d[ 88]^d[ 93]^d[ 96]^d[ 97]^d[ 98]
                  ^d[100]^d[101]; 
    chkbit[12] = 1^d[  1]^d[  2]^d[  4]^d[  6]^d[  7]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 21]
                  ^d[ 22]^d[ 26]^d[ 28]^d[ 33]^d[ 34]^d[ 36]^d[ 37]^d[ 39]^d[ 42]^d[ 44]^d[ 46]^d[ 48]
                  ^d[ 50]^d[ 53]^d[ 55]^d[ 57]^d[ 61]^d[ 63]^d[ 64]^d[ 66]^d[ 68]^d[ 69]^d[ 70]^d[ 71]
                  ^d[ 75]^d[ 77]^d[ 80]^d[ 81]^d[ 84]^d[ 85]^d[ 86]^d[ 87]^d[ 92]^d[ 95]^d[ 96]^d[ 97]
                  ^d[ 99]^d[100]^d[101]; 
    chkbit[13] = 1^d[  0]^d[  1]^d[  3]^d[  5]^d[  6]^d[  8]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 20]
                  ^d[ 21]^d[ 25]^d[ 27]^d[ 32]^d[ 33]^d[ 35]^d[ 36]^d[ 38]^d[ 41]^d[ 43]^d[ 45]^d[ 47]
                  ^d[ 49]^d[ 52]^d[ 54]^d[ 56]^d[ 60]^d[ 62]^d[ 63]^d[ 65]^d[ 67]^d[ 68]^d[ 69]^d[ 70]
                  ^d[ 74]^d[ 76]^d[ 79]^d[ 80]^d[ 83]^d[ 84]^d[ 85]^d[ 86]^d[ 91]^d[ 94]^d[ 95]^d[ 96]
                  ^d[ 98]^d[ 99]^d[100];
   } // end C021_LBEBITS or C021_GS60 & C014 with LBE bits only
   else if ((Technology == 4) || ((ChkSumInc == 2) && ((Technology >= 6) && (Technology <= 8)))) { 
    // C021_MAKEBITS or C021_GS60 & C014 with MAKE bits only
    chkbit[0]  = 0^d[  0]^d[  2]^d[  4]^d[  5]^d[  7]^d[  8]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 19]^d[ 20]
                  ^d[ 24]^d[ 26]^d[ 31]^d[ 32]^d[ 34]^d[ 35]^d[ 37]^d[ 40]^d[ 42]^d[ 44]^d[ 46]^d[ 48]
                  ^d[ 51]^d[ 53]^d[ 55]^d[ 59]^d[ 61]^d[ 62]^d[ 97]^d[ 98]^d[ 99]^d[103]^d[104]^d[106]
                  ^d[107]^d[112];
    chkbit[1]  = 0^d[  0]^d[  1]^d[  2]^d[  3]^d[  5]^d[  6]^d[ 12]^d[ 18]^d[ 20]^d[ 23]^d[ 24]^d[ 25]
                  ^d[ 26]^d[ 30]^d[ 32]^d[ 33]^d[ 35]^d[ 36]^d[ 37]^d[ 39]^d[ 40]^d[ 41]^d[ 42]^d[ 43]
                  ^d[ 44]^d[ 45]^d[ 46]^d[ 47]^d[ 48]^d[ 50]^d[ 51]^d[ 52]^d[ 53]^d[ 54]^d[ 55]^d[ 58]
                  ^d[ 59]^d[ 60]^d[ 62]^d[ 63]^d[ 96]^d[ 99]^d[102]^d[104]^d[105]^d[107]^d[111]^d[112];
    chkbit[2]  = 0^d[  1]^d[  7]^d[  8]^d[  9]^d[ 10]^d[ 12]^d[ 17]^d[ 20]^d[ 22]^d[ 23]^d[ 25]^d[ 26]
                  ^d[ 29]^d[ 36]^d[ 37]^d[ 38]^d[ 39]^d[ 41]^d[ 43]^d[ 45]^d[ 47]^d[ 48]^d[ 49]^d[ 50]
                  ^d[ 52]^d[ 54]^d[ 55]^d[ 57]^d[ 58]^d[ 63]^d[ 97]^d[ 99]^d[101]^d[107]^d[110]^d[111]
                  ^d[112];
    chkbit[3]  = 0^d[  0]^d[  6]^d[  7]^d[  8]^d[  9]^d[ 11]^d[ 16]^d[ 19]^d[ 21]^d[ 22]^d[ 24]^d[ 25]
                  ^d[ 28]^d[ 35]^d[ 36]^d[ 37]^d[ 38]^d[ 40]^d[ 42]^d[ 44]^d[ 46]^d[ 47]^d[ 48]^d[ 49]
                  ^d[ 51]^d[ 53]^d[ 54]^d[ 56]^d[ 57]^d[ 62]^d[ 96]^d[ 98]^d[100]^d[106]^d[109]^d[110]
                  ^d[111];
    chkbit[4]  = 0^d[  0]^d[  2]^d[  4]^d[  6]^d[  9]^d[ 11]^d[ 12]^d[ 15]^d[ 18]^d[ 19]^d[ 21]^d[ 23]
                  ^d[ 26]^d[ 27]^d[ 31]^d[ 32]^d[ 36]^d[ 39]^d[ 40]^d[ 41]^d[ 42]^d[ 43]^d[ 44]^d[ 45]
                  ^d[ 47]^d[ 50]^d[ 51]^d[ 52]^d[ 56]^d[ 59]^d[ 62]^d[ 98]^d[103]^d[104]^d[105]^d[106]
                  ^d[107]^d[108]^d[109]^d[110]^d[112]; 
    chkbit[5]  = 0^d[  0]^d[  1]^d[  2]^d[  3]^d[  4]^d[  7]^d[  9]^d[ 12]^d[ 14]^d[ 17]^d[ 18]^d[ 19]
                  ^d[ 22]^d[ 24]^d[ 25]^d[ 30]^d[ 32]^d[ 34]^d[ 37]^d[ 38]^d[ 39]^d[ 41]^d[ 43]^d[ 48]
                  ^d[ 49]^d[ 50]^d[ 53]^d[ 58]^d[ 59]^d[ 62]^d[ 98]^d[ 99]^d[102]^d[105]^d[108]^d[109]
                  ^d[111]^d[112]; 
    chkbit[6]  = 0^d[  1]^d[  3]^d[  4]^d[  5]^d[  6]^d[  7]^d[  9]^d[ 10]^d[ 12]^d[ 13]^d[ 16]^d[ 17]
                  ^d[ 18]^d[ 19]^d[ 20]^d[ 21]^d[ 23]^d[ 26]^d[ 29]^d[ 32]^d[ 33]^d[ 34]^d[ 35]^d[ 36]
                  ^d[ 38]^d[ 44]^d[ 46]^d[ 47]^d[ 49]^d[ 51]^d[ 52]^d[ 53]^d[ 55]^d[ 57]^d[ 58]^d[ 59]
                  ^d[ 62]^d[ 99]^d[101]^d[103]^d[106]^d[108]^d[110]^d[111]^d[112];
    chkbit[7]  = 0^d[  0]^d[  2]^d[  3]^d[  4]^d[  5]^d[  6]^d[  8]^d[  9]^d[ 11]^d[ 12]^d[ 15]^d[ 16]
                  ^d[ 17]^d[ 18]^d[ 19]^d[ 20]^d[ 22]^d[ 25]^d[ 28]^d[ 31]^d[ 32]^d[ 33]^d[ 34]^d[ 35]
                  ^d[ 37]^d[ 43]^d[ 45]^d[ 46]^d[ 48]^d[ 50]^d[ 51]^d[ 52]^d[ 54]^d[ 56]^d[ 57]^d[ 58]
                  ^d[ 61]^d[ 98]^d[100]^d[102]^d[105]^d[107]^d[109]^d[110]^d[111];
    chkbit[8]  = 1^d[  0]^d[  1]^d[  3]^d[  9]^d[ 12]^d[ 14]^d[ 15]^d[ 16]^d[ 17]^d[ 18]^d[ 20]^d[ 21]
                  ^d[ 26]^d[ 27]^d[ 30]^d[ 33]^d[ 35]^d[ 36]^d[ 37]^d[ 40]^d[ 45]^d[ 46]^d[ 47]^d[ 48]
                  ^d[ 49]^d[ 50]^d[ 56]^d[ 57]^d[ 59]^d[ 60]^d[ 61]^d[ 62]^d[ 63]^d[ 98]^d[101]^d[103]
                  ^d[107]^d[108]^d[109]^d[110]^d[112];
    chkbit[9]  = 1^d[  4]^d[  5]^d[  7]^d[  9]^d[ 10]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 16]^d[ 17]^d[ 24]
                  ^d[ 25]^d[ 29]^d[ 31]^d[ 36]^d[ 37]^d[ 39]^d[ 40]^d[ 42]^d[ 45]^d[ 47]^d[ 49]^d[ 51]
                  ^d[ 53]^d[ 56]^d[ 58]^d[ 60]^d[ 98]^d[ 99]^d[100]^d[102]^d[103]^d[104]^d[108]^d[109]
                  ^d[111]^d[112];
    chkbit[10] = 1^d[  3]^d[  4]^d[  6]^d[  8]^d[  9]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 16]^d[ 23]
                  ^d[ 24]^d[ 28]^d[ 30]^d[ 35]^d[ 36]^d[ 38]^d[ 39]^d[ 41]^d[ 44]^d[ 46]^d[ 48]^d[ 50]
                  ^d[ 52]^d[ 55]^d[ 57]^d[ 59]^d[ 63]^d[ 97]^d[ 98]^d[ 99]^d[101]^d[102]^d[103]^d[107]
                  ^d[108]^d[110]^d[111]; 
    chkbit[11] = 1^d[  2]^d[  3]^d[  5]^d[  7]^d[  8]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 22]
                  ^d[ 23]^d[ 27]^d[ 29]^d[ 34]^d[ 35]^d[ 37]^d[ 38]^d[ 40]^d[ 43]^d[ 45]^d[ 47]^d[ 49]
                  ^d[ 51]^d[ 54]^d[ 56]^d[ 58]^d[ 62]^d[ 96]^d[ 97]^d[ 98]^d[100]^d[101]^d[102]^d[106]
                  ^d[107]^d[109]^d[110]; 
    chkbit[12] = 1^d[  1]^d[  2]^d[  4]^d[  6]^d[  7]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 21]
                  ^d[ 22]^d[ 26]^d[ 28]^d[ 33]^d[ 34]^d[ 36]^d[ 37]^d[ 39]^d[ 42]^d[ 44]^d[ 46]^d[ 48]
                  ^d[ 50]^d[ 53]^d[ 55]^d[ 57]^d[ 61]^d[ 63]^d[ 96]^d[ 97]^d[ 99]^d[100]^d[101]^d[105]
                  ^d[106]^d[108]^d[109]; 
    chkbit[13] = 1^d[  0]^d[  1]^d[  3]^d[  5]^d[  6]^d[  8]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 20]
                  ^d[ 21]^d[ 25]^d[ 27]^d[ 32]^d[ 33]^d[ 35]^d[ 36]^d[ 38]^d[ 41]^d[ 43]^d[ 45]^d[ 47]
                  ^d[ 49]^d[ 52]^d[ 54]^d[ 56]^d[ 60]^d[ 62]^d[ 63]^d[ 96]^d[ 98]^d[ 99]^d[100]^d[104]
                  ^d[105]^d[107]^d[108];      
   } // end C021_MAKEBITS or C021_GS60 & C014 with MAKE bits only
   else { // C027_R1p21, C027_R1p33 & C021 ALLBITS Tech
    chkbit[0]  = 0^d[  0]^d[  2]^d[  4]^d[  5]^d[  7]^d[  8]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 19]^d[ 20]
                  ^d[ 24]^d[ 26]^d[ 31]^d[ 32]^d[ 34]^d[ 35]^d[ 37]^d[ 40]^d[ 42]^d[ 44]^d[ 46]^d[ 48]
                  ^d[ 51]^d[ 53]^d[ 55]^d[ 59]^d[ 61]^d[ 62]^d[ 64]^d[ 66]^d[ 67]^d[ 68]^d[ 69]^d[ 73]
                  ^d[ 75]^d[ 78]^d[ 79]^d[ 82]^d[ 83]^d[ 84]^d[ 85]^d[ 90]^d[ 93]^d[ 94]^d[ 95]^d[ 97]
                  ^d[ 98]^d[ 99]^d[103]^d[104]^d[106]^d[107]^d[112];
    chkbit[1]  = 0^d[  0]^d[  1]^d[  2]^d[  3]^d[  5]^d[  6]^d[ 12]^d[ 18]^d[ 20]^d[ 23]^d[ 24]^d[ 25]
                  ^d[ 26]^d[ 30]^d[ 32]^d[ 33]^d[ 35]^d[ 36]^d[ 37]^d[ 39]^d[ 40]^d[ 41]^d[ 42]^d[ 43]
                  ^d[ 44]^d[ 45]^d[ 46]^d[ 47]^d[ 48]^d[ 50]^d[ 51]^d[ 52]^d[ 53]^d[ 54]^d[ 55]^d[ 58]
                  ^d[ 59]^d[ 60]^d[ 62]^d[ 63]^d[ 64]^d[ 65]^d[ 69]^d[ 72]^d[ 73]^d[ 74]^d[ 75]^d[ 77]
                  ^d[ 79]^d[ 81]^d[ 85]^d[ 89]^d[ 90]^d[ 92]^d[ 95]^d[ 96]^d[ 99]^d[102]^d[104]^d[105]
                  ^d[107]^d[111]^d[112];
    chkbit[2]  = 0^d[  1]^d[  7]^d[  8]^d[  9]^d[ 10]^d[ 12]^d[ 17]^d[ 20]^d[ 22]^d[ 23]^d[ 25]^d[ 26]
                  ^d[ 29]^d[ 36]^d[ 37]^d[ 38]^d[ 39]^d[ 41]^d[ 43]^d[ 45]^d[ 47]^d[ 48]^d[ 49]^d[ 50]
                  ^d[ 52]^d[ 54]^d[ 55]^d[ 57]^d[ 58]^d[ 63]^d[ 66]^d[ 67]^d[ 69]^d[ 71]^d[ 72]^d[ 74]
                  ^d[ 75]^d[ 76]^d[ 79]^d[ 80]^d[ 82]^d[ 83]^d[ 85]^d[ 88]^d[ 89]^d[ 90]^d[ 91]^d[ 93]
                  ^d[ 97]^d[ 99]^d[101]^d[107]^d[110]^d[111]^d[112];
    chkbit[3]  = 0^d[  0]^d[  6]^d[  7]^d[  8]^d[  9]^d[ 11]^d[ 16]^d[ 19]^d[ 21]^d[ 22]^d[ 24]^d[ 25]
                  ^d[ 28]^d[ 35]^d[ 36]^d[ 37]^d[ 38]^d[ 40]^d[ 42]^d[ 44]^d[ 46]^d[ 47]^d[ 48]^d[ 49]
                  ^d[ 51]^d[ 53]^d[ 54]^d[ 56]^d[ 57]^d[ 62]^d[ 65]^d[ 66]^d[ 68]^d[ 70]^d[ 71]^d[ 73]
                  ^d[ 74]^d[ 75]^d[ 78]^d[ 79]^d[ 81]^d[ 82]^d[ 84]^d[ 87]^d[ 88]^d[ 89]^d[ 90]^d[ 92]
                  ^d[ 96]^d[ 98]^d[100]^d[106]^d[109]^d[110]^d[111];
    chkbit[4]  = 0^d[  0]^d[  2]^d[  4]^d[  6]^d[  9]^d[ 11]^d[ 12]^d[ 15]^d[ 18]^d[ 19]^d[ 21]^d[ 23]
                  ^d[ 26]^d[ 27]^d[ 31]^d[ 32]^d[ 36]^d[ 39]^d[ 40]^d[ 41]^d[ 42]^d[ 43]^d[ 44]^d[ 45]
                  ^d[ 47]^d[ 50]^d[ 51]^d[ 52]^d[ 56]^d[ 59]^d[ 62]^d[ 65]^d[ 66]^d[ 68]^d[ 70]^d[ 72]
                  ^d[ 74]^d[ 75]^d[ 77]^d[ 79]^d[ 80]^d[ 81]^d[ 82]^d[ 84]^d[ 85]^d[ 86]^d[ 87]^d[ 88]
                  ^d[ 89]^d[ 90]^d[ 91]^d[ 93]^d[ 94]^d[ 98]^d[103]^d[104]^d[105]^d[106]^d[107]^d[108]
                  ^d[109]^d[110]^d[112];
    chkbit[5]  = 0^d[  0]^d[  1]^d[  2]^d[  3]^d[  4]^d[  7]^d[  9]^d[ 12]^d[ 14]^d[ 17]^d[ 18]^d[ 19]
                  ^d[ 22]^d[ 24]^d[ 25]^d[ 30]^d[ 32]^d[ 34]^d[ 37]^d[ 38]^d[ 39]^d[ 41]^d[ 43]^d[ 48]
                  ^d[ 49]^d[ 50]^d[ 53]^d[ 58]^d[ 59]^d[ 62]^d[ 65]^d[ 66]^d[ 68]^d[ 71]^d[ 74]^d[ 75]
                  ^d[ 76]^d[ 80]^d[ 81]^d[ 82]^d[ 86]^d[ 87]^d[ 88]^d[ 89]^d[ 92]^d[ 94]^d[ 95]^d[ 98]
                  ^d[ 99]^d[102]^d[105]^d[108]^d[109]^d[111]^d[112];
    chkbit[6]  = 0^d[  1]^d[  3]^d[  4]^d[  5]^d[  6]^d[  7]^d[  9]^d[ 10]^d[ 12]^d[ 13]^d[ 16]^d[ 17]
                  ^d[ 18]^d[ 19]^d[ 20]^d[ 21]^d[ 23]^d[ 26]^d[ 29]^d[ 32]^d[ 33]^d[ 34]^d[ 35]^d[ 36]
                  ^d[ 38]^d[ 44]^d[ 46]^d[ 47]^d[ 49]^d[ 51]^d[ 52]^d[ 53]^d[ 55]^d[ 57]^d[ 58]^d[ 59]
                  ^d[ 62]^d[ 65]^d[ 66]^d[ 68]^d[ 69]^d[ 70]^d[ 74]^d[ 78]^d[ 80]^d[ 81]^d[ 82]^d[ 83]
                  ^d[ 84]^d[ 86]^d[ 87]^d[ 88]^d[ 90]^d[ 91]^d[ 95]^d[ 99]^d[101]^d[103]^d[106]^d[108]
                  ^d[110]^d[111]^d[112];
    chkbit[7]  = 0^d[  0]^d[  2]^d[  3]^d[  4]^d[  5]^d[  6]^d[  8]^d[  9]^d[ 11]^d[ 12]^d[ 15]^d[ 16]
                  ^d[ 17]^d[ 18]^d[ 19]^d[ 20]^d[ 22]^d[ 25]^d[ 28]^d[ 31]^d[ 32]^d[ 33]^d[ 34]^d[ 35]
                  ^d[ 37]^d[ 43]^d[ 45]^d[ 46]^d[ 48]^d[ 50]^d[ 51]^d[ 52]^d[ 54]^d[ 56]^d[ 57]^d[ 58]
                  ^d[ 61]^d[ 64]^d[ 65]^d[ 67]^d[ 68]^d[ 69]^d[ 73]^d[ 77]^d[ 79]^d[ 80]^d[ 81]^d[ 82]
                  ^d[ 83]^d[ 85]^d[ 86]^d[ 87]^d[ 89]^d[ 90]^d[ 94]^d[ 98]^d[100]^d[102]^d[105]^d[107]
                  ^d[109]^d[110]^d[111];
    chkbit[8]  = 1^d[  0]^d[  1]^d[  3]^d[  9]^d[ 12]^d[ 14]^d[ 15]^d[ 16]^d[ 17]^d[ 18]^d[ 20]^d[ 21]
                  ^d[ 26]^d[ 27]^d[ 30]^d[ 33]^d[ 35]^d[ 36]^d[ 37]^d[ 40]^d[ 45]^d[ 46]^d[ 47]^d[ 48]
                  ^d[ 49]^d[ 50]^d[ 56]^d[ 57]^d[ 59]^d[ 60]^d[ 61]^d[ 62]^d[ 63]^d[ 69]^d[ 72]^d[ 73]
                  ^d[ 75]^d[ 76]^d[ 80]^d[ 81]^d[ 83]^d[ 86]^d[ 88]^d[ 89]^d[ 90]^d[ 94]^d[ 95]^d[ 98]
                  ^d[101]^d[103]^d[107]^d[108]^d[109]^d[110]^d[112];
    chkbit[9]  = 1^d[  4]^d[  5]^d[  7]^d[  9]^d[ 10]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 16]^d[ 17]^d[ 24]
                  ^d[ 25]^d[ 29]^d[ 31]^d[ 36]^d[ 37]^d[ 39]^d[ 40]^d[ 42]^d[ 45]^d[ 47]^d[ 49]^d[ 51]
                  ^d[ 53]^d[ 56]^d[ 58]^d[ 60]^d[ 64]^d[ 66]^d[ 67]^d[ 69]^d[ 71]^d[ 72]^d[ 73]^d[ 74]
                  ^d[ 78]^d[ 80]^d[ 83]^d[ 84]^d[ 87]^d[ 88]^d[ 89]^d[ 90]^d[ 95]^d[ 98]^d[ 99]^d[100]
                  ^d[102]^d[103]^d[104]^d[108]^d[109]^d[111]^d[112];
    chkbit[10] = 1^d[  3]^d[  4]^d[  6]^d[  8]^d[  9]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 16]^d[ 23]
                  ^d[ 24]^d[ 28]^d[ 30]^d[ 35]^d[ 36]^d[ 38]^d[ 39]^d[ 41]^d[ 44]^d[ 46]^d[ 48]^d[ 50]
                  ^d[ 52]^d[ 55]^d[ 57]^d[ 59]^d[ 63]^d[ 65]^d[ 66]^d[ 68]^d[ 70]^d[ 71]^d[ 72]^d[ 73]
                  ^d[ 77]^d[ 79]^d[ 82]^d[ 83]^d[ 86]^d[ 87]^d[ 88]^d[ 89]^d[ 94]^d[ 97]^d[ 98]^d[ 99]
                  ^d[101]^d[102]^d[103]^d[107]^d[108]^d[110]^d[111];
    chkbit[11] = 1^d[  2]^d[  3]^d[  5]^d[  7]^d[  8]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 22]
                  ^d[ 23]^d[ 27]^d[ 29]^d[ 34]^d[ 35]^d[ 37]^d[ 38]^d[ 40]^d[ 43]^d[ 45]^d[ 47]^d[ 49]
                  ^d[ 51]^d[ 54]^d[ 56]^d[ 58]^d[ 62]^d[ 64]^d[ 65]^d[ 67]^d[ 69]^d[ 70]^d[ 71]^d[ 72]
                  ^d[ 76]^d[ 78]^d[ 81]^d[ 82]^d[ 85]^d[ 86]^d[ 87]^d[ 88]^d[ 93]^d[ 96]^d[ 97]^d[ 98]
                  ^d[100]^d[101]^d[102]^d[106]^d[107]^d[109]^d[110];
    chkbit[12] = 1^d[  1]^d[  2]^d[  4]^d[  6]^d[  7]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 21]
                  ^d[ 22]^d[ 26]^d[ 28]^d[ 33]^d[ 34]^d[ 36]^d[ 37]^d[ 39]^d[ 42]^d[ 44]^d[ 46]^d[ 48]
                  ^d[ 50]^d[ 53]^d[ 55]^d[ 57]^d[ 61]^d[ 63]^d[ 64]^d[ 66]^d[ 68]^d[ 69]^d[ 70]^d[ 71]
                  ^d[ 75]^d[ 77]^d[ 80]^d[ 81]^d[ 84]^d[ 85]^d[ 86]^d[ 87]^d[ 92]^d[ 95]^d[ 96]^d[ 97]
                  ^d[ 99]^d[100]^d[101]^d[105]^d[106]^d[108]^d[109];
    chkbit[13] = 1^d[  0]^d[  1]^d[  3]^d[  5]^d[  6]^d[  8]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 20]
                  ^d[ 21]^d[ 25]^d[ 27]^d[ 32]^d[ 33]^d[ 35]^d[ 36]^d[ 38]^d[ 41]^d[ 43]^d[ 45]^d[ 47]
                  ^d[ 49]^d[ 52]^d[ 54]^d[ 56]^d[ 60]^d[ 62]^d[ 63]^d[ 65]^d[ 67]^d[ 68]^d[ 69]^d[ 70]
                  ^d[ 74]^d[ 76]^d[ 79]^d[ 80]^d[ 83]^d[ 84]^d[ 85]^d[ 86]^d[ 91]^d[ 94]^d[ 95]^d[ 96]
                  ^d[ 98]^d[ 99]^d[100]^d[104]^d[105]^d[107]^d[108];
   } // end C027_R1p21, C027_R1p33 & C021 ALLBITS Tech
 
    int chksum = 0;
    for (int ii=0;ii< CHECKSUMWIDTH ;ii++) 
       chksum |= ( chkbit[ii] & mask) << ii;
    return (chksum);

  } //end calcshecksum

};

//-----------------------Local Functions----------------------------------------

static int atobin(char* InString) {

    int Data[32];  
    int OutValue = 0;
    int mask = 0x1;

    for (int ii = 0 ; ii < strlen(InString) ; ii++) {      
       if (InString[ii] == '0') Data[ii] = 0;
       else Data[ii] = 1;
       OutValue |= (Data[ii] & mask) << ii;
    }  
    if (DEBUG) printf("\nFinal OutValue = %d\n", OutValue);
    return (OutValue);
    
 }
 
bool ParamCheck(BoolS PartialDieID, EnumS<FFTech> Technology, EnumS<ChkSumBits> ChkSumInc, StringM WaferId, IntM ProbeX, IntM ProbeY, StringM DesRev, IntM TestCode, StringM BEFabCode,IntM MemRepaired, IntM DieIDStartRow)
{
  Sites EnabledSites = ActiveSites;
  SiteIter site_iter = EnabledSites.Begin();
  SITE site;
  if (Technology == UTL_VOID) {
       sprintf(ErrStr, "TIFFBuildDieID::ERROR - Received invalid Technology\n");
       ERR.ReportError(ERR_INVALID_PARAMETER, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
       return (false);     
  }
  if (ChkSumInc == UTL_VOID) {
       sprintf(ErrStr, "TIFFBuildDieID::ERROR - Received invalid ChkSumInc\n");
       ERR.ReportError(ERR_INVALID_PARAMETER, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
       return (false);     
  }
  if (PartialDieID == UTL_VOID) {
       sprintf(ErrStr, "TIFFBuildDieID::ERROR - Received invalid PartialDieID\n");
       ERR.ReportError(ERR_INVALID_PARAMETER, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
       return (false);     
  }

  for (site_iter.Begin(); !site_iter.End(); site_iter++) 
  { 
    site = site_iter.GetValue();
    //if WaferID field is empty 
    if ((WaferId == UTL_VOID) || (!strcmp(WaferId[site],""))) {
       sprintf(ErrStr, "TIFFBuildDieID::ERROR - Site %d: Received invalid WaferID\n", site);
       ERR.ReportError(ERR_INVALID_PARAMETER, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
       return (false);     
    }
    //Check for valid Fab Code 
    
    if (!((WaferId[site][0] == 'S') || (WaferId[site][0] == 'K') || (WaferId[site][0] == 'E') 
       || (WaferId[site][0] == 'D') || (WaferId[site][0] == 'N') || (WaferId[site][0] == 'A')  
       || (WaferId[site][0] == '4') || (WaferId[site][0] == 'Q') || (WaferId[site][0] == 'P') 
       || (WaferId[site][0] == '7') || (WaferId[site][0] == '8') ))  {
       sprintf(ErrStr, "TIFFBuildDieID::ERROR - Site %d: Received invalid fabcode. Please pass a Valid one character Fabcode: \n"
                "\t\t  S=FS_UMCI \n"
                "\t\t  K=UMC12A  \n"
                "\t\t  E=SMIC12E \n"
                "\t\t  D=KFAB    \n"
                "\t\t  N=TSMC12 or (N=FS_SAMSUNG1 for C014)\n"
                "\t\t  A=SMIC8A  \n"
                "\t\t  4=DMOS6   \n"
                "\t\t  Q=UMC8D   \n" 
                "\t\t  P=TSMC14  \n"
                "\t\t  7=CSM7    \n"
		"\t\t  8=RFAB    \n", site);
       ERR.ReportError(ERR_INVALID_PARAMETER, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
       return (false);     
    }
    
    

    if (((Technology >= 1) && (Technology <= 8)) && (BEFabCode == UTL_VOID || BEFabCode[site].Length() == 0) ) {
         sprintf(ErrStr, "TIFFBuildDieID::ERROR - Site %d: Received an invalid BE fabcode. Please pass a Valid one character BE Fabcode: \n"
                "\t\t  S=FS_UMCI \n"
                "\t\t  K=UMC12A  \n"
                "\t\t  E=SMIC12E \n"
                "\t\t  D=KFAB    \n"
                "\t\t  N=TSMC12 or (N=FS_SAMSUNG1 for C014)\n"
                "\t\t  A=SMIC8A  \n"
                "\t\t  4=DMOS6   \n"
                "\t\t  Q=UMC8D   \n" 
                "\t\t  P=TSMC14  \n"
                "\t\t  7=CSM7    \n"
		"\t\t  8=RFAB    \n", site);
         ERR.ReportError(ERR_INVALID_PARAMETER, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
         return (false); 
          
    }  

    if (((Technology >= 1) && (Technology <= 8)) && (BEFabCode[site].Length() != 0)) {
      if (!((BEFabCode[site][0] == 'S') || (BEFabCode[site][0] == 'K') || (BEFabCode[site][0] == 'E') 
         || (BEFabCode[site][0] == 'D') || (BEFabCode[site][0] == 'N') || (BEFabCode[site][0] == 'A')  
         || (BEFabCode[site][0] == '4') || (BEFabCode[site][0] == 'Q') || (BEFabCode[site][0] == 'P')
         || (BEFabCode[site][0] == '7') || (BEFabCode[site][0] == '8') ))  {
         sprintf(ErrStr, "TIFFBuildDieID::ERROR - Site %d: Received an invalid BE fabcode. Please pass a Valid one character BE Fabcode: \n"
                "\t\t  S=FS_UMCI \n"
                "\t\t  K=UMC12A  \n"
                "\t\t  E=SMIC12E \n"
                "\t\t  D=KFAB    \n"
                "\t\t  N=TSMC12 or (N=FS_SAMSUNG1 for C014)\n"
                "\t\t  A=SMIC8A  \n"
                "\t\t  4=DMOS6   \n"
                "\t\t  Q=UMC8D   \n" 
                "\t\t  P=TSMC14  \n"
                "\t\t  7=CSM7    \n"
		"\t\t  8=RFAB    \n", site);
         ERR.ReportError(ERR_INVALID_PARAMETER, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
         return (false); 
      }    
    }  

    //12 bits allowed for xcoord
    if ((ProbeX == UTL_VOID) || (ProbeX[site] < 0) || (ProbeX[site] > 4095)) {
       sprintf(ErrStr, "TIFFBuildDieID::ERROR - Site %d: Received invalid X-Coordinate. Please pass a normalized X-coordinate number from 0 to 4095.\n", site);
       ERR.ReportError(ERR_INVALID_PARAMETER, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
       return (false); 
    }

    //12 bits allowed for ycoord
    if ((ProbeY == UTL_VOID) ||(ProbeY[site] < 0) || (ProbeY[site] > 4095)) {
       sprintf(ErrStr, "TIFFBuildDieID::ERROR - Site %d: Received invalid Y-Coordinate. Please pass a normalized Y-coordinate number from 0 to 4095.\n", site);
       ERR.ReportError(ERR_INVALID_PARAMETER, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
       return (false); 
    }
    
    //Check for valid Design Revision
    if ((DesRev == UTL_VOID) || !(strcmp(DesRev[site],""))) {
       sprintf(ErrStr, "TIFFBuildDieID::ERROR - Site %d: Please pass a valid DesRev.\n", site);
       ERR.ReportError(ERR_INVALID_PARAMETER, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
       return (false); 
    }
    
    if ((DesRev[site] != UTL_VOID) || (strcmp(DesRev[site],""))) {
       if (Technology == 0) {
         if (!(((DesRev[site][0] >='A') && (DesRev[site][0] <='O')) || (DesRev[site][0] =='Z') || (DesRev[site][0] =='-'))) {
            sprintf(ErrStr, "TIFFBuildDieID::ERROR - Site %d: Please pass a valid DesRev (from 'A' thru 'O', 'Z' or '-') for C027R1.21 DieID .\n", site);
            ERR.ReportError(ERR_INVALID_PARAMETER, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
            return (false); 
         }
       }
       if ((Technology >= 1) && (Technology <= 8)) {
         if (!(((DesRev[site][0] >='A') && (DesRev[site][0] <='Z')) || (DesRev[site][0] =='-'))) {
            sprintf(ErrStr, "TIFFBuildDieID::ERROR - Site %d: Please pass a valid DesRev (from 'A' thru 'Z' or '-' for C027R1.33 or C021 DieID .\n", site);
            ERR.ReportError(ERR_INVALID_PARAMETER, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
            return (false); 
         }
       }
    }
  //Check for valid TestCode  
    if (Technology == 0) {
      if ((TestCode == UTL_VOID) || (TestCode[site] < 0) || (TestCode[site] > 1)) {
       sprintf(ErrStr, "TIFFBuildDieID::ERROR - Site %d: Received invalid TestCode. Please pass a TestCode number from 0 or 1.\n", site);
       ERR.ReportError(ERR_INVALID_PARAMETER, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
       return (false);     
      }
    }
    
   //Check for valid MemRepaired
    if ((MemRepaired == UTL_VOID) || (MemRepaired[site] < 0) || (MemRepaired[site] > 1)) {
       sprintf(ErrStr, "TIFFBuildDieID::ERROR - Site %d: Received invalid MemRepaired. Please pass a MemRepaired number from 0 or 1.\n", site);
       ERR.ReportError(ERR_INVALID_PARAMETER, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
       return (false); 
    }
    
    if (DieIDStartRow == UTL_VOID) {
       sprintf(ErrStr, "TIFFBuildDieID::ERROR - Received an invalid DieIDStartRow\n");
       ERR.ReportError(ERR_INVALID_PARAMETER, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
       return (false);     
    }

    if (Technology == 8) {
       if (!((DieIDStartRow[site] == 1) || (DieIDStartRow[site] == 3) 
          || (DieIDStartRow[site] == 5))) {
          sprintf(ErrStr, "\nTIFFBuildDieID::ERROR - %d is an invalid DieIDStartRow !!!\n"
                          "A valid DieIDStartRow for C014_SR70 controller is 1,3 or 5.\n", (int)DieIDStartRow[site]);
          ERR.ReportError(ERR_INVALID_PARAMETER, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
          return (false); 
       }
    }
    else { // (Technology != 8)   
       if (!((DieIDStartRow[site] == 1) || (DieIDStartRow[site] == 3) 
          || (DieIDStartRow[site] == 5) || (DieIDStartRow[site] == 9))) {
          sprintf(ErrStr, "\nTIFFBuildDieID::ERROR - %d is an invalid DieIDStartRow !!!\n"
                          "A valid DieIDStartRow for Non-C014_SR70 controller is 1,3,5 or 9.\n", (int)DieIDStartRow[site]);
          ERR.ReportError(ERR_INVALID_PARAMETER, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
          return (false); 
       }
    } // end else
    

  }

  return true;
}
//-------------------End Local Functions----------------------------------------

TMResultM TIFFBuildDieID(BoolS PartialDieID, EnumS<FFTech> Technology, EnumS<ChkSumBits> ChkSumInc, IntS FabSite, StringM WaferId, IntM ProbeX, IntM ProbeY, StringM DesRev, IntM MemRepaired, IntM TestCode, StringM BEFabCode, StringM Reserved, StringM Reserved2, StringM Reserved3, StringM Reserved4, IntM DieIDStartRow, StringM &ReturnString, IntM &ReturnStartRow )
{
  TMResultM MF_result = TM_FAIL;
  
  if ( EVt_PARAM_CHECK_ON ) {
      if(!ParamCheck(PartialDieID, Technology, ChkSumInc, WaferId, ProbeX, ProbeY, DesRev, TestCode, BEFabCode, MemRepaired, DieIDStartRow)){
         return(TM_PARAM_FAIL);
      }
  }
  
  Sites EnabledSites = ActiveSites;
  SiteIter site_iter = EnabledSites.Begin();
  SITE site;
  
  for (site_iter.Begin(); !site_iter.End(); site_iter++) 
  { 
    site = site_iter.GetValue();
    FuseFarmDieIDImage GoldenImageToWrite;

    //--------- Check for valid WaferID, ProbeX, ProbeY, Fab Code, DesignRev, TestCode, MemRepairBit -----//
    //This section builds the data passed to the method (presumably from prober) 
    //into ImageToWrite.  This image represents what we *want* to blow in the DieID 
    //register. We are writing by fields here (see the DieIDImage union declaration).
    char FabCode[3]= "Z";
    char LotNum[10]="0";
    char Wafer[4]="0";
    char buf[BUFSIZE] = "";
  
    strcpy(buf, WaferId[site]); 
    if (strstr(buf,"-")) {
       strcpy(FabCode,strtok(buf,"-")); //Get pointers
       strcpy(LotNum , strtok(NULL,"-"));
       strcpy(Wafer , strtok(NULL,"-"));
       if (DEBUG) std::cout << "\nFabcode =" << FabCode << "\nLotNum = " << LotNum << "\nWaferNum = " << Wafer << std::endl;
    } 
    else { 
       sprintf(ErrStr, "TIFFBuildDieID::ERROR - Site %d: didn't get a valid Wafer Scribe ID\n", site);
       ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);
       MF_result[site] = TM_PARAM_FAIL;
       continue;
    }
    
    int  length, ii;
    
    if (Technology == 0) {  // C027 DieID spec Rev. 1.21       
       if (PartialDieID) {
           //Send wafer number 
           int wafer = atoi(Wafer);
           if ((wafer < 0) || (wafer > 255)) {
              sprintf(ErrStr,"\nTIFFBuildDieID::ERROR - Site %d: Wafer number for DieID Rev. 1.21 should be between 0 and 255.\n", site);
              ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);
              MF_result[site] = TM_PARAM_FAIL;
              continue;
           }
           GoldenImageToWrite.DieIDTech1P21.SetWafNumber(wafer);

           //Send Ycoordinate 
           GoldenImageToWrite.DieIDTech1P21.SetYcoord(ProbeY[site]);

           //Send xcoordinate  
           GoldenImageToWrite.DieIDTech1P21.SetXcoord(ProbeX[site]);
       } // end if (PartialDieID) for Technology 0
       else { // if !(PartialDieID) for Technology 0
           //Send Unused bit
           GoldenImageToWrite.DieIDTech1P21.SetUnused(0);

           //Send 47bits of Reserved1 and Reserved2
           int temp_Reserved, temp_Reserved12;
           length = 47;
           if ((Reserved == UTL_VOID) || (Reserved[site].Length() == 0)) {
              temp_Reserved = 0;
              temp_Reserved12 = 0;
           }
           else {
             strcpy(buf, Reserved[site]);
             if (strlen(buf) != length) {
                sprintf(ErrStr,"TIFFBuildDieID::ERROR - Site %d: Length of Reserved string is %d instead of %d.\n", site, strlen(buf), length);
	        ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);
                MF_result[site] = TM_PARAM_FAIL;
                continue;
             }
             for (ii = 0; ii < length; ii++) {
               if (!((buf[ii] == '0') || (buf[ii] == '1'))) {
                  sprintf(ErrStr,"TIFFBuildDieID::ERROR - Site %d: Reserved string should contain only '0' or '1'.\n", site);
	          ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);
                  MF_result[site] = TM_PARAM_FAIL;
                  continue;
               }
             }
             FlipString(buf);
             char resv[31] = "";
             char resv12[18] = "";
             strncpy(resv, buf, 30);
             strncpy(resv12, &buf[30], 17);
             temp_Reserved = atobin(resv);
             temp_Reserved12 = atobin(resv12);
           }
           GoldenImageToWrite.DieIDTech1P21.SetReservedNum(temp_Reserved, temp_Reserved12);

           //Send Memory repaired
           GoldenImageToWrite.DieIDTech1P21.SetMemRepaired(MemRepaired[site]);

           //Send Memory not_repairable
           GoldenImageToWrite.DieIDTech1P21.SetTestCode(TestCode[site]);

           //Send Design Rev
           int temp_DesRev = (strcmp(DesRev[site],"Z") || strcmp(DesRev[site],"-")) ? (strtol(DesRev[site],NULL,36) - 10 + 1) : 0;
           GoldenImageToWrite.DieIDTech1P21.SetDesignRev(temp_DesRev);

           //Send first character of front-end fabcode string
           GoldenImageToWrite.DieIDTech1P21.SetFabcode(FabCode[0]);

           //Send lot number
           GoldenImageToWrite.DieIDTech1P21.SetLotNumber(atoi(LotNum));

           //Send wafer number 
           int wafer = atoi(Wafer);
           if ((wafer < 0) || (wafer > 255)) {
              sprintf(ErrStr,"\nTIFFBuildDieID::ERROR - Site %d: Wafer number for DieID Rev. 1.21 should be between 0 and 255.\n", site);
	      ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);
              MF_result[site] = TM_PARAM_FAIL;
              continue;
           }
           GoldenImageToWrite.DieIDTech1P21.SetWafNumber(wafer);

           //Send Ycoordinate 
           GoldenImageToWrite.DieIDTech1P21.SetYcoord(ProbeY[site]);

           //Send xcoordinate  
           GoldenImageToWrite.DieIDTech1P21.SetXcoord(ProbeX[site]);

           //Calculate and set the Checksum
           int CheckSum = GoldenImageToWrite.CalcChecksum(Technology, ChkSumInc);
           GoldenImageToWrite.DieIDTech1P21.AddChecksum(CheckSum);
        } // end if !(PartialDieID) for Technology == 0
     } // end Technology == 0
     else if (Technology == 1) {  // C027 DieID spec Rev. 1.33        
	if (PartialDieID) {
           //Send wafer number 
           int wafer = atoi(Wafer);
           if ((wafer < 0) || (wafer > 63)) {
              sprintf(ErrStr,"\nTIFFBuildDieID::ERROR - Site %d: Wafer number for DieID Rev. 1.33 should be between 0 and 63.\n", site);
	      ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);
              MF_result[site] = TM_PARAM_FAIL;
              continue;
           }
           GoldenImageToWrite.DieIDTech1P33.SetWafNumber(wafer);

           //Send Ycoordinate 
           GoldenImageToWrite.DieIDTech1P33.SetYcoord(ProbeY[site]);

           //Send xcoordinate  
           GoldenImageToWrite.DieIDTech1P33.SetXcoord(ProbeX[site]);
        } // end if (PartialDieID) for Technology 1
        else { // if !(PartialDieID) for Technology 1
           //Send 1bit of Reserved4 (FabCode1 Expansion Bit MSB)
           int temp_Reserved4;
           length = 1;
           if ((Reserved4 == UTL_VOID) || (Reserved4[site].Length() == 0)) temp_Reserved4 = 0;
           else {
             strcpy(buf, Reserved4[site]);
             if (strlen(buf) != length) {
                sprintf(ErrStr,"TIFFBuildDieID::ERROR - Site %d: Length of Reserved4 string is %d instead of %d.\n", site, strlen(buf), length);
	        ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);
                MF_result[site] = TM_PARAM_FAIL;
                continue;
             }
             if (!((buf[0] == '0') || (buf[0] == '1'))) {
                 sprintf(ErrStr,"TIFFBuildDieID::ERROR - Site %d: Reserved4 string should contain only '0' or '1'.\n", site);
	         ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);
                 MF_result[site] = TM_PARAM_FAIL;
                 continue;
             }
             temp_Reserved4 = atobin(buf);
           }
           GoldenImageToWrite.DieIDTech1P33.SetReserved4Num(temp_Reserved4);

           //Send 1bit of Reserved3 (FabCode2 Expansion Bit MSB)
           int temp_Reserved3;
           length = 1;
           if ((Reserved3 == UTL_VOID) || (Reserved3[site].Length() == 0)) temp_Reserved3 = 0;
           else {
             strcpy(buf, Reserved3[site]);
             if (strlen(buf) != length) {
                sprintf(ErrStr,"TIFFBuildDieID::ERROR - Site %d: Length of Reserved3 string is %d instead of %d.\n", site, strlen(buf), length);
	        ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);
                MF_result[site] = TM_PARAM_FAIL;
                continue;
             }
             if (!((buf[0] == '0') || (buf[0] == '1'))) {
                 sprintf(ErrStr,"TIFFBuildDieID::ERROR - Site %d: Reserved3 string should contain only '0' or '1'.\n", site);
	         ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);
                 MF_result[site] = TM_PARAM_FAIL;
                 continue;
             }
             temp_Reserved3 = atobin(buf);
           }
           GoldenImageToWrite.DieIDTech1P33.SetReserved3Num(temp_Reserved3);

           //Send 41bit of Reserved2
           int temp_Reserved2, temp_Reserved22;
           length = 41;
           if ((Reserved2 == UTL_VOID) || (Reserved2[site].Length() == 0)) {
               temp_Reserved2 = 0;
               temp_Reserved22 = 0;
           }
           else {
             strcpy(buf, Reserved2[site]);
             if (strlen(buf) != length) {
                sprintf(ErrStr,"TIFFBuildDieID::ERROR - Site %d: Length of Reserved2 string is %d instead of %d.\n", site, strlen(buf), length);
	        ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);
                MF_result[site] = TM_PARAM_FAIL;
                continue;
             }
             for (ii = 0; ii < length; ii++) {
               if (!((buf[ii] == '0') || (buf[ii] == '1'))) {
                  sprintf(ErrStr,"TIFFBuildDieID::ERROR - Site %d: Reserved2 string should contain only '0' or '1'.\n", site);
	          ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);
                  MF_result[site] = TM_PARAM_FAIL;
                  continue;
               }
             }
             FlipString(buf);
             char resv2[25] = "";
             char resv22[18] = "";
             strncpy(resv2, buf, 24);
             strncpy(resv22, &buf[24], 17);
             temp_Reserved2 = atobin(resv2);
             temp_Reserved22 = atobin(resv22);
           }
           GoldenImageToWrite.DieIDTech1P33.SetReserved2Num(temp_Reserved2, temp_Reserved22);

           //Send first character of back-end fabcode string
           GoldenImageToWrite.DieIDTech1P33.SetFabcodeBE(BEFabCode[site][0]);

           //Send Memory repaired
           GoldenImageToWrite.DieIDTech1P33.SetMemRepaired(MemRepaired[site]);

           //Send Design Rev
           int temp_DesRev = (strcmp(DesRev[site],"Z") || strcmp(DesRev[site],"-")) ? (strtol(DesRev[site],NULL,36) - 10 + 1) : 0;
           GoldenImageToWrite.DieIDTech1P33.SetDesignRev(temp_DesRev);

           //Send first character of front-end fabcode string
           GoldenImageToWrite.DieIDTech1P33.SetFabcode(FabCode[0]);

           //Send lot number
           GoldenImageToWrite.DieIDTech1P33.SetLotNumber(atoi(LotNum));

           //Send 2bits of Reserved1
           int temp_Reserved;
           length = 2;
           if ((Reserved == UTL_VOID) || (Reserved[site].Length() == 0)) temp_Reserved = 0;
           else {
             strcpy(buf, Reserved[site]);
             if (strlen(buf) != length) {
                sprintf(ErrStr,"TIFFBuildDieID::ERROR - Site %d: Length of Reserved string is %d instead of %d.\n", site, strlen(buf), length);
	        ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);
                MF_result[site] = TM_PARAM_FAIL;
                continue;
             }
             for (ii = 0; ii < length; ii++) {
               if (!((buf[ii] == '0') || (buf[ii] == '1'))) {
                 sprintf(ErrStr,"TIFFBuildDieID::ERROR - Site %d: Reserved string should contain only '0' or '1'.\n", site);
	         ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);
                 MF_result[site] = TM_PARAM_FAIL;
                 continue;
               }
             }
             FlipString(buf);
             temp_Reserved = atobin(buf);
           }
           GoldenImageToWrite.DieIDTech1P33.SetReservedNum(temp_Reserved);

           //Send wafer number 
           int wafer = atoi(Wafer);
           if ((wafer < 0) || (wafer > 63)) {
              sprintf(ErrStr,"\nTIFFBuildDieID::ERROR - Site %d: Wafer number for DieID Rev. 1.33 should be between 0 and 63.\n", site);
	      ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);
              MF_result[site] = TM_PARAM_FAIL;
              continue;
           }
           GoldenImageToWrite.DieIDTech1P33.SetWafNumber(wafer);

           //Send Ycoordinate 
           GoldenImageToWrite.DieIDTech1P33.SetYcoord(ProbeY[site]);

           //Send xcoordinate  
           GoldenImageToWrite.DieIDTech1P33.SetXcoord(ProbeX[site]);

           //Calculate and set the Checksum
           int CheckSum = GoldenImageToWrite.CalcChecksum(Technology, ChkSumInc);
           GoldenImageToWrite.DieIDTech1P33.AddChecksum(CheckSum);

           //Send Unused bit
           GoldenImageToWrite.DieIDTech1P33.SetUnused(0);
        } // end if !(PartialDieID) for Technology == 1
     } // Technology == 1   
     else {  // Technology == 2 thru 8        
        if (PartialDieID) {
           //Send wafer number 
           int wafer = atoi(Wafer);
           if ((wafer < 0) || (wafer > 63)) {
              sprintf(ErrStr,"\nTIFFBuildDieID::ERROR - Site %d: Wafer number should be between 0 and 63.\n", site);
	      ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);
              MF_result[site] = TM_PARAM_FAIL;
              continue;
           }
           GoldenImageToWrite.DieIDTechC021.SetWafNumber(wafer);

           //Send Ycoordinate 
           GoldenImageToWrite.DieIDTechC021.SetYcoord(ProbeY[site]);

           //Send xcoordinate  
           GoldenImageToWrite.DieIDTechC021.SetXcoord(ProbeX[site]);
        } // end if (PartialDieID) for Technology 2-8
        else { // if !(PartialDieID) for Technology 2-8
           //Send 11bit2 of Reserved3
           int temp_Reserved3;
           length = 11;
           if ((Reserved3 == UTL_VOID) || (Reserved3[site].Length() == 0)) temp_Reserved3 = 0;
           else {
             strcpy(buf, Reserved3[site]);
             if (strlen(buf) != length) {
               sprintf(ErrStr,"TIFFBuildDieID::ERROR - Site %d: Length of Reserved3 string is %d instead of %d.\n", site, strlen(buf), length);
	       ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);
               MF_result[site] = TM_PARAM_FAIL;
               continue;
             }
             if (!((buf[0] == '0') || (buf[0] == '1'))) {
                 sprintf(ErrStr,"TIFFBuildDieID::ERROR - Site %d: Reserved3 string should contain only '0' or '1'.\n", site);
	         ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);
                 MF_result[site] = TM_PARAM_FAIL;
                 continue;
             }
             FlipString(buf);
             temp_Reserved3 = atobin(buf);
           }
           GoldenImageToWrite.DieIDTechC021.SetReserved3Num(temp_Reserved3);

           //Send 32 bits of Reserved2
           int temp_Reserved2;
           length = 32;
           if ((Reserved2 == UTL_VOID) || (Reserved2[site].Length() == 0)) temp_Reserved2 = 0;
           else {
             strcpy(buf, Reserved2[site]);
             if (strlen(buf) != length) {
                sprintf(ErrStr,"TIFFBuildDieID::ERROR - Site %d: Length of Reserved2 string is %d instead of %d.\n", site, strlen(buf), length);
	        ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);
                MF_result[site] = TM_PARAM_FAIL;
                continue;
             }
             for (ii = 0; ii < length; ii++) {
               if (!((buf[ii] == '0') || (buf[ii] == '1'))) {
                  sprintf(ErrStr,"TIFFBuildDieID::ERROR - Site %d: Reserved2 string should contain only '0' or '1'.\n", site);
	          ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);
                  MF_result[site] = TM_PARAM_FAIL;
                  continue;
               }
             }
             FlipString(buf);
             temp_Reserved2 = atobin(buf);
           }
           GoldenImageToWrite.DieIDTechC021.SetReserved2Num(temp_Reserved2);

           //Send first character of back-end fabcode string
           GoldenImageToWrite.DieIDTechC021.SetFabcodeBE(BEFabCode[site][0], FabSite);

           //Send Memory repaired
           GoldenImageToWrite.DieIDTechC021.SetMemRepaired(MemRepaired[site]);

           //Send Design Rev
           int temp_DesRev = (strcmp(DesRev[site],"Z") || strcmp(DesRev[site],"-")) ? (strtol(DesRev[site],NULL,36) - 10 + 1) : 0;
           GoldenImageToWrite.DieIDTechC021.SetDesignRev(temp_DesRev);

           //Send first character of front-end fabcode string
           GoldenImageToWrite.DieIDTechC021.SetFabcode(FabCode[0], FabSite);

           //Send lot number
           GoldenImageToWrite.DieIDTechC021.SetLotNumber(atoi(LotNum));

           //Send 2bits of Reserved1
           int temp_Reserved;
           length = 2;
           if ((Reserved == UTL_VOID) || (Reserved[site].Length() == 0)) temp_Reserved = 0;
           else {
             strcpy(buf, Reserved[site]);
             if (strlen(buf) != length) {
                sprintf(ErrStr,"TIFFBuildDieID::ERROR - Site %d: Length of Reserved string is %d instead of %d.\n", site, strlen(buf), length);
	        ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);
                MF_result[site] = TM_PARAM_FAIL;
                continue;
             }
             for (ii = 0; ii < length; ii++) {
               if (!((buf[ii] == '0') || (buf[ii] == '1'))) {
                  sprintf(ErrStr,"TIFFBuildDieID::ERROR - Site %d: Reserved string should contain only '0' or '1'.\n", site);
	          ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);
                  MF_result[site] = TM_PARAM_FAIL;
                 continue;
               }
             }
             FlipString(buf);
             temp_Reserved = atobin(buf);
           }
           GoldenImageToWrite.DieIDTechC021.SetReservedNum(temp_Reserved);

           //Send wafer number 
           int wafer = atoi(Wafer);
           if ((wafer < 0) || (wafer > 63)) {
              sprintf(ErrStr,"\nTIFFBuildDieID::ERROR - Site %d: Wafer number should be between 0 and 63.\n", site);
	      ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);
              MF_result[site] = TM_PARAM_FAIL;
              continue;
           }
           GoldenImageToWrite.DieIDTechC021.SetWafNumber(wafer);

           //Send Ycoordinate 
           GoldenImageToWrite.DieIDTechC021.SetYcoord(ProbeY[site]);

           //Send xcoordinate  
           GoldenImageToWrite.DieIDTechC021.SetXcoord(ProbeX[site]);

           //Calculate and set the Checksum
           int CheckSum = GoldenImageToWrite.CalcChecksum(Technology, ChkSumInc);
           GoldenImageToWrite.DieIDTechC021.AddChecksum(CheckSum);

           //Send Unused bit
           GoldenImageToWrite.DieIDTechC021.SetUnused(0);

        } // end if !(PartialDieID) for Technology == 2 - 8      
     } // Technology == 2 - 8 
          
     //Pass to TIFFProg
     char FFGoldenStr[FROMBLOCKSIZE] = "";
     GoldenImageToWrite.PrintToVecStr(FFGoldenStr);     
     
     FuseFarmGoldenString[site] = FFGoldenStr; //for now     
     FuseFarmGoldenStartRow[site] = DieIDStartRow[site]; //for now
     
     StringS objectname = "";
     FunctionCall fcall = RunTime.GetActiveFunctionCall();
     if(fcall.Valid())
       objectname = fcall.GetName();
     else
       objectname = RunTime.GetActiveTestBlockName();


     printf("\nTIFFBuildDieID:: Site %d - Function: %s \n", site, (const char*)objectname );
     printf("               (Unused bit, {CB13..CB0},.................., {Y11..Y0}, {X11..X0})\n");
     
     printf("DataToProgram: %s\n",  (const char*)FuseFarmGoldenString[site]);     
     printf("StartingAtRow: %d\n",  (int)FuseFarmGoldenStartRow[site] );
     
     //Take care of method's output args
     ReturnString[site] = FuseFarmGoldenString[site];
     ReturnStartRow[site] = FuseFarmGoldenStartRow[site];
   
     MF_result[site] = TM_PASS;


  } // For each site

  return(MF_result);

}

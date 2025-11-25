/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name: TIEfuseDevID.cpp                  ***/
/***                    Description: TIEfuseDevID source file        ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/
// IMPORT LIBRARIES ************************************************************

#include <mtplib/mtp_endian.hxx>
#include <ev_ns.hxx>
#include "TITypes.hxx"
#include "TWPDL.h"
#include "TWPDLexterns.h"
#include "TIFuseFarmSupport.h"

//cac #define DEBUG 0
#define EFUSE_DEBUG 0
#define start_label "Start_eFuse"  
#define SIMULATION 0
#define EVt_PARAM_CHECK_ON true
   
char ErrStr[BIGBUFSIZE] = "";
int NumOfDieIDBlown[100];
int NumOfDieIDToBlow = 0;
int bit_not_correct;


// CLASS DECLARATION ***********************************************************
#undef MAXNUMBITS
#undef MAXWORDS
#define MAXNUMBITS 64 //Change if NOT 64 bit Die ID register; Also change class TI
#define MAXWORDS MAXNUMBITS/32 
#define MAXNUMFABS 8  //Change if adding another fab to enum TIFabs;
#define CHECKSUMWIDTH 8  //Number of bits used for checksum


//Change if adding another fab to enum TIFabs;
const char UMCIFABCODE           = 'S';    /* FS_UMCI    UMCi       (300mm)    */
const char UMC12AFABCODE         = 'K';    /* FS_UMC12A  UMCFAB12A  (300mm)    */
const char TSMCFABCODE           = 'G';    /* TSMC       TSMC Fab 6 (200mm)    */
const char KFABFABCODE           = 'D';    /* KFAB       KFAB       (200mm)    */
const char DMOS4_DMOS5_SMICCODE1 = 'C';    /* DM5FAB     DMOS5                 */
const char DMOS4_DMOS5_SMICCODE2 = 'E';    /* DM4FAB     DMOS4                 */
const char DMOS6FABCODE          = '4';    /* DM6FAB     DMOS6      (300mm)    */
const char UMC8DFABCODE          = 'Q';    /* FS_UMC     UMCFAB8D   (200mm)    */


enum TIFabs {
	    UMCISITE        = 0,
	    UMC12ASITE      = 1,
  	    TSMCSITE        = 2,
	    KFABSITE        = 3,
	    DMOS4_DMOS5SITE = 4,
	    SMICSITE        = 5, 
	    DMOS6SITE       = 6,
	    UMC8DSITE       = 7
};

enum eFuseTech { C035_1 = 0,
		 C035_1Notch = 1,
		 C035_A = 2
}; // enum eFuseTech


class TIDieIDbyfield {

          /**************************************************
         *      C035 DieID Register Format:  Q63-Q0	        *
         *                                     	            *
         *      Name         	   Q       i   # Values     *
         *      ------------- 	  ----- ----- -- ---------- *
         *      checksum      	  63:56        8 0-255      *
         *      Reserved      	  55           1 0-1        *
         *      Mem_RepairableBit 54           1 0-1        *
         *      Mem_FailBit       53           1 0-1        *
         *      DesignRev         52:49        4 0-15       *
         *      Fab           	  48:46        3 0-7        *
         *      Lot Number    	  45:22       24 0-16777215 *
         *      Wafer Number  	  21:16        6 0-63       *
         *      Y-Coordinate  	  15:8         8 0-255      *
         *      X-Coordinate  	   7:0         8 0-255      *
         ***************************************************/

        // total number of bits here SHOULD be < MAXNUMBITS
	// If you add a field, add the appropriate methods to read and write to those fields
  
	private:
       BITFIELD7(
          unsigned int       checksum          : 8,
          unsigned int       resvbit           : 1,
          unsigned int       memrepairable     : 1,
          unsigned int       memfail           : 1,
          unsigned int       designrev         : 4,
          unsigned int       fabcode           : 3,
          unsigned int       lotnumber1        : 14
       )
       BITFIELD4(
          unsigned int       lotnumber2        : 10,
          unsigned int       wafernumber       : 6,
          unsigned int       ycoord            : 8,
          unsigned int       xcoord            : 8
       )

          unsigned int       lotnumber;
       
	public:

	  //Note These functions don't take up memory in a variable decared as TIDieIDbyfield.
	  //The number of bytes associated with a variable of type TIDieIDbyfield is the 
	  //sum of the field lengths in the private section of this class 
	  //(IE 3+24+6+8+8 = 49 bits = two int32 words.
	  //This is why the enum below works.
 
	  void  SetResvBit(int setval) {
          if ((setval == 0) || (setval == 1)) 
             resvbit = setval;
      } 
	  void  SetMemRepairable(int setval) {
          if ((setval == 0) || (setval == 1)) 
             memrepairable = setval;
      } 
	  void  SetMemFail(int setval) {
          if ((setval == 0) || (setval == 1)) 
             memfail = setval;
      } 
	  void  SetDesignRev(int setval) {
          if ((setval > -1) && (setval <= 15)) 
             designrev = setval;
      } 
	  void  SetLotNumber(int setval) {
          if (setval>0 && setval<=9999999) {
              lotnumber2 = setval & 0x03ff;
              lotnumber1 = (setval >> 10) & 0x3fff;
          }       
      }
	  void  SetWafNumber(int setval) {
          if (setval>0 && setval<=999) 
              wafernumber = setval;
      } 
	  void  SetXcoord(int setval) {
          if (setval>0 && setval<256) 
              xcoord = setval;
      }
	  void  SetYcoord(int setval) {
          if (setval>0 && setval<256) 
              ycoord = setval;
      }
	  void  SetFabcode(int fabtoset) { 
          if (fabtoset <= MAXNUMFABS) 
              fabcode = fabtoset;
      }
	  void  SetFabcode(char codetowrite, int FabSite) { 
          switch (codetowrite) {
              case UMCIFABCODE    : fabcode = UMCISITE;    break;
              case UMC12AFABCODE  : fabcode = UMC12ASITE;  break;
              case TSMCFABCODE    : fabcode = TSMCSITE;    break;
              case KFABFABCODE    : fabcode = KFABSITE;    break;
              case DMOS4_DMOS5_SMICCODE1 : if((FabSite==DM4FAB) || (FabSite==DM5FAB)) 
                                                 fabcode = DMOS4_DMOS5SITE; 
                                           else  fabcode = SMICSITE; 
                                           break;
              case DMOS4_DMOS5_SMICCODE2 : if((FabSite==DM4FAB) || (FabSite==DM5FAB)) 
                                                 fabcode = DMOS4_DMOS5SITE; 
                                           else  fabcode = SMICSITE; 
                                           break;
              case DMOS6FABCODE   : fabcode = DMOS6SITE; break;
              case UMC8DFABCODE   : fabcode = UMC8DSITE; break;
	      } //end switch
	  }
      void AddChecksum (int chksum) { checksum = chksum; }
   
      int GetResvBit() {return resvbit;}
      int GetMemFail() {return memfail;}
      int GetMemRepairable() {return memrepairable;}
      char  GetDesRev() {
      	  char devdesrev = (designrev != 0) ? (designrev+64) : 'Z';
      	  return devdesrev;
      }
      char  GetFabcode() {  
          switch (fabcode) {
		      case UMCISITE         : return UMCIFABCODE;    
		      case UMC12ASITE       : return UMC12AFABCODE;    
	 	      case TSMCSITE         : return TSMCFABCODE;   
	 	      case KFABSITE         : return KFABFABCODE;  
		      case DMOS4_DMOS5SITE  : return DMOS4_DMOS5_SMICCODE1;  
		      case SMICSITE         : return DMOS4_DMOS5_SMICCODE2;   
		      case DMOS6SITE        : return DMOS6FABCODE;  
		      case UMC8DSITE        : return UMC8DFABCODE; 
          } //end switch  
          return fabcode;  
	  }
	  unsigned int GetLotNumber() {
          lotnumber = 0; 
          lotnumber |= lotnumber1; 
          lotnumber = lotnumber << 10; 
          lotnumber |= lotnumber2;
          return lotnumber;  
      }
      int GetWafNum() {return wafernumber;}
      int GetYcoord() {return ycoord;}
      int GetXcoord() {return xcoord;}
};
	
  	
    
  
union DieIDImage {
	  //this union Allows access to our DieIDImage either by fields 
	  //(TIDieIDfields),or bulk - by reading and writing whole 32 bit words.

	  unsigned int Word[MAXWORDS];
	  TIDieIDbyfield DieID;
	  
      //Methods to get data into and out of a DieIDImage 
      //in Bulk (using complete words, not by fields)
      //Constructor  - clears itself
	  DieIDImage () {
	      for (int ii=0;ii<MAXWORDS;ii++) Word[ii]=0;
	  }

          int NumberOfFuse() {
	    int NumberOfFusesProgramed = 0;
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

          void PrintToImageStr(StringS& str) {
              StringS buff;
              for (int ii=0;ii<MAXWORDS;ii++) {
	          for (int jj=0;jj<32;jj++) {
                      buff = ((Word[ii] >> (31-jj)) & 0x0000000000000001) ? "H" : "L";
                      str += buff;
                  }   
              }
	  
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
              char buff[5];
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

          int CalcChecksum() {
               int d[MAXNUMBITS];
               int chkbits[MAXNUMBITS];
               int mask = 0x00000001;
               for (int jj=0;jj< MAXWORDS ;jj++) {
                 for (int ii=0;ii< 32;ii++) {
                   int tmp = (mask << (ii%32)) & Word[MAXWORDS-1-jj];
                   if (tmp) d[(jj*32)+ii] = mask;
                   else d[(jj*32)+ii] = 0;
                 }
               }

	       chkbits[0] = 0^d[21]^d[22]^d[23]^d[24]^d[25]^d[26]^d[27]^d[28]^d[29]^d[30]^d[31]^d[32]^d[33]^d[34]^d[35]^d[36]^d[37]^d[38]^d[39]^d[40]^d[41]^d[42]^d[43]^d[44]^d[45]^d[46]^d[47]^d[48]^d[49]^d[50]^d[51]^d[52]^d[53]^d[54]^d[55];
  	       chkbits[1] = 0^d[ 6]^d[ 7]^d[ 8]^d[ 9]^d[10]^d[11]^d[12]^d[13]^d[14]^d[15]^d[16]^d[17]^d[18]^d[19]^d[20]^d[36]^d[37]^d[38]^d[39]^d[40]^d[41]^d[42]^d[43]^d[44]^d[45]^d[46]^d[47]^d[48]^d[49]^d[50]^d[51]^d[52]^d[53]^d[54]^d[55];
 	       chkbits[2] = 0^d[ 1]^d[ 2]^d[ 3]^d[ 4]^d[ 5]^d[11]^d[12]^d[13]^d[14]^d[15]^d[16]^d[17]^d[18]^d[19]^d[20]^d[26]^d[27]^d[28]^d[29]^d[30]^d[31]^d[32]^d[33]^d[34]^d[35]^d[46]^d[47]^d[48]^d[49]^d[50]^d[51]^d[52]^d[53]^d[54]^d[55];
  	       chkbits[3] = 0^d[ 0]^d[ 2]^d[ 3]^d[ 4]^d[ 5]^d[ 7]^d[ 8]^d[ 9]^d[10]^d[15]^d[16]^d[17]^d[18]^d[19]^d[20]^d[22]^d[23]^d[24]^d[25]^d[30]^d[31]^d[32]^d[33]^d[34]^d[35]^d[40]^d[41]^d[42]^d[43]^d[44]^d[45]^d[52]^d[53]^d[54]^d[55];
  	       chkbits[4] = 0^d[ 0]^d[ 1]^d[ 3]^d[ 4]^d[ 5]^d[ 6]^d[ 8]^d[ 9]^d[10]^d[12]^d[13]^d[14]^d[18]^d[19]^d[20]^d[21]^d[23]^d[24]^d[25]^d[27]^d[28]^d[29]^d[33]^d[34]^d[35]^d[37]^d[38]^d[39]^d[43]^d[44]^d[45]^d[49]^d[50]^d[51]^d[55];
  	       chkbits[5] = 1^d[ 0]^d[ 1]^d[ 2]^d[ 4]^d[ 5]^d[ 6]^d[ 7]^d[ 9]^d[10]^d[11]^d[13]^d[14]^d[16]^d[17]^d[20]^d[21]^d[22]^d[24]^d[25]^d[26]^d[28]^d[29]^d[31]^d[32]^d[35]^d[36]^d[38]^d[39]^d[41]^d[42]^d[45]^d[47]^d[48]^d[51]^d[54];
  	       chkbits[6] = 1^d[ 0]^d[ 1]^d[ 2]^d[ 3]^d[ 5]^d[ 6]^d[ 7]^d[ 8]^d[10]^d[11]^d[12]^d[14]^d[15]^d[17]^d[19]^d[21]^d[22]^d[23]^d[25]^d[26]^d[27]^d[29]^d[30]^d[32]^d[34]^d[36]^d[37]^d[39]^d[40]^d[42]^d[44]^d[46]^d[48]^d[50]^d[53];
  	       chkbits[7] = 1^d[ 0]^d[ 1]^d[ 2]^d[ 3]^d[ 4]^d[ 6]^d[ 7]^d[ 8]^d[ 9]^d[11]^d[12]^d[13]^d[15]^d[16]^d[18]^d[21]^d[22]^d[23]^d[24]^d[26]^d[27]^d[28]^d[30]^d[31]^d[33]^d[36]^d[37]^d[38]^d[40]^d[41]^d[43]^d[46]^d[47]^d[49]^d[52];

               int chksum = 0;
               for (int ii=0;ii< CHECKSUMWIDTH ;ii++) 
		    chksum |= (chkbits[ii] & mask) << ii;

	       return (chksum);
	  } //end calcshecksum
	  

};

//-----------------------Local Functions----------------------------------------

bool Wait(float delay_value) {
   if (delay_value > 1e-6)  // 1uS or less is less than overhead.
     TIME.Wait(delay_value);

   // dummy read to force a wait for time delay on the TPA server
   //float time_delay_value = read_float(TTDLY, "YYY", __FILE__, __LINE__);

   return(true);
}

bool TIEfuseSetSupply(PinML Pin, float value) {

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
     printf("TIEfuseSetSupply:SetSupply: ERROR - Need to supply a power pin for 'VddPin' and 'VppPin' arguments\n"); 
     return(false);
   }
   
   return true;

}

bool RunPat(int Pattern_index, bool Override_fails = true) {
  TMResultM  EVt_test_result = TM_PASS;
  PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
  if(!Override_fails){
    EVt_test_result = DIGITAL.TestPattern (pattern_setup.GetPatternBurst(Pattern_index).GetName());
  } 
  else {
    DIGITAL.ExecutePattern(pattern_setup.GetPatternBurst(Pattern_index).GetName());    
  }

  return(EVt_test_result == TM_PASS ? true : false);
}


void split4vecs(int *vec, int &tmpint) {
   for (int ii = 0; ii < 4; ii++) vec[ii] = (tmpint >> ((3-ii)*8)) & 0x000000ff;
}

void join4vecs(int *vec, int &tmpint) {
   tmpint = 0;
   for (int ii = 0; ii < 4; ii++) tmpint |= (vec[ii] &0x000000ff) << ((3-ii)*8);
}
void split8vecs(int *vec, int &tmpint) {
   for (int ii = 0; ii < 8; ii++) vec[ii] = (tmpint >> (ii*4)) & 0x0000000f;
}
void join8vecs(int *vec, int &tmpint) {
   tmpint = 0;
   for (int ii = 0; ii < 8; ii++) tmpint |= (vec[ii] &0x0000000f) << (ii*4);
}

void  CompareImages(DieIDImage &Image_golden, DieIDImage &Image, int &result) {
   int cmp_result[MAXWORDS];
   result = 0;
   bit_not_correct = 0;
   int imgword = 0;
	
   for (imgword = 0  ; imgword < MAXWORDS  ; imgword++) { 
       if ((Image_golden.Word[imgword] ^ Image.Word[imgword]) == 0){ cmp_result[imgword] = 0;}
       else {cmp_result[imgword] = 1; }
         
       // Check for the programmed bit "1" when the bit from the golden image is "0"     
       for (int ii= 0; ii < 32; ii++){
           if( ((Image_golden.Word[imgword] >> (31-ii) & 0x00000001)==0) && ((Image.Word[imgword] >> (31-ii) & 0x00000001)==1) )
           { 
               bit_not_correct = 1; 
               if (DEBUG) printf("\n\nThere is bit from the Golden Image is 0, but DieID already has this bit programmed to 1.\n");
               break;
           }  
       } 
       if (bit_not_correct) break;
   }
     
   for (imgword = 0; imgword < MAXWORDS; imgword++) result |= (cmp_result[imgword] &0x00000001) << (imgword);
}
 

void UpdateWriteImage(DieIDImage &Image_golden, DieIDImage &Image_read, DieIDImage &Image_write) {
  
   int result[32],gold[32],read[32];

   DieIDImage NewImage_to_write; //new Image cleared as declared
     //   Image_golden.Print();
     //   Image_write.Print();
     //   NewImage_to_write.Print();

   for (int imgword = 0; imgword < MAXWORDS; imgword++){
       for (int ii= 0; ii < 32; ii++){
           result[ii] = ((Image_golden.Word[imgword]>> (31-ii) & 0x00000001) && !(Image_read.Word[imgword] >> (31-ii) & 0x00000001)? 1:0);
           NewImage_to_write.Word[imgword] |= (result[ii] & 0x00000001) <<(31- ii);

           if (EFUSE_DEBUG) {
              gold[ii] = Image_golden.Word[imgword] >> (31-ii) & 0x00000001;
              read[ii] = Image_read.Word[imgword] >> (31-ii) & 0x000000001;
              printf("gold:%d, read:%d, result[%d] =%d\n",gold[ii], read[ii], ii, result[ii]);
           }
       } 
       Image_write.Word[imgword] = NewImage_to_write.Word[imgword]; // update the new words to write to efuse
   } 
}


bool  ReadDieId(DieIDImage &Image, int ReadThread, PinML OutPin, SITE site) {
   //This funcion now calls capture_all_cycles etic, pulls multi-site data from evc_ArrayId passed 
   //back and shoves the results into the new MultiSiteDieIDImage

   //Check Args 
   PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
   if ((&Image == NULL) || (ReadThread < 0) || (ReadThread > pattern_setup.GetNumberOfPatternBurst())) 
      return false;
      
   if (OutPin.GetNumPins() != 1) 
    return false;
   
   int numexecs = 1;
   int startcycle; // SPR 127639
   
   DigitalPackedFailsStruct MyData = DIGITAL.CaptureAllCycles( OutPin, pattern_setup.GetPatternBurst(ReadThread).GetName(), numexecs, DIGITAL_PACK_BY_PINS, startcycle, MAXNUMBITS );  
   UnsignedM len = MyData.CycleCount;
   UnsignedM1D data = MyData.Data; 
   if (len[site] == 0)  {
      ERR.ReportError(ERR_GENERIC_CRITICAL, "ReadDieId:: Call to capture_all_cycles etic failed.\n", UTL_VOID, site, UTL_VOID);
      return(false);
   }

   Image.Set(0); // Sets all words of Image to zero

   //Copy the data into Image       
   for (int pin = 0 ; pin <  OutPin.GetNumPins();  pin++) 
      for (int Word = 0 ; Word < MAXWORDS ; Word++) 
         Image.Word[(pin*MAXWORDS)+Word] = data[site][(pin*MAXWORDS)+Word];
   return true;
}


bool  UpdateVectors(DieIDImage Image, int ThreadToUpdate, PinML InPin) {

  //Check Args 
  PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
  if ((&Image == NULL) || (ThreadToUpdate < 0) || (ThreadToUpdate > pattern_setup.GetNumberOfPatternBurst())) 
      return false;
  if (InPin.GetNumPins() != 1) 
    return false;

  // Get needed info about the pattern 
  PatternBurst burst = pattern_setup.GetPatternBurst(ThreadToUpdate);
  Pattern Pat = burst.GetPattern(DefRowInThread);  
  StringS LabelName;
  IO.Print(LabelName, "%s%s%s", Pat.GetName(),(StringS)".", (StringS)start_label);
  
  
  //Copy same data to all sites.
  StringS StringData;
  Image.PrintToImageStr(StringData);  
  StringML vec_data;
  vec_data.PushBack(StringData);  

  //Call the Etic
/*cac
  UnsignedM BitsUpdated = DIGITAL.ModifyVectors( InPin, pattern_setup.GetPatternBurst(ThreadToUpdate).GetName(), LabelName, vec_data );
  
  SiteIter site_iter = ActiveSites.Begin();
  SITE site;
 
  for (site_iter.Begin(); !site_iter.End(); site_iter++) { //This would run only once if FuseFarmSet was called for one site
    site = site_iter.GetValue(); 
    if (RunTime.ConnectedToTester()) {
       if (BitsUpdated[site] != strlen(StringData)) { 
        sprintf(ErrStr, "FuseFarmSet::ERROR - ModifyVectors modified %d bits "
                                "in pattern %s. This should be equal to length of data input %d.\n"
                                "Data input was %s\n", (int)BitsUpdated[site], (const char*)Pat.GetName(),
                                strlen(StringData), (const char*)StringData); 
        ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
        return false;

       }
    }
   }
cac */
   return false; //cac changed to false
}
         
    
bool TWPDLDevParm (DieIDImage &Image_golden, DieIDImage &Image_read, char &DevSuccess, 
                      int AFUSE00, int NFUSE00, int GFUSE00, bool Datalog,
                      bool TWDatalog, int EFUSE00, DieIDImage &EFUSE00PREXParray, 
                      DieIDImage &EFUSE00PRERDarray, DieIDImage &EFUSE00PSTXParray, 
                      DieIDImage &EFUSE00PSTRDarray, DieIDImage &EFUSE00PSTMGarray, 
                      SITE &site) {
  

    char  DEVSUCCESS[2]    = "";
    char  DEVDESREV[2]     = "";
    char  DEVMEMREPAIR[20] = "";
    char  DEVTESTCODE[20]  = "";
    
    
    if (DevSuccess == '1') {   
        char  DevDesRev  = Image_read.DieID.GetDesRev();
        sprintf( DEVDESREV, "%c", DevDesRev );
        sprintf( DEVMEMREPAIR, "%d", Image_read.DieID.GetMemRepairable() );
        sprintf( DEVTESTCODE,"%d", Image_read.DieID.GetMemFail() );
    }
    else {
        char  DevDesRev  = Image_golden.DieID.GetDesRev();
        sprintf( DEVDESREV, "%c", DevDesRev);
        sprintf( DEVMEMREPAIR, "%d",Image_golden.DieID.GetMemRepairable());
        sprintf( DEVTESTCODE, "%d", Image_golden.DieID.GetMemFail());
    }
   
    sprintf( DEVSUCCESS, "%c", DevSuccess );
    

    // Convert Efuse Images into string arrays
    char  EFUSE00PREXP[MAXNUMBITS+1] = "";
    char  EFUSE00PRERD[MAXNUMBITS+1] = "";
    char  EFUSE00PSTXP[MAXNUMBITS+1] = "";
    char  EFUSE00PSTMG[MAXNUMBITS+1] = "";
    char  EFUSE00PSTRD[MAXNUMBITS+1] = "";

    EFUSE00PREXParray.PrintToStr(EFUSE00PREXP);   
    EFUSE00PRERDarray.PrintToStr(EFUSE00PRERD);
    EFUSE00PSTXParray.PrintToStr(EFUSE00PSTXP);
    EFUSE00PSTMGarray.PrintToStr(EFUSE00PSTMG);
    EFUSE00PSTRDarray.PrintToStr(EFUSE00PSTRD);


    // Print to Dataviewer
    if (Datalog) {
        printf("\n\n");
        if (TWDatalog) {
            printf("EFUSE00PREXP:    %s\n",EFUSE00PREXP);
            printf("EFUSE00PRERD:    %s\n",EFUSE00PRERD);
            printf("EFUSE00PSTXP:    %s\n",EFUSE00PSTXP); 
            printf("EFUSE00PSTMG:    %s\n",EFUSE00PSTMG);
            printf("EFUSE00PSTRD:    %s\n",EFUSE00PSTRD);
            printf("EFUSE00:         %d\n",EFUSE00);
        }
        printf("AFUSE00:         %d\n",AFUSE00);
        printf("NFUSE00:         %d\n",NFUSE00);
        printf("GFUSE00:         %d\n",GFUSE00);
        printf("DEVDESREV:       %s\n",DEVDESREV);
        printf("DEVTESTCODE:     %s\n",DEVTESTCODE);
        printf("DEVMEMREPAIR:    %s\n",DEVMEMREPAIR);
        printf("DEVSUCCESS:      %s\n",DEVSUCCESS);
    }
   
    Sites present_sites = ActiveSites;
    SiteIter site_iter = ActiveSites.Begin();
    for (site_iter.Begin(); !site_iter.End(); site_iter++) {
       SITE EVs_site = site_iter.GetValue();
       RunTime.SetActiveSites(EVs_site);
       if (TWDatalog) {
         TWPDLDataLogText("EFUSE00PREXP", EFUSE00PREXP, TWMinimumData);
         TWPDLDataLogText("EFUSE00PRERD", EFUSE00PRERD, TWMinimumData);
         TWPDLDataLogText("EFUSE00PSTXP", EFUSE00PSTXP, TWMinimumData);
         TWPDLDataLogText("EFUSE00PSTMG", EFUSE00PSTMG, TWMinimumData);
         TWPDLDataLogText("EFUSE00PSTRD", EFUSE00PSTRD, TWMinimumData);
         TWPDLDataLogVariable("EFUSE00", EFUSE00, TWMinimumData);
       }
       TWPDLDataLogVariable("AFUSE00", AFUSE00, TWMinimumData);
       TWPDLDataLogVariable("NFUSE00", NFUSE00, TWMinimumData);
       TWPDLDataLogVariable("GFUSE00", GFUSE00, TWMinimumData);
       TWPDLDataLogText("DEVDESREV", (const char *)DEVDESREV, TWMinimumData);
       TWPDLDataLogText("DEVTESTCODE", (const char *)DEVTESTCODE, TWMinimumData);
       TWPDLDataLogText("DEVMEMREPAIR", (const char *)DEVMEMREPAIR, TWMinimumData);
       TWPDLDataLogText("DEVSUCCESS", (const char *)DEVSUCCESS, TWMinimumData);
    }
    RunTime.SetActiveSites(present_sites); 
    return true;
 
}  // end TWPDLDevParm

bool ParamCheck(EnumS<eFuseTech> Technology, StringS WaferId, IntM ProbeX, IntM ProbeY, IntS FabSite, StringS DesRev, IntM MemFailBit, IntM MemRepairBit, IntM Reserved, IntS NReadThrd, IntS LoadThrd, IntS ProgThrd, IntS MReadThrd, PinML InPin, PinML OutPin,
                PinML VddPin, PinML VppPin, FloatS NReadV, FloatS MReadV, FloatS LoadVdd, FloatS LoadVpp, FloatS ProgVdd,FloatS1D ProgVpp, IntS1D NumAttempt)
{
   Sites EnabledSites = ActiveSites;
   SiteIter site_iter = EnabledSites.Begin(); 
   SITE site;
   for (site_iter.Begin(); !site_iter.End(); site_iter++) {   
    site = site_iter.GetValue();
    //8 bits allowed for xcoord
    if((ProbeX == UTL_VOID) || (ProbeX[site] < 0) || (ProbeX[site] > 255))
    {
      sprintf(ErrStr, "TIEfuseDevID::ERROR - Site %d: Received invalid X-Coordinate. \n"
                       "Please pass a ProbeX number from 0 to 255.\n", site);
      ERR.ReportError(ERR_INVALID_PARAMETER, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
      return(false);
    }
    //8 bits allowed for ycoord
    if ((ProbeY == UTL_VOID) || (ProbeY[site] < 0) || (ProbeY[site] > 255))
    {
       sprintf(ErrStr, "TIEfuseDevID::ERROR - Site %d: Received invalid Y-Coordinate. \n"
                       "Please pass a ProbeY number from 0 to 255.\n", site);
       ERR.ReportError(ERR_INVALID_PARAMETER, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
       return (false);     
    }
    //Check for valid MemFailBit 53 
    if ((MemFailBit == UTL_VOID) || (MemFailBit[site] < 0) || (MemFailBit[site] > 1))
    {
       sprintf(ErrStr, "TIEfuseDevID::ERROR - Received invalid MemFailBit. \n"
                       "Please pass a MemFailBit number from 0 or 1.\n");
       ERR.ReportError(ERR_INVALID_PARAMETER, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
       return (false);     
    }
    //Check for valid MemRepairBit 54
    if ((MemRepairBit == UTL_VOID) || (MemRepairBit[site] < 0) || (MemRepairBit[site] > 1))
    {
       sprintf(ErrStr, "TIEfuseDevID::ERROR - Received invalid MemRepairBit. \n"
                       "Please pass a MemRepairBit number from 0 or 1.\n");
       ERR.ReportError(ERR_INVALID_PARAMETER, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
       return (false);     
    }
    //Check for valid Reserved Bit
    if ((Reserved == UTL_VOID) || (Reserved[site] < 0) || (Reserved[site] > 1)) 
    {
        sprintf(ErrStr, "\nTIEfuseDevID::ERROR - Site %d: Received invalid Reserved Bit. \n"
                        "Please enter a valid Reserved number 0 or 1.\n", site);
        ERR.ReportError(ERR_INVALID_PARAMETER, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
        return (false);      
    }
   }    
     
   //if WaferID field is empty 
   if ((WaferId == UTL_VOID) || !(strcmp(WaferId,"")))
   {
        sprintf(ErrStr, "TIEfuseDevID::ERROR - Received invalid WaferID string\n");
        ERR.ReportError(ERR_INVALID_PARAMETER, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
        return (false);     
   }
//if Lot is not from DMOS5, KFAB, or DMOS4, etc 
   if (!((WaferId[0]=='S') || (WaferId[0]=='K') 
      || (WaferId[0]=='G') || (WaferId[0]=='D') 
      || (WaferId[0]=='C') || (WaferId[0]=='E') 
      || (WaferId[0]=='4') || (WaferId[0]=='Q') ))
   {
        sprintf(ErrStr, "TIEfuseDevID::ERROR - Received invalid fabcode. \n"
                  "Please pass a valid one character Fabcode: \n"
                  " \t\t  S=FS_UMCI \n"
                  " \t\t  K=UMC12A  \n"
                  " \t\t  G=TSMC    \n"
                  " \t\t  D=KFAB    \n"
                  " \t\t  C=DMOS4/DMOS5/SMIC  \n"
                  " \t\t  E=DMOS4/DMOS5/SMIC  \n"
                  " \t\t  4=DMOS6   \n"
                  " \t\t  Q=UMC8D   \n");
       ERR.ReportError(ERR_INVALID_PARAMETER, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
       return (false);     
   }
//Check for valid Design Revision
   if ( (DesRev == UTL_VOID) || !(strcmp(DesRev,""))
         || !( (DesRev[0] =='Z') || (DesRev[0] =='A') 
         || (DesRev[0] =='B') || (DesRev[0] =='C') 
         || (DesRev[0] =='D') || (DesRev[0] =='E') 
         || (DesRev[0] =='F') || (DesRev[0] =='G') 
         || (DesRev[0] =='H') || (DesRev[0] =='I')
         || (DesRev[0] =='J') || (DesRev[0] =='K') 
         || (DesRev[0] =='L') || (DesRev[0] =='M') 
         || (DesRev[0] =='N') || (DesRev[0] =='O') 
         || (DesRev[0] =='-')) )
   {
       sprintf(ErrStr, "TIEfuseDevID::ERROR - Received invalid DesRev. \n"
                       "Please pass a valid DesRev: Z,A-O or TIDesignRev. \n");
       ERR.ReportError(ERR_INVALID_PARAMETER, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
       return (false);     
   }

//Check for Technology aurgument if no power supply levels are entered.   
   if ( ( (NReadV==UTL_VOID) || (MReadV==UTL_VOID) 
       || (LoadVdd==UTL_VOID) || (LoadVpp==UTL_VOID) 
       || (ProgVdd==UTL_VOID) || (ProgVpp.GetSize()== 0) )
       && ( Technology == UTL_VOID ) )
   {
       sprintf(ErrStr,"TIEfuseDevID::ERROR - Need to define Technology.");
       ERR.ReportError(ERR_INVALID_PARAMETER, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
       return (false);     
   }    
//if FabSite field is empty 
   if (FabSite == UTL_VOID)
   {
       sprintf(ErrStr,"TIEfuseDevID::ERROR - Received invalid FabSite");
       ERR.ReportError(ERR_INVALID_PARAMETER, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
       return (false);     
   }
//Check that we have one and only one inpin, and one and and only one outpin.
   if ((InPin.GetNumPins() < 1) || (OutPin.GetNumPins() < 1) || (VddPin.GetNumPins() < 1) || (VppPin.GetNumPins() < 1))
   {
       sprintf(ErrStr,"TIEfuseDevID::ERROR - Need to specify a pin for InPin/OutPin/VddPin/VppPin\n");
       ERR.ReportError(ERR_INVALID_PARAMETER, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
       return (false);     
   }   
   if ((InPin.GetNumPins() > 1) || (OutPin.GetNumPins() > 1))
   {
       sprintf(ErrStr, "TIEfuseDevID::ERROR - Currently only Serial Efuse circuit is supported. \n"
                       "Please supply only one pin for InPin and only one pin for OutPin. \n");
       ERR.ReportError(ERR_INVALID_PARAMETER, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
       return (false);     
   }
//Check for empty NumAttempt argument
   if (NumAttempt.GetSize()== 0)
   {
       sprintf(ErrStr, "TIEfuseDevID::ERROR - Received invalid NumAttempt argument. \n"
                       "Please pass an array of NumAttempt. \n");
       ERR.ReportError(ERR_INVALID_PARAMETER, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
       return (false);     
   }
   
   if ((NReadThrd == UTL_VOID) || (LoadThrd == UTL_VOID) || (MReadThrd == UTL_VOID) || (ProgThrd == UTL_VOID) )  {
       sprintf(ErrStr, "TIFFProg::ERROR - Invalid NReadThrd/LoadThrd/MReadThrd/ProgThrd input.\n");   	       
       ERR.ReportError(ERR_INVALID_PARAMETER, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
       return (false);     
   }
   

   return (true);

}    
         
TMResultM TIEfuseDevID( EnumS<eFuseTech> Technology, StringS WaferId, IntM ProbeX, IntM ProbeY, IntS FabSite, StringS DesRev,
                        IntM MemFailBit, IntM MemRepairBit, IntM Reserved, IntS NReadThrd, IntS LoadThrd, IntS ProgThrd,
			IntS MReadThrd, IntS NormRd_St_Cycle, IntS MargRd_St_Cycle, IntS Load_St_Vec, PinML InPin, PinML OutPin,			
			PinML VddPin, PinML VppPin, FloatS NReadV, FloatS MReadV, FloatS LoadVdd, FloatS LoadVpp, FloatS ProgVdd,
			FloatS1D ProgVpp, IntS1D NumAttempt, IntM& EFUSE00, FloatS PSdelay = 0.01s, BoolS ReadOnly = false, 
			BoolS Datalog = false, BoolS TWDatalog = false,	BoolS ReProbe = false, BoolS ReProg = false)
{
   TMResultM MF_result = TM_FAIL;
   int comp_result = 0; // 0 when results match
   int *error_flag = NULL;
   float ProgramVpp;
   float ProgVpp0, ProgVpp1;
   FloatS1D ProgVppData = ProgVpp;
   int iteration = 0;
   
   bool result = true;     
         
   DieIDImage ZeroImage, ImageToWrite, ImageToWrite_golden, ImageFromRead, 
              EFUSE00PREXParray, EFUSE00PRERDarray, EFUSE00PSTXParray, 
              EFUSE00PSTRDarray, EFUSE00PSTMGarray;
   DieIDImage EFUSE00PSTPGarray[15];
   
               
   if ( EVt_PARAM_CHECK_ON ) {
    //----- Check that A pattern sequence is specified 
      PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
      if(!ParamCheck(Technology, WaferId, ProbeX, ProbeY, FabSite, DesRev, MemFailBit, MemRepairBit, Reserved, 
                     NReadThrd, LoadThrd, ProgThrd, MReadThrd,InPin, OutPin,
                     VddPin, VppPin, NReadV, MReadV, LoadVdd, LoadVpp, ProgVdd, ProgVpp, NumAttempt)){
         return(TM_PARAM_FAIL);
      }
      if (!pattern_setup.Valid()) 
      {
        sprintf(ErrStr, "TIEfuseDevID::ERROR - Pattern Seq. entry object is not specified. \n"
                        "\tYou need to put the Pattern Sequence in the entry object.\n");
        ERR.ReportError(ERR_INVALID_PARAMETER, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
        return(TM_PARAM_FAIL);
      }

      //----- Check pattern indexes:
      if ((!pattern_setup.GetPatternBurst(NReadThrd).Valid())
         || (!pattern_setup.GetPatternBurst(LoadThrd).Valid())
         || (!pattern_setup.GetPatternBurst(MReadThrd).Valid())
         || (!pattern_setup.GetPatternBurst(ProgThrd).Valid())){
	sprintf(ErrStr, "TIEfuseDevID::ERROR - Invalid thread number specified. \n");
        ERR.ReportError(ERR_INVALID_PARAMETER, ErrStr, UTL_VOID, NO_SITES, UTL_VOID); 
        return(TM_PARAM_FAIL);
      }  
  
   }   

   int NumAttmpt = NumAttempt[0];
//Need to run all the patterns once to guarantee they are loaded into the hardware.
   if (NReadThrd != UTL_VOID) {
        result = RunPat(NReadThrd, true);
        if (!result) {
           sprintf(ErrStr,"TIEfuseDevID::ERROR while running the Efuse Normal Read Pattern\n");
	   ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, NO_SITES, UTL_VOID); 
           return TM_FAIL;
        }
   }
   if (MReadThrd != UTL_VOID) {
        result = RunPat(MReadThrd, true);
        if (!result) {
           sprintf(ErrStr,"TIEfuseDevID::ERROR while running the Efuse Margin Read Pattern\n");
	   ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
           return TM_FAIL;
        }
   }
   if ( !(InPin.Valid())  || (InPin.GetNumPins() != 1) ) {
        sprintf(ErrStr, "TIEfuseDevID::ERROR - Currently only Serial Efuse circuit is supported. \n"
                        "Please supply only one pin for InPin. \n");
        ERR.ReportError(ERR_INVALID_PARAMETER, ErrStr, UTL_VOID, NO_SITES, UTL_VOID); 
        return TM_FAIL;
   }
   if ( !(OutPin.Valid())  || (OutPin.GetNumPins() != 1) ) {
        sprintf(ErrStr, "TIEfuseDevID::ERROR - Currently only Serial Efuse circuit is supported. \n"
                        "Please supply only one pin for OutPin. \n");
        ERR.ReportError(ERR_INVALID_PARAMETER, ErrStr, UTL_VOID, NO_SITES, UTL_VOID); 
        return TM_FAIL;
   }

 // Read & Save the initial voltage level for each power supply
   int num_vdd_pins = VddPin.GetNumPins();
   int num_vpp_pins = VppPin.GetNumPins();
   
   FloatM1D present_vdd_value(num_vdd_pins);
   present_vdd_value = VI.GetForceV(VddPin);
   
   FloatM1D present_vpp_value(num_vpp_pins);
   present_vpp_value = VI.GetForceV(VppPin);

   

//Check for input voltage levels. If there is no input voltage levels, use the following defaults:
   if (NReadV==UTL_VOID) { 
	  if ((Technology == 0) || (Technology == 1)) NReadV = 2;     // C035.1 and C035.1Notch
      else NReadV = 1.8;                                          // C035.A
   }         
   if (MReadV==UTL_VOID) { 
	  if ((Technology == 0) || (Technology == 1)) MReadV = 1.2;   // C035.1 and C035.1Notch
      else MReadV = 1.0;                                          // C035.A
   }
   if (LoadVdd==UTL_VOID) { 
	  if ((Technology == 0) || (Technology == 1)) LoadVdd = 1.5;  // C035.1 and C035.1Notch
      else LoadVdd = 1.2;                                         // C035.A
   }
   if (LoadVpp==UTL_VOID) { 
	  if ((Technology == 0) || (Technology == 1)) LoadVpp = 1.5;  // C035.1 and C035.1Notch
      else LoadVpp = 1.2;                                         // C035.A
   }   
   if (ProgVdd==UTL_VOID) { 
	  if ((Technology == 0) || (Technology == 1)) ProgVdd = 2.5;  // C035.1 and C035.1Notch
      else ProgVdd = 2.0;                                         // C035.A
   }
   if (ProgVpp.GetSize()== 0) { 
	  if (Technology == 0) {         // C035.1
               ProgVpp0 = 2.9;         
               ProgVpp1 = 3.1; 
      } 
      else if (Technology == 1) {    // C035.1Notch
               ProgVpp0 = 3.2;         
               ProgVpp1 = 3.2; 
      }
      else {                         // C035.1Notch and C035.A
               ProgVpp0 = 3.1;                    
               ProgVpp1 = 3.1;  
      }
      ProgramVpp = ProgVpp0;                        
   }              
   else ProgramVpp = ProgVppData[0]; 
   
    

   char FabCode[2]="Z";
   char LotNum[8]="0";
   char Wafer[3]="0";
   char buf[BUFSIZE] = "";
   
   strcpy(buf, WaferId); 

   if (strstr(buf,"-")) {
      strcpy(FabCode,strtok(buf,"-")); //Get pointers
      strcpy(LotNum , strtok(NULL,"-"));
      strcpy(Wafer , strtok(NULL,"-"));
      if (DEBUG) std::cout << "\nFabcode =" << EV_NS(FabCode) << "\nLotNum = " << EV_NS(LotNum) << "\nWaferNum = " << EV_NS(Wafer) << std::endl;
   } 
   else {
      sprintf(ErrStr,"\nTIEfuseDevID::ERROR - Didn't get a valid Wafer Scribe ID\n");
      ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
      return TM_PARAM_FAIL;
   }

   int DesRevValue = (strcmp(DesRev,"Z") || strcmp(DesRev,"-")) ? (strtol(DesRev,NULL,36) - 10 + 1) : 0;
   
   Sites EnabledSites = ActiveSites;
   SiteIter site_iter = ActiveSites.Begin(); 
   SITE site;
   for (site_iter.Begin(); !site_iter.End(); site_iter++) {   
    site = site_iter.GetValue();
    RunTime.SetActiveSites(site);
    
     //This section builds the data passed to the method (presumably from prober) 
    //into ImageToWrite.  This image represents what we *want* to blow in the DieID 
    //register. We are writing by fields here (see the DieIDImage union declaration).

    //Send reserved bit 
    if (Reserved != UTL_VOID) {
       ImageToWrite.DieID.SetResvBit(Reserved[site]);
    }
    else { ImageToWrite.DieID.SetResvBit(0);}

    /* Get the Bitmap ID from the Bitmap Container, and use it to index the right solutions */
    //Send Memory repairable 
    ImageToWrite.DieID.SetMemRepairable(MemRepairBit[site]);
    //Send Memory not_repairable 
    ImageToWrite.DieID.SetMemFail(MemFailBit[site]);  

    //Send Design Rev 
    ImageToWrite.DieID.SetDesignRev(DesRevValue);

    //Send first character of fabcode string 
    ImageToWrite.DieID.SetFabcode(FabCode[0], FabSite);

    //Send lot number 
    ImageToWrite.DieID.SetLotNumber(atoi(LotNum));

    //Send wafer number 
    ImageToWrite.DieID.SetWafNumber(atoi(Wafer));

    //Send Ycoordinate 
    ImageToWrite.DieID.SetYcoord(ProbeY[site]);

    //Send xcoordinate  
    ImageToWrite.DieID.SetXcoord(ProbeX[site]);

    //Calculate and set the Checksum
    int CheckSum = ImageToWrite.CalcChecksum();
    ImageToWrite.DieID.AddChecksum(CheckSum);


    // CREATE AN IMAGE WITH ALL ZEROES 
    int imgword;
    for (imgword = 0; imgword < MAXWORDS; imgword++){
         ZeroImage.Word[imgword] = 0;
    }
   
    // Initialize efuse arrays
    EFUSE00PREXParray    = ZeroImage;
    EFUSE00PRERDarray    = ZeroImage;
    EFUSE00PSTXParray    = ZeroImage;
    EFUSE00PSTRDarray    = ZeroImage;
    EFUSE00PSTMGarray    = ZeroImage;
    EFUSE00PSTPGarray[0] = ZeroImage;

    char  DevSuccess     = '0';   
    int EFUSE00PRENR   = 0;
    int EFUSE00PREMR   = 0;
    int EFUSE00PSTNR   = 0;
    int EFUSE00PSTMR   = 0;
        EFUSE00[site]  = 0;

    if (Datalog) printf("\n\n............. TIEfuseDevID :: STARTING NEW DIEID for Site %d ....................\n", site);

    // Assigned image from input parameters to Golden image 
    for (imgword = 0; imgword < MAXWORDS; imgword++) {
      ImageToWrite_golden.Word[imgword] = ImageToWrite.Word[imgword];
    }
    
    if (!TIEfuseSetSupply(VddPin, NReadV)) return TM_FAIL;
    if (!TIEfuseSetSupply(VppPin, NReadV)) return TM_FAIL;
    Wait(PSDelay);   
   
    // ReadOnly Argument = TRUE
    if (ReadOnly) {
     if (!ReadDieId(ImageFromRead, NReadThrd, OutPin, site)) return TM_FAIL; 
     if (Datalog) {
       printf("\n****************************** Golden Image calculated from solution ***************\n");
       ImageToWrite_golden.Print();
       printf("\n*************************************** Image Read From Fuses **********************\n");
       ImageFromRead.Print();
     }
     MF_result[site] = TM_PASS;
    }
    else { // ReadOnly Argument = FALSE
     // COMPARE GOLDEN IMAGE TO ZERO IMAGE
     CompareImages(ImageToWrite_golden, ZeroImage, comp_result);
     if (!comp_result) {
        if (Datalog) {  
            printf("\nWARNING: DieID contains no information to program !!!! \n\n" );
            printf("ImageToWrite:\n");ImageToWrite_golden.Print();
        }
        MF_result[site] = TM_FAIL;
        continue; 
     }


     // PRE NORMAL READ & COMPARE TO GOLDEN IMAGE
     if (!ReadDieId(ImageFromRead, NReadThrd, OutPin, site)) return TM_FAIL; 
     CompareImages(ImageToWrite_golden, ImageFromRead, comp_result);

     NumOfDieIDToBlow = ImageToWrite_golden.NumberOfFuse();
     NumOfDieIDBlown[iteration] = ImageFromRead.NumberOfFuse();
     EFUSE00PREXParray = ImageToWrite_golden;
     EFUSE00PRERDarray = ImageFromRead;
           
     if (comp_result) {
        if (Datalog) {  
            printf("\n\n*********** FAIL: DieID failed Pre Normal Read !!!*********** \n\n" );
            printf("ImageFromGolden:\n");ImageToWrite_golden.Print();
            printf("ImageFromRead:\n");ImageFromRead.Print();
        }
        EFUSE00PRENR = 20;
     }  
     else {
        if (Datalog) {  
            printf("\n\n*********** PASS: DieID passed Pre Normal Read !!!*********** \n\n" );
            printf("ImageFromGolden:\n");ImageToWrite_golden.Print();
            printf("ImageFromRead:\n");ImageFromRead.Print();
        }
     }

     
     // PRE MARGIN READ & COMPARE TO GOLDEN IMAGE
     if (!TIEfuseSetSupply(VddPin, MReadV)) return TM_FAIL;
     if (!TIEfuseSetSupply(VppPin, MReadV)) return TM_FAIL;
     Wait(PSDelay);   

     if (!ReadDieId(ImageFromRead, MReadThrd, OutPin, site)) return TM_FAIL; 
     CompareImages(ImageToWrite_golden, ImageFromRead, comp_result);

     NumOfDieIDToBlow = ImageToWrite_golden.NumberOfFuse();
     NumOfDieIDBlown[iteration] = ImageFromRead.NumberOfFuse();
  
     if ((!comp_result) && (EFUSE00PRENR == 0)) {  
        DevSuccess = '1';
        if (Datalog) {  
            printf("\n\n*********** PASS: DieID Passed Pre Margin Read !!! **********\n\n" );
            printf("ImageFromGolden:\n");ImageToWrite_golden.Print();
            printf("ImageFromRead:\n");ImageFromRead.Print(); 
            printf("\n\n********************** PASS DieID PRE-READ !!! **********************\n" );
        }
        TWPDLDevParm(ImageToWrite_golden, ImageFromRead, DevSuccess, iteration,  
                    NumOfDieIDToBlow, NumOfDieIDBlown[iteration], Datalog, TWDatalog, EFUSE00[site], 
                    EFUSE00PREXParray, EFUSE00PRERDarray, 
                    EFUSE00PSTXParray, EFUSE00PSTRDarray, EFUSE00PSTMGarray, site);  
        MF_result[site] = TM_PASS;
        continue;
     }        
     if ((ReProbe == true) && (ReProg == false) && (!comp_result) && (EFUSE00PRENR == 20)) {  
        if (Datalog) {  
            printf("\n\n*********** PASS: DieID Passed Pre Margin Read !!! **********\n" );
            printf("********************* REPROBE only ! ************************\n\n" );
            printf("ImageFromGolden:\n");ImageToWrite_golden.Print();
            printf("ImageFromRead:\n");ImageFromRead.Print(); 
        }
        EFUSE00 = 20; 
        TWPDLDevParm(ImageToWrite_golden, ImageFromRead, DevSuccess, iteration, 
                    NumOfDieIDToBlow, NumOfDieIDBlown[iteration], Datalog, TWDatalog, EFUSE00[site], 
                    EFUSE00PREXParray, EFUSE00PRERDarray, 
                    EFUSE00PSTXParray, EFUSE00PSTRDarray, EFUSE00PSTMGarray, site);
        if (Datalog) printf("\n\n********************** FAIL DieID PRE-READ !!! **********************\n" );
        MF_result[site] = TM_FAIL;
        continue;
     } 
     if ((ReProbe == true) && (ReProg == false) && (comp_result))  {
        if (Datalog) {  
            printf("\n\n******************* FAIL: DieID failed Pre Margin Read !!! ******************\n" );
            printf("************ Some bits have already been programmed on this Die. ************\n" );
            printf("****** AND Comparison between Golden & Normal Read images do not match. *****\n" );
            printf("******************************* REPROBE only ! ******************************\n\n" );
            printf("ImageFromGolden:\n");ImageToWrite_golden.Print();
            printf("ImageFromRead:\n");ImageFromRead.Print();
            printf("\n\n********** FAIL DieID PRE NORMAL or MARGIN READ !!! ********** \n" );
        }
        EFUSE00PREMR = 21;
        if ((EFUSE00PRENR ==  0) && (EFUSE00PREMR == 21)) {EFUSE00 = 21;} 
        if ((EFUSE00PRENR == 20) && (EFUSE00PREMR == 21)) {EFUSE00 = 22;}       
        TWPDLDevParm(ImageToWrite_golden, ImageFromRead, DevSuccess, iteration, 
                    NumOfDieIDToBlow, NumOfDieIDBlown[iteration], Datalog, TWDatalog, EFUSE00[site], 
                    EFUSE00PREXParray, EFUSE00PRERDarray, 
                    EFUSE00PSTXParray, EFUSE00PSTRDarray, EFUSE00PSTMGarray, site);
        MF_result[site] = TM_FAIL;
        break;
     }                  
     else {       
        if (bit_not_correct) {  // Check for the programmed bit "1" when the bit from the golden image is "0"
            if (Datalog) {  
                printf("\n\n*********** FAIL: DieID failed Pre Margin Read !!! ********** \n" );
	            printf("One or more bit(s) need to be a zero, but bit(s) already blown.\n\n");
                printf("ImageFromGolden:\n");ImageToWrite_golden.Print();
                printf("ImageFromRead:\n");ImageFromRead.Print();
                printf("\n\n********** FAIL DieID PRE NORMAL or MARGIN READ !!! ********* \n" );
            }
       	    EFUSE00PREMR = 21;
            if ((EFUSE00PRENR ==  0) && (EFUSE00PREMR == 21)) {EFUSE00 = 21;} 
            if ((EFUSE00PRENR == 20) && (EFUSE00PREMR == 21)) {EFUSE00 = 22;} 
            TWPDLDevParm(ImageToWrite_golden, ImageFromRead, DevSuccess, iteration, 
                    NumOfDieIDToBlow, NumOfDieIDBlown[iteration], Datalog, TWDatalog, EFUSE00[site], 
                    EFUSE00PREXParray, EFUSE00PRERDarray, 
                    EFUSE00PSTXParray, EFUSE00PSTRDarray, EFUSE00PSTMGarray, site);
            MF_result[site] = TM_FAIL;
            break;
        }
	       
        if (Datalog) {  
            printf("\n\n********* FAIL: DieID PRE NORMAL or MARGIN READ !!! *********\n" );
            printf(".....................  Programming DieID .................... \n\n" );
            printf("Die ID Image to program:\n");ImageToWrite_golden.Print();
            printf("Margin Read from DieID before Programming:\n");ImageFromRead.Print();
        }
        
        iteration = 1;
        while (iteration <= NumAttmpt) {

            UpdateWriteImage( ImageToWrite_golden, ImageFromRead, ImageToWrite);

            if (!UpdateVectors(ImageToWrite, LoadThrd, InPin)) return TM_FAIL;
            // Getting number of Fuses Blown 
            NumOfDieIDBlown[iteration] = ImageFromRead.NumberOfFuse();

            if (Datalog) {
                printf("\n********************** # of Efuse Try: %d  *************************\n",iteration);
                if (DEBUG) printf("ProgVdd is : %fV\n",(float)ProgVdd);
                if (DEBUG) printf("ProgVpp is : %fV\n",ProgramVpp);
                printf("ImageToWrite_golden:\n");ImageToWrite_golden.Print();
                printf("ImageFromRead:\n");ImageFromRead.Print();
                printf("ImageToWrite:\n");ImageToWrite.Print();
                printf("%d of %d Fuses are programmed!!\n", NumOfDieIDBlown[iteration], NumOfDieIDToBlow);
            } 

            // Set VDD and VPP for Loading
            if (!TIEfuseSetSupply(VddPin, LoadVdd)) return TM_FAIL;
            if (!TIEfuseSetSupply(VppPin, LoadVpp)) return TM_FAIL;
            Wait(PSDelay);  

            result = RunPat(LoadThrd, true);
            if (!result) {
                sprintf(ErrStr,"TIEfuseDevID::ERROR while running the Efuse Load Pattern\n");
		ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
                MF_result[site] = TM_FAIL;
                break;
            }

                
            if (!(LoadVdd==ProgVdd && LoadVpp == (FloatS)ProgramVpp)) {
                //Before ProgramEfuse cell, need to set the VPP to program voltage
                if (!TIEfuseSetSupply(VddPin, ProgVdd)) return TM_FAIL;
                if (!TIEfuseSetSupply(VppPin, ProgramVpp)) return TM_FAIL;
                Wait(PSDelay);   
            }
	        result = RunPat(ProgThrd, true);
            if (!result) {
	        sprintf(ErrStr, "TIEfuseDevID::ERROR while running the Efuse Prog. Pattern\n");
		ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
	        MF_result[site] = TM_FAIL;
                break;
	    }
            

            //Before Read the DieID, need to set the VDD and VPP to Margin Read Voltage
            if (!TIEfuseSetSupply(VddPin, MReadV)) return TM_FAIL;
	        if (!TIEfuseSetSupply(VppPin, MReadV)) return TM_FAIL;
            Wait(PSDelay);   

            if (!ReadDieId(ImageFromRead, MReadThrd, OutPin, site)) return TM_FAIL;; 
            CompareImages(ImageToWrite_golden, ImageFromRead, comp_result);

            NumOfDieIDToBlow = ImageToWrite_golden.NumberOfFuse();
            NumOfDieIDBlown[iteration] = ImageFromRead.NumberOfFuse();
            EFUSE00PSTXParray = ImageToWrite_golden;
            EFUSE00PSTPGarray[iteration-1] = ImageFromRead; 
      
            if (TWDatalog) {
                char  EFUSE00PSTPG[15][MAXNUMBITS];
                char  EFUSE00PSTPGChain[MAXNUMBITS] = "";

                EFUSE00PSTPGarray[iteration-1].PrintToStr(EFUSE00PSTPG[iteration-1]);

                int len = strlen(EFUSE00PSTPG[iteration-1]);
                int j=0;
                for ( int i = len-MAXNUMBITS; j<MAXNUMBITS; i++) {
                          EFUSE00PSTPGChain[j++]= *(EFUSE00PSTPG[iteration-1]+i);
                }
                EFUSE00PSTPGChain[j] = '\0';
    
                char PSTPGVar[20] = ""; 
	            if (iteration < 10) sprintf(PSTPGVar,"EFUSE00PSTPG0%d", iteration); 
                else sprintf(PSTPGVar,"EFUSE00PSTPG%d", iteration);

                if (Datalog) printf("%s: %s\n", PSTPGVar, EFUSE00PSTPGChain); 
                TWPDLDataLogText(PSTPGVar, EFUSE00PSTPGChain, TWMinimumData);
            }  // end if (TWDatalog)

            if (bit_not_correct) {
                if (Datalog) {
                    printf("\n*******************************************************************");
                    printf("\nFAIL:  Couldn't update the write image.  Probably caused\n"
                           "         by a bit that needs to be a zero, but is already blown.\n"
                           "******************* Exit Programming loop !!! *********************\n");
                    printf("\nImageFromGolden:\n");ImageToWrite_golden.Print();
                    printf("ImageFromRead:\n");ImageFromRead.Print();
                }
                EFUSE00 = 34;
                TWPDLDevParm(ImageToWrite_golden, ImageFromRead, DevSuccess, iteration, 
                             NumOfDieIDToBlow, NumOfDieIDBlown[iteration], Datalog, 
                             TWDatalog, EFUSE00[site], EFUSE00PREXParray, EFUSE00PRERDarray, 
                             EFUSE00PSTXParray, EFUSE00PSTRDarray, EFUSE00PSTMGarray, site);
                MF_result[site] = TM_FAIL;
                break;
            }

            if (comp_result == 0) { 
                if (Datalog) {        
	                printf("\n\n******* PASS: All eFuse bits are successfully programmed. *********\n");
                    printf("******************* Exit Programming loop !!! *********************\n");
                }
                MF_result[site] = TM_PASS;
                break; 
            }
   
            if ((iteration == (NumAttempt[0] + NumAttempt[1])) && (comp_result)) {
                if(Datalog) {            
                    printf("\n\n*********** FAIL: Programming Efuse DieID FAILED !!! **************\n\n");
                    printf("ImageFromGolden:\n");ImageToWrite_golden.Print();
                    printf("ImageFromRead:\n");ImageFromRead.Print();
                }
                EFUSE00 = 34;
                TWPDLDevParm(ImageToWrite_golden, ImageFromRead, DevSuccess, iteration, 
                             NumOfDieIDToBlow, NumOfDieIDBlown[iteration], Datalog, 
                             TWDatalog, EFUSE00[site], EFUSE00PREXParray, EFUSE00PRERDarray, 
                             EFUSE00PSTXParray, EFUSE00PSTRDarray, EFUSE00PSTMGarray, site);
                MF_result[site] = TM_FAIL;
                break;
            }      
            
            if (iteration == NumAttempt[0]) {
                NumAttmpt = NumAttempt[0] + NumAttempt[1];
                if  (ProgVpp.GetSize()== 0)  ProgramVpp = ProgVpp1;
                else ProgramVpp = ProgVppData[1];
            }

            iteration++;          

        } // end while loop
 
 
    
        // POST MARGIN READ & COMPARE TO GOLDEN IMAGE
	    if (!TIEfuseSetSupply(VddPin, MReadV)) return TM_FAIL;
	    if (!TIEfuseSetSupply(VppPin, MReadV)) return TM_FAIL;
	    Wait(PSDelay);   

	    if (!ReadDieId(ImageFromRead, MReadThrd, OutPin, site)) return TM_FAIL; 

            if (SIMULATION) {
              if (site==1) {ImageToWrite_golden.Set(15); ImageFromRead.Set(15);} 
              else {ImageToWrite_golden.Set(3751); ImageFromRead.Set(3741);}
            }   
	    CompareImages(ImageToWrite_golden, ImageFromRead, comp_result);

            NumOfDieIDToBlow = ImageToWrite_golden.NumberOfFuse();
            NumOfDieIDBlown[iteration] = ImageFromRead.NumberOfFuse();
            EFUSE00PSTMGarray = ImageFromRead;
	    
	    if (comp_result) {
              if (Datalog) {
                printf("\n\n*********** FAIL: Failed Post Margin Read !!! **************\n\n");
                printf("ImageFromGolden:\n");ImageToWrite_golden.Print();
                printf("ImageFromRead:\n");ImageFromRead.Print();
              }
	      EFUSE00PSTMR = 31;
	    } 
	    else {
              if (Datalog) {
                printf("\n\n*********** PASS: DieID passed Post Margin Read !!!*********** \n\n" );
                printf("ImageFromGolden:\n");ImageToWrite_golden.Print();
                printf("ImageFromRead:\n");ImageFromRead.Print();
              }
            }



	    // POST NORMAL READ  & COMPARE TO GOLDEN IMAGE
            if(!TIEfuseSetSupply(VddPin, NReadV)) return TM_FAIL;
            if(!TIEfuseSetSupply(VppPin, NReadV)) return TM_FAIL;
	    Wait(PSDelay);   

            if (!ReadDieId(ImageFromRead, NReadThrd, OutPin, site)) return TM_FAIL; 
            if (SIMULATION) {
              if (site==1) {ImageToWrite_golden.Set(15); ImageFromRead.Set(15);} 
              else {ImageToWrite_golden.Set(3751); ImageFromRead.Set(3741);}
            }   
            CompareImages(ImageToWrite_golden, ImageFromRead, comp_result);

            NumOfDieIDToBlow = ImageToWrite_golden.NumberOfFuse();
            NumOfDieIDBlown[iteration] = ImageFromRead.NumberOfFuse();
            EFUSE00PSTRDarray = ImageFromRead;

            if (comp_result) {
              EFUSE00PSTNR = 30; 
              if (Datalog) {       
                printf("\n\n*********** FAIL: Failed Post Normal Read !!! **************\n\n");
                printf("ImageFromGolden:\n");ImageToWrite_golden.Print();
                printf("ImageFromRead:\n");ImageFromRead.Print();
              }
              if ((EFUSE00PSTNR == 30) && (EFUSE00PSTMR ==  0)) {EFUSE00 = 30;} 
              if ((EFUSE00PSTNR == 30) && (EFUSE00PSTMR == 31)) {EFUSE00 = 32;} 
              TWPDLDevParm(ImageToWrite_golden, ImageFromRead, DevSuccess, iteration, 
                         NumOfDieIDToBlow, NumOfDieIDBlown[iteration], Datalog, 
                         TWDatalog, EFUSE00[site], EFUSE00PREXParray, EFUSE00PRERDarray, 
                         EFUSE00PSTXParray, EFUSE00PSTRDarray, EFUSE00PSTMGarray, site);
              MF_result[site] = TM_FAIL;
            } // end if comp_result > 0
            if (!comp_result) {
              if (Datalog) {       
                printf("\n\n*********** PASS: Passed Post Normal Read !!! ****************\n\n");
                printf("ImageToWrite_golden:\n");ImageToWrite_golden.Print();
                printf("ImageFromRead:\n");ImageFromRead.Print();
              }
              if ((EFUSE00PSTNR ==  0) && (EFUSE00PSTMR == 31)) {
                EFUSE00 = 31;
                TWPDLDevParm(ImageToWrite_golden, ImageFromRead, DevSuccess, iteration, 
                         NumOfDieIDToBlow, NumOfDieIDBlown[iteration], Datalog, 
                         TWDatalog, EFUSE00[site], EFUSE00PREXParray, EFUSE00PRERDarray, 
                         EFUSE00PSTXParray, EFUSE00PSTRDarray, EFUSE00PSTMGarray, site);
                if (Datalog) printf("\n\n********************** FAIL DieID POST-READ !!! **********************\n\n" );
                MF_result[site] = TM_FAIL;
              } else {
                DevSuccess = '1';
                TWPDLDevParm(ImageToWrite_golden, ImageFromRead, DevSuccess, iteration, 
                             NumOfDieIDToBlow, NumOfDieIDBlown[iteration], Datalog, 
                             TWDatalog, EFUSE00[site], EFUSE00PREXParray, EFUSE00PRERDarray, 
                             EFUSE00PSTXParray, EFUSE00PSTRDarray, EFUSE00PSTMGarray, site);
                if (Datalog) {
                  printf("\n\n********************** PASS DieID POST-READ !!! **********************\n\n" );
                  printf("***** PASS: Site %d - Efuse DieID is successfully programmed at %d iterations !!! ***** \n\n", site, iteration);
                }
                MF_result[site] = TM_PASS;
              }    
            } // end if comp_result = 0  
     }// end ((ReProbe == TRUE) && (ReProg == FALSE) && (comp_result))
    }// end ReadOnly = FALSE    
   }// end site loop 
 
   // restore the initial voltage level for each power supply  
   VI.ForceV(VddPin, present_vdd_value);
   
   // restore the initial voltage level for each power supply
   VI.ForceV(VppPin, present_vpp_value);
   
   //----- Successful completion:
   RunTime.SetActiveSites(EnabledSites); 
   return MF_result;
}  

  
  

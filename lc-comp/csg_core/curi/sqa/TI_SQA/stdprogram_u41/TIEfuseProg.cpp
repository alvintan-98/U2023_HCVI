/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name: TIEfuseProg.cpp                   ***/
/***                    Description: TIEfuseProg source file         ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/

#include "TWPDL.h"
#include "TWPDLexterns.h"
#include "TIFuseFarmSupport.h"

#define SIMULATION 0
#undef  BUFSIZE  
#define BUFSIZE  2048
#define TRUTH(A,B)
#define TOKENS                  " |'`\n\r\t,"


#undef  MAXNUMBITS 
#define MAXNUMBITS 1024 // Maximum # of bits in a chain
#define start_label "Start_eFuse" 
#define EVt_PARAM_CHECK_ON true 

char EfuseRepError[BIGBUFSIZE];
StringS EfuseImage;
StringS EfuseGoldenImage;
StringS EfuseInitialImage;
char EfuseReadImage[MAXATTEMPTS][BUFSIZE];
int NumOfFusesBlown[MAXATTEMPTS];
int NumOfFuseToBlow = 0;
typedef int EfuseThreads;

enum eFuseTech { C035_1 = 0,
		 C035_1Notch = 1,
		 C035_A = 2
}; // enum eFuseTech

//-----------------------Local Object declarations----------------------------------------

class FuseImage {
  public:
   //Constructors and Destructor
    FuseImage ();
    FuseImage (int size);
   ~FuseImage ();

    FuseImage &operator = (const FuseImage &other);
    int &operator [] (int index);

    void  Resize(int newsize);
    int GetSize();
    int NumberOfFuse() ;
    void  Write(int *intarray, int numwords);
    void  Read(int *intarray, int numwords);
    void  Set(int intval);
    void  PrintToImageStr(StringS& str);
    void  Print();
    void  PrintToHexStr(StringS &str, int strlngth);
    void  PrintToStr(StringS &str, int strsize);
    void  Clear();
    void  Swizzle(int NumBits);
    void  Flip();
    
  private:
    int *Word;
    int Size;
};


class TIEfuseData {
  public:

      TIEfuseData ();
     ~TIEfuseData ();

      bool Wait(float delay_value);
      bool SetSupply(PinML Pin, float value) ;
      bool RunPat(EfuseThreads Pattern_index, bool Override_fails = true);
      void split4vecs(int *vec, int &tmpint);
      void join4vecs(int *vec, int &tmpint);
      void split8vecs(int *vec, int &tmpint);
      void join8vecs(int *vec, int &tmpint);
      void CompareImages(FuseImage &Image_golden, FuseImage &Image, int &result);
      int UpdateWriteImage(FuseImage &Image_golden, FuseImage &Image_read, FuseImage &Image_write);
      bool ReadChain(FuseImage &Image, EfuseThreads ReadThread, int NumBitsInChain, PinML OutPin, SITE site);
      bool UpdateVectors(FuseImage &Image, EfuseThreads ThreadToUpdate, PinML InPin);
      bool ParamCheckPatterns(EfuseThreads NReadThrd, EfuseThreads MReadThrd, EfuseThreads LoadThrd, EfuseThreads ProgThrd);

};  


bool BuildImageFromStr (FuseImage &Image, const char *InString) {

    int Data[1024];  //Huge.  Bigger than ever needed.
    int len = strlen(InString);
    
    for (int ii = 0 ; ii < len ; ii++) {
        if ( (InString[ii] != '0') && (InString[ii] != '1') ) 
           return false;
        Data[ii] = (InString[ii] == '0') ? 0 : 1;
    }

    /* Update the Image */
    Image.Write(Data,len);

    return true;
  
}


bool TWPDLDevParm (int NumBitsInChain, char* Chainstr, int AFUSE, int NFUSE, int GFUSE, bool Datalog,
                   bool TWDatalog, int EFUSE, FuseImage &PREXParray, FuseImage &PRERDarray, 
                   FuseImage &PSTXParray, FuseImage &PSTRDarray, FuseImage &PSTMGarray, SITE &site) {

  StringS PREXP;
  StringS PRERD;
  StringS PSTXP;
  StringS PSTMG;
  StringS PSTRD;
  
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
           printf("EFUSE%sPREXP:    %s\n",Chainstr,(const char*)PREXP);
           printf("EFUSE%sPRERD:    %s\n",Chainstr,(const char*)PRERD);
           printf("EFUSE%sPSTXP:    %s\n",Chainstr,(const char*)PSTXP); 
           printf("EFUSE%sPSTMG:    %s\n",Chainstr,(const char*)PSTMG);
           printf("EFUSE%sPSTRD:    %s\n",Chainstr,(const char*)PSTRD);
           printf("%s:         %d\n",EFUSEVar,EFUSE);
      }
      printf("AFUSE%s:         %d\n",Chainstr,AFUSE);
      printf("NFUSE%s:         %d\n",Chainstr,NFUSE);
      printf("GFUSE%s:         %d\n",Chainstr,GFUSE);
  }
  Sites present_sites = ActiveSites;
  SiteIter site_iter = ActiveSites.Begin();
  for (site_iter.Begin(); !site_iter.End(); site_iter++) {
     SITE EVs_site = site_iter.GetValue();
     RunTime.SetActiveSites(EVs_site);
     if(TWDatalog) {
  	TWPDLDataLogText(PREXPVar, PREXP, TWMinimumData);
        TWPDLDataLogText(PRERDVar, PRERD, TWMinimumData);
        TWPDLDataLogText(PSTXPVar, PSTXP, TWMinimumData);
        TWPDLDataLogText(PSTMGVar, PSTMG, TWMinimumData);
        TWPDLDataLogText(PSTRDVar, PSTRD, TWMinimumData);
        TWPDLDataLogVariable(EFUSEVar, EFUSE, TWMinimumData);	 
     }
     TWPDLDataLogVariable(AFUSEVar, AFUSE, TWMinimumData);
     TWPDLDataLogVariable(NFUSEVar, NFUSE, TWMinimumData);
     TWPDLDataLogVariable(GFUSEVar, GFUSE, TWMinimumData);	 
  }
  RunTime.SetActiveSites(present_sites);
  
  return true;
}  // end TWPDLDevParm   

bool ParamCheck(EnumS<eFuseTech> Technology, IntS Chain, IntS NReadThrd, IntS MReadThrd, IntS LoadThrd, IntS ProgThrd, PinML InPin, PinML OutPin, PinML VddPin, PinML VppPin, FloatS1D VddVoltages, FloatS1D VppVoltages)
{
  //Check that we have one and only one inpin, and one and and only one outpin.
  if ((InPin.GetNumPins() < 1) || (OutPin.GetNumPins() < 1) || (VddPin.GetNumPins() < 1) || (VppPin.GetNumPins() < 1)) 
  {
      sprintf(EfuseRepError,"TIEfuseProg::ERROR - Need to specify a pin for InPin/OutPin/VddPin/VppPin\n");
      ERR.ReportError(ERR_INVALID_PARAMETER, EfuseRepError, UTL_VOID, NO_SITES, UTL_VOID);
      return (false);
  }
  if ((InPin.GetNumPins() > 1) || (OutPin.GetNumPins() > 1)) 
  {
      sprintf(EfuseRepError,"TIEfuseProg::ERROR - Currently only Serial Efuse circuit is supported.\n"
        			  "Please supply only one pin for InPin and only one pin for OutPin\n");
      ERR.ReportError(ERR_INVALID_PARAMETER, EfuseRepError, UTL_VOID, NO_SITES, UTL_VOID);
      return (false);
  }
  //Currently compiled for Chain Number.
  if (Chain  == UTL_VOID) 
  {
      sprintf(EfuseRepError,"TIEfuseProg::ERROR - Need to enter Chain Number\n");
      ERR.ReportError(ERR_INVALID_PARAMETER, EfuseRepError, UTL_VOID, NO_SITES, UTL_VOID);
      return (false);
  }

  //Check for Technology aurgument if no power supply levels are entered.   
  if (((VddVoltages.GetSize()== 0) || (VppVoltages.GetSize()== 0)) && (Technology == UTL_VOID))
  {
      sprintf(EfuseRepError, "TIEfuseProg::ERROR - Need to define Technology or enter the VddVoltages or VppVoltages.");
      ERR.ReportError(ERR_INVALID_PARAMETER, EfuseRepError, UTL_VOID, NO_SITES, UTL_VOID);
      return (false);	  
  }
  
  if ((NReadThrd == UTL_VOID) || (LoadThrd == UTL_VOID) || (MReadThrd == UTL_VOID) || (ProgThrd == UTL_VOID) )  {
     sprintf(EfuseRepError, "TIFFProg::ERROR - Invalid NReadThrd/LoadThrd/MReadThrd/ProgThrd input.\n");	     
     ERR.ReportError(ERR_INVALID_PARAMETER, EfuseRepError, UTL_VOID, NO_SITES, UTL_VOID);
     return (false);	 
  }
    
  return(true);

}  

TMResultM TIEfuseProg(EnumS<eFuseTech> Technology, IntS Chain, IntM NumBitsInChain, StringM InString, IntS NReadThrd, IntS MReadThrd, IntS
LoadThrd, IntS ProgThrd, IntS NReadStCycle, IntS MReadStCycle, IntS LoadStVec, PinML InPin, PinML OutPin, PinML VddPin, PinML VppPin,
FloatS1D VddVoltages, FloatS1D VppVoltages, BoolS ReadOnly = false, BoolS ReProg = false, BoolS Datalog = false, BoolS TWDatalog = false)
{
 TMResultM MF_result = TM_PASS;
 int comp_result, zero_comp_result;
 float NReadV, MReadV, LoadVdd, ProgVdd; 
 float LoadVpp, ProgVpp;
 float MinVoltageLimit = 0.5;
 float MaxVoltageLimit = 4.0;
 int   iteration = 0;  
 bool result = true;    
 TIEfuseData efusedata;
 
 if ( EVt_PARAM_CHECK_ON ) { 
   if(!ParamCheck(Technology, Chain, NReadThrd, MReadThrd, LoadThrd, ProgThrd, InPin, OutPin, VddPin, VppPin, VddVoltages, VppVoltages))return(TM_PARAM_FAIL);
 }
  /* Finish Parameter checking.  Patterns can only be checked at run time */
 if (efusedata.ParamCheckPatterns(NReadThrd, MReadThrd, LoadThrd, ProgThrd) == false) {
     sprintf(EfuseRepError,"TIEfuseProg::ParamCheckPatterns Failed\n");
     ERR.ReportError(ERR_GENERIC_CRITICAL, EfuseRepError, UTL_VOID, NO_SITES, UTL_VOID);
     return (TM_PARAM_FAIL);
 }
 //Need to run all the patterns once to guarantee they are loaded into the hardware.
 if (NReadThrd != UTL_VOID) {
      result = efusedata.RunPat(NReadThrd, true);
      if (!result) {
         sprintf(EfuseRepError,"TIEfuseProg::ERROR while running the Efuse Normal Read Pattern\n");
	 ERR.ReportError(ERR_GENERIC_CRITICAL, EfuseRepError, UTL_VOID, NO_SITES, UTL_VOID);
         return (TM_FAIL);
      }
 }
 if (MReadThrd != UTL_VOID) {
      result = efusedata.RunPat(MReadThrd, true);
      if (!result) {
        sprintf(EfuseRepError,"TIEfuseProg::ERROR while running the Efuse Margin Read Pattern\n");
	 ERR.ReportError(ERR_GENERIC_CRITICAL, EfuseRepError, UTL_VOID, NO_SITES, UTL_VOID);
         return (TM_FAIL);
      }
 }

 if ( !(InPin.Valid())  || (InPin.GetNumPins() != 1) ) {
      sprintf(EfuseRepError, "TIEfuseProg::ERROR - Currently only Serial Efuse circuit is supported. \n"
                             "Please supply only one pin for InPin. \n");
      ERR.ReportError(ERR_INVALID_PARAMETER, EfuseRepError, UTL_VOID, NO_SITES, UTL_VOID);
      return (TM_PARAM_FAIL);
 }

 if ( !(OutPin.Valid())  || (OutPin.GetNumPins() != 1) ) {
      sprintf(EfuseRepError, "TIEfuseProg::ERROR - Currently only Serial Efuse circuit is supported. \n"
                             "Please supply only one pin for OutPin. \n");
      ERR.ReportError(ERR_INVALID_PARAMETER, EfuseRepError, UTL_VOID, NO_SITES, UTL_VOID);
      return (TM_PARAM_FAIL);
 }
 // Read & Save the initial voltage level for each power supply
 int num_vdd_pins = VddPin.GetNumPins();
 int num_vpp_pins = VppPin.GetNumPins();
   
 FloatM1D present_vdd_value(num_vdd_pins);
 present_vdd_value = VI.GetForceV(VddPin);
 
 FloatM1D present_vpp_value(num_vpp_pins);
 present_vpp_value = VI.GetForceV(VppPin);
   
   
 //Check for input voltage levels. If there is no input voltage levels, use the following defaults:
 if (VddVoltages.GetSize()== 0) { 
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
     NReadV    = VddVoltages[0];                                          
     MReadV    = VddVoltages[1];
     LoadVdd   = VddVoltages[2];
     ProgVdd   = VddVoltages[3];

     for (int VddIndex = 0; VddIndex < 4; VddIndex++) {
         if ((VddVoltages[VddIndex] < MinVoltageLimit) || (VddVoltages[VddIndex] > MaxVoltageLimit)) { 
            sprintf(EfuseRepError, "TIEfuseProg::ERROR - VddVoltages should be within %fV and %fV.\n"
                                   "Check the input voltages.\n", MinVoltageLimit, MaxVoltageLimit);  
            ERR.ReportError(ERR_GENERIC_CRITICAL, EfuseRepError, UTL_VOID, NO_SITES, UTL_VOID);
            return (TM_PARAM_FAIL);
         }
     }
 }         

 if (VppVoltages.GetSize()== 0) { 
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
     NReadV    = VppVoltages[0];
     MReadV    = VppVoltages[1];
     LoadVpp   = VppVoltages[2];
     ProgVpp   = VppVoltages[3];
     for (int VppIndex = 0; VppIndex < 4; VppIndex++) {
         if ((VppVoltages[VppIndex] < MinVoltageLimit) || (VppVoltages[VppIndex] > MaxVoltageLimit)) {
             sprintf(EfuseRepError, "TIEfuseProg::ERROR - VppVoltages should be within %fV and %fV. \n"
                                    "Check the input voltages.\n", MinVoltageLimit, MaxVoltageLimit);  
             ERR.ReportError(ERR_GENERIC_CRITICAL, EfuseRepError, UTL_VOID, NO_SITES, UTL_VOID);
             return (TM_PARAM_FAIL);
         }
     }   
 } 
  
 if (InString == UTL_VOID) {
     sprintf(EfuseRepError,"TIEfuseProg::ERROR - Enter the InString.");
     ERR.ReportError(ERR_INVALID_PARAMETER, EfuseRepError, UTL_VOID, NO_SITES, UTL_VOID);
     printf("  \nTIEfuseProg::ERROR - Enter the InString.");
     return (TM_PARAM_FAIL);     
 }

 if (NumBitsInChain == UTL_VOID) {
     sprintf(EfuseRepError,"TIEfuseProg::ERROR - Enter the NumBitsInChain.");
     ERR.ReportError(ERR_INVALID_PARAMETER, EfuseRepError, UTL_VOID, NO_SITES, UTL_VOID);
     printf("  \nTIEfuseProg::ERROR - Enter the NumBitsInChain.");
     return (TM_PARAM_FAIL);     
 }

 Sites EnabledSites = ActiveSites;
 SiteIter site_iter = EnabledSites.Begin(); 
 SITE site;
 for (site_iter.Begin(); !site_iter.End(); site_iter++) {   
   site = site_iter.GetValue();
   RunTime.SetActiveSites(site);
   FuseImage ZeroImage(NumBitsInChain[site]), ImageFromRead(NumBitsInChain[site]),
             ImageToWrite(NumBitsInChain[site]), ImageToWrite_golden(NumBitsInChain[site]),
             PREXParray(NumBitsInChain[site]), PRERDarray(NumBitsInChain[site]), 
             PSTXParray(NumBitsInChain[site]), PSTRDarray(NumBitsInChain[site]), 
             PSTMGarray(NumBitsInChain[site]), PSTPGarray(NumBitsInChain[site]);

   char Chainstr[5] = "";  
   if (Chain < 10) sprintf(Chainstr,"0%d",(int)Chain);
   else sprintf(Chainstr,"%d",(int)Chain);
   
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


   if (strlen(InString[site]) != NumBitsInChain[site]) {
       sprintf(EfuseRepError,"TIEfuseProg::ERROR - NumBitsInChain is not equal to the length of InString."); 
       ERR.ReportError(ERR_INVALID_PARAMETER, EfuseRepError, UTL_VOID, NO_SITES, UTL_VOID);   
       printf("  \nTIEfuseProg::ERROR - NumBitsInChain is not equal to the length of InString.");
       MF_result[site] = TM_PARAM_FAIL;
       continue;
   }

   if (strlen(InString[site]) > MAXNUMBITS) { 
       sprintf(EfuseRepError,"TIEfuseProg::ERROR - The length of InString should be equal or less than MAXNUMBITS (1024).");        
       ERR.ReportError(ERR_INVALID_PARAMETER, EfuseRepError, UTL_VOID, NO_SITES, UTL_VOID);
       printf("  \nTIEfuseProg::ERROR - The length of InString should be equal or less than MAXNUMBITS (1024).");
       MF_result[site] = TM_PARAM_FAIL;
       continue;   
   }
   
   if (NumBitsInChain[site] > MAXNUMBITS) {
       sprintf(EfuseRepError,"TIEfuseProg::ERROR - This method currently only supports up to %d bit "
	                         "efuse chain.  If you need longer chain length, this method will need to be modified.\n", MAXNUMBITS);
       ERR.ReportError(ERR_INVALID_PARAMETER, EfuseRepError, UTL_VOID, NO_SITES, UTL_VOID);
       printf("  \nTIEfuseProg::ERROR - This method currently only supports up to \n");
       printf("\t\t%d bit efuse chain.  If you need longer chain length, \n");
       printf("\t\tthis method will need to be modified.\n", MAXNUMBITS);
       MF_result[site] = TM_PARAM_FAIL;
       continue;
   }
   
   result = BuildImageFromStr(ImageToWrite, InString[site]);
   if (!result) {
       //If we couldn't build and image, then we failed.
       printf("  \nTIEfuseProg::ERROR - Failed to Build the Golden Image from Input String. \n");
       MF_result[site] = TM_FAIL;
       continue;
   }
  
   // GOLDEN IMAGE 
   ImageToWrite_golden = ImageToWrite;
   ImageToWrite_golden.PrintToHexStr(EfuseGoldenImage, NumBitsInChain[site]);

   //COMPARE GOLDEN IMAGE to ZERO IMAGE
   efusedata.CompareImages(ZeroImage, ImageToWrite_golden, zero_comp_result);
   if (!zero_comp_result) {
       printf("\nERROR: There is no information to program !!!!"); 
       MF_result[site] = TM_FAIL;
       continue;
   }

   // PRE NORMAL READ IMAGE
   if(!efusedata.SetSupply(VddPin, NReadV)) return(TM_FAIL);
   if(!efusedata.SetSupply(VppPin, NReadV)) return(TM_FAIL);
   efusedata.Wait(PSDelay);   

   if (!efusedata.ReadChain(ImageFromRead, NReadThrd, NumBitsInChain[site], OutPin, site))
     return(TM_FAIL);
   ImageFromRead.PrintToHexStr(EfuseInitialImage,NumBitsInChain[site]);

   // ReadOnly Argument = TRUE
   if(ReadOnly) {
     if (Datalog) {
       printf("\n****************************** Golden Image calculated from solution ***************");
       ImageToWrite_golden.Print();
       printf("\n*********************************** Image Read From eFuse Chain ********************");
       ImageFromRead.Print();
     }
     MF_result[site] = TM_PASS;
   }   
   else { 
    //COMPARE PRE NORMAL READ IMAGE TO ZERO IMAGE
    efusedata.CompareImages(ZeroImage, ImageFromRead, comp_result);
    if (comp_result) {
      PRENR = 20;        
      if (Datalog) {
            printf("\n\nFAIL: Some bits have already been programmed on Efuse Chain %d at PRE-NORMAL READ!!!\n",(int)Chain );
            printf("\nGolden Image in binary:");ImageToWrite_golden.Print();
            printf("Golden Image in Hex: %s\n", (const char*)EfuseGoldenImage);
            printf("\nNormal Read Image in binary:");ImageFromRead.Print();
            printf("Normal Read Image in Hex: %s\n", (const char*)EfuseInitialImage);
            printf("\n**************************  Proceed to PRE-MARGIN READ  *************************** \n");
      }
    }  
    else {
      if (Datalog) {
            printf("\n\n*********** No eFuse has been programmed on Efuse Chain %d at PRE-NORMAL READ !!!\n",(int)Chain );
            printf("\nGolden Image in binary:");ImageToWrite_golden.Print();
            printf("Golden Image in Hex: %s\n", (const char*)EfuseGoldenImage);
            printf("\nNormal Read Image in binary:");ImageFromRead.Print();
            printf("Normal Read Image in Hex: %s\n", (const char*)EfuseInitialImage);
            printf("\n**************************  Proceed to PRE-MARGIN READ  *************************** \n");
      }    
    }
       
    // PRE-MARGIN READ IMAGE & COMPARE TO ZERO IMAGE 
    if(!efusedata.SetSupply(VddPin, MReadV)) return(TM_FAIL);
    if(!efusedata.SetSupply(VppPin, MReadV)) return(TM_FAIL);
    efusedata.Wait(PSDelay);   

    if (!efusedata.ReadChain(ImageFromRead, MReadThrd, NumBitsInChain[site], OutPin, site))
       return(TM_FAIL);
    efusedata.CompareImages(ZeroImage, ImageFromRead, comp_result);
    ImageFromRead.PrintToHexStr(EfuseInitialImage, NumBitsInChain[site]);
    PREXParray = ImageToWrite_golden;
    PRERDarray = ImageFromRead;
    NumOfFuseToBlow = ImageToWrite_golden.NumberOfFuse();
    NumOfFusesBlown[iteration] = ImageFromRead.NumberOfFuse();

    if (Datalog) {
      printf("\nGolden Image in binary:");ImageToWrite_golden.Print();
      printf("Golden Image in Hex: %s\n", (const char*)EfuseGoldenImage);
      printf("Num of eFuses in the Golden Image: %d\n", NumOfFuseToBlow);
      printf("\nMargin Read Image in binary:");ImageFromRead.Print();
      printf("Margin Read Image in Hex: %s\n", (const char*)EfuseInitialImage);
      printf("Num of eFuses in the Read Image: %d\n", NumOfFusesBlown[iteration]);
    }

    if (comp_result) {  
      PREMR = 21; 
      if (Datalog) printf("\n\nWarning: Some bits have already been programmed on Efuse Chain %d at PRE-MARGIN READ !!! \n", (int)Chain );
    } 
    else {   
      if (Datalog) printf("\n*********** No eFuse has been programmed on Efuse Chain %d at PRE-MARGIN READ !!! \n",(int)Chain );
    }

    if ((PRENR == 20) && (PREMR ==  0)) {EFUSE = 20;} 
    if ((PRENR ==  0) && (PREMR == 21)) {EFUSE = 21;} 
    if ((PRENR == 20) && (PREMR == 21)) {EFUSE = 22;} 

    if (((EFUSE == 20) || (EFUSE == 21) || (EFUSE == 22)) && (ReProg == false)) { 

        if (Datalog) printf("\n\n*************************** FAILED EFUSE PRE-READ !!! ***************************\n" );
        TWPDLDevParm(NumBitsInChain[site], Chainstr, iteration, 
                     NumOfFuseToBlow, NumOfFusesBlown[iteration], 
                     Datalog, TWDatalog, EFUSE, PREXParray, 
                     PRERDarray, PSTXParray, PSTRDarray, PSTMGarray, site);
        MF_result[site] = TM_FAIL;
        continue;

    }   
    else {  
      if (Datalog) printf("\n\n*********************     Proceed to PROGRAM Efuse Chain %d    *********************\n", (int)Chain ); 

        iteration = 1;
            
        while (iteration <= MAXATTEMPTS) {

                /*UpdateWriteImage now returns an int.  -1=error, 0=success, >1 = number of alreadyblownbits - SivaP 01/22/03*/
                int returnval = efusedata.UpdateWriteImage( ImageToWrite_golden, ImageFromRead, ImageToWrite);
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
                    MF_result[site] = TM_FAIL;
                    break;
                }		

                if (!efusedata.UpdateVectors( ImageToWrite, LoadThrd, InPin)) return(TM_FAIL);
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
                if(!efusedata.SetSupply(VddPin, LoadVdd)) return(TM_FAIL);
                if(!efusedata.SetSupply(VppPin, LoadVpp)) return(TM_FAIL);
                efusedata.Wait(PSDelay);  

                result = efusedata.RunPat(LoadThrd);
                if (!result) {
                    sprintf(EfuseRepError,"TIEfuseProg::ERROR - Running the Efuse Load Pattern\n");
		    ERR.ReportError(ERR_GENERIC_CRITICAL, EfuseRepError, UTL_VOID, NO_SITES, UTL_VOID);
                    MF_result[site] = TM_FAIL;
                    break;
                }

                //Before Program Efuse cell, need to set the VPP to program voltage 
                if(!efusedata.SetSupply(VddPin, ProgVdd)) return(TM_FAIL);
                if(!efusedata.SetSupply(VppPin, ProgVpp)) return(TM_FAIL);
                efusedata.Wait(PSDelay);   
          
	        result = efusedata.RunPat(ProgThrd);
                if (!result) {
                    sprintf(EfuseRepError,"TIEfuseProg::ERROR - Running the Efuse Program Pattern\n");
		    ERR.ReportError(ERR_GENERIC_CRITICAL, EfuseRepError, UTL_VOID, NO_SITES, UTL_VOID);
                    MF_result[site] = TM_FAIL;
                    break;
                }

                //Before Read the Repair Chain, need to set the VDD and VPP to Margin Read Voltage
	        if(!efusedata.SetSupply(VddPin, MReadV)) return(TM_FAIL);
	        if(!efusedata.SetSupply(VppPin, MReadV)) return(TM_FAIL);
                efusedata.Wait(PSDelay);   


                result = efusedata.ReadChain(ImageFromRead, MReadThrd, NumBitsInChain[site], OutPin, site);
                if (!result) {
                    sprintf(EfuseRepError,"TIEfuseProg::ERROR - Reading value out of chain\n");
		    ERR.ReportError(ERR_GENERIC_CRITICAL, EfuseRepError, UTL_VOID, NO_SITES, UTL_VOID);
                    MF_result[site] = TM_FAIL;
                    break;
                }

if (SIMULATION) { 
   int sim[5] = {1,0,1,0,0};
   if (site == 1) ImageFromRead.Write(sim, 5);
}
                efusedata.CompareImages(ImageToWrite_golden, ImageFromRead, comp_result);
                NumOfFuseToBlow = ImageToWrite_golden.NumberOfFuse();
                NumOfFusesBlown[iteration] = ImageFromRead.NumberOfFuse();
                PSTXParray = ImageToWrite_golden;
                PSTPGarray = ImageFromRead; 
  
                if (TWDatalog) {
         
                    StringS PSTPG;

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

                    if (Datalog) printf("EFUSE%sPSTPG%s: %s\n",Chainstr, numattempt, (const char*)PSTPG); 
                    TWPDLDataLogText(PSTPGVar, PSTPG, TWMinimumData);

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
                    MF_result[site] = TM_FAIL;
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
    }
        

    // POST MARGIN READ & COMPARE TO GOLDEN IMAGE
    if(!efusedata.SetSupply(VddPin, MReadV)) return (TM_FAIL);
    if(!efusedata.SetSupply(VppPin, MReadV)) return (TM_FAIL);
    efusedata.Wait(PSDelay);   

    if (!efusedata.ReadChain(ImageFromRead, MReadThrd, NumBitsInChain[site], OutPin, site))
       return(TM_FAIL); 

if (SIMULATION) {
   int sim[5] = {1,1,1,1,0};
   if (site == 1) ImageFromRead.Write(sim, 5);
}

    ImageFromRead.PrintToHexStr(EfuseImage, NumBitsInChain[site]);

    if (Datalog) {
        printf("\n\n***********************  Proceed to POST-MARGIN READ  ***********************\n\n");
        printf("Golden Image in binary:");ImageToWrite_golden.Print();
        printf("Golden Image in Hex: %s\n",(const char*)EfuseGoldenImage);
        printf("\nPost-Margin Read Image in binary:");ImageFromRead.Print();
        printf("Post-Margin Read Image in Hex: %s\n",(const char*)EfuseImage);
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
    if(!efusedata.SetSupply(VddPin, NReadV)) return (TM_FAIL);
    if(!efusedata.SetSupply(VppPin, NReadV)) return (TM_FAIL);
    efusedata.Wait(PSDelay);   

    if (!efusedata.ReadChain(ImageFromRead, NReadThrd, NumBitsInChain[site], OutPin, site))
       return(TM_FAIL); 

if (SIMULATION) {
   int sim[5] = {1,1,1,1,0};
   if (site == 1) ImageFromRead.Write(sim, 5);
}

    ImageFromRead.PrintToHexStr(EfuseImage, NumBitsInChain[site]);

    if (Datalog) {
      printf("\n\n***********************  Proceed to POST-NORMAL READ ***********************\n\n");
      printf("Golden Image in binary:");ImageToWrite_golden.Print();
      printf("Golden Image in Hex: %s\n",(const char*)EfuseGoldenImage);
      printf("\nPost-Normal Read in binary:");ImageFromRead.Print();
      printf("Post-Normal Read in Hex: %s\n",(const char*)EfuseImage);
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
      MF_result[site] = TM_FAIL;
    } 
    else {
      if (Datalog) printf("\n*********** PASS: Passed POST-NORMAL READ !!! ****************\n\n");
      if ((PSTNR ==  0) && (PSTMR == 31)) {
          EFUSE = 31;
          TWPDLDevParm(NumBitsInChain[site], Chainstr, (iteration-1), NumOfFuseToBlow, 
                       NumOfFusesBlown[iteration-1], Datalog, TWDatalog, EFUSE, 
                       PREXParray, PRERDarray, PSTXParray, PSTRDarray, PSTMGarray, site);
          if (Datalog) printf("\n\n********************** FAIL EFUSE POST-READ !!! **********************\n\n" );
          MF_result[site] = TM_FAIL;
      } 
      else {
          TWPDLDevParm(NumBitsInChain[site], Chainstr, (iteration-1), NumOfFuseToBlow, 
                       NumOfFusesBlown[iteration-1], Datalog, TWDatalog, EFUSE, 
                       PREXParray, PRERDarray, PSTXParray, PSTRDarray, PSTMGarray, site);
                       
          if (Datalog) {
              printf("\n\n********************** PASS EFUSE POST-READ !!! **********************" );
              printf("\n\n***** PASS: Efuse Chain %d is successfully programmed at %d iterations !!! *****\n\n",(int)Chain,(iteration-1));
          }
          MF_result[site] = TM_PASS;
      } // end else   
    } // end else   
   }// end if (ReadOnly)   
 }//Site iterator
 
 // restore the initial voltage level for each power supply  
 VI.ForceV(VddPin, present_vdd_value);
   
 // restore the initial voltage level for each power supply
 VI.ForceV(VppPin, present_vpp_value);
   
 //----- Successful completion:
 RunTime.SetActiveSites(EnabledSites); 

 return(MF_result); 

}

//-----------------------TIEfuseData Functions----------------------------------------
TIEfuseData::TIEfuseData ()  { }

//Destructor
TIEfuseData::~TIEfuseData () { }


bool TIEfuseData::Wait(float delay_value) {
    if (delay_value > 1e-6)  // 1uS or less is less than overhead.
        TIME.Wait(delay_value);

    // dummy read to force a wait for time delay on the TPA server
    //float time_delay_value = read_float(TTDLY, "YYY", __FILE__, __LINE__);

    return(true);
}


bool TIEfuseData::SetSupply(PinML Pin, float value) {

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
     printf("SetSupply: ERROR - Need to supply a power pin for 'VddPin' and 'VppPin' arguments\n"); 
     return(false);
   }   
   return true;
   
}



bool TIEfuseData::RunPat(EfuseThreads Pattern_index, bool Override_fails) {
//----- Check that A pattern sequence is specified 
  TMResultM  EVt_test_result = TM_PASS;
  PatternSetup pattern_setup = RunTime.GetActivePatternSetup();

  if (pattern_setup == UTL_VOID) {
      sprintf(EfuseRepError,"PatternSeq entry object is not specified.\n\tYou need to put a valid Pattern Sequence in the entry object");
      ERR.ReportError(ERR_GENERIC_CRITICAL, EfuseRepError, UTL_VOID, NO_SITES, UTL_VOID);
      return(false);
  }
  //----- Check pattern indexes:
  if (!pattern_setup.GetPatternBurst(Pattern_index).Valid()) {
      sprintf(EfuseRepError,"This pattern index is not specified.\n");
      ERR.ReportError(ERR_GENERIC_CRITICAL, EfuseRepError, UTL_VOID, NO_SITES, UTL_VOID);
      return(false);
  }
  if (!Override_fails) {
      EVt_test_result = DIGITAL.TestPattern (pattern_setup.GetPatternBurst(Pattern_index).GetName());

  } else {
  	  DIGITAL.ExecutePattern(pattern_setup.GetPatternBurst(Pattern_index).GetName()); 
  }
  return(EVt_test_result == TM_PASS ? true : false);
}

void TIEfuseData::split4vecs(int *vec, int &tmpint) {
	for (int ii = 0; ii < 4; ii++) vec[ii] = (tmpint >> ((3-ii)*8)) & 0x000000ff;
}
void TIEfuseData::join4vecs(int *vec, int &tmpint) {
	tmpint = 0;
	for (int ii = 0; ii < 4; ii++) tmpint |= (vec[ii] &0x000000ff) << ((3-ii)*8);
}
void TIEfuseData::split8vecs(int *vec, int &tmpint) {
	for (int ii = 0; ii < 8; ii++) vec[ii] = (tmpint >> (ii*4)) & 0x0000000f;
}
void TIEfuseData::join8vecs(int *vec, int &tmpint) {
	tmpint = 0;
	for (int ii = 0; ii < 8; ii++) tmpint |= (vec[ii] &0x0000000f) << (ii*4);
}



void TIEfuseData::CompareImages(FuseImage &Image_golden, FuseImage &Image, int &result) 
{
   result = 0; // return match unless we find a bit that doesn't

   for (int bit = 0; bit < Image.GetSize(); bit++) { 
     if ((!(Image_golden[bit] & 0x00000001)) && (Image[bit] &  0x00000001)) 
	    result = 1;
     if ((Image_golden[bit] & 0x00000001) && (!(Image[bit] &  0x00000001))) 
	    result = 1;
   }
}
 
 
 
int TIEfuseData::UpdateWriteImage(FuseImage &Image_golden, FuseImage &Image_read, FuseImage &Image_write) 
{

  /* Return a 0 if successful, return a -1 if error. */
  /* Otherwise return number of bits that should be low, but are already blown */

  if (Image_golden.GetSize() != Image_read.GetSize() || Image_read.GetSize() != Image_write.GetSize()) {
    sprintf(EfuseRepError, "UpdateWriteImage::ERROR - Not all your fuse images are the same size.\n");
    ERR.ReportError(ERR_GENERIC_CRITICAL, EfuseRepError, UTL_VOID, NO_SITES, UTL_VOID);          
    return -1;
  }

  Image_write.Clear(); //Set to all zeroes
 
  int size = Image_golden.GetSize();
  int alreadyblownbit = 0;
  for (int ii= 0; ii < size; ii++) {
    if (!(Image_read[ii] & 0x00000001) && (Image_golden[ii] & 0x00000001)) 
      Image_write[ii] = 0x00000001; 
    if ((Image_read[ii] & 0x00000001) && !(Image_golden[ii] & 0x00000001))
      alreadyblownbit++; //Don't set Image_write, and continue
  }
  return alreadyblownbit;
}


bool  TIEfuseData::ReadChain(FuseImage &Image, EfuseThreads ReadThread, int NumBitsInChain, PinML OutPin, SITE site) {

  //Check Args 
  PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
  if ((&Image == NULL) || (ReadThread < 0) || (ReadThread > pattern_setup.GetNumberOfPatternBurst())) 
    return false;

  int numexecs = 1;

  int startcycle;  // SPR 127639 
  
  DigitalPackedFailsStruct MyData = DIGITAL.CaptureAllCycles( OutPin, pattern_setup.GetPatternBurst(ReadThread).GetName(), numexecs, DIGITAL_PACK_BY_PINS, startcycle, NumBitsInChain );  
  UnsignedM len = MyData.CycleCount;
  UnsignedM1D data = MyData.Data; 
  if (len[site] == 0)  {
     ERR.ReportError(ERR_GENERIC_CRITICAL, "ReadChain:: Call to capture_all_cycles etic failed.\n", UTL_VOID, site, UTL_VOID);
     return(false);
  }

  Image.Set(0); // Sets all words of Image to zero
  
  //Copy the data into Image
  int numwords = (NumBitsInChain+31)/32;
  for (int pin = 0; pin < OutPin.GetNumPins(); pin++) {
    for (int bit = 0; bit < NumBitsInChain; bit++) {
      unsigned int mask = 0x80000000 >> (bit & 0x1f);
      if (data[site][((pin*numwords)+(bit>>5))] & mask)
        Image[(pin*NumBitsInChain)+bit] = 1; //If first cycle in pattern is MSB of Image
        //Image[(pin*NumBitsInChain)+(NumBitsInChain-1-bit)] = 1; //If first cycle in pattern is LSB of Image
    }
  }

  return true;
} // TIEfuseData::ReadChain

   

bool  TIEfuseData::UpdateVectors(FuseImage &Image, EfuseThreads ThreadToUpdate, PinML InPin) {

  //Check Args 
  PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
  if ((&Image == NULL) || (ThreadToUpdate < 0) || (ThreadToUpdate > pattern_setup.GetNumberOfPatternBurst())) 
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
        sprintf(EfuseRepError, "UpdateVectors::ERROR - ModifyVectors modified %d bits "
                                "in pattern %s. This should be equal to length of data input %d.\n"
                                "Data input was %s\n", (int)BitsUpdated[site], (const char*)Pat.GetName(),
                                strlen(StringData), (const char*)StringData); 
        ERR.ReportError(ERR_GENERIC_CRITICAL, EfuseRepError, UTL_VOID, NO_SITES, UTL_VOID);
        return false;

       }
    }
   }
cac */
   return false; //cac changed to false
}

bool TIEfuseData::ParamCheckPatterns(EfuseThreads NReadThrd, EfuseThreads MReadThrd, EfuseThreads LoadThrd, EfuseThreads ProgThrd) {
    //Get the Current Pattern Sequence Object and check that all patterns exist.

    PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
    if (pattern_setup == UTL_VOID) {
	   sprintf(EfuseRepError,"TIEfuseData::ERROR - Couldn't find a Default pattern sequence object\n");
	   ERR.ReportError(ERR_GENERIC_CRITICAL, EfuseRepError, UTL_VOID, NO_SITES, UTL_VOID);
	   return (false);
    }    
 
    //Check NReadThrd
    PatternBurst thread = pattern_setup.GetPatternBurst(NReadThrd);
    if (thread == UTL_VOID) {
	   sprintf(EfuseRepError,"TIEfuseData::ERROR - Couldn't find the thread that you specified for normal read\n");
	   ERR.ReportError(ERR_GENERIC_CRITICAL, EfuseRepError, UTL_VOID, NO_SITES, UTL_VOID);
	   return (false);
    }

    //Check MReadThrd
    thread = pattern_setup.GetPatternBurst(MReadThrd);
    if (thread == UTL_VOID) {
	   sprintf(EfuseRepError,"TIEfuseData::ERROR - Couldn't find the thread that you specified for margin read\n");
	   ERR.ReportError(ERR_GENERIC_CRITICAL, EfuseRepError, UTL_VOID, NO_SITES, UTL_VOID);
	   return (false);
    }
		
    //Check LoadThrd
    thread = pattern_setup.GetPatternBurst(LoadThrd);
    if (thread == UTL_VOID) {
	   sprintf(EfuseRepError,"TIEfuseData::ERROR - Couldn't find the thread that you specified for load\n");
	   ERR.ReportError(ERR_GENERIC_CRITICAL, EfuseRepError, UTL_VOID, NO_SITES, UTL_VOID);
	   return (false);
    }
	
    //Check ProgThrd
    thread = pattern_setup.GetPatternBurst(ProgThrd);
    if (thread == UTL_VOID) {
	   sprintf(EfuseRepError,"TIEfuseData::ERROR - Couldn't find the thread that you specified for program\n");
	   ERR.ReportError(ERR_GENERIC_CRITICAL, EfuseRepError, UTL_VOID, NO_SITES, UTL_VOID);
	   return (false);
    }
    return(true);
}

          
//-----------------------FuseImage Functions----------------------------------------

//constructor 
FuseImage::FuseImage ()
{
    //minimum size is one, so Word is never NULL
    int size = 1;
    Size = size;
    Word = new int[size];
    for(int ii=0; ii<Size; ++ii) Word[ii] = 0;
}

FuseImage::FuseImage (int size)
{
    //minimum size is one, so Word is never NULL
    if (size <= 0) size = 1;
    Size = size;
    Word = new int[size];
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
int& FuseImage::operator [] (int index)
{
   //Return safe values if a out-of-bounds index is requested.
   int safeindex = index;
   if (index > Size) {
      safeindex = Size;
   } else if (index < 0) {
      safeindex = 0;
   } 
   return  Word[safeindex];
}

//Resize is Destructive.  Will clear all existing data
void FuseImage::Resize(int newsize) 
{
   if (Size != newsize) {
     if (Word != NULL) {
	    delete [] Word;
	    Word = NULL;
     }
     Size = newsize;
     Word = new int[Size];
     for(int ii=0; ii<Size; ++ii) Word[ii] = 0; 
   }
}    

int FuseImage::GetSize()
{
   return Size;
}

int FuseImage::NumberOfFuse() 
{
  int NumberOfFusesProgramed =0;
  for (int ii=0; ii<Size; ii++) {
    if(Word[ii] & 0x00000001) {
      NumberOfFusesProgramed++;
    } 
  } 
  return NumberOfFusesProgramed;
}

void FuseImage::Write(int *intarray, int numwords) 
{
   int wordstocopy = (numwords<Size) ? numwords : Size;
   for (int ii=0; ii<wordstocopy; ii++)
     Word[ii]=intarray[ii];
}
void FuseImage::Read(int *intarray, int numwords) 
{
   int wordstocopy = (numwords<Size) ? numwords : Size;
   for (int ii=0; ii<wordstocopy; ii++)
     intarray[ii]=Word[ii];
}
void FuseImage::Set(int intval) 
{
   for (int ii=0; ii<Size; ii++)
     Word[ii]=intval;
}

void FuseImage::PrintToImageStr(StringS& str) {
    StringS buff;
    for (int ii=0; ii<Size; ++ii) {
        buff = (Word[ii] & 0x1) ? "H" : "L";
	str += buff;        
    }
}

void FuseImage::Print() {
     
   int numbits = ((Size+63)/64)*64; //Round up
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

void FuseImage::PrintToHexStr(StringS& str, int strlngth) {
  int tmpword = 0;
  StringS buff;
  if (strlngth > 0) {
    int numbits = ((Size+63)/64)*64; //Round up
    str = "";
    for (int ii=0;ii<numbits;tmpword=0) {
      for (int jj=0;jj<32;jj++,ii++) { 
	    if ((numbits-ii) <= Size) {
            tmpword |= (Word[Size-(numbits-ii)] & 0x00000001) << (31-jj);
        }
      }
      IO.Print(buff, "%x-", (IntS)tmpword);
      str += buff; 
    }
    //Remove the trailing '-' and add a '\n'
    int pos = str.Find("-", 0);
    if(pos >= 0) str.Erase(pos,(str.Length() - pos));
  }
}

void FuseImage::PrintToStr(StringS& str, int strsize) {
  int ii = 0;
  StringS buff;
  
  for (ii=0; ((ii<Size) && (ii<strsize)); ii++) {
    buff = (Word[ii] & 0x1) ? "1" : "0";
    str += buff;
  }
}

void FuseImage::Clear() 
{
  for (int ii=0;ii<Size;ii++) Word[ii]=0;
}

void FuseImage::Swizzle(int NumBits) {

  if (!NumBits) return;

  int *other = new int[Size];
  int index, ii;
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
  int *other = new int[Size];
  int ii;
  for (ii=0;ii<Size;ii++) {
    other[Size-1-ii] = Word[ii];
  }
  for (ii=0;ii<Size;ii++) {
    Word[ii] = other[ii];
  }
  delete[] other;
}



//-------------------End Local Functions----------------------------------------





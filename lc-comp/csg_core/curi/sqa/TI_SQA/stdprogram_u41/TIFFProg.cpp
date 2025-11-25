/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name: TIFFProg.cpp                      ***/
/***                    Description: TIFFProg source file            ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/
#include "TIFuseFarmSupport.h"
#include "TWPDL.h"
#include "TWPDLexterns.h"

#define EVt_PARAM_CHECK_ON true
#define LoadFuseScanChain false
#define DEBUGPRINT 0

// static means the values of these are valid in this file only and not shared
// with other methods like TIFFReadDieID. Even if these are declared global 
// and static there.

static int FFRunTimeParamChk = 1;
static int InitialExecution = 1;

extern StringM FuseFarmGoldenString;
extern IntM FuseFarmGoldenStartRow;

char FFErrStr[BIGBUFSIZE] = "";

// CLASS DECLARATION ***********************************************************

//----- Many of the parameters to this methods will be passed in as arrays. ------//
//----- Arrays can have different meanings based on technology.  Enums help ------//
//----- sort things out.  					                                ------//

void dec2bin(long decimal, char *binary)
{
  int  k = 0, n = 0;
  int  neg_flag = 0;
  int  remain;
  char temp[80];
  // take care of negative input
  if (decimal < 0) {      
    decimal = -decimal;
    neg_flag = 1;
  } 
  do  {
    remain    = decimal % 2;
    decimal   = decimal / 2;   // whittle down decimal 
    temp[k++] = remain + 0x30; // makes characters 0 or 1 
  } while (decimal > 0);
  if (neg_flag)
    temp[k++] = '-';           // add back - sign
  else
    temp[k++] = ' ';           // or space
  while (k >= 0) {
     binary[n++] = temp[--k];  // reverse spelling
  }
  binary[n-1] = 0;             // end with NULL
}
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

enum FFThreads {
        InitCheck = 0,
        CheckROM_Mg0,
        RunAutoLoad,
        Program_Mg1A,
        Read_Mg0,
        Read_Mg1A,
        num_threads
};
enum FFVddVoltages {
        InitChkVdd = 0,
        RunAutoLoadVdd,
        ProgVdd,
        MReadVdd,
        num_vdd_voltages
};
enum FFVppVoltages {
        InitChkVpp = 0,
        RunAutoLoadVpp,
        ProgVpp,
        MReadVpp,
        num_vpp_voltages
};

enum TWData { FFDevID = 0,
		 FFImage = 1
}; // enum TWPDLData

 //Actual voltage array to be used.  Will be filled with defaults + user inputs
static FloatS FFVddArray[num_vdd_voltages];
static FloatS FFVppArray[num_vpp_voltages];

//Defaults for the technologies per Voltage programming spec 1.8 & TSMC spec 
static FloatS defvdd_C027_R1p21[num_vdd_voltages] = { 1.8, 1.8, 1.8, 1.8 };   // C027.0 GS50 spec
static FloatS defvdd_C027_R1p33[num_vdd_voltages] = { 1.9, 1.9, 1.9, 1.9 };   // C027.A SR50 spec
static FloatS defvdd_C021_M[num_vdd_voltages]     = { 1.7, 1.7, 1.7, 1.7 };   // C021.M GS60 spec
static FloatS defvdd_C021_A[num_vdd_voltages]     = { 1.1, 1.1, 1.1, 1.1 };   // C021.A SR60 spec
static FloatS defvdd_C014_M[num_vdd_voltages]     = { 1.1, 1.1, 1.1, 1.1 };   // C014.M GS70 spec
static FloatS defvdd_C014_P[num_vdd_voltages]     = { 0.8, 0.8, 0.8, 0.8 };   // C014.P SR70 spec

static FloatS defvpp_C027_R1p21[num_vpp_voltages] = { 1.8, 1.8, 2.8, 1.8 };   // C027.0 GS50 spec
static FloatS defvpp_C027_R1p33[num_vpp_voltages] = { 1.9, 1.9, 1.9, 1.9 };   // C027.A SR50 spec
static FloatS defvpp_C021_M[num_vpp_voltages]     = { 1.7, 1.7, 1.9, 1.7 };   // C021.M GS60 spec
static FloatS defvpp_C021_A[num_vpp_voltages]     = { 1.1, 1.1, 2.0, 1.1 };   // C021.A SR60 spec
static FloatS defvpp_C014_M[num_vpp_voltages]     = { 1.1, 1.1, 1.7, 1.1 };   // C014.M GS70 spec
static FloatS defvpp_C014_P[num_vpp_voltages]     = { 0.8, 0.8, 1.8, 0.8 };   // C014.P SR70 spec


static int ResolveVoltages(FloatS1D vddvoltages, FloatS1D vppvoltages, int technology) {

  int  argvddindex = 0;
  int  argvppindex = 0;
  int  ii;

  //If not null, then reset them
  for (ii = 0; ii < num_vdd_voltages; ii++) 
    FFVddArray[ii] = 0.0;
  for (ii = 0; ii < num_vpp_voltages; ii++) 
    FFVppArray[ii] = 0.0;

  //Get the values passed in, if any...  Asume user knows the order...
  if (vddvoltages != UTL_VOID && vppvoltages != UTL_VOID) {
    argvddindex = vddvoltages.GetSize();    
    argvppindex = vppvoltages.GetSize();    
  }

  if (argvddindex != num_vdd_voltages) {
    argvddindex = 0;
  }
  if (argvppindex != num_vpp_voltages) {
    argvppindex = 0;
  }

  for (ii = 0; ii < num_vdd_voltages ; ii++) {
    if (ii < argvddindex && vddvoltages[ii] > 0.0 ) //If user passed us a valid value
      FFVddArray[ii] = vddvoltages[ii];
    else { //If user defaulted this value
      switch (technology) {
              case  0 : FFVddArray[ii] = defvdd_C027_R1p21[ii]; break;
              case  1 : FFVddArray[ii] = defvdd_C027_R1p33[ii]; break;
              case  2 : 
              case  3 :  
              case  4 :  
              case  5 : FFVddArray[ii] = defvdd_C021_A[ii]; break; 
              case  6 : FFVddArray[ii] = defvdd_C021_M[ii]; break;
              case  7 : FFVddArray[ii] = defvdd_C014_M[ii]; break;
              case  8 : FFVddArray[ii] = defvdd_C014_P[ii]; break;
      } // end switch 
    }
    //Check 'em
    if ( FFVddArray[ii] == 0.0) return -1;
  }
  for (ii = 0; ii < num_vpp_voltages ; ii++) {
    if ( ii < argvppindex && vppvoltages[ii] > 0.0 ) //If user passed us a valid value
      FFVppArray[ii] = vppvoltages[ii];
    else { //If user defaulted this value
      switch (technology) {
              case  0 : FFVppArray[ii] = defvpp_C027_R1p21[ii]; break;
              case  1 : FFVppArray[ii] = defvpp_C027_R1p33[ii]; break;
              case  2 : 
              case  3 :  
              case  4 :  
              case  5 : FFVppArray[ii] = defvpp_C021_A[ii]; break; 
              case  6 : FFVppArray[ii] = defvpp_C021_M[ii]; break;
              case  7 : FFVppArray[ii] = defvpp_C014_M[ii]; break;
              case  8 : FFVppArray[ii] = defvpp_C014_P[ii]; break;
      } // end switch 
    }
    //Check 'em
    if ( FFVppArray[ii] == 0.0) return -1;
  }
  return 0;

}      

bool TWPDLDieID (StringS &ReturnString, bool DevSuccess, int NFUSE,
                      bool Datalog, int Technology, SITE &site) {

 StringS DEVSUCCESS("");
 StringS DEVDESREV("");
 StringS DEVMEMREPAIR("");
 StringS DEVTESTCODE("");
 StringS DEVREG = "0b";
 int GFUSE = 0;
 char buf[BUFSIZE] = "";
 
 // DieID Definition per C027 DieID Definition Rev. 1.21 (Technology = 0)
 int DESREVEnd     =  63;  int DESREVStart   =  60;
 int TSTCODEEnd    =  64;  int TSTCODEStart  =  64;
 int MEMRPEnd      =  65;  int MEMRPStart    =  65;

 // DieID Definition per C027 DieID Definition Rev. 1.33 (Technology = 1)
 if (Technology == 1) {
     DESREVEnd     =  64;  DESREVStart   =  60;
     TSTCODEEnd    =  -1;  TSTCODEStart  =  -1;
 }
 if ((Technology >= 2) && (Technology <= 8)) { // C021 & C014
     DESREVEnd     = 100;  DESREVStart   =  96;
     TSTCODEEnd    =  -1;  TSTCODEStart  =  -1;
     MEMRPEnd      = 101;  MEMRPStart    = 101;
 }

 if (strlen(ReturnString) < MAXNUMBITS) {
     printf("\n\nThere is only %d bits in this array. "
            "In order to send DieID data to Testware, array needs %d bits.\n", strlen(ReturnString), MAXNUMBITS);
     return false;
 }    
      
 // Convert 128-bit string into integer array
 int   bitcntr = 0;
 int d[MAXNUMBITS];
 for (bitcntr = (MAXNUMBITS-1); bitcntr > -1; bitcntr--) {
     d[bitcntr] = (ReturnString[bitcntr] == '0') ? 0  : 1;
     if (d[bitcntr] == 1) GFUSE++;
     if (DEBUGPRINT) printf("dbit%d = %d\n",bitcntr,d[bitcntr]);
 }   

 //***********************   Get DEVREG   *************************//
 DEVREG += ReturnString;  
 
 //********************    Get DEVSUCCESS *************************//
 IO.Print(DEVSUCCESS, "%d", (IntS)DevSuccess);
 
 if (DevSuccess) {

   //*********************** Get Revision Code **********************//
   unsigned int intdesrev = 0;
 
   for (int revcode_cntr = DESREVEnd; revcode_cntr >= DESREVStart; revcode_cntr--) {
     intdesrev = intdesrev*2 + d[revcode_cntr];
   }
   sprintf(buf, "%c", ((intdesrev != 0) ? (intdesrev+64) : 'Z'));
   DEVDESREV = buf;      
   //*********************** Get Mem Repair Code ********************//
   unsigned int intmemrp = 0;
 
   for (int rambit_cntr = MEMRPEnd; rambit_cntr >= MEMRPStart; rambit_cntr--) {
     intmemrp = intmemrp*2 + d[rambit_cntr];
   }  
   IO.Print(DEVMEMREPAIR, "%d", (IntS)intmemrp);

   //************** Get Test Code / Memory Fail *********************//
   if (Technology == 0) {     

     unsigned int inttstcode = 0;
     for (int tbit_cntr = TSTCODEEnd; tbit_cntr >= TSTCODEStart; tbit_cntr--) {
         inttstcode = inttstcode*2 + d[tbit_cntr];
     }
     IO.Print(DEVTESTCODE, "%d", (IntS)inttstcode);

   }

 } // end if (DevSuccess)
 
 // Print to Dataviewer
 if (Datalog) {
     printf("\n\n");
     printf("NFUSE00:         %d\n",NFUSE);
     printf("GFUSE00:         %d\n",GFUSE); 
   if (DevSuccess) {
     printf("DEVDESREV:       %s\n",(const char*)DEVDESREV);
     printf("DEVMEMREPAIR:    %s\n",(const char*)DEVMEMREPAIR);
     if (Technology == 0) 
       printf("DEVTESTCODE:     %s\n",(const char*)DEVTESTCODE);
   }
     printf("DEVSUCCESS:      %s\n",(const char*)DEVSUCCESS);
     printf("DEVREG:          %s\n",(const char*)DEVREG);
 }
 
 Sites present_sites = ActiveSites;
 SiteIter site_iter = ActiveSites.Begin();
 for (site_iter.Begin(); !site_iter.End(); site_iter++) {
     SITE EVs_site = site_iter.GetValue();
     RunTime.SetActiveSites(EVs_site);
     TWPDLDataLogVariable("NFUSE00", NFUSE, TWMinimumData);
     TWPDLDataLogVariable("GFUSE00", GFUSE, TWMinimumData);
     TWPDLDataLogText("DEVSUCCESS", (const char *)DEVSUCCESS, TWMinimumData);
     TWPDLDataLogText("DEVREG", (const char *)DEVREG, TWMinimumData);
     if (DevSuccess) {
       TWPDLDataLogText("DEVDESREV", (const char *)DEVDESREV, TWMinimumData);
       TWPDLDataLogText("DEVMEMREPAIR", (const char *)DEVMEMREPAIR, TWMinimumData);
       if (Technology == 0)
         TWPDLDataLogText("DEVTESTCODE", (const char *)DEVTESTCODE, TWMinimumData);     	 
     }     
 }

 RunTime.SetActiveSites(present_sites);    

 return true;
 
}  // end TWPDLDieID    

bool TWPDLFFRow (FuseFarmRowImage RowImageToWrite, FuseFarmRowImage RowImageFromRead, 
                    bool WPSet, bool RPSet, int RepairSet,
                    int RowNum, int BlkNum, int CtlrNum, int AFUSE, int RFUSE, 
                    int NRRFUSE, bool Redun, bool RPProgrammed, int PreRPPgmGFUSE, 
                    int Technology, bool Datalog, SITE &site) {
  

  char CtlrNumStr[3] = "";
  char BlkNumStr[3] = "";
  char RowNumStr[3] = "";
  char NFUSEvar[64] = "";
  char GFUSEvar[64] = "";
  char AFUSEvar[64] = "";
  char RFUSEvar[64] = "";
  char STRFUSEvar[64] = "";
  char NRRFUSEvar[64] = "";
  char FROMRowData[150]  = "";
  char FROMRowDataAct[64]  = "";
  char FROMRowDataExp[64]  = "";
  char zeroimage[64]  = "";
  int comp_result = 0;
  int NFUSE = 0;
  int GFUSE = 0;
  StringS ParityBits("");
   
  FuseFarmRowImage ZeroImage; 
  ZeroImage.Set(0);  
  NFUSE = RowImageToWrite.NumberOfFuse();
  RowImageFromRead.PrintToStr(FROMRowDataAct);
  FlipString(FROMRowDataAct);  
  RowImageFromRead.GetProtectBits(Technology, ParityBits);

  if (CtlrNum < 10) { sprintf(CtlrNumStr, "0%d", CtlrNum); }
  else sprintf(CtlrNumStr, "%d", CtlrNum);

  if (BlkNum < 10) { sprintf(BlkNumStr, "0%d", BlkNum); }
  else sprintf(BlkNumStr, "%d", BlkNum);
    
  if (RowNum < 10) { sprintf(RowNumStr, "0%d", RowNum); }
  else sprintf(RowNumStr, "%d", RowNum);

  if (Redun) {
    sprintf(NFUSEvar,  "NFUSE%sB%sRD",    CtlrNumStr, BlkNumStr); 
    sprintf(GFUSEvar,  "GFUSE%sB%sRD",    CtlrNumStr, BlkNumStr);
    sprintf(AFUSEvar,  "AFUSE%sB%sRD",    CtlrNumStr, BlkNumStr);
    sprintf(RFUSEvar,  "RFUSE%sB%sRD",    CtlrNumStr, BlkNumStr);
    sprintf(STRFUSEvar,"STRFUSE%sB%sRD ", CtlrNumStr, BlkNumStr);
  } 
  else {
    sprintf(NFUSEvar,  "NFUSE%sB%sR%s",   CtlrNumStr, BlkNumStr, RowNumStr); 
    sprintf(GFUSEvar,  "GFUSE%sB%sR%s",   CtlrNumStr, BlkNumStr, RowNumStr);
    sprintf(AFUSEvar,  "AFUSE%sB%sR%s",   CtlrNumStr, BlkNumStr, RowNumStr);
    sprintf(RFUSEvar,  "RFUSE%sB%sR%s",   CtlrNumStr, BlkNumStr, RowNumStr);
    sprintf(STRFUSEvar,"STRFUSE%sB%sR%s", CtlrNumStr, BlkNumStr, RowNumStr);
  }
  sprintf(NRRFUSEvar,"NRRFUSE%sB%s", CtlrNumStr, BlkNumStr);


  
  if (RPSet && RPProgrammed) {
    GFUSE = PreRPPgmGFUSE;
    ZeroImage.PrintToStr(zeroimage);
    if (Technology == 8) 
      sprintf(FROMRowData, "org%d%d%sexp%d%d%sact%s%s", WPSet, RPSet, zeroimage,
              WPSet, RPSet, zeroimage, (const char*)ParityBits, zeroimage);  
    else 
      sprintf(FROMRowData, "org%d%d0%sexp%d%d%d%sact%s%s", WPSet, RPSet, zeroimage,
              WPSet, RPSet, RepairSet, zeroimage, (const char*)ParityBits, zeroimage); 
     
  }
  else {
    GFUSE = RowImageFromRead.NumberOfFuse();
    RowImageToWrite.PrintToStr(FROMRowDataExp);
    FlipString(FROMRowDataExp);  
    if (Technology == 8) 
      sprintf(FROMRowData, "org%d%d%sexp%d%d%sact%s%s", WPSet, RPSet, FROMRowDataExp,
              WPSet, RPSet, FROMRowDataExp, (const char*)ParityBits, FROMRowDataAct);  
    else 
      sprintf(FROMRowData, "org%d%d0%sexp%d%d%d%sact%s%s", WPSet, RPSet, FROMRowDataExp,
              WPSet, RPSet, RepairSet, FROMRowDataExp, (const char*)ParityBits, FROMRowDataAct);
  }

 // Print to Dataviewer
 if (Datalog) {
     printf("\n");
     printf("%s:\t   %d\n", NFUSEvar, NFUSE);
     printf("%s:\t   %d\n", GFUSEvar, GFUSE); 
     printf("%s:\t   %d\n", AFUSEvar, AFUSE); 
     printf("%s:\t   %d\n", RFUSEvar, RFUSE); 
     printf("%s:\t   %d\n", NRRFUSEvar, NRRFUSE); 
     printf("%s:   %s\n",   STRFUSEvar, FROMRowData);
 }
 Sites present_sites = ActiveSites;
 SiteIter site_iter = ActiveSites.Begin();
 for (site_iter.Begin(); !site_iter.End(); site_iter++) {
     SITE EVs_site = site_iter.GetValue();
     RunTime.SetActiveSites(EVs_site);
     TWPDLDataLogVariable(NFUSEvar, NFUSE, TWMinimumData);
     TWPDLDataLogVariable(GFUSEvar, GFUSE, TWMinimumData);
     TWPDLDataLogVariable(AFUSEvar, AFUSE, TWMinimumData);
     TWPDLDataLogVariable(RFUSEvar, RFUSE, TWMinimumData);
     TWPDLDataLogVariable(NRRFUSEvar, NRRFUSE, TWMinimumData);
     TWPDLDataLogText(STRFUSEvar, FROMRowData, TWMinimumData);    
 }

 RunTime.SetActiveSites(present_sites);
 return true;
 
}  // end TWPDLFFRow    

int FindRepairRow(int Technology, int RowAddr, int NumRepairRows, int &OddRepaired, 
                    int &EvenRepaired, int &BadRepRow, int &RepairRow) {

  int Remain = 0;
      RepairRow = 0;
      
  switch (NumRepairRows) {
         case 0    : 
         case 1    : if (Technology == 8)
		     	 RepairRow = RowAddr;
		     else RepairRow = 0;
                     break;      
         case 2    :
         case 3    : if (RowAddr < NumRepairRows) {
		     	if (Technology == 8)
		     	     RepairRow = RowAddr;
		     	else RepairRow = 0;
		     }
                     else {       	             
                        Remain = RowAddr % 2;        
                        if (Remain == 1) {
                           if (OddRepaired > 0) BadRepRow = 1;
                           else { RepairRow = 2; OddRepaired++; }
                        }
                        else {
                           if (EvenRepaired > 0) BadRepRow = 1;
                           else { RepairRow = 1; EvenRepaired++; }
                        }
                     }
                     break;  
         case 4    :
         case 5    : if (RowAddr < NumRepairRows) {
		     	if (Technology == 8)
		     	     RepairRow = RowAddr;
		     	else RepairRow = 0;
		     }
                     else RepairRow = (RowAddr % 4) + 1;       
                     break;
         case 9    : if (RowAddr < NumRepairRows) {
		     	if (Technology == 8)
		     	     RepairRow = RowAddr;
		     	else RepairRow = 0;
		     }
                     else RepairRow = (RowAddr % 8) + 1;       
                     break;
  }
  return RepairRow;
      
} // end FindRepairRow

bool CheckRowData(int &RowAddr, bool &CntrlBasedRow, int BlkNum, int PgmThrd, int ReadThrd, int NumRepairRows,
                     PinML InPin, PinML OutPin, PinML VddPin, PinML VppPin, 
                     bool Datalog, int Technology, SITE site, 
                     FuseFarmRowImage &OrgImageFromRead, FuseFarmRowImage &RowImageFromRead, 
                     bool &WPProgrammed, bool &RPProgrammed, int &RowRepaired) { 

  FuseFarmVectorOps FFOper;
  FuseFarmRowImage RowReadCRA, RowProgErrReg;
  RowImageFromRead.Set(0);  
  RowProgErrReg.Set(0);
  RowReadCRA.Set(0);  
  StringS ParityBits("");
  WPProgrammed = false;
  RPProgrammed = false;
  RowRepaired = 0;
  CntrlBasedRow = false;
  char buff[BUFSIZE];
  StringS ProgCode = "HHHLL";
  StringS CRAbits("");
  char CRAReg[33] = "";
  int CRAStart;           
  int CRAEnd;
  int bitcntr;

  if ((Technology >= 6) && (Technology <= 8)) {
      CRAStart = 0;      CRAEnd = 5;
  }
  else {
      CRAStart = 22;      CRAEnd = 27;
  }


  FFOper.BuildRowBlockAddr(BlkNum, RowAddr);
  FFOper.FuseFarmSet(ReadThrd, "Read_RowAddr", FFOper.RowBlockAddr, InPin);
  FFOper.FuseFarmGet(ReadThrd, "Read_RowData", RowImageFromRead, OutPin, RowAddr, site);
  if ((Technology >= 2) && (Technology <= 5))
    FFOper.FuseFarmGet(ReadThrd, "Read_PinsReg", RowReadCRA, OutPin, RowAddr, site);
  if ((Technology >= 6) && (Technology <= 8))
    FFOper.FuseFarmGet(ReadThrd, "Read_CRA_reg", RowReadCRA, OutPin, RowAddr, site);
  RowImageFromRead.GetProtectBits(Technology, ParityBits);
  OrgImageFromRead = RowImageFromRead;

//if (site==1) RowImageFromRead.Set(832176128);
//if (site==2) RowImageFromRead.Set(56000512);
    
  // Determine if Row is Repaired.
  if (Technology == 8) 
     RowRepaired = (strcmp(ParityBits, "11")) ? 0 : 1;
  else 
     RowRepaired = (ParityBits[2] == '1') ? 1 : 0;
         
  if (RowRepaired) { // Row is repaired.  Proceed to Read from Controller-based Row

     if (Datalog) {
       if ((Technology >= 2) && (Technology <= 8)) {
         // extract CRA bits from RowReadCRA
         RowReadCRA.PrintToStr(CRAReg);
         for (bitcntr = CRAEnd; bitcntr >= CRAStart; bitcntr--) {
	    if(CRAReg[bitcntr] == '0')
	      CRAbits += "0";
	    else
	      CRAbits += "1";            
         }

         if (Technology == 8)
           sprintf(buff, "\t     [D39:D34]:[D33:D32]:[D0:D31] => %s:%s", (const char*)CRAbits, (const char*)ParityBits);
         else 
           sprintf(buff, "\t     [CRA5:CRA0]:[WP:RP:Repr]:[D0:D31] => %s:%s", (const char*)CRAbits, (const char*)ParityBits);
         RowImageFromRead.Print((const char*)buff); 
       } // if ((Technology >= 2) && (Technology <= 8))
       else {
         sprintf(buff, "\t     [WP:RP:Repr]:[D0:D31] => %s", (const char*)ParityBits);
         RowImageFromRead.Print((const char*)buff); 
       }
    } // end Datalog

    int RepairRow = 0;
    int OddRepaired = 0;
    int EvenRepaired = 0;
    int BadRepRow = 0;
    FindRepairRow(Technology, RowAddr, NumRepairRows, OddRepaired, EvenRepaired, BadRepRow, RepairRow);
    if (Datalog) printf("\tRepair Bit on Row %d programmed.  "
                        "Reading from Redundant Row %d.\n", RowAddr, RepairRow);
    FFOper.BuildRowBlockAddr(BlkNum, RepairRow); 
    FFOper.FuseFarmSet(ReadThrd, "Read_RowAddr", FFOper.RowBlockAddr, InPin);
    FFOper.FuseFarmGet(ReadThrd, "Read_RowData", RowImageFromRead, OutPin, RepairRow, site);
    if ((Technology >= 2) && (Technology <= 5))
      FFOper.FuseFarmGet(ReadThrd, "Read_PinsReg", RowReadCRA, OutPin, RepairRow, site);
    if ((Technology >= 6) && (Technology <= 8))
      FFOper.FuseFarmGet(ReadThrd, "Read_CRA_reg", RowReadCRA, OutPin, RepairRow, site);
    RowImageFromRead.GetProtectBits(Technology, ParityBits);
    RowAddr = RepairRow;
    CntrlBasedRow = true;
  } // if (RowRepaired)
  
  
  FFOper.FuseFarmSet(PgmThrd, "Write_RowAddr", FFOper.RowBlockAddr, InPin);

  FFOper.BuildProgData(RowImageFromRead, ParityBits);
  FFOper.FuseFarmSet(PgmThrd, "Write_RowData", FFOper.ProgData, InPin);

  if ((Technology >= 2) && (Technology <= 8))
    FFOper.FuseFarmSet(PgmThrd, "Program_Code", (const char*)ProgCode, InPin);     
  FFOper.FuseFarmGet(PgmThrd, "Program_Error", RowProgErrReg, OutPin, RowAddr, site); 

  // if the RPFromRead = 1 and Read Image are all 0's, RP bit is programmed
  if ((Technology >= 6) && (Technology <= 8)) {
    char ReadImage[33] = "";
    RowImageFromRead.PrintToStr(ReadImage);
    if (Technology == 8) { 
      if ((strcmp(ParityBits, "10") == 0) && (strspn(ReadImage,"0") == strlen(ReadImage))) 
         RPProgrammed = true;
    } 
    else {
      if ((ParityBits[1] == '1') && (strspn(ReadImage,"0") == strlen(ReadImage))) 
         RPProgrammed = true;
    }
  }

  // if ErrorCode = '01100', WP is programmed
  char ProgErr[33] = "";
  int Mydata[33];
  int Error = 0;
  int ErrStart = 0;     int ErrEnd = 4;   
  RowProgErrReg.PrintToStr(ProgErr);
  for (bitcntr = ErrEnd; bitcntr >= ErrStart; bitcntr--) {
    Mydata[bitcntr] = (ProgErr[bitcntr] == '0') ? 0 : 1;
    Error = Error*2 + Mydata[bitcntr];
  }   
  if (Error == 6) WPProgrammed = true;
  
  // check row repaired
  if (Technology == 8) 
     RowRepaired = (strcmp(ParityBits, "11")) ? 0 : 1;
  else 
     RowRepaired = (ParityBits[2] == '1') ? 1 : 0;
 
  if (Datalog) {
     if ((Technology >= 2) && (Technology <= 8)) {
       // extract CRA bits from RowReadCRA
       strcpy(CRAReg, "");
       CRAbits = "";
       RowReadCRA.PrintToStr(CRAReg);
       for (bitcntr = CRAEnd; bitcntr >= CRAStart; bitcntr--) {
           if(CRAReg[bitcntr] == '0')
	     CRAbits += "0";
	   else
	     CRAbits += "1";           
       }
       if (Technology == 8)
          sprintf(buff, "\t     [D39:D34]:[D33:D32]:[D0:D31] => %s:%s", (const char*)CRAbits, (const char*)ParityBits);
       else 
          sprintf(buff, "\t     [CRA5:CRA0]:[WP:RP:Repr]:[D0:D31] => %s:%s", (const char*)CRAbits, (const char*)ParityBits);
       RowImageFromRead.Print((const char*)buff); 
     } // if ((Technology >= 2) && (Technology <= 8))
     else {
       sprintf(buff, "\t      [WP:RP:Repr]:[D0:D31] => %s", (const char*)ParityBits);
       RowImageFromRead.Print((const char*)buff); 
     }

     printf("\t     Error Code: %d\n", Error);

  } // end Datalog

  return (true);

} // end CheckRowData function


bool PgmFFRow (int RowAddr, int BlkNum, int PgmThrd, int ReadThrd,  
                  PinML InPin, PinML OutPin, PinML VddPin, 
                  PinML VppPin, bool Datalog, int Technology, 
                  SITE &site, 
                  FuseFarmRowImage RowImageToWrite, 
                  FuseFarmRowImage &RowImageFromRead,
                  FuseFarmRowImage &RowProgErrReg,
                  FuseFarmRowImage &RowReadAccReg,
                  bool ASIC_Alert820=false) {

  FuseFarmVectorOps FFOper;
  RowImageFromRead.Set(0);
  RowProgErrReg.Set(0);
  RowReadAccReg.Set(0);
  StringS ParityBits("");
  int RowRepaired = 0;
  char buff[BUFSIZE];
  StringS ProgCode = "HHHLL";
 
  if(!FFOper.SetSupply(VddPin, FFVddArray[ProgVdd])) return (TM_FAIL); 
  if(!FFOper.SetSupply(VppPin, FFVppArray[ProgVpp])) return (TM_FAIL); 
  FFOper.Wait(PSDelay);

  if ( ( Technology == 6 or Technology == 7 ) and ASIC_Alert820 ) {
      FuseFarmRowImage MaxWriteIter;
      FFOper.FuseFarmGet( PgmThrd, "Write_Bypass", MaxWriteIter, OutPin, RowAddr, site );
      char MaxIter[33] = "";
      StringS MaxIterStr("");
      int IterStart = 9;
      int IterEnd   = 12;
      int MaxIterNum = 1;
      
      MaxWriteIter.PrintToStr( MaxIter );
      for(int bitcntr = IterEnd; bitcntr >= IterStart; bitcntr--)
          if( MaxIter[ bitcntr ] == '1' )
              MaxIterNum <<= 1;

      if ( MaxIterNum > 1 ) {
          if ( Datalog )
              printf( "WARNING - Max iterations for this technology should be 0.\n"
                      "Currently set to %d.\n", MaxIterNum);
      }   
  }
  
  if (Technology == 8)
       ParityBits = "00";
  else ParityBits = "000";

  FFOper.BuildRowBlockAddr(BlkNum, RowAddr); 
  FFOper.FuseFarmSet(PgmThrd, "Write_RowAddr", FFOper.RowBlockAddr, InPin); 

  FFOper.BuildProgData(RowImageToWrite, ParityBits);
  FFOper.FuseFarmSet(PgmThrd, "Write_RowData", FFOper.ProgData, InPin);    

//  FFOper.FuseFarmGet(PgmThrd, "TDO_RowData", RowImageFromRead, OutPin, RowAddr, site);    
  if ((Technology >= 2) && (Technology <= 8))
    FFOper.FuseFarmSet(PgmThrd, "Program_Code", (const char*)ProgCode, InPin);            
  FFOper.FuseFarmGet(PgmThrd, "Program_Error", RowProgErrReg, OutPin, RowAddr, site); 
  if ((Technology >= 6) && (Technology <= 8))
    FFOper.FuseFarmGet(PgmThrd, "Read_Accumulator", RowReadAccReg, OutPin, RowAddr, site); 
  FFOper.FuseFarmSet(PgmThrd, "Check_RowAddr", FFOper.RowBlockAddr, InPin); 
  FFOper.FuseFarmGet(PgmThrd, "Check_RowData", RowImageFromRead, OutPin, RowAddr, site);
  RowImageFromRead.GetProtectBits(Technology, ParityBits);
  
  if (Datalog) { 
      printf("\n   PROGRAMMED Image on Row %d:\n", RowAddr); 
      sprintf(buff, "\t[ParityBits]:[D0:D31] ==>   %s", (const char*)ParityBits);
      RowImageFromRead.Print((const char*)buff); 
  }

  return (true);

} // end PgmFFRow function


bool PgmParityBits(int RowAddr, int BlkNum, int PgmThrd, int ReadThrd, 
                      PinML InPin, PinML OutPin, PinML VddPin, PinML VppPin,
                      bool Datalog, int Technology, SITE &site, 
                      bool WPSet, bool RPSet, int RepairSet, 
                      FuseFarmRowImage RowImageToWrite,
                      FuseFarmRowImage &RowImageFromRead,
                      FuseFarmRowImage &RowProgErrReg, 
                      FuseFarmRowImage &RowReadAccReg,
                      bool ASIC_Alert820) { 

  FuseFarmVectorOps FFOper;
  RowImageFromRead.Set(0);  
  RowProgErrReg.Set(0);
  RowReadAccReg.Set(0);
  bool WPProgrammed = false;
  bool RPProgrammed = false;
  StringS ParityBitsToPgm("");
  StringS ParityBitsFromRead("");
  char buff[BUFSIZE];
  StringS ProgCode = "HHHLL";
      //mask row if Technology == 6 or 7
      //ASIC alert 820
  FuseFarmRowImage MaskImage;
  unsigned int tmpWriteRow[MAXWORDS];
  unsigned int tmpReadRow[MAXWORDS];

  if ((Technology == 6 or Technology == 7) and ASIC_Alert820) {
      MaskImage = RowImageToWrite;
      RowImageToWrite.Read( tmpWriteRow, 1 );
      RowImageFromRead.Read( tmpReadRow, 1 );
      MaskImage.Mask( tmpWriteRow, tmpReadRow );
  }
  if (Technology == 8) {
     if (WPSet && !RPSet && !RepairSet) ParityBitsToPgm = "01";
     if (RPSet && !RepairSet)           ParityBitsToPgm = "10";
     if (RepairSet)                     ParityBitsToPgm = "11";
  } else if((Technology == 6 or Technology == 7) and ASIC_Alert820) {
      IO.Print(ParityBitsToPgm, "%d%d%d", (IntS)WPSet & ~RowImageFromRead.GetBit34(),
                              (IntS)RPSet & ~RowImageFromRead.GetBit33(),
                              (IntS)RepairSet & ~RowImageFromRead.GetBit32());
  } else IO.Print(ParityBitsToPgm,"%d%d%d", (IntS)WPSet, (IntS)RPSet, (IntS)RepairSet);
     
  //Set the Program voltages first and let them settle while we update the vectors.
  if(!FFOper.SetSupply(VddPin, FFVddArray[ProgVdd])) return (TM_FAIL); 
  if(!FFOper.SetSupply(VppPin, FFVppArray[ProgVpp])) return (TM_FAIL);
  FFOper.Wait(PSDelay);

  FFOper.BuildRowBlockAddr(BlkNum, RowAddr);
  FFOper.FuseFarmSet(PgmThrd, "Write_RowAddr", FFOper.RowBlockAddr, InPin);

  if((Technology == 6 or Technology == 7) and ASIC_Alert820)
      FFOper.BuildProgData(MaskImage, ParityBitsToPgm);
  else
      FFOper.BuildProgData(RowImageToWrite, ParityBitsToPgm);

  FFOper.FuseFarmSet(PgmThrd, "Write_RowData", FFOper.ProgData, InPin);

//  FFOper.FuseFarmGet(PgmThrd, "TDO_RowData", RowImageFromRead, OutPin, RowAddr, site); 
  if ((Technology >= 2) && (Technology <= 8))
    FFOper.FuseFarmSet(PgmThrd, "Program_Code", (const char*)ProgCode, InPin);     
  FFOper.FuseFarmGet(PgmThrd, "Program_Error", RowProgErrReg, OutPin, RowAddr, site); 
  if ((Technology >= 6) && (Technology <= 8))
    FFOper.FuseFarmGet(PgmThrd, "Read_Accumulator", RowReadAccReg, OutPin, RowAddr, site); 
  FFOper.FuseFarmSet(PgmThrd, "Check_RowAddr", FFOper.RowBlockAddr, InPin); 
  FFOper.FuseFarmGet(PgmThrd, "Check_RowData", RowImageFromRead, OutPin, RowAddr, site);
  RowImageFromRead.GetProtectBits(Technology, ParityBitsFromRead);

  if( (Technology==6 or Technology==7) and ASIC_Alert820 ) {
          // expect error code 8 when programming WP and RP error when masking RP bit
          // clear error if code = 8 and WP and RP are set
      if( RPSet and WPSet and RowImageFromRead.GetBit34() and RowImageFromRead.GetBit33() ) {
          char ProgErr[33] = "";
          StringS ProgErrStr("");
          int ErrEnd = 4;   int ErrStart = 0;
          RowProgErrReg.PrintToStr(ProgErr);
          for (int bitcntr = ErrEnd; bitcntr >= ErrStart; bitcntr--){
	      if(ProgErr[bitcntr]=='0')
	        ProgErrStr += "0";
	      else
	        ProgErrStr += "1";              
	  }              
          if( strcmp(ProgErrStr,"01000") == 0 )
              RowProgErrReg.Set(0);
      }
  }

  if (Datalog) { 
    printf("\n   PROGRAMMED Image on Row %d:\n", RowAddr); 
    sprintf(buff, "\t[ParityBits]:[D0:D31] ==>   %s", (const char*)ParityBitsFromRead);
    RowImageFromRead.Print((const char*)buff); 
    sprintf(buff, "\tError Register");
    RowProgErrReg.Print((const char*)buff); 
  }

  if (RPSet) {
    // if the RP bit is blown and Read Image are all 0's, Row is Read Protected
    char ReadImage[33] = "";
    RowImageFromRead.PrintToStr(ReadImage);
    if (Technology == 8) {
      if ((strcmp(ParityBitsFromRead, "10") == 0) && ((strspn(ReadImage,"0")) == strlen(ReadImage))) 
           RPProgrammed = true;
      else RPProgrammed = false;
    }
    else {
      if ((ParityBitsFromRead[1] == '1') && ((strspn(ReadImage,"0")) == strlen(ReadImage))) 
           RPProgrammed = true;
      else RPProgrammed = false;
    }
  } // if (RPSet)
  
  if (WPSet) {
    // if ErrorCode = '01100', WP is programmed
    char ProgErr[33] = "";
    int Mydata[33];
    int Error = 0;
    int bitcntr = 0;
    int ErrEnd = 4;   int ErrStart = 0;
    RowProgErrReg.PrintToStr(ProgErr);
    for (bitcntr = ErrEnd; bitcntr >= ErrStart; bitcntr--) {
      Mydata[bitcntr] = (ProgErr[bitcntr] == '0') ? 0 : 1;
      Error = Error*2 + Mydata[bitcntr];
    }   
    if (Error == 6) WPProgrammed = true;
  } // if (WPSet)
  
  if((Technology == 6 or Technology == 7) and ASIC_Alert820 ) //Set ParityBitsToPgm to what is expected before masking bits
      IO.Print(ParityBitsToPgm, "%d%d%d", (IntS)WPSet,(IntS)RPSet,(IntS)RepairSet);
      
  if (ParityBitsToPgm == ParityBitsFromRead) { 
    if (Datalog) printf("\n\tSUCCESSFULLY PROGRAMMED Parity bits on Row %d:\n"
                        "\t  Parity Bits Set to: %s\tProgrammed to: %s\n",
                        RowAddr, (const char*)ParityBitsToPgm, (const char*)ParityBitsFromRead);
    return (true);
  }
  else if (RPProgrammed && WPProgrammed) {
    if (Datalog) printf("\n\tRow %d: SUCCESSFULLY PROGRAMMED Write-Protect & Read-Protect bits.\n", RowAddr);
    return (true);
  }   
  else if (WPProgrammed) {
    if (Datalog) printf("\n\tRow %d: SUCCESSFULLY PROGRAMMED Write-Protect bit.\n", RowAddr);
    return (true);
  }   
  else {
    if (Datalog) printf("\n\tUNSUCCESSFULLY PROGRAMMED Parity bits on Row %d:\n"
                        "\t  Parity Bits Set to: %s\tProgrammed to: %s\n",
                        RowAddr, (const char*)ParityBitsToPgm, (const char*)ParityBitsFromRead);
    return (false);
  }
  
} // end PgmParityBits function

bool CalErrAccum (FuseFarmRowImage &RowProgErrReg, FuseFarmRowImage &RowReadAccReg, 
                     int Technology, int &Accum, int &Error) { 

  char AccReg[33] = "";
  char ErrReg[33] = "";
  int ErrEnd;   
  int ErrStart;
  int AccEnd;  
  int AccStart;
  
  ErrStart = 0;   ErrEnd =  4;   
  
  if ((Technology >= 6) && (Technology <= 8)) {
    AccStart = 0;  AccEnd = 23;  
  }
  else {
    AccStart = 5;  AccEnd =  27;  
  }
  
  RowProgErrReg.PrintToStr(ErrReg);

  if ((Technology >= 6) && (Technology <= 8)) 
    RowReadAccReg.PrintToStr(AccReg);
  else sprintf(AccReg, "%s", ErrReg);
  
  if (DEBUGPRINT) printf("\n  Program_Error: %s \n", ErrReg);

  // Convert 23-bit Accummulator string into integer array
  int   bitcntr = 0;
  Error = 0;   
  Accum = 0;   
  int Mydata[33];
  
  for (bitcntr = ErrEnd; bitcntr >= ErrStart; bitcntr--) {
     Mydata[bitcntr] = (ErrReg[bitcntr] == '0') ? 0 : 1;
     Error = Error*2 + Mydata[bitcntr];
     if (DEBUGPRINT) printf("bitcntr%d = %d\t Error = %d\n", bitcntr, Mydata[bitcntr], Error);
  }   

  for (bitcntr = AccEnd; bitcntr >= AccStart; bitcntr--) {
     Mydata[bitcntr] = (AccReg[bitcntr] == '0') ? 0 : 1;
     Accum = Accum*2 + Mydata[bitcntr];
     if (DEBUGPRINT) printf("bitcntr%d = %d\t Accum = %d\n", bitcntr, Mydata[bitcntr], Accum);
  }   

  return true;

} // end CalErrAccum function


bool CalCRAStr(FuseFarmRowImage Image, StringS &CRAstr, int Technology, bool ASIC_Alert820) {
 
  int ii, jj, kk;
  int numCRAbit = 0;
  char ImageStr[33] = "";
  CRAstr = "";
  char buff[BUFSIZE];
  
  Image.PrintToStr(ImageStr);
  for (ii = 0; ii < NUMBITSINROW; ii++) {
      if (ImageStr[ii] == '1') numCRAbit++; 
  } // end for loop 

  if (numCRAbit > 1) {
     printf("\tMore than one failed data bits in a Row.  Unable to use CRA to repair data bits on this row.\n");
     CRAstr = "000000";
     return false; 
  }
  else if (numCRAbit == 1) { 
    int colnum = 1;
    for (ii = 0; ii <= (NUMBITSINROW-1); ii++, colnum++) {
      if (ImageStr[ii] == '1') {    
         char tempCRAstr[7] = "";
         dec2bin(colnum, tempCRAstr);
         for (jj = (strlen(tempCRAstr)-1); jj >= 1; jj--) {
            if ((tempCRAstr[jj] == '1') || (tempCRAstr[jj] == '0')){
	       sprintf(buff, "%c", tempCRAstr[jj]);     
               CRAstr += buff;
	    }
         }
         int len = CRAstr.Length();
         if (len < 6) {
            for (kk = len; kk <= 5; kk++) { 
               IO.Print(CRAstr, "%s0", CRAstr);
	       
            }
         }         
	 char FlipCRAstr[BUFSIZE] = "";
	 strcpy(FlipCRAstr, CRAstr );
         FlipString(FlipCRAstr);
         printf("Repair column: %d   ==>   CRA bits [CRA5:CRA0] to be programmed: %s\n", 
                 colnum, FlipCRAstr);
         break;
      }
    }
    return true;
  }
  else { 
    CRAstr = "000000"; 
    printf("\tUnable to use CRA to repair data bit on this row.\n");
    return false; 
  }
  if((Technology==6 or Technology==7) and ASIC_Alert820) {
          //Added for ASIC alert 820
          //if technology is 6 or 7 
          //compare CRAstr to 100000 (repair for MSB, RP, WP, and Repair)
          //Do not attempt CRA for these bits go directly to Row 0 if available
      char FlipCRAstr[BUFSIZE] = "";  
      strcpy(FlipCRAstr, CRAstr);
      FlipString(FlipCRAstr);
      int tmpCRACmpRslt = strcmp(FlipCRAstr, "100000");
      if( tmpCRACmpRslt == 0  ) {
          CRAstr = "000000"; 
          printf("\tUnable to use CRA to repair data bit on this row.\n");
          return false; 
      }    
  }
  
} // end CalCRAStr

bool PgmCRABits (int RowAddr, int BlkNum, int PgmThrd, int ReadThrd,  
                    PinML InPin, PinML OutPin, PinML VddPin, 
                    PinML VppPin, bool Datalog, int Technology, SITE &site,
                    StringS CRAstr, FuseFarmRowImage RowImageToWrite, 
                    FuseFarmRowImage &RowImageFromRead, 
                    FuseFarmRowImage &RowProgErrReg,
                    FuseFarmRowImage &RowReadAccReg) {

  FuseFarmVectorOps FFOper;
  FuseFarmRowImage RowReadCRA;
  RowImageFromRead.Set(0);
  RowProgErrReg.Set(0);
  RowReadAccReg.Set(0);
  RowReadCRA.Set(0);  
  StringS ProgCRACode = "LHLLL";
  int bitcntr = 0;
  int kk = 0;
  char buff[BUFSIZE];
  StringS ParityBits("");
  StringS ParityBitsToPgm("");
  StringS CRAString("");
  char FlipCRAstr[BUFSIZE] = "";
  strcpy(FlipCRAstr,CRAstr);
  FlipString((char *)FlipCRAstr);
  
  // Use Margin Read to read the programmed row 
  if(!FFOper.SetSupply(VddPin, FFVddArray[MReadVdd])) return (TM_FAIL);
  if(!FFOper.SetSupply(VppPin, FFVppArray[MReadVpp])) return (TM_FAIL);
  FFOper.Wait(PSDelay); 
  
  FFOper.BuildRowBlockAddr(BlkNum, RowAddr); 
  FFOper.FuseFarmSet(ReadThrd, "Read_RowAddr", FFOper.RowBlockAddr, InPin);
  FFOper.FuseFarmGet(ReadThrd, "Read_RowData", RowImageFromRead, OutPin, RowAddr, site);
  if ((Technology >= 6) && (Technology <= 8))
    FFOper.FuseFarmGet(ReadThrd, "Read_CRA_reg", RowReadCRA, OutPin, RowAddr, site);
  else
    FFOper.FuseFarmGet(ReadThrd, "Read_PinsReg", RowReadCRA, OutPin, RowAddr, site);
  
  // extract CRA bits from RowReadCRA 
  char PreCRAReg[33] = "";
  StringS PreCRAbits("");
  int CRAStart;      
  int CRAEnd;   

  if ((Technology >= 6) && (Technology <= 8)) { 
    CRAStart = 0;      CRAEnd = 5;   
  } 
  else {
    CRAStart = 22;      CRAEnd = 27;   
  }
  
  RowReadCRA.PrintToStr(PreCRAReg);
  for (bitcntr = CRAEnd; bitcntr >= CRAStart; bitcntr--) {
     if(PreCRAReg[bitcntr] == '0')
        PreCRAbits += "0";
     else
        PreCRAbits += "1";    
  }   

  int PreCRAbitsCmprRslt = strcmp(PreCRAbits,"000000");  
  if (PreCRAbitsCmprRslt != 0) {
    RowImageFromRead.GetProtectBits(Technology, ParityBits);
    if (Datalog) { 
      printf("\n   PROGRAMMED Image on Row %d:\n", RowAddr); 
      sprintf(buff, "\t[CRA5:CRA0]:[ParityBits]:[D0:D31] ==>   %s:%s", 
              (const char*)PreCRAbits, (const char*)ParityBits);
      RowImageFromRead.Print((const char*)buff); 
      sprintf(buff, "\tPins Register Image:");
      RowReadCRA.Print((const char*)buff); 
      printf("\tCRA bits are already programmed to %s.\n"
             "\tUnable to use CRA register to repair this row again.\n", (const char*)PreCRAbits);
    }
    return false;
  }

  // Convert CRAstr from "01" to "LH"
  for (kk = 0; kk <= 5; kk++) {
     if(CRAstr[kk] == '1')
        CRAString += "H";
     else
        CRAString += "L";     
  }

  int RepairCRARslt = strcmp(CRAstr,"001111");
  if (Technology == 8) {
     if  ( RepairCRARslt == 0 )
          ParityBitsToPgm = "11";
     else ParityBitsToPgm = "00";
  }
  else {
     if  ( RepairCRARslt == 0 )
          ParityBitsToPgm = "100";
     else ParityBitsToPgm = "000";
  }
  
  
  if(!FFOper.SetSupply(VddPin, FFVddArray[ProgVdd])) return (TM_FAIL);
  if(!FFOper.SetSupply(VppPin, FFVppArray[ProgVpp])) return (TM_FAIL); 
  FFOper.Wait(PSDelay);

  FFOper.FuseFarmSet(PgmThrd, "Write_RowAddr", FFOper.RowBlockAddr, InPin);  

  FFOper.BuildProgData(RowImageToWrite, ParityBitsToPgm);
  FFOper.FuseFarmSet(PgmThrd, "Write_RowData", FFOper.ProgData, InPin);    

//  FFOper.FuseFarmGet(PgmThrd, "TDO_RowData", RowImageFromRead, OutPin, RowAddr, site); 
  FFOper.FuseFarmSet(PgmThrd, "Write_CRA", (const char*)CRAString, InPin);              
  FFOper.FuseFarmSet(PgmThrd, "Program_Code", (const char*)ProgCRACode, InPin);     
  FFOper.FuseFarmGet(PgmThrd, "Program_Error", RowProgErrReg, OutPin, RowAddr, site); 
  if ((Technology >= 6) && (Technology <= 8))
    FFOper.FuseFarmGet(PgmThrd, "Read_Accumulator", RowReadAccReg, OutPin, RowAddr, site);
  FFOper.FuseFarmSet(PgmThrd, "Check_RowAddr", FFOper.RowBlockAddr, InPin);
  FFOper.FuseFarmGet(PgmThrd, "Check_RowData", RowImageFromRead, OutPin, RowAddr, site);
  if ((Technology >= 6) && (Technology <= 8))
    FFOper.FuseFarmGet(PgmThrd, "Read_CRA_reg", RowReadCRA, OutPin, RowAddr, site);
  else
    FFOper.FuseFarmGet(PgmThrd, "Read_PinsReg", RowReadCRA, OutPin, RowAddr, site);

  // extract CRA bits from RowReadCRA 
  char CRAReg[33] = "";
  StringS CRAbits("");
  RowReadCRA.PrintToStr(CRAReg);
  for (bitcntr = CRAEnd; bitcntr >= CRAStart; bitcntr--) {
     if(CRAReg[bitcntr] == '0')
        CRAbits += "0";
     else
        CRAbits += "1";     
  }   
  
  RowImageFromRead.GetProtectBits(Technology, ParityBits);
  if (Datalog) { 
      printf("\n   PROGRAMMED Image on Row %d:\n", RowAddr); 
      sprintf(buff, "\t[CRA5:CRA0]:[ParityBits]:[D0:D31] ==>   %s:%s", 
              (const char*)CRAbits, (const char*)ParityBits);
      RowImageFromRead.Print((const char*)buff); 
  }

  // if ErrorCode is not equal '01011' 
  char ProgErr[33] = "";
  StringS ErrCode("");
  int ErrStart = 0;    int ErrEnd = 4;   

  RowProgErrReg.PrintToStr(ProgErr);
  for (int bitcntr = ErrEnd; bitcntr >= ErrStart; bitcntr--) {
     if(ProgErr[bitcntr] == '0')
        ErrCode += "0";
     else
        ErrCode += "1";     
  }   
  
  if (strcmp(ErrCode,"01011") == 0) {
     if (Datalog) printf("\tToo many CRA Write Iterations: %s \n"
                         "\n\tUnsuccessfully programmed CRA bits on Row %d.\n", 
                         (const char*)ErrCode, RowAddr);
     return false;
  }
  else {
     if (strcmp(FlipCRAstr, CRAbits) != 0) {
       if (strcmp(FlipCRAstr, "111100") == 0) { // Program RepairCRAstr 
          int CRA5 = (CRAbits[5] == '1') ? 1 : 0;
          int CRA4 = (CRAbits[4] == '1') ? 1 : 0;
          int CRA3 = (CRAbits[3] == '1') ? 1 : 0;
          int CRA2 = (CRAbits[2] == '1') ? 1 : 0;
	  if (CRA5 && (CRA4 || CRA3 || CRA2))  { // RepairCRAstr is programmed correctly.    
             if (Datalog) printf("\n\tSuccessfully programmed CRA bits on Row %d.\n"
                                 "\t  CRA bits: Calculated = %s\t\tProgrammed = %s\n", 
                                 RowAddr, FlipCRAstr, (const char*)CRAbits);
	     return true;
	  }
	  else if (strcmp(ParityBits, "11") == 0) { // D33 & D32 are successfully programmed to marked the bad row.
             if (Datalog) printf("\n\tSuccessfully programmed Control bits [D33:D32] on Row %d "
                                 "to '%s' to mark Row %d a bad row. \n", RowAddr, (const char*)ParityBits, RowAddr);
	     return true;
	  }      
          else {
             if (Datalog) printf("\n\tUnsuccessfully programmed CRA bits on Row %d.\n"
                                 "\t  CRA bits: Calculated = %s\t\tProgrammed = %s\n", 
                                 RowAddr, FlipCRAstr, (const char*)CRAbits);
	     return false;
	  }
       } // if (strcmp(FlipCRAstr, "111100") == 0)
       else {
          if (Datalog) printf("\n\tUnsuccessfully programmed CRA bits on Row %d.\n"
                              "\t  CRA bits: Calculated = %s\t\tProgrammed = %s\n", 
                              RowAddr, FlipCRAstr, (const char*)CRAbits);
          return false;
       }
     }
     return true;
  }
 
} // end PgmCRABits function


bool PgmRow0nRedRow (int RowAddr, int BlkNum, int CtlrNum, bool EnableFFRedun, 
                        int PgmThrd, int ReadThrd, PinML InPin, PinML OutPin, 
                        PinML VddPin, PinML VppPin, bool Datalog,
                        int Technology, bool &RowCRAUsed, SITE &site,
                        FuseFarmRowImage RowImageToWrite, FuseFarmRowImage &RowImageFromRead,
                        FuseFarmRowImage &RowProgErrReg, FuseFarmRowImage &RowReadAccReg, 
                        bool &Redun, IntS FFRedRowUsed, 
                        bool &Row0RepSuccess, int &RepairedRowNum, bool ASIC_Alert820) {

  FuseFarmVectorOps FFOper;
  FuseFarmRowImage zeroimage, IncrementalImage, Row0ImageToWrite, Row0ImageFromRead;
  char buff[BUFSIZE] = "";
  int comp_result;
  int RedunRow = 0;
  bool continuetoprog = true;
  StringS ProgCode = "HHHLL";
  int WPSet = false;
  int RPSet = false;
  int RepairSet = 0;
  StringS ParityBits("");
  int RowAFUSE = 0;
  int TotalRowAFUSE = 0;
  int RowRFUSE = 0;
  bool RPProgrammed; 
  int PreRPPgmGFUSE = 0; 
  zeroimage.SetRowNum(RedunRow);   
  RowImageFromRead.Set(0);
  RowProgErrReg.Set(0);
  RowReadAccReg.Set(0);
  IncrementalImage.Set(0);
  Row0ImageToWrite.Set(0);
  Row0ImageFromRead.Set(0);
  

  //We'll read the row 0 first, to see what's in it.
  if(!FFOper.SetSupply(VddPin, FFVddArray[MReadVdd])) return (TM_FAIL); 
  if(!FFOper.SetSupply(VppPin, FFVppArray[MReadVpp])) return (TM_FAIL);
  FFOper.Wait(PSDelay);

  FFOper.BuildRowBlockAddr(BlkNum, RedunRow);
  FFOper.FuseFarmSet( ReadThrd, "Read_RowAddr", FFOper.RowBlockAddr, InPin);
  FFOper.FuseFarmGet( ReadThrd, "Read_RowData", Row0ImageFromRead, OutPin, RedunRow, site);
 
  if (Datalog) printf("\nComparing Row 0 Image to Zero Image.\n");
  comp_result = zeroimage.CompareImages(zeroimage, Row0ImageFromRead, Datalog);

  //Attempt repair, only if the Row 0 = zeroimage
  if (comp_result == 0) {

    if (Datalog) printf("\nRow 0 has not been used.  Attempt to program Row 0.\n");
    if(!FFOper.SetSupply(VddPin, FFVddArray[ProgVdd])) return (TM_FAIL);
    if(!FFOper.SetSupply(VppPin, FFVppArray[ProgVpp])) return (TM_FAIL);
    FFOper.Wait(PSDelay);

    //To implement programmable row, need to program row 0 with the bad row address & 
    //the Redun Enable bit.  Then we re-program the intended data on the active redundant row.

    if (Technology == 8)
         ParityBits = "00";
    else ParityBits = "000";


    FFOper.FuseFarmSet(PgmThrd, "Write_RowAddr", FFOper.RowBlockAddr, InPin);

    FFOper.BuildC027RepImage(Row0ImageToWrite, RowAddr, LoadFuseScanChain);
    FFOper.BuildProgData(Row0ImageToWrite, ParityBits);
    FFOper.FuseFarmSet(PgmThrd, "Write_RowData", FFOper.ProgData, InPin);

//    FFOper.FuseFarmGet(PgmThrd, "TDO_RowData", Row0ImageFromRead, OutPin, RowAddr, site);
    if ((Technology >= 2) && (Technology <= 8))
      FFOper.FuseFarmSet(PgmThrd, "Program_Code", (const char*)ProgCode, InPin);     
    FFOper.FuseFarmGet(PgmThrd, "Program_Error", RowProgErrReg, OutPin, RedunRow, site);
    if ((Technology >= 6) && (Technology <= 8))
      FFOper.FuseFarmGet(PgmThrd, "Read_Accumulator", RowReadAccReg, OutPin, RowAddr, site);
    FFOper.FuseFarmSet(PgmThrd, "Check_RowAddr", FFOper.RowBlockAddr, InPin);
    FFOper.FuseFarmGet(PgmThrd, "Check_RowData", Row0ImageFromRead, OutPin, RedunRow, site);
    int row0_comp_result = Row0ImageToWrite.CompareImages(Row0ImageToWrite, Row0ImageFromRead, Datalog);

    if (row0_comp_result != 0) {
      if ( ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed ) {
        StringS CRAString("");
        bool CalCRARslt = false;
        bool PgmCRABitsRslt = false;
        if (Datalog) printf("\nAttempt to program CRA bits to repair Row 0.\n");
        Row0ImageFromRead.GetProtectBits(Technology, ParityBits);
        IncrementalImage.UpdateWriteImage(Row0ImageToWrite, Row0ImageFromRead);
        CalCRARslt = CalCRAStr(IncrementalImage, CRAString, Technology, ASIC_Alert820);
        if (CalCRARslt) {
          PgmCRABitsRslt = PgmCRABits(RedunRow, BlkNum, PgmThrd, ReadThrd,
                                      InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                      CRAString, Row0ImageToWrite, Row0ImageFromRead, 
                                      RowProgErrReg, RowReadAccReg);
          RowCRAUsed = true;
          if (PgmCRABitsRslt) {
            if (Datalog) printf("\nProgrammed CRA bits on Row 0.  Now, compare the Expected Image "
                                "of Row 0 to Read Image of Row 0.\n");
            int Row0CRA_comp_result = Row0ImageToWrite.CompareImages(Row0ImageToWrite, Row0ImageFromRead, Datalog);

            if (Row0CRA_comp_result == 0) {
              if (Datalog) printf("\nSUCCESSFULLY PROGRAMMED CRA bits on ROW 0. \n");
              Row0RepSuccess = true;
            } // end if (Row0CRA_comp_result == 0)
            else { // if (Row0CRA_comp_result != 0)
              if (Datalog) printf("\nUNSUCCESSFULLY PROGRAMMED CRA bits on ROW 0. \n");
              Row0RepSuccess = false;
            } // end if (Row0CRA_comp_result != 0)
          } // end if (PgmCRABitsRslt)
        } // end if (CalCRARslt)
      } // end if ( ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed )
    } // end if (row0_comp_result != 0)  
    else { // if (row0_comp_result == 0)
      if (Datalog) printf("\nSUCCESSFULLY PROGRAMMED THE INTENDED ROW's ADDRESS on ROW 0.\n");
      Row0RepSuccess = true;
    } // end if (row0_comp_result == 0)

    CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
    TWPDLFFRow(Row0ImageToWrite, Row0ImageFromRead, WPSet, RPSet, RepairSet, RedunRow, 
               BlkNum, CtlrNum, RowAFUSE, RowRFUSE, RepairedRowNum, Redun, 
               RPProgrammed, PreRPPgmGFUSE, Technology, Datalog, site);        
    FFRedRowUsed = RowAddr; 
    
    if (!Row0RepSuccess) {
      if (Datalog) printf("\nUNSUCCESSFULLY PROGRAMMED THE INTENDED ROW's ADDRESS on ROW 0.\n");
      continuetoprog = false;
      return (false);
    } // if (!Row0RepSuccess)
    else { // if (Row0RepSuccess)
      if (Datalog) printf("\nSUCCESSFULLY PROGRAMMED THE INTENDED ROW's ADDRESS on ROW 0.\n"
                          "\nNow, PRE-READ the Active Redundant Row. \n");

      if(!FFOper.SetSupply(VddPin, FFVddArray[MReadVdd])) return (TM_FAIL);
      if(!FFOper.SetSupply(VppPin, FFVppArray[MReadVpp])) return (TM_FAIL);
      FFOper.Wait(PSDelay);
      
      FFOper.BuildRowBlockAddr(BlkNum, RowAddr); 
      FFOper.FuseFarmSet(ReadThrd, "Read_RowAddr", FFOper.RowBlockAddr, InPin); 
      FFOper.FuseFarmGet(ReadThrd, "Read_RowData", RowImageFromRead, OutPin, RowAddr, site);
      RowImageFromRead.GetProtectBits(Technology, ParityBits);
      sprintf(buff, "\t[ParityBits]:[D0:D31] ==>   %s", (const char*)ParityBits);
      RowImageFromRead.Print((const char*)buff);       
      zeroimage.SetRowNum(RowAddr);   
      comp_result = zeroimage.CompareImages(zeroimage, RowImageFromRead, DEBUGPRINT);

      if (comp_result != 0) { 
        if (Datalog) printf("\nActive Redundant Row is not empty."
                            "\nUnable to use Active Redundant Row to repair the bad row %d.\n", RowAddr);
        return (false);
      }
      else { 
        if (Datalog) printf("\nPROGRAM the Active Redundant Row to repair Row %d. \n", RowAddr);
        PgmFFRow(RowAddr, BlkNum, PgmThrd, ReadThrd,
                 InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                 RowImageToWrite, RowImageFromRead, RowProgErrReg, RowReadAccReg);
        CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
        RepairedRowNum++;
        Redun = true;
        TWPDLFFRow(RowImageToWrite, RowImageFromRead, WPSet, RPSet, RepairSet, RowAddr, 
                   BlkNum, CtlrNum, RowAFUSE, RowRFUSE, RepairedRowNum, Redun, 
                   RPProgrammed, PreRPPgmGFUSE, Technology, Datalog, site);
        if (Datalog) printf("\nCompare the Expected Image on the Intended Row %d "
                            "to the Read Image on Active Redundant Row.\n", RowAddr);
        comp_result = RowImageToWrite.CompareImages(RowImageToWrite, RowImageFromRead, Datalog);

        if (comp_result != 0) {
          if (Datalog) printf("\nUNSUCCESSFULLY PROGRAMMED The Active Redundant Row to repair ROW %d.\n", RowAddr);
          return (false);
        }
        else { // if (comp_result == 0)
          if (Datalog) printf("\nSUCCESSFULLY PROGRAMMED The Active Redundant Row to repair ROW %d.\n", RowAddr);
          return (true);
        } // end Active Redundant Row successfully programmed
      } // end Active Redundant Row is empty
    } // end if (Row0RepSuccess)
  } // end Row 0 = zeroimage
  else { // Row 0 != zeroimage
    if (Datalog) printf("\nRow 0 has already been used. \n");
    return (false);
  } // end else (Row 0 != zeroimage)

} // end PgmRow0nRedRow function


bool ParamCheck(EnumS<FFTech> Technology, IntS CtlrNum, IntS BlkNum, IntS1D ProgParityBits, BoolS EnableFFRedun, IntS NumRepairRows, IntM StartRowNum, StringM StrToProg, IntS1D Threads, FloatS1D VddVoltages, FloatS1D VppVoltages, PinML InPin, PinML OutPin, PinML VddPin, PinML VppPin) {

 Sites EnabledSites = ActiveSites;
 SiteIter site_iter = EnabledSites.Begin(); 
 SITE site;
 
 int fstat,len;
 FuseFarmVectorOps Oper; 

   //Check number of pins.  Support multiple pins for Vdd, and Vpp, but not for Inpin and Outpin.
   if ( (InPin.GetNumPins() < 1) || (OutPin.GetNumPins() < 1) 
      || (VddPin.GetNumPins() < 1) || (VppPin.GetNumPins() < 1) ) {
       sprintf(FFErrStr,"TIFFProg::ERROR - Need to specify at least one pin each \n"
                 "for InPin/OutPin/VddPin/VppPin input.\n");
       ERR.ReportError(ERR_INVALID_PARAMETER, FFErrStr, UTL_VOID, NO_SITES, UTL_VOID);
       return (false);     
   }   

   if ((InPin.GetNumPins() > 1) || (OutPin.GetNumPins() > 1)) {
       sprintf(FFErrStr,"TIFFProg::ERROR - Please supply only one pin for InPin and \n"
          "only one pin for OutPin.\n");
       ERR.ReportError(ERR_INVALID_PARAMETER, FFErrStr, UTL_VOID, NO_SITES, UTL_VOID);
       return (false);     
   }

   //Check Controller Number
   if (CtlrNum == UTL_VOID || CtlrNum < 0 || CtlrNum > MAXCONTROLLERNUM ) {
        sprintf(FFErrStr, "TIFFProg::ERROR - Invalid Controller Num input.\n"
                "Should be from %d - %d.\n", 0, MAXCONTROLLERNUM );
        ERR.ReportError(ERR_INVALID_PARAMETER, FFErrStr, UTL_VOID, NO_SITES, UTL_VOID);
        return (false);     
   }

   //Check BlkNum Number
   if (BlkNum == UTL_VOID || BlkNum < 0 || BlkNum > MAXBLOCKNUM ) {
        sprintf(FFErrStr, "TIFFProg::ERROR - Invalid BlockNum input.\n"
                "Should be from %d - %d.\n", 0, MAXBLOCKNUM );
        ERR.ReportError(ERR_INVALID_PARAMETER, FFErrStr, UTL_VOID, NO_SITES, UTL_VOID);
        return (false);     
   }

   //Check for empty ProgParityBits argument
   if (ProgParityBits.GetSize()== 0) {
        sprintf(FFErrStr, "TIFFProg::ERROR - Invalid ProgParityBits Input.\n"
	        "\t        Please enter the states of \n"
                "\t        Write Protection Bit\n"
                "\t        Read Protection Bit\n"
                "\t        and Repair Bit.\n");
        ERR.ReportError(ERR_INVALID_PARAMETER, FFErrStr, UTL_VOID, NO_SITES, UTL_VOID);
        return (false);     
   }

   int  	PatToCheck;

   //----- Check pattern indexes:
   if (Threads == UTL_VOID) {
       sprintf(FFErrStr, "TIFFProg::ERROR - Invalid Threads input.\n"
   	       "Should resolve to %d elements.  See usage.\n",num_threads);
       ERR.ReportError(ERR_INVALID_PARAMETER, FFErrStr, UTL_VOID, NO_SITES, UTL_VOID);
       return (false);     
   }

   len = Threads.GetSize(); 
   PatternSetup PSeq = RunTime.GetActivePatternSetup();
   if (PSeq == UTL_VOID || len > PSeq.GetNumberOfPatternBurst()) {
       sprintf(FFErrStr,"TIFFProg::ERROR - Couldn't find an Active pattern sequence object\n"
   	       "With enough pattern threads in it.\n");
       ERR.ReportError(ERR_INVALID_PARAMETER, FFErrStr, UTL_VOID, NO_SITES, UTL_VOID);
       return (false);
   }

   if (len != num_threads || (len > PSeq.GetNumberOfPatternBurst() && Technology < 8)) {
       sprintf(FFErrStr,"TIFFProg::ERROR - InCorrect number of threads in Threads argument.\n"
   	       "This method requires very specific FuseFarm Pattern threads to be passed \n"
   	       "through the Threads argument.  See the comment for the Threads argument for\n"
   	       "more details\n");
       ERR.ReportError(ERR_INVALID_PARAMETER, FFErrStr, UTL_VOID, NO_SITES, UTL_VOID);
       return(false);  
   }	
   
   //Check validity of each pattern
   for (int ii = 0; ii < len ; ii++) {
     PatToCheck = Threads[ii];
     PatternBurst thread = PSeq.GetPatternBurst(PatToCheck);
     if ((thread == UTL_VOID) || !PSeq.GetPatternBurst(PatToCheck).Valid()) {
       sprintf(FFErrStr,"TIEfuseData::ERROR - Couldn't find thread number %d in the \n"
   	       "Active pattern sequence. Please make sure you have one.\n", PatToCheck);
       ERR.ReportError(ERR_INVALID_PARAMETER, FFErrStr, UTL_VOID, NO_SITES, UTL_VOID);
       return (false);
     }
     int numrows = thread.GetNumberOfRows();
     if (numrows != 1) {
       sprintf(FFErrStr,"TIFFProg::ERROR - Thread number %d does not have one row in it.\n"
   	       "You should have only one pattern (row) in the FuseFarm threads \n", PatToCheck);
       ERR.ReportError(ERR_INVALID_PARAMETER, FFErrStr, UTL_VOID, NO_SITES, UTL_VOID);
       return (false);
     }
   }

   //First let's check Threads Array.  Make sure we can read the values.
   //check existence of threads at run-time, when there is an active pattern sequence. 
   fstat = len = 0;  
   if (Threads != UTL_VOID) 
       if ((len = Threads.GetSize()) == num_threads) {
          for (fstat= 0 ; fstat < len; fstat++) 
             if  (Threads[fstat] > 8192 ||Threads[fstat] < 0  )
               break; //If we get an invalid thread, break out of for loop
       }

   if (fstat != len) {
        sprintf(FFErrStr, "TIFFProg::ERROR - Invalid Threads input.\n"
                "Please make sure you are using the function IntArray() with %d elements.\n"
                "each of those elements should resolve to a valid thread index in your \n"
                "pattern sequence.  See usage.\n",num_threads);
        ERR.ReportError(ERR_INVALID_PARAMETER, FFErrStr, UTL_VOID, NO_SITES, UTL_VOID);
        return (false);     
   }

   fstat = 0;
   if (VddVoltages != UTL_VOID) 
       if ((len = VddVoltages.GetSize()) == num_vdd_voltages)
          fstat++;

   if (!fstat && Technology == UTL_VOID) {
        sprintf(FFErrStr, "TIFFProg::ERROR - Must specify (valid Technology input)\n"
                "OR (valid VddVoltages & VppVoltages input).  Received invalid VddVoltages.\n"
                "Should resolve to an IntArray() with %d elements.  See usage.\n",num_vdd_voltages);
        ERR.ReportError(ERR_INVALID_PARAMETER, FFErrStr, UTL_VOID, NO_SITES, UTL_VOID);
        return (false);     
   }

   fstat = 0;
   if (VppVoltages != UTL_VOID) 
     if ((len = VppVoltages.GetSize()) == num_vpp_voltages)
          fstat++;

   if (!fstat && Technology == UTL_VOID)  {
        sprintf(FFErrStr, "TIFFProg::ERROR - Must specify (valid Technology input)\n"
                "OR (valid VddVoltages & VppVoltages input).  Received invalid VppVoltages.\n"
                "Should resolve to an IntArray() with %d elements.  See usage.\n",num_vdd_voltages);
        ERR.ReportError(ERR_INVALID_PARAMETER, FFErrStr, UTL_VOID, NO_SITES, UTL_VOID);
        return (false);     
   }
   //resolves TIFuseFarm_vddarr and TIFuseFarm_vpparr from VddVoltages, VddVoltages, and Technology args.
   ResolveVoltages(VddVoltages, VppVoltages, Technology);

   //Check for Technology aurgument if subset or no power supply levels are entered.   
   if (Technology == UTL_VOID  && (VddVoltages.GetSize() < num_vdd_voltages  
        || VppVoltages.GetSize() < num_vpp_voltages)) {
        sprintf(FFErrStr,"TIFFProg::ERROR - Need to either define Technology, or give\n"
                  "a full set of Voltages input.");
        ERR.ReportError(ERR_INVALID_PARAMETER, FFErrStr, UTL_VOID, NO_SITES, UTL_VOID);
        return (false);     
   }    

   //Check for empty NumRepairRows argument
   if ((NumRepairRows == UTL_VOID) || 
       (!(Technology == 8) && 
         (!((NumRepairRows == 1) || (NumRepairRows == 3) 
          ||(NumRepairRows == 5) || (NumRepairRows == 9)))) ||
       ((Technology == 8) && 
        (!((NumRepairRows == 0) || (NumRepairRows == 2) ||(NumRepairRows == 4))))) {
        sprintf(FFErrStr, "TIFFProg::ERROR - Invalid MAX row repairs for Controller %d, Block %d.\n"
                          "The valid NumRepairRows for \n"
                          "- Non-C014_SR70 controller are 1,3,5 or 9.\n"
                          "-     C014_SR70 controller are 0,2 or 4.\n", 
                          (int)CtlrNum, (int)BlkNum);
        ERR.ReportError(ERR_INVALID_PARAMETER, FFErrStr, UTL_VOID, NO_SITES, UTL_VOID);
        return(false);  
   }

   for (site_iter.Begin(); !site_iter.End(); site_iter++) {
   
    site = site_iter.GetValue();
    if ((StartRowNum != UTL_VOID) &&
        ((StartRowNum[site] < -1) || (StartRowNum[site] > MAXROWSINBLOCK)))  {
        sprintf(FFErrStr, "TIFFProg::ERROR - Invalid StartRowNum input -> %d.\n"
                "Should be from %d - %d.\n",(int)StartRowNum[site], 0, MAXROWSINBLOCK );
        ERR.ReportError(ERR_INVALID_PARAMETER, FFErrStr, UTL_VOID, NO_SITES, UTL_VOID);
        return (false);
    }

    if ((StartRowNum != UTL_VOID) &&
        ((StartRowNum[site] == 0) && (EnableFFRedun == true)))  {
        sprintf(FFErrStr, "TIFFProg::ERROR - EnableFFRedun argument should be FALSE\n"
                " when program Row 0.\n");
        ERR.ReportError(ERR_INVALID_PARAMETER, FFErrStr, UTL_VOID, NO_SITES, UTL_VOID);
        return (false);
    }

    //If user passed in the String to Program, check it.
    if (StrToProg != UTL_VOID) {
     len = strlen(StrToProg[site]);
     if ((len < 0) || (len > FROMBLOCKSIZE)) {
        sprintf(FFErrStr,"TIFFProg::ERROR - A FuseFarmBlock only has %d\n"
                "Efuses to blow. The length of your StrToProg has a length of %d.\n", 
                 FROMBLOCKSIZE, len) ;
        ERR.ReportError(ERR_INVALID_PARAMETER, FFErrStr, UTL_VOID, NO_SITES, UTL_VOID);
        return (false);
     }
     if (!(Technology == 8) && (len > ((64-StartRowNum[site])*32))) {
        sprintf(FFErrStr,"TIFFProg::ERROR - If we start at StartRowNum %d, \n"
                "we only have %d fuses left in the FuseROM.  \n"
                "Your StrToProg has a length of %d.\n",
                (int)StartRowNum[site], (64-(int)StartRowNum[site])*32, len);
        ERR.ReportError(ERR_INVALID_PARAMETER, FFErrStr, UTL_VOID, NO_SITES, UTL_VOID);
        return (false);
     }
     if ((Technology == 8) && (EnableFFRedun == true)) {
        sprintf(FFErrStr,"TIFFProg::ERROR - Row 0 is not a Repair Row for C014_SR70 Technology.\n"
                "Please set EnableFFRedun = FALSE.  \n");
        ERR.ReportError(ERR_INVALID_PARAMETER, FFErrStr, UTL_VOID, NO_SITES, UTL_VOID);
        return (false);
     }
    }

   } // site


          
    //If we made it this far..
    return (true);
    

  
} 

TMResultM TIFFProg(EnumS<FFTech> Technology, IntS CtlrNum, IntS BlkNum, IntS1D ProgParityBits, IntS NumRepairRows, 
                   IntM StartRowNum, StringM StrToProg, IntS1D Threads, PinML InPin, PinML OutPin, 
		   PinML VddPin, PinML VppPin, FloatS1D VddVoltages, FloatS1D VppVoltages, IntM &FFRedRowUsed, 
		   StringM &ReturnString, BoolS EnableFFRedun = true, BoolS ReadOnly = false, BoolS ReProbe = false, BoolS ReProg = false, 
		   BoolS ReProg1to0 = false , EnumS<TWData> TWDatalog = FFImage, BoolS ASIC_Alert820 = false, BoolS Datalog = false )
{

 TMResultM MF_result = TM_FAIL;

 //Instantiate our local class Objects.  Assures all data is scoped to this execution.
 FuseFarmVectorOps FFOper;
 MultiSiteFuseFarmBlockImage MSBlockImageToWrite;

 //Run-time ParamCheck checks are ONLY for things critical to operation that are NOT Arguments
 if (EVt_PARAM_CHECK_ON) {
   //Be careful with EVt_PARAM_CHECK_ON.  It can be unknowingly Set by user in the performance menu of optool.  
   //It is Often used to reduce test time in production progs. Left here because of legacy.  SivaP 063003  
   if (!ParamCheck(Technology, CtlrNum, BlkNum, ProgParityBits, EnableFFRedun, NumRepairRows, StartRowNum, StrToProg, Threads, VddVoltages, VppVoltages, InPin, OutPin, VddPin, VppPin)) {
       MSBlockImageToWrite.CleanupBeforeExit();
       return(TM_PARAM_FAIL);  
   }  
 }

 // Read & Save the initial voltage level for each power supply
 int num_vdd_pins = VddPin.GetNumPins();
 int num_vpp_pins = VppPin.GetNumPins();
 PinML  Pin;
 
 FloatM1D present_vdd_value(num_vdd_pins);
 present_vdd_value = VI.GetForceV(VddPin);
 FloatM1D initial_supply_value = present_vdd_value;
 
 SITE site;
 SiteIter site_iter = ActiveSites.Begin();
 for (int pin_counter = 0; pin_counter < VddPin.GetNumPins(); pin_counter++) {
  for (site_iter.Begin(); !site_iter.End(); site_iter++)
  {
    site = site_iter.GetValue();
    if ((RunTime.ConnectedToTester()) && (initial_supply_value[site][pin_counter] == (float) 0.0)) {
       sprintf(FFErrStr, "TIFFRead::ERROR - VDD level measures from tester's VDD supply = 0.0V.\n"
 			       "Please check VDD supply level for Site %d.\n", site);
       ERR.ReportError(ERR_GENERIC_CRITICAL, FFErrStr, UTL_VOID, site, UTL_VOID);
       return (TM_PARAM_FAIL);
    }
  }	
 }
 
 initial_supply_value = 0.0;
 FloatM1D present_vpp_value(num_vpp_pins);
 present_vpp_value = VI.GetForceV(VppPin);
 initial_supply_value = present_vpp_value;
 
 site_iter = ActiveSites.Begin();
 for (int pin_counter = 0; pin_counter < VppPin.GetNumPins(); pin_counter++) {
  for (site_iter.Begin(); !site_iter.End(); site_iter++)
  {
    site = site_iter.GetValue();
    if ((RunTime.ConnectedToTester()) && (initial_supply_value[site][pin_counter] == (float) 0.0)) {
       sprintf(FFErrStr, "TIFFRead::ERROR - VDD level measures from tester's VDD supply = 0.0V.\n"
 			       "Please check VDD supply level for Site %d.\n", site);
       ERR.ReportError(ERR_GENERIC_CRITICAL, FFErrStr, UTL_VOID, site, UTL_VOID);
       return (TM_PARAM_FAIL);
    }
  }	
 }
 
 //Need to run all the patterns once to guarantee they are loaded into the hardware.
 if (InitialExecution) {
   FFOper.RunPat(Threads[Read_Mg0], true);   // TRUE to ignore fails
   FFOper.RunPat(Threads[Read_Mg1A], true);  // TRUE to ignore fails
   InitialExecution = 0;
 }

 Sites EnabledSites = ActiveSites;
 site_iter = ActiveSites.Begin();
 StringS RetString; 
 
 for (site_iter.Begin(); !site_iter.End(); site_iter++) { 
    site = site_iter.GetValue();   
    RunTime.SetActiveSites(site);
    //Instantiate our local class Objects.  Assures all data is scoped to this execution.
    FuseFarmVectorOps FFOper;
    FuseFarmBlockImage &BlockImageToWrite = MSBlockImageToWrite[site];
    FuseFarmRowImage RowImageToWrite, RowImageFromRead, ZeroImage, 
                     OrgImageFromRead, RepairImageFromRead, 
                     OrgRowProgErrReg, RowProgErrReg, 
                     OrgRowReadAccReg, RowReadAccReg, 
                     IncrementalImage, RowReadCRA, MaskImage ; 

    //Variables global to Execute()
    int comp_result = 0;
    char buff[BUFSIZE] = "";
    int RowAddr = 0;
    int OrgRowAddr = 0;
    bool continuetoprog = true;
    bool PassMG0Read = true;  //will set FALSE below if any bits are already blown.
    bool WP = false;
    bool RP = false;
    int RepairBit = 0;
    bool RPProgrammed = false;
    bool WPProgrammed = false;
    int RepairProgrammed = 0;
    bool WPFromRead = false;
    bool RPFromRead = false;
    int RepairFromRead = 0;
    int OrgRepairFromRead = 0;
    bool WPBitSuccess = true;                            
    bool RPBitSuccess = true;                             
    bool RprBitSuccess = true;
    int WPBitFailCnt = 0;                             
    int RPBitFailCnt = 0;                             
    bool ExpToPgmStrCompare = false;
    bool RowPgmSuccess = false;
    bool Row0RepSuccess = false;
    int OddRepaired = 0;
    int EvenRepaired = 0;
    int BadRepRow = 0;
    int RepairRow = 0;     
    int NFUSE = 0; 
    int RowRFUSE = 0;  
    int RowAFUSE = 0;
    int PreRPPgmGFUSE = 0; 
    int TotalRowAFUSE = 0;
    int CurrentRow = 0;
    int RedunRow = 0;
    bool Redun = false;
    StringS ExpectedString("");
    StringS CRAString("");
    StringS ParityBitsToPgm("");
    StringS ParityBitsFromRead("");
    bool CalCRARslt = true;
    bool PgmCRABitsRslt = true;
    TMResultM Patresult = TM_PASS;
    bool result = true;
    bool RowCRAUsed = false;
    char ReadImage[33] = "";
    int RepairedRowNum = 0; 
    bool CntrlBasedRow = false;
    StringS RPCRAstr;
    StringS WPCRAstr;    
    StringS RprBitCRAstr;
    unsigned int tmpWriteRow[MAXWORDS];
    unsigned int tmpReadRow[MAXWORDS];
    
    if ( Technology == 8 ) { 
       RprBitCRAstr = "001111"; // (LSB:MSB) CRA string (CRA5*(CRA4+CRA3+CRA2)) can be used to blow the repair row (11)
       WPCRAstr     = "100001"; // (LSB:MSB) CRA string to repair col 33 - ( [C34:C33] 01 => WP )
       RPCRAstr     = "010001"; // (LSB:MSB) CRA string to repair col 34 - ( [C34:C33] 10 => WP & RP )
    }
    if ((Technology >= 2) && (Technology <= 7)) {
       RprBitCRAstr = "001111"; // (LSB:MSB) CRA string (CRA5*(CRA4+CRA3+CRA2)) can be used to blow the repair col 33
       RPCRAstr     = "010001"; // (LSB:MSB) CRA string to repair col 34 => WP
       WPCRAstr     = "110001"; // (LSB:MSB) CRA string to repair col 35 => RP
    }

              
    RowImageToWrite.Set(0);		     
    RowImageFromRead.Set(0); 
    OrgImageFromRead.Set(0);
    RepairImageFromRead.Set(0);
    OrgRowProgErrReg.Set(0);    
    RowProgErrReg.Set(0);    
    OrgRowReadAccReg.Set(0);    
    RowReadAccReg.Set(0);
    IncrementalImage.Set(0);
    RowReadCRA.Set(0);    
    
    //Initialize outputs
    FFRedRowUsed[site] = 0;    
    ReturnString[site] = "";  
  
    if ((StartRowNum != UTL_VOID) &&
        ((StartRowNum[site] == 0) && (EnableFFRedun == true)))  {
        sprintf(FFErrStr, "TIFFProg::ERROR - EnableFFRedun argument should be FALSE\n"
                " when program Row 0.\n");
        ERR.ReportError(ERR_GENERIC_CRITICAL, FFErrStr, UTL_VOID, site, UTL_VOID);
        return (TM_PARAM_FAIL);
    }

    //Resolve FuseFarmGoldenString before calling run-time ParamCheck() below.
    if ((StrToProg == UTL_VOID) || (StartRowNum == UTL_VOID)) { 
      //User Provided a invalid StrToProg / StartRowNum combo
      //If user didn't pass StrToProg Argument, see if TIFFBuildDieID or TIFFBuildRepair did. 
      if ((FuseFarmGoldenString[site] != NULL) && (strcmp(FuseFarmGoldenString[site],""))  
          && (strlen(FuseFarmGoldenString[site]) > 0) && (FuseFarmGoldenStartRow[site] != 0)) { 
        char FFGoldenStr[FROMBLOCKSIZE] = "";
        strcpy(FFGoldenStr, FuseFarmGoldenString[site]);
        BlockImageToWrite.SetInitString(FFGoldenStr);
        BlockImageToWrite.SetStartRow(FuseFarmGoldenStartRow[site]);
      }
    } 
    else {
      BlockImageToWrite.SetInitString(StrToProg[site]); 
      BlockImageToWrite.SetStartRow(StartRowNum[site]);
    }


    //Some checks on our newly resolved data to program.
    const char * tmpstr = BlockImageToWrite.GetInitString();
    int tmpStartRow =  BlockImageToWrite.GetStartRow();

    //Pad 0's to row(s) not 32-bit divisible
    int len = strlen(tmpstr);
    int num_pad_bits = (NUMBITSINROW - (len % NUMBITSINROW)) % NUMBITSINROW;
    if (num_pad_bits > 0) {
      char pad_zero[NUMBITSINROW+1] = "";
      for (int bit = 0; bit < num_pad_bits; bit++) {
        strcat(pad_zero, "0"); 
      }
      char NewStrToProg[FROMBLOCKSIZE] = "";
      strcpy(NewStrToProg, tmpstr); 
      strcat(NewStrToProg, pad_zero);    
      BlockImageToWrite.SetInitString(NewStrToProg); 
    }
    tmpstr = BlockImageToWrite.GetInitString();
    len = strlen(tmpstr);
    
    if (tmpstr == NULL || strcmp(tmpstr,"")==0 || strlen(tmpstr) < 1 || tmpStartRow < 0) {
      sprintf(FFErrStr, "TIFFProg::ERROR - Couldn't find valid data to program!\n"
              "Usage: \n"
              "------ \n\n"
              "This method can be run with it's 'StrToProg' Argument populated with a"
              "Fixed string of arbitrary length and a Valid 'StartRowNum'.\n\n"
              "OR clear these Arguments and let TIFFBuildDieID or TIFFBuildRepair generate them"
              "internally by running one of those methods just prior to running TIFFProg.\n\n"
              "WARNING - If both scenario are used, user input (first scenario) always takes priority\n");
      ERR.ReportError(ERR_GENERIC_CRITICAL, FFErrStr, UTL_VOID, site, UTL_VOID);
      MF_result[site] = TM_PARAM_FAIL;
      continue;  
    }

    WP = (ProgParityBits[0] == 1) ? true : false;
    RP = (ProgParityBits[1] == 1) ? true : false;
    RepairBit = (ProgParityBits[2] == 1) ? 1 : 0;

    StringS objectname = "";
    FunctionCall fcall = RunTime.GetActiveFunctionCall();
    if(fcall.Valid())
       objectname = fcall.GetName();
    else
       objectname = RunTime.GetActiveTestBlockName();

   if ((strstr(tmpstr,"1") == NULL) && (WP==0) && (RP==0) && (RepairBit == 0)){
      printf("\nTIFFProg::WARNING - Function: %s Site: %d\n", (const char*)objectname, site);
      printf("Image to program contains all zeroes: \n%s\nAborting...\n", tmpstr);
      sprintf(FFErrStr, "TIFFProg::WARNING - Function %s \nImage to program"
              "contains no data. Aborting.\n",  (const char*)objectname);
      ERR.ReportError(ERR_GENERIC_CRITICAL, FFErrStr, UTL_VOID, site, UTL_VOID);
      MF_result[site] = TM_PARAM_FAIL;
      continue;  
   }

   if (len > FROMBLOCKSIZE || len < 0) {
     sprintf(FFErrStr, "TIFFProg::ERROR - A FuseFarmBlock only has %d Efuses to blow. "
   	     "The length of your FuseFarmGoldenString has a length of %d.\n", FROMBLOCKSIZE, len);
     ERR.ReportError(ERR_GENERIC_CRITICAL, FFErrStr, UTL_VOID, site, UTL_VOID);
     MF_result[site] = TM_PARAM_FAIL;
     continue;  
   }

   if (!(Technology == 8) && (len > ((64-StartRowNum[site])*32))) {
     sprintf(FFErrStr,"TIFFProg::ERROR - If we start at StartRowNum %d, we"
   	     "only have %d fuses left in the FuseROM.  Your FuseFarmGoldenString\n"
   	     "has a length of %d.\n",(int)StartRowNum[site], (int)(64-StartRowNum[site])*32, len );
     ERR.ReportError(ERR_GENERIC_CRITICAL, FFErrStr, UTL_VOID, site, UTL_VOID);
     MF_result[site] = TM_PARAM_FAIL;
     continue;  
   }

   if ((Technology == 8) && (EnableFFRedun == true)) {
     sprintf(FFErrStr,"TIFFProg::ERROR - Row 0 is not a Repair Row for C014_SR70 Technology.\n"
   		      "Please set EnableFFRedun = FALSE.  \n");
     ERR.ReportError(ERR_GENERIC_CRITICAL, FFErrStr, UTL_VOID, site, UTL_VOID);
     MF_result[site] = TM_PARAM_FAIL;
     continue;  
   }

   if ((Technology == 8) && (EnableFFRedun == true)) {  // Force input EnableFFRedun = FALSE for C014_SR70 tech.
      EnableFFRedun == false;
   } 
    
   if (Datalog) printf("\n\n...................TIFFProg :: STARTING NEW DIE for Site %d ...................\n\n", site);

   // Pre-programming Tests: with InitCheck
   if(!FFOper.SetSupply(VddPin, present_vdd_value)) {
     MF_result[site] = TM_FAIL;
     continue;  
   }
   if(!FFOper.SetSupply(VppPin, present_vpp_value)) {
     MF_result[site] = TM_FAIL;
     continue;  
   }
   FFOper.Wait(PSDelay);   

   Patresult = FFOper.RunPat(Threads[InitCheck], false); //Do not ignore fails.

   if (Patresult == TM_FAIL) { //RunPat returns 0 if Pattern Fails, 1 if Pass
     printf("\n\nFuseROM InitCheck pattern Failed.\n"
   	    "Cannot establish communication with the Efuse Controller.  Aborting Test.\n");
     MF_result[site] = TM_FAIL;
     continue;  
   }
   if (Datalog) printf("\nInitCheck Passed.\n");
   
    // Pre-programming Tests: with RunAutoLoad pattern
    Patresult = FFOper.RunPat(Threads[RunAutoLoad], false); //Do not ignore fails.
    if (Patresult == TM_FAIL) { //RunPat returns 0 if Pattern Fails, 1 if Pass
      printf("\n\nRunAutoLoad pattern Failed.  Aborting Test.\n");
      MF_result[site] = TM_FAIL;
      continue;  
    }
    if (Datalog) printf("\nRunAutoLoad Passed.\n");


    BlockImageToWrite.SetZeroString(""); //For Testware 

    if (Datalog) printf("\n\nRead each row using Read_MG0 and Compare to Zero Image. \n");

    // Do a MG0 read of all the rows that this execution intends to program.  We don't care
    // If any other rows are programmed. A MG0 read checks to see that each fuse is < 0.5K ohms.  
    // A fuse can be > 0.5K ohms if process defect, OR if already blown. 
    if(!FFOper.SetSupply(VddPin, FFVddArray[MReadVdd])) {
      MF_result[site] = TM_FAIL;
      continue;  
    }
    if(!FFOper.SetSupply(VppPin, FFVppArray[MReadVpp])) {
      MF_result[site] = TM_FAIL;
      continue;  
    }
    FFOper.Wait(PSDelay); 

    for (RowAddr = BlockImageToWrite.GetStartRow(); 
         BlockImageToWrite.CutRowImage(RowAddr, RowImageToWrite); RowAddr++) {
      
      FFOper.BuildRowBlockAddr(BlkNum, RowAddr);  
      FFOper.FuseFarmSet( Threads[Read_Mg0], "Read_RowAddr", FFOper.RowBlockAddr, InPin); 
      FFOper.FuseFarmGet( Threads[Read_Mg0], "Read_RowData", RowImageFromRead, OutPin, RowAddr, site);
//if (site==1) RowImageFromRead.Set(832176128);
//if (site==2) RowImageFromRead.Set(56000512);
     
      if (Datalog) { 
        sprintf(buff, "\n  Golden image on Row %d    ", RowAddr);
                RowImageToWrite.Print((const char*)buff); 
        sprintf(buff, "  Read_MG0 Image from Row %d", RowAddr);
                RowImageFromRead.Print((const char*)buff); 
      }

      if (WP || RP) {
        if (Technology == 8) 
           IO.Print(ParityBitsToPgm, "%d%d", (BoolS)RP, (BoolS)WP);
        else 
           IO.Print(ParityBitsToPgm, "%d%d%d", (BoolS)WP, (BoolS)RP, (IntS)RepairBit);

        RowImageFromRead.GetProtectBits(Technology, ParityBitsFromRead);
        if (Technology == 8) {
           WPFromRead = (strcmp(ParityBitsFromRead, "01") == 0) ? true : false;
           RPFromRead = (strcmp(ParityBitsFromRead, "10") == 0) ? true : false;
           RepairFromRead = (strcmp(ParityBitsFromRead, "11") == 0) ? 1 : 0;
        }
        else {
           WPFromRead = (ParityBitsFromRead[0] == '1') ? true : false;
           RPFromRead = (ParityBitsFromRead[1] == '1') ? true : false;
           RepairFromRead = (ParityBitsFromRead[2] == '1') ? 1 : 0;
        }
        
        if ((WP != WPFromRead) || (RP != RPFromRead)) {
           if (WP != WPFromRead) WPBitFailCnt++;
           if (RP != RPFromRead) RPBitFailCnt++;
           if (Datalog) printf("   Row %d: The Expected and Programmed Parity bits do not match.\n" 
                               "\t  Parity Bits Set to: %s\tProgrammed to: %s\n",
                              RowAddr, (const char*)ParityBitsToPgm, (const char*)ParityBitsFromRead);  
        } // if ((WP != WPFromRead) || (RP != RPFromRead))
      } // if (WP || RP)
      
      BlockImageToWrite.UpdateZeroString(RowImageFromRead, Datalog);
      ZeroImage.SetRowNum(RowAddr);   
      comp_result = RowImageToWrite.CompareImages(ZeroImage, RowImageFromRead, false);
      if (comp_result != 0)  PassMG0Read = false;

    }  // end for RowAddr loop
    RetString = ReturnString[site];
    BlockImageToWrite.CleanupBeforeExit(RetString);
    ReturnString[site] = RetString;

    //Abort now, if user only asked for a read.  
    if (ReadOnly) {
      MF_result[site] = TM_PASS;
      continue; 
    } // end ReadOnly
    else {
      ExpectedString = BlockImageToWrite.GetInitString();
      ExpToPgmStrCompare = ((ExpectedString == ReturnString[site]) && (WPBitFailCnt == 0) 
                             && (RPBitFailCnt == 0)) ? true : false;
      if (ExpToPgmStrCompare == false) {
        printf("\nThe Programmed Data, WP & RP bits on the device DOES NOT MATCH the Expected String.\n"
               "Continue on the evaluation of programming or re-programming this unit. \n");
        MF_result[site] = TM_FAIL;
      } // if (ExpToPgmStrCompare == FALSE)
      else {
        printf("\nThe Programmed Data, WP & RP bits on the device MATCHES the Expected String. Abort test!\n");
        MF_result[site] = TM_PASS;
        continue;
      } // if (ExpToPgmStrCompare == TRUE)
    } // end !ReadOnly


    //If there are any fuses already blown, proceed with caution. Further action depends on what 
    //The user has requested with the ReProbe and ReProg Arguments.
    if (PassMG0Read == false) {

      //If the user declared this a ReProbe, then read with Mg1A and compare images...
      if (ReProbe) { 

        //If the User asked us to Attempt reprogram of the die, Attempt it.  Support usage of the repairable row.
        if (ReProg) { 

          if (Datalog) printf("\n\nSome bits are blown on this die, going to attempt an incremental re-program:\n");
          BlockImageToWrite.SetFinalString("");
          continuetoprog = true;

          //Re-Program loop
          for (RowAddr = BlockImageToWrite.GetStartRow();
                        BlockImageToWrite.CutRowImage(RowAddr, RowImageToWrite) && continuetoprog; 
                        RowAddr++) {

           NFUSE = NFUSE + RowImageToWrite.NumberOfFuse();
           Redun = false;
           TotalRowAFUSE = 0;
           RowAFUSE = 0;
           RowRFUSE = 0;
           RowCRAUsed = false;
           RprBitSuccess = true;
           RPBitSuccess = true;
           WPBitSuccess = true;
           RowPgmSuccess = false;
           OrgRowAddr = RowAddr;
           PreRPPgmGFUSE = 0;
           CntrlBasedRow = false;
           OrgImageFromRead.Set(0);
           
           
           //If the continuetoprog flag has been set false, then this die is no longer programmable,
           //Continue for loop only to collect a full FinalImageString to send to testware.
           if (!continuetoprog) {
             if (Datalog) printf("Row %d: Continuing to read, only to collect a full image\n", RowAddr);
             BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
             continue;
           }
           
           //If there are no bits to blow... Save test time.
           if (RowImageToWrite.NumberOfFuse() == 0) {
             if (Datalog) printf("\nROW %d: Data indicates that there is no fuse "
                                 "to be programmed for this row. Skipping...\n",RowAddr);
             RowPgmSuccess = true;
             CurrentRow = RowAddr;
             BlockImageToWrite.UpdateFinalString(RowImageToWrite, Datalog);
           }
           else { // Row has data bits to be programmed
             if (Datalog) printf("\n\nPRE-READ Image on Row %d:\n", RowAddr); 
             CheckRowData(RowAddr, CntrlBasedRow, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A], NumRepairRows,
                          InPin, OutPin, VddPin, VppPin, Datalog, Technology, site, 
                          OrgImageFromRead, RowImageFromRead, 
                          WPProgrammed, RPProgrammed, RepairProgrammed);

                 //for asic alert #820 - should only program bits 1 time
                 //need to mask all previously programmed bits
                 //needed for technologies 6 (C021_GS60) and 7 (C014)
             MaskImage = RowImageToWrite;
             RowImageToWrite.Read( tmpWriteRow, 1 );
             RowImageFromRead.Read( tmpReadRow, 1 );
             MaskImage.Mask( tmpWriteRow, tmpReadRow );
                 
             if (CntrlBasedRow) { // Current RowAddr is already a controller-based row
                RepairRow = RowAddr;                     

                // compare the image from the MG0 read to the Zero image.
                ZeroImage.SetRowNum(RepairRow);
                if (Datalog) printf("\nRow %d: Comparing Read Image of Controller-Based Row to Zero Image.\n", RepairRow);
                comp_result = RowImageToWrite.CompareImages(ZeroImage, RowImageFromRead, Datalog);

                if ( comp_result == 0 ) { // controller-based row matches with ZeroImage
                        //zero image matches read image -  program entire string
                   if (Datalog) printf("\nProgramming the Controller-Based Row %d. \n", RepairRow);
                   PgmFFRow(RepairRow, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                            InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                            RowImageToWrite, RepairImageFromRead,
                            RowProgErrReg, RowReadAccReg);
                   RepairedRowNum++;
                   CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
                   TWPDLFFRow(RowImageToWrite, RepairImageFromRead, WP, RP, 0, RepairRow, BlkNum,
                              CtlrNum, RowAFUSE, RowRFUSE, RepairedRowNum, Redun, RPProgrammed,
                              PreRPPgmGFUSE, Technology, Datalog, site);
 
                   //Compare the image blown on the controller-based row with the expected image.
                   if (Datalog) printf("\nProgrammed Controller-Based Row %d. \n"
                                       "Now, compare the Expected Image of Row %d "
                                       "to Read Image of Row %d.\n", RepairRow, RowAddr, RepairRow);
                   comp_result = RowImageToWrite.CompareImages(RowImageToWrite, RepairImageFromRead, Datalog);
              
                   //If the result of the compare above does not reveal a match
                   //then let's attempt using the FROM ROW 0
                   if (comp_result != 0) {
                      if (Datalog) printf("\nUNSUCCESSFULLY PROGRAMMED CONTROLLER-BASED ROW %d.\n", RepairRow);
                      if ( Technology < 8 ) {
                         if (Datalog) printf("Checking Availability of Row 0.\n");
                         if (FFRedRowUsed[site] == 0 && EnableFFRedun) {			    
                            result = PgmRow0nRedRow(OrgRowAddr, BlkNum, CtlrNum, EnableFFRedun,
                                                    Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                    InPin, OutPin, VddPin, VppPin, Datalog,
                                                    Technology, RowCRAUsed, site,
                                                    RowImageToWrite, RowImageFromRead,
                                                    RowProgErrReg, RowReadAccReg, Redun,
                                                    FFRedRowUsed[site], Row0RepSuccess, RepairedRowNum, ASIC_Alert820);	                    
                            if (result) {
                               RowPgmSuccess = true;
                               CurrentRow = OrgRowAddr;
                               BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                            } // end if (result)
                            else { // (!result)
                               RowPgmSuccess = false;
                               BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                            } // (!result)
                         }  // if (FFRedRowUsed[site] == 0 && EnableFFRedun)
                         else {  // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                            if (Datalog) printf("\nRow 0 has already been used OR EnableFFRedun argument is FALSE.\n");
                            RowPgmSuccess = false;
                            RprBitSuccess = false;
                            BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                         } // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                      } // if ( Technology < 8 )
                      else { // if ( Technology > 8 )
                         RowPgmSuccess = false;
                         RprBitSuccess = false;
                         BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                      } // end ( Technology > 8 )
                   } // end if ((comp_result != 0)
                   else { // (comp_result == 0)
                      if (Datalog) printf("\nSUCCESSFULLY PROGRAMMED CONTROLLER-BASED ROW %d.\n", RepairRow);
                      RepairedRowNum++;
                      RowPgmSuccess = true;
                      CurrentRow = RepairRow;
                      RowImageFromRead = RepairImageFromRead;
                      BlockImageToWrite.UpdateFinalString(RepairImageFromRead, Datalog);
                   } // end else (comp_result == 0)
                } // end if ( comp_result == 0 ) - controller-based row matches with ZeroImage
                else { // controller-based row has bit(s) programmed
                   comp_result = RowImageToWrite.CompareImages(RowImageToWrite, RowImageFromRead, DEBUGPRINT);
                   if ( comp_result == 0 ) { // controller-based row matches with Expected image
                      if (Datalog) printf("\nActual Data on CONTROLLER-BASED ROW %d matches with Expected Data on ROW %d.\n", RepairRow, OrgRowAddr);
                      RowPgmSuccess = true;
                      CurrentRow = RepairRow;
                      BlockImageToWrite.UpdateFinalString(RowImageToWrite, Datalog);
                   } // end if ( comp_result == 0 ) - controller-based row matches with Expected image
                   else { // controller-based row has bits programmed and does not match with Expected image
                      if (Datalog) printf("\nActual Data on CONTROLLER-BASED ROW %d does not matches with Expected Data on ROW %d.\n", RepairRow, OrgRowAddr);
                      if (Technology < 8) {              
                         if (Datalog) printf("\nChecking Availability of Row 0.\n");
                         if (FFRedRowUsed[site] == 0 && EnableFFRedun) {
                            result = PgmRow0nRedRow(OrgRowAddr, BlkNum, CtlrNum, EnableFFRedun,
                                                    Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                    InPin, OutPin, VddPin, VppPin, Datalog,
                                                    Technology, RowCRAUsed, site,
                                                    RowImageToWrite, RowImageFromRead, RowProgErrReg, RowReadAccReg,
                                                    Redun, FFRedRowUsed[site], Row0RepSuccess, RepairedRowNum, ASIC_Alert820);
                            if (result) {
                               RowPgmSuccess = true;
                               CurrentRow = OrgRowAddr;
                               BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                            } // end if (result)
                            else { // (!result)
                               RowPgmSuccess = false;
                               BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                            } // (!result)
                         }  // if (FFRedRowUsed[site] == 0 && EnableFFRedun)
                         else {  // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                            if (Datalog) printf("\nRow 0 has already been used OR EnableFFRedun argument is FALSE.\n");
                            RowPgmSuccess = false;
                            BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                         } // end else (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                      } // end if (Technology < 8)
                      else { // if (Technology > 8)
                         RowPgmSuccess = false;
                         BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                      }
                   } // end else for controller-based row does not match with Expected image
                } // end else controller-based row has bit(s) programmed


                if ( (WP || RP) && (RowPgmSuccess == true) ) {

                   RowImageFromRead.GetProtectBits(Technology, ParityBitsFromRead);
                   if (Technology == 8) {
                      WPFromRead = (strcmp(ParityBitsFromRead, "01") == 0) ? true : false;
                      RPFromRead = (strcmp(ParityBitsFromRead, "10") == 0) ? true : false;
                      RepairFromRead = (strcmp(ParityBitsFromRead, "11") == 0) ? 1 : 0;
                   }
                   else {
                      WPFromRead = (ParityBitsFromRead[0] == '1') ? true : false;
                      RPFromRead = (ParityBitsFromRead[1] == '1') ? true : false;
                      RepairFromRead = (ParityBitsFromRead[2] == '1') ? 1 : 0;
                   }

                   OrgRepairFromRead = RepairFromRead;
                   TotalRowAFUSE = RowAFUSE;
                   PreRPPgmGFUSE = RowImageFromRead.NumberOfFuse();

                   if (RP) {
                      if (Datalog) printf("\nRead-Protection (RP) Bit is set.\n"
                                          "Attempt to program RP Bit on ROW %d.\n", CurrentRow);
                      result = PgmParityBits(CurrentRow, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                                             InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                             WPFromRead, RP, OrgRepairFromRead,
                                             RowImageToWrite, RowImageFromRead,
                                             RowProgErrReg, RowReadAccReg, ASIC_Alert820);
                      RowImageFromRead.GetProtectBits(Technology, ParityBitsFromRead);
                      if (Technology == 8) {
                         WPFromRead = (strcmp(ParityBitsFromRead, "01") == 0) ? true : false;
                         RPFromRead = (strcmp(ParityBitsFromRead, "10") == 0) ? true : false;
                         RepairFromRead = (strcmp(ParityBitsFromRead, "11") == 0) ? 1 : 0;
                      }
                      else {
                         WPFromRead = (ParityBitsFromRead[0] == '1') ? true : false;
                         RPFromRead = (ParityBitsFromRead[1] == '1') ? true : false;
                         RepairFromRead = (ParityBitsFromRead[2] == '1') ? 1 : 0;
                      }
                      CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
                      TotalRowAFUSE = TotalRowAFUSE + RowAFUSE;

                      if (!result) {
                         // Check for the programmed RP bit
                         RowImageFromRead.PrintToStr(ReadImage);
                         if ( !RPFromRead && ((strspn(ReadImage,"0")) == strlen(ReadImage)) ) {
                            if (Datalog) printf("\tRP bit programmed on ROW %d. \n", CurrentRow);
                            RPBitSuccess = true;
                         } // end if ( !RPFromRead && ((strspn(ReadImage,"0")) == strlen(ReadImage)) )
                         else {
                            if (Datalog) printf("\tRP bit is not programmed on ROW %d. \n", CurrentRow);
                            RPBitSuccess = false;
                         }

                         if ( !RPBitSuccess && (RowRFUSE != 6) &&
                             ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed )  {
                            if (Datalog) printf("\n\tAttempt to program CRA RP bits on ROW %d.\n", CurrentRow);
                            PgmCRABitsRslt = PgmCRABits(CurrentRow, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                        InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                        RPCRAstr, RowImageToWrite, RowImageFromRead,
                                                        RowProgErrReg, RowReadAccReg);
                            RowCRAUsed = true;
                            if (PgmCRABitsRslt) {
                               if (Datalog) printf("\n\tSUCCESSFULLY PROGRAMMED CRA RP Bits on ROW %d.\n", CurrentRow);
                               RPBitSuccess = true;
                            } // end if PgmCRABitsRslt
                            else {
                               if (Datalog) printf("\n\tUNSUCCESSFULLY PROGRAMMED CRA RP Bits on ROW %d.\n", CurrentRow);
                               RPBitSuccess = false;
                            } // end if !PgmCRABitsRslt
                         } // end if ( !RPBitSuccess && (RowRFUSE != 6) && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed )
                      } // end if (!result)
                      else  RPBitSuccess = true;
                   } // end if (RP)

                   if (WP) {
                      if (Datalog) printf("\nWrite-Protection (WP) Bit is set.\n"
                                          "Attempt to program WP Bit on ROW %d.\n", CurrentRow);
                      result = PgmParityBits(CurrentRow, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                                             InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                             WP, RP, OrgRepairFromRead, 
                                             RowImageToWrite, RowImageFromRead, RowProgErrReg, RowReadAccReg, ASIC_Alert820);
                      CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
                      TotalRowAFUSE = TotalRowAFUSE + RowAFUSE;

                      if (!result) {
                         // Check for the programmed WP bit
                         if (RowRFUSE == 6) {
                            if (Datalog) printf("\tWP bit programmed on ROW %d. \n", CurrentRow);
                            WPBitSuccess = true;
                         } // end if (RowRFUSE == 6)
                         else {
                            if (Datalog) printf("\tWP bit is not programmed on ROW %d. \n", CurrentRow);
                            WPBitSuccess = false;
                         } // end if (RowRFUSE != 6)

                         if ( (RowRFUSE != 6) && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed ) {
                            if (Datalog) printf("\nAttempt to program CRA WP bits on ROW %d.\n", CurrentRow);
                            PgmCRABitsRslt = PgmCRABits(CurrentRow, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                        InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                        WPCRAstr, RowImageToWrite, RowImageFromRead,
                                                        RowProgErrReg, RowReadAccReg);
                            RowCRAUsed = true;
                            if (PgmCRABitsRslt) {
                               if (Datalog) printf("\n\tSUCCESSFULLY PROGRAMMED CRA WP Bits on ROW %d.\n", CurrentRow);
                               WPBitSuccess = true;
                            } // end if PgmCRABitsRslt
                            else {
                               if (Datalog) printf("\n\tUNSUCCESSFULLY PROGRAMMED CRA WP Bits on ROW %d.\n", CurrentRow);
                               WPBitSuccess = false;
                            } // end if !PgmCRABitsRslt
                         } // end if ( (RowRFUSE != 6) && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed )
                      } // end if (!result)
                   } // end if (WP)

                   RPProgrammed = RPBitSuccess;
                   TWPDLFFRow(RowImageToWrite, RowImageFromRead, WP, RP, OrgRepairFromRead, CurrentRow,
                              BlkNum, CtlrNum, TotalRowAFUSE, RowRFUSE, RepairedRowNum, Redun,
                              RPProgrammed, PreRPPgmGFUSE, Technology, Datalog, site);

                } // if ( (WP || RP) && (RowPgmSuccess == TRUE) )

                RowAddr = OrgRowAddr;

             } // end if (CntrlBasedRow) 
             else { // Not a CntrlBasedRow              

                OrgImageFromRead = RowImageFromRead;
                comp_result = RowImageToWrite.CompareImages(RowImageToWrite, RowImageFromRead, DEBUGPRINT);

                if (comp_result == -1) {
                   RowPgmSuccess = false;
                   if (!ReProg1to0) { 
                      if (Datalog) printf("\nRow %d has a blown bit that needs to be zero. ABORT RE-PROGRAM THIS ROW.\n", RowAddr);
                      BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                      continuetoprog = false;
                      RowAddr = OrgRowAddr;
                      continue;
                   } // end if (!ReProg1to0)
                   else { // ReProg1to0
                      continuetoprog = true;
                      if (Datalog) printf("\nRow %d has a blown bit that needs to be zero. Attempt to use Redundancy Row for repair...\n", RowAddr);

                      if ( (RepairBit == 1) && (RowPgmSuccess == false) ) {
                         if (Datalog) printf("\nDetermine the Controller-based Row.\n");
                         /* determine which controller-based row to be used for programming */
                         FindRepairRow(Technology, RowAddr, NumRepairRows, OddRepaired, EvenRepaired, BadRepRow, RepairRow);

                         // Program controller-based row
                         if (RepairRow != 0) {
                            FFOper.BuildRowBlockAddr(BlkNum, RepairRow);
                            FFOper.FuseFarmSet(Threads[Read_Mg1A], "Read_RowAddr", FFOper.RowBlockAddr, InPin);
                            FFOper.FuseFarmGet(Threads[Read_Mg1A], "Read_RowData", RowImageFromRead, OutPin, RepairRow, site);

                            // compare the image from the MG0 read to the Zero image.
                            ZeroImage.SetRowNum(RepairRow);
                            if (Datalog) printf("\nRow %d: Comparing Read Image of Controller-Based Row to Zero Image.\n", RepairRow);
                            comp_result = RowImageToWrite.CompareImages(ZeroImage, RowImageFromRead, Datalog);

                            // If the controller-based row contains all zeroes, begin to program this row
                            if ( comp_result == 0 ) {

                               // Program the Repair bit on the unsuccessfully programmed intended row
                               if (Technology == 8) {
                                  if ( !RowCRAUsed ) {
                                     if (Datalog) printf("\nAttempt to program CRA Repair bits on Row %d to indicate this row "
                                                         "was unsuccessfully programmed.\n", RowAddr);
                                     PgmCRABitsRslt = PgmCRABits(RowAddr, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                                 InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                                 RprBitCRAstr, RowImageToWrite, RowImageFromRead, 
                                                                 RowProgErrReg, RowReadAccReg);
                                     RowCRAUsed = true;                            
                                     if (PgmCRABitsRslt) {
                                        if (Datalog) printf("\nSUCCESSFULLY PROGRAMMED CRA String for Repair bit on ROW %d.\n", RowAddr);
                                        RprBitSuccess = true;
                                     } // end if PgmCRABitsRslt
                                     else {
                                        if (Datalog) printf("\nUNSUCCESSFULLY PROGRAMMED CRA String for Repair bit on ROW %d.\n", RowAddr);
                                        RprBitSuccess = false;
                                     } // end if !PgmCRABitsRslt
                                  } // end if ( !RowCRAUsed )
                               } // if (Technology == 8)
                               else { // if (Technology != 8)
                                  if (Datalog) printf("\nPROGRAM the Repair bit on Row %d to indicate this row "
                                                      "was unsuccessfully programmed.\n", RowAddr);
                                  RprBitSuccess = PgmParityBits(RowAddr, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                                InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                                false, false, RepairBit,
                                                                RowImageToWrite, RowImageFromRead, RowProgErrReg, RowReadAccReg, ASIC_Alert820);

                                  if ( !RprBitSuccess && ((Technology >= 2) && (Technology <= 7)) && !RowCRAUsed ) {
                                     if (Datalog) printf("\nAttempt to program CRA Repair bits on Row %d.\n", RowAddr);
                                     PgmCRABitsRslt = PgmCRABits(RowAddr, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                                 InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                                 RprBitCRAstr, RowImageToWrite, RowImageFromRead,
                                                                 RowProgErrReg, RowReadAccReg);
                                     RowCRAUsed = true;
                                     if (PgmCRABitsRslt) {
                                        if (Datalog) printf("\nSUCCESSFULLY PROGRAMMED CRA String for Repair bit on ROW %d.\n", RowAddr);
                                        RprBitSuccess = true;
                                     } // end if PgmCRABitsRslt
                                     else {
                                        if (Datalog) printf("\nUNSUCCESSFULLY PROGRAMMED CRA String for Repair bit on ROW %d.\n", RowAddr);
                                        RprBitSuccess = false;
                                     } // end if !PgmCRABitsRslt
                                  } // end if ( !RprBitSuccess && ((Technology >= 2) && (Technology <= 7)) && !RowCRAUsed )
                               } // if (Technology != 8)

                               CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
                               TWPDLFFRow(RowImageToWrite, RowImageFromRead, WP, RP, RepairBit, RowAddr,
                                          BlkNum, CtlrNum, RowAFUSE, RowRFUSE, RepairedRowNum, Redun,
                                          RPProgrammed, PreRPPgmGFUSE, Technology, Datalog, site);

                               if (RprBitSuccess) {
                                  if (Datalog) printf("\nProgramming the Controller-Based Row %d. \n", RepairRow);
                                  PgmFFRow(RepairRow, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                                           InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                           RowImageToWrite, RepairImageFromRead, RowProgErrReg, RowReadAccReg);
                                  RepairedRowNum++;
                                  CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
                                  TWPDLFFRow(RowImageToWrite, RepairImageFromRead, WP, RP, 0, RepairRow, BlkNum,
                                             CtlrNum, RowAFUSE, RowRFUSE, RepairedRowNum, Redun, RPProgrammed,
                                             PreRPPgmGFUSE, Technology, Datalog, site);

                                  //Compare the image blown on the controller-based row with the expected image.
                                  if (Datalog) printf("\nProgrammed Controller-Based Row %d. \n"
                                                      "Now, compare the Expected Image of Row %d "
                                                      "to Read Image of Row %d.\n", RepairRow, RowAddr, RepairRow);
                                  comp_result = RowImageToWrite.CompareImages(RowImageToWrite, RepairImageFromRead, Datalog);

                                  //If the result of the compare above does not reveal a match
                                  //then let's attempt using the FROM ROW 0
                                  if (comp_result != 0) {
                                     if (Datalog) printf("\nUNSUCCESSFULLY PROGRAMMED CONTROLLER-BASED ROW %d.\n", RepairRow);
                                     if ( Technology < 8 ) {
                                        if (Datalog) printf("Checking Availability of Row 0.\n");
                                        if (FFRedRowUsed[site] == 0 && EnableFFRedun) {
                                           result = PgmRow0nRedRow(RowAddr, BlkNum, CtlrNum, EnableFFRedun,
                                                                   Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                                   InPin, OutPin, VddPin, VppPin, Datalog,
                                                                   Technology, RowCRAUsed, site,
                                                                   RowImageToWrite, RowImageFromRead,
                                                                   RowProgErrReg, RowReadAccReg, Redun,
                                                                   FFRedRowUsed[site], Row0RepSuccess, RepairedRowNum, ASIC_Alert820);
                                           if (result) {
                                              RowPgmSuccess = true;
                                              CurrentRow = RowAddr;
                                              BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                                           } // end if (result)
                                           else { // (!result)
                                              RowPgmSuccess = false;
                                              BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                                           } // (!result)
                                        }  // if (FFRedRowUsed[site] == 0 && EnableFFRedun)
                                        else {  // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                                           if (Datalog) printf("\nRow 0 has already been used OR EnableFFRedun argument is false.\n");
                                           RowPgmSuccess = false;
                                           RprBitSuccess = false;
                                           BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                                        } // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                                     } // if ( Technology < 8 )
                                     else {  // if ( Technology > 8 )
                                        RowPgmSuccess = false;
                                        RprBitSuccess = false;
                                        BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                                     } // if ( Technology > 8 )
                                  } // if (comp_result != 0) 
                                  else { // (comp_result == 0)
                                     if (Datalog) printf("\nSUCCESSFULLY PROGRAMMED CONTROLLER-BASED ROW %d.\n", RepairRow);
                                     RepairedRowNum++;
                                     RowPgmSuccess = true;
                                     CurrentRow = RepairRow;
                                     RowImageFromRead = RepairImageFromRead;
                                     BlockImageToWrite.UpdateFinalString(RepairImageFromRead, Datalog);
                                  } // end (comp_result == 0)
                               } // if (RprBitSuccess)
                               else { // !RprBitSuccess
                                  if (Technology < 8) {
                                     if (Datalog) printf("\nProceed to Checking Availability of Row 0. \n");
                                     if (FFRedRowUsed[site] == 0 && EnableFFRedun) {
                                        result = PgmRow0nRedRow(RowAddr, BlkNum, CtlrNum, EnableFFRedun,
                                                                Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                                InPin, OutPin, VddPin, VppPin, Datalog,
                                                                Technology, RowCRAUsed, site,
                                                                RowImageToWrite, RowImageFromRead, RowProgErrReg, RowReadAccReg,
                                                                Redun, FFRedRowUsed[site], Row0RepSuccess, RepairedRowNum, ASIC_Alert820);
                                        if (result) {
                                           if (Datalog) printf("SUCCESSFULLY PROGRAMMED ROW %d.\n", RowAddr);
                                           RowPgmSuccess = true;
                                           CurrentRow = RowAddr;
                                           BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                                        } // end if (result)
                                        else { // (!result)
                                           BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                                        } // (!result)
                                     }  // if (FFRedRowUsed[site] == 0 && EnableFFRedun)
                                     else {  // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                                        if (Datalog) printf("\nRow 0 has already been used OR EnableFFRedun argument is false.\n");
                                        RowPgmSuccess = false;
                                        RprBitSuccess = false;
                                        BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                                     } // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                                  } // end if (Technology < 8)
                                  else {  // if (Technology > 8)
                                     RowPgmSuccess = false;
                                     RprBitSuccess = false;
                                     BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                                  } // if (Technology > 8)
                               }  // !RprBitSuccess
                            } // end controller-based row = zeroimage
                            else { // controller-based row != ZeroImage
                               if (Datalog) printf("\nCONTROLLER-BASED ROW %d has programmed bit(s).\n", RepairRow);
                               if (Technology < 8) {
                                  if (Datalog) printf("  Checking Availability of Row 0.\n");
                                  if (FFRedRowUsed[site] == 0 && EnableFFRedun) {
                                     result = PgmRow0nRedRow(RowAddr, BlkNum, CtlrNum, EnableFFRedun,
                                                             Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                             InPin, OutPin, VddPin, VppPin, Datalog,
                                                             Technology, RowCRAUsed, site,
                                                             RowImageToWrite, RowImageFromRead, RowProgErrReg, RowReadAccReg,
                                                             Redun, FFRedRowUsed[site], Row0RepSuccess, RepairedRowNum, ASIC_Alert820);
                                     if (result) {
                                        if (Datalog) printf("SUCCESSFULLY PROGRAMMED ROW %d.\n", RowAddr);
                                        RowPgmSuccess = true;
                                        CurrentRow = RowAddr;
                                        BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                                     } // end if (result)
                                     else { // (!result)
                                        RowPgmSuccess = false;
                                        BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                                     } // (!result)
                                  }  // if (FFRedRowUsed[site] == 0 && EnableFFRedun)
                                  else {  // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                                     if (Datalog) printf("\nRow 0 has already been used OR EnableFFRedun argument is false.\n");
                                     RowPgmSuccess = false;
                                     RprBitSuccess = false;
                                     BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                                  } // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                               } // if (Technology < 8) 
                               else {  // if (Technology > 8) 
                                  RowPgmSuccess = false;
                                  RprBitSuccess = false;
                                  BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                               } // if (Technology > 8)
                            } // end controller-based row != ZeroImage
                         } // end If Repair Row is a controller-based row
                         else { // use Row 0 as a repair row
                            if (Technology < 8) {
                               if (Datalog) printf("\nRepair Row is Active Redundant Row.  "
                                                   "Checking Availability of Row 0.\n");
                               if (FFRedRowUsed[site] == 0 && EnableFFRedun) {
                                  result = PgmRow0nRedRow(RowAddr, BlkNum, CtlrNum, EnableFFRedun,
                                                          Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                          InPin, OutPin, VddPin, VppPin, Datalog,
                                                          Technology, RowCRAUsed, site,
                                                          RowImageToWrite, RowImageFromRead, RowProgErrReg, RowReadAccReg,
                                                          Redun, FFRedRowUsed[site], Row0RepSuccess, RepairedRowNum, ASIC_Alert820);
                                  if (result) {
                                     if (Datalog) printf("SUCCESSFULLY PROGRAMMED ROW %d.\n", RowAddr);
                                     RowPgmSuccess = true;
                                     CurrentRow = RowAddr;
                                     BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                                  } // end if (result)
                                  else { // (!result)
                                     RowPgmSuccess = false;
                                     BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                                  } // (!result)
                               }  // if (FFRedRowUsed[site] == 0 && EnableFFRedun)
                               else {  // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                                  if (Datalog) printf("\nRow 0 has already been used OR EnableFFRedun argument is false.\n");
                                  RowPgmSuccess = false;
                                  RprBitSuccess = false;
                                  BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                               } // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                            } // end if (Technology < 8)
                            else {  // if (Technology > 8)
                               RowPgmSuccess = false;
                               RprBitSuccess = false;
                               BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                            } // if (Technology > 8)
                         } // end Use Row 0 as a repair row
                      } // end if ( (RepairBit == 1) && (RowPgmSuccess == false) )

                      if ( (RepairBit != 1) && (RowPgmSuccess == false) ) { // Row 0 is Active Redundant Row
                         if (Technology < 8) {
                            if (Datalog) printf("\nRepair Bit is not set.  Proceed to Checking Availability of Row 0.\n");
                            if (FFRedRowUsed[site] == 0 && EnableFFRedun) {
                               result = PgmRow0nRedRow(RowAddr, BlkNum, CtlrNum, EnableFFRedun,
                                                       Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                       InPin, OutPin, VddPin, VppPin, Datalog,
                                                       Technology, RowCRAUsed, site,
                                                       RowImageToWrite, RowImageFromRead, RowProgErrReg, RowReadAccReg,
                                                       Redun, FFRedRowUsed[site], Row0RepSuccess, RepairedRowNum, ASIC_Alert820);
                               if (result) {
                                  if (Datalog) printf("SUCCESSFULLY PROGRAMMED ROW %d.\n", RowAddr);
                                  RowPgmSuccess = true;
                                  CurrentRow = RowAddr;
                                  BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                               } // end if (result)
                               else { // (!result)
                                  RowPgmSuccess = false;
                                  BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                               } // (!result)
                            }  // if (FFRedRowUsed[site] == 0 && EnableFFRedun)
                            else {  // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                               if (Datalog) printf("\nRow 0 has already been used OR EnableFFRedun argument is false.\n");
                               RprBitSuccess = false;
                               RowPgmSuccess = false;
                               BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                            } // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                         } // end if (Technology < 8)
                         else {  // if (Technology > 8) 
                            RowPgmSuccess = false;
                            RprBitSuccess = false;
                            BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                         } // if (Technology > 8)
                      } // end ( (RepairBit != 1) && (RowPgmSuccess == false) ) --> Row 0 is holding the address of the Active Redundant Row


                      if ( (WP || RP) && (RowPgmSuccess == true) ) {

                         RowImageFromRead.GetProtectBits(Technology, ParityBitsFromRead);
                         if (Technology == 8) {
                            WPFromRead = (strcmp(ParityBitsFromRead, "01") == 0) ? true : false;
                            RPFromRead = (strcmp(ParityBitsFromRead, "10") == 0) ? true : false;
                            RepairFromRead = (strcmp(ParityBitsFromRead, "11") == 0) ? 1 : 0;
                         }
                         else {
                            WPFromRead = (ParityBitsFromRead[0] == '1') ? true : false;
                            RPFromRead = (ParityBitsFromRead[1] == '1') ? true : false;
                            RepairFromRead = (ParityBitsFromRead[2] == '1') ? 1 : 0;
                         }
                         OrgRepairFromRead = RepairFromRead;
                         TotalRowAFUSE = RowAFUSE;
                         PreRPPgmGFUSE = RowImageFromRead.NumberOfFuse();

                         if (RP) {
                            if (Datalog) printf("\nRead-Protection (RP) Bit is set.\n"
                                                "Attempt to program RP Bit on ROW %d.\n", CurrentRow);
                            result = PgmParityBits(CurrentRow, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                   InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                   WPFromRead, RP, OrgRepairFromRead,
                                                   RowImageToWrite, RowImageFromRead,
                                                   RowProgErrReg, RowReadAccReg, ASIC_Alert820);
                            RowImageFromRead.GetProtectBits(Technology, ParityBitsFromRead);
                            CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
                            TotalRowAFUSE = TotalRowAFUSE + RowAFUSE;

                            if (!result) {
                               // Check for the programmed RP bit
                               RowImageFromRead.PrintToStr(ReadImage);
                               if ( !RPFromRead && ((strspn(ReadImage,"0")) == strlen(ReadImage)) ) {
                                  if (Datalog) printf("\tRP bit programmed on ROW %d. \n", CurrentRow);
                                  RPBitSuccess = true;
                               } // end if ( !RPFromRead && ((strspn(ReadImage,"0")) == strlen(ReadImage)) )
                               else {
                                  if (Datalog) printf("\tRP bit is not programmed on ROW %d. \n", CurrentRow);
                                  RPBitSuccess = false;
                               }

                               if ( !RPBitSuccess && (RowRFUSE != 6) &&
                                   ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed )  {
                                  if (Datalog) printf("\n\tAttempt to program CRA RP bits on ROW %d.\n", CurrentRow);
                                  PgmCRABitsRslt = PgmCRABits(CurrentRow, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                              InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                              RPCRAstr, RowImageToWrite, RowImageFromRead,
                                                              RowProgErrReg, RowReadAccReg);
                                  RowCRAUsed = true;
                                  if (PgmCRABitsRslt) {
                                     if (Datalog) printf("\n\tSUCCESSFULLY PROGRAMMED CRA RP Bits on ROW %d.\n", CurrentRow);
                                     RPBitSuccess = true;
                                  } // end if PgmCRABitsRslt
                                  else {
                                     if (Datalog) printf("\n\tUNSUCCESSFULLY PROGRAMMED CRA RP Bits on ROW %d.\n", CurrentRow);
                                     RPBitSuccess = false;
                                  } // end if !PgmCRABitsRslt
                               } // end if ( !RPBitSuccess && (RowRFUSE != 6) && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed )
                            } // end if (!result)
                            else RPBitSuccess = true;
                         } // end if (RP)

                         if (WP) {
                            if (Datalog) printf("\nWrite-Protection (WP) Bit is set.\n"
                                                "Attempt to program WP Bit on ROW %d.\n", CurrentRow);
                            result = PgmParityBits(CurrentRow, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                   InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                   WP, RP, OrgRepairFromRead,
                                                   RowImageToWrite, RowImageFromRead, RowProgErrReg, RowReadAccReg, ASIC_Alert820);
                            CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
                            TotalRowAFUSE = TotalRowAFUSE + RowAFUSE;

                            if (!result) {
                               // Check for the programmed WP bit
                               if (RowRFUSE == 6) {
                                  if (Datalog) printf("\tWP bit programmed on ROW %d. \n", CurrentRow);
                                  WPBitSuccess = true;
                               } 
                               else {
                                  if (Datalog) printf("\tWP bit is not programmed on ROW %d. \n", CurrentRow);
                                  WPBitSuccess = false;
                               }

                               if ( (RowRFUSE != 6) && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed ) {
                                  if (Datalog) printf("\nAttempt to program CRA WP bits on ROW %d.\n", CurrentRow);
                                  PgmCRABitsRslt = PgmCRABits(CurrentRow, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                              InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                              WPCRAstr, RowImageToWrite, RowImageFromRead,
                                                              RowProgErrReg, RowReadAccReg);
                                  RowCRAUsed = true;
                                  if (PgmCRABitsRslt) {
                                     if (Datalog) printf("\n\tSUCCESSFULLY PROGRAMMED CRA WP Bits on ROW %d.\n", CurrentRow);
                                     WPBitSuccess = true;
                                  } // end if PgmCRABitsRslt
                                  else {
                                     if (Datalog) printf("\n\tUNSUCCESSFULLY PROGRAMMED CRA WP Bits on ROW %d.\n", CurrentRow);
                                     WPBitSuccess = false;
                                  } // end if !PgmCRABitsRslt
                               } // end if ( (RowRFUSE != 6) && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed )
                            } // end if (!result)
                         } // end if (WP)

                         RPProgrammed = RPBitSuccess;
                         TWPDLFFRow(RowImageToWrite, RowImageFromRead, WP, RP, OrgRepairFromRead, CurrentRow,
                                    BlkNum, CtlrNum, TotalRowAFUSE, RowRFUSE, RepairedRowNum, Redun,
                                    RPProgrammed, PreRPPgmGFUSE, Technology, Datalog, site);

                      } // if ( (WP || RP) && (RowPgmSuccess == true) )

                      RowAddr = OrgRowAddr;

                   } // end if (ReProg1to0) 

                } // end if (comp_result == -1)
                else if (comp_result == 0) {

                   if (Datalog) printf("\nRow %d: Data bits on this row has already been programmed properly.\n",RowAddr);
                   RowPgmSuccess = true;
                   BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);

                   RowImageFromRead.GetProtectBits(Technology, ParityBitsFromRead);
                   if (Technology == 8) {
                      WPFromRead = (strcmp(ParityBitsFromRead, "01") == 0) ? true : false;
                      RPFromRead = (strcmp(ParityBitsFromRead, "10") == 0) ? true : false;
                      RepairFromRead = (strcmp(ParityBitsFromRead, "11") == 0) ? 1 : 0;
                   }
                   else {
                      WPFromRead = (ParityBitsFromRead[0] == '1') ? true : false;
                      RPFromRead = (ParityBitsFromRead[1] == '1') ? true : false;
                      RepairFromRead = (ParityBitsFromRead[2] == '1') ? 1 : 0;
                   }

                   OrgRepairFromRead = RepairFromRead;
                   PreRPPgmGFUSE = RowImageFromRead.NumberOfFuse();
 
                   if ((WPBitFailCnt == 0) && (RPBitFailCnt > 0)) {
                      if (WPProgrammed) {
                         if (Datalog) printf("\nWP Bit is programmed on ROW %d. "
                                             "No other programming will be done on this row.\n", RowAddr);
                         RPBitSuccess = false;
                         continue;
                      } // end if (WPProgrammed)
                      else { //  if (!WPProgrammed) & RP bit is set -> program RP bit
                         if ( RP && (RPProgrammed == false) ) {
                            if (Datalog) printf("\nRead-Protection (RP) Bit is set.\n"
                                                "Attempt to program RP Bit on ROW %d.\n", RowAddr);
                            RPBitSuccess = PgmParityBits(RowAddr, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                         InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                         WPFromRead, RP, OrgRepairFromRead,
                                                         RowImageToWrite, RowImageFromRead,
                                                         RowProgErrReg, RowReadAccReg, ASIC_Alert820);
                            CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
                            if ( !RPBitSuccess && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed ) {
                               if (Datalog) printf("\n\tAttempt to program CRA RP bits on ROW %d.\n", RowAddr);

                               PgmCRABitsRslt = PgmCRABits(RowAddr, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                           InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                           RPCRAstr, RowImageToWrite, RowImageFromRead,
                                                           RowProgErrReg, RowReadAccReg);
                               RowCRAUsed = true;
                               if (PgmCRABitsRslt) {
                                  if (Datalog) printf("\n\tSUCCESSFULLY PROGRAMMED CRA RP Bits on ROW %d.\n", RowAddr);
                                  RPBitSuccess = true;
                               } // end if PgmCRABitsRslt
                               else {
                                  if (Datalog) printf("\n\tUNSUCCESSFULLY PROGRAMMED CRA RP Bits on ROW %d.\n", RowAddr);
                                  RPBitSuccess = false;
                               } // end if !PgmCRABitsRslt
                            } // if ( !RPBitSuccess && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed )
 
                            RPProgrammed = RPBitSuccess;

                            RowImageFromRead.GetProtectBits(Technology, ParityBitsFromRead);
                            if (Technology == 8) {
                               WPFromRead = (strcmp(ParityBitsFromRead, "01") == 0) ? true : false;
                               RPFromRead = (strcmp(ParityBitsFromRead, "10") == 0) ? true : false;
                               RepairFromRead = (strcmp(ParityBitsFromRead, "11") == 0) ? 1 : 0;
                            }
                            else {
                               WPFromRead = (ParityBitsFromRead[0] == '1') ? true : false;
                               RPFromRead = (ParityBitsFromRead[1] == '1') ? true : false;
                               RepairFromRead = (ParityBitsFromRead[2] == '1') ? 1 : 0;
                            }

                            TWPDLFFRow(RowImageToWrite, RowImageFromRead, WPFromRead, RP, OrgRepairFromRead, RowAddr,
                                       BlkNum, CtlrNum, RowAFUSE, RowRFUSE, RepairedRowNum, Redun, RPProgrammed,
                                       PreRPPgmGFUSE, Technology, Datalog, site);

                         } // end if ( RP && (RPProgrammed == false) )
                      } // end if (!WPFromRead)
                   } // end if ( (WPBitFailCnt == 0) && (RPBitFailCnt > 0) )

                   if ((WPBitFailCnt > 0) && (RPBitFailCnt == 0)) {
                      if (WPProgrammed) {
                         if (Datalog) printf("\nWP Bit is programmed on ROW %d. "
                                             "No other programming will be done on this row.\n", RowAddr);
                         continue;
                      } // end if (WPProgrammed)
                      else { // if (!WPProgrammed)
                         if (WP) {
                            // Program WP Bit
                            if (Datalog) printf("\nWrite-Protection (WP) Bit is set.\n"
                                                "Attempt to program WP Bit on ROW %d.\n", RowAddr);
                            RowImageFromRead.GetProtectBits(Technology, ParityBitsFromRead);
                            if (Technology == 8) {
                               WPFromRead = (strcmp(ParityBitsFromRead, "01") == 0) ? true : false;
                               RPFromRead = (strcmp(ParityBitsFromRead, "10") == 0) ? true : false;
                               RepairFromRead = (strcmp(ParityBitsFromRead, "11") == 0) ? 1 : 0;
                            }
                            else {
                               WPFromRead = (ParityBitsFromRead[0] == '1') ? true : false;
                               RPFromRead = (ParityBitsFromRead[1] == '1') ? true : false;
                               RepairFromRead = (ParityBitsFromRead[2] == '1') ? 1 : 0;
                            }

                            WPBitSuccess = PgmParityBits(RowAddr, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                         InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                         WP, RPFromRead, RepairFromRead,
                                                         RowImageToWrite, RowImageFromRead, RowProgErrReg, RowReadAccReg, ASIC_Alert820);
                            CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
                            if ( !WPBitSuccess && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed ) {
                               if (Datalog) printf("\nAttempt to program CRA WP bits on ROW %d.\n", RowAddr);
                               PgmCRABitsRslt = PgmCRABits(RowAddr, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                           InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                           WPCRAstr, RowImageToWrite, RowImageFromRead,
                                                           RowProgErrReg, RowReadAccReg);
                               RowImageFromRead.GetProtectBits(Technology, ParityBitsFromRead);
                               if (Technology == 8) {
                                  WPFromRead = (strcmp(ParityBitsFromRead, "01") == 0) ? true : false;
                                  RPFromRead = (strcmp(ParityBitsFromRead, "10") == 0) ? true : false;
                                  RepairFromRead = (strcmp(ParityBitsFromRead, "11") == 0) ? 1 : 0;
                               }
                               else {
                                  WPFromRead = (ParityBitsFromRead[0] == '1') ? true : false;
                                  RPFromRead = (ParityBitsFromRead[1] == '1') ? true : false;
                                  RepairFromRead = (ParityBitsFromRead[2] == '1') ? 1 : 0;
                               }
                               RowCRAUsed = true;
                               if (PgmCRABitsRslt) {
                                  if (Datalog) printf("\n\tSUCCESSFULLY PROGRAMMED CRA WP Bits on ROW %d.\n", RowAddr);
                                  WPBitSuccess = true;
                               } // end if (PgmCRABitsRslt)
                               else {
                                  if (Datalog) printf("\n\tUNSUCCESSFULLY PROGRAMMED CRA WP Bits on ROW %d.\n", RowAddr);
                                  WPBitSuccess = false;
                               } // end if (!PgmCRABitsRslt)
                            } // end if ( ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed )

                            TWPDLFFRow(RowImageToWrite, RowImageFromRead, WP, RPFromRead, OrgRepairFromRead, RowAddr,
                                       BlkNum, CtlrNum, RowAFUSE, RowRFUSE, RepairedRowNum, Redun,
                                       RPProgrammed, PreRPPgmGFUSE, Technology, Datalog, site);
                         } // end if (WP)
                      } // end else (!WPProgrammed)
                   } // end if ((WPBitFailCnt > 0) && (RPBitFailCnt == 0))

                   if ( (WPBitFailCnt > 0) && (RPBitFailCnt > 0) ) {
                      if (WPProgrammed) {
                         if (Datalog) printf("\nWP Bit is programmed on ROW %d. "
                                             "No other programming will be done on this row.\n", RowAddr);
                         RPBitSuccess = false;
                         continue;
                      } // end if (WPProgrammed)
                      else { // if (!WPProgrammed) && (RP & WP) bits are set -> program RP bit, then program WP bit
                         if ( RP && (RPProgrammed == false) ) {
                            // program RP bit
                            if (Datalog) printf("\nRead-Protection (RP) Bit is set.\n"
                                                "Attempt to program RP Bit on ROW %d.\n", RowAddr);
                            RPBitSuccess = PgmParityBits(RowAddr, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                         InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                         WPFromRead, RP, OrgRepairFromRead,
                                                         RowImageToWrite, RowImageFromRead,
                                                         RowProgErrReg, RowReadAccReg, ASIC_Alert820);
                            CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
                            TotalRowAFUSE = TotalRowAFUSE + RowAFUSE;

                            if ( !RPBitSuccess && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed ) {
                               if (Datalog) printf("\n\tAttempt to program CRA RP bits on ROW %d.\n", RowAddr);
                               PgmCRABitsRslt = PgmCRABits(RowAddr, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                           InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                           RPCRAstr, RowImageToWrite, RowImageFromRead,
                                                           RowProgErrReg, RowReadAccReg);
                               RowCRAUsed = true;
                               if (PgmCRABitsRslt) {
                                  if (Datalog) printf("\n\tSUCCESSFULLY PROGRAMMED CRA RP Bits on ROW %d.\n", RowAddr);
                                  RPBitSuccess = true;
                               } // end if PgmCRABitsRslt
                               else {
                                  if (Datalog) printf("\n\tUNSUCCESSFULLY PROGRAMMED CRA RP Bits on ROW %d.\n", RowAddr);
                                  RPBitSuccess = false;
                               } // end if (!PgmCRABitsRslt)
                            } // end if ( !RPBitSuccess && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed )

                         } // end if ( RP && (RPProgrammed == false) )

                         // Program WP Bit
                         if (WP) {
                            if (Datalog) printf("\nWrite-Protection (WP) Bit is set.\n"
                                                "Attempt to program WP Bit on ROW %d.\n", RowAddr);
                            WPBitSuccess = PgmParityBits(RowAddr, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                         InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                         WP, RP, OrgRepairFromRead,
                                                         RowImageToWrite, RowImageFromRead,
                                                         RowProgErrReg, RowReadAccReg, ASIC_Alert820);
                            CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
                            TotalRowAFUSE = TotalRowAFUSE + RowAFUSE;
                            if ( !WPBitSuccess && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed ) {
                               if (Datalog) printf("\nAttempt to program CRA WP bits on ROW %d.\n", RowAddr);
                               PgmCRABitsRslt = PgmCRABits(RowAddr, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                           InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                           WPCRAstr, RowImageToWrite, RowImageFromRead,
                                                           RowProgErrReg, RowReadAccReg);
                               RowCRAUsed = true;
                               if (PgmCRABitsRslt) {
                                  if (Datalog) printf("\n\tSUCCESSFULLY PROGRAMMED CRA WP Bits on ROW %d.\n", RowAddr);
                                  WPBitSuccess = true;
                               } // end if (PgmCRABitsRslt)
                               else {
                                  if (Datalog) printf("\n\tUNSUCCESSFULLY PROGRAMMED CRA WP Bits on ROW %d.\n", RowAddr);
                                  WPBitSuccess = false;
                               } // end if (!PgmCRABitsRslt)
                            } // end if ( !WPBitSuccess && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed )
                         } // end if (WP)
 
                         RPProgrammed = RPBitSuccess;
                         TWPDLFFRow(RowImageToWrite, RowImageFromRead, WP, RP, OrgRepairFromRead, RowAddr,
                                    BlkNum, CtlrNum, TotalRowAFUSE, RowRFUSE, RepairedRowNum, Redun,
                                    RPProgrammed, PreRPPgmGFUSE, Technology, Datalog, site);

                      } // end if (!WPProgrammed) & RP & WP bits are set -> program RP bit, then program WP bit
                   } // end if ((WPBitFailCnt > 0) && (RPBitFailCnt > 0))

                   RowAddr = OrgRowAddr;

                } // end if (comp_result == 0)
                else { // if (comp_result != 0)

                   if (Datalog) printf("\nROW %d: This row qualifies for re-programming.  ATTEMPT TO RE-PROGRAM.\n", RowAddr);

                   if (WPProgrammed) {
                      if (Datalog) printf("\nWP Bit is programmed on ROW %d. "
                                          "No other programming will be done on this row.\n", RowAddr);
                      RowPgmSuccess = false;
                      BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                      continue;
                   } // end if (WPProgrammed)
                   else { // if (!WPProgrammed)
                       if( (Technology == 6 or Technology == 7) and ASIC_Alert820 ) {
                           if (Datalog) {
                               printf("\nMasking data to prevent re-programming of programmed bits.\n");
                               printf("Using the folowing to program:");
                               MaskImage.Print((const char*)buff); 
                           }
                           PgmFFRow(RowAddr, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A], InPin, OutPin,
                                    VddPin, VppPin, Datalog, Technology, site,
                                    MaskImage, OrgImageFromRead, OrgRowProgErrReg, OrgRowReadAccReg, ASIC_Alert820);
                               //compare OrgImageFromRead to orig RowImageToWrite
                               //if match and OrgRowProgErrReg = 7 set OrgRowProgErrReg to 0
                           if( RowImageToWrite.CompareImages(RowImageToWrite, OrgImageFromRead, Datalog) == 0) {
                               char ProgErr[33] = "";
                               StringS ProgErrStr("");
                               int ErrEnd = 4;   int ErrStart = 0;
                               OrgRowProgErrReg.PrintToStr(ProgErr);
                               for (int bitcntr = ErrEnd; bitcntr >= ErrStart; bitcntr--){
			           if(ProgErr[bitcntr]=='0')
				      ProgErrStr += "0";
				   else
				      ProgErrStr += "1";                                   
			       }              
                               if( strcmp(ProgErrStr,"00111") == 0 )
                                   OrgRowProgErrReg.Set(0);
                           }
                       } else {
                           PgmFFRow(RowAddr, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A], InPin, OutPin,
                                    VddPin, VppPin, Datalog, Technology, site,
                                    RowImageToWrite, OrgImageFromRead, OrgRowProgErrReg, OrgRowReadAccReg);
                       }
                       CalErrAccum(OrgRowProgErrReg, OrgRowReadAccReg, Technology, RowAFUSE, RowRFUSE);

                      RowImageFromRead.GetProtectBits(Technology, ParityBitsFromRead);
                      if (Technology == 8) {
                         WPFromRead = (strcmp(ParityBitsFromRead, "01") == 0) ? true : false;
                         RPFromRead = (strcmp(ParityBitsFromRead, "10") == 0) ? true : false;
                         RepairFromRead = (strcmp(ParityBitsFromRead, "11") == 0) ? 1 : 0;
                      }
                      else {
                         WPFromRead = (ParityBitsFromRead[0] == '1') ? true : false;
                         RPFromRead = (ParityBitsFromRead[1] == '1') ? true : false;
                         RepairFromRead = (ParityBitsFromRead[2] == '1') ? 1 : 0;
                      }

                      TWPDLFFRow(RowImageToWrite, OrgImageFromRead, WP, RP, RepairProgrammed, RowAddr, 
                                 BlkNum, CtlrNum, RowAFUSE, RowRFUSE, RepairedRowNum, Redun, RPProgrammed,
                                 PreRPPgmGFUSE, Technology, Datalog, site);

                      //Compare the image blown with the image we wanted to blow.  May need to repair
                      if (Datalog) printf("\nPROGRAMMED ROW %d.  Now, compare the Expected Image of Row %d "
                                          "to Read Image of Row %d.\n", RowAddr, RowAddr, RowAddr);
                      comp_result = RowImageToWrite.CompareImages(RowImageToWrite, OrgImageFromRead, Datalog);
                   } // if (!WPProgrammed)

                   // Read image from Intended Row image != to the Expected image
                   if (comp_result != 0) {

                      if (Datalog) printf("\nUNSUCCESSFULLY PROGRAMMED ROW %d. \n",RowAddr);

                      if ( (Technology >= 2) && (Technology <= 8) && !RowCRAUsed ) {
                         if (Datalog) printf("\nAttempt to program CRA bits to repair Row %d.\n", RowAddr);
                         IncrementalImage.UpdateWriteImage(RowImageToWrite, OrgImageFromRead);
                         CalCRARslt = CalCRAStr(IncrementalImage, CRAString, Technology, ASIC_Alert820);
                         if (CalCRARslt) {
                            PgmCRABitsRslt = PgmCRABits(RowAddr, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                        InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                        CRAString, RowImageToWrite, RowImageFromRead,
                                                        RowProgErrReg, RowReadAccReg);
                            RowCRAUsed = true;
                            if (PgmCRABitsRslt) {
                               if (Datalog) printf("\nProgrammed CRA bits on Row %d.  Now, compare the Expected Image "
                                                   "of Row %d to Read Image of Row %d.\n", RowAddr, RowAddr, RowAddr);
                               comp_result = RowImageToWrite.CompareImages(RowImageToWrite, RowImageFromRead, Datalog);
                               if (comp_result == 0) {
                                  if (Datalog) printf("\nSUCCESSFULLY PROGRAMMED CRA bits on ROW %d. \n"
                                  "\nSUCCESSFULLY PROGRAMMED ROW %d.\n", RowAddr, RowAddr);
                                  CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
                                  TWPDLFFRow(RowImageToWrite, RowImageFromRead, WP, RP, RepairFromRead, RowAddr, BlkNum,
                                             CtlrNum, RowAFUSE, RowRFUSE, RepairedRowNum, Redun, RPProgrammed,
                                             PreRPPgmGFUSE, Technology, Datalog, site);
                                  RowPgmSuccess = true;
                                  CurrentRow = RowAddr;
                                  BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                               } // end if (comp_result == 0)
                               else  // if (comp_result !=0)
                                   if (Datalog) printf("\nUNSUCCESSFULLY PROGRAMMED CRA bits on ROW %d. \n", RowAddr);
                            } // end if (PgmCRABitsRslt)
                         } // end if (CalCRARslt)
                      } // end if ( (Technology >= 2) && (Technology <= 8) && !RowCRAUsed )

                      if ( (RepairBit == 1) && (RowPgmSuccess == false) ) {
                         if (Datalog) printf("\nDetermine the Controller-based Row.\n");

                         /* determine which controller-based row to be used for programming */
                         FindRepairRow(Technology, RowAddr, NumRepairRows, OddRepaired, EvenRepaired, BadRepRow, RepairRow);

                         // Program controller-based row
                         if (RepairRow != 0) {
                            FFOper.BuildRowBlockAddr(BlkNum, RepairRow);
                            FFOper.FuseFarmSet(Threads[Read_Mg1A], "Read_RowAddr", FFOper.RowBlockAddr, InPin);
                            FFOper.FuseFarmGet(Threads[Read_Mg1A], "Read_RowData", RowImageFromRead, OutPin, RepairRow, site);

                            // compare the image from the MG0 read to the Zero image.
                            ZeroImage.SetRowNum(RepairRow);
                            if (Datalog) printf("\nRow %d: Comparing Read Image of Controller-Based Row to Zero Image.\n", RepairRow);
                            comp_result = RowImageToWrite.CompareImages(ZeroImage, RowImageFromRead, Datalog);

                            // If the controller-based row contains all zeroes, begin to program this row
                            if ( comp_result == 0 ) {

                               // Program the Repair bit on the unsuccessfully programmed intended row
                               if (Technology == 8) {
                                  if ( !RowCRAUsed ) {
                                     if (Datalog) printf("\nAttempt to program CRA Repair bits on Row %d to indicate this row "
                                                         "was unsuccessfully programmed.\n", RowAddr);
                                     PgmCRABitsRslt = PgmCRABits(RowAddr, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                                 InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                                 RprBitCRAstr, RowImageToWrite, RowImageFromRead, 
                                                                 RowProgErrReg, RowReadAccReg);
                                     RowCRAUsed = true;                            
                                     if (PgmCRABitsRslt) {
                                        if (Datalog) printf("\nSUCCESSFULLY PROGRAMMED CRA String for Repair bit on ROW %d.\n", RowAddr);
                                        RprBitSuccess = true;
                                     } // end if comp_result
                                     else {
                                        if (Datalog) printf("\nUNSUCCESSFULLY PROGRAMMED CRA String for Repair bit on ROW %d.\n", RowAddr);
                                        RprBitSuccess = false;
                                     } // end if PgmCRABitsRslt
                                  } // end if ( !RowCRAUsed )
                               } // if (Technology == 8)
                               else { // if (Technology != 8)
                                  if (Datalog) printf("\nPROGRAM the Repair bit on Row %d to indicate this row "
                                                      "was unsuccessfully programmed.\n", RowAddr);
                                  RprBitSuccess = PgmParityBits(RowAddr, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                                InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                                false, false, RepairBit,
                                                                RowImageToWrite, RowImageFromRead,
                                                                RowProgErrReg, RowReadAccReg, ASIC_Alert820);
                                  if ( !RprBitSuccess && ((Technology >= 2) && (Technology <= 7)) && !RowCRAUsed ) {
                                     if (Datalog) printf("\nAttempt to program CRA Repair bits on Row %d.\n", RowAddr);
                                     PgmCRABitsRslt = PgmCRABits(RowAddr, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                                 InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                                 RprBitCRAstr, RowImageToWrite, RowImageFromRead,
                                                                 RowProgErrReg, RowReadAccReg);
                                     RowCRAUsed = true;
                                     if (PgmCRABitsRslt) {
                                        if (Datalog) printf("\nSUCCESSFULLY PROGRAMMED CRA String for Repair bit on ROW %d.\n", RowAddr);
                                        RprBitSuccess = true;
                                     } // end if PgmCRABitsRslt
                                     else {
                                        if (Datalog) printf("\nUNSUCCESSFULLY PROGRAMMED CRA String for Repair bit on ROW %d.\n", RowAddr);
                                        RprBitSuccess = false;
                                     } // end if !PgmCRABitsRslt
                                  } // end if ( !RprBitSuccess && ((Technology >= 2) && (Technology <= 7)) && !RowCRAUsed )
                               } // if (Technology != 8)

                               CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
                               TWPDLFFRow(RowImageToWrite, RowImageFromRead, WP, RP, RepairBit, RowAddr,
                                          BlkNum, CtlrNum, RowAFUSE, RowRFUSE, RepairedRowNum, Redun,
                                          RPProgrammed, PreRPPgmGFUSE, Technology, Datalog, site);

                               if (RprBitSuccess) {
                                  if (Datalog) printf("\nProgramming the Controller-Based Row %d. \n", RepairRow);
                                  PgmFFRow(RepairRow, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                                           InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                           RowImageToWrite, RepairImageFromRead, RowProgErrReg, RowReadAccReg);
                                  RepairedRowNum++;
                                  CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
                                  TWPDLFFRow(RowImageToWrite, RepairImageFromRead, WP, RP, 0, RepairRow, BlkNum,
                                             CtlrNum, RowAFUSE, RowRFUSE, RepairedRowNum, Redun, RPProgrammed,
                                             PreRPPgmGFUSE, Technology, Datalog, site);

                                  //Compare the image blown on the controller-based row with the expected image.
                                  if (Datalog) printf("\nProgrammed Controller-Based Row %d. \n"
                                                      "Now, compare the Expected Image of Row %d "
                                                      "to Read Image of Row %d.\n", RepairRow, RowAddr, RepairRow);
                                  comp_result = RowImageToWrite.CompareImages(RowImageToWrite, RepairImageFromRead, Datalog);

                                  //If the result of the compare above does not reveal a match
                                  //then let's attempt using the FROM ROW 0
                                  if (comp_result != 0) {
                                     if (Datalog) printf("\nUNSUCCESSFULLY PROGRAMMED CONTROLLER-BASED ROW %d.\n", RepairRow);
                                     if (Technology < 8) {
                                        if (Datalog) printf("Checking Availability of Row 0.\n");
                                           if (FFRedRowUsed[site] == 0 && EnableFFRedun) {
                                              result = PgmRow0nRedRow(RowAddr, BlkNum, CtlrNum, EnableFFRedun,
                                                                      Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                                      InPin, OutPin, VddPin, VppPin, Datalog,
                                                                      Technology, RowCRAUsed, site,
                                                                      RowImageToWrite, RowImageFromRead,
                                                                      RowProgErrReg, RowReadAccReg, Redun,
                                                                      FFRedRowUsed[site], Row0RepSuccess, RepairedRowNum, ASIC_Alert820);
                                              if (result) {
                                                 RowPgmSuccess = true;
                                                 CurrentRow = RowAddr;
                                                 BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                                              } // end if (result)
                                              else { // (!result)
                                                 BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                                              } // (!result)
                                           }  // if (FFRedRowUsed[site] == 0 && EnableFFRedun)
                                           else {  // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                                              if (Datalog) printf("\nRow 0 has already been used OR EnableFFRedun argument is false.\n");
                                              RowPgmSuccess = false;
                                              RprBitSuccess = false;
                                              BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                                           } // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                                     } // if (Technology < 8)
                                     else {  // (Technology > 8)
                                           RowPgmSuccess = false;
                                           RprBitSuccess = false;
                                           BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                                     } // (Technology > 8)
                                  } // if (comp_result != 0) 
                                  else { // (comp_result == 0)
                                     if (Datalog) printf("\nSUCCESSFULLY PROGRAMMED CONTROLLER-BASED ROW %d.\n", RepairRow);
                                     RepairedRowNum++;
                                     RowPgmSuccess = true;
                                     CurrentRow = RepairRow;
                                     RowImageFromRead = RepairImageFromRead;
                                     BlockImageToWrite.UpdateFinalString(RepairImageFromRead, Datalog);
                                  } // end (comp_result == 0)
                               } // if (RprBitSuccess)
                               else { // !RprBitSuccess
                                  if (Technology < 8) {
                                     if (Datalog) printf("\nProceed to Checking Availability of Row 0. \n");
                                     if (FFRedRowUsed[site] == 0 && EnableFFRedun) {
                                        result = PgmRow0nRedRow(RowAddr, BlkNum, CtlrNum, EnableFFRedun,
                                                                Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                                InPin, OutPin, VddPin, VppPin, Datalog,
                                                                Technology, RowCRAUsed, site,
                                                                RowImageToWrite, RowImageFromRead, RowProgErrReg, RowReadAccReg,
                                                                Redun, FFRedRowUsed[site], Row0RepSuccess, RepairedRowNum, ASIC_Alert820);
                                        if (result) {
                                           RowPgmSuccess = true;
                                           CurrentRow = RowAddr;
                                           BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                                        } // end if (result)
                                        else { // (!result)
                                           BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                                        } // (!result)
                                     }  // if (FFRedRowUsed[site] == 0 && EnableFFRedun)
                                     else {  // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                                        if (Datalog) printf("\nRow 0 has already been used OR EnableFFRedun argument is false.\n");
                                        RowPgmSuccess = false;
                                        RprBitSuccess = false;
                                        BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                                     } // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                                  } // end if (Technology < 8)
                                  else {  // if (Technology > 8)
                                     RowPgmSuccess = false;
                                     RprBitSuccess = false;
                                     BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                                  } // if (Technology > 8)
                               } // !RprBitSuccess
                            } // end controller-based row = zeroimage
                            else { // controller-based row != ZeroImage
                               if (Datalog) printf("\nCONTROLLER-BASED ROW %d has programmed bit(s).", RepairRow);
                               if (Technology < 8) {
                                  if (Datalog) printf("  Checking Availability of Row 0.\n");
                                  if (FFRedRowUsed[site] == 0 && EnableFFRedun) {
                                     result = PgmRow0nRedRow(RowAddr, BlkNum, CtlrNum, EnableFFRedun,
                                                             Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                             InPin, OutPin, VddPin, VppPin, Datalog,
                                                             Technology, RowCRAUsed, site,
                                                             RowImageToWrite, RowImageFromRead, RowProgErrReg, RowReadAccReg,
                                                             Redun, FFRedRowUsed[site], Row0RepSuccess, RepairedRowNum, ASIC_Alert820);
                                     if (result) {
                                        RowPgmSuccess = true;
                                        CurrentRow = RowAddr;
                                        BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                                     } // end if (result)
                                     else { // (!result)
                                        BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                                     } // (!result)
                                  }  // if (FFRedRowUsed[site] == 0 && EnableFFRedun)
                                  else {  // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                                     if (Datalog) printf("\nRow 0 has already been used OR EnableFFRedun argument is false.\n");
                                     RowPgmSuccess = false;
                                     RprBitSuccess = false;
                                     BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                                  } // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                               } // if (Technology < 8) 
                               else {  // if (Technology > 8) 
                                  RowPgmSuccess = false;
                                  RprBitSuccess = false;
                                  BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                               } // if (Technology > 8)
                            } // end controller-based row != ZeroImage
                         } // end If Repair Row is a controller-based row
                         else { // use Row 0 as a repair row
                            if (Technology < 8) {
                               if (Datalog) printf("\nRepair Row is Active Redundant Row.  "
                                                   "Checking Availability of Row 0.\n");
                               if (FFRedRowUsed[site] == 0 && EnableFFRedun) {
                                  result = PgmRow0nRedRow(RowAddr, BlkNum, CtlrNum, EnableFFRedun,
                                                          Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                          InPin, OutPin, VddPin, VppPin, Datalog,
                                                          Technology, RowCRAUsed, site,
                                                          RowImageToWrite, RowImageFromRead, RowProgErrReg, RowReadAccReg,
                                                          Redun, FFRedRowUsed[site], Row0RepSuccess, RepairedRowNum, ASIC_Alert820);
                                  if (result) {
                                     RowPgmSuccess = true;
                                     CurrentRow = RowAddr;
                                     BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                                  } // end if (result)
                                  else { // (!result)
                                     BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                                  } // (!result)
                               }  // if (FFRedRowUsed[site] == 0 && EnableFFRedun)
                               else {  // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                                  if (Datalog) printf("\nRow 0 has already been used OR EnableFFRedun argument is false.\n");
                                  RowPgmSuccess = false;
                                  RprBitSuccess = false;
                                  BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                               } // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                            } // end if (Technology < 8)
                            else {  // if (Technology > 8) 
                               RowPgmSuccess = false;
                               RprBitSuccess = false;
                               BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                            } // if (Technology > 8)
                         } // end Use Row 0 as a repair row
                      } // end if ( (RepairBit == 1) && (RowPgmSuccess == false) )

                      if ( (RepairBit != 1) && (RowPgmSuccess == false) ) { // Row 0 is Active Redundant Row
                         if (Technology < 8) { 
                            if (Datalog) printf("\nRepair Bit is not set.  Proceed to Checking Availability of Row 0.\n");
                            if (FFRedRowUsed[site] == 0 && EnableFFRedun) {
                               result = PgmRow0nRedRow(RowAddr, BlkNum, CtlrNum, EnableFFRedun,
                                                       Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                       InPin, OutPin, VddPin, VppPin, Datalog,
                                                       Technology, RowCRAUsed, site,
                                                       RowImageToWrite, RowImageFromRead, RowProgErrReg, RowReadAccReg,
                                                       Redun, FFRedRowUsed[site], Row0RepSuccess, RepairedRowNum, ASIC_Alert820);
                               if (result) {
                                  if (Datalog) printf("SUCCESSFULLY PROGRAMMED ROW %d.\n", RowAddr);
                                  RowPgmSuccess = true;
                                  CurrentRow = RowAddr;
                                  BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                               } // end if (result)
                               else { // (!result)
                                  BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                               } // (!result)
                            }  // if (FFRedRowUsed[site] == 0 && EnableFFRedun)
                            else {  // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                               if (Datalog) printf("\nRow 0 has already been used OR EnableFFRedun argument is false.\n");
                               RprBitSuccess = false;
                               BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                            } // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                         } // end if (Technology < 8)
                         else {  // if (Technology > 8) 
                            RowPgmSuccess = false;
                            RprBitSuccess = false;
                            BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                         } // if (Technology > 8)
                      } // end if ( (RepairBit != 1) && (RowPgmSuccess == false) ) --> Row 0 is holding the address of the Active Redundant Row

                   } // end if Read image from Intended Row != to the Expected image
                   else {  // Row image from read = to the intended to be programmed image
                      if (Datalog) printf("SUCCESSFULLY PROGRAMMED ROW %d.\n", RowAddr);
                      RowPgmSuccess = true;
                      CurrentRow = RowAddr;
                      RowImageFromRead = OrgImageFromRead;
                      BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                   } // end else (Row image from read = to the intended to be programmed image)


                   if ( (WP || RP) && (RowPgmSuccess == true) ) {

                      RowImageFromRead.GetProtectBits(Technology, ParityBitsFromRead);
                      if (Technology == 8) {
                         WPFromRead = (strcmp(ParityBitsFromRead, "01") == 0) ? true : false;
                         RPFromRead = (strcmp(ParityBitsFromRead, "10") == 0) ? true : false;
                         RepairFromRead = (strcmp(ParityBitsFromRead, "11") == 0) ? 1 : 0;
                      }
                      else {
                         WPFromRead = (ParityBitsFromRead[0] == '1') ? true : false;
                         RPFromRead = (ParityBitsFromRead[1] == '1') ? true : false;
                         RepairFromRead = (ParityBitsFromRead[2] == '1') ? 1 : 0;
                      }
                      OrgRepairFromRead = RepairFromRead;
                      TotalRowAFUSE = RowAFUSE;
                      PreRPPgmGFUSE = RowImageFromRead.NumberOfFuse();

                      if (RP) {
                         if (Datalog) printf("\nRead-Protection (RP) Bit is set.\n"
                                             "Attempt to program RP Bit on ROW %d.\n", CurrentRow);
                         result = PgmParityBits(CurrentRow, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                WPFromRead, RP, OrgRepairFromRead,
                                                RowImageToWrite, RowImageFromRead,
                                                RowProgErrReg, RowReadAccReg, ASIC_Alert820);
                         RowImageFromRead.GetProtectBits(Technology, ParityBitsFromRead);
                         CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
                         TotalRowAFUSE = TotalRowAFUSE + RowAFUSE;
 
                         if (!result) {
                            // Check for the programmed RP bit
                            RowImageFromRead.PrintToStr(ReadImage);
                            if ( !RPFromRead && ((strspn(ReadImage,"0")) == strlen(ReadImage)) ) {
                               if (Datalog) printf("\tRP bit programmed on ROW %d. \n", CurrentRow);
                               RPBitSuccess = true;
                            } // end if ( !RPFromRead && ((strspn(ReadImage,"0")) == strlen(ReadImage)) )
                            else {
                               if (Datalog) printf("\tRP bit is not programmed on ROW %d. \n", CurrentRow);
                               RPBitSuccess = false;
                            }

                            if ( !RPBitSuccess && (RowRFUSE != 6) &&
                                 ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed )  {
                               if (Datalog) printf("\n\tAttempt to program CRA RP bits on ROW %d.\n", CurrentRow);
                               PgmCRABitsRslt = PgmCRABits(CurrentRow, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                           InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                           RPCRAstr, RowImageToWrite, RowImageFromRead,
                                                           RowProgErrReg, RowReadAccReg);
                               RowCRAUsed = true;
                               if (PgmCRABitsRslt) {
                                  if (Datalog) printf("\n\tSUCCESSFULLY PROGRAMMED CRA RP Bits on ROW %d.\n", CurrentRow);
                                  RPBitSuccess = true;
                               } // end if PgmCRABitsRslt
                               else {
                                  if (Datalog) printf("\n\tUNSUCCESSFULLY PROGRAMMED CRA RP Bits on ROW %d.\n", CurrentRow);
                                  RPBitSuccess = false;
                               } // end if !PgmCRABitsRslt
                            } // end if ( !RPBitSuccess && (RowRFUSE != 6) && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed )
                         } // end if (!result)
                         else RPBitSuccess = true;
                      } // end if (RP)

                      if (WP) {
                         if (Datalog) printf("\nWrite-Protection (WP) Bit is set.\n"
                                             "Attempt to program WP Bit on ROW %d.\n", CurrentRow);
                         result = PgmParityBits(CurrentRow, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                WP, RP, OrgRepairFromRead,
                                                RowImageToWrite, RowImageFromRead,
                                                RowProgErrReg, RowReadAccReg, ASIC_Alert820);
                         CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
                         TotalRowAFUSE = TotalRowAFUSE + RowAFUSE;
 
                         if (!result) {
                            // Check for the programmed WP bit
                            if (RowRFUSE == 6) {
                               if (Datalog) printf("\tWP bit programmed on ROW %d. \n", CurrentRow);
                               WPBitSuccess = true;
                            } 
                            else {
                               if (Datalog) printf("\tWP bit is not programmed on ROW %d. \n", CurrentRow);
                               WPBitSuccess = false;
                            }

                            if ( (RowRFUSE != 6) && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed ) {
                               if (Datalog) printf("\nAttempt to program CRA WP bits on ROW %d.\n", CurrentRow);
                               PgmCRABitsRslt = PgmCRABits(CurrentRow, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                           InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                           WPCRAstr, RowImageToWrite, RowImageFromRead,
                                                           RowProgErrReg, RowReadAccReg);
                               RowCRAUsed = true;
                               if (PgmCRABitsRslt) {
                                  if (Datalog) printf("\n\tSUCCESSFULLY PROGRAMMED CRA WP Bits on ROW %d.\n", CurrentRow);
                                  WPBitSuccess = true;
                               } // end if PgmCRABitsRslt
                               else {
                                  if (Datalog) printf("\n\tUNSUCCESSFULLY PROGRAMMED CRA WP Bits on ROW %d.\n", CurrentRow);
                                  WPBitSuccess = false;
                               } // end if !PgmCRABitsRslt
                            } // end if ( (RowRFUSE != 6) && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed )
                         } // end if (!result)
                      } // end if (WP)
 
                      RPProgrammed = RPBitSuccess;
                      TWPDLFFRow(RowImageToWrite, RowImageFromRead, WP, RP, OrgRepairFromRead, CurrentRow,
                                 BlkNum, CtlrNum, TotalRowAFUSE, RowRFUSE, RepairedRowNum, Redun,
                                 RPProgrammed, PreRPPgmGFUSE, Technology, Datalog, site);

                   } // if ( (WP || RP) && (RowPgmSuccess == true) )

                   RowAddr = OrgRowAddr;

                } // end if (comp_result != 0)
             } // end else Current RowAddr is not a controller-based row                 
           } // end else Row has data bits to be programmed.
          } // end for each row
        } // end if (ReProg) 
        else if (!ReProg) {  

          //If we are NOT to attempt re-program, then simply read the image with Mg1A read, and store it for testware.
          //If the proper image is read for all rows, return a pass, else return a fail.  Continue through all rows required 
          //To collect the full image...  Of course, !ReProg is redundant with the else.  It's Here for readability.

          if (Datalog) printf("\n\n\nSome bits are blown on this die, ReProg is false.  "
                              "Reading FuseFarm Row(s) & collecting images...\n");
          BlockImageToWrite.SetFinalString(""); 

          for (RowAddr = BlockImageToWrite.GetStartRow(); 
                         BlockImageToWrite.CutRowImage(RowAddr, RowImageToWrite); RowAddr++) {

            OrgRowAddr = RowAddr;           
            FFOper.BuildRowBlockAddr(BlkNum, RowAddr);
            FFOper.FuseFarmSet(Threads[Read_Mg1A], "Read_RowAddr", FFOper.RowBlockAddr, InPin);
            FFOper.FuseFarmGet(Threads[Read_Mg1A], "Read_RowData", RowImageFromRead, OutPin, RowAddr, site);

            RowImageFromRead.GetProtectBits(Technology, ParityBitsFromRead);
            if (Technology == 8) {
                WPFromRead = (strcmp(ParityBitsFromRead, "01") == 0) ? true : false;
                RPFromRead = (strcmp(ParityBitsFromRead, "10") == 0) ? true : false;
                RepairFromRead = (strcmp(ParityBitsFromRead, "11") == 0) ? 1 : 0;
            }
            else {
                WPFromRead = (ParityBitsFromRead[0] == '1') ? true : false;
                RPFromRead = (ParityBitsFromRead[1] == '1') ? true : false;
                RepairFromRead = (ParityBitsFromRead[2] == '1') ? 1 : 0;
            }

            if (RepairFromRead) { // Repair Bit blown.  Read from Controller-based Row
              int RepairRow = 0;
              int OddRepaired = 0;
              int EvenRepaired = 0;
              int BadRepRow = 0;
              FindRepairRow(Technology, RowAddr, NumRepairRows, OddRepaired, EvenRepaired, BadRepRow, RepairRow);
              if (Datalog) printf("\nRepair Bit on Row %d programmed.  "
                                  "Read from Controller-based Row %d.\n", RowAddr, RepairRow);
              FFOper.BuildRowBlockAddr(BlkNum, RepairRow);
              FFOper.FuseFarmSet(Threads[Read_Mg1A], "Read_RowAddr", FFOper.RowBlockAddr, InPin);
              FFOper.FuseFarmGet(Threads[Read_Mg1A], "Read_RowData", RowImageFromRead, OutPin, RepairRow, site);
              RowImageFromRead.GetProtectBits(Technology, ParityBitsFromRead);
              RowAddr = RepairRow;
            }

            if ((Technology >= 2) && (Technology <= 5))
              FFOper.FuseFarmGet(Threads[Read_Mg1A], "Read_PinsReg", RowReadCRA, OutPin, RowAddr, site);
            if ((Technology >= 6) && (Technology <= 8))
              FFOper.FuseFarmGet(Threads[Read_Mg1A], "Read_CRA_reg", RowReadCRA, OutPin, RowAddr, site);

            if (Datalog) {
              if ((Technology >= 2) && (Technology <= 8)) {
                // extract CRA bits from RowReadCRA
                char CRAReg[33] = "";
                StringS CRAbits("");
                int CRAStart;
                int CRAEnd;
                if ((Technology >= 6) && (Technology <= 8)) {
                  CRAStart = 0;      CRAEnd = 5;
                }
                else {
                  CRAStart = 22;      CRAEnd = 27;
                }

                RowReadCRA.PrintToStr(CRAReg);
                for (int bitcntr = CRAEnd; bitcntr >= CRAStart; bitcntr--) {
		   if(CRAReg[bitcntr] == '0')
		      CRAbits += "0";
		   else
		      CRAbits += "1";                   
                }
                printf("\n  Mg1A Read Row %d:\n", RowAddr);
                sprintf(buff, "\t[CRA5:CRA0]:[ParityBits]:[D0:D31] ==>   %s:%s",
                        (const char*)CRAbits, (const char*)ParityBitsFromRead);
                RowImageFromRead.Print((const char*)buff);
              } // if ((Technology >= 2) && (Technology <= 8))
              else {  // not ((Technology >= 2) && (Technology <= 8))
                printf("\n  Mg1A Read Row %d:\n", RowAddr);
                sprintf(buff, "\t[ParityBits]:[D0:D31] ==> %s", (const char*)ParityBitsFromRead);
                RowImageFromRead.Print((const char*)buff);
              }
            } // end Datalog

            comp_result = RowImageToWrite.CompareImages(RowImageToWrite, RowImageFromRead, Datalog);
            if (comp_result == 0) {
              if (Datalog) printf("Row %d has already been programmed properly\n", RowAddr);
            } 
            else  {  // if (comp_result != 0)
              if (Datalog) printf("Row %d has NOT been programmed properly. \n", RowAddr);
            }
            BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
            RowAddr = OrgRowAddr;
          } // end For loop
          RetString = ReturnString[site];
          BlockImageToWrite.CleanupBeforeExit(RetString);
	  ReturnString[site] = RetString;
          continue;

        } //end no ReProg 

      } //end if ReProbe 
      else if (!ReProbe) { 

        //Reader has not indicated That this is a re-probe.  Since this is the production default.  Abort now
        //in the interest of test time.  A return image for testware has already been collected with the Zero read.  
        //Of course, the !reprobe is redundant with the else, but here for readability.

        if (Datalog) printf("WARNING: This die already has some bits blown. Reprobe is not set. Aborting. \n");
	RetString = ReturnString[site];
        BlockImageToWrite.CleanupBeforeExit(RetString);
	ReturnString[site] = RetString;
        MF_result[site] = TM_FAIL;
        continue;

      } // end else if (!ReProbe)

    }  // if (PassMG0Read == false)
    else { // NORMAL PRODUCTION OPERATION

      // Does NOT Fail Mg0 Read.  Attempt a Normal Program. Use the row 0 upon failure to program, if possible.
      // As soon as repair is not possible, Continue. 

      BlockImageToWrite.SetFinalString(""); 

      for (RowAddr = BlockImageToWrite.GetStartRow(); 
           BlockImageToWrite.CutRowImage(RowAddr, RowImageToWrite) && continuetoprog; RowAddr++) {

       NFUSE = NFUSE + RowImageToWrite.NumberOfFuse();
       Redun = false;
       RowAFUSE = 0;
       RowRFUSE = 0;
       RowCRAUsed = false;
       RprBitSuccess = true;
       RPBitSuccess = true;
       WPBitSuccess = true;
       RowPgmSuccess = false;
       OrgRowAddr = RowAddr;
       PreRPPgmGFUSE = 0;
       CntrlBasedRow = false;
       OrgImageFromRead.Set(0);

       //If there is no bit to be blown... Save test time.
       if (RowImageToWrite.NumberOfFuse() == 0) {
          if (Datalog) printf("\nROW %d: Data indicates that there is no fuse "
                              "to be programmed for this row. Skipping...\n",RowAddr);
          TWPDLFFRow(RowImageToWrite, ZeroImage, WP, RP, 0, RowAddr, BlkNum, 
                     CtlrNum, RowAFUSE, RowRFUSE, RepairedRowNum, Redun, 
                     RPProgrammed, PreRPPgmGFUSE, Technology, Datalog, site);
          RowPgmSuccess = true;
          CurrentRow = RowAddr;
          BlockImageToWrite.UpdateFinalString(RowImageToWrite, Datalog);
       } // end there is no bit to be blown...
       else { // Row has data bits to be programmed.
       
          if (Datalog) printf("\n\nPRE-READ Image on Row %d:\n", RowAddr);
          CheckRowData(RowAddr, CntrlBasedRow, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A], NumRepairRows,
                       InPin, OutPin, VddPin, VppPin, Datalog, Technology, site, 
                       OrgImageFromRead, RowImageFromRead, 
                       WPProgrammed, RPProgrammed, RepairProgrammed);

          if (RPProgrammed) {
              if (Datalog) printf("\nRP bit on ROW %d is programmed. "
                                  "No other data bit will be programmed on this row.\n", RowAddr); 
              RowPgmSuccess = false;
              BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
              continue;
        }  
        else if (WPProgrammed) {
          if (Datalog) printf("\nWP bit on ROW %d is programmed. "
                              "No other data bit will be programmed on this row.\n", RowAddr); 
          RowPgmSuccess = false;
          BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
          continue;
        }  
        else { // if (!RPProgrammed && !WPProgrammed)
          if (Datalog) printf("\nROW %d has not been programmed. "
                              "Attempt to program this row.\n", RowAddr); 
          PgmFFRow(RowAddr, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A], 
                   InPin, OutPin, VddPin, VppPin, Datalog, Technology, site, 
                   RowImageToWrite, OrgImageFromRead, OrgRowProgErrReg, OrgRowReadAccReg);
          CalErrAccum(OrgRowProgErrReg, OrgRowReadAccReg, Technology, RowAFUSE, RowRFUSE);
          TWPDLFFRow(RowImageToWrite, OrgImageFromRead, WP, RP, RepairProgrammed, RowAddr, BlkNum, 
                     CtlrNum, RowAFUSE, RowRFUSE, RepairedRowNum, Redun, RPProgrammed, 
                     PreRPPgmGFUSE, Technology, Datalog, site);

          if (Datalog) printf("\nPROGRAMMED ROW %d.  Now, compare the Expected Image of Row %d "
                              "to Read Image of Row %d.\n", RowAddr, RowAddr, RowAddr);
          comp_result = RowImageToWrite.CompareImages(RowImageToWrite, OrgImageFromRead, Datalog);

          // Read image from Intended Row != Golden image
          if (comp_result != 0) {

            if (Datalog) printf("\nUNSUCCESSFULLY PROGRAMMED ROW %d. \n",RowAddr);

            if ( (Technology >= 2) && (Technology <= 8) && !RowCRAUsed ) {
              if (Datalog) printf("\nAttempt to program CRA bits to repair Row %d.\n", RowAddr);
              IncrementalImage.UpdateWriteImage(RowImageToWrite, OrgImageFromRead);
              CalCRARslt = CalCRAStr(IncrementalImage, CRAString, Technology, ASIC_Alert820);
              if (CalCRARslt) {
                PgmCRABitsRslt = PgmCRABits(RowAddr, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                                            InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                            CRAString, RowImageToWrite, RowImageFromRead, 
                                            RowProgErrReg, RowReadAccReg);
                RowCRAUsed = true;
                if (PgmCRABitsRslt) {
                  if (Datalog) printf("\nPROGRAMMED CRA bits on Row %d.  Now, compare the Expected Image "
                                      "of Row %d to Read Image of Row %d.\n", RowAddr, RowAddr, RowAddr);
                  comp_result = RowImageToWrite.CompareImages(RowImageToWrite, RowImageFromRead, Datalog);
                  if (comp_result == 0) {
                    if (Datalog) printf("\nSUCCESSFULLY PROGRAMMED CRA bits on ROW %d. \n"
                                        "\nSUCCESSFULLY PROGRAMMED ROW %d.\n", RowAddr, RowAddr);
                    CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
                    TWPDLFFRow(RowImageToWrite, RowImageFromRead, WP, RP, RepairProgrammed, RowAddr, BlkNum, 
                               CtlrNum, RowAFUSE, RowRFUSE, RepairedRowNum, Redun, RPProgrammed, 
                               PreRPPgmGFUSE, Technology, Datalog, site);
                    RowPgmSuccess = true;
                    CurrentRow = RowAddr;
                    BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                  } // end if comp_result
                  else  // if comp_result !=0
                    if (Datalog) printf("\nUNSUCCESSFULLY PROGRAMMED CRA bits on ROW %d. \n", RowAddr);
                } // end if PgmCRABitsRslt
              } // end if CalCRARslt
            } // end if ( (Technology >= 2) && (Technology <= 8) && !RowCRAUsed )

            if ( (RepairBit == 1) && (RowPgmSuccess == false) ) {
              if (Datalog) printf("\nDetermine the Controller-Based Row.\n");

              /* determine which controller-based row to be used for programming */
              FindRepairRow(Technology, RowAddr, NumRepairRows, OddRepaired, EvenRepaired, BadRepRow, RepairRow);

              // Program controller-based row
              if (RepairRow != 0) {

	            // Use Margin Read to read the programmed row
                if(!FFOper.SetSupply(VddPin, FFVddArray[MReadVdd])) return TM_FAIL;
                if(!FFOper.SetSupply(VppPin, FFVppArray[MReadVpp])) return TM_FAIL;
                FFOper.Wait(PSDelay);
  
	            FFOper.BuildRowBlockAddr(BlkNum, RepairRow);
	            FFOper.FuseFarmSet(Threads[Read_Mg1A], "Read_RowAddr", FFOper.RowBlockAddr, InPin);
	            FFOper.FuseFarmGet(Threads[Read_Mg1A], "Read_RowData", RowImageFromRead, OutPin, RepairRow, site);

	            // compare the image from the MG0 read to the Zero image.
	            ZeroImage.SetRowNum(RepairRow);
	            if (Datalog) printf("\nRow %d: Comparing Read Image of Controller-Based Row to Zero Image.\n", RepairRow);
	            comp_result = RowImageToWrite.CompareImages(ZeroImage, RowImageFromRead, Datalog);

	            // If the controller-based row contains all zeroes, begin to program this row
	            if ( comp_result == 0 ) {

	              // Program the Repair bit on the unsuccessfully programmed intended row
                  if (Technology == 8) {
                     if ( !RowCRAUsed ) {
                        if (Datalog) printf("\nAttempt to program CRA Repair bits on Row %d to indicate this row "
                                            "was unsuccessfully programmed.\n", RowAddr);
                        PgmCRABitsRslt = PgmCRABits(RowAddr, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                    InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                    RprBitCRAstr, RowImageToWrite, RowImageFromRead, 
                                                    RowProgErrReg, RowReadAccReg);
                        RowCRAUsed = true;                            
                        if (PgmCRABitsRslt) {
                           if (Datalog) printf("\nSUCCESSFULLY PROGRAMMED CRA String for Repair bit on ROW %d.\n", RowAddr);
                           RprBitSuccess = true;
                        } // end if PgmCRABitsRslt
                        else {
                           if (Datalog) printf("\nUNSUCCESSFULLY PROGRAMMED CRA String for Repair bit on ROW %d.\n", RowAddr);
                           RprBitSuccess = false;
                        } // end if !PgmCRABitsRslt
                     } // end if ( !RowCRAUsed )
                  } // if (Technology == 8)
                  else { // if (Technology != 8)
	                 if (Datalog) printf("\nPROGRAM the Repair bit on Row %d to indicate this row "
                                         "was unsuccessfully programmed.\n", RowAddr);
	                 RprBitSuccess = PgmParityBits(RowAddr, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                   InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                   false, false, RepairBit, 
                                                   RowImageToWrite, RowImageFromRead, 
                                                       RowProgErrReg, RowReadAccReg, ASIC_Alert820);

	                 if ( !RprBitSuccess && ((Technology >= 2) && (Technology <= 7)) && !RowCRAUsed ) {
                        if (Datalog) printf("\nAttempt to program CRA Repair bits on Row %d.\n", RowAddr);
                        PgmCRABitsRslt = PgmCRABits(RowAddr, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                    InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                                    RprBitCRAstr, RowImageToWrite, RowImageFromRead, 
                                                    RowProgErrReg, RowReadAccReg);
                        RowCRAUsed = true;                            
                        if (PgmCRABitsRslt) {
                           if (Datalog) printf("\nSUCCESSFULLY PROGRAMMED CRA String for Repair bit on ROW %d.\n", RowAddr);
                           RprBitSuccess = true;
                        } // end if PgmCRABitsRslt
                        else {
                           if (Datalog) printf("\nUNSUCCESSFULLY PROGRAMMED CRA String for Repair bit on ROW %d.\n", RowAddr);
                           RprBitSuccess = false;
                        } // end if !PgmCRABitsRslt
                     } // end if ( !RprBitSuccess && ((Technology >= 2) && (Technology <= 7)) && !RowCRAUsed )
                  } // if (Technology != 8)

                  CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
                  TWPDLFFRow(RowImageToWrite, RowImageFromRead, false, false, RepairBit, RowAddr, BlkNum, 
                             CtlrNum, RowAFUSE, RowRFUSE, RepairedRowNum, Redun, RPProgrammed, 
                             PreRPPgmGFUSE, Technology, Datalog, site);

                  if (RprBitSuccess) {
	        	     if (Datalog) printf("\nProgramming the Controller-Based Row %d. \n", RepairRow);
	        	     PgmFFRow(RepairRow, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                              InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                              RowImageToWrite, RepairImageFromRead, RowProgErrReg, RowReadAccReg);
                             RepairedRowNum++;
	        	     CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
	        	     TWPDLFFRow(RowImageToWrite, RepairImageFromRead, WP, RP, RepairBit, RepairRow, 
                              BlkNum, CtlrNum, RowAFUSE, RowRFUSE, RepairedRowNum, Redun, 
                              RPProgrammed, PreRPPgmGFUSE, Technology, Datalog, site);

	        	     //Compare the image blown on the controller-based row with the expected image.
                     if (Datalog) printf("\nProgrammed Controller-Based Row %d. \n"
                                         "Now, compare the Expected Image of Row %d "
                                         "to Read Image of Row %d.\n", RepairRow, RowAddr, RepairRow);
                     comp_result = RowImageToWrite.CompareImages(RowImageToWrite, RepairImageFromRead, Datalog);

                     //If the result of the compare above does not reveal a match
                     //then let's attempt using the FROM ROW 0
                     if (comp_result != 0 ) {
                        if (Datalog) printf("\nUNSUCCESSFULLY PROGRAMMED CONTROLLER-BASED ROW %d.\n", RepairRow);
                        if ( Technology < 8 ) {
                           if (Datalog) printf("Checking Availability of Row 0.\n");
                           if (FFRedRowUsed[site] == 0 && EnableFFRedun) {
                              result = PgmRow0nRedRow(RowAddr, BlkNum, CtlrNum, EnableFFRedun,
                                                      Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                      InPin, OutPin, VddPin, VppPin, Datalog,
                                                      Technology, RowCRAUsed, site,
                                                      RowImageToWrite, RowImageFromRead, RowProgErrReg, RowReadAccReg, 
                                                      Redun, FFRedRowUsed[site], Row0RepSuccess, RepairedRowNum, ASIC_Alert820);
                              if (result) {
                                 RowPgmSuccess = true;
                                 CurrentRow = RowAddr;
                                 BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                              } // end if (result)
                              else { // (!result)
                                 BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                              } // (!result)
                           }  // if (FFRedRowUsed[site] == 0 && EnableFFRedun)
                           else {  // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                              if (Datalog) printf("\nRow 0 has already been used OR EnableFFRedun argument is false.\n");
                              RowPgmSuccess = false;
                              RprBitSuccess = false;
                              BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                           } // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                        } // if ( Technology < 8 )
                        else {  // if ( Technology > 8 )
                           RowPgmSuccess = false;
                           RprBitSuccess = false;
                           BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                        } // if ( Technology > 8 )
                     } // end with Row 0 programming
                     else {  // RepairImageFromRead = to the intended image
                        if (Datalog) printf("\nSUCCESSFULLY PROGRAMMED CONTROLLER-BASED ROW %d.\n", RepairRow);
                        RepairedRowNum++;
                        RowPgmSuccess = true;
                        CurrentRow = RepairRow;
                        RowImageFromRead = RepairImageFromRead;
                        BlockImageToWrite.UpdateFinalString(RepairImageFromRead, Datalog);
                     } // end else (RepairImageFromRead = to the intended image)
	              } // if (RprBitSuccess)
	              else { // !RprBitSuccess
                     if (Technology < 8) {
	        	       if (Datalog) printf("\nProceed to Checking Availability of Row 0. \n");
                          if (FFRedRowUsed[site] == 0 && EnableFFRedun) {
                             result = PgmRow0nRedRow(RowAddr, BlkNum, CtlrNum, EnableFFRedun,
                                                     Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                     InPin, OutPin, VddPin, VppPin, Datalog,
                                                     Technology, RowCRAUsed, site,
                                                     RowImageToWrite, RowImageFromRead, RowProgErrReg, RowReadAccReg, 
                                                     Redun, FFRedRowUsed[site], Row0RepSuccess, RepairedRowNum, ASIC_Alert820);
                             if (result) {
                                RowPgmSuccess = true;
                                RprBitSuccess = true;
                                CurrentRow = RowAddr;
                                BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                             } // end if (result)
                             else { // (!result)
                                BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                             } // (!result)
                          }  // if (FFRedRowUsed[site] == 0 && EnableFFRedun)
                          else {  // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                             if (Datalog) printf("\nRow 0 has already been used OR EnableFFRedun argument is false.\n");
                             RowPgmSuccess = false;
                             RprBitSuccess = false;
                             BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                          } // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                     } // end if (Technology < 8)
                     else {  // if ( Technology > 8 )
                          RowPgmSuccess = false;
                          RprBitSuccess = false;
                          BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                     } // if ( Technology > 8 )
	              }  // !RprBitSuccess

	            } // end controller-based row = zeroimage
	            else { // controller-based row != ZeroImage
                  if (Datalog) printf("\nCONTROLLER-BASED ROW %d has programmed bit(s).\n", RepairRow);
                  if (Technology < 8) {
                      if (Datalog) printf("  Checking Availability of Row 0.\n");
                      if (FFRedRowUsed[site] == 0 && EnableFFRedun) {
                         result = PgmRow0nRedRow(RowAddr, BlkNum, CtlrNum, EnableFFRedun,
                                                 Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                 InPin, OutPin, VddPin, VppPin, Datalog,
                                                 Technology, RowCRAUsed, site,
                                                 RowImageToWrite, RowImageFromRead, RowProgErrReg, RowReadAccReg, 
                                                 Redun, FFRedRowUsed[site], Row0RepSuccess, RepairedRowNum, ASIC_Alert820);
                         if (result) {
                             RowPgmSuccess = true;
                             CurrentRow = RowAddr;
                             BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                         } // end if (result)
                         else { // (!result)
                             BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                         } // (!result)
                      }  // if (FFRedRowUsed[site] == 0 && EnableFFRedun)
                      else {  // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                         if (Datalog) printf("\nRow 0 has already been used OR EnableFFRedun argument is false.\n");
                            RprBitSuccess = false;
                            BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                         } // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                      } // if (Technology < 8)
                      else {  // if ( Technology > 8 )
                         RowPgmSuccess = false;
                         RprBitSuccess = false;
                         BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                      } // if ( Technology > 8 )
	            } // end controller-based row != ZeroImage

              } // end If Repair Row is a controller-based row
              else { // use Row 0 as a repair row
                if (Technology < 8) {
                    if (Datalog) printf("\nRepair Row is Active Redundant Row.  "
                                        "Checking Availability of Row 0.\n");
                    if (FFRedRowUsed[site] == 0 && EnableFFRedun) {
                         result = PgmRow0nRedRow(RowAddr, BlkNum, CtlrNum, EnableFFRedun,
                                                 Threads[Program_Mg1A], Threads[Read_Mg1A],
                                                 InPin, OutPin, VddPin, VppPin, Datalog,
                                                 Technology, RowCRAUsed, site,
                                                 RowImageToWrite, RowImageFromRead, RowProgErrReg, RowReadAccReg, 
                                                 Redun, FFRedRowUsed[site], Row0RepSuccess, RepairedRowNum, ASIC_Alert820);
                         if (result) {
                            RowPgmSuccess = true;
                            CurrentRow = RowAddr;
                            BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                         } // end if (result)
                         else { // (!result)
                            BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                         } // (!result)
                    } // if (FFRedRowUsed[site] == 0 && EnableFFRedun)
                    else {  // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                         if (Datalog) printf("\nRow 0 has already been used OR EnableFFRedun argument is false.\n");
                         RprBitSuccess = false;
                         BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                    } // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                } // if (Technology < 8) 
                else {  // if ( Technology > 8 )
                    RowPgmSuccess = false;
                    RprBitSuccess = false;
                    BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                } // if ( Technology > 8 )
              } // end Use Row 0 as a repair row
            } // end ( (RepairBit == 1) && (RowPgmSuccess == false) )

            if ( (RepairBit != 1) && (RowPgmSuccess == false) ) { // Row 0 is holding the address of Active Redundant Row
              if (Technology < 8) { 
                 if (Datalog) printf("\nRepair Bit is not set.  Proceed to Checking Availability of Row 0.\n");
                 if (FFRedRowUsed[site] == 0 && EnableFFRedun) {
                    result = PgmRow0nRedRow(RowAddr, BlkNum, CtlrNum, EnableFFRedun,
                                            Threads[Program_Mg1A], Threads[Read_Mg1A],
                                            InPin, OutPin, VddPin, VppPin, Datalog,
                                            Technology, RowCRAUsed, site,
                                            RowImageToWrite, RowImageFromRead, RowProgErrReg, RowReadAccReg, 
                                            Redun, FFRedRowUsed[site], Row0RepSuccess, RepairedRowNum, ASIC_Alert820);
                    if (result) {
                       if (Datalog) printf("SUCCESSFULLY PROGRAMMED ROW %d.\n", RowAddr);
                       RowPgmSuccess = true;
                       CurrentRow = RowAddr;
                       BlockImageToWrite.UpdateFinalString(RowImageFromRead, Datalog);
                    } // end if (result)
                    else { // (!result)
                       BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                    } // (!result)
                 }  // if (FFRedRowUsed[site] == 0 && EnableFFRedun)
                 else {  // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
                    if (Datalog) printf("\nRow 0 has already been used OR EnableFFRedun argument is false.\n");
                    RprBitSuccess = false;
                    BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
                 } // (FFRedRowUsed[site] != 0 && !EnableFFRedun)
              } // end if (Technology < 8) 
              else {  // if (Technology > 8) 
                 RowPgmSuccess = false;
                 RprBitSuccess = false;
                 BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
              } // if (Technology > 8)
            } // end if ( (RepairBit != 1) && (RowPgmSuccess == false) ) --> Row 0 is holding the address of Active Redundant Row

          }  // end if Read image from Intended Row != to the Expected image
          else {  // Row image from read = to the intended to be programmed image
            if (Datalog) printf("SUCCESSFULLY PROGRAMMED ROW %d.\n", RowAddr);
            RowPgmSuccess = true;
            CurrentRow = RowAddr;
            RowImageFromRead = OrgImageFromRead;
            BlockImageToWrite.UpdateFinalString(OrgImageFromRead, Datalog);
          } // end else (Row image from read = to the intended to be programmed image)
        } // end else !RPProgrammed && !WPProgrammed 
       } // end else Row has data bits to be programmed
       
       if ( (WP || RP) && (RowPgmSuccess == true) ) {

         RowImageFromRead.GetProtectBits(Technology, ParityBitsFromRead);
         if (Technology == 8) {
            WPFromRead = (strcmp(ParityBitsFromRead, "01") == 0) ? true : false;
            RPFromRead = (strcmp(ParityBitsFromRead, "10") == 0) ? true : false;
            RepairFromRead = (strcmp(ParityBitsFromRead, "11") == 0) ? 1 : 0;
         }
         else {
            WPFromRead = (ParityBitsFromRead[0] == '1') ? true : false;
            RPFromRead = (ParityBitsFromRead[1] == '1') ? true : false;
            RepairFromRead = (ParityBitsFromRead[2] == '1') ? 1 : 0;
         }
         OrgRepairFromRead = RepairFromRead;
         TotalRowAFUSE = RowAFUSE; 
         PreRPPgmGFUSE = RowImageFromRead.NumberOfFuse();

         if (RP) { 
           if (Datalog) printf("\nRead-Protection (RP) Bit is set.\n"
                               "Attempt to program RP Bit on ROW %d.\n", CurrentRow);
           result = PgmParityBits(CurrentRow, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                                  InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                  WPFromRead, RP, OrgRepairFromRead, 
                                  RowImageToWrite, RowImageFromRead, 
                                  RowProgErrReg, RowReadAccReg, ASIC_Alert820);
           RowImageFromRead.GetProtectBits(Technology, ParityBitsFromRead);
           if (Technology == 8) {
              WPFromRead = (strcmp(ParityBitsFromRead, "01") == 0) ? true : false;
              RPFromRead = (strcmp(ParityBitsFromRead, "10") == 0) ? true : false;
              RepairFromRead = (strcmp(ParityBitsFromRead, "11") == 0) ? 1 : 0;
           }
           else {
              WPFromRead = (ParityBitsFromRead[0] == '1') ? true : false;
              RPFromRead = (ParityBitsFromRead[1] == '1') ? true : false;
              RepairFromRead = (ParityBitsFromRead[2] == '1') ? 1 : 0;
           }
           CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
           TotalRowAFUSE = TotalRowAFUSE + RowAFUSE;

           if (!result) {
             // Check for the programmed RP bit 
             RowImageFromRead.PrintToStr(ReadImage);
             if ( (!RPFromRead) && ((strspn(ReadImage,"0")) == strlen(ReadImage)) ) {
               if (Datalog) printf("\tRP bit programmed on ROW %d. \n", CurrentRow);
               RPBitSuccess = true;
             } // end if ( (!RPFromRead) && ((strspn(ReadImage,"0")) == strlen(ReadImage)) )
             else {
               if (Datalog) printf("\tRP bit is not programmed on ROW %d. \n", CurrentRow);
               RPBitSuccess = false;
             }

             if ( !RPBitSuccess && (RowRFUSE != 6) && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed ) {
               if (Datalog) printf("\n\tAttempt to program CRA RP bits on ROW %d.\n", CurrentRow);
               PgmCRABitsRslt = PgmCRABits(CurrentRow, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                                           InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                           RPCRAstr, RowImageToWrite, RowImageFromRead, 
                                           RowProgErrReg, RowReadAccReg);
               RowCRAUsed = true;
               if (PgmCRABitsRslt) {
                 if (Datalog) printf("\n\tSUCCESSFULLY PROGRAMMED CRA RP Bits on ROW %d.\n", CurrentRow);
                 RPBitSuccess = true;
               } // end if PgmCRABitsRslt
               else {
                 if (Datalog) printf("\n\tUNSUCCESSFULLY PROGRAMMED CRA RP Bits on ROW %d.\n", CurrentRow);
                 RPBitSuccess = false;
               } // end if !PgmCRABitsRslt
             } // end if ( !RPBitSuccess && (RowRFUSE != 6) && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed )

           } // end if (!result)
           else RPBitSuccess = true;
         } // end if (RP)
         
         if (WP) { 
           if (Datalog) printf("\nWrite-Protection (WP) Bit is set.\n"
                               "Attempt to program WP Bit on ROW %d.\n", RowAddr);
           result = PgmParityBits(CurrentRow, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                                  InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                  WP, RP, OrgRepairFromRead, 
                                  RowImageToWrite, RowImageFromRead, 
                                  RowProgErrReg, RowReadAccReg, ASIC_Alert820);
           CalErrAccum(RowProgErrReg, RowReadAccReg, Technology, RowAFUSE, RowRFUSE);
           TotalRowAFUSE = TotalRowAFUSE + RowAFUSE;
         
           if (!result) {
             // Check for the programmed WP bit 
             if (RowRFUSE == 6) {
               if (Datalog) printf("\tWP bit programmed on ROW %d. \n", CurrentRow);
               WPBitSuccess = true;
             } else {
               if (Datalog) printf("\tWP bit is not programmed on ROW %d. \n", CurrentRow);
               WPBitSuccess = false;
             }

             if ( (RowRFUSE != 6) && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed ) {
               if (Datalog) printf("\nAttempt to program CRA WP bits on ROW %d.\n", CurrentRow);
               PgmCRABitsRslt = PgmCRABits(CurrentRow, BlkNum, Threads[Program_Mg1A], Threads[Read_Mg1A],
                                           InPin, OutPin, VddPin, VppPin, Datalog, Technology, site,
                                           WPCRAstr, RowImageToWrite, RowImageFromRead, 
                                           RowProgErrReg, RowReadAccReg);
               RowCRAUsed = true;
               if (PgmCRABitsRslt) {
                 if (Datalog) printf("\n\tSUCCESSFULLY PROGRAMMED CRA WP Bits on ROW %d.\n", CurrentRow);
                 WPBitSuccess = true;
               } // end if PgmCRABitsRslt
               else {
                 if (Datalog) printf("\n\tUNSUCCESSFULLY PROGRAMMED CRA WP Bits on ROW %d.\n", CurrentRow);
                 WPBitSuccess = false;
               } // end if !PgmCRABitsRslt
             } // end if ( (RowRFUSE != 6) && ((Technology >= 2) && (Technology <= 8)) && !RowCRAUsed )
           } // end if (!result)
         } // end if (WP)

         RPProgrammed = RPBitSuccess;
         TWPDLFFRow(RowImageToWrite, RowImageFromRead, WP, RP, OrgRepairFromRead, CurrentRow, 
                    BlkNum, CtlrNum, TotalRowAFUSE, RowRFUSE, RepairedRowNum, Redun, 
                    RPProgrammed, PreRPPgmGFUSE, Technology, Datalog, site);

       } // if ( (WP || RP) && (RowPgmSuccess == true) )

       RowAddr = OrgRowAddr;

      } // end For RowAddr loop
     
    } // end NORMAL PRODUCTION PROGRAMMING

    RetString = ReturnString[site];
    BlockImageToWrite.CleanupBeforeExit(RetString);
    ReturnString[site] = RetString;
    ExpectedString = BlockImageToWrite.GetInitString();
    ExpToPgmStrCompare = ((ExpectedString == ReturnString[site]) && WPBitSuccess
                           && RPBitSuccess && RprBitSuccess) ? true : false;
    if (ExpToPgmStrCompare == false) {
      printf("\nUNSUCCESSFULLY PROGRAMMED Data & Parity bits to the Expected string.\n");
      MF_result[site] = TM_FAIL;
    } // if (ExpToPgmStrCompare == FALSE)
    else {
      printf("\nSUCCESSFULLY PROGRAMMED Data & Parity bits to the Expected string.\n");
      MF_result[site] = TM_PASS;
    } // if (ExpToPgmStrCompare == TRUE)

    if (TWDatalog == 0) {  // Send DieID parameters to testware
      StringS FlipReturnStr("");
      BlockImageToWrite.SetFinalString(ReturnString[site], true);
      FlipReturnStr = BlockImageToWrite.GetFinalString();
      TWPDLDieID(FlipReturnStr, ExpToPgmStrCompare, NFUSE, Datalog, Technology, site);
    } // end if (TWDatalog == 0)

 } // end For Site loop

 // restore the initial voltage level for each power supply
 VI.ForceV(VddPin, present_vdd_value);

 // restore the initial voltage level for each power supply
 VI.ForceV(VppPin, present_vpp_value);

 RunTime.SetActiveSites(EnabledSites);
 return (MF_result);
     
 }

 
		   
		   



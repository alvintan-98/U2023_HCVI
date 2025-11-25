/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name: TIFFRead.cpp                      ***/
/***                    Description: TIFFRead source file            ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/
#include "TIFuseFarmSupport.h"

#define Debug 0
#define EVt_PARAM_CHECK_ON true

static int C027FuseFarm_RunTimeParamCheck = 0;
static int InitialExecution = 1;
char TIFFReadErrStr[BIGBUFSIZE] = "";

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


//###################  Stand Alone Functions ######################### 

void PrintOut(int CtlrNum, int BlkNum, int RowNum, int GoodRow, StringS ParityBits,
              FuseFarmRowImage &RowImageToWrite, FuseFarmRowImage &RowImageFromRead, 
              StringM &FROMDataActStr, SITE &EVs_site, 
              bool Datalog, int Technology, StringS CRAbits) {

  char CtlrNumStr[3] = "";
  char BlkNumStr[3] = "";
  char RowNumStr[3] = "";
  char GoodRowStr[3] = "";
  char FROMDataVarExp[64] = "";
  char FROMDataVarAct[64] = "";
  char FROMRowDataExp[64] = "";
  char FROMRowDataAct[64]  = "";
  StringM FROMDataAct;
  

  if (CtlrNum < 10) { sprintf(CtlrNumStr, "0%d", CtlrNum); }
  else sprintf(CtlrNumStr, "%d", CtlrNum);

  if (BlkNum < 10) { sprintf(BlkNumStr, "0%d", BlkNum); }
  else sprintf(BlkNumStr, "%d", BlkNum);
    
  if (RowNum < 10) { sprintf(RowNumStr, "0%d", RowNum); }
  else sprintf(RowNumStr, "%d", RowNum);

  if (GoodRow < 10) { sprintf(GoodRowStr, "0%d", GoodRow); }
  else sprintf(GoodRowStr, "%d", GoodRow);

  sprintf(FROMDataVarExp,"\tC%sB%sR%sExp\t", CtlrNumStr, BlkNumStr, RowNumStr);
//  RowImageToWrite.Print((const char*)FROMDataVarExp);
  RowImageToWrite.PrintToStr(FROMRowDataExp);
  sprintf(FROMDataVarAct,"\tC%sB%sR%sAct\t", CtlrNumStr, BlkNumStr, GoodRowStr);
//  RowImageFromRead.Print((const char*)FROMDataVarAct);
  RowImageFromRead.PrintToStr(FROMRowDataAct);

  if ((Technology >= 2) && (Technology <= 8)) {
     if (Datalog) {
        if (Technology == 8)       
            printf("%s:\t        %s\n", FROMDataVarExp, FROMRowDataExp);            
        else 
            printf("%s:\t         %s\n", FROMDataVarExp, FROMRowDataExp);            
     }
     IO.Print(FROMDataAct[EVs_site], "%s%s%s-", CRAbits, ParityBits, (StringS)FROMRowDataAct);
  } 
  else {
     if (Datalog) printf("%s:\t   %s\n", FROMDataVarExp, FROMRowDataExp);            
     IO.Print(FROMDataAct[EVs_site],"%s%s-", ParityBits, (StringS)FROMRowDataAct);
  }
  if (Datalog) printf("%s:\t%s\n", FROMDataVarAct, (const char*)FROMDataAct[EVs_site]); 
  FROMDataActStr[EVs_site] += FROMDataAct[EVs_site]; 
//  printf("\tFROMData: \t%s\n", FROMDataActStr[EVs_site].getSafeString());
               
} // end PrintOut

static bool ReadUpdateRowAddrBlk(int RowStart, int RowStop, int NumRepairRows, int CtlrNum, int BlkNum, 
                                 int UpdateableThrd, PinML InPin, PinML OutPin, bool Datalog,  
                                 TMResultM &MF_result, Sites &EnabledSites, 
                                 StringM &ExpectedStr, StringM &DEVREG, 
                                 StringM &FROMData, int Technology) {

 StringS ReturnString = ""; 
 FROMData = "";
 char buff[BUFSIZE] = "";
 StringS ParityBits("");
 int RowRepaired = 0;
 int RowAddr;
 int Bits = 0;
 IntM OddRepaired = 0;
 IntM EvenRepaired = 0;
 IntM BadRepRow = 0;
 SITE EVs_site;

 //Instantiate our local class Objects.  Assures all data is scoped to this function.
 FuseFarmVectorOps FFOper;
 MultiSiteFuseFarmBlockImage MSBlockImageToWrite;
 MultiSiteFuseFarmRowImage MSRowImageFromRead, MSRowReadCRA; 
 FuseFarmRowImage RowImageToWrite; 

 //Read the current state of fuses in each row in the device
 for (RowAddr = RowStart; RowAddr < (RowStop+1); RowAddr++) {

      //creates FFOper.RowBlockAddr string 
      FFOper.BuildRowBlockAddr(BlkNum, RowAddr);  

      //Modifies a thread, starting at label Read_RowAddr, with RowBlockAddrdata, for the 
      //length of RowBlockAddrdata, serially on InPin 
      if (!FFOper.FuseFarmSet(UpdateableThrd, "Read_RowAddr", FFOper.RowBlockAddr, InPin)) { 
          sprintf(TIFFReadErrStr,"%s","TIFFRead::ERROR - FuseFarmSet for Label 'Read_RowAddr' failed.  Abort Test.\n");
	  ERR.ReportError(ERR_GENERIC_CRITICAL, TIFFReadErrStr, UTL_VOID, NO_SITES, UTL_VOID);
          return(false);
      }  

      //Runs a thread, pulls serial capture data from OutPin, starting at label Read_RowData, 
      //for Each Active Site, and stores it in RowImageFromRead.  

      if (FFOper.FuseFarmGet(UpdateableThrd, "Read_RowData", MSRowImageFromRead, OutPin, RowAddr) == false) {       
          sprintf(TIFFReadErrStr,"%s", "TIFFRead::ERROR - FuseFarmGet for Label 'Read_RowData' failed.  Abort Test.\n");
	  ERR.ReportError(ERR_GENERIC_CRITICAL, TIFFReadErrStr, UTL_VOID, NO_SITES, UTL_VOID);  
          return(false);
      }  

      if ((Technology >= 2) && (Technology <= 5)) {
        if (FFOper.FuseFarmGet(UpdateableThrd, "Read_PinsReg", MSRowReadCRA, OutPin, RowAddr) == false) { 
           sprintf(TIFFReadErrStr,"%s","TIFFRead::ERROR - FuseFarmGet for Read Pins Register execution failed.  Abort Test.\n");
	   ERR.ReportError(ERR_GENERIC_CRITICAL, TIFFReadErrStr, UTL_VOID, NO_SITES, UTL_VOID);
           return(false);
        }  
      }
      if ((Technology >= 6) && (Technology <= 8)) {
        if (FFOper.FuseFarmGet(UpdateableThrd, "Read_CRA_reg", MSRowReadCRA, OutPin, RowAddr) == false) { 
           sprintf(TIFFReadErrStr,"%s","TIFFRead::ERROR - FuseFarmGet for Read CRA Register execution failed.  Abort Test.\n");
	   ERR.ReportError(ERR_GENERIC_CRITICAL, TIFFReadErrStr, UTL_VOID, NO_SITES, UTL_VOID); 
           return(false);
        }  
      }

      if (Datalog) printf("\n\nReading from ROW %d: ", RowAddr);

      SiteIter site_iter = EnabledSites.Begin();
      for (site_iter.Begin(); !site_iter.End(); site_iter++) {
      
          SITE EVs_site = site_iter.GetValue();
          FuseFarmRowImage &RowImageFromRead = MSRowImageFromRead[EVs_site];
          FuseFarmRowImage &RowReadCRA = MSRowReadCRA[EVs_site];
          StringS CRAbits("");
          char CRAReg[33] = "";
          int CRAStart;           
          int CRAEnd;
          int bitcntr;
      
          RowImageFromRead.GetProtectBits(Technology, ParityBits);

          // extract CRA bits from RowReadCRA 
          if ((Technology >= 2) && (Technology <= 8)) {

             if ((Technology >= 2) && (Technology <= 5)) {
                CRAStart = 22;       CRAEnd =  27;
             }
             if ((Technology >= 6) && (Technology <= 8)) {
                CRAStart = 0;       CRAEnd =  5;
             } 
                          
             RowReadCRA.PrintToStr(CRAReg);
             for (bitcntr = CRAEnd; bitcntr >= CRAStart; bitcntr--) {
	       if(CRAReg[bitcntr] == '0')
	          CRAbits += "0";
	       else
	          CRAbits += "1";               
             }   
          } // if ((Technology >= 2) && (Technology <= 8)) 

          if (Datalog) {
             if (Technology == 8)
                sprintf(buff, "\n  Site %d - [D39:D34]:[D33:D32]:[D0:D31] => %s:%s", EVs_site, (const char*)CRAbits, (const char*)ParityBits);
             else if ((Technology >= 2) && (Technology <= 7)) 
                sprintf(buff, "\n  Site %d - [CRA5:CRA0]:[WP:RP:Repr]:[D0:D31] => %s:%s", EVs_site, (const char*)CRAbits, (const char*)ParityBits);
             else 
                sprintf(buff, "\n  Site %d - [WP:RP:Repr]:[D0:D31] => %s", EVs_site, (const char*)ParityBits);
             RowImageFromRead.Print((const char*)buff);
          } // Datalog

                     
          if (Technology == 8) 
             RowRepaired = (strcmp(ParityBits, "11")) ? 0 : 1;
          else 
             RowRepaired = (ParityBits[2] == '1') ? 1 : 0;


          int CurrentRowAddr = RowAddr;
          int RepairRow = RowAddr;
          int Remain = 0;
          int GoodRow = RowAddr;

          if (RowRepaired) {
            switch (NumRepairRows) {
                case 0    : 
                case 1    : if (Technology == 8) 
                                RepairRow = RowAddr;
                            else RepairRow = 0;                          
                            break;      
                case 2    :
                case 3    : if (CurrentRowAddr < NumRepairRows) {
		               if (Technology == 8) 
                                    RepairRow = RowAddr;
		               else RepairRow = 0;
			    }
                            else {
                               Remain = CurrentRowAddr % 2;        
                               if (Remain == 1) {
                                 if (OddRepaired[EVs_site] > 0) {
                                    BadRepRow[EVs_site] = 1;
                                 }
                                 else {RepairRow = 2; OddRepaired[EVs_site] = OddRepaired[EVs_site] + 1;}
                               }
                               else {
                                 if (EvenRepaired[EVs_site] > 0) {
                                    BadRepRow[EVs_site] = 1;
                                 }
                                 else {RepairRow = 1; EvenRepaired[EVs_site] = EvenRepaired[EVs_site] + 1;}
                               }
                            } 
                            break;
                case 4    :
                case 5    : if (CurrentRowAddr < NumRepairRows) {
		               if (Technology == 8) 
                                    RepairRow = RowAddr;
		               else RepairRow = 0;
			    }
                            else RepairRow = (CurrentRowAddr % 4) + 1;
                            break;                  
                case 9    : if (CurrentRowAddr < NumRepairRows) {
		               if (Technology == 8) 
                                    RepairRow = RowAddr;
		               else RepairRow = 0;
			    }
                            else RepairRow = (CurrentRowAddr % 8) + 1;
                            break;                  
            }
        
            if (BadRepRow[EVs_site] == 1) {
              //MF_result[EVs_site] = TM_FAIL;
              if (Datalog) {
                  printf("\t    More Bad Rows than Redundant Row. \n"
                         "\tNo more data on Site %d will be evaluated!!!\n", EVs_site);
              }
              EnabledSites -= EVs_site; //Remove the site.
              if (EnabledSites.GetNumSites () < 1) { //No more sites                  
                  return(false);
              } else continue;
            }
            
	    if (RepairRow == RowAddr) {
                if (Datalog) printf("\tRedundant Row %d is the same Row as the Current Row %d.\n", RepairRow, CurrentRowAddr);
	        GoodRow = RowAddr;
	    } // end if (RepairRow == RowAddr)
	    else { // (RepairRow != RowAddr)                  
                FFOper.BuildRowBlockAddr(BlkNum, RepairRow); 
                if (!FFOper.FuseFarmSet(UpdateableThrd, "Read_RowAddr", FFOper.RowBlockAddr, InPin)) {
		   sprintf(TIFFReadErrStr,"%s","TIFFRead::ERROR - FuseFarmSet for Label 'Read_RowAddr' failed.  Abort Test.\n");
		   ERR.ReportError(ERR_GENERIC_CRITICAL, TIFFReadErrStr, UTL_VOID, NO_SITES, UTL_VOID);
		   return(false);
		}

		if (!FFOper.FuseFarmGet(UpdateableThrd, "Read_RowData", RowImageFromRead, OutPin, RepairRow, EVs_site)) {
		   sprintf(TIFFReadErrStr,"%s","TIFFRead::ERROR - FuseFarmGet for Label 'Read_RowData' failed.  Abort Test.\n");
		   ERR.ReportError(ERR_GENERIC_CRITICAL, TIFFReadErrStr, UTL_VOID, NO_SITES, UTL_VOID);
		   return(false);
		}

		if ((Technology >= 2) && (Technology <= 5)) {
		  if (!FFOper.FuseFarmGet(UpdateableThrd, "Read_PinsReg", RowReadCRA, OutPin, RepairRow, EVs_site)) {
		     sprintf(TIFFReadErrStr,"%s","TIFFRead::ERROR - FuseFarmGet for Read Pins Register execution failed.  Abort Test.\n");
		     ERR.ReportError(ERR_GENERIC_CRITICAL, TIFFReadErrStr, UTL_VOID, NO_SITES, UTL_VOID);
		     return(false);
		  }
		}
		if ((Technology >= 6) && (Technology <= 8)) {
		  if (!FFOper.FuseFarmGet(UpdateableThrd, "Read_CRA_reg", RowReadCRA, OutPin, RowAddr)) {
		     sprintf(TIFFReadErrStr,"%s","TIFFRead::ERROR - FuseFarmGet for Read CRA Register execution failed.  Abort Test.\n");
		     ERR.ReportError(ERR_GENERIC_CRITICAL, TIFFReadErrStr, UTL_VOID, NO_SITES, UTL_VOID);
		     return(false);
		  }
		}

		RowImageFromRead.GetProtectBits(Technology, ParityBits);

		if ((Technology >= 2) && (Technology <= 8)) {
		   strcpy(CRAReg, "");
		   CRAbits = "";
		   RowReadCRA.PrintToStr(CRAReg);
		   for (bitcntr = CRAEnd; bitcntr >= CRAStart; bitcntr--) {
		      if(CRAReg[bitcntr] == '0')
		         CRAbits += "0";
		      else
		         CRAbits += "1";		      
		   }
		}

		GoodRow = RepairRow;

		if (Datalog) {
		   printf("\tRepaired bit on Row %d is programmed.  Reading from Redundant Row %d: \n", CurrentRowAddr, GoodRow);
		   if (Technology == 8)
		      sprintf(buff, "\t   Site %d - [D39:D34]:[D33:D32]:[D0:D31] => %s:%s", EVs_site, (const char*)CRAbits, (const char*)ParityBits);
		   else if ((Technology >= 2) && (Technology <= 7))
		      sprintf(buff, "\t   Site %d - [CRA5:CRA0]:[WP:RP:Repr]:[D0:D31] => %s:%s", EVs_site, (const char*)CRAbits, (const char*)ParityBits);
		   else
		      sprintf(buff, "\t   Site %d - [WP:RP:Repr]:[D0:D31] => %s", EVs_site, (const char*)ParityBits);
		   RowImageFromRead.Print((const char*)buff);
		}
            } // end (RepairRow != RowAddr)

          }  // end if RowRepaired

          

          //Updates the block image with the row image. 
          FuseFarmBlockImage &BlockImageToWrite = MSBlockImageToWrite[EVs_site];
          BlockImageToWrite.UpdateFinalString(RowImageFromRead, Debug);
          BlockImageToWrite.SetInitString(ExpectedStr[EVs_site]); 
          BlockImageToWrite.CutRowImage((RowAddr-RowStart), RowImageToWrite);
        
          int comp_rslt = RowImageToWrite.CompareImages(RowImageToWrite, RowImageFromRead, false);
      
          if (comp_rslt != 0) { 
            if (Datalog) printf("\n\tData reading from Row %d is different than the Expected data.\n\n", GoodRow); 
          } 
          
          PrintOut(CtlrNum, BlkNum, RowAddr, GoodRow, ParityBits, RowImageToWrite, 
                   RowImageFromRead, FROMData, EVs_site, Datalog, Technology, CRAbits);
           
      } //end site loop
 } // end for RowAddr loop

 SiteIter site_iter = EnabledSites.Begin();
 for (site_iter.Begin(); !site_iter.End(); site_iter++) {
    //very important to clear these global values and set the outputs before leaving.  
    //To make sure this previous data is not around to accidentally be used for next
    //Call to this method.
    SITE EVs_site = site_iter.GetValue();
    FuseFarmBlockImage &BlockImageToWrite = MSBlockImageToWrite[EVs_site];
    BlockImageToWrite.CleanupBeforeExit(ReturnString);
    DEVREG[EVs_site]   = ReturnString;
 }

 return true;


} // end ReadUpdateRowAddrBlk

static bool ParamCheck( EnumS<FFTech> Technology, IntS CtlrNum, IntS BlkNum, IntS RowStart, IntS RowStop, IntS NumRepairRows, IntS HardcodedThrd, IntS UpdateableThrd, PinML InPin, PinML OutPin, PinML VddPin, FloatS VddVolt )  {

 //First let's check UpdateableThrd.  Make sure we can read the values.
 //check existence of UpdateableThrd at run-time, when there is an active pattern sequence. 

 if ((HardcodedThrd == UTL_VOID) && (UpdateableThrd == UTL_VOID)) { 
      sprintf(TIFFReadErrStr,"%s","TIFFRead::ERROR - Couldn't read data from HardcodedThrd or UpdateableThrd argument.  Make sure you enter an valid thread.\n");
      ERR.ReportError(ERR_INVALID_PARAMETER, TIFFReadErrStr, UTL_VOID, NO_SITES, UTL_VOID);
      return (false);  
 }

 if  (HardcodedThrd != UTL_VOID) {
      if ((HardcodedThrd > 8192) || (HardcodedThrd < 0)) {
        sprintf(TIFFReadErrStr,"%s","TIFFRead::ERROR - Invalid HardcodedThrd Argument.\n Please enter a valid HardcodedThrd index in your pattern sequence.\n");
        ERR.ReportError(ERR_INVALID_PARAMETER, TIFFReadErrStr, UTL_VOID, NO_SITES, UTL_VOID);
	return (false);  
      }   
 }

 if  (UpdateableThrd != UTL_VOID) {
      if ((UpdateableThrd > 8192) || (UpdateableThrd < 0)) {
        sprintf(TIFFReadErrStr,"%s","TIFFRead::ERROR - Invalid UpdateableThrd Argument.\n Please enter a valid UpdateableThrd index in your pattern sequence.\n");
        ERR.ReportError(ERR_INVALID_PARAMETER, TIFFReadErrStr, UTL_VOID, NO_SITES, UTL_VOID);
	return (false);  
      }   
 }

 if ((VddVolt == UTL_VOID) && ( Technology == UTL_VOID)) {
      sprintf(TIFFReadErrStr,"%s","TIFFRead::ERROR - Need to define Technology or enter the VddVolt real value.\n");
      ERR.ReportError(ERR_INVALID_PARAMETER, TIFFReadErrStr, UTL_VOID, NO_SITES, UTL_VOID);
      return (false);     
 }    

 //Check for valid CtlrNum 
 if (CtlrNum == UTL_VOID) {
      sprintf(TIFFReadErrStr, "TIFFRead::ERROR - Invalid CtlrNum Argument\n");
      ERR.ReportError(ERR_INVALID_PARAMETER, TIFFReadErrStr, UTL_VOID, NO_SITES, UTL_VOID);
      return (false);     
 }

 //Check for valid BlkNum 
 if ((BlkNum == UTL_VOID) || (BlkNum < 0) || (BlkNum > MAXBLOCKNUM )) {
      sprintf(TIFFReadErrStr, "TIFFRead::ERROR - Invalid BlkNum Argument -> %d.\n"
           "Should be from %d - %d\n",(int)BlkNum, 0, MAXBLOCKNUM );
      ERR.ReportError(ERR_INVALID_PARAMETER, TIFFReadErrStr, UTL_VOID, NO_SITES, UTL_VOID);
      return (false);     
 }
 //Check for valid Row Num 
 if ((RowStart < 0) || (RowStart > MAXROWSINBLOCK )) {
      sprintf(TIFFReadErrStr, "TIFFRead::ERROR - Invalid RowStart Argument -> %d.\n"
           "Should be from %d - %d\n",(int)RowStart, 0, MAXROWSINBLOCK );
      ERR.ReportError(ERR_INVALID_PARAMETER, TIFFReadErrStr, UTL_VOID, NO_SITES, UTL_VOID);
      return (false);     
 }

 if ((RowStop < 0) || (RowStop > MAXROWSINBLOCK )) {
      sprintf(TIFFReadErrStr, "TIFFRead::ERROR - Invalid RowStop Argument -> %d.\n"
           "Should be from %d - %d\n",(int)RowStop, 0, MAXROWSINBLOCK );
      ERR.ReportError(ERR_INVALID_PARAMETER, TIFFReadErrStr, UTL_VOID, NO_SITES, UTL_VOID);
      return (false);     
 }

 if (Technology == 8) {
    if (!((NumRepairRows == 0) || (NumRepairRows == 2) || (NumRepairRows == 4))) {
      sprintf(TIFFReadErrStr, "TIFFRead::ERROR - Invalid NumRepairRows Argument.\n"
           "A valid NumRepairRows for C014_SR70 controller should be 0, 2 or 4.\n");
      ERR.ReportError(ERR_INVALID_PARAMETER, TIFFReadErrStr, UTL_VOID, NO_SITES, UTL_VOID);
      return (false);     
    } 
 }
 else { // (Technology != 8)   
    if (!((NumRepairRows == 1) || (NumRepairRows == 3) || (NumRepairRows == 5) || (NumRepairRows == 9))) {
      sprintf(TIFFReadErrStr, "TIFFRead::ERROR - Invalid NumRepairRows Argument.\n"
           "A valid NumRepairRows for C014_SR70 controller should be 1, 3, 5 or 9.\n");
      ERR.ReportError(ERR_INVALID_PARAMETER, TIFFReadErrStr, UTL_VOID, NO_SITES, UTL_VOID);
      return (false);     
    } 
 } // end else

 //Check number of pins. Support multiple pins for Vdd & Vpp, but not for Inpin & Outpin.
 if ((InPin.GetNumPins() < 1) || (OutPin.GetNumPins() < 1) || (VddPin.GetNumPins() < 1)) {
      sprintf(TIFFReadErrStr,"TIFFRead::ERROR - Need to specify at least one pin each \n"
        "for InPin/OutPin/VddPin argument.\n");
      ERR.ReportError(ERR_INVALID_PARAMETER, TIFFReadErrStr, UTL_VOID, NO_SITES, UTL_VOID);
      return (false);     
 }   

 if ((InPin.GetNumPins() > 1) || (OutPin.GetNumPins() > 1)) {
      sprintf(TIFFReadErrStr,"TIFFRead::ERROR - Please supply only one pin for InPin and \n"
         "only one pin for OutPin\n");
      ERR.ReportError(ERR_INVALID_PARAMETER, TIFFReadErrStr, UTL_VOID, NO_SITES, UTL_VOID);
      return (false);     
 }

 return (true);

} // TIFFRead::ParamCheck */
  
TMResultM TIFFRead(EnumS<FFTech> Technology, IntS CtlrNum, IntS BlkNum, IntS RowStart, IntS RowStop, IntS NumRepairRows, IntS HardcodedThrd, IntS UpdateableThrd, StringM ExpectedStr, PinML InPin, PinML OutPin, PinML VddPin, FloatS VddVolt, StringM& FROMData, StringM& ReturnStr, IntM& ErrorCode, BoolS Datalog = false ){
 // Initialize variables within Execute():
 TMResultM MF_result = TM_PASS;
 IntM BadRepRow = 0;
 StringS ReturnString = "";  
 ReturnStr = ""; 
 FROMData = ""; 
 char buff[BUFSIZE] = "";
 int RowAddr;
 StringS ParityBits("");
 int RowRepaired = 0;
 int Bits = 0;
 Sites EnabledSites = ActiveSites;
 Sites HardcodedThrdSites = ActiveSites;
 Sites UpdateVectorSites = ActiveSites;
 SITE EVs_site;

 //Instantiate our local class Objects.  Assures all data is scoped to this execution.
 FuseFarmVectorOps FFOper;
 MultiSiteFuseFarmBlockImage MSBlockImageToWrite;
 MultiSiteFuseFarmRowImage MSRowImageFromRead, MSRowReadCRA; 
 FuseFarmRowImage RowImageToWrite; 
 
 if ( EVt_PARAM_CHECK_ON ) {
   //Be careful with EVt_PARAM_CHECK_ON.  It can be unknowingly Set by user in the performance menu of optool.  
   //It is Often used to reduce test time in production progs. Left here because of legacy.  SivaP 063003
   C027FuseFarm_RunTimeParamCheck = 1; //Enable Run-Time ParamCheck().
   if (!ParamCheck(Technology, CtlrNum, BlkNum, RowStart, RowStop, NumRepairRows, HardcodedThrd, UpdateableThrd, InPin, OutPin, VddPin, VddVolt )) {
       C027FuseFarm_RunTimeParamCheck = 0; //Set back to zero... 
       MSBlockImageToWrite.CleanupBeforeExit();
       return(TM_PARAM_FAIL);  
   }
   C027FuseFarm_RunTimeParamCheck = 0; //Set back to zero...
 }
 // Read & Save the initial voltage level for each power supply
 int num_vdd_pins = VddPin.GetNumPins();
 PinML  Pin;
 FloatM1D present_vdd_value(num_vdd_pins);
 present_vdd_value = VI.GetForceV(VddPin);
 FloatM1D initial_supply_value = present_vdd_value;
 SiteIter site_iter = ActiveSites.Begin();
 
 
 for (int pin_counter = 0; pin_counter < VddPin.GetNumPins(); pin_counter++) {
   for (site_iter.Begin(); !site_iter.End(); site_iter++)
   {
     SITE site = site_iter.GetValue();
     if ((RunTime.ConnectedToTester()) && (initial_supply_value[site][pin_counter] == (float) 0.0)) {
        sprintf(TIFFReadErrStr, "TIFFRead::ERROR - VDD level measures from tester's VDD supply = 0.0V.\n"
                                "Please check VDD supply level for Site %d.\n", site);
        ERR.ReportError(ERR_GENERIC_CRITICAL, TIFFReadErrStr, UTL_VOID, site, UTL_VOID);
        return (TM_PARAM_FAIL);
     }
     if (VddVolt == UTL_VOID) //Defaults for the C027 technology:
        VddVolt = initial_supply_value[site][pin_counter];
   }     
 }
   
  
 if(!FFOper.SetSupply(VddPin, VddVolt)) return TM_FAIL;
 FFOper.Wait(PSDelay); 

 //Need to run all the patterns once to guarantee they are loaded into the hardware.
 PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
 if (InitialExecution) {
   if (HardcodedThrd != UTL_VOID)DIGITAL.ExecutePattern(pattern_setup.GetPatternBurst(HardcodedThrd).GetName());
   if (UpdateableThrd != UTL_VOID)DIGITAL.ExecutePattern(pattern_setup.GetPatternBurst(UpdateableThrd).GetName());
   InitialExecution = 0;
 }
 
 int FROMBitsNum = ((RowStop - RowStart)+1) * NUMBITSINROW;
  
 if(ExpectedStr == UTL_VOID) {
    StringM MyExpectedStr;
    site_iter = EnabledSites.Begin();
    for( site_iter.Begin(); !site_iter.End(); site_iter++ ) { 
      SITE EVs_site = site_iter.GetValue();        
   // If ExpectedStr is empty -> create ExpectedStr with all zeros   
      for(Bits = 0; Bits < FROMBitsNum; Bits++) {
         MyExpectedStr[EVs_site] += "0";	      
      }
    }
    ExpectedStr = MyExpectedStr;
 }
   
 site_iter = EnabledSites.Begin(); 
         
 for( site_iter.Begin(); !site_iter.End(); site_iter++ ) { 
   SITE EVs_site = site_iter.GetValue();
   ErrorCode[EVs_site] = 0;
   if (Debug) printf("ExpectedStr : %s\n",(const char *) ExpectedStr[EVs_site]);      
   // Check for valid ExpectedStr
   if ( (ExpectedStr[EVs_site] != UTL_VOID) && (ExpectedStr[EVs_site].Length() != FROMBitsNum) ) {
      sprintf(TIFFReadErrStr, "TIFFRead::ERROR - Please pass correct # of bits in the ExpectedStr "
                              "argument for Site %d. \nExpectedStr should have %d of '0' and/or '1' characters \n"
                              "instead of %d bits.\n", EVs_site, FROMBitsNum, strlen(ExpectedStr[EVs_site]));
      ERR.ReportError(ERR_GENERIC_CRITICAL, TIFFReadErrStr, UTL_VOID, EVs_site, UTL_VOID);
      MF_result[EVs_site] = TM_PARAM_FAIL;      
      return(MF_result);
   }
   
   for (Bits = 0; Bits < FROMBitsNum; Bits++) {
      if (!((ExpectedStr[EVs_site][Bits] == '0') || (ExpectedStr[EVs_site][Bits] == '1'))) {
         sprintf(TIFFReadErrStr," ExpectedStr passed should have only the following characters: \n\t0 or 1.\n");
	 ERR.ReportError(ERR_GENERIC_CRITICAL, TIFFReadErrStr, UTL_VOID, EVs_site, UTL_VOID);
         ErrorCode[EVs_site] = 99;
         MF_result[EVs_site] = TM_PARAM_FAIL;
         return(MF_result);
      }
   }   

 }

 if (Datalog) printf("\n\n...................TIFFRead: STARTING NEW DIE from: Controller %d - Block %d...............................\n\n", (int)CtlrNum, (int)BlkNum);


 if (HardcodedThrd != UTL_VOID) {  //Hardcoded RowAddr pattern is available

   if (Datalog) printf("\n\t Using Hardcoded RowAddr pattern from HardcodedThrd argument.");  
   for (RowAddr = RowStart; ((RowAddr < (RowStop+1)) && (HardcodedThrdSites.GetNumSites() > 0)); RowAddr++) {

     char RowDataLabel[30];
     sprintf(RowDataLabel, "Read_RowData%d", RowAddr);

     if (FFOper.FuseFarmGet( HardcodedThrd, RowDataLabel, MSRowImageFromRead, OutPin, RowAddr) == false) { 
        sprintf(TIFFReadErrStr,"TIFFRead::ERROR - FuseFarmGet for Read Row Image execution failed.  Abort Test.\n"); 
        ERR.ReportError(ERR_GENERIC_CRITICAL, TIFFReadErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);
	return(TM_FAIL);
     }  
     
     if ((Technology >= 2) && (Technology <= 5)) {
       if (FFOper.FuseFarmGet( HardcodedThrd, "Read_PinsReg", MSRowReadCRA, OutPin, RowAddr) == false) { 
          sprintf(TIFFReadErrStr,"TIFFRead::ERROR - FuseFarmGet for Read Pins Register execution failed.  Abort Test.\n"); 
	  ERR.ReportError(ERR_GENERIC_CRITICAL, TIFFReadErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);
          return(TM_FAIL);
       }       
     }
     if ((Technology >= 6) && (Technology <= 8)) {
       if (FFOper.FuseFarmGet(HardcodedThrd, "Read_CRA_reg", MSRowReadCRA, OutPin, RowAddr) == false) { 
          sprintf(TIFFReadErrStr,"TIFFRead::ERROR - FuseFarmGet for Read CRA Register execution failed.  Abort Test.\n");
	  ERR.ReportError(ERR_GENERIC_CRITICAL, TIFFReadErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID); 
          return(TM_FAIL);
       }  
     }

     if (Datalog) printf("\n\nReading from ROW %d: ", RowAddr);

     site_iter = HardcodedThrdSites.Begin();
     for( site_iter.Begin(); !site_iter.End(); site_iter++ ) { 
        SITE EVs_site = site_iter.GetValue();
        FuseFarmRowImage &RowImageFromRead = MSRowImageFromRead[EVs_site];
        FuseFarmRowImage &RowReadCRA = MSRowReadCRA[EVs_site];
        StringS CRAbits("");
        char CRAReg[33] = "";
        int CRAStart;      
        int CRAEnd;
        int bitcntr;

        RowImageFromRead.GetProtectBits(Technology, ParityBits);

        // extract CRA bits from RowReadCRA 
        if ((Technology >= 2) && (Technology <= 8)) {

           if ((Technology >= 2) && (Technology <= 5)) {
              CRAStart = 22;       CRAEnd =  27;
           }
           if ((Technology >= 6) && (Technology <= 8)) {
              CRAStart = 0;       CRAEnd =  5;
           }              
                         
           RowReadCRA.PrintToStr(CRAReg);
           for (bitcntr = CRAEnd; bitcntr >= CRAStart; bitcntr--) {
	      if(CRAReg[bitcntr] == '0')
	         CRAbits += "0";
	      else
	         CRAbits += "1";              
           }
        } // if ((Technology >= 2) && (Technology <= 8)) 

        if (Datalog) {
           if (Technology == 8)
               sprintf(buff, "\n  Site %d - [D39:D34]:[D33:D32]:[D0:D31] => %s:%s", EVs_site, (const char*)CRAbits, (const char*)ParityBits);
	   else if ((Technology >= 2) && (Technology <= 7)) 
               sprintf(buff, "\n  Site %d - [CRA5:CRA0]:[WP:RP:Repr]:[D0:D31] => %s:%s", EVs_site, (const char*)CRAbits, (const char*)ParityBits);
           else 
               sprintf(buff, "\n  Site %d - [WP:RP:Repr]:[D0:D31] => %s", EVs_site, (const char*)ParityBits);
           RowImageFromRead.Print((const char*)buff);
        }

        if (Technology == 8) 
           RowRepaired = (strcmp(ParityBits, "11")) ? 0 : 1;
        else 
           RowRepaired = (ParityBits[2] == '1') ? 1 : 0;
           
        if (RowRepaired) {
          //This site will have to be read by programmable RowAddr Pattern. 
          if (Datalog) printf("\t    Row %d of site %d contains bad row data. \n", RowAddr, EVs_site);
          HardcodedThrdSites -= EVs_site; //We don't process any more row data for this site.
          if (UpdateableThrd == UTL_VOID) {
             //This site *can't* be read by programmable RowAddr Pattern. 
             if (Datalog) printf("\tNo programmable RowAddr Pattern.  No more data will be read for Site %d !!!\n", EVs_site);
             MF_result[EVs_site] = TM_FAIL;
             HardcodedThrdSites -= EVs_site; //Remove the site.
          }
          continue;
        }   // end if (RowRepaired)


        char RowAddrStr[3] = "";
        if (RowAddr < 10) { sprintf(RowAddrStr, "0%d", RowAddr); }
        else sprintf(RowAddrStr, "%d", RowAddr);

        sprintf(buff, "\tRead from Row %s", RowAddrStr);
        if (Datalog) RowImageFromRead.Print((const char*)buff);

        //Updates the block image with the row image. 
        FuseFarmBlockImage &BlockImageToWrite = MSBlockImageToWrite[EVs_site];
        BlockImageToWrite.UpdateFinalString(RowImageFromRead, Debug);
        
 
        BlockImageToWrite.SetInitString(ExpectedStr[EVs_site]); 
        BlockImageToWrite.CutRowImage((RowAddr-RowStart), RowImageToWrite);
        
        int comp_rslt = RowImageToWrite.CompareImages(RowImageToWrite, RowImageFromRead, false);
      
        if (comp_rslt != 0) { 
           if(Datalog) printf("\n\tData reading from Row %d is different than the expected data.\n\n", RowAddr); 
        } 
        
        PrintOut(CtlrNum, BlkNum, RowAddr, RowAddr, ParityBits, RowImageToWrite,  
                 RowImageFromRead, FROMData, EVs_site, Datalog, Technology, CRAbits);

     } //end site loop
   } // end for RowAddr loop

   site_iter = HardcodedThrdSites.Begin();
   for( site_iter.Begin(); !site_iter.End(); site_iter++ ) {
     SITE EVs_site = site_iter.GetValue(); 
     if (MF_result[EVs_site] == TM_PASS) {

       //Remove the site from UpdateVector sites because we have valid data.
       UpdateVectorSites -= EVs_site; 
       //Update ReturnStr for the sites we have Valid data...
       FuseFarmBlockImage &BlockImageToWrite = MSBlockImageToWrite[EVs_site];
       BlockImageToWrite.CleanupBeforeExit(ReturnString);
       ReturnStr[EVs_site]   = ReturnString; 
  
     }
   } // end Site loop

   //Update ReturnStr with the remaining Sites...
   if ((UpdateableThrd != UTL_VOID) && (UpdateVectorSites.GetNumSites() > 0)) {
     if (Datalog) { 
           printf("\n\n");
           printf("\t            -------------- ************** ------------- \n");
           printf("\t Using the Programmable RowAddrBlk pattern from UpdateableThrd argument \n");
           printf("\t              to run the site(s) with RowRepaired.\n");  
           printf("\t            -------------- ************** ------------- \n");
     }
     if (!ReadUpdateRowAddrBlk(RowStart, RowStop, NumRepairRows, CtlrNum, BlkNum, UpdateableThrd, InPin, OutPin, 
                               Datalog, MF_result, UpdateVectorSites, ExpectedStr, ReturnStr, FROMData, Technology)) {
         sprintf(TIFFReadErrStr,"TIFFRead::ERROR - ReadUpdateRowAddrBlk execution failed.  Abort Test.\n"); 
	 ERR.ReportError(ERR_GENERIC_CRITICAL, TIFFReadErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);
         return(TM_FAIL);
     }                     
   }
       
 } 
 else { // else if (HardcodedThrd == TR_NO_INT)     
  
   if (Datalog) printf("\n\t Using the Programmable RowAddrBlk pattern from UpdateableThrd argument.");  
   if (!ReadUpdateRowAddrBlk(RowStart, RowStop, NumRepairRows, CtlrNum, BlkNum, UpdateableThrd, InPin, OutPin, 
                             Datalog, MF_result, EnabledSites, ExpectedStr, ReturnStr, FROMData, Technology)) {
       sprintf(TIFFReadErrStr,"TIFFRead::ERROR - ReadUpdateRowAddrBlk execution failed.  Abort Test.\n"); 
       ERR.ReportError(ERR_GENERIC_CRITICAL, TIFFReadErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);       
       return(TM_FAIL);
   }
 } // end Hardcoded RowAddr pattern is not avail.

 site_iter = EnabledSites.Begin();
 for (site_iter.Begin(); !site_iter.End(); site_iter++) {
   SITE EVs_site = site_iter.GetValue();    
  //Compare the ExpectedStr against the ReturnStr
   if (strcmp(ExpectedStr[EVs_site], ReturnStr[EVs_site]) == 0) { ErrorCode[EVs_site] = 0; }
   else  ErrorCode[EVs_site] = 1;

   if (ErrorCode[EVs_site] == 0) MF_result[EVs_site] = TM_PASS;
   else MF_result[EVs_site] = TM_FAIL;
    
    
   // Print to Dataviewer
   if (Datalog) {
     printf("\n\n");
     printf("Site # %d - \n", EVs_site);
     printf("  ExpectedStr   : %s\n", (const char*)ExpectedStr[EVs_site]);
     printf("  ReturnStr     : %s\n", (const char*)ReturnStr[EVs_site]);
     printf("  FROMData      : %s\n", (const char*)FROMData[EVs_site]);
     printf("  ErrorCode     : %d\n", (int)ErrorCode[EVs_site]);
   }
   
 } // End of site loop

 // restore the initial voltage level for each power supply
 VI.ForceV(VddPin, present_vdd_value);

 return(MF_result);
}


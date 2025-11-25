/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name: TIFFReadDieID.cpp                 ***/
/***                    Description: TIFFReadDieID source file       ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/
#include "TIFuseFarmSupport.h"
#include "TWPDL.h"
#include "TWPDLexterns.h"

#define DieID_DEBUG 0 
#define EVt_PARAM_CHECK_ON true
 
static int FF_RunTimeParamChk = 0;
static int InitialExecution = 1;
char TIFFReadDieIDErrStr[BIGBUFSIZE] = "";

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


static BasicVar ReadGlobSpec(const char * Flag) 
{   
  Object obj = Object :: Find(Flag);
  if (obj.Valid()) {  //found parameter
      if (obj.GetType() == OBJ_PARAM) {					      
  	  Parameter myparam = obj; 
          Expression myexpr = myparam.GetExpression(PARAM_SELECTED);
          BasicVar myvar = myexpr.GetValue();
          return myvar;		 
      }
      else {
        return UTL_VOID;
      }
  }   
  else {
     return UTL_VOID;
  }
}


static bool ReadUpdateRowAddrBlk(int StartRowNum, int BlockNum, int Threads, PinML InPin, PinML OutPin, 
                                 bool Datalog, StringM &DevReg, TMResultM &MF_result, 
                                 Sites &EnabledSites, IntM &BadRepRow, int Technology) {
 

 MF_result = TM_PASS;
 StringS RetStr = "";
 char buff[BUFSIZE] = "";
 int RowAddr = 1;
 StringS ParityBits("");
 int GoodRow = 0;
 IntM OddRepaired = 0;
 IntM EvenRepaired = 0;
 BadRepRow = 0;
 SITE EVs_site;

 //Instantiate our local class Objects.  Assures all data is scoped to this function.
 FuseFarmVectorOps FFOper;
 MultiSiteFuseFarmBlockImage MSBlockImageToWrite;
 MultiSiteFuseFarmRowImage MSRowImageFromRead; 
 Sites ActiveSites = EnabledSites;
 
  //Read the current state of fuses in each row in the device
  for (RowAddr = StartRowNum; RowAddr < (StartRowNum+(MAXNUMBITS/NUMBITSINROW)); RowAddr++) {

      //creates FFOper.RowBlockAddr string 
      FFOper.BuildRowBlockAddr(BlockNum, RowAddr);  

      //Modifies a thread, starting at label Read_RowAddr, with RowBlockAddrdata, for the 
      //length of RowBlockAddrdata, serially on InPin 
      if (!FFOper.FuseFarmSet(Threads, "Read_RowAddr", FFOper.RowBlockAddr, InPin)) { 
        sprintf(TIFFReadDieIDErrStr,"TIFFReadDieID::ERROR - FuseFarmSet execution failed.\n");	
	ERR.ReportError(ERR_GENERIC_CRITICAL, TIFFReadDieIDErrStr, UTL_VOID, NO_SITES, UTL_VOID);
        return(false);
      }  

      //Runs a thread, pulls serial capture data from OutPin, starting at label Read_RowData, 
      //for Each Active Site, and stores it in RowImageFromRead.  

      if (FFOper.FuseFarmGet( Threads, "Read_RowData", MSRowImageFromRead, OutPin, RowAddr) == false) {
         sprintf(TIFFReadDieIDErrStr,"TIFFReadDieID::ERROR - FuseFarmGet execution failed.\n"); 
	 ERR.ReportError(ERR_GENERIC_CRITICAL, TIFFReadDieIDErrStr, UTL_VOID, NO_SITES, UTL_VOID);
         return(false);
      }  

      if (Datalog) printf("\n\nReading from ROW %d: ", RowAddr);

      SiteIter site_iter = EnabledSites.Begin();
      for (site_iter.Begin(); !site_iter.End(); site_iter++) {
      
           SITE EVs_site = site_iter.GetValue();
           FuseFarmBlockImage &BlockImageToWrite = MSBlockImageToWrite[EVs_site];
           FuseFarmRowImage &RowImageFromRead = MSRowImageFromRead[EVs_site];

           RowImageFromRead.GetProtectBits(Technology, ParityBits);
           if (Datalog) {
             if (Technology == 8)
                sprintf(buff, "\n  Site %d - [D33:D32]:[D0:D31] => %s", EVs_site, (const char*)ParityBits);
             else 
                sprintf(buff, "\n  Site %d - [WP:RP:Repr]:[D0:D31] => %s", EVs_site, (const char*)ParityBits);
             RowImageFromRead.Print((const char*)buff);
           } // Datalog

           int CurrentRowAddr = RowAddr;
           int Remain = 0;
           int RepairRow = 0;
           int RowRepaired = 0;
           
           if (Technology == 8) 
              RowRepaired = (strcmp(ParityBits, "11")) ? 0 : 1;
           else 
              RowRepaired = (ParityBits[2] == '1') ? 1 : 0;
           
           if (RowRepaired) {
             switch (StartRowNum) {
               case 1    : if (Technology == 8) 
                             RepairRow = RowAddr;
                           else 
                             RepairRow = 0;                          
                           break;      
               case 3    : if (CurrentRowAddr < StartRowNum) {
                             if (Technology == 8)
                               RepairRow = RowAddr;
                             else
                               RepairRow = 0;
                           }
                           else {
                               Remain = CurrentRowAddr % 2; 
                               if (Remain == 1) {
                                  if (OddRepaired[EVs_site] > 0) {
                                     BadRepRow[EVs_site] = 1;
                                  }
                                  else {RepairRow = 2; OddRepaired[EVs_site] = OddRepaired[EVs_site]++;}
                               }
                               else {
                                  if (EvenRepaired[EVs_site] > 0) {
                                     BadRepRow[EVs_site] = 1;
                                  }
                                  else {RepairRow = 1; EvenRepaired[EVs_site] = EvenRepaired[EVs_site]++;}
                               }
                           }
                           break;
               case 5    : if (CurrentRowAddr < StartRowNum) {
                             if (Technology == 8)
                               RepairRow = RowAddr;
                             else
                               RepairRow = 0;
                           }
                           else RepairRow = (CurrentRowAddr % 4) + 1;
                           break;                  
               case 9    : if (CurrentRowAddr < StartRowNum) {
                             if (Technology == 8)
                               RepairRow = RowAddr;
                             else
                               RepairRow = 0;
                           }
                           else 
                             RepairRow = (CurrentRowAddr % 8) + 1;
                           break;                  
             }
             
             
             if (BadRepRow[EVs_site] == 1) {
               MF_result[EVs_site] = TM_FAIL;
               if (Datalog) {
                      printf("\t    More Bad DieID Rows than Controller-based Rows. "
                             "Store the actual programmed data on row %d into DEVREG.\n", CurrentRowAddr);
               }
             }
             else {
               if (Datalog) printf("    Row %d is a bad row.  Read Controller-based Row %d.\n", CurrentRowAddr, RepairRow);
               FFOper.BuildRowBlockAddr(BlockNum, RepairRow); 
               if (!FFOper.FuseFarmSet(Threads, "Read_RowAddr", FFOper.RowBlockAddr, InPin)) { 
                   sprintf(TIFFReadDieIDErrStr,"TIFFReadDieID::ERROR - FuseFarmSet execution failed.\n");
		   ERR.ReportError(ERR_GENERIC_CRITICAL, TIFFReadDieIDErrStr, UTL_VOID, NO_SITES, UTL_VOID);
                   return(false);
               }  

               if (!FFOper.FuseFarmGet(Threads, "Read_RowData", RowImageFromRead, OutPin, RepairRow, EVs_site)) { 
                   sprintf(TIFFReadDieIDErrStr,"TIFFReadDieID::ERROR - FuseFarmGet execution failed.\n");
		   ERR.ReportError(ERR_GENERIC_CRITICAL, TIFFReadDieIDErrStr, UTL_VOID, NO_SITES, UTL_VOID); 
                   return(false);
               }  
             }
     
             RowImageFromRead.GetProtectBits(Technology, ParityBits);

             if (RowRepaired) 
                   GoodRow = RepairRow; 
             else  GoodRow = RowAddr; 
           
             if (Datalog) {
                 if (Technology == 8) 
                    sprintf(buff, "       Site %d - [D33:D32]:[D0:D31] => %s", EVs_site, (const char*)ParityBits);
                 else 
                    sprintf(buff, "       Site %d - [WP:RP:Repr]:[D0:D31] => %s", EVs_site, (const char*)ParityBits);
                 RowImageFromRead.Print((const char*)buff);
             }
           }  // end RowRepaired
           
           //Updates the block image with the row image. 
           BlockImageToWrite.UpdateFinalString(RowImageFromRead, DieID_DEBUG);

      } //end site loop
  } // end for RowAddr loop

  EnabledSites = ActiveSites;
  SiteIter site_iter = EnabledSites.Begin();
  for (site_iter.Begin(); !site_iter.End(); site_iter++) {
    //very important to clear these global values and set the outputs before leaving.  
    //To make sure this previous data is not around to accidentally be used for next
    //Call to this method.
    SITE EVs_site = site_iter.GetValue();
    FuseFarmBlockImage &BlockImageToWrite = MSBlockImageToWrite[EVs_site];
    BlockImageToWrite.CleanupBeforeExit(RetStr);
    DevReg[EVs_site]   = "";
    DevReg[EVs_site]   = RetStr;
  }
  
  return (true);
} // end ReadUpdateRowAddrBlk  

static bool ParamCheck(EnumS <FFTech> Technology, IntS BlockNum, IntS StartRowNum, IntS DieIDThrd, IntS Threads, PinML InPin, PinML OutPin, PinML VddPin, FloatS VddVoltages) {

   //First let's check Threads Array.  Make sure we can read the values.
   //check existence of threads at run-time, when there is an active pattern sequence. 
   if ((DieIDThrd == UTL_VOID) && (Threads == UTL_VOID)) { 
        sprintf(TIFFReadDieIDErrStr,"TIFFReadDieID::ERROR - Couldn't read data from DieIDThrd or Threads argument.  Make sure you enter an valid thread.\n");
        ERR.ReportError(ERR_INVALID_PARAMETER, TIFFReadDieIDErrStr, UTL_VOID, NO_SITES, UTL_VOID);
	return (false);  
   }

   if  (DieIDThrd != UTL_VOID) {
        if ((DieIDThrd > 8192) || (DieIDThrd < 0)) {
          sprintf(TIFFReadDieIDErrStr,"TIFFReadDieID::ERROR - Invalid DieIDThrd Argument.\n Please enter a valid DieIDThrd index in your pattern sequence.\n");
          ERR.ReportError(ERR_INVALID_PARAMETER, TIFFReadDieIDErrStr, UTL_VOID, NO_SITES, UTL_VOID);
	  return (false);  
        }   
   }

   if  (Threads != UTL_VOID) {
        if ((Threads > 8192) || (Threads < 0)) {
          sprintf(TIFFReadDieIDErrStr,"TIFFReadDieID::ERROR - Invalid Threads Argument.\n Please enter a valid Threads index in your pattern sequence.\n");
          ERR.ReportError(ERR_INVALID_PARAMETER, TIFFReadDieIDErrStr, UTL_VOID, NO_SITES, UTL_VOID);
	  return (false);  
        }   
   }

   if ((VddVoltages == UTL_VOID) && ( Technology == UTL_VOID )) {
        sprintf(TIFFReadDieIDErrStr,"TIFFReadDieID::ERROR - Need to define Technology or enter the VddVoltages real value.\n");
	ERR.ReportError(ERR_INVALID_PARAMETER, TIFFReadDieIDErrStr, UTL_VOID, NO_SITES, UTL_VOID);
        return (false);     
   }    

   //Check BlockNum Number
   if ((BlockNum == UTL_VOID) || (BlockNum < 0) || (BlockNum > MAXBLOCKNUM )) {
        sprintf(TIFFReadDieIDErrStr, "TIFFReadDieID::ERROR - Invalid BlockNum Argument \n"
             "Should be from %d - %d\n", 0, MAXBLOCKNUM );
        ERR.ReportError(ERR_INVALID_PARAMETER, TIFFReadDieIDErrStr, UTL_VOID, NO_SITES, UTL_VOID);
        return (false);     
   }

   //Check for valid Row Num 
   if (Technology == 8) {
     if ((!((StartRowNum == 1) || (StartRowNum == 3) || (StartRowNum == 5)))) {
        sprintf(TIFFReadDieIDErrStr, "TIFFReadDieID::ERROR - %d is an invalid StartRowNum !!!\n"
                "A valid StartRowNum for C014_SR70 controller is 1,3 or 5.\n", (int)StartRowNum);
        ERR.ReportError(ERR_INVALID_PARAMETER, TIFFReadDieIDErrStr, UTL_VOID, NO_SITES, UTL_VOID);
        return (false);  
     }
   }
   else { // (Technology != 8)   
     if ((!((StartRowNum == 1) || (StartRowNum == 3) 
         || (StartRowNum == 5) || (StartRowNum == 9)))) {
        sprintf(TIFFReadDieIDErrStr, "TIFFReadDieID::ERROR - %d is an invalid StartRowNum !!!\n"
                "A valid StartRowNum for Non-C014_SR70 controller is 1,3,5 or 9.\n", (int)StartRowNum);
        ERR.ReportError(ERR_INVALID_PARAMETER, TIFFReadDieIDErrStr, UTL_VOID, NO_SITES, UTL_VOID);
        return(false);  
     }
   } // end else

   //Check number of pins.  Support multiple pins for Vdd
   if (VddPin.GetNumPins() < 1) {
        sprintf(TIFFReadDieIDErrStr,"TIFFReadDieID::ERROR - Need to specify at least one pin each \n"
          "for VddPin argument.\n");
	ERR.ReportError(ERR_INVALID_PARAMETER, TIFFReadDieIDErrStr, UTL_VOID, NO_SITES, UTL_VOID);
        return (false);     
   }   
   //Check number of pins.  Support only one Inpin / Outpin.
   if ((InPin.GetNumPins() != 1) || (OutPin.GetNumPins() != 1)) {
        sprintf(TIFFReadDieIDErrStr,"TIFFReadDieID::ERROR - Need to specify at only one pin \n"
          "for InPin/OutPin argument.\n");
	ERR.ReportError(ERR_INVALID_PARAMETER, TIFFReadDieIDErrStr, UTL_VOID, NO_SITES, UTL_VOID);
        return (false);     
   }   

   return true;

}

TMResultM TIFFReadDieID(EnumS <FFTech> Technology, EnumS <ChkSumBits> ChkSumInc, BoolS BitOrder, IntS BlockNum, IntS StartRowNum, 
                        IntS DieIDThrd, IntS Threads, PinML InPin, PinML OutPin, PinML VddPin, FloatS VddVoltages, BoolS PartialDieID,
                        IntM& DEVX, IntM& DEVY, IntM& DEVWAF, StringM& DEVLOT, StringM& DEVFAB, StringM& DEVFABBE, StringM& DEVDESREV, 
			StringM& DEVWAFID, StringM& DEVSUCCESS, StringM& DEVTESTCODE, StringM& DEVMEMREPAIR, 
			StringM& DEVRESERVED, StringM& DEVRESERVED2, StringM& DEVRESERVED3, StringM& DEVRESERVED4, StringM& DEVCB, StringM& DEVMISC,
                        StringM& DEVREG, IntS& ReturnStartRow, BoolM& VirginDie, BoolS Datalog = false, BoolS TWDatalog = false) {

   /******************************************************************************************************************
  *  DieID Register Format:  Q127-Q0                                                                                 *
  *                                                                                                                  *
  *                        C027 R1.21                     C027 R1.33                        C021 & C014              *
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

 // DieID Definition per C027 DieID Definition Rev. 1.21 (Technology = 0)
 int CHECKSUMWIDTH =  14;
 int XEnd          =  11;  int XStart        =   0;
 int YEnd          =  23;  int YStart        =  12;
 int WAFEREnd      =  31;  int WAFERStart    =  24;
 int LOTEnd        =  55;  int LOTStart      =  32;
 int FABFEEnd      =  59;  int FABFEStart    =  56;
 int FABBEEnd      =  -1;  int FABBEStart    =  -1;
 int DESREVEnd     =  63;  int DESREVStart   =  60;
 int TSTCODEEnd    =  64;  int TSTCODEStart  =  64;
 int MEMRPEnd      =  65;  int MEMRPStart    =  65;
 int RESERV1End    = 112;  int RESERV1Start  =  66;
 int RESERV2End    =  -1;  int RESERV2Start  =  -1;
 int RESERV3End    =  -1;  int RESERV3Start  =  -1;
 int RESERV4End    =  -1;  int RESERV4Start  =  -1;
 int CKSUMEnd      = 126;  int CKSUMStart    = 113;
 int UNUSEDEnd     = 127;  int UNUSEDStart   = 127;

 // DieID Definition per C027 DieID Definition Rev. 1.33 (Technology = 1)
 if (Technology == 1) {
     WAFEREnd      =  29;  WAFERStart    =  24;
     RESERV1End    =  31;  RESERV1Start  =  30;
     DESREVEnd     =  64;  DESREVStart   =  60;
     TSTCODEEnd    =  -1;  TSTCODEStart  =  -1;
     FABBEEnd      =  69;  FABBEStart    =  66;
     RESERV3End    =  70;  RESERV3Start  =  70;
     RESERV4End    =  71;  RESERV4Start  =  71;
     RESERV2End    = 112;  RESERV2Start  =  72;
 }
 // DieID Definition for C021 & C14  (Technology = 2-8)
 if ((Technology >= 2) && (Technology <= 8)) {
     WAFEREnd      =  29;  WAFERStart    =  24;
     FABFEEnd      =  60;  FABFEStart    =  56;
     FABBEEnd      =  63;  FABBEStart    =  61;
     DESREVEnd     = 100;  DESREVStart   =  96;
     TSTCODEEnd    =  -1;  TSTCODEStart  =  -1;
     MEMRPEnd      = 101;  MEMRPStart    = 101;
     RESERV1End    =  31;  RESERV1Start  =  30;
     RESERV3End    = 112;  RESERV3Start  = 102;
     RESERV4End    =  -1;  RESERV4Start  =  -1;
     RESERV2End    =  95;  RESERV2Start  =  64;
 }

 // Initialize variables within Execute():
 TMResultM MF_result = TM_PASS;
 IntM BadRepRow = 0;
 StringS ReturnString("");  
 StringM DevReg;  
 char buff[BUFSIZE] = "";
 int RowAddr;
 StringS ParityBits("");
 int RowRepaired = 0;
 Sites EnabledSites = ActiveSites;
 Sites DieIDThrSites = ActiveSites;
 Sites UpdateVectorSites = ActiveSites;
 SITE EVs_site;
 VirginDie = false;

 //Instantiate our local class Objects.  Assures all data is scoped to this execution.
 FuseFarmVectorOps FFOper;
 MultiSiteFuseFarmBlockImage MSBlockImageToWrite;
 MultiSiteFuseFarmRowImage MSRowImageFromRead; 

 //Run-time ParamCheck checks are ONLY for things critical to operation that are NOT Arguments
 if ( EVt_PARAM_CHECK_ON ) {
   //Be careful with EVt_PARAM_CHECK_ON.  It can be unknowingly Set by user in the performance menu of optool.  
   //It is Often used to reduce test time in production progs. Left here because of legacy.  SivaP 063003
   FF_RunTimeParamChk = 1; //Enable Run-Time ParamCheck().
   if (!ParamCheck( Technology, BlockNum, StartRowNum, DieIDThrd, Threads, InPin, OutPin, VddPin, VddVoltages)) {
     FF_RunTimeParamChk = 0; //Set back to zero... 
     MSBlockImageToWrite.CleanupBeforeExit();
     return(TM_PARAM_FAIL);  
   }
   FF_RunTimeParamChk = 0; //Set back to zero...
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
        sprintf(TIFFReadDieIDErrStr, "TIFFRead::ERROR - VDD level measures from tester's VDD supply = 0.0V.\n"
                                "Please check VDD supply level for Site %d.\n", site);
        ERR.ReportError(ERR_GENERIC_CRITICAL, TIFFReadDieIDErrStr, UTL_VOID, site, UTL_VOID);
        return (TM_PARAM_FAIL);
     }
     if (VddVoltages == UTL_VOID) //Set Default VDD level:
        VddVoltages = initial_supply_value[site][pin_counter];
   }     
 }

 if(!FFOper.SetSupply(VddPin, VddVoltages)) return TM_FAIL;
 FFOper.Wait(PSDelay); 

 //Need to run all the patterns once to guarantee they are loaded into the hardware.
 PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
 if (InitialExecution) {
   if (DieIDThrd != UTL_VOID) DIGITAL.ExecutePattern(pattern_setup.GetPatternBurst(DieIDThrd).GetName());
   if (Threads != UTL_VOID) DIGITAL.ExecutePattern(pattern_setup.GetPatternBurst(Threads).GetName()); 
   InitialExecution = 0;
 }

    
       /************************************************************
      *  If BitOrder = FALSE  (Standard DieID) (MSB:LSB)           *
      *     Row N     : Unused Bit, Checksum, Reserved Bits        *
      *     Row N + 1 : Reserved Bits, Mem_Repaired, Test Code     *
      *     Row N + 2 : DesignRev, FABCode, Lot #                  *
      *     Row N + 3 : Wafer #, Y Coordinate, X Coordinate        *         
      *                                                            *
      *  If BitOrder = TRUE  (Custom DieID)  (LSB:MSB)             *
      *     Row N     : X Coordinate, Y Coordinate, Wafer #        *
      *     Row N + 1 : Lot #, FABCode, DesignRev                  *
      *     Row N + 2 : Test Code, Mem_Repaired, Reserved Bits     *
      *     Row N + 3 : Reserved Bits, Checksum, Unused Bit        *         
      *************************************************************/

 if (Datalog) printf("\n\n.................... TIFFReadDieID: STARTING NEW DIEID from Block %d ....................\n", (int)BlockNum);

 if (DieIDThrd != UTL_VOID) {  //Hard Coded RowAddr DieID pattern is available
   
  
     if (Datalog) printf("\n\t Using Hardcoded RowAddr DieID pattern from DieIDThrd argument.");  
     for (RowAddr = StartRowNum; 
                    ((RowAddr < StartRowNum+(MAXNUMBITS/NUMBITSINROW)) && (DieIDThrSites.GetNumSites() > 0)); 
                    RowAddr++) {


       if (RowAddr == StartRowNum) {
         if (FFOper.FuseFarmGet( DieIDThrd, "Read_RowData1", MSRowImageFromRead, OutPin, RowAddr) == false) {
            sprintf(TIFFReadDieIDErrStr,"TIFFReadDieID::ERROR - FuseFarmGet execution failed.\n");
	    ERR.ReportError(ERR_GENERIC_CRITICAL, TIFFReadDieIDErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);
            return(TM_FAIL);
         }
       }
       if (RowAddr == (StartRowNum + 1)) {
         if (FFOper.FuseFarmGet( DieIDThrd, "Read_RowData2", MSRowImageFromRead, OutPin, RowAddr) == false) {
            sprintf(TIFFReadDieIDErrStr,"TIFFReadDieID::ERROR - FuseFarmGet execution failed.\n");
	    ERR.ReportError(ERR_GENERIC_CRITICAL, TIFFReadDieIDErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);
            return(TM_FAIL);
         }
       }
       if (RowAddr == (StartRowNum + 2)) {
         if (FFOper.FuseFarmGet( DieIDThrd, "Read_RowData3", MSRowImageFromRead, OutPin, RowAddr) == false) {
            sprintf(TIFFReadDieIDErrStr,"TIFFReadDieID::ERROR - FuseFarmGet execution failed.\n");
	    ERR.ReportError(ERR_GENERIC_CRITICAL, TIFFReadDieIDErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);
            return(TM_FAIL);
         }
       }
       if (RowAddr == (StartRowNum + 3)) {
         if (FFOper.FuseFarmGet( DieIDThrd, "Read_RowData4", MSRowImageFromRead, OutPin, RowAddr) == false) {
            sprintf(TIFFReadDieIDErrStr,"TIFFReadDieID::ERROR - FuseFarmGet execution failed.\n");
	    ERR.ReportError(ERR_GENERIC_CRITICAL, TIFFReadDieIDErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);
            return(TM_FAIL);
         }
       }

       if (Datalog) printf("\n\nReading from ROW %d: ", RowAddr);

       site_iter = DieIDThrSites.Begin();
       for( site_iter.Begin(); !site_iter.End(); site_iter++ ) {        
          SITE EVs_site = site_iter.GetValue();
          FuseFarmBlockImage &BlockImageToWrite = MSBlockImageToWrite[EVs_site];
          FuseFarmRowImage &RowImageFromRead = MSRowImageFromRead[EVs_site];
        
          RowImageFromRead.GetProtectBits(Technology, ParityBits);
          if (Datalog) {
             if (Technology == 8)
                sprintf(buff, "\n  Site %d - [D33:D32]:[D0:D31] => %s", EVs_site, (const char*)ParityBits);
             else 
                sprintf(buff, "\n  Site %d - [WP:RP:Repr]:[D0:D31] => %s", EVs_site, (const char*)ParityBits);
             RowImageFromRead.Print((const char*)buff);
          } // Datalog
         
          if (Technology == 8) 
             RowRepaired = (strcmp(ParityBits, "11")) ? 0 : 1;
          else 
             RowRepaired = (ParityBits[2] == '1') ? 1 : 0;
           
          if (RowRepaired) {
             //This site will have to be read by programmable RowAddr Pattern. 
             if (Datalog) printf("       Row %d contains unsuccessful programmed DieID data. \n", RowAddr);
             MF_result[EVs_site] = TM_FAIL;
             if (Threads == UTL_VOID) {
               //This site *can't* be read by programmable RowAddr Pattern. 
               if (Datalog) printf("       No programmable RowAddr Pattern. "
                                   "Store the actual programmed data into DEVREG.\n");
             }
             else  DieIDThrSites -= EVs_site; //Remove the site.
          }  // end if (RowRepaired)

          //Updates the block image with the row image. 
          BlockImageToWrite.UpdateFinalString(RowImageFromRead, DieID_DEBUG);

       } //end site loop

     } // end for RowAddr loop

     
     site_iter = UpdateVectorSites.Begin();
     for( site_iter.Begin(); !site_iter.End(); site_iter++ ) {
     
       SITE EVs_site = site_iter.GetValue();
       //Update DEVREG for all sites 
       FuseFarmBlockImage &BlockImageToWrite = MSBlockImageToWrite[EVs_site];
       BlockImageToWrite.CleanupBeforeExit(ReturnString);
       DevReg[EVs_site] = "";
       DevReg[EVs_site] = ReturnString; 

       if (MF_result[EVs_site] == TM_PASS) {
         UpdateVectorSites -= EVs_site; // Get the list of failed sites
       }

     } // end Site loop

     //Update DEVREG with the remaining Sites...
     if ((Threads != UTL_VOID) && (UpdateVectorSites.GetNumSites() > 0)) {
       if (Datalog) { 
             printf("\n\n");
             printf("\t         -------------- ************** ------------- \n");
             printf("\t Using the Programmable RowAddrBlk pattern from Threads argument \n");
             printf("\t            to run the site(s) with RowRepaired.\n");  
             printf("\t         -------------- ************** ------------- \n");
       }
       if (!ReadUpdateRowAddrBlk(StartRowNum, BlockNum, Threads, InPin, OutPin, Datalog, 
                                 DevReg, MF_result, UpdateVectorSites, BadRepRow, Technology)) { 
          sprintf(TIFFReadDieIDErrStr,"TIFFReadDieID::ERROR - FuseFarmGet execution failed.\n");
	  ERR.ReportError(ERR_GENERIC_CRITICAL, TIFFReadDieIDErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID); 
          return(TM_FAIL);
       }  
     }

       
 } 
 else { // else if (DieIDThrd == TR_NO_INT)     
  
     if (Datalog) printf("\n\t Using the Programmable RowAddrBlk pattern from Threads argument.");  
     if (!ReadUpdateRowAddrBlk(StartRowNum, BlockNum, Threads, InPin, OutPin, Datalog, 
                               DevReg, MF_result, EnabledSites, BadRepRow, Technology)) { 
          sprintf(TIFFReadDieIDErrStr,"TIFFReadDieID::ERROR - FuseFarmGet execution failed.\n");
	  ERR.ReportError(ERR_GENERIC_CRITICAL, TIFFReadDieIDErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);
          return(TM_FAIL);
     }  

 } // end Hardcoded RowAddr DieID pattern is not avail.

 // restore the initial voltage level for each power supply
 VI.ForceV(VddPin, present_vdd_value);
 
 StringM DEVRESERVEDTW;     
 StringM DEVRESERVED2TW;
 StringM DEVRESERVED3TW;
 StringM DEVRESERVED4TW;
 StringM DEVCBTW;
 StringM DEVREGTW;
 
 site_iter = EnabledSites.Begin();
 for( site_iter.Begin(); !site_iter.End(); site_iter++ ) {
  SITE EVs_site = site_iter.GetValue();
  DEVX[EVs_site] = -1;
  DEVY[EVs_site] = -1;
  DEVWAF[EVs_site] = -1;
  DEVLOT[EVs_site] = "-1";
  DEVFAB[EVs_site] = "-1";
  DEVFABBE[EVs_site] = "-1";
  DEVDESREV[EVs_site] = "-1";
  DEVTESTCODE[EVs_site] = "-1";
  DEVMEMREPAIR[EVs_site] = "-1";
  DEVRESERVED[EVs_site] = "-1";     
  DEVRESERVED2[EVs_site] = "-1";
  DEVRESERVED3[EVs_site] = "-1";
  DEVRESERVED4[EVs_site] = "-1";
  DEVMISC[EVs_site] = "-1";
  DEVWAFID[EVs_site] = "-1";   
  DEVCB[EVs_site] = "-1";
  DEVSUCCESS[EVs_site] = "-1";   
  DEVREG[EVs_site] = "-1";
  ReturnStartRow = StartRowNum;

  DEVRESERVEDTW[EVs_site] = "0b";     
  DEVRESERVED2TW[EVs_site] = "0b";
  DEVRESERVED3TW[EVs_site] = "0b";
  DEVRESERVED4TW[EVs_site] = "0b";
  DEVCBTW[EVs_site] = "0b";
  DEVREGTW[EVs_site] = "0b";

  // DieID is not programmed
  if ( (BadRepRow[EVs_site] == 1) ||
       (strncmp(DevReg[EVs_site], "00000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000", 128) == 0) )
  {
      VirginDie[EVs_site] = true;
      MF_result[EVs_site] = TM_FAIL;
  }

  if (MF_result[EVs_site] == TM_FAIL) {
    DEVSUCCESS[EVs_site] = "0";
    IO.Print(DEVREG[EVs_site],"%s", DevReg[EVs_site]);  
    DEVREGTW[EVs_site] += DevReg[EVs_site];  
       
    if (Datalog) {
      printf("\n\nSite #%d DieID: \n", EVs_site);
      printf("--------------\n");
      printf("DieID Register   : %s\n", (const char*)DEVREGTW[EVs_site]);
      printf("                   (Misc bit, chksum,.................................................................................................,wafer, y, x) \n");
      printf("DEVSUCCESS       : %s\n", (const char*)DEVSUCCESS[EVs_site]);
      printf("ReturnStartRow   : %d\n", (int)ReturnStartRow);

      printf("This Die has BAD DIEID. No other data processing will be done for this site.\n");
    }
  }
  else { // (MF_result[EVs_site] == PASS)

      // Convert DevReg format from character array into integer array
      int   bitcntr = 0;
      int d[MAXNUMBITS];
      for (bitcntr = (MAXNUMBITS-1); bitcntr > -1; bitcntr--) {
        if (DevReg[EVs_site][bitcntr] == '0') d[bitcntr] = 0;
        else d[bitcntr] = 1;
        if (DieID_DEBUG) printf("dbit%d = %d\n",bitcntr,d[bitcntr]);
      }

      if (BitOrder == false) {  // Flip the DevReg array to match the DieID array
        int bit = 0;
        for (int swapbit = (MAXNUMBITS - 1); swapbit >= (MAXNUMBITS / 2); swapbit--, bit++) {
            int tmpDieIdReg =  d[swapbit];
            int tmpDieIdReg2 = d[bit];
            d[bit] = tmpDieIdReg;
            d[swapbit] = tmpDieIdReg2;
        }
        if (DieID_DEBUG) {
            for (int cntr = 0; cntr < MAXNUMBITS; cntr++) { printf("swapped dbit%d = %d\n",cntr,d[cntr]); }
        }
      }


      //***********************   Get DEVREG   ***********************//
      char tempcharbuff[BUFSIZE] = "";
      if (BitOrder) {
          strcpy(tempcharbuff, DevReg[EVs_site]);
          FlipString(tempcharbuff);
	  DevReg[EVs_site] = tempcharbuff; 
      }
      IO.Print(DEVREG[EVs_site],"%s", DevReg[EVs_site]); 
      DEVREGTW[EVs_site] += DevReg[EVs_site];

      //********************* Get x Coordinate *********************//
      DEVX[EVs_site] = 0;
      for (int xbit_cntr = XEnd; xbit_cntr >= XStart; xbit_cntr--) {
          DEVX[EVs_site] = DEVX[EVs_site]*2 + d[xbit_cntr];
      }

      //********************* Get y Coordinate *********************//
      DEVY[EVs_site] = 0;
      for (int ybit_cntr = YEnd; ybit_cntr >= YStart; ybit_cntr--) {
          DEVY[EVs_site] = DEVY[EVs_site]*2 + d[ybit_cntr];
      }

      //********************* Get wafer Coordinate *****************//
      DEVWAF[EVs_site] = 0;
      char DEVWAFstr[5] = "";

      for (int wbit_cntr = WAFEREnd; wbit_cntr >= WAFERStart; wbit_cntr--) {
          DEVWAF[EVs_site] = DEVWAF[EVs_site]*2 + d[wbit_cntr];
      }
      if (DEVWAF[EVs_site] < 10) { sprintf(DEVWAFstr, "0%d", (int)DEVWAF[EVs_site]); }
      else sprintf(DEVWAFstr, "%d", (int)DEVWAF[EVs_site]);


      if (PartialDieID) {
        BasicVar SpecVal;
	SpecVal = ReadGlobSpec("STPTWX");
	int TIGlobalSTPTWX = (SpecVal != UTL_VOID) ? (int)(SpecVal.GetIntS()) :(int) -1.0;
        	
	SpecVal = ReadGlobSpec("STPTWY");
        int TIGlobalSTPTWY = (SpecVal != UTL_VOID) ? (int)(SpecVal.GetIntS()) :(int) -1.0;

        char WaferId[BUFSIZE] = "";
        char FabCode[3]= "Z";
        char LotNum[10]="0";
        char Wafer[4]="0";
        char buf[BUFSIZE] = "";
	
      
        SpecVal = ReadGlobSpec("TIWaferID"); 
        StringS WaferIdStr = (SpecVal != UTL_VOID) && (strcmp(SpecVal.GetStringS(),"") != 0) ? SpecVal.GetStringS() : (StringS)"0";
        strcpy(WaferId, WaferIdStr); 

        strcpy(buf, WaferId); 
        if (strstr(buf,"-")) {
           strcpy(FabCode,strtok(buf,"-")); //Get pointers
           strcpy(LotNum , strtok(NULL,"-"));
           strcpy(Wafer , strtok(NULL,"-"));
        } 
        else { 
           sprintf(TIFFReadDieIDErrStr, "TIFFReadDieID::ERROR - Site %d: didn't have a valid Wafer Scribe ID\n", EVs_site);
	   ERR.ReportError(ERR_GENERIC_CRITICAL, TIFFReadDieIDErrStr, UTL_VOID, EVs_site, UTL_VOID);
           MF_result[EVs_site] = TM_PARAM_FAIL;
           continue;
        }
        int TIWaferNum = atoi(Wafer);
      
      
        bool DEVXmatch = false;
        bool DEVYmatch = false;
        bool DEVWAFmatch = false;
      
        if (DEVX[EVs_site] == TIGlobalSTPTWX) 
           DEVXmatch = true;
        if (DEVY[EVs_site] == TIGlobalSTPTWY) 
           DEVYmatch = true;
        if (DEVWAF[EVs_site] == TIWaferNum) 
           DEVWAFmatch = true;
          
        if (DEVXmatch && DEVYmatch && DEVWAFmatch)
             MF_result[EVs_site] = TM_PASS;
        else MF_result[EVs_site] = TM_FAIL;

      } // end if (PartialDieID)
      else { // if !(PartialDieID)

        //********************* Get Lot Number ***********************//
        unsigned int intlot = 0;
        StringS lotstr("");
        int maxlotdigit = 7;

        for (int lbit_cntr = LOTEnd; lbit_cntr >= LOTStart; lbit_cntr--) {
           intlot = intlot*2 + d[lbit_cntr];
        }
        IO.Print(lotstr, "%ld", (IntS)intlot);
        if (lotstr.Length() > maxlotdigit) {
           printf("\nTIFFReadDieID::ERROR - Site %d: Lot ID %d contains "
                  "more than maximum %d digits for TI LotID.\n", EVs_site, intlot, maxlotdigit);
           printf("DieID register: %s \n", (const char*)DEVREG[EVs_site]);
           MF_result[EVs_site] = TM_FAIL;
           continue;
        }
        else {
           while (lotstr.Length() < maxlotdigit) {
             IO.Print(lotstr, "0%s", lotstr);
           }
        }

        IO.Print(DEVLOT[EVs_site], "%s", lotstr);

        //*********************** Get Fab Code ***********************//
        int intfabfe = 0;
        int fbit_cntr;

        for ( fbit_cntr = FABFEEnd; fbit_cntr >= FABFEStart; fbit_cntr--) {
           intfabfe = intfabfe*2 + d[fbit_cntr];
        }

        switch (intfabfe) {
           case 0 :      DEVFAB[EVs_site] = "S-"; break;   /* FS_UMCI    UMCi       (300mm)          */
           case 1 :      DEVFAB[EVs_site] = "K-"; break;   /* FS_UMC12A  UMCFAB12A  (300mm)          */
           case 2 :      DEVFAB[EVs_site] = "E-"; break;   /* FS_SMIC12E SMIC       (300mm)          */
           case 3 :      DEVFAB[EVs_site] = "D-"; break;   /* KFAB       KFAB       (200mm)          */
           case 4 :      DEVFAB[EVs_site] = "N-"; break;   /* FS_TSMC12  TSMCFAB12  (300mm)          */
           case 5 :      DEVFAB[EVs_site] = "A-"; break;   /* FS_SMIC8A  SMIC       (200mm)          */
           case 6 :      DEVFAB[EVs_site] = "4-"; break;   /* DM6FAB     DMOS6      (300mm)          */
           case 7 :      DEVFAB[EVs_site] = "Q-"; break;   /* FS_UMC     UMCFAB8D   (200mm)          */
           case 8 :      DEVFAB[EVs_site] = "P-"; break;   /* FS_TSMC14  TSMCFAB14  (300mm)          */
           case 9 :      DEVFAB[EVs_site] = "7-"; break;   /* FS_CSM7     CSM7       Chartered Fab 7 */
           case 10:      DEVFAB[EVs_site] = "N-"; break;   /* FS_SAMSUNG1 SAMSUNG                    */
           case 11:      DEVFAB[EVs_site] = "8-"; break;   /* FS_RFAB    RFAB                        */
           default:      DEVFAB[EVs_site] = "--"; break;   /* OPEN                                   */
        }

        if (Technology != 0) {
           int intfabbe = 0;
           for ( fbit_cntr = FABBEEnd; fbit_cntr >= FABBEStart; fbit_cntr--) {
              intfabbe = intfabbe*2 + d[fbit_cntr];
           }
           switch (intfabbe) {
             case 1 :      DEVFABBE[EVs_site] = "K-"; break; /* FS_UMC12A  UMCFAB12A  (300mm)          */
             case 2 :      DEVFABBE[EVs_site] = "E-"; break; /* FS_SMIC12E SMIC       (300mm)          */
             case 3 :      DEVFABBE[EVs_site] = "D-"; break; /* KFAB       KFAB       (200mm)          */
             case 4 :      DEVFABBE[EVs_site] = "N-"; break; /* FS_TSMC12  TSMCFAB12  (300mm)          */
             case 5 :      DEVFABBE[EVs_site] = "A-"; break; /* FS_SMIC8A  SMIC       (200mm)          */
             case 6 :      DEVFABBE[EVs_site] = "4-"; break; /* DM6FAB     DMOS6      (300mm)          */
             case 7 :      DEVFABBE[EVs_site] = "Q-"; break; /* FS_UMC     UMCFAB8D   (200mm)          */
             case 8 :      DEVFABBE[EVs_site] = "P-"; break; /* FS_TSMC14  TSMCFAB14  (300mm)          */
             case 9 :      DEVFABBE[EVs_site] = "7-"; break; /* FS_CSM7     CSM7       Chartered Fab 7 */
             case 10:      DEVFABBE[EVs_site] = "N-"; break; /* FS_SAMSUNG1 SAMSUNG                    */
             case 11:      DEVFABBE[EVs_site] = "8-"; break; /* FS_RFAB    RFAB                        */
             default:      DEVFABBE[EVs_site] = "--"; break; /* OPEN                                   */
           }
        }

        //***********************    Get Wafer ID   ***********************//
        IO.Print(DEVWAFID[EVs_site], "%s%s-%s", DEVFAB[EVs_site], DEVLOT[EVs_site], (StringS)DEVWAFstr);

        //*********************** Get Revision Code ***********************//
        unsigned int intdesrev = 0;
	StringS buff;

        for (int revcode_cntr = DESREVEnd; revcode_cntr >= DESREVStart; revcode_cntr--) {
           intdesrev = intdesrev*2 + d[revcode_cntr];
        }
	sprintf(tempcharbuff, "%c",((intdesrev != 0) ? (intdesrev+64) : 'Z'));
	IO.Print(DEVDESREV[EVs_site],"%s", (StringS)tempcharbuff);
        
 
        //************** Get Test Code / Memory Fail *********************//
        unsigned int inttstcode = 0;

        if (Technology == 0) {
           for (int tbit_cntr = TSTCODEEnd; tbit_cntr >= TSTCODEStart; tbit_cntr--) {
              inttstcode = inttstcode*2 + d[tbit_cntr];
           }
           IO.Print(DEVTESTCODE[EVs_site],"%d",(IntS)inttstcode);
        }

        //*********************** Get Mem Repair Code ***********************//
        unsigned int intmemrp = 0;

        for (int rambit_cntr = MEMRPEnd; rambit_cntr >= MEMRPStart; rambit_cntr--) {
           intmemrp = intmemrp*2 + d[rambit_cntr];
        }
        IO.Print(DEVMEMREPAIR[EVs_site],"%d",(IntS)intmemrp);

        //*********************** Get Reserved Number ***********************//
        int rbit_cntr = 0;
        DEVRESERVED[EVs_site] = "";

        for ( rbit_cntr = RESERV1End; rbit_cntr >= RESERV1Start; rbit_cntr--) {
	   IO.Print(buff, "%d", (IntS)d[rbit_cntr]);
           DEVRESERVED[EVs_site] += buff;
        }
        DEVRESERVEDTW[EVs_site] += DEVRESERVED[EVs_site];

        if (Technology != 0) {
           DEVRESERVED2[EVs_site] = "";
           DEVRESERVED3[EVs_site] = "";
           for (rbit_cntr = RESERV2End; rbit_cntr >= RESERV2Start; rbit_cntr--) {
	      IO.Print(buff, "%d", (IntS)d[rbit_cntr]);
              DEVRESERVED2[EVs_site] += buff;
           }
           DEVRESERVED2TW[EVs_site] +=  DEVRESERVED2[EVs_site];

           for (rbit_cntr = RESERV3End; rbit_cntr >= RESERV3Start; rbit_cntr--) {
	      IO.Print(buff, "%d", (IntS)d[rbit_cntr]);
              DEVRESERVED3[EVs_site] += buff;
           }
           DEVRESERVED3TW[EVs_site] += DEVRESERVED3[EVs_site];
        }
 
        if (Technology == 1) {
           DEVRESERVED4[EVs_site] = "";
           for (rbit_cntr = RESERV4End; rbit_cntr >= RESERV4Start; rbit_cntr--) {
	      IO.Print(buff, "%d", (IntS)d[rbit_cntr]);
              DEVRESERVED4[EVs_site] += buff;
           }
           DEVRESERVED4TW[EVs_site] += DEVRESERVED4[EVs_site];
        }
 
        //*********************** Get Unused string  ***********************//
        StringS unusedstr("");

        for (int ubit_cntr = UNUSEDEnd; ubit_cntr >= UNUSEDStart; ubit_cntr--) {
	   IO.Print(buff,"%d", (IntS)d[ubit_cntr]);
           unusedstr += buff;
        }	
        DEVMISC[EVs_site] = unusedstr;
 
        // Calculate checksum using Hamming Code
        int chkbits[MAXNUMBITS];

        if ((Technology == 2) || ((ChkSumInc == 0) && ((Technology >= 6) && (Technology <= 8)))) {
          // C021 or C021_GS60 & C014 without LBE & MAKE bits
          chkbits[113]= 0^d[  0]^d[  2]^d[  4]^d[  5]^d[  7]^d[  8]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 19]^d[ 20]
                         ^d[ 24]^d[ 26]^d[ 31]^d[ 32]^d[ 34]^d[ 35]^d[ 37]^d[ 40]^d[ 42]^d[ 44]^d[ 46]^d[ 48]
                         ^d[ 51]^d[ 53]^d[ 55]^d[ 59]^d[ 61]^d[ 62]^d[ 97]^d[ 98]^d[ 99];
          chkbits[114]= 0^d[  0]^d[  1]^d[  2]^d[  3]^d[  5]^d[  6]^d[ 12]^d[ 18]^d[ 20]^d[ 23]^d[ 24]^d[ 25]
                         ^d[ 26]^d[ 30]^d[ 32]^d[ 33]^d[ 35]^d[ 36]^d[ 37]^d[ 39]^d[ 40]^d[ 41]^d[ 42]^d[ 43]
                         ^d[ 44]^d[ 45]^d[ 46]^d[ 47]^d[ 48]^d[ 50]^d[ 51]^d[ 52]^d[ 53]^d[ 54]^d[ 55]^d[ 58]
                         ^d[ 59]^d[ 60]^d[ 62]^d[ 63]^d[ 96]^d[ 99];
          chkbits[115]= 0^d[  1]^d[  7]^d[  8]^d[  9]^d[ 10]^d[ 12]^d[ 17]^d[ 20]^d[ 22]^d[ 23]^d[ 25]^d[ 26]
                         ^d[ 29]^d[ 36]^d[ 37]^d[ 38]^d[ 39]^d[ 41]^d[ 43]^d[ 45]^d[ 47]^d[ 48]^d[ 49]^d[ 50]
                         ^d[ 52]^d[ 54]^d[ 55]^d[ 57]^d[ 58]^d[ 63]^d[ 97]^d[ 99]^d[101];
          chkbits[116]= 0^d[  0]^d[  6]^d[  7]^d[  8]^d[  9]^d[ 11]^d[ 16]^d[ 19]^d[ 21]^d[ 22]^d[ 24]^d[ 25]
                         ^d[ 28]^d[ 35]^d[ 36]^d[ 37]^d[ 38]^d[ 40]^d[ 42]^d[ 44]^d[ 46]^d[ 47]^d[ 48]^d[ 49]
                         ^d[ 51]^d[ 53]^d[ 54]^d[ 56]^d[ 57]^d[ 62]^d[ 96]^d[ 98]^d[100];
          chkbits[117]= 0^d[  0]^d[  2]^d[  4]^d[  6]^d[  9]^d[ 11]^d[ 12]^d[ 15]^d[ 18]^d[ 19]^d[ 21]^d[ 23]
                         ^d[ 26]^d[ 27]^d[ 31]^d[ 32]^d[ 36]^d[ 39]^d[ 40]^d[ 41]^d[ 42]^d[ 43]^d[ 44]^d[ 45]
                         ^d[ 47]^d[ 50]^d[ 51]^d[ 52]^d[ 56]^d[ 59]^d[ 62]^d[ 98];
          chkbits[118]= 0^d[  0]^d[  1]^d[  2]^d[  3]^d[  4]^d[  7]^d[  9]^d[ 12]^d[ 14]^d[ 17]^d[ 18]^d[ 19]
                         ^d[ 22]^d[ 24]^d[ 25]^d[ 30]^d[ 32]^d[ 34]^d[ 37]^d[ 38]^d[ 39]^d[ 41]^d[ 43]^d[ 48]
                         ^d[ 49]^d[ 50]^d[ 53]^d[ 58]^d[ 59]^d[ 62]^d[ 98]^d[ 99];
          chkbits[119]= 0^d[  1]^d[  3]^d[  4]^d[  5]^d[  6]^d[  7]^d[  9]^d[ 10]^d[ 12]^d[ 13]^d[ 16]^d[ 17]
                         ^d[ 18]^d[ 19]^d[ 20]^d[ 21]^d[ 23]^d[ 26]^d[ 29]^d[ 32]^d[ 33]^d[ 34]^d[ 35]^d[ 36]
                         ^d[ 38]^d[ 44]^d[ 46]^d[ 47]^d[ 49]^d[ 51]^d[ 52]^d[ 53]^d[ 55]^d[ 57]^d[ 58]^d[ 59]
                         ^d[ 62]^d[ 99]^d[101];
          chkbits[120]= 0^d[  0]^d[  2]^d[  3]^d[  4]^d[  5]^d[  6]^d[  8]^d[  9]^d[ 11]^d[ 12]^d[ 15]^d[ 16]
                         ^d[ 17]^d[ 18]^d[ 19]^d[ 20]^d[ 22]^d[ 25]^d[ 28]^d[ 31]^d[ 32]^d[ 33]^d[ 34]^d[ 35]
                         ^d[ 37]^d[ 43]^d[ 45]^d[ 46]^d[ 48]^d[ 50]^d[ 51]^d[ 52]^d[ 54]^d[ 56]^d[ 57]^d[ 58]
                         ^d[ 61]^d[ 98]^d[100];
          chkbits[121]= 1^d[  0]^d[  1]^d[  3]^d[  9]^d[ 12]^d[ 14]^d[ 15]^d[ 16]^d[ 17]^d[ 18]^d[ 20]^d[ 21]
                         ^d[ 26]^d[ 27]^d[ 30]^d[ 33]^d[ 35]^d[ 36]^d[ 37]^d[ 40]^d[ 45]^d[ 46]^d[ 47]^d[ 48]
                         ^d[ 49]^d[ 50]^d[ 56]^d[ 57]^d[ 59]^d[ 60]^d[ 61]^d[ 62]^d[ 63]^d[ 98]^d[101];
          chkbits[122]= 1^d[  4]^d[  5]^d[  7]^d[  9]^d[ 10]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 16]^d[ 17]^d[ 24]
                         ^d[ 25]^d[ 29]^d[ 31]^d[ 36]^d[ 37]^d[ 39]^d[ 40]^d[ 42]^d[ 45]^d[ 47]^d[ 49]^d[ 51]
                         ^d[ 53]^d[ 56]^d[ 58]^d[ 60]^d[ 98]^d[ 99]^d[100];
          chkbits[123]= 1^d[  3]^d[  4]^d[  6]^d[  8]^d[  9]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 16]^d[ 23]
                         ^d[ 24]^d[ 28]^d[ 30]^d[ 35]^d[ 36]^d[ 38]^d[ 39]^d[ 41]^d[ 44]^d[ 46]^d[ 48]^d[ 50]
                         ^d[ 52]^d[ 55]^d[ 57]^d[ 59]^d[ 63]^d[ 97]^d[ 98]^d[ 99]^d[101];
          chkbits[124]= 1^d[  2]^d[  3]^d[  5]^d[  7]^d[  8]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 22]
                         ^d[ 23]^d[ 27]^d[ 29]^d[ 34]^d[ 35]^d[ 37]^d[ 38]^d[ 40]^d[ 43]^d[ 45]^d[ 47]^d[ 49]
                         ^d[ 51]^d[ 54]^d[ 56]^d[ 58]^d[ 62]^d[ 96]^d[ 97]^d[ 98]^d[100]^d[101];
          chkbits[125]= 1^d[  1]^d[  2]^d[  4]^d[  6]^d[  7]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 21]
                         ^d[ 22]^d[ 26]^d[ 28]^d[ 33]^d[ 34]^d[ 36]^d[ 37]^d[ 39]^d[ 42]^d[ 44]^d[ 46]^d[ 48]
                         ^d[ 50]^d[ 53]^d[ 55]^d[ 57]^d[ 61]^d[ 63]^d[ 96]^d[ 97]^d[ 99]^d[100]^d[101];
          chkbits[126]= 1^d[  0]^d[  1]^d[  3]^d[  5]^d[  6]^d[  8]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 20]
                         ^d[ 21]^d[ 25]^d[ 27]^d[ 32]^d[ 33]^d[ 35]^d[ 36]^d[ 38]^d[ 41]^d[ 43]^d[ 45]^d[ 47]
                         ^d[ 49]^d[ 52]^d[ 54]^d[ 56]^d[ 60]^d[ 62]^d[ 63]^d[ 96]^d[ 98]^d[ 99]^d[100];
        } // end C021 or C021_GS60 & C014 without LBE & MAKE bits
        else if ((Technology == 3) || ((ChkSumInc == 1) && ((Technology >= 6) && (Technology <= 8)))) {
          // C021_LBEBITS or C021_GS60 & C014 with LBE bits only
          chkbits[113]= 0^d[  0]^d[  2]^d[  4]^d[  5]^d[  7]^d[  8]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 19]^d[ 20]
                         ^d[ 24]^d[ 26]^d[ 31]^d[ 32]^d[ 34]^d[ 35]^d[ 37]^d[ 40]^d[ 42]^d[ 44]^d[ 46]^d[ 48]
                         ^d[ 51]^d[ 53]^d[ 55]^d[ 59]^d[ 61]^d[ 62]^d[ 64]^d[ 66]^d[ 67]^d[ 68]^d[ 69]^d[ 73]
                         ^d[ 75]^d[ 78]^d[ 79]^d[ 82]^d[ 83]^d[ 84]^d[ 85]^d[ 90]^d[ 93]^d[ 94]^d[ 95]^d[ 97]
                         ^d[ 98]^d[ 99];
          chkbits[114]= 0^d[  0]^d[  1]^d[  2]^d[  3]^d[  5]^d[  6]^d[ 12]^d[ 18]^d[ 20]^d[ 23]^d[ 24]^d[ 25]
                         ^d[ 26]^d[ 30]^d[ 32]^d[ 33]^d[ 35]^d[ 36]^d[ 37]^d[ 39]^d[ 40]^d[ 41]^d[ 42]^d[ 43]
                         ^d[ 44]^d[ 45]^d[ 46]^d[ 47]^d[ 48]^d[ 50]^d[ 51]^d[ 52]^d[ 53]^d[ 54]^d[ 55]^d[ 58]
                         ^d[ 59]^d[ 60]^d[ 62]^d[ 63]^d[ 64]^d[ 65]^d[ 69]^d[ 72]^d[ 73]^d[ 74]^d[ 75]^d[ 77]
                         ^d[ 79]^d[ 81]^d[ 85]^d[ 89]^d[ 90]^d[ 92]^d[ 95]^d[ 96]^d[ 99];
          chkbits[115]= 0^d[  1]^d[  7]^d[  8]^d[  9]^d[ 10]^d[ 12]^d[ 17]^d[ 20]^d[ 22]^d[ 23]^d[ 25]^d[ 26]
                         ^d[ 29]^d[ 36]^d[ 37]^d[ 38]^d[ 39]^d[ 41]^d[ 43]^d[ 45]^d[ 47]^d[ 48]^d[ 49]^d[ 50]
                         ^d[ 52]^d[ 54]^d[ 55]^d[ 57]^d[ 58]^d[ 63]^d[ 66]^d[ 67]^d[ 69]^d[ 71]^d[ 72]^d[ 74]
                         ^d[ 75]^d[ 76]^d[ 79]^d[ 80]^d[ 82]^d[ 83]^d[ 85]^d[ 88]^d[ 89]^d[ 90]^d[ 91]^d[ 93]
                         ^d[ 97]^d[ 99]^d[101];
          chkbits[116]= 0^d[  0]^d[  6]^d[  7]^d[  8]^d[  9]^d[ 11]^d[ 16]^d[ 19]^d[ 21]^d[ 22]^d[ 24]^d[ 25]
                         ^d[ 28]^d[ 35]^d[ 36]^d[ 37]^d[ 38]^d[ 40]^d[ 42]^d[ 44]^d[ 46]^d[ 47]^d[ 48]^d[ 49]
                         ^d[ 51]^d[ 53]^d[ 54]^d[ 56]^d[ 57]^d[ 62]^d[ 65]^d[ 66]^d[ 68]^d[ 70]^d[ 71]^d[ 73]
                         ^d[ 74]^d[ 75]^d[ 78]^d[ 79]^d[ 81]^d[ 82]^d[ 84]^d[ 87]^d[ 88]^d[ 89]^d[ 90]^d[ 92]
                         ^d[ 96]^d[ 98]^d[100];
          chkbits[117]= 0^d[  0]^d[  2]^d[  4]^d[  6]^d[  9]^d[ 11]^d[ 12]^d[ 15]^d[ 18]^d[ 19]^d[ 21]^d[ 23]
                         ^d[ 26]^d[ 27]^d[ 31]^d[ 32]^d[ 36]^d[ 39]^d[ 40]^d[ 41]^d[ 42]^d[ 43]^d[ 44]^d[ 45]
                         ^d[ 47]^d[ 50]^d[ 51]^d[ 52]^d[ 56]^d[ 59]^d[ 62]^d[ 65]^d[ 66]^d[ 68]^d[ 70]^d[ 72]
                         ^d[ 74]^d[ 75]^d[ 77]^d[ 79]^d[ 80]^d[ 81]^d[ 82]^d[ 84]^d[ 85]^d[ 86]^d[ 87]^d[ 88]
                         ^d[ 89]^d[ 90]^d[ 91]^d[ 93]^d[ 94]^d[ 98];
          chkbits[118]= 0^d[  0]^d[  1]^d[  2]^d[  3]^d[  4]^d[  7]^d[  9]^d[ 12]^d[ 14]^d[ 17]^d[ 18]^d[ 19]
                         ^d[ 22]^d[ 24]^d[ 25]^d[ 30]^d[ 32]^d[ 34]^d[ 37]^d[ 38]^d[ 39]^d[ 41]^d[ 43]^d[ 48]
                         ^d[ 49]^d[ 50]^d[ 53]^d[ 58]^d[ 59]^d[ 62]^d[ 65]^d[ 66]^d[ 68]^d[ 71]^d[ 74]^d[ 75]
                         ^d[ 76]^d[ 80]^d[ 81]^d[ 82]^d[ 86]^d[ 87]^d[ 88]^d[ 89]^d[ 92]^d[ 94]^d[ 95]^d[ 98]
                         ^d[ 99];
          chkbits[119]= 0^d[  1]^d[  3]^d[  4]^d[  5]^d[  6]^d[  7]^d[  9]^d[ 10]^d[ 12]^d[ 13]^d[ 16]^d[ 17]
                         ^d[ 18]^d[ 19]^d[ 20]^d[ 21]^d[ 23]^d[ 26]^d[ 29]^d[ 32]^d[ 33]^d[ 34]^d[ 35]^d[ 36]
                         ^d[ 38]^d[ 44]^d[ 46]^d[ 47]^d[ 49]^d[ 51]^d[ 52]^d[ 53]^d[ 55]^d[ 57]^d[ 58]^d[ 59]
                         ^d[ 62]^d[ 65]^d[ 66]^d[ 68]^d[ 69]^d[ 70]^d[ 74]^d[ 78]^d[ 80]^d[ 81]^d[ 82]^d[ 83]
                         ^d[ 84]^d[ 86]^d[ 87]^d[ 88]^d[ 90]^d[ 91]^d[ 95]^d[ 99]^d[101];
          chkbits[120]= 0^d[  0]^d[  2]^d[  3]^d[  4]^d[  5]^d[  6]^d[  8]^d[  9]^d[ 11]^d[ 12]^d[ 15]^d[ 16]
                         ^d[ 17]^d[ 18]^d[ 19]^d[ 20]^d[ 22]^d[ 25]^d[ 28]^d[ 31]^d[ 32]^d[ 33]^d[ 34]^d[ 35]
                         ^d[ 37]^d[ 43]^d[ 45]^d[ 46]^d[ 48]^d[ 50]^d[ 51]^d[ 52]^d[ 54]^d[ 56]^d[ 57]^d[ 58]
                         ^d[ 61]^d[ 64]^d[ 65]^d[ 67]^d[ 68]^d[ 69]^d[ 73]^d[ 77]^d[ 79]^d[ 80]^d[ 81]^d[ 82]
                         ^d[ 83]^d[ 85]^d[ 86]^d[ 87]^d[ 89]^d[ 90]^d[ 94]^d[ 98]^d[100];
          chkbits[121]= 1^d[  0]^d[  1]^d[  3]^d[  9]^d[ 12]^d[ 14]^d[ 15]^d[ 16]^d[ 17]^d[ 18]^d[ 20]^d[ 21]
                         ^d[ 26]^d[ 27]^d[ 30]^d[ 33]^d[ 35]^d[ 36]^d[ 37]^d[ 40]^d[ 45]^d[ 46]^d[ 47]^d[ 48]
                         ^d[ 49]^d[ 50]^d[ 56]^d[ 57]^d[ 59]^d[ 60]^d[ 61]^d[ 62]^d[ 63]^d[ 69]^d[ 72]^d[ 73]
                         ^d[ 75]^d[ 76]^d[ 80]^d[ 81]^d[ 83]^d[ 86]^d[ 88]^d[ 89]^d[ 90]^d[ 94]^d[ 95]^d[ 98]
                         ^d[101];
          chkbits[122]= 1^d[  4]^d[  5]^d[  7]^d[  9]^d[ 10]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 16]^d[ 17]^d[ 24]
                         ^d[ 25]^d[ 29]^d[ 31]^d[ 36]^d[ 37]^d[ 39]^d[ 40]^d[ 42]^d[ 45]^d[ 47]^d[ 49]^d[ 51]
                         ^d[ 53]^d[ 56]^d[ 58]^d[ 60]^d[ 64]^d[ 66]^d[ 67]^d[ 69]^d[ 71]^d[ 72]^d[ 73]^d[ 74]
                         ^d[ 78]^d[ 80]^d[ 83]^d[ 84]^d[ 87]^d[ 88]^d[ 89]^d[ 90]^d[ 95]^d[ 98]^d[ 99]^d[100];
          chkbits[123]= 1^d[  3]^d[  4]^d[  6]^d[  8]^d[  9]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 16]^d[ 23]
                         ^d[ 24]^d[ 28]^d[ 30]^d[ 35]^d[ 36]^d[ 38]^d[ 39]^d[ 41]^d[ 44]^d[ 46]^d[ 48]^d[ 50]
                         ^d[ 52]^d[ 55]^d[ 57]^d[ 59]^d[ 63]^d[ 65]^d[ 66]^d[ 68]^d[ 70]^d[ 71]^d[ 72]^d[ 73]
                         ^d[ 77]^d[ 79]^d[ 82]^d[ 83]^d[ 86]^d[ 87]^d[ 88]^d[ 89]^d[ 94]^d[ 97]^d[ 98]^d[ 99]
                         ^d[101];
          chkbits[124]= 1^d[  2]^d[  3]^d[  5]^d[  7]^d[  8]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 22]
                         ^d[ 23]^d[ 27]^d[ 29]^d[ 34]^d[ 35]^d[ 37]^d[ 38]^d[ 40]^d[ 43]^d[ 45]^d[ 47]^d[ 49]
                         ^d[ 51]^d[ 54]^d[ 56]^d[ 58]^d[ 62]^d[ 64]^d[ 65]^d[ 67]^d[ 69]^d[ 70]^d[ 71]^d[ 72]
                         ^d[ 76]^d[ 78]^d[ 81]^d[ 82]^d[ 85]^d[ 86]^d[ 87]^d[ 88]^d[ 93]^d[ 96]^d[ 97]^d[ 98]
                         ^d[100]^d[101];
          chkbits[125]= 1^d[  1]^d[  2]^d[  4]^d[  6]^d[  7]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 21]
                         ^d[ 22]^d[ 26]^d[ 28]^d[ 33]^d[ 34]^d[ 36]^d[ 37]^d[ 39]^d[ 42]^d[ 44]^d[ 46]^d[ 48]
                         ^d[ 50]^d[ 53]^d[ 55]^d[ 57]^d[ 61]^d[ 63]^d[ 64]^d[ 66]^d[ 68]^d[ 69]^d[ 70]^d[ 71]
                         ^d[ 75]^d[ 77]^d[ 80]^d[ 81]^d[ 84]^d[ 85]^d[ 86]^d[ 87]^d[ 92]^d[ 95]^d[ 96]^d[ 97]
                         ^d[ 99]^d[100]^d[101];
          chkbits[126]= 1^d[  0]^d[  1]^d[  3]^d[  5]^d[  6]^d[  8]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 20]
                         ^d[ 21]^d[ 25]^d[ 27]^d[ 32]^d[ 33]^d[ 35]^d[ 36]^d[ 38]^d[ 41]^d[ 43]^d[ 45]^d[ 47]
                         ^d[ 49]^d[ 52]^d[ 54]^d[ 56]^d[ 60]^d[ 62]^d[ 63]^d[ 65]^d[ 67]^d[ 68]^d[ 69]^d[ 70]
                         ^d[ 74]^d[ 76]^d[ 79]^d[ 80]^d[ 83]^d[ 84]^d[ 85]^d[ 86]^d[ 91]^d[ 94]^d[ 95]^d[ 96]
                         ^d[ 98]^d[ 99]^d[100];
        } // end C021_LBEBITS or C021_GS60 & C014 with LBE bits only
        else if ((Technology == 4) || ((ChkSumInc == 2) && ((Technology >= 6) && (Technology <= 8)))) {
          // C021_MAKEBITS or C021_GS60 & C014 with MAKE bits only
          chkbits[113]= 0^d[  0]^d[  2]^d[  4]^d[  5]^d[  7]^d[  8]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 19]^d[ 20]
                         ^d[ 24]^d[ 26]^d[ 31]^d[ 32]^d[ 34]^d[ 35]^d[ 37]^d[ 40]^d[ 42]^d[ 44]^d[ 46]^d[ 48]
                         ^d[ 51]^d[ 53]^d[ 55]^d[ 59]^d[ 61]^d[ 62]^d[ 97]^d[ 98]^d[ 99]^d[103]^d[104]^d[106]
                         ^d[107]^d[112];
          chkbits[114]= 0^d[  0]^d[  1]^d[  2]^d[  3]^d[  5]^d[  6]^d[ 12]^d[ 18]^d[ 20]^d[ 23]^d[ 24]^d[ 25]
                         ^d[ 26]^d[ 30]^d[ 32]^d[ 33]^d[ 35]^d[ 36]^d[ 37]^d[ 39]^d[ 40]^d[ 41]^d[ 42]^d[ 43]
                         ^d[ 44]^d[ 45]^d[ 46]^d[ 47]^d[ 48]^d[ 50]^d[ 51]^d[ 52]^d[ 53]^d[ 54]^d[ 55]^d[ 58]
                         ^d[ 59]^d[ 60]^d[ 62]^d[ 63]^d[ 96]^d[ 99]^d[102]^d[104]^d[105]^d[107]^d[111]^d[112];
          chkbits[115]= 0^d[  1]^d[  7]^d[  8]^d[  9]^d[ 10]^d[ 12]^d[ 17]^d[ 20]^d[ 22]^d[ 23]^d[ 25]^d[ 26]
                         ^d[ 29]^d[ 36]^d[ 37]^d[ 38]^d[ 39]^d[ 41]^d[ 43]^d[ 45]^d[ 47]^d[ 48]^d[ 49]^d[ 50]
                         ^d[ 52]^d[ 54]^d[ 55]^d[ 57]^d[ 58]^d[ 63]^d[ 97]^d[ 99]^d[101]^d[107]^d[110]^d[111]
                         ^d[112];
          chkbits[116]= 0^d[  0]^d[  6]^d[  7]^d[  8]^d[  9]^d[ 11]^d[ 16]^d[ 19]^d[ 21]^d[ 22]^d[ 24]^d[ 25]
                         ^d[ 28]^d[ 35]^d[ 36]^d[ 37]^d[ 38]^d[ 40]^d[ 42]^d[ 44]^d[ 46]^d[ 47]^d[ 48]^d[ 49]
                         ^d[ 51]^d[ 53]^d[ 54]^d[ 56]^d[ 57]^d[ 62]^d[ 96]^d[ 98]^d[100]^d[106]^d[109]^d[110]
                         ^d[111];
          chkbits[117]= 0^d[  0]^d[  2]^d[  4]^d[  6]^d[  9]^d[ 11]^d[ 12]^d[ 15]^d[ 18]^d[ 19]^d[ 21]^d[ 23]
                         ^d[ 26]^d[ 27]^d[ 31]^d[ 32]^d[ 36]^d[ 39]^d[ 40]^d[ 41]^d[ 42]^d[ 43]^d[ 44]^d[ 45]
                         ^d[ 47]^d[ 50]^d[ 51]^d[ 52]^d[ 56]^d[ 59]^d[ 62]^d[ 98]^d[103]^d[104]^d[105]^d[106]
                         ^d[107]^d[108]^d[109]^d[110]^d[112];
          chkbits[118]= 0^d[  0]^d[  1]^d[  2]^d[  3]^d[  4]^d[  7]^d[  9]^d[ 12]^d[ 14]^d[ 17]^d[ 18]^d[ 19]
                         ^d[ 22]^d[ 24]^d[ 25]^d[ 30]^d[ 32]^d[ 34]^d[ 37]^d[ 38]^d[ 39]^d[ 41]^d[ 43]^d[ 48]
                         ^d[ 49]^d[ 50]^d[ 53]^d[ 58]^d[ 59]^d[ 62]^d[ 98]^d[ 99]^d[102]^d[105]^d[108]^d[109]
                         ^d[111]^d[112];
          chkbits[119]= 0^d[  1]^d[  3]^d[  4]^d[  5]^d[  6]^d[  7]^d[  9]^d[ 10]^d[ 12]^d[ 13]^d[ 16]^d[ 17]
                         ^d[ 18]^d[ 19]^d[ 20]^d[ 21]^d[ 23]^d[ 26]^d[ 29]^d[ 32]^d[ 33]^d[ 34]^d[ 35]^d[ 36]
                         ^d[ 38]^d[ 44]^d[ 46]^d[ 47]^d[ 49]^d[ 51]^d[ 52]^d[ 53]^d[ 55]^d[ 57]^d[ 58]^d[ 59]
                         ^d[ 62]^d[ 99]^d[101]^d[103]^d[106]^d[108]^d[110]^d[111]^d[112];
          chkbits[120]= 0^d[  0]^d[  2]^d[  3]^d[  4]^d[  5]^d[  6]^d[  8]^d[  9]^d[ 11]^d[ 12]^d[ 15]^d[ 16]
                         ^d[ 17]^d[ 18]^d[ 19]^d[ 20]^d[ 22]^d[ 25]^d[ 28]^d[ 31]^d[ 32]^d[ 33]^d[ 34]^d[ 35]
                         ^d[ 37]^d[ 43]^d[ 45]^d[ 46]^d[ 48]^d[ 50]^d[ 51]^d[ 52]^d[ 54]^d[ 56]^d[ 57]^d[ 58]
                         ^d[ 61]^d[ 98]^d[100]^d[102]^d[105]^d[107]^d[109]^d[110]^d[111];
          chkbits[121]= 1^d[  0]^d[  1]^d[  3]^d[  9]^d[ 12]^d[ 14]^d[ 15]^d[ 16]^d[ 17]^d[ 18]^d[ 20]^d[ 21]
                         ^d[ 26]^d[ 27]^d[ 30]^d[ 33]^d[ 35]^d[ 36]^d[ 37]^d[ 40]^d[ 45]^d[ 46]^d[ 47]^d[ 48]
                         ^d[ 49]^d[ 50]^d[ 56]^d[ 57]^d[ 59]^d[ 60]^d[ 61]^d[ 62]^d[ 63]^d[ 98]^d[101]^d[103]
                         ^d[107]^d[108]^d[109]^d[110]^d[112];
          chkbits[122]= 1^d[  4]^d[  5]^d[  7]^d[  9]^d[ 10]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 16]^d[ 17]^d[ 24]
                         ^d[ 25]^d[ 29]^d[ 31]^d[ 36]^d[ 37]^d[ 39]^d[ 40]^d[ 42]^d[ 45]^d[ 47]^d[ 49]^d[ 51]
                         ^d[ 53]^d[ 56]^d[ 58]^d[ 60]^d[ 98]^d[ 99]^d[100]^d[102]^d[103]^d[104]^d[108]^d[109]
                         ^d[111]^d[112];
          chkbits[123]= 1^d[  3]^d[  4]^d[  6]^d[  8]^d[  9]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 16]^d[ 23]
                         ^d[ 24]^d[ 28]^d[ 30]^d[ 35]^d[ 36]^d[ 38]^d[ 39]^d[ 41]^d[ 44]^d[ 46]^d[ 48]^d[ 50]
                         ^d[ 52]^d[ 55]^d[ 57]^d[ 59]^d[ 63]^d[ 97]^d[ 98]^d[ 99]^d[101]^d[102]^d[103]^d[107]
                         ^d[108]^d[110]^d[111];
          chkbits[124]= 1^d[  2]^d[  3]^d[  5]^d[  7]^d[  8]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 22]
                         ^d[ 23]^d[ 27]^d[ 29]^d[ 34]^d[ 35]^d[ 37]^d[ 38]^d[ 40]^d[ 43]^d[ 45]^d[ 47]^d[ 49]
                         ^d[ 51]^d[ 54]^d[ 56]^d[ 58]^d[ 62]^d[ 96]^d[ 97]^d[ 98]^d[100]^d[101]^d[102]^d[106]
                         ^d[107]^d[109]^d[110];
          chkbits[125]= 1^d[  1]^d[  2]^d[  4]^d[  6]^d[  7]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 21]
                         ^d[ 22]^d[ 26]^d[ 28]^d[ 33]^d[ 34]^d[ 36]^d[ 37]^d[ 39]^d[ 42]^d[ 44]^d[ 46]^d[ 48]
                         ^d[ 50]^d[ 53]^d[ 55]^d[ 57]^d[ 61]^d[ 63]^d[ 96]^d[ 97]^d[ 99]^d[100]^d[101]^d[105]
                         ^d[106]^d[108]^d[109];
          chkbits[126]= 1^d[  0]^d[  1]^d[  3]^d[  5]^d[  6]^d[  8]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 20]
                         ^d[ 21]^d[ 25]^d[ 27]^d[ 32]^d[ 33]^d[ 35]^d[ 36]^d[ 38]^d[ 41]^d[ 43]^d[ 45]^d[ 47]
                         ^d[ 49]^d[ 52]^d[ 54]^d[ 56]^d[ 60]^d[ 62]^d[ 63]^d[ 96]^d[ 98]^d[ 99]^d[100]^d[104]
                         ^d[105]^d[107]^d[108];
        } // end C021_MAKEBITS or C021_GS60 & C014 with MAKE bits only
        else { // C027_R1p21, C027_R1p33 & C021 ALLBITS Tech
          chkbits[113]= 0^d[  0]^d[  2]^d[  4]^d[  5]^d[  7]^d[  8]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 19]^d[ 20]
                         ^d[ 24]^d[ 26]^d[ 31]^d[ 32]^d[ 34]^d[ 35]^d[ 37]^d[ 40]^d[ 42]^d[ 44]^d[ 46]^d[ 48]
                         ^d[ 51]^d[ 53]^d[ 55]^d[ 59]^d[ 61]^d[ 62]^d[ 64]^d[ 66]^d[ 67]^d[ 68]^d[ 69]^d[ 73]
                         ^d[ 75]^d[ 78]^d[ 79]^d[ 82]^d[ 83]^d[ 84]^d[ 85]^d[ 90]^d[ 93]^d[ 94]^d[ 95]^d[ 97]
                         ^d[ 98]^d[ 99]^d[103]^d[104]^d[106]^d[107]^d[112];
          chkbits[114]= 0^d[  0]^d[  1]^d[  2]^d[  3]^d[  5]^d[  6]^d[ 12]^d[ 18]^d[ 20]^d[ 23]^d[ 24]^d[ 25]
                         ^d[ 26]^d[ 30]^d[ 32]^d[ 33]^d[ 35]^d[ 36]^d[ 37]^d[ 39]^d[ 40]^d[ 41]^d[ 42]^d[ 43]
                         ^d[ 44]^d[ 45]^d[ 46]^d[ 47]^d[ 48]^d[ 50]^d[ 51]^d[ 52]^d[ 53]^d[ 54]^d[ 55]^d[ 58]
                         ^d[ 59]^d[ 60]^d[ 62]^d[ 63]^d[ 64]^d[ 65]^d[ 69]^d[ 72]^d[ 73]^d[ 74]^d[ 75]^d[ 77]
                         ^d[ 79]^d[ 81]^d[ 85]^d[ 89]^d[ 90]^d[ 92]^d[ 95]^d[ 96]^d[ 99]^d[102]^d[104]^d[105]
                         ^d[107]^d[111]^d[112];
          chkbits[115]= 0^d[  1]^d[  7]^d[  8]^d[  9]^d[ 10]^d[ 12]^d[ 17]^d[ 20]^d[ 22]^d[ 23]^d[ 25]^d[ 26]
                         ^d[ 29]^d[ 36]^d[ 37]^d[ 38]^d[ 39]^d[ 41]^d[ 43]^d[ 45]^d[ 47]^d[ 48]^d[ 49]^d[ 50]
                         ^d[ 52]^d[ 54]^d[ 55]^d[ 57]^d[ 58]^d[ 63]^d[ 66]^d[ 67]^d[ 69]^d[ 71]^d[ 72]^d[ 74]
                         ^d[ 75]^d[ 76]^d[ 79]^d[ 80]^d[ 82]^d[ 83]^d[ 85]^d[ 88]^d[ 89]^d[ 90]^d[ 91]^d[ 93]
                         ^d[ 97]^d[ 99]^d[101]^d[107]^d[110]^d[111]^d[112];
          chkbits[116]= 0^d[  0]^d[  6]^d[  7]^d[  8]^d[  9]^d[ 11]^d[ 16]^d[ 19]^d[ 21]^d[ 22]^d[ 24]^d[ 25]
                         ^d[ 28]^d[ 35]^d[ 36]^d[ 37]^d[ 38]^d[ 40]^d[ 42]^d[ 44]^d[ 46]^d[ 47]^d[ 48]^d[ 49]
                         ^d[ 51]^d[ 53]^d[ 54]^d[ 56]^d[ 57]^d[ 62]^d[ 65]^d[ 66]^d[ 68]^d[ 70]^d[ 71]^d[ 73]
                         ^d[ 74]^d[ 75]^d[ 78]^d[ 79]^d[ 81]^d[ 82]^d[ 84]^d[ 87]^d[ 88]^d[ 89]^d[ 90]^d[ 92]
                         ^d[ 96]^d[ 98]^d[100]^d[106]^d[109]^d[110]^d[111];
          chkbits[117]= 0^d[  0]^d[  2]^d[  4]^d[  6]^d[  9]^d[ 11]^d[ 12]^d[ 15]^d[ 18]^d[ 19]^d[ 21]^d[ 23]
                         ^d[ 26]^d[ 27]^d[ 31]^d[ 32]^d[ 36]^d[ 39]^d[ 40]^d[ 41]^d[ 42]^d[ 43]^d[ 44]^d[ 45]
                         ^d[ 47]^d[ 50]^d[ 51]^d[ 52]^d[ 56]^d[ 59]^d[ 62]^d[ 65]^d[ 66]^d[ 68]^d[ 70]^d[ 72]
                         ^d[ 74]^d[ 75]^d[ 77]^d[ 79]^d[ 80]^d[ 81]^d[ 82]^d[ 84]^d[ 85]^d[ 86]^d[ 87]^d[ 88]
                         ^d[ 89]^d[ 90]^d[ 91]^d[ 93]^d[ 94]^d[ 98]^d[103]^d[104]^d[105]^d[106]^d[107]^d[108]
                         ^d[109]^d[110]^d[112];
          chkbits[118]= 0^d[  0]^d[  1]^d[  2]^d[  3]^d[  4]^d[  7]^d[  9]^d[ 12]^d[ 14]^d[ 17]^d[ 18]^d[ 19]
                         ^d[ 22]^d[ 24]^d[ 25]^d[ 30]^d[ 32]^d[ 34]^d[ 37]^d[ 38]^d[ 39]^d[ 41]^d[ 43]^d[ 48]
                         ^d[ 49]^d[ 50]^d[ 53]^d[ 58]^d[ 59]^d[ 62]^d[ 65]^d[ 66]^d[ 68]^d[ 71]^d[ 74]^d[ 75]
                         ^d[ 76]^d[ 80]^d[ 81]^d[ 82]^d[ 86]^d[ 87]^d[ 88]^d[ 89]^d[ 92]^d[ 94]^d[ 95]^d[ 98]
                         ^d[ 99]^d[102]^d[105]^d[108]^d[109]^d[111]^d[112];
          chkbits[119]= 0^d[  1]^d[  3]^d[  4]^d[  5]^d[  6]^d[  7]^d[  9]^d[ 10]^d[ 12]^d[ 13]^d[ 16]^d[ 17]
                         ^d[ 18]^d[ 19]^d[ 20]^d[ 21]^d[ 23]^d[ 26]^d[ 29]^d[ 32]^d[ 33]^d[ 34]^d[ 35]^d[ 36]
                         ^d[ 38]^d[ 44]^d[ 46]^d[ 47]^d[ 49]^d[ 51]^d[ 52]^d[ 53]^d[ 55]^d[ 57]^d[ 58]^d[ 59]
                         ^d[ 62]^d[ 65]^d[ 66]^d[ 68]^d[ 69]^d[ 70]^d[ 74]^d[ 78]^d[ 80]^d[ 81]^d[ 82]^d[ 83]
                         ^d[ 84]^d[ 86]^d[ 87]^d[ 88]^d[ 90]^d[ 91]^d[ 95]^d[ 99]^d[101]^d[103]^d[106]^d[108]
                         ^d[110]^d[111]^d[112];
          chkbits[120]= 0^d[  0]^d[  2]^d[  3]^d[  4]^d[  5]^d[  6]^d[  8]^d[  9]^d[ 11]^d[ 12]^d[ 15]^d[ 16]
                         ^d[ 17]^d[ 18]^d[ 19]^d[ 20]^d[ 22]^d[ 25]^d[ 28]^d[ 31]^d[ 32]^d[ 33]^d[ 34]^d[ 35]
                         ^d[ 37]^d[ 43]^d[ 45]^d[ 46]^d[ 48]^d[ 50]^d[ 51]^d[ 52]^d[ 54]^d[ 56]^d[ 57]^d[ 58]
                         ^d[ 61]^d[ 64]^d[ 65]^d[ 67]^d[ 68]^d[ 69]^d[ 73]^d[ 77]^d[ 79]^d[ 80]^d[ 81]^d[ 82]
                         ^d[ 83]^d[ 85]^d[ 86]^d[ 87]^d[ 89]^d[ 90]^d[ 94]^d[ 98]^d[100]^d[102]^d[105]^d[107]
                         ^d[109]^d[110]^d[111];
          chkbits[121]= 1^d[  0]^d[  1]^d[  3]^d[  9]^d[ 12]^d[ 14]^d[ 15]^d[ 16]^d[ 17]^d[ 18]^d[ 20]^d[ 21]
                         ^d[ 26]^d[ 27]^d[ 30]^d[ 33]^d[ 35]^d[ 36]^d[ 37]^d[ 40]^d[ 45]^d[ 46]^d[ 47]^d[ 48]
                         ^d[ 49]^d[ 50]^d[ 56]^d[ 57]^d[ 59]^d[ 60]^d[ 61]^d[ 62]^d[ 63]^d[ 69]^d[ 72]^d[ 73]
                         ^d[ 75]^d[ 76]^d[ 80]^d[ 81]^d[ 83]^d[ 86]^d[ 88]^d[ 89]^d[ 90]^d[ 94]^d[ 95]^d[ 98]
                         ^d[101]^d[103]^d[107]^d[108]^d[109]^d[110]^d[112];
          chkbits[122]= 1^d[  4]^d[  5]^d[  7]^d[  9]^d[ 10]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 16]^d[ 17]^d[ 24]
                         ^d[ 25]^d[ 29]^d[ 31]^d[ 36]^d[ 37]^d[ 39]^d[ 40]^d[ 42]^d[ 45]^d[ 47]^d[ 49]^d[ 51]
                         ^d[ 53]^d[ 56]^d[ 58]^d[ 60]^d[ 64]^d[ 66]^d[ 67]^d[ 69]^d[ 71]^d[ 72]^d[ 73]^d[ 74]
                         ^d[ 78]^d[ 80]^d[ 83]^d[ 84]^d[ 87]^d[ 88]^d[ 89]^d[ 90]^d[ 95]^d[ 98]^d[ 99]^d[100]
                         ^d[102]^d[103]^d[104]^d[108]^d[109]^d[111]^d[112];
          chkbits[123]= 1^d[  3]^d[  4]^d[  6]^d[  8]^d[  9]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 16]^d[ 23]
                         ^d[ 24]^d[ 28]^d[ 30]^d[ 35]^d[ 36]^d[ 38]^d[ 39]^d[ 41]^d[ 44]^d[ 46]^d[ 48]^d[ 50]
                         ^d[ 52]^d[ 55]^d[ 57]^d[ 59]^d[ 63]^d[ 65]^d[ 66]^d[ 68]^d[ 70]^d[ 71]^d[ 72]^d[ 73]
                         ^d[ 77]^d[ 79]^d[ 82]^d[ 83]^d[ 86]^d[ 87]^d[ 88]^d[ 89]^d[ 94]^d[ 97]^d[ 98]^d[ 99]
                         ^d[101]^d[102]^d[103]^d[107]^d[108]^d[110]^d[111];
          chkbits[124]= 1^d[  2]^d[  3]^d[  5]^d[  7]^d[  8]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 15]^d[ 22]
                         ^d[ 23]^d[ 27]^d[ 29]^d[ 34]^d[ 35]^d[ 37]^d[ 38]^d[ 40]^d[ 43]^d[ 45]^d[ 47]^d[ 49]
                         ^d[ 51]^d[ 54]^d[ 56]^d[ 58]^d[ 62]^d[ 64]^d[ 65]^d[ 67]^d[ 69]^d[ 70]^d[ 71]^d[ 72]
                         ^d[ 76]^d[ 78]^d[ 81]^d[ 82]^d[ 85]^d[ 86]^d[ 87]^d[ 88]^d[ 93]^d[ 96]^d[ 97]^d[ 98]
                         ^d[100]^d[101]^d[102]^d[106]^d[107]^d[109]^d[110];
          chkbits[125]= 1^d[  1]^d[  2]^d[  4]^d[  6]^d[  7]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 14]^d[ 21]
                         ^d[ 22]^d[ 26]^d[ 28]^d[ 33]^d[ 34]^d[ 36]^d[ 37]^d[ 39]^d[ 42]^d[ 44]^d[ 46]^d[ 48]
                         ^d[ 50]^d[ 53]^d[ 55]^d[ 57]^d[ 61]^d[ 63]^d[ 64]^d[ 66]^d[ 68]^d[ 69]^d[ 70]^d[ 71]
                         ^d[ 75]^d[ 77]^d[ 80]^d[ 81]^d[ 84]^d[ 85]^d[ 86]^d[ 87]^d[ 92]^d[ 95]^d[ 96]^d[ 97]
                         ^d[ 99]^d[100]^d[101]^d[105]^d[106]^d[108]^d[109];
          chkbits[126]= 1^d[  0]^d[  1]^d[  3]^d[  5]^d[  6]^d[  8]^d[  9]^d[ 10]^d[ 11]^d[ 12]^d[ 13]^d[ 20]
                         ^d[ 21]^d[ 25]^d[ 27]^d[ 32]^d[ 33]^d[ 35]^d[ 36]^d[ 38]^d[ 41]^d[ 43]^d[ 45]^d[ 47]
                         ^d[ 49]^d[ 52]^d[ 54]^d[ 56]^d[ 60]^d[ 62]^d[ 63]^d[ 65]^d[ 67]^d[ 68]^d[ 69]^d[ 70]
                         ^d[ 74]^d[ 76]^d[ 79]^d[ 80]^d[ 83]^d[ 84]^d[ 85]^d[ 86]^d[ 91]^d[ 94]^d[ 95]^d[ 96]
                         ^d[ 98]^d[ 99]^d[100]^d[104]^d[105]^d[107]^d[108];
        } // end C027_R1p21, C027_R1p33 & C021 ALLBITS Tech
        //*********************** Get Checksum string ***********************//
        int cksum_cntr;
        DEVCB[EVs_site] = "";

        for (cksum_cntr = CKSUMEnd; cksum_cntr >= CKSUMStart; cksum_cntr--) {
	   IO.Print(buff,"%d", (IntS)d[cksum_cntr]);	   
           DEVCB[EVs_site] += buff;
        }
        DEVCBTW[EVs_site] += DEVCB[EVs_site];

        //***********************   Get DEVSUCCESS   ***********************//
        StringS chksumbits("");

        for (cksum_cntr = CKSUMEnd; cksum_cntr >= CKSUMStart; cksum_cntr--) {
	   IO.Print(buff,"%d", (IntS)chkbits[cksum_cntr]);
           chksumbits += buff;
        }

        if ((strcmp(DEVCB[EVs_site], chksumbits)) != 0) {
           DEVSUCCESS[EVs_site] = "0";
           MF_result[EVs_site] = TM_FAIL;
        }
        else {
           DEVSUCCESS[EVs_site] = "1";
           MF_result[EVs_site] = TM_PASS;
        }
        
      } // end if !(PartialDieID)
    
      //*********************************************************
    
      // Print to Dataviewer
      if (Datalog) {

        printf("\n\n");
        printf("Site #%d DieID:\n", EVs_site);
        printf("--------------\n");
        printf("DieID X          : %d\n", (int)DEVX[EVs_site]);
        printf("DieID Y          : %d\n", (int)DEVY[EVs_site]);
        printf("DieID Wafer      : %d\n", (int)DEVWAF[EVs_site]);

        if (!(PartialDieID)) {
          printf("DieID Lot        : %s\n", (const char*)DEVLOT[EVs_site]);
          printf("DieID FabFE      : %s\n", (const char*)DEVFAB[EVs_site]);
          printf("DieID WaferID    : %s\n", (const char*)DEVWAFID[EVs_site]);
          if (Technology != 0) {
            printf("DieID FabBE      : %s\n", (const char*)DEVFABBE[EVs_site]);
            printf("DieID Reserved2  : %s\n", (const char*)DEVRESERVED2TW[EVs_site]);
            printf("DieID Reserved3  : %s\n", (const char*)DEVRESERVED3TW[EVs_site]);
          }
          if (Technology == 1)
            printf("DieID Reserved4  : %s\n", (const char*)DEVRESERVED4TW[EVs_site]);
          printf("DieID Reserved   : %s\n", (const char*)DEVRESERVEDTW[EVs_site]);
          if (Technology == 0)
            printf("DieID Test Code  : %s\n", (const char*)DEVTESTCODE[EVs_site]);
          printf("DieID MemRepair  : %s\n", (const char*)DEVMEMREPAIR[EVs_site]);
          printf("DieID Unused Bit : %s\n", (const char*)DEVMISC[EVs_site]);
          printf("DieID Design Rev.: %s\n", (const char*)DEVDESREV[EVs_site]);
          printf("DEVSUCCESS       : %s\n", (const char*)DEVSUCCESS[EVs_site]);
          printf("DieID CheckSum   : %s\n", (const char*)DEVCBTW[EVs_site]);
        } // end if (!(PartialDieID))

        printf("DieID Register   : %s\n", (const char*)DEVREGTW[EVs_site]);
        printf("                   (Misc bit, chksum,.................................................................................................,wafer, y, x) \n");
        printf("ReturnStartRow   : %d\n", (int)ReturnStartRow);

      } // end if (Datalog)

  } // end else (MF_result[EVs_site] == PASS)

 } // End of site loop
 Sites present_sites = EnabledSites;
 if (TWDatalog) {      
   site_iter = EnabledSites.Begin();
   for (site_iter.Begin(); !site_iter.End(); site_iter++) {
     EVs_site = site_iter.GetValue();
     RunTime.SetActiveSites(EVs_site);
     //Log Testware Data
     if (PartialDieID) {
         TWPDLDataLogVariable("ReturnStartRow", ReturnStartRow, TWMinimumData);
         TWPDLDataLogVariable("DEVX", DEVX, TWMinimumData);
         TWPDLDataLogVariable("DEVY", DEVY, TWMinimumData);
         TWPDLDataLogVariable("DEVWAF", DEVWAF, TWMinimumData);
         TWPDLDataLogText("DEVREG", DEVREGTW, TWMinimumData);	      	  
     } // if PartialDieID
     else { // if !(PartialDieID)     
       if (strncmp(DEVSUCCESS[EVs_site], "1", 1) == 0) {
     	 TWPDLDataLogVariable("ReturnStartRow", ReturnStartRow, TWMinimumData); //Warning: ReturnStartRow is not site specific
         TWPDLDataLogVariable("DEVX", DEVX, TWMinimumData);
         TWPDLDataLogVariable("DEVY", DEVY, TWMinimumData);
         TWPDLDataLogVariable("DEVWAF", DEVWAF, TWMinimumData);
	 TWPDLDataLogText("DEVLOT", DEVLOT, TWMinimumData);
         TWPDLDataLogText("DEVFAB", DEVFAB, TWMinimumData);
         TWPDLDataLogText("DEVWAFID", DEVWAFID, TWMinimumData);
	 TWPDLDataLogText("DEVDESREV", DEVDESREV, TWMinimumData);
         TWPDLDataLogText("DEVMEMREPAIR", DEVMEMREPAIR, TWMinimumData);
	 TWPDLDataLogText("DEVRESERVED", DEVRESERVEDTW, TWMinimumData);
	 TWPDLDataLogText("DEVCB", DEVCBTW, TWMinimumData);
	 TWPDLDataLogText("DEVMISC", DEVMISC, TWMinimumData);
	 TWPDLDataLogText("DEVREG", DEVREGTW, TWMinimumData);
	 TWPDLDataLogText("DEVSUCCESS", DEVSUCCESS, TWMinimumData);
     	 if (Technology == 0)
	     TWPDLDataLogText("DEVTESTCODE", DEVTESTCODE, TWMinimumData);
     	 if (Technology != 0) {
	     TWPDLDataLogText("DEVFABBE", DEVFABBE, TWMinimumData);
	     TWPDLDataLogText("DEVRESERVED2", DEVRESERVED2TW, TWMinimumData);
	     TWPDLDataLogText("DEVRESERVED3", DEVRESERVED3TW, TWMinimumData);
     	 }
     	 if (Technology == 1)
	     TWPDLDataLogText("DEVRESERVED4", DEVRESERVED4TW, TWMinimumData);     	     

       } // end if (DEVSUCCESS[EVs_site] == "1")
       else {  // if (DEVSUCCESS[EVs_site] == "0") 
         TWPDLDataLogText("DEVREG", DEVREGTW, TWMinimumData);
	 TWPDLDataLogText("DEVSUCCESS", DEVSUCCESS, TWMinimumData);
       } // end else (DEVSUCCESS[EVs_site] == "0")
     } // end else !(PartialDieID) 
   } // end EVs_site loop
   
 } // end if (TWDatalog)
 RunTime.SetActiveSites(present_sites);
 return (MF_result);

}


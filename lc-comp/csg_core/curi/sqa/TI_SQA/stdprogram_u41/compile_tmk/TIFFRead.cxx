/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIFFRead.cxx                
        VERSION NO.     : 1.29
        FILE CREATED    : 11/29/12 14:31:33
        PREVIOUS DELTA  : 05/25/10 04:29:18
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIFFRead.cxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/
  
/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIFFRead.cxx                     ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     12/03/04    First release of TIFFRead.           ***/
/***  hho   1.2     04/21/05    Reverse the order of WP & RP arguments**/ 
/***                            in the GetProtectBits function call. ***/ 
/***  hho   1.3&.4  09/21/05    Remove PSDelay variable & use PSDelay***/ 
/***                            value sets in TIFuseFarmSupport.     ***/ 
/***  hho   1.5     10/28/05    Change RowStart & RowStop in ParamChk***/ 
/***                            from 1 to 0.                         ***/ 
/***  hho   1.6     12/21/05    Use (RowAddr-RowStart) in CutRowImage***/ 
/***                            to get correct row # for Act & Exp.  ***/ 
/***                            Change Parity to RepairBit.          ***/ 
/***                            Update VddVolt levels.               ***/ 
/***  hho   1.7     04/26/06    Use NumRepairRows to determine the   ***/ 
/***                            repair row.                          ***/ 
/***  hho   1.8     05/18/06    Check for the execution error on     ***/ 
/***                            FuseFarmSet/FuseFarmGet func. and    ***/ 
/***                            return FAIL if this execution fails. ***/ 
/***  hho   1.9     07/12/06    Updates for Linux                    ***/
/***  hho   1.10    02/22/07    Add C021 CRA bits reading.           ***/
/***  dvo   1.11    02/26/07    Correct comments in header section   ***/
/***  hho   1.12    04/13/07    Add error messages when expected     ***/ 
/***                            label is missing from test pattern.  ***/ 
/***  hho   1.13    04/19/07    Set RepairRow to 0 when              ***/ 
/***                            CurrentRowAddr < NumRepairRows.      ***/ 
/***  hho   1.14    05/30/07    Remove 0V PS setup for HardcodedThrd ***/
/***                            & UpdateableThrd initial pattern exec.**/
/***  hho   1.15    05/30/07    Update comment.                      ***/
/***  hho   1.16    05/31/07    Add get_voltage_ps of VDDPin & VPPPin***/
/***                            from level object & re-setup these   ***/
/***                            levels before exit test method.      ***/
/***                            Move Initial pattern executions,     ***/
/***                            default voltage setup & SetSupply    ***/
/***                            outside of site loop.                ***/
/***  hho   1.17    07/31/07    Use pin counter loop to store the    ***/
/***                            voltage level & current clamp/range  ***/
/***                            for each supply pin defined in VddPin***/
/***                            argument. Restore these supply pins  ***/
/***                            to its own initial voltage level.    ***/
/***  hho   1.18    09/06/07    Update to read C021 GS60 & C014 GS70's**/
/***                            CRA register from Read_CRA_reg label ***/
/***                            in Read pattern.                     ***/
/***                            Use VDD level from LevelTool for     ***/
/***                            default VddVolt.                     ***/
/***                            Add the error check for initial power***/
/***                            supply level.                        ***/
/***  dvo   1.19    09/09/07    Fix Linux compiler error             ***/
/***  hho   1.20    09/12/07    Exclude C027 tech from CRA reg. read.***/
/***  hho   1.21    09/18/07    Correct the logic error in the       ***/
/***                            exclusion of CRA register read from  ***/
/***                            C027 Technology.                     ***/
/***  hho   1.22    11/27/07    Use FuseFarmGetDieID function which  ***/
/***                            contains custom etic                 ***/
/***                            Eve_ResponseDataReceive to capture   ***/
/***                            row data instead of FuseFarmGet      ***/
/***                            function on all tester types except  ***/
/***                            VX6 or EX tester.                    ***/
/***  hho   1.23    12/04/07    Add #if defined for FuseFarmGetDieID ***/
/***                            calls on VX250/VX500/VX4 testers &   ***/
/***                            #if defined for FuseFarmGet calls    ***/
/***                            on VX6 or EX tester.                 ***/
/***  hho   1.24    12/06/07    Change MSRowReadCRA to RowReadCRA    ***/
/***                            within site loop.                    ***/
/***  hho   1.25    02/19/08    Modified to use FuseFarmGetDieID fnc.***/
/***                            which contains custom etic           ***/
/***                            Eve_ResponseDataReceive to capture   ***/
/***                            data instead of FuseFarmGet function ***/
/***                            on VX500.  All other tester types use***/
/***                            enVision etic capture_all_cycles.    ***/
/***  hho   1.26    02/08/10    Remove FuseFarmGetDieID function     ***/
/***                            calls and use enVision etic          ***/
/***                            capture_all_cycles to capture DieID  ***/
/***                            data on all tester types.            ***/
/***  hho   1.27    02/10/10    Add C014_SR70 technology.            ***/
/***                            Update ParamCheck for NumRepairRows. ***/
/***                            If Technology = 8 (C014_SR70),       ***/
/***                             the valid NumRepairRows = 0,2 & 4.  ***/
/***                            If Technology != 8 (non-C014_SR70),  ***/
/***                             the valid NumRepairRows = 1,3,5 & 9.***/
/***  hho   1.28    05/04/10    Use ParityBits string type variable  ***/
/***                            to better support different parity   ***/
/***                            bit length between SR70 and previous ***/
/***                            technologies.                        ***/
/***                            Update the Repair Row calculation    ***/
/***                            routine to eliminate the use of      ***/
/***                            Row 0 for repair row in SR70 tech.   ***/
/***  rhq   1.29    05/25/10    Fix CRA bit display for Technology=8 ***/
/***********************************************************************/

// ****************************************************************************
// *
// * This routine is supported by enVision R14.x OS and later
// * Module : TIFFRead.cxx
// * Purpose: Microflow method reads C027 FuseFarm RowData
// * TESTER MODEL: LTX FUSION VX250 / VX3 / VX4 / EX
// *   
// * Revision History:
// * HongHo     12/03/04       First release of TIFFRead 
// *                           This routine can be used to read the FuseROMRowData
// *                           from the specified RowStart to RowStop.
// *                           The output ReturnStr contains 32 bit of the good/repaired   
// *                           RowData of each row concatenated into a string. 
// *                           The output FROMdata contains the 35 bits 
// *                           (WP,RP,RepairBit and 32 bits RowData) of the 
// *                           good/repaired RowData of each row concatenated into a string.
// *                           The routine also compares the output ReturnStr against the
// *                           input ExpectedStr strings.  
// *                           The test method result depends on the output ErrorCode:
// *                             0 = Returnstr is the same as ExpectedStr.
// *                             1 = Returnstr is the different than ExpectedStr. 
// *                            99 = ExpectedStr contains invalid characters. 
// *                           This routine has the multi-site capability.
// * HongHo     04/21/05       Reverse the order of WP & RP arguments in the GetProtectBits 
// *                           function call. 
// * HongHo     09/21/05       Remove PSDelay variable & use PSDelay value sets in 
// *                           TIFuseFarmSupport.
// * HongHo     10/28/05       Change RowStart & RowStop in ParamChk from 1 to 0.
// * HongHo     12/21/05       Use (RowAddr-RowStart) in CutRowImage to get 
// *                           correct row # for Act & Exp. 
// *                           Change Parity to RepairBit.
// *                           Update VddVolt levels.
// * HongHo     04/26/06       Use NumRepairRows to determine the repair row.  
// * HongHo     05/18/06       Check for the execution error on FuseFarmSet/FuseFarmGet 
// *                           func. and return FAIL if this execution fails. 
// * HongHo     02/22/07       Add C021 CRA bits reading. 
// * HongHo     04/13/07       Add error messages when expected label is missing from test pattern. 
// * HongHo     04/19/07       Set RepairRow to 0 when CurrentRowAddr < NumRepairRows. 
// * HongHo     05/30/07       Remove 0V PS setup for HardcodedThrd & UpdateableThrd initial pattern executions.
// * HongHo     05/31/07       Add get_voltage_ps of VDDPin & VPPPin from level object & 
// *                           re-setup these levels before exit test method.
// *                           Move Initial pattern executions, default voltage setup 
// *                           & SetSupply outside of site loop.
// * HongHo     07/31/07       Use pin counter loop to store the voltage level & 
// *                           current clamp/range for each supply pin defined in VddPin
// *                           argument. Restore these supply pins to its own initial voltage level.
// *                           This change is needed to handle with case of more than one 
// *                           power supply pin used in VddPin having the different IccMax.
// * HongHo     09/06/07       Update to read C021 GS60 & C014 GS70's CRA register from  
// *                           Read_CRA_reg label in Read pattern.
// *                           Use VDD level from LevelTool for default VddVolt.
// *                           Add the error check for initial power supply level.
// * HongHo     09/12/07       Exclude C027 technology from CRA register read.  
// * HongHo     09/18/07       Correct the logic error in the exclusion of CRA register read
// *                           from C027 technology.  
// * HongHo     11/27/07       Use FuseFarmGetDieID function which contains custom etic
// *                           Eve_ResponseDataReceive to capture row data instead of  
// *                           FuseFarmGet function on all tester types except VX6 or EX tester.
// * HongHo     12/04/07       Add #if defined for FuseFarmGetDieID calls on VX250/VX500/VX4  
// *                           testers & #if defined for FuseFarmGet calls on VX6 or EX tester.
// * HongHo     12/06/07       Change MSRowReadCRA to RowReadCRA within site loop.  
// * HongHo     02/19/08       Modified to support multi-site test programs.  Use FuseFarmGetDieID  
// *                           fnc. which contains custom etic Eve_ResponseDataReceive to capture
// *                           data instead of FuseFarmGet function on VX500.  
// *                           All other tester types use enVision etic capture_all_cycles.
// * HongHo     02/08/10       Remove FuseFarmGetDieID function calls and use enVision etic  
// *                           capture_all_cycles to capture data on all tester types.
// * HongHo     02/10/10       Add C014_SR70 technology.  
// *                           Update ParamCheck for NumRepairRows.
// *                           If Technology = 8 (C014_SR70), the valid NumRepairRows = 0,2 & 4.
// *                           If Technology != 8 (non-C014_SR70), the valid NumRepairRows = 1,3,5 & 9.
// * HongHo     05/04/10       Use ParityBits string type variable to better support different parity
// *                           bit sizes between SR70 and previous technologies.
// *                           Update the Repair Row calculation routine to eliminate the use of
// *                           Row 0 for repair row in SR70 tech.
// *                            
// * ReneQ      05/18/2010      Fix CRA bit display for Technology = 8 
// *
//******************************************************************************
    
     
#include "TIFFRead.hxx"
#include "TIFFRead.mid"
#include "TIFuseFarmSupport.hxx"

#define Debug 0  
static int32 C027FuseFarm_RunTimeParamCheck = 0;
static int32 InitialExecution = 1;
char TIFFReadErrStr[BIGBUFSIZE] = "";
      
//###################  Stand Alone Functions ######################### 

void PrintOut(int32 CtlrNum, int32 BlkNum, int32 RowNum, int32 GoodRow, EV_String ParityBits,
              FuseFarmRowImage &RowImageToWrite, FuseFarmRowImage &RowImageFromRead, 
              ev_multi_str &FROMDataActStr, ev_SiteNumber &EVs_site, 
              boolean Datalog, int Technology, EV_String CRAbits) {

  char CtlrNumStr[3] = "";
  char BlkNumStr[3] = "";
  char RowNumStr[3] = "";
  char GoodRowStr[3] = "";
  char FROMDataVarExp[64] = "";
  char FROMDataVarAct[64] = "";
  char FROMRowDataExp[64] = "";
  char FROMRowDataAct[64]  = "";
  ev_multi_str FROMDataAct;
  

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
     FROMDataAct[EVs_site].sprintf("%s%s%s-", CRAbits.getSafeString(), ParityBits.getSafeString(), FROMRowDataAct);
  } 
  else {
     if (Datalog) printf("%s:\t   %s\n", FROMDataVarExp, FROMRowDataExp);            
     FROMDataAct[EVs_site].sprintf("%s%s-", ParityBits.getSafeString(), FROMRowDataAct);
  }
  if (Datalog) printf("%s:\t%s\n", FROMDataVarAct, FROMDataAct[EVs_site].getSafeString()); 
  FROMDataActStr[EVs_site] += FROMDataAct[EVs_site]; 
//  printf("\tFROMData: \t%s\n", FROMDataActStr[EVs_site].getSafeString());
               
} // end PrintOut


static boolean ReadUpdateRowAddrBlk(int RowStart, int RowStop, int NumRepairRows, int CtlrNum, int BlkNum, 
                                    int UpdateableThrd, evc_Pgid InPin, evc_Pgid OutPin, boolean Datalog,  
                                    ev_multi_int32 &MF_result, ev_SiteInfo &EnabledSites, 
                                    ev_multi_str &ExpectedStr, ev_multi_str &DEVREG, 
                                    ev_multi_str &FROMData, int Technology) {

 EV_String ReturnString = ""; 
 FROMData = "";
 char buff[BUFSIZE] = "";
 EV_String ParityBits("");
 int RowRepaired = 0;
 int RowAddr;
 int Bits = 0;
 ev_multi_int32 OddRepaired = 0;
 ev_multi_int32 EvenRepaired = 0;
 ev_multi_int32 BadRepRow = 0;
 ev_SiteNumber EVs_site;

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
          EVm_error("TIFFRead::ERROR - FuseFarmSet for Label 'Read_RowAddr' failed.  Abort Test.\n", __FILE__, __LINE__); 
          return(FALSE);
      }  

      //Runs a thread, pulls serial capture data from OutPin, starting at label Read_RowData, 
      //for Each Active Site, and stores it in RowImageFromRead.  

      if (!FFOper.FuseFarmGet(UpdateableThrd, "Read_RowData", MSRowImageFromRead, OutPin, RowAddr)) { 
          EVm_error("TIFFRead::ERROR - FuseFarmGet for Label 'Read_RowData' failed.  Abort Test.\n", __FILE__, __LINE__); 
          return(FALSE);
      }  

      if ((Technology >= 2) && (Technology <= 5)) {
        if (!FFOper.FuseFarmGet(UpdateableThrd, "Read_PinsReg", MSRowReadCRA, OutPin, RowAddr)) { 
           EVm_error("TIFFRead::ERROR - FuseFarmGet for Read Pins Register execution failed.  Abort Test.\n", __FILE__, __LINE__); 
           return(FALSE);
        }  
      }
      if ((Technology >= 6) && (Technology <= 8)) {
        if (!FFOper.FuseFarmGet(UpdateableThrd, "Read_CRA_reg", MSRowReadCRA, OutPin, RowAddr)) { 
           EVm_error("TIFFRead::ERROR - FuseFarmGet for Read CRA Register execution failed.  Abort Test.\n", __FILE__, __LINE__); 
           return(FALSE);
        }  
      }

      if (Datalog) printf("\n\nReading from ROW %d: ", RowAddr);

      ev_SiteIterator Iter (EnabledSites);
      for (EVs_site = Iter.Start (); !Iter.Done (); EVs_site = Iter.Next ()) {

          FuseFarmRowImage &RowImageFromRead = MSRowImageFromRead[EVs_site];
          FuseFarmRowImage &RowReadCRA = MSRowReadCRA[EVs_site];
          EV_String CRAbits("");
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
               CRAbits.concatSprintf("%s", (CRAReg[bitcntr] == '0') ? "0" : "1");
             }   
          } // if ((Technology >= 2) && (Technology <= 8)) 

          if (Datalog) {
             if (Technology == 8)
                sprintf(buff, "\n  Site %d - [D39:D34]:[D33:D32]:[D0:D31] => %s:%s", EVs_site, CRAbits.getSafeString(), ParityBits.getSafeString());
             else if ((Technology >= 2) && (Technology <= 7)) 
                sprintf(buff, "\n  Site %d - [CRA5:CRA0]:[WP:RP:Repr]:[D0:D31] => %s:%s", EVs_site, CRAbits.getSafeString(), ParityBits.getSafeString());
             else 
                sprintf(buff, "\n  Site %d - [WP:RP:Repr]:[D0:D31] => %s", EVs_site, ParityBits.getSafeString());
             RowImageFromRead.Print((const char*)buff);
          } // Datalog

                     
          if (Technology == 8) 
             RowRepaired = (strcmp(ParityBits.getSafeString(), "11")) ? 0 : 1;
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
              MF_result[EVs_site] = FAIL;
              if (Datalog) {
                  printf("\t    More Bad Rows than Redundant Row. \n"
                         "\tNo more data on Site %d will be evaluated!!!\n", EVs_site);
              }
              EnabledSites.RemoveSite (EVs_site); //Remove the site.
              if (EnabledSites.NumberOfSites () < 1) { //No more sites
                  EVm_MF_conclusion();
                  return(MF_result);
              } else continue;
            }
            
	    if (RepairRow == RowAddr) {
                if (Datalog) printf("\tRedundant Row %d is the same Row as the Current Row %d.\n", RepairRow, CurrentRowAddr);
	        GoodRow = RowAddr;
	    } // end if (RepairRow == RowAddr)
	    else { // (RepairRow != RowAddr)                  
                FFOper.BuildRowBlockAddr(BlkNum, RepairRow); 
                if (!FFOper.FuseFarmSet(UpdateableThrd, "Read_RowAddr", FFOper.RowBlockAddr, InPin)) {
		   EVm_error("TIFFRead::ERROR - FuseFarmSet for Label 'Read_RowAddr' failed.  Abort Test.\n", __FILE__, __LINE__);
		   return(FALSE);
		}

		if (!FFOper.FuseFarmGet(UpdateableThrd, "Read_RowData", RowImageFromRead, OutPin, RepairRow, EVs_site)) {
		   EVm_error("TIFFRead::ERROR - FuseFarmGet for Label 'Read_RowData' failed.  Abort Test.\n", __FILE__, __LINE__);
		   return(FALSE);
		}

		if ((Technology >= 2) && (Technology <= 5)) {
		  if (!FFOper.FuseFarmGet(UpdateableThrd, "Read_PinsReg", RowReadCRA, OutPin, RepairRow, EVs_site)) {
		     EVm_error("TIFFRead::ERROR - FuseFarmGet for Read Pins Register execution failed.  Abort Test.\n", __FILE__, __LINE__);
		     return(FALSE);
		  }
		}
		if ((Technology >= 6) && (Technology <= 8)) {
		  if (!FFOper.FuseFarmGet(UpdateableThrd, "Read_CRA_reg", RowReadCRA, OutPin, RowAddr)) {
		     EVm_error("TIFFRead::ERROR - FuseFarmGet for Read CRA Register execution failed.  Abort Test.\n", __FILE__, __LINE__);
		     return(FALSE);
		  }
		}

		RowImageFromRead.GetProtectBits(Technology, ParityBits);

		if ((Technology >= 2) && (Technology <= 8)) {
		   strcpy(CRAReg, "");
		   CRAbits = "";
		   RowReadCRA.PrintToStr(CRAReg);
		   for (bitcntr = CRAEnd; bitcntr >= CRAStart; bitcntr--) {
		      CRAbits.concatSprintf("%s", (CRAReg[bitcntr] == '0') ? "0" : "1");
		   }
		}

		GoodRow = RepairRow;

		if (Datalog) {
		   printf("\tRepaired bit on Row %d is programmed.  Reading from Redundant Row %d: \n", CurrentRowAddr, GoodRow);
		   if (Technology == 8)
		      sprintf(buff, "\t   Site %d - [D39:D34]:[D33:D32]:[D0:D31] => %s:%s", EVs_site, CRAbits.getSafeString(), ParityBits.getSafeString());
		   else if ((Technology >= 2) && (Technology <= 7))
		      sprintf(buff, "\t   Site %d - [CRA5:CRA0]:[WP:RP:Repr]:[D0:D31] => %s:%s", EVs_site, CRAbits.getSafeString(), ParityBits.getSafeString());
		   else
		      sprintf(buff, "\t   Site %d - [WP:RP:Repr]:[D0:D31] => %s", EVs_site, ParityBits.getSafeString());
		   RowImageFromRead.Print((const char*)buff);
		}
            } // end (RepairRow != RowAddr)

          }  // end if RowRepaired

          

          //Updates the block image with the row image. 
          FuseFarmBlockImage &BlockImageToWrite = MSBlockImageToWrite[EVs_site];
          BlockImageToWrite.UpdateFinalString(RowImageFromRead, Debug);
          BlockImageToWrite.SetInitString(ExpectedStr[EVs_site]); 
          BlockImageToWrite.CutRowImage((RowAddr-RowStart), RowImageToWrite);
        
          int comp_rslt = RowImageToWrite.CompareImages(RowImageToWrite, RowImageFromRead, FALSE);
      
          if (comp_rslt != 0) { 
            if (Datalog) printf("\n\tData reading from Row %d is different than the Expected data.\n\n", GoodRow); 
          } 
          
          PrintOut(CtlrNum, BlkNum, RowAddr, GoodRow, ParityBits, RowImageToWrite, 
                   RowImageFromRead, FROMData, EVs_site, Datalog, Technology, CRAbits);
           
      } //end site loop
 } // end for RowAddr loop

 ev_SiteIterator Iter (EnabledSites);
 for (EVs_site = Iter.Start (); !Iter.Done (); EVs_site = Iter.Next ()) {
    //very important to clear these global values and set the outputs before leaving.  
    //To make sure this previous data is not around to accidentally be used for next
    //Call to this method.
    FuseFarmBlockImage &BlockImageToWrite = MSBlockImageToWrite[EVs_site];
    BlockImageToWrite.CleanupBeforeExit(ReturnString);
    DEVREG[EVs_site]   = ReturnString.getSafeString();
 }

 return TRUE;


} // end ReadUpdateRowAddrBlk  

      
// METHOD FUNCTIONS ************************************************************
//------------------------------------------------------------------------------
ev_multi_int32 TIFFRead::Execute( void ){
if (!EVt_MF_initialization((evm_BaseMFMethod*)this, TM_FUNCTIONAL, "TIFFRead")) 
    return(PARAM_FAIL);

  
 // Initialize variables within Execute():
 ev_multi_int32 MF_result = (ev_multi_int32)PASS;
 ev_multi_int32 BadRepRow = 0;
 EV_String ReturnString = "";  
 ReturnStr = ""; 
 FROMData = ""; 
 char buff[BUFSIZE] = "";
 int RowAddr;
 EV_String ParityBits("");
 int RowRepaired = 0;
 int Bits = 0;
 ev_SiteInfo EnabledSites = EV_CURTP->GetActiveSites();
 ev_SiteInfo HardcodedThrdSites = EV_CURTP->GetActiveSites();
 ev_SiteInfo UpdateVectorSites = EV_CURTP->GetActiveSites();
 ev_SiteNumber EVs_site;

 //Instantiate our local class Objects.  Assures all data is scoped to this execution.
 FuseFarmVectorOps FFOper;
 MultiSiteFuseFarmBlockImage MSBlockImageToWrite;
 MultiSiteFuseFarmRowImage MSRowImageFromRead, MSRowReadCRA; 
 FuseFarmRowImage RowImageToWrite; 


 //Run-time ParamCheck checks are ONLY for things critical to operation that are NOT Arguments
 if ( EVt_PARAM_CHECK_ON ) {
   //Be careful with EVt_PARAM_CHECK_ON.  It can be unknowingly Set by user in the performance menu of optool.  
   //It is Often used to reduce test time in production progs. Left here because of legacy.  SivaP 063003
   C027FuseFarm_RunTimeParamCheck = 1; //Enable Run-Time ParamCheck().
   if (!ParamCheck()) {
       C027FuseFarm_RunTimeParamCheck = 0; //Set back to zero... 
       MSBlockImageToWrite.CleanupBeforeExit();
       return(PARAM_FAIL);  
   }
   C027FuseFarm_RunTimeParamCheck = 0; //Set back to zero...
 }

 // Check for valid HardcodedThrd or UpdateableThrd
 if ((HardcodedThrd == TR_NO_INT) && (UpdateableThrd == TR_NO_INT)) { 
   EVm_error("Couldn't read data from HardcodedThrd or UpdateableThrd argument.  Make sure you enter a valid thread.\n", __FILE__, __LINE__);
   MSBlockImageToWrite.CleanupBeforeExit();
   return(PARAM_FAIL);  
 }
 
 // Read & Save the initial voltage level for each power supply
 int num_vdd_pins = VddPin.NumPins();
 evc_Pgid  Pin;
 float *present_vdd_value = new float [num_vdd_pins];
 float iclamp;
 float irange;
 float delay;
 ev_RTLS_on_off state;
 ev_multi_float initial_supply_value;

 for (int pin_counter = 0; pin_counter < VddPin.NumPins(); pin_counter++) {
   Pin = VddPin.GetPgid(pin_counter);
   get_voltage_ps(Pin, initial_supply_value, irange, iclamp, state, delay);
   ev_SiteIterator EVs_ActiveIter(&EV_CURTP->GetActiveSites());
   for (ev_SiteNumber active_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); active_site = EVs_ActiveIter.Next())
   {
     present_vdd_value[pin_counter] = initial_supply_value;
     if ((EVt_CONNECTED_TO_TESTER) && (initial_supply_value[active_site] == (float) 0.0)) {
        sprintf(TIFFReadErrStr, "TIFFRead::ERROR - VDD level measures from tester's VDD supply = 0.0V.\n"
                                "Please check VDD supply level for Site %d.\n", active_site);
        EVm_error(TIFFReadErrStr, __FILE__, __LINE__);
        return (PARAM_FAIL);
     }
   }     
 }
   
  
 //Defaults for the C027 technology: 
 if (VddVolt == TR_NO_FLOAT) 
    VddVolt = initial_supply_value;

 if(!FFOper.SetSupply(VddPin, VddVolt)) return FAIL;
 FFOper.Wait(PSDelay); 


 //Need to run all the patterns once to guarantee they are loaded into the hardware.
 if (InitialExecution) {
   if (HardcodedThrd != TR_NO_INT) execute_patterns(HardcodedThrd, TRUE, "Step to failing vector", __FILE__, __LINE__); 
   if (UpdateableThrd != TR_NO_INT) execute_patterns(UpdateableThrd, TRUE, "Step to failing vector", __FILE__, __LINE__); 
   InitialExecution = 0;
 }

 ev_SiteIterator Iter (EnabledSites);
 for (EVs_site = Iter.Start (); !Iter.Done (); EVs_site = Iter.Next ()) {
 
   ErrorCode[EVs_site] = 0;
   int FROMBitsNum = ((RowStop - RowStart)+1) * NUMBITSINROW;
   
   // If ExpectedStr is empty -> create ExpectedStr with all zeros
   if (ExpectedStr[EVs_site].isEmpty()) {
      for (Bits = 0; Bits < FROMBitsNum; Bits++) {
         ExpectedStr[EVs_site] += "0";
         if (Debug) printf("ExpectedStr : %s\n",(const char *) ExpectedStr[EVs_site]);
      }
   }
         
         
   // Check for valid ExpectedStr
   if ( (ExpectedStr[EVs_site] != NULL) && (strlen(ExpectedStr[EVs_site]) != FROMBitsNum) ) {
      sprintf(TIFFReadErrStr, "TIFFRead::ERROR - Please pass correct # of bits in the ExpectedStr "
                              "argument for Site %d. \nExpectedStr should have %d of '0' and/or '1' characters \n"
                              "instead of %d bits.\n", EVs_site, FROMBitsNum, strlen(ExpectedStr[EVs_site]));
      EVm_error(TIFFReadErrStr, __FILE__, __LINE__);
      MF_result[EVs_site] = PARAM_FAIL;
      EVm_MF_conclusion();
      return(MF_result);
   }
   
   for (Bits = 0; Bits < FROMBitsNum; Bits++) {
      if (!((ExpectedStr[EVs_site][Bits] == '0') || (ExpectedStr[EVs_site][Bits] == '1'))) {
         EVm_error(" ExpectedStr passed should have only the following characters: \n\t0 or 1.\n", __FILE__, __LINE__);
         ErrorCode[EVs_site] = 99;
         MF_result[EVs_site] = PARAM_FAIL;
         EVm_MF_conclusion();
         return(MF_result);
      }
   }   

 }
 

 if (Datalog) printf("\n\n...................TIFFRead: STARTING NEW DIE from: Controller %d - Block %d ...............................\n\n", CtlrNum, BlkNum);


 if (HardcodedThrd != TR_NO_INT) {  //Hardcoded RowAddr pattern is available

   if (Datalog) printf("\n\t Using Hardcoded RowAddr pattern from HardcodedThrd argument.");  
   for (RowAddr = RowStart; ((RowAddr < (RowStop+1)) && (HardcodedThrdSites.NumberOfSites() > 0)); RowAddr++) {

     char RowDataLabel[30];
     sprintf(RowDataLabel, "Read_RowData%d", RowAddr);

     if (!FFOper.FuseFarmGet( HardcodedThrd, RowDataLabel, MSRowImageFromRead, OutPin, RowAddr)) { 
        EVm_error("TIFFRead::ERROR - FuseFarmGet for Read Row Image execution failed.  Abort Test.\n", __FILE__, __LINE__); 
        return(FAIL);
     }  
     
     if ((Technology >= 2) && (Technology <= 5)) {
       if (!FFOper.FuseFarmGet( HardcodedThrd, "Read_PinsReg", MSRowReadCRA, OutPin, RowAddr)) { 
          EVm_error("TIFFRead::ERROR - FuseFarmGet for Read Pins Register execution failed.  Abort Test.\n", __FILE__, __LINE__); 
          return(FAIL);
       }       
     }
     if ((Technology >= 6) && (Technology <= 8)) {
       if (!FFOper.FuseFarmGet(HardcodedThrd, "Read_CRA_reg", MSRowReadCRA, OutPin, RowAddr)) { 
          EVm_error("TIFFRead::ERROR - FuseFarmGet for Read CRA Register execution failed.  Abort Test.\n", __FILE__, __LINE__); 
          return(FAIL);
       }  
     }

     if (Datalog) printf("\n\nReading from ROW %d: ", RowAddr);

     ev_SiteIterator  Sites (HardcodedThrdSites);
     for (EVs_site = Sites.Start (); !Sites.Done (); EVs_site = Sites.Next ()) {

        FuseFarmRowImage &RowImageFromRead = MSRowImageFromRead[EVs_site];
        FuseFarmRowImage &RowReadCRA = MSRowReadCRA[EVs_site];
        EV_String CRAbits("");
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
              CRAbits.concatSprintf("%s", (CRAReg[bitcntr] == '0') ? "0" : "1");
           }
        } // if ((Technology >= 2) && (Technology <= 8)) 

        if (Datalog) {
           if (Technology == 8)
               sprintf(buff, "\n  Site %d - [D39:D34]:[D33:D32]:[D0:D31] => %s:%s", EVs_site, CRAbits.getSafeString(), ParityBits.getSafeString());
	   else if ((Technology >= 2) && (Technology <= 7)) 
               sprintf(buff, "\n  Site %d - [CRA5:CRA0]:[WP:RP:Repr]:[D0:D31] => %s:%s", EVs_site, CRAbits.getSafeString(), ParityBits.getSafeString());
           else 
               sprintf(buff, "\n  Site %d - [WP:RP:Repr]:[D0:D31] => %s", EVs_site, ParityBits.getSafeString());
           RowImageFromRead.Print((const char*)buff);
        }

        if (Technology == 8) 
           RowRepaired = (strcmp(ParityBits.getSafeString(), "11")) ? 0 : 1;
        else 
           RowRepaired = (ParityBits[2] == '1') ? 1 : 0;
           
        if (RowRepaired) {
          //This site will have to be read by programmable RowAddr Pattern. 
          if (Datalog) printf("\t    Row %d of site %d contains bad row data. \n", RowAddr, EVs_site);
          HardcodedThrdSites.RemoveSite (EVs_site); //We don't process any more row data for this site.
          if (UpdateableThrd == TR_NO_INT) {
             //This site *can't* be read by programmable RowAddr Pattern. 
             if (Datalog) printf("\tNo programmable RowAddr Pattern.  No more data will be read for Site %d !!!\n", EVs_site);
             MF_result[EVs_site] = FAIL;
             HardcodedThrdSites.RemoveSite (EVs_site); //Remove the site.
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
        
        int comp_rslt = RowImageToWrite.CompareImages(RowImageToWrite, RowImageFromRead, FALSE);
      
        if (comp_rslt != 0) { 
           if(Datalog) printf("\n\tData reading from Row %d is different than the expected data.\n\n", RowAddr); 
        } 
        
        PrintOut(CtlrNum, BlkNum, RowAddr, RowAddr, ParityBits, RowImageToWrite,  
                 RowImageFromRead, FROMData, EVs_site, Datalog, Technology, CRAbits);

     } //end site loop
   } // end for RowAddr loop

   ev_SiteIterator  Sites (HardcodedThrdSites);
   for (EVs_site = Sites.Start (); !Sites.Done (); EVs_site = Sites.Next ()) {
     if (MF_result[EVs_site] == PASS) {

       //Remove the site from UpdateVector sites because we have valid data.
       UpdateVectorSites.RemoveSite (EVs_site); 
       //Update ReturnStr for the sites we have Valid data...
       FuseFarmBlockImage &BlockImageToWrite = MSBlockImageToWrite[EVs_site];
       BlockImageToWrite.CleanupBeforeExit(ReturnString);
       ReturnStr[EVs_site]   = ReturnString.getSafeString(); 
  
     }
   } // end Site loop

   //Update ReturnStr with the remaining Sites...
   if ((UpdateableThrd != TR_NO_INT) && (UpdateVectorSites.NumberOfSites() > 0)) {
     if (Datalog) { 
           printf("\n\n");
           printf("\t            -------------- ************** ------------- \n");
           printf("\t Using the Programmable RowAddrBlk pattern from UpdateableThrd argument \n");
           printf("\t              to run the site(s) with RowRepaired.\n");  
           printf("\t            -------------- ************** ------------- \n");
     }
     if (!ReadUpdateRowAddrBlk(RowStart, RowStop, NumRepairRows, CtlrNum, BlkNum, UpdateableThrd, InPin, OutPin, 
                               Datalog, MF_result, UpdateVectorSites, ExpectedStr, ReturnStr, FROMData, Technology)) {
         EVm_error("TIFFRead::ERROR - ReadUpdateRowAddrBlk execution failed.  Abort Test.\n", __FILE__, __LINE__); 
         return(FAIL);
     }                     
   }
       
 } 
 else { // else if (HardcodedThrd == TR_NO_INT)     
  
   if (Datalog) printf("\n\t Using the Programmable RowAddrBlk pattern from UpdateableThrd argument.");  
   if (!ReadUpdateRowAddrBlk(RowStart, RowStop, NumRepairRows, CtlrNum, BlkNum, UpdateableThrd, InPin, OutPin, 
                             Datalog, MF_result, EnabledSites, ExpectedStr, ReturnStr, FROMData, Technology)) {
       EVm_error("TIFFRead::ERROR - ReadUpdateRowAddrBlk execution failed.  Abort Test.\n", __FILE__, __LINE__); 
       return(FAIL);
   }
 } // end Hardcoded RowAddr pattern is not avail.
  
 
 for (EVs_site = Iter.Start (); !Iter.Done (); EVs_site = Iter.Next ()) {
       
  //Compare the ExpectedStr against the ReturnStr
   if (strcmp(ExpectedStr[EVs_site], ReturnStr[EVs_site]) == 0) { ErrorCode[EVs_site] = 0; }
   else  ErrorCode[EVs_site] = 1;

   if (ErrorCode[EVs_site] == 0) MF_result[EVs_site] = PASS;
   else MF_result[EVs_site] = FAIL;
    
    
   // Print to Dataviewer
   if (Datalog) {
     printf("\n\n");
     printf("Site # %d - \n", EVs_site);
     printf("  ExpectedStr   : %s\n", (const char*)ExpectedStr[EVs_site]);
     printf("  ReturnStr     : %s\n", (const char*)ReturnStr[EVs_site]);
     printf("  FROMData      : %s\n", (const char*)FROMData[EVs_site]);
     printf("  ErrorCode     : %d\n", ErrorCode[EVs_site]);
   }
   
 } // End of site loop

 // restore the initial voltage level for each power supply
 for (int pin_counter = 0; pin_counter < VddPin.NumPins(); pin_counter++) {
   Pin = VddPin.GetPgid(pin_counter);
   voltage_ps(Pin, present_vdd_value[pin_counter], (tr_float_t)TR_NO_FLOAT, (tr_float_t)TR_NO_FLOAT, OO_NC, (tr_float_t)TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__);   
 }

 delete [] present_vdd_value;

 //----- Successful completion:
 EVm_MF_conclusion();
 return(MF_result);
 
} // end TIFFRead::Execute */

//------------------------------------------------------------------------------
void TIFFRead::StartUp( void )
{ } // TIFFRead::StartUp */

//------------------------------------------------------------------------------
boolean TIFFRead::ParamCheck( void ) {

 //This ParamCheck can be entered three different ways.  It is called automatically when
 //The program loads, and when the user changes an argument.  At these times, 
 //C027FuseFarm_RunTimeParamCheck is zero.  We can call it ourselves during run-time, with 
 //C027FuseFarm_RunTimeParamCheck set high.  Since RunTimeParamCheck is called each time 
 //the method is executed, use it sparingly for things that the user can change outside of
 //the arguments to this method. 


 //First let's check UpdateableThrd.  Make sure we can read the values.
 //check existence of UpdateableThrd at run-time, when there is an active pattern sequence. 

 if ((HardcodedThrd == TR_NO_INT) && (UpdateableThrd == TR_NO_INT)) { 
      EVm_error("TIFFReadDieID::ERROR - Couldn't read data from HardcodedThrd or UpdateableThrd argument.  Make sure you enter an valid thread.\n", __FILE__, __LINE__);
      return (FALSE);  
 }

 if  (HardcodedThrd != TR_NO_INT) {
      if ((HardcodedThrd > 8192) || (HardcodedThrd < 0)) {
        EVm_error("TIFFReadDieID::ERROR - Invalid HardcodedThrd Argument.\n Please enter a valid HardcodedThrd index in your pattern sequence.\n", __FILE__, __LINE__);
        return (FALSE);  
      }   
 }

 if  (UpdateableThrd != TR_NO_INT) {
      if ((UpdateableThrd > 8192) || (UpdateableThrd < 0)) {
        EVm_error("TIFFReadDieID::ERROR - Invalid UpdateableThrd Argument.\n Please enter a valid UpdateableThrd index in your pattern sequence.\n", __FILE__, __LINE__);
        return (FALSE);  
      }   
 }

 if ((VddVolt == TR_NO_FLOAT) && ( Technology == TR_NO_INT )) {
      EVm_error("TIFFRead::ERROR - Need to define Technology or enter the VddVolt real value.\n", __FILE__, __LINE__);
      return (FALSE);     
 }    

 //Check for valid BlkNum 
 if ((BlkNum == TR_NO_INT) || (BlkNum < 0) || (BlkNum > MAXBLOCKNUM )) {
      sprintf(TIFFReadErrStr, "TIFFRead::ERROR - Invalid BlkNum Argument -> %d.\n"
           "Should be from %d - %d\n",BlkNum, 0, MAXBLOCKNUM );
      EVm_error(TIFFReadErrStr, __FILE__, __LINE__);
      return (FALSE);     
 }

 //Check for valid Row Num 
 if ((RowStart < 0) || (RowStart > MAXROWSINBLOCK )) {
      sprintf(TIFFReadErrStr, "TIFFRead::ERROR - Invalid RowStart Argument -> %d.\n"
           "Should be from %d - %d\n",RowStart, 0, MAXROWSINBLOCK );
      EVm_error(TIFFReadErrStr, __FILE__, __LINE__);
      return (FALSE);     
 }

 if ((RowStop < 0) || (RowStop > MAXROWSINBLOCK )) {
      sprintf(TIFFReadErrStr, "TIFFRead::ERROR - Invalid RowStop Argument -> %d.\n"
           "Should be from %d - %d\n",RowStop, 0, MAXROWSINBLOCK );
      EVm_error(TIFFReadErrStr, __FILE__, __LINE__);
      return (FALSE);     
 }

 if (Technology == 8) {
    if (!((NumRepairRows == 0) || (NumRepairRows == 2) || (NumRepairRows == 4))) {
      sprintf(TIFFReadErrStr, "TIFFRead::ERROR - Invalid NumRepairRows Argument.\n"
           "A valid NumRepairRows for C014_SR70 controller should be 0, 2 or 4.\n");
      EVm_error(TIFFReadErrStr, __FILE__, __LINE__);
      return (FALSE);     
    } 
 }
 else { // (Technology != 8)   
    if (!((NumRepairRows == 1) || (NumRepairRows == 3) || (NumRepairRows == 5) || (NumRepairRows == 9))) {
      sprintf(TIFFReadErrStr, "TIFFRead::ERROR - Invalid NumRepairRows Argument.\n"
           "A valid NumRepairRows for C014_SR70 controller should be 1, 3, 5 or 9.\n");
      EVm_error(TIFFReadErrStr, __FILE__, __LINE__);
      return (FALSE);     
    } 
 } // end else

 //Check number of pins. Support multiple pins for Vdd & Vpp, but not for Inpin & Outpin.
 if ((InPin.NumPins() < 1) || (OutPin.NumPins() < 1) || (VddPin.NumPins() < 1)) {
      EVm_error("TIFFRead::ERROR - Need to specify at least one pin each \n"
        "for InPin/OutPin/VddPin argument.\n", __FILE__, __LINE__);
      return (FALSE);     
 }   

 if ((InPin.NumPins() > 1) || (OutPin.NumPins() > 1)) {
      EVm_error("TIFFRead::ERROR - Please supply only one pin for InPin and \n"
         "only one pin for OutPin\n", __FILE__, __LINE__);
      return (FALSE);     
 }

 return ((boolean)TRUE);

} // TIFFRead::ParamCheck */

//------------------------------------------------------------------------------
void TIFFRead::Reset( void )
{ } // TIFFRead::Reset */

//------------------------------------------------------------------------------
const char* TIFFRead::CompileDate( void ) 
{
   return( __DATE__ " " __TIME__ );
} // TIFFRead::CompileDate */


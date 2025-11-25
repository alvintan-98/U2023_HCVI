/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TISmartReflex.cxx                
        VERSION NO.     : 1.6
        FILE CREATED    : 11/29/12 14:31:41
        PREVIOUS DELTA  : 07/31/07 14:13:30
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TISmartReflex.cxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/
             
/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TISmartReflex.cxx                ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     10/19/06    First release of TISmartReflex       ***/
/***  hho   1.2     11/10/06    Move DataCapture function from       ***/
/***                            TIFuseFarmSupport.                   ***/
/***                            Move MAXBITNUM from TIFuseFarmSupport.**/
/***                            Add Wait and SetSupply functions.    ***/
/***                            Re-structure TISmartReflex code to   ***/
/***                            reduce test time on multisite captures**/
/***  hho   1.3    04/13/07     Add error messages when expected     ***/ 
/***                            label is missing from test pattern.  ***/ 
/***  hho   1.4    05/24/07     Add SRNum, NANum & NONum args.       ***/ 
/***                            Use the values of these input args.  ***/ 
/***                            instead of using pattern name to     ***/ 
/***                            create testware variables.           ***/ 
/***  hho   1.5    05/31/07     Add get_voltage_ps of VddPin         ***/
/***                            from level object & re-setup this    ***/
/***                            level before exit test method.       ***/
/***  hho   1.6    07/31/07     Use pin counter loop to store the    ***/
/***                            voltage level & current clamp/range  ***/
/***                            for each supply pin defined in VddPin***/
/***                            argument. Restore these supply pins  ***/
/***                            to its own initial voltage level.    ***/
/***********************************************************************/


//******************************************************************************
// *
// * Author : Hong Ho, 10/19/06 
// * Purpose: TI standard method for SmartReflex testing.  This method returns 
// *          and send counter values to TestWare database. 
// *
// * This routine is supported by enVision R14.2.8 OS and later
// * Module : TISmartReflex.cxx
// * Purpose: Microflow method for reading SmartReflex counter values
// * TESTER MODEL: LTX FUSION VX250 / VX3 / VX4 / EX
// *          
// * History:
// *   10/19/06   -HH-   First release of TISmartReflex.
// *   11/10/06   -HH-   Move DataCapture function from TIFuseFarmSupport.
// *                     Move MAXBITNUM from TIFuseFarmSupport. 
// *                     Add Wait and SetSupply functions. 
// *                     Re-structure TISmartReflex code to reduce 
// *                     test time on multi-site captures.
// *   04/13/07   -HH-   Add error messages when expected label is missing 
// *                     from test pattern. 
// *   05/24/07   -HH-   Add SRNum, NANum & NONum args.
// *                     Use the values of these input args. instead of using 
// *                     pattern name to create testware variables.
// *   05/31/07   -HH-   Add get_voltage_ps of VppPin from level object & re-setup 
// *                     this level before exit test method.
// *   07/31/07   -HH-   Use pin counter loop to store the voltage level & 
// *                     current clamp/range for each supply pin defined in VddPin
// *                     argument. Restore these supply pins to its own initial voltage level.
// *                     This change is needed to handle with case of more than one 
// *                     power supply pin used in VddPin having the different IccMax.
//******************************************************************************

#include "TISmartReflex.hxx"
#include "TISmartReflex.mid"
#include "TIFuseFarmSupport.hxx"
#include "TWPDLGlobals.hxx"
#include "TWPDLexterns.hxx"
#include <etic/EVe_CaptureFails.hxx>

#define MAXBITNUM 16
char ErrStr[BIGBUFSIZE] = "";

//###################  Stand Alone Function ######################### 

boolean Wait(float delay_value) {
  if (delay_value > 1e-6)  // 1uS or less is less than overhead.
     EVt_delay(delay_value, "", __FILE__, __LINE__);
  return(TRUE);
}

boolean SetSupply(evc_Pgid Pin, float value) {
  ev_pintype_states_t types_used;

  (void)pin_type_mix(Pin, types_used,  "Voltage_read_types", __FILE__, __LINE__);
  //ev_multi_float progvalue = value;

  if (types_used.Power) {
     voltage_ps(Pin, (ev_multi_float)value, (tr_float_t)TR_NO_FLOAT, (tr_float_t)TR_NO_FLOAT, OO_NC, (tr_float_t)TR_NO_FLOAT, ev_MinorId::NIL, __FILE__, __LINE__);
  } 
  else {
     printf("TISmarReflex::SetSupply: ERROR - Need to supply a power pin for 'VddPin' and 'VppPin' arguments\n"); 
     return FALSE;
  }
  return TRUE;
}

int32 OutputData(EV_String PatName, float voltage, boolean Datalog, boolean TWDatalog, 
                 ev_multi_int32 CNT_NA, ev_multi_int32 CNT_NO, 
                 ev_multi_int32 MIN_NA, ev_multi_int32 MIN_NO,
                 ev_multi_int32 MAX_NA, ev_multi_int32 MAX_NO, 
                 ev_multi_int32 AVG_NA, ev_multi_int32 AVG_NO,
                 ev_multi_str CNT_NAbitstr, ev_multi_str CNT_NObitstr, 
                 ev_multi_str MIN_NAbitstr, ev_multi_str MIN_NObitstr,
                 ev_multi_str MAX_NAbitstr, ev_multi_str MAX_NObitstr, 
                 ev_multi_str AVG_NAbitstr, ev_multi_str AVG_NObitstr) {

 EV_String CNT_NAVar("");
 EV_String CNT_NOVar("");
 EV_String MIN_NAVar("");
 EV_String MIN_NOVar("");
 EV_String MAX_NAVar("");
 EV_String MAX_NOVar("");
 EV_String AVG_NAVar("");
 EV_String AVG_NOVar("");
 
 int mVoltage = (int)(voltage * 1000);
 CNT_NAVar.sprintf("%s_CNT_NA_%dmV", PatName.getSafeString(), mVoltage);
 CNT_NOVar.sprintf("%s_CNT_NO_%dmV", PatName.getSafeString(), mVoltage);
 MIN_NAVar.sprintf("%s_MIN_NA_%dmV", PatName.getSafeString(), mVoltage);
 MIN_NOVar.sprintf("%s_MIN_NO_%dmV", PatName.getSafeString(), mVoltage);
 MAX_NAVar.sprintf("%s_MAX_NA_%dmV", PatName.getSafeString(), mVoltage);
 MAX_NOVar.sprintf("%s_MAX_NO_%dmV", PatName.getSafeString(), mVoltage);
 AVG_NAVar.sprintf("%s_AVG_NA_%dmV", PatName.getSafeString(), mVoltage);
 AVG_NOVar.sprintf("%s_AVG_NO_%dmV", PatName.getSafeString(), mVoltage);

 ev_SiteInfo EnabledSites = EV_CURTP->GetActiveSites();
 ev_SiteIterator Iter (EnabledSites);
 ev_SiteNumber   site;

 printf("\n\n");
 for (site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {

  if (EVs_ACTIVE_SITES.NumberOfSites() > 1) printf("Site %d: \n", site);
 
  // Print to Dataviewer
  if (Datalog) {
    printf("\t%s = \t%d\tArray[D15:D0] = %s\n", CNT_NAVar.getSafeString(), CNT_NA[site], CNT_NAbitstr[site].getSafeString());
    printf("\t%s = \t%d\tArray[D15:D0] = %s\n", CNT_NOVar.getSafeString(), CNT_NO[site], CNT_NObitstr[site].getSafeString());
    printf("\t%s = \t%d\tArray[D15:D0] = %s\n", MIN_NAVar.getSafeString(), MIN_NA[site], MIN_NAbitstr[site].getSafeString());
    printf("\t%s = \t%d\tArray[D15:D0] = %s\n", MIN_NOVar.getSafeString(), MIN_NO[site], MIN_NObitstr[site].getSafeString());
    printf("\t%s = \t%d\tArray[D15:D0] = %s\n", MAX_NAVar.getSafeString(), MAX_NA[site], MAX_NAbitstr[site].getSafeString());
    printf("\t%s = \t%d\tArray[D15:D0] = %s\n", MAX_NOVar.getSafeString(), MAX_NO[site], MAX_NObitstr[site].getSafeString());
    printf("\t%s = \t%d\tArray[D15:D0] = %s\n", AVG_NAVar.getSafeString(), AVG_NA[site], AVG_NAbitstr[site].getSafeString());
    printf("\t%s = \t%d\tArray[D15:D0] = %s\n", AVG_NOVar.getSafeString(), AVG_NO[site], AVG_NObitstr[site].getSafeString());
  }
 
  if (TWDatalog) {
   int rowindexoffset = (int) lastTWDataType;     /* Number of TWDataTypes in list, will point to row numbers of "OK" values */
   evc_Log ControlLog (TWPDLControlName, TRUE);   /* get a pointer to the control record             */
   TWPDLControlData = &ControlLog;
   evc_Log Log (TWPDLRecordName, TRUE);           /* get a pointer to the data record                */
   TWPDLData = &Log;

   //Log Testware Data
   if (TWPDLData->GetMaxColumnIndex() >= evLogDataValue) {  /* If columns are built, record is ready for use */
     if (atoi(EV_NS(TWPDLControlData->GetValue(evLogDataValue, TWMinimumData+rowindexoffset, site))) == 1) { /* OK to log */
      const char *Units = NULL; int N = 0;
      boolean r[32]; 
                                                         
      r[N++] = LogData(TWPDLData, CNT_NAVar.getSafeString(), CNT_NA, TWMinimumData, Units, site);
      r[N++] = LogData(TWPDLData, CNT_NOVar.getSafeString(), CNT_NO, TWMinimumData, Units, site);
      r[N++] = LogData(TWPDLData, MIN_NAVar.getSafeString(), MIN_NA, TWMinimumData, Units, site);
      r[N++] = LogData(TWPDLData, MIN_NOVar.getSafeString(), MIN_NO, TWMinimumData, Units, site);
      r[N++] = LogData(TWPDLData, MAX_NAVar.getSafeString(), MAX_NA, TWMinimumData, Units, site);
      r[N++] = LogData(TWPDLData, MAX_NOVar.getSafeString(), MAX_NO, TWMinimumData, Units, site);
      r[N++] = LogData(TWPDLData, AVG_NAVar.getSafeString(), AVG_NA, TWMinimumData, Units, site);
      r[N++] = LogData(TWPDLData, AVG_NOVar.getSafeString(), AVG_NO, TWMinimumData, Units, site);

     } // end if
   } // end if 

  } // end if (TWDatalog)
 } // For each site

  return TRUE;
            
} // end OutputData


boolean DataCapture(int PatternThrd, float voltcntr, evc_Pgid VddPin, evc_Pgid OutPin, 
                    const char* start_label, ev_multi_str &CntBitStr, ev_multi_int32 &CntValue) {

  if(!SetSupply(VddPin, voltcntr)) return FALSE;
  Wait(.01);

  EV_Pgid MyOutPin(OutPin);
  ev_multi_evc_ArrayId MyData;
  int32 numexecs = 1;
  ev_multi_int32 nfails = 0;
  EV_String PatternName;
  EV_String LabelName(start_label);
  EVe_CaptureFails::CFailPacking pack = EVe_CaptureFails::ByPin;

  EV_Plid PLID = GetPLID (PatternThrd, DefRowInThread, LabelName, PatternName);
  if (!(PLID.Valid())) {
      sprintf(ErrStr, "TISmartReflex::ERROR - Couldn't find label %s in the pattern %s, "
                      "on row %d of thread %d in the current active pattern sequence.\n", 
                      LabelName.getSafeString(), PatternName.getSafeString(), DefRowInThread, PatternThrd);
      EVm_error(ErrStr, __FILE__, __LINE__);
      return FALSE;  
  }
  if (PatternName.isEmpty()) {
      sprintf(ErrStr, "TISmartReflex::ERROR - Couldn't find pattern on row %d of thread %d "
                      "in the current active pattern sequence.\n", DefRowInThread, PatternThrd);
      EVm_error(ErrStr, __FILE__, __LINE__);
      return FALSE;  
  }

  int32 startcycle = PLID.Cycles();

  if (capture_all_cycles(MyOutPin, PatternThrd, numexecs, pack, startcycle, MAXBITNUM, nfails, &MyData) < 0) {
     sprintf(ErrStr,"TISmartReflex::ERROR - Call to capture_all_cycles etic failed for Label '%s'.\n", LabelName.getSafeString());
     EVm_error(ErrStr, __FILE__, __LINE__);
     return FALSE;
  }

  int len = ( &MyData != NULL) ? MyData.GetNumPoints () : 0; 

  ev_SiteIterator iter(&EVs_ACTIVE_SITES); 
  for (ev_SiteNumber site = iter.Start(); !iter.Done(); site = iter.Next()) {
     ev_ArrayInt *data = ( &MyData!= NULL) ? MyData.GetIntArray (site) : NULL;
     if (len = 0 || data == NULL) {
        EVm_error("Error with data array.\n", __FILE__, __LINE__);
        return FALSE;
     }

     evc_ArrayId  DataArray;
    (void)DataArray.SetNumPoints(MAXBITNUM);
     int32 bit_cntr;

     for (int32 Pin = 0; Pin < OutPin.NumPins(); Pin++) {
        int32 NumWordsPerPin = (MAXBITNUM+31)>>5;
        for (int32 Word = 0 ; Word < NumWordsPerPin ; Word++) {
           for (bit_cntr = 0; (bit_cntr < 32) && (((Word<<5)+bit_cntr) < MAXBITNUM); bit_cntr++) {
  	         if ((data[(Pin*NumWordsPerPin) + Word]) & (0x80000000>>bit_cntr)) 
  	              DataArray.SetIntValue(1, bit_cntr+(Word*32), site);
  	         else DataArray.SetIntValue(0, bit_cntr+(Word*32), site);
           } 
        }
     }

     CntValue[site] = 0;
     CntBitStr[site] = "";
          
     for (bit_cntr = (MAXBITNUM-1); bit_cntr >= 0; bit_cntr--) {
       int Cntbit = 0;
       Cntbit = (int)DataArray.GetFloatValue(bit_cntr, 1);
       CntValue[site] = (int)(CntValue[site]*2 + DataArray.GetFloatValue(bit_cntr, 1));
       CntBitStr[site].concatSprintf("%d", Cntbit);
     }
     
  } // end site loop
  
  return TRUE;

} // end DataCapture



//#########################################################################

//------------------------------------------------------------------------------
  
ev_multi_int32 TISmartReflex::Execute(void) {
    
//############## Run common initialization routine:
 if (!EVt_MF_initialization((evm_BaseMFMethod*)this, TM_FUNCTIONAL, "TISmartReflex"))
 return(PARAM_FAIL);

 // Initialize variables within Execute():
 ev_multi_int32 MF_result = (ev_multi_int32)PASS;
 
 ev_multi_int32 CNT_NA = 0;
 ev_multi_int32 CNT_NO = 0;
 ev_multi_int32 MIN_NA = 0;
 ev_multi_int32 MIN_NO = 0;
 ev_multi_int32 MAX_NA = 0;
 ev_multi_int32 MAX_NO = 0;
 ev_multi_int32 AVG_NA = 0;
 ev_multi_int32 AVG_NO = 0;
 ev_multi_str CNT_NAbitstr;
 ev_multi_str CNT_NObitstr;
 ev_multi_str MIN_NAbitstr;
 ev_multi_str MIN_NObitstr;
 ev_multi_str MAX_NAbitstr;
 ev_multi_str MAX_NObitstr;
 ev_multi_str AVG_NAbitstr;
 ev_multi_str AVG_NObitstr;
 boolean resltCNTNA = FALSE;
 boolean resltCNTNO = FALSE; 
 boolean resltMINNA = FALSE; 
 boolean resltMINNO = FALSE; 
 boolean resltMAXNA = FALSE; 
 boolean resltMAXNO = FALSE; 
 boolean resltAVGNA = FALSE; 
 boolean resltAVGNO = FALSE; 
 EV_String PatName("");

 if ((SRNum == TR_NO_INT) || (NANum == TR_NO_INT) || (NONum == TR_NO_INT)) {
   EVm_error("TISmartReflex::ERROR - Please enter valid SRNum, NANum or NONum integer value.\n", __FILE__, __LINE__);
   return PARAM_FAIL;
 }
 else { 
   PatName.sprintf("SR%d_NA%d_NO%d", SRNum, NANum, NONum);
 }     

 if (VoltageSweep == TRUE) {
   if ((StopV == TR_NO_FLOAT) || (StepV == TR_NO_FLOAT)) {
      EVm_error("TISmartReflex::ERROR - Please provide the valid Stop Voltage and Step Voltage.\n", __FILE__, __LINE__);
      return PARAM_FAIL;
   }     
 }    

 ev_multi_float VDDLevelObjVal = 0.0;
 float i_range = 0.0;
 float i_limit = 0.0;
 float delay = 0.0;
 ev_RTLS_on_off state = APPLY;
   
 get_voltage_ps(VddPin, VDDLevelObjVal, i_range, i_limit, state, delay);

 float voltcntr = SRVddVolt;

 if (VoltageSweep == FALSE) {

     boolean resltCNTNA = DataCapture(PatternThrd, voltcntr, VddPin, OutPin, "Count_NA",     CNT_NAbitstr, CNT_NA);
     boolean resltCNTNO = DataCapture(PatternThrd, voltcntr, VddPin, OutPin, "Count_NO",     CNT_NObitstr, CNT_NO);
     boolean resltMINNA = DataCapture(PatternThrd, voltcntr, VddPin, OutPin, "Count_MIN_NA", MIN_NAbitstr, MIN_NA);
     boolean resltMINNO = DataCapture(PatternThrd, voltcntr, VddPin, OutPin, "Count_MIN_NO", MIN_NObitstr, MIN_NO);
     boolean resltMAXNA = DataCapture(PatternThrd, voltcntr, VddPin, OutPin, "Count_MAX_NA", MAX_NAbitstr, MAX_NA);
     boolean resltMAXNO = DataCapture(PatternThrd, voltcntr, VddPin, OutPin, "Count_MAX_NO", MAX_NObitstr, MAX_NO);
     boolean resltAVGNA = DataCapture(PatternThrd, voltcntr, VddPin, OutPin, "Count_AVG_NA", AVG_NAbitstr, AVG_NA);
     boolean resltAVGNO = DataCapture(PatternThrd, voltcntr, VddPin, OutPin, "Count_AVG_NO", AVG_NObitstr, AVG_NO);

     if ((!resltCNTNA) || (!resltCNTNA) || (!resltCNTNA) || (!resltCNTNA) ||  
         (!resltCNTNA) || (!resltCNTNA) || (!resltCNTNA) || (!resltCNTNA)) 
         MF_result = FAIL;           

     OutputData(PatName, voltcntr, Datalog, TWDatalog,
                CNT_NA, CNT_NO, MIN_NA, MIN_NO,
                MAX_NA, MAX_NO, AVG_NA, AVG_NO,
                CNT_NAbitstr, CNT_NObitstr, MIN_NAbitstr, MIN_NObitstr,
                MAX_NAbitstr, MAX_NObitstr, AVG_NAbitstr, AVG_NObitstr);

 } // (VoltageSweep == FALSE)
 else { // (VoltageSweep == TRUE)
   while (voltcntr >= StopV) {
     CNT_NA = 0;
     CNT_NO = 0;
     MIN_NA = 0;
     MIN_NO = 0;
     MAX_NA = 0;
     MAX_NO = 0;
     AVG_NA = 0;
     AVG_NO = 0;

     boolean resltCNTNA = DataCapture(PatternThrd, voltcntr, VddPin, OutPin, "Count_NA",     CNT_NAbitstr, CNT_NA);
     boolean resltCNTNO = DataCapture(PatternThrd, voltcntr, VddPin, OutPin, "Count_NO",     CNT_NObitstr, CNT_NO);
     boolean resltMINNA = DataCapture(PatternThrd, voltcntr, VddPin, OutPin, "Count_MIN_NA", MIN_NAbitstr, MIN_NA);
     boolean resltMINNO = DataCapture(PatternThrd, voltcntr, VddPin, OutPin, "Count_MIN_NO", MIN_NObitstr, MIN_NO);
     boolean resltMAXNA = DataCapture(PatternThrd, voltcntr, VddPin, OutPin, "Count_MAX_NA", MAX_NAbitstr, MAX_NA);
     boolean resltMAXNO = DataCapture(PatternThrd, voltcntr, VddPin, OutPin, "Count_MAX_NO", MAX_NObitstr, MAX_NO);
     boolean resltAVGNA = DataCapture(PatternThrd, voltcntr, VddPin, OutPin, "Count_AVG_NA", AVG_NAbitstr, AVG_NA);
     boolean resltAVGNO = DataCapture(PatternThrd, voltcntr, VddPin, OutPin, "Count_AVG_NO", AVG_NObitstr, AVG_NO);

     if ((!resltCNTNA) || (!resltCNTNA) || (!resltCNTNA) || (!resltCNTNA) ||  
         (!resltCNTNA) || (!resltCNTNA) || (!resltCNTNA) || (!resltCNTNA)) 
       MF_result = FAIL;           

     OutputData(PatName, voltcntr, Datalog, TWDatalog, 
                CNT_NA, CNT_NO, MIN_NA, MIN_NO,
                MAX_NA, MAX_NO, AVG_NA, AVG_NO,
                CNT_NAbitstr, CNT_NObitstr, MIN_NAbitstr, MIN_NObitstr,
                MAX_NAbitstr, MAX_NObitstr, AVG_NAbitstr, AVG_NObitstr);
     voltcntr = voltcntr - StepV;

   } // end while loop
 } // end else

 if(!SetSupply(VddPin, VDDLevelObjVal)) return FALSE;

 //----- Successful completion:
 EVm_MF_conclusion();
 return(MF_result);

} // TISmartReflex::Execute


//############################################################## ParamCheck
//#                                                                       #
//#  Parameter check function, to check integrity of user inputs.         #
//#                                                                       #
//#########################################################################
boolean TISmartReflex::ParamCheck(void) {

   if (SRNum == TR_NO_INT) {
     EVm_error("TISmartReflex::ERROR - Please enter valid SRNum integer value.\n", __FILE__, __LINE__);
     return FALSE;
   }

   if (NANum == TR_NO_INT) {
     EVm_error("TISmartReflex::ERROR - Please enter valid NANum integer value.\n", __FILE__, __LINE__);
     return FALSE;
   }

   if (NONum == TR_NO_INT) {
     EVm_error("TISmartReflex::ERROR - Please enter valid NONum integer value.\n", __FILE__, __LINE__);
     return FALSE;
   }

   if (PatternThrd == TR_NO_INT) { 
        EVm_error("TISmartReflex::ERROR - PatternThrd argument is empty.\n"
                  "  Make sure you enter a valid thread.\n", __FILE__, __LINE__);
        return (FALSE);  
   }
   else {
   
       if ((PatternThrd > 8192) || (PatternThrd < 0)) {
          EVm_error("TISmartReflex::ERROR - Invalid PatternThrd Argument.\n"
                    " Please enter a valid PatternThrd index from the pattern sequence.\n", __FILE__, __LINE__);
          return (FALSE);  
       }   
   }

   if (OutPin.NumPins() != 1) {
        EVm_error("TISmartReflex::ERROR - Need to specify at only one pin for OutPin argument.\n", __FILE__, __LINE__);
        return (FALSE);     
   }   

   if ( !(VddPin.Valid()) ) {
        EVm_error("TISmartReflex::ERROR - Please provide valid pin or pingroup for VddPin argument.\n", __FILE__, __LINE__);
        return (FALSE);     
   }

   if (SRVddVolt == TR_NO_FLOAT) {
	    EVm_error("TISmartReflex::ERROR - Please provide the SR Module power supply value.\n", __FILE__, __LINE__);
        return (FALSE);     
   }    

   if (VoltageSweep == TRUE) {
       if ((StopV == TR_NO_FLOAT) || (StepV == TR_NO_FLOAT)) {
	    EVm_error("TISmartReflex::ERROR - Please provide the valid Stop Voltage and Step Voltage.\n", __FILE__, __LINE__);
        return (FALSE);
       }     
   }    

   return(TRUE);
    
} // TISmartReflex::ParamCheck

//############################################################# CompileDate
//#                                                                       #
//#  The compile time stamp routine.  This function SHOULD not be modfied.#
//#                                                                       #
//#########################################################################
const char* TISmartReflex::CompileDate(void) {
    return( __DATE__ " " __TIME__ );
} // TISmartReflex::CompileDate


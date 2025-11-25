/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIROTest.cxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:39
        PREVIOUS DELTA  : 04/29/10 17:44:19
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIROTest.cxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/
            
/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIROTest.cxx                     ***/
/***                                                                 ***/
/***  This routine is supported by enVision R15.x.x OS and later     ***/
/***  TESTER MODEL: LTX FUSION VX250/VX500/VX4/EX                    ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     04/29/10    First release of TIROTest            ***/
/***********************************************************************/

// IMPORT LIBRARIES ************************************************************

#include "TIROTest.hxx"
#include "TIROTest.mid"
#include <evc_RunTime.hxx>
#include <evc_Objects.hxx>
#include <TIPattern.hxx>
#include "tm_globals.hxx"
#include "EV_FlexPath.hxx"
#include <etic/EVe_TestPatterns.hxx>
#include <etic/EVe_PinTypeMix.hxx>
#include <etic/EVe_ExecutePatterns.hxx>
#include <etic/EVe_UpdateVectors.hxx>
#include <etic/EVe_CaptureFails.hxx>
#include <PatternLabels.hxx>
#include <PSeq.hxx>
#include <TIPattern.hxx>
#include <evc_Objects.hxx>
#include "TWPDLGlobals.hxx"
#include "TWPDLexterns.hxx"

char ErrStr[1024] = "";
#define DefRowInThread 0
#define BUFSIZE  256

//---------------------- Begin Local Functions ----------------------------------------

static int ReadGlobSpec(const char * Flag, char * OutputStr ) {
   char ExprToRecieve[BUFSIZE];
   double result = 0.0;
   if (!TR_SymbolExists(Flag)) {
      strcpy(OutputStr, "0");
      return (int)0.0;
   }   
   else if (InstantExpr((const char *)Flag, EXPR_ANY, result, ExprToRecieve, BUFSIZE)) {
       if( strcmp(ExprToRecieve, "???") == 0 || strcmp(ExprToRecieve, "") == 0 )
          strcpy(OutputStr, "0");
       else
          strcpy(OutputStr, ExprToRecieve);
       return (int)result;
   }
   else {
      strcpy(OutputStr, "0");
      return (int)0.0;
   }
}

static double ReadGlobSpecFloat(const char *Flag) {
    char ExprToRecieve[BUFSIZE];
    double result = 0.0;

    if (InstantExpr((const char *)Flag, EXPR_ANY, result, ExprToRecieve, BUFSIZE)) {
       return result;
    }
    else return (int)-1.0;
}

boolean  UpdateVectors(EV_String InputStr, int ThreadToUpdate, 
                       int32 RowInThread, evc_Pgid Pin, EV_Plid LabelName) {

  //Check Args 
  if ((ThreadToUpdate < 0) || (ThreadToUpdate > EVt_NUMBER_OF_PATTERN_STOPS)) 
    return FALSE;
  if ( !(Pin.Valid()) )
    return FALSE;


  ev_SiteInfo EnabledSites = EV_CURTP->GetActiveSites();
  ev_SiteIterator Iter (EnabledSites);
  ev_SiteNumber   site;
  ev_multi_int BitsUpdated = -1;
  EV_Pgid InPin(Pin);
  ev_multi_boolean retval;

  for (site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {

    if (InputStr.isEmpty()) {
      sprintf(ErrStr,"UpdateVectors::ERROR - Site %: Enter an Input_string using the valid input \n"
                     "alias characters 'L' and 'H' used in this load pattern.\n", site);
      EVm_error(ErrStr, __FILE__, __LINE__);
      return FALSE; 
    }

    int32 len = strlen(InputStr.getSafeString());

    retval[site] = ev_update_vectors(ThreadToUpdate, InputStr, LabelName, InPin, BitsUpdated[site]);

    if (EVt_CONNECTED_TO_TESTER) {
      if (retval[site] == FALSE) { 
        sprintf(ErrStr,"UpdateVectors::ERROR - ev_update_vectors modified %d bits "
                       "in pattern thread %d. This should be equal to length of input data %d.\n"
                       "Input data was %s\n", BitsUpdated[site], ThreadToUpdate, 
                        InputStr.length(), InputStr.getSafeString()); 
        EVm_error(ErrStr, __FILE__, __LINE__);
        return FALSE;
      }
    }
     
  } // end site loop
  
  return TRUE;
}


boolean CaptureFails(int ThreadNum, EV_Plid LabelName, evc_Pgid Pin, int32 MaxBit, 
                     ev_multi_evc_ArrayId &OutputArray) {

  if (Pin.NumPins() != 1) 
    return FALSE;


  EV_Pgid OutPin(Pin);
  ev_multi_evc_ArrayId MyData;
  int32 numexecs = 1;
  ev_multi_int32 nfails = 0;
  EV_String PatternName;
  EVe_CaptureFails::CFailPacking pack = EVe_CaptureFails::ByPin;  

  int32 startcycle = LabelName.Cycles();

  if (capture_all_cycles(OutPin, ThreadNum, numexecs, pack, startcycle, MaxBit, nfails, &MyData) < 0) {
    EVm_error("Call to capture_all_cycles etic failed.\n", __FILE__, __LINE__);
    return(FAIL);
  }
   
  ev_SiteIterator iter(&EVs_ACTIVE_SITES); 
  for (ev_SiteNumber Site = iter.Start(); !iter.Done(); Site = iter.Next()) {

    int len = ( &MyData != NULL) ? MyData.GetNumPoints () : 0; 
    ev_ArrayInt *data = ( &MyData!= NULL) ? MyData.GetIntArray (Site) : NULL;

    if (len == 0 || data == NULL) {
      EVm_error("CaptureFails:: Length of returned data OR the returned data is empty.\n", __FILE__, __LINE__);
      return(FALSE);
    }
    
    //Copy the data into an array       
    for (int32 pin = 0; pin < Pin.NumPins(); pin++) {
      int32 NumWordsPerPin = (MaxBit + 31) >> 5;
      for (int32 word = 0; word < NumWordsPerPin; word++) {
        for (int32 bit_cntr = 0; (bit_cntr < 32) && (((word << 5)+ bit_cntr) < MaxBit); bit_cntr++) {
          if ((data[(pin * NumWordsPerPin) + word]) & (0x80000000 >> bit_cntr)) 
               OutputArray.SetIntValue(1, bit_cntr+(word*32), Site);
     	  else OutputArray.SetIntValue(0, bit_cntr+(word*32), Site);
        } // end bit_cntr
      } // end word loop
    } // end pin loop

    if (!EVt_CONNECTED_TO_TESTER) {   //Use for values in simulation 
      for (int tempbit = 0; tempbit < MaxBit; tempbit++) {
    	  if (Site == 1) { // 01101110000001100101010100011110-11011010100001100010110100110011 
    	     if ((tempbit == 0)  || (tempbit == 1)  || (tempbit == 4)  || (tempbit == 5)  || (tempbit == 8)
    		  || (tempbit == 10) || (tempbit == 11) || (tempbit == 13) || (tempbit == 17) || (tempbit == 18)
    		  || (tempbit == 23) || (tempbit == 25) || (tempbit == 27) || (tempbit == 28) || (tempbit == 30)
    		  || (tempbit == 31) || (tempbit == 33) || (tempbit == 34) || (tempbit == 35) || (tempbit == 36)
    		  || (tempbit == 40) || (tempbit == 42) || (tempbit == 44) || (tempbit == 46) || (tempbit == 49)
    		  || (tempbit == 50) || (tempbit == 57) || (tempbit == 58) || (tempbit == 59) || (tempbit == 61)
    		  || (tempbit == 62) || (tempbit == 63) || (tempbit == 65))  
    		      OutputArray.SetIntValue(1, tempbit, Site);
    	     else OutputArray.SetIntValue(0, tempbit, Site);	
    	  }
    	  else { // 00100100110001001010001011010010-01010110010000100110001111011111
    	     if ((tempbit == 2)  || (tempbit == 5)  || (tempbit == 8)  || (tempbit == 9)  || (tempbit == 13)
    		  || (tempbit == 16) || (tempbit == 18) || (tempbit == 22) || (tempbit == 24) || (tempbit == 25)
    		  || (tempbit == 27) || (tempbit == 30) || (tempbit == 33) || (tempbit == 35) || (tempbit == 37)
    		  || (tempbit == 38) || (tempbit == 41) || (tempbit == 46) || (tempbit == 49) || (tempbit == 50)
    		  || (tempbit == 54) || (tempbit == 55) || (tempbit == 56) || (tempbit == 57) || (tempbit == 59)
    		  || (tempbit == 60) || (tempbit == 61) || (tempbit == 62) || (tempbit == 63))
    		      OutputArray.SetIntValue(1,tempbit,Site);
    	     else OutputArray.SetIntValue(0,tempbit,Site);
    	  } 
      }
    } // end if (!EVt_CONNECTED_TO_TESTER)

  } // end Site loop

  return TRUE;

} 

boolean TWPDLRingOscData( char* Osc1_Var, char* Osc2_Var,  
                          EV_Float Osc1_Freq, EV_Float Osc2_Freq, 
                          const char* Units, ev_SiteNumber site ) {

  int rowindexoffset = (int) lastTWDataType;       

  evc_Log ControlLog (TWPDLControlName, TRUE);   
  TWPDLControlData = &ControlLog;

  evc_Log Log (TWPDLRecordName, TRUE);	         
  TWPDLData = &Log;

  if (TWPDLData->GetMaxColumnIndex() >= evLogDataValue) {                      
    if (atoi(EV_NS(TWPDLControlData->GetValue(evLogDataValue, TWMinimumData+rowindexoffset, site))) == 1) { 
      int N = 0;
      boolean r[32];
        
      r[N++] = LogData(TWPDLData, Osc1_Var, Osc1_Freq, TWMinimumData, Units, site);
      r[N++] = LogData(TWPDLData, Osc2_Var, Osc2_Freq, TWMinimumData, Units, site);

    }
  }

  return TRUE;

} // end TWPDLRingOscData 

//---------------------- End Local Functions ----------------------------------------

//################################################################# Execute
//#  This is the actual main TestMethod function, where execution starts  #
//#########################################################################
ev_multi_int32 TIROTest::Execute() {

Region_Timer rt("TIROTest::Execute", __FILE__, __LINE__, 0);
TIROTest_ARGUMENT_ARRAYS;
ev_TM_LocalContext Globals;
ev_multi_int32 TM_result = PASS;

EV_TMData ColIter(this, number_of_columns, Test_enable_arg, Test_pins_arg, Pattern_index_arg,
                  Analysis_pins_arg, Log_enable_arg, Simulate_results_arg, Characterization_pins_arg, 
                  Independent_axis_arg, Characterization_pins_1_arg, Independent_axis_1_arg, 
                  Characterization_pins_2_arg, Independent_axis_2_arg, Characterization_pins_3_arg, 
                  Independent_axis_3_arg, Characterization_pins_4_arg, Independent_axis_4_arg,
                  TM_FUNCTIONAL, "TIROTest", __FILE__, __LINE__, Test_result_arg, &TM_result);

//############## Execute the loop through each column...

  char OutStr[BUFSIZE] = "";
  boolean TIScreenPrint = ReadGlobSpec("TIScreenPrint", OutStr); 

  if (TIScreenPrint) printf("\n"); 

  for (Globals.Column = ColIter.Start(); !ColIter.Done(); Globals.Column = ColIter.Next()) {

    Region_Timer rt1("TIROTest::Execute -- Column Loop", __FILE__, __LINE__, 0);

    if (Check_for_reset(&TM_result)) continue;

    ev_SiteIterator Site_loop(&EV_CURTP->GetActiveSites());
    ev_SiteInfo present_sites = EV_CURTP->GetActiveSites();
    int32 *Word = new int32[Max_Count_Bits_arg[Globals.Column]];

    if (Test_enable_arg[Globals.Column][Site_loop.Start()] != FLOW_ONLY) {
//----- Change pattern return result, if in simulator:
      if (!evc_RunTime::ConnectedToTester())
        EVt_force_simulation_result(Simulator_measurement_arg[Globals.Column], EVt_FUNCTIONAL_REG);
      } // End of if (Test_enable_arg...

      TM_result = PASS;  // Initialize variable
      ev_multi_evc_ArrayId OutputArray;
      OutputArray.SetNumPoints(Max_Count_Bits_arg[Globals.Column]);
      
      boolean DIV_Select_UpdateRslt = UpdateVectors(DIV_Select_Str_arg[Globals.Column], Pattern_index_arg[Globals.Column], DefRowInThread, 
                                         Input_pin_arg[Globals.Column], DIV_Select_Label_arg[Globals.Column]);
      if (!DIV_Select_UpdateRslt)  {
          printf("\n\nUNSUCCESSFULLY in Updating Load Pattern with string from DIV_Select_Str argument.\n");
          TM_result = FAIL; 
          return(TM_result);
      }

      boolean Down_Cntr_UpdateRslt = UpdateVectors(Down_Cntr_Str_arg[Globals.Column], Pattern_index_arg[Globals.Column], DefRowInThread, 
                                         Input_pin_arg[Globals.Column], Down_Cntr_Label_arg[Globals.Column]);
      if (!Down_Cntr_UpdateRslt)  {
          printf("\n\nUNSUCCESSFULLY in Updating Load Pattern with string from Down_Cntr_Str argument.\n");
          TM_result = FAIL; 
          return(TM_result);
      }

      boolean R01_Select_UpdateRslt = UpdateVectors(R01_Select_Str_arg[Globals.Column], Pattern_index_arg[Globals.Column], DefRowInThread, 
                                         Input_pin_arg[Globals.Column], R01_Select_Label_arg[Globals.Column]);
      if (!R01_Select_UpdateRslt)  {
          printf("\n\nUNSUCCESSFULLY in Updating Load Pattern with string from R01_Select_Str argument.\n");
          TM_result = FAIL; 
          return(TM_result);
      }

      boolean R02_Select_UpdateRslt = UpdateVectors(R02_Select_Str_arg[Globals.Column], Pattern_index_arg[Globals.Column], DefRowInThread, 
                                         Input_pin_arg[Globals.Column], R02_Select_Label_arg[Globals.Column]);
      if (!R02_Select_UpdateRslt)  {
          printf("\n\nUNSUCCESSFULLY in Updating Load Pattern with string from R02_Select_Str argument.\n");
          TM_result = FAIL; 
          return(TM_result);
      }

      boolean IRO_Select_UpdateRslt = UpdateVectors(IRO_Select_Str_arg[Globals.Column], Pattern_index_arg[Globals.Column], DefRowInThread, 
                                         Input_pin_arg[Globals.Column], IRO_Select_Label_arg[Globals.Column]);
      if (!IRO_Select_UpdateRslt)  {
          printf("\n\nUNSUCCESSFULLY in Updating Load Pattern with string from IRO_Select_Str argument.\n");
          TM_result = FAIL; 
          return(TM_result);
      }

      boolean Osc_Enable_UpdateRslt = UpdateVectors(Osc_Enable_Str_arg[Globals.Column], Pattern_index_arg[Globals.Column], DefRowInThread, 
                                         Input_pin_arg[Globals.Column], Osc_Enable_Label_arg[Globals.Column]);
      if (!Osc_Enable_UpdateRslt)  {
          printf("\n\nUNSUCCESSFULLY in Updating Load Pattern with string from Osc_Enable_Str argument.\n");
          TM_result = FAIL; 
          return(TM_result);
      }

      
      execute_patterns(Pattern_index_arg[Globals.Column], TRUE, "Step to failing vector", __FILE__, __LINE__);

      boolean CaptureRslt = CaptureFails(Pattern_index_arg[Globals.Column], RO_Cntr_Label_arg[Globals.Column], 
                                         Output_pin_arg[Globals.Column], Max_Count_Bits_arg[Globals.Column], OutputArray);
      if (!CaptureRslt)  {
          printf("\n\nUnable to capture data from Pattern at RO_Cntr_Label.\n");
          TM_result = FAIL; 
          return(TM_result);
      }

      if (TIScreenPrint) printf("\n"); 

      for (ev_SiteNumber active_site = Site_loop.Start(); !Site_loop.Done(); active_site = Site_loop.Next()) {

         if (Execute_sites_serially_arg[Globals.Column])
           set_active_sites(active_site, __FILE__, __LINE__, "Execute_sites_serially");
         Execute_levels_if_selected(Levels_setup_arg[Globals.Column], Globals.Column);
         Execute_microflow_if_default(&TM_result, Micro_flow_sequence_arg, Test_enable_arg, Globals.Column, active_site,__FILE__, __LINE__);
         if (Test_enable_arg[Globals.Column][active_site] != FLOW_ONLY) {
//----- Mask pins not under test:
           evc_RunTime::MaskUntestedPins(Test_pins_arg[Globals.Column]);
           Execute_microflow_if_setup(&TM_result, Micro_flow_sequence_arg, Test_enable_arg, Globals.Column, active_site,__FILE__, __LINE__);
           Execute_microflow_if_preset(&TM_result, Micro_flow_sequence_arg, Test_enable_arg, Globals.Column, active_site,__FILE__, __LINE__);

//&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&& START ACTUAL TEST:
         // Initialize output arguments 
         DIV_Select_Value_arg[Globals.Column][active_site] = 0;
         Down_Cntr_Value_arg[Globals.Column][active_site] = 0;
         RO_OutStr_arg[Globals.Column][active_site] = "";
         RO1_Cntr_Str_arg[Globals.Column][active_site] = "";
         RO1_Value_arg[Globals.Column][active_site] = 0;
         RO1_Value_arg[Globals.Column][active_site] = 0;
	 Osc1_Freq_arg[Globals.Column][active_site] = 0.0;
         RO2_Cntr_Str_arg[Globals.Column][active_site] = "";	 
         RO2_Value_arg[Globals.Column][active_site] = 0;
	 Osc2_Freq_arg[Globals.Column][active_site] = 0.0;
	 
         // extract counter data from the integer array OutputArray
         int bit_cntr = 0;         
         EV_String tmp_str("");
         char temp_reg_str[2] = "";
         int dbit = 0;
        
         for (bit_cntr = 0; bit_cntr < Max_Count_Bits_arg[Globals.Column]; bit_cntr++) {
            strcpy(temp_reg_str, "");
            dbit = (int)OutputArray.GetFloatValue(bit_cntr, active_site);
            if (( dbit == 0 ) || ( dbit == 1 )) {
               Word[bit_cntr] = dbit;
               sprintf(temp_reg_str, "%d", dbit);
            }
            else {
               printf("dbit is too big...<%d\t%x>\n",dbit,dbit);
               dbit = 0;
               Word[bit_cntr] = dbit;
               sprintf(temp_reg_str, "%d", dbit);
            }
            RO_OutStr_arg[Globals.Column][active_site].concatSprintf("%s", temp_reg_str);
         }


         int RO2_cntr_start = (int)RO_Bits_Addr_arg[Globals.Column].GetDisplayValue(0,1);
         int RO2_cntr_numbits = (int)RO_Bits_Addr_arg[Globals.Column].GetDisplayValue(1,1);
         int RO1_cntr_start = (int)RO_Bits_Addr_arg[Globals.Column].GetDisplayValue(2,1);
         int RO1_cntr_numbits = (int)RO_Bits_Addr_arg[Globals.Column].GetDisplayValue(3,1);
         int ii = 0;
         int DIV_Select_str_len = DIV_Select_Str_arg[Globals.Column].length();
         int Down_Cntr_Str_len = Down_Cntr_Str_arg[Globals.Column].length();
         float pulsewidth = ReadGlobSpecFloat("tper");
	 int DIV_Value_tmp = 0;
          
         for (bit_cntr = 0; bit_cntr < DIV_Select_str_len; bit_cntr++) {
             if (DIV_Select_Str_arg[Globals.Column][bit_cntr] == 'H') 
                   dbit = 1; 
             else  dbit = 0;
             DIV_Value_tmp = DIV_Value_tmp*2 + dbit;
         }
         DIV_Select_Value_arg[Globals.Column][active_site] = (int)(pow(2.0, DIV_Value_tmp))*2;


         for (bit_cntr = 0; bit_cntr < Down_Cntr_Str_len; bit_cntr++) {
             if (Down_Cntr_Str_arg[Globals.Column][bit_cntr] == 'H') 
                   dbit = 1; 
             else  dbit = 0;
             Down_Cntr_Value_arg[Globals.Column][active_site] = Down_Cntr_Value_arg[Globals.Column][active_site]*2 + dbit;
         }

         // Calculate RO2 counter
         tmp_str = RO_OutStr_arg[Globals.Column][active_site];
         tmp_str.removeHead(RO2_cntr_start);
         tmp_str.truncate(RO2_cntr_numbits);
         RO2_Cntr_Str_arg[Globals.Column][active_site] = tmp_str;

         for (bit_cntr = RO2_cntr_start; ii < RO2_cntr_numbits; bit_cntr++, ii++) {
             RO2_Value_arg[Globals.Column][active_site] = RO2_Value_arg[Globals.Column][active_site]*2 + Word[bit_cntr];
         }
         Osc2_Freq_arg[Globals.Column][active_site] = ((RO2_Value_arg[Globals.Column][active_site]* DIV_Select_Value_arg[Globals.Column][active_site])/(Down_Cntr_Value_arg[Globals.Column][active_site]*pulsewidth))/ pow(10.0,6.0);

         // Calculate RO1 counter
         tmp_str = RO_OutStr_arg[Globals.Column][active_site];
         tmp_str.removeHead(RO1_cntr_start);
         tmp_str.truncate(RO1_cntr_numbits);
         RO1_Cntr_Str_arg[Globals.Column][active_site] = tmp_str;

         ii = 0;
         for (bit_cntr = RO1_cntr_start; ii < RO1_cntr_numbits; bit_cntr++, ii++) {
             RO1_Value_arg[Globals.Column][active_site] = RO1_Value_arg[Globals.Column][active_site]*2 + Word[bit_cntr];
         }
         Osc1_Freq_arg[Globals.Column][active_site] = ((RO1_Value_arg[Globals.Column][active_site]* DIV_Select_Value_arg[Globals.Column][active_site])/(Down_Cntr_Value_arg[Globals.Column][active_site]*pulsewidth))/ pow(10.0,6.0);
         

         if (TIScreenPrint) {
            printf("\n\nSite %d:\n", active_site); 
            printf("    R01_Select_Str: %s\n", R01_Select_Str_arg[Globals.Column].getSafeString()); 
            printf("    R02_Select_Str: %s\n", R02_Select_Str_arg[Globals.Column].getSafeString()); 
            printf("    IRO_Select_Str: %s\n", IRO_Select_Str_arg[Globals.Column].getSafeString()); 
            printf("    Osc_Enable_Str: %s\n", Osc_Enable_Str_arg[Globals.Column].getSafeString()); 
            printf("    DIV_Select_Str: %s\n", DIV_Select_Str_arg[Globals.Column].getSafeString()); 
            printf("    Down_Cntr_Str : %s\n", Down_Cntr_Str_arg[Globals.Column].getSafeString()); 
            printf("    DIV_Select_Value: %d\n", DIV_Select_Value_arg[Globals.Column][active_site]); 
            printf("    Down_Cntr_Value: %d\n", Down_Cntr_Value_arg[Globals.Column][active_site]); 
            printf("    pulsewidth: %E Sec\n", pulsewidth); 
            printf("    RO_OutStr_arg: %s\n", RO_OutStr_arg[Globals.Column][active_site].getSafeString()); 
            printf("    RO1_Cntr_Str: %s\n", RO1_Cntr_Str_arg[Globals.Column][active_site].getSafeString()); 
            printf("    RO1_Value: %d\n", RO1_Value_arg[Globals.Column][active_site]); 
            printf("    Osc1_Freq: %E MHz\n", Osc1_Freq_arg[Globals.Column][active_site]); 
            printf("    RO2_Cntr_Str: %s\n", RO2_Cntr_Str_arg[Globals.Column][active_site].getSafeString()); 
            printf("    RO2_Value: %d\n", RO2_Value_arg[Globals.Column][active_site]); 
            printf("    Osc2_Freq: %E MHz\n", Osc2_Freq_arg[Globals.Column][active_site]); 
         } // end if (TIScreenPrint)
         
         // Send data to testware
         TWPDLRingOscData( (char*)Osc1_TWVar_arg[Globals.Column].getSafeString(), (char*)Osc2_TWVar_arg[Globals.Column].getSafeString(),
                            Osc1_Freq_arg[Globals.Column][active_site], Osc2_Freq_arg[Globals.Column][active_site],
                            "MHz", active_site);

         if ((High_limit_arg[Globals.Column][active_site] == TR_NO_FLOAT) || (Low_limit_arg[Globals.Column][active_site] == TR_NO_FLOAT)) {
	     TM_result[active_site] = PASS;
	 }
         else { // if High_limit_arg & Low_limit_arg are NOT defined
	   if ((Osc1_Freq_arg[Globals.Column][active_site] > High_limit_arg[Globals.Column][active_site]) 
              || (Osc1_Freq_arg[Globals.Column][active_site] < Low_limit_arg[Globals.Column][active_site])
	      || (Osc2_Freq_arg[Globals.Column][active_site] > High_limit_arg[Globals.Column][active_site])
	      || (Osc2_Freq_arg[Globals.Column][active_site] < Low_limit_arg[Globals.Column][active_site]) ) {
                 TM_result[active_site] = FAIL;
           }
           else  TM_result[active_site] = PASS;
	 } // end High_limit_arg & Low_limit_arg are NOT defined

//&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&& END ACTUAL TEST.

           Execute_microflow_if_measure(&TM_result, Micro_flow_sequence_arg, Test_enable_arg, Globals.Column, active_site,__FILE__, __LINE__);
//############## Perform Log operations, if selected...
           if ((!Execute_sites_serially_arg[Globals.Column] || active_site == EV_CURTP->GetDisplayableSite()) 
              && EVt_log_this_column(Globals.Column, __FILE__, __LINE__)) {
             set_active_sites(EV_CURTP->GetDisplayableSite(), __FILE__, __LINE__, "TIROTest_log");
             if (!EVt_func_to_log_tool(Test_pins_arg, TM_result, Globals.Column, __FILE__, __LINE__)) {
               Update_TM_result(&TM_result, PARAM_FAIL);
               break;
             }
             set_active_sites(present_sites, __FILE__, __LINE__, "Reset sites");
           }
           
//############## Perform characterization, if selected...
           if ((Characterization_enable_arg[Globals.Column] || Characterization_enable_1_arg[Globals.Column] 
                || Characterization_enable_2_arg[Globals.Column] || Characterization_enable_3_arg[Globals.Column] 
                || Characterization_enable_4_arg[Globals.Column])
                && !EVt_two_axis_char(Characterization_enable_arg[Globals.Column], Acquisition_method_arg[Globals.Column],   
                Micro_flow_control_arg[Globals.Column], (EVO_Axis*)Dependent_axis_arg[Globals.Column],
                Characterization_enable_1_arg[Globals.Column], Acquisition_method_1_arg[Globals.Column], 
                Micro_flow_control_1_arg[Globals.Column], (EVO_Axis*)Dependent_axis_1_arg[Globals.Column],
                Characterization_enable_2_arg[Globals.Column], Acquisition_method_2_arg[Globals.Column], 
                Micro_flow_control_2_arg[Globals.Column], (EVO_Axis*)Dependent_axis_2_arg[Globals.Column],
                Characterization_enable_3_arg[Globals.Column], Acquisition_method_3_arg[Globals.Column], 
                Micro_flow_control_3_arg[Globals.Column], (EVO_Axis*)Dependent_axis_3_arg[Globals.Column],
                Characterization_enable_4_arg[Globals.Column], Acquisition_method_4_arg[Globals.Column], 
                Micro_flow_control_4_arg[Globals.Column], (EVO_Axis*)Dependent_axis_4_arg[Globals.Column],
                Characterize_by_pin_arg[Globals.Column]   ? EVt_CHAR_GROUP_AND_PER_PIN : EVt_CHAR_GROUP_ONLY,
                Characterize_by_pin_1_arg[Globals.Column] ? EVt_CHAR_GROUP_AND_PER_PIN : EVt_CHAR_GROUP_ONLY,
                Characterize_by_pin_2_arg[Globals.Column] ? EVt_CHAR_GROUP_AND_PER_PIN : EVt_CHAR_GROUP_ONLY,
                Characterize_by_pin_3_arg[Globals.Column] ? EVt_CHAR_GROUP_AND_PER_PIN : EVt_CHAR_GROUP_ONLY,
                Characterize_by_pin_4_arg[Globals.Column] ? EVt_CHAR_GROUP_AND_PER_PIN : EVt_CHAR_GROUP_ONLY, 
                Globals.Column, __FILE__, __LINE__)) {
                  Update_TM_result(&TM_result, PARAM_FAIL);
                  break;
           }

           Execute_microflow_if_at_end(&TM_result, Micro_flow_sequence_arg, Test_enable_arg, Globals.Column, active_site,__FILE__, __LINE__);

         } // If not FLOW_ONLY

         if (!Execute_sites_serially_arg[Globals.Column])
            break;


      } // end Site loop

      if (Execute_sites_serially_arg[Globals.Column])
        set_active_sites(present_sites, __FILE__, __LINE__, "Reset sites");

      delete [] Word;              

    } // ColIter loop

//----- Reset pattern result to TRUE, if in simulator:
    if (!evc_RunTime::ConnectedToTester())
       EVt_force_simulation_result(TRUE, EVt_FUNCTIONAL_REG);

    EVt_TM_conclusion();

    return(EVs_global_result);
} // End of TIROTest::Execute

//############################################################ RTParamCheck
//#  RunTime Parameter check function, to check integrity of user inputs. #
//#########################################################################
evm_ReturnValue TIROTest::RTParamCheck( boolean &result ) {
TIROTest_ARGUMENT_ARRAYS;
ev_TM_LocalContext Globals;
ev_multi_int32 TM_result = NO_TEST;
    result = TRUE;

EV_TMData ColIter(this, number_of_columns, Test_enable_arg, Test_pins_arg, Pattern_index_arg,
             Analysis_pins_arg, Log_enable_arg, Simulate_results_arg, Characterization_pins_arg, 
             Independent_axis_arg, Characterization_pins_1_arg, Independent_axis_1_arg, 
             Characterization_pins_2_arg, Independent_axis_2_arg, Characterization_pins_3_arg, 
             Independent_axis_3_arg, Characterization_pins_4_arg, Independent_axis_4_arg,
             TM_FUNCTIONAL, "TIROTest", __FILE__, __LINE__, Test_result_arg, &TM_result);

//############## Execute the loop through each column...
EV_TMPCheckIter PIter(ColIter);
    for (Globals.Column = PIter.Start(); !PIter.Done(); Globals.Column = PIter.Next()) {
ev_SiteIterator Site_loop(&EV_CURTP->GetActiveSites());
//----- Check additional errors, if enabled:
        if (Test_enable_arg[Globals.Column][Site_loop.Start()] != FLOW_ONLY
//----- Entry objects:
        && (EVt_No_PatSeq(Micro_flow_sequence_arg[Globals.Column], Globals.Column, __FILE__, __LINE__)
//----- Check pattern indexes:
        || EVt_invalid_pattern_index(Micro_flow_sequence_arg[Globals.Column] == NULL, Globals.Column, __FILE__, __LINE__)
//----- Check for Valid characterization dependent axis:
        || EVt_invalid_char_pairs(Characterization_enable_arg[Globals.Column], Acquisition_method_arg[Globals.Column], 
                                  Micro_flow_control_arg[Globals.Column], (EVO_Axis*)Dependent_axis_arg[Globals.Column], 
                                  Characterization_enable_1_arg[Globals.Column], Acquisition_method_1_arg[Globals.Column], 
                                  Micro_flow_control_1_arg[Globals.Column], (EVO_Axis*)Dependent_axis_1_arg[Globals.Column], 
                                  Characterization_enable_2_arg[Globals.Column], Acquisition_method_2_arg[Globals.Column], 
                                  Micro_flow_control_2_arg[Globals.Column], (EVO_Axis*)Dependent_axis_2_arg[Globals.Column], 
                                  Characterization_enable_3_arg[Globals.Column], Acquisition_method_3_arg[Globals.Column], 
                                  Micro_flow_control_3_arg[Globals.Column], (EVO_Axis*)Dependent_axis_3_arg[Globals.Column], 
                                  Characterization_enable_4_arg[Globals.Column], Acquisition_method_4_arg[Globals.Column], 
                                  Micro_flow_control_4_arg[Globals.Column], (EVO_Axis*)Dependent_axis_4_arg[Globals.Column], 
                                  Globals.Column, __FILE__, __LINE__))) {
            PIter.SetResult(PARAM_FAIL); // Global result is set here as well.
            result = FALSE;
        } // End of if (Test_enable_arg...
        else
            PIter.SetResult(NO_TEST);
    }
    TM_result = PIter.GetFinalResult(); // UnLoadColumns executes here as well.
    return(TM_result);
} // End of TIROTest::RTParamCheck

//############################################################## ParamCheck
//#  Parameter check function, to check integrity of user inputs.         #
//#########################################################################
boolean TIROTest::ParamCheck() {
TIROTest_ARGUMENT_ARRAYS;
ev_TM_LocalContext Globals;

EV_TMData ColIter(this, number_of_columns, Test_enable_arg, Test_pins_arg, Pattern_index_arg,
                  Analysis_pins_arg, Log_enable_arg, Simulate_results_arg, Characterization_pins_arg, 
                  Independent_axis_arg, Characterization_pins_1_arg, Independent_axis_1_arg, 
                  Characterization_pins_2_arg, Independent_axis_2_arg, Characterization_pins_3_arg, 
                  Independent_axis_3_arg, Characterization_pins_4_arg, Independent_axis_4_arg,
                  TM_FUNCTIONAL, "TIROTest", __FILE__, __LINE__, Test_result_arg, NULL);

    for (Globals.Column = ColIter.Start(); !ColIter.Done(); Globals.Column = ColIter.Next()) {
//----- Entry objects:
        if (EVt_No_PatSeq(Globals.Column, __FILE__, __LINE__)
//----- Check for correct pin types:
        || EVt_incorrect_pin_type(Test_pins_arg[Globals.Column], EVt_DUT_PINS, "Test_pins", Globals.Column, __FILE__, __LINE__)
        || EVt_incorrect_pin_type(Input_pin_arg[Globals.Column], EVt_DUT_PINS, "Input_pin", Globals.Column, __FILE__, __LINE__)
        || EVt_incorrect_pin_type(Output_pin_arg[Globals.Column], EVt_DUT_PINS, "Output_pin", Globals.Column, __FILE__, __LINE__)
//----- Verify Levels_input is of type Levels:
        || EVt_invalid_levels_object((Levels*)Levels_setup_arg[Globals.Column], Globals.Column, __FILE__, __LINE__)
//----- Check pattern indexes:
        || EVt_invalid_pattern_index(FALSE, Globals.Column, __FILE__, __LINE__)
//----- Check Device Analysis arguments:
        || EVt_invalid_analysis_arguments(EVt_DUT_PINS, Globals.Column, __FILE__, __LINE__, DUT_SETUP_FAIL, SEARCH_FAIL, TIME_OUT_FAIL, REPAIRABLE)
//----- Check Characterization arguments:
        || EVt_invalid_char_arguments(Characterization_enable_arg[Globals.Column], Characterization_enable_1_arg[Globals.Column], 
                                      Characterization_enable_2_arg[Globals.Column], Characterization_enable_3_arg[Globals.Column], 
                                      Characterization_enable_4_arg[Globals.Column], EVt_DUT_OR_POWER, Globals.Column, 
                                      __FILE__, __LINE__, FALSE))
            return(FALSE);
    } // ColIter loop

//----- Check Analysis argument across columns:
    if (EVt_invalid_device_tool_selection(__FILE__, __LINE__))
        return(FALSE);
    return(TRUE);
} // End of TIROTest::ParamCheck

//############################################################### MakeReady
//#  This function is executed at load time.                              #
//#########################################################################
void TIROTest::MakeReady(EVt_MethodStages stage) {
TIROTest_ARGUMENT_ARRAYS;

EV_TMData ColIter(this, number_of_columns, Test_enable_arg, Test_pins_arg, Pattern_index_arg, Analysis_pins_arg, Log_enable_arg, 
                  Simulate_results_arg, Characterization_pins_arg, Independent_axis_arg, Characterization_pins_1_arg, 
                  Independent_axis_1_arg, Characterization_pins_2_arg, Independent_axis_2_arg, Characterization_pins_3_arg, 
                  Independent_axis_3_arg, Characterization_pins_4_arg, Independent_axis_4_arg, TM_FUNCTIONAL, "TIROTest", 
                  __FILE__, __LINE__, Test_result_arg, NULL);
//############## Run common initialization routine:
    EVt_MakeReady_init(this, stage, Test_pins_arg, Levels_setup_arg, &ColIter);
} // End of TIROTest::MakeReady

//############################################################### CompileDate
//#  The compile time stamp routine.  This function SHOULD NOT be modified. #
//###########################################################################
const char* TIROTest::CompileDate() {
    return(__DATE__ " " __TIME__);
}

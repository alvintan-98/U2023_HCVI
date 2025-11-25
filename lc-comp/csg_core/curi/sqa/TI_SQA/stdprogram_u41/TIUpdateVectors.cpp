/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name: TIUpdateVectors.cpp               ***/
/***                    Description: TIUpdateVectors source file     ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/
#include <TIFuseFarmSupport.h>

char Errmsg[BIGBUFSIZE];
typedef int Threads;

//-----------------------Local Functions----------------------------------------

bool RunPat(Threads Pattern_index, bool Override_fails = true) {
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

bool  UpdateVectors( StringM InputStr, Threads ThreadToUpdate, int RowInThread, PinML InPin, StringS LabelName, bool datalog) 
{
  PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
  if ((ThreadToUpdate < 0) || (ThreadToUpdate > pattern_setup.GetNumberOfPatternBurst())) 
      return false;
  if (!InPin.Valid())
    return false;

  PatternBurst burst = pattern_setup.GetPatternBurst(ThreadToUpdate);
  Pattern Pat = burst.GetPattern(RowInThread);
  if(!Pat.Valid()){
     sprintf(Errmsg,"UpdateVectors::ERROR - Couldn't find pattern in row %d of thread %d and\n"
                          "in the current active pattern sequence", RowInThread, ThreadToUpdate);
     ERR.ReportError(ERR_GENERIC_CRITICAL, Errmsg, UTL_VOID, NO_SITES, UTL_VOID);
     return false;     
  }
  int LabelLocation = Pat.GetLabelLocation(LabelName);
  if(LabelLocation == -1){
     sprintf(Errmsg,"UpdateVectors::ERROR - Couldn't find label %s in the pattern %s\n"
                          "in row %d of thread %d in the current active pattern sequence.", 
                           (const char*)LabelName, (const char*)Pat.GetName(), RowInThread, ThreadToUpdate);
     ERR.ReportError(ERR_GENERIC_CRITICAL, Errmsg, UTL_VOID, NO_SITES, UTL_VOID);   
     return false; 
  }
  
  // Note : start label should be in format <pattern name>.<label>.
  StringS start_label;
  IO.Print(start_label, "%s%s%s", Pat.GetName(),(StringS)".", LabelName);
  
  StringML vec_data;
  //vec_data = "H" + "L" + "H" + "L" + "H" + "L" + "H" + "L" + "H" + "L"; // Each element represents one vector

  SiteIter site_iter = ActiveSites.Begin();
  SITE site;
  
  for (site_iter.Begin(); !site_iter.End(); site_iter++) { 
    site = site_iter.GetValue();
    for( int ii = 0; ii <  (int)(InputStr[site].Length()); ii++)
    {
      char buff[256];
      sprintf(buff,"%c", InputStr[site][ii]);
      StringS vecstr = buff;
      vec_data[site].PushBack(vecstr);
    }      
  }
  
  if(datalog) {
     printf("\n\n********************* Proceed to Update Vectors *********************\n"); 
  }

  //Call the Etic
/*cac
   UnsignedM BitsUpdated = DIGITAL.ModifyVectors( InPin, pattern_setup.GetPatternBurst(ThreadToUpdate).GetName(), start_label, vec_data ); 
  
  site_iter = ActiveSites.Begin();
  
  for (site_iter.Begin(); !site_iter.End(); site_iter++) { 
    site = site_iter.GetValue();        
    if (RunTime.ConnectedToTester()) {
       if (BitsUpdated[site] != (int)(InputStr[site].Length())) { 
        sprintf(Errmsg, "TIUpdateVectors::ERROR - ModifyVectors modified %d bits "
                        "in pattern for site %d. This should be equal to length of data input %d.\n",
			 (int)BitsUpdated[site], site, (int)InputStr[site].Length()); 
        ERR.ReportError(ERR_GENERIC_CRITICAL, Errmsg, UTL_VOID, site, UTL_VOID);
	return false;
      }
    }
  }
  return true;
cac */ 
  return false; //cac changed to false
}

TMResultM TIUpdateVectors(StringM InString, IntS LoadThrd, StringS StartLabel, PinML InPin, BoolS Datalog = false)
{
  TMResultM  MF_result = TM_PASS;
  PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
  
  if (!pattern_setup.Valid()) 
  {
    sprintf(Errmsg,"TIUpdateVectors::ERROR - PatternSetup entry object is not specified.\n\tIt is required to perform this test.\n");
    ERR.ReportError(ERR_INVALID_PARAMETER, Errmsg, UTL_VOID, NO_SITES, UTL_VOID);
    return(TM_PARAM_FAIL);
  }
  if ((LoadThrd == UTL_VOID) || (!pattern_setup.GetPatternBurst(LoadThrd).Valid()))
  {
    sprintf(Errmsg,"TIUpdateVectors::ERROR - Empty or Invalid Pattern index specified.\n\t Please specify a correct Pattern index.");
    ERR.ReportError(ERR_INVALID_PARAMETER, Errmsg, UTL_VOID, NO_SITES, UTL_VOID);
    return(TM_PARAM_FAIL);
  }
  if (!(InPin.Valid())) 
  {
    sprintf(Errmsg,"TIUpdateVectors::ERROR - Please specify a valid input pin.\n");
    ERR.ReportError(ERR_INVALID_PARAMETER, Errmsg, UTL_VOID, NO_SITES, UTL_VOID);
    return(TM_PARAM_FAIL);
  }
  if (InString == UTL_VOID) 
  {
    sprintf(Errmsg,"TIUpdateVectors::ERROR - Enter an InString using the valid input alias characters \n"
  		     "from the waveform table used in this load pattern.\n");
    ERR.ReportError(ERR_INVALID_PARAMETER, Errmsg, UTL_VOID, NO_SITES, UTL_VOID);
    return(TM_PARAM_FAIL);		     
  }
  if (StartLabel == UTL_VOID) 
  {
    sprintf(Errmsg,"TIUpdateVectors::ERROR - Please specify a valid Start Label\n");
    ERR.ReportError(ERR_INVALID_PARAMETER, Errmsg, UTL_VOID, NO_SITES, UTL_VOID);
    return(TM_PARAM_FAIL);		     
  }
   
  bool UpdateRslt = UpdateVectors(InString, LoadThrd, DefRowInThread, InPin, StartLabel, Datalog);
  bool PatternRslt = RunPat(LoadThrd);
  if (Datalog) {
     if (PatternRslt && UpdateRslt) printf("\n********************* Successfully Executed and Updated the Pattern. *********************\n"); 
     if (!PatternRslt) printf("\n********************* UnSuccessfully Executed the Pattern. *********************\n");
     if (!UpdateRslt)  printf("\n********************* UnSuccessfully Updated the Pattern. *********************\n"); 
  }   
  return(MF_result);
}

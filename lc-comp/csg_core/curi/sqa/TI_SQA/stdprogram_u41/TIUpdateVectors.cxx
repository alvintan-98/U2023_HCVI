/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIUpdateVectors.cxx                
        VERSION NO.     : 1.3
        FILE CREATED    : 11/29/12 14:31:37
        PREVIOUS DELTA  : 04/11/07 16:35:10
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIUpdateVectors.cxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/
   
/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIUpdateVectors.cxx              ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     10/16/06    First release of TIUpdateVectors.    ***/
/***  hho   1.2     10/19/06    Update to allow more than 1 input pin.**/
/***  hho   1.3     04/11/07    Remove maximum limit on input string.***/
/***                            Remove ParamCheck for the length of  ***/
/***                            input string.                        ***/
/***                            Remove unused define variables:      ***/
/***                            BUFSIZE, MAXNUMBITS                  ***/
/***********************************************************************/

// ****************************************************************************
// * This file is developed by Hong Ho, TTC Test Engineer
// *
// * This routine is supported by enVision R14.x OS and later
// *
// * Module : TIUpdateVectors.cxx
// * Purpose: Used for Update the vectors in the specified Pattern.  
// * TESTER MODEL: LTX FUSION VX250/VX500/VX4/EX 
// *
// * Revision History:
// *   10-16-06   -HH-    First release of TIUpdateVectors.
// *   10-19-06   -HH-    Update to allow more than 1 input pin.
// *   04-11-07   -HH-    Remove maximum limit on input string.
// *                      Remove ParamCheck for the length of input string.
// *                      Remove unused define variables: BUFSIZE, MAXNUMBITS.
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "TIUpdateVectors.hxx"
#include "TIUpdateVectors.mid"
#include "TIFuseFarmSupport.hxx"
#include <sys/stat.h>
#include <etic/EVe_TestPatterns.hxx>
#include <etic/EVe_PinTypeMix.hxx>
#include <etic/EVe_ExecutePatterns.hxx>
#include <etic/EVe_UpdateVectors.hxx>
#include <PSeq.hxx>

char Errmsg[BIGBUFSIZE];
typedef int32 Threads;

//-----------------------Local Functions----------------------------------------

boolean RunPat(Threads Pattern_index, boolean Override_fails = TRUE, int32 Ignore_fail_count = TRUE) {
//----- Check that A pattern sequence is specified 
        if (EVt_NUMBER_OF_PATTERN_STOPS == 0) {
            EVm_error("PatternSeq entry object is not specified.\n\tYou need to put a valid Pattern Sequence in the entry object", __FILE__, __LINE__);
            return(FALSE);
        }
//----- Check pattern indexes:
        if (EVm_invalid_pattern_index((int32) Pattern_index, TRUE, __FILE__, __LINE__)) {
            EVm_error("This pattern index is not specified.\n", __FILE__, __LINE__);
            return(FALSE);
	    }
        if (!Override_fails) {
            ev_multi_boolean  EVt_test_result = test_patterns((int32) Pattern_index, EV_PATT_NORM, EV_EX_PASS, Ignore_fail_count, TR_NO_FLOAT, evc_RunTime::GetActiveMicroFlowRow(), __FILE__, __LINE__);

        } 
        else { execute_patterns((int32)Pattern_index, TRUE, "Execute", __FILE__, __LINE__); }

  return(TRUE);
}


boolean  UpdateVectors(ev_multi_str InputStr, Threads ThreadToUpdate, 
                       int32 RowInThread, evc_Pgid InPin, EV_String LabelName, boolean datalog) {

  //Check Args 
  if ((ThreadToUpdate < 0) || (ThreadToUpdate > EVt_NUMBER_OF_PATTERN_STOPS)) 
    return FALSE;
  if ( !(InPin.Valid()) )
    return FALSE;


  // Get needed info about the pattern 
  EV_String PatternName;
  EV_Plid PLID = GetPLID (ThreadToUpdate, RowInThread, LabelName, PatternName);
  if (!(PLID.Valid())) {
      sprintf(Errmsg,"UpdateVectors::ERROR - Couldn't find label %s in the pattern %s\n"
                          "Found in row %d of thread %d in the current active pattern sequence.", 
                           LabelName.getSafeString(), PatternName.getSafeString(), RowInThread, ThreadToUpdate);
      EVm_error(Errmsg, __FILE__, __LINE__);
      return FALSE; 
  } 
  if (PatternName.isEmpty()) {
      sprintf(Errmsg,"UpdateVectors::ERROR - Couldn't find pattern in row %d of thread %d and\n"
                          "in the current active pattern sequence %s.", RowInThread, ThreadToUpdate);
      EVm_error(Errmsg, __FILE__, __LINE__);
      return FALSE; 
  }

  ev_SiteInfo EnabledSites = EV_CURTP->GetActiveSites();
  ev_SiteIterator Iter (EnabledSites);
  ev_SiteNumber   site;
  ev_multi_int BitsUpdated = -1;
  ev_multi_boolean retval;

  for (site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {

     int32 len = strlen(InputStr[site].getSafeString());
     if (datalog) {
               printf("\nSite %d - %d Vectors will be updated starting from Label %s:\n\t%s", 
                         site, len, LabelName.getSafeString(), InputStr[site].getSafeString());
               printf("\n\n********************* Proceed to Update Vectors *********************\n"); 
     }

     retval[site] = ev_update_vectors(ThreadToUpdate, InputStr[site], PLID, InPin, BitsUpdated[site]);

     if (EVt_CONNECTED_TO_TESTER) {
       if (retval[site] == FALSE) { 
         sprintf(Errmsg,"TIUpdateVectors::ERROR - ev_update_vectors modified %d bits "
                        "in pattern %s. This should be equal to length of input data %d.\n"
                        "Input data was %s\n", BitsUpdated[site], PatternName.getSafeString(), 
                         InputStr[site].length(), InputStr[site].getSafeString()); 
         EVm_error(Errmsg, __FILE__, __LINE__);
         return FALSE;
       }
     }
     
  } // end site loop
  
  return TRUE;
}


boolean ParamCheckPatterns(Threads LoadThrd) {
    //Get the Current Pattern Sequence Object and check that all patterns exist.
    EVO_TIPattern* pat_LV = NULL ;
    EVO_Thread*    thread;
    EVO_PSeq*      PSeq ;

    PSeq = EV_CURTP->GetActivePSeq();
    if (PSeq==NULL) {
	   sprintf(Errmsg,"TIUpdateVectors::ERROR - Couldn't find a Default pattern sequence object\n");
	   EVm_error(Errmsg, __FILE__, __LINE__);
	   return ((boolean)FALSE);
    }

    //Check LoadThrd
    thread = PSeq->GetThread(LoadThrd);
    if (thread == NULL) {
	   sprintf(Errmsg,"TIUpdateVectors::ERROR - Couldn't find the thread that you specified for load\n");
	   EVm_error(Errmsg, __FILE__, __LINE__);
	   return ((boolean)FALSE);
    }
	
    return((boolean)TRUE);
}


//------------------------------------------------------------------------------
ev_multi_int32 TIUpdateVectors::Execute( void ){

if (!EVt_MF_initialization((evm_BaseMFMethod*)this, TM_FUNCTIONAL, "TIUpdateVectors")) 
    return(PARAM_FAIL);


 ev_multi_int32 MF_result = (ev_multi_int32)PASS;
 ev_SiteInfo EnabledSites = EV_CURTP->GetActiveSites();
 ev_SiteIterator Iter (EnabledSites);
 ev_SiteNumber   site;

 for (site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {

   // ParamCheck of the input parameters
   if (InString[site].isEmpty()) {
       sprintf(Errmsg,"TIUpdateVectors::ERROR - Site %: Enter an InString using the valid input alias characters \n"
                      "from the waveform table used in this load pattern.\n", site);
       EVm_error(Errmsg, __FILE__, __LINE__);
       MF_result[site] = PARAM_FAIL;
       continue;   
   }

 } //Site iterator

   boolean UpdateRslt = UpdateVectors(InString, LoadThrd, DefRowInThread, InPin, StartLabel, Datalog);
   boolean PatternRslt = RunPat(LoadThrd);
   if (Datalog) {
     if (PatternRslt && UpdateRslt) printf("\n********************* Successfully Executed and Updated the Pattern. *********************\n"); 
     if (!PatternRslt) printf("\n********************* UnSuccessfully Executed the Load Pattern. *********************\n");
     if (!UpdateRslt)  printf("\n********************* UnSuccessfully Updated the Load Pattern. *********************\n"); 
   }           


 //----- Successful completion:
 EVm_MF_conclusion();
 return(MF_result);

} // TIUpdateVectors::Execute */

//------------------------------------------------------------------------------

void TIUpdateVectors::StartUp( void ) { } 
// TIUpdateVectors::StartUp */

//------------------------------------------------------------------------------
boolean TIUpdateVectors::ParamCheck( void )
{

    if ( !(InPin.Valid()) ) {
    	sprintf(Errmsg,"TIUpdateVectors::ERROR - Please specify a valid input pin. \n");
	    EVm_error(Errmsg, __FILE__, __LINE__);
	    return ((boolean)FALSE);
    }

    return ((boolean)TRUE);  

} // TIUpdateVectors::ParamCheck */

//------------------------------------------------------------------------------
void TIUpdateVectors::Reset( void )
{ } // TIUpdateVectors::Reset */

const char* TIUpdateVectors::CompileDate( void )
{  return( __DATE__ " " __TIME__ ); } 
// TIUpdateVectors::CompileDate */


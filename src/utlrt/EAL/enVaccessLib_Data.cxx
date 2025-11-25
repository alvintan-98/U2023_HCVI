// *********************************************************************************
// *  Confidential and Proprietary.  Copyright (C) 1998 by LTX, San Jose, CA.      *
// *  Unpublished - All Rights Reserved Under Copyright Laws Of The United States. *
// *                        All Rights Reserved.                                   *
// *                                                                               *
// *  LTX reserves all rights, title and interest with respect to copying,         *
// *  modification or the distribution of such software programs and associated    *
// *  documentation.                                                               *
// *                                                                               *
// *  Module:   enVaccessLib_Data.cxx                                              *
// *                                                                               *
// *  Created:  01/09/03 for enVision OS                                           *
// *                                                                               *
// *  Purpose:  This file contains the enVision Access Library command area API.   *
// *                                                                               *
// *  History:  Rev   Date      Intls  Comments                                    *
// *            ----  --------  -----  ------------------------------------------- *
// *      									   *
// *********************************************************************************

#include <TIPattern.hxx>
#include <envdebug/ENVDebugOption.hxx>
#include "RunTimeData.hxx"
#include "include/sts.hxx"
#include <mtplib/evxLDLibPath.hxx>

/***************************************************************************
Class to hold generic data for evxa to call and get
***************************************************************************/

class EvxaData {
private:
  int *DPtr;

public:
  EvxaData ()
  : DPtr(0)
  {
  }

  ~EvxaData ()
  {
    if (DPtr != NULL) {
      fprintf(stderr, "Error EvxaData destructor: DPtr != NULL\n");
      delete DPtr;  // memory leak if DPtr is array
    }
  }

  void StoreIntData (int data)
  {
    if (DPtr != NULL) {
      fprintf(stderr, "Error EvxaData::StoreIntData: DPtr != NULL\n");
      delete DPtr;  // memory leak if DPtr is array
    }

    int *Num = new int;
    *Num = data;
    DPtr = Num;
      
  }

  void GetIntData (int &result)
  {
    if (DPtr != NULL) {
      int *Num = DPtr;
      result = *Num;
      delete Num;
      DPtr = NULL;
    }
    else
      fprintf (stderr, "Error EvxaData::GetIntData: DPtr is NULL no data stored.\n");
  }
  
};  // class EvxaData

EvxaData evxaData;  // Holds data to be sent across evxa in next call.



/**************************************************************************
**************************************************************************/

// This function gives the maximum number of bin objects
void EAL_get_max_bin_objects(int &bin_objects,STS &)
{
    SharedMemory::lock shmLock;
    TR_DEBUG0(OPERATOR_TOOL, BIT_0, 0, "Entering EAL_get_max_bin_objects().");
    bin_objects = 0;   
    const int MAX_BO = 2048;  // maximum number of bin objects expected...
    BaseSymbol *obj_list[MAX_BO];
    bin_objects = EV_GetObjectPtrList( obj_list, MAX_BO, EV_BIN, NULL, TRUE );
    TR_DEBUG0(OPERATOR_TOOL, BIT_0, 0, "Exiting EAL_get_max_bin_objects().");
}


/* This function takes a sw bin number as a parameter and
   fills in the bin_name string.  If multiple bin names
   are associated with the same sw bin then the names
   are semicolin delimited.
*/
void EAL_get_bin_name(char *bin_name, int soft_bin_num, STS &)
{
  SharedMemory::lock shmLock;
  const int MAX_BO = 2048;  // maximum number of bin objects expected...
  int objects = 0;
  BaseSymbol *obj_list[MAX_BO];
  boolean first_name = TRUE;

  TR_DEBUG1(OPERATOR_TOOL, BIT_0, 0, "Entering EAL_get_bin_name soft_bin_num=%d.", soft_bin_num);
  objects = EV_GetObjectPtrList( obj_list, MAX_BO, EV_BIN, NULL, TRUE );

  if (objects != 0) {
    for (int ii=0; ii<objects; ii++) {
      EVO_Bin *bin = (EVO_Bin *)obj_list[ii];
      if (soft_bin_num == bin->GetSoftBinNumber()) {
	if (first_name == FALSE) {
	  strcat(bin_name, "; ");
          strcat(bin_name, EV_NS(bin->GetName()));
	}
	else {
	  strcpy(bin_name, EV_NS(bin->GetName()));
	  first_name = FALSE;
	}
      }
    }
  }	  
}
 

// This function fills in the  bin  information  in the parameters passed.

void EAL_get_bin_info(int array_size, char **bin_name, int *bin_count, int *hwbin, int *swbin, char **bin_type, STS&)
{
    SharedMemory::lock shmLock;
    const int MAX_BO = array_size ;
    int objects = 0;
    BaseSymbol **obj_list = new BaseSymbol*[array_size];// = new BaseSymbol[2048];
    TR_DEBUG0(OPERATOR_TOOL, BIT_0, 0, "Entering EAL_get_bin_info");
    objects = EV_GetObjectPtrList(obj_list, MAX_BO, EV_BIN, NULL, TRUE);
    if(objects != 0)
    {
	for(int j=0; j< objects; j++)
	{
	    EVO_Bin *bin = (EVO_Bin *)obj_list[j];
	    hwbin[j] = bin->GetHWBin(); 
	    swbin[j] = bin->GetSoftBinNumber();
	    bin_count[j] = bin->GetCount();
	    strcpy(bin_name[j] ,EV_NS(bin->GetName()));
	   
	    if((bin->GetBinType()) == EVB_PASS) 
		strcpy(bin_type[j],"PASS");
	    else 
		 strcpy(bin_type[j],"FAIL");   

	}
    }
    if (obj_list) delete [] obj_list; // release memory previously allocated
}

// This function fills in count and totalCount for the given bin name and site.  
// If site == 0 then the bin counts for all sites is taken.
bool EAL_get_bin_counts(const char *bin_name, unsigned int site, unsigned int &count, 
                        unsigned int &totalCount, STS &)
{
  SharedMemory::lock shmLock;
  
  EVO_Bin *bin = (EVO_Bin*)TR_FindSymbol(bin_name, EV_BIN);
  if (bin == NULL)
    return false;

  // use this below to make sure site is valid
  ev_SiteInfo &loadedSites = EV_CURTP->GetLoadedSites();

  bool status = true;
  int finalCount;
  if (site == 0) {
    count = bin->GetCount();
    finalCount = bin->GetFinalCount(FALSE);
  }
  else if (loadedSites.IsSiteSet(site)) {
    count = bin->GetPerSiteCount((ev_SiteNumber)site);
    finalCount = bin->GetFinalCount(FALSE, (ev_SiteNumber)site);
  }
  else
    status = false;

  if (status)
    totalCount = count + finalCount;

  return status;
}


// *********************************************************************************
// *  Function:    int  EAL_verify_pattern(char *pat_name )  			   *
// *                                                                               *
// *                                                                               *
// *  Created:     11/05/2001 for enVision++ OS by Avinash Harsh                   *
// *                                                                               *
// *  Purpose:     This function runs pattern verify on "pat_name" if it is loaded.*
// *                  Returns status of this pattern.				   *	
// *										   *	
// *		   0 = pattern loaded okay.					   *	
// *		   1 = error in loaded pattern.					   *	
// *		   2 = pattern not loaded.	                                   *      
// *                                                                               *
// *  Arguements:  The pattern name for which the status is asked.                 *
// *                                                                               *
// *  Returns:     Int -  pattern status.                                          *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R10.9  01/29/98  AH    Created.                                 *
// *                                                                               *
// *                                      for EVX development.                     *
// *********************************************************************************

void EAL_verify_pattern(const char *pat_name, boolean enable_log, STS&)
{
   SharedMemory::lock shmLock;
   int result = -1;
   EVO_TIPattern* refpat = NULL;
   if (pat_name == NULL) 
       result = 0;
   else
       refpat = (EVO_TIPattern*) TR_FindSymbol (pat_name, EV_TI_PATTERN);
   if (refpat == NULL) result = 1;

   if (result == -1 && refpat->PatternLoadRequired()) 
       result = 2;

   
   bool verifyStatus = true;
   if (result == -1)
       verifyStatus = refpat->VerifyPattern();

   if (verifyStatus == true)
       result = 0;
   else
       // error verify failed.
       result = 1;
   
   evxaData.StoreIntData (result);
   
   // send notification back that we're done
   char buff[10];
   sprintf (buff, "%ld", sizeof (int));
   EV_CURTP->EVXStateNotification (EVX_PROGRAM_WAIT_DATA, buff);  
}

void EAL_verify_patterns(boolean enable_log, STS&)
{
  SharedMemory::lock shmLock;
  int result = 0;
  evxaData.StoreIntData (result);

  // send notification back that we're done
  char buff[10];
  sprintf (buff, "%ld", sizeof (int));
  EV_CURTP -> EVXStateNotification (EVX_PROGRAM_WAIT_DATA, buff); 
}

void EAL_get_loaded_patterns(int num_loaded_pats, char **loaded_pats, STS&)
{
  SharedMemory::lock shmLock;
  int dummy = num_loaded_pats; // get rid of warning.  Keep signature same as client side.
  EVO_TIPattern::GetLoadedPatterns(num_loaded_pats, loaded_pats);
}

void EAL_get_num_loaded_patterns(int &num_loaded_pats, STS &)
{
  SharedMemory::lock shmLock;
  num_loaded_pats  =  EVO_TIPattern::GetNumLoadedPatterns();
}



// *********************************************************************************
// *  Function:    void  EAL_get_int_data(int data_id, int &result )  		   *
// *                                                                               *
// *                                                                               *
// *  Created:     1/09/2003 for enVision++ OS by panop                            *
// *                                                                               *
// *  Purpose:     This function returns the int value cached in envif.	           *	
// *										   *	
// *		   0 = pattern loaded okay.					   *	
// *		   1 = error in loaded pattern.					   *	
// *		   2 = pattern not loaded.	                                   *    
// *                                                                               *
// *  Arguements:  The pattern name for which the status is asked.                 *
// *                                                                               *
// *  Returns:     Int -  pattern status.                                          *
// *                                                                               *
// *  History:     Rev   Date      Intls  Comments                                 *
// *               ----  --------  -----  ---------------------------------------- *
// *               R10.9  01/09/03  JP    Created.                                 *
// *                                                                               *
// *                                      			                   *
// *********************************************************************************


void EAL_get_int_data (int data_id, int &result, STS &)
{
  if (data_id != sizeof (int))
      fprintf(stderr, "Error EAL_get_int_data data_id not from int. \n");
  evxaData.GetIntData(result);
}

void EAL_convert_to_autobase (EVX_CONVERT_USER_MODE convert_user_mode, STS&)
{
    SharedMemory::lock shmLock;
    int result = EVO_Flow::ConvertToAutobaseInterface (EVX_TEST_PROGRAM_SCOPE, convert_user_mode);
    evxaData.StoreIntData (result);

    // send notification back that we're done
    char buff[10];
    sprintf (buff, "%ld", sizeof (int));
    EV_CURTP->EVXStateNotification (EVX_PROGRAM_WAIT_DATA, buff);  
}

void EAL_program_validate (EVC_ProgramValidation validate, EVC_HeaderType header_type, EVC_AbortMode abort_mode, STS&)
{
    SharedMemory::lock shmLock;
    boolean ret_value = FALSE;
    EVO_Flow *flow = (EVO_Flow *) EV_CURTP -> GetActiveNewFlow ();
    if (flow != NULL)
    {
	// create the transport object before calling ProgramValidation
	ProgramValidateTransport *trans_obj = new(BASE_SHMINFO) ProgramValidateTransport (flow);
	trans_obj->validate = validate;
	trans_obj->header_type = header_type;
	trans_obj->abort_mode = abort_mode;
	trans_obj->result = TRUE;
	trans_obj->abort = FALSE;
        ev_RunTime.RegisterTransportObject(trans_obj);
	// Call Program Validation
	ret_value = flow -> ProgramValidate (trans_obj);
        ev_RunTime.RegisterTransportObject(nullptr);
	// delete the transport object
	delete trans_obj;
    }
    evxaData.StoreIntData (ret_value);

    // send notification back that we're done
    char buff[10];
    sprintf (buff, "%lu", sizeof (int));
    EV_CURTP->EVXStateNotification (EVX_PROGRAM_WAIT_DATA, buff);  
}

//------------------------------------------------------------------------------
static const envDbgData& updateDbgData( const ENVDebugOptionData* the_data )
{
   static envDbgData temp;
   temp.destroy();

   if( the_data )
   {
      temp.setErrorMsg( the_data->GetErrorMsg() );
      temp.setReport( the_data->GetReport() );
      temp.setUnknownArgs( the_data->GetUnknownArgs() );
      temp.setHelp( the_data->GetHelp() );
   }

   return temp;
}


//------------------------------------------------------------------------------
const envDbgData& EAL_ENVDebugOption( int the_nums, const char* the_option[],
                                      bool the_syntax, STS& )
{
   ENVDebugOption* dbg = ENVDebugOption::instance();
   if( dbg )
   {
      const ENVDebugOptionData& data = dbg->parsing( the_nums, the_option,
                                                     ( the_syntax
                                                       ? OptionSyntaxCheck
                                                       : OptionExecute ));
      return updateDbgData( &data );
   }
   return updateDbgData( NULL );
}


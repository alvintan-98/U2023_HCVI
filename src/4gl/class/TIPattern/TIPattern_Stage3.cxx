//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: TIPattern_Stage3.cxx
// Created: Nov 02, 1996
// Description:
//

#include <TIPattern.hxx>
#include <PatternFileInterfaces.hxx>
#include <UTL_ModelInterface.h>


#include <unistd.h>
#include <sys/stat.h>
#include <alloca.h>


#if !defined(STAND_ALONE)
#include <GhostExec.hxx>
#endif


#define do_SEMAPHORE_CHECKS
#if (defined(do_SEMAPHORE_CHECKS) && defined(STAND_ALONE)== FALSE)
#define CHECK_SEM tr_check_shm_sem_c CheckSem (__FILE__, __LINE__)
#else
#define CHECK_SEM
#endif



//****************************************************************************/
//     GetLoadVariation    : returns pointer to specified LV. If the Load
//                           variation has not already been created NULL will
//                           be returned.
//   This method is used when a specific instance is known such as when 
//   looping through all instances.
//****************************************************************************/
PatternLV* EVO_TIPattern::
GetLoadVariationI (int segment_index,
		   int data_ratio,
		   int instance) const
{
    if (segment_index < 0) return NULL;

    CHECK_SEM;
    EVO_TIPattern* const non_const_this = ( EVO_TIPattern* const)this;        
    LVEntryRec* lvr = non_const_this->GetLVEntryRecI(data_ratio, segment_index, instance);
    if (lvr == NULL) return NULL;

    PatternLV* patlv = lvr->GetLVPtr().dref();
    return patlv;
}


//****************************************************************************/
//     GetLoadVariation    : returns pointer to specified LV. The pat_type
//                           parameter is used to find the index into the
//                           LVEntryRec table (only the tester_type and execution
//                           mode fields are used for this purpose).
//****************************************************************************/

PatternLV* EVO_TIPattern::
GetLoadVariationI (int segment_index,
		   EV_PatternType pat_type,
		   int instance) const
{

    if (segment_index < 0) return NULL;

    CHECK_SEM;
    EVO_TIPattern* const non_const_this = ( EVO_TIPattern* const)this;        
    int data_ratio = pat_type.GetDataRatio();

    LVEntryRec* lvr = non_const_this->GetLVEntryRecI(data_ratio, segment_index, instance);
    if (lvr == NULL) return NULL;

    PatternLV* lvp = lvr->GetLVPtr().dref();
    return lvp;
}


//-------------------------------------------------------------------------------------------------
// Returns a pointer to the load variation object specified. If the Load variation has not already 
// been created NULL will be returned. This method does not read the load variation from the file.
// Use this method when an instance type of load variation is known but not the instance value. If
// only_digid is true, the pattern_content will not be used in the find, otherwise the pattern 
// must match data_ratio, digitalid, and pattern content to be found. The instance_loc where the
// PatternLV was found is also returned.
//-------------------------------------------------------------------------------------------------
PatternLV* EVO_TIPattern::
FindLoadVariation (int segment_id,
		   EV_PatternType pat_type,
		   int& instance_loc,
		   bool only_digitalid) const
{
  int segment_index = GetSegmentIndex(segment_id);
  return FindLoadVariationI(segment_index, pat_type, instance_loc, only_digitalid);
}


//-------------------------------------------------------------------------------------------------
// Returns a pointer to the load variation object specified. If the Load variation has not already 
// been created NULL will be returned. This method does not read the load variation from the file.
// Use this method when an instance type of load variation is known but not the instance value. If
// only_digid is true, the pattern_content will not be used in the find, otherwise the pattern 
// must match data_ratio, digitalid, and pattern content to be found. The instance_loc where the
// PatternLV was found is also returned.
//-------------------------------------------------------------------------------------------------
PatternLV* EVO_TIPattern::
FindLoadVariationI (int segment_index,
		   EV_PatternType pat_type,
		   int& instance_loc,
		   bool only_digitalid) const
{
    instance_loc = -1;
    if (segment_index < 0) return NULL;

    CHECK_SEM;
    int data_ratio = pat_type.GetDataRatio();
    EVP_DigitalId target_digid = pat_type.GetDigitalType();
    UTLPatternContent pattern_content = pat_type.GetPatternContent();
    
    EVO_TIPattern* const non_const_this = ( EVO_TIPattern* const)this;        
    int numdestlvs = non_const_this->GetNumPatternLVs(data_ratio, segment_index); 
    boolean found = FALSE;
    PatternLV* lvp = NULL;
    for (int instance = 0; instance < numdestlvs && !found ; instance++) {
	LVEntryRec* lvr = non_const_this->GetLVEntryRecI(data_ratio, segment_index, instance);
	if (lvr != NULL) {
	    lvp = lvr->GetLVPtr().dref();
	    if (lvp != NULL) {
		EVP_DigitalId digid = lvp->GetPatternType().GetDigitalType();
		if (only_digitalid) {
		    if (digid == target_digid) {
			found = TRUE;
			instance_loc = instance;
		    }
                }
                else {
                    UTLPatternContent pat_content = lvp->GetPatternType().GetPatternContent();
                    if (pat_content == pattern_content && digid == target_digid) {
                        found = TRUE;
                        instance_loc = instance;
                    }
                }
	    }
	}
    }
    if (!found) 
	lvp = NULL;
    return lvp;
}






//****************************************************************************/
//*     AddLoadVariation    :  Create a new load variation and add it to the */
//*                            LVEntry list of the TIPattern object          */ 
//****************************************************************************/

PatternLV* EVO_TIPattern::
#if !defined(STAND_ALONE)		 
AddLoadVariationI (EVf_OpenMode file_mode,
		   int segment_index, 
		   EV_PatternType pattern_type, 
		   EV_Cpgid& lcpgid, 
		   int instance)
#else
  AddLoadVariationI (EVf_OpenMode file_mode,
		     int segment_index, 
		     EV_PatternType pattern_type, 
		     int lcpgid, 
		     int instance)
#endif // !defined(STAND_ALONE)		 
{
  if (segment_index < 0) return NULL;
  
  CHECK_SEM; 
  LVEntryRec* lvr = NULL;   
  PatternLV* lvp = NULL;

  int data_ratio = pattern_type.GetDataRatio();
  if (data_ratio < 0) return NULL;

  // create the new load variation object
  LVEntryRecArray* load_variations_ptr = GetLoadVariationsForDomain(segment_index);
  if (load_variations_ptr != NULL) {
      LVEntryRecArray& load_variation = *load_variations_ptr;

  
      int file_load_status = 0;
      if (file_mode == EVf_Create) {
	      
	  if (instance == -1)
	      instance = load_variation[data_ratio].LargestDefined() +1;  
	  
	  // add the LV to the LVEntry list, check to see if the entry already exists
	  // if so just update the LVPtr to point to the new PatternLV object.

	  int status = 0;
	  if (load_variation[data_ratio][instance].IsNull())
	      status = AddLVEntry(pattern_type, segment_index, 0, 0, 0, instance);
	  if (status != 0) return NULL;

	  lvr = GetLVEntryRecI(data_ratio, segment_index, instance);

	  lvp =  NEW_BASESYM_OBJECT PatternLV(pattern_type, (BaseSymbolPtr)this, segment_index, lcpgid, EVf_Create);
      }
	
#if !defined(STAND_ALONE)		 

      else  {
	  // file mode is EVf_ReadOnly or EVf_Update, Add the Load Variation by reading
	  // the data from the file.
	  
	  if (instance == -1) {
	      // check to see if the LVEntryRec already exists for this pattern
	      lvr = FindLVEntryRecI(segment_index, pattern_type, instance);
	  }
	  else {  // get the specified instance 
	      lvr = GetLVEntryRecI(data_ratio, segment_index, instance);
	  }
	  
	  
	  if (lvr == NULL)
	      return NULL;


	  // read from the file mode is EVf_Update or EVf_ReadOnly
	  //int file_instance = lvr->GetFileInstance();
	  lvp =  new(BASE_SYMBOL_SHMINFO) 
	      PatternLV(pattern_type, lvr->GetPatternSize(),
			lvr->GetPatternCount(), (BaseSymbolPtr)(*this), 
			segment_index, lcpgid, instance, file_mode, file_load_status);
	  if (file_load_status != 0)   {
	      lvp->Destruct();
	      lvp = NULL;
	  }

      }

#endif // !defined(STAND_ALONE)

    if (lvp != NULL)  {
	
#if !defined(STAND_ALONE)		 
	
	// update the dmsd_cpgid list with the cpgid.
	lvp->SetGwidFlag(Flags.p.EnableGwids);
	lvp->SetPSelIdFlag(Flags.p.EnablePSelIds);
	lvp->SetDirFlag(Flags.p.EnableDirIds);
	if (file_mode != EVf_Create)
	    // translation is not required in Generic patterns that are read from the
	    // file, until the pattern has been modified.
	    lvp->SetTranslationState(LV_TranslationDone);

#endif // !defined(STAND_ALONE)		 
	
	lvp->SetGenericPatternFlag(TRUE);
    }
    
    if (lvr && lvp != NULL)
	lvr->SetLVPtr(*lvp);
    
  }
  return lvp;
}




//****************************************************************************/
//     Initialize    : Reads LVEntryRecs  (DNT version- one flex file)
//****************************************************************************/

int EVO_TIPattern::
Initialize(char*& dmsd_aliasmap_name, boolean* err_flag)
{

 //TR_DEBUG0(TI_PATTERN,BIT_0,0,"ENTER Initialize()");
  CHECK_SEM;

  int status = 0;

  PatternErrorObject *error_ptr = ErrorPtr.dref();

  // create a dummy pattern type, normal mode, DNT 
  EV_PatternType pat_type;

  EVf_FlexToc* toc = NULL;
  int displayed_error =  FALSE;
  
  // FALSE -> do not report open errors if the load variation does not exist.
  EVf_FlexFile* fileptr = OpenFlexFile(EVf_ReadOnly, NULL, PatternLV::GetExtS(), toc, 0,TRUE, FALSE);
  if  (toc == NULL)
    return -1;

  {

      // read the domains
      ShmStringArray* domain_names = GetDomainNames();
      IntArray* domain_ratios = GetDomainRatios();
      DomainData* domains = NULL;
      domains = new DomainData(domain_names, domain_ratios);
      int section_data_ok = toc->RetrieveSection(domains);


      delete domains;

      if (section_data_ok == -1) {
	  goto abort_read;
      }
      
      TranslationCount = toc->GetValue2();
      int flagValues = toc->GetValue1();
      Flags.p.EnableGwids = flagValues & 0x1;
      Flags.p.EnablePSelIds = (flagValues & 0x2) >> 1;
      Flags.p.EnableDirIds = (flagValues & 0x4) >> 2;
      
#if !defined(STAND_ALONE)
      
      // create the PinList Expression for the MSDI Pattern;
      const SharedString* expr_name = EV_CURTP->GetSharedStringTable().Submit (EV_TI_PATTERN, "MSDI_PinList");
      
      Expr* pin_expr = new(BASE_SYMBOL_SHMINFO) Expr(this, expr_name); // create the pin expression
      pin_expr->FixType(EXPR_PIN);                // fix the type to pins
      
#endif // !defined(STAND_ALONE)
      
      if (status != 0)
	  goto abort_read;
      
      int num_domains = DomainRatios.LargestDefined() +1;
      for (int domain_index = 0; domain_index < num_domains && status == 0; domain_index++) {
	  
	  EVf_FlexToc* domain_toc = toc->RetrieveSubToc(domain_index);
	  if (domain_toc == NULL)
	      goto abort_read;
	  
	  int max_data_ratio = domain_toc->GetValue1();
	  
	  // read all the LV_Entry records for this tester type from the file and
	  // add them to the list of load varations in the TIPattern object.
	  
	  boolean lv_found = FALSE;
	  int num_instances = 1;
	  int num_found = 0;
	  std::string trans_err_msg;
	  int trans_error_num = 0;
  
	  // The EnableGwids flag in the generic toc Value2
	  Flags.p.ContainsGenericPat = TRUE;
	  
	  for (int data_ratio = 0; data_ratio <= max_data_ratio; data_ratio++) {
	      EVf_FlexToc* data_ratio_toc = domain_toc->RetrieveSubToc(data_ratio);
	      if (data_ratio_toc == NULL) continue;
	      
	      // get the tester type and execution mode for this entry
	      EV_PatternType pattype(UTL_END_PATTERN_CONTENT_TYPES, EVP_DigitalId(), data_ratio);
	      
	      int num_instances = data_ratio_toc->GetValue1();
	      for (int instance = 0; instance < num_instances; instance++) {
		  
		  // read the LVEntry record from the file for this load variation
		  LVEntryFileData *lv = new LVEntryFileData;
		  int read_status = data_ratio_toc->RetrieveSection(lv, instance);

                  if (num_domains == 1 && data_ratio > 0) {		
	              // Value1 is used to store the SendPipeline		
	              // Value2 is used to store the MatchPipeline		
	              UpdateSendPipeline(lv->GetValue1());		
	              UpdateMatchPipeline(lv->GetValue2());		
	          }

		  EV_PatternType file_pattype = lv->GetPatternType();
		  
		  EVP_DigitalId digid = file_pattype.GetDigitalType();
		  int digidv = (int)digid;
		  if (read_status == -1 || (read_status > 0 && (file_pattype.GetPatternContent() >= UTL_END_PATTERN_CONTENT_TYPES) ||
					    (digidv == EVP_DigitalId_INVALID)))   {
		      delete lv; 
		      error_ptr->SetErrorType(EVP_Error_CorruptEpfFile);
		      error_ptr->DisplayErrorMsg(0);
		      status = -1;
		      displayed_error = TRUE;
		      goto abort_read;
		  }
		  
		  if (read_status == 0) {
		      delete lv;
		      continue;
		  }
		  else	{
		      
		      lv_found = TRUE;
		      num_found++;
		      
		      // create an LVEntryRec for this LoadVariation
		      AddLVEntry (file_pattype, domain_index , lv->GetLoadVariationSize(),
				  lv->GetPatternCount(), lv->GetTranslationCount(), instance);    // add load variation to the object
		      
		      if (lv->GetTranslationCount() != TranslationCount && data_ratio > 0 && digid.IsInstalled() && num_instances > 1) {
			  if (trans_error_num > 0)
			      trans_err_msg += ", ";
			  trans_err_msg += digid.GetName();
			  trans_error_num++;
		      }
		      
		  }
		  delete lv;
	      }
	  }
	  if (lv_found == FALSE) {  // Failed to retreive lventry from the file
	      status = -1;
	  }

	  if (num_instances == 0 && displayed_error == FALSE) {
	      error_ptr->SetErrorType(EVP_Error_CorruptEpfFile);
	      error_ptr->DisplayErrorMsg(0);
	  }

	  if (trans_error_num > 0) {
	      error_ptr->SetErrorType(EVP_Error_IncompleteTranslation);
	      error_ptr->SetErrorData(trans_err_msg.c_str());
	      error_ptr->SetObjectName(EV_NS(GetName()));
	      error_ptr->DisplayErrorMsg(0);
	      status = -1;
	  }

      }

 
  }
  abort_read:
  
  // close the file and delete the flex file object, we are done with it for now.
  if (FlexFileShared () == FALSE) {
      fileptr->CloseFile();
      delete fileptr;
  }
  
  return status;
}



//-------------------------------------------------------------------------------------------------
// Returns a pointer to the Generic PatternLV object.  This is currently only valid
// for MSDI patterns, if this is called for a VLSI pattern NULL will be returned.
//-------------------------------------------------------------------------------------------------
PatternLV* EVO_TIPattern::
GetGenericPatternLV(int domain_id) const
{
  int segment_index = GetSegmentIndex(domain_id);
  return GetGenericPatternLVI(segment_index);
}

//-------------------------------------------------------------------------------------------------
// Returns a pointer to the Generic PatternLV object.  This is currently only valid
// for MSDI patterns, if this is called for a VLSI pattern NULL will be returned.
//-------------------------------------------------------------------------------------------------
PatternLV* EVO_TIPattern::
GetGenericPatternLVI(int domain_index) const
{
#if !defined(STAND_ALONE)		 
  if (EVType != EV_TI_PATTERN) return NULL;
#endif // !defined(STAND_ALONE)		 

  // pattern is a generic mixed signal pattern.
  return  GetLoadVariationI(domain_index, EVP_ExecuteSource,0);
}


//-------------------------------------------------------------------------------------------------
// Creates the PatternLVs for the generic PatternLV that uses the specified cpgid.
// This method creates the Generic PatLV and all the patternlvs that the generic
// pattern is split into. The return value is a pointer to the generic PatternLV.
//-------------------------------------------------------------------------------------------------

#if !defined(STAND_ALONE)		 
bool EVO_TIPattern::
CreateGenericLoadVariations(EV_PatternType& pattern_type, EV_Cpgid& pcpgid, bool& displayedErrMsg)
{

#if !defined(STAND_ALONE)
  SetCpgid(pcpgid);
#endif //!defined(STAND_ALONE)

  displayedErrMsg = false;
  bool status = true;
  // create the generic PatternLV objects for all the domains.
  pattern_type.SetDataRatio(EVP_ExecuteSource);
  
  int num_domains = DomainRatios.LargestDefined() +1;
  for (int domain_index = 0; domain_index < num_domains && status == true; domain_index++) {
      
      PatternLV* generic_patlv = AddLoadVariationI(EVf_ReadOnly, domain_index, pattern_type, pcpgid, 0);
      if (generic_patlv != NULL)
	  {
	      if (generic_patlv->GetPatternType().GetDataRatio() == EVP_ExecuteSource)
		  generic_patlv->SetSourceLV(TRUE);
	      generic_patlv->ResetCachePtrs();
              PatternErrorObject *error_ptr = ErrorPtr.dref();


              // check to see if there are digital types in the PinUsage that were not translated (the upf is
              // missing a translation for this digital type). and give the user a error for these patterns.
              EVP_PinSupportData* pin_usage_support_obj = generic_patlv->GetPinSupportData();
              int numPinUsages = (pin_usage_support_obj != NULL) ? pin_usage_support_obj->GetNumPinUsages() : 0;
              std::string notTranslated;
              int numNotTranslated = 0;
              for (int pinUsageIndex = 0; pinUsageIndex < numPinUsages; pinUsageIndex++) {
                  int digidv = pin_usage_support_obj->GetPinUsageDigitalTypeId(pinUsageIndex);
                  if (digidv >= 0) {
                      EVP_DigitalId targetDigId(digidv);
                      if (targetDigId.IsInstalled() == true) {
                          // check to make sure a translation exists for this digital type
                          bool translationFound = false;

                          LVEntryRecArray* load_variations_ptr = GetLoadVariationsForDomain(domain_index);
                          if (load_variations_ptr != NULL) {
                              LVEntryRecArray& load_variation = *load_variations_ptr;
                              int num_data_ratios = load_variation.LargestDefined() + 1;
                              for (int data_ratio_index = 0; data_ratio_index < num_data_ratios; ++data_ratio_index) {
                                  int num_ratio_instances = load_variation[data_ratio_index].LargestDefined() + 1;
                                  for (int ratio_instance = 0; ratio_instance < num_ratio_instances; ++ratio_instance) {
                                      LVEntryRec *lv_rec = load_variation[data_ratio_index][ratio_instance].dref();
                                      if (lv_rec != NULL) {
                                          EVP_DigitalId digid = lv_rec->GetPatternType().GetDigitalType();
                                          if (digid == targetDigId)
                                              translationFound = true;
                                      }
                                  }
                              }
                          }
                          if (translationFound == false) {
                              const char* digIdName = targetDigId.GetName();
                              if (digIdName != NULL) {
                                  if (numNotTranslated > 0) 
                                      notTranslated += ", ";
                                  notTranslated += digIdName;
                                  numNotTranslated++;
                              }
                          }
                      }
                  }
              }

              if (numNotTranslated > 0) {
                  error_ptr->SetErrorType(EVP_Error_IncompleteTranslation);
                  error_ptr->SetErrorData(notTranslated.c_str());
                  error_ptr->SetObjectName(EV_NS(GetName()));
                  error_ptr->DisplayErrorMsg(0);
                  displayedErrMsg = true;
                  status = false;
              }
          }


      // could not create the Generic pattern if generic or CPM/KAP if mixed signal CPM/KAP
      if (generic_patlv == NULL) 
	  status = false;
  }
  return status;
}
#endif // !defined(STAND_ALONE)		



#if !defined(STAND_ALONE)







//-------------------------------------------------------------------------------------------------------
// Remaps the contents of this TIPattern object to the specified pattern file.
// Note: the file name is the name without the extension.
//-------------------------------------------------------------------------------------------------------
int EVO_TIPattern::
RemapPattern(const char* src_path, 
	     const char* bin_path, 
	     const char* filename, 
	     const char* pattern_group,
	     int segmentid)
{

  int status = 0;

  // Cleanup all patternlv load variations contained by this object.
  // this will cause the all the shared information to be removed from 
  // the pattern group and all the internal objects of the pattern to
  // be removed.

  int num_domains = GetNumDomains();
  int domain_index = 0;
  for (domain_index = 0; domain_index < num_domains; domain_index++) {

      // set the update mode to ReadOnly
      PatternLV* genericlv = GetGenericPatternLVI(domain_index);
      genericlv->SetFileOpenMode(EVf_ReadOnly);

      LVEntryRecArray* load_variation_array_ptr = load_variations[domain_index].dref();
      if (load_variation_array_ptr != NULL) {
	  LVEntryRecArray& load_variation = *load_variation_array_ptr;
	  int num_data_ratios = load_variation.LargestDefined() +1;
	  for (int data_ratio =0; data_ratio < num_data_ratios; data_ratio++) {
	      int num_entries = load_variation[data_ratio].LargestDefined() +1;
	      for (int instance = 0; instance < num_entries; instance++)  {
		  LVEntryRec* lv_rec = load_variation[data_ratio][instance].dref();
		  if (lv_rec != NULL)  {
		      // clear Retranslation aborted flag, so translation will happen next time.
		      lv_rec->SetRetranslationAborted(FALSE);
		      PatternLV* load_var = lv_rec->GetLVPtr().dref();
		      if (load_var != NULL) {
                          load_var->CleanLV(TRUE); // TRUE - also unsubmit cells
                          // set the update mode to ReadOnly
                          load_var->SetFileOpenMode(EVf_ReadOnly);
                      }
		  }
	      }
	  }
      }
  }

  // set the update mode to ReadOnly

  // store pattern group for future check
  EVP_PatternGroup *oldGroup = GetPGPtr();
  
  char evo_name[PATH_MAX];
  sprintf(evo_name, "%s.uno", EV_NS(filename));
  PutAioFileName(evo_name);
  file_name.strcpy(filename, BASE_SYMBOL_SHMINFO);
  evo_path.strcpy(src_path, BASE_SYMBOL_SHMINFO);
  epf_path.strcpy(bin_path, BASE_SYMBOL_SHMINFO);
  orig_epf_path.strcpy(bin_path, BASE_SYMBOL_SHMINFO);
  
      
  PutAioPathName(src_path);
  PutAioSpecialInfo (pattern_group);
  
  // get the new pattern group object.
  EV_Cpgid tcpgid;
  tcpgid.Allocate(pattern_group, BASE_SYMBOL_SHMINFO);  // Find existing pattern group, 
  cpgid = (int)tcpgid;
  
  UpdateLastPathEVC();
  
  // need to read the EVP_ExecuteSource patternlv and let the other PatternLVs
  // be brought in via pattern translation (read from file)
  // normal or evX2 mode patternlvs. Loop twice, first loop loads only
  // the SourceLV, next loop loads all other valid patternlvs.
  
  
  for (domain_index = 0; domain_index < num_domains; domain_index++) {
      LVEntryRecArray* load_variation_array_ptr = load_variations[domain_index].dref();
      if (load_variation_array_ptr != NULL) {
	  LVEntryRecArray& load_variation = *load_variation_array_ptr;
	  int num_data_ratios = load_variation.LargestDefined()+1;
	  for (int data_ratio =0; data_ratio < num_data_ratios; data_ratio++) {
	      int num_entries = load_variation[data_ratio].LargestDefined() +1;
      
	      for (int instance = 0; instance < num_entries; instance++)  {
		  LVEntryRec* lv_rec = load_variation[data_ratio][instance].dref();
		  if (lv_rec != NULL)  {
		      PatternLV* load_var = lv_rec->GetLVPtr().dref();
		      if (load_var != NULL)  {
			  load_var->SetOverlayMode(false);
			  status = load_var->ReadLoadVariationFromFile(domain_index, instance);
			  load_var->SetWFTDataDirty();
		      }
		  }
	      }
	  }
      }
  }
      

      
  // Notify pattern tool(s) displaying this pattern of remap.
  if (status == 0)
  {
      EVO_Status status(EVO_Status::ChangedPwid);
      PatternLVStatusData status_data;
      NotifyThread(EVP_PatGwidChanged, EVP_PatternWSStale, status, status_data);
      Notify(EV_TI_PATTERN, EV_TIPAT_NT_REMAP, 0, 0);

#if defined (PHASE_EXEC_LIB)
      UTL_PatternTask(UTL_RemapPattern, TIPatternID);
#elif (PHASE_EV_LIB)
      EV_Command(EXEC_REMAP_PATTERN, BaseSharedObjectPtr::SHMNULL(), (int16)TIPatternID);
#endif

  }
  
  return status;
}

#endif // !defined(STAND_ALONE)

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
























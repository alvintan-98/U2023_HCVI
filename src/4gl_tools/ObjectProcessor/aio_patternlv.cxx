// HISTORY:
//   07-16-97  RST  Adding Region Timer.


#include <stdlib.h>
#include <TIPattern.hxx>

using namespace stgcore;




/* ***************************************************************************** */
/* ***************************************************************************** */
void EVO_TIPattern::
SavePattern(std::unique_ptr<std::ostream> const & parent_file_ptr, int indent)
{

    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);
    TR_DEBUG0 (EV_OBJLOAD, BIT_26, FALSE, "ENTER  PatternLV::Save()");
    FILE *file = NULL;
    int status = 0;
 
    int segment_index = GetSegmentIndex(SaveSegmentId);
   
    // get a pointer to the source PatternLV object this will be used to determine
    // whether the just the cache file or the cache and the evo need to be updated.
    // only the evo for the source pattern will be updated.
    PatternLV* normal_mode_lv = GetLoadVariationI(segment_index, EVP_ExecuteSource);



    //--------------------------------------------------------------------------------------------
    // Get Overlay information
    //--------------------------------------------------------------------------------------------

    // We need to check each load variation to see if there is one that has overlayed patterns.
    // When a pattern is overlayed, it is compiled/translated and the output .flex file is created
    // in the /tmp directory. Now the user is requesting to save the test program, so we need
    // to copy the overlayed file back to the origial user location( then update that file with
    // any modifications made to it via the patternTool. If a pattern is overlayed the copy has
    // to occur even if the pattern was not modified after the overlay.
    int overlayed_patterns = FALSE;
    int lv_index = 0;
    int num_domains = load_variations.GetSize();
    int domain_index = 0;
    LVEntryRecArray* load_variation_array_ptr = NULL;
    for (domain_index = 0; domain_index < num_domains; domain_index++) {
	load_variation_array_ptr = load_variations[domain_index].dref();
	if (load_variation_array_ptr != NULL) {
	    LVEntryRecArray& load_variation = *load_variation_array_ptr;
	    int NumLoadVariations = load_variation.LargestDefined() +1;
	    for (lv_index = 0; lv_index < NumLoadVariations && overlayed_patterns == FALSE; lv_index++) {
		int num_instances = load_variation[lv_index].LargestDefined() +1;
		for (int instance = 0; instance < num_instances; instance++)   {
		    LVEntryRec* lv_rec = load_variation[lv_index][instance].dref();
		    if (lv_rec != NULL)	{
			PatternLV* patternlv = lv_rec->GetLVPtr().dref();
			if (patternlv != NULL)
			    overlayed_patterns = patternlv->OverlayedPatternLV();
		    }
		}
	    }
	}
    }

    // check to see if the path has been modified to be /tmp. This will happen
    // when a translation error has occurred (the path was modified, but the
    // tanslated object is now gone, the SVM PatternLV does not have the overlay
    // flag on but the path has been changed by the translation. Without this
    // change all modifications done to the pattern after the translation error
    // will be saved to /tmp instead of the original directory.
    if (overlayed_patterns == FALSE)
      {
	const char* pat_epf_path = GetEpfPathName();
	if (pat_epf_path != NULL && strncmp(pat_epf_path, "/tmp", 4)==0)
	  overlayed_patterns = TRUE;
      }

    //----------------------------------------------------------------------
    // the following code is used to process user changes in the path
    // which occur when a pattern is completly translated.
    // The ProcessPathOrFileChange method will cause the original files 
    // to be copied to the new dir/filename if the path has been modified. 
    //----------------------------------------------------------------------

    if (overlayed_patterns)
      {
	PatternErrorObject* error_ptr = (PatternErrorObject*)GetErrorObject();
  
	const char* new_path = GetOrigEpfPathName();// path to copy the files back to
	int path_len = strlen(new_path);
	const char* old_path = GetEpfPathName();    // this will be /tmp
	const char* filename = GetFileName();
	
	// check to see if the user modified the path or filename and process the
	// changes if necessary.
	status = ProcessPathChange(error_ptr, old_path, new_path, filename, PatternLV::GetExtS());

	if (status != 0)
	  return;
	
	// put the path back so the copied file will be updated.
	SetEpfPathName(new_path);
	ClearOverlayFlags();
        SetNewPatternFlag(FALSE);  // If the save is successful then the pattern is no longer new.
      }
    
    const char *forced_path = NULL;

    //--------------------------------------------------------------------------------------------
    // Save the .evo file if the user request it to be saved.
    //--------------------------------------------------------------------------------------------
    
    // pattern was dirty and user oked saving external objects. If the user aborted the
    // save the file would be NULL.
    if (parent_file_ptr != NULL)// && (GetCacheSaveFlag() == FALSE || TRUE ))
    {
      WriteUNOFile(parent_file_ptr, indent);

    }


    //--------------------------------------------------------------------------------------------
    // Save all the load variations that are currently dirty.
    //--------------------------------------------------------------------------------------------
    const char* new_filename = NULL;
    for (domain_index = 0; domain_index < num_domains; domain_index++) {
	load_variation_array_ptr = load_variations[domain_index].dref();
	if (load_variation_array_ptr != NULL) {
	    LVEntryRecArray& load_variation = *load_variation_array_ptr;
	    int NumLoadVariations = load_variation.LargestDefined() +1;

	    for (lv_index = 0; lv_index < NumLoadVariations; lv_index++)   {
		int num_instances = load_variation[lv_index].LargestDefined() +1;
		for (int instance = 0; instance < num_instances; instance++)  {
		    LVEntryRec* lv_rec = load_variation[lv_index][instance].dref();
		    if (lv_rec != NULL)   {
			PatternLV* patternlv = lv_rec->GetLVPtr().dref();
			if (patternlv != NULL)
			    patternlv->SaveEpfFile(); 
			else {
			    // check to see if we are trying to save a translated PatternLV
			    if (lv_index > 0) {
				// we are  saving changes to the SVM pattern, before the translated
				// pattern objects have been created. To force the translations to
				// be redone, remove the translated patterns from the epf and remove
				// the LVEntryRec.
				
				
				// create a new PatternLV for the translation, then remove the it from
				// the epf file and destrcut it.
				EV_PatternType pattype(UTL_END_PATTERN_CONTENT_TYPES, EVP_DigitalId(), lv_index);
				EV_Cpgid lcpgid = GetCpgid();
				PatternLV* translv = AddLoadVariationI(EVf_Update, segment_index, pattype, lcpgid, -1);
				if (translv != NULL)  {
				    translv->RemoveLVFromFile();
				    translv->Destruct();
				}
			    }
			}
		    }
		}
	    }
	}
    }
    SetPatternDirty(false);
}


// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: TranslationObj.cxx
// Created: Aug 29, 1994
// Description:
//
// Change Log:
//
// $Log$
//


#if !defined(STAND_ALONE)


#else

#endif // !defined(STAND_ALONE)

#include <TIPattern.hxx>

//**********************************************************************************
//**********************************************************************************
TranslationObj::
TranslationObj(unsigned int pId):
  BaseSharedObject(),
  SourceLV(),
  TIPatternID(pId),
#if !defined (STAND_ALONE)
  DestLV(BASE_SHARED_SHMINFO, 1, 1),
  TranslationObjID(EV_CURTP -> AllocateTranslationObjID(this))
#else // (STAND_ALONE)
  DestLV(BASE_SHARED_SHMINFO, 1, 1),
  TranslationObjID(SAC_TestProg::AllocateTranslationObjID(this))
#endif

{
	// hook up the links for the translation
    
}

//**********************************************************************************
//**********************************************************************************
TranslationObj::
TranslationObj():
  BaseSharedObject(),
  SourceLV(),
  DestLV(BASE_SHARED_SHMINFO, 1, 1),
  TranslationObjID(-1)
{
	// hook up the links for the translation
    
}


//**********************************************************************************
//**********************************************************************************
TranslationObj::
~TranslationObj()

{
  SourceLV->SetSourceLV(FALSE);    
}

//**********************************************************************************
// Setup the objects needed to perform the pattern translation. 
//**********************************************************************************
void TranslationObj::
SetupTranslation(PatternLV* source_lv,
		 int num_destlvs,
                 PatternLV** dest_lv)
{
  if (dest_lv == NULL) return;

  // add the SourceLV, DestLV
  SourceLV = source_lv;
  int domainid = SourceLV->GetDomainId();
  for (int lvindex = 0; lvindex < num_destlvs; lvindex++)
    {
      DestLV[lvindex] = dest_lv[lvindex];
      if (dest_lv[lvindex] != NULL) {
	  dest_lv[lvindex]->SetTranslatedLV(TRUE);
	  dest_lv[lvindex]->SetDomainId(domainid);
      }
    }
  source_lv->SetSourceLV(TRUE);    
}

//----------------------------------------------------------------------------------
// Initialize the PatternLV objects to start the pattern translations. This include
// Opening the Workspace, do the RecreateLV if needed, etc.  The return status will
// be 0 if there are no errors, and non-zero if there were errors.
//----------------------------------------------------------------------------------
int TranslationObj::
InitTranslation() 
{
    int status = 0;

    PatternLV* source_lv = SourceLV.dref();
    if (source_lv == NULL) return -1;

    source_lv->OpenSession(EV_WS_RANDOM, FALSE);		

    
    PatternLV* dest_lv = NULL;
    int num_destlvs = 0;
    
    
#if !defined(STAND_ALONE)

    // increment the exeuction number to make sure the WFCompiler
    // ExecPrep gets done after the translation.
    EV_CURTP->UpdateCurExecutionNo();

#endif // !defined(STAND_ALONE)

    // Prepare destination patternlv(s) for translation
    num_destlvs = DestLV.LargestDefined() +1;
    bool full_translation = false;
    for (int lvindex = 0; lvindex < num_destlvs; lvindex++) {
	
	dest_lv = DestLV[lvindex].dref();
	if (dest_lv == NULL) return -1;
	
	dest_lv->SetTranslationState(LV_TranslationInProgress);
	
	
#if !defined(STAND_ALONE)
	    
	if (dest_lv->GetTranslationType() == LV_CompleteTranslation) {
	    status = dest_lv->RecreateLV();                  // cleanup lv and prepare for recreating it.
	    full_translation  = true;

//	    char buf[1024];
//	    sprintf (buf, "Translating '%s' to a %s\n", EV_NS(source_lv->GetName()), EV_NS(dest_lv->GetPatternType().GetName()));
	    
	    // display message to the user via Ev_exec to tell them which translation setup object is being used
	    // to perform the pattern translation.
//	    printf ("%s", EV_NS(buf));
	}
	if (status != 0) return status;
	
	
#endif // !defined(STAND_ALONE)
	
    }


#if !defined(STAND_ALONE)
    if (full_translation) {
	EVO_TIPattern* tipat = source_lv->GetParentObj();
	tipat->EnableFlexFileSharing();
	EVf_FlexToc* filetoc = NULL;
	if (tipat ==  NULL) return -1;
	int segment_index = tipat->GetSegmentIndex(source_lv->GetSegmentId());

	// Open the flex file in update mode, this will set the  FilePtr so subsiquent calls
	// to OpenFlexFile will return the pointer not open the file.
	EVf_FlexFile* fileptr  = source_lv->OpenFlexFile(EVf_Update, source_lv->GetExt(), filetoc, segment_index);
    }
#endif // !defined(STAND_ALONE)


    
#if defined(STAND_ALONE)
    SetupLVsForCompileTranslation();
#endif // !defined(STAND_ALONE)
    

    return status;
}



//----------------------------------------------------------------------------------------------------
// Initializes the Dest PatternLVs for compile translation. 
//----------------------------------------------------------------------------------------------------
int TranslationObj::
SetupLVsForCompileTranslation()
{
  int status = 0;

  int lvindex = 0;
  int num_destlvs = DestLV.LargestDefined() +1;
  for (lvindex = 0; lvindex < num_destlvs; lvindex++)
    {
      // create the translation method required for the translation
      // and store it in a  pointer in the TranslationMethod data member.
      PatternLV* dest_lv = DestLV[lvindex].dref();
      if (dest_lv == NULL) return -1;
      
      // open the workspace for the translated patternlv object.
      status =  dest_lv->OpenSession(EV_WS_SEQUENTIAL, FALSE, FALSE, true);

      if (status != 0)
	return -1;
    }

  PatternLV* source_lv = SourceLV.dref();
  if (source_lv == NULL) return -1;
 
  return status;
}


//----------------------------------------------------------------------------------------------------
// This method destructs the BaseTranslationMethod object, and clears the pointer 
// which are contained in the TranslationObject. This method will be called after
// the pattern compile/translation is completed.
//----------------------------------------------------------------------------------------------------
void TranslationObj::
TranslationComplete(boolean trans_error)

{
    int num_destlvs = GetNumDestLVs();
    for (int lvindex = 0; lvindex < num_destlvs; lvindex++)  {
	
	PatternLV* dest_lv = DestLV[lvindex].dref();
	if (dest_lv) {
            bool isCompleteTranslation = (dest_lv->GetTranslationType() == LV_CompleteTranslation);
            if (isCompleteTranslation) {
#if !defined(STAND_ALONE)
	        bool opened_ws = FALSE;
	        WSVectorDataStorage* ws_ptr = dest_lv->GetWSPtr(opened_ws);
	        if ((ws_ptr != NULL) && ws_ptr->WSRemovable()) {
		    // removable work space is already open for this load variation. RemoveRemovableWS
		    // destructs the workspace and removes it from the list of removable workspaces.
		    EV_CURTP->Stage2()->RemoveRemovableWS(dest_lv);
                }
                else
#endif
		   dest_lv->CloseSession();
            }
	    if(trans_error) 
                dest_lv->SetTranslationState(LV_TranslationNeeded);
	    else {
		dest_lv->SetTranslationState(LV_TranslationDone);
		//		dest_lv->SetupTranslation(LV_NoTranslation);
	    }

#if !defined(STAND_ALONE)
	    dest_lv->ChangeNotify((EVP_PatternLVStatus)(EVP_PatternStale | EVP_ChangeLabel), EVP_PatLVMarkDirty);   // resync the thread
	    dest_lv->SetFileDirtyBits(LV_TranslationDirty);  // force the LVEntryRec to be updated, update the TranslationCount
#endif
	}
    }
    if(trans_error) 
	SourceLV->SetTranslationState(LV_TranslationNeeded);
    else 
	SourceLV->SetTranslationState(LV_TranslationDone);

#if !defined(STAND_ALONE)
    EV_TESTPROGSTATE state =  EV_CURTP->GetState(); // get the current state the status message

    // reset the notify message in operator tool (blink for each pattern)
    EV_CURTP->NotifyState(state);

#if PHASE_EXEC_LIB
    // remove te micro-instruction Cache
    EVP_MicroInstDataManager::Instance()->RemoveMicroInstTable(SourceLV->GetPatternLVID());
#endif

#endif // !defined(STAND_ALONE)

    

   // disable caching for the VectorIdTable
    EVP_IDLookupTable* vectorid_table = EVP_VectorID::GetVectorIdTable();
    vectorid_table->DisableCache();

   // disable caching for the GwidTable
    EVP_IDLookupTable* idgwid_table = EVP_IdGWID::GetIdGWIDTable();
    idgwid_table->DisableCache();
}












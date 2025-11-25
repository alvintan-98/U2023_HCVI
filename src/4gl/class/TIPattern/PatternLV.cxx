/****************************************************************************
   Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

   Module:
      PatternLV.cxx

   Created:
      3/15/93

   Purpose:
      Definition of the 4gl Pattern Load Variation.

   History:
      3/15/93     GLT   Created
      04/28/1997  HFZ   Added GetPhysicalAddr member function as part of the
                        pattern location report requirements.
      01/04/2000  GLT   Modified to remove unused code in preparation for stand alone compiler.

 ***************************************************************************/

#include <TIPattern.hxx>
#include <PatternGroup.hxx>
#include <unistd.h>
#include <filestuff.h>
#include <signal.h>

#if !defined(STAND_ALONE)
#include <WFTData.hxx>
#include <PatSetup.hxx>
#include <UTL_ModelInterface.h>
#include <GhostExec.hxx> // sbadalya 157757 06-01-2015
#endif //!defined(STAND_ALONE)

#include "UTLErrorHandler.hxx"
#include <algorithm> 
#include <sstream>

VM_PatDataPerDataRatio PatternLV::sm_AliasGroupIdContainer;
VM_PatDataPerDataRatio PatternLV::sm_PSelIdContainer;
VM_PatDataPerDataRatio PatternLV::sm_DirIdContainer;

#if defined(STAND_ALONE)
MicroInstParser*     PatternLV::MicroInstParserArray[UTL_END_PATTERN_CONTENT_TYPES] = {NULL};
int PatternLV::VerboseTransValidate = FALSE;
int PatternLV::TriggerInstrLine = -1;
EVP_PatternGroup*   PatternLV::cache_pg_ptr = NULL;
PatternErrorObject* PatternLV::cache_error_ptr = NULL;
VM_IntArray         PatternLV::directionDirArray(0,1,0);
EVP_PatternGroup* PatternLV::cache_domain_pins_pg_ptr = NULL;
#endif // defined(STAND_ALONE)

std::string &PatternLV::GetTriggerInstr()
{
    static std::string *trigInstr = new std::string;
    return *trigInstr;
}

EVP_PerPinVecData    PatternLV::MultiAliasData;
EVP_PerPinPatSelData PatternLV::MultiPatSelData;
EVP_PerPinDirData    PatternLV::MultiDirData;
int16**              PatternLV::ScanIdToCellId = NULL;

#include <TriggerRefId.hxx>

#if PHASE_EXEC_LIB
#define do_SEMAPHORE_CHECKS
#endif

#ifdef do_SEMAPHORE_CHECKS
#define CHECK_SEM tr_check_shm_sem_c CheckSem (__FILE__, __LINE__)
#else
#define CHECK_SEM
#endif

using namespace std;

/****************************************************************************/
/*  PatternLV   : constructor to create the load variation object            */
/****************************************************************************/

#if !defined(STAND_ALONE)
PatternLV::
PatternLV(EV_PatternType pattern_type,
          const BaseSymbolPtr &back_ptr,
	  int segment_index,
	  int cpgid_value,
          EVf_OpenMode file_mode):
#else
PatternLV::
PatternLV(EV_PatternType pattern_type,
          const BaseSymbolPtr &back_ptr,
	  int,
	  int cpgid_value,
          EVf_OpenMode file_mode):
#endif // defined(STAND_ALONE)


#if !defined(STAND_ALONE)
  BaseStatusObj(EV_PATTERN_LV),                       // BaseStatusObj constructor
#else
  BaseStatusObj(),
#endif // defined(STAND_ALONE)
  Size(0),                                               // initialize the size
  PatternCount(0),                                       // Pattern count for this load variation
  Pattern_type (pattern_type),                           // initialize the pattern type
  file_open_mode(file_mode),                             // initialize the file open mode
  work_space_mode (EV_WS_RANDOM),                        // initialize the work space mode to be random access
  lv_pins(),                                             // initialize list of pins used in this LV.
  pin_types(BASE_SHMINFO, 0, 32, 0),                     // initialize pin rates for pins used in lv (unused pins rate = 0)

#if !defined(STAND_ALONE)
  LVFileDirtyBits (LV_PinTypesDirty),  // file dirty bits for global load variation data
#else
  LVFileDirtyBits (LV_StandAloneDirty),                  // file dirty bits for global load variation data
#endif // !defined(STAND_ALONE)
  vec_offset(-1),                                        // vector offset of the current vector, used in compile/decompile
  vector_data(),                                         // initialize vector data array used for vector compilation
  default_header_id(),                                   // header id of the default vector
  default_subset_header_id(),                            // header id of the default subsetp pins
  DefaultWFTName(),                                      // waveform id of the default WFTName
  VectorIDdata(),                                        // contains  HeaderID/WftrefID pair
  DefVectorData(),                                       // contains a list of Default vectors compiled for different wftrefs
  DefaultVectorString(),                                 // pointer to default vector string
  ScanSupportDataPtr(),                                  // pointer to the scan support data object
  CurrentBackgroundIndex(0),
  EVOXref(),                                             // pointer to EVO line number cross reference
  TranslationVec(0),                                     // vector number to use for partial translations
  TranslationType (LV_CompleteTranslation),              // type of translation to perform.
  TranslationStatus(LV_TranslationUnused),                                  // status of the last translation
  TranslationState(LV_TranslationNeeded),                // State of pattern, translation needed, in progress, done
  PatternLabels(this),                                   // Pattern Label table, contains all labels for this LV.
  MicroInstDataPtr(),                                    // pointer to the micro instruction table
  ReferenceTablePtr(),                                   // pointer to the micro instruction reference table
  WorkSpaceArray(BASE_SHARED_SHMINFO),                   // initialize the work space ptr array
  TIPatternPtr(back_ptr),                                // initialize the back pointer to the TIPattern parent
  ErrorPtr(),
  cache_file_ptr(NULL),
  cache_file_toc(NULL),
  cache_ws_toc_array_ptr(NULL), // sbadalya 157754 05-20-2015
  cache_ws_ptr(NULL),
  PrevVectorData(),                                      // Data values for previous vector (used for cell transitions)
  NextVectorData(),                                      // Data values for next vector (used for cell transitions)
  CellTransitionTable(),                                 // contains list of cell to cell transitions that occured in this pattern
  ScanDataPtr(),
  TriggerRefDataPtr(),
  DspSupportDataPtr(),
  CurrentMicroInstr(NULL),
  IncrementalEditSupportPtr(),
  SegmentId(0),
  cpgid(cpgid_value),                                    // initialize the common pattern group id
#if !defined(STAND_ALONE)
  lv_wftids(BASE_TYPED_SHMINFO, 1,0),                    // initialize array of wftids for this load variation
  PatternLoadDataPtr(),
  //  CachedCommentVectorNum(-1),
  //  CachedComment(NULL),
  LWFTRefIdtoGWFTRefId(BASE_TYPED_SHMINFO, -1, 5, 0),
  LSHIdtoGSHId(BASE_TYPED_SHMINFO, 5, 0),
  LVectorIdtoVectorId(BASE_TYPED_SHMINFO, 1, 1),
  LCellIdToCellId(BASE_TYPED_SHMINFO, -1, 1),
  LWFTRefGroupIdtoGroupId(BASE_TYPED_SHMINFO, -1, 5, 0),
  LLabelIdToGLabelId(BASE_TYPED_SHMINFO, -1, 5, 0),
  CPGPatternId(-1),
  SegmentLookup(),
  PatternLVID(EV_CURTP -> AllocatePatternLVID(this)),
#else
  SignalHeaderUsed(BASE_TYPED_SHMINFO, 0, 10, 10),
  HeaderIdsUsedInPat(BASE_SHMINFO, 1, 5),
  CachedSegmentLookup(NULL),
  PatternLVID(SAC_TestProg::AllocatePatternLVID(this)),
#endif // !defined (STAND_ALONE)
  NumInvalidVectors(0),
  PinAliasMapSupportDataPtr(),
  PinSupportDataPtr(),
  lvector_dir_id(-1),
  m_PSelIdSupport(),
  m_DirIdSupport(),
  m_GWIdSupport(),
  m_DomainPSelIdSupport(),
  m_DomainDirIdSupport(),
  m_DomainGWIdSupport()
{


    Flags.Init();
    Flags.p.NewEvoTranslation = TRUE;
    Flags.p.EditSupportPagedIn = TRUE;

    if (pattern_type.GetPatternContent() == UTL_SCAN_PAT)
	Flags.p.ScanPattern = TRUE;


    EVO_TIPattern* pat		  = (EVO_TIPattern*)TIPatternPtr.dref();
#if !defined (STAND_ALONE)

    cache_ws_ptr = NULL;

    lv_pins = cpgid.GetPatternGroup()->GetUserPins();          // set pins to the same pins as the group to start

    CPGPatternId = cpgid.AddDependent(this);                // add this load variation to the groups dependents

#endif // !defined (STAND_ALONE)

    PatternErrorObject* error_ptr = (PatternErrorObject*)pat->GetErrorObject();
    ErrorPtr			  = error_ptr;

    if (error_ptr != NULL)
    {

#if defined (STAND_ALONE)
      int segment_index = 0;
#endif
        const char* fname = pat->GetFileName();
	const char* pname = pat->GetEpfPathName();
	error_ptr->SetFileName(fname);                        // report the file name to the error object.
	error_ptr->SetPathName(pname);                        // report the pathname to the error object.
        error_ptr->SetObjectName(GetName());                    // report to the error object the name of the object.
        error_ptr->SetPatternType(pattern_type);              // report to the error object the type of pattern
    }

    CreateSegmentLookup();
}

#if !defined (STAND_ALONE)
/****************************************************************************/
/*  PatternLV   : constructor to read the load variation from the flex file    */
/****************************************************************************/
PatternLV::
PatternLV( EV_PatternType pattern_type,
          int   size,
          int   count,
	   const BaseSymbolPtr &back_ptr,
	   int domain_index,
	   int cpgid_value,
	   int rec_instance,
	   EVf_OpenMode file_mode,
	   int& file_load_status):

  BaseStatusObj(EV_PATTERN_LV),                       // BaseStatusObj constructor
  Size(size),                                // initialize the size
  PatternCount(count),                       // Pattern count for this load variation
  Pattern_type (pattern_type),               // initialize the pattern type
  file_open_mode(file_mode),                 // initialize the file open mode
  work_space_mode (EV_WS_RANDOM),            // initialize the work space mode to be random access
  lv_pins(),                                             // initialize list of pins used in this LV.
  pin_types(BASE_TYPED_SHMINFO),
  LVFileDirtyBits(LV_GlobalDirtyBitsClear),  // initialize pattern dirty bits.
  vec_offset(-1),                            // vector offset of the current vector, used in compile/decompile
  vector_data(),                             // initialize vector data array used for vector compilation
  default_header_id(),                       // header id of the default vector
  default_subset_header_id(),                // header id of the default subsetp pins
  DefaultWFTName(),                          // waveform id of the default WFTName
  VectorIDdata(),                            // contains  HeaderID/WftrefID pair
  DefVectorData(),                           // contains a list of Default vectors compiled for different wftrefs
  DefaultVectorString(),                     // pointer to default vector string
  ScanSupportDataPtr(),                      // pointer to the scan support data object
  CurrentBackgroundIndex(0),
  EVOXref(),                                 // pointer to EVO line number cross reference
  TranslationVec(0),                         // vector number to use for partial translations
  TranslationType (LV_CompleteTranslation),  // type of translation to perform.
  TranslationStatus(LV_TranslationUnused),   // status of the last translation
  TranslationState(LV_TranslationNeeded),    // State of pattern, translation needed, in progress, done
  PatternLabels(this),                       // Pattern Label table, contains all labels for this LV.
  MicroInstDataPtr(),                        // pointer to the micro instruction table
  ReferenceTablePtr(),                       // pointer to the micro instruction reference table
  WorkSpaceArray(BASE_SHARED_SHMINFO),       // initialize the work space ptr array
  TIPatternPtr(back_ptr),                    // initialize the back pointer to the TIPattern parent
  ErrorPtr(),
  cache_file_ptr(NULL),
  cache_file_toc(NULL),
  cache_ws_toc_array_ptr(NULL), // sbadalya 157754 05-20-2015
  cache_ws_ptr(NULL),
  PrevVectorData(),                          // Data values for previous vector (used for cell transitions)
  NextVectorData(),                          // Data values for next vector (used for cell transitions)
  CellTransitionTable(),                     // contains list of cell to cell transitions that occured in this pattern
  ScanDataPtr(),
  TriggerRefDataPtr(),
  DspSupportDataPtr(),
  CurrentMicroInstr(NULL),
  SegmentId(0),
  lv_wftids(BASE_TYPED_SHMINFO, 1,0),        // initialize array of wftids for this load variation
  cpgid(cpgid_value),                        // initialize the common pattern group id
  PatternLoadDataPtr(),
  LWFTRefIdtoGWFTRefId(BASE_TYPED_SHMINFO, -1, 5, 0),
  LSHIdtoGSHId(BASE_TYPED_SHMINFO, 5, 0),
  LVectorIdtoVectorId(BASE_TYPED_SHMINFO, 1, 1),
  LCellIdToCellId(BASE_TYPED_SHMINFO, -1, 1),
  LWFTRefGroupIdtoGroupId(BASE_TYPED_SHMINFO, -1, 5, 0),
  LLabelIdToGLabelId(BASE_TYPED_SHMINFO, -1, 5, 0),
  CPGPatternId(0),
  SegmentLookup(),
  IncrementalEditSupportPtr(),
  NumInvalidVectors(0),
  PatternLVID(EV_CURTP -> AllocatePatternLVID(this)),
  PinAliasMapSupportDataPtr(),
  PinSupportDataPtr(),
  lvector_dir_id(-1),
  m_PSelIdSupport(),
  m_DirIdSupport(),
  m_GWIdSupport(),
  m_DomainPSelIdSupport(),
  m_DomainDirIdSupport(),
  m_DomainGWIdSupport()
{

    Flags.Init();

    CHECK_SEM;
    cache_ws_ptr = NULL;

    EVO_TIPattern* pat		  = (EVO_TIPattern*)TIPatternPtr.dref();
    PatternErrorObject* error_ptr = (PatternErrorObject*)pat->GetErrorObject();
    ErrorPtr			  = error_ptr;
    if (error_ptr != NULL)
    {
        error_ptr->SetObjectName(GetName());                      // report to the error object the name of the object.
        error_ptr->SetPatternType(pattern_type);             // report to the error object the type of pattern
        error_ptr->DisableLimitCheck();                      // disable checking for a maximum number of errors
    }

    CreateSegmentLookup();

    file_load_status = ReadLoadVariationFromFile (domain_index, rec_instance);

}
#endif // !defined (STAND_ALONE)



//****************************************************************************/
//*  ~PatternLV   : destructor for the load variation object.                */
//****************************************************************************/

PatternLV::
~PatternLV()

{
  CHECK_SEM;


#if !defined (STAND_ALONE)

  DisableCache();

  EVP_PatternGroup* cpg = GetPGPtr();
  
  if ( cpg != NULL) {
      cpg->RemoveDependent(this);
      
      // dellocate the pin groups used by the pattern if they are different than
      // the pin groups in the PatternGroup.
      if ((int)lv_pins != (int)cpg->GetUserPins())
	  lv_pins.Deallocate();
  }



#endif // !defined (STAND_ALONE)

  DeleteMulitAliasData();
  MultiPatSelData.clear();
  MultiDirData.clear();
    

#if !defined(STAND_ALONE)
  UnSubmitPatternCells();                                          // unsubmit all Cells used by this pattern

  // Check if this is the last LV using this pattern group
  // if so, call ClearUsage with TRUE to delete WFTData instance
  // in any case, remove the wftids used in this pattern
  if ((cpg != NULL) && (cpg->GetNumDependents() == 1))
    lv_wftids.ClearUsage(TRUE);
  else
    lv_wftids.ClearUsage(FALSE);

  int num_headers_used  = LSHIdtoGSHId.LargestDefined() +1;
  for (int header_index = 0; header_index < num_headers_used; header_index++)
    {
      EV_HeaderId shid = EV_HeaderId(LSHIdtoGSHId[header_index]);
      if (shid.Valid())
	{
	  EVO_SignalHeader* sh = shid.GetHeader();
	  if (sh != NULL) {
	    sh->DelAncestor(this);
            sh->Destruct();
          }
	}
    }


#endif // !defined(STAND_ALONE)


  PatternLabels.Clear();                                       // remove the labels from this load variation, this will
  // delete the label expression
  if (Flags.p.ReferenceTableUsed)                                      // remove the micro instruction references
    {
      MicroInstRefTable* ref_table = ReferenceTablePtr.dref();
      delete ref_table;
      Flags.p.ReferenceTableUsed = FALSE;
    }

  if (Flags.p.MicroInstTableUsed)                                      // remove the Micro instruction table
    {
      MicroInstTable* micro_inst_table = MicroInstDataPtr.dref();
      delete micro_inst_table;
      Flags.p.MicroInstTableUsed = FALSE;
    }


  PatternEvoXref* evo_xref = EVOXref.dref();              // remove the EVO xref
  if (evo_xref) delete evo_xref;

  bool opened_ws = FALSE;
  WSVectorDataStorage* ws_ptr = GetWSPtr(opened_ws);
  if (ws_ptr  != NULL) {
#if !defined (STAND_ALONE)
      if (ws_ptr->WSRemovable()) {
	  // removable work space is already open for this load variation. RemoveRemovableWS
	  // destructs the workspace and removes it from the list of removable workspaces.
	  EV_CURTP->Stage2()->RemoveRemovableWS(this);
      }
      else 
#endif // !defined (STAND_ALONE)
      {
          // close the workspace if it was opened
          int num_ws = WorkSpaceArray.LargestDefined() + 1;
          for (int ii = 0; ii < num_ws; ++ii) {
              WSVectorDataStorage* ws_ptr = WorkSpaceArray[ii].dref();
              if (ws_ptr != NULL) {
                  delete ws_ptr;
                  ws_ptr = NULL;
                  WorkSpaceArray.Zap(ii);
              }
          }
          ws_ptr = NULL;
      }
  }

  if (IsScanPattern()) {
      WSVectorDataStorage* scan_ws_ptr = GetScanWSPtr(opened_ws);
      if (scan_ws_ptr != NULL)
	  delete scan_ws_ptr;
      EVP_ScanSupportData* scanSubObj = GetScanSupportData();
      if (scanSubObj != NULL)
	  scanSubObj->SetScanWSPtr(NULL);
  }


  EVP_ScanSupportData* scan_support = ScanSupportDataPtr.dref();
  if (scan_support != NULL) {
      delete scan_support;
      ScanSupportDataPtr.SetNull();
      CurrentBackgroundIndex = 0;
  }

  DefaultVectorString.free();

  // clear the LVEntry record in the TIPattern for this LoadVariation
  EVO_TIPattern* parent_obj  = (EVO_TIPattern*) GetParentObj();
  parent_obj->ClearLoadVariationPtr(Pattern_type.GetDataRatio(), GetSegmentId(), this);

#if !defined (STAND_ALONE)
#endif // !defined (STAND_ALONE)

#if defined(STAND_ALONE)
  delete[] ScanIdToCellId;
  ScanIdToCellId = NULL;
  GetTriggerInstr().clear();
#endif

  EV_SegmentLookup* seglookup = GetSegmentLookupI();
  delete seglookup;


  //TR_DEBUG0(LAM_TOOL,BIT_0,0,"EXIT ~PatternLV()");

  // destruct sub objects
  EVP_ScanData* scan_support_data = GetScanData();
  delete scan_support_data;

#if !defined (STAND_ALONE)
  EVP_IncrementalEditSupport* inc_edit_support = GetIncrementalEditSupport();
  delete inc_edit_support;
#endif

  EVP_TriggerRefData* trigger_ref_data = GetTriggerRefData();
  delete trigger_ref_data;

  EVP_DspSupportData* dsp_data = GetDspSupportData();
  delete dsp_data;
  
#if !defined (STAND_ALONE)
  EVP_PatternLoadData* pat_load_data = GetPatternLoadData();
  delete pat_load_data;
  

  EV_CURTP -> DeallocatePatternLVID(PatternLVID);

#endif

#if defined(PHASE_EXEC_LIB) || defined(STAND_ALONE)
  EVP_MicroInstDataManager::Instance()->RemoveMicroInstTable(PatternLVID);
#endif 

  EVP_PinAliasMapSupportData* pinAMSupDataPtr = PinAliasMapSupportDataPtr.dref();
  if (pinAMSupDataPtr != NULL) {
    delete pinAMSupDataPtr;
    PinAliasMapSupportDataPtr.SetNull();
  }
  EVP_PinSupportData* pinSupDataPtr = PinSupportDataPtr.dref();
  if (pinSupDataPtr != NULL) {
    delete pinSupDataPtr;
    PinSupportDataPtr.SetNull();
  }

  delete cache_ws_toc_array_ptr; // sbadalya 157754 05-20-2015

  // sbadalya 157757 05-25-2015
#if defined (PHASE_EXEC_LIB)
  UTL_PatternTask(UTL_DestructPatternLV, PatternLVID);
#elif (PHASE_EV_LIB)
  EV_Command(EXEC_DESTRUCT_PATTERNLV, BaseSharedObjectPtr::SHMNULL(), (int16)PatternLVID);
#endif
}


//------------------------------------------------------------------------------------------------
// Return the GenericPatternLV object for this PatternLV. 
//------------------------------------------------------------------------------------------------
PatternLV* PatternLV::GetGenericPatternLV() const
{
    PatternLV* patlv = (PatternLV*)this;
    if (Pattern_type.GetDataRatio() != EVP_ExecuteSource) {
	EVO_TIPattern* tipat = GetParentObj();
	if (tipat != NULL) {
	    int segment_index = tipat->GetSegmentIndex(SegmentId);
	    patlv = tipat->GetGenericPatternLVI(segment_index);
	}
    }
    return patlv;
}


//-------------------------------------------------------------------------------------------------------
// Returns the name of the Domain for the PatternLV object.
//-------------------------------------------------------------------------------------------------------
const char* PatternLV::
GetDomainName() const
{
    EVO_TIPattern* tipat = GetParentObj();
    int domain_index = tipat->GetDomainIndex(SegmentId);
    return tipat->GetDomainName(domain_index);
}


//****************************************************************************/
//* Returns the name of the pattern object.
//****************************************************************************/
const char* PatternLV::
GetName() const
{
  return TIPatternPtr->GetName();
}

//****************************************************************************/
//* Returns the name of the pattern object.
//****************************************************************************/
const char* PatternLV::
GetDefaultVectorString() const
{
  return DefaultVectorString.dref();
}

/****************************************************************************/
/*  operator=   : copy (clone) a load variation object.                    */
/****************************************************************************/

PatternLV& PatternLV::
operator=(PatternLV&)

{
    CHECK_SEM;

    //TR_DEBUG0(LAM_TOOL,BIT_0,0,"ENTER PatternLV& operator=()");
    //TR_DEBUG0(LAM_TOOL,BIT_0,0,"EXIT PatternLV& operator=()");
    return *this;
}

PatternErrorObject  * PatternLV::
GetErrorPtr()
{
	if (cache_error_ptr == NULL || Flags.p.no_cache)
	cache_error_ptr = ErrorPtr.dref();
	return cache_error_ptr;
}

int PatternLV::
SetFileOpenMode(EVf_OpenMode file_mode)
{
    file_open_mode = file_mode;
    bool opened_ws = FALSE;
    WSVectorDataStorage* ws_ptr	= GetWSPtr(opened_ws);

    if (ws_ptr !=  NULL)
	ws_ptr->SetFileOpenMode(file_mode);

    if (Pattern_type.GetDataRatio() == EVP_ExecuteSource) {
	if (IsScanPattern()) {
	    WSVectorDataStorage* scan_ws_ptr = GetScanWSPtr(opened_ws);
	    if (scan_ws_ptr) {
		scan_ws_ptr->SetFileOpenMode(file_mode);
	    }
	}

        EVO_TIPattern* pat = (EVO_TIPattern*)TIPatternPtr.dref();
        if (pat == NULL) return -1;
        EVP_PatternGroup* pg_ptr = GetPGDomainPinsPtr();
        if (pg_ptr == NULL) return -1;
	
        int segment_index = pat->GetSegmentIndex(GetDomainId());
        int num_data_ratios = pg_ptr->GetNumDataRatios(segment_index);
        if (num_data_ratios <= 0) return -1;
	
        bool data_ratio_1_processed = false;
        for (int data_ratio_index = 0; ((data_ratio_index < num_data_ratios) || (data_ratio_1_processed == false)); ++data_ratio_index) {
            int data_ratio = (data_ratio_index < num_data_ratios) ? pg_ptr->GetDataRatio(segment_index, data_ratio_index) : 1;
            if (data_ratio <= 0) return -1;
            if (data_ratio == 1) data_ratio_1_processed = true;

            WSVectorDataStorage* ratio_ws_ptr = GetDataRatioWSPtr(data_ratio);
            if (ratio_ws_ptr == NULL) return -1;
	    
            // update the file, create all data
            ratio_ws_ptr->SetFileOpenMode(file_mode);
        }
    }

    return 0;
}

EVO_TIPattern* PatternLV::
GetParentObj() const
{
    return (EVO_TIPattern*)TIPatternPtr.dref();
}

TSLabelData& PatternLV::
GetLabelTable() const
{
    PatternLV * const non_const_this = ( PatternLV * const)this;
    return non_const_this->PatternLabels;
}


//*******************************************************************************************************/
// Returns TRUE if the LoadVariation or the work space for this Load Variation is dirty. If neither is
// dirty FALSE is returned.
///*****************************************************************************************************/
int PatternLV::
PatternDirty()

{
    if (NumInvalidVectors > 0) {
        ostringstream errMsg;
        errMsg << "Error, cannot save pattern " << EV_NS(GetName())
               << " because it contains empty vectors";
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str());
	return FALSE;
    }


    bool opened_ws = FALSE;
    WSVectorDataStorage* ws_ptr	= GetWSPtr(opened_ws);
    int ws_dirty = 0;

    if (ws_ptr == NULL)
	ws_dirty = FALSE;
    else
	ws_dirty = ws_ptr->FileUpdateRequired();

    int lv_dirty = (LVFileDirtyBits != LV_GlobalDirtyBitsClear) || Flags.p.OverlayedPat || ws_dirty;
    return lv_dirty;
}






//*******************************************************************************************************
// This method writes all the dirty PatternLV info and any dirty WorkSpace blocks the to .flex file.
// The flex file will be opened, modified and closed by this method. This method is called by the
// ObjectProcessor Save function. If change_overlay_path is TRUE and the pattern is Overlayed, the
// epf path will be set back to the original path when the epf data is writen.
//*******************************************************************************************************
int PatternLV::
WriteFlexFile (boolean change_overlay_path)

{
    CHECK_SEM;
    int status	 = 0;
    PatternErrorObject *error_ptr = GetErrorPtr();
    EVO_TIPattern* pat = (EVO_TIPattern*)TIPatternPtr.dref();
    EVP_PatternGroup *pg_ptr  = GetPGPtr();


#if !defined(STAND_ALONE)
    // If the pattern is an overlayed pattern we need to change the directory path
    // to the original directory (the user has requested to save the overlayed pattern)
    // and then set the dirty bits to force the pattern group to be written).
    if (Flags.p.OverlayedPat && change_overlay_path)
    {
        const char* orig_path = pat->GetOrigEpfPathName();
        const char* cur_path = pat->GetEpfPathName();
        if (strncmp(cur_path, "/tmp", 4) == 0)
            pat->SetEpfPathName(orig_path);
    }
#else
    //change_overlay_path;
#endif // !defined(stand_alone)

    // open the Flex file and check for errors (OpenFlexFile processes the error
    // by creating a user error message in the error object.
    int segment_index = pat->GetSegmentIndex(GetSegmentId());
    cache_file_ptr = OpenFlexFile(EVf_Update, GetExt(), cache_file_toc, segment_index);
    if (cache_file_ptr == NULL) return -1;


    // The pattern is no longer overlayed
#if !defined(STAND_ALONE)
    Flags.p.OverlayedPat    = FALSE;
#endif // !defined(STAND_ALONE)

    SetFileOpenMode(EVf_Update);

    // write out the sections that are dirty in the PatternLV and WorkSpace
    // then close the file.
    status = UpdateFlexFileContents();

    SetFileOpenMode(EVf_ReadOnly);                         // reset the file open mode to read only

    if (status == 0)
      // clear all the file dirty bits
      LVFileDirtyBits = LV_GlobalDirtyBitsClear;
    cache_file_ptr = NULL;
    cache_file_toc = NULL;

    return status;
}





//****************************************************************************
// Removes the flex file at the directory associated with this pattern.
// The extension allows this.method to also be used to remove .flex.bak files.
// Returns TRUE if Pattern File was removed successfully and FALSE if it not.
//****************************************************************************
int PatternLV::
RemovePatternFile(const char* file_ext)

{
    EVO_TIPattern* pat = (EVO_TIPattern*)TIPatternPtr.dref();
    char pat_file[PATH_MAX];
    const char* pat_path = pat->GetEpfPathName();

    const char* filename = pat->GetFileName();
    sprintf (pat_file, "%s%s", EV_NS(filename), EV_NS(file_ext));

    const char* pat_filepath = NULL;
    // check to see if the file exists, TRUE read mode, returns NULL if file does not exist
#if !defined(STAND_ALONE)
    const char* loadFilePath = dir_part(pat->GetAioLoadFromFile());
    if(loadFilePath != NULL && strcmp(loadFilePath,"") != 0)
	pat_filepath = ResolveObjectFile(pat_file, pat_path, TRUE, loadFilePath, false);
#endif

    if (pat_filepath == NULL)
      pat_filepath = ResolveObjectFile(pat_file, pat_path, TRUE, GetAIODefaultPath(), false);

    int file_removed = FALSE;
    if (pat_filepath != NULL)
    {
        if (access(pat_filepath, W_OK)) {
            PatternErrorObject errobj;
            errobj.SetFileName(pat_file);
            errobj.SetErrorType(EVP_Error_RemoveReadOnly);
            errobj.DisplayErrorMsg(0);
            return(FALSE);
        }
	unlink (EV_NS(pat_filepath));
	file_removed = TRUE;
    }

    return file_removed;
}

//****************************************************************************
// Removes the content of the load variation from the .flex file. Returns TRUE if load variation was removed and
// FALSE if it did not exist in the .flex file. Note: if this file contains more than one load variation
// the file is not removed only the contents of the load variation. The space used by this load variation
// is put back on the freelist so it can be reused.
//****************************************************************************
int PatternLV::
RemoveLVFromFile()

{
    // open the Flex file and check for errors (OpenFlexFile processes the error
    // by creating a user error message in the error object.
  EVf_FlexToc* toc = NULL;
  EVf_FlexFile* flexfile = NULL;
  EVO_TIPattern* pat = (EVO_TIPattern*)TIPatternPtr.dref();


  int segment_index = pat->GetSegmentIndex(GetSegmentId());
  flexfile = OpenFlexFile(EVf_Update, GetExt(), toc, segment_index);
  if (flexfile == NULL) return -1;

  // Value 1 is used to differentiate between old files (lv_index is based on
  // tester type and old execution mode), and new files (lv_index is based on new
  // execution mode
  int file_type = toc->GetValue1();
  int instance = 0;
  EVf_FlexToc* data_ratio_toc = GetDataRatioToc(segment_index, pat, toc, instance);
  if (data_ratio_toc == NULL) {
      // the is no pattern for this data ratio yet, this happens when creating new patterns or cloned patterns.
      // nothing to remove for this PatternLV.
      flexfile->CloseFile();
      delete flexfile;
      pat->DisableFlexFileSharing();
      return 0;
  }


  EVf_FlexToc* lv_toc = data_ratio_toc->RetrieveSubToc(instance);    // get load variation entry toc
  if (lv_toc == NULL)
    {
      flexfile->CloseFile();
      delete flexfile;
      pat->DisableFlexFileSharing();

      return -1;
    }

  // remove all the data used by this load variation
  lv_toc->RemoveAllSections();

  // remove the toc for this load variation
  data_ratio_toc->RemoveToc(instance);

  // remove the lv_entry rec for this load variation.
  data_ratio_toc->RemoveSection(EVf_LVEntryData_ID, instance);

  flexfile->CloseFile();
  delete flexfile;
  pat->DisableFlexFileSharing();

  return 0;
}




//--------------------------------------------------------------------------------
// Removes the Cell Data from the group for this load variation and the X2
// load variation if it exits. This method has two modes of operation, 1.
// removing CellData after compile errors and 2. removing cell data from previously
// compiled epf files. The return status will be 1 if no epf exists, 0 if the
// epf exists and no errors occured and -1 if  errors occured in Removing the
// load varition.
//--------------------------------------------------------------------------------
int PatternLV::
RemoveLoadVariation(const char* file_ext, int errors_detected)

{
  int status = 1;
#if defined(STAND_ALONE)


  char pat_file[PATH_MAX];
  EVO_TIPattern *tipat = GetParentObj();

  const char* pat_path = tipat->GetEpfPathName();
  const char* filename = tipat->GetFileName();
  sprintf (pat_file, "%s%s", EV_NS(filename), EV_NS(file_ext));

  const char* pat_filepath = NULL;
  if (pat_filepath == NULL)
    pat_filepath = ResolveObjectFile(pat_file, pat_path, TRUE, GetAIODefaultPath());

  if (pat_filepath != NULL)
    {
      if (errors_detected == FALSE)
	return status;

      // remove the old  file
      RemovePatternFile(file_ext);
    }

#endif // defined(STAND_ALONE)
  return status;
}








/****************************************************************************/
/*                                                                            */
/****************************************************************************/
int PatternLV::
DefinePins(int domain_index, const EV_HeaderId* l_header_ids, int num_headers)

{
  CHECK_SEM;
  EVP_PatternGroup *pg_ptr = GetPGPtr();
  EVO_TIPattern *tipat = GetParentObj();
  int domainid = tipat->GetDomainId(domain_index);

#if !defined(STAND_ALONE)
  EVP_TimesetLookupType ltsa_type = EVP_MixedCards;
  
  int num_pins = pg_ptr->GetNumPins();
  if (num_pins == 0)
    {
      pg_ptr->DefineGroupPins(l_header_ids, num_headers, ltsa_type);
    }
#else
  int num_pins	     = pg_ptr->GetNumPins();
  if (num_pins == 0)
    pg_ptr->DefineGroupPins(l_header_ids, num_headers);

  int segin = domain_index;
#endif // !defined(STAND_ALONE)

  if (domainid == 0) {
      lv_pins = (int)pg_ptr->GetUserPins();        // set the load variation pins
  }
  else {
      EV_Pgid new_pins;
      new_pins.Allocate();
      pg_ptr->CreatePinGroup(new_pins, l_header_ids, num_headers);
      lv_pins = new_pins;
  }

  // Get the pin rates for all the pins in the load variation

  int total_pins = (int)lv_pins.Largest() +1;        // get the pin number of the largest pin used in this pattern
  pin_types.PreSize(total_pins);                    // initialize pin types to EV_WS_PIN_NOT_USED for all pins
  short* ptypes = pin_types.GetArray();            // get a pointer to the pin rate array


  for (int index = 0; index < num_headers; index++)   // merge the pins from all the headers into Pins
    {
      EVO_SignalHeader *sh = l_header_ids[index].GetHeader();


      int header_id = (int)sh->GetHeaderId();

      int num_signals	     = sh->GetNumSignals();
      for (int count = 0; count < num_signals; count++)
        {
	  const BaseSignalHeaderRec *rec = sh->GetSignalHeaderRec(count);
	  ev_signal_header_type type = rec->GetType();
	  int pin_index		   = rec->GetWSIndex();
	  switch (type)
	    {
	    case EV_SIGNAL_HEADER_BUS_REC:
	      {
		int pins_in_bus = 0;
		SignalHeaderBusRec *srec = (SignalHeaderBusRec*)rec;
		EV_Pgid bus_pins	 = srec->GetPgid();
		int* bus_pin_list	 = bus_pins.GetPinList(pins_in_bus);    // get the list of pins in this bus
		for (int bus_index = 0; bus_index < pins_in_bus; bus_index++)
		  ptypes[bus_pin_list[bus_index]] =  EV_WS_NORMAL_PIN;                         // set the rate for all pins in the bus
	      }
	    break;
	    case EV_SIGNAL_HEADER_SCAN_REC:
	      ptypes[pin_index] = EV_WS_SCAN_PIN;
	      break;
	    default:
	      ptypes[pin_index] = EV_WS_NORMAL_PIN;
	      break;
	    }
        }
    }



  LVFileDirtyBits = LVFileDirtyBits | LV_PinTypesDirty;                // rate array is now dirty
  return 0;
}


//-------------------------------------------------------------------------------------------------------
// Define the pins that are used in translated patternlv. 
//-------------------------------------------------------------------------------------------------------
void PatternLV::
DefinePins (std::vector<int>& patPins)
{
    
    int total_pins = *std::max_element(patPins.begin(), patPins.end());
    pin_types.PreSize(total_pins);                    // initialize pin types to EV_WS_PIN_NOT_USED for all pins
    short* ptypes = pin_types.GetArray();            // get a pointer to the pin rate array
    lv_pins.Allocate();

    vector<int>::iterator pin_it;
    for (pin_it = patPins.begin(); pin_it != patPins.end(); pin_it++) {
	int pin_pgidv = *pin_it;
	ptypes[pin_pgidv] = EV_WS_NORMAL_PIN;
	EV_Pgid pin_pgid(pin_pgidv);
	lv_pins.GetData()->AddPin(pin_pgid);                            // add pin to signal list
    }
}

//-------------------------------------------------------------------------------------------------------
// Returns the index SignalHeaderId defined for this pattern.
// For generic patterns this is defined via the PinList and SubsetPins and Scan directive.
//-------------------------------------------------------------------------------------------------------
EV_HeaderId PatternLV::
GetSignalHeadersId(const int header_index) const
{
    EV_HeaderId headerId;
    EVP_PinSupportData* pinSupDataPtr = GetPinSupportData();

    if (pinSupDataPtr != NULL)
    {
        if (header_index == 0)
            headerId = pinSupDataPtr->GetDefaultPinListSignalHeaderId();
        else
        {
            int num_subset_pin_signal_headers = pinSupDataPtr->GetNumSubsetPinSignalHeaders();

            if (header_index <= num_subset_pin_signal_headers)
                headerId = pinSupDataPtr->GetSubsetPinSignalHeaderId(header_index-1);
            else
            {
                EVP_ScanSupportData* scanSupDataPtr = GetScanSupportData();

                if (scanSupDataPtr != NULL)
                    headerId = scanSupDataPtr->GetScanSubsetPinRecordSignalHeaderId
                    (header_index-num_subset_pin_signal_headers-1);
            }
        }
    }

    return headerId;
}


//-------------------------------------------------------------------------------------------------------
// Returns the Number of SignalHeaders defined for this pattern. There must be at least
// one SignalHeader defined. For Generic patterns this is defined via the PinList
// directive.
//-------------------------------------------------------------------------------------------------------
int PatternLV::
GetNumSignalHeadersDefined() const
{
    int num_signal_headers = 0;

    EVP_PinSupportData* pinSupDataPtr = GetPinSupportData();

    if (pinSupDataPtr != NULL)
    {
        EV_HeaderId headerId = pinSupDataPtr->GetDefaultPinListSignalHeaderId();

        if (headerId.Valid())
        {
            num_signal_headers = 1 + pinSupDataPtr->GetNumSubsetPinSignalHeaders();

            EVP_ScanSupportData* scanSupDataPtr = GetScanSupportData();

            if (scanSupDataPtr != NULL)
                num_signal_headers += scanSupDataPtr->GetNumScanSubsetSignalHeaders();
        }
    }

    return num_signal_headers;
}


/****************************************************************************/
/*                                                                            */
/****************************************************************************/
EV_PatternType PatternLV::
GetPatternType () const
{
    return Pattern_type;
}


/****************************************************************************/
/*                                                                          */
/****************************************************************************/
void PatternLV::
InitEVOXref()
{
    PatternEvoXref* evo_xref = EVOXref.dref();
    if (evo_xref != NULL) delete evo_xref;

#if !defined(STAND_ALONE)
    EVOXref = new(BASE_TYPED_SHMINFO) PatternEvoXref(FALSE);
#else
    EVOXref = new PatternEvoXref(FALSE);
#endif // !defined(STAND_ALONE)
}



//--------------------------------------------------------------------------------
// This method is used to convert the vector address to the actual source file line number.
// Note : phase and even_pin is not used as vector_number is in terms of source pattern
//--------------------------------------------------------------------------------
int PatternLV::
GetEVOLineNumber(int vector_number, int& source_line_number, int /* phase */, int /* even_pin */) const
{
  PatternLV * const non_const_ptr = (PatternLV* const) this;

  PatternEvoXref* evo_xref = (*non_const_ptr).EVOXref.dref();
  if (evo_xref == NULL)
    {
      return FALSE;
    }

  if (IsScanPattern() == TRUE) {
      int num_source_vectors = GetPatternSize();
      if (vector_number >= num_source_vectors)
          vector_number = vector_number -1;
  }

  int status;
  if (!evo_xref->GetInvalid())
    status = evo_xref->GetEvoLineNumber(vector_number, source_line_number);
  else {
    // set the line number to flag parent that xref is invalid (too big)
    source_line_number = -1;
    status = TRUE;
  }
  return status;
}




/****************************************************************************/
/*                                                                          */
/****************************************************************************/
void PatternLV::
AddEVOXrefEntry(int evo_line_number, int vector_number)
{
    PatternEvoXref* evo_xref = EVOXref.dref();
    if (evo_xref == NULL) return;

    evo_xref->AddEntry(evo_line_number, vector_number);
    SetFileDirtyBits(LV_PatternEVOXrefDirty);
}





//-------------------------------------------------------------------------------------------------------
// Set the Default AliasMap by name, this version is meant for the tool API and is gated so that it can 
// only be done on the first pattern of the namespace, and that pattern cannot have any vectors in it.
//-------------------------------------------------------------------------------------------------------
void PatternLV::
SetDefaultAliasMapNameIncremental(const char* default_alias_map_name)
{
    if (HeaderFieldsEditable())
    {
        EVP_PinAliasMapSupportData* pinAliasMapDataSupportPtr = AllocatePinAliasMapSupportData();
        if (pinAliasMapDataSupportPtr != NULL) {
            pinAliasMapDataSupportPtr->SetDefaultAliasMapName(default_alias_map_name);
        }
    }
    else
    {
        ostringstream errMsg;
        errMsg << "The default alias map cannot be modified in pattern " << EV_NS(GetName())
               << " because it is used either by vectors within the pattern or other patterns within the namespace";
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str());
    }
}
//-------------------------------------------------------------------------------------------------------
// Set the Default AliasMap by name
//-------------------------------------------------------------------------------------------------------
void PatternLV::
SetDefaultAliasMapName(const char* default_alias_map_name)
{
    EVP_PinAliasMapSupportData* pinAliasMapDataSupportPtr = AllocatePinAliasMapSupportData();
    if (pinAliasMapDataSupportPtr != NULL) {
        pinAliasMapDataSupportPtr->SetDefaultAliasMapName(default_alias_map_name);
    }
}

//-------------------------------------------------------------------------------------------------------
// Get the number of PinAliasMap records defined in pattern
//-------------------------------------------------------------------------------------------------------
int PatternLV::
GetNumPinAliasMapRecords() const
{
    int num_pin_aliasmap_recs = 0;
    EVP_PinAliasMapSupportData* pinAliasMapDataSupportPtr = GetPinAliasMapSupportData();
    if (pinAliasMapDataSupportPtr != NULL) {
        num_pin_aliasmap_recs = pinAliasMapDataSupportPtr->GetNumPinAliasMapRecords();
    }
    return (num_pin_aliasmap_recs);
}

//-------------------------------------------------------------------------------------------------------
// Get the AliasMap name of the index PinAliasMap record
//-------------------------------------------------------------------------------------------------------
const char* PatternLV::
GetPinAliasMapName(int index) const
{
    const char* pin_aliasmap_name = NULL;
    EVP_PinAliasMapSupportData* pinAliasMapDataSupportPtr = GetPinAliasMapSupportData();
    if (pinAliasMapDataSupportPtr != NULL) {
        pin_aliasmap_name = pinAliasMapDataSupportPtr->GetPinAliasMapName(index);
    }
    return (pin_aliasmap_name);
}

//-------------------------------------------------------------------------------------------------------
// Set the Pin AliasMap by name, this version is meant for the tool API and is gated so that it can 
// only be done on the first pattern of the namespace, and that pattern cannot have any vectors in it.
//-------------------------------------------------------------------------------------------------------
bool PatternLV::
SetPinAliasMapNameIncremental(int index, const char* pin_alias_map_name)
{
    bool status = false;
    if (HeaderFieldsEditable())
    {
        EVP_PinAliasMapSupportData* pinAliasMapDataSupportPtr = AllocatePinAliasMapSupportData();
        if (pinAliasMapDataSupportPtr != NULL) {
            status = pinAliasMapDataSupportPtr->SetPinAliasMapName(index, pin_alias_map_name);
            if (status == true) {
                status = pinAliasMapDataSupportPtr->ResyncPerPinAliasMaps();
            }
        }
    }
    else
    {
        ostringstream errMsg;
        errMsg << "The per-pin alias map record cannot be modified in pattern " << EV_NS(GetName())
               << " because it is used either by vectors within the pattern or other patterns within the namespace";
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str());
    }    return (status);
}

//-------------------------------------------------------------------------------------------------------
// Set the Pin AliasMap by name
//-------------------------------------------------------------------------------------------------------
bool PatternLV::
SetPinAliasMapName(int index, const char* pin_alias_map_name)
{
    bool status = false;
    EVP_PinAliasMapSupportData* pinAliasMapDataSupportPtr = AllocatePinAliasMapSupportData();
    if (pinAliasMapDataSupportPtr != NULL) {
        status = pinAliasMapDataSupportPtr->SetPinAliasMapName(index, pin_alias_map_name);
        if (status == true) {
            status = pinAliasMapDataSupportPtr->ResyncPerPinAliasMaps();
        }
    }
    return (status);
}

//-------------------------------------------------------------------------------------------------------
// Get the PinList of the index PinAliasMap record
//-------------------------------------------------------------------------------------------------------
const char* PatternLV::
GetPinAliasMapPins(int index) const
{
    const char* pin_aliasmap_pins = NULL;
    EVP_PinAliasMapSupportData* pinAliasMapDataSupportPtr = GetPinAliasMapSupportData();
    if (pinAliasMapDataSupportPtr != NULL) {
        pin_aliasmap_pins = pinAliasMapDataSupportPtr->GetPinAliasMapPins(index);
    }
    return (pin_aliasmap_pins);
}

#if defined(STAND_ALONE)
//-------------------------------------------------------------------------------------------------------
// Set the PinList of the index PinAliasMap record
//-------------------------------------------------------------------------------------------------------
bool PatternLV::
SetPinAliasMapPgids(int index, EV_Pgid pgid) const
{
    bool status = false;
    EVP_PinAliasMapSupportData* pinAliasMapDataSupportPtr = GetPinAliasMapSupportData();
    if (pinAliasMapDataSupportPtr != NULL) {
        status = pinAliasMapDataSupportPtr->SetPinAliasMapPgids(index, pgid);
    }
    return status;
}

#endif


//-------------------------------------------------------------------------------------------------------
// Set the PinList of the index PinAliasMap, this version is meant for the tool API and is gated so that it can 
// only be done on the first pattern of the namespace, and that pattern cannot have any vectors in it.
//-------------------------------------------------------------------------------------------------------
bool PatternLV::
SetPinAliasMapPinsIncremental(int index, const char* pin_list)
{
    bool status = false;
    if (HeaderFieldsEditable())
    {
        EVP_PinAliasMapSupportData* pinAliasMapDataSupportPtr = AllocatePinAliasMapSupportData();
        if (pinAliasMapDataSupportPtr != NULL) {
            status = pinAliasMapDataSupportPtr->SetPinAliasMapPins(index, pin_list);
            if (status == true) {
                status = pinAliasMapDataSupportPtr->ResyncPerPinAliasMaps();
            }
        }
    }
    else
    {
        ostringstream errMsg;
        errMsg << "The per-pin alias map record cannot be modified in pattern " << EV_NS(GetName())
               << " because it is used either by vectors within the pattern or other patterns within the namespace";
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str());
    }    return (status);
}
//-------------------------------------------------------------------------------------------------------
// Set the PinList of the index PinAliasMap
//-------------------------------------------------------------------------------------------------------
bool PatternLV::
SetPinAliasMapPins(int index, const char* pin_list)
{
    bool status = false;
    EVP_PinAliasMapSupportData* pinAliasMapDataSupportPtr = AllocatePinAliasMapSupportData();
    if (pinAliasMapDataSupportPtr != NULL) {
        status = pinAliasMapDataSupportPtr->SetPinAliasMapPins(index, pin_list);
        if (status == true) {
            status = pinAliasMapDataSupportPtr->ResyncPerPinAliasMaps();
        }
    }
    return (status);
}

//-------------------------------------------------------------------------------------------------------
// Inserts an entry for AliasMap record definition at the given index, this version is meant for the tool 
// API and is gated so that it can only be done on the first pattern of the namespace, and that pattern 
// cannot have any vectors in it.
//-------------------------------------------------------------------------------------------------------
bool PatternLV::
InsertPinAliasMapRecIncremental(int index)
{
    bool status = false;
#if !defined(STAND_ALONE)
    if (HeaderFieldsEditable())
    {
        EVP_PinAliasMapSupportData* pinAliasMapDataSupportPtr = AllocatePinAliasMapSupportData();
        if (pinAliasMapDataSupportPtr != NULL) {
            status = pinAliasMapDataSupportPtr->InsertPinAliasMapRec(index);
        }
    }
    else
    {
        ostringstream errMsg;
        errMsg << "The per-pin alias map record cannot be modified in pattern " << EV_NS(GetName())
               << " because it is used either by vectors within the pattern or other patterns within the namespace";
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str());
    }
#endif
    return (status);
}

//-------------------------------------------------------------------------------------------------------
// Deletes the AliasMap record definition at the given index, this version is meant for the tool API and 
// is gated so that it can only be done on the first pattern of the namespace, and that pattern cannot 
// have any vectors in it.
//-------------------------------------------------------------------------------------------------------
bool PatternLV::
DeletePinAliasMapRecIncremental(int index)
{
    bool status = false;
#if !defined(STAND_ALONE)
    if (HeaderFieldsEditable())
    {
        EVP_PinAliasMapSupportData* pinAliasMapDataSupportPtr = AllocatePinAliasMapSupportData();
        if (pinAliasMapDataSupportPtr != NULL) {
            status = pinAliasMapDataSupportPtr->DeletePinAliasMapRec(index);
            if (status == true) {
                status = pinAliasMapDataSupportPtr->ResyncPerPinAliasMaps();
            }
        }
    }
    else
    {
        ostringstream errMsg;
        errMsg << "The per-pin alias map record cannot be deleted from pattern " << EV_NS(GetName())
               << " because it is used either by vectors within the pattern or other patterns within the namespace";
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str());
    }
#endif
    return (status);
}

//-------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------- 
// Check to see if this is the only pattern in the namespace and no vector
// data exists yet. If these conditions are met we can change the AliasMap, etc.
//-------------------------------------------------------------------------------- 
bool PatternLV::
HeaderFieldsEditable() const
{
    bool rval = true;
#if !defined(STAND_ALONE)
    EVP_PatternGroup *pattern_group = UTL_FaultIfNull (cpgid.GetPatternGroup(), __FILE__, __LINE__);
    rval = (pattern_group->GetNumDependents() <= 1 && GetPatternSize() == 0);
#endif
    return rval;
}

//-------------------------------------------------------------------------------------------------------
// Get the Default AliasMap name
//-------------------------------------------------------------------------------------------------------
const char* PatternLV::
GetDefaultAliasMapName() const
{
    const char* defAliasMapName = NULL;
    EVP_PinAliasMapSupportData* pinAliasMapDataSupportPtr = GetPinAliasMapSupportData();
    if (pinAliasMapDataSupportPtr != NULL) {
	defAliasMapName = pinAliasMapDataSupportPtr->GetDefaultAliasMapName();
    }
    return (defAliasMapName);
}


//-------------------------------------------------------------------------------------------------------
// Get the Default PinUsage DigitalTypeName name
//-------------------------------------------------------------------------------------------------------
const char* PatternLV::
GetDefaultPinUsageDigitalType() const
{
    const char* digtype = NULL;
    EVP_PinSupportData* pinSupDataPtr = GetPinSupportData();
    if (pinSupDataPtr != NULL) {
	digtype = pinSupDataPtr->GetPinUsageDigitalType(0);
    }
    return digtype;
}

//-------------------------------------------------------------------------------------------------------
// Get the name of the pattern type (Logic, Scan, KeepAlive)
//-------------------------------------------------------------------------------------------------------
const char* PatternLV::GetUserPatternTypeName() const
{
    return Pattern_type.GetPatternTypeName();
}


  

#if defined (STAND_ALONE)
//------------------------------------------------------------------------------------------------
// This method checks to see if pgid1 contains pins that are not contained
// in pgid2. If this is the case an error will be displayed which gives a
// list of the extra pins.
//------------------------------------------------------------------------------------------------
int PatternLV::
ContainsExtraPins( EV_Pgid pgid1, EV_Pgid pgid2, const char* error_str)
{
  int status = FALSE;

  // if pingroups are not the same, check if default signal header group
  // has less pins than the pin group.
  int subset = FALSE;
  EV_Pgid remaining_pgid;
  remaining_pgid.Allocate();
  remaining_pgid.Copy(pgid1);
  remaining_pgid.DifferenceEquals(pgid2);
  if (remaining_pgid.NumPins() == 0)
    subset = TRUE;

  if (subset == FALSE)
    {

      PatternErrorObject* error_ptr = GetErrorPtr();
      int num_extra_pins = 0;
      int *extra_pins = remaining_pgid.GetPinList(num_extra_pins);
      const char* extra_pin_name;

      int cnt = 0;
      char unmatchedPins[1024] = "";
      for( cnt =0; cnt < num_extra_pins; cnt++){
	extra_pin_name = ((EV_Pgid&)(extra_pins[cnt])).GetName();
	if(strlen(EV_NS(extra_pin_name)) + strlen(EV_NS(unmatchedPins)) < 1024)
	  {
	    strcat(unmatchedPins, extra_pin_name);
	    strcat(unmatchedPins, (cnt == num_extra_pins-1) ? "." : ", ");
	    if((cnt > 1)&& (cnt%10 == 0))
	      strcat(unmatchedPins,"\n");
	  }
      }

      // give error message that there are extra pins in pgid1
      error_ptr->SetErrorData(error_str);
      error_ptr->SetPinInfo(EVP_PinNameData ,unmatchedPins);
      error_ptr->SetErrorType(EVP_Error_SignalHeaderInvalid);
      status = TRUE;
    }

  remaining_pgid.Deallocate();

  return status;
}


//------------------------------------------------------------------------------------------------
// Add the specified header id to the list of header ids used by this pattern
//------------------------------------------------------------------------------------------------
int PatternLV::
AddHeaderIdUsed(const EV_HeaderId& headerid)
{
  int status  = 0;
  int num_header_ids = HeaderIdsUsedInPat.LargestDefined() +1;
  HeaderIdsUsedInPat[num_header_ids] = headerid;
  // check to see if this header contains pins not defined in the pattern group.
  EVO_SignalHeader* sh = headerid.GetHeader();
  if (sh)
    {
      EVP_PatternGroup *pg_ptr = GetPGPtr();                     // Get the common pattern group
      EV_Pgid pg_pins =  pg_ptr->GetUserPins();
      if (pg_pins.NumPins() > 0)
	{
	  EV_Pgid shpins = sh->GetSignalPins();
	  if (shpins != pg_pins)
	    {
	      char error_message[1024];
	      EV_String subsetpin_name(sh->GetName());
	      int head_patname_loc = subsetpin_name.locate(GetName());
	      if (head_patname_loc == 0) {
		  subsetpin_name.removeHead(strlen(GetName()) + 1);
	      }
	      int tail__sh_loc = subsetpin_name.locate("__sh");
	      if (tail__sh_loc != -1) {
		  subsetpin_name.truncate(tail__sh_loc);
	      }
	      sprintf (error_message, "The Default PinList has less pins than SubSetPins %s. ", subsetpin_name.getString());

	      if (ContainsExtraPins(shpins, pg_pins, error_message))
		return -1;
	    }
	}
    }


  return status;
}

#endif // defined (STAND_ALONE)



//-------------------------------------------------------------------------------------------------------
// This method is called before destructing a PatternLV that was created by spliting
// a generic source. If the patternlv being destructed is a source pattern for an
// evXn translation, this will remove those translations objects and destruct the
// evXn PatternLV objects. This is only valid for Generic patterns and is called
// by the Spilt translator.
//-------------------------------------------------------------------------------------------------------
void PatternLV::
RemoveDependentTranslations()
{
  if (GetGenericPatternFlag()){
     EVO_TIPattern* tipat = GetParentObj();
     int domainid = GetDomainId();
     int domain_index = tipat->GetDomainIndex(domainid);
     TranslationObj* transobj = tipat->GetTranslationObj(Pattern_type, domain_index);
     int num_lvs = transobj->GetNumDestLVs();
     for (int i = 0; i < num_lvs ; i++) {
        PatternLV *patlv = transobj->GetDestLV(i);
        PatternLV *non_const_this = (PatternLV *) this;
        if (patlv == non_const_this) {
           transobj->SetDestLV(NULL, i);
        }
     }
  }
}






/****************************************************************************/
/*                                                                            */
/****************************************************************************/
void PatternLV::
#if !defined(STAND_ALONE)
DebugDump__vtl (FILE *file, unsigned int indent, const char* selector) const
#else
DebugDump__vtl (FILE *, unsigned int, const char*) const
#endif // !defined(STAND_ALONE)

{
#if !defined(STAND_ALONE)
  TSDebugDump(file, indent, selector);

  PatternLV *non_const_this = (PatternLV *) this;
  
  ev_TriggerReferenceSet&  TriggerRefSet = GetTriggerRefSetSubObj();
  TriggerRefSet.DebugDump (file, indent);
  fprintf (file, "\n");


  if (Pattern_type.GetDataRatio() == EVP_ExecuteSource)
    {
      Int2dArray& syncref_usages_array = GetSyncRefUsagesSubObj();
      int num_syncref_ids = syncref_usages_array.LargestDefined()+1;
      int num_used_syncref_ids = 0;
      if(num_syncref_ids > 0) {
          for (int syncref_id = 0; syncref_id < num_syncref_ids; ++syncref_id) {
              int num_locs = syncref_usages_array[syncref_id].LargestDefined()+1;
              if(num_locs > 0)
                  ++num_used_syncref_ids;
          }
      }
      fprintf (file, "%sSyncRefUsages: (num used = %d)\n", EV_NS(Indent(indent)), num_used_syncref_ids);
      if(num_used_syncref_ids > 0) {
          bool opened_ws = FALSE;
          PatternLV *non_const_this = (PatternLV *) this;
          WSVectorDataStorage* ws_ptr = non_const_this->GetWSPtr(opened_ws, TRUE); // create removable WS if not already open
          if (ws_ptr != NULL) {
              for (int syncref_id = 0; syncref_id < num_syncref_ids; ++syncref_id) {
                  TriggerRefId triggerRefId(syncref_id);
                  const char* syncref_name = triggerRefId.GetName();
                  int num_locs = syncref_usages_array[syncref_id].LargestDefined()+1;
                  if(num_locs > 0) {
                      fprintf(file, "%sSyncRefUsages[syncref_id = %d] = %s, num_locations = %d, { {location,microinstid} ",  
                              EV_NS(ev_Indent(indent+1)), syncref_id, syncref_name, num_locs);
                      IntArray& arr = syncref_usages_array[syncref_id];
                      int *locs = arr.GetArray();
                      for(int loc=0; loc<num_locs; ++loc) {
                          int microinstid = ws_ptr->GetMicroInstId(locs[loc]);
                          fprintf (file, "{%d,0x%08x}", locs[loc], microinstid);
                          if(loc == num_locs-1) fprintf (file, " }");
                          else                  fprintf (file, ", ");
                      }
                      fprintf (file, "\n");
                  }
              }
          }
      }
      fprintf (file, "\n");

      int num_pin_refs = GetNumPinReferences();
      if (num_pin_refs > 0)
	{
	  fprintf (file, "\n");
	  IntArray& PinReferenceIds = GetPinReferenceIdsSubObj();
	  IntArray& PinReferenceIdTypes = GetPinReferenceIdTypesSubObj();
	  IntArray& PinReferencePins = GetPinReferencePinsSubObj();
	  ShmStringArray& PinReferencePinsString = GetPinReferencePinsStringSubObj();

	  int* refids = PinReferenceIds.GetArray();
	  int* reftypes = PinReferenceIdTypes.GetArray();
	  int* refpins = PinReferencePins.GetArray();
	  for (int dindex = 0; dindex < num_pin_refs; dindex++)
	    {
	      PinReferenceId refid(refids[dindex]);
	      const char* refname = refid.GetName();
	      char reftype[32];
	      switch (reftypes[dindex]) {
	      case UTL_PAT_REF_DSPSend: strcpy(reftype, "SendRef"); break;
	      case UTL_PAT_REF_RegSend: strcpy(reftype, "RegSendRef"); break;
	      case UTL_PAT_REF_Capture: strcpy(reftype, "CaptureRef"); break;
	      case UTL_PAT_REF_Align: strcpy(reftype, "Align"); break;
	      }
	      fprintf (file, "%sPinReference[%d] id = %d, name = %s, type = %s, pins = %d (%s)\n",
		       Indent(indent), dindex, refids[dindex], refname, reftype, refpins[dindex], EV_NS(PinReferencePinsString[dindex]));
	    }
	  fprintf (file, "\n");
	}
    }

  EVP_PinAliasMapSupportData* pinAMSupDataPtr = GetPinAliasMapSupportData();
  fprintf(file, "%sPinAliasMapSupportData = %p\n", Indent(indent), pinAMSupDataPtr);
  if (pinAMSupDataPtr != NULL) {
      pinAMSupDataPtr->DebugDump(file, indent);
  }

  EVP_PinSupportData* pinSupDataPtr = GetPinSupportData();
  fprintf(file, "%sPinSupportData = %p\n", Indent(indent), pinSupDataPtr);
  if (pinSupDataPtr != NULL) {
    pinSupDataPtr->DebugDump(file, indent);
  }

  EVP_ScanSupportData* scan_support = GetScanSupportData();
  fprintf(file, "%sScanSupportData = %p\n", Indent(indent+1), scan_support);
  if (scan_support != NULL) {
      scan_support->DebugDump(file, indent);
  }


  fprintf(file, "%sm_PSelIdSupport:\n", Indent(indent+1));
  m_PSelIdSupport.DebugDump(file, indent+2);
  fprintf(file, "%sm_DirIdSupport:\n", Indent(indent+1));
  m_DirIdSupport.DebugDump(file, indent+2);
  fprintf(file, "%sm_GWIdSupport:\n", Indent(indent+1));
  m_GWIdSupport.DebugDump(file, indent+2);
  fprintf(file, "%sm_DomainPSelIdSupport:\n", Indent(indent+1));
  m_DomainPSelIdSupport.DebugDump(file, indent+2);
  fprintf(file, "%sm_DomainDirIdSupport:\n", Indent(indent+1));
  m_DomainDirIdSupport.DebugDump(file, indent+2);
  fprintf(file, "%sm_DomainGWIdSupport:\n", Indent(indent+1));
  m_DomainGWIdSupport.DebugDump(file, indent+2);

#endif // !defined(STAND_ALONE)
}


//-------------------------------------------------------------------------------------------------
// Opens the flex file for the specified pattern type.
//-------------------------------------------------------------------------------------------------
EVf_FlexFile* PatternLV::
OpenFlexFile(EVf_OpenMode open_mode,
	     const char* file_extension,
	     EVf_FlexToc*& file_toc,
	     int segment_index,
	     boolean report_errors)

{
    EVO_TIPattern* pat = (EVO_TIPattern*)TIPatternPtr.dref();
    return pat->OpenFlexFile(open_mode, NULL, file_extension, file_toc, segment_index,
			     report_errors, FALSE);
}

//-----------------------------------------------------------------------------
// Returns a pointer to the VToc for the specified pattern type.
//-----------------------------------------------------------------------------
static EVf_FlexVToc* EVp_GetVtoc (EVf_FlexToc*& ws_toc, 
				  EVf_FlexFile* flexfile,  
				  const EV_PatternType& pat_type,
				  PatternLV* patlv,
				  UTL_SrcBlkType block_type,
				  int data_ratio)
{
  int lv_index = 0;
  EVO_TIPattern* pat = patlv->GetParentObj();

  EVf_FlexToc *main_toc = flexfile->GetMainToc();
  tr_assert (main_toc != NULL);

  // Value 1 is used to differentiate between old files (lv_index is based on
  // tester type and old execution mode), and new files (lv_index is based on new
  // execution mode
  int file_type = main_toc->GetValue1();
  int instance = 0;
  int segment_index = pat->GetSegmentIndex (patlv->GetSegmentId());

  EVf_FlexToc* data_ratio_toc = patlv->GetDataRatioToc(segment_index, pat, main_toc, instance);
  EVf_FlexToc *lv_toc = data_ratio_toc -> RetrieveSubToc (instance);
  if (lv_toc == NULL)
    return NULL;

  // For non-source pattern, data_ratio is always 0.
  if (patlv->GetPatternType().GetDataRatio() != EVP_ExecuteSource) {
      data_ratio = 0;
  }

  tr_assert (lv_toc != NULL);
  if (block_type == UTL_ScanBlk)
      ws_toc = lv_toc -> RetrieveSubToc (EVP_SEC_SCAN_WS);
  else
      ws_toc = lv_toc -> RetrieveSubToc (data_ratio);
  if (ws_toc == NULL)
    return NULL;

  EVf_FlexVToc* vtoc = NULL;
  vtoc = ws_toc -> RetrieveVToc ();

  return vtoc;
}

//-------------------------------------------------------------------------------------------------
// Opens the flexfile and reads the VToc for the specified pattern type. This method is
// used by functions that read the pattern directly from the file, the pattern loader and
// the ValidateTranslation methods.
//-------------------------------------------------------------------------------------------------
EVf_FlexFile *PatternLV::
EVp_OpenFileToBlocks (EVf_FlexVToc *& VToc, 
		      EVf_FlexToc *& WSToc, 
		      const EV_PatternType& pat_type,
		      UTL_SrcBlkType block_type,
		      int data_ratio)
{
    PatternErrorObject* error_ptr = GetErrorPtr();
    EVO_TIPattern* pat = (EVO_TIPattern*)TIPatternPtr.dref();
    int segment_index = pat->GetSegmentIndex(GetSegmentId());

    EVf_FlexToc *FToc = NULL;
    int online_pat = CreatedOnline();

    // do not display errors about flex file if pattern was created online.
    EVf_FlexFile* Flex =  OpenFlexFile (file_open_mode, GetExt(), FToc, segment_index, online_pat == FALSE);

    if (Flex != NULL) {
        VToc = EVp_GetVtoc(WSToc, Flex, pat_type, this, block_type, data_ratio);
        return Flex;
    }
    else {
        if (error_ptr != NULL && online_pat == FALSE)
            error_ptr->DisplayErrorMsg(0);
    }
    VToc = NULL;
    WSToc= NULL;
    return (NULL);
}



//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void PatternLV::EVp_SetSectionIndexes (EVf_FlexVToc *VToc, int *SectIndexes)
{
    memset ((char *)SectIndexes, char (-1), sizeof (int) * EV_END_VECTOR_COMPONENTS);
    if (VToc != NULL) {
        int num_sects = VToc -> GetNumTypes ();
        for (int ii = 0; ii < num_sects; ii++) {
            switch (VToc -> GetSectionId (ii)) {
            case EVf_VecSignalData_ID:          SectIndexes[EV_VECTOR_LEVELS] = ii;              break;
            case EVf_VecMicroCode_ID:           SectIndexes[EV_VECTOR_MICROINST] = ii;           break;
            case EVf_VecWid_ID:                 SectIndexes[EV_VECTOR_WIDNUM] = ii;              break;
            case EVf_VecNTSignalData_ID:        SectIndexes[EV_VECTOR_LEVELS] = ii;              break;
            case EVf_Vec_GWID:                  SectIndexes[EV_VECTOR_GWID] = ii;                break;
            case EVf_VecPSel_ID:                SectIndexes[EV_VECTOR_PSEL_ID] = ii;             break;
            case EVf_VecDir_ID:                 SectIndexes[EV_VECTOR_DIRECTION_ID] = ii;        break;
            case EVf_Domain_GWID:               SectIndexes[EV_VECTOR_DOMAIN_GWID] = ii;         break;
            case EVf_Domain_PSel_ID:            SectIndexes[EV_VECTOR_DOMAIN_PSEL_ID] = ii;      break;
            case EVf_Domain_Dir_ID:             SectIndexes[EV_VECTOR_DOMAIN_DIRECTION_ID] = ii; break;
            default: break;
            }
        }
    }
}


//-------------------------------------------------------------------------------------------------------
// Returns a pointer to the TOC where the LV Toc and LVEntryRecs are stored. For normal
// patterns this is the file toc, but Generic patterns have all their patternlvs and
// EntryRecs stored in a GenericToc.
//-------------------------------------------------------------------------------------------------------
EVf_FlexToc* PatternLV::
GetDataRatioToc(int segment_index, 
	      EVO_TIPattern* tipat, 
	      EVf_FlexToc* file_toc, 
	      int& instance,
	      int update_instance)

{
    int data_ratio = Pattern_type.GetDataRatio();
    EVf_FlexToc* data_ratio_toc = NULL;
    if (update_instance) {
	int file_instance = -1;
	instance = tipat->GetPatternLVInstance(segment_index, this, file_instance);
    }
    EVf_FlexToc* domain_toc = file_toc->RetrieveSubToc(segment_index);
    if (domain_toc == NULL) return data_ratio_toc;

    data_ratio_toc = domain_toc->RetrieveSubToc(data_ratio);
    SetGenericPatternFlag(TRUE);
    return data_ratio_toc;
}



//-------------------------------------------------------------------------------------------------------
// Returns a pointer to the SegmentLookup object.
//-------------------------------------------------------------------------------------------------------
EV_SegmentLookup* PatternLV::
GetSegmentLookup(int) const
{
#if defined(STAND_ALONE)
    return CachedSegmentLookup;
#else
    return (GetSegmentLookupI());
#endif
}


//-------------------------------------------------------------------------------------------------------
// Returns a pointer to the SegmentLookup object.
//-------------------------------------------------------------------------------------------------------
EV_SegmentLookup* PatternLV::
GetSegmentLookupI() const
{
#if defined(STAND_ALONE)
    return CachedSegmentLookup;
#else
    return (SegmentLookup.dref());
#endif
}



//-------------------------------------------------------------------------------------------------------
// Returns TRUE if the MicroInstrTable is used.
//-------------------------------------------------------------------------------------------------------
boolean PatternLV::
MicroInstrTableUsed() const
{
  
  PatternLV* ptr = (PatternLV*)this;
  return MicroInstrTableUsedI();
}




const MicroInstRefTable* PatternLV::
GetMicroInstRefTable () const
{
    return ReferenceTablePtr.dref ();
}



/****************************************************************************/
/*                                                                            */
/****************************************************************************/
WSVectorDataStorage* PatternLV::
GetWorkSpacePtr(bool& opened_ws, bool create_ws, bool disable_cache_pointers, bool instr_specific, bool contains_pin_data, int pin )
{
    WSVectorDataStorage* ws_ptr = NULL;
    // Look for the 1st workspace, since it will be with DataRatio = 1 for Source pattern and DataRatio = 0 for Instrument pattern
    int num_ws = WorkSpaceArray.LargestDefined() + 1;
    for (int ii = 0; ii < num_ws; ++ii) {
	ws_ptr = WorkSpaceArray[ii].dref();
        bool wsFound = false;
	if (ws_ptr != NULL) {
            if (contains_pin_data) {
                const IntArray& wsPins = ws_ptr->GetWSPins();
                if (wsPins.FindValue(pin) >= 0)
                    wsFound = true;
            }
            else
                wsFound = true;
        }
        if (wsFound == true)
            break;
    }
    if ((ws_ptr == NULL) && create_ws) {
        if (OpenSession(EV_WS_RANDOM, TRUE, disable_cache_pointers, instr_specific) != 0) return NULL;
        // Look for the 1st workspace, since it will be with DataRatio = 1 for Source pattern and DataRatio = 0 for Instrument pattern
	int num_ws = WorkSpaceArray.LargestDefined() + 1;
	for (int ii = 0; ii < num_ws; ++ii) {
	    ws_ptr = WorkSpaceArray[ii].dref();
            bool wsFound = false;
            if (ws_ptr != NULL) {
                if (contains_pin_data) {
                    const IntArray& wsPins = ws_ptr->GetWSPins();
                    if (wsPins.FindValue(pin) >=0)
                        wsFound = false;
                }
                else
                    wsFound = true;
            }
            if (wsFound == true)
                break;
	}
	opened_ws = TRUE;
    }
    return ws_ptr;
}

/****************************************************************************/
/*                                                                            */
/****************************************************************************/
WSVectorDataStorage* PatternLV::
GetScanWorkSpacePtr(bool& opened_ws, bool create_ws, bool disable_cache_pointers)

{

  EVP_ScanSupportData* scanSubObj = GetScanSupportData();
  if (scanSubObj == NULL) return NULL;  
  WSVectorDataStorage* scan_ws_ptr = scanSubObj->GetScanWSPtr();
    if (scan_ws_ptr == NULL && create_ws)
    {
        if (OpenScanSession(EV_WS_RANDOM, TRUE, disable_cache_pointers) != 0) return scan_ws_ptr;
	scan_ws_ptr = scanSubObj->GetScanWSPtr();
	opened_ws = TRUE;
    }
    return scan_ws_ptr;
}

//-------------------------------------------------------------------------------------------------------
// GetDataRatioWSPtr returns pointer to DataRatio WS. DataRatio workspaces must have been open
// before its caled, otherwise NULL pointer will be returned.
//-------------------------------------------------------------------------------------------------------
WSVectorDataStorage* PatternLV::
GetDataRatioWSPtr(int data_ratio)
{
    WSVectorDataStorage* ws_ptr = NULL;
    if ((data_ratio >= 0) && (data_ratio <= WorkSpaceArray.LargestDefined())) {
        ws_ptr = WorkSpaceArray[data_ratio].dref();
    }
    return (ws_ptr);
}

//--------------------------------------------------------------------------------
// Returns the cache_scan_ws_ptr data member of the EVP_ScanData sub object.
//--------------------------------------------------------------------------------
WSVectorDataStorage* PatternLV::
GetCachedScanWSPtr()
{
  EVP_ScanSupportData* scanSubObj = GetScanSupportData();
  if (scanSubObj == NULL) return NULL;  
  return  scanSubObj->GetCachedScanWSPtr();
}

//--------------------------------------------------------------------------------
// Sets the cache_scan_ws_ptr data member of the EVP_ScanData sub object.
//--------------------------------------------------------------------------------
void  PatternLV::
SetCachedScanWSPtr( WSVectorDataStorage* scan_ws_ptr)
{
  EVP_ScanSupportData* scanSubObj = GetScanSupportData();
  if (scanSubObj != NULL) 
      scanSubObj->SetCachedScanWSPtr(scan_ws_ptr);
}


//--------------------------------------------------------------------------------
// Returns the cache_scan_ws_toc data member of the EVP_ScanData sub object.
//--------------------------------------------------------------------------------
EVf_FlexToc* PatternLV::
GetScanWSToc()
{
  EVP_ScanSupportData* scanSubObj = GetScanSupportData();
  if (scanSubObj == NULL) return NULL;  
  return  scanSubObj->GetScanWSToc();
}

//--------------------------------------------------------------------------------
// Sets the cache_scan_ws_toc data member of the EVP_ScanData sub object.
//--------------------------------------------------------------------------------
void  PatternLV::
SetScanWSToc( EVf_FlexToc* scan_ws_toc)
{
  EVP_ScanSupportData* scanSubObj = GetScanSupportData();
  if (scanSubObj != NULL) 
      scanSubObj->SetScanWSToc(scan_ws_toc);
}


#if !defined(STAND_ALONE)

//-------------------------------------------------------------------------------------------------------
// Returns true if the pattern contains instructions that cannot be simulated by the SegLookup
// object. This method is used by GetPatternCount() to determine whether to attempt simulation
// of the pattern to get the count or not.
//-------------------------------------------------------------------------------------------------------
bool PatternLV::
ContainsNonDeterministicInstrs() const
{
    boolean contains_non_deterministic_instrs = false;
    EVi_RefTable* label_rec = NULL;
    int num_labels = 0;
    int inst_type = 0;
    
    MicroInstTable* micro_inst_table = MicroInstDataPtr.dref();
    if (micro_inst_table != NULL) {
	int num_micro_insts = micro_inst_table->GetNumMicroInst();
	for (int micro_index = 0; micro_index < num_micro_insts && contains_non_deterministic_instrs == false; micro_index++) {
	    const char* micro = micro_inst_table->GetMicroInstData(micro_index);
	    if (micro != NULL)	{
		MicroInstParser* parser = GetMicroInstParser();
		
		int parsed_micro_len = strlen(micro);
		char* parsed_micro = (char *)alloca(parsed_micro_len +1);
		strcpy(parsed_micro,micro);
		
		boolean ok = parser->Validate(parsed_micro, inst_type, num_labels, label_rec);
		if (ok && parser->IsNonDeterministicInstr())
		    contains_non_deterministic_instrs = true;
		}
	    }
	}

  FreeRefTable(label_rec, num_labels);

  return contains_non_deterministic_instrs;
}


//-------------------------------------------------------------------------------------------------------
// Returns true if SegmentLookup simulation is required to get the pattern count.
//-------------------------------------------------------------------------------------------------------
bool PatternLV::
PatternCountNeedsSim()  const
{
    boolean needs_sim = false;
    if (Flags.p.ContainsPiplelineInstrs) return true;

    if (MicroInstrTableUsed() == FALSE) return false;

    EVi_RefTable* label_rec = NULL;
    int num_labels = 0;
    int inst_type = 0;
    
    MicroInstTable* micro_inst_table = MicroInstDataPtr.dref();
    if (micro_inst_table != NULL) {
	int num_micro_insts = micro_inst_table->GetNumMicroInst();
	for (int micro_index = 0; micro_index < num_micro_insts && needs_sim == false; micro_index++) {
	    const char* micro = micro_inst_table->GetMicroInstData(micro_index);
	    if (micro != NULL)	{
		MicroInstParser* parser = GetMicroInstParser();
		boolean ok = parser->Validate(micro, inst_type, num_labels, label_rec);
		if (ok && (!((inst_type & EVi_INSTR_MASK) == EVi_NOP || (inst_type & EVi_INSTR_MASK)  == EVi_RPT_ONLY)))
		    needs_sim= true;
		}
	    }
	}

  FreeRefTable(label_rec, num_labels);
  return needs_sim;
}


//-------------------------------------------------------------------------------------------------------
// Returns the number of counts executed in this Load Variation. If the pattern
// contains micro-instructions other than rpt and nop, the seglookup object will
// be used to determine the pattern count.
//-------------------------------------------------------------------------------------------------------
int PatternLV::
GetPatternCount(int start_vec, int stop_vec) const

{
    bool endedByStop = false;
    EVO_TIPattern* endPat;
    int32 endVecOffset = 0;
    int64 duration  = 0;
    return GetSimuatedPatternCount(start_vec, stop_vec, endedByStop, endPat, endVecOffset, duration, false);
}



//-------------------------------------------------------------------------------------------------------
// Returns the pattern count by simulating the pattern between the start_vec and the stop_vec
// (defaults to simulating the whole pattern).  Returns -1 if the pattern 
// contains non-deterministic instructions, also returns flag that tells if the pattern
// ended because of a stop  (Stop_Idle, Stop_Fail) micro-instruction, the endPattern, the
// endVecOffset and duration (assuming the periods have been setup before calling this method).
//-------------------------------------------------------------------------------------------------------
int PatternLV::
GetSimuatedPatternCount( int start_vec, 
			 int stop_vec, 
			 bool& endedByStop,
			 EVO_TIPattern*& endPattern,
			 int32 & endVecOffset,
			 int64& duration,
			 bool always_sim) const

{
  unsigned32 num_cycles = 0;
  endedByStop = false;
  PatternLV* ptr = (PatternLV*)this;
    {
      if (PatternCountNeedsSim() == false && always_sim == false)  
         num_cycles = GetPatternCountI();
      else 
        {
	    if (ContainsNonDeterministicInstrs() == false) {
		// get the segment lookup object and use it to get the number of cycles in the pattern.
		const EV_SegmentLookup* seg_lookup = (const EV_SegmentLookup*)ptr->GetSegmentLookup();
		
		int start_index, stop_index = -1;
		if (seg_lookup != NULL)   {
		    duration = 0;
		    stop_vec = (stop_vec == -1) ? Size -1 : stop_vec;
		    unsigned32 inhibited_counts = -1;
		    int pattern_id = -1;
		    int32 lookup_status =  seg_lookup->GetLastCountAndOffset(start_vec, stop_vec, num_cycles, inhibited_counts, endVecOffset, duration, pattern_id);
		    if ((lookup_status & EVP_SegEndedInStop) == EVP_SegEndedInStop)
			endedByStop = true;
		    lookup_status &= ~EVP_SegEndedInStop;
			
		    if (lookup_status !=  0) { 
			num_cycles = -1;	// CPU loops cause an indetermine cycle count
		    }
		    else {
			PatternLV* patlv = EV_CURTP -> GetPatternLV(pattern_id);
			endPattern = (patlv != NULL) ? patlv->GetParentObj() : NULL;
		    }
		}
	    }
	    else
		num_cycles =-1;  // non deterministic pattern.
	}
    }
  return num_cycles;
}







//=======================================================================================================
//=======================================================================================================
// Generic Pattern support methods
//=======================================================================================================
//=======================================================================================================




//****************************************************************************
//  UnsubmitPatternCells - unsubmit all the Cells used by this pattern from
//  the pattern group CellTable.
//****************************************************************************
void PatternLV::
UnSubmitPatternCells()

{
  EVP_PatternGroup* pg_ptr = GetPGPtr();

  EV_WFTid* wftids	   = lv_wftids.GetArray();
  int num_wftids	   = lv_wftids.LargestDefined() +1;
  for (int wftid_index = 0; wftid_index < num_wftids; wftid_index++)    {
      EV_WFTData* wft_data = wftids[wftid_index].GetData();
      if (wft_data != NULL)  {
	  
	  EVP_PatRefReqTable& refreqs = wft_data->GetPatRefReqTable();
	  int num_pins = refreqs.GetNumPins();
	  for (int pin = 0; pin < num_pins; pin++)    {
	      int num_cellids = refreqs.GetNumGCellIdsUsed(pin);
	      int* CellId_list = refreqs.GetGCellIDList(pin);
	      int* CellUsage_list = refreqs.GetGCellUsageList(pin);
	      
	      
	      for (int cindex = 0; cindex < num_cellids; cindex++) {
		  // get the local cellid and unsubmit it from the pattern group
		  EVP_GCellID gcellid (CellId_list[cindex]);
		  int cellid = 0;
		  EV_Cpgid patgroupid;
		  EVP_GCellType gcell_type;
		  gcellid.GetData(cellid, patgroupid, gcell_type);
		  if (cellid > 0x00000FFF) continue;
		  
		  pg_ptr = cpgid.GetPatternGroup();
		  
		  // remove the cells from the PatternGroup object(s), if this is a
		  // dmsd_pattern, it could be part of multiple pattern groups.
		  if (pg_ptr) {
		      (void)pg_ptr->RemoveCell(pin, cellid, (CellUsage_list) ? CellUsage_list[cindex] :1, CPGPatternId);
		  }
	      }
	      
	  }
      }
  }
      
  pg_ptr->RemoveDependent(this);                                  // remove patternlv from pattern group

}





//--------------------------------------------------------------------------------
//  Cleans the LoadVariation in preparation for retranslation
//  unsubmit:TRUE= unsubmit cells used by pattern, FALSE=skip unsubmit
//--------------------------------------------------------------------------------
void PatternLV::
CleanLV(int unsubmit)
{
    if (Pattern_type.GetDataRatio() == EVP_ExecuteSource) {
	EVP_PatternGroup *cpg = GetPGPtr();
	if ((cpg != NULL) && ((int)lv_pins != (int)cpg->GetUserPins())) // Load variation pins are a subset of group pins
	    lv_pins.Deallocate();                                        // deallocate the pin group for these pins.
	if (unsubmit) {
	    UnSubmitPatternCells();                                      // unsubmit all cells used by this pattern
	}
	
	lv_wftids.ClearUsage();                                          // remove the wftids used in this pat
	
	PatternLabels.Clear();                                           // remove the labels from this load variation, this will
	if (Flags.p.ReferenceTableUsed) {                                // remove the micro instruction references
	    MicroInstRefTable* ref_table = ReferenceTablePtr.dref();
	    delete ref_table;
	    ReferenceTablePtr.SetNull();
	    Flags.p.ReferenceTableUsed = FALSE;
	}
	
	if (Flags.p.MicroInstTableUsed) {                                 // remove the Micro instruction table
	    MicroInstTable* micro_inst_table = MicroInstDataPtr.dref();
	    delete micro_inst_table;
	    MicroInstDataPtr.SetNull();
	    Flags.p.MicroInstTableUsed = FALSE;
	}
	
	LVectorIdtoVectorId.Zap();
	
	EVP_ScanSupportData* scan_support = ScanSupportDataPtr.dref();
	if (scan_support != NULL) {
	    delete scan_support;
	    ScanSupportDataPtr.SetNull();
	    CurrentBackgroundIndex = 0;
	}
	
	PatternEvoXref* evo_xref = EVOXref.dref();              // remove the EVO xref
	if (evo_xref != NULL) {
	    delete evo_xref;
	    EVOXref.SetNull();
	}
	
	EV_SegmentLookup* segment_lookup = GetSegmentLookupI();
	if (segment_lookup != NULL)  {
	    // remove the old segment lookup, and create a new empty segmentlookup
	    delete segment_lookup;
	    CreateSegmentLookup();
	}
    }

    bool opened_ws = FALSE;
    WSVectorDataStorage* ws_ptr = GetWSPtr(opened_ws);
    if (ws_ptr  != NULL) {
	if (ws_ptr->WSRemovable()) {
	    // removable work space is already open for this load variation. RemoveRemovableWS
	    // destructs the workspace and removes it from the list of removable workspaces.
	    EV_CURTP->Stage2()->RemoveRemovableWS(this);
	}
	else {
	    // close the workspace if it was opened
	    int num_ws = WorkSpaceArray.LargestDefined() + 1;
	    for (int ii = 0; ii < num_ws; ++ii) {
		WSVectorDataStorage* ws_ptr = WorkSpaceArray[ii].dref();
		if (ws_ptr != NULL) {
		    delete ws_ptr;
		    ws_ptr = NULL;
		    WorkSpaceArray.Zap(ii);
		}
	    }
	}
    }

    cache_ws_ptr = NULL;
    vector_data.Clean();
    PatternCount = 0;
    Size = 0;
    vec_offset = -1;

    // set dirty flags for the destination PatternLV, make the pattern reload
    SetLoaderStatus(EVP_PatternStale | EVP_InitialLoad);

    // if translated_lv set dirty bits to force writing cpg name and pin types
    // for the retranslated pattern.
    if (Flags.p.Translated_LV)
	LVFileDirtyBits = LV_PinTypesDirty;
    else {
	// tell the rest of the system that the pattern is dirty
	ChangeNotify(EVP_PatternStale, EVP_PatternLVEvent(EVP_PatLVMarkDirty | EVP_PatGwidChanged));
    }

    Flags.p.EditSupportPagedIn = FALSE;
}

//--------------------------------------------------------------------------------
//  Mark all WFTDatas and its dependents dirty
//--------------------------------------------------------------------------------
void PatternLV::
SetWFTDataDirty()
{
  int num_wftids = lv_wftids.LargestDefined() +1;
  for (int wftid_index = 0; wftid_index < num_wftids; wftid_index++)
    {
      EV_WFTData* wft_data = lv_wftids[wftid_index].GetData();
      if (wft_data != NULL)
        {
	    wft_data->MarkDependentsDirty(lv_pins);
	}
    }
}

int copy_file (const char* srcfile, const char* destfile)
{
  FILE* dest = fopen(destfile, "w");
  FILE* src  = fopen(srcfile,"r");
  if(!src || !dest){
    UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "Pattern file path is invalid\nPlease check if the default paths are set in the PatternSetup. You may need to reload the program after updating the paths.\n");
  }
  int bytes_read = 0;
  //int bytes_written = 0;
  int8 buffer[2048];
  int max_buffsize = 2048;
  while (feof(src) == FALSE) 
    {
      bytes_read = fread(buffer, 1, max_buffsize, src);
      if (bytes_read > 0)
	/*bytes_written =*/ fwrite(buffer, 1, bytes_read, dest);
    }
  int status = fclose (src);
  status  = fclose (dest);

  return status;
}


//--------------------------------------------------------------------------------
//  Cleans the LoadVariation in preperation for retranslation
//--------------------------------------------------------------------------------
int PatternLV::
RecreateLV()

{
  if (TranslationState == LV_TranslationNeeded || Flags.p.Translated_LV == FALSE) return 0;
  CleanLV(FALSE);  // FALSE - do not unsubmit cells

    // reinitialize class members


    //  This change is an online edit that required a complete retranslation. To
    // allow the change to be aborted, the pattern is put into overlay mode. This causes the .epf
    // file to be created in /tmp, until the user reequests to save the program. At that point the
    // .epf file will be copied.

    EVO_TIPattern *tipat = GetParentObj();
    int segment_index = tipat->GetSegmentIndex(GetSegmentId());

    const char* orig_pat_path = tipat->GetOrigEpfPathName();
    const char* tmp_resolved_path = NULL;
    const char* loadFilePath = dir_part(tipat->GetAioLoadFromFile());
    if(loadFilePath != NULL && strcmp(loadFilePath,"") != 0)
      tmp_resolved_path = ResolveObjectFile("", orig_pat_path,  FALSE, loadFilePath);

    if (tmp_resolved_path == NULL)
      tmp_resolved_path = ResolveObjectFile("", orig_pat_path, FALSE, GetAIODefaultPath());

    char* old_resolved_path = NULL;
    if( tmp_resolved_path )
      {
	old_resolved_path = new char[ strlen( tmp_resolved_path ) + 1 ];
	strcpy( old_resolved_path, tmp_resolved_path );
      }

    const char* epf_pat_path = tipat->GetEpfPathName();
    // UOX update to use digitial type to read the file
    

    // copy the epf file to the /tmp directory so it can be retranslated.
    boolean skip_copy = FALSE;
    if (epf_pat_path != NULL && strncmp("/tmp", epf_pat_path, 4) == 0)
      // pattern has already been copied by the recreatelv for the first destlv.
      skip_copy = TRUE;

    boolean file_shared = tipat->FlexFileShared();
    
    if (skip_copy == FALSE)
      {
        SetOverlayMode(TRUE);                              // cause temp flex file to be created in /tmp
	const char* new_pat_path = tipat->GetEpfPathName();
	if(loadFilePath != NULL)
	  tmp_resolved_path = ResolveObjectFile("", new_pat_path, FALSE, loadFilePath);
	
	if (tmp_resolved_path == NULL)
	  tmp_resolved_path = ResolveObjectFile("", new_pat_path, FALSE, GetAIODefaultPath());
	
	char* new_resolved_path = NULL;
	if( tmp_resolved_path )
	  {
	    new_resolved_path = new char[ strlen( tmp_resolved_path ) + 1 ];
	    strcpy( new_resolved_path, tmp_resolved_path );
	  }
	
	if (new_resolved_path != NULL && old_resolved_path != NULL && strcmp(new_resolved_path, old_resolved_path) != 0)
	  {
	    char srcfile[PATH_MAX];
	    char destfile[PATH_MAX];
	    const char* filename = tipat->GetFileName();
	    sprintf(srcfile, "%s/%s%s", EV_NS(old_resolved_path), EV_NS(filename), GetExt());
	    sprintf(destfile, "%s/%s%s",EV_NS(new_resolved_path), EV_NS(filename), GetExt());
	    copy_file(srcfile, destfile);

	    // remove old lock file if it exists
	    sprintf(destfile, "%s/%s%s.LOCK", EV_NS(new_resolved_path), EV_NS(filename), GetExt());
	    unlink(destfile ); // run command


	    if( new_resolved_path ) delete[] new_resolved_path;

	  }
	  
	// This will close the open shared flex file, then clear the shared pointer
	// so the OpenFlexFile open the epf file at the current path
	// and it will save the FlexFilePtr if sharing is already enabled.
	tipat->ForceCloseSharedFlexFile();

      }

    RemoveLVFromFile();
    if( old_resolved_path ) delete[] old_resolved_path;

#if 0
    EV_Pgid pat_group_pins = cpgid.GetPatternGroup()->GetUserPins();

    // get the pin list from the source pattern lv object.
    PatternLV* sourcelv = tipat->GetGenericPatternLVI(segment_index);
    EV_Pgid source_lv_pins = sourcelv->GetLVPins();

    if ((int)source_lv_pins != (int)pat_group_pins)
      {
	// create a PinDataGroup object for the X2 load variation, this is needed in
	// the case where the source patternlv pinlist is different than the group.
	// When a retranslate is called the lv_pins is deallocated, we don't want
	// to dellocate the source patternlv lv_pins also.
	lv_pins.Allocate();
	lv_pins.Copy(source_lv_pins);
      }
    else
      lv_pins = source_lv_pins;

#endif

    // this pattern has been translated from evo, next translation needs to be
    // done in /tmp
    Flags.p.NewEvoTranslation = FALSE;
    Flags.p.EditSupportPagedIn = FALSE;

    SetFileOpenMode(EVf_Create);
    SetFileDirtyBits(LV_StandAloneDirty);


    return OpenSession(EV_WS_SEQUENTIAL, FALSE, FALSE, true);

}



//-------------------------------------------------------------------------------------------------------
// Return the pointer to the TriggerReference object. For MSDI patterns 
// the pattern can be used by multiple PatSetup objects. To get the correct
// TriggerRefSet the groupid is used to determine which TriggreRefSet information
// to return.  If the pattern is not an MSDI pattern NULL will be returned.
//-------------------------------------------------------------------------------------------------------
const ev_TriggerReferenceSet* PatternLV::
GetMSDITriggerRefs () const
{
  ev_TriggerReferenceSet&  TriggerRefSet = GetTriggerRefSetSubObj();
  return (&TriggerRefSet);
}



//--------------------------------------------------------------------------------
// Get the map of SyncRefUsages.
// The map is indexed by the SyncRefId and contains a vector of pairs.
// The first pair value is the pattern vector offset with TRIG or RESYNC micro instruction.
// The second pair value is the the corresponding micro-instruction identifier.
//--------------------------------------------------------------------------------
void PatternLV::
GetSyncRefUsages (std::map<int, std::vector<std::pair<int,int> > > &syncref_usages_map) const
{
    syncref_usages_map.clear();

    bool opened_ws = FALSE;
    PatternLV *non_const_this = (PatternLV *) this;
    WSVectorDataStorage* ws_ptr = non_const_this->GetWSPtr(opened_ws, TRUE); // create removable WS if not already open
    if (ws_ptr == NULL)
        return;

    Int2dArray& syncref_usages_array = GetSyncRefUsagesSubObj();
    int num_syncref_ids = syncref_usages_array.LargestDefined()+1;
    for (int syncref_id = 0; syncref_id < num_syncref_ids; ++syncref_id) {
        int num_locs = syncref_usages_array[syncref_id].LargestDefined()+1;
        if(num_locs > 0) {
            IntArray& arr = syncref_usages_array[syncref_id];
            int *locs = arr.GetArray();
            std::vector<std::pair<int,int> > loc_vec;
            for(int loc=0; loc<num_locs; ++loc) {
                int microinstid = ws_ptr->GetMicroInstId(locs[loc]);
		micro_instr_id microid;
		microid.data = microinstid;
		if (microid.id.inst_id != MICRO_ID_NOP) {
		    std::pair<int,int> loc_id(locs[loc], microinstid);
		    loc_vec.push_back(loc_id);
		}
            }
	    if (loc_vec.size() > 0)
		syncref_usages_map[syncref_id] = loc_vec;
        }
    }
}

#else

//--------------------------------------------------------------------------------
// ClosePattern - this method is called by epc (stand alone compiler) when an error
// is detected, it closes the pattern file and destructs the translation object if
// this pattern is the SourceLV.
//--------------------------------------------------------------------------------
void PatternLV::
ClosePattern()
{
  if (cache_file_ptr)
    cache_file_ptr->CloseFile();
  cache_file_ptr = NULL;
  cache_file_toc = NULL;

  if (Flags.p.SourceLV)
    {
      // cleanup the translation object of the X2 pattern
      EVO_TIPattern* tipat = GetParentObj();

      EV_PatternType pattype = Pattern_type;
      pattype.SetDataRatio(2);

      TranslationObj* trans_obj = tipat->GetTranslationObj(pattype, 0);
      if (trans_obj)
	  trans_obj->TranslationComplete(true /* trans_error */);
    }
}

#endif // !defined(STAND_ALONE)



//--------------------------------------------------------------------------------
// Creates the segment_lookup data structure for load variations where the lookup
// is being added.
//--------------------------------------------------------------------------------
EV_SegmentLookup* PatternLV::
CreateSegmentLookup()
{
    EV_SegmentLookup* seglookup = NULL;
    if (Pattern_type.GetDataRatio() == EVP_ExecuteSource) {
        // pattern is a generic digital pattern
        seglookup = NEW_BASETYPED_OBJECT EV_SegmentLookup(this);
#if defined (STAND_ALONE)
        CachedSegmentLookup = seglookup;
#else
        SegmentLookup = seglookup;
#endif // defined (STAND_ALONE)
    }
    return (seglookup);
}




// -----------------------------------------------------------------------------
// Returns the number of TriggerRefs used by this pattern object
// -----------------------------------------------------------------------------
int  PatternLV::
GetNumTriggerRefs() const
{
  IntArray& TriggerRefIds = GetTriggerRefIdsSubObj();
  int numtrigrefs = TriggerRefIds.LargestDefined() +1;
 
  return numtrigrefs;
}


//-------------------------------------------------------------------------------------------------------
// Add a TriggerRef to the SignalHeader object.
//-------------------------------------------------------------------------------------------------------
void PatternLV::
AddTriggerRef (const char* trigger_ref_name)
{
  if (Pattern_type.GetPatternContent() != UTL_LOGIC_PAT) {
    PatternErrorObject* error_ptr = GetErrorPtr();
    if (error_ptr != NULL) {
      EV_String error_msgd;
      error_msgd.sprintf("%s. Sync reference are not supported for '%s' type pattern. They are only supported for pattern type: Logic", trigger_ref_name, Pattern_type.GetPatternTypeName());
      error_ptr->SetErrorData(error_msgd);
      error_ptr->SetErrorType(EVP_Error_SyncInvalidRef);
      error_ptr->DisplayErrorMsg(0);
    }
    return;
  }

  int trig_refid = (int)TriggerRefId(trigger_ref_name);
  IntArray& TriggerRefIds = GetTriggerRefIdsSubObj();

  if (TriggerRefIds.FindValue(trig_refid) == -1) {
      int trigRefIndex = TriggerRefIds.LargestDefined() +1;
      TriggerRefIds[trigRefIndex] = trig_refid;
      SetFileDirtyBits(LV_SignalHeadersDirty);
#if !defined(STAND_ALONE)
      UpdateTrigRefIdTrigRefSet(TRUE);
      ChangeNotify(EVP_StaleSyncRefNames, EVP_PatLVMarkDirty);
#endif // defined (STAND_ALONE)
  }


}



// -----------------------------------------------------------------------------
// Returns the TriggerRef name for the specified index.
// -----------------------------------------------------------------------------



const char* PatternLV::
GetTriggerRefName(int index) const
{
  TriggerRefId trigid = GetTriggerRefId(index);
  return (trigid.Valid()) ? trigid.GetName() : NULL;
}

// -----------------------------------------------------------------------------
// Returns the TriggerRefId for the specified TriggerRef.
// -----------------------------------------------------------------------------
TriggerRefId PatternLV::
GetTriggerRefId (int index) const
{
  int trigid = TrigerRefId_INVALID;
  IntArray& TriggerRefIds = GetTriggerRefIdsSubObj();
  if (index >= 0)
    trigid = TriggerRefIds[index];
  return TriggerRefId(trigid);
}


// -----------------------------------------------------------------------------
// Returns the int for the specified TriggerRefId. returns -1 if the TriggerRefId
// is not used in the pattern.
// -----------------------------------------------------------------------------
int PatternLV::
GetTriggerRefIndex (TriggerRefId tridrefid) const
{
  IntArray& TriggerRefIds = GetTriggerRefIdsSubObj();
  int tridrefidv = (int)tridrefid;
  int trigRefIndex = TriggerRefIds.FindValue(tridrefidv);
  return trigRefIndex;
}





//=======================================================================================================
//=======================================================================================================
// Sub Object access methods
//=======================================================================================================
//=======================================================================================================

//------------------------------------------------------------------------------------------------------
// Returns pointer to the ScanData sub object. If the object does not already exist it will be
// created and then the pointer will be returned.
//------------------------------------------------------------------------------------------------------
EVP_ScanData* PatternLV::GetScanData() const
{
  if (ScanDataPtr.IsNull()) {
    ((PatternLV*)this)->ScanDataPtr = NEW_BASESHARED_OBJECT EVP_ScanData();
  }
  return ScanDataPtr.dref();
}


//------------------------------------------------------------------------------------------------------
// Returns pointer to the IncrementalEditSupport sub object. If the object does not already exist it will be
// created and then the pointer will be returned.
//------------------------------------------------------------------------------------------------------
EVP_IncrementalEditSupport* PatternLV::
GetIncrementalEditSupport() const
  
{
  if (IncrementalEditSupportPtr.IsNull()) {
    ((PatternLV*)this)->IncrementalEditSupportPtr = NEW_BASESHARED_OBJECT EVP_IncrementalEditSupport();
  }
  return IncrementalEditSupportPtr.dref();
}

//------------------------------------------------------------------------------------------------------
// Returns pointer to the EVP_TriggerRefData sub object. If the object does not already exist it will be
// created and then the pointer will be returned.
//------------------------------------------------------------------------------------------------------
EVP_TriggerRefData* PatternLV::
GetTriggerRefData() const
  
{
  if (TriggerRefDataPtr.IsNull()) {
    ((PatternLV*)this)->TriggerRefDataPtr = NEW_BASESHARED_OBJECT EVP_TriggerRefData();
  }
  return TriggerRefDataPtr.dref();
}


//------------------------------------------------------------------------------------------------------
// Returns pointer to the EVP_DspSupportData sub object. If the object does not already exist it will be
// created and then the pointer will be returned.
//------------------------------------------------------------------------------------------------------
EVP_DspSupportData* PatternLV::
GetDspSupportData() const
  
{
  if (DspSupportDataPtr.IsNull()) {
    ((PatternLV*)this)->DspSupportDataPtr = NEW_BASESHARED_OBJECT EVP_DspSupportData();
  }
  return DspSupportDataPtr.dref();
}


#if !defined(STAND_ALONE)  
//------------------------------------------------------------------------------------------------------
// Returns pointer to the EVP_PatternLoadData sub object. If the object does not already exist it will be
// created and then the pointer will be returned.
//------------------------------------------------------------------------------------------------------
EVP_PatternLoadData* PatternLV::
GetPatternLoadData() const
  
{
  if (PatternLoadDataPtr.IsNull()) {
    ((PatternLV*)this)->PatternLoadDataPtr = NEW_BASESHARED_OBJECT EVP_PatternLoadData();
  }
  return PatternLoadDataPtr.dref();
}

#endif // !defined(STAND_ALONE)  


//--------------------------------------------------------------------------------
// Returns the Pin AliasMap support data object
// Note: Returns NULL, if PinAliasMap support data object is not allocated.
//       Use AllocatePinAliasMapSupportData() API once to allocate the support object.
//-------------------------------------------------------------------------------- 
EVP_PinAliasMapSupportData* PatternLV::
GetPinAliasMapSupportData() const
{
    if (Pattern_type.GetDataRatio() != EVP_ExecuteSource) {
        const PatternLV* sourcelv = GetGenericPatternLV();
        return (sourcelv->GetPinAliasMapSupportData());
    }
    return (PinAliasMapSupportDataPtr.dref());
}

//--------------------------------------------------------------------------------
// Allocates and returns the Pin AliasMap support data object
// Note: Returns NULL, if PinAliasMap support data object is not supported for current pattern variation.
//       Only the source pattern variation is allowed to allocate Pin AliasMap support data object.
//-------------------------------------------------------------------------------- 
EVP_PinAliasMapSupportData* PatternLV::
AllocatePinAliasMapSupportData()
{
    if (PinAliasMapSupportDataPtr.IsNull()) {
        PinAliasMapSupportDataPtr = NEW_BASESHARED_OBJECT EVP_PinAliasMapSupportData(this);
    }
    return (PinAliasMapSupportDataPtr.dref());
}

//--------------------------------------------------------------------------------
// Returns the Pin support data object
// Note: Returns NULL, if Pin support data object is not allocated.
//       Use AllocatePinSupportData() API once to allocate the support object.
//-------------------------------------------------------------------------------- 
EVP_PinSupportData* PatternLV::
GetPinSupportData() const
{
    if (Pattern_type.GetDataRatio() != EVP_ExecuteSource) {
        const PatternLV* sourcelv = GetGenericPatternLV();
        return (sourcelv->GetPinSupportData());
    }
    return (PinSupportDataPtr.dref());
}

//--------------------------------------------------------------------------------
// Allocates and returns the Pin support data object
// Note: Returns NULL, if Pin support data object is not supported for current pattern variation.
//       Only the source pattern variation is allowed to allocate Pin support data object.
//-------------------------------------------------------------------------------- 
EVP_PinSupportData* PatternLV::
AllocatePinSupportData()
{
    if (PinSupportDataPtr.IsNull()) {
        PinSupportDataPtr = NEW_BASESHARED_OBJECT EVP_PinSupportData(this);
    }
    return (PinSupportDataPtr.dref());
}


//--------------------------------------------------------------------------------
// Allocates and returns the BackgroundVector support data object
// Note: Returns NULL, if BackgroundVector support data object is not supported for current pattern variation.
//       Only the source pattern variation is allowed to allocate BackgroundVector support data object.
//-------------------------------------------------------------------------------- 
EVP_ScanSupportData* PatternLV::
GetScanSupportData() const
{
    if (ScanSupportDataPtr.IsNull()) {
        return  ((PatternLV*)this)->AllocateScanSupportData();
    }
    return (ScanSupportDataPtr.dref());
}

//--------------------------------------------------------------------------------
// Allocates and returns the ScanSupport data object
// Note: Returns NULL, if ScanSupport data object is not supported for current pattern variation.
//       Only the source pattern variation is allowed to allocate ScanSupport data object.
//-------------------------------------------------------------------------------- 
EVP_ScanSupportData* PatternLV::
AllocateScanSupportData() 
{
    if (Pattern_type.GetPatternContent() != UTL_SCAN_PAT) return NULL;
    if (ScanSupportDataPtr.IsNull()) {
        ScanSupportDataPtr = NEW_BASESHARED_OBJECT EVP_ScanSupportData(this);
    }
    return (ScanSupportDataPtr.dref());
}


// ---------------------------------------------------------------------------

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:

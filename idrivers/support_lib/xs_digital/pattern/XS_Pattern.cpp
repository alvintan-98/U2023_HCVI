// ***************************************************************************** 
// XS_Pattern.cpp
// ***************************************************************************** 
// Force code to be compiled with TPA defined.  There are no #if defined(TPA) sections in this file, but the definition
// effects certain included header files which contain #if defined(TPA) sections.


#if defined(STAND_ALONE)

// The StandAlonePrimitives.hxx file defines classes that are used
// to replace the classes in the else pared of STAND_ALONE if.
// This will  make the object work in virtual memory.
#include <SAPatCompile/StandAlonePrimitives.hxx>

#else // #if defined(STAND_ALONE)

#include "dev/PinSupport.h"

utl_HWAttr &GetXSDigitalFilter();
#include "XS_ResourceAllocator.h"

#ifndef TPA
#define TPA
#endif

#include <pattern_load.h> // for GpidObject and PatternManagement

#endif

#include <vector>
#include "UnisonDriver.h"
#include <XS_GenericToSplit.h>
#include <dev/UTLDigitalSupport.h>

#define XS_SendPipeline       64
#define XS_MatchPipeline      145

using namespace UTL;

// ***************************************************************************************
//     DMD_PatternManager class
// ***************************************************************************************


XS_PatternManager* XS_PatternManager::m_instance = 0;    // static singleton pointer

XS_PatternManager::XS_PatternManager()
{
}

XS_PatternManager::~XS_PatternManager()
{
    for (std::vector<XS_Pattern*>::iterator iter(m_patArray.begin()); iter != m_patArray.end(); ++iter) {
        if (*iter) {
            delete *iter;
        }
    }
    m_patArray.clear();
    m_instance = NULL;
}

XS_PatternManager * XS_PatternManager::Instance()
{
    if (m_instance == NULL) {
        m_instance = new XS_PatternManager();
    }
    return m_instance;
}


void XS_PatternManager::Clear()
{
    delete m_instance;
    m_instance = NULL;
}


// get pointer to XS_Pattern instance, or create one if missing
XS_Pattern* XS_PatternManager::
GetPattern(unsigned int pId)
{
    if (pId == 0xFFFFFFFF)
        return NULL;

    // if pId is beyond the array bounds, resize the array
    if (pId >= m_patArray.size())
        m_patArray.resize(pId + 1);

    // if needed, create an instance of XS_PatternExec
    if (m_patArray[pId] == NULL)
        m_patArray[pId] = new XS_Pattern(pId);

    return m_patArray[pId];
}

XS_Pattern* XS_PatternManager::
GetPattern(const std::string &patternName)
{
#if !defined(STAND_ALONE)
    for (auto m_patArrayIter = m_patArray.begin(); m_patArrayIter != m_patArray.end(); m_patArrayIter++)
    {
        UTLPatternSupport utlpat((*m_patArrayIter)->GetPatternId());
        if (patternName == (const char *)utlpat.GetName())
            return *m_patArrayIter;
    }
#endif
    return NULL;
}


// sbadalya 157757 05-25-2015
// Delete XS_Pattern by pId
void XS_PatternManager::DeletePattern(unsigned int pId)
{
    if (pId >= 0 && pId < m_patArray.size())
    {
        delete m_patArray[pId];
        m_patArray[pId] = NULL;
    }
}


// ***************************************************************************************
//     XS_Pattern class
// ***************************************************************************************

XS_Pattern::XS_Pattern(unsigned int pId) : m_pId(pId), SplitData(NULL),
					   TSPattern(pId, XS_SendPipeline, XS_MatchPipeline),
                                           KapMultiplier(-1),
                                           TranslateFailed(false)
{
    m_debugPrint = (getenv("XS_PAT_LOAD_DEBUG") != NULL);
}

XS_Pattern::~XS_Pattern()
{
#if (STAND_ALONE)

   UTLPatternSupport utlpat(m_pId);
   unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("FX");
   UTLDigitalSliceIter slice_iter = utlpat.GetDigitalSliceIter();
   

   slice_iter.Begin();
   for (; !slice_iter.End(); ++slice_iter) {
      UTLDigitalSlice slice = *slice_iter;
      UTLPatternType cpatType(XS_CPM_PAT, digital_typeid, slice.GetDataRatio());
      UTLInstrPatVarSupport cutlInstrPat = utlpat.GetTranslatedPatternVar(slice, cpatType);
      if (cutlInstrPat.Valid()) {
          int cplvid = cutlInstrPat.GetID();
          XS_PatternLVManager::Instance()->DeletePatternLV(cplvid);
      }

      UTLPatternType dpatType(XS_DPM_PAT, digital_typeid, slice.GetDataRatio());
      UTLInstrPatVarSupport dutlInstrPat = utlpat.GetTranslatedPatternVar(slice, dpatType);
      if (dutlInstrPat.Valid()) {
          int dplvid = dutlInstrPat.GetID();
          XS_PatternLVManager::Instance()->DeletePatternLV(dplvid);
      }
   }

#endif // (STAND_ALONE)
}

// virtual
int XS_Pattern::SetupPatternTranslation()
{
    UTLPatternSupport utlpat(m_pId);
    UTLDigitalSliceIter slice_iter = utlpat.GetDigitalSliceIter();
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("FX");
    UTL_PatternTranslationStatus Tstatus = UTL_PatternTranslationOK; // set default to Translation Not Needed
    TranslateFailed = false;

    slice_iter.Begin();
    int current_domain_id = (*slice_iter).GetDomainId();
    int current_domain_index = 0;
    bool domain_translation_required = false;
#if defined(STAND_ALONE)
    bool pat_translation_required = false;
#endif
    for (; !slice_iter.End(); ++slice_iter) {

	UTLDigitalSlice slice = *slice_iter;
	int domain_id = slice.GetDomainId();
	int data_ratio = slice.GetDataRatio();

	if (domain_id != current_domain_id)
	    {
		// we just switch domains, update the translation required flag for the  previous domain (domain_index)
		SetTranslationRequiredFlag(current_domain_index, domain_translation_required);
		current_domain_id = domain_id;
		domain_translation_required = false;
		current_domain_index++;
	    }

	//.UDIG fix, need to convert the domainId into a domain index, the namespace should have a idtoindex method
        UTLPatternSupport utlpat(m_pId);
        UTLSrcPatVarSupport srcPatLV = utlpat.GetSourcePatternVar(slice);
	
        std::vector<UTLPatternType> pattern_types;

        if (srcPatLV.GetPatternType().GetPatternContent() == UTL_KAP_PAT)
            pattern_types.push_back(UTLPatternType(UTL_KAP_PAT, digital_typeid, data_ratio));
        else if (srcPatLV.GetPatternType().GetPatternContent() == UTL_SCAN_PAT)
            pattern_types.push_back(UTLPatternType(XS_DPM_PAT, digital_typeid, data_ratio));
        else
        {
            pattern_types.push_back(UTLPatternType(XS_CPM_PAT, digital_typeid, data_ratio));
            pattern_types.push_back(UTLPatternType(XS_DPM_PAT, digital_typeid, data_ratio));
        }
	int translation_id  = -1;
	bool initial_translation = false;
	Tstatus = utlpat.SetupForInstrumentTranslation(slice, pattern_types, true, initial_translation, translation_id);
	if (Tstatus == UTL_PatternTranslationRequired) {
	    domain_translation_required = true; // at least one slice requires translation
#if defined(STAND_ALONE)
	    pat_translation_required = true;
#endif
	}
	
	if (initial_translation && translation_id >= 0) {
	    AddTranslationId(current_domain_index, translation_id); 
#if !defined(StandAlonePrimitives) 
	    utlpat.SetPatternSendPipeline(GetSendPipeline());
	    utlpat.SetPatternMatchPipeline(GetMatchPipeline()); 
#endif // !defined(StandAlonePrimitives) 
	    }
	
	if (translation_id >= 0) {
	    int trans_index = GetTranslationIndex(current_domain_index, translation_id);
	    SetTranslationRequiredFlag(current_domain_index, trans_index, domain_translation_required);
	}
    }

    // update the translation required flag for the  previous domain (domain_index)
    SetTranslationRequiredFlag(current_domain_index, domain_translation_required);

    // set status for the TranslationSetup method
    utlpat.SetTranslationStatus(Tstatus);
    if (Tstatus == UTL_PatternTranslationError)
	TranslateFailed = true;


#if defined(STAND_ALONE)
    if (pat_translation_required == false) {
    XS_PatternLVManager* lvManager = XS_PatternLVManager::Instance();
    delete lvManager;

    XS_PatternManager* pmanager = XS_PatternManager::Instance();
    delete pmanager;
    }
      
#endif



    return 0;
}

//virtual
int XS_Pattern::InitTranslation(int domain_index, int trans_index)
{
  int status = 0;
  int tid = GetTranslationId(domain_index, trans_index);
  UTLPatternTranslate utlTranslObj(tid);
    if (utlTranslObj.GetNumDestPatternLVs() == 0) {
	TranslateFailed = true;
        return -1;
    }
  status = utlTranslObj.InitTranslation();
  return status;
}



// virtual
int XS_Pattern::CreateTranslator(int domain_index, int trans_index)
{
    int status = 0;
    UTLBaseTranslator* translator = (UTLBaseTranslator*)GetTranslatorByIndex(domain_index, trans_index);
       if (translator == NULL) {   // need to make a new one
	int tid = GetTranslationId(domain_index, trans_index);
          UTLPatternTranslate utlTranslObj(tid);
	  int num_destlvs = utlTranslObj.GetNumDestPatternLVs();
	UTLSrcPatVarSupport srcLV = utlTranslObj.GetSourcePatternLV();
	std::vector<UTLInstrPatVarSupport> destlvs;
	    for (int dest_index = 0; dest_index < num_destlvs; dest_index++) {
	    UTLInstrPatVarSupport destlv =  utlTranslObj.GetDestPatternLV(dest_index);
	    destlvs.push_back(destlv);
	    }
	translator = new Generic_ToSplitXn(tid, srcLV, destlvs, SplitData);
	StoreTranslator(domain_index, trans_index, (UTLBaseTranslator*)translator);
    }

    return status;
}

    
int XS_Pattern::
TranslateDomain(int domain_index) 
{
    UTLPatternSupport utlpat(m_pId);
    int domainid  = utlpat.GetDomainId(domain_index);

    // only the domainid is used to get the source pattern.
    UTLDigitalSlice slice(domainid, 1);
    UTLSrcPatVarSupport srcPatLV = utlpat.GetSourcePatternVar(slice);

    int status = 0;
    UTL_TranslationType type = srcPatLV.GetTranslationType();
    // only create the split data for complete translations or partial translations when it does not already exist
    if ((SplitData == NULL && (Generic_ToSplitXn::XS_RequiresCompleteTranslation(type) == false && type != LV_NoTranslation)) ||  
	(type == LV_CompleteTranslation))
    {
	delete SplitData;

        SplitData = new XS_SplitPatMicroInsts(srcPatLV);
        status = SplitData->SplitPattern();
        if (status != 0)  
           utlpat.SetTranslationStatus(UTL_PatternTranslationError);
    }
    if (status == 0) {

	int num_translations = GetNumTranslations(domain_index);
	for  (int trans_index = 0; trans_index < num_translations; trans_index++) {
	    bool translation_needed = IsTranslationRequired(domain_index, trans_index);
	    if (translation_needed) {
		UTLBaseTranslator* translator = NULL;
		
		status = InitTranslation(domain_index, trans_index);
                if (status != 0)  
                   utlpat.SetTranslationStatus(UTL_PatternTranslationError);
		if (status != 0) goto Endtranslation;
		
		status = CreateTranslator(domain_index, trans_index);
                if (status != 0)  
                   utlpat.SetTranslationStatus(UTL_PatternTranslationError);
		if (status != 0) goto Endtranslation;
		
		translator = GetTranslatorByIndex(domain_index, trans_index);
		if (translator) {
		    status = translator->Translate();
 		    utlpat.SetTranslationStatus(UTL_PatternTranslationStatus(status));
                    if (status != 0)
                        TranslateFailed = true;
		}
		
	    Endtranslation:
                TranslationComplete(domain_index, trans_index, TranslateFailed);
	    }
	}
	
    }
    delete SplitData;
    SplitData = NULL;

        return (status); 
}


int XS_Pattern::
Translate()
{
  //int status = 0;
  UTLPatternSupport utlpat(m_pId);

  int num_domains = GetNumDomains();
  for (int domain_index = 0; domain_index < num_domains; domain_index++) {
      bool domain_needs_translation = IsTranslationRequired(domain_index);
      if (domain_needs_translation) {
	  /*int domain_status =*/ TranslateDomain(domain_index);
	  /*if (domain_status != 0)
	      status = domain_status;*/
      }
  }

  DestroyTranslators();

  KapMultiplier = -1; // reset KAP multiplier

#if defined(STAND_ALONE)
    XS_PatternLVManager* lvManager = XS_PatternLVManager::Instance();
    delete lvManager;

    // WARNING: This deletes this object. Don't do anything with this XS_Pattern object after this
    // line.
    XS_PatternManager* pmanager = XS_PatternManager::Instance();
    delete pmanager;

    XS_MicroInstDataManager* mtableManager = XS_MicroInstDataManager::Instance();
    delete mtableManager;
      
#endif

    return 0;
}



int XS_Pattern::TranslationComplete(int domain_index, int trans_index, boolean trans_error)
{
    int status = 0;
    int tid = GetTranslationId(domain_index, trans_index);
    UTLPatternTranslate utlTranslObj(tid);
    utlTranslObj.TranslationComplete(trans_error);
    UTLBaseTranslator* translator = GetTranslatorByIndex(domain_index, trans_index);
    if (translator) 
	translator->ParallelTranslationCompete();

    return status;
}


#if !defined(STAND_ALONE)

void XS_Pattern::
NotifySyncRefMapping(int syncRefId, const std::vector<UTL_PatternTrigger>& resources)
{
    //bool status = true;

    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("FX");
    UTLPatternSupport utlpat(m_pId);
    UTLDigitalSliceIter slice_iter = utlpat.GetDigitalSliceIter();

    slice_iter.Begin();
    for (; !slice_iter.End(); ++slice_iter) {
        // int domain_id = (*slice_iter).GetDomainId();
	UTLDigitalSlice slice = *slice_iter;
	
	XS_PatternLV *cpm_patlv = NULL;
	UTLPatternType cpatType(XS_CPM_PAT, digital_typeid, slice.GetDataRatio());
	UTLInstrPatVarSupport utl_cpm_pat = utlpat.GetTranslatedPatternVar(slice, cpatType);
    
	if (utl_cpm_pat.Valid()) {
	    int plvid = utl_cpm_pat.GetID();
	    cpm_patlv = XS_PatternLVManager::Instance()->GetPatternLV(plvid);
	    if (cpm_patlv)
		cpm_patlv->NotifySyncRefMapping(syncRefId, resources);
	    else {
		char buff[1024];
		sprintf(buff, "Unable to NotifySyncRefMapping for pattern '%s'. Problems while mapping slice.", (const char *)utlpat.GetName());
		UTL_ReportError(UTL_ERR_INVALID_CONTEXT, buff);
		//status = false; 
		return;
	    }
	}
    }  
}

bool XS_Pattern::
LoadSlice(UTL::SITE site, UTLDigitalSlice slice, bool complete_load)
{
    XS::SliceSegContext scxt(slice);		// This will setup SEGEN to the correct values
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("FX");
    UTLPatternSupport utlpat(m_pId);

    std::vector<XS_PatternLV*> patlvVec(UTL_END_PATTERN_CONTENT_TYPES, NULL);

    // Get the PatternLVs for the pattern types
    for (int patTypeIdx = 0; patTypeIdx < UTL_END_PATTERN_CONTENT_TYPES; patTypeIdx++)
    {
        UTLPatternType patType(patTypeIdx, digital_typeid, slice.GetDataRatio());
        UTLInstrPatVarSupport utl_pat = utlpat.GetTranslatedPatternVar(slice, patType);

        if (utl_pat.Valid())
            patlvVec[patTypeIdx] = XS_PatternLVManager::Instance()->GetPatternLV(utl_pat.GetID());
    }
    bool load_status = true;

    // Resolve labels
    if (patlvVec[XS_CPM_PAT] && complete_load)
        load_status = patlvVec[XS_CPM_PAT]->ResolveTSLabels(patlvVec[XS_DPM_PAT]);
    if (load_status == false) {
        // The pattern file translation had a bug which caused the label names to be wrong in nexted loops.

        char errMsg[1024];
        sprintf(errMsg, "FX1: Unable to load pattern \"%s\". The pattern contains an incomplete translation. Please recompile the pattern.", (const char*) patlvVec[XS_CPM_PAT]->GetName());
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
        return load_status;
    }

    // Load the patternLVs
    for (int patTypeIdx = 0; patTypeIdx < UTL_END_PATTERN_CONTENT_TYPES; patTypeIdx++)
        if (patlvVec[patTypeIdx])
            load_status = patlvVec[patTypeIdx]->Load(site, complete_load);

    if (load_status != true)  {
	char buff[1024];
	sprintf(buff, "Unable to load pattern '%s'. Problems while loading slice.", (const char *)utlpat.GetName());
	UTL_ReportError(UTL_ERR_INVALID_CONTEXT, buff);
	load_status = false; 
	return load_status;
    }
	
    return load_status;
	
}





 
bool XS_Pattern::Load(UTL::SITE site, bool complete_load)
{
    if (TranslationFailed()) return false;
    bool status = true;

    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("FX");
    UTLPatternSupport utlpat(m_pId);
    UTLDigitalSliceIter slice_iter = utlpat.GetDigitalSliceIter();
    utl_HWAttr& xs_pin_filter = GetXSDigitalFilter();
    const UTLPatternNamespaceSupport pat_group = utlpat.GetPatternNameSpace();
    XS::PatNamespaceContext ns_cxt(pat_group.GetID());                  // Will establish the context for SEGID and SEGEN

    status &= CheckPatternPinCompilation(digital_typeid, xs_pin_filter);
    if (status == false) return status; 

    slice_iter.Begin(xs_pin_filter);
    for (; !slice_iter.End(); ++slice_iter) {
        // int domain_id = (*slice_iter).GetDomainId();
	UTLDigitalSlice slice = *slice_iter;
	status = LoadSlice(site, slice, complete_load);
    }
    return status;

}


void XS_Pattern::RemapPattern()
{

    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("FX");
    UTLPatternSupport utlpat(m_pId);
    UTLDigitalSliceIter slice_iter = utlpat.GetDigitalSliceIter();
    utl_HWAttr& xs_pin_filter = GetXSDigitalFilter();

    slice_iter.Begin(xs_pin_filter);
    for (; !slice_iter.End(); ++slice_iter) {
        // int domain_id = (*slice_iter).GetDomainId();
	UTLDigitalSlice slice = *slice_iter;

	XS_PatternLV *cpm_patlv = NULL;
	XS_PatternLV *dpm_patlv = NULL;
	UTLPatternType cpatType(XS_CPM_PAT, digital_typeid, slice.GetDataRatio());
	UTLInstrPatVarSupport utl_cpm_pat = utlpat.GetTranslatedPatternVar(slice, cpatType);
    
	if (utl_cpm_pat.Valid()) {
	    int plvid = utl_cpm_pat.GetID();
	    cpm_patlv = XS_PatternLVManager::Instance()->GetPatternLV(plvid);
	    cpm_patlv->RemapPattern();
	}

	UTLPatternType dpatType(XS_DPM_PAT, digital_typeid, slice.GetDataRatio());
	UTLInstrPatVarSupport utl_dpm_pat = utlpat.GetTranslatedPatternVar(slice, dpatType);
	if (utl_dpm_pat.Valid()) {
	    int plvid = utl_dpm_pat.GetID();
	    dpm_patlv = XS_PatternLVManager::Instance()->GetPatternLV(plvid);
	    dpm_patlv->RemapPattern();
	}
    }
}



int XS_Pattern::
GetGenericPatternInfo (UTL::Pattern& retpat, int& uno_line_number, int32_t CpmPid, int32_t DpmPid, int32_t CpmOffs, int32_t DpmOffs)
{
  if (CpmPid <= 0 && DpmPid <= 0) return -1;
  uno_line_number = -1;

  int source_start = -1, source_end = -1;
  XS_PatternLV* pat = NULL;
  if (DpmPid > 0) {
     pat = XS_PatternLVManager::Instance()->GetPatternPid(DpmPid);
     if (pat != NULL)
         pat -> GetGenericOrigAddress(DpmOffs, source_start, source_end);
     else
       DpmOffs = -1;

     /*
     if (pat != NULL && pat->GetPatternType().GetDataRatio() >= EVP_Execute_evX2)
       {
	 const char* pname = NULL;
	 UTLPatternLV patlv(pat->GetPatternLVId());
	 int dpm_svm_offset = patlv.GetSourceAddr(DpmOffs, pname);
	 if (dpm_svm_offset >=0)
	   DpmOffs = dpm_svm_offset;
       }
     */
  }
  else
    DpmOffs = -1;

  if ((DpmOffs < 0) && (CpmPid > 0)) {
    pat = XS_PatternLVManager::Instance()->GetPatternPid(CpmPid);
    if (pat != NULL)
      pat -> GetGenericOrigAddress(CpmOffs, source_start, source_end);

    /*
    if (pat->GetPatternType().GetDataRatio() >= EVP_Execute_evX2)
      {
	const char* pname = NULL;
	 UTLPatternLV patlv(pat->GetPatternLVId());
	 int cpm_svm_offset = patlv.GetSourceAddr(CpmOffs, pname);
	if (cpm_svm_offset >=0)
	  CpmOffs = cpm_svm_offset;
      }
    */
  }
  else
    CpmOffs = -1;

  if ((pat == NULL) || (source_start < 0)) return -1;
  
  UTLInstrPatVarSupport patlv(pat->GetPatternLVId());
  retpat = UTL::Pattern(patlv.GetName());

  UTLSrcPatVarSupport source_pat = patlv.GetSourcePatLV();
  if (source_pat.Valid())
  {
    std::string fname;
    source_pat.GetFileAndLine (source_start, fname, uno_line_number);
  }
  return  source_start;
}

bool XS_Pattern::
GetScanInfo(int32_t DpmPid, int32_t DpmOffs, int tc, int& scanBit, int& scanRegister, UTLDigitalSlice slice)
{
    scanBit = -1;
    scanRegister = -1;

    XS_PatternLV *pat = NULL;
    pat = XS_PatternLVManager::Instance()->GetPatternPid(DpmPid);
    if (pat && pat->IsScanPatternType())
    {
        // Add up the cycles executed in the patterns before this one in the burst
        int previousPatternCycles = 0; // cumulative cycles in the burst patterns before this one
        UTLBurstExecSupport exec(UTLBurstExecSupport::GetActiveBurstId());
        int numRows = exec.GetNumRows();
        if (numRows > 1) // if this burst has only one pattern we don't need to do this
        {
            for (int rowIdx = 0; rowIdx < numRows; rowIdx++)
            {
                UTLPatternSupport pattern = exec.GetPattern(rowIdx);
                XS_PatternLV *burst_patlv = XS_PatternLVManager::Instance()->GetPatternLV(pattern, XS_DPM_PAT, slice);
                if (!burst_patlv) continue;
                int patternCount = burst_patlv->GetPatternCount();
                if (burst_patlv->GetPID() == DpmPid && 
                    tc > previousPatternCycles && 
                    tc < (previousPatternCycles + patternCount))
                    break;
                previousPatternCycles += patternCount;
            }
        }
        int vectorScanBit = -1;  // index into the current scan chain at the start of this vector
        int scanCycleCount = -1; // cycle count into the pattern at the start of this vector
        bool rval = pat->GetScanBit(DpmOffs, scanRegister, vectorScanBit, scanCycleCount); 
        if (rval)
            scanBit = tc - 1 - previousPatternCycles - scanCycleCount + vectorScanBit;
        return rval;
    }

    return false;
}



//-------------------------------------------------------------------------
// Returns the XS_PatternLV object that corresponds to the specified slice.
//-------------------------------------------------------------------------
XS_PatternLV* XS_Pattern::GetXSPatternLV(const UTLDigitalSlice& slice, UTLPatternSupport& utlpat)
{
    XS_PatternLV* xs_patlv = NULL;
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("FX");
    UTLPatternType pattype = UTLPatternType(XS_CPM_PAT, digital_typeid, slice.GetDataRatio());
    UTLInstrPatVarSupport utlpatlv = utlpat.GetTranslatedPatternVar(slice, pattype);
    if ( utlpatlv.Valid() ) {
        xs_patlv = XS_PatternLVManager::Instance()->GetPatternLV(utlpatlv);
    }

    return xs_patlv;
}
//-------------------------------------------------------------------------------------------------
// Returns the KeepAlive pattern multiplier across all slices
//-------------------------------------------------------------------------------------------------
int  XS_Pattern::
GetKapMultiplier (UTLPatternType pat_type, int min_kap_counts, int rpt_pipeline)
{
    if (KapMultiplier == -1) {
	// Compute the KapMultiplier across all segments
	
	UTLPatternSupport utlpat(m_pId);
	UTLDigitalSliceIter slice_iter = utlpat.GetDigitalSliceIter();
	unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("FX");
	int Tstatus = 0; // set default to Translation Not Needed
	
	slice_iter.Begin();
	int current_domain_id = (*slice_iter).GetDomainId();
	int current_domain_index = 0;
	bool domain_translation_required = false;
	for (; !slice_iter.End(); ++slice_iter) {
	    
	    UTLDigitalSlice slice = *slice_iter;
	    int domain_id = slice.GetDomainId();
	    int data_ratio = slice.GetDataRatio();
	    
	    UTLInstrPatVarSupport patlv = utlpat.GetTranslatedPatternVar((*slice_iter), pat_type);
	    if (patlv.Valid()) {
		XS_PatternLV* xs_patlv = XS_PatternLVManager::Instance()->GetPatternLV(patlv.GetID());
	        int patlv_kap_multiplier = xs_patlv->GetKapMultiplier (min_kap_counts, rpt_pipeline);
		if (patlv_kap_multiplier > KapMultiplier) {
		    // Found larger PatternLV KapMultipiler
		    KapMultiplier = patlv_kap_multiplier;
		}
	    }
	}
    }
    return (KapMultiplier);
}

#endif // !defined(STAND_ALONE)


void XS_Pattern::
DebugDump(FILE* file, int indent) const
{
#if !defined(STAND_ALONE)
    UTLPatternSupport utlpat(m_pId);
    UTLDigitalSliceIter slice_iter = utlpat.GetDigitalSliceIter();
    std::string patternName = EV_NS((const char *)utlpat.GetName());

    slice_iter.Begin();
    for (; !slice_iter.End(); ++slice_iter) {
	UTLDigitalSlice slice = *slice_iter;
        XS_PatternLV *cpatlv = XS_PatternLVManager::Instance()->GetPatternLV(patternName.c_str(), XS_CPM_PAT, *slice_iter);
        XS_PatternLV *dpatlv = XS_PatternLVManager::Instance()->GetPatternLV(patternName.c_str(), XS_DPM_PAT, *slice_iter);
        XS_PatternLV *kpatlv = XS_PatternLVManager::Instance()->GetPatternLV(patternName.c_str(), UTL_KAP_PAT, *slice_iter);

        if (cpatlv) {
	    fprintf (file, "%sDumping CPM  XS_PatternLV object \n", EV_NS(ev_Indent(indent+1)));
	    cpatlv->DebugDump(file, indent+1);
	    fprintf (file, "%sEnd of CPM  XS_PatternLV object \n\n", EV_NS(ev_Indent(indent+1)));
	}
        if (dpatlv) {
            fprintf (file, "%sDumping DPM  XS_PatternLV object \n", EV_NS(ev_Indent(indent+1)));
            dpatlv->DebugDump(file, indent+1);
            fprintf (file, "%sEnd of DPM  XS_PatternLV object \n\n", EV_NS(ev_Indent(indent+1)));
        }
        if (kpatlv) {
            fprintf (file, "%sDumping KAP  XS_PatternLV object \n", EV_NS(ev_Indent(indent+1)));
            kpatlv->DebugDump(file, indent+1);
            fprintf (file, "%sEnd of KAP  XS_PatternLV object \n\n", EV_NS(ev_Indent(indent+1)));
        }

    }
#endif // !defined(STAND_ALONE)
}



bool XS_Pattern::
VerifyPattern(int hwType) const
{
    bool verifyStatus = true;
#if !defined(STAND_ALONE)

   UTLPatternSupport utlpat(m_pId);
   unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("FX");
   UTLDigitalSliceIter slice_iter = utlpat.GetDigitalSliceIter();
   

   slice_iter.Begin();
   for (; !slice_iter.End(); ++slice_iter) {
      UTLDigitalSlice slice = *slice_iter;
      UTLPatternType cpatType(XS_CPM_PAT, digital_typeid, slice.GetDataRatio());
      UTLInstrPatVarSupport cutlInstrPat = utlpat.GetTranslatedPatternVar(slice, cpatType);
      if (!cutlInstrPat.Valid()) continue;
      int cplvid = cutlInstrPat.GetID();
      XS_PatternLV *cpatLV = XS_PatternLVManager::Instance()->GetPatternLV(cplvid);
      if  (cpatLV) {
	  bool sliceStatus = cpatLV->VerifyPattern(slice, hwType);
	  if (sliceStatus == false)
	      verifyStatus = false;
      }

      UTLPatternType dpatType(XS_DPM_PAT, digital_typeid, slice.GetDataRatio());
      UTLInstrPatVarSupport dutlInstrPat = utlpat.GetTranslatedPatternVar(slice, dpatType);
      if (!dutlInstrPat.Valid()) continue;
      int dplvid = dutlInstrPat.GetID();
      XS_PatternLV *dpatLV = XS_PatternLVManager::Instance()->GetPatternLV(dplvid);
      if  (dpatLV) {
	  bool sliceStatus = dpatLV->VerifyPattern(slice, hwType);
	  if (sliceStatus == false)
	      verifyStatus = false;
      }

   }
#endif
   return verifyStatus;
}



void XS_Pattern::
SerializeName(std::string name, std::vector<int>& outdata)
{
    int name_len = name.size() +1;
    outdata.push_back(name_len);
    if (name_len > 0) {
	int num_elements = (name_len -1) /4 +1;
	char lname[num_elements*4];
	memset(lname, 0, sizeof(lname));
	strcpy(lname, name.c_str());
	int* lname_ptr = (int*)lname;
	for (int index = 0; index < num_elements; index++)
	    outdata.push_back(lname_ptr[index]);
    }
}

std::string XS_Pattern::
DeserializeName(const std::vector<int>& serialized_data, int& vindex)
{
    std::string ret_name;
    int name_len = serialized_data[vindex++];
    if (name_len > 0) {
	int num_elements = (name_len -1) /4 +1;
	
	char* name = (char*)&serialized_data[vindex];
	ret_name = name;
	vindex += num_elements;
    }
    return ret_name;
}



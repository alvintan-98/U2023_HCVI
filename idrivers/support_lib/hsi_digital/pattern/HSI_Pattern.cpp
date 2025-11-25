//
// Copyright (C) Cohu 2020
//               ALL RIGHTS RESERVED
//
// Module: HSI_Pattern.cpp
// Created: Nov 9, 2020
// Description:
//

#include "HSI_Pattern.h"
#include "UTL_CosmosExceptions.h"

#include "HSI_Translator.h"
//  #include "HSI_PLId.h"
#include <iomanip>

#if !defined(STAND_ALONE)
utl_HWAttr &GetHSI2XDigitalFilter();
bool HSI_Pattern::m_dumpLoadTimes = false; // static variable
#endif


HSI_PatternManager* HSI_PatternManager::m_instance = 0;    // static singleton pointer

const char* ev_Indent (int indent);

HSI_PatternManager::HSI_PatternManager()
{
}

HSI_PatternManager::~HSI_PatternManager()
{
    for (std::vector<HSI_Pattern*>::iterator iter(m_patArray.begin()); iter != m_patArray.end(); ++iter) {
        if (*iter) {
            delete *iter;
        }
    }
    m_patArray.clear();
    m_instance = NULL;
}

HSI_PatternManager * HSI_PatternManager::Instance()
{
    if (m_instance == NULL) {
        m_instance = new HSI_PatternManager();
    }
    return m_instance;
}

// get pointer to HSI_Pattern instance, or create one if missing
HSI_Pattern * HSI_PatternManager::GetPattern(unsigned int pId)
{
    if ( pId == 0xFFFFFFFF)
        return NULL;

    // if pId is beyond the array bounds, resize the array
    if ( pId >= m_patArray.size() )
        m_patArray.resize(pId + 1);

    // if needed, create an instance of HSI_PatternExec
    if ( m_patArray[pId] == NULL )
        m_patArray[pId] = new HSI_Pattern(pId);

    return m_patArray[pId];
}

// sbadalya 157757 05-25-2015
// Delete HSI_Pattern by pId
void HSI_PatternManager::DeletePattern(unsigned int pId)
{
    if (pId >= 0 && pId < m_patArray.size())
    {
        delete m_patArray[pId];
        m_patArray[pId] = NULL;
    }
}

HSI_Pattern::HSI_Pattern(unsigned int pId) :
        m_tiPatId(pId),
        m_utlPat(pId),
        TSPattern(pId, 0, 0)
{
#if !defined(STAND_ALONE)
    m_dumpLoadTimes = (getenv("HSI_PAT_LOAD_TIMES") != NULL);
#endif
}

HSI_Pattern::~HSI_Pattern()
{
#if (STAND_ALONE)
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("HSI");
    UTLDigitalSliceIter slice_iter = m_utlPat.GetDigitalSliceIter();

    slice_iter.Begin();
    for ( ; !slice_iter.End(); ++slice_iter ) {
        UTLDigitalSlice slice = *slice_iter;
        UTLPatternType patType(HSI_PAT, digital_typeid, slice.GetDataRatio());
        UTLInstrPatVarSupport utlInstrPat = m_utlPat.GetTranslatedPatternVar(slice, patType);
        if ( !utlInstrPat.Valid() )
            continue;
        HSI_PatternLVManager::Instance()->DeletePatternLV(utlInstrPat.GetID());
    }
#endif // (STAND_ALONE)

}

// virtual
int HSI_Pattern::SetupPatternTranslation()
{
    UTLDigitalSliceIter slice_iter = m_utlPat.GetDigitalSliceIter();
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("HSI");
    UTL_PatternTranslationStatus tStatus = UTL_PatternTranslationOK; // set default to Translation Not Needed
    TranslateFailed = false;

    slice_iter.Begin();
    int current_domain_id = (*slice_iter).GetDomainId();
    int current_domain_index = 0;
    bool domain_translation_required = false;
#if defined(STAND_ALONE)
    bool pat_translation_required = false;
#endif

    for ( ; !slice_iter.End(); slice_iter++ ) {
        UTLDigitalSlice slice = *slice_iter;

        int domain_id = slice.GetDomainId();
        if ( domain_id != current_domain_id ) {
            // we just switch domains, update the translation required flag for the  previous domain (domain_index)
            SetTranslationRequiredFlag(current_domain_index, domain_translation_required);
            current_domain_id = domain_id;
            domain_translation_required = false;
            current_domain_index++;
        }

        //.UDIG fix, need to convert the domainId into a domain index, the namespace should have a idtoindex method

        UTLPatternType hsi_pattype(HSI_PAT, digital_typeid, slice.GetDataRatio());
        std::vector<UTLPatternType> pattern_types;
        pattern_types.push_back(hsi_pattype);

        int translation_id  = -1;
        bool initial_translation = false;
        UTL_PatternTranslationStatus slice_translation_status = m_utlPat.SetupForInstrumentTranslation(slice, pattern_types, false, initial_translation, translation_id);
        if ( slice_translation_status == UTL_PatternTranslationRequired && tStatus != UTL_PatternTranslationError) {
            domain_translation_required = true; // at least one slice requires translation
#if defined(STAND_ALONE)
	    pat_translation_required = true;
#endif

            // at least one slice needs to be translated.
            tStatus = UTL_PatternTranslationRequired;
        }
	else if (slice_translation_status == UTL_PatternTranslationError)
	    tStatus = slice_translation_status;

        if ( initial_translation && translation_id >= 0 ) {
            AddTranslationId(current_domain_index, translation_id);
            m_utlPat.SetPatternSendPipeline(GetSendPipeline());
            m_utlPat.SetPatternMatchPipeline(GetMatchPipeline());
        }

        if ( translation_id >= 0 ) {
            int trans_index = GetTranslationIndex(current_domain_index, translation_id);
            SetTranslationRequiredFlag(current_domain_index, trans_index, domain_translation_required);
        }
    }

    // update the translation required flag for the  previous domain (domain_index)
    SetTranslationRequiredFlag(current_domain_index, domain_translation_required);


    // set status for the TranslationSetup method
    m_utlPat.SetTranslationStatus(tStatus);
    if (tStatus == UTL_PatternTranslationError)
	TranslateFailed = true;

#if defined(STAND_ALONE)
    if (pat_translation_required == false) {
    HSI_PatternLVManager* lvManager = HSI_PatternLVManager::Instance();
    delete lvManager;
    }
      
#endif


    return 0;
}

///virtual
int HSI_Pattern::InitTranslation(int domain_index, int trans_index)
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

int HSI_Pattern::CreateTranslator(int domain_index, int trans_index)
{
    int status = 0;
    HSI_Translator* translator = (HSI_Translator*)GetTranslatorByIndex(domain_index, trans_index);
    if (translator != NULL) {
        delete translator;
        translator = NULL;
    }
    if ( translator == NULL ) {   // need to make a new one
        int tid = GetTranslationId(domain_index, trans_index);
        UTLPatternTranslate utlTranslObj(tid);
        int num_destlvs = utlTranslObj.GetNumDestPatternLVs();
        UTLSrcPatVarSupport srcLV = utlTranslObj.GetSourcePatternLV();
        UTLInstrPatVarSupport destLV =  utlTranslObj.GetDestPatternLV(0);
        translator = new HSI_Translator(tid, srcLV, destLV);
        StoreTranslator(domain_index, trans_index, (UTLBaseTranslator*)translator);
    }

    return status;
}

int HSI_Pattern::TranslateDomain(int domain_index)
{
    int status = 0;
    int domainid  = m_utlPat.GetDomainId(domain_index);

    // only the domainid is used to get the source pattern.
    UTLDigitalSlice slice(domainid, 1);
    UTLSrcPatVarSupport srcPatLV = m_utlPat.GetSourcePatternVar(slice);

    int num_translations = GetNumTranslations(domain_index);
    for  ( int trans_index = 0; trans_index < num_translations; trans_index++ ) {
        bool translation_needed = IsTranslationRequired(domain_index, trans_index);
        if ( translation_needed ) {
            UTLBaseTranslator* translator = NULL;

            status = InitTranslation(domain_index, trans_index);
            if ( status != 0 ) goto Endtranslation;

            status = CreateTranslator(domain_index, trans_index);
            if ( status != 0 ) goto Endtranslation;

            translator = GetTranslatorByIndex(domain_index, trans_index);
            if ( translator ) {
		UTL_PatternTranslationStatus tstatus = (UTL_PatternTranslationStatus) translator->Translate();
                m_utlPat.SetTranslationStatus(tstatus);
		if (tstatus == UTL_PatternTranslationError) {
		    TranslateFailed = true;
                    status = -1;
                }
            }

Endtranslation:
            TranslationComplete(domain_index, trans_index, TranslateFailed);
        }
    }

    return status;
}

int HSI_Pattern:: Translate()
{
    int status = 0;

    int num_domains = GetNumDomains();
    for ( int domain_index =0; domain_index < num_domains; domain_index++ ) {
        bool domain_needs_translation = IsTranslationRequired(domain_index);
        if ( domain_needs_translation ) {
            int domain_status = TranslateDomain(domain_index);
            if ( domain_status != 0 )
                status = domain_status;
        }
    }

    DestroyTranslators();
    m_utlPat.SetTranslationStatus((status == 0) ? UTL_PatternTranslationOK : UTL_PatternTranslationError);

#if defined(STAND_ALONE)
    HSI_PatternLVManager* lvManager = HSI_PatternLVManager::Instance();
    delete lvManager;
#endif



    return status;
}

int HSI_Pattern::TranslationComplete(int domain_index, int trans_index, boolean trans_error)
{
    int status = 0;
    int tid = GetTranslationId(domain_index, trans_index);
    UTLPatternTranslate utlTranslObj(tid);
    utlTranslObj.TranslationComplete(trans_error);
    UTLBaseTranslator* translator = GetTranslatorByIndex(domain_index, trans_index);
    if ( translator )
        translator->ParallelTranslationCompete();

    return status;
}


void HSI_Pattern::DebugDump(FILE* file, int indent) const
{
#if !defined(STAND_ALONE)
    fprintf (file, "%sDebugDump of HSI_Pattern object \n",  EV_NS(ev_Indent(indent)));

    fprintf (file, "%stiPat_Id = %d \n",  EV_NS(ev_Indent(indent+1)), m_tiPatId);

    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("HSI");
    UTLDigitalSliceIter slice_iter = m_utlPat.GetDigitalSliceIter();

    slice_iter.Begin();
    for ( ; !slice_iter.End(); ++slice_iter ) {
        UTLDigitalSlice slice = *slice_iter;
        UTLPatternType patType(HSI_PAT, digital_typeid, slice.GetDataRatio());
        UTLInstrPatVarSupport utlInstrPat = m_utlPat.GetTranslatedPatternVar(slice, patType);
        if ( !utlInstrPat.Valid() )
            continue;
        HSI_PatternLV *patLV = HSI_PatternLVManager::Instance()->GetPatternLV(utlInstrPat);
        if ( patLV ) {
            fprintf (file, "%sDumping Slice: DomainId = %d, DataRatio = %d \n",  EV_NS(ev_Indent(indent+1)), slice.GetDomainId(), slice.GetDataRatio());
            patLV->DebugDump(file, indent+2);
        }
    }
#endif
}

bool HSI_Pattern::
VerifyPattern(int hwType) const
{
    bool verifyStatus = true;
#if !defined(STAND_ALONE)

   unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("HSI");
   UTLDigitalSliceIter slice_iter = m_utlPat.GetDigitalSliceIter();

   slice_iter.Begin();
   for (; !slice_iter.End(); ++slice_iter) {
      UTLDigitalSlice slice = *slice_iter;
      UTLPatternType patType(HSI_PAT, digital_typeid, slice.GetDataRatio());
      UTLInstrPatVarSupport utlInstrPat = m_utlPat.GetTranslatedPatternVar(slice, patType);
      if (!utlInstrPat.Valid()) continue;
      int plvid = utlInstrPat.GetID();
      HSI_PatternLV *patLV = HSI_PatternLVManager::Instance()->GetPatternLV(plvid);
      if  (patLV) {
      	  bool sliceStatus = patLV->VerifyPattern(slice);
	  if (sliceStatus == false)
	      verifyStatus = false;
      }
   }
#endif
   return verifyStatus;
}


void HSI_PatternManager::Clear()
{
    delete m_instance;
    m_instance = NULL;
}



#if !defined(STAND_ALONE)

//-------------------------------------------------------------------------
// Return corresponding source pattern offset for given tester pattern offset
// for the specified digital slice.
//-------------------------------------------------------------------------
int HSI_Pattern::GetGenericSourceOffset(const UTLDigitalSlice& slice, int dest_offset)
{
    HSI_PatternLV* hsi_patlv = GetHSI2XPatternLV(slice);
    if ( hsi_patlv == NULL ) return -1;
    int startOffset, endOffset = 0;
    int sameLoc = hsi_patlv->GetSrcOffset(dest_offset,startOffset, endOffset);
    return startOffset;

}

//-------------------------------------------------------------------------
// Return corresponding tester offset(es) for given source offset
// for the specified digital slice.
//-------------------------------------------------------------------------
int HSI_Pattern::GetGenericDestOffset(const UTLDigitalSlice& slice, int src_offset, int& destBeginOffset, int& destEndOffset)
{
    HSI_PatternLV* hsi_patlv = GetHSI2XPatternLV(slice);
    if ( hsi_patlv == NULL ) return -1;
    return hsi_patlv->GetGenericDestOffset(src_offset, destBeginOffset, destEndOffset);
}

bool HSI_Pattern::Load(bool completeLoad)
{
    if (TranslationFailed()) return false;

    bool status = true;

    double totalTime(0.0), vecDataTime(0.0);
    LTXC::Cosmos::CpuTickTime startTotalTime;

    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("HSI");
    UTLDigitalSliceIter slice_iter = m_utlPat.GetDigitalSliceIter();

    utl_HWAttr &hsi_pin_filter = GetHSI2XDigitalFilter();

    status &= CheckPatternPinCompilation(digital_typeid, hsi_pin_filter);
    if (status == false) return status; 

    // enable loading of pattern
    HSI_PatternLVManager* lvManager = HSI_PatternLVManager::Instance();
    // std::cout << "Enabling segment loading << std::endl;

    bool noException = false;
    try {
        slice_iter.Begin(hsi_pin_filter);
        for ( ; !slice_iter.End(); ++slice_iter ) {
            //            lvManager->EnableSegmentLoading();
            // int domain_id = (*slice_iter).GetDomainId();
            UTLDigitalSlice slice = *slice_iter;
            UTLPatternType patType(HSI_PAT, digital_typeid, slice.GetDataRatio());
            UTLInstrPatVarSupport utlInstrPat = m_utlPat.GetTranslatedPatternVar(slice, patType);
            if (!utlInstrPat.Valid())
                continue;   // no bits in slice
            HSI_PatternLV *patLV = HSI_PatternLVManager::Instance()->GetPatternLV(utlInstrPat);
	    if (patLV == NULL) continue;

	    status = patLV->LoadSlice(slice, completeLoad);
	    if(m_dumpLoadTimes) {
		vecDataTime += patLV->GetTimeLoadVecData();
	    }
            if ( status != true )  {
                char buff[1024];
                sprintf(buff, "Unable to load pattern '%s'. Problems while loading slice.", (const char *)m_utlPat.GetName());
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, buff);
                status = false;
                return status;
            }
        }
        noException = true;
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)

    LTXC::Cosmos::CpuTickTime stopTotalTime;
    totalTime = stopTotalTime.time(startTotalTime);

    if(m_dumpLoadTimes) {
	UTLDigitalSlice slice(0,1); // assuming this pattern only has one slice on HSI2X
        UTLSrcPatVarSupport srcpat = m_utlPat.GetSourcePatternVar(slice);

	std::cout << std::setw(24) << std::right << m_utlPat.GetName() << " ( " << LoadedSites.GetNumSites() << " Sites )";
	std::cout.setf(std::ios::fixed, std::ios::floatfield);
	std::cout.precision(5);
	std::cout << ", HSI2X LoadTime = " << totalTime 
		  << "s ( VecDataTime = " << vecDataTime
		  << "s, NumVecs = " << srcpat.GetPatternSize();
	std::cout.unsetf(std::ios::floatfield);
        std::cout << std::endl;
    }

    return (status && noException);
}


void HSI_Pattern::
RemapPattern()
{

    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("HSI");
    UTLDigitalSliceIter slice_iter = m_utlPat.GetDigitalSliceIter();
    utl_HWAttr &hsi_pin_filter = GetHSI2XDigitalFilter();
    
    slice_iter.Begin(hsi_pin_filter);
    for ( ; !slice_iter.End(); ++slice_iter ) {
	UTLDigitalSlice slice = *slice_iter;
	UTLPatternType patType(HSI_PAT, digital_typeid, slice.GetDataRatio());
	UTLInstrPatVarSupport utlInstrPat = m_utlPat.GetTranslatedPatternVar(slice, patType);
	if (!utlInstrPat.Valid())
	    continue;   // no bits in slice
	int plvid = utlInstrPat.GetID();
	HSI_PatternLV *patLV = HSI_PatternLVManager::Instance()->GetPatternLV(plvid);
	if (patLV == NULL) continue;
	
	patLV->RemapPattern();
    }
}


//-------------------------------------------------------------------------
// Returns the HSI_PatternLV object that corresponds to the specified slice.
//-------------------------------------------------------------------------
HSI_PatternLV* HSI_Pattern::GetHSI2XPatternLV(const UTLDigitalSlice& slice)
{
    HSI_PatternLV* hsi_patlv = NULL;
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("HSI");
    UTLPatternType hsi_pattype(HSI_PAT, digital_typeid, slice.GetDataRatio());
    UTLInstrPatVarSupport translv = m_utlPat.GetTranslatedPatternVar(slice, hsi_pattype);
    if ( translv.Valid() ) {
        hsi_patlv = HSI_PatternLVManager::Instance()->GetPatternLV(translv);
    }

    return hsi_patlv;
}


bool HSI_PatternManager::ModifyLoopCounter(UTL_ModCounterStruct const &inData)
{

    HSI_Pattern* hsiPattern = GetPattern(inData.PatternId);
    if ( hsiPattern == NULL ) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "In call to \'DIGITAL.ModifyLoopCounter\' on HSI digital,  internal error, patternid invalid");
        return false;
    }


    UTLPatternSupport pat(inData.PatternId);
    UTLDigitalSliceIter slice_iter = pat.GetDigitalSliceIter();
    
    utl_HWAttr &hsi_pin_filter = GetHSI2XDigitalFilter();
    slice_iter.Begin(hsi_pin_filter);
    if (slice_iter.End()) return true;

    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "DIGITAL.ModifyLoopCounter is not supported on HSI2X digital");
    return false;

}

bool HSI_PatternManager::ModifyRepeatCounter(UTL_ModCounterStruct const &inData)
{
    HSI_Pattern* hsiPattern = GetPattern(inData.PatternId);
    if ( hsiPattern == NULL ) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "In call to \'DIGITAL.ModifyRepeatCounter\' on HSI digital,  internal error, patternid invalid");
        return false;
    }


    UTLPatternSupport pat(inData.PatternId);
    UTLDigitalSliceIter slice_iter = pat.GetDigitalSliceIter();
    
    utl_HWAttr &hsi_pin_filter = GetHSI2XDigitalFilter();
    slice_iter.Begin(hsi_pin_filter);
    if (slice_iter.End()) return true;

    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "DIGITAL.ModifyRepeatCounter is not supported on HSI2X digital");
    return false;
}
#endif



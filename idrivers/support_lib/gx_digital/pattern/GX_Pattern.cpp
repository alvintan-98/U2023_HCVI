//
// Copyright (C) LTX-Credence 2012
//               ALL RIGHTS RESERVED
//
// Module: GX_Pattern.cpp
// Created: Dec 19, 2012
// Description:
//

#include "GX_Pattern.h"
#include "UTL_CosmosExceptions.h"

#include "GX_Translator.h"
#include "GX_PLId.h"
#include <iomanip>

#if !defined(STAND_ALONE)
utl_HWAttr &GetGXDigitalFilter();
bool GX_Pattern::m_dumpLoadTimes = false; // static variable
#endif


GX_PatternManager* GX_PatternManager::m_instance = 0;    // static singleton pointer

using namespace GX_STGPAT;
const char* ev_Indent (int indent);

GX_PatternManager::GX_PatternManager()
{
}

GX_PatternManager::~GX_PatternManager()
{
    for (std::vector<GX_Pattern*>::iterator iter(m_patArray.begin()); iter != m_patArray.end(); ++iter) {
        if (*iter) {
            delete *iter;
        }
    }
    m_patArray.clear();
    m_instance = NULL;
}

void GX_PatternManager::Clear()
{
    delete m_instance;
    m_instance = NULL;
}

GX_PatternManager * GX_PatternManager::Instance()
{
    if (m_instance == NULL) {
        m_instance = new GX_PatternManager();
    }
    return m_instance;
}

// get pointer to GX_Pattern instance, or create one if missing
GX_Pattern * GX_PatternManager::GetPattern(unsigned int pId)
{
    if ( pId == 0xFFFFFFFF)
        return NULL;

    // if pId is beyond the array bounds, resize the array
    if ( pId >= m_patArray.size() )
        m_patArray.resize(pId + 1);

    // if needed, create an instance of GX_PatternExec
    if ( m_patArray[pId] == NULL )
        m_patArray[pId] = new GX_Pattern(pId);

    return m_patArray[pId];
}

// sbadalya 157757 05-25-2015
// Delete GX_Pattern by pId
void GX_PatternManager::DeletePattern(unsigned int pId)
{
    if (pId >= 0 && pId < m_patArray.size())
    {
        delete m_patArray[pId];
        m_patArray[pId] = NULL;
    }
}

GX_Pattern::GX_Pattern(unsigned int pId) :
        m_tiPatId(pId),
        m_utlPat(pId),
        TSPattern(pId, GX_SendPipeline, GX_MatchPipeline)
{
#if !defined(STAND_ALONE)
    m_dumpLoadTimes = (getenv("GX_PAT_LOAD_TIMES") != NULL);
#endif
}

GX_Pattern::~GX_Pattern()
{
#if (STAND_ALONE)
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("GX");
    UTLDigitalSliceIter slice_iter = m_utlPat.GetDigitalSliceIter();

    slice_iter.Begin();
    for ( ; !slice_iter.End(); ++slice_iter ) {
        UTLDigitalSlice slice = *slice_iter;
        UTLPatternType patType(GX_PAT, digital_typeid, slice.GetDataRatio());
        UTLInstrPatVarSupport utlInstrPat = m_utlPat.GetTranslatedPatternVar(slice, patType);
        if ( !utlInstrPat.Valid() )
            continue;
        GX_PatternLVManager::Instance()->DeletePatternLV(utlInstrPat.GetID());
    }
#endif // (STAND_ALONE)

}

// virtual
int GX_Pattern::SetupPatternTranslation()
{
    UTLDigitalSliceIter slice_iter = m_utlPat.GetDigitalSliceIter();
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("GX");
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

        UTLPatternType gx_pattype(GX_PAT, digital_typeid, slice.GetDataRatio());
        std::vector<UTLPatternType> pattern_types;
        pattern_types.push_back(gx_pattype);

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
    GX_PatternLVManager* lvManager = GX_PatternLVManager::Instance();
    delete lvManager;
    }
      
#endif


    return 0;
}

///virtual
int GX_Pattern::InitTranslation(int domain_index, int trans_index)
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

int GX_Pattern::CreateTranslator(int domain_index, int trans_index)
{
    int status = 0;
    GX_Translator* translator = (GX_Translator*)GetTranslatorByIndex(domain_index, trans_index);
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
        translator = new GX_Translator(tid, srcLV, destLV);
        StoreTranslator(domain_index, trans_index, (UTLBaseTranslator*)translator);
    }

    return status;
}

int GX_Pattern::TranslateDomain(int domain_index)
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

int GX_Pattern:: Translate()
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
    GX_PatternLVManager* lvManager = GX_PatternLVManager::Instance();
    delete lvManager;
#endif



    return status;
}

int GX_Pattern::TranslationComplete(int domain_index, int trans_index, boolean trans_error)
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

//-------------------------------------------------------------------------
// Return corresponding source pattern offset for given tester pattern offset
// for the specified digital slice.
//-------------------------------------------------------------------------
/*int GX_Pattern::GetGenericSourceOffset(const UTLDigitalSlice& slice, int dest_offset)
{
    GX_PatternLV* gx_patlv = GetGXPatternLV(slice);
    if ( gx_patlv == NULL ) return -1;
    return gx_patlv->GetGenericSourceOffset(dest_offset);

}*/

//-------------------------------------------------------------------------
// Return corresponding tester offset(es) for given source offset
// for the specified digital slice.
//-------------------------------------------------------------------------
/*int GX_Pattern::GetGenericDestOffset(const UTLDigitalSlice& slice, int src_offset, int& destBeginOffset, int& destEndOffset)
{
    GX_PatternLV* gx_patlv = GetGXPatternLV(slice);
    if ( gx_patlv == NULL ) return -1;
    return gx_patlv->GetGenericDestOffset(src_offset, destBeginOffset, destEndOffset);
}*/

void GX_Pattern::DebugDump(FILE* file, int indent) const
{
#if !defined(STAND_ALONE)
    fprintf (file, "%sDebugDump of GX_Pattern object \n",  EV_NS(ev_Indent(indent)));

    fprintf (file, "%stiPat_Id = %d \n",  EV_NS(ev_Indent(indent+1)), m_tiPatId);

    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("GX");
    UTLDigitalSliceIter slice_iter = m_utlPat.GetDigitalSliceIter();

    slice_iter.Begin();
    for ( ; !slice_iter.End(); ++slice_iter ) {
        UTLDigitalSlice slice = *slice_iter;
        UTLPatternType patType(GX_PAT, digital_typeid, slice.GetDataRatio());
        UTLInstrPatVarSupport utlInstrPat = m_utlPat.GetTranslatedPatternVar(slice, patType);
        if ( !utlInstrPat.Valid() )
            continue;
        GX_PatternLV *patLV = GX_PatternLVManager::Instance()->GetPatternLV(utlInstrPat);
        if ( patLV ) {
            fprintf (file, "%sDumping Slice: DomainId = %d, DataRatio = %d \n",  EV_NS(ev_Indent(indent+1)), slice.GetDomainId(), slice.GetDataRatio());
            patLV->DebugDump(file, indent+2);
        }
    }
#endif
}

bool GX_Pattern::
VerifyPattern(int hwType) const
{
    bool verifyStatus = true;
#if !defined(STAND_ALONE)

   unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("GX");
   UTLDigitalSliceIter slice_iter = m_utlPat.GetDigitalSliceIter();

   slice_iter.Begin();
   for (; !slice_iter.End(); ++slice_iter) {
      UTLDigitalSlice slice = *slice_iter;
      UTLPatternType patType(GX_PAT, digital_typeid, slice.GetDataRatio());
      UTLInstrPatVarSupport utlInstrPat = m_utlPat.GetTranslatedPatternVar(slice, patType);
      if (!utlInstrPat.Valid()) continue;
      int plvid = utlInstrPat.GetID();
      GX_PatternLV *patLV = GX_PatternLVManager::Instance()->GetPatternLV(plvid);
      if  (patLV) {
      	  bool sliceStatus = patLV->VerifyPattern(slice);
	  if (sliceStatus == false)
	      verifyStatus = false;
      }
   }
#endif
   return verifyStatus;
}




#if !defined(STAND_ALONE)
bool GX_Pattern::Load(bool completeLoad)
{
    if (TranslationFailed()) return false;

    bool status = true;

    double totalTime(0.0), vecDataTime(0.0), opCodeTime(0.0), scanDataTime(0.0), syncRefTime(0.0);
    LTXC::Cosmos::CpuTickTime startTotalTime;

    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("GX");
    UTLDigitalSliceIter slice_iter = m_utlPat.GetDigitalSliceIter();

    utl_HWAttr &gx_pin_filter = GetGXDigitalFilter();

    status &= CheckPatternPinCompilation(digital_typeid, gx_pin_filter);
    if (status == false) return status; 

    // enable loading of pattern
    GX_PatternLVManager* lvManager = GX_PatternLVManager::Instance();
    // std::cout << "Enabling segment loading << std::endl;

    bool noException = false;
    try {
        slice_iter.Begin(gx_pin_filter);
        for ( ; !slice_iter.End(); ++slice_iter ) {
            lvManager->EnableSegmentLoading();
            // int domain_id = (*slice_iter).GetDomainId();
            UTLDigitalSlice slice = *slice_iter;
            UTLPatternType patType(GX_PAT, digital_typeid, slice.GetDataRatio());
            UTLInstrPatVarSupport utlInstrPat = m_utlPat.GetTranslatedPatternVar(slice, patType);
            if (!utlInstrPat.Valid())
                continue;   // no bits in slice
            GX_PatternLV *patLV = GX_PatternLVManager::Instance()->GetPatternLV(utlInstrPat);
	    if (patLV == NULL) continue;

	    status = patLV->LoadSlice(slice, completeLoad);
	    if(m_dumpLoadTimes) {
		vecDataTime += patLV->GetTimeLoadVecData();
		opCodeTime += patLV->GetTimeLoadOpCodes();
		scanDataTime += patLV->GetTimeLoadScanData();
	    }
            if ( status != true )  {
                char buff[1024];
                sprintf(buff, "Unable to load pattern '%s'. Problems while loading slice.", (const char *)m_utlPat.GetName());
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, buff);
                status = false;
                return status;
            }

	    LTXC::Cosmos::CpuTickTime startSyncRefTime;
            status = patLV->LoadSyncRefs();
	    LTXC::Cosmos::CpuTickTime stopSyncRefTime;
	    syncRefTime = stopSyncRefTime.time(startSyncRefTime);

            if ( status != true ) {
                char buff[1024];
                sprintf(buff, "Unable to load sync refs.");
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
	UTLDigitalSlice slice(0,1); // assuming this pattern only has one slice on GX
        UTLSrcPatVarSupport srcpat = m_utlPat.GetSourcePatternVar(slice);

	std::cout << std::setw(24) << std::right << m_utlPat.GetName() << " ( " << LoadedSites.GetNumSites() << " Sites )";
	std::cout.setf(std::ios::fixed, std::ios::floatfield);
	std::cout.precision(5);
	std::cout << ", GX LoadTime = " << totalTime 
		  << "s ( VecDataTime = " << vecDataTime
		  << "s, NumVecs = " << srcpat.GetPatternSize() 
		  << ", OpCodeTime = " << opCodeTime
		  << "s, ScanDataTime = " << scanDataTime 
		  << "s, NumScanVecs*ChainLength = " << srcpat.GetPatternSize(UTL_ScanBlk)
		  << ", SyncRefTime = " << syncRefTime;
	std::cout.unsetf(std::ios::floatfield);
	std::cout << "s )" << std::endl;
    }

    return (status && noException);
}


void GX_Pattern::
RemapPattern()
{

    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("GX");
    UTLDigitalSliceIter slice_iter = m_utlPat.GetDigitalSliceIter();
    utl_HWAttr &gx_pin_filter = GetGXDigitalFilter();
    
    slice_iter.Begin(gx_pin_filter);
    for ( ; !slice_iter.End(); ++slice_iter ) {
	UTLDigitalSlice slice = *slice_iter;
	UTLPatternType patType(GX_PAT, digital_typeid, slice.GetDataRatio());
	UTLInstrPatVarSupport utlInstrPat = m_utlPat.GetTranslatedPatternVar(slice, patType);
	if (!utlInstrPat.Valid())
	    continue;   // no bits in slice
	int plvid = utlInstrPat.GetID();
	GX_PatternLV *patLV = GX_PatternLVManager::Instance()->GetPatternLV(plvid);
	if (patLV == NULL) continue;
	
	patLV->RemapPattern();
    }
}

void GX_Pattern::NotifySyncRefMapping(int syncRefId, const std::vector<UTL_PatternTrigger>& patternTriggers)
{
    bool status = true;

    unsigned int digitalTypeId = UTLPatternSupport::GetDigitalTypeId("GX");
    UTLDigitalSliceIter sliceIter = m_utlPat.GetDigitalSliceIter();

    sliceIter.Begin();
    for ( ; !sliceIter.End(); ++sliceIter ) {
        // int domain_id = (*sliceIter).GetDomainId();
        UTLDigitalSlice slice = *sliceIter;
        UTLPatternType patType(GX_PAT, digitalTypeId, slice.GetDataRatio());
        UTLInstrPatVarSupport utlInstrPat = m_utlPat.GetTranslatedPatternVar(slice, patType);
        if ( !utlInstrPat.Valid() )
            continue;
        GX_PatternLV *patLV = GX_PatternLVManager::Instance()->GetPatternLV(utlInstrPat);
	if (patLV == NULL) continue;
	patLV->NotifySyncRefMapping(syncRefId, patternTriggers);
    }
    return;
}

//-------------------------------------------------------------------------
// Returns the GX_PatternLV object that corresponds to the specified slice.
//-------------------------------------------------------------------------
GX_PatternLV* GX_Pattern::GetGXPatternLV(const UTLDigitalSlice& slice)
{
    GX_PatternLV* gx_patlv = NULL;
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("GX");
    UTLPatternType gx_pattype(GX_PAT, digital_typeid, slice.GetDataRatio());
    UTLInstrPatVarSupport translv = m_utlPat.GetTranslatedPatternVar(slice, gx_pattype);
    if ( translv.Valid() ) {
        gx_patlv = GX_PatternLVManager::Instance()->GetPatternLV(translv);
    }

    return gx_patlv;
}

bool GX_PatternManager::ModifyLoopCounter(UTL_ModCounterStruct const &inData)
{
    bool retStatus = true;

    GX_Pattern* gxPattern = GetPattern(inData.PatternId);
    if ( gxPattern == NULL ) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "In call to \'DIGITAL.ModifyLoopCounter\' on GX digital,  internal error, patternid invalid");
        return false;
    }


    UTLPatternSupport pat(inData.PatternId);
    UTLDigitalSliceIter slice_iter = pat.GetDigitalSliceIter();
    UTLPatLabelSupport patLabel(inData.LabelId);

    UTL::StringS labelname = patLabel.GetName();
    
    utl_HWAttr &gx_pin_filter = GetGXDigitalFilter();
    slice_iter.Begin(gx_pin_filter);
    if (slice_iter.End()) return true;


    // chect the values to see if they are valid
    std::vector<unsigned int> siteValues;
    bool values_valid = pat.GetAndCheckCountValues(inData.Value, 1, MAX_GX_LOOP_COUNT, 
						  "\'DIGITAL.ModifyLoopCounter\' on GX digital", siteValues);
    if (values_valid == false) 
	return false;
	

    std::string siteValuesStr = (const char*)(inData.Value.GetText());
    for ( ; !slice_iter.End(); ++slice_iter ) {

	GX_PLId gxPLId(*slice_iter, inData.LabelId);

	unsigned int genericLabelOffset = patLabel.GetStartVector(*slice_iter);
	unsigned int tsLabelOffset = gxPLId.GetVectorOffset();

	GX_PatternLV* gxPatLV = gxPattern->GetGXPatternLV(*slice_iter);
	if ( gxPatLV == NULL )
	    continue;
	
	if ( tsLabelOffset == -1 ) {
	    continue;
	}

	
	bool validLoc = pat.ValidLoopCountLocation(*slice_iter, genericLabelOffset);
	if ( validLoc == false ) {
	    char errMsg[1000];
	    UTL::StringS patName = pat.GetName();
	    const char* patternName = (const char*)patName;
	    UTL::StringS labelName = patLabel.GetName();
	    const char* labelNameStr = (const char*)labelName;
	    
	    sprintf(errMsg, "In call to \'DIGITAL.ModifyLoopCounter\' on GX digital, the Micro instruction at (%s.%s) is not a LOOP instruction.", patternName, (const char*)labelNameStr);
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg);
	    return false;
	}

	gxPatLV->UpdateLoopCount(*slice_iter, tsLabelOffset, siteValues);
 	pat.ChangeSegLookupLoopValue(*slice_iter, genericLabelOffset, siteValuesStr.c_str(), siteValues);
    }
    return retStatus;
}

bool GX_PatternManager::ModifyRepeatCounter(UTL_ModCounterStruct const &inData)
{
    bool retStatus = true;

    uint64_t addr, addrOffset=0;

    UTLPatternSupport pat(inData.PatternId);
    UTLDigitalSliceIter slice_iter = pat.GetDigitalSliceIter();
    utl_HWAttr &gx_pin_filter = GetGXDigitalFilter();
    slice_iter.Begin(gx_pin_filter);
    if (slice_iter.End()) return true;

    GX_Pattern* gxPattern = GetPattern(inData.PatternId);
    if ( gxPattern == NULL || (m_patArray.size() <=  inData.PatternId) )  {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "In call to \'DIGITAL.ModifyRepeatCounter\' on GX digital,  internal error, patternid invalid");
        return false;
    }

    UTLPatLabelSupport patLabel(inData.LabelId);

    // chect the values to see if they are valid
    std::vector<unsigned int> siteValues;
    bool values_valid = pat.GetAndCheckCountValues(inData.Value, MIN_GX_RPT_COUNT, MAX_GX_RPT_COUNT, 
						  "\'DIGITAL.ModifyRepeatCounter\' on GX digital", siteValues);
    if (values_valid == false) 
	return false;
	
    std::string siteValuesStr = (const char*)(inData.Value.GetText());
    for ( ; !slice_iter.End(); ++slice_iter ) {

	GX_PLId gxPLId(*slice_iter, inData.LabelId);

	int genericLabelOffset = patLabel.GetStartVector(*slice_iter);
	int tsLabelOffset = gxPLId.GetVectorOffset();
	GX_PatternLV* gxPatLV = gxPattern->GetGXPatternLV(*slice_iter);
	if ( gxPatLV == NULL )
	    continue;
	if ( tsLabelOffset == -1 ) 
	    continue;

	bool valid_loc = pat.ValidRptLocation(*slice_iter, genericLabelOffset);
	if ( valid_loc == false ){
	    char errMsg[1000];
	    UTL::StringS patName = pat.GetName();
	    const char* patternName = (const char*)patName;
	    UTL::StringS labelName = patLabel.GetName();
	    const char* labelNameStr = (const char*)labelName;
	    sprintf(errMsg, "In call to \'DIGITAL.ModifyRepeatCounter\' on GX digital,  the label (%s.%s) is not a valid label for domain (%d) data ratio (%d).",
		    patternName, labelNameStr, (*slice_iter).GetDomainId(), (*slice_iter).GetDataRatio());
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg);
	    return false;
	}

	gxPatLV->UpdateRepeatCount(*slice_iter, tsLabelOffset, siteValues);
	pat.ChangeSegLookupRptCountValue(*slice_iter, genericLabelOffset, siteValuesStr.c_str(), siteValues);
    }

    return retStatus;
}
#endif


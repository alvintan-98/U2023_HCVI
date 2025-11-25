// ***************************************************************************** 
// DMD_Pattern.cpp
// ***************************************************************************** 
#include <Profiler/Region_Timer.hxx>

#if !defined(STAND_ALONE)

#include "UTLDMDHelpers.h"
#include <vector>
#include "CInstrumentManager.h"
#include "CSCDPIN96PVB.h"
//#include "DPIN96Type.h"
#include <iostream>
//#include "UnisonDriver.h"
#include <map>                               //    STL vector class
#include <vector>                            //    STL vector class
#include "primitives.h"

utl_HWAttr &GetD96DigitalFilter();
#endif // !defined(STAND_ALONE)

#include "DMD_Pattern.h"
#include "DMD_Translator.h"
#include "D96_Plid.h"
#include <boost/algorithm/string.hpp> 

using namespace UTL;


#define DMD_SendPipeline  96
#define DMD_MatchPipeline 100

#if !defined(STAND_ALONE)
bool DMD_Pattern::m_dumpLoadTimes = false; // static variable

static void exceptionMessage(const char *method, std::string &s)
{
    boost::replace_last(s, "\n", "");
    std::stringstream ss;
    ss << "Internal error in " << method << "(): ";
    ss << std::endl << s;
    s = ss.str().c_str();
}
#endif // !defined(STAND_ALONE)

// ***************************************************************************************
//     DMD_PatternManager class
// ***************************************************************************************


DMD_PatternManager* DMD_PatternManager::m_instance = 0;    // static singleton pointer

DMD_PatternManager::DMD_PatternManager()
{
}

DMD_PatternManager::~DMD_PatternManager()
{
    for (std::vector<DMD_Pattern*>::iterator iter(m_patArray.begin()); iter != m_patArray.end(); ++iter) {
        if (*iter) {
            delete *iter;
        }
    }
    m_patArray.clear();
    m_instance = NULL;
}


void DMD_PatternManager::Clear()
{
    delete m_instance;
    m_instance = NULL;
}

DMD_PatternManager * DMD_PatternManager::Instance()
{
    if (m_instance == NULL) {
        m_instance = new DMD_PatternManager();
    }
    return m_instance;
}

// get pointer to DMD_Pattern instance, or create one if missing
DMD_Pattern* DMD_PatternManager::GetPattern(int pId)
{
    if (pId < 0)
        return NULL;

    // if pId is beyond the array bounds, resize the array
    if (pId >= m_patArray.size())
        m_patArray.resize(pId + 1);

    // if needed, create an instance of DMD_PatternExec
    if (m_patArray[pId] == NULL)
        m_patArray[pId] = new DMD_Pattern(pId);

    return m_patArray[pId];
}

// sbadalya 157757 05-25-2015
// Delete DMD_Pattern by pId
void DMD_PatternManager::DeletePattern(unsigned int pId)
{
    if (pId >= 0 && pId < m_patArray.size())
    {
        delete m_patArray[pId];
        m_patArray[pId] = NULL;
    }
}


// ***************************************************************************************
//     DMD_Pattern class
// ***************************************************************************************

DMD_Pattern::DMD_Pattern(unsigned int pId) : tiPat_Id(pId), 
                                             utlpat(pId),
                                             TranslateFailed(false),
					     TSPattern(pId, DMD_SendPipeline, DMD_MatchPipeline)

{
#if !defined(STAND_ALONE)
    m_dumpLoadTimes = (getenv("DMD_PAT_LOAD_TIMES") != NULL);
#endif
}

DMD_Pattern::~DMD_Pattern()
{

#if defined(STAND_ALONE)
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("D96");
    UTLDigitalSliceIter slice_iter = utlpat.GetDigitalSliceIter();

    slice_iter.Begin();
    for (; !slice_iter.End(); ++slice_iter) {
        // int domain_id = (*slice_iter).GetDomainId();
	UTLDigitalSlice slice = *slice_iter;
        UTLPatternType patType(D96_PAT, digital_typeid, 1);
        UTLInstrPatVarSupport utlInstrPat = utlpat.GetTranslatedPatternVar(slice, patType);
        if (!utlInstrPat.Valid()) continue;	// skip slices that aren't D96
        DMD_PatternLVManager::Instance()->DeletePatternLV(utlInstrPat.GetID());
    }
#endif // defined(STAND_ALONE)

}

// virtual
int DMD_Pattern::SetupPatternTranslation()
{
    Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    UTLDigitalSliceIter slice_iter = utlpat.GetDigitalSliceIter();
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("D96");
    UTL_PatternTranslationStatus Tstatus = UTL_PatternTranslationOK; // set default to Translation Not Needed
    TranslateFailed = false;

    slice_iter.Begin();
    int current_domain_id = (*slice_iter).GetDomainId();
    int current_domain_index = 0;
    bool domain_translation_required = false;
#if defined(STAND_ALONE)
    bool pat_trans_required = false;
#endif
    for (; !slice_iter.End(); ++slice_iter) {

	UTLDigitalSlice slice = *slice_iter;

	int domain_id = slice.GetDomainId();
	if (domain_id != current_domain_id)
	    {
		// we just switch domains, update the translation required flag for the  previous domain (domain_index)
		SetTranslationRequiredFlag(current_domain_index, domain_translation_required);
		current_domain_id = domain_id;
		domain_translation_required = false;
		current_domain_index++;
	    }

	//.UDIG fix, need to convert the domainId into a domain index, the namespace should have a idtoindex method
	
	UTLPatternType dmd_pattype(D96_PAT, digital_typeid, 1);
	std::vector<UTLPatternType> pattern_types;
	pattern_types.push_back(dmd_pattype);

	int translation_id  = -1;
	bool initial_translation = false;
	UTL_PatternTranslationStatus slice_translation_status = utlpat.SetupForInstrumentTranslation(slice, pattern_types, false, initial_translation, translation_id);
        if ( slice_translation_status == UTL_PatternTranslationRequired && Tstatus != UTL_PatternTranslationError) {
	    domain_translation_required = true; // at least one slice requires translation
#if defined(STAND_ALONE)
	    pat_trans_required = true;
#endif

	    // at least one slice needs to be translated.
	    Tstatus = UTL_PatternTranslationRequired;
	}
	else if (slice_translation_status == UTL_PatternTranslationError)
	    Tstatus = slice_translation_status;
	
	if (initial_translation && translation_id >= 0) {
	    AddTranslationId(current_domain_index, translation_id); 
	    utlpat.SetPatternSendPipeline(GetSendPipeline());
	    utlpat.SetPatternMatchPipeline(GetMatchPipeline());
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
    if (pat_trans_required == false || Tstatus == UTL_PatternTranslationError) {

	DMD_PatternLVManager* lvManager = DMD_PatternLVManager::Instance();
	delete lvManager;
    }
#endif    

    return 0;
}


//virtual
int DMD_Pattern::InitTranslation(int domain_index, int trans_index)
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

int DMD_Pattern::CreateTranslator(int domain_index, int trans_index)
{
    int status = 0;
    DMD_Translator* translator = (DMD_Translator*)GetTranslatorByIndex(domain_index, trans_index);
    if (translator != NULL) {
        delete translator;
        translator = NULL;
    }

    if (translator == NULL) {   // need to make a new one
	int tid = GetTranslationId(domain_index, trans_index);
        UTLPatternTranslate utlTranslObj(tid);
	int num_destlvs = utlTranslObj.GetNumDestPatternLVs();
	UTLSrcPatVarSupport srcLV = utlTranslObj.GetSourcePatternLV();
	UTLInstrPatVarSupport destlv =  utlTranslObj.GetDestPatternLV(0);

	translator = new DMD_Translator(tid, srcLV, destlv);
	StoreTranslator(domain_index, trans_index, (UTLBaseTranslator*)translator);
    }

    return status;
}


int DMD_Pattern::
TranslateDomain(int domain_index) 
{
    int status = 0;
    int domainid  = utlpat.GetDomainId(domain_index);

    // only the domainid is used to get the source pattern.
    UTLDigitalSlice slice(domainid, 1);
    UTLSrcPatVarSupport srcPatLV = utlpat.GetSourcePatternVar(slice);

    int num_translations = GetNumTranslations(domain_index);
    for  (int trans_index = 0; trans_index < num_translations; trans_index++) {
	bool translation_needed = IsTranslationRequired(domain_index, trans_index);
	if (translation_needed) {
	    UTLBaseTranslator* translator = NULL;
	    
	    status = InitTranslation(domain_index, trans_index);
	    if (status != 0) goto Endtranslation;
	    
	    status = CreateTranslator(domain_index, trans_index);
	    if (status != 0) goto Endtranslation;
	    
	    translator = GetTranslatorByIndex(domain_index, trans_index);
	    if (translator) {
		UTL_PatternTranslationStatus tstatus = (UTL_PatternTranslationStatus)translator->Translate();
		utlpat.SetTranslationStatus(tstatus);
		if (tstatus == UTL_PatternTranslationError) {
		    status = -1;
		    TranslateFailed = true;
                }
	    }
	    
	Endtranslation:
	    TranslationComplete(domain_index, trans_index, TranslateFailed);
	}
    }
	
    return status;
}



int DMD_Pattern:: Translate()
{
    Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
  int status = 0;

  int num_domains = GetNumDomains();
  for (int domain_index =0; domain_index < num_domains; domain_index++) {
      bool domain_needs_translation = IsTranslationRequired(domain_index);
      if (domain_needs_translation) {
	  int domain_status = TranslateDomain(domain_index);
	  if (domain_status != 0)
	      status = domain_status;
      }
  }

  DestroyTranslators();
  utlpat.SetTranslationStatus((status == 0) ? UTL_PatternTranslationOK : UTL_PatternTranslationError);

#if defined(STAND_ALONE)
  DMD_PatternLVManager* lvManager = DMD_PatternLVManager::Instance();
  delete lvManager;

#endif



  vecToOpcode.clear();
  return status;
}

int DMD_Pattern::TranslationComplete(int domain_index, int trans_index, boolean trans_error)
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


//-------------------------------------------------------------------------
// Returns the DMD_PatternLV object that corresponds to the specified slice.
//-------------------------------------------------------------------------
DMD_PatternLV* DMD_Pattern::
GetDMDPatternLV(const UTLDigitalSlice& slice)
{
    DMD_PatternLV* dmd_patlv = NULL;
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("D96");
    UTLPatternType dmd_pattype(D96_PAT, digital_typeid, 1);
    UTLInstrPatVarSupport translv = utlpat.GetTranslatedPatternVar(slice, dmd_pattype);
    if (translv.Valid()) {
	dmd_patlv = DMD_PatternLVManager::Instance()->GetPatternLV(translv.GetID());
    }
       
    return dmd_patlv;
}


//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void DMD_Pattern::
DebugDump(FILE* file, int indent) const
{
#if !defined(STAND_ALONE)

    fprintf (file, "%sDebugDump of DMD_Pattern object \n",  EV_NS(ev_Indent(indent)));
    fprintf (file, "%stiPat_Id = %d \n",  EV_NS(ev_Indent(indent+1)), tiPat_Id);

    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("D96");
    UTLDigitalSliceIter slice_iter = utlpat.GetDigitalSliceIter();

    slice_iter.Begin();
    for (; !slice_iter.End(); ++slice_iter) {
        // int domain_id = (*slice_iter).GetDomainId();
	UTLDigitalSlice slice = *slice_iter;
        UTLPatternType patType(D96_PAT, digital_typeid, 1);
        UTLInstrPatVarSupport utlInstrPat = utlpat.GetTranslatedPatternVar(slice, patType);
        if (!utlInstrPat.Valid()) continue;	// skip slices that aren't D96
        int plvid = utlInstrPat.GetID();
        DMD_PatternLV *patLV = DMD_PatternLVManager::Instance()->GetPatternLV(plvid);
	if (patLV) {
	    fprintf (file, "%sDumping Slice: DomainId = %d, DataRatio = %d \n",  EV_NS(ev_Indent(indent+1)), slice.GetDomainId(), slice.GetDataRatio());
	    patLV->DebugDump(file, indent+2);
	}
    }

#endif
}


bool DMD_Pattern::
VerifyPattern(int hwType) const
{
   bool verifyStatus = true;
#if !defined(STAND_ALONE)

   unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("D96");
   UTLDigitalSliceIter slice_iter = utlpat.GetDigitalSliceIter();

   slice_iter.Begin();
   for (; !slice_iter.End(); ++slice_iter) {
      UTLDigitalSlice slice = *slice_iter;
      UTLPatternType patType(D96_PAT, digital_typeid, slice.GetDataRatio());
      UTLInstrPatVarSupport utlInstrPat = utlpat.GetTranslatedPatternVar(slice, patType);
      if (!utlInstrPat.Valid()) continue;
      int plvid = utlInstrPat.GetID();
      DMD_PatternLV *patLV = DMD_PatternLVManager::Instance()->GetPatternLV(plvid);
      if  (patLV) {
	  bool sliceStatus = patLV->VerifyPattern(slice, hwType);
	  if (sliceStatus == false)
	      verifyStatus = false;
      }
   }
#endif
   return verifyStatus;
}






#if !defined(STAND_ALONE)
bool DMD_Pattern::Load(bool complete_load, int hwType)
{
    if (TranslationFailed()) return false;

    Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    double totalTime(0.0), vecDataTime(0.0), opCodeTime(0.0), scanDataTime(0.0), syncRefTime(0.0);
    LTXC::Cosmos::CpuTickTime startTotalTime;
    try {
    bool status = true;

    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("D96");
    UTLDigitalSliceIter slice_iter = utlpat.GetDigitalSliceIter();

    utl_HWAttr dpin_filter = GetD96DigitalFilter();

    status &= CheckPatternPinCompilation(digital_typeid, dpin_filter);
    if (status == false) return status; 

    slice_iter.Begin(dpin_filter);
    for (; !slice_iter.End(); ++slice_iter) {
        // int domain_id = (*slice_iter).GetDomainId();
	UTLDigitalSlice slice = *slice_iter;
        UTLPatternType patType(D96_PAT, digital_typeid, 1);
        UTLInstrPatVarSupport utlInstrPat = utlpat.GetTranslatedPatternVar(slice, patType);
        if (!utlInstrPat.Valid()) continue;	// skip slices that aren't D96
        int plvid = utlInstrPat.GetID();
        DMD_PatternLV *patLV = DMD_PatternLVManager::Instance()->GetPatternLV(plvid);
	if (patLV == NULL) continue;

        status = patLV->LoadSlice(slice, complete_load, hwType);
	if(m_dumpLoadTimes) {
	    vecDataTime += patLV->GetTimeLoadVecData();
	    opCodeTime += patLV->GetTimeLoadOpCodes();
	    scanDataTime += patLV->GetTimeLoadScanData();
	}
        if (status != true)  {
            char buff[1024];
            sprintf(buff, "Internal error in DMD_Pattern::Load(): Unable to load pattern \"%s\". Problems while loading slice.", (const char *)utlpat.GetName());
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, buff);
            status = false; 
            return status;
        }
	LTXC::Cosmos::CpuTickTime startSyncRefTime;
        status = patLV->LoadSyncRefs();
	LTXC::Cosmos::CpuTickTime stopSyncRefTime;
	syncRefTime = stopSyncRefTime.time(startSyncRefTime);
        if (status != true)  {
            char buff[1024];
            sprintf(buff, "Internal error in DMD_Pattern::Load(): Unable to load sync refs for pattern \"%s\".", (const char *)utlpat.GetName());
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, buff);
            status = false; 
            return status;
        }
    }
    LTXC::Cosmos::CpuTickTime stopTotalTime;
    totalTime = stopTotalTime.time(startTotalTime);

    if(m_dumpLoadTimes) {
	std::cout << std::setw(24) << std::right << utlpat.GetName();
	std::cout.setf(std::ios::fixed, std::ios::floatfield);
	std::cout.precision(5);
	std::cout << ", DMD LoadTime = " << totalTime 
		  << "s ( VecDataTime + OpCodeTime = " << vecDataTime + opCodeTime
		  << "s, ScanDataTime = " << scanDataTime
		  << "s, SyncRefTime = " << syncRefTime;
	std::cout.unsetf(std::ios::floatfield);
	std::cout << "s )" <<std::endl;
    }
    return status;
    }
    catch (CSCFatalException &e) {
        std::string s(e.getMessage().c_str());
        exceptionMessage("DMD_Pattern::Load", s);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, s.c_str());
    }
    catch (CSCErrorException &e) {
        std::string s(e.getMessage().c_str());
        exceptionMessage("DMD_Pattern::Load", s);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, s.c_str());
    }
    catch (CSCException &e) {
        std::string s(e.getMessage().c_str());
        exceptionMessage("DMD_Pattern::Load", s);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, s.c_str());
    }
    catch (std::exception &e) {
        std::string s(e.what());
        exceptionMessage("DMD_Pattern::Load", s);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, s.c_str());
    }
    return false;
}


void DMD_Pattern::
RemapPattern()
{

    vecToOpcode.clear();
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("D96");
    UTLDigitalSliceIter slice_iter = utlpat.GetDigitalSliceIter();
    utl_HWAttr dpin_filter = GetD96DigitalFilter();

    slice_iter.Begin(dpin_filter);
    for (; !slice_iter.End(); ++slice_iter) {
        // int domain_id = (*slice_iter).GetDomainId();
	UTLDigitalSlice slice = *slice_iter;
        UTLPatternType patType(D96_PAT, digital_typeid, 1);
        UTLInstrPatVarSupport utlInstrPat = utlpat.GetTranslatedPatternVar(slice, patType);
        if (!utlInstrPat.Valid()) continue;	// skip slices that aren't D96
        int plvid = utlInstrPat.GetID();
        DMD_PatternLV *patLV = DMD_PatternLVManager::Instance()->GetPatternLV(plvid);
	if (patLV == NULL) continue;
	
	patLV->RemapPattern();
    }
}



void DMD_Pattern::
NotifySyncRefMapping(int syncrefid, const std::vector<UTL_PatternTrigger>& patternTriggers)
{
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("D96");
    UTLDigitalSliceIter slice_iter = utlpat.GetDigitalSliceIter();

    slice_iter.Begin();
    for (; !slice_iter.End(); ++slice_iter) {
        // int domain_id = (*slice_iter).GetDomainId();
	UTLDigitalSlice slice = *slice_iter;
        UTLPatternType patType(D96_PAT, digital_typeid, 1);
        UTLInstrPatVarSupport utlInstrPat = utlpat.GetTranslatedPatternVar(slice, patType);
        if (!utlInstrPat.Valid()) continue;	// skip slices that aren't D96
        int plvid = utlInstrPat.GetID();
        DMD_PatternLV *patLV = DMD_PatternLVManager::Instance()->GetPatternLV(plvid);
	if (patLV == NULL) continue;
	patLV->NotifySyncRefMapping(syncrefid, patternTriggers);
    }
    return;
}

bool  DMD_PatternManager::ModifyLoopCounter(UTL_ModCounterStruct const &inData, int hwType)
{ 
    try { 
    bool retStatus = true;

    CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
    csc::VecMemAddr addr;
    //Get the addresss

    DMD_Pattern* dmd_pattern = GetPattern(inData.PatternId);
    if (dmd_pattern == NULL)  {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Internal error in DMD_PatternManager::ModifyLoopCounter(): invalid patternid");
      return false;
    }

    UTLPatternSupport pat(inData.PatternId);
    UTLPatLabelSupport patlabel(inData.LabelId);
    
    UTLDigitalSliceIter dsIter = pat.GetDigitalSliceIter();
    dsIter.Begin(GetD96DigitalFilter());
    if (dsIter.End()) return true;
	
    // chect the values to see if they are valid
    const unsigned MAX_DMD_LOOP_COUNT = 0x7fffffff;
    const unsigned MIN_DMD_LOOP_COUNT = 1;
    std::vector<unsigned int> siteValues;
    bool values_valid = pat.GetAndCheckCountValues(inData.Value, MIN_DMD_LOOP_COUNT, MAX_DMD_LOOP_COUNT, 
						   "\'DIGITAL.ModifyLoopCounter\' on D96 digital", siteValues);
    if (values_valid == false) 
	return false;


    for (; !dsIter.End(); ++dsIter) { 
        UTLDigitalSlice slice = (*dsIter); 

        D96_Plid dmd_plid(slice, inData.LabelId);

        int generic_label_offset = patlabel.GetStartVector(slice);
        int ts_label_offset = dmd_plid.GetVectorOffset();

        // temp remove when ModifyLoopCounter is in DMD_PatternLV
        DMD_PatternLV* dmd_patlv = dmd_pattern->GetDMDPatternLV(slice);
        if (dmd_patlv == NULL) {
            char errMsg[1000];
            UTL::StringS patname = pat.GetName();
            const char* pattern_name = (const char*) patname;
            sprintf(errMsg, "Internal error in DMD_PatternManager::ModifyLoopCounter(): PatternLV not found for slice domain %d for pattern %s.", slice.GetDomainId(), pattern_name);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg);                               
            return false;
        }
        // temp remove when ModifyLoopCounter is in DMD_PatternLV
        if (ts_label_offset != -1) {
            addr = dmd_patlv->GetPhysicalAddress() + ts_label_offset;
        }
        else {
            char errMsg[1000];
            UTL::StringS patname = pat.GetName();
            const char* pattern_name = (const char*) patname;
            UTL::StringS labelname = patlabel.GetName();
            const char* label_name = (const char*)labelname;
            sprintf(errMsg, "Internal error in DMD_PatternManager::ModifyLoopCounter(): The label (%s.%s) is not a valid label.",pattern_name, (const char*) label_name);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg);                               
            return false;
        }

        // No site specific counts
	SiteIter site = ActiveSites.Begin();
        unsigned Count = inData.Value[*site];
    
        bool valid_loc = pat.ValidLoopCountLocation(slice, generic_label_offset);
        if (valid_loc == false ) {
            char errMsg[1000];
            UTL::StringS patname = pat.GetName();
            const char* pattern_name = (const char*) patname;
            UTL::StringS labelname = patlabel.GetName();
            const char* label_name = (const char*)labelname;

            sprintf(errMsg, "D96: ModifyLoopCounter(): The Micro instruction at (%s.%s) is not a LOOP instruction.", pattern_name, (const char*) label_name);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg);                               
            return false;
        }

	DMDLoopModData& modValues = dmd_patlv->GetEndLoopData(generic_label_offset);
	csc::VecMemAddr endLoopAddr = dmd_patlv->GetPhysicalAddress() + modValues.endLoopOffset-1;
	if (Count == 1) {
	    if (modValues.endLoopOffset == -1) {
		char errMsg[1000];
		UTL::StringS patname = pat.GetName();
		const char* pattern_name = (const char*) patname;
		UTL::StringS labelname = patlabel.GetName();
		const char* label_name = (const char*)labelname;
		sprintf(errMsg, "D96: ModifyLoopCounter(): The Micro instruction at (%s.%s) is not a LOOP instruction.", pattern_name, (const char*) label_name);
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg);                               
	    }

	    
	    instrMgr->setDPIN96VMCInstruction(addr, CSC::DMD::DPIN96VMCOpCode::Inc, 0);
	    instrMgr->setDPIN96VMCInstruction(endLoopAddr, CSC::DMD::DPIN96VMCOpCode::Inc, 0);
	    modValues.opcodeData.opcode.loop1used = true;
	}
	else {
	    if (modValues.opcodeData.opcode.loop1used == false) {
		// just need to update the start loop count value, the loop has always had a count > 1
		instrMgr->writeLoopCount( addr, Count);

	    }
	    else {
		// need to update the opcode and operators for the begin and end of the loop
		CSC::DMD::DPIN96VMCOpCode endLoopOpcode = (modValues.opcodeData.opcode.opcode == CSCDPIN96PVB::LoopStart1 || modValues.opcodeData.opcode.opcode == CSCDPIN96PVB::FrmLoopHead1) ? CSC::DMD::DPIN96VMCOpCode::LoopEnd1 : CSC::DMD::DPIN96VMCOpCode::LoopEnd2;	
		CSC::DMD::DPIN96VMCOpCode startLoopOpcode;
		switch (modValues.opcodeData.opcode.opcode) {
		    case CSCDPIN96PVB::LoopStart1:
		    startLoopOpcode = CSC::DMD::DPIN96VMCOpCode::LoopStart1;
		    break;
		    case CSCDPIN96PVB::FrmLoopHead1:
		    startLoopOpcode = CSC::DMD::DPIN96VMCOpCode::FrmLoopHead1;
		    break;
		    case CSCDPIN96PVB::LoopStart2:
		    startLoopOpcode = CSC::DMD::DPIN96VMCOpCode::LoopStart2;
		    break;
		    case CSCDPIN96PVB::FrmLoopHead2:
		    startLoopOpcode = CSC::DMD::DPIN96VMCOpCode::FrmLoopHead2;
		    break;
		}
		instrMgr->setDPIN96VMCInstruction(addr, startLoopOpcode, Count-2, CSC::DMD::DPIN96VMCCond::UnCond);
		instrMgr->setDPIN96VMCInstruction(endLoopAddr, endLoopOpcode , 0, (CSC::DMD::DPIN96VMCCond)modValues.opcodeData.opcode.cond);
	    }
	}

	const char* siteValuesStr = NULL;
	if (siteValues.size() > 1) 
	    siteValuesStr = (const char*)(inData.Value.GetText());
	pat.ChangeSegLookupLoopValue(slice, generic_label_offset, siteValuesStr, siteValues);
    }
    return retStatus;

    }
    catch (CSCFatalException &e) {
        std::string s(e.getMessage().c_str());
        exceptionMessage("DMD_PatternManager::ModifyLoopCounter", s);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, s.c_str());
    }
    catch (CSCErrorException &e) {
        std::string s(e.getMessage().c_str());
        exceptionMessage("DMD_PatternManager::ModifyLoopCounter", s);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, s.c_str());
    }
    catch (CSCException &e) {
        std::string s(e.getMessage().c_str());
        exceptionMessage("DMD_PatternManager::ModifyLoopCounter", s);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, s.c_str());
    }
    return false;
}

bool  DMD_PatternManager::ModifyRepeatCounter(UTL_ModCounterStruct const &inData, int hwType)
{
    try {
    bool retStatus = true;

    csc::VecMemAddr addr, addrOffset=0;

    DMD_Pattern* dmd_pattern = GetPattern(inData.PatternId);
    if (dmd_pattern == NULL)  {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Internal error in DMD_PatternManager::ModifyRepeatCounter(): invalid patternid");
      return false;
    }

    UTLPatternSupport pat(inData.PatternId);
    UTLPatLabelSupport patlabel(inData.LabelId);
    UTLDigitalSliceIter dsIter = pat.GetDigitalSliceIter();
    dsIter.Begin(GetD96DigitalFilter());
    if (dsIter.End()) return true;
	
    // chect the values to see if they are valid
    const unsigned MAX_DMD_RPT_COUNT = 0x7fffffff;
    const unsigned MIN_DMD_RPT_COUNT = 1;
    std::vector<unsigned int> siteValues;
    bool values_valid = pat.GetAndCheckCountValues(inData.Value, MIN_DMD_RPT_COUNT, MAX_DMD_RPT_COUNT, 
						   "\'DIGITAL.ModifyRepeatCounter\' on D96 digital", siteValues);
    if (values_valid == false) 
	return false;



    for (; !dsIter.End(); ++dsIter) { 
        UTLDigitalSlice slice = (*dsIter); 
        D96_Plid dmd_plid(slice, inData.LabelId);

        int generic_label_offset = patlabel.GetStartVector(slice);
        int ts_label_offset = dmd_plid.GetVectorOffset();
        // temp remove when ModifyLoopCounter is in DMD_PatternLV
        DMD_PatternLV* dmd_patlv = dmd_pattern->GetDMDPatternLV(slice);
        if (dmd_patlv == NULL) {
            char errMsg[1000];
            UTL::StringS patname = pat.GetName();
            const char* pattern_name = (const char*) patname;
            sprintf(errMsg, "Internal error in DMD_PatternManager::ModifyRepeatCounter(): PatternLV not found for slice domain %d for pattern %s.", slice.GetDomainId(), pattern_name);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg);                               
            return false;
        }
        // temp remove when ModifyLoopCounter is in DMD_PatternLV
        if (ts_label_offset != -1) {
            addr = dmd_patlv->GetPhysicalAddress() + ts_label_offset;
        }
        else {
            char errMsg[1000];
            UTL::StringS patname = pat.GetName();
            const char* pattern_name = (const char*) patname;
            UTL::StringS labelname = patlabel.GetName();
            const char* label_name = (const char*)labelname;
            sprintf(errMsg, "D96: ModifyRepeatCounter(): The label (%s.%s) is not a valid label.", pattern_name,  label_name);
	UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg);                               
	return false;
      }



    // No site specific counts
#if 0
    if (inData.Value.GetDataConfig() != SV_SCALAR_S) {
        char errMsg[1000];
        sprintf(errMsg, "D96: ModifyRepeatCounter(): The count value has different values per site.");
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg);                               
        return false;
    }
#endif


    SiteIter site = ActiveSites.Begin();
    unsigned Count = inData.Value[*site];
    
    bool valid_loc = pat.ValidRptLocation(slice, generic_label_offset);
    if (valid_loc == false ) {
	char errMsg[1000];
	UTL::StringS patname = pat.GetName();
	const char* pattern_name = (const char*) patname;
	UTL::StringS labelname = patlabel.GetName();
	const char* label_name = (const char*)labelname;
	sprintf(errMsg, "D96: ModifyRepeatCounter(): The Micro instruction at (%s.%s) is not a RPT instruction.", pattern_name, label_name);
	UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg);                               
	return false;
    }
    
    CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
    enum CSC::DMD::DPIN96VMCOpCode opcode;
    std::map<unsigned int, int>& vecToOpcode = dmd_pattern->GetVecToOpcode();
    std::map<unsigned int, int>::iterator vecToOpcodeIter = vecToOpcode.find(addr);
    if (vecToOpcodeIter != vecToOpcode.end()) 
	opcode = (CSC::DMD::DPIN96VMCOpCode)vecToOpcodeIter->second; 
    else {
	csc::UINT32 operand;
	instrMgr->getDPIN96VMCInstruction(addr, opcode, operand);
	vecToOpcode[addr] = opcode;
    }


    if (Count == 1) {
	if (opcode == CSC::DMD::DPIN96VMCOpCode::ScanRepeat)
	    instrMgr->setDPIN96VMCInstruction( addr,  CSC::DMD::DPIN96VMCOpCode::ScanInc, 0);
	else
	    instrMgr->setDPIN96VMCInstruction( addr,  CSC::DMD::DPIN96VMCOpCode::Inc, 0);
    }
    else
	instrMgr->setDPIN96VMCInstruction( addr,  opcode, Count-2);
    
    const char* siteValuesStr = NULL;
    if (siteValues.size() > 1) 
	siteValuesStr = (const char*)(inData.Value.GetText());
    pat.ChangeSegLookupRptCountValue(slice, generic_label_offset, siteValuesStr, siteValues);
    }
    return retStatus;
    }

    catch (CSCFatalException &e) {
        std::string s(e.getMessage().c_str());
        exceptionMessage("DMD_PatternManager::ModifyRepeatCounter", s);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, s.c_str());
    }
    catch (CSCErrorException &e) {
        std::string s(e.getMessage().c_str());
        exceptionMessage("DMD_PatternManager::ModifyRepeatCounter", s);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, s.c_str());
    }
    catch (CSCException &e) {
        std::string s(e.getMessage().c_str());
        exceptionMessage("DMD_PatternManager::ModifyRepeatCounter", s);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, s.c_str());
    }
    return false;
}

#endif

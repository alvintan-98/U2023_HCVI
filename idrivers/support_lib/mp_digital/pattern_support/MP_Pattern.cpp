// ***************************************************************************** 
// MP_Pattern.cpp
// ***************************************************************************** 
#include <Profiler/Region_Timer.hxx>


#include "MP_Pattern.h"

#include "MP_Translator.h"
#include "MP_Plid.h"
#include "config/phx_mp1/MP1Globals.h"

#if !defined(STAND_ALONE)
static utl_HWAttr &GetDigitalFilter()
{
    static utl_HWAttr MPDigitalFilter;
    if (MPDigitalFilter.GetNumHWTypes() == 0) {
        UTL_RESOURCE_MANAGER *PM = UTL_RESOURCE_MANAGER::instance();
        int MP1HwType = PM->GetHardwareType(LTXC::UTL_PHX_HWTYPE_MP1);
        MPDigitalFilter.Add(MP1HwType);
        MPDigitalFilter.DisableInvalidPins();
    }
    return MPDigitalFilter;
}
bool MP_Pattern::m_dumpLoadTimes = false; // static variable
#endif


#define MP_MatchPipeline 130


// ***************************************************************************************
//     MP_PatternManager class
// ***************************************************************************************


MP_PatternManager* MP_PatternManager::m_instance = 0;    // static singleton pointer

MP_PatternManager::MP_PatternManager()
{
}

MP_PatternManager::~MP_PatternManager()
{
    for (std::vector<MP_Pattern*>::iterator iter(m_patArray.begin()); iter != m_patArray.end(); ++iter) {
        if ( *iter ) {
            delete *iter;
        }
    }
    m_patArray.clear();
    m_instance = NULL;
}

void MP_PatternManager::Clear()
{
    delete m_instance;
    m_instance = NULL;
}

MP_PatternManager * MP_PatternManager::Instance()
{
    if ( m_instance == NULL ) 
    {
        m_instance = new MP_PatternManager();
    }
    return m_instance;
}

// get pointer to MP_Pattern instance, or create one if missing
MP_Pattern* MP_PatternManager::GetPattern(int pId)
{
    if ( pId < 0 )
        return NULL;

    // if pId is beyond the array bounds, resize the array
    if ( pId >= m_patArray.size() )
        m_patArray.resize(pId + 1);

    // if needed, create an instance of MP_PatternExec
    if ( m_patArray[pId] == NULL )
       m_patArray[pId] = new MP_Pattern(pId);

    return m_patArray[pId];
}

// sbadalya 157757 05-25-2015
// Delete MP_Pattern by pId
void MP_PatternManager::DeletePattern(unsigned int pId)
{
    if (pId >= 0 && pId < m_patArray.size())
    {
        delete m_patArray[pId];
        m_patArray[pId] = NULL;
    }
}


// ***************************************************************************************
//     MP_Pattern class
// ***************************************************************************************

MP_Pattern::MP_Pattern(unsigned int pId) : tiPat_Id(pId), 
                                           utlpat(pId),
                                           TranslateFailed(false),
                                           TSPattern(pId, 0, MP_MatchPipeline) 
{
#if !defined(STAND_ALONE)
    m_dumpLoadTimes = (getenv("MP_PAT_LOAD_TIMES") != NULL);
#endif
}

MP_Pattern::~MP_Pattern()
{
#if defined(STAND_ALONE)
   unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("MP");
   UTLDigitalSliceIter slice_iter = utlpat.GetDigitalSliceIter();

   slice_iter.Begin();
   for (; !slice_iter.End(); ++slice_iter) {
      UTLDigitalSlice slice = *slice_iter;
      UTLPatternType patType(MP_PAT, digital_typeid, slice.GetDataRatio());
      UTLInstrPatVarSupport utlInstrPat = utlpat.GetTranslatedPatternVar(slice, patType);
      if (!utlInstrPat.Valid()) continue;
      MP_PatternLVManager::Instance()->DeletePatternLV(utlInstrPat.GetID());
   }

#endif // defined(STAND_ALONE)
}

// virtual
int MP_Pattern::SetupPatternTranslation()
{
    UTLDigitalSliceIter slice_iter = utlpat.GetDigitalSliceIter();
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("MP");
    UTL_PatternTranslationStatus Tstatus = UTL_PatternTranslationOK; // set default to Translation 
    TranslateFailed = false;

    slice_iter.Begin();
    int current_domain_id = (*slice_iter).GetDomainId();
    int current_domain_index = 0;
    bool domain_translation_required = false;
    bool pat_translation_required = false;
    for (; !slice_iter.End(); ++slice_iter) 
    {

        UTLDigitalSlice slice = *slice_iter;

        int domain_id = slice.GetDomainId();
        if ( domain_id != current_domain_id ) 
        {
            // we just switch domains, update the translation required flag for the  previous domain (domain_index)
            SetTranslationRequiredFlag(current_domain_index, domain_translation_required);
            current_domain_id = domain_id;
            domain_translation_required = false;
	    current_domain_index++;
        }

         //.UDIG fix, need to convert the domainId into a domain index, the namespace should have a idtoindex method
        
        UTLPatternType MP_pattype(MP_PAT, digital_typeid, slice.GetDataRatio());
        std::vector<UTLPatternType> pattern_types;
        pattern_types.push_back(MP_pattype);

        int translation_id  = -1;
        bool initial_translation = false;
        UTL_PatternTranslationStatus slice_translation_status = utlpat.SetupForInstrumentTranslation(slice, pattern_types, true, initial_translation, translation_id);
        if ( slice_translation_status == UTL_PatternTranslationRequired && Tstatus != UTL_PatternTranslationError) {
            domain_translation_required = true; // at least one slice requires translation
	    pat_translation_required = true;
               
            // at least one slice needs to be translated
            Tstatus = UTL_PatternTranslationRequired;
        }
	else if (slice_translation_status == UTL_PatternTranslationError)
	    Tstatus = slice_translation_status;
        
        if ( initial_translation && translation_id >= 0 ) {
            utlpat.SetPatternSendPipeline(GetSendPipeline());
            utlpat.SetPatternMatchPipeline(GetMatchPipeline());
            AddTranslationId(current_domain_index, translation_id); 
        }

        if ( translation_id >= 0 ) {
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
	MP_PatternLVManager* lvManager = MP_PatternLVManager::Instance();
	delete lvManager;
	
	MP_PatternManager* pmanager = MP_PatternManager::Instance();
	delete pmanager;
    }
      
#endif

    return 0;
}


//virtual
int MP_Pattern::InitTranslation(int domain_index, int trans_index)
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

int MP_Pattern::CreateTranslator(int domain_index, int trans_index)
{
    int status = 0;
    MP_Translator* translator = (MP_Translator*)GetTranslatorByIndex(domain_index, trans_index);
    if (translator != NULL) {
        delete translator;
        translator = NULL;
    }
        
    if ( translator == NULL )    // need to make a new one
    {
        int tid = GetTranslationId(domain_index, trans_index);
        UTLPatternTranslate utlTranslObj(tid);
        int num_destlvs = utlTranslObj.GetNumDestPatternLVs();
        UTLSrcPatVarSupport srcLV = utlTranslObj.GetSourcePatternLV();
        UTLInstrPatVarSupport destlv =  utlTranslObj.GetDestPatternLV(0);

        translator = new MP_Translator(tid, srcLV, destlv);
        StoreTranslator(domain_index, trans_index, (UTLBaseTranslator*)translator);
    }

    return status;
}


int MP_Pattern::
TranslateDomain(int domain_index) 
{
    int status = 0;
    int domainid  = utlpat.GetDomainId(domain_index);

    // only the domainid is used to get the source pattern.
    UTLDigitalSlice slice(domainid, 1);
    UTLSrcPatVarSupport srcPatLV = utlpat.GetSourcePatternVar(slice);

    int num_translations = GetNumTranslations(domain_index);
    for (int trans_index = 0; trans_index < num_translations; trans_index++) {
        bool translation_needed = IsTranslationRequired(domain_index, trans_index);
        if ( translation_needed ) {
            UTLBaseTranslator* translator = NULL;
               
            status = InitTranslation(domain_index, trans_index);
            if ( status != 0 ) goto Endtranslation;
                           
            status = CreateTranslator(domain_index, trans_index);
            if ( status != 0 ) goto Endtranslation;
            
            translator = GetTranslatorByIndex(domain_index, trans_index);
            if ( translator ) {
                status = translator->Translate();
                UTL_PatternTranslationStatus tstatus = (status == 0)? UTL_PatternTranslationOK : UTL_PatternTranslationError;
                utlpat.SetTranslationStatus(tstatus);
		if (tstatus == UTL_PatternTranslationError) {
		    TranslateFailed = true;
                }
            }
            
            Endtranslation:
            TranslationComplete(domain_index, trans_index, TranslateFailed);
        }
    }
        
    return status;
}



int MP_Pattern:: Translate()
{
  int status = 0;

  int num_domains = GetNumDomains();
  for (int domain_index =0; domain_index < num_domains; domain_index++) 
  {
      bool domain_needs_translation = IsTranslationRequired(domain_index);
      if ( domain_needs_translation ) {
          int domain_status = TranslateDomain(domain_index);
          if ( domain_status != 0 )
              status = domain_status;
      }
  }

  DestroyTranslators();


#if defined(STAND_ALONE)
    MP_PatternLVManager* lvManager = MP_PatternLVManager::Instance();
    delete lvManager;

    MP_PatternManager* pmanager = MP_PatternManager::Instance();
    delete pmanager;
      
#endif


  return status;
}

int MP_Pattern::TranslationComplete(int domain_index, int trans_index, boolean trans_error)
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
// Returns the MP_PatternLV object that corresponds to the specified slice.
//-------------------------------------------------------------------------
MP_PatternLV* MP_Pattern::
GetMPPatternLV(const UTLDigitalSlice& slice)
{
    MP_PatternLV* MP_patlv = NULL;
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("MP");
    UTLPatternType MP_pattype(MP_PAT, digital_typeid, slice.GetDataRatio());
    UTLInstrPatVarSupport translv = utlpat.GetTranslatedPatternVar(slice, MP_pattype);
    if ( translv.Valid() ) {
        MP_patlv = MP_PatternLVManager::Instance()->GetPatternLV(translv.GetID());
    }
      
    return MP_patlv;
}

void MP_Pattern::
DebugDump(FILE* file, int indent) const
{
#if !defined(STAND_ALONE)
//BJHRM   fprintf (file, "%sDebugDump of MP_Pattern object \n", EV_NS(ev_Indent(indent)));
//BJHRM   fprintf (file, "%stiPat_id = %d \n", EV_NS(ev_Indent(indent+1)), tiPat_Id);

   unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("MP");
   UTLDigitalSliceIter slice_iter = utlpat.GetDigitalSliceIter();

   slice_iter.Begin();
   for (; !slice_iter.End(); ++slice_iter) {
      UTLDigitalSlice slice = *slice_iter;
      UTLPatternType patType(MP_PAT, digital_typeid, slice.GetDataRatio());
      UTLInstrPatVarSupport utlInstrPat = utlpat.GetTranslatedPatternVar(slice, patType);
      if (!utlInstrPat.Valid()) continue;
      int plvid = utlInstrPat.GetID();
      MP_PatternLV *patLV = MP_PatternLVManager::Instance()->GetPatternLV(plvid);
      if  (patLV) {
//BJHRM         fprintf (file, "%sDumpingSlice: DomainId = %d, DataRatio = %d \n", EV_NS(ev_Indent(indent+1)), slice.GetDomainId(), slice.GetDataRatio());
         patLV->DebugDump(file, indent+2);
      }
   }
#endif
}

bool MP_Pattern::
VerifyPattern(int hwType) const
{
    bool verifyStatus = true;
#if !defined(STAND_ALONE)

   unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("MP");
   UTLDigitalSliceIter slice_iter = utlpat.GetDigitalSliceIter();

   slice_iter.Begin();
   for (; !slice_iter.End(); ++slice_iter) {
      UTLDigitalSlice slice = *slice_iter;
      UTLPatternType patType(MP_PAT, digital_typeid, slice.GetDataRatio());
      UTLInstrPatVarSupport utlInstrPat = utlpat.GetTranslatedPatternVar(slice, patType);
      if (!utlInstrPat.Valid()) continue;
      int plvid = utlInstrPat.GetID();
      MP_PatternLV *patLV = MP_PatternLVManager::Instance()->GetPatternLV(plvid);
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
bool MP_Pattern::Load(bool complete_load, int hwType)
{
    if (TranslationFailed()) return false;
    bool status = true;

    double totalTime(0.0), vecDataTime(0.0), opCodeTime(0.0), scanDataTime(0.0), syncRefTime(0.0);
    LTXC::Cosmos::CpuTickTime startTotalTime;

    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("MP");
    UTLDigitalSliceIter slice_iter = utlpat.GetDigitalSliceIter();
    
    utl_HWAttr &mp_pin_filter = GetDigitalFilter();

    status &= CheckPatternPinCompilation(digital_typeid, mp_pin_filter);
    if (status == false) return status; 

    // enable loading of pattern
    MP_PatternLVManager* lvManager = MP_PatternLVManager::Instance();
    lvManager->EnableSegmentLoading();
    // cout << "Enabling segment loading << std::endl;

    slice_iter.Begin(mp_pin_filter);
    for (; !slice_iter.End(); ++slice_iter) 
    {
       // int domain_id = (*slice_iter).GetDomainId();
       UTLDigitalSlice slice = *slice_iter;
       const UTL::PinML slicePins = utlpat.GetPins(slice);
       utl_IPinML iPins = UTL_GetInternalPinML(slicePins);
       // Disable NULL_PINS and pins not of this MP hwType
       iPins.SetFilter(GetDigitalFilter());
       utl_IPinMLIter pinItr = iPins.Begin(NO_SITES);
       if (pinItr.End()) {
           continue; // with next slice, since current slice does not contain any pins for me
       }

       UTLPatternType patType(MP_PAT, digital_typeid, slice.GetDataRatio());
       UTLInstrPatVarSupport utlInstrPat = utlpat.GetTranslatedPatternVar(slice, patType);
       if ( !utlInstrPat.Valid() ) continue;  // no pins in slice
       int plvid = utlInstrPat.GetID();
       MP_PatternLV *patLV = lvManager->GetPatternLV(plvid);
       if (patLV == NULL) continue;

       status = patLV->LoadSlice(slice, complete_load, hwType);
       if(m_dumpLoadTimes) {
	   vecDataTime += patLV->GetTimeLoadVecData();
	   opCodeTime += patLV->GetTimeLoadOpCodes();
	   scanDataTime += patLV->GetTimeLoadScanData();
       }
       if ( status != true )  
       {
          char buff[1024];
          sprintf(buff, "Unable to load pattern '%s'. Problems while loading slice.", (const char *)utlpat.GetName());
          UTL_ReportError(UTL_ERR_INVALID_CONTEXT, buff);
          status = false; 
          return status;
       }

       LTXC::Cosmos::CpuTickTime startSyncRefTime;
       status = patLV->LoadSyncRefs(slice, hwType );
       LTXC::Cosmos::CpuTickTime stopSyncRefTime;
       syncRefTime = stopSyncRefTime.time(startSyncRefTime);

       
       if ( status != true )  
       {
          char buff[1024];
          sprintf(buff, "Unable to load sync refs.");
          UTL_ReportError(UTL_ERR_INVALID_CONTEXT, buff);
          status = false; 
          return status;
       }
       status = patLV->LoadAlignRefs(slice, complete_load, hwType, utlpat );
       if ( status != true )  
       {
          char buff[1024];
          sprintf(buff, "Unable to load align refs.");
          UTL_ReportError(UTL_ERR_INVALID_CONTEXT, buff);
          status = false; 
          return status;
       }
    }
    LTXC::Cosmos::CpuTickTime stopTotalTime;
    totalTime = stopTotalTime.time(startTotalTime);

    if(m_dumpLoadTimes) {
	UTLDigitalSlice slice(0,1); // assuming this pattern only has one slice on GX
        UTLSrcPatVarSupport srcpat = utlpat.GetSourcePatternVar(slice);

	std::cout << std::setw(24) << std::right << utlpat.GetName() << " ( " << LoadedSites.GetNumSites() << " Sites )";
	std::cout.setf(std::ios::fixed, std::ios::floatfield);
	std::cout.precision(5);
	std::cout << ", MP LoadTime = " << totalTime 
		  << "s ( VecDataTime = " << vecDataTime
		  << "s, NumVecs = " << srcpat.GetPatternSize() 
		  << ", OpCodeTime = " << opCodeTime
		  << "s, ScanDataTime = " << scanDataTime 
		  << "s, NumScanVecs*ChainLength = " << srcpat.GetPatternSize(UTL_ScanBlk)
		  << ", SyncRefTime = " << syncRefTime;
	std::cout.unsetf(std::ios::floatfield);
	std::cout << "s )" << std::endl;
    }
    return status;
}


void MP_Pattern::
RemapPattern()
{
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("MP");
    UTLDigitalSliceIter slice_iter = utlpat.GetDigitalSliceIter();
    utl_HWAttr &mp_pin_filter = GetDigitalFilter();

    slice_iter.Begin(mp_pin_filter);
    for ( ; !slice_iter.End(); ++slice_iter ) {
	UTLDigitalSlice slice = *slice_iter;
	UTLPatternType patType(MP_PAT, digital_typeid, slice.GetDataRatio());
	UTLInstrPatVarSupport utlInstrPat = utlpat.GetTranslatedPatternVar(slice, patType);
	if (!utlInstrPat.Valid())
	    continue;   // no bits in slice
	int plvid = utlInstrPat.GetID();
	MP_PatternLV *patLV = MP_PatternLVManager::Instance()->GetPatternLV(plvid);
	if (patLV == NULL) continue;
	
	patLV->RemapPattern();
    }
}


void MP_Pattern::
NotifySyncRefMapping(int syncrefid, const std::vector<UTL_PatternTrigger>& patternTriggers)
{
    bool status = true;

    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("MP");
    UTLDigitalSliceIter slice_iter = utlpat.GetDigitalSliceIter();

    slice_iter.Begin();
    for ( ; !slice_iter.End(); ++slice_iter ) 
    {
       // int domain_id = (*slice_iter).GetDomainId();
       UTLDigitalSlice slice = *slice_iter;
       UTLPatternType patType(MP_PAT, digital_typeid, slice.GetDataRatio());
       UTLInstrPatVarSupport utlInstrPat = utlpat.GetTranslatedPatternVar(slice, patType);
       if (! utlInstrPat.Valid())
           continue;
       int plvid = utlInstrPat.GetID();
       MP_PatternLV *patLV = MP_PatternLVManager::Instance()->GetPatternLV(plvid);
       if ( patLV == NULL ) continue;
       patLV->NotifySyncRefMapping(syncrefid, patternTriggers);
    }
    return;
}

const unsigned int MAX_MP_20_BIT_COUNT = 0x000fffff + 2;

bool  MP_PatternManager::ModifyLoopCounter(UTL_ModCounterStruct const &inData, int hwType)
{ 
    bool retStatus = true;

    UTLPatternSupport pat(inData.PatternId);
    UTLPatLabelSupport patlabel(inData.LabelId);
    UTLDigitalSliceIter dsIter = pat.GetDigitalSliceIter();

    // check to see if the pattern contains any MP pins.
    utl_HWAttr &pin_filter = GetDigitalFilter();
    dsIter.Begin(pin_filter);
    if (dsIter.End()) return true;


    MP_Pattern* MP_pattern = GetPattern(inData.PatternId);
    if ( MP_pattern == NULL )  
    {
       UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "In call to \"ModifyLoopCounter\"  internal error, patternid invalid");
       return false;
    }

 
    // chect the values to see if they are valid
    const unsigned int MAX_MP_LOOP_COUNT = 0x7fffffff;
    const unsigned int MIN_MP_LOOP_COUNT = 2;
    std::vector<unsigned int> siteValues;
    bool values_valid = pat.GetAndCheckCountValues(inData.Value, MIN_MP_LOOP_COUNT, MAX_MP_LOOP_COUNT, 
						  "\'DIGITAL.ModifyLoopCounter\' on MP digital", siteValues);
    if (values_valid == false) 
	return false;



    for ( ; !dsIter.End(); ++dsIter) { 
        UTLDigitalSlice slice = (*dsIter); 
   
        MP_Plid MP_plid(inData.LabelId, slice);

        unsigned int generic_label_offset = patlabel.GetStartVector(slice);
        unsigned int ts_label_offset = MP_plid.GetVectorOffset();

        MP_PatternLV* MP_patlv = MP_pattern->GetMPPatternLV(slice);
        if ( MP_patlv == NULL ) continue;
	if ( ts_label_offset == -1 )  continue;  // label is not is this PatternLV

        // No site specific counts
        SiteIter site = ActiveSites.Begin();
        unsigned Count = inData.Value[*site];
    
        Count -= 2;
        // we need to split count between the start and the end
        unsigned int lowerCntBits = Count & 0x000fffff;
        unsigned int upperCntBits = ( Count >> 20 ) & 0x0fff;

        bool valid_loc = pat.ValidLoopCountLocation(slice, generic_label_offset);
        if ( valid_loc == false ) {
            char errMsg[1000];
            UTL::StringS patname = pat.GetName();
            const char* pattern_name = (const char*) patname;
            UTL::StringS labelname = patlabel.GetName();
            const char* label_name = (const char*)labelname;

            sprintf(errMsg, "In call to \"ModifyLoopCounter\" the Micro instruction at (%s.%s) is not a LOOP instruction.", pattern_name, (const char*) label_name);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg);                               
            return false;
        }

        MP_patlv->UpdateLoopCount( ts_label_offset, lowerCntBits, upperCntBits, hwType );

	const char* siteValuesStr = NULL;
	if (siteValues.size() > 1) 
	    siteValuesStr = (const char*)(inData.Value.GetText());

	pat.ChangeSegLookupLoopValue(slice, generic_label_offset, siteValuesStr, siteValues);
    }
    return retStatus;
}


bool  MP_PatternManager::ModifyRepeatCounter(UTL_ModCounterStruct const &inData, int hwType)
{
    bool retStatus = true;

    unsigned int addr, addrOffset=0;
    UTLPatternSupport pat(inData.PatternId);
    UTLPatLabelSupport patlabel(inData.LabelId);
    UTLDigitalSliceIter dsIter = pat.GetDigitalSliceIter();

    // check to see if the pattern contains any MP pins.
    utl_HWAttr &pin_filter = GetDigitalFilter();
    dsIter.Begin(pin_filter);
    if (dsIter.End()) return true;


    MP_Pattern* MP_pattern = GetPattern(inData.PatternId);
    if ( MP_pattern == NULL )
    {
       UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "In call to \"ModifyRepeatCounter\"  internal error, patternid invalid");
       return false;
    }
    
    const unsigned MAX_MP_RPT_COUNT = 0x7fffffff;
    const unsigned MIN_MP_RPT_COUNT = 2;
    
    // chect the values to see if they are valid
    std::vector<unsigned int> siteValues;
    bool values_valid = pat.GetAndCheckCountValues(inData.Value, MIN_MP_RPT_COUNT, MAX_MP_RPT_COUNT, 
						   "\'DIGITAL.ModifyRepeatCounter\' on MP digital", siteValues);
    if (values_valid == false) 
	return false;
    

    for ( ; !dsIter.End(); ++dsIter) { 
        UTLDigitalSlice slice = (*dsIter); 

        MP_Plid MP_plid(inData.LabelId, slice);

        int generic_label_offset = patlabel.GetStartVector(slice);
        int ts_label_offset = MP_plid.GetVectorOffset();
        MP_PatternLV* MP_patlv = MP_pattern->GetMPPatternLV(slice);
        if ( MP_patlv == NULL ) continue;
	if ( ts_label_offset == -1 )  continue;  // label is not is this PatternLV

	addr = MP_patlv->GetParallelPhysicalAddress() + ts_label_offset;

        // No site specific counts
#if 0
        if ( inData.Value.GetDataConfig() != SV_SCALAR_S )
        {
            char errMsg[1000];
            sprintf(errMsg, "In call to \"ModifyRepeatCounter\" the count value has different values per site.");
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg);                               
            return false;
        }
#endif

        SiteIter site = ActiveSites.Begin();
        unsigned Count = inData.Value[*site];


        bool valid_loc = pat.ValidRptLocation(slice, generic_label_offset);
        if ( valid_loc == false ) {
            char errMsg[1000];
            UTL::StringS patname = pat.GetName();
            const char* pattern_name = (const char*) patname;
            UTL::StringS labelname = patlabel.GetName();
            const char* label_name = (const char*)labelname;
            sprintf(errMsg, "In call to \"ModifyRepeatCounter\" the Micro instruction at (%s.%s) is not a RPT instruction.", pattern_name, label_name);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg);                               
            return false;
        }

        bool requiresRPTI = false;
        if ( Count > MAX_MP_20_BIT_COUNT ) 
            requiresRPTI = true;

        UTLPatternNamespaceSupport nameSpace = pat.GetPatternNameSpace();
        int namespaceId = nameSpace.GetID();

        MP_patlv->UpdateRepeatCount(slice, ts_label_offset, requiresRPTI, Count, hwType, namespaceId );

	const char* siteValuesStr = NULL;
	if (siteValues.size() > 1) 
	    siteValuesStr = (const char*)(inData.Value.GetText());
	pat.ChangeSegLookupRptCountValue(slice, generic_label_offset, siteValuesStr, siteValues);

    }

    return retStatus;
}

#endif











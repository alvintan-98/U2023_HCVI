
//***************************************************************************
//   Copyright (C) Trillium A Division of LTX 1990. All rights reserved.
//
//   Module:
//      TIPattern.cxx
//
//   Created:
//      3/10/93
//
//   Purpose:
//      Definition of the 4gl PatternObject. 
//
//   History:
//      3/10/93     GLT   Created
//
// *****************************************Z**********************************/

#include <boost/integer/common_factor.hpp>
#include <algorithm>
#include <string>
#include <TIPattern.hxx>
#include <PatternGroup.hxx>
#include <unistd.h>
#include <sys/stat.h>
#include <filestuff.h>
#include <signal.h>
#include <ctype.h>
#include <Cpgid.hxx>
#include <tr_error_handler.h>

#include <UTL_ModelInterface.h>
#include <sstream>
#include "UnisonInclude.h"
#include "vector"
#include "UTLErrorHandlerSA.hxx"
#include "UnisonErrors.h"


#define do_SEMAPHORE_CHECKS
#if defined (do_SEMAPHORE_CHECKS) && !defined(STAND_ALONE)
#define CHECK_SEM tr_check_shm_sem_c CheckSem (__FILE__, __LINE__)
#else
#define CHECK_SEM
#endif



#if !defined(STAND_ALONE)
#include <PatternMap.hxx>
#include <GhostExec.hxx>
#include <PatSetup.hxx>
#endif

using namespace std;

#if !defined(STAND_ALONE)

//****************************************************************************/
//*    EVO_TIPattern    : constructor to name the object in the symbol table.    */
//****************************************************************************/

EVO_TIPattern::
EVO_TIPattern (const char* name):

  EV_PWTBase(name, EV_TI_PATTERN),
  load_variations(BASE_SYMBOL_SHMINFO,4, 4),
  ErrorPtr(),
  translation_objs(BASE_SYMBOL_SHMINFO, 4, 1),
  LabelTable(this),
  SharingFlexFile(false),
  FlexFilePtr(NULL),
  epf_path(),
  file_name(),
  FileArch(EVf_Native),
  TIPatternID(EV_CURTP -> AllocateTIPatternID(this)),
  DomainIndexToDomainId(BASE_SYMBOL_SHMINFO, -1, 1, 0),
  SegmentIdToSegIndex(BASE_SYMBOL_SHMINFO, -1, 1, 0),
  DomainNames(BASE_SHARED_SHMINFO, 1, 0),
  DomainRatios(BASE_SYMBOL_SHMINFO, -1, 1, 0),
  DomainGroupNames(BASE_SHARED_SHMINFO, 1, 0),
  DomainGroupPeriodRatios(BASE_SYMBOL_SHMINFO, -1, 1, 0),
  DomainGroupDomainIndexes(BASE_SHMINFO, -1),
  SystemSendPipeline(0),
  SystemMatchPipeline(0),
  TranslationCount(0),
  UnitTestRevCheckValue(-1),
  evo_path(),
  evo_compress(FALSE),
  cpgid(-1),
  SegmentSetId (EV_INVALID_SEGMENTSET_ID),
  orig_epf_path(),
  SaveSegmentId(-1),
  UserIDNumber(-1),
  FromPat(),
  ToPat(),
  Pmid(-1),
  timestamp(0),
  LoadRequired(true),
  TransactionCount(0),
  PatternPinsPgid(-1),
  WftidReqs(BASE_TYPED_SHMINFO, 1,0)

{
    Flags.Init();
    CHECK_SEM;
    
    TR_DEBUG1(TI_PATTERN,BIT_0,0,"ENTER EVO_TIPattern (), constructing object '%s'", name);
    SetCacheSaveFlag(TRUE);                         // enable saving to cache file

    PatternEvoXref::Incrementer = 1;	// Reset before starting to write the Pattern
    //TR_DEBUG0(TI_PATTERN,BIT_0,0,"EXIT EVO_TIPattern ()");
}
#else
//****************************************************************************/
//*    EVO_TIPattern    : constructor to name the object in the symbol table.    */
//****************************************************************************/

EVO_TIPattern::
EVO_TIPattern (const char* name):

  EV_PWTBase(name, EV_TI_PATTERN),
  load_variations(BASE_SYMBOL_SHMINFO),
  ErrorPtr(),
  translation_objs(BASE_SYMBOL_SHMINFO, 4, 1),
  LabelTable(this),
  SharingFlexFile(false),
  FlexFilePtr(NULL),
  epf_path(),
  file_name(),
  FileArch(EVf_Native),
  TIPatternID(SAC_TestProg::AllocateTIPatternID(this)),
  DomainIndexToDomainId(BASE_SYMBOL_SHMINFO, -1, 1, 0),
  SegmentIdToSegIndex(BASE_SYMBOL_SHMINFO, -1, 1, 0),
  TranslationStatus(UTL_PatternTranslationOK),
  DomainNames(BASE_SHARED_SHMINFO, 1, 0),
  DomainRatios(BASE_SYMBOL_SHMINFO, -1, 1, 0),
  DomainGroupNames(BASE_SHARED_SHMINFO, 1, 0),
  DomainGroupPeriodRatios(BASE_SYMBOL_SHMINFO, -1, 1, 0),
  DomainGroupDomainIndexes(BASE_SHMINFO, -1),
  SystemSendPipeline(0),
  SystemMatchPipeline(0),
  TranslationCount(0),
  UnitTestRevCheckValue(-1)
{
    Flags.Init();
    PatternEvoXref::Incrementer = 1;	// Reset before starting to write the Pattern
}


#endif // !defined(STAND_ALONE)


#if !defined(STAND_ALONE)
//****************************************************************************/
//*    EVO_TIPattern    : default constructor (create an annonymous object        */
//****************************************************************************/

EVO_TIPattern::
EVO_TIPattern (): 
  EV_PWTBase(EV_TI_PATTERN),
  load_variations(BASE_SYMBOL_SHMINFO, 4, 1),
  ErrorPtr(),
  translation_objs(BASE_SYMBOL_SHMINFO, 4, 1),
  LabelTable(this),
  SharingFlexFile(false),
  FlexFilePtr(NULL),
  epf_path(),
  file_name(),
  FileArch(EVf_Native),
  TIPatternID(EV_CURTP -> AllocateTIPatternID(this)),
  DomainIndexToDomainId(BASE_SYMBOL_SHMINFO, -1, 1, 0),
  SegmentIdToSegIndex(BASE_SYMBOL_SHMINFO, -1, 1, 0), 
  DomainNames(BASE_SHARED_SHMINFO, 1, 0),
  DomainRatios(BASE_SYMBOL_SHMINFO, -1, 1, 0),
  DomainGroupNames(BASE_SHARED_SHMINFO, 1, 0),
  DomainGroupPeriodRatios(BASE_SYMBOL_SHMINFO, -1, 1, 0),
  DomainGroupDomainIndexes(BASE_SHMINFO, -1),
  SystemSendPipeline(0),
  SystemMatchPipeline(0),
  TranslationCount(0),
  evo_path(),
  evo_compress(FALSE),
  cpgid(-1),
  SegmentSetId (EV_INVALID_SEGMENTSET_ID),
  orig_epf_path(),
  SaveSegmentId(-1),
  UserIDNumber(-1),
  FromPat(),
  ToPat(),
  Pmid(-1),
  timestamp(0),
  LoadRequired(true),
  TransactionCount(0),
  UnitTestRevCheckValue(-1),
  PatternPinsPgid(-1),
  WftidReqs(BASE_TYPED_SHMINFO, 1,0)

{
    Flags.Init();
    CHECK_SEM;
    PatternEvoXref::Incrementer = 1;	// Reset before starting to write the Pattern
}
#endif // defined (STAND_ALONE)


//****************************************************************************/
//*     ~EVO_TIPattern        : destructor for the pattern object                   */ 
//****************************************************************************/

EVO_TIPattern::
~EVO_TIPattern()

{
    CHECK_SEM;


    // destruct the translation objects;
    int num_domains = translation_objs.LargestDefined() +1;
    for (int domain_index = 0; domain_index < num_domains; domain_index++) {
	TranslationObj2dArray* translation_objptr = translation_objs[domain_index].dref();
	if (translation_objptr != NULL) {
	    TranslationObj2dArray& translation_obj = *translation_objptr;
	    int num_data_ratios = translation_obj.LargestDefined() +1;
	    for (int data_ratio = 0; data_ratio < num_data_ratios; data_ratio++) {
		int num_instances = translation_obj[data_ratio].LargestDefined() +1;
		for (int instance_index = 0; instance_index < num_instances; instance_index++)   {
		    TranslationObj* trans_obj = translation_obj[data_ratio][instance_index].dref();
		    if (trans_obj  != NULL)
			delete trans_obj;
		}
	    }

	    delete translation_objptr;
	}
    }



    // delete all the load variation objects associated with this pattern

    num_domains = load_variations.GetSize();
    for (int domain_index = 0; domain_index < num_domains; domain_index++) {
	LVEntryRecArray* load_variation_array_ptr = load_variations[domain_index].dref();
	if (load_variation_array_ptr != NULL) {
	    LVEntryRecArray& load_variation = *load_variation_array_ptr;
	    int num_data_ratios = load_variation.LargestDefined() +1;
	    for (int data_ratio =0; data_ratio < num_data_ratios; data_ratio++)	{
		int num_instances = load_variation[data_ratio].LargestDefined() +1;
		int instance_offset = 0;
		for (int instance = 0; instance < num_instances; instance++)   {

		    // the destructor of the PatternLV removes the lv from the load_variation
		    // array, so we will always get instance 0
		    LVEntryRec* lv_rec = load_variation[data_ratio][instance_offset].dref();
		    if (lv_rec != NULL) {
			PatternLV* load_var = lv_rec->GetLVPtr().dref();
			if (load_var != NULL) {
			
			// The destructor of the PatternLV object destructs the lv_entry rec
#if !defined(STAND_ALONE)    
			load_var->Destruct();
#else
			delete load_var;
#endif
			}
			else {
			    delete lv_rec;
			    instance_offset++;
			}
		    }
		    else
			instance_offset++;
		}
	    }
	    load_variation.Zap();
	    delete load_variation_array_ptr;
	}
    }
    load_variations.Zap();

#if !defined(STAND_ALONE)

    // remove this TIPattern object from the ancestor list of the AliasMaps
    EV_Cpgid pcpgid =  GetCpgid();
    EVP_PatternGroup* pg_ptr = pcpgid.GetPatternGroup();
    if (pg_ptr) {
	int num_alias_maps = pg_ptr->GetNumUniqueAliasMaps();
	for (int aindex = 0; aindex < num_alias_maps; aindex++) {
	    UNO_AliasMap* aliasmap = (UNO_AliasMap*)pg_ptr->GetUniqueAliasMap(aindex);
	    if (aliasmap) 
		aliasmap->DelAncestor(this);
	}
    }



    RemovePatternFromPatternMap();
    RemoveLabelExprData();

    EV_CURTP -> DeallocateTIPatternID(TIPatternID);
#endif




#if !defined(STAND_ALONE)

    if (evo_path.dref() != NULL)
	evo_path.free();
#endif
    
    if (epf_path.dref() != NULL)
	epf_path.free();
    
    if (file_name.dref() != NULL)
	file_name.free();


    PatternErrorObject *error_ptr = ErrorPtr.dref();
    
    if (error_ptr != NULL)
        delete error_ptr;

    ErrorPtr.Zap();

    if (FlexFileShared())
      {
	EVf_FlexFile *fileptr = EVO_TIPattern::GetSharedFlexFile();
	if (fileptr != NULL)
	  {
	    fileptr->CloseFile();                           // close the file for now, reopen to page
	    delete fileptr;                                 // in block data to the work space.
	  }
	DisableFlexFileSharing ();
      }

// sbadalya 157757 05-25-2015
#if defined (PHASE_EXEC_LIB)
    UTL_PatternTask(UTL_DestructPattern, TIPatternID);
#elif (PHASE_EV_LIB)
    EV_Command(EXEC_DESTRUCT_PATTERN, BaseSharedObjectPtr::SHMNULL(), (int16)TIPatternID);
#endif
}


//-------------------------------------------------------------------------------------------------
// Returns the Largest DataRatio used for the specified domain.
//-------------------------------------------------------------------------------------------------
int EVO_TIPattern::
GetLargestDataRatio (int domain_index)
{
    int max_data_ratio = 0;
    TranslationObj2dArray* translation_objptr = translation_objs[domain_index].dref();
    if (translation_objptr != NULL) {
	TranslationObj2dArray& translation_obj = *translation_objptr;
	max_data_ratio = translation_obj.LargestDefined();
    }
    
    return max_data_ratio;
}


#if defined(STAND_ALONE)

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void  EVO_TIPattern::
AddDomain(const char* domain_name, int domain_ratio, int domainid)
{
    int domain_index = DomainIndexToDomainId.LargestDefined()+1;
    DomainIndexToDomainId[domain_index] = domainid;
    UpdateSegmentIdToIndex(domain_index, domainid);
    if (domain_name != NULL) {
	DomainNames.Submit(domain_index, domain_name);
	DomainRatios[domain_index] = domain_ratio;
    }
}

#endif


//-------------------------------------------------------------------------------------------------------
// Set comment for the domain_index pattern domain.
//-------------------------------------------------------------------------------------------------------
void EVO_TIPattern::
SetDomainComment(int domain_index, const char* comment)
{
    PatternLV* patlv = GetGenericPatternLVI(domain_index);
    if (patlv != NULL)
	patlv->SetFileDirtyBits (LV_PatternCommentDirty);
    PutComment((char*)comment);
}

//-------------------------------------------------------------------------------------------------------
// Get comment for the domain_index pattern domain.
//-------------------------------------------------------------------------------------------------------
const char* EVO_TIPattern::
GetDomainComment(int domain_index) const
{
    // domain index is not currently used, when comments are added to the domains src patternlv this
    // will be updated.
    return ((BaseSymbol*)this)->GetComment();
}


//-------------------------------------------------------------------------------------------------
// Adds a DomainGroup defintion to the TIattern object. The informatin to define a DomainGroup
// includes the DomainGroupName, PeriodRatio and all the Domains contained in it. The domains are
// represented by the DomainIndex for that Domain within the TIPattern object.
//-------------------------------------------------------------------------------------------------
void EVO_TIPattern::
AddDomainGroup(const char* domain_group_name, int period_ratio, const std::vector<int>& domain_indexes)
{
    int domain_group_index = DomainGroupPeriodRatios.LargestDefined()+1;
    DomainGroupNames.Submit(domain_group_index, domain_group_name);
    DomainGroupPeriodRatios[domain_group_index] = period_ratio;
    IntArray& domains = DomainGroupDomainIndexes[domain_group_index];
    int num_domains = domain_indexes.size();
    const int* domain_index_list = domain_indexes.data();
    domains.PreSize(num_domains-1);
    int* sdomain_indexes = domains.GetArray();
    memcpy(sdomain_indexes, domain_index_list, num_domains*sizeof(int));
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
int EVO_TIPattern::
GetPeriodRatio(int domain_group_index) const
{
    return DomainGroupPeriodRatios[domain_group_index]; 
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
int EVO_TIPattern::
GetDomainRatio(int domain_index) const
{ 
    return (domain_index >= 0) ? DomainRatios[domain_index] :  -1;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
const char* EVO_TIPattern::
GetDomainName(int domain_index) const
{ 
    return (domain_index >= 0) ? DomainNames[domain_index] : NULL;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
int EVO_TIPattern::
GetNumDomainGroups() const
{ 
    return DomainGroupPeriodRatios.LargestDefined() +1;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
const char* EVO_TIPattern::
GetDomainGroupName(int domain_group_index) const
{ 
    return (domain_group_index >= 0) ? DomainGroupNames[domain_group_index] : NULL;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
int EVO_TIPattern::
GetNumDomainGroupDomains(int domain_group_index) const 
{ 
  // SPR 155394
  if (DomainGroupDomainIndexes.GetSize() == 0 )
  {
     return 0;
  }
    return (domain_group_index >= 0) ? DomainGroupDomainIndexes[domain_group_index].LargestDefined() +1 : 0;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
int EVO_TIPattern::
GetDomainGroupPeriodRatio(int domain_group_index) const 
{ 
    return (domain_group_index >= 0) ? DomainGroupPeriodRatios[domain_group_index] : 1;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
const char* EVO_TIPattern::
GetDomainGroupDomainName(int domain_group_index, int sub_index) const
{
  // SPR 155394  
  if (DomainGroupDomainIndexes.GetSize() == 0 )
  {
    return NULL;
  } 
    int domain_index = DomainGroupDomainIndexes[domain_group_index][sub_index];
    const char* domain_name = NULL;
    if (domain_index >=0)
	domain_name = DomainNames[domain_index]; 
    return domain_name;
}

int EVO_TIPattern::
GetDomainGroupDomainIndex(int domain_group_index, int sub_index) const
{
  // SPR 155394
  if (DomainGroupDomainIndexes.GetSize() == 0 )
  {
    return -1;
  }
    int domain_index = DomainGroupDomainIndexes[domain_group_index][sub_index];
    return domain_index;
}


//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
int EVO_TIPattern::
GetDomainGroupDomainRatio(int domain_group_index, int sub_index) const
{
  // SPR 155394
  if (DomainGroupDomainIndexes.GetSize() == 0 )
  {
    return -1;
  }
    int domain_index = DomainGroupDomainIndexes[domain_group_index][sub_index];
    int domain_ratio = -1;
    if (domain_index >= 0)
	domain_ratio = DomainRatios[domain_index]; 
    return domain_ratio;
}

//-------------------------------------------------------------------------------------------------
// Returns the index of the DomainGroup with contains the specified DomainId.
//-------------------------------------------------------------------------------------------------
int EVO_TIPattern::
GetDomainGroupIndex(int domainId) const
{
    int dgindex = 0;
    int num_domain_groups = GetNumDomainGroups();
    bool found = false;
    int domain_group_index = 0;
    for (domain_group_index =0; domain_group_index < num_domain_groups && found == false; domain_group_index++) {
	int num_domains = GetNumDomainGroupDomains(domain_group_index);
	for (int dindex = 0; dindex < num_domains && found == false; dindex++) {
	    int domain_index =  GetDomainGroupDomainIndex(domain_group_index, dindex);
	    int domain_id = GetDomainId(domain_index);
	    if (domain_id == domainId) {
		found = true;
		dgindex = domain_group_index;
	    }
	}
    }
    return dgindex;
}


//-------------------------------------------------------------------------------------------------
// Returns the index of the DomainGroup with contains the specified DomainId.
//-------------------------------------------------------------------------------------------------
int EVO_TIPattern::
GetDomainGroupIndex(const char* domainGroupName) const
{
    if (domainGroupName == NULL || domainGroupName[0] == '\0') return -1;
    int domain_group_index = -1;
    int num_domain_groups = GetNumDomainGroups();
    for (domain_group_index = 0; domain_group_index < num_domain_groups; domain_group_index++) {
	const char* domain_group_name = GetDomainGroupName(domain_group_index);
	if (domain_group_name != NULL && strcmp(domain_group_name, domainGroupName) == 0)
	    break;
    }
    return domain_group_index;
}


#if !defined(STAND_ALONE)

//-------------------------------------------------------------------------------------------------
//  Adds a Domain Entry for the specified domain_name in the pattern. This will map the
//  DomainId (determined from the TestProg) and the domian_index.  The return value is 
//  the domain_index for this domain.   This must be called before calling AddLoadVaration
//  for the new domain.
//-------------------------------------------------------------------------------------------------
int EVO_TIPattern::
AddDomain(const char* domain_name, int domain_ratio, bool& new_domain)
{
    new_domain = false;
    int domain_index = GetNumDomains();
    int domainid = EV_CURTP->Stage2()->GetDomainId(domain_name, (int)cpgid);
    if (domainid == -1) {
	// domain does not exist yet add a new domain
	domainid = EV_CURTP->Stage2()->AddDomain(domain_name, cpgid);
	new_domain = true;
    }
    DomainIndexToDomainId[domain_index] = domainid;
    UpdateSegmentIdToIndex(domain_index, domainid);

    if (GetDomainName(domain_index) == NULL) {
	// add the domain to the list of domains for this pattern
	//	const char* domain_name = EV_CURTP->Stage2()->GetSegmentName(domainid);
    	DomainNames.Submit(domain_index, domain_name);
	DomainRatios[domain_index] = domain_ratio;
    }


    return domain_index;
}


//-------------------------------------------------------------------------------------------------
// Create the GenericPatternLV for the specified DomainName. This is used by the CreatePattern
// Method of the PatternSetup tool only. Do not use this directly it is called by the 
// CreateSingleDomainPattern and CreateMultiDomainPattern methods.
//-------------------------------------------------------------------------------------------------
bool EVO_TIPattern::
CreateDomainGenericPatternLV (UTLPatternContent contentType,
			      EVO_TIPattern* pattern, 
			      const char* DomainName, 
			      int domain_index,
			      bool new_domain,
			      const UPatDataDef& patDefData,
			      bool createVectors,
			      bool createWS)
{
    EV_HeaderId headerid;
    int status = 0;

    PatternErrorObject* error_ptr = (PatternErrorObject*)pattern->GetErrorObject();
    const char* patternName = pattern->GetName();

    
    EV_PatternType pattern_type(contentType, EVP_DigitalId(0), EVP_ExecuteSource) ;
    EV_Cpgid cpgid =  pattern->GetCpgid();
    EVP_PatternGroup* pg_ptr = cpgid.GetPatternGroup();


    PatternLV* generic_patlv = pattern->AddLoadVariationI(EVf_Create, domain_index, pattern_type, cpgid, 0);
    if (generic_patlv == NULL) {
	pattern->Destruct();
	return false;
    }

    generic_patlv->SetFileDirtyBits(LV_PinListDirty);
    generic_patlv->SetOverlayMode(TRUE);     // cause temp flex file to be created in /tmp


    int domainid = pattern->GetDomainId(domain_index);
    generic_patlv->SetSegmentId(domainid);
    
    generic_patlv->SetGenericPatternFlag(TRUE);
    generic_patlv->SetGwidFlag(true); 

    EVP_PinSupportData* pinSupDataPtr = generic_patlv->AllocatePinSupportData();

    if (pinSupDataPtr != NULL) {

        // define the PinList, this will defines the info need to create the SignalHeader object.
        if (patDefData.patternPins.c_str() != NULL) {

	    // check to make sure the pins defined are the same set of pins that are defined
	    // in the PatternGroup.
 
            pinSupDataPtr->SetDefaultPinList(patDefData.patternPins.c_str());


	    // define the SubSet headers if there are any
	    std::vector<USubSetPinsDef>::const_iterator subsetDefIter;
	    int subset_index = 0;
	    for (subsetDefIter = patDefData.subsetDefs.begin(); subsetDefIter != patDefData.subsetDefs.end(); subsetDefIter++) {
		const USubSetPinsDef& subsetDef = *subsetDefIter;
		const char* header_name = subsetDef.HeaderName.c_str();
		pinSupDataPtr->SetSubsetPinName(subset_index, header_name);

		const char* subset_pins = subsetDef.HeaderPins.c_str();
		pinSupDataPtr->SetSubsetPinPins(subset_index, subset_pins);
		subset_index++;
	    }
	    

	    // define the BusDefs if there are any
	    std::vector<UBusDef>::const_iterator  busDefIter;
	    int bus_index = 0;
	    for (busDefIter = patDefData.busDefs.begin(); busDefIter != patDefData.busDefs.end(); busDefIter++) {
		const UBusDef& busDef = *busDefIter;
		const char* bus_name = busDef.HeaderName.c_str();
		pinSupDataPtr->SetBusName(bus_index, bus_name);
		
		const char* bus_pins = busDef.BusPins.c_str();
		pinSupDataPtr->SetBusPins(bus_index, bus_pins);
		pinSupDataPtr->SetBusRadix(bus_index, busDef.BusRadix);
		bus_index++;
	    }
		
	    if (generic_patlv->IsScanPattern() && contentType == UTL_SCAN_PAT) {
		
		// copy the scan defintion data into the new pattern
		EVP_ScanSupportData* scan_support_data = generic_patlv->AllocateScanSupportData();
		if (scan_support_data == NULL) {  
		    pattern->Destruct();
		    return false;
		}


		// define the ScanDefs if there are any
		std::vector<UScanDef>::const_iterator scanDefIter;
		int scan_index = 0;
		for (scanDefIter = patDefData.scanDefs.begin(); scanDefIter != patDefData.scanDefs.end(); scanDefIter++) {
		    const UScanDef& scanDef = *scanDefIter;
		    const char* header_name = scanDef.HeaderName.c_str();
		    scan_support_data->SetScanSubsetRecordName(scan_index, header_name);
		    std::vector<UScanHeaderRec>::const_iterator scanRecIter;
		    int scan_rec_index = 0;
		    for (scanRecIter = scanDef.ScanRecs.begin(); scanRecIter != scanDef.ScanRecs.end(); scanRecIter++) {
			const UScanHeaderRec& scanRec = *scanRecIter;
			const char* scan_pins = scanRec.ScanPins.c_str();
			scan_support_data->SetScanSubsetPinRecordPins(scan_index, scan_rec_index, scan_pins);
			scan_support_data->SetScanSubsetPinRecordLength(scan_index, scan_rec_index, scanRec.ScanChainLen);
			scan_support_data->SetScanSubsetPinRecordFillMode(scan_index, scan_rec_index, (SignalHeaderScanFillMode)scanRec.FillMode);
			const char* fill_alias = scanRec.FillAlias.c_str();
			scan_support_data->SetScanSubsetPinRecordFillAlias(scan_index, scan_rec_index, fill_alias);
			scan_rec_index++;
		    }
		    scan_index++;
		}
	    }
	}
        else {
            // pattern pins are not defined
            EV_String error_msgd;
            error_msgd.sprintf("Error, the Pattern Pins are not defined, aboring pattern creation");
            error_ptr->SetErrorData(error_msgd);
            error_ptr->SetErrorType(EVP_AliasMapError);
	    error_ptr->DisplayErrorMsg(0);
	    pattern->Destruct();
	    return false;
        }
    }

    // Setup the default alias_map

    const char* default_alias_map_name = patDefData.defaultAliasMap.c_str();
    UNO_AliasMap * defaultAliasMap = NULL;

    if (default_alias_map_name != NULL) 
	// check to see if the default AliasMap is valid
	defaultAliasMap = (UNO_AliasMap *) TR_FindSymbol (patDefData.defaultAliasMap.c_str(), EV_ALIAS_MAP);

    if (defaultAliasMap == NULL) {

	PatternLV* dpatlv = (PatternLV*)pg_ptr->GetDependent(0);
	if (dpatlv == NULL) {

	    // error cannot create the pattern the default AliasMap does not exist.
	    EV_String error_msgd;
	    error_msgd.sprintf("Error, the Default AliasMap  %s does not exist, aboring pattern creation", patDefData.defaultAliasMap.c_str());
	    error_ptr->SetErrorData(error_msgd);
	    error_ptr->SetErrorType(EVP_AliasMapError);
	    error_ptr->DisplayErrorMsg(0);
	    pattern->Destruct();
	    return false;
	}
	else  {
	    // get the alias map information from the first PatternLV in the pattern group
	    EVP_PinAliasMapSupportData* alias_map_support = dpatlv->AllocatePinAliasMapSupportData();
	    if (alias_map_support == NULL) { 
		pattern->Destruct();
		return false;
	    }
	    const char* default_alias_map_name = alias_map_support->GetDefaultAliasMapName();
	    generic_patlv->SetDefaultAliasMapName(default_alias_map_name);
    
	    // copy PerPinAliasMap attributes
	    int num_alias_map_recs =  alias_map_support->GetNumPinAliasMapRecords();
	    for (int alias_map_index = 0; alias_map_index < num_alias_map_recs; alias_map_index++) {
		const char* per_pin_pins  =  alias_map_support->GetPinAliasMapPins(alias_map_index);
		const char* per_pin_alais_map = alias_map_support->GetPinAliasMapName(alias_map_index);
		generic_patlv->SetPinAliasMapPins(alias_map_index, per_pin_pins);
		generic_patlv->SetPinAliasMapName(alias_map_index, per_pin_alais_map);	
	    }
	}
    } else {
	
	// tell the pattern the AliasMap information
	
	generic_patlv->SetDefaultAliasMapName(default_alias_map_name);
	std::vector<UPatAliasMapDefData>::const_iterator perPinAliasMapIter;
	int aliasMapIndex = 0;
	
	for (perPinAliasMapIter = patDefData.aliasMaps.begin(); perPinAliasMapIter != patDefData.aliasMaps.end(); perPinAliasMapIter++) {
	    const UPatAliasMapDefData& aliasMapInfo = *perPinAliasMapIter;
	    if (aliasMapInfo.Pins.c_str() != NULL) {
		generic_patlv->SetPinAliasMapPins(aliasMapIndex, aliasMapInfo.Pins.c_str());
		generic_patlv->SetPinAliasMapName(aliasMapIndex, aliasMapInfo.AlaisMapName.c_str());
		aliasMapIndex++;
	    }
	}
    }

    bool alias_maps_valid = false;

    EVP_PinAliasMapSupportData* pinAliasMapDataSupportPtr = generic_patlv->AllocatePinAliasMapSupportData();
    if (pinAliasMapDataSupportPtr != NULL) {
        alias_maps_valid = pinAliasMapDataSupportPtr->ResyncPerPinAliasMaps();
    }

    if (alias_maps_valid == false) {
        // pattern could not be create invalid alias maps;
        EV_String error_msgd;
        error_msgd.sprintf("Error, the Alias Maps for Pattern %s are not compatible with the namespace, aborting pattern creation", patternName);
        error_ptr->SetErrorData(error_msgd);
        error_ptr->SetErrorType(EVP_AliasMapError);
	error_ptr->DisplayErrorMsg(0);
	pattern->Destruct();
	return false;
    }

    if (pinSupDataPtr != NULL) {
	
	// Create/Recreate the DefaultSignalHeader for this pattern .
	bool pinsDefined = pinSupDataPtr->ResyncPinListData(domain_index);

	if (pinsDefined == false) {
	    // error creating pinList object
	    EV_String error_msgd;
	    error_msgd.sprintf("Error, the cannot create PinList, aborting pattern creation");
	    error_ptr->SetErrorData(error_msgd);
	    error_ptr->SetErrorType(EVP_AliasMapError);
	    error_ptr->DisplayErrorMsg(0);
	    pattern->Destruct();
	    return false;
	}
	
	headerid = pinSupDataPtr->GetDefaultPinListSignalHeaderId();
	EVO_SignalHeader* defaultsh = headerid.GetHeader();
	if (defaultsh == NULL) {
	    pattern->Destruct();
	    return false;
	}

	EV_Pgid shPins = defaultsh->GetSignalPins();
	EV_Pgid pgPins = pg_ptr->GetUserPins();
	if (shPins != pgPins) {
	    bool pin_error = false;
	    if (pg_ptr->GetNumDomains() == 1 && pgPins.NumPins() > 0)
		pin_error = true;
	    if (pgPins.NumPins() > 0 && pg_ptr->GetNumDomains() >1) {
		// check pins for multi-time-domain patterns.
		 EV_SegmentObj* Segment = EV_CURTP->Stage2()->GetSegmentObj(domainid);
		 if (Segment == NULL) 
		     pin_error = true;
		 else {
		   EV_Pgid segPins =  Segment->GetUserPins();
		   if (shPins != segPins && segPins.NumPins() > 0) 
		       pin_error = true;
		 }
	    }

	    if (pin_error) {
		EV_String error_msgd;
		error_msgd.sprintf("Error, the PinList does not contain the same pins as the namespace, aborting pattern creation");
		error_ptr->SetErrorData(error_msgd);
		error_ptr->SetErrorType(EVP_AliasMapError);
		error_ptr->DisplayErrorMsg(0);
		pattern->Destruct();
		return false;
	    }
	}

	// Define the PatterLV Pins using the SignalHeader

	status = generic_patlv->DefinePins(domain_index, &headerid, 1);

	if (status != 0) {
	    pattern->Destruct();
	    return false;
	}

	// The the pattern object the PinUsage information
	
	bool pinUsageDefined = false;
	std::vector<UPatPinUsageDefData>::const_iterator  pinUsageIter;
	int pin_usage_index = 0;

	for (pinUsageIter = patDefData.pinUsage.begin(); pinUsageIter != patDefData.pinUsage.end(); pinUsageIter++) {
	    const UPatPinUsageDefData& pinUsageInfo = *pinUsageIter;
	    if (pinUsageInfo.Pins.c_str() != NULL && pinUsageInfo.DigitalTypeName.c_str() != NULL) {
		pinSupDataPtr->SetPinUsagePins(pin_usage_index, pinUsageInfo.Pins.c_str());
		pinSupDataPtr->SetPinUsageDigitalType(pin_usage_index, pinUsageInfo.DigitalTypeName.c_str());
		pin_usage_index++;
		pinUsageDefined = true;
	    }
	}

	if (pinUsageDefined == false) {

	    PatternLV* dpatlv = (PatternLV*)pg_ptr->GetDependent(0);
	    if (dpatlv == NULL) {

		// error pattern require pin usage
		EV_String error_msgd;
		error_msgd.sprintf("Error, the PinUsage is not defined, aborting pattern creation");
		error_ptr->SetErrorData(error_msgd);
		error_ptr->SetErrorType(EVP_AliasMapError);
		error_ptr->DisplayErrorMsg(0);
		defaultAliasMap->DelAncestor(pattern);
		pattern->Destruct();
		return false;
	    }
	    else {
		// get the pin usage from the first pattern in the pattern group object
		EVP_PinSupportData* DependentpinSupDataPtr = dpatlv->AllocatePinSupportData();
		if (pinSupDataPtr == NULL) { 
		    pattern->Destruct();
		    return false;
		}
		int num_pin_usages = DependentpinSupDataPtr->GetNumPinUsages();
		for (int pin_usage_index = 0; pin_usage_index < num_pin_usages; pin_usage_index++) {
		    const char* PinUsageDataPins = DependentpinSupDataPtr->GetPinUsagePins(pin_usage_index);
		    const char* PinUsageDataDigitalTypeName = DependentpinSupDataPtr->GetPinUsageDigitalType(pin_usage_index);
		    pinSupDataPtr->SetPinUsagePins(pin_usage_index, PinUsageDataPins);
		    pinSupDataPtr->SetPinUsageDigitalType(pin_usage_index, PinUsageDataDigitalTypeName);
		}
	    }
	}

	bool per_pin_data_ok = pinSupDataPtr->ResyncPerPinData();
	if (per_pin_data_ok == false) {
	    pattern->Destruct();
	    return false;
	}
	
	int CPGPatternId = cpgid.AddDependent(generic_patlv);                             // add this load variation to the groups dependents
	if (CPGPatternId < 0) {
	    EV_String error_msgd;
	    error_msgd.sprintf("Error, the Alias Maps for Pattern %s are not compatible with the namespace, aborting pattern creation", patternName);
	    error_ptr->SetErrorData(error_msgd);
	    error_ptr->SetErrorType(EVP_AliasMapError);
	    error_ptr->DisplayErrorMsg(0);
	    pattern->Destruct();
	    return false;
	}

	generic_patlv->SetCPGPatternId(CPGPatternId);
	if (new_domain) {

	    //UDIG HELP  MTD, this will probably need to be udpate when MultiTimeDomain is 
	    // implemented.

	    // update the domain pins, get the pgid for the pins from the patternlv.
	    EV_Pgid domain_pins = generic_patlv->GetLVPins();
	    int domainid = pattern->GetDomainId(domain_index);
	    generic_patlv->SetSegmentId(domainid);
	    EV_SegmentObj* segobj = EV_CURTP->Stage2()->GetSegmentObj(domainid);
	    if (segobj != NULL)
		segobj->SetUserPins(domain_pins);
	}
    }

    generic_patlv->SetPSelIdFlag(patDefData.enablePatSelIds);
    generic_patlv->SetDirFlag(patDefData.enableDirIds);

    // PatternLV object has been createed now Open the Session and add some vectors.
    if (createWS) {
	status = generic_patlv->OpenSession(EV_WS_RANDOM);
	if (status == 0) {
	    
	    const char* wftref = patDefData.defaultWaveformRef.c_str();
	    if (wftref != NULL && wftref[0] != '\0')
		generic_patlv->SetDefaultWaveformRef (wftref);
	    if (createVectors) {
		
		if (wftref != NULL)	{
		    status = generic_patlv->CreateVector(10, headerid, wftref);
		    if (status == 0) {
			// change the vector data to be the default aliases supplied.
			for (int vector_offset =0; vector_offset < 10 && status == 0; vector_offset++) {
			    status = generic_patlv->ChangeWaveformRef(vector_offset, patDefData.defaultAliases.c_str(),wftref, 0);
			}
		    }
		}
	    }
	}
    }

    if (status != 0) {
	pattern->Destruct();
    }

    return (status == 0);

}


//-------------------------------------------------------------------------------------------------
// Create a SingleDomainPattern. This method is used to create a pattern with a single domain from
// the tool. It contains all the information needed to create a pattern that has 10 vector with the
// default alias values, and the default WaveformRef for one Domain. It create the TIPattern object
// and the Generic PatternLV for it.
//-------------------------------------------------------------------------------------------------
bool EVO_TIPattern::
CreateSingleDomainPattern(UTLPatternContent contentType,
			 const std::string& patternName,
			 const std::string& sourcePath,
			 const std::string& binaryPath,
			 const std::string& patNameSpace,
			  const UPatDataDef& patDefData,
			  bool createVectors,
			  bool createWS)
    
{
    // check for invalid pattern type
    if (contentType != UTL_LOGIC_PAT && contentType != UTL_KAP_PAT && contentType != UTL_SCAN_PAT && contentType != UTL_USEQ_PAT)
	return false;

    // check for invalid name
    if(EV_CheckNameSyntax(patternName.c_str()) == FALSE)
       return false;

    // Create the TIPattern object
    EVO_TIPattern* pattern = new( BASE_SHMINFO )EVO_TIPattern(patternName.c_str());
    if (pattern == NULL) {
	return false;
    }

    pattern->SetNewPatternFlag(true);
    pattern->EnableErrorLog();
    PatternErrorObject* error_ptr = (PatternErrorObject*)pattern->GetErrorObject();
    if (error_ptr == NULL) return false;
    
    std::string patternNameSpace = patNameSpace + "__pg";
    pattern->SetFileNames(patternName.c_str(), sourcePath.c_str() ,binaryPath.c_str(), patternNameSpace.c_str());
 
    // Add the Domain defintion for this pattern
    bool new_domain = false;
    int domain_index = pattern->AddDomain(EV_DEFAULT_SEGMENT, 1, new_domain);   // domain name for the default domain  used for single domain programs.

    // Create the Generic PatternLV object for this Domain
    return CreateDomainGenericPatternLV(contentType, pattern, EV_DEFAULT_SEGMENT, domain_index, new_domain, patDefData, createVectors, createWS);

}
      


  //-------------------------------------------------------------------------------------------------
  // Create a MultiTimeDomainPattern. This method is used to create a pattern with a Multiple Time Domains from
  // the tool. It contains all the information needed to create a pattern for each domain that have 10 vectors
  //  with the default alias values, and the default WaveformRefs. This creates the TIPattern object,
  // and Generic PatternLV objects for each domain.
  //-------------------------------------------------------------------------------------------------
bool EVO_TIPattern::
CreateMultiDomainPattern(const std::string& patternName,
			 const std::string& sourcePath,
			 const std::string& binaryPath,
			 const std::string& patNameSpace,
			 const std::vector<UPatDomainGroupDefData>& domainGroups,
			 const std::vector<UPatDataDef>& domainPatDefData,
			 bool createVectors,
			 bool createWS)

{
    // check for invalid name
    if(EV_CheckNameSyntax(patternName.c_str()) == FALSE)
       return false;

    // Create the TIPattern object
    EVO_TIPattern* pattern = new( BASE_SHMINFO )EVO_TIPattern(patternName.c_str());
    if (pattern == NULL) {
	return false;
    }
    pattern->SetNewPatternFlag(true);
    pattern->EnableErrorLog();
    
    std::string patternNameSpace = patNameSpace + "__pg";
    pattern->SetFileNames(patternName.c_str(), sourcePath.c_str() ,binaryPath.c_str(), patternNameSpace.c_str());

    // create lookup from domain name to domain index.
    std::vector<UPatDataDef>::const_iterator domain_itr;
    std::map<std::string, int> DomainNameToIndex;
    std::vector<bool> newDomainCreated;
    int domain_index = 0;
    for (domain_itr = domainPatDefData.begin(); domain_itr != domainPatDefData.end(); domain_itr++) {
	const UPatDataDef& domainData = *domain_itr;
	DomainNameToIndex[domainData.domainDef.DomainName] = domain_index;

	bool new_domain = false;
	int dindex = pattern->AddDomain(domainData.domainDef.DomainName.c_str(), domainData.domainDef.DomainRatio, new_domain);   // domain name for the default domain  used for single domain programs.
	newDomainCreated.push_back(new_domain);
	domain_index++;
    }

    // copy the DomainGroup infomration into the new pattern
    std::vector<UPatDomainGroupDefData>::const_iterator domain_group_itr;
    for (domain_group_itr = domainGroups.begin(); domain_group_itr != domainGroups.end(); domain_group_itr++) {
	const UPatDomainGroupDefData& domainGroup = *domain_group_itr;
	std::string domainGroupName = domainGroup.DomainGroupName;
	int periodRatio = domainGroup.PeriodRatio;
	std::vector<int> domainIndexes;
	std::vector <UPatDomainDef>::const_iterator domain_iter;
	for (domain_iter = domainGroup.DomainData.begin(); domain_iter != domainGroup.DomainData.end(); domain_iter++) {
	    const UPatDomainDef&  domain_data  = *domain_iter;
	    int domain_index = DomainNameToIndex[domain_data.DomainName];
	    domainIndexes.push_back(domain_index);
	}
	pattern->AddDomainGroup(domainGroupName.c_str(), periodRatio, domainIndexes);
    }


    bool status = true;
    domain_index = 0;
    for (domain_itr = domainPatDefData.begin(); domain_itr != domainPatDefData.end(); domain_itr++) {
	const UPatDataDef& domainData = *domain_itr;
	const char* DomainName = domainData.domainDef.DomainName.c_str();
	UTLPatternContent contentType = domainData.domainDef.ContentType;
	
	bool new_domain = newDomainCreated[domain_index];
	status = CreateDomainGenericPatternLV(contentType, pattern, DomainName, domain_index, new_domain, domainData, createVectors, createWS);
	if (status == false) break;
	domain_index++;
    }
	
    return status;
}



bool CreatePatternDomainDef(PatternLV* ref_patlv, UPatDataDef& patDataDef, UTLPatternContent pat_content)
{

    EVP_PinSupportData* pin_support = ref_patlv->AllocatePinSupportData();
    if (pin_support == NULL) return false;
    
    patDataDef.enablePatSelIds = ref_patlv->GetPSelIdFlag();
    patDataDef.enableDirIds  = ref_patlv->IsDirEnabled();

    EVP_PinAliasMapSupportData* alias_map_support = ref_patlv->AllocatePinAliasMapSupportData();
    if (alias_map_support == NULL) return false;
    
    patDataDef.patternPins =  pin_support->GetDefaultPinList();
    patDataDef.defaultAliasMap = alias_map_support->GetDefaultAliasMapName();
    
    // copy PinUsage Atrributes
    int num_pin_usages = pin_support->GetNumPinUsages();
    for (int pin_usage_index = 0; pin_usage_index < num_pin_usages; pin_usage_index++) {
	UPatPinUsageDefData PinUsageData;
	PinUsageData.Pins = pin_support->GetPinUsagePins(pin_usage_index);
	PinUsageData.DigitalTypeName = pin_support->GetPinUsageDigitalType(pin_usage_index);
	patDataDef.pinUsage.push_back(PinUsageData);
    }
    
    // copy PerPinAliasMap attributes
    int num_alias_map_recs =  alias_map_support->GetNumPinAliasMapRecords();
    for (int alias_map_index = 0; alias_map_index < num_alias_map_recs; alias_map_index++) {
	UPatAliasMapDefData AliasMapData;
	AliasMapData.Pins =  alias_map_support->GetPinAliasMapPins(alias_map_index);
	AliasMapData.AlaisMapName = alias_map_support->GetPinAliasMapName(alias_map_index);
	patDataDef.aliasMaps.push_back(AliasMapData);
    }
    
    const char* def_wftref = ref_patlv->GetDefaultWaveformRef();
    if (def_wftref != NULL)
	patDataDef.defaultWaveformRef = def_wftref;

    EVP_PinSupportData* ref_PinSupportData = ref_patlv->AllocatePinSupportData();;
    if (ref_PinSupportData == NULL) return false;
    
    
    // copy the subset definitions
    int num_subset_pins = ref_PinSupportData->GetNumSubsetPins();
    for (int index = 0; index < num_subset_pins; index++) {
	USubSetPinsDef subsetDef;

	const char* subset_pin_name = ref_PinSupportData->GetSubsetPinName(index);
	subsetDef.HeaderName = subset_pin_name;

	const char* subset_pin_pins = ref_PinSupportData->GetSubsetPinPins(index);
	subsetDef.HeaderPins = subset_pin_pins;

	patDataDef.subsetDefs.push_back(subsetDef);
	
    }

    // copy the bus definitions
    int num_bus_usages = ref_PinSupportData->GetNumBuses();
    for (int index = 0; index < num_bus_usages; index++) {
	UBusDef busDef;

	const char* bus_name = ref_PinSupportData->GetBusName(index);
	busDef.HeaderName = bus_name;
	const char* bus_pins = ref_PinSupportData->GetBusPins(index);
	busDef.BusPins = bus_pins;
	int bus_radix = ref_PinSupportData->GetBusRadix(index);
	busDef.BusRadix = bus_radix;
	patDataDef.busDefs.push_back(busDef);
    }
    
    // copy the scan defintion data 
    if (ref_patlv->IsScanPattern() && pat_content == UTL_SCAN_PAT) {

	// copy the scan defintion data into the new pattern
	EVP_ScanSupportData* ref_scan_support_data = ref_patlv->AllocateScanSupportData();
	if (ref_scan_support_data == NULL) return false;

	int num_scan_subset_recs = ref_scan_support_data->GetNumScanSubsetRecords();
	for (int rec_index = 0; rec_index < num_scan_subset_recs; ++rec_index) {
	    UScanDef scanDef;

	    // copy the ScanSubsetPins name
	    const char* scan_subset_pin_name = ref_scan_support_data->GetScanSubsetRecordName(rec_index);
	    scanDef.HeaderName = scan_subset_pin_name;
	    int num_scan_subset_pin_records = ref_scan_support_data->GetNumScanSubsetPinRecords(rec_index);
	    for (int sub_rec_index = 0; sub_rec_index < num_scan_subset_pin_records; ++sub_rec_index) {
		UScanHeaderRec scanRec;
		// get the pins for this record
		const char* scan_subset_pin_pins = ref_scan_support_data->GetScanSubsetPinRecordPins(rec_index, sub_rec_index);
 		scanRec.ScanPins = scan_subset_pin_pins;

		// get the chain length for this record
		scanRec.ScanChainLen = ref_scan_support_data->GetScanSubsetPinRecordLength(rec_index, sub_rec_index);
		// get the FillMode for this record.
		scanRec.FillMode = ref_scan_support_data->GetScanSubsetPinRecordFillMode(rec_index, sub_rec_index);
		const char* scan_subset_pin_fill_alias = ref_scan_support_data->GetScanSubsetPinRecordFillAlias(rec_index, sub_rec_index);
		if (scan_subset_pin_fill_alias != NULL)
		    scanRec.FillAlias = scan_subset_pin_fill_alias;
		scanDef.ScanRecs.push_back(scanRec);
	    }
	    patDataDef.scanDefs.push_back(scanDef);
	}
    }

    
    const char* waveform_ref = NULL;
    EV_HeaderId headerid = ref_patlv->GetHeaderId(0);
    if (headerid.Valid() == FALSE) return false;
    
    EVO_SignalHeader*sh = headerid.GetHeader();
    if (sh == NULL) return false;
    int vector_str_size = sh->GetMaxVectorSize();
    
    patDataDef.defaultAliases.resize(vector_str_size+2);
    char* vector_str = (char*)&patDataDef.defaultAliases[0];
    int stat =  ref_patlv->GetVectorData(0, vector_str, vector_str_size, &waveform_ref, headerid, NULL, true, false);
    if (stat != 0) return false;
    if (def_wftref == NULL)
	patDataDef.defaultWaveformRef = waveform_ref;


    return true;
    
}
//-------------------------------------------------------------------------------------------------
// Copy pattern attributes for the ref patternLV into the new patternlv object. This method is 
// used when creating a new pattern object based on the Attributes of an existing pattern.
//-------------------------------------------------------------------------------------------------
bool CopyPatternLVAttributes(PatternLV* ref_patlv, PatternLV* new_patlv)
{
    // copy syncref infro
    int status = 0;

    if ((new_patlv->GetPatternType().GetPatternContent() == UTL_LOGIC_PAT && ref_patlv->GetPatternType().GetPatternContent() == UTL_LOGIC_PAT) ||
	(new_patlv->GetPatternType().GetPatternContent() == UTL_USEQ_PAT && ref_patlv->GetPatternType().GetPatternContent() == UTL_USEQ_PAT)) {
	int num_sync_refs = ref_patlv->GetNumTriggerRefs();
	for (int sync_ref_index = 0; sync_ref_index < num_sync_refs; sync_ref_index++) {
	    const char* syncref_name = ref_patlv->GetTriggerRefName(sync_ref_index);
	    if (syncref_name != NULL)
		new_patlv->AddTriggerRef(syncref_name);
	}
	
	// copy pin reference info
	int num_pin_refs = ref_patlv->GetNumPinReferences();
	for (int pin_ref_index = 0; pin_ref_index < num_pin_refs; pin_ref_index++) {
	    UTL_ReferenceType reftype = ref_patlv->GetPinReferenceType(pin_ref_index);
	    const char* refname = ref_patlv->GetPinReferenceName(pin_ref_index);
	    int refpgidv = ref_patlv->GetPinReferencePgid(pin_ref_index);
	    EV_Pgid refpgid(refpgidv);
	    const char* pgid_pinlist = ref_patlv->GetPinReferencePins(pin_ref_index);
	    int stat = new_patlv->AddPinReference(reftype, refname, refpgid, pgid_pinlist);
	}
    }

    // copy the default vector
    const char* default_vec =  ref_patlv->GetDefaultVectorString();
    new_patlv->SetDefaultVectorString(default_vec);

    // copy the default waveform reference
    const char* default_wft = ref_patlv->GetDefaultWaveformRef();
    new_patlv->SetDefaultWaveformRef(default_wft);
    
    if (ref_patlv->IsScanPattern() && new_patlv->IsScanPattern()) {
	// get the scan attirbutes, BackGroundVector, ScanDefintions, etc. and copy them to the new pattern.

	// get the default background vector
	const char* defbgid = NULL;
	const char* bgvec = ref_patlv->GetBackgroundVectorString(defbgid);
	if (bgvec != NULL) {
	    status = new_patlv->SetBackgroundString (bgvec, NULL);
	}
	if (status != 0) return false;
	
	int num_bgids = ref_patlv->GetNumBackgroundIds();
	for (int bgid_index = 0; bgid_index < num_bgids; bgid_index++) {
	    const char* bgid =  ref_patlv->GetBackgroundId(bgid_index);
	    const char* bgvec = ref_patlv->GetBackgroundVectorString(bgid);
	    if (bgvec != NULL)
		status = new_patlv->SetBackgroundString (bgvec, bgid);
	}
	if (status != 0) return false;
    }

    return true;
}


  //-------------------------------------------------------------------------------------------------
  // Create an empty New SingleDomainPattern. This method is used to create a pattern with a single domain from
  // the tool. 
  //-------------------------------------------------------------------------------------------------
bool EVO_TIPattern::
CreateNewPattern(const std::string patternType,
		 const std::string& patternName,
		 const std::string& sourcePath,
		 const std::string& binaryPath,
		 const std::string& patNameSpace,
		 const std::string& pinList,
		 const std::string& defaultAliasMap,
		 const std::string& digitalType)
{


    UTLPatternContent pat_content = UTL_LOGIC_PAT;
    if (patternType.empty()) return false;

    if (EV_CURTP -> GetAdapterboardValid() == 0) {
	std::string error_msg = "Cannot create pattern ";
	error_msg += patternName;
	error_msg += " the Adapter Board needs to be validated before creating patterns. To validate ";
	error_msg += "the Adapter Board use the packageTool edit menu 'Validate Active Adapter Board' entry.";
	tr_error_handler(ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_1_STR", 0,  __FILE__, __LINE__,
			 error_msg.c_str());
	
	return false;
    }


    if (strcmp(patternType.c_str(), "Logic") == 0)
	pat_content = UTL_LOGIC_PAT;
    else if (strcmp(patternType.c_str(), "USeq") == 0)
	pat_content = UTL_USEQ_PAT;
    else if (strcmp(patternType.c_str(), "Kap") == 0)
	pat_content = UTL_KAP_PAT;
    else {

	std::string error_msg = "Error, cannot create pattern ";
	error_msg += patternName;
	error_msg += ". Creating a Scan Pattern without a template pattern is not currently supported.";;
	tr_error_handler(ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_1_STR", 0,  __FILE__, __LINE__,
			 error_msg.c_str());

	return false;
    }

    UPatDataDef pat_def;
    pat_def.enablePatSelIds = false;
    pat_def.enableDirIds = false;
    pat_def.patternPins = pinList;
    
    if (defaultAliasMap.empty() == false)
	pat_def.defaultAliasMap = defaultAliasMap;
    
    UPatPinUsageDefData pin_usage_data;
    if (digitalType.empty() == false) {
	pin_usage_data.DigitalTypeName = digitalType;
	pin_usage_data.Pins = pinList;
	pat_def.pinUsage.push_back(pin_usage_data);
    }
    return  EVO_TIPattern::CreateSingleDomainPattern(pat_content, patternName, sourcePath, binaryPath, patNameSpace, pat_def);


}
            
    
//-------------------------------------------------------------------------------------------------
// Create a new pattern based on the attibutes of the specified pattern (copies PinList, PinUsage
// AliasMaps, DataRatio, Domains etc., and creates a pattern based on these. The new pattern will
// be created with 1 vector cloned from the source pattern.
//-------------------------------------------------------------------------------------------------
bool  EVO_TIPattern::
CreatePattern(const char* ref_pattern, const char* patternType, const char* new_pattern, bool createWS)
{
    bool bstatus = true;
    UTLPatternContent pat_content = UTL_LOGIC_PAT;

    EVO_TIPattern* refpat = (EVO_TIPattern*) TR_FindSymbol (ref_pattern, EV_TI_PATTERN);
    if (refpat == NULL) {
	return false;
    }

    const std::string patternName = new_pattern;

    EV_Cpgid cpgid = refpat->GetCpgid();
    std::string patNameSpace = cpgid.GetName();

    // remove the __pg from the NameSpace name
    patNameSpace.erase(patNameSpace.end()-4, patNameSpace.end());
	

    const std::string sourcePath = refpat->GetAioPathName();
    const std::string binaryPath = refpat->GetAioPathEvc();
    
    EVO_TIPattern* newpat = NULL;

    int num_domains = refpat->GetNumDomains();
    if (num_domains == 1) {
	
	if (patternType == NULL) return false;
	if (strcmp(patternType, "Logic") == 0)
	    pat_content = UTL_LOGIC_PAT;
	else if (strcmp(patternType, "USeq") == 0)
	    pat_content = UTL_USEQ_PAT;
	else if (strcmp(patternType, "Kap") == 0)
	    pat_content = UTL_KAP_PAT;
	else if (strcmp(patternType, "Scan") == 0)
	    pat_content = UTL_SCAN_PAT;
	else
	    return false;
	


	PatternLV* ref_patlv = refpat->GetGenericPatternLVI(0);
	if (ref_patlv == NULL) return false;

	UPatDataDef patDefData;
	patDefData.enablePatSelIds = false;
	patDefData.enableDirIds = false;
	bstatus = CreatePatternDomainDef(ref_patlv, patDefData, pat_content);
	if (bstatus == false) return bstatus;

	bstatus = CreateSingleDomainPattern(pat_content, patternName, sourcePath, binaryPath, patNameSpace, patDefData, true, createWS);
	if (bstatus == true) {
	    newpat = (EVO_TIPattern*) TR_FindSymbol (new_pattern, EV_TI_PATTERN);
	    if (newpat == NULL) return false;

        // copy the pattern comment 
        const char *pat_comment = refpat->GetComment ();
        newpat->PutComment(pat_comment);

	    boolean gwid_enabled = refpat->GwidsEnabled();
	    boolean dirids_enabled = refpat->DirIdsEnabled();
	    boolean psel_enabled = refpat->PSelIdEnabled();
	    newpat->SetGwidFlag(gwid_enabled);
	    newpat->SetPSelIdFlag(psel_enabled);
	    newpat->SetDirFlag(dirids_enabled);

	    PatternLV* new_patlv = newpat->GetGenericPatternLVI(0);
	    if (new_patlv == NULL) return false;
	    
	    new_patlv->SetPSelIdFlag(psel_enabled);
	    new_patlv->SetDirFlag(dirids_enabled);
	    
	    bstatus = CopyPatternLVAttributes(ref_patlv, new_patlv);
	}
    }
    else {
	std::vector<UPatDataDef> domainPatDefData;
	std::vector<UPatDomainGroupDefData> domainGroups;
	UTLPatternContent contentType;
	
	for (int domain_index = 0; domain_index < num_domains; domain_index++) {
	    PatternLV* ref_patlv = refpat->GetGenericPatternLVI(domain_index);
	    if (ref_patlv == NULL) return false;
	    
	    contentType = ref_patlv->GetPatternType().GetPatternContent();
	    UPatDataDef patDefData;
	    patDefData.enablePatSelIds = false;
	    patDefData.enableDirIds = false;
	    bstatus = CreatePatternDomainDef(ref_patlv, patDefData, contentType);
	    if (bstatus == false) return bstatus;
	    
	    const char* domain_name = refpat->GetDomainName(domain_index);
	    int domain_ratio = refpat->GetDomainRatio(domain_index);
	    patDefData.domainDef.DomainName = domain_name;
	    patDefData.domainDef.DomainRatio = domain_ratio;
	    patDefData.domainDef.ContentType = contentType;

	    domainPatDefData.push_back(patDefData);
	}

	// create DomainGroup definition data
	int num_domain_groups = refpat->GetNumDomainGroups();
	for (int domain_group_index = 0; domain_group_index < num_domain_groups; domain_group_index++) {
	    UPatDomainGroupDefData DomainGroupDef;
	    DomainGroupDef.PeriodRatio = refpat->GetDomainGroupPeriodRatio(domain_group_index);
	    DomainGroupDef.DomainGroupName = refpat->GetDomainGroupName(domain_group_index);
	    int num_group_domains = refpat->GetNumDomainGroupDomains(domain_group_index);
	    for(int group_sub_index = 0; group_sub_index < num_group_domains; group_sub_index++) {
		UPatDomainDef domain_def;
		const char* domain_name = refpat->GetDomainGroupDomainName(domain_group_index, group_sub_index);
		int domain_data_ratio = refpat->GetDomainGroupDomainRatio(domain_group_index, group_sub_index);
		domain_def.DomainName = domain_name;
		domain_def.DomainRatio = domain_data_ratio;
		DomainGroupDef.DomainData.push_back(domain_def);
	    }
	    domainGroups.push_back(DomainGroupDef);
	}
	
	bstatus = CreateMultiDomainPattern(patternName, sourcePath, binaryPath, patNameSpace,
					   domainGroups, domainPatDefData, true, createWS);
	if (bstatus == false) return bstatus;

	// now go can copy the patternlv Atributes from the ref pattern in to the new pattern
	newpat = (EVO_TIPattern*) TR_FindSymbol (new_pattern, EV_TI_PATTERN);
	if (newpat == NULL) return false;
	newpat->SetNewPatternFlag(true);


	for (int domain_index = 0; domain_index < num_domains; domain_index++) {
	    PatternLV* ref_patlv = refpat->GetGenericPatternLVI(domain_index);
	    PatternLV* new_patlv = newpat->GetGenericPatternLVI(domain_index);
	    if (ref_patlv == NULL || new_patlv == NULL) return false;

	    bstatus = CopyPatternLVAttributes(ref_patlv, new_patlv);
	    if (newpat == NULL) return false;
	}

    }

    if (bstatus == true && newpat != NULL) {
	PatternLVStatusData status_data;
	status_data.SetPatternLVEvent(EVP_PatLVMarkDirty);
	status_data.SetPatternLVStatus(EVP_PatternStale);
	
	EVO_Status ostatus(EVO_Status::ChangedSubObj);
	newpat->NotifyThread(EVP_PatLVMarkDirty, EVP_PatternStale, ostatus, status_data);
    }

    return bstatus;
}



//-------------------------------------------------------------------------------------------------
// Clone the specified pattern with the new name. Returns true if the pattern was cloned successfuly
// and false if there were any errors.
//-------------------------------------------------------------------------------------------------
bool  EVO_TIPattern::
ClonePattern(const char* src_pattern, const char* new_pattern)
{
    // get the src pattern object to be cloned.
    EVO_TIPattern* refpat = (EVO_TIPattern*) TR_FindSymbol (src_pattern, EV_TI_PATTERN);
    if (refpat == NULL) {
	return false;
    }

    std::string srcPatName(src_pattern);

    UTLPatternContent contentType = UTL_LOGIC_PAT;
    int num_domains = refpat->GetNumDomains();
    PatternLV* ref_patlv = NULL;
    const char* patTypeName = NULL;
    if (num_domains == 1) {
	ref_patlv = refpat->GetGenericPatternLVI(0);
	if (ref_patlv == NULL) return false;
	patTypeName = ref_patlv->GetPatternType().GetPatternTypeName();
    }
    
    // create a new pattern based on the contents of the src_pattern (clone all but vector data)
    bool bstatus = EVO_TIPattern::CreatePattern(src_pattern, patTypeName, new_pattern, false);
    if (bstatus == false) return bstatus;

    EVO_TIPattern* newpat = (EVO_TIPattern*) TR_FindSymbol (new_pattern, EV_TI_PATTERN);
    if (newpat == NULL) return bstatus;

    const char* aio_load_from_file = NULL;
    aio_load_from_file = refpat->GetAioLoadFromFile();
    newpat->PutAioLoadFromFile(aio_load_from_file);

    
    // now copy the vectors / labels and micro-instructions from the source pattern to the
    // cloned patterns.
    newpat->EnableFlexFileSharing();
    
		
    int status = 0;
    for (int domain_index = 0; domain_index < num_domains && status == 0; domain_index++) {
	PatternLV* ref_patlv = refpat->GetGenericPatternLVI(domain_index);
	PatternLV* new_patlv = newpat->GetGenericPatternLVI(domain_index);
	if (ref_patlv == NULL || new_patlv == NULL) return false;

	EV_HeaderId defshid = ref_patlv->GetDefaultHeaderId();
	EV_HeaderId newdefshid = new_patlv->GetDefaultHeaderId();

	int numSrcVecs = ref_patlv->GetPatternSize();
	int numDestVecs = new_patlv->GetPatternSize();

	std::map<int, int> headeridLookup;
	int numrefshids = ref_patlv->GetNumSignalHeadersDefined();
	for (int hindex = 0; hindex < numrefshids; hindex++) {
	    EV_HeaderId hid = ref_patlv->GetSignalHeadersId(hindex);
	    int hidv = (int)hid;
	    headeridLookup[hidv] = hindex;
	}
	
	
	status = new_patlv->OpenSession(EV_WS_SEQUENTIAL);
	if (status == 0) {

	    std::set<int> headeridsUsed;

	    for (int vecOffset = 0; vecOffset < numSrcVecs && status ==0; vecOffset++) {
		// get label name
		std::string label;
		bool bstatus = ref_patlv->GetLabel(vecOffset, label);
		if (bstatus == false) { status = -1; continue; }
		
		bstatus = new_patlv->SetLabel(vecOffset, label);
		if (bstatus == false) { status = -1; continue; }
		
		// get vector data string
		
		const char* waveform_ref = NULL;
		EV_HeaderId refheaderid = ref_patlv->GetHeaderId(vecOffset);
		if (refheaderid.Valid() == FALSE)  { return  false; }
		
		EVO_SignalHeader*sh = refheaderid.GetHeader();
		if (sh == NULL) { status = -1; continue; }
		int vector_str_size = sh->GetMaxVectorSize();
		
		const char* backgroundid = NULL;
		EV_HeaderId newheaderid = newdefshid;
		if (refheaderid != defshid) {
		    int headeridv = (int)refheaderid;
		    int shid_index = headeridLookup[headeridv];
		    newheaderid = new_patlv->GetSignalHeadersId(shid_index);
		    
		    if (sh->ContainsScanPins())
			backgroundid = ref_patlv->GetVectorBackgroundId (vecOffset);
		}
		
		
		int hide_scan_fills = FALSE;
		bool include_separators = true;
		std::string vectorString;
		vectorString.resize(vector_str_size+2);
		char* vector_str = (char*)vectorString.data();

		status = ref_patlv->GetVectorData(vecOffset, vector_str, vector_str_size, &waveform_ref, refheaderid, NULL, hide_scan_fills, include_separators);
		if (status != 0) continue;
		
		if (headeridsUsed.find(newheaderid) == headeridsUsed.end()) {
		    headeridsUsed.insert(newheaderid);
		    EVO_SignalHeader* new_sh =newheaderid.GetHeader();
		    if (new_sh) {
			status = new_sh->SetPinSpacing(vector_str);
		    }
		}

		
		status = new_patlv->SetVectorData(vecOffset, vector_str, waveform_ref, newheaderid, false, backgroundid);
		if (status != 0) continue;
		
		// get micro-instr
		std::string microInst;
		bstatus = ref_patlv->GetMicroInstruction(vecOffset, microInst);
		if (bstatus == false) { status = -1; continue; }
		
		bstatus = new_patlv->SetMicroInstruction(vecOffset, microInst);
		if (bstatus == false) { status = -1; continue; }
		
		// get the comments 
		std::string comments;
		bstatus = ref_patlv->GetComment(vecOffset, EV_COMMENT_BEFORE_VECTOR, comments);
		if (bstatus == false) { status = -1; continue; }
		
		bstatus = new_patlv->SetComment(vecOffset, EV_COMMENT_BEFORE_VECTOR, comments);
		if (bstatus == false) { status = -1; continue; }
		
		bstatus = ref_patlv->GetComment(vecOffset, EV_COMMENT_AT_VECTOR, comments);
		if (bstatus == false) { status = -1; continue; }
		
		bstatus = new_patlv->SetComment(vecOffset, EV_COMMENT_AT_VECTOR, comments);
		if (bstatus == false) { status = -1; continue; }
		
		bstatus = ref_patlv->GetComment(vecOffset, EV_COMMENT_AFTER_VECTOR, comments);
		if (bstatus == false) { status = -1; continue; }
		
		bstatus = new_patlv->SetComment(vecOffset, EV_COMMENT_AFTER_VECTOR, comments);
		if (bstatus == false) { status = -1; continue; }

		status = new_patlv->EndVectorData(vecOffset);
	    }
	}
	 
	status = new_patlv->CloseSession();
    }

    if (newpat->FlexFileShared()) {
	EVf_FlexFile *fileptr = newpat->GetSharedFlexFile();
	if (fileptr != NULL) {
	    fileptr->CloseFile();                           // close the file for now, reopen to page
	    delete fileptr;                                 // in block data to the work space.
	}
	newpat->DisableFlexFileSharing ();
    }


    if (status == 0)
	status = newpat->Translate();

    if (status != 0) {
	newpat->Destruct();
    }

    // add the new pattern to the PatternList object.
    try {
	bool addPatNameStatus = true;
	EV_Cpgid refcpgid = refpat->GetCpgid();
	EVP_PatternGroup* refgroup = refcpgid.GetPatternGroup();
	if (refgroup == NULL) throw -1;
	EVO_PatternMap* patmap = refgroup->GetPatternMap();
	if (patmap == NULL) throw -1;
	int rowIndex = patmap->FindPattern(srcPatName.c_str());
	EVO_PatSetup* patSetup = (EVO_PatSetup*)patmap->GetPatSetup(rowIndex);
	if (patSetup == NULL) throw -1;
	int numRows = patSetup->GetNumPatternListRows();
	bool insertStatus = patSetup->InsertNewPattern(numRows, new_pattern, false);
	if (insertStatus == false) throw -1;
    }
    catch (int e) {
	// error cannot add the cloned pattern to the PatSetup object.
	std::string error_msg = "Error, Clone Pattern, cannot add ";
	error_msg += new_pattern;
	error_msg += " to the PatternSetup object list";
	tr_error_handler(ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_1_STR", 0,  __FILE__, __LINE__,
			 error_msg.c_str());
	status = -1;

    }


    return (status == 0);
    
}



//-------------------------------------------------------------------------------------------------
// Revert the Pattern object back to the contents of the upf file.
//-------------------------------------------------------------------------------------------------
bool EVO_TIPattern::
RevertPattern() 
{

    bool status = true;

#if !defined(STAND_ALONE)
    const char* target_patname = GetName();
    try {
	EV_Cpgid pattern_cpgid = GetCpgid();
	EVP_PatternGroup* group = pattern_cpgid.GetPatternGroup();
	if (group == NULL) throw -1;
	EVO_PatternMap* patmap = group->GetPatternMap();
	if (patmap == NULL) throw -1;

	// Clear data members filled in by ReadLoadVariation.
	DomainGroupPeriodRatios.Zap();
	DomainGroupDomainIndexes.Zap();

	int rowIndex = patmap->FindPattern(target_patname);
	EVO_PatSetup* patSetup = (EVO_PatSetup*)patmap->GetPatSetup(rowIndex);
	if (patSetup == NULL) throw -1;
	int psRowIndex = patSetup->FindPatternListRowObject(this);
	if (psRowIndex < 0) throw -1;
	status = patSetup->ResyncPattern(psRowIndex);

    }
    catch (int e) {
	// error cannot add the cloned pattern to the PatSetup object.
	std::string error_msg = "Error, unable to Revert Pattern ";
	error_msg += target_patname;
	error_msg += " cannot get the PatternSetup object";
	tr_error_handler(ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_1_STR", 0,  __FILE__, __LINE__,
			 error_msg.c_str());
	status = false;

    }
#endif // !defined(STAND_ALONE)

    return status;
}



//-------------------------------------------------------------------------------------------------
// Returns names of valid pattern types that can be created as new patterns in the pattern tool.
//-------------------------------------------------------------------------------------------------
std::vector<std::string> EVO_TIPattern::GetSupportedCreatePatternTypes()
{
    std::vector<std::string> supported_create_pattern_types;
    supported_create_pattern_types.push_back("Logic");
    supported_create_pattern_types.push_back("Kap");
    supported_create_pattern_types.push_back("Scan");
    supported_create_pattern_types.push_back("USeq");    //SPR160444 Add Useq to pattern type
    return supported_create_pattern_types;
}

//-------------------------------------------------------------------------------------------------
// Returns the names of the registered digital types.
//-------------------------------------------------------------------------------------------------
std::vector<std::string> EVO_TIPattern::GetSupportedDigitalTypes()
{
    std::vector<std::string> digital_types;
    EVD_SymbolLookup& digital_ids = EV_CURTP->Stage2()->GetDigitalIdLookup();
    int num_digital_types = digital_ids.IndexAllocated();
    for (int nn = 0; nn < num_digital_types; ++nn) {
        EVP_DigitalId digital_id(nn);
        const char* digTypeName = digital_id.GetName();
        if (digTypeName != NULL) {
	    digital_types.push_back(digTypeName);
	}
    }
    return digital_types;
 }

//-------------------------------------------------------------------------------------------------
// Returns a PinML which contains the combined list of pins for all the Domains of this pattern.
//-------------------------------------------------------------------------------------------------
UTL::PinML EVO_TIPattern::
GetPatternPins() const
{
    // Note: This assumes that the per-domain pin lists will never change.
    if (PatternPinsPgid == -1)
    {
        EVO_TIPattern* ptr = (EVO_TIPattern*)this;
        ptr->PatternPinsPgid = ev_PG_Allocate( BASE_SHMINFO );
        EV_Pgid pinList(PatternPinsPgid);

        int num_domains = GetNumDomains();
        for (int domain_index  = 0; domain_index < num_domains; domain_index++) {
            PatternLV* src_patlv = ptr->GetGenericPatternLVI(domain_index);
            if (src_patlv != NULL) {
                EV_Pgid domain_pins = src_patlv->GetLVPins();
                int num_domain_pins = 0;
                int* domain_pin_list = domain_pins.GetPinList(num_domain_pins);
                for (int pin_index = 0; pin_index < num_domain_pins; pin_index++) {
                    pinList += EV_Pgid(domain_pin_list[pin_index]);
                }
            }
        }
    }
    return UTL_GetPinMLFromPgid(PatternPinsPgid);
}

boolean external_expr_change = TRUE;


//------------------------------------------------------------
// Call back from the expression when it changes. Used to mark
// the expression in the PatternMapRow/PatternMapSegment dirty.
//------------------------------------------------------------
void EVO_TIPattern::
SetExprChange__vtl(const EVO_Status &exprstatus, const Expr *expr)
{
  if (exprstatus.IsChangeBitSet(EVO_Status::ChangedExprEquation))
    {

      if (external_expr_change == FALSE)
	{
	  // change was from a local change to the PinList which has already been
	  // processed.
	  external_expr_change = TRUE;
	  return;
	}
    }
}

//-------------------------------------------------------------------------------------------------
// Reads the user defined ID number
//-------------------------------------------------------------------------------------------------
int EVO_TIPattern::
GetIDNumber () const
{
    return UserIDNumber;
}
  


//-------------------------------------------------------------------------------------------------------
// Removes the PatternLabelData and Exprs for all PatternLabels that have expressions. This
// is called by the Destructor of the Object.
//-------------------------------------------------------------------------------------------------------
void EVO_TIPattern::
RemoveLabelExprData()
{
  ev_ExprTable& expr_table = GetExprTable();  
  int num_exprs = expr_table.MaxIndex();
  for (int index = 0; index <= num_exprs; index++)
    {
      Expr* expr = expr_table.GetExpr(index);
      if (expr != NULL && expr->GetFundementalType() == EXPR_PAT_LABEL)
	{
	  EV_Plid plid = expr->GetPlid();
	  if (plid.Valid())
	  {
	    EV_Plid::Dealloc(plid);
	    delete expr;
	  }
	}
    }
}

//-------------------------------------------------------------------------------------------------------
// Updates the PatternMap object to remove PatternLV objects that correspond to this Pattern.
// This method is called by the destructor of the TIPattern object.
//-------------------------------------------------------------------------------------------------------
void EVO_TIPattern::
RemovePatternFromPatternMap()
{
  EVO_PatternMap *active_map = (EVO_PatternMap *)EV_CURTP->GetActivePatternMap();
  if (active_map == NULL) return;

  const char* patname = GetName();
  int row_index = active_map->FindPattern(patname);
  if (row_index < 0) return;

  int unbind = FALSE;
  PatternErrorObject *error_ptr = ErrorPtr.dref();
  if (error_ptr != NULL && error_ptr->GetNumErrors() > 0)
    {
	active_map->UnBindPatternObj(row_index);
    }
  else
    {
      // destructing because of deleting pattern object
      // remove the row from the PatternMap object
      active_map->DeleteRow(row_index);
    }
}

//-------------------------------------------------------------------------------------------------------
// Sets this patterns FromPattern, the pattern that was executed before this one.
//-------------------------------------------------------------------------------------------------------
void EVO_TIPattern::
SetFromPattern(const EVO_TIPattern* pat)
{
    if (pat)
        FromPat = *pat;
    else
        FromPat.SetNull();
}
    
//-------------------------------------------------------------------------------------------------------
// Return pointer to this Patterns FromPattern.
//-------------------------------------------------------------------------------------------------------
EVO_TIPattern* EVO_TIPattern::
GetFromPattern() const
{
    return (FromPat.dref());
}
    
//-------------------------------------------------------------------------------------------------------
// Sets this patterns ToPattern, the pattern that follows this pattern in execution.
//-------------------------------------------------------------------------------------------------------
void EVO_TIPattern::
SetToPattern(EVO_TIPattern* pat)
{
    if (pat)
        ToPat = *pat;
    else
        ToPat.SetNull();
}
    
//-------------------------------------------------------------------------------------------------------
// Returns a pointer to this patterns ToPattern
//-------------------------------------------------------------------------------------------------------
EVO_TIPattern* EVO_TIPattern::
GetToPattern() const
{
    return (ToPat.dref());
}
    
//-------------------------------------------------------------------------------------------------------
// Set the Pmid for this pattern. Used by the PatternLoader.
//-------------------------------------------------------------------------------------------------------
void EVO_TIPattern::
SetPmid(int pmid)
{
    Pmid = pmid;
}
    
//-------------------------------------------------------------------------------------------------------
// Returns this patterns Pmid (contigous pattern memory id)
//-------------------------------------------------------------------------------------------------------
int EVO_TIPattern::
GetPmid() const
{
    return (Pmid);
}

boolean EVO_TIPattern::
LoadPattern () const
{
#if defined(PHASE_EXEC_LIB)

    // Verify all the LabelReferences have been resolved. If there is a single pattern execution
    // The label resolve errors will not be displayed by the ResolveRefs method. This will verify
    // all labels are resolved and give error if not for the Single pattern case.
    //int num_domains = GetNumDomains();
    //bool refs_resolved = true;
    // for (int domain_index = 0; domain_index < num_domains && refs_resolved == true; domain_index++) {
    //	PatternLV* srclv = GetGenericPatternLVI(domain_index);
    //	if (srclv != NULL) {
    //	    refs_resolved = srclv->CheckRefsResolved();
    //	}
    //}
    //if (refs_resolved == FALSE)
    //	return FALSE;

  boolean status = UTL_PatternTask(UTL_LoadPattern, TIPatternID); //load complete pattern
  if (status == true)
  {
      ((EVO_TIPattern*)this)->SetPatternLoadRequiredFlag(false);
      ((EVO_TIPattern*)this)->ResetLoaderStatus(EVP_PatternStale); // clear pattern reload flag
  }
  return status;
#else
  return false;
#endif
}

#endif // !defined(STAND_ALONE)


//-------------------------------------------------------------------------------------------------
// Adds the sepcified pattern to the list for this TIPattern object.
// The segment_index is a relative index for the  TIPattern object. 
// If insert_segment is set, the  segment will be inserted in at specified 
// segment_index and all remaining segments will be moved.
//-------------------------------------------------------------------------------------------------
void EVO_TIPattern::
AddSegment (int segment_index,
	    int insert_segment)


{
    CHECK_SEM;

#if !defined(STAND_ALONE)
    if (insert_segment)
      InsertSegment(segment_index);
#endif


}



#if !defined(STAND_ALONE)
//-------------------------------------------------------------------------------------------------
// Set the file name information in the TIPattern object.
//-------------------------------------------------------------------------------------------------
void EVO_TIPattern::
SetFileNames(const char* filename, 
	     const char* source_path, 
	     const char* binary_path,
	     const char* pat_name_space)

#else
void EVO_TIPattern::
SetFileNames (const char* filename, 
	    const char* binary_path)

#endif // !defined(STAND_ALONE)

{
    CHECK_SEM;

    if (binary_path == NULL || strcmp(binary_path,"") == 0)
      {

	  epf_path.strcpy(".", BASE_SYMBOL_SHMINFO);
#if !defined(STAND_ALONE)
	  orig_epf_path.strcpy(".", BASE_SYMBOL_SHMINFO);
#endif // !defined(STAND_ALONE)

      }
    else
      {
	epf_path.strcpy(binary_path, BASE_SYMBOL_SHMINFO);
#if !defined(STAND_ALONE)
	orig_epf_path.strcpy(binary_path, BASE_SYMBOL_SHMINFO);
#endif // !defined(STAND_ALONE)
      }
    PutAioPathEvc(epf_path.dref());


    
    char aio_filename[PATH_MAX];
    sprintf(aio_filename, "%s.evo", EV_NS(filename));
    PutAioFileName(aio_filename);
    file_name.strcpy(filename, BASE_SYMBOL_SHMINFO);

    // create the LabelTable object for this segment


#if !defined(STAND_ALONE)
    if (source_path == NULL)
	evo_path.strcpy(".", BASE_SYMBOL_SHMINFO);
    else
	evo_path.strcpy(source_path, BASE_SYMBOL_SHMINFO);
    PutAioPathName(evo_path.dref());

    if (pat_name_space != NULL)
      {
	PutAioSpecialInfo(pat_name_space);
	EV_ASSERT0 (pat_name_space != NULL, "Cannot create Pattern, no pattern group names supplied");
	
	EV_Cpgid tcpgid;
	tcpgid.Allocate(pat_name_space, BASE_SYMBOL_SHMINFO);  // Find existing pattern group, 
	cpgid = (int)tcpgid;
      }

#endif // !defined(STAND_ALONE)

}



#if !defined(STAND_ALONE)



//-------------------------------------------------------------------------------------------------
// Returns the SegmentName for the spefied seg_index
//-------------------------------------------------------------------------------------------------
const char* EVO_TIPattern::
GetSegmentName(int seg_index) const
{
  int segmentid = GetSegmentId(seg_index);
  EVP_DomainId domainId(segmentid);
  return domainId.GetDomainName();
}

//-------------------------------------------------------------------------------------------------------
// Creates a space in the arrays for the specified segment index, this is done by moving
// all entries after the segment index down 1 element (ie, insert at 1, moves 1 to 2, 2 to 3
// etc. This method also updates the SegmentIdToSegIndex arrary. This method is called by
// AddSegment when the insert parameter is set TRUE, which is called by the PatternMap object
// when a segment is inserted. This keeps the PatternMap object segment index in sync with
// the TIPattern segment index.
//-------------------------------------------------------------------------------------------------------
void EVO_TIPattern::
InsertSegment(int segment_index)
{

  translation_objs.Skootch(segment_index);
  load_variations.Skootch(segment_index);
  DomainIndexToDomainId.Skootch(segment_index);
  // update the SegmentIdToSegIndex lookup array
  int num_ids = SegmentIdToSegIndex.LargestDefined()+1;
  for (int segid = 0; segid < num_ids; segid++)
    {
      if (SegmentIdToSegIndex[segid] >= segment_index)
	SegmentIdToSegIndex[segid]++;
    }
}

#endif // !defined(STAND_ALONE)


//-------------------------------------------------------------------------------------------------
// Returns the path name to the directory that contains the epc file
//-------------------------------------------------------------------------------------------------
const char* EVO_TIPattern::
GetEpfPathName(boolean get_save_path) const
{
#if !defined(STAND_ALONE)
  const char* epfpath =  epf_path.dref();
  if (get_save_path)
    {
        if (epfpath != NULL && strncmp("/tmp", epfpath, 4) == 0)
	{
	  // file is overlayed, get the path before the overlay
	  epfpath = GetOrigEpfPathName();
	}
    }
  return epfpath;
#else
  int sp = get_save_path;
  return epf_path;
#endif // !defined(STAND_ALONE)
}


#if !defined(STAND_ALONE)
//-------------------------------------------------------------------------------------------------
// Returns the path name to the directory that contains the evo file
//-------------------------------------------------------------------------------------------------
const char* EVO_TIPattern::
GetEvoPathName() const
{
  return evo_path.dref();
}

#endif // !defined(STAND_ALONE)

//-------------------------------------------------------------------------------------------------
// Returns the file name of the flex file
//-------------------------------------------------------------------------------------------------
const char* EVO_TIPattern::
GetFileName() const
{
#if !defined(STAND_ALONE)
  return file_name.dref();
#else
  return file_name;
#endif // !defined(STAND_ALONE)

}


#if !defined(STAND_ALONE)

//-------------------------------------------------------------------------------------------------
// Returns the PatternType name of this pattern object. This string will include the
// execmode if include_exec_mode is TRUE (i.e., "Cpm X2").
//-------------------------------------------------------------------------------------------------
const char*  EVO_TIPattern::
GetPatternTypeName(boolean include_exec_mode)
{
  PatternLV* patlv = NULL;
  patlv = GetGenericPatternLVI();
  if (patlv)
    return patlv->GetPatternTypeName();
  
  return NULL;
}



//-------------------------------------------------------------------------------------------------
// Returns a pointer to the Default AliasMap object.
//-------------------------------------------------------------------------------------------------
UNO_AliasMap* EVO_TIPattern::
GetDefaultAliasMap() const
{
  UNO_AliasMap* default_aliasmap = NULL;
  PatternLV* generic_pat = ((EVO_TIPattern*)this)->GetGenericPatternLVI();

  if (generic_pat != NULL) {
      EVP_PinAliasMapSupportData* pinAliasMapDataSupportPtr = generic_pat->GetPinAliasMapSupportData();
      if (pinAliasMapDataSupportPtr != NULL) {
	  default_aliasmap  = (UNO_AliasMap*)pinAliasMapDataSupportPtr->GetPerPinAliasMap().GetDefaultAliasMap();
      }

  }

  return default_aliasmap;
}

//-------------------------------------------------------------------------------------------------
// Returns the path name to the directory that contains the epc file
//-------------------------------------------------------------------------------------------------
const char* EVO_TIPattern::
GetOrigEpfPathName() const
{
  return orig_epf_path.dref();
}


//-------------------------------------------------------------------------------------------------
// Sets the Path for the epf file for the specified segement
//-------------------------------------------------------------------------------------------------
void  EVO_TIPattern::
SetEpfPathName (const char* filename)
{
  epf_path.strcpy(filename, BASE_SYMBOL_SHMINFO);
} 

//-------------------------------------------------------------------------------------------------
// The pattern is no longer in overlay mode, clear the overlay flags.
//-------------------------------------------------------------------------------------------------
void EVO_TIPattern::
ClearOverlayFlags()
{
    int num_domains = load_variations.GetSize();
    for (int domain_index = 0; domain_index < num_domains; domain_index++) {
	LVEntryRecArray* load_variation_array_ptr = load_variations[domain_index].dref();
	if (load_variation_array_ptr != NULL) {
	    LVEntryRecArray& load_variation = *load_variation_array_ptr;
	    int num_data_ratios = load_variation.LargestDefined() +1;
	    for (int data_ratio =0; data_ratio < num_data_ratios; data_ratio++)	{
		int num_instances = load_variation[data_ratio].LargestDefined() +1;
		for (int instance = 0; instance < num_instances; instance++)   {
		    LVEntryRec* lv_rec = load_variation[data_ratio][instance].dref();
		    if (lv_rec != NULL) {
			PatternLV* load_var = lv_rec->GetLVPtr().dref();
			if (load_var != NULL)
			    load_var->SetOverlayMode(FALSE);
		    }
		}
	    }
	}
    }
}

//-------------------------------------------------------------------------------------------------
// returns the CommonPatternGroupID (cpgid), this id points to the EVP_PatternGroup object.
//-------------------------------------------------------------------------------------------------
EV_Cpgid EVO_TIPattern::
GetCpgid()
{ 
  return (EV_Cpgid)(cpgid);
}

//-------------------------------------------------------------------------------------------------
// Sets the CommonPatternGroupID (cpgid), this id points to the EVP_PatternGroup object.
//-------------------------------------------------------------------------------------------------
void EVO_TIPattern::
SetCpgid(EV_Cpgid Cpgid)
{
  cpgid = (int)Cpgid;
}


//-------------------------------------------------------------------------------------------------------
// Returns TRUE if the evo was compressed before the program was loaded
//-------------------------------------------------------------------------------------------------------
boolean EVO_TIPattern::
GetEVOCompress() const 
{
  return (boolean)evo_compress;
}


//-------------------------------------------------------------------------------------------------------
// Set a flag which says the .evo file was compressed or not before the test program was
// loaded. This is used to make sure the evo gets compressed if you modify the pattern 
// in the patternTool then save the changes.
//-------------------------------------------------------------------------------------------------------
void EVO_TIPattern::
SetEVOCompress(boolean evocompress)
{
  evo_compress = evocompress;
}

//-------------------------------------------------------------------------------------------------
// Resolves the label references for the sepecified patterns in the burst.
// The return value will be true  if no errors occurred.
//-------------------------------------------------------------------------------------------------
bool EVO_TIPattern::
ResolveRefs(std::vector<EVO_TIPattern*>& tipatlist, const char* thread_name, bool displayErrors)
{
    bool status = true;
    if (tipatlist.size() == 0) return status;
    int num_domains = tipatlist[0]->GetNumDomains();
    for (int domain_index = 0; domain_index < num_domains; domain_index++) {
	// first get a list of all the generic patternlvs for this thread on this domain.
	std::vector<PatternLV*> patlvs;
	std::vector<EVO_TIPattern*>::iterator patit;
	for (patit = tipatlist.begin(); patit != tipatlist.end(); patit++) {
	    EVO_TIPattern* tipat = *patit;
	    PatternLV* genpat = tipat->GetGenericPatternLVI(domain_index);
	    patlvs.push_back(genpat);
	}

	// loop though each patlv and resolve the labels in it using the list of patlvs
	std::vector<PatternLV*>::iterator patlv_it;
	for (patlv_it = patlvs.begin(); patlv_it != patlvs.end() && status == true; patlv_it++) {
	    PatternLV* patlv = *patlv_it;
	    status = patlv->ResolveUIRefs(patlvs, thread_name, displayErrors);
	}
    }

    return status;
}


//-------------------------------------------------------------------------------------------------------
// notify change from other objects, currently the AliasMap is the only object that will send
// a change to TIPattern.
//-------------------------------------------------------------------------------------------------------
void EVO_TIPattern::
SetAncChange__vtl (BaseStatusObj *,const EVO_Status &, EVO_StatusData*)
{
    // currently is nothing to do by this object when the AliasMap changes. The TIPattern is on
    // the AliasMap ancestor list to determine whether the AliasMap is used by any patterns.

}

#endif // !defined(STAND_ALONE)


//-------------------------------------------------------------------------------------------------
// Returns pointer to PatternLabelTable. This method is used by the PatLabelVariationTable object
//-------------------------------------------------------------------------------------------------
GenericLabelData* EVO_TIPattern::
GetLabelTable()
{
  return &LabelTable;
}


//-------------------------------------------------------------------------------------------------
// Returns the number of global labels in the pattern
//-------------------------------------------------------------------------------------------------
int EVO_TIPattern::
GetNumGlobalLabels(int domain_group_index) const
{
    int num_global_labels = 0;
    int num_labels = LabelTable.GetNumLabels();
    for (int label_index = 0; label_index < num_labels; label_index++) {
	if (LabelTable.IsGlobalLabel( label_index, domain_group_index))
	    num_global_labels++;
    }
    return num_global_labels;
}

//-------------------------------------------------------------------------------------------------
// Returns the Global label name for the specified global_label_index.
//-------------------------------------------------------------------------------------------------
const char* EVO_TIPattern::
GetGlobalLabelName(int global_label_index, int domain_group_index) const
{
    const char* label_name = NULL;
    int n_global_labels = 0;
    int num_labels = LabelTable.GetNumLabels();
    for (int label_index = 0; label_index < num_labels && label_name == NULL; label_index++) {
	if (LabelTable.IsGlobalLabel(label_index, domain_group_index)) {
	    if (n_global_labels == global_label_index)
		label_name = LabelTable.GetLabelName(label_index);
	    n_global_labels++;
	}
    }

    return label_name;
}

//-------------------------------------------------------------------------------------------------
// Returns true if the specified label name (Pat.label) is a  Global label.
//-------------------------------------------------------------------------------------------------
bool EVO_TIPattern::
IsGlobalLabel(const char* labelName, int domain_group_index) const
{
    bool globalLabel = false;

#if !defined(STAND_ALONE)
    if (labelName == NULL || labelName[0] == '\0')
	return false;

    std::string label_name = labelName;
    size_t found = label_name.rfind(".");
    if (found == std::string::npos) {
	label_name.insert(0, std::string("."));
	label_name.insert(0, std::string(GetName()));
    }
	
    
    Expr label(label_name.c_str());
    EV_Plid label_plid =  label.GetPlid();
    if (label_plid.Valid())
	globalLabel = label_plid.IsGlobalLabel(domain_group_index);

#endif // !defined(STAND_ALONE)

    return globalLabel;
}

//-------------------------------------------------------------------------------------------------
// Returns true if the specified label name is a  Global label.
//-------------------------------------------------------------------------------------------------
bool EVO_TIPattern::
IsGlobalLabel(const char* labelName, const char* domainGroupName) const
{
    bool global_label = false;
    int domain_group_index = GetDomainGroupIndex(domainGroupName);
    if (domain_group_index > -1)
	global_label = IsGlobalLabel(labelName, domain_group_index);
    return global_label;
}


//*##########################################################################*/
//*     AddLVEntry    :  Adds a LVEntry to the LVEntry list                  */ 
//*##########################################################################*/

int EVO_TIPattern::
AddLVEntry (EV_PatternType pattern_type,
	    int segment_index,
            int size,
            int count,
	    int trcount,
	    int finstance)
{

    int status = 0;
    LVEntryRecArray* load_variations_ptr = GetLoadVariationsForDomain(segment_index);
    if (load_variations_ptr != NULL) {
	LVEntryRecArray& load_variation = *load_variations_ptr;
	int data_ratio = pattern_type.GetDataRatio();
	if (data_ratio >= 0)  {
	    int instance = 0;
	    if (data_ratio > 0)
		instance = load_variation[data_ratio].LargestDefined() +1;
	    
	    if (load_variation[data_ratio][instance].IsNull()) {
		LVEntryRec* entry_rec = NEW_BASESYM_OBJECT LVEntryRec(pattern_type, size, count, trcount);
		entry_rec->SetFileInstance(finstance);
		load_variation[data_ratio][instance] = entry_rec;
	    }
	    else {
		//entry already exists, verify the contents are the same
		LVEntryRec* existing = load_variation[data_ratio][instance].dref();
		if (existing->GetPatternType().GetPatternContent() != pattern_type.GetPatternContent() ||
		    existing->GetPatternSize() != size || existing->GetPatternCount() != count)
		    status = -1;
	    }
	}
    }

    return status ;
}


//-------------------------------------------------------------------------------------------------
// Returns a pointer to the LVEntry rec for the specified pattern type and segmentid.
// This method first converts the segmentid to a segment_index then gets the LVEntryRec.
//-------------------------------------------------------------------------------------------------
LVEntryRec* EVO_TIPattern::
GetLVEntryRec(int data_ratio, int segmentid, int instance)
{

    LVEntryRec* lventryrec = NULL;
#if !defined(STAND_ALONE)
    if (EVType == EV_NULL_SYMBOL) return NULL;
    if (segmentid == ev_NoVSegment) {
	return NULL;
    }
#endif // !defined(STAND_ALONE)
    if (data_ratio <0) return lventryrec;

    int segment_index = GetSegmentIndex(segmentid);
    LVEntryRecArray* load_variations_ptr = GetLoadVariationsForDomain(segment_index);
    if (load_variations_ptr != NULL) {
	LVEntryRecArray& load_variation = *load_variations_ptr;
	lventryrec = load_variation[data_ratio][instance].dref();
    }

    return lventryrec;
}

//-------------------------------------------------------------------------------------------------
// Returns a pointer to the LVEntry rec for the specified pattern type and segment_index.
//-------------------------------------------------------------------------------------------------
LVEntryRec* EVO_TIPattern::
GetLVEntryRecI(int data_ratio, int segment_index, int instance)

{
#if !defined(STAND_ALONE)
    if (EVType == EV_NULL_SYMBOL) return NULL;
#endif // !defined(STAND_ALONE)

    LVEntryRec *rec = NULL;
    if (data_ratio < 0) return rec;
    LVEntryRecArray* load_variations_ptr = GetLoadVariationsForDomain(segment_index);
    if (load_variations_ptr != NULL) {
	LVEntryRecArray& load_variation = *load_variations_ptr;
	rec = load_variation[data_ratio][instance].dref();
    }
    return rec;
}


LVEntryRecArray* EVO_TIPattern::
GetLoadVariationsForDomain(int domain_index)
{
    LVEntryRecArray* load_variations_ptr = load_variations[domain_index].dref();
    if (load_variations_ptr == NULL) {
	load_variations_ptr = NEW_BASESHARED_OBJECT LVEntryRecArray(BASE_SHARED_SHMINFO);
	(void)(*load_variations_ptr)[GetNumExecModes()-1];
	load_variations[domain_index] = load_variations_ptr;
    }

    return load_variations_ptr;
}


TranslationObj2dArray*  EVO_TIPattern::
GetTranslationObjsForDomain(int domain_index) 

{
    TranslationObj2dArray* translation_obj = translation_objs[domain_index].dref();
    if (translation_obj == NULL) {
	translation_obj = NEW_BASESHARED_OBJECT TranslationObj2dArray(BASE_SHARED_SHMINFO);
	translation_objs[domain_index] = translation_obj;
    }
    return translation_obj;
}


//-------------------------------------------------------------------------------------------------
// Returns a pointer to the LVEntry rec for a specified pattern content.
//-------------------------------------------------------------------------------------------------
LVEntryRec* EVO_TIPattern::
FindLVEntryRecI(int segment_index, EV_PatternType pat_type, int& instance)
{

    LVEntryRec *rec = NULL;
    int data_ratio = pat_type.GetDataRatio();
    instance = -1;
    if (data_ratio < 0) return NULL;
    

    EVP_DigitalId target_digid = pat_type.GetDigitalType();
    UTLPatternContent target_content = pat_type.GetPatternContent();
    
    LVEntryRecArray* load_variations_ptr = GetLoadVariationsForDomain(segment_index);
    if (load_variations_ptr != NULL) {
	LVEntryRecArray& load_variation = *load_variations_ptr;
	int num_instances = load_variation[data_ratio].LargestDefined() +1;
        boolean found = FALSE;
        for (int linstance = 0; linstance < num_instances && !found; linstance++) {
	    rec = load_variation[data_ratio][linstance].dref();
	    if (rec != NULL) {
		UTLPatternContent content = rec->GetPatternType().GetPatternContent();
		EVP_DigitalId digid = rec->GetPatternType().GetDigitalType();
		if (content == target_content && digid == target_digid) {
		    found = TRUE;
		    instance = linstance;
		}
	    }
        }
        if (!found) 
	    rec = NULL;
    }
    return rec;
}


//-------------------------------------------------------------------------------------------------------
// Returns a pointer to the translation object to use for the pattern translation to a pattern
// of the specified type. (INLINE)
//-------------------------------------------------------------------------------------------------------
TranslationObj* EVO_TIPattern::
GetTranslationObj(EV_PatternType pat_type, int segment_index)
{
  int instance = -1;
  int data_ratio = pat_type.GetDataRatio();
  EVP_DigitalId digid = pat_type.GetDigitalType();
  TranslationObj* transobj = NULL;
  if (data_ratio < 0) return transobj;
  
  TranslationObj2dArray* translation_objs_ptr = GetTranslationObjsForDomain(segment_index);
  if (translation_objs_ptr != NULL) {
      TranslationObj2dArray& translation_obj = *translation_objs_ptr;

      int num_instances = translation_obj[data_ratio].LargestDefined() +1;
      boolean digtype_found = FALSE;
      for (instance = 0; instance < num_instances && digtype_found == FALSE; instance++) {
	  TranslationObj* ltransobj = translation_obj[data_ratio][instance].dref();
	  if (ltransobj == NULL) continue;
	  int num_destlvs = ltransobj->GetNumDestLVs();
	  for (int internal_lv_index = 0; internal_lv_index < num_destlvs && digtype_found == FALSE; internal_lv_index++) {
	      PatternLV* destlv = ltransobj->GetDestLV(internal_lv_index);
	      if (destlv == NULL) continue;
	      EV_PatternType dest_pat_type = destlv->GetPatternType();
	      EVP_DigitalId dest_digid = dest_pat_type.GetDigitalType();
	      UTLPatternContent dest_content = dest_pat_type.GetPatternContent();
	      UTLPatternContent target_content = pat_type.GetPatternContent();
	      if (dest_digid == digid && (target_content == UTL_END_PATTERN_CONTENT_TYPES || dest_content == target_content)) {
		  transobj = ltransobj;
		  digtype_found = TRUE;
	      }
	  }
      }
  }
  
  return transobj;
}

//-------------------------------------------------------------------------------------------------------
// Returns the number of instances that the specified execmode
//-------------------------------------------------------------------------------------------------------
int EVO_TIPattern::
GetNumPatternLVs(int data_ratio, int segment_index)
{
    int num_translations = 0;
    if (data_ratio < 0) return num_translations;
    LVEntryRecArray* load_variations_ptr = GetLoadVariationsForDomain(segment_index);
    if (load_variations_ptr != NULL) {
	LVEntryRecArray& load_variation = *load_variations_ptr;
	num_translations = load_variation[data_ratio].LargestDefined() +1;
    }
    return num_translations;
}

//****************************************************************************/
// Destructs the LVEntryRec if this PatternLV is the last one in the 
// LVEntryRec (DMSD patterns can have more than one PatternLV for the same
// pattern object, one per PatternSetup object) for this object. This is called 
// by PatternLV when it destructs.
//****************************************************************************/

void EVO_TIPattern::
ClearLoadVariationPtr (int data_ratio, int segmentid, PatternLV* patlv)
{
    CHECK_SEM;
    int segment_index = GetSegmentIndex(segmentid);
    if (data_ratio < 0) return;
    LVEntryRecArray* load_variations_ptr = GetLoadVariationsForDomain(segment_index);
    if (load_variations_ptr != NULL) {
	LVEntryRecArray& load_variation = *load_variations_ptr;
	int cleared_index = -1;
	int found = FALSE;
	int num_instances = load_variation[data_ratio].LargestDefined() +1;
	for (int instance = 0; instance < num_instances && found == FALSE; instance++) {
	    LVEntryRec* lv_rec =  load_variation[data_ratio][instance].dref();
	    if (lv_rec != NULL)  {
		if (lv_rec->GetLVPtr().dref() == patlv)  {
		    found = TRUE;
		    delete lv_rec;
		    load_variation[data_ratio][instance].SetNull();
		    cleared_index = instance;
		}
	    }
	}
	if (cleared_index >= 0)
	    load_variation[data_ratio].Squeeze(cleared_index);
    }
}


//****************************************************************************/
//*     Enableerrorlog    : Enables The Error Handler in the object          */ 
//****************************************************************************/
void EVO_TIPattern::
EnableErrorLog (int max_errors, int save_errors)

{
#if !defined(STAND_ALONE)
    PatternErrorObject* error_ptr = new(BASE_SYMBOL_SHMINFO) PatternErrorObject(save_errors, max_errors);
#else
    PatternErrorObject* error_ptr = new PatternErrorObject(save_errors, max_errors);
#endif // !defined(STAND_ALONE)
    ErrorPtr = error_ptr;
}

//****************************************************************************/
//*     GetErrorObject    : Returns a pointer to the error object            */ 
//****************************************************************************/
const PatternErrorObject* EVO_TIPattern::
GetErrorObject () const

{
    return ErrorPtr.dref();
}



//-------------------------------------------------------------------------------------------------
// Returns the Path to the epf file 
//-------------------------------------------------------------------------------------------------
const char* EVO_TIPattern::
GetEpfPath()
{

#if !defined(STAND_ALONE)
  const char *rval = epf_path.dref();
#else
  const char *rval = epf_path;
#endif // !defined(STAND_ALONE)
  if ((rval == NULL) || (rval[0] == '\0'))
    rval = GetAIODefaultPath();
  return rval;
}


std::string EVO_TIPattern::
GetTmpUpfDir()

{
        pid_t processId = getpid();
        uid_t userid = getuid();
        char tmpDir[40];
        sprintf(tmpDir,"/tmp/upf_u%d_p%d", userid, processId);
        std::string tmpUpfDir(tmpDir);
        return tmpUpfDir;
}

void EVO_TIPattern::
RemoveTmpUpfDir()
{
    std::string rmCmd("rm -rf ");
    rmCmd += GetTmpUpfDir();
    system(rmCmd.c_str());
}


//-------------------------------------------------------------------------------------------------
// Opens the flex file for the specified pattern type.
//-------------------------------------------------------------------------------------------------
EVf_FlexFile* EVO_TIPattern::
OpenFlexFile(EVf_OpenMode open_mode, 
	     const char* digital_type_name,
	     const char* file_extension,
	     EVf_FlexToc*& file_toc,
	     int,
	     boolean report_errors,
	     int seg_is_id)

{
  EVf_FlexFile* fileptr = NULL;
  PatternErrorObject *error_ptr = ErrorPtr.dref();
  int valid_rev = TRUE;

  // FlexFilePtr will only be non NULL if we are sharing the flex file object between
  // Pattern Load Variations. This is used during pattern translation of patterns that
  // have to load variations stored in the same flex file.
  if (FlexFilePtr == NULL)
    {
      file_toc = NULL;

      const char* filename = GetFileName();
      const char* dir_path = GetEpfPath();

      const char* tmp_resolved_path = GetResolvedPath(dir_path);
      if (tmp_resolved_path == NULL)
	{
	  if (report_errors == TRUE && error_ptr != NULL)
	    {
	      error_ptr->SetFileName(filename);
	      error_ptr->SetPathName(dir_path);
	      error_ptr->SetErrorType(EVP_Error_InvalidPath);
	    }
	  goto displayerror;
	}
      char resolved_path[ PATH_MAX ];
      strcpy( resolved_path, tmp_resolved_path );
      int status = 0;
      // check for path name, existance and the proper rights, use the original path not the
      // resolved path. This is because of the behavior of Resolve when passed a path with an
      // environment variable. When resolve is done, the contents of the environment variable
      // is returned, if this path gets resolved again (TestForFileError calls resolve on the
      // path it is passed), the path will be relative to the file the path was contained in. 
      // This is a problem because the legacy behavior has been that paths which contain environment 
      // variables resolve local to the .eva directory.
      status = TestForFileError(error_ptr, open_mode, dir_path,  filename, file_extension);                
      if (status != 0) {
	  goto displayerror;
      }

      
      // create the file file object
      EVf_FileArch file_arch = EVf_Native;

      if (open_mode == EVf_Create)
	file_arch = FileArch;

      fileptr = new EVf_FlexFile(file_arch); 
      if (fileptr == NULL) return NULL;
      
      // set the path to the flex file
      fileptr->SetDirName(resolved_path); 
      
      // open the flex file
      file_toc = fileptr->OpenFile(open_mode, filename, file_extension); 
      if  (file_toc == NULL)
	{
	  // could not open file, try and figure of why
	  valid_rev = fileptr->CheckRevision();
	  fileptr->CloseFile();
	  delete fileptr;
	  if (report_errors && valid_rev)
	    {
	      // if the fileptr was valid, but the toc is NULL this means the epf file is
	      // corrupt and we need to return and error stating this.
	      error_ptr->SetErrorType(EVP_Error_CorruptEpfFile);
	    }
	  else
	    {
	      if (report_errors && valid_rev == 0)
		// set error to prevent pattern from being removed from the pattern map.
		error_ptr->SetErrorCount(1);
	      // rev check failed, already displayed error message.
	      report_errors = FALSE;
	    }
	  goto displayerror;
	}
      
      if (SharingFlexFile)
	FlexFilePtr = fileptr;
    }
  else
    {
      file_toc = FlexFilePtr->GetMainToc();
      fileptr = FlexFilePtr;
    }
  
  return fileptr;

displayerror:
  // need to add another parameter to determine whether or not to display the
  // error messages. This will be added in another spr.
  
  if (error_ptr)
    if (report_errors)
      error_ptr->DisplayErrorMsg(0);
    else
      if (valid_rev)
      error_ptr->Clear();
  return NULL;
}

        
    
//**************************************************************************************************/
// This method creates the TranslationExec object needed to translate the sourcelv into the
// new pattern type in the destlv. The translation setup object will also be hooked up to
// the source and dest PatternLVs.  The translate method on the destlv will cause the PatternExec
// object to excute and translate the source into the destlv.
//**************************************************************************************************/
int EVO_TIPattern::
CreateTranslationObj (PatternLV* sourcelv, 
		      int num_destlvs, 
		      PatternLV** destlv)
{

    int translation_id = -1;

    // create the translation object
    int segmentid = sourcelv->GetSegmentId();
    int segment_index = GetSegmentIndex(segmentid);

    // get one of the destination patternlvs, when a partial translation is
    // done one of the destlv's passed in could be NULL
    PatternLV* dest_lv = destlv[0];
#if !defined(STAND_ALONE)
    if (dest_lv == NULL && num_destlvs > 1)
      dest_lv = destlv[1];
    EV_ASSERT0 (dest_lv != NULL, "Cannot Create Translation object");
#endif // !defined(STAND_ALONE)

    EV_PatternType dest_pat_type = dest_lv->GetPatternType();
    int data_ratio = dest_pat_type.GetDataRatio();
    if (data_ratio < 0) return translation_id;

    TranslationObj2dArray* translation_objs_ptr = GetTranslationObjsForDomain(segment_index);
    if (translation_objs_ptr != NULL) {
	TranslationObj2dArray& translation_obj = *translation_objs_ptr;

	int num_instances = translation_obj[data_ratio].LargestDefined() +1;
        TranslationObj* trans_obj = NEW_BASESHARED_OBJECT TranslationObj(GetTIPatternID());
        translation_id = trans_obj->GetTranslationObjID();
	translation_obj[data_ratio][num_instances] = trans_obj;

	trans_obj->SetupTranslation(sourcelv, num_destlvs, destlv);
      }
    return(translation_id);
}



//-------------------------------------------------------------------------------------------------------
// Returns TRUE if flex file sharing is enabled, FALSE if it is not.
//-------------------------------------------------------------------------------------------------------
int EVO_TIPattern::
FlexFileShared()
{
  return SharingFlexFile;
}

//-------------------------------------------------------------------------------------------------------
// This method enables sharing the flex file object between load variations. This is
// only used for pattern translations that place both the normal and ExecuteX2 patterns in the same flex file.
// Note: USE WITH EXTREME CAUTION
//-------------------------------------------------------------------------------------------------------
void EVO_TIPattern::
EnableFlexFileSharing()
{
  SharingFlexFile = true; 
}

//-------------------------------------------------------------------------------------------------------
// This method closes the shared flex file. It is used for MSDI run time translations.
//-------------------------------------------------------------------------------------------------------
void EVO_TIPattern::
ForceCloseSharedFlexFile()
{
  if (FlexFilePtr != NULL)
    {
      // change to read only and close
      FlexFilePtr->ChangeOpenMode(EVf_ReadOnly);
      FlexFilePtr->CloseFile();
      delete FlexFilePtr;
      FlexFilePtr = NULL;
    }
}

//-------------------------------------------------------------------------------------------------------
// Returns a pointer to the shared flex file. This is used only for pattern translations that
// place both the normal and ExecuteX2 patterns in the same flex file.
// Note: USE WITH EXTREME CAUTION
//-------------------------------------------------------------------------------------------------------
EVf_FlexFile* EVO_TIPattern::
GetSharedFlexFile()
{
  return  FlexFilePtr;
}

//-------------------------------------------------------------------------------------------------------
// This method disables sharing the flex file object between load variations. The SharingFlexFile
// parameter is set to false and the FlexFilePtr  is set to NULL.
//-------------------------------------------------------------------------------------------------------
void EVO_TIPattern::
DisableFlexFileSharing()
{
    FlexFilePtr = NULL;
    SharingFlexFile = false; 
    
    int num_domains = load_variations.GetSize();
    for (int domain_index = 0; domain_index < num_domains; domain_index++) {
	LVEntryRecArray* load_variation_array_ptr = load_variations[domain_index].dref();
	if (load_variation_array_ptr != NULL) {
	    LVEntryRecArray& load_variation = *load_variation_array_ptr;
	    int num_data_ratios = load_variation.LargestDefined() +1;
	    for (int data_ratio =0; data_ratio < num_data_ratios; data_ratio++)	{
		int num_instances = load_variation[data_ratio].LargestDefined() +1;
		for (int instance = 0; instance < num_instances; instance++)   {
		    LVEntryRec* lv_rec = load_variation[data_ratio][instance].dref();
		    if (lv_rec != NULL) {
			PatternLV* load_var = lv_rec->GetLVPtr().dref();
			if (load_var) load_var->ResetCacheFilePtrs();
		    }
		}
	    }
	}
    }
}

//-------------------------------------------------------------------------------------------------
// Returns TRUE if this pattern object contains any High Frequency mode
// patterns (i.e., AutoMux or MultiState).
//-------------------------------------------------------------------------------------------------
int EVO_TIPattern::
ContainsHighFreqPatternI(int segment_index) const
{
  return FALSE;
}



//-------------------------------------------------------------------------------------------------
// Returns the instance number for the specified patlv object. Generic patterns can be split
// into multiple patternlv objects. These patternlvs are store in the load_variations 2d array
// the second dimension of the array is the instance number. This method returns that value
// for the given patternlv object.
//-------------------------------------------------------------------------------------------------
int EVO_TIPattern::
GetPatternLVInstance(int segment_index, const PatternLV* patlv, int& file_instance) const
{
    int instance_number = -1;
    EVO_TIPattern* non_const_ptr = (EVO_TIPattern* const)this;
    LVEntryRecArray* load_variations_ptr = non_const_ptr->GetLoadVariationsForDomain(segment_index);
    if (load_variations_ptr != NULL) {
        LVEntryRecArray& load_variation = *load_variations_ptr;
        int num_data_ratios = load_variation.LargestDefined() + 1;
        for (int data_ratio_index = 0; ((data_ratio_index < num_data_ratios) && (instance_number == -1)); ++data_ratio_index) {
            int num_ratio_instances = load_variation[data_ratio_index].LargestDefined() + 1;
            for (int ratio_instance = 0; ((ratio_instance < num_ratio_instances) && (instance_number == -1)); ++ratio_instance) {
                LVEntryRec *lv_rec = load_variation[data_ratio_index][ratio_instance].dref();
                if ((lv_rec != NULL) && (lv_rec->GetLVPtr().dref() == patlv)) {
                    instance_number = ratio_instance;
                    file_instance = lv_rec->GetFileInstance();
                    break;
                }
            }
        }
    }
    return (instance_number);
}


//-------------------------------------------------------------------------------------------------
// Translation is done cleanup the translation object (delete the TranslationMethod objects
// used for the translation and clear pointers in the Translation objects.)
//-------------------------------------------------------------------------------------------------
void EVO_TIPattern::ParallelTranslationComplete()
{
    int status = 0;
    
    // close the translated pattern file.
    EVf_FlexFile* flexfile = EVO_TIPattern::GetSharedFlexFile();
    if (flexfile != NULL)
	{
	    flexfile->CloseFile();
	    delete flexfile;
	}
    
    DisableFlexFileSharing();
    Flags.p.PatternTranslateState = LV_TranslationDone;

}

//****************************************************************************/
//  Creates A Load Variation of the specified pattern_type. By translating
//  one of the existing Pattern LoadVariation objects.
//****************************************************************************/
int EVO_TIPattern::
Translate()
{

  int translation_status = 0;
  SetTranslationErrorFlag(false);

#if defined(STAND_ALONE) || defined(PHASE_EXEC_LIB)

  translation_status = TranslateGenericPattern();
  SetPatternTranslateState(LV_TranslationDone);
#if !defined(STAND_ALONE)
  if (translation_status < 0) {
      PatternLV* patlv = GetPatternLV();
      SetTranslationErrorFlag(true);

       const char* orig_path = GetOrigEpfPathName();
       if (!GetNewPatternFlag()) {
          epf_path.strcpy(orig_path, BASE_SYMBOL_SHMINFO);
       }

       UTL_PatternTask(UTL_RemapPattern, TIPatternID);
  }
#endif

#elif PHASE_EV_LIB
  // BaseSharedObjectPtr temp = *this;
  // send a message to Ev_exec; to execute the translation.
  SetPatternTranslateState(LV_TranslationInProgress);

  boolean status = EV_Command(EXEC_GENERIC_PATTERN_TRANSLATE, *this);
	  
  {
    // release the shared memory semaphore so Ev_exec can get the translation message
    SharedMemory::reverse_lock reverseShmLock;
	  
  // wait for the translation to complete.
  while (Flags.p.PatternTranslateState != LV_TranslationDone) {
     sleep(1);
  }
  }
#endif 

  if (Flags.p.PatternTranslationError == true) {
    translation_status = -1;
  }
  else {
#if defined(PHASE_EXEC_LIB)
      if (translation_status == 1) {
	  // translation was done we need to notify the PatSetup object that the pattern
	  // needs to be reloaded.
	  
	  PatternLVStatusData status_data;
	  status_data.SetPatternLVEvent(EVP_PatLVMarkDirty);
	  status_data.SetPatternLVStatus(EVP_PatternStale);
	  
	  EVO_Status ostatus(EVO_Status::ChangedSubObj);
	  NotifyThread(EVP_PatLVMarkDirty, EVP_PatternStale, ostatus, status_data);
	  // translation is done and is OK
	  translation_status = 0;
	  
      }
#endif

#if defined (STAND_ALONE)
      // translation_status == 1 means the translation was required and was done successfully
      if (translation_status >= 0)
	  translation_status = 0;
#endif
  }
  return translation_status;
}


//-------------------------------------------------------------------------------------------------
// This method does checking between the domains of the same DomainGroup to verify the following
// rules have been satisified:  
//   1. All vectors in a frame have the same WFTRef for each of the domains in the group.
//   2. The WFTRef for a frame is the same accross all Domains the group.
//   3. All domains in the group end on the same frame.
//   4. All labels used in all domains start on the same frame.
//
// The method will display errors for any rule that is not met and the return status will be
// false if there were errors.
//-------------------------------------------------------------------------------------------------
bool EVO_TIPattern::
ValidateTightlyCoupledDomains()
{
    bool status = true;
    int num_domain_groups = GetNumDomainGroups();
    int domain_index = 0;
    int dindex =0;
    for (int domain_group_index = 0; domain_group_index < num_domain_groups; domain_group_index++) {
	int num_domains =  GetNumDomainGroupDomains(domain_group_index);
	if (num_domains > 1) {
	    const char* domain_group_name = GetDomainGroupName(domain_group_index);
	    std::vector< std::vector<int> > domain_wftrefs;
	    std::vector< std::vector<int> > domain_vec_counts;
	    std::vector< std::vector<int> > wftrefids_per_frame;

	    std::vector<int> domain_ratios;
	    domain_wftrefs.resize(num_domains);
	    wftrefids_per_frame.resize(num_domains);
	    domain_vec_counts.resize(num_domains);
	    for (dindex = 0; dindex < num_domains; dindex++) {
		int domain_index = GetDomainGroupDomainIndex(domain_group_index, dindex);
		int domain_ratio = GetDomainRatio(domain_index);
		domain_ratios.push_back(domain_ratio);
		PatternLV* sourcelv = GetGenericPatternLVI(domain_index);
		if (sourcelv != NULL) {
		    // get a vector of wftrefids for each domain.
		    std::vector<int>& wftrefids = domain_wftrefs[dindex];
		    status = sourcelv->GetWFRefIds(wftrefids);
		    if (status == false) {
			EV_String error_msg;
			const char* domain_name = GetDomainName(domain_index);
			error_msg.sprintf("Unable to get the WFTRefs for Domain %s, cannot check for DomainGroup errors in %s. \n",  EV_NS(domain_name),
					  EV_NS(domain_group_name));
#if defined (STAND_ALONE)
			fprintf(stdout, "Error, %s", error_msg.getString());
#else
			tr_error_handler (ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__,
					   error_msg.getString());
#endif
			break;
		    }

		    // get a vector of vec_counts for each domain.
		    std::vector<int>& vec_counts = domain_vec_counts[dindex];
		    status = sourcelv->GetVecCounts(vec_counts);
		    if (status == false) {
			EV_String error_msg;
			const char* domain_name = GetDomainName(domain_index);
			error_msg.sprintf("Warning, Domain %s contains micro-instructions other than rpt and nop, not checking for Domain errors in %s. \n",  EV_NS(domain_name),
					  EV_NS(domain_group_name));
#if defined (STAND_ALONE)
			fprintf(stdout, "%s", error_msg.getString());
#else
			tr_error_handler (ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__,
					   error_msg.getString());
#endif
			// error checks are disabled 
			return true;
			break;
		    }

		}
	    }
	
	    if (status == false) return status;
    
	    // get the LCM for all the domain ratios
	    int val1, val2 = -1;
	    int lcm = -1;
	    std::vector<int>::iterator domain_ratio_iter = domain_ratios.begin();
	    val1 = *domain_ratio_iter;
	    domain_ratio_iter++;
	    for (; domain_ratio_iter != domain_ratios.end(); domain_ratio_iter++) {
		val2 = *domain_ratio_iter;
		lcm = boost::integer::lcm(val1, val2);
		val1 = lcm;
	    }

	    // get vector per frame for each domain
	    std::vector<int> vector_count_per_frame;
	    for (domain_ratio_iter = domain_ratios.begin(); domain_ratio_iter != domain_ratios.end(); domain_ratio_iter++) {
		int domain_ratio = *domain_ratio_iter;
		int vec_count_frame = lcm/domain_ratio;
		vector_count_per_frame.push_back(vec_count_frame);
	    }

	    // now validate that each domain has the same wftrefid for each frame and verify each domain ends at
	    // a frame boundray and each domain has the same number of frames.

	    int global_num_frames = 0;
	    int num_vectors = 0;
	    for (dindex = 0; dindex < num_domains; dindex++) {
		int errors_per_domain  = 0;
		std::vector<int>& wftrefidsv = domain_wftrefs[dindex];
		std::vector<int>& vec_counts = domain_vec_counts[dindex];
		std::vector<int>& wftrefids_per_frame_pat = wftrefids_per_frame[dindex];
		num_vectors = wftrefidsv.size();
		int* wfrefids = wftrefidsv.data();
		int vec_index = 0;
		int frame_wftrefid = -1;
		int vec_offset = 0;
		int domain_num_frames = 0;
		int vec_count_frame = vector_count_per_frame[dindex];
		int frame_start_vec = -1;
		
		while (vec_index < num_vectors && errors_per_domain < 10) {
		    int current_count = 0;
		    for (vec_offset = 0; current_count < vec_count_frame  && vec_index+vec_offset < num_vectors && errors_per_domain < 10; vec_offset++) {
			if (current_count == 0) {
			    frame_wftrefid = wfrefids[vec_index + vec_offset];  // get the wftrefid of the first vector of frame.
			    frame_start_vec = vec_index + vec_offset;
			}
			else {
			    int current_wftrefid = wfrefids[vec_index + vec_offset];
			    if (current_wftrefid != frame_wftrefid) {
				EV_String error_msg;
				int domain_index = GetDomainGroupDomainIndex(domain_group_index, dindex);
				const char* domain_name = GetDomainName(domain_index);
				int frame_start_line = 0;
				int error_line = 0;

				PatternLV* sourcelv = GetGenericPatternLVI(domain_index);
				if (sourcelv != NULL) {
				   /*int istatus =*/ sourcelv->GetEVOLineNumber(frame_start_vec, frame_start_line);
				   /*istatus =*/ sourcelv->GetEVOLineNumber(vec_index+vec_offset, error_line);
				}

				error_msg.sprintf("The Waveform References changed with-in a frame boundary for Domain %s in frame # %d, in the DomainGroup %s. \n"
						  "The start of the frame is at vector %d, line %d, and the current vector is %d, line %d. These vectors"
						  " contain different WaveformReferences\n",   EV_NS(domain_name), domain_num_frames+1,  EV_NS(domain_group_name),
						  frame_start_vec, frame_start_line, vec_index+vec_offset, error_line);
#if defined (STAND_ALONE)
				fprintf(stdout, "Error, %s", error_msg.getString());
#else
				tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__,
						   error_msg.getString());
#endif
				
				// error wfref changed with in a frame for for domain %s
				errors_per_domain++;
				status = false;
			    }
			}

			int vec_count = vec_counts[vec_index+vec_offset];
			if (vec_count + current_count > vec_count_frame) {
			    // this repeat extents beyond the end of this frame, add wftrefids  each frame
			    // encompased by the repeat.
			    
			    domain_num_frames++;
			    wftrefids_per_frame_pat.push_back(frame_wftrefid);

			    int counts_remaining_this_frame = vec_count_frame - current_count;
			    int counts_remaing_vec = vec_count - counts_remaining_this_frame;
			    int num_extra_frame_starts = ((counts_remaing_vec-1)/vec_count_frame);
			    for (int ext_index = 0; ext_index < num_extra_frame_starts; ext_index++) {
				wftrefids_per_frame_pat.push_back(frame_wftrefid);
				domain_num_frames++;
			    }

			    current_count = counts_remaing_vec % vec_count_frame;
			    if (current_count == 0 && vec_index+vec_offset+1 < num_vectors) {
				wftrefids_per_frame_pat.push_back(frame_wftrefid);
				domain_num_frames++;
			    }
			}
			else
			    current_count += vec_count;
		    }

		    if ((current_count % vec_count_frame) != 0 && errors_per_domain < 10) {
			// pattern ended before the frame ended
			EV_String error_msg;
			int domain_index = GetDomainGroupDomainIndex(domain_group_index, dindex);
			const char* domain_name = GetDomainName(domain_index);
			error_msg.sprintf("The pattern for Domain %s ended with an incomplete frame for DomainGroup %s. \n"
					  "The frame should have contained %d cycle(s), but it only had %d cycle(s)\n",
					  EV_NS(domain_name), EV_NS(domain_group_name), vec_count_frame, current_count);
#if defined (STAND_ALONE)
		    fprintf(stdout, "Error, %s", error_msg.getString());
#else
			tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__,
					   error_msg.getString());
#endif
			errors_per_domain++;
			status = false;
			break;
		    }

		    // we are at the end of a frame, increment the number of frames and add the frame wftrefid
		    // to the list
		    domain_num_frames++;
		    wftrefids_per_frame_pat.push_back(frame_wftrefid);
		    vec_index += vec_offset;
		}

		if (errors_per_domain >= 10) {
		    // aborting checking for domain %s, maximum error limit reached"
		    EV_String error_msg;
		    int domain_index = GetDomainGroupDomainIndex(domain_group_index, dindex);
		    const char* domain_name = GetDomainName(domain_index);
		    error_msg.sprintf("Aborting Domain checks for Domain %s in the DomainGroup %s, maximum number of errors have been displayed. \n",  
				      EV_NS(domain_name), EV_NS(domain_group_name));
#if defined (STAND_ALONE)
		    fprintf(stdout, "%s \n", error_msg.getString());
#else
		    tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__,
				       error_msg.getString());
#endif
		    continue;
		}
		
		if (global_num_frames == 0)
		    global_num_frames = domain_num_frames;
		else if (global_num_frames != domain_num_frames) {
		    // error number of frames is different between domains.
		    EV_String error_msg;
		    int domain_index = GetDomainGroupDomainIndex(domain_group_index, dindex);
		    const char* domain_name = GetDomainName(domain_index);
		    error_msg.sprintf("The number of frames is different between domains in DomainGroup %s. Domain %s has a %d frames and other domains in the group have %d frames \n",  
				      EV_NS(domain_group_name), EV_NS(domain_name), domain_num_frames, global_num_frames);
#if defined (STAND_ALONE)
		    fprintf(stdout, "Error, %s", error_msg.getString());
#else
		    tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__,
				       error_msg.getString());
#endif
		    errors_per_domain++;
		    status = false;
		}
#if defined (STAND_ALONE)
		if (errors_per_domain > 1)
		    fprintf(stdout, "\n");
#endif
		    
	    }

	    if (status == true) {

		// now check to see if the wftrefs_per_frame is the same for each domain
		
		std::vector<int>& ref_wftrefids_per_frame = wftrefids_per_frame[0];
		for (dindex = 1; dindex < num_domains; dindex++) {
		    std::vector<int>& test_wftrefids_per_frame = wftrefids_per_frame[dindex];
		    if (ref_wftrefids_per_frame != test_wftrefids_per_frame) {
			// error wftrefs per frame are not consistant accross domains of tightly coupled Domains
			EV_String error_msg;
			int domain_index = GetDomainGroupDomainIndex(domain_group_index, 0);
			const char* domain_name1 = GetDomainName(domain_index);
			int domain_index2 = GetDomainGroupDomainIndex(domain_group_index, dindex);
			const char* domain_name2 = GetDomainName(domain_index2);
			error_msg.sprintf("DomainGroup %s has different WFTRefs between Domains of the same frame, Domain %s and %s differ. \n",  
					  EV_NS(domain_group_name), EV_NS(domain_name1), EV_NS(domain_name2));
#if defined (STAND_ALONE)
			fprintf(stdout, "Error, %s", error_msg.getString());
#else
			tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__,
					   error_msg.getString());
#endif
			status = false;
		    }
		}		
		
	    }

	    // validate the global labels.  If a label is used in all the domains, it must be on the same frame
	    // in each of the domains.
	    GenericLabelData* generic_labels = GetLabelTable();
	    if (generic_labels != NULL) {
		int num_labels = generic_labels->GetNumLabels();
		for (int label_index = 0; label_index < num_labels; label_index++) {
		    bool label_status =  true;
		    if (generic_labels->IsGlobalLabel(label_index, domain_group_index)) {
			// this label is used in all the domains, now verify it occurs in the same frame
			// for each of the domains.
			int label_frame = -1;
			std::vector<int> domain_to_frame;
			for (int dindex = 0; dindex < num_domains; dindex++) {
			    int domain_index = GetDomainGroupDomainIndex(domain_group_index, dindex);
			    PatternLV* sourcelv = GetGenericPatternLVI(domain_index);
			    if (sourcelv != NULL) {
				TSLabelData& ts_labels = sourcelv->GetLabelTable();
				int label_count = ts_labels.GetLabelCount(label_index, EVL_UseAsStart);
				int domain_frame = (label_count / vector_count_per_frame[domain_index]) + 1;
				domain_to_frame.push_back(domain_frame);
				if (label_frame == -1)
				    label_frame = domain_frame;
				else if (label_frame != domain_frame) {
				    // global label with on different frames.
				    label_status = false;
				    status = false;
				}
			    }
			    
			}

			if (label_status == false) {
			    // label is not of the same frames, create the error message
			    const char*  label_name = generic_labels->GetLabelName(label_index);
			    EV_String error_msg;
			    error_msg.sprintf("Label %s is contained in all domains, but  is on different frame boundaries. \n"
					      "Global labels must be on the same frame in each domain\n", label_name);
			    
			    for (int domain_index = 0; domain_index < num_domains; domain_index++) {
				const char* domain_name = GetDomainName(domain_index);
				error_msg.concatSprintf("  Domain %s : frame %d \n", domain_name, domain_to_frame[domain_index]);
			    }

			    
#if defined (STAND_ALONE)
			    fprintf(stdout, "\nError, %s \n", error_msg.getString());
#else
			    tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__,
					       error_msg.getString());
#endif
			    
			}
		    }
		}
	    }

	}
    }
    return status;
}







//-------------------------------------------------------------------------------------------------
// This method checks to make sure the WFTRefs used in the domains for one domain group are
// multually exclusive of the WFTRefs used in the domains of a different DomainGroup.  The method
// will give an error message if any problems are found and the return status will be false.
//-------------------------------------------------------------------------------------------------
bool EVO_TIPattern::
ValidateLooselyCoupledDomains()
{
    bool valid_domain_groups = true;
    int num_domain_groups = GetNumDomainGroups();
    if (num_domain_groups > 1) {
	int domain_index = 0;
	int domain_group_index = 0;
	int dindex =0;
	std::vector< std::set<int> > domain_wftrefs;
	domain_wftrefs.resize(num_domain_groups);
	for (domain_group_index = 0; domain_group_index < num_domain_groups; domain_group_index++) {
	    std::set<int>& wftrefset = domain_wftrefs[domain_group_index];
	    int num_domains =  GetNumDomainGroupDomains(domain_group_index);
	    if (num_domains > 0) {
		for (dindex = 0; dindex < num_domains; dindex++) {
		    int domain_index = GetDomainGroupDomainIndex(domain_group_index, dindex);
		    PatternLV* sourcelv = GetGenericPatternLVI(domain_index); 
		    if (sourcelv != NULL) {
#if defined(STAND_ALONE)
			std::set<int>::iterator patwftrefid_iter;
			std::set<int>& patwftrefids = sourcelv->GetWFTRefids();
			for (patwftrefid_iter = patwftrefids.begin(); patwftrefid_iter != patwftrefids.end(); patwftrefid_iter++) {
			    int wftrefid = *patwftrefid_iter;
			    wftrefset.insert(wftrefid);
			}
			    
#else
			const EV_WFTidArray& wftidsArr = sourcelv->GetWFTidArray();
			int num_wftids = wftidsArr.LargestDefined()+1;
			EV_WFTid* wftids = wftidsArr.GetArray();
			for (int wftid_index = 0; wftid_index < num_wftids; wftid_index++) {
			    const char* wftref = wftids[wftid_index].GetName();
			    WFTRefID wftrefid(wftref);
			    int wftrefidv =  (int)wftrefid;
			    wftrefset.insert(wftrefidv);
			}
#endif


		    }
		}
	    }
	}

	std::set<int>& testset = domain_wftrefs[0];
	const char* domain_group_name1 = GetDomainGroupName(0);
	for (domain_group_index = 1; domain_group_index < num_domain_groups; domain_group_index++) {
	    const char* domain_group_name2 = GetDomainGroupName(domain_group_index);
	    std::set<int>& wftrefset = domain_wftrefs[domain_group_index];

	    std::set<int> intersection;  // Destination of intersect
	    std::set_intersection(testset.begin(), testset.end(), wftrefset.begin(), wftrefset.end(), std::inserter(intersection, intersection.end()));
	    if (intersection.size() > 0) {
		valid_domain_groups = false;

		EV_String error_msg;
		error_msg.sprintf("DomainGroup %s has the same WFTRefs as DomainGroup %s, WFTRefs need to be mutually exlusive between DomainGroups\n. The following WFTRefs are the same: ",  
				  EV_NS(domain_group_name1), EV_NS(domain_group_name2));

		std::set<int>::iterator wftset_iter;
		int windex = 0;
		for (wftset_iter = intersection.begin(); wftset_iter != intersection.end(); wftset_iter++) {
		    int wftrefidv = *wftset_iter;
		    WFTRefID wftrefobj(wftrefidv);
		    const char* wftrefname = wftrefobj.GetWFTRefName();
		    if (windex >0)
			error_msg.concat(", ");
		    error_msg.concat(EV_NS(wftrefname));
		    windex++;
		}

		tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__,
				   error_msg.getString());

	    }
	    
	}
	
	
    }
    return valid_domain_groups;
}



//-------------------------------------------------------------------------------------------------
// Validates the pins for all the domains in the pattern are multually exclusive.  The method
// will give an error message if any problems are found and the return status will be false.
//-------------------------------------------------------------------------------------------------
bool EVO_TIPattern::
ValidateDomainPins()
{
    bool pins_valid = true;
    int num_domains = GetNumDomains();

    for (int start_domin_index = 0; start_domin_index < num_domains -1; start_domin_index++) {
	
	PatternLV* sourcelv1 = GetGenericPatternLVI(start_domin_index); 
	for (int domain_index = start_domin_index+1; domain_index < num_domains; domain_index++) {
	    PatternLV* sourcelv2 = GetGenericPatternLVI(domain_index); 
	    if (sourcelv1 != NULL  && sourcelv2 != NULL) {
		EV_Pgid pins1 = sourcelv1->GetLVPins();
		EV_Pgid pins2 = sourcelv2->GetLVPins();
		if (pins1.HasIntersection(pins2)) {
		    pins_valid = false;

		    EV_String error_msg;
		    const char* domain_name1 = GetDomainName(start_domin_index);
		    const char* domain_name2 = GetDomainName(domain_index);
		    
		    error_msg.sprintf("Domain %s has overlapping pins with Domain %s, the pins that are the same are: ",  
				      EV_NS(domain_name1), EV_NS(domain_name2));
		    
		    int num_pins = 0;
		    int* pin_list = pins1.GetPinList(num_pins);
		    int dup_pin_index = 0;
		    for (int pin_index = 0; pin_index < num_pins; pin_index++) {
			int pin = pin_list[pin_index];
			if (pins2.ElementOf(pin) == TRUE) {
			    EV_Pgid pin_pgid(pin);
			    const char* pin_name = pin_pgid.GetName();
			    if (dup_pin_index > 0)
				error_msg.concat(", ");
			    error_msg.concat(EV_NS(pin_name));
			    dup_pin_index++;
			}
		    }

		    tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__,
				       error_msg.getString());
		    
		}
	    }
	}
    }
    return pins_valid;
}


//-------------------------------------------------------------------------------------------------------
// Updates the value for the SendPipeline. This value is based on the largest value for all digital
// types that are in the PinUsage statement. This is computed at pattern compile time and saved in
// the upf file.
//-------------------------------------------------------------------------------------------------------
void EVO_TIPattern::
UpdateSendPipeline(int32 sendPipeline)
{
    if (sendPipeline > SystemSendPipeline)
	SystemSendPipeline = sendPipeline;
}

//-------------------------------------------------------------------------------------------------------
// Updates the value for the MatchPipeline. This value is based on the largest value for all digital
// types that are in the PinUsage statement. This is computed at pattern compile time and saved in
// the upf file.
//-------------------------------------------------------------------------------------------------------
void EVO_TIPattern::
UpdateMatchPipeline(int32 matchPipeline)
{
    if (matchPipeline > SystemMatchPipeline)
	SystemMatchPipeline = matchPipeline;
}


//-------------------------------------------------------------------------------------------------------
// Returns the maximum value for the SendPipleline for all installed digital types. This will
// need to be modified when multiple digital types in the tester. UOP
//-------------------------------------------------------------------------------------------------------
int32 EVO_TIPattern::
GetSystemSendPipeline()
{
    return SystemSendPipeline;
}

//-------------------------------------------------------------------------------------------------------
// Returns the maximum value for the MatchPipleline for all installed digital types. This will
// need to be modified when multiple digital types in the tester. UOP
//-------------------------------------------------------------------------------------------------------
int32 EVO_TIPattern::
GetSystemMatchPipeline()
{
    return SystemMatchPipeline;
}


//-------------------------------------------------------------------------------------------------
// Initializes PatternLVs required and hooks up the TranslationObjs.
//-------------------------------------------------------------------------------------------------
int EVO_TIPattern::
TranslateGenericPattern()

{
    int status = 0;
#if defined(STAND_ALONE) || defined(PHASE_EXEC_LIB)

    TranslationStatus = UTL_PatternTranslationOK;
    PatternLV* generic_pat = GetGenericPatternLVI();
    if (generic_pat == NULL) return -1;

    generic_pat->SetupTranslation(LV_CompleteTranslation);

    IncTranslationCount();

    // Scan pattern needs to translate micro instruction and PatternLVOA
	// Send message down to driver layer for request to initialize PatternLVs
	// and hook up the TranslationObjs to get ready for this translation.  Ultimately this
	// is accomplished by the driver making calls back up to TIPattern::SetupGenericTranslation
	// and then returning down to driver layer before returning back to here. 
    UTL_PatternTask(UTL_SetupPatternTranslation, TIPatternID); 

    bool pin_status = true;
    bool tight_status = true;
    bool loose_status = true;
    int num_domains = GetNumDomains();
    if (TranslationStatus != UTL_PatternTranslationError) {
	if (TranslationStatus == UTL_PatternTranslationRequired) {
	    if (num_domains > 1 ) {
		generic_pat->SetFileOpenMode(EVf_Update);
		
		EnableFlexFileSharing();
		
		pin_status = ValidateDomainPins();
		if (pin_status == false)
		    TranslationStatus = UTL_PatternTranslationError;
		else {
		    tight_status = ValidateTightlyCoupledDomains();
		    if (tight_status == false)
			TranslationStatus = UTL_PatternTranslationError;
		    else {
			loose_status = ValidateLooselyCoupledDomains();
			if (loose_status == false)
			    TranslationStatus = UTL_PatternTranslationError;
		    }
		}

#if !defined(STAND_ALONE)
                // close the flex file to prevent memory leaks, sharing was enabled to
                // Validate MTD patterns. The file opens are ReadOnly, this means all the
                // Tocs are not read into the flexfile object. Need to close the file before
                // Translating, so the OpenFlexFile(UpdateMode) method will read all the Tocs
                // into the object. This is needed so RemovePatternLV will work correctly.
                EVf_FlexFile *fileptr = EVO_TIPattern::GetSharedFlexFile();
                if (fileptr != NULL) {
                    fileptr->CloseFile();                         
                    delete fileptr;                               
                }
                DisableFlexFileSharing ();
#endif // !defined(STAND_ALONE)


                if (TranslationStatus == UTL_PatternTranslationError) {
                    // MTD validation error has happened, clean up the instrument specific objects
#if defined(STAND_ALONE)
                    // tell the instrument specific Pattern objects to be destructed (and instrument specific PatternLV objects)
                    UTL_PatternTask(UTL_DestructPattern, TIPatternID);
#else            
                    // close the session for the destination PatternLV objects.
                    int num_domains = load_variations.GetSize();
                    for (int domain_index = 0; domain_index < num_domains; domain_index++) {
                        LVEntryRecArray* load_variation_array_ptr = load_variations[domain_index].dref();
                        if (load_variation_array_ptr != NULL) {
                            LVEntryRecArray& load_variation = *load_variation_array_ptr;
                            int num_data_ratios = load_variation.LargestDefined() +1;
                            for (int data_ratio =1; data_ratio < num_data_ratios; data_ratio++)	{
                                int num_instances = load_variation[data_ratio].LargestDefined() +1;
                                for (int instance = 0; instance < num_instances; instance++)   {
                                    LVEntryRec* lv_rec = load_variation[data_ratio][instance].dref();
                                    if (lv_rec != NULL) {
                                        PatternLV* load_var = lv_rec->GetLVPtr().dref();
                                        if (load_var != NULL)
                                            load_var->CloseSession();
                                    }
                                }
                            }
                        }
                    }

                    std::string patternName(EV_NS(GetName()));
                    std::string error_msg = "Cannot translate pattern ";
                    error_msg += patternName;
                    error_msg += ". The Multi-Time-Domain validation checks of the pattern failed. Check the advisory error message(s) for details of the problem";
                    tr_error_handler(ERR_SEVERE, PATTERN_LV, ERR_TR, "ERROR_1_STR", 0,  __FILE__, __LINE__,
                                     error_msg.c_str());
 
#endif // defined(STAND_ALONE)
                }
	    }
	}
    }

    if (TranslationStatus != UTL_PatternTranslationError) {
	if (TranslationStatus == UTL_PatternTranslationRequired) {
	    // Send message to driver layer to initialize translation objects, open session
	    // RecreateLV, etc.

	    if (generic_pat != NULL) {

#if defined(PHASE_EXEC_LIB)                
                // check to see if there are digital types in the PinUsage that will not be translated and 
                // give the user a warning message about the translation
                EVP_PinSupportData* pin_usage_support_obj = generic_pat->GetPinSupportData();
                int numPinUsages = (pin_usage_support_obj != NULL) ? pin_usage_support_obj->GetNumPinUsages() : 0;
                std::string notTranslated;
                int numNotTranslated = 0;
                for (int pinUsageIndex = 0; pinUsageIndex < numPinUsages; pinUsageIndex++) {
                    int digidv = pin_usage_support_obj->GetPinUsageDigitalTypeId(pinUsageIndex);
                    if (digidv >= 0) {
                        EVP_DigitalId digId(digidv);
                        if (digId.IsInstalled() == false) {
                            const char* digIdName = pin_usage_support_obj->GetPinUsageDigitalType(pinUsageIndex);
                            if (digIdName != NULL) {
                                if (numNotTranslated > 0) 
                                    notTranslated += ", ";
                                notTranslated += digIdName;
                                numNotTranslated++;
                            }
                        }
                    }
                }
                if (numNotTranslated > 0) {
                    std::string patternName(EV_NS(GetName()));
                    std::string error_msg = "Compiling pattern ";
                    error_msg += patternName;
                    error_msg += ". The following digital types will not be compiled: ";
                    error_msg += notTranslated;
                    error_msg += ". To compile all digital types save the pattern and then use the PatternSetup tool to recompile it.";
                    tr_error_handler(ERR_ADVISORY, PATTERN_LV, ERR_TR, "ERROR_1_STR", 0,  __FILE__, __LINE__,
                                     error_msg.c_str());
                }
#endif // defined(PHASE_EXEC_LIB)                
 
		generic_pat->SetFileOpenMode(EVf_Update);
		EnableFlexFileSharing();

		TranslationStatus = UTL_PatternTranslationOK;
		UTL_PatternTask(UTL_TranslatePattern, TIPatternID);
		ParallelTranslationComplete();
		Flags.p.PatternTranslateState = LV_TranslationDone;
		DisableFlexFileSharing();
		
		if (TranslationStatus == UTL_PatternTranslationError) {
		    // translation error remove the pattern file
#if defined(STAND_ALONE)
		    if (generic_pat != NULL) {
			// close thw workspace etc. to prevent memory leaks
			generic_pat->CloseSession();
			generic_pat->RemovePatternFile(".upf");
		    }
#endif // defined(STAND_ALONE)
		    status = -1;
		}
		else {
		    // translation was required and status is OK
		    status = 1;
#if defined(STAND_ALONE)
		    // if in stand alone close the source ws which was opened in random mode.
		    // this will remove some memory leaks in upc.
                    int num_domains = GetNumDomains();
                    for (int domainIndex = 0; domainIndex < num_domains; domainIndex++) {
                        PatternLV* source_pat = GetGenericPatternLVI(domainIndex);
                        source_pat->CloseSession();
                    }
#endif // defined(STAND_ALONE)
		}
	    }
	    else
		status = -1;
	}
	else {
	    Flags.p.PatternTranslateState = LV_TranslationDone;
	}
    }
    else {
	// translation error remove the pattern file
	
	// close file, translation error, prevent memory leaks when error occurs.
	if (FlexFileShared()) {
	    // close the flex file to prevent memory leaks when a error in translation occurs.
	    EVf_FlexFile *fileptr = EVO_TIPattern::GetSharedFlexFile();
	    if (fileptr != NULL) {
		fileptr->CloseFile();                         
		delete fileptr;                               
	    }
	    DisableFlexFileSharing ();
	}

#if defined(STAND_ALONE)
	if (generic_pat != NULL) {

	    generic_pat->RemovePatternFile(".upf");
	}
#endif // defined(STAND_ALONE)
	status = -1;
    }


#endif // defined(STAND_ALONE) || defined(PHASE_EXEC_LIB)
  return status;
}


//****************************************************************************/
//  Define the pattern pins for the specified PatternLV object.
//****************************************************************************/
vector<int> EVO_TIPattern::
GetPinUsageSlicePins(const UTLDigitalSlice& digSlice,  int digital_type, int* pin_usage, int max_pin_usage_pin)

{
#if !defined(STAND_ALONE)   
    EV_Cpgid tcpgid(cpgid);
    EVP_PatternGroup* pat_group = tcpgid.GetPatternGroup();
#else
    // for pattern compile the slice pins data is in PatternGroup[0]
    EVP_PatternGroup* pat_group = SAC_TestProg::GetPatternGroup(0);
#endif // defined(STAND_ALONE)   

    int digital_type_bit = 1 << digital_type;
    vector<int> slice_pins = pat_group->GetDigitalSlicePins(digSlice);
    vector<int>::iterator pin_it = slice_pins.begin();
    while (pin_it != slice_pins.end()) {
	int pin_pgid = *pin_it;
	if (pin_pgid <= max_pin_usage_pin) {
	    int digital_usage = pin_usage[pin_pgid];
	    if ((digital_usage & digital_type_bit) == 0) {
		// this pin is not used for the digital type we are compiling against, remove the
		// pin for the list
		slice_pins.erase(pin_it);
		pin_it = slice_pins.begin();
	    }
	    else
		pin_it++;
	}
        else {
            // this pin is in the NameSpace but not part of this pattern.
            // remove the pin for the list
            slice_pins.erase(pin_it);
            pin_it = slice_pins.begin();
        }
    }
    return slice_pins;
}

#if defined (PHASE_EXEC_LIB) || defined(STAND_ALONE)

 
//****************************************************************************/
//  This method is called from the driver layer. 
//  Create PatternLV objects and the translation objects that are needed
//  and generate a translation object id which gets passed back.
//****************************************************************************/
UTL_PatternTranslationStatus EVO_TIPattern::
SetupGenericTranslation (const UTLDigitalSlice& digSlice, 
			 const std::vector<UTLPatternType>& pattern_types,
			 bool translate_vector_aliases,
			 bool& initial_translation,
			 int& translation_id)

{
   translation_id = -1;  // stores translation object ids 
   UTL_PatternTranslationStatus Tstatus = UTL_PatternTranslationOK;  // no translation required
   initial_translation = false;
   
   int numdestlvs = pattern_types.size();

   int domainid = digSlice.GetDomainId();
   int domain_index = GetDomainIndex(domainid);
   PatternLV* translv = NULL;
   PatternErrorObject* error_ptr = (PatternErrorObject*) GetErrorObject();
#if !defined(STAND_ALONE)
   EV_Cpgid lcpgid = GetCpgid();
#else
   EV_Cpgid lcpgid(0);
#endif // !defined(STAND_ALONE)
   
   //UDIG HELP, this will be changed when the interface passes a vector of UTLPatternType objects, as defined
   // in the new  UTLPatternSupport object.
   int data_ratio  = pattern_types[0].GetDataRatio();
   
   // set the exec mode to normal, this is the execmode that is created
   // by translating the Generic patterns, which have the execmode of
   // EVP_ExecuteSource
   EVP_DigitalId digtype = EVP_DigitalId(pattern_types[0].GetDigitalTypeId());
   
   
   PatternLV* sourcelv = GetGenericPatternLVI(domain_index);
   if (sourcelv == NULL)
       return UTL_PatternTranslationError;

 
   if (sourcelv->GetNumInvalidVectors() > 0 && sourcelv->GetTranslationType() == LV_CompleteTranslation) {
        ostringstream errMsg;
        errMsg << "Error, cannot execute the pattern " << EV_NS(GetName())
               << " because it contains empty vectors";
	if (sourcelv->GetTranslationVec() == -1) 
	    UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str());
	return UTL_PatternTranslationError;
   }

#if defined(PHASE_EXEC_LIB)  
   if (sourcelv->GetRemoveMicroCacheFlag() == true) {
       // the micro=instruction cache is dirty remove it before doing the translation
       EVP_MicroInstDataManager::Instance()->RemoveMicroInstTable(sourcelv->GetPatternLVID());
       sourcelv->SetRemoveMicroCacheFlag(false);
   }
#endif

   // get the pattern pins for the translated patternlv object
   EVP_PinSupportData* pin_usage_support_obj = sourcelv->GetPinSupportData();
   vector<int> pat_pins;
   int* pin_usage = NULL;
   if (pin_usage_support_obj != NULL) {
       int max_pin_usage_pin = -1;
       pin_usage =  pin_usage_support_obj->GetPerPinDigitalTypeUsage(max_pin_usage_pin);
       if (max_pin_usage_pin > 0 && pin_usage != NULL) {
	   int digtypev = (int)digtype;
	   pat_pins = GetPinUsageSlicePins(digSlice, digtypev , pin_usage, max_pin_usage_pin);
	   if (pat_pins.size() == 0) 
	       // no translation is required for this digital type because of the pin_usage.
	       return UTL_PatternTranslationOK;
       }
   }
   if (pin_usage == NULL) {
       // cannot create destlv, uanble to get pin usage data.
       // error_ptr->DisplayErrorMsg(0);
       
       Tstatus = UTL_PatternTranslationError;
   }

   
#if !defined(STAND_ALONE)
   if (sourcelv->GetFileOpenMode() == EVf_Create) {
       sourcelv->SaveEpfFile(FALSE);
       sourcelv->CloseSession();
       
       // force the pattern dirty so it will be saved and moved from the /tmp directory
       // back to the original pattern directory.
       //sourcelv->SetFileDirtyBits(LV_PinTypesDirty);
       
   }
#endif // !defined(STAND_ALONE)
   
   if (sourcelv->Pattern_type.GetDataRatio() == EVP_ExecuteSource) {
       PatternLV** destlvs = new PatternLV*[numdestlvs];
       for (int i = 0; i < numdestlvs ; i++) {
	   destlvs[i] = NULL;
       }
       int destlv_index = 0;
       
       // Number of PatternLVs that this pattern is split into
       int num_instances = GetNumPatternLVs(data_ratio, domain_index);
       // Cloned or newly created patterns have no instances of load variations.
       if (num_instances == 0)  {
	   num_instances = numdestlvs;
       }
       boolean needs_translation = FALSE;
       initial_translation = true;
       
#if !defined(STAND_ALONE)
       // Determine whether this is the initial translation which just creates the
       // translated patterns, or if this is a pattern re-translation. If it is a
       // retranslation, the num_instances must be numdestlvs;
       
       if (sourcelv->GetTranslationState() == LV_TranslationNeeded) {  // UOD info is in sourcelv
	   needs_translation = TRUE;
	   Tstatus = UTL_PatternTranslationRequired;   // translation is needed.
       }
       
       
       // Check to see if any of these appropriate pattern type records need re-translating - MSDI check
       for (int inst = 0; inst < num_instances && initial_translation == true; inst++) {
	   LVEntryRec* lv_entry_rec = GetLVEntryRecI(data_ratio, domain_index, inst);
	   if (lv_entry_rec && lv_entry_rec->GetLVPtr().IsNull() == FALSE) {
	       EV_PatternType pattype = lv_entry_rec->GetPatternType();
	       if (pattype.GetDigitalType() != digtype)  continue;
	       initial_translation = false;
	   }
       }
       
       if (initial_translation == false && needs_translation == FALSE) {
	   Tstatus = UTL_PatternTranslationOK;   // no translation is required 
       }
       
#else
       needs_translation = TRUE;
       
#endif // !defined(STAND_ALONE)
       
       if (initial_translation == true || needs_translation == TRUE ) {
	   int local_instance = 0;
	   for (int instance = 0; (instance < numdestlvs); instance++) {
	       PatternLV* patlv = NULL;
	       // Find the entry that we need for this translation.
	       
	       // UDIG help this will be replace when the interface is changed to a vector of UTLPatternTypes
	       EV_PatternType target_pattype ((UTLPatternContent)pattern_types[instance].GetPatternContent(), digtype, data_ratio);
	       
	       int lv_instance = -1;
	       LVEntryRec* lv_entry_rec = FindLVEntryRecI(domain_index, target_pattype, lv_instance);
	       // get the pattern type for this instances, and then create the PatternLV object for it.
	       if (lv_entry_rec)  {
		   
		   EV_PatternType pattype = lv_entry_rec->GetPatternType();
		   // make sure this patternlv is the correct digital type
		   if (pattype.GetDigitalType() != digtype)  continue;
		   
		   // Check to see if the patternlv already exists. This will be the case if the pattern
		   // is an SVM pattern. 
		   if (lv_entry_rec->GetLVPtr().IsNull())  {
		       
		       // create the PatternLV object
		       patlv = AddLoadVariationI(EVf_ReadOnly, domain_index, pattype, lcpgid, lv_instance);
		       if (patlv == NULL)  {
			   delete[] destlvs;
			   error_ptr->DisplayErrorMsg(0);
			   return UTL_PatternTranslationError;
		       }
		       // If source is dirty then we had a pattern tool edit of the pattern.  If SetupComplete is false
		       // then the patterns aren't loaded yet.  We don't want to set the translation state 
		       // so that we have a hope of getting a partial translation when the user does hit Start.
		       // Otherwise we're guaranteed a full translation in this situation.
		       if (sourcelv->PatternDirty() && (Flags.p.SetupComplete == TRUE)) { 
			   patlv->SetTranslationState(LV_TranslationNeeded);
		       }
		   }
		   else {
		       // this PatternLV object already exists - get the pointer to it.
		       patlv = lv_entry_rec->GetLVPtr().dref();
		   }
	       }
	       else if ((initial_translation == false) || (needs_translation == TRUE)) {
		   // Didn't find this pattern content type of record 
		   UTLPatternContent patcontent = (UTLPatternContent)pattern_types[instance].GetPatternContent();
		   
		   EV_PatternType pattype (patcontent, digtype, data_ratio);
		   // An entry record does not exist for this pattern type. We need to create a new patternlv and
		   // then translate it to source load variation to create the new pattern type.
		   patlv = AddLoadVariationI(EVf_Create, domain_index, pattype, lcpgid, -1);
		   if (patlv == NULL)  {
		       delete[] destlvs;
		       error_ptr->DisplayErrorMsg(0);
		       return UTL_PatternTranslationError;
		   }
		   else {  // Define pins
		       patlv->DefinePins(pat_pins);
		   }
	       }
	       
	       
	       if (patlv != NULL && translate_vector_aliases == FALSE)
		   patlv->SetIndirectDataFlag();
	       
	       
	       // Add the PatternLV to the list of DestLVs.  This is no longer tied to index 0 = cpm and index 1 = dpm.
	       destlvs[local_instance] = patlv;
	       if (patlv != NULL) {
		   patlv->SetTranslateVectorAliasesFlag(translate_vector_aliases);
		   EV_TranslationState transl_state = patlv->GetTranslationState();
		   if (transl_state == LV_TranslationNeeded) {
		       Tstatus = UTL_PatternTranslationRequired;  //  needs translation.
		       SetTranslationErrorFlag(false);
		   }
		   patlv->SetTranslationStatus(LV_TranslationOk); 
	       }
	       local_instance++;
	       
	   }
	   
	   
	   // check to see if the translation object has already been created, if it has 
	   // then update the contents with the new source lvs and destlvs
	   EV_PatternType pattype (UTL_END_PATTERN_CONTENT_TYPES, digtype, data_ratio);
	   TranslationObj* transobj = GetTranslationObj(pattype, domain_index);
	   if (transobj)  {
	       transobj->SetupTranslation(sourcelv, numdestlvs, destlvs);
	       translation_id = transobj->GetTranslationObjID();
	   }
	   else {
	       // now create the translation object for splitting the Generic pattern
	       // into multiple SVM patterns.  Save off the translation object id.
	       translation_id = CreateTranslationObj (sourcelv, numdestlvs, destlvs);
	   }
       }
       delete[] destlvs;   
   }

 Flags.p.SetupComplete = TRUE;
 return Tstatus;
}


//-------------------------------------------------------------------------------------------------
// Updates the TranslationStatus for the currentl translation. This method is called by each
// of the digital types to update the status of their UTL_SetupPatternTranslation or UTL_TranslatePattern
// method calls. The method will merge the status from all the digitial types to determine if
// a translation is required or an error has occured.
//-------------------------------------------------------------------------------------------------
void EVO_TIPattern::
SetTranslationStatus(UTL_PatternTranslationStatus status)
{
    if (status == UTL_PatternTranslationError)
	// errors always overwrite the TranslationStatus
	TranslationStatus = UTL_PatternTranslationError;
    else if (TranslationStatus == UTL_PatternTranslationOK && status == UTL_PatternTranslationRequired)
        // only update the status to UTL_PatternTranslationRequired if TranslationStatus currently UTL_PatternTranslationOK
	TranslationStatus = UTL_PatternTranslationRequired;
}


#endif // defined (PHASE_EXEC_LIB) || defined(STAND_ALONE)


#if !defined(STAND_ALONE)


//-------------------------------------------------------------------------------------------------------
// Returns a pointer to a WFTIdReqArray which contains the wftid requirements for
// the generic pattern contained in this TIPattern object.
//-------------------------------------------------------------------------------------------------------
EV_WFTidReqArray* EVO_TIPattern::
GetGenericWFTReqArray()
{
  int data_ratio = 1;

  int num_domains = GetNumDomains();
  for (int di = 0; di < num_domains; di++) {

  // get the GenericPattern source PatternLV, all the cells are defined in the
  // generic source pattern. When HFM is implemented for Generic patterns this
  // method will need to be modified to merge the wftid lists from all the HFM
  // PatternLVs.
     PatternLV* source_pat = GetGenericPatternLVI(di);
     if (source_pat != NULL) {
       EV_WFTidArray& wftid_array = (EV_WFTidArray&)source_pat->GetWFTidArray();
       WftidReqs.AddArray(wftid_array);	// HELP - what is needed for multiple data ratios?
     }
  }
  return &WftidReqs;
}


//-------------------------------------------------------------------------------------------------
// Returns TRUE if the PatternLV at the specified segment index is dirty.
//-------------------------------------------------------------------------------------------------
int EVO_TIPattern::  
PatternSegmentDirty()
{
  int dirty = FALSE;

  int num_domains = GetNumDomains();
  for (int domain_index = 0; domain_index < num_domains && dirty == FALSE; domain_index++) {
      PatternLV* sourcelv = NULL;
      sourcelv = GetGenericPatternLVI(domain_index);
      if (sourcelv)
	  dirty = sourcelv->PatternDirty();
  }

  return dirty;
}


//-------------------------------------------------------------------------------------------------
// Returns TRUE if the PatternLV at the SaveSegmentID is dirty. This method is
// only called by SavePattern after the SaveSegmentID has been set.
//-------------------------------------------------------------------------------------------------
int EVO_TIPattern::
PatternSegmentUpdateRequired()
{

  int update_required = FALSE;
  PatternLV* sourcelv = NULL; 
  int num_domains = GetNumDomains();
  for (int domain_index = 0; domain_index < num_domains && update_required == FALSE; domain_index++) {
      PatternLV* sourcelv = NULL;
      sourcelv = GetGenericPatternLVI(domain_index);
      if (sourcelv)
	  update_required = sourcelv->FileUpdateRequired();
  }

  if (update_required) {
    int translation_status = Translate();
    if (translation_status != 0) {
      update_required = FALSE;
 
      EV_String error_msg;
      error_msg.sprintf("Unable to save pattern %s, the pattern translation had errors. \n",  EV_NS(GetName()));
      tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__,
			 error_msg.getString());
    }
  }

  return update_required;
}



//****************************************************************************/
//*  TranslateVector - This method is called by the source LV to cause a     */
//*                   partial pattern translation to be done to the         */
//*                   translated patterns that are in use by this TIPattern */
//****************************************************************************/
int EVO_TIPattern::
TranslateVector(UTL_TranslationType type, int loc, int segmentid)

{
    int status = 0;

#if defined(PHASE_EXEC_LIB)

  SetParialTranslationError(FALSE);
  if (TranslationStatus == UTL_PatternTranslationRequired) 
      // already a pending full translation
      return status;

  SetPatternLoadRequiredFlag(true);

  int segment_index = GetSegmentIndex(segmentid);
  if (segment_index == -1) return -1;

  TranslationStatus = UTL_PatternTranslationOK;
  PatternLV* generic_pat = GetGenericPatternLV(segmentid);
  generic_pat->SetupTranslation(type, loc);
  UTL_PatternTask(UTL_SetupPatternTranslation, TIPatternID); 

  if (TranslationStatus == UTL_PatternTranslationRequired || TranslationStatus == UTL_PatternTranslationError) {
      // Setup the partial translations.

      if (TranslationStatus != UTL_PatternTranslationError)
	  SetPatternTranslateState(LV_TranslationInProgress);
      
      TranslationObj2dArray* translation_objs_ptr = GetTranslationObjsForDomain(segment_index);
      if (translation_objs_ptr != NULL) {
	  TranslationObj2dArray& translation_obj = *translation_objs_ptr;
	  int num_data_ratios = translation_obj.LargestDefined() +1;
	  for (int data_ratio = 1; data_ratio < num_data_ratios; data_ratio++) {
	      
	      int num_trans_objs =  translation_obj[data_ratio].LargestDefined() +1;
	      for (int trans_index = 0; trans_index < num_trans_objs; trans_index++) {
		  TranslationObj* trans_obj = translation_obj[data_ratio][trans_index].dref();
		  if (trans_obj == NULL ) continue;
		  
		  if (type == LV_PatternVecData) {
		      // check to see if the dirty pins are part of the translation.
		  }
		  
		  
		  // tell the all the DestinationLVs which type of translation is needed.
		  int num_destlvs = trans_obj->GetNumDestLVs();
		  for (int lvindex = 0; lvindex < num_destlvs; lvindex++) {
		      PatternLV* destlv = trans_obj->GetDestLV(lvindex);
		      if (destlv) {
			  status =  destlv->OpenSession(EV_WS_RANDOM, FALSE, FALSE, true);
			  if (status == 0) {
			      destlv->SetTranslationState(LV_TranslationInProgress);
			      if (TranslationStatus == UTL_PatternTranslationError) {
				  type = LV_CompleteTranslation;
				  loc = -1;
			      }
			      destlv->SetupTranslation(type, loc);
			      destlv->SetTranslationState(LV_TranslationNeeded);
			  }
		      }
		  }
	      }
	  }
	  
	  if (TranslationStatus != UTL_PatternTranslationError) {
	      TranslationStatus = UTL_PatternTranslationOK;
	      UTL_PatternTask(UTL_TranslatePattern, TIPatternID);
	      Flags.p.PatternTranslateState = LV_TranslationDone;
	  }
	  if (TranslationStatus == UTL_PatternTranslationRequired || TranslationStatus == UTL_PatternTranslationError) {
	      generic_pat->SetTranslationState(LV_TranslationNeeded);
              if (TranslationStatus == UTL_PatternTranslationError)
                  generic_pat->SetTranslationStatus(LV_TranslationError);
	  }
	  
      }
  }

#elif PHASE_EV_LIB



  // BaseSharedObjectPtr temp = *this;
  // send a message to Ev_exec; to execute the translation.

  boolean bstatus = EV_Command(EXEC_GENERIC_PATTERN_TRANSLATE_VEC, *this, (int16)type, (int16)loc, (int16)segmentid);
	  
  {	  
    // release the shared memory semaphore so Ev_exec can get the translation message
    SharedMemory::reverse_lock reverseShmLock;
	  
  // wait for the translation to complete.
  while (Flags.p.PatternTranslateState != LV_TranslationDone) {
     sleep(1);
  }
  }


#endif 



  return status;
}




//****************************************************************************/
//*     DebugDump
//****************************************************************************/
void EVO_TIPattern::
DebugDump__vtl (FILE *file, unsigned int indent, const char* selector) const

{
    CHECK_SEM;

    EV_PWTBase::DebugDump__vtl(file, indent);
    fprintf (file, "\n");
    fprintf (file, "DebugDump of TIPattern '%s', UserID %d\n", GetName(), GetIDNumber());
    fprintf (file, "\n");
    int segmentid = GetSegmentId(0);

    EVO_TIPattern* non_const_ptr = (EVO_TIPattern* const)this;

    char* epfpath = epf_path.dref();
    char* filename = file_name.dref();
    char* evopath = evo_path.dref();
    fprintf (file, "%sFileName = %s\n", EV_NS(Indent(indent+1)), EV_NS(filename));
    fprintf (file, "%sEPF Path = %s\n", EV_NS(Indent(indent+1)), EV_NS(epfpath));
    fprintf (file, "%sEVO Path = %s\n", EV_NS(Indent(indent+1)), EV_NS(evopath));
    fprintf( file, "%sCompress = %s\n", EV_NS(Indent( indent+1)),EV_NS( BooleanName( GetEVOCompress())));
    
    int num_domain_groups = GetNumDomainGroups();
    fprintf( file, "%sNum DomainGroups = %d \n", EV_NS(Indent( indent+1)), num_domain_groups);
    for (int domain_group_index = 0; domain_group_index < num_domain_groups; domain_group_index++) {
	const char* domainGroupName = GetDomainGroupName(domain_group_index);
	int period_ratio = GetDomainGroupPeriodRatio(domain_group_index);
	fprintf(file, "%sDomainGroup[%d] =  %s, PeriodRatio = %d, DomainIndexes = \n", EV_NS(Indent( indent+2)), domain_group_index, EV_NS(domainGroupName), period_ratio);
	int num_domains =  GetNumDomainGroupDomains(domain_group_index);
	for (int dindex = 0; dindex < num_domains; dindex++) {
	    Int2dArray* domain_indexes = ((EVO_TIPattern*)this)->GetDomainGroupDomainIndexes();
	    if (domain_indexes != NULL) {
		int domain_index = (*domain_indexes)[domain_group_index][dindex];
		const char* domain_name = GetDomainName(domain_index);
		fprintf(file, "%sDomainIndex[%d] = %d (%s)\n", EV_NS(Indent( indent+3)), dindex, domain_index, EV_NS(domain_name));
	    }
	    else {
		fprintf(file, "%sDomainIndex[%d] = INVALID GROUP\n", EV_NS(Indent( indent+3)), dindex);
	    }
	}
	fprintf(file, "\n");
    }
    
    
    fprintf (file, "\n");
    fprintf (file, "%sSegmentSetId = %d\n", EV_NS(Indent(indent+1)), GetSegmentSetId());
    
    fprintf(file, "WFTidReqArray DebugDump");
    WftidReqs.DebugDump(file, indent +1);

    int num_domains = GetNumDomains();
    fprintf (file, "%sNumber of Domains = %d\n", EV_NS(Indent(indent+1)), num_domains);
    for (int domain_index = 0; domain_index < num_domains; domain_index++) {
	const char* domain_name = GetDomainName(domain_index);
	int domain_ratio = GetDomainRatio(domain_index);
	int domainid = GetDomainId(domain_index);
	fprintf(file, "%sDomain[%d]  Name  %s, DomainRatio = %d, DomainId = %d \n", EV_NS(Indent(indent+2)), domain_index, EV_NS(domain_name), domain_ratio, domainid);
      }
    fprintf (file, "\n");

    int num_global_labels = GetNumGlobalLabels();
    fprintf (file, "%sNumber Global Labels = %d\n", EV_NS(Indent(indent+1)), num_global_labels);
    for (int label_index = 0; label_index < num_global_labels; label_index++) {
	const char* label_name = GetGlobalLabelName(label_index);
	fprintf(file, "%sGlobalLabel[%d] = %s \n", EV_NS(Indent(indent+2)), label_index, EV_NS(label_name));
    }

    fprintf (file, "\n");

    fprintf( file, "%sFromPat = %s\n", EV_NS(Indent(indent+1)), EV_NS((GetFromPattern() != NULL) ? GetFromPattern()->GetName() : "NULL"));
    fprintf( file, "%sToPat = %s\n", EV_NS(Indent(indent+1)), EV_NS((GetToPattern() != NULL) ? GetToPattern()->GetName() : "NULL"));
    fprintf( file, "%sPmid = %d\n", EV_NS(Indent(indent+1)), GetPmid());
    fprintf( file, "%sTransactionCount = %d\n", EV_NS(Indent(indent+1)), TransactionCount);
    fprintf( file, "%sTranslationCount = %d\n", EV_NS(Indent(indent+1)), TranslationCount);
    fprintf( file, "%sPatternPinsPgid = %d\n", EV_NS(Indent(indent+1)), PatternPinsPgid);

    fprintf( file, "%sMatchPipeline = %d\n", EV_NS(Indent(indent+1)), SystemMatchPipeline);
    fprintf( file, "%sSendPipeline = %d\n", EV_NS(Indent(indent+1)), SystemSendPipeline);

    fprintf (file, "%sDomain PatternLVs, selector = %s \n", EV_NS(Indent(indent+1)), EV_NS(selector));
    for (int domain_index = 0; domain_index < num_domains; domain_index++) {
	const char* domain_name = GetDomainName(domain_index);
	fprintf (file, "%sDomains Data[%d] (%s) \n", EV_NS(Indent(indent+1)), domain_index, EV_NS(domain_name));
	LVEntryRecArray* load_variation_ptr = load_variations[domain_index].dref();
	if (load_variation_ptr != NULL) {
	    LVEntryRecArray& load_variation = *load_variation_ptr;
	    int num_data_ratios = load_variation.LargestDefined() +1;

	    fprintf (file, "%sNumber of LVEntrys  = %d, selector = %s \n", EV_NS(Indent(indent+2)), num_data_ratios, EV_NS(selector));
	    fprintf (file, "%sLVEntry Recs:\n", EV_NS(Indent(indent+2)));
	    fprintf (file, "\n");
	    for (int index = 0; index < num_data_ratios; index++) {
		int num_instances = load_variation[index].LargestDefined()+1;
		for (int instance = 0; instance < num_instances; instance++) {
		    
		    LVEntryRec *lvr = load_variation[index][instance].dref();
		    if (lvr != NULL) {
			fprintf (file,"%sload variation[%d][%d] entry rec = \n", EV_NS(Indent(indent+2)), index, instance);
			fprintf (file,"%sPat_type = %d \n", EV_NS(Indent(indent+3)), lvr->GetPatternType().GetPatternContent());
			fprintf (file,"%ssize = %d \n", EV_NS(Indent(indent+3)), lvr->GetPatternSize());
			fprintf (file,"%scount = %d \n", EV_NS(Indent(indent+3)), lvr->GetPatternCount());
			fprintf (file,"%stranslation count = %d \n", EV_NS(Indent(indent+3)), lvr->GetTranslationCount());
			fprintf (file, "%sDumping PatternLV \n",  EV_NS(Indent(indent+3)));
			PatternLV* patlv = lvr->GetLVPtr().dref();
			if (patlv  != NULL)
			    patlv->DebugDump(file, indent +3, NULL);
			fprintf (file, "\n");
		    }
		}
	    }
	}

	fprintf (file, "\n");
    }



#if PHASE_EXEC_LIB
    fprintf (file, "%sDumping physical driver Pattern data\n", EV_NS(Indent(indent+1)));
    UTL_PatternTask(UTL_DebugDumpPattern, TIPatternID, indent+2);
#endif
  

}

//****************************************************************************/
//*     ExLookup__vtl    : Lookup pattern labels                                 */
//****************************************************************************/
ExprPtr EVO_TIPattern::ExLookup__vtl(const char *name1, const char* name2, const char *, const char*, const char *)

{
    const char* label_name = NULL;
    const char* segment_name = NULL;
    label_name = name1;                                    // set the label name 
    
    if (name2 != NULL)
      {
	label_name = name2;
	segment_name = name1;
      }

    int label_id = GetLabelId(label_name);              // get the label id for this label
    if (label_id < 0) return ExprPtr::SHMNULL();   // label does not exist in the load variation

    int segmentid = EV_CURTP->Stage2()->GetDomainId(segment_name, cpgid);
    if (segmentid < 0) return ExprPtr::SHMNULL();     // invalid segment name 

    const SharedString* label_name1 = EV_CURTP->GetSharedStringTable().Submit (EV_TI_PATTERN, label_name);
    const SharedString* shared_segment_name = NULL;
    Expr* label_expr = NULL;
    if (segment_name != NULL)
      {
	// create a local label expression
      shared_segment_name = EV_CURTP->GetSharedStringTable().Submit (EV_TI_PATTERN, segment_name);
      label_expr = new(BASE_SYMBOL_SHMINFO) Expr(this, shared_segment_name, label_name1);        // create the label expression 
      }
    else
	// create a local label expression
      label_expr = new(BASE_SYMBOL_SHMINFO) Expr(this, label_name1);        // create the label expression 

    ExprPtr label_expr_ptr = *label_expr;

    label_expr->FixType(EXPR_PAT_LABEL);
    EV_Plid new_plid = EV_Plid::Alloc(this, label_id); 
    label_expr->Jam((double)new_plid);

    if (name2 != NULL)
      new_plid.SetDomainId(segmentid);

    return *label_expr;
}



//****************************************************************************/
//     GetLoadVariation    : returns pointer to LoadVariation based on the
//                           current execution mode.
//****************************************************************************/

PatternLV* EVO_TIPattern::
GetLoadVariation () const
{
   return GetPatternLV();
}


//-------------------------------------------------------------------------------------------------------
// This method obtains the SegmentIds and their corresponding ExecMode from the provided 
// ev_SegmentExecModes. It then calls the respective PatternLV SetForcePatternReload(reload_flag) 
// method. In case the ev_SegmentExecModes does not contain valid data or Force is TRUE then all 
// the LoadVariations (regardless of segment assignment nor ExecMode) are marked for reload.
//-------------------------------------------------------------------------------------------------------
void EVO_TIPattern::
SetForcePatternReload (const ev_SegmentExecModes &exec_modes, boolean reload_flag, boolean Force, ev_SiteNumber site)
{
    int num_segments = exec_modes.GetNumSegments();
    if ((Force == TRUE) || (num_segments == 0))
      {
	LVEntryRecArray* load_variation_ptr = load_variations[0].dref();
	if (load_variation_ptr != NULL) {
	    LVEntryRecArray& load_variation = *load_variation_ptr;
	    int num_load_vars = load_variation.GetSize();
	    for (int index = 0; index < num_load_vars; index++) {
		LVEntryRec* lvr = load_variation[index][0].dref();
		if (lvr != NULL) {
		    PatternLV* patlv = lvr->GetLVPtr().dref();
		    if (patlv != NULL) {
			// this sets the flag for all cpgids if the pattern is a DMSD pattern.
			patlv -> SetForcePatternReload (reload_flag, site);
		    }
		}
	    }
	}
      }
    else 
      {
	for (int index=0; index<num_segments; index++)
          {
	    int SegmentId = exec_modes.GetVSegmentId (index);
	    int segment_index = GetSegmentIndex(SegmentId);
	    int data_ratio = exec_modes.GetDataRatioByIndex (index);
	    PatternLV* patlv = GetLoadVariationI(segment_index, data_ratio);
	    if (patlv != NULL)
	      {
	        patlv -> SetForcePatternReload (reload_flag, site);
	      }
	  }
      }
}

//-------------------------------------------------------------------------------------------------------
// This method obtains the active pattern map, find matched TIPattern object and get Remap flag.
// In case that such pattern is not in the active pattern map, it will search all Pattern Maps to 
// get matched TIPattern and get remap flag
// Note that this pattern must be compiled as mixed signal pattern, otherwise FALSE will be returned
//-------------------------------------------------------------------------------------------------------
boolean EVO_TIPattern::
GetMsdiPatternRemapFlag ()
{

    boolean retStatus = false;

    {

        int row_index = -1;
        const char* patname = GetName();
        EVO_PatternMap *active_map = (EVO_PatternMap *)EV_CURTP->GetActivePatternMap();
        if (active_map != NULL) 
        {
            row_index = active_map->FindPattern(patname);
        }

        if (row_index < 0)
        {
            // can not find one in the active pattern map
            int num_of_tipatMaps = TR_GetNumOfNames(EV_PATTERN_MAP);
            if ( num_of_tipatMaps != 0 ) 
            {
                EVO_PatternMap** tipatMaps = new EVO_PatternMap*[num_of_tipatMaps];
                int num_pmobjs = EV_GetObjectPtrList((BaseSymbol**)tipatMaps, num_of_tipatMaps, EV_PATTERN_MAP);
                for (int index = 0; index < num_pmobjs; index++)
	        {
                    EVO_PatternMap* tiMapPtr = tipatMaps[index];
                    if ((tiMapPtr != NULL) && (tiMapPtr -> GetType() == EV_PATTERN_MAP)) 
                    {
                        row_index = tiMapPtr ->FindPattern(patname);
                        if (row_index < 0)
                            continue;
                        else 
                        {

                            retStatus = tiMapPtr -> RemapRequested(row_index);
                            break;
                        }
                    }
                }
  
                // delete Pattern Map objects
                delete [] tipatMaps;
            }
        }
        else 
        {
            retStatus = active_map-> RemapRequested(row_index);
        }

    }

    return retStatus;

}


//-------------------------------------------------------------------------------------------------------
// Send status to ancestors.
//-------------------------------------------------------------------------------------------------------
void EVO_TIPattern::
ChangeNotify()
{
  extern int ev_i_am_object_mgr;

  if (ev_i_am_object_mgr) return;


  EVO_Status status(EVO_Status::ChangedSubObj);
  //set up data packet
  TIPatternStatusData status_data;
    
  int num_ancs = NumAncestors();
  BaseStatusObj *ancestor = NULL;
  // Allocate the memory for storing unique ancestor threads
  BaseStatusObj **UniquePatSetups = new BaseStatusObj *[num_ancs];

  int num_unique_pats = GetUniqueAncestorObjects (this, num_ancs, UniquePatSetups, EV_PAT_SETUP);
  for (int ii = 0; ii < num_unique_pats; ii++) {
      ancestor = UniquePatSetups[ii];
      ancestor->SetAncChange(this, status, &status_data);
  }

  // Deallocate the memory of storing unique ancestor Patterns
  delete[] UniquePatSetups;
 
  return;
}

//-------------------------------------------------------------------------------------------------------
void EVO_TIPattern::UpdateTimeStamp()
{
    struct stat filestat;
    const char *fullname = GetFullBinaryFileName();
    if (fullname && stat(fullname, &filestat) >= 0) // file exists
        timestamp = filestat.st_mtime;
}

//-------------------------------------------------------------------------------------------------------
bool EVO_TIPattern::NewTimeStamp()
{
    struct stat filestat;
    const char *fullname = GetFullBinaryFileName();
    return (fullname && stat(fullname, &filestat) >= 0 &&
            filestat.st_mtime > timestamp); // file has newer timestamp
}

//-------------------------------------------------------------------------------------------------------
const char *EVO_TIPattern::GetFullBinaryFileName()
{
    const char *file = GetFileName();
    const char *path = GetEpfPathName();
    if (!file)
        return 0;

    // append file extension
    char filename[512];
    snprintf(filename, 512, "%s%s", file, PatternLV::GetExtS());

    // get the default path to resolve the relative path
    const char *defaultPath = GetAioLoadFromFile();
    if (!defaultPath || !*defaultPath)
        defaultPath = GetAIODefaultPath();
    else
        defaultPath = dir_part(defaultPath);

    // return absolute path
    return ResolveObjectFile(filename, path, true, defaultPath);
}

#endif // !defined(STAND_ALONE)

/* ***************************************************************************** */
#if !defined(STAND_ALONE)

//--------------------------------------------------]-----------------------------------------------------
// This method gets the total number of loaded patterns.
//--------------------------------------------------]-----------------------------------------------------
int EVO_TIPattern::
GetNumLoadedPatterns()
{
  boolean  pat_loaded = FALSE;
  int total_loaded_pats = 0;
  int num_of_tipats   = TR_GetNumOfNames(EV_TI_PATTERN);
  
  EVO_TIPattern** tipat = new EVO_TIPattern*[num_of_tipats];
  EV_GetObjectPtrList((BaseSymbol**)tipat, num_of_tipats, EV_TI_PATTERN);
  for (int pats = 0; pats < num_of_tipats; pats++){
      EVO_TIPattern* tiptr = tipat[pats];
      if ((tiptr != NULL) && (tiptr->GetType() == EV_TI_PATTERN)) {
	  if (tiptr->PatternLoadRequired() == false)
	      total_loaded_pats++;
      }
  }
  
  delete [] tipat;
  return total_loaded_pats;
}	

//--------------------------------------------------]-----------------------------------------------------
// This method gets the names of all the loaded patterns.
//--------------------------------------------------]-----------------------------------------------------
void EVO_TIPattern::
GetLoadedPatterns(int num_loaded_pats , char **loaded_pats) // first arg is: int num_loaded_pats, deleted to remove compiler warning
{
  int pat_loaded = FALSE;
  int num_of_tipats   = TR_GetNumOfNames(EV_TI_PATTERN);
  EVO_TIPattern** tipat = new EVO_TIPattern*[num_of_tipats];
  EV_GetObjectPtrList((BaseSymbol**)tipat, num_of_tipats, EV_TI_PATTERN);
    
  int pat_num  = 0;
  for (int pats = 0; pats < num_of_tipats; pats++){
    EVO_TIPattern* tiptr = tipat[pats];
    if ((tiptr != NULL) && (tiptr->GetType() == EV_TI_PATTERN)) {
	if (tiptr->PatternLoadRequired() == false)
	    strcpy(loaded_pats[pat_num++], EV_NS(tiptr->GetName()));
    }
  }	
  tr_assert (pat_num <= num_loaded_pats);  // assert if loaded_pats is not big enough for all patterns in it.
  delete [] tipat;
}

void EVO_TIPattern::
#ifdef PHASE_EXEC_LIB
CustomAction__vtl(ev_ObjectDataTransport &obdt)
#else
CustomAction__vtl(ev_ObjectDataTransport &)
#endif
{
}



#endif //!STAND_ALONE




//========================================================================================================
// LVEntryRec methods
//========================================================================================================


//--------------------------------------------------------------------------
// Constructor for LVEntryRec
//--------------------------------------------------------------------------
LVEntryRec::LVEntryRec(EV_PatternType pattern_type,
                       int size,
                       int count,
                       int trcount,
                       int retrans_aborted):
    BaseSharedObject(),
    pat_type(pattern_type),
    lv_size(size),
    lv_count(count),
    translation_count(trcount),
    retranslation_aborted(retrans_aborted),
    LVObjPtr()

{}


#if !defined(STAND_ALONE)

#define DATA_BUFFER_LENGTH 102400
#include <CodedString.hxx>

// following is copied from keyword_pio.lst
#define EVA_Comment_string_		"Comment"
#define EVA_Default_string_		"Default"
#define EVA_Type_string_                "Type"

// Right now we are not handling the case when temp_buff is not NULL,
// but File is NULL and there is no space in main_buffer.

void EVO_TIPattern::
collective_print(const char *temp_buff, FILE *file, boolean write_to_file)
{
  static char main_buffer[DATA_BUFFER_LENGTH];
  static int start_index = 0;
  int space_left = DATA_BUFFER_LENGTH - start_index;

  // write the main buffer to the file & return irrespecive of the write_to_file value.
  if (temp_buff == NULL)  {
    if (file){
      fprintf(file, "%s", main_buffer);
      main_buffer[0] = '\0';
      start_index = 0;
    }
    return;
  }
  // At this pt we are sure that temp_buff is not NULL but same is not TRUE for file.
  int temp_buffer_len = strlen(temp_buff);
  
  if ((space_left > temp_buffer_len) && (write_to_file == FALSE))
    {
      strcpy((main_buffer + start_index), temp_buff);
      start_index += temp_buffer_len;
    }
  else {
    if (file) {
      fprintf(file, "%s%s", main_buffer, temp_buff);
      main_buffer[0] = '\0';
      start_index = 0;
    }
  }
}


void EVO_TIPattern::
WriteUNOFile (std::unique_ptr<std::ostream> const & file, int indent)
{
    if (file == NULL) return;
  char* header = NULL;
  char* default_header = NULL;
  char* default_subset_pins_header = NULL;
  const char* default_waveform = NULL;
  const char* default_vector_data = NULL;
  const char* default_background_data = NULL;
  char* waveform_ref = NULL;
  int n_comments = 0, n_labels = 0;
  EV_VectorCommentType comment_type;
  const char* label = NULL;
  const char* comment = NULL;
  const char* micro_inst = NULL;
  char* micro_data = NULL;
  const char* trigger_inst = NULL;
  int occurance = 1;
  int count = 0;
            
  auto& strm = *file;

  EV_Cpgid group_id = GetCpgid();
  int n_vectors = GetPatternSize();
  int max_vector_size = MAX_VECTOR_STR_SIZE;
  if (IsScanPattern())
    {
      int ScanVector = FALSE;
      max_vector_size = PatternLV::GetMaxVectorStringSize(ScanVector);
    }
  char* vector_str = new char[max_vector_size];
  char temp_buffer[DATA_BUFFER_LENGTH];

  int num_domains = GetNumDomains();
  int num_domain_groups = GetNumDomainGroups();
  bool multi_domain = false;
  if (num_domain_groups > 0)
      multi_domain = true;

  EnableFlexFileSharing();

  int num_loops = 1;

  if (multi_domain == true) {
      sprintf(temp_buffer,"%sMTDPattern %s {\n", EV_NS(Indent(indent)), EV_NS(GetName()));
      strm << temp_buffer;
      
      for (int domain_group_index = 0; domain_group_index < num_domain_groups; domain_group_index++) {
	  const char* domain_group_name = GetDomainGroupName(domain_group_index);
	  sprintf(temp_buffer,"%sDomainGroup %s {\n", EV_NS(Indent(indent+1)), EV_NS(domain_group_name));
          strm << temp_buffer;
	  int period_ratio = GetPeriodRatio(domain_group_index);
	  sprintf(temp_buffer,"%sPeriodRatio = %d; \n", EV_NS(Indent(indent+2)), period_ratio);
          strm << temp_buffer;
	  int num_group_domains = GetNumDomainGroupDomains(domain_group_index);
	  for (int domaim_index = 0; domaim_index < num_group_domains; domaim_index++) {
	      const char* domain_name = GetDomainGroupDomainName(domain_group_index, domaim_index);
	      sprintf(temp_buffer,"%sDomain %s {\n", EV_NS(Indent(indent+2)), EV_NS(domain_name));
              strm << temp_buffer;
	      int domain_ratio = GetDomainGroupDomainRatio(domain_group_index, domaim_index);
	      sprintf(temp_buffer,"%sDomainRatio = %d; \n", EV_NS(Indent(indent+3)), domain_ratio);
              strm << temp_buffer;
	      sprintf(temp_buffer,"%s} \n", EV_NS(Indent(indent+2)));
              strm << temp_buffer;
	  }
	  
	  sprintf(temp_buffer,"%s} \n", EV_NS(Indent(indent+1)));
          strm << temp_buffer;
	  
      }
      sprintf(temp_buffer,"%s} \n\n", EV_NS(Indent(indent)));
      strm << temp_buffer;
      num_loops = num_domains;
  }
  
  for (int tdomain_index = 0; tdomain_index < num_loops; tdomain_index++) {

      PatternLV* srclv = GetGenericPatternLVI(tdomain_index);
      if (multi_domain == false ) {
	  //  Write the Pattern pattern_name string
	  sprintf(temp_buffer,"%s%s %s {\n", EV_NS(Indent(indent)),EV_NS(ev_GetTypeStr(EV_TI_PATTERN)),  EV_NS(GetName()));
          strm << temp_buffer;
      }
      else {
	  const char* domain_name = GetDomainName(tdomain_index);
	  sprintf(temp_buffer,"%sDomain %s {\n", EV_NS(Indent(indent)), EV_NS(domain_name));
          strm << temp_buffer;
      }

      if (srclv == NULL) continue;
	  
      // Write the Pattern Comment if there is one
      CodedString     buf;
      const char *pat_comment = BaseSymbol::GetComment ();
      if (pat_comment != NULL)
	  {
	      sprintf (temp_buffer, "%s%s = \"%s\";\n", EV_NS(Indent(indent)), EV_NS(EVA_Comment_string_),
		       EV_NS(buf.GetEncodeString(pat_comment)));
              strm << temp_buffer;
	  }
      
      
      
      //int stat = 0;
      EVO_SignalHeader* hdr = srclv->GetDefaultHeaderId().GetHeader();
      if (hdr)
	  {
	      // note: the header name is being copied because GetName() returns a pointer
	      // to a buffer created by EV_Buffer:Submit, and this buffer will eventually be
	      // overwritten. Thus we need to create storage for this name (DefaultWFTName is
	      // a shmptr that points to the actual name, thus we do not need to copy it.
	      const char* hname = hdr->GetName();
	      if(default_header != NULL)
		  delete[] default_header;
	      default_header = new char[strlen(hname) +1];
	      strcpy(default_header, hname);
	  }

      EVO_SignalHeader* defSubsetPinsHdr = srclv->GetDefaultSubsetPinsHeaderId().GetHeader();
      if (defSubsetPinsHdr) {
          const char* hname = defSubsetPinsHdr->GetName();
          delete[] default_subset_pins_header;
          default_subset_pins_header = new char[strlen(hname) +1];
          strcpy(default_subset_pins_header, hname);
      }
      
      default_waveform = srclv->GetDefaultWaveformRef();
      default_vector_data = srclv->GetDefaultVectorString();
      default_background_data = srclv->GetBackgroundVectorString(DEFAULT_BACKGROUND_ID);
      
      
      // Write out the Pattern Type
      const char* TypeName = srclv->GetPatternTypeName();
      sprintf(temp_buffer,"%s%s %s;\n", EV_NS(Indent(indent)), EV_NS(EVA_Type_string_), EV_NS(TypeName));
      strm << temp_buffer;
      
      // this is a Generic Pattern write the PinList instead of the SignalHeader.
      strm << "\n";
      EVP_PinSupportData* pinSupDataPtr = srclv->GetPinSupportData();
      if (pinSupDataPtr != NULL) {
	  // Write: PinList
	  const char* pin_list = pinSupDataPtr->GetDefaultPinList();
	  if (pin_list != NULL) {
	      sprintf(temp_buffer,"%sPinList = \"%s\";\n", EV_NS(Indent(indent)), EV_NS(pin_list));
              strm << temp_buffer;
	  }
	  // Write: SubsetPins/ USeqPins
	  int num_sub_pins = pinSupDataPtr->GetNumSubsetPins();
	  for (int index = 0; index < num_sub_pins; index++) {
	      const char* sub_set_pin_name = pinSupDataPtr->GetSubsetPinName(index);
	      const char* sub_set_pins = pinSupDataPtr->GetSubsetPinPins(index);
	      if ((sub_set_pin_name != NULL) && (sub_set_pins != NULL)) {
		  if (srclv->GetPatternType().GetPatternContent() == UTL_USEQ_PAT)
		      sprintf(temp_buffer,"%sUSeqPins %s = \"%s\";\n", EV_NS(Indent(indent)), EV_NS(sub_set_pin_name), EV_NS(sub_set_pins));
		  else {
                      if (strcmp(sub_set_pin_name, DefSubsetPinsName) == 0)
                          sprintf(temp_buffer,"%s%s SubsetPins = \"%s\";\n", EV_NS(Indent(indent)), EV_NS(EVA_Default_string_), EV_NS(sub_set_pins));
                      else
                          sprintf(temp_buffer,"%sSubsetPins %s = \"%s\";\n", EV_NS(Indent(indent)), EV_NS(sub_set_pin_name), EV_NS(sub_set_pins));
                  }
                  strm << temp_buffer;
	      }
	  }
	  // Write: Bus
	  int num_bus = pinSupDataPtr->GetNumBuses();
	  for (int index = 0; index < num_bus; index++) {
	      const char* bus_name  = pinSupDataPtr->GetBusName(index);
	      const char* bus_pins  = pinSupDataPtr->GetBusPins(index);
	      int         bus_radix = pinSupDataPtr->GetBusRadix(index);
	      if ((bus_name != NULL) && (bus_pins != NULL)) {
		  sprintf(temp_buffer,"%sBus %s { Pins = \"%s\", Radix = %s; }\n", EV_NS(Indent(indent)), EV_NS(bus_name), EV_NS(bus_pins), ((bus_radix == 16) ? "Hex" : ((bus_radix == 2) ? "Binary" : "Alias")));
                  strm << temp_buffer;
	      }
	  }
	  // Write: PinUsage
	  int num_pin_usage = pinSupDataPtr->GetNumPinUsages();
	  for (int index = 0; index < num_pin_usage; index++) {
	      const char* digital_type = pinSupDataPtr->GetPinUsageDigitalType(index);
	      const char* usage_pins = pinSupDataPtr->GetPinUsagePins(index);
	      if ((digital_type != NULL) && (usage_pins != NULL)) {
		  sprintf(temp_buffer,"%sPinUsage \"%s\" = %s;\n", EV_NS(Indent(indent)), EV_NS(usage_pins), EV_NS(digital_type));
                  strm << temp_buffer;
	      }
	  }
	  // Write: DataRatio
	  int num_data_ratio = pinSupDataPtr->GetNumDataRatios();
	  for (int index = 0; index < num_data_ratio; index++) {
	      int ratio_value = pinSupDataPtr->GetDataRatioValue(index);
	      const char* ratio_pins = pinSupDataPtr->GetDataRatioPins(index);
	      if ((ratio_value != 0) && (ratio_pins != NULL)) {
		  sprintf(temp_buffer,"%sDataRatio %d = \"%s\";\n", EV_NS(Indent(indent)), ratio_value, EV_NS(ratio_pins));
                  strm << temp_buffer;
	      }
	  }
      }

      EVP_ScanSupportData* scanSubObj = NULL;
      if (IsScanPattern()) {
	  scanSubObj = srclv->GetScanSupportData();
	  if (scanSubObj != NULL) {
	      int numscan_subsets = scanSubObj->GetNumScanSubsetRecords();
	      for (int scan_index = 0; scan_index < numscan_subsets; scan_index++) {
		  const char* scan_subset_name = scanSubObj->GetScanSubsetRecordName(scan_index);
		  if (scan_subset_name != NULL) {
		      sprintf(temp_buffer,"%sScan %s {\n", EV_NS(Indent(indent)), EV_NS(scan_subset_name));
                      strm << temp_buffer;
		      int num_pins = scanSubObj->GetNumScanSubsetPinRecords(scan_index);
		      for (int pin_index = 0; pin_index < num_pins; pin_index++) {
			  const char* pin_names = scanSubObj->GetScanSubsetPinRecordPins(scan_index, pin_index);
			  int chain_length = scanSubObj->GetScanSubsetPinRecordLength(scan_index, pin_index);
			  SignalHeaderScanFillMode fill_mode = scanSubObj->GetScanSubsetPinRecordFillMode(scan_index, pin_index);
			  const char* fill_alias = scanSubObj->GetScanSubsetPinRecordFillAlias(scan_index, pin_index);
			  sprintf(temp_buffer,"%sPins = \"%s\", ChainLength = %d, %s = %s; \n", EV_NS(Indent(indent+1)), EV_NS(pin_names), chain_length, ((fill_mode == SCAN_PREFILL) ? "PreFill" : ((fill_mode == SCAN_POSTFILL) ? "PostFill" : "")), fill_alias);
                          strm << temp_buffer;
		      }
		      
		  }
		  sprintf(temp_buffer,"%s}\n", EV_NS(Indent(indent)));
                  strm << temp_buffer;
	      }
	  }
      }
      
      
      // Write the Default AliasMap, if it is defined
      const char* default_alias_map_name = srclv->GetDefaultAliasMapName();
      if (default_alias_map_name != NULL) {
	  sprintf(temp_buffer,"%sAliasMap %s;\n", EV_NS(Indent(indent)), EV_NS(default_alias_map_name));
          strm << temp_buffer;
      }
      
      // Write the PinAliasMap, if it is defined
      int num_pin_aliasmap_recs = srclv->GetNumPinAliasMapRecords();
      for (int pam_index = 0; pam_index < num_pin_aliasmap_recs; pam_index++) {
	  const char* pin_alias_map_name = srclv->GetPinAliasMapName(pam_index);
	  const char* pin_alias_map_pins = srclv->GetPinAliasMapPins(pam_index);
	  if ((pin_alias_map_name != NULL) && (pin_alias_map_pins != NULL)) {
	      sprintf(temp_buffer,"%sAliasMap %s = \"%s\";\n", EV_NS(Indent(indent)), EV_NS(pin_alias_map_name), EV_NS(pin_alias_map_pins));
              strm << temp_buffer;
	  }
      }
      
      // Write the Default WaveformTable if it is used
      if (default_waveform != NULL && default_waveform[0] != '\0')
	  {
	      sprintf(temp_buffer,"%s%s WaveformTable %s;\n", EV_NS(Indent(indent)), EV_NS(EVA_Default_string_),
		      EV_NS(default_waveform));
	      
              strm << temp_buffer;
	  }
      
      // Write the Default Vector if it is used
      if ((default_vector_data != NULL) && (default_vector_data[0] != '\0'))
	  {
	      sprintf(temp_buffer,"%s%s Vector *%s*;\n", EV_NS(Indent(indent)), EV_NS(EVA_Default_string_),
		      EV_NS(default_vector_data));
              strm << temp_buffer;
	  }
      
      // Write the Default Background Vector if it is used
      if (default_background_data != NULL)
	  {
	      sprintf(temp_buffer,"%s%s Background *%s*;\n", EV_NS(Indent(indent)), EV_NS(EVA_Default_string_),
		      EV_NS(default_background_data));
              strm << temp_buffer;
	  }
      
      // Write Background Vectors
      int num_background = srclv->GetNumBackgroundIds();
      for (int ii = 1; ii < num_background; ii++) {
	  const char* background_id = srclv->GetBackgroundId(ii);
	  const char* background_str = srclv->GetBackgroundVectorString(background_id);
	  sprintf(temp_buffer,"%sBackground %s *%s*;\n", EV_NS(Indent(indent)), EV_NS(background_id),
		  EV_NS(background_str));
          strm << temp_buffer;
      }
      
      
      strm << "\n";
      
      // write the PinReference References (if used)
      int num_pin_refs = srclv->GetNumPinReferences();
      for (int ref_num = 0; ref_num < num_pin_refs; ref_num++)	  {
	  const char* refname = srclv->GetPinReferenceName(ref_num);
	  UTL_ReferenceType ref_type = srclv->GetPinReferenceType (ref_num);
	  const char* refpins = srclv->GetPinReferencePins(ref_num);
	  strcpy(temp_buffer, EV_NS(Indent(indent)));
	  
	  switch (ref_type) {
	  case UTL_PAT_REF_DSPSend: strcat (temp_buffer, "SendRef "); break;
	  case UTL_PAT_REF_RegSend: strcat (temp_buffer, "RegSendRef "); break;
	  case UTL_PAT_REF_Capture: strcat (temp_buffer, "CaptureRef "); break;
	  case UTL_PAT_REF_Align: strcat (temp_buffer, "AlignRef "); break;
	  }

          strm << temp_buffer;
	  sprintf(temp_buffer, "%s = \"%s\";\n", EV_NS(refname), EV_NS(refpins));
          strm << temp_buffer;
      }

	  
      // write the Sync References (if used)
      int num_sync_refs = 0;
      num_sync_refs = srclv->GetNumTriggerRefs();
      if (num_sync_refs > 0)  {
	  sprintf(temp_buffer,"%sSyncRef { ", EV_NS(Indent(indent)));
          strm << temp_buffer;
	  
	  for (int sindex = 0; sindex < num_sync_refs; sindex++)  {
	      const char* refname = srclv->GetTriggerRefName(sindex);
	      const char* comma = (sindex < num_sync_refs-1) ? "," : " ";
	      sprintf (temp_buffer, "%s%s", EV_NS(refname), comma);
              strm << temp_buffer;
	  }
	  
          strm << "}\n";
      }

      if (num_pin_refs > 0 || num_sync_refs > 0)
          strm << "\n";
      
      strm << "\n";

      bool opened_ws=0;
      WSVectorDataStorage* ws_ptr	= srclv->GetWSPtr(opened_ws, TRUE);
      
      // Initialize patternlv and workspace data structures to cache
      // information for fast decompile. Start decompiling at vector 0,
      // decompile all vectors (TRUE).
      srclv->InitPatternDecompile(0, TRUE);
      
      MicroInstParser* micro_parser = srclv->GetMicroInstParser();
      n_vectors = srclv->GetPatternSize();
      int offset = 0;
	      
      // Write all the vector information, Labels, Vector String, Micro-instructions and comments.
      for (int vector_ix=0;vector_ix<n_vectors;vector_ix++)  {
	  int vector_offset = vector_ix + offset;
	  
	  // initialize workspace cache data for fast decompile.
	  srclv->InitVectorDecompile(vector_offset);
	  
	  // process all comments that are before the current vector;
	  n_comments = srclv->GetNumComments(vector_offset);
	  if (n_comments > 0)    {
	      for (int comment_ix=0;comment_ix<n_comments;comment_ix++)	{
		  comment = srclv->GetComment(vector_offset,&comment_type,comment_ix);
		  if (comment_type == EV_COMMENT_BEFORE_VECTOR)   {
		      sprintf(temp_buffer,"%s\"%s\"\n", EV_NS(Indent(indent)), EV_NS(comment));
                      strm << temp_buffer;
		  }
	      }
	  }
	  
	  // write the labels associated with the current vector
	  n_labels = srclv->GetNumLabels(vector_offset);
	  if (n_labels > 0 )  {
	      sprintf(temp_buffer,"%s", EV_NS(Indent(indent)));
              strm << temp_buffer;
	      for (int label_ix=0;label_ix<n_labels;label_ix++)  {
		  label = srclv->GetLabel(vector_offset,label_ix);
		  sprintf(temp_buffer,"$%s", EV_NS(label));
                  strm << temp_buffer;
	      }
              strm << "\n";
	  }
	  
	  
	  // get the vector data string, hide the scan elements that were filled by the Pattern Object.
	  /*stat =*/ srclv->GetVectorData(vector_offset,
				      (char*)vector_str,
				      max_vector_size,
				      (const char**)&waveform_ref,
				      (const char**)&header,
				      TRUE);
	  
	  EVO_SignalHeader *sh = (EVO_SignalHeader*) TR_FindSymbol (header, EV_SIGNAL_HEADER);
	  EV_HeaderId shid = EV_HeaderId();
	  if (sh != NULL)  shid = sh->GetHeaderId();
	  const char* header_name = sh->GetUserName();
	  
	  if (IsScanPattern() && (sh != NULL && sh->GetMaxScanChainLength() > 0))  {
              strm << "*";
	      int group_size = 0;
	      char saved_alias = ' ';
	      int group_index = 0;
	      int group_num = 1;
	      for (int string_index = 0; vector_str[string_index] != 0; string_index++)  {
		  group_size++;
		  if (group_size == 10 || vector_str[string_index] ==';') {
		      saved_alias = vector_str[string_index+1];
		      vector_str[string_index+1] = '\0';
		      sprintf(temp_buffer,"%s", &vector_str[group_index]);
                      strm << temp_buffer;
		      
		      if (vector_str[string_index] ==';' || (group_num == 10))  {
			  // new line for the next scan chain
                          strm << "\n";
			  group_num = 0;
		      }
		      
		      if(saved_alias == ' ') {
			  // if a space then get the next character to start the new line with
			  // Don't write the space out to the file.
			  string_index++;
		      }
		      else {
			  vector_str[string_index+1] = saved_alias;
		      }		  
		      group_index = string_index+1;
		      if (vector_str[string_index+1] != '\0')
                          strm << " ";
		      group_size = 0;
		      group_num++;
		  }
	      }
              strm << "*";
	  }
	  else  {
	      sprintf(temp_buffer,"*%s*", EV_NS(vector_str));
              strm << temp_buffer;
	  }


          bool writeHeader = true;
          // if defaultSubsetPins used and header is defaultSubsetPins or default
          if ((default_subset_pins_header != NULL && strcmp(default_subset_pins_header, header) == 0) || 
              (default_subset_pins_header == NULL && default_header != NULL && strcmp(header,default_header)== 0))
              writeHeader = false;
          
	  
	  const char* background_id = srclv->GetVectorBackgroundId(vector_offset);
	  if (background_id != NULL) {
	      sprintf(temp_buffer," %s, %s, %s", EV_NS(waveform_ref), EV_NS(header_name), EV_NS(background_id));
              strm << temp_buffer;
	  }
	  

	  // Write the WaveformRef and SignalHeader if the signal header is
	  // not the default signal header.
	  else if (writeHeader) {
              sprintf(temp_buffer," %s, %s", EV_NS(waveform_ref),EV_NS(header_name));
              strm << temp_buffer;
          }
      
	  // Write only the WaveformRef (signal header is default), if waveform
	  // ref is not default WaveformRef).
          else  if (default_waveform == NULL || strcmp(waveform_ref,default_waveform) != 0)  {
	      sprintf(temp_buffer," %s", EV_NS(waveform_ref));
              strm << temp_buffer;
	  }
	  
	  
          strm << ";";
	  
	  boolean contains_trigger = FALSE;
	  // False ->Init is not being called to Set a Trigger instruction, we
	  // do not need to set the value of TriggerInstr									
	  srclv->InitReferenceParseInternal(vector_offset);
	  trigger_inst = micro_parser->GetAllTriggerInsts(srclv);
	  // Write the trigger instructions if any
	  if (trigger_inst != NULL)   {
	      sprintf(temp_buffer," [%s]", EV_NS(trigger_inst));
              strm << temp_buffer;
	  }
	  delete[] trigger_inst;
	  
	  // Write the micro-instruction for the current vector.
	  micro_inst = srclv->GetMicroInst(vector_offset, FALSE);
	  if (micro_inst != NULL) {
	      const char* stripped_micro = micro_parser->RemoveTriggerInsts(micro_inst);
	      if (stripped_micro != NULL) {
		  int micro_only_len = strlen(stripped_micro);
		  int empty_strng = TRUE;
		  for (int mi =0; mi < micro_only_len && empty_strng; mi++) 
		      if (isspace(stripped_micro[mi]) == FALSE)
			  empty_strng = FALSE;
		  if (empty_strng)
		      micro_inst = NULL;
		  else
		      micro_inst = stripped_micro;
	      }
	      else
		  micro_inst = NULL;
	      
	      if (micro_inst != NULL)  {
		  sprintf(temp_buffer," <%s>", EV_NS(micro_inst));
                  strm << temp_buffer;
	      }
	  }
      
	  // update number of comments in case GetMicroInst added a comment to the vector
	  n_comments = srclv->GetNumComments(vector_offset);
	  
	  // process all comments that are on or after the current vector
	  int return_issued = FALSE;
	  if (n_comments > 0)  {
	      for (int comment_ix=0;comment_ix<n_comments;comment_ix++)    {
		  comment = srclv->GetComment(vector_offset,&comment_type,comment_ix);
		  
		  switch (comment_type)  {
		  case EV_COMMENT_AT_VECTOR     :
		      sprintf(temp_buffer," \"%s\" \n", EV_NS(comment));
                      strm << temp_buffer;
		      return_issued = TRUE;
		      break;
		      
		  case EV_COMMENT_AFTER_VECTOR  :
		      if (return_issued == FALSE)
                          strm << "\n";
                      strm << temp_buffer;
		      sprintf(temp_buffer,"%s\"%s\"", EV_NS(Indent(indent)), EV_NS(comment));
                      strm << temp_buffer;
		      return_issued = FALSE;
		      break;
		  }
	      }
	  }
	  
	  if (return_issued == FALSE)
              strm << "\n";
      }
      sprintf(temp_buffer,"%s}\n", EV_NS(Indent(indent)));
      strm << temp_buffer;
	  
      srclv->EndPatternDecompile();
  }
  
  if (FlexFileShared()) {
      EVf_FlexFile *fileptr = EVO_TIPattern::GetSharedFlexFile();
      if (fileptr != NULL)  {
          fileptr->CloseFile();                           // close the file for now, reopen to page
          delete fileptr;                                 // in block data to the work space.
      }
      DisableFlexFileSharing ();
  }

  // done writing the vector data. write close brace for the pattern
  strm << "\n";
  strm.flush();

  delete[] vector_str;
  delete[] default_header;
  delete[] default_subset_pins_header;
}



bool EVO_TIPattern::VerifyPattern()
{
#if defined(PHASE_EXEC_LIB)    
    return  UTL_PatternTask(UTL_VerifyPattern, TIPatternID);
#else
    return true;
#endif
}


#endif


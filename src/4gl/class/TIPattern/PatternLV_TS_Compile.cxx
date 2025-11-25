
/****************************************************************************
   Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

   Module:
      PatternLV_TS_Compile.cxx

   Created:
      3/15/93

   Purpose:
      Contains tester specific Compile/Decompile routines 

   History:
      8/16/93     GLT   Created

***************************************************************************/

#include <tester_config.h>
#include <TIPattern.hxx>
#include <PatternGroup.hxx>
#include <algorithm>    // std::find

#if !defined(STAND_ALONE)
#include <WFTData.hxx>
#endif //!defined(STAND_ALONE)

#include <GenericMicroInstr.h>

#include <PatternFileInterfaces.hxx>

#if PHASE_EXEC_LIB
#define do_SEMAPHORE_CHECKS
#endif

#ifdef do_SEMAPHORE_CHECKS
#define CHECK_SEM tr_check_shm_sem_c CheckSem (__FILE__, __LINE__)
#else
#define CHECK_SEM
#endif

#define EVp_NULL_FILE_STR       "evNULL"
#include <alloca.h>






    /****************************************************************************/
    /*                                                                        	*/ 
    /****************************************************************************/
void PatternLV::
CreateMicroInstParser ()

{
  UTLPatternContent content_type = Pattern_type.GetPatternContent();
  switch (content_type) {
  case UTL_KAP_PAT:
  case UTL_SCAN_PAT:
    MicroInstParserArray[content_type] = new MicroInstParser(PatternLVID, FALSE, Pattern_type, TRUE);
    break;
  case UTL_LOGIC_PAT:
  case UTL_USEQ_PAT:
    // parser is for generic patterns.
    MicroInstParserArray[content_type] = new MicroInstParser(PatternLVID, TRUE, Pattern_type, FALSE);
  default:
    break;
  }
}



//-------------------------------------------------------------------------------------------------------
// Returns a pointer to the micro instruction parser for this patternlv object. If the parser
// does not already exist it will be created and returned.
//-------------------------------------------------------------------------------------------------------
MicroInstParser* PatternLV::
GetMicroInstParser() const
{
  if (!MicroInstParserArray[Pattern_type.GetPatternContent()])
    ((PatternLV*)this)->CreateMicroInstParser();
  return MicroInstParserArray[Pattern_type.GetPatternContent()];
}

//-----------------------------------------------------------------------------------
// Returns a list of pins used for accessing scan pins on the reference DPM pattern.
//-----------------------------------------------------------------------------------
EV_Pgid PatternLV::
GetScanPinList()
{
    EV_Pgid scanPins;
    EVP_ScanSupportData* scanSubObj = GetScanSupportData();
    if (scanSubObj == NULL) return scanPins;  

    EV_HeaderId scan_header_id = scanSubObj->GetScanSubsetPinRecordSignalHeaderId(0);
    if (scan_header_id.Valid() == false)  return scanPins;
    
    EVO_SignalHeader* scan_sh = scan_header_id.GetHeader();
    if (scan_sh == NULL) return scanPins;
    scanPins = scan_sh->GetSignalPins();
    return scanPins;
}

//-------------------------------------------------------------------------------------------------------
// Creates the work space used for Scan Pattern scan chain data.
//-------------------------------------------------------------------------------------------------------
int PatternLV::
OpenScanSession(int ws_mode,
		int removable,
		int disable_cache_pointers)

{
  CHECK_SEM;

  work_space_mode	      = ws_mode;
  int num_pins	      = pin_types.LargestDefined() +1;
  if (num_pins == 0) return 0;

  int status		      = 0;
  bool opened_ws = FALSE;
  WSVectorDataStorage* scan_ws_ptr = GetScanWSPtr(opened_ws);
  
  
  if (scan_ws_ptr == NULL)                // work space has not been created yet in memory
   {

      EVP_ScanSupportData* scanSubObj = GetScanSupportData();
    
      EV_Pgid scanPins = GetScanPinList();
      num_pins = (int)scanPins.Largest() +1;
      int num_scan_pins = 0;
      int* pin_list = scanPins.GetPinList(num_scan_pins);

      EVf_FlexFile *fileptr = NULL;
      EVf_FlexToc* toc      = NULL;
      EVf_FlexToc *lv_toc   = NULL;
      EVf_FlexToc *scan_ws_toc   = NULL;
      EVO_TIPattern* pat    = (EVO_TIPattern*)TIPatternPtr.dref();
      int segment_index = pat->GetSegmentIndex(GetSegmentId());
      
      const char* pathname = pat->GetEpfPathName();
      const char* filename = pat->GetFileName();
      PatternErrorObject* error_ptr = GetErrorPtr();
      
      
      switch (file_open_mode) {
      case EVf_ReadOnly:
      case EVf_Update:
	{
	  fileptr	= OpenFlexFile(file_open_mode, GetExt(), toc, segment_index);
	  if (fileptr == NULL)
	      return -1;
	  
	  int instance = 0;
	  EVf_FlexToc* data_ratio_toc = GetDataRatioToc(segment_index, pat, toc, instance);

	  lv_toc = data_ratio_toc->RetrieveSubToc(instance);                // get load variation entry toc
	  tr_assert(lv_toc != NULL);
	  
	  scan_ws_toc = lv_toc->RetrieveSubToc(EVP_SEC_SCAN_WS);                 // get pattern scan work space entry toc
	  tr_assert(scan_ws_toc != NULL);
	}
      break;
      case EVf_NotOpened:
      case EVf_Create:

	  if (ws_mode == EV_WS_SEQUENTIAL) {
	      Word2dArray& scan_lookup =  scanSubObj->GetScanidToCellidLookup();
	      scan_lookup.PreSize(num_pins);

#if defined(STAND_ALONE)
	      ScanIdToCellId = new int16*[num_pins];
	      memset (ScanIdToCellId, 0, sizeof(int16*)*num_pins);
	  
#endif //defined(STAND_ALONE)

	      for (int pin_index = 0; pin_index < num_scan_pins; pin_index++) {
		  int pin = pin_list[pin_index];
		  scan_lookup[pin].PreSize(4);
#if defined(STAND_ALONE)
		  ScanIdToCellId[pin] = (int16*)scan_lookup[pin].GetArray();
#endif //defined(STAND_ALONE)
	      }
	  }
	  
	break;
	
      }


#if !defined(STAND_ALONE)
      scan_ws_ptr = new(BASE_TYPED_SHMINFO)
	       WSVectorDataStorage(scan_ws_toc, pathname, filename, file_open_mode, 
				   ws_mode, pin_types.GetArray(), num_pins, scanPins, this,
				   removable, disable_cache_pointers, EV_WS_SCAN_VEC,
				   1, std::vector<int>(pin_list, pin_list + num_scan_pins));
#else
      scan_ws_ptr = new WSVectorDataStorage(scan_ws_toc, pathname, filename, file_open_mode, 
					    ws_mode, pin_types.GetArray(), num_pins, scanPins, this,
					    removable, disable_cache_pointers, EV_WS_SCAN_VEC,
					    1, std::vector<int>(pin_list, pin_list + num_scan_pins));

#endif // !defined(STAND_ALONE)
      


      scanSubObj->SetScanWSPtr(scan_ws_ptr);
      
      if (fileptr != NULL && pat->FlexFileShared() == FALSE) 
        {
	  fileptr->CloseFile();                            // close the file, done with it for now
	  delete fileptr;
        }
    }
  
  
  WSVectorDataStorage* scanWSPtr = (WSVectorDataStorage*)scan_ws_ptr;
  scanWSPtr->IncrementUsageCount();

  return status;
}



/****************************************************************************/
/*                                                                            */ 
/****************************************************************************/
int PatternLV::
CloseSession()

{
  CHECK_SEM;
  bool opened_ws = FALSE;
  int ScanPat = FALSE;
  int segment_id = GetSegmentId();
  WSVectorDataStorage* ws_ptr	= GetWSPtr(opened_ws);
  int status = 0;
  
  EVO_TIPattern* pat = (EVO_TIPattern*)TIPatternPtr.dref();
  PatternErrorObject* error_ptr = GetErrorPtr();
  int orig_workspace_mode = work_space_mode;
  
  if (work_space_mode == EV_WS_SEQUENTIAL) {
      if (file_open_mode == EVf_Create || file_open_mode == EVf_Update) {
	  if (Pattern_type.GetDataRatio() == EVP_ExecuteSource) {
	      Size	   = vec_offset+1;

	      // complete segment lookup data
	      EV_SegmentLookup* lookup = GetSegmentLookupI();
	      if (lookup != NULL)
		  lookup->IncrementalCompileComplete();
              
              unsigned32 lookupArraySize = lookup->GetLookupByteSize();
              if (lookupArraySize > 15728640) {
                  status = -1;
                  error_ptr->SetErrorType(EVP_Error_ExceeededSegLookupSize);
                  error_ptr->SetErrorDataNum(GetPatternSize());
                  (void)error_ptr->DisplayErrorMsg(0);
              }
	  }

	  if ((file_open_mode == EVf_Create) && (status == 0)) {
	      status = InitPatternFlexFile();
	      if (status != 0) (void)error_ptr->DisplayErrorMsg(0);
	  }

	  if (status == 0 && file_open_mode != EVf_ReadOnly)
	      UpdateFlexFileContents();
      }

      EVP_PatternGroup* pg_ptr = GetPGPtr();
      int num_headers		 = pg_ptr->GetNumHeaders();
      for (int count = 0; count < num_headers; count++)
	pg_ptr->GetHeaderId(count).GetHeader()->DisableCache();
      
      if (Flags.p.using_default_vec == TRUE && Pattern_type.GetDataRatio() == EVP_ExecuteSource)
	UpdateCellUsageCounts();
      work_space_mode = EV_WS_RANDOM;
  }
  
    bool all_ws_removed = true;
    int num_ws = WorkSpaceArray.LargestDefined() + 1;
    for (int ii = 0; ii < num_ws; ++ii) {
	WSVectorDataStorage* ws_ptr = WorkSpaceArray[ii].dref();
	if (ws_ptr != NULL) {
	    ws_ptr->DecrementUsageCount();
	    if ((ws_ptr->GetUsageCount() == 0) || (ws_ptr->WSRemovable())) { // only destruct the work space when all users are done with it
		delete ws_ptr;            // destruct the work space object
		ws_ptr = NULL;
		WorkSpaceArray[ii].SetNull();
	    }
	    if (ws_ptr != NULL) {
		all_ws_removed = false;
		ws_ptr->DisableCache();
	    }
	}
    }
    if (all_ws_removed == true) {
	cache_ws_ptr = NULL;
#if !defined(STAND_ALONE)
	unsigned32& WSTransactionCount
 = GetWSTransactionCountSubObj();
	int& WSDataSize = GetWSDataSizeSubObj();
	WSTransactionCount = 0;
	WSDataSize = 0;
#endif // !defined(STAND_ALONE)
    }

  if (IsScanPattern()) {
      WSVectorDataStorage* scan_ws_ptr = GetScanWSPtr(opened_ws);
      if (scan_ws_ptr != NULL)
	  delete scan_ws_ptr;
      EVP_ScanSupportData* scanSubObj = GetScanSupportData();
      if (scanSubObj != NULL)
	  scanSubObj->SetScanWSPtr(NULL);
  }
  
  DisableCache();                                        // disable caching ws_ptr, group_ptr and error_ptr
  SetFileOpenMode(EVf_ReadOnly);                         // reset the file open mode to read only
  if (error_ptr != NULL)
    error_ptr->DisableLimitCheck();                    // disable checking for a maximum number of errors
  file_open_mode = EVf_ReadOnly;                
  PatternLabels.EnableBinaryLabelSearch();
  
  // sbadalya 157754 05-20-2015
  delete cache_ws_toc_array_ptr;
  cache_ws_toc_array_ptr = NULL;
  
#if !defined(STAND_ALONE)
  CleanupVectorData();
  //    DisableFileLock  = FALSE;
  
  // we are done with the pattern compile, update the thread with the changes.
  if (orig_workspace_mode == EV_WS_SEQUENTIAL && ArtSegmentTest == FALSE)
    ChangeNotify((EVP_PatternLVStatus)(EVP_PatternStale | EVP_ChangeLabel), EVP_PatLVMarkDirty); // tell thread about the pattern
  
#endif // !defined(STAND_ALONE)
  
  return status;
}




//****************************************************************************/
// Creates Flex file, writes out LVEntry rec, and sets up TOC structures
//****************************************************************************/
int PatternLV::
InitPatternFlexFile()
{
    CHECK_SEM;
    PatternErrorObject *error_ptr = GetErrorPtr();
    int status = 0;

    EVf_OpenMode open_mode = EVf_Create;
    int data_ratio = Pattern_type.GetDataRatio();

    EVO_TIPattern* pat = GetParentObj();
    int segment_index = pat->GetSegmentIndex(GetSegmentId());
    int contains_multistate = pat->ContainsHighFreqPatternI(segment_index);

    // open the Flex file and check for errors (OpenFlexFile processes the error
    // by creating a user error message in the error object.
    cache_file_ptr = OpenFlexFile(open_mode, GetExt(), cache_file_toc, segment_index);
    if (cache_file_ptr == NULL) return -1;


    // write the new file orignization only for multistate or CPM patterns.
    int file_type = 1;


    int value = 0;
    bool gwids_enabled = pat->GwidsEnabled();
    value |= ((gwids_enabled) ? 0x1 : 0x0);
    bool psel_enabled = pat->PSelIdEnabled();
    value |= ((psel_enabled) ? 0x2 : 0x0);
    bool dirs_enabled = pat->DirIdsEnabled();
    value |= ((dirs_enabled) ? 0x4 : 0x0);
    cache_file_toc->SetValue1(value);

    // check to see if the DomainToc already exists
    EVf_FlexToc* domain_toc = cache_file_toc->RetrieveSubToc(segment_index);
    if (domain_toc == NULL)	{
	// create the DataRatio TOC for the PatternLV and LVEntryRecdata
	domain_toc = cache_file_toc->CreateSubToc(segment_index);
	tr_assert(domain_toc);
    }

    // Value 1 contains the max data ratio used in this domain.
    int max_data_ratio = pat->GetLargestDataRatio(segment_index);
    domain_toc->SetValue1(max_data_ratio);

    // check to see if the DataRatioToc already exists
    EVf_FlexToc* data_ratio_toc = domain_toc->RetrieveSubToc(data_ratio);
    if (data_ratio_toc == NULL)	{
	// create the DataRatio TOC for the PatternLV and LVEntryRecdata
	data_ratio_toc = domain_toc->CreateSubToc(data_ratio);
	tr_assert(data_ratio_toc);
    }


    int num_instances = pat->GetNumPatternLVs(data_ratio, segment_index);
    if (num_instances == 0)
	// temporary code for TIPattern which only contain a generic patternlv.
	num_instances = 1;
    data_ratio_toc->SetValue1(num_instances);

    int instance = 0;
    int file_instance = -1;
    instance = pat->GetPatternLVInstance(segment_index, this, file_instance);

    // write the initial LVEntry record to the file (size 0, count 0)
    LVEntryFileData* lv_file_entry = new LVEntryFileData(Pattern_type,0, 0);

    // Set the transactionCount for each PatternLV object being saved to that of the TIPattern object.
    // When the pattern is saved each of the Loaded PatternLV will be saved (patternlvs of the digital
    // types that are currently installed).  When the Initialize method is called we can check for any
    // patterns that were not translated (there transaction count will be not be the same as the Generic
    // patternlv.
    lv_file_entry->SetTranslationCount(pat->GetTranslationCount());

    // force reading the transaction count, the pattern mode follows the transaction count,
    // thus we need to read the transaction count to read the pattern mode.
    cache_file_toc->SetValue2(pat->GetTranslationCount()); 

    data_ratio_toc->SubmitSection (lv_file_entry, instance);    
    delete lv_file_entry;

    // create the TOC for the PatternLV data
    EVf_FlexToc* lv_toc = data_ratio_toc->RetrieveSubToc(instance);
    if (lv_toc == NULL) {
	lv_toc = data_ratio_toc->CreateSubToc(instance);
	tr_assert(lv_toc);
    }

    // using value1 of the toc to specify whether the PatternLV contains a MatchPipeline
    // or SendPipleline instructions.
    lv_toc->SetValue1(Flags.p.ContainsPiplelineInstrs);  

    // using value2 to specify whether to use hardware or software decompression for pin data.
    int hardware_decompression = TRUE;
    EVP_ScanBinaryType binary_type = GetScanBinaryType();
    int compression_data = hardware_decompression | binary_type << 1;

    lv_toc->SetValue2(compression_data);  

    // Get the WorkSpace pointer, do not Open the WorkSpace if it has not already been opened
    bool opened_ws = FALSE;
    WSVectorDataStorage* ws_ptr	= GetWSPtr(opened_ws);
    EVP_PatternGroup* domain_pins_pg_ptr = GetPGDomainPinsPtr();
    std::vector<unsigned int> uniqueSortedDataRatios = domain_pins_pg_ptr->GetDataRatios(segment_index);

    if (ws_ptr != NULL)
    {
        if (Pattern_type.GetDataRatio() == EVP_ExecuteSource) {
            EVP_PatternGroup* pg_ptr = GetPGPtr();
            int num_data_ratios = uniqueSortedDataRatios.size();
            if (num_data_ratios <= 0) return -1;

            bool data_ratio_1_processed = false;
            for (int data_ratio_index = 0; ((data_ratio_index < num_data_ratios) || (data_ratio_1_processed == false)); ++data_ratio_index) {
                int ws_data_ratio = (data_ratio_index < num_data_ratios) ? uniqueSortedDataRatios[data_ratio_index] : 1;
                if (ws_data_ratio <= 0) return -1;
                if (ws_data_ratio == 1) data_ratio_1_processed = true;

                EVf_FlexToc* cache_ws_toc = lv_toc->RetrieveSubToc(ws_data_ratio);
                if (cache_ws_toc == NULL) {
                    // create the WorkSpace TOC in the file
                    cache_ws_toc = lv_toc->CreateSubToc(ws_data_ratio);
                }
                SetCacheWSToc(ws_data_ratio, cache_ws_toc);
            }
        }
        else
	{
	    // this is an instrument specific pattern, the WorkSpace pointer for instrument specific patterns
	    // is always written to ws_data_ratio 0.
            int ws_data_ratio = 0;
	    EVf_FlexToc* cache_ws_toc = lv_toc->RetrieveSubToc(ws_data_ratio);
	    if (cache_ws_toc == NULL) {
		// create the WorkSpace TOC in the file
		cache_ws_toc = lv_toc->CreateSubToc();                         
	    }
            SetCacheWSToc(ws_data_ratio, cache_ws_toc);
	}
    }


    if (Pattern_type.GetDataRatio() == EVP_ExecuteSource) {
	if (IsScanPattern()) {
	    bool opened_ws = FALSE;
	    WSVectorDataStorage* scan_ws_ptr = GetScanWSPtr(opened_ws);
	    if (scan_ws_ptr != NULL)  {
		// create the WorkSpace TOC in the file
		EVf_FlexToc* scan_ws_toc = lv_toc->RetrieveSubToc(EVP_SEC_SCAN_WS);
		if (scan_ws_toc == NULL) {
		    scan_ws_toc = lv_toc->CreateSubToc(EVP_SEC_SCAN_WS);                         
		}
		SetScanWSToc(scan_ws_toc);
	    }
	}
    }

    // The file has been created, switch the file mode to update now.
    file_open_mode = EVf_Update;
    return status;
}

//-------------------------------------------------------------------------------------------------------
// This method will cause the global information in the PatternLV to be written to the flex file, the
// whatever is dirty in the work space to be written, and the LVEntry records to be updated. When all
// of this is done the file will be closed. (this method will return a non zero number if the file was
// not already open or some kind of write error occurs). This method is for the non translated 
  // patternlv objects. This method is called by UpdateFlexFileContents.
//-------------------------------------------------------------------------------------------------------
int PatternLV::
UpdateFlexFileContents()
{
    CHECK_SEM;
    int status	 = 0;
    EVO_TIPattern* pat = (EVO_TIPattern*)TIPatternPtr.dref();
    int data_ratio = Pattern_type.GetDataRatio();
    
    // read the LVEntry section from the .flex file
    int Traread_trans_count  = cache_file_toc->GetValue2();
    
    int domain_index = pat->GetDomainIndex (GetDomainId());
    if (data_ratio == EVP_ExecuteSource && domain_index  == 0) {
	// write the domain groups
	const ShmStringArray* domain_group_names = pat->GetDomainGroupNames();
	const IntArray* period_ratios = pat->GetPeriodRatios();
	const Int2dArray* domain_group_domain_indexes = pat->GetDomainGroupDomainIndexes();
	DomainGroupData* domain_groups = new DomainGroupData(domain_group_names, period_ratios, domain_group_domain_indexes);
	cache_file_toc->SubmitSection(domain_groups);
	delete domain_groups;
	
	// write the domains 
	const ShmStringArray* domain_names = pat->GetDomainNames();
	const IntArray* domain_ratios = pat->GetDomainRatios();
	DomainData* domains = new DomainData(domain_names, domain_ratios);

	cache_file_toc->SubmitSection(domains);
	delete domains;
    }


    int instance = 0;
    EVf_FlexToc* data_ratio_toc = GetDataRatioToc(domain_index, pat, cache_file_toc, instance);
    LVEntryFileData* lv_file_entry = new LVEntryFileData;
    int ok  = data_ratio_toc->RetrieveSection(lv_file_entry, instance);
    if (!ok)
	return -1;
    
    cache_file_toc->SetValue2(pat->GetTranslationCount());
    LVEntryRec* lv_rec_entry = pat->GetLVEntryRec(data_ratio, GetSegmentId(), instance);
    
    // update the LVEntry record in the TIPattern object
    if (lv_rec_entry != NULL) {
	lv_rec_entry->SetPatternSize(GetPatternSizeInternal());
	lv_rec_entry->SetPatternCount(GetPatternCountI());
    }
    
    // Update the LVEntryRec in the Flex file
    lv_file_entry->SetLoadVariationSize(GetPatternSizeInternal());
    lv_file_entry->SetPatternCount(GetPatternCountI());
    lv_file_entry->SetTranslationCount(pat->GetTranslationCount());
    // Increment the LV File Transaction Count of PatternLV before Saving.
    
    // SendPipeline is only valid for single domain/data_ratio patterns
    if (data_ratio > 0 && domain_index ==0) {
	// use Value1 to store the SendPipeline and Value1 to store the MatchPipeline
	lv_file_entry->SetValue1(pat->GetSystemSendPipeline());
	lv_file_entry->SetValue2(pat->GetSystemMatchPipeline());
    }

    data_ratio_toc->SubmitSection (lv_file_entry, instance);
    delete lv_file_entry;
    
    EVP_PatternGroup* pg_ptr	= GetPGPtr();
    EVP_PatternGroup* domain_pins_pg_ptr = GetPGDomainPinsPtr();
    std::vector<unsigned int> uniqueSortedDataRatios = domain_pins_pg_ptr->GetDataRatios(domain_index);
    
    // Get the LV TOC from the file
    EVf_FlexToc* lv_toc = data_ratio_toc->RetrieveSubToc(instance);
    tr_assert(lv_toc);
    
    // open the work space (or get the pointer if it is already open)
    bool opened_ws = FALSE;
    WSVectorDataStorage* ws_ptr	= GetWSPtr(opened_ws);
    
    // write the PatternLV  pins list
    if (FileDirtyBitSet(LV_PinListDirty))  {
	// write the pin list to the file
	PinListData* pin_list = new PinListData(lv_pins);
	lv_toc->SubmitSection(pin_list);
	delete pin_list;
	ClearFileDirtyBits(LV_PinListDirty);
    }
    
    if (Pattern_type.GetDataRatio() == EVP_ExecuteSource) {
	const char* dmsd_pin_list = NULL;
	StringData* string2 = new StringData(dmsd_pin_list);
	data_ratio_toc->SubmitSection(string2, EVP_SEC_PIN_LIST);
	delete string2;
	
#if !defined(STAND_ALONE)
	const Int2dArray* ltog_cellids = GetLtoGCellIds();
	const IntArray* ltog_vectorids = GetLtoGVectorIds();
#endif // !defined(STAND_ALONE)
	
	// the EPF file also contains data that was previous stored in the
	// .cpg file. This section of code will write those pieces of data
	// to the .epf file. if the file format is epf, write the WFTRef,
	// SignalHeader, CellTable VectorIds to the .epf file.
	
	// write the WFTRefs used by the source patternlv.
	if (FileDirtyBitSet(LV_WFTRefsDirty)) {
#if !defined(STAND_ALONE)
	    EVD_SymbolLookup*  wftref_table = &EV_CURTP->Stage2()->GetWFTNameLookup();
	    WFTRefTableData* wftref_data = new WFTRefTableData(&LWFTRefIdtoGWFTRefId, wftref_table);
#else
	    EVD_SymbolLookup*  wftref_table = SAC_TestProg::GetWFTRefLookup();
	    WFTRefTableData* wftref_data = new WFTRefTableData(wftref_table);
#endif // !defined(STAND_ALONE)
	    
	    lv_toc->SubmitSection(wftref_data);
	    delete wftref_data;
	    
	    ClearFileDirtyBits(LV_WFTRefsDirty);
	}
	
	// write the signal header objects that were defined by this pattern object.
	if (FileDirtyBitSet(LV_SignalHeadersDirty)) {
	    
	    // write the names of the SignalHeaders actually used by this pattern object
#if !defined(STAND_ALONE)
	    HeaderIdsUsedData* shdata = new HeaderIdsUsedData(this, &LSHIdtoGSHId);
#else
	    HeaderIdsUsedData* shdata = new HeaderIdsUsedData(this, &HeaderIdsUsedInPat);
	    
#endif // !defined(STAND_ALONE)
	    
	    lv_toc->SubmitSection(shdata);
	    delete shdata;
	    
	    ClearFileDirtyBits(LV_SignalHeadersDirty);
	}
	
	// write the CellTable object of the source patternlv object.
	if (FileDirtyBitSet(LV_CellTableDirty)) {
	    // write the CellTable to the file
	    EVP_CellTable* pattern_cells = &pg_ptr->GetCellTable();
#if !defined(STAND_ALONE)
	    CellTableData* cells = new CellTableData(lv_pins, &LWFTRefIdtoGWFTRefId, ltog_cellids, CPGPatternId, pg_ptr, pattern_cells, SegmentId);
#else
	    CellTableData* cells = new CellTableData(lv_pins, pattern_cells, pg_ptr);
#endif // !defined(STAND_ALONE)
	    cells->SetValue1(Flags.p.DataRatioAliasesDiffer);
	    lv_toc->SubmitSection(cells);
	    delete cells;
	    
	    ClearFileDirtyBits(LV_CellTableDirty);
	}
	
	// write the CellTable object for the source patternlv.
	if (FileDirtyBitSet(LV_VectorIdsDirty)) {
#if !defined(STAND_ALONE)
	    VectorIDData* vectorid_data = new VectorIDData(this, &LWFTRefIdtoGWFTRefId, &LSHIdtoGSHId,
							   &LWFTRefGroupIdtoGroupId, ltog_vectorids, &m_DomainGWIdSupport.GetLocalToGlobalIdLookup(), Flags.p.EnableGWIDs);
	    
#else
	    EVP_IDLookupTable* vector_id_table = SAC_TestProg::GetVectorIdTable(data_ratio);
	    VectorIDData* vectorid_data = new VectorIDData(this, vector_id_table, Flags.p.EnableGWIDs);
#endif // !defined(STAND_ALONE)
	    
	    lv_toc->SubmitSection(vectorid_data);
	    delete vectorid_data;
	    ClearFileDirtyBits(LV_VectorIdsDirty);
	}
	
	
	EVP_PinAliasMapSupportData* evp_pin_aliasmap_data = GetPinAliasMapSupportData();
	
	// write the PatRefReqs for the the source patternlv object.
	if (FileDirtyBitSet(LV_WFTIDsDirty))  {
	    if (Flags.p.EnableGWIDs == TRUE) {
		PerPinAliasMap* alias_maps = &evp_pin_aliasmap_data->GetPerPinAliasMap();
		
#if !defined(STAND_ALONE)
		EVP_IDLookupTable*  gwid_table = &EV_CURTP->Stage2()->GetIdGWIDTable();
		EVP_IDLookupTable*  aliasgroupid_table = &EV_CURTP->Stage2()->GetAliasGroupIDTable();
		IdGWIDData* gwid_data = new IdGWIDData((const EVP_PerSliceIdSupport*)&m_GWIdSupport, &LWFTRefIdtoGWFTRefId, gwid_table, alias_maps, lv_pins);
#else
		EVP_IDLookupTable* gwid_table = SAC_TestProg::GetIdGWIDTable();
		EVP_IDLookupTable* aliasgroupid_table = SAC_TestProg::GetAliasGroupIdTable();
		IdGWIDData* gwid_data = new IdGWIDData((const EVP_PerSliceIdSupport*)&m_GWIdSupport, gwid_table, alias_maps, lv_pins);
#endif
		lv_toc->SubmitSection(gwid_data);
		delete gwid_data;

		// Save the DomainGWId information
		DomainGWIdData* domain_gwid_data = new DomainGWIdData(this, (const EVP_PerSliceIdSupport*)&m_DomainGWIdSupport, (const EVP_PerSliceIdSupport*)&m_GWIdSupport);
		lv_toc->SubmitSection(domain_gwid_data);
		delete domain_gwid_data;
	    }  // end of EnableGWIDs check
#if !defined(STAND_ALONE)
	    PatRefReqListData* pat_reqdata = new PatRefReqListData(lv_pins, ltog_cellids, &LWFTRefIdtoGWFTRefId,
								   &LWFTRefGroupIdtoGroupId, &m_GWIdSupport.GetLocalToGlobalIdLookup(),
								   &lv_wftids, Flags.p.EnableGWIDs);
#else
	    //int wexec_mode = data_ratio;
	    /*if (Pattern_type.GetDataRatio() == EVP_ExecuteSource)
		// the wftids are create as Normal mode ids when compiling the generic pattern.
		// This makes sure the wftids are written for the Generic Pattern file.
		wexec_mode = 1;*/
	    VirtVPtr2dArray* pat_refreq_list = SAC_TestProg::GetPatRefReqs(domain_index);
	    PatRefReqListData* pat_reqdata = new PatRefReqListData(lv_pins, pat_refreq_list,Flags.p.EnableGWIDs);
	    pat_reqdata->SetValue1(data_ratio);
	    
#endif // !defined(STAND_ALONE)
	    lv_toc->SubmitSection(pat_reqdata);
	    delete pat_reqdata;
	    ClearFileDirtyBits(LV_WFTIDsDirty);
	}
	
	// write the PSEL data for the the source patternlv object.
	if ( Flags.p.EnablePSELIds == TRUE  && FileDirtyBitSet(LV_PSELIDsDirty) ) {
	    // Save the PSelId information
	    PSelIdData* pselid_data = new PSelIdData(this, (const EVP_PerSliceIdSupport*)&m_PSelIdSupport);
	    lv_toc->SubmitSection(pselid_data);
	    delete pselid_data;
	    
	    // Save the DomainPSelId information
	    DomainPSelIdData* domain_pselid_data = new DomainPSelIdData(this, (const EVP_PerSliceIdSupport*)&m_DomainPSelIdSupport, (const EVP_PerSliceIdSupport*)&m_PSelIdSupport);
	    lv_toc->SubmitSection(domain_pselid_data);
	    delete domain_pselid_data;

	    ClearFileDirtyBits(LV_PSELIDsDirty);
	}

	// write the direction ids when appropriate driver has enabled the flag.
	if ((Flags.p.EnableDirIds == TRUE) && (FileDirtyBitSet(LV_DirIDsDirty))) {
	    DirIdData* dirid_data = new DirIdData(this, (const EVP_PerSliceIdSupport*)&m_DirIdSupport);
	    lv_toc->SubmitSection(dirid_data);
	    delete dirid_data;

	    // Save the DomainDirId information
	    DomainDirIdData* domain_dirid_data = new DomainDirIdData(this, (const EVP_PerSliceIdSupport*)&m_DomainDirIdSupport, (const EVP_PerSliceIdSupport*)&m_DirIdSupport);
	    lv_toc->SubmitSection(domain_dirid_data);
	    delete domain_dirid_data;

	    ClearFileDirtyBits(LV_DirIDsDirty);
	}  // end of EnableDirId, LV_DirIDsDirty check
	
	
	// Write the EVO Xref Data for the source patternlv if this field is dirty.
	if (FileDirtyBitSet(LV_PatternEVOXrefDirty)) {
	    PatternEvoXrefData* evo_xref_data = new PatternEvoXrefData (EVOXref.dref());
	    lv_toc->SubmitSection(evo_xref_data, 1);	// Always submit as occurance 1
	    delete evo_xref_data;
	    ClearFileDirtyBits(LV_PatternEVOXrefDirty);
	}
	
	// write PinSupportData
	const EVP_PinSupportData* evp_pin_support_data = GetPinSupportData();
	if (evp_pin_support_data != NULL) {
	    PatPinSupportData* pin_support_data = new PatPinSupportData(evp_pin_support_data);
	    lv_toc->SubmitSection(pin_support_data);
	    delete pin_support_data;
	}
	
	// write Pin AliasMap
	
	if (evp_pin_aliasmap_data != NULL) {
	    PinAliasMapSupportData* pin_aliasmap_data = new PinAliasMapSupportData(evp_pin_aliasmap_data);
	    lv_toc->SubmitSection(pin_aliasmap_data);
	    delete pin_aliasmap_data;
	}
	
	// write the PatternLable Table if this field is dirty
	if (FileDirtyBitSet(LV_LabelTableDirty)) {
#if !defined(STAND_ALONE)
	    FractionalBusLabelsData* fb_labels_data = new FractionalBusLabelsData (&PatternLabels, &LLabelIdToGLabelId);
#else
	    FractionalBusLabelsData* fb_labels_data = new FractionalBusLabelsData (&PatternLabels);
#endif // !defined(STAND_ALONE)
	    
	    lv_toc->SubmitSection(fb_labels_data);
	    delete fb_labels_data;
	    ClearFileDirtyBits(LV_LabelTableDirty);
	}
	
	// write the MicroInstruction Table if this field is dirty
	if (FileDirtyBitSet(LV_MicroInstTableDirty))   {
	    MicroInstrTableData* micro_inst_data = new MicroInstrTableData (MicroInstDataPtr.dref(), FALSE);
	    lv_toc->SubmitSection(micro_inst_data);
	    delete micro_inst_data;
	    ClearFileDirtyBits(LV_MicroInstTableDirty);
	}
	
	// write the MicroInstruction Reference Table if this field is dirty
	if (FileDirtyBitSet(LV_MicroInstRefTableDirty))  {
	    MicroInstRefTableData* ref_data = new MicroInstRefTableData (ReferenceTablePtr.dref());
	    lv_toc->SubmitSection(ref_data);
	    delete ref_data;
	    ClearFileDirtyBits(LV_MicroInstRefTableDirty);
	}
	
	// Write the PatternLV Rate Array if this field is dirtry
	if (FileDirtyBitSet(LV_PinTypesDirty))  {
	    EV_HeaderIdArray& ScanHeaderIds = GetScanHeaderIdsSubObj();
	    IntArray& NumScanVectors = GetNumScanVectorsSubObj();
	    PatternLVPinTypeData* ptypes	= new PatternLVPinTypeData(&pin_types, lv_pins, Flags.p.ScanPattern,
									   &ScanHeaderIds, &NumScanVectors);
	    lv_toc->SubmitSection(ptypes);
	    delete ptypes;
	    ClearFileDirtyBits(LV_PinTypesDirty);
	}
	
	// Write the Lwid Transition information if this field is dirty.
	if (FileDirtyBitSet(LV_WFTransitInfoDirty))  {
#if !defined(STAND_ALONE)
	    // mixed signal patterns cell transistions are lcell to lcell in the object
	    const Int2dArray* localtoglobal_cellids = NULL;
	    
	    DNT_CellTransitionFileData* cell_trans = NULL;
	    cell_trans	= new DNT_CellTransitionFileData(&CellTransitionTable, lv_pins, localtoglobal_cellids);
#else
	    DNT_CellTransitionFileData* cell_trans	= new DNT_CellTransitionFileData(&CellTransitionTable, lv_pins, TRUE);
#endif // !defined(STAND_ALONE)
	    
	    lv_toc->SubmitSection(cell_trans);
	    delete cell_trans;
	    ClearFileDirtyBits(LV_WFTransitInfoDirty);
	    
#if !defined(STAND_ALONE)
	    // The cell transitions have been writen to the flex file, now remove the
	    // transition table from shared memory (it is not needed now, it will be
	    // read back into memory as needed).
	    RemoveCellTransitions();
#endif // !defined(STAND_ALONE)
	}
	
	if (FileDirtyBitSet(LV_PatternDefaultsDirty))   {
	    char buff[32];
	    strcpy (buff, EVp_NULL_FILE_STR);
	    
#if !defined(STAND_ALONE)
	    const char *wftref = DefaultWFTName.GetName ();
#else
	    const char *wftref = DefaultWFTName.GetWFTRefName();
#endif // !defined(STAND_ALONE)
	    
	    if (wftref == NULL) wftref = buff;
	    const char *header = NULL;
	    EVO_SignalHeader* hdr = default_header_id.GetHeader();
	    if (hdr != NULL) header = hdr -> GetName();
	    if (header == NULL) header = buff;
	    char *def_vec = DefaultVectorString.dref ();
	    if (def_vec == NULL) def_vec = buff;
	    int use_def = ((wftref != NULL) || (header != NULL) || (def_vec != NULL)) ? 1 : 0;
	    DefaultVectorData *DefData = new DefaultVectorData (use_def, def_vec, wftref, header);
	    lv_toc->SubmitSection(DefData);
	    delete DefData;
	    ClearFileDirtyBits (LV_PatternDefaultsDirty);
	}
	
	if (FileDirtyBitSet(LV_BackgroundVectorDirty))  {
	    EVP_ScanSupportData* scan_support = GetScanSupportData();
	    
	    // write the scan subset definitions
	    ScanSubestDefData* scan_subset_defs = new ScanSubestDefData(scan_support);
	    lv_toc->SubmitSection(scan_subset_defs);
	    delete scan_subset_defs;
	    
#if !defined(STAND_ALONE)
	    BackgroundData* background_data = new BackgroundData(scan_support, lv_pins,
								 ltog_cellids,
								 ltog_vectorids);
#else
	    BackgroundData* background_data = new BackgroundData(scan_support, lv_pins);
#endif
	    lv_toc->SubmitSection(background_data);
	    delete background_data;
	    
#if !defined(STAND_ALONE)
	    DefaultBackgroundData* def_background_data = new DefaultBackgroundData(scan_support, lv_pins,
										   ltog_cellids,
										   ltog_vectorids,
										   this);
#else
	    DefaultBackgroundData* def_background_data = new DefaultBackgroundData(scan_support, lv_pins);
#endif
	    lv_toc->SubmitSection(def_background_data);
	    delete def_background_data;
	    ClearFileDirtyBits (LV_BackgroundVectorDirty);
	}
	
	// write the Pattern Comment if this field is dirty
	if (FileDirtyBitSet(LV_PatternCommentDirty))  {
	    const char* comment = pat->BaseSymbol::GetComment();
	    StringData *pattern_comment = new StringData(comment);
	    lv_toc->SubmitSection (pattern_comment, EVP_SEC_COMMENT);
	    delete pattern_comment;
	    ClearFileDirtyBits(LV_PatternCommentDirty);
	}
	
	// write the SegmentLookup data only for the generic patternlv object. Only the
	// Generic Source will contain a SegmentLookup object also the the data_ratio will
	// be EVP_ExecuteSource, we don't need to write SegmentLookup data for any other objects.
	int exec_mode;
	EV_SegmentLookup* segment_lookup = GetSegmentLookupI();
	if (FileDirtyBitSet(LV_SegmentLookupDirty) && segment_lookup != NULL)  {
#if !defined(STAND_ALONE)
	    EV_SegmentLookupData* segment_lookup_data = new EV_SegmentLookupData(segment_lookup, ltog_vectorids);
#else
	    EV_SegmentLookupData* segment_lookup_data = new EV_SegmentLookupData(segment_lookup);
#endif
	    lv_toc->SubmitSection(segment_lookup_data);
	    delete segment_lookup_data;
	    ClearFileDirtyBits(LV_SegmentLookupDirty);
	}
	
	if (FileDirtyBitSet(LV_PinReferencesDirty))  {
	    IntArray& PinReferenceIds = GetPinReferenceIdsSubObj();
	    IntArray& PinReferenceIdTypes = GetPinReferenceIdTypesSubObj();
	    IntArray& PinReferencePins = GetPinReferencePinsSubObj();
	    ShmStringArray& PinReferencePinsString = GetPinReferencePinsStringSubObj();
	    PinReferenceData* pinref_data = new PinReferenceData(&PinReferenceIds,
									  &PinReferenceIdTypes,
									  &PinReferencePins,
									  &PinReferencePinsString);
	    lv_toc->SubmitSection(pinref_data);
	    delete pinref_data;
	    ClearFileDirtyBits(LV_PinReferencesDirty);
	}

	if (FileDirtyBitSet(LV_SyncRefUsagesDirty)) {
	    Int2dArray& syncRefUsages = GetSyncRefUsagesSubObj();
	    SyncRefUsagesData* syncref_usages_data = new SyncRefUsagesData(&syncRefUsages);
	    lv_toc->SubmitSection(syncref_usages_data);
	    delete syncref_usages_data;
	    ClearFileDirtyBits(LV_SyncRefUsagesDirty);
	}
    }
    
    if (Pattern_type.GetDataRatio() == EVP_ExecuteSource) {

	bool data_ratio_1_processed = false;
	int num_data_ratios = uniqueSortedDataRatios.size();
	for (int data_ratio_index = 0; ((data_ratio_index < num_data_ratios) || (data_ratio_1_processed == false)); ++data_ratio_index) {
	    int ws_data_ratio = (data_ratio_index < num_data_ratios) ? uniqueSortedDataRatios[data_ratio_index] : 1;
	    if (ws_data_ratio <= 0) return -1;
	    if (ws_data_ratio == 1) data_ratio_1_processed = true;
	    EVf_FlexToc* cache_ws_toc = lv_toc->RetrieveSubToc(ws_data_ratio);
	    SetCacheWSToc(ws_data_ratio, cache_ws_toc);
	}

	AddBlockToFile();
    }
    else
    {
	// this is an instrument specific pattern, the WorkSpace pointer for instrument specific patterns
	// is always written to ws_data_ratio 0.
	int ws_data_ratio = 0;

	EVf_FlexToc* cache_ws_toc = lv_toc->RetrieveSubToc(ws_data_ratio);
	SetCacheWSToc(ws_data_ratio, cache_ws_toc);
	tr_assert(cache_ws_toc != NULL);
	WSVectorDataStorage* ratio_ws_ptr = GetDataRatioWSPtr(ws_data_ratio);
	if (ratio_ws_ptr != NULL) {
	    // update the file, create all data
	    status = ratio_ws_ptr->UpdateFile(cache_ws_toc, &GetLabelTable(), TRUE);
	}
	LVFileDirtyBits = LV_GlobalDirtyBitsClear;
    }

    // Write the ScanWorkSpace if the pattern is a scan pattern
    if (Pattern_type.GetDataRatio() == EVP_ExecuteSource) {
	if (IsScanPattern()) {
	    EVf_FlexToc* scan_ws_toc = lv_toc->RetrieveSubToc(EVP_SEC_SCAN_WS);
	    WSVectorDataStorage* scan_ws_ptr = GetScanWSPtr(opened_ws);
	    if (scan_ws_ptr) {
		status = scan_ws_ptr->UpdateFile(scan_ws_toc, NULL, TRUE);
		SetScanWSToc(scan_ws_toc);
	    }
	}
    }
    
    // Close the Flex file and clear the cache pointers
    
    if (cache_file_ptr != NULL && pat->FlexFileShared() == FALSE) {
	cache_file_ptr->CloseFile();
	delete cache_file_ptr;
        ResetCacheFilePtrs();
    }
    
    if (status == 0)
	LVFileDirtyBits = LV_GlobalDirtyBitsClear;
   
    return status;
}


#if !defined(STAND_ALONE)

boolean PatternLV::
ContainsMicroInstr(int type, int inst_value) const
{
  boolean contains_instr = FALSE;

  MicroInstTable* micro_inst_table = MicroInstDataPtr.dref();
  if (micro_inst_table != NULL)  {
    int num_micro_insts = micro_inst_table->GetNumMicroInst();
    for (int micro_index = 0; micro_index < num_micro_insts && contains_instr == FALSE; micro_index++)
      {
	const char* micro = micro_inst_table->GetMicroInstData(micro_index);
	if (micro != NULL)
	  {
	    EVi_RefTable* label_rec = NULL;
	    int num_labels = 0;
	    int inst_type = 0;
	    
	    MicroInstParser* parser = GetMicroInstParser();
	    boolean ok = parser->Validate(micro, inst_type, num_labels, label_rec);
	    switch (type) {
	    case 1: contains_instr = ((parser->Instr() & UTL_GENERIC_TYPE1_MASK) == inst_value) ? TRUE : FALSE; break;
	    case 2: contains_instr = ((parser->Instr() & UTL_GENERIC_TYPE2_MASK) == inst_value) ? TRUE : FALSE; break;
	    case 3: contains_instr = ((parser->Instr3() & inst_value) == inst_value) ? TRUE : FALSE; break;
	    case 4: contains_instr = ((parser->Instr4() & inst_value) == inst_value) ? TRUE : FALSE; break;
	    }

	    FreeRefTable(label_rec, num_labels);
	  }
      }
  }

  return contains_instr;
}

// This method returns true if the pattern contains JSRI or CJSRI micro-instructions.
bool PatternLV::
HasJSRIUsage() const
{
    return (ContainsMicroInstr(1,UTL_GENERIC_JUMP_SUB_INDIRECT) || ContainsMicroInstr(1,UTL_GENERIC_COND_JUMP_SUB_INDIRECT));
}



//-------------------------------------------------------------------------------------------------------
// Reads the PatternLV data from the flex file specifed by the of the pat_name and file_name data members.
// Return value = 0 is the method completed successfully, otherwise a number < 0 is returned. This function
// reads the non translated pattern data for all pattern types. 
//-------------------------------------------------------------------------------------------------------
int PatternLV::
ReadLoadVariationFromFile(int domain_index, int instance)

{

    EVO_TIPattern* pat = (EVO_TIPattern*)TIPatternPtr.dref();
    PatternErrorObject* error_ptr = GetErrorPtr();
    if (error_ptr) error_ptr->SetObjectName(GetName());
    
    int display_error_message = TRUE;
    
    
    EVf_FlexToc* toc = NULL;
    EVf_FlexToc *lv_toc = NULL;
    EVf_FlexToc* data_ratio_toc = NULL;
    EVf_FlexFile *fileptr = OpenFlexFile(file_open_mode, GetExt(), toc, domain_index);
    if (toc == NULL) {
	return -1;
    }

    {

	if (Pattern_type.GetDataRatio() == EVP_ExecuteSource) {
	    if (domain_index  == 0) {
		
		// read the domains 
		ShmStringArray* domain_group_names = pat->GetDomainGroupNames();
		IntArray* period_ratios = pat->GetPeriodRatios();
		Int2dArray* domain_group_domain_indexes = pat->GetDomainGroupDomainIndexes();
		DomainGroupData* domain_groups = NULL;
                domain_groups = new DomainGroupData(domain_group_names, period_ratios, domain_group_domain_indexes);
		int section_data_ok = toc->RetrieveSection(domain_groups);

                delete domain_groups;

		if (section_data_ok == -1) {
		    goto abort_corrupt_file;
		}
	    }
	}

	// Check whether Transaction_count is available in the PatternLV file or not.
	int translationCount = toc->GetValue2();
	pat->SetTranslationCount(translationCount);
	data_ratio_toc = GetDataRatioToc(domain_index, pat, toc, instance, FALSE);
	lv_toc = data_ratio_toc->RetrieveSubToc(instance); // get load variation entry toc
	if (lv_toc == NULL)  // Failed to retreive lventry from the file
	    goto abort_load;
	    
	
	// value1 in the toc is used to specify whether the this object supports whole pattern
	// comments or not.
	Flags.p.ContainsPiplelineInstrs = lv_toc->GetValue1();
	int contains_pattern_comment = true;
	
	// using value2 to specify whether to use hardware or software decompression for pin data.
	int compression_data = lv_toc->GetValue2();
	
	int hardware_decompression = compression_data & 0x1;
	EVP_ScanBinaryType scan_binary_type = (EVP_ScanBinaryType)(compression_data >>1);
	SetScanBinaryType(scan_binary_type);
	
	
	LVEntryFileData* lv_file_entry = new LVEntryFileData;
	int section_data_ok = data_ratio_toc->RetrieveSection(lv_file_entry, instance);
	if (section_data_ok == -1)   {
	    delete lv_file_entry;
	    goto abort_corrupt_file;
	}
	
	
	// update the pattern lv object with the data read from the file.
	// This is needed for the RemapPattern method
	SetPatternCount(lv_file_entry->GetPatternCount());
	SetPatternSize(lv_file_entry->GetLoadVariationSize());
	SetPatternType(lv_file_entry->GetPatternType());
	delete lv_file_entry;
	
	
	const char* pattern_group_name = NULL;
	if (!cpgid.Valid())   {
	    return -1;
	}
	

	
	EVP_PatternGroup *cpg = GetPGPtr();
	pattern_group_name = cpg->GetName();
	
	
	EV_Pgid pat_group_pins = cpgid.GetPatternGroup()->GetUserPins();       // set the pins for the LV
	int pins_in_group = (int)pat_group_pins.Largest()+1;
	
	IntArray& PinDirtyBits  = GetPinDirtyBitsSubObj();
	PinDirtyBits.PreSize(pins_in_group / 32);                // initialize pin dirty bits.
	
	// get the segment id for the pattern
	const char* domain_name = pat->GetDomainName(domain_index);
	// Get the domain id for this pattern object
	SegmentId = EV_CURTP->Stage2()->GetDomainId(domain_name, (int)cpgid);
	pat->UpdateSegmentIdToIndex(domain_index, SegmentId);

	EV_Pgid pattern_pins;
	pattern_pins.Allocate();
	    
	// read 	the pin list from the pattern object
	PinListData* pin_list = new PinListData(pattern_pins);
	section_data_ok = lv_toc->RetrieveSection(pin_list);
	if (pin_list->NumInvalidPins() > 0) {
	    const char* errmsg = pin_list->GetErrorMessage();
	    error_ptr->SetErrorData(errmsg);
	    error_ptr->SetErrorType(pin_list->GetErrorType());
	    delete pin_list;
		goto abort_load;
	}
	delete pin_list;
	lv_pins = pattern_pins;

	if (Pattern_type.GetDataRatio() == EVP_ExecuteSource) {
	    
	    const Int2dArray* ltog_cellids = GetLtoGCellIds();
	    IntArray* ltog_vectorids = (IntArray*)GetLtoGVectorIds();
	    
	    EVP_PinAliasMapSupportData* evp_pin_aliasmap_data = AllocatePinAliasMapSupportData();
	    if (evp_pin_aliasmap_data == NULL) {
		EV_String error_msgd;
		error_msgd.sprintf("Internal Error, cannot get the AliasMap data for pattern %s, aborting the object load", GetName());
		error_ptr->SetErrorData(error_msgd);
		error_ptr->SetErrorType(EVP_AliasMapError);
		goto abort_load;
	    }
	    
	    EVP_PinSupportData* evp_pin_support_data = NULL;
	    
	    {
		// the pattern file is the .epf format file, it contains all the
		// data that was previous stored in the .cpg file. This section of
		// code will read those pieces of data from the .epf file
		
		// This patternlv  is the Generic PatternLV, the gwids, pselids, and dir ids 
		// are stored only in the Generic PatternLV object
		// Enable the use of gwids if required.
		Flags.p.EnableGWIDs = pat->GwidsEnabled();
		
		// Enable the use of psel id if required.
		Flags.p.EnablePSELIds = pat->PSelIdEnabled();
		
		// Enable the use of dir id if required.
		Flags.p.EnableDirIds = pat->DirIdsEnabled();
		
		// Read the WFTRefs used by this pattern object
		EVD_SymbolLookup*  wftref_table = &EV_CURTP->Stage2()->GetWFTNameLookup();
		WFTRefTableData* wftref_data = new WFTRefTableData(&LWFTRefIdtoGWFTRefId, wftref_table);
		section_data_ok = lv_toc->RetrieveSection(wftref_data);
		delete wftref_data;
		
		if (section_data_ok == -1)
		    goto abort_corrupt_file;
		
		
		// Get the PinSupport Data
		
		// read PinSupportData
		evp_pin_support_data = AllocatePinSupportData();
		EVP_ScanSupportData* evp_scan_support_data = AllocateScanSupportData();
		
		if (evp_pin_support_data != NULL) {
		    PatPinSupportData* pin_support_data = new PatPinSupportData(evp_pin_support_data);
		    lv_toc->RetrieveSection(pin_support_data);
		    delete pin_support_data;
		}
		
		if (IsScanPattern()) {
		    // read the scan subset definitions
		    ScanSubestDefData* scan_subset_defs = new ScanSubestDefData(evp_scan_support_data);
		    section_data_ok = lv_toc->RetrieveSection(scan_subset_defs);
		    delete scan_subset_defs;
		    if (section_data_ok == -1)
			goto abort_corrupt_file;
		}
		

		bool pin_lists_and_buses_ok = evp_pin_support_data->ResyncPinListData(domain_index);
		if (pin_lists_and_buses_ok == false) {
		    goto abort_load;
		}

		
		// Read the list of the SignalHeaders used by this pattern object and update
		// the LSHIdtoGSHId list, also read the separator information for each of these
                // signal headers and the syncref names from the default signalheader.
		HeaderIdsUsedData* shdata = new HeaderIdsUsedData(this, &LSHIdtoGSHId, evp_pin_support_data, cpg);
		section_data_ok = lv_toc->RetrieveSection(shdata);
		if (section_data_ok == -1) {
		    delete shdata;
		    goto abort_corrupt_file;
		}
		
		delete shdata;
	    


	    }
	
	
	    // The pattern group does not have any pins defined yet, this will be TRUE for
	    // LogicVision patterns, the first pattern will defined the pins in the group
	    if (pins_in_group  <= 0) {
		int num_signal_headers = LSHIdtoGSHId.LargestDefined() +1;
		EV_HeaderId* ltog_shids = LSHIdtoGSHId.GetArray();
		EV_HeaderId* headers = new EV_HeaderId[num_signal_headers];
		int num_local_headers = 0;
		for (int hindex = 0; hindex < num_signal_headers; hindex++) {
		    if (ltog_shids[hindex].Valid())
			headers[num_local_headers++] =ltog_shids[hindex];
		}
		
		
		EVP_TimesetLookupType ltsa_type = EVP_MixedCards;
		
		cpg->DefineGroupPins(headers, num_local_headers, ltsa_type);
		cpg->DisableSavingSignalHeaders();
		delete[] headers;
		
		pat_group_pins = cpgid.GetPatternGroup()->GetUserPins();       // set the pins for the LV
		pins_in_group = (int)pat_group_pins.Largest()+1;
		
		PinDirtyBits.PreSize(pins_in_group / 32);                // initialize pin dirty bits.
	    }
	
	
	    // make sure the PatternLV pins are the same as the pattern group
	    EV_Pgid check_pins;
	    
	    if (section_data_ok == -1)
		goto abort_corrupt_file;
	    
	    EV_SegmentObj* Segment = NULL;
	    char* error_msg = NULL;
	    if (SegmentId == -1) {
		// segment does not exist yet, add a new user segment
		SegmentId = EV_CURTP->Stage2()->AddDomain(domain_name, (int)cpgid, pattern_pins, error_msg);
		if (SegmentId == -1) {
		    // Display an error and abort the pattern load.
		    error_ptr->SetErrorData(error_msg);
		    // unable to create the new Domain, internal error.
		    error_ptr->SetErrorType(EVP_Error_MixedSegmentModeUser);
		    
		    delete [] error_msg;
		    goto abort_load;
		}
		
		// update the segment id to segment index lookup now that we know the
		// segmentid.
		pat->UpdateSegmentIdToIndex(domain_index, SegmentId);
		
		// Created new named segment, make sure the pins for this segment
		// are also defined in the PatternGroup object.
		int status = cpg->MergeUserPins(pattern_pins, SegmentId, error_msg);
		if (status != 0) {
		    // using pin info to store the pattern group name
		    error_ptr->SetPinInfo(EVP_PinNameUnused, cpg->GetName());
		    error_ptr->SetErrorData(error_msg);
		    
		    // The segment pins are not multually exclusive with the pins
		    // in the PatternGroup.
		    error_ptr->SetErrorType(EVP_Error_PGSegmentsOverlap);
		    
		    delete [] error_msg;
		    goto abort_load;
		}
	    
		Segment = EV_CURTP->Stage2()->GetSegmentObj(SegmentId);
	    } else
		if (SegmentId == 0) {
		    // update the segment id to segment index lookup now that we know the
		    // segmentid.
		    pat->UpdateSegmentIdToIndex(domain_index, SegmentId);
		    
		    // default segment check pattern pins agains pattern_group pins
		    check_pins = pat_group_pins;
		} else {
		    // update the segment id to segment index lookup now that we know the
		    // segmentid.
		    pat->UpdateSegmentIdToIndex(domain_index, SegmentId);
		    
		    // The segment is an existing user segment
		    Segment = EV_CURTP->Stage2()->GetSegmentObj(SegmentId);
		    
		    // named segment, check the pattern pins against the segment pins
		    // The pattern pins and segment pins must be the same set of pins
		    // (pin order does not matter).
		    check_pins = Segment->GetUserPins();
		    
		    // if check_pins is invalid it implies that this segment id was
		    // created by something else, now add the pin data to the
		    // Segment_Obj
		    if (!(check_pins.Valid())) {
			// Make sure the pins for this segment are also defined in the
			// PatternGroup object.
			int status = cpg->MergeUserPins(pattern_pins, SegmentId, error_msg);
			if (status != 0) {
			    // using pin info to store the pattern group name
			    error_ptr->SetPinInfo(EVP_PinNameUnused, cpg->GetName());
			    error_ptr->SetErrorData(error_msg);
			    
			    // The segment pins are not multually exclusive with the pins
			    // in the PatternGroup.
			    error_ptr->SetErrorType(EVP_Error_PGSegmentsOverlap);
			    
			    delete [] error_msg;
			    goto abort_load;
			}
			Segment->SetUserPins(pattern_pins);
			check_pins = pattern_pins;
		    }
		}
	    
	    // make sure the PatternLV object can be placed in this pattern group/segment
	    if (check_pins.Valid() && check_pins != pattern_pins)    {	
		// validate ypins are the same as the domain pins
		if ((int) check_pins == (int)pat_group_pins) {
		    pattern_pins.Deallocate();
		    pattern_group_name = cpg->GetName();
		    error_ptr->SetErrorData(pattern_group_name);
		    error_ptr->SetErrorType(EVP_Error_PatPinsInvalidInGroup);
		}
		else   {
		    error_ptr->SetErrorData(domain_name);
		    error_ptr->SetErrorType(EVP_Error_PatPinsInvalidInSegment);
		}
		goto abort_load;
	    }
	
	    // make the first pattern in the group, redefine the pin order for
	    // that group (retrieving the PinListData, clears the contents of
	    // the pgid, and adds PinGroupData based on the data in the file).
	    // This is done so, subsiquent patterns are more likely to
	    // share the same pgid, instead of having to create and allocate new
	    // PinGroupData for each pattern. Note: this is only done for the
	    // default segment mode.
	    
            if (CPGPatternId == 0 && strcmp(domain_name, "__DFSEG__") == 0)   {
	    //if (CPGPatternId == 0 && domain_name == NULL)   {
		// replace the pattern group pins with this pin list
		pat_group_pins.Copy(pattern_pins);
	    }
	    
	    // check to see if the pin list is different between the patternlv and
	    // the pattern group/segment. If the pins are in different order keep the pgid
	    // contents of pattern_pins, otherwise deallocate the pattern_pins and
	    // set lv_pins to check_pins pgid value.
	    
	    if (((int)pattern_pins != (int)check_pins) && 
		pattern_pins.PinGroupsIdentical(check_pins))   {
                ev_PG_Deallocate((int)pattern_pins);
                pattern_pins.Deallocate();
		lv_pins = check_pins;
	    }
	    else {
		lv_pins = pattern_pins;
	    }
	    
	    // update the TriggerRefId list based on the SignalHeaders used by this pattern
	    UpdateTrigRefIdTrigRefSet(FALSE);

	    EV_HeaderIdArray& ScanHeaderIds = GetScanHeaderIdsSubObj();
	    IntArray& NumScanVectors = GetNumScanVectorsSubObj();
	    PatternLVPinTypeData* ptypes = new PatternLVPinTypeData(&pin_types, lv_pins, &ScanHeaderIds, &NumScanVectors);
	    section_data_ok = lv_toc->RetrieveSection(ptypes);                 // read the pin types info from the file
	    if (section_data_ok == -1) {
		delete ptypes;
		goto abort_corrupt_file;
	    }
	
	    Flags.p.ScanPattern = ptypes->IsScanPattern();
	    delete ptypes;
	    
	    // if user segment names are being used, update the UserAndMuxMode pins
	    // and the UserPgidToMuxPgid lookup in the Segment Object.
	    if (SegmentId > 0) {
		// set the mux mode lookup information in the Segment object.
		Segment->SetUserAndMuxPins(lv_pins, NULL);
		
		// update the UserAndMuxMode pins and lookup in the PatternGroup object.
		// This merges the contents of the pattern group with this segments UserAndMux pins.
		
		// UDIG   need to revisit this for Multi-Domain
		//	    cpg->UpdateMuxModeLookups(lv_pins, UserAndMuxPins, &UserPgidToMuxPgid);
	    }
	    
	    // read Pin AliasMap and verify the AliasMap/AliasMaps that were used to compile the pattern are
	    // the same as when the pattern was compiled. Note: the FlexRead will display errors if the AliasMaps
	    // are not compatible.
	    bool alias_map_mismatch = false;
	    if (evp_pin_aliasmap_data != NULL) {
		PinAliasMapSupportData* pin_aliasmap_data = new PinAliasMapSupportData(evp_pin_aliasmap_data, error_ptr);
		section_data_ok = lv_toc->RetrieveSection(pin_aliasmap_data);
		if (section_data_ok)
		    alias_map_mismatch = pin_aliasmap_data->GetAliasMapStatus();
		delete pin_aliasmap_data;
		if (section_data_ok == -1 || alias_map_mismatch == false) {
		    display_error_message = FALSE;
		    goto abort_load;
		}
		
		// now create fill in the PerPinAliasMap object
		bool status =  evp_pin_aliasmap_data->ResyncPerPinAliasMaps();
		if (status == false) {
		    display_error_message = FALSE;
		    goto abort_load;
		}
	    }
	    
	    CPGPatternId = cpgid.AddDependent(this);                                // add this load variation to the groups dependents
	    if (CPGPatternId < 0) {
		EV_String error_msgd;
		if (CPGPatternId == -2) {
		    error_msgd.sprintf("Error, the Domain configuration for Pattern %s is not compatible with the namespace, aborting pattern object load", GetName());
		    error_ptr->SetErrorData(error_msgd);
		    error_ptr->SetErrorType(EVP_AliasMapError);
		    goto abort_load;
		}
		error_msgd.sprintf("Error, the Alias Maps for Pattern %s are not compatible with the namespace, aborting pattern object load", GetName());
		error_ptr->SetErrorData(error_msgd);
		error_ptr->SetErrorType(EVP_AliasMapError);

		// remove the TIPattern object from the AliasMaps ancestor list.
		PerPinAliasMap& alias_maps = evp_pin_aliasmap_data->GetPerPinAliasMap();
		UNO_AliasMap* defAliasMap = (UNO_AliasMap*)alias_maps. GetDefaultAliasMap();
		if (defAliasMap != NULL)
		    defAliasMap->DelAncestor(pat);

		int num_pins = 0;
		int* pin_list = lv_pins.GetPinList(num_pins);
		for (int pin_index = 0; pin_index < num_pins; pin_index++)  {
		    // Get all the Aliases used for this pin.
		    int pin = pin_list[pin_index];
		    UNO_AliasMap*  pinAliasMap = (UNO_AliasMap*)alias_maps.GetAliasMap(pin);
		    if (pinAliasMap != NULL)
			pinAliasMap->DelAncestor(pat);
		}

		goto abort_load;
	    }
	    
	    // read the pattern CellTable from the file
	    EVP_CellTable* pattern_cells = &cpg->GetCellTable();
	    CellTableData* cells = new CellTableData(lv_pins, &LWFTRefIdtoGWFTRefId, ltog_cellids, CPGPatternId, cpg, pattern_cells, SegmentId);
	    section_data_ok = lv_toc->RetrieveSection(cells);
	    Flags.p.DataRatioAliasesDiffer = (cells->GetValue1() == 1);
	    delete cells;
	    
	    if (section_data_ok == -1)
		goto abort_corrupt_file;
	    IntArray *gtolocalAliasGrpIds = new(BASE_SHMINFO) IntArray(BASE_TYPED_SHMINFO, -1, 5, 0);
	    
	    EVP_IDLookupTable*  gwid_table = NULL;
	    // Are GWIDs expected?
	    if (Flags.p.EnableGWIDs == TRUE && evp_pin_aliasmap_data != NULL && Size > 0) {
		// Read the GWIDs used by this pattern object
		gwid_table = &EV_CURTP->Stage2()->GetIdGWIDTable();
		
		PerPinAliasMap* alias_maps = &evp_pin_aliasmap_data->GetPerPinAliasMap();
		
		IdGWIDData* gwid_data = new IdGWIDData(&m_GWIdSupport, &LWFTRefIdtoGWFTRefId, gwid_table, alias_maps, cpgid, lv_pins);
		section_data_ok = lv_toc->RetrieveSection(gwid_data);
		
		if (gwid_data->FileErrorFound()) {
		    if (error_ptr != NULL) {
			const char* errmsg = gwid_data->GetErrorMessage();
			error_ptr->SetErrorData(errmsg);
			error_ptr->SetErrorType(EVP_Error_GwidFileRead);
		    }
		    delete gwid_data;
		    goto abort_load;
		}
		delete gwid_data;
		if (section_data_ok == -1)
		    goto abort_corrupt_file;

		// Read the DomainGWId used by this pattern object
		DomainGWIdData* domain_gwid_data = new DomainGWIdData(this, &m_DomainGWIdSupport, (const EVP_PerSliceIdSupport*)&m_GWIdSupport);
		section_data_ok = lv_toc->RetrieveSection(domain_gwid_data);
		delete domain_gwid_data;
		if (section_data_ok == -1 )
		    goto abort_corrupt_file;
	    }
	    if (Flags.p.EnablePSELIds == TRUE && Size > 0) {
		// Read the PSELIds used by this pattern object
		PSelIdData* pselid_data = new PSelIdData(this, &m_PSelIdSupport);
		section_data_ok = lv_toc->RetrieveSection(pselid_data);
		if ( pselid_data->FileErrorFound() ) {
		    if ( error_ptr != NULL ) {
			const char* errmsg = pselid_data->GetErrorMessage();
			error_ptr->SetErrorData(errmsg);
			error_ptr->SetErrorType(EVP_Error_InvalidPSELId);
		    }
		    delete pselid_data;
		    goto abort_load;
		}
		delete pselid_data;
		if ( section_data_ok == -1 )
		    goto abort_corrupt_file;

		// Read the DomainPSelId used by this pattern object
		DomainPSelIdData* domain_pselid_data = new DomainPSelIdData(this, &m_DomainPSelIdSupport, (const EVP_PerSliceIdSupport*)&m_PSelIdSupport);
		section_data_ok = lv_toc->RetrieveSection(domain_pselid_data);
		delete domain_pselid_data;
		if (section_data_ok == -1 )
		    goto abort_corrupt_file;
	    }
	    if (Flags.p.EnableDirIds == TRUE && Size > 0) {
		// Read the DirIds used by this pattern object
		EVP_IDLookupTable* dir_table = &EV_CURTP->Stage2()->GetIdDirTable();
		DirIdData* dirid_data = new DirIdData(this, &m_DirIdSupport);
		section_data_ok = lv_toc->RetrieveSection(dirid_data);
		if (dirid_data->FileErrorFound()) {
		    if (error_ptr != NULL) {
			const char* errmsg = dirid_data->GetErrorMessage();
			error_ptr->SetErrorData(errmsg);
			error_ptr->SetErrorType(EVP_Error_InvalidDirectionId);
		    }
		    delete dirid_data; 
		    goto abort_load;
		}
		delete dirid_data; 
		if (section_data_ok == -1)
		    goto abort_corrupt_file;

		// Read the DomainDirIds used by this pattern object
		DomainDirIdData* domain_dirid_data = new DomainDirIdData(this, &m_DomainDirIdSupport, (const EVP_PerSliceIdSupport*)&m_DirIdSupport);
		section_data_ok = lv_toc->RetrieveSection(domain_dirid_data);
		delete domain_dirid_data; 
		if (section_data_ok == -1)
		    goto abort_corrupt_file;
	    }
	
	    // Read the PatRefReqs for this pattern object.
	    int num_user_pins = lv_pins.NumPins();
      EVP_ExecutionMode execmode = Pattern_type.GetDataRatio();
	    
	    // FALSE -> ReadOnlyUsageCounts is FALSE, only read the GCellIds into the PatRefReqTable
	    PatRefReqListData* pat_reqdata = new PatRefReqListData(lv_pins, ltog_cellids, &LWFTRefIdtoGWFTRefId,
								   &LWFTRefGroupIdtoGroupId, &m_GWIdSupport.GetLocalToGlobalIdLookup(), gtolocalAliasGrpIds,
								   num_user_pins, cpg, this, &lv_wftids, FALSE, Flags.p.EnableGWIDs, gwid_table);
	    
	    section_data_ok = lv_toc->RetrieveSection(pat_reqdata);
	    
	    // status will be -1 if the epf contained lcellids equal to -1. This indicates that the
	    // pattern file is corrupt and needs to be recompiled.
	    if (section_data_ok == -1 || pat_reqdata->FileErrorFound()) {
		delete pat_reqdata;
		goto abort_corrupt_file;
	    }
	    
	    delete pat_reqdata;
	    
	    // Read the VectorIds used by this pattern object.
	    VectorIDData* vectorid_data = new VectorIDData(ltog_vectorids, &LWFTRefIdtoGWFTRefId, &LSHIdtoGSHId,
							   &LWFTRefGroupIdtoGroupId, cpg, &m_DomainGWIdSupport.GetLocalToGlobalIdLookup(), Flags.p.EnableGWIDs);
      vectorid_data->SetValue1(execmode);
	    section_data_ok = lv_toc->RetrieveSection(vectorid_data);
	    delete vectorid_data;
	    
	    if ( section_data_ok == -1 )
		goto abort_corrupt_file;
	    
	    
	    // read the  EVO Xref Data
	    PatternEvoXref* evo_xref = new(BASE_SHMINFO) PatternEvoXref(FALSE);
	    PatternEvoXrefData* evo_xref_data = new PatternEvoXrefData (evo_xref);
	    // always read the evo xref section as occurance 1.
	    section_data_ok = lv_toc->RetrieveSection(evo_xref_data, 1);       // read the pattern evo xref into the LV
	    if (section_data_ok == -1) {
		delete evo_xref_data;
		goto abort_corrupt_file;
	    }
	    
	    if (evo_xref->GetNumElements() > 0)
		EVOXref = evo_xref;
	    else
		delete evo_xref;
	    delete evo_xref_data;
	    {
		// read the dmsd pin list string from the file.
		StringData *dmsd_pin_list = new StringData();
		section_data_ok = data_ratio_toc->RetrieveSection (dmsd_pin_list, EVP_SEC_PIN_LIST);
		if (section_data_ok == -1) {
		    delete dmsd_pin_list;
		    goto abort_corrupt_file;
		}
		if(dmsd_pin_list) delete dmsd_pin_list;
	    }
	    
	    
	    if (evp_pin_support_data != NULL) {
		bool data_ratio_ok = evp_pin_support_data->ResyncPerPinData();
		
		if (data_ratio_ok == false) {
		    display_error_message = FALSE;
		    goto abort_load;
		}

		// Call the ResyncPinListData to update based on DataRatios changes
		bool pin_lists_and_buses_ok = evp_pin_support_data->ResyncPinListData(false);
		if (pin_lists_and_buses_ok == false) {
		    goto abort_load;
		}

	    }
	    
	    // fractional bus style labels data.
	    FractionalBusLabelsData* fb_labels_data = new FractionalBusLabelsData (1, &PatternLabels, &LLabelIdToGLabelId);
	    
	    section_data_ok = lv_toc->RetrieveSection(fb_labels_data);           // read the labels table into the LV
	    delete fb_labels_data;
	    if (section_data_ok == -1)
		goto abort_corrupt_file;
	    
	    PatternLabels.EnableBinaryLabelSearch();        // enable binary searches for label names
	    
	    MicroInstrTableData* micro_inst_data = new MicroInstrTableData ();
	    section_data_ok = lv_toc->RetrieveSection(micro_inst_data);       // read the micro inst table into the LV
	    if (section_data_ok == -1) {
		delete micro_inst_data;
		goto abort_corrupt_file;
	    }
	    
	    MicroInstTable* micro_table = micro_inst_data->GetMicroInstTable();
	    if (micro_table != NULL) {
		Flags.p.MicroInstTableUsed = TRUE;
		MicroInstDataPtr   = micro_table;
	    }
	    delete micro_inst_data;
	    
	    MicroInstRefTableData* ref_data = new MicroInstRefTableData ();
	    section_data_ok = lv_toc->RetrieveSection(ref_data);              // read the reference table into the LV
	    if (section_data_ok == -1) {
		delete ref_data;
		goto abort_corrupt_file;
	    }
	    
	    MicroInstRefTable* ref_table = ref_data->GetRefTable();
	    if (ref_table != NULL) {
		Flags.p.ReferenceTableUsed = TRUE;
		ReferenceTablePtr  = ref_table;
	    }
	    delete ref_data;
	    
	    DefaultVectorData* local_default_data = new DefaultVectorData();
	    section_data_ok = lv_toc->RetrieveSection(local_default_data);         // read the default vector data
	    if (section_data_ok == -1) {
		delete local_default_data;
		goto abort_corrupt_file;
	    }
	    
	    if (local_default_data->GetUseDefaultFlag()) {
		char *vec_string = local_default_data->GetVectorString();
		if (strcmp (vec_string, EVp_NULL_FILE_STR) == 0) vec_string = NULL;
		char* header = local_default_data->GetHeaderName();
		if (strcmp (header, EVp_NULL_FILE_STR) == 0) header = NULL;
		char* wftref = local_default_data->GetWFTRefName();
		if (strcmp (wftref, EVp_NULL_FILE_STR) == 0) wftref = NULL;
		if (header != NULL)
		    SetDefaultHeaderId (header);
	    if (wftref != NULL)
		SetDefaultWaveformRef (wftref);
	    if (vec_string != NULL)
		DefaultVectorString.strcpy(vec_string, BASE_TYPED_SHMINFO);
	    ClearFileDirtyBits(LV_PatternDefaultsDirty);    /* These methods fire off dirty system */
	    Flags.p.using_default_vec = TRUE;
	    }
	    
	    if( local_default_data ) delete local_default_data;
	
	    EVP_ScanSupportData* scan_support = AllocateScanSupportData();
	    if (IsScanPattern()) {
		// read the background vector data from the epf file
		BackgroundData* background_data = new BackgroundData(scan_support, lv_pins,
								     ltog_cellids,
								     ltog_vectorids);
		section_data_ok = lv_toc->RetrieveSection(background_data);
		if ((background_data->GetValue1() > 1024 && background_data->GetValue2() == 0) ||
		    ((background_data->GetValue1() > 2048 && background_data->GetValue2() < 2))) {
		    error_ptr->SetErrorType(EVP_Error_PatternNeedsRecompile);
		    goto abort_load;
		}
		delete background_data;
		if (section_data_ok == -1)
		    goto abort_corrupt_file;
		
		DefaultBackgroundData* def_background_data = new DefaultBackgroundData(scan_support, lv_pins,
										       ltog_cellids,
										       ltog_vectorids,
										       this);
		section_data_ok = lv_toc->RetrieveSection(def_background_data);
		delete def_background_data;
		if (section_data_ok == -1)
		    goto abort_corrupt_file;
		
		// store or delete the structure
		if (scan_support->GetNumBackgroundVectors()) {
		    ScanSupportDataPtr = scan_support;
		} else {
		    delete scan_support;
		    ScanSupportDataPtr.Zap();
		}
	    }
	    
	    // get the memory descriptor name if it exists
	    StringData mds_name;
	    section_data_ok = lv_toc->RetrieveSection(&mds_name, EVP_SEC_MEM_DESC);             // get the name of the memory descriptor
	    if (section_data_ok == -1) {
		goto abort_corrupt_file;
	    }
	    

	    // retrieve the pattern comment if the patternLV object supports it.
	    if (contains_pattern_comment) {
		StringData *pattern_comment = new StringData();
		section_data_ok = lv_toc->RetrieveSection (pattern_comment, EVP_SEC_COMMENT);                      // get the pattern comment
		if (section_data_ok == -1) {
		    delete pattern_comment;
		    goto abort_corrupt_file;
		}
		
		const char* pat_comment = pattern_comment->GetName();
		if (pat_comment != NULL)
		    pat->PutComment(pat_comment);
		if( pattern_comment ) delete pattern_comment;
	    }
	    
	    // Create the SegmentLookup object a read the data from the file.
	    
	    EV_SegmentLookup* segment_lookup = GetSegmentLookupI();
	    
	    // The segment lookup object is only created for the Generic Source PatternLV objects.
	    // If this is not a Generic Source then segment_lookup will be NULL and we will not read
	    // any data from the file.
	    if (segment_lookup != NULL) {
		EV_SegmentLookupData* segment_lookup_data = new EV_SegmentLookupData(segment_lookup, ltog_vectorids);
		section_data_ok = lv_toc->RetrieveSection(segment_lookup_data);
		delete segment_lookup_data;
		if (section_data_ok == -1)
		    goto abort_corrupt_file;
		SegmentLookup = segment_lookup;
	    }
	    
	    // read the PatternLVLookupTable object if this pattern is a source pattern
	    // read the PinReference Reference information
	    CharPtrArray error_message;
	    
	    IntArray& PinReferenceIds = GetPinReferenceIdsSubObj();
	    IntArray& PinReferenceIdTypes = GetPinReferenceIdTypesSubObj();
	    IntArray& PinReferencePins = GetPinReferencePinsSubObj();
	    ShmStringArray& PinReferencePinsString = GetPinReferencePinsStringSubObj();
	    PinReferenceData* pinref_data = new PinReferenceData(&PinReferenceIds,
									  &PinReferenceIdTypes,
									  &PinReferencePins,
									  &PinReferencePinsString,
									  &error_message);
	    section_data_ok = lv_toc->RetrieveSection(pinref_data);
	    if (pinref_data->GetErrorFlag() == TRUE) {
		// errors were found in the PinReferences - display the error messages.
		int num_pin_refs = GetNumPinReferences();
		for (int refindex = 0; refindex < num_pin_refs; refindex++) {
		    if (error_message[refindex] != NULL) {
			// error found for this reference, display the error message
			UTL_ReferenceType reftype = GetPinReferenceType(refindex);
			PatternObjErrors errortype = EVP_Error_InvalidSendRef;
			switch (reftype) {
			case UTL_PAT_REF_DSPSend: errortype = EVP_Error_InvalidSendRef; break;
			case UTL_PAT_REF_RegSend: errortype = EVP_Error_InvalidRegSendRef; break;
			case UTL_PAT_REF_Capture: errortype = EVP_Error_InvalidCaptureRef; break;
			case UTL_PAT_REF_Align:   errortype = EVP_Error_InvalidAlignRef; break;
			}
			error_ptr->SetErrorData(error_message[refindex]);
			error_ptr->SetErrorType(errortype);
			error_ptr->DisplayErrorMsg(0);
		    }
		}
	    }
	    
	    delete pinref_data;
	    ClearFileDirtyBits(LV_PinReferencesDirty);
	    if (section_data_ok == -1)
		goto abort_corrupt_file;
	    
	    // Read the SyncRefUsage data
	    Int2dArray& SyncRefUsages = GetSyncRefUsagesSubObj();
	    SyncRefUsagesData* syncref_usages_data = new SyncRefUsagesData(&SyncRefUsages);
	    section_data_ok = lv_toc->RetrieveSection(syncref_usages_data);
	    delete syncref_usages_data;
	    if (section_data_ok == -1)
		goto abort_corrupt_file;

	    ClearFileDirtyBits(LV_SyncRefUsagesDirty);
	
	    // Check the micro instructions to make sure they are all valid.
	    
	    std::vector<int> label_locations;
	    char* badinst = new char[256];
	    if (CheckForValidMicroInstr(badinst,label_locations) == FALSE) {
		// check for valid micro instructions
		error_ptr->SetErrorType(EVP_Error_PatternInvalidMicros);
		delete[] badinst;
		goto abort_load;
	    }
	    delete[] badinst;
	    
	} else { //translated pattern LV Object
            //If the pattern pgid is the same as the generic pdig we can save a pgid
            if (GetGenericPatternLV()->GetLVPins().PinGroupsIdentical(lv_pins)){
                ev_PG_Deallocate((int)lv_pins);
                lv_pins.Deallocate();
                lv_pins = GetGenericPatternLV()->GetLVPins();
            }
	}

	    
	if (fileptr != NULL && pat->FlexFileShared() == FALSE)  {
	    fileptr->CloseFile();                           // close the file for now, reopen to page
	    delete fileptr;                                 // in block data to the work space.
	}
	
	LVFileDirtyBits = LV_GlobalDirtyBitsClear;
	
	return 0;
    }
    
 abort_corrupt_file:
    
    if (error_ptr != NULL)
	error_ptr->SetErrorType(EVP_Error_CorruptEpfFile);
    
 abort_load:
    
    if (error_ptr != NULL && error_ptr->GetErrorCount() == 0)
	error_ptr->SetErrorCount(1);                               // set an error so the pattern group will not be destructed
    
    // display the error message
    if (display_error_message)
	error_ptr->DisplayErrorMsg(0);
    
    fileptr->CloseFile();
    delete fileptr;
    
    // we are closing the file because of an error, disable the sharing.
    if (pat->FlexFileShared() == TRUE)
	pat->DisableFlexFileSharing ();
    
    return -1;
}














#endif // !defined(STAND_ALONE)

//-------------------------------------------------------------------------------------------------------
// Returns the size of the largest vector (aprroximately. Normally a vector will be no larger than
// 2x MaxPins, but scan vectors can be considerably larger than this. This method returns the size of
// the largest scan vector + MaxPins, or MaxPins*2 if there are no scan vectors in the program. It does
// this by finding all the signal headers that are Scan headers, and calculating there size based on
// the ChainLength and number of scan pins.
//-------------------------------------------------------------------------------------------------------
int PatternLV::
GetMaxVectorStringSize(int& ScanVector)
{
  // check to see if any of the signal headers used in this program contain
  // scan chains. If so find the number of aliases that can be in a vector
  // max_scan_chain_length* num_scan_pins. If this number is
  // greater than MAX_PINS *4, create the vec_buffer to be max_chain_len + MAX_PINS
  
  int max_scan_aliases = 0;
  int num_signal_headers = TR_GetNumOfNames(EV_SIGNAL_HEADER);
  
  // create temp storage for names
  char** temp_list = new char*[num_signal_headers];
  for (int count = 0; count < num_signal_headers; count++)
    temp_list[count] = new char[81];
  
  // get the names of the pattern groups
  TR_GetNameList(temp_list, num_signal_headers, 80, EV_SIGNAL_HEADER);
  for (int index = 0; index < num_signal_headers; index++)
    {
      EVO_SignalHeader *sh = (EVO_SignalHeader*)TR_FindSymbol(temp_list[index], EV_SIGNAL_HEADER);
      if (sh)
	{
	  int chain_length = sh->GetMaxScanChainLength();
	  if (chain_length > 0)
	    {
	      ScanVector = TRUE;
	      // check to see how many signals are scan signals
	      int num_signals = sh->GetNumSignals();
	      int num_scan_pins = 0;
	      for (int si = 0; si < num_signals; si++)
		if (sh->IsScanPinI(si))
		  num_scan_pins++;
	      
	      int total_scan_aliases = num_scan_pins * chain_length +2;
	      if (total_scan_aliases > max_scan_aliases)
		{
		  max_scan_aliases  = total_scan_aliases;
		}
	    }
	}
    }
  
  int buffer_size = MAX_PINS*4;
  if (max_scan_aliases > MAX_PINS*4)
    buffer_size = max_scan_aliases + MAX_PINS;

  if( temp_list )
  {
     for( int ii = 0; ii < num_signal_headers; ii++ )
        if( temp_list[ii] ) delete[] temp_list[ii];
     delete[] temp_list;
  }

  return buffer_size;

}

//-------------------------------------------------------------------------------------------------------
// Returns the number of scan vectors that are contained by this pattern.
//-------------------------------------------------------------------------------------------------------
int PatternLV::
GetNumScanVectors()
{
  if (Pattern_type.GetDataRatio() > 1) return 0;

  EV_HeaderIdArray& ScanHeaderIds = GetScanHeaderIdsSubObj();
  IntArray& NumScanVectors = GetNumScanVectorsSubObj();
  int num_scan_header_ids = ScanHeaderIds.LargestDefined() +1;
  EV_HeaderId* scan_header_ids = ScanHeaderIds.GetArray();
  int num_scan_vectors = 0;

  for (int index = 0; index < num_scan_header_ids; index++)
    {
      EV_HeaderId header_id = scan_header_ids[index];
      if (header_id.Valid())
	num_scan_vectors += NumScanVectors[(int)header_id];
    }

  return num_scan_vectors;
}

  const int msdi_invalid_kap_alias = 0x20000000;


//-------------------------------------------------------------------------------------------------------
// Check for valid aliases in MSDI KAP patterns. The return value is 0 if there are no
// errors, and non zero if there are errors. This method will return a list of the
// invalid aliases that were found and a encoded error type in the upper 16 bits of
// the alias. 
//-------------------------------------------------------------------------------------------------------
int PatternLV::
CheckMsdiKapAliases (UNO_AliasMap* pin_alias_map, 
		     const int* kap_aliasids, 
		     int* invalid_aliases,
		     int   num_kap_aliases,
		     int& num_alias_errors)
{
  int status = 0;

  // check to make sure the events being used are all valid event types for MSDI KAP patterns
  boolean valid_kap_cell = TRUE;
  for (int kindex = 0; kindex < num_kap_aliases; kindex++)
      {
	char kap_alias =  pin_alias_map->AliasIdToAlias(kap_aliasids[kindex]);
	UNAM_DIR direction = pin_alias_map->GetAliasDirection(kap_alias);

	if (direction != UNAM_DIR_INPUT && direction != UNAM_DIR_MASK)
	{
	  // error invalid KAP alisid found
	  if (num_alias_errors < num_kap_aliases)
	    {
	      invalid_aliases[num_alias_errors] = (kap_alias | msdi_invalid_kap_alias);
	      num_alias_errors++;
	    }
	  status = -2;
	}
    }

return status;
}
  


#if defined(STAND_ALONE)



//------------------------------------------------------------------------------------------------
// Check the aliases used on a specific pin in the PatRefReqTable to see if there is an invalid
// alias used. Returns an array of invalid aliases found, and the number of invalid aliases found.
// Note: it is the users resposibility to delete the array when they are done with the results.
//------------------------------------------------------------------------------------------------
int* PatternLV::
CheckPatRefReqPin(PerPinAliasMap& AliasMap, EVP_PatRefReqTable& merged_refreqs, int pin, 
		  EVP_IdContentType& cell_type, int& num_alias_errors, int& status)

{

  int* invalid_aliases = NULL;
  num_alias_errors = 0;

  // The stand alone compiler stores the pat ref req table differently
  // than the enVision version. Usage counts are kept at the index corresponding
  // to the cellid. Because of this, the code to get the aliases used is
  // different (For a more complete description of this see the comment in
  // PatternGroupCompile..cxx, for the SAC_PatRefRefreqs object.
  int* cellid_usage =  merged_refreqs.GetCellIDList(pin);
  int num_gcellids = 0;
	
  
  // to find the number of cellids used we need to look at the array
  // and find all cellids which have usage counts > 0.
  int num_cells_used  = merged_refreqs.GetNumCellIdsUsed(pin);
  if (num_cells_used > 0)  {
      cellid_usage = merged_refreqs.GetCellIDList(pin);
      for (int cindex =0; cindex < num_cells_used; cindex++) {
	  if (cellid_usage[cindex] > 0)
	      num_gcellids++;
      }
  }

  int num_scan_gcellids = 0;
  //create memory for scan cell aliases.
  char* scan_cell_aliases = NULL; 
  boolean kap_pattern = FALSE;
  if (num_gcellids > 0)  {
      
      if (Pattern_type.GetPatternContent() == UTL_KAP_PAT)  {
	  kap_pattern = TRUE;
      }
      
      
      // create memory for the invalid cellids
      invalid_aliases = new int[num_gcellids];
      
      int num_ids = num_gcellids * 2 + 1;
      scan_cell_aliases = new char[num_ids];
      memset(scan_cell_aliases, 0, num_ids);
      
      int kap_cell_index = 0;
      int kap_aliasids[num_ids];
      // look for all these aliases in the AliasMap object
      int current_cell = 0;
      for (int cindex = 0; cindex < num_gcellids; cindex++) {
	  
	  // get the next cellid in the list
	  while (cellid_usage[current_cell] == 0)
	      current_cell++;
	  
	  // decode the cell id. The cellid is stored by encoding the cellid and
	  // cell type into the index. this is done by left shifting the cellid
	  // and oring the cell_type
	  int cellid = current_cell >> EVP_GCELL_TYPE_SIZE;  
	  int gcelltypev = current_cell & SAC_GCELL_TYPE_MASK;
	  
	  EVP_GCellType idtype  (gcelltypev << 28);
	  cell_type = idtype.GetTypeContent();
	  
	  // get the alias character used by this cellid on the current pin. First
	  char aliasChar = cpgid.GetPatternGroup()->GetAlias(pin, cellid);
	  
	  
	  if(cell_type == EVP_ScanId)
	    {
	    char tmp[3];
	    sprintf(tmp, "%c%c", aliasChar, (cindex < num_gcellids - 1) ? ',': ' ');
	    strcat(scan_cell_aliases, tmp);
	    num_scan_gcellids++ ;
	    }
	  
	  int aliasid  = AliasMap.GetAliasId(pin, aliasChar);
	  if (kap_pattern && aliasid != EVW_InvalidAlias)
	      kap_aliasids[kap_cell_index++] = aliasid;
	  if (aliasid == EVW_InvalidAlias)
	    {
	      int aindex = 0;
	      // check to see if this alias is alread in the list
	      for (aindex = 0; aindex < num_alias_errors && invalid_aliases[aindex] != aliasChar; aindex++);
	      if (aindex >= num_alias_errors)
		{
		  invalid_aliases[num_alias_errors] = aliasChar;
		  num_alias_errors++;
		}
	    }
	  
	  current_cell++;
	}
      

      int max_scan_cells = 4;
      EVP_DigitalId dig_type("D96");
      if ((int)dig_type == (int)(Pattern_type.GetDigitalType()))
	max_scan_cells = 6;

      if (num_scan_gcellids > max_scan_cells) 
	{
	  // invalid number of gcellids - at most 4 allowed on scan pins
	  PatternErrorObject* error_ptr = GetErrorPtr();
	  if (error_ptr != NULL) {
	    error_ptr->SetErrorType(EVP_Error_ExceeededScanGCellIds);
	    error_ptr->SetPinInfo(EVP_PinNameData, EV_Pgid(pin).GetName());
	    error_ptr->SetErrorData(EV_NS(scan_cell_aliases));
	    error_ptr->SetErrorDataNum(num_scan_gcellids);
	    (void)error_ptr->DisplayErrorMsg(0);
	  }
	  status = -1;  
	}
      
      if (kap_pattern) {
	  UNO_AliasMap* pinAliasMap = (UNO_AliasMap*)AliasMap.GetAliasMap(pin);
	  if (pinAliasMap != NULL)
	      CheckMsdiKapAliases(pinAliasMap, kap_aliasids, invalid_aliases, num_gcellids, num_alias_errors);
      }
      
      
      if(scan_cell_aliases)
	{
	  delete [] scan_cell_aliases;
	  scan_cell_aliases = NULL;
	}
      
      if (num_alias_errors == 0)
	{
	  delete[] invalid_aliases;
	  invalid_aliases = NULL;
	}
    }
  
  return invalid_aliases;
}




//-------------------------------------------------------------------------------------------------------
// Checks to see if any of alias characters used by the pattern are not
// valid alias characters (not in the pattern group waveform table for the
// pin they were used on. This is done by getting the alias characters that
// were used from the PatRefReqTable object and then checking these against
// PerPinAliasMap object.  This method will be called at the end of the pattern 
// compile (if in STAND_ALONE mode this prevents checking alias characters when 
// each vector is compiled, a waits until the end of the compile to check all the alias
// characters. If not in STAND_ALONE mode the alias characters will always be
// checked for validity during compile.
//-------------------------------------------------------------------------------------------------------
int PatternLV :: 
CheckInvalidAlias()
{
  int status = 0;
  // return if check does not need to be performed
  if (Flags.p.Translated_LV == TRUE) return status;
  EVO_TIPattern* pat    = (EVO_TIPattern*)TIPatternPtr.dref();

  EVP_PinAliasMapSupportData* pinAliasMapDataSupportPtr = AllocatePinAliasMapSupportData();
  if (pinAliasMapDataSupportPtr == NULL) return -1;
  PerPinAliasMap AliasMap = pinAliasMapDataSupportPtr->GetPerPinAliasMap();

  int domain_index = pat->GetDomainIndex (GetDomainId());
  int num_data_ratios = SAC_TestProg::GetNumPatRefReqDataRatios(domain_index);
  SAC_PatRefReqTable merged_refreqs;

  // enable caching for the VectorIdTable for the current execmode
  EVP_IDLookupTable* vectorid_table = EVP_VectorID::GetVectorIdTable();
  vectorid_table->EnableCache();

  // Create a merged list of all the wftids used in the pattern for all the data ratios used.
  for (int data_ratio = 0; data_ratio < num_data_ratios; data_ratio++) {

      VirtVPtrArray* PatRefReqList = SAC_TestProg::GetPatRefReqList(domain_index, data_ratio);
      if (PatRefReqList == NULL) continue;

      int num_wftids = PatRefReqList->LargestDefined() +1;
  
      if ((Pattern_type.GetPatternContent() == UTL_KAP_PAT) && (num_wftids > EV_MAX_KAP_WFTREF)) {
	  // invalid alias - WFCell needs high/low pair
	  PatternErrorObject* error_ptr = GetErrorPtr();
	  if (error_ptr != NULL) {
	      error_ptr->SetErrorType(EVP_Error_ExceeededKapWftids);
	      error_ptr->SetErrorData(EV_NS(Pattern_type.GetName ()));
	      error_ptr->SetErrorDataNum(num_wftids);
	      (void)error_ptr->DisplayErrorMsg(0);
	  }
	  status = -1;
      }

      // merge the PatRefReqTables for all the wftids into one PatRefReqTable
      for (int wftid_index = 0; wftid_index < num_wftids; wftid_index++)  {
	  EVP_PatRefReqTable* source_refreqs = NULL;
	  source_refreqs = (EVP_PatRefReqTable*)((*PatRefReqList)[wftid_index].dref());
	  if (source_refreqs != NULL)
	      merged_refreqs.MergeAndExpand(*source_refreqs);
      }
  }


  // mask bits used by the invalid alias list so we can mark where the cell is invalid
  // (normal mux pin,.
  const int invalid_alias_mask = 0x000000FF;
  
  // check the alias in the merged refreq table
  int num_pins = merged_refreqs.GetNumPins();
  int file_closed = FALSE;
  if (num_pins > 0)   {
      int* pin_list = lv_pins.GetPinList(num_pins);
      for (int pin_index = 0; pin_index < num_pins; pin_index++)  {
	  // Get all the Aliases used for this pin.
	  int pin = pin_list[pin_index];
	  int num_alias_errors = 0;
	  EVP_IdContentType cell_type;

	  int* invalid_aliases = CheckPatRefReqPin(AliasMap, merged_refreqs, pin, cell_type, num_alias_errors, status);
	  
	  // check to see if there are any errors on the user_pin or mux_partner_pin.
	  if (num_alias_errors > 0 )
	    {
	     
	      if (file_closed == FALSE)
		{
		  // close the file to update the tocs and vtoc contents. Leave sharing
		  // enabled.
		  EVf_FlexFile* flexfile = pat->GetSharedFlexFile();
		  if (flexfile != NULL) {
		    flexfile->CloseFile();
		    delete flexfile;
		    pat->DisableFlexFileSharing();
		    pat->EnableFlexFileSharing();
		    file_closed = TRUE;
		  }
		}

	      for (int invalid_alias_index = 0; invalid_alias_index < num_alias_errors; invalid_alias_index++)
		{
		  int invalid_alias = invalid_aliases[invalid_alias_index] & invalid_alias_mask;

		  char vector_str[MAX_VECTOR_STR_SIZE + 255];
		  int display_vector_string = FALSE;
		  GetInvalidAliasVectorList(invalid_alias, cell_type, pin, display_vector_string,
					    vector_str, MAX_VECTOR_STR_SIZE+255);
		      
		  // invalid alias - WFCell needs high/low pair
		  PatternErrorObject* error_ptr = GetErrorPtr();
		  if (error_ptr != NULL) {
		    int vec_index = 0;
		      {
			PatternObjErrors error_type = EVP_Error_InvalidAlias;
			if ( invalid_aliases[invalid_alias_index] & msdi_invalid_kap_alias)
			  error_type = EVP_Error_InvalidMsdiKapAlias;

			error_ptr->SetErrorType(error_type);
		      }

		    error_ptr->SetPinInfo(EVP_PinNameData, EV_Pgid (pin).GetName());
		    // retrieve index in vector string of pin with invalid alias
		    EV_HeaderId header_id = VectorIDdata.GetHeaderID();
		    
		    
		    if (display_vector_string)
		      {
			  GetDataForPin(pin, vector_str, vec_index, header_id, 0);
			error_ptr->SetErrorDataNum(vec_index);
		      }
		    else
		      // index of -1, means don't display the vector string part of the
		      // error message.
		      error_ptr->SetErrorDataNum(-1);
		    
		    error_ptr->SetErrorData(vector_str);
		    error_ptr->SetErrorLocation(invalid_alias);
		    (void)error_ptr->DisplayErrorMsg(0);
		  }
		  status = -1;
		}
	      delete [] invalid_aliases;

	    }
	}
    }
  
  // remove workspace if it was opened due to errors
  bool opened_ws = FALSE;
  WSVectorDataStorage* ws_ptr = GetWSPtr(opened_ws);
  if (ws_ptr != NULL && ws_ptr->WSRemovable())
  {
    CloseSession();
  }

  vectorid_table->DisableCache();
  return status;
}

//-----------------------------------------------------------------------------------------
// This method generates a list of vectors with an invalid alias on a given pin.
//-----------------------------------------------------------------------------------------
#define MAX_ALIAS_ERR 10
void PatternLV::
GetInvalidAliasVectorList(int invalid_alias,
			  EVP_IdContentType ,    // celltype, commented out to remove compiler warnings
			  int pin, 
			  int& display_vector_string,  //pin_error,
			  char* err_string, 
			  int err_string_size)
{

    // UDIG HELP SCAN

  bool opened_ws = FALSE;
  display_vector_string = FALSE;
  WSVectorDataStorage* ws_ptr	= GetWSPtr(opened_ws);
  if (ws_ptr == NULL)
    {
      OpenSession(EV_WS_RANDOM, TRUE);
      ws_ptr = GetWSPtr(opened_ws);
    }
  int16* pin_data = NULL;
  int num_err = 0;
  int vec_num[MAX_ALIAS_ERR];
  int offset = 0;
  int num_vectors = 0;
  int64* scan_offsets = NULL;

  EVP_PatternGroup* pg_ptr = GetPGPtr();
  if (pg_ptr == NULL) return;
  int pin_data_ratio = pg_ptr->GetPinDataRatio(pin);
  ws_ptr = GetDataRatioWSPtr(pin_data_ratio);

  char check_alias = (char) invalid_alias;
  int num_blocks = ws_ptr->GetNumBlocks();
  for (int block_num = 0; block_num < num_blocks; block_num++)
    {
      if (num_err >= MAX_ALIAS_ERR) break;

      pin_data = ws_ptr->GetPinVectorBlock(block_num, pin, offset, num_vectors);
      offset = offset / pin_data_ratio;
      num_vectors = num_vectors / pin_data_ratio;
      VectorOffsetData *vector_block = (*ws_ptr->GetOffsetArray())[block_num].dref();
      int scan_block = IsScanPattern() && vector_block->IsScanBlock();
      if (scan_block)
	  scan_offsets = vector_block->GetScanOffsets();

      int vec_error = FALSE;
      for (int index = 0; index < num_vectors; index++)
	{
 	  if (num_err >= MAX_ALIAS_ERR) break;
	  
	  for (int dr_index = 0; dr_index < pin_data_ratio; ++dr_index) {
	  char pat_alias = cpgid.GetPatternGroup()->GetAlias(pin, pin_data[index * pin_data_ratio + dr_index]);
	  // scan_offsets == 0 , only check non scan vectors, the background vectors are check below
	  // if the offending alias is not found on the vectors.
	  if (((scan_offsets == NULL && scan_block == false) || (scan_block == true &&  scan_offsets[index * pin_data_ratio + dr_index] == 0)) && pat_alias == check_alias)
	    vec_error = TRUE;
	  }

	  if (vec_error)
	  {
	    int vec_loc = offset + index;
	    if (num_err == 0)
	    {
	      char *header = NULL;
	      char *wave = NULL;
	      GetVectorData (vec_loc, err_string, err_string_size,
			     (const char**)&wave, (const char**)&header);
	    }
	    vec_num[num_err] = offset + index;
	    num_err++;
	    vec_error = FALSE;
	  }
	}
    }

    if (num_err > 0)
    {
	char tstring[20];
	if (strlen(err_string) > MAX_VECTOR_STR_SIZE)
	  {
	    err_string[0] = '\0';
	    display_vector_string = FALSE;
	  }

	else
	  strcat(err_string, "\n");

	strcat(err_string,"Lines containing this invalid alias character include:");
	for (int index = 0; index < num_err; index++)
	  {
	    int evo_line = 0;
	    GetEVOLineNumber(vec_num[index], evo_line);
	    sprintf(tstring," %d,", evo_line);
	    strcat(err_string, tstring);
	  }
	int len = strlen(err_string);
	err_string[len-1] = '\0';
    }
    else {
	// The error was not found in the normal vectors, so now check the
	// background vectors.
	err_string[0] = '\0';
	int num_background = GetNumBackgroundVectors();
	if (num_background != 0) {
	    int bg_start = (GetDefaultBackgroundDefined())? 0 : 1;
	    // loop through all of the background vectors and check for invalid alias
	    for (int bg_index = bg_start; bg_index < num_background; bg_index++) {
		int16 *background_data = GetBackgroundVectorData(bg_index);
		char pat_alias = cpgid.GetPatternGroup()->GetAlias(pin, background_data[pin]);
		if (pat_alias == check_alias) {
		    // invalid alias found - write background vector and error string
		    int background_str_index = GetBackgroundStrIndex(bg_index);
		    const char* background_id = GetBackgroundId(background_str_index);
		    const char* background_str = GetBackgroundVectorString(background_id);
		    strcat(err_string, background_str);
		    strcat(err_string,"\nInvalid alias character in background vector:");
		    strcat(err_string, background_id);
		    break;
		}
	    }
	}
    }
}
#endif // defined(STAND_ALONE)

#if !defined(STAND_ALONE)



//-------------------------------------------------------------------------------------------------------
// This method initialize the decompile pattern cache. It is used if the 
// calling programs needs to decompile a large number of vectors. It should
// be called before any call to GetVectorData.
//-------------------------------------------------------------------------------------------------------
void PatternLV::
InitPatternDecompile(int start_vector, int all_vectors)
{
  if (Size == 0) return;
  
  EVP_PatternGroup *cpg = GetPGPtr();
  EVP_PatternGroup* pg_ptr	= GetPGPtr();


  int largest_pin = (int)lv_pins.Largest();
  CellIdToAlias = new char*[largest_pin+1];
  CellIdToColor = new char*[largest_pin+1];
  memset (CellIdToAlias, 0, sizeof(char*)*largest_pin+1);
  memset (CellIdToColor, 0, sizeof(char*)*largest_pin+1);

  const Int2dArray* lcelltocellid = GetLtoGCellIds();

  EVP_ScanSupportData* scanSubObj = NULL;
  if (IsScanPattern()) {
      scanSubObj = GetScanSupportData();
      if (scanSubObj != NULL) {
	  ScanIdToCellId = new int16*[largest_pin+1];
	  memset (ScanIdToCellId, 0, sizeof(int16*)*largest_pin+1);
	  Word2dArray& scan_lookup =  scanSubObj->GetScanidToCellidLookup();
	  int num_pins = scan_lookup.LargestDefined() +1;
	  for (int pin = 0; pin < num_pins; pin++) {
	      
	      if (scan_lookup[pin].LargestDefined() > 0)
		  ScanIdToCellId[pin] = (int16*)scan_lookup[pin].GetArray();
	  }
      }
  }


  int num_pins = 0;
  int* pin_list = lv_pins.GetPinList(num_pins);
  for (int pin_index = 0; pin_index < num_pins; pin_index++)
    {
      int pin = pin_list[pin_index];
      int num_cells = pg_ptr->GetNumCells(pin);

      // number of local cellids (pattern data is stored as local ids in the
      // workspace
      int num_lcells = (*lcelltocellid)[pin].LargestDefined() +1;
      if (num_lcells > num_cells)
          num_cells = num_lcells;

      CellIdToAlias[pin] = new char[num_cells];
      CellIdToColor[pin] = new char[num_cells];


      for (int cellid = 0; cellid < num_cells; cellid++)
	{
	  int aliasid = -1;
	  int wftrefid = -1;
	  int usage = -1;
	  char alias = 0;

	  int pgcellid = cellid;
	  // convert the local cellid into a pattern group celld.
	  pgcellid = ((*lcelltocellid)[pin][cellid] &0x7FFFFFFF);

	  pg_ptr->GetCellData (pin, pgcellid, aliasid, wftrefid,usage);

          if (aliasid != -1)
              alias = pg_ptr->GetAliasDef(pin, aliasid);
	  CellIdToAlias[pin][cellid] = alias;
	  CellIdToColor[pin][cellid] = (aliasid != -1) ? (char)pg_ptr->GetColorID(aliasid, pin) : 0;
	}

      

    }




  // cache data in the workspace to speed up decompile.
  bool opened_ws = 0;
  WSVectorDataStorage* temp_cache_ws_ptr = GetWSPtr(opened_ws);
  if (temp_cache_ws_ptr != NULL)
    temp_cache_ws_ptr->EnablePatternDecompileCache(start_vector, all_vectors);

  PatternErrorObject* error_ptr = GetErrorPtr();

  // cache data in the signal headers to speed up decompile.
  int num_headers	= pg_ptr->GetNumHeaders();
  for (int count = 0; count < num_headers; count++)
    pg_ptr->GetHeaderId(count).GetHeader()->EnableCache(error_ptr, TRUE);


  // enable caching for the VectorId data
  EVP_VectorID::EnableCache();

  // enable caching for the VectorIdTable
  EVP_IDLookupTable* vectorid_table = EVP_VectorID::GetVectorIdTable();
  vectorid_table->EnableCache();
  
  // create virtual memory arrays for decompile.
  InitializeVMArrays();
  Flags.p.CacheDecompileData = TRUE;

}

//-------------------------------------------------------------------------------------------------------
// This method cleans up the decompile pattern cache. It must be called when
// all the decompiling is complete.
//-------------------------------------------------------------------------------------------------------
void PatternLV::
EndPatternDecompile()
{
  if (Size == 0) return;

  int largest_pin = (int)lv_pins.Largest();
  for (int index = 0; index < largest_pin +1; index++)
    {
      if (CellIdToAlias[index]) delete[] CellIdToAlias[index];
      if (CellIdToColor[index]) delete[] CellIdToColor[index];
    }
  delete[] CellIdToAlias;
  delete[] CellIdToColor;
  delete[] ScanIdToCellId;
  CellIdToAlias = NULL;
  CellIdToColor = NULL;
  ScanIdToCellId = NULL;
  delete CachedComment;
  CachedComment = NULL;
  CachedCommentVectorNum = -1;

  Flags.p.CacheDecompileData = FALSE;

  bool opened_ws = 0;
  WSVectorDataStorage* temp_cache_ws_ptr = GetWSPtr(opened_ws);
  if (temp_cache_ws_ptr != NULL)
      temp_cache_ws_ptr->DisablePatternDecompileCache();
  cache_ws_ptr = NULL;

  // disable caching the SignalHeader data to speed up decompile.
  EVP_PatternGroup* pg_ptr = GetPGPtr();
  int num_headers	= pg_ptr->GetNumHeaders();
  for (int count = 0; count < num_headers; count++)
    pg_ptr->GetHeaderId(count).GetHeader()->DisableCache();

  // disable caching for the VectorId data
  EVP_VectorID::DisableCache();

  // disable caching for the VectorIdTable
  EVP_IDLookupTable* vectorid_table = EVP_VectorID::GetVectorIdTable();
  vectorid_table->DisableCache();

  // cleanup virtual memory arrays used for vector data.
  CleanupVectorData();

}


#endif // !defined(STAND_ALONE)




//==========================================================================================================================
// The following contents used to be in Vx6_PatternLV with is no longer needed. I have removed the virtual layer
// from the PatternLV object
//==========================================================================================================================


//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
int PatternLV::
OpenSession(int ws_mode, 
	    int removable, 
	    int disable_cache_pointers,
	    bool instr_specific)
{
    CHECK_SEM;

    Flags.p.FirstVector = TRUE;
    work_space_mode     = ws_mode;
    int num_pins        = pin_types.LargestDefined() +1;
    int status          = 0;
    bool opened_ws = FALSE;
    const WSVectorDataStorage* ws_ptr = GetWSPtr(opened_ws);

#if !defined(STAND_ALONE)
    // check to see if this work space was opened as a removable work space. If so destruct it and start
    // from the file, OpenSession is being called to create a non removable work space now. IF the work space
    // is already open and not removable, then connect on to the existing work space and bump the usage count.
    if (ws_ptr != NULL && ws_ptr->WSRemovable() && removable == FALSE) {
        // removable work space is already open for this load variation
        EV_CURTP->Stage2()->RemoveRemovableWS(this);  // destructs the removable ws and removes it from the list.
        cache_ws_ptr = NULL;
        WorkSpaceArray.Zap();
        ws_ptr         = NULL;
        unsigned32& WSTransactionCount = GetWSTransactionCountSubObj();
        int& WSDataSize  = GetWSDataSizeSubObj();
        WSTransactionCount = 0;
        WSDataSize = 0;
    }

#endif // !defined(STAND_ALONE)

    if (ws_ptr == NULL) {                // work space has not been created yet in memory
        if ((Pattern_type.GetDataRatio() == EVP_ExecuteSource) && (instr_specific == false)) { // This is generic source pattern
            // Initialize the cell transition table object, if it has not already been done
            // This method will return immediately if the table was initialized previously.
            CellTransitionTable.Initialize(lv_pins);

            EVO_TIPattern* pat    = (EVO_TIPattern*)TIPatternPtr.dref();
            int segment_index = pat->GetSegmentIndex(GetSegmentId());

            const char* pathname = pat->GetEpfPathName();
            const char* filename = pat->GetFileName();
            PatternErrorObject* error_ptr = GetErrorPtr();
            EVP_PatternGroup* pg_ptr = GetPGPtr();
            EVP_PatternGroup* domain_pins_pg_ptr = GetPGDomainPinsPtr();
            std::vector<unsigned int> uniqueSortedDataRatios = domain_pins_pg_ptr->GetDataRatios(segment_index);

            int num_data_ratios = uniqueSortedDataRatios.size();
            if (num_data_ratios <= 0) return -1;

	    int num_domains = pat->GetNumDomains();
	    if (num_domains > 1 || num_data_ratios > 1)
		Flags.p.ContainsMultipleSlices = TRUE;

            EVf_FlexFile *fileptr = NULL;
            try
            {
                bool data_ratio_1_processed = false;
                for (int data_ratio_index = 0; ((data_ratio_index < num_data_ratios) || (data_ratio_1_processed == false)); ++data_ratio_index) {
                    int data_ratio = (data_ratio_index < num_data_ratios) ? uniqueSortedDataRatios[data_ratio_index] : 1;
                    if (data_ratio <= 0) return -1;
                    if (data_ratio == 1) data_ratio_1_processed = true;

                    EVf_FlexToc *ws_toc = NULL;

                    switch (file_open_mode) {
                    case EVf_ReadOnly:
                    case EVf_Update: {
                        EVf_FlexToc* toc = NULL;

			if ((fileptr != NULL) && (pat->FlexFileShared() == FALSE)) {
			    fileptr->CloseFile();                            // close the file, done with it for now
			    delete fileptr;
			}
			
                        fileptr = OpenFlexFile(file_open_mode, GetExt(), toc, segment_index);
                        if (fileptr == NULL) throw -1;

                        int instance = 0;
                        EVf_FlexToc* data_ratio_toc = GetDataRatioToc(segment_index, pat, toc, instance);
                        if (data_ratio_toc == NULL) throw -1;

                        EVf_FlexToc *lv_toc = data_ratio_toc->RetrieveSubToc(instance);        // get load variation entry toc
                        if (lv_toc == NULL) throw -1;

                        ws_toc = lv_toc->RetrieveSubToc(data_ratio);                        // get pattern work space entry toc
                        if (ws_toc == NULL) throw -1;
                    }
                        break;
                    case EVf_NotOpened:
                        break;
            
                    case EVf_Create: {
                        if ((work_space_mode == EV_WS_SEQUENTIAL) && (disable_cache_pointers == FALSE) && (data_ratio == 1)) {
                            EnableCache();

    #if !defined(STAND_ALONE)
                            // we are creating a new pattern mark everything dirty
                            SetFileDirtyBits(LV_StandAloneDirty);

                            // enable caching for GCells
                            EVP_GCellID::EnableCache();

                            // enable caching for the GCellTable
                            EVP_IDLookupTable* gcell_table = EVP_GCellID::GetGCellTable();
                            gcell_table->EnableCache();

                            // enable caching for the PatRefReqTable data.
                            EVP_PatRefReqTable::EnableCache();
    #endif // !defined(STAND_ALONE)

                            // enable caching for the VectorIdTable
                            EVP_IDLookupTable* vectorid_table = EVP_VectorID::GetVectorIdTable();
                            vectorid_table->EnableCache();

                            // enable caching for the GWIDS
                            EVP_IDLookupTable* idgwid_table = EVP_IdGWID::GetIdGWIDTable();
                            idgwid_table->EnableCache();

                            // enable caching for the PSELId
                            EVP_IDLookupTable* pselid_table = EVP_PSELId::GetPSelTable();
                            pselid_table->EnableCache();

                            // enable caching for the EVP_IdDir
                            EVP_IDLookupTable* dirid_table = EVP_IdDir::GetIdDirTable();
                            dirid_table->EnableCache();

                            // enable caching for the DomainGWID
                            EVP_IDLookupTable* domain_gwid_table = EVP_DomainGWID::GetIdLookupTable();
                            domain_gwid_table->EnableCache();

                            // enable caching for the DomainPSelId
                            EVP_IDLookupTable* domain_pselid_table = EVP_DomainPSelId::GetIdLookupTable();
                            domain_pselid_table->EnableCache();

                            // enable caching for the DomainDirId
                            EVP_IDLookupTable* domain_dirid_table = EVP_DomainDirId::GetIdLookupTable();
                            domain_dirid_table->EnableCache();

                            int num_headers   = pg_ptr->GetNumHeaders();
                            for (int count = 0; count < num_headers; ++count) {
                                pg_ptr->GetHeaderId(count).GetHeader()->EnableCache(error_ptr);
                            }

                            CellTransitionTable.EnableCache();
                        }
                    }
                        break;
                    }

                    std::vector<int> ratio_pins = domain_pins_pg_ptr->GetDataRatioPins(segment_index, (data_ratio_index < num_data_ratios) ? data_ratio_index : -1);
                    std::vector<int> ratio_lv_pins;
                    std::vector<int>::const_iterator vector_iter;
                    int num_lv_pins = 0;
                    int* pin_list = lv_pins.GetPinList(num_lv_pins);
                    for (int pin_index = 0; pin_index < num_lv_pins; pin_index++) {
                        int pin = pin_list[pin_index];
                        vector_iter = std::find (ratio_pins.begin(), ratio_pins.end(), pin);
                        if (vector_iter != ratio_pins.end()) {
                            ratio_lv_pins.push_back(pin);
                        }
                    }
    #if !defined(STAND_ALONE)
                    ws_ptr = new(BASE_TYPED_SHMINFO) WSVectorDataStorage(ws_toc, pathname, filename, file_open_mode, 
                                                                         ws_mode, pin_types.GetArray(), num_lv_pins, lv_pins, this,
                                                                         removable, disable_cache_pointers, EV_WS_NORMAL_VEC,
                                                                         data_ratio, ratio_lv_pins);
    #else
                    ws_ptr = new WSVectorDataStorage(ws_toc, pathname, filename, file_open_mode, 
                                                     ws_mode, pin_types.GetArray(), num_lv_pins, lv_pins, this,
                                                     removable, disable_cache_pointers, EV_WS_NORMAL_VEC,
                                                     data_ratio, ratio_lv_pins);
    #endif // !defined(STAND_ALONE)
                    if (data_ratio == 1) {
                        cache_ws_ptr = (WSVectorDataStorage*)ws_ptr;
                    }
                    WorkSpaceArray[data_ratio] = ws_ptr;
                    WSVectorDataStorage* WSPtr = (WSVectorDataStorage*)ws_ptr;
                    WSPtr->IncrementUsageCount();
                } // for (int data_ratio_index = 0; ...)

            }
            catch (int e)
            {
                status = e;
            }
            if ((fileptr != NULL) && (pat->FlexFileShared() == FALSE)) {
                fileptr->CloseFile();                            // close the file, done with it for now
                delete fileptr;
                fileptr = NULL;
            }

            if (IsScanPattern())
                status = OpenScanSession(ws_mode, removable, disable_cache_pointers);
  
            if (status == 0 && disable_cache_pointers == FALSE) {
                vector_data.PreSize(num_pins);                                    // create room for pin_data 
                DefVectorData.SetNumPins(num_pins);                               // set the num_pins data member of DefVectorData
                PrevVectorData.PreSize(num_pins);                                 // create room for pin_data 
                MultiAliasData.resize(num_pins);
#if !defined(STAND_ALONE)
                Int2dArray* ltog_cellids = (Int2dArray*)GetLtoGCellIds();
                ltog_cellids->PreSize(num_pins);
#endif // !defined(STAND_ALONE)

                // NextVectorData is only used for incremental editting. When a vector is
                // changed in the pattern tool the previous and next vector need to be in memory to
                // process the cell transistions.
                if (Flags.p.no_cache)
                    NextVectorData.PreSize(num_pins);                                 // create room for pin_data 
      
                int pins_in_group = (int)lv_pins.Largest()+1;
                if (pins_in_group == 0)
                    return -1;

#if !defined(STAND_ALONE)
                IntArray& PinDirtyBits = GetPinDirtyBitsSubObj();
                PinDirtyBits.PreSize(pins_in_group / 32);
#endif // !defined(STAND_ALONE)
            }

#if !defined(STAND_ALONE)
            // null out the virtual memory arrays. Their size members have the
            // size of the array and will be created by the InitializeVMArrays 
            // method.
            if (work_space_mode == EV_WS_RANDOM)
                CleanupVectorData();

#endif // !defined(STAND_ALONE)
        } // if ((Pattern_type.GetDataRatio() == EVP_ExecuteSource) && (instr_specific == false))
        else if (instr_specific == true) { // This is non-generic source pattern (instrument pattern variation)
            EVO_TIPattern* pat    = (EVO_TIPattern*)TIPatternPtr.dref();
            int segment_index = pat->GetSegmentIndex(GetSegmentId());

            const char* pathname = pat->GetEpfPathName();
            const char* filename = pat->GetFileName();
            PatternErrorObject* error_ptr = GetErrorPtr();

            EVf_FlexFile *fileptr = NULL;
            try
            {
                int data_ratio = 0; // For instrument variation, data_ratio is not used, hence set it to zero.
                EVf_FlexToc *ws_toc = NULL;
                switch (file_open_mode) {
                case EVf_ReadOnly:
                case EVf_Update: {
                    EVf_FlexToc* toc = NULL;
                    fileptr = OpenFlexFile(file_open_mode, GetExt(), toc, segment_index);
                    if (fileptr == NULL) throw -1;

                    int instance = 0;
                    EVf_FlexToc* data_ratio_toc = GetDataRatioToc(segment_index, pat, toc, instance);
                    if (data_ratio_toc == NULL) throw -1;

                    EVf_FlexToc *lv_toc = data_ratio_toc->RetrieveSubToc(instance);        // get load variation entry toc
                    if (lv_toc == NULL) throw -1;
              
                    ws_toc = lv_toc->RetrieveSubToc(data_ratio);                        // get pattern work space entry toc
                    if (ws_toc == NULL) throw -1;
                }
                    break;
                case EVf_NotOpened:
                    break;
            
                case EVf_Create: {
    #if !defined(STAND_ALONE)
                    // we are creating a new pattern mark everything dirty
                    SetFileDirtyBits(LV_StandAloneDirty);
    #endif // !defined(STAND_ALONE)

                }
                    break;
                }

                std::vector<int> ratio_pins;
    #if !defined(STAND_ALONE)
                ws_ptr = new(BASE_TYPED_SHMINFO) WSVectorDataStorage(ws_toc, pathname, filename, file_open_mode, 
                                                                     ws_mode, pin_types.GetArray(), num_pins, lv_pins, this,
                                                                     removable, disable_cache_pointers, EV_WS_INSTRUMENT_DATA,
                                                                     data_ratio, ratio_pins);
    #else
                ws_ptr = new WSVectorDataStorage(ws_toc, pathname, filename, file_open_mode, 
                                                 ws_mode, pin_types.GetArray(), num_pins, lv_pins, this,
                                                 removable, disable_cache_pointers, EV_WS_INSTRUMENT_DATA,
                                                 data_ratio, ratio_pins);
    #endif // !defined(STAND_ALONE)
                cache_ws_ptr = (WSVectorDataStorage*)ws_ptr;
                WorkSpaceArray[data_ratio] = ws_ptr;
                WSVectorDataStorage* WSPtr = (WSVectorDataStorage*)ws_ptr;
                WSPtr->IncrementUsageCount();
            }
            catch (int e)
            {
                status = e;
            }
            if ((fileptr != NULL) && (pat->FlexFileShared() == FALSE))
            {
                fileptr->CloseFile();                            // close the file, done with it for now
                delete fileptr;
                fileptr = NULL;
            }
        } // else if (instr_specific == true)
    }


#if !defined(STAND_ALONE)
    if (status == 0 && removable)
	EV_CURTP->Stage2()->AddRemovableWS(this);
#endif // !defined(STAND_ALONE)

    return status;
}



//--------------------------------------------------------------------------------
// Disables tester specific cache objects. (disables WFTable PSIndex, data
// cache object.
//--------------------------------------------------------------------------------
void PatternLV::
DisableTSCacheObjects()
{
  CellTransitionTable.DisableCache();

  // disable caching for the VectorIdTable
  EVP_IDLookupTable* vectorid_table = EVP_VectorID::GetVectorIdTable();
  vectorid_table->DisableCache();

  // disable caching for the GWIDS
  EVP_IDLookupTable* idgwid_table = EVP_IdGWID::GetIdGWIDTable();
  idgwid_table->DisableCache();

  // disable caching for the PSELId
  EVP_IDLookupTable* pselid_table = EVP_PSELId::GetPSelTable();
  pselid_table->DisableCache();

  // disable caching for the EVP_IdDir
  EVP_IDLookupTable* dirid_table = EVP_IdDir::GetIdDirTable();
  dirid_table->DisableCache();

  // disable caching for the DomainGWID
  EVP_IDLookupTable* domain_gwid_table = EVP_DomainGWID::GetIdLookupTable();
  domain_gwid_table->DisableCache();

  // disable caching for the DomainPSelId
  EVP_IDLookupTable* domain_pselid_table = EVP_DomainPSelId::GetIdLookupTable();
  domain_pselid_table->DisableCache();

  // disable caching for the DomainDirId
  EVP_IDLookupTable* domain_dirid_table = EVP_DomainDirId::GetIdLookupTable();
  domain_dirid_table->DisableCache();

#if !defined(STAND_ALONE)
  // disable caching for all cell objects.
  EVP_GCellID::DisableCache();

  // disable caching for the GCellTable
  EVP_IDLookupTable* gcell_table = EVP_GCellID::GetGCellTable();
  gcell_table->DisableCache();
#endif // !defined(STAND_ALONE)


  // Remove the cached data for all the wftids used by this pattern object

#if !defined(STAND_ALONE)
  EV_WFTid* wftids	   = lv_wftids.GetArray();
  int num_wftids	   = lv_wftids.LargestDefined() +1;
  for (int wftid_index = 0; wftid_index < num_wftids; wftid_index++)
    {
      EV_WFTData* wft_data = wftids[wftid_index].GetData();
      if (wft_data != NULL)
        {
	  EVP_PatRefReqTable& refreqs = wft_data->GetPatRefReqTable();
	  refreqs.RemoveCachedData();
	}
    }


  EVP_PatternGroup* pg_ptr = GetPGPtr();
  int num_headers	= pg_ptr->GetNumHeaders();
  for (int count = 0; count < num_headers; count++) {
      EVO_SignalHeader* header = pg_ptr->GetHeaderId(count).GetHeader();
      if (header != NULL)
	  header->DisableCache();
  }

  // disable caching for an new PatRefReqTable objects
  EVP_PatRefReqTable::DisableCache();

#endif // !defined(STAND_ALONE)


}

 





#if !defined(STAND_ALONE)


//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
void PatternLV::
TSDebugDump (FILE *file, unsigned int indent, const char* selector) const
  
{

  CHECK_SEM;
  fprintf (file, "\n");
  PatternLV * const non_const_ptr = (PatternLV* const) this;
  bool opened_ws = FALSE;
  WSVectorDataStorage *ws_ptr	    = non_const_ptr->GetWSPtr(opened_ws);
  
  fprintf (file, "%sDebugDump of Pattern Load Variation %s, selector = %s, pattern type = %s\n", EV_NS(Indent(indent)), EV_NS(GetName()), EV_NS(selector), EV_NS(GetPatternTypeName ()));
  fprintf (file, "%sSize = %d \n", EV_NS(Indent(indent+1)), Size);
  fprintf (file, "%sLoadVariation Type = %s \n", EV_NS(Indent(indent+1)), EV_NS(Pattern_type.GetName()));
  fprintf (file, "%sFile open mode = %d \n", EV_NS(Indent(indent+1)), file_open_mode);
  fprintf (file, "%sWork space mode = %d \n", EV_NS(Indent(indent+1)), work_space_mode);
  fprintf (file, "%sTranslated Load variation = %d \n", EV_NS(Indent(indent+1)), (int) Flags.p.Translated_LV);
  fprintf (file, "\n");

  fprintf (file, "%slv_pins = %d \n", EV_NS(Indent(indent+1)), (int) lv_pins);
  fprintf (file, "%sSegmentId = %d \n", EV_NS(Indent(indent+1)), SegmentId);


  EVP_PatternGroup* cpg = non_const_ptr->GetPGPtr();
  int32& force_pattern_reload = Getforce_pattern_reloadSubObj();
  int32& check_skip_loading = Getcheck_skip_loadingSubObj();
  int32& LoaderStatus  = GetLoaderStatusSubObj();
  int32& Location = GetLocationSubObj();


  const char* default_header = (default_header_id.GetHeader () == NULL) ? NULL : default_header_id.GetHeader() -> GetName ();
  const char* default_waveform = DefaultWFTName.GetName();
  char* default_vector_data = DefaultVectorString.dref();
  const char* default_background_str = GetBackgroundVectorString(DEFAULT_BACKGROUND_ID);
  fprintf (file, "%sdefault WFTable = %s, Header = %s\n", EV_NS(Indent(indent+1)), EV_NS(default_waveform), EV_NS(default_header));
  fprintf (file, "%sVector = %s\n",  EV_NS(Indent(indent+1)), EV_NS(default_vector_data));
  if (default_background_str != NULL) {
      fprintf (file, "%sBackground = %s\n",  EV_NS(Indent(indent+1)), EV_NS(default_background_str));
  }
 
  // Write Background Vectors
  int num_background = GetNumBackgroundIds();
  for (int ii = 1; ii < num_background; ii++) {
      const char* background_id = GetBackgroundId(ii);
      const char* background_str = GetBackgroundVectorString(background_id);
      fprintf(file,"%sBackground %s = %s\n", EV_NS(Indent(indent+1)), EV_NS(background_id),
	      EV_NS(background_str));
  }

  fprintf (file, "\n");

  fprintf (file, "%swftids used in this Load Variation: \n", EV_NS(Indent(indent+1)));
  (*non_const_ptr).lv_wftids.DebugDump(file, indent+1);
  fprintf (file, "\n");

  // read the Cell Transitions from the flex file, if they are not already
  // in memory. This method will return immediately if they are all ready
  // in memory.
  (*non_const_ptr).ReadCellTransitions();

  CellTransitionTable.DebugDump(file, indent +1);

  // remove the Cell Transitions from shared memory. This method will check
  // to see if the last access caused the CellTransitions to be read into
  // memory, and remove them if it did.
  (*non_const_ptr).RemoveCellTransitions();

  TSLabelData& labels_ptr = non_const_ptr->PatternLabels;
  
  labels_ptr.DebugDump(file, indent+1);
  fprintf (file, "\n");
  int num_ws = WorkSpaceArray.LargestDefined() + 1;
  for (int ii = 0; ii < num_ws; ++ii) {
      WSVectorDataStorage* ws_ptr = WorkSpaceArray[ii].dref();
      if (ws_ptr != NULL) {
          fprintf(file,"%sWSVectorDataStorage[%d] = %p:\n", EV_NS(Indent(indent+1)), ii, ws_ptr);
          ws_ptr->DebugDump(file, indent+2);
      }
  }

  if (IsScanPattern()) {
      
      fprintf (file, "%sDumping ScanWorkSpace \n", EV_NS(Indent(indent+1)));
      WSVectorDataStorage *scan_ws_ptr  = non_const_ptr->GetScanWSPtr(opened_ws);
      if (scan_ws_ptr != NULL)
	  scan_ws_ptr->DebugDump(file, indent+1);
  }
  
  fprintf (file, "\n");
  if (Flags.p.MicroInstTableUsed && (*non_const_ptr).MicroInstDataPtr.dref() != NULL)
    (*non_const_ptr).MicroInstDataPtr->DebugDump(file, indent+1);
  
  if (Flags.p.ReferenceTableUsed && (*non_const_ptr).ReferenceTablePtr.dref() != NULL)
    (*non_const_ptr).ReferenceTablePtr->DebugDump(file, indent+1);
  

  fprintf (file, "\n");
  fprintf (file, "%sCpgid = %d \n", EV_NS(Indent(indent+1)), (int) cpgid);
  fprintf (file, "%sPatternGroup name = %s \n", EV_NS(Indent(indent+1)),
	   EV_NS(cpgid.GetPatternGroup()->GetName()));

  int& WSDataSize  = GetWSDataSizeSubObj();
  unsigned32& WSTransactionCount = GetWSTransactionCountSubObj();
  int& LVFileTransactionCount = GetLVFileTransactionCountSubObj();
  fprintf (file, "\n");
  fprintf (file, "%sWSDataSize = %d \n", EV_NS(Indent(indent+1)), WSDataSize);
  fprintf (file, "%sWSTransactionCount = %d \n", EV_NS(Indent(indent+1)), WSTransactionCount);
  fprintf (file, "%sLVFileTransactionCount = %d \n", EV_NS(Indent(indent+1)), LVFileTransactionCount);

  // display the pin_dirty bits (used to mark a pin dirty because of change in a pins data
  // or a change in the timeset caused by a timing change.

  fprintf (file, "\n");
  fprintf (file, "%sPin Dirty Bits:\n",EV_NS(Indent(indent+1)));
  int num_pins = 0;
  int* pin_list = lv_pins.GetPinList(num_pins);
  for (int pin_index = 0; pin_index < num_pins; pin_index++)
    {
      int pin = pin_list[pin_index];
      if (PinDirty(pin))
	fprintf (file, "%sPinDirty[%d] = True \n", EV_NS(Indent(indent+2)), pin);
      else
	fprintf (file, "%sPinDirty[%d] = False \n", EV_NS(Indent(indent+2)), pin);
    }

  fprintf (file, "\n");
  fprintf (file, "%sPeriod Dirty Bits:\n", EV_NS(Indent(indent+1)));
  int num_wftnameids = lv_wftids.LargestDefined() +1;
  for (int wftindex  = 0; wftindex < num_wftnameids; wftindex++)
    {
      EV_WFTid wftid = lv_wftids[wftindex];
      int wftnameid = (int) wftid.GetWFTNameId();

      if (PeriodLTSADirty(wftnameid))
	fprintf (file, "%sPeriodLTSADirty[%d] = True \n", EV_NS(Indent(indent+2)), wftnameid);
      else
	fprintf (file, "%sPeriodLTSADirty[%d] = False \n", EV_NS(Indent(indent+2)), wftnameid);
    }


  if ((*non_const_ptr).EVOXref.dref() != NULL)
    {
      fprintf (file, "\n");
      fprintf (file, "%sEVO Xref:\n",  EV_NS(Indent(indent+1)));
      (*non_const_ptr).EVOXref->DebugDump(file, indent+1);
    }

  EV_SegmentLookup* seglookup = GetSegmentLookupI();
  if (seglookup != NULL)
    {
      fprintf (file, "\n");
      seglookup->DebugDump(file, indent+1);
    }
  
  fprintf (file, "\n");
  fprintf (file, "%sEnd Load Variation DebugDump \n",  EV_NS(Indent(indent+1)));
}


#endif // !defined(STAND_ALONE)


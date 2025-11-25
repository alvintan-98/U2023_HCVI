//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: PatternLV_RunTimeSupport.cxx
// Created: Apr 25, 2000
// Description:
//

#include <stdlib.h>
#include <ctype.h>
#include <TIPattern.hxx>
#include <PatternGroup.hxx>
#include <ScanSupport.hxx>
#include <ScanShiftData.hxx>
#include <PatternFileInterfaces.hxx>
#include <PatSetup.hxx>





//99744 change case insensitive label search methology
// i.e. make a strstr that is case insensitive
static const char *evm_strcasestr ( const char *search_string, const char *target_string )
{
  if ( search_string == NULL ) return NULL;
  if ( target_string == NULL ) return NULL; // NULL is NULL, bail.
  char *search = strdup(search_string);  // copy string
  char *target = strdup(target_string);  // copy string
  if ( search && target ) // copies were successfull
    {
      int nn = 0, len = strlen (search);
      for (nn=0; nn<len; nn++) search[nn] = tolower(search[nn]); // convert to lowercase
      len = strlen (target);
      for (nn=0; nn<len; nn++) target[nn] = tolower(target[nn]); // convert
      if ( strstr ( search, target ) != NULL ) // found substring
	{
	  free ( (char*)search ); // free memory
	  free ( (char*)target ); // free memory
	  return search_string; // return something non-NULL
	}
      else // no substring present, return NULL on fall thru
	{
	  free ( (char*)search ); // free memory
	  free ( (char*)target ); // free memory
	}
    }
    else 
	{
	  if(search) free ( (char*)search ); // free memory
	  if(target) free ( (char*)target ); // free memory
	}
  return NULL;  // failed to find substring
}

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:

// ===========================================================================================
// ===========================================================================================
//  The following functions are virtual functions defined in PWTBase
// ===========================================================================================
// ===========================================================================================


/****************************************************************************/
/*                                                                            */
/****************************************************************************/
boolean PatternLV::
CacheableObject__vtl()
{
    return TRUE;
}

/****************************************************************************/
/*                                                                            */
/****************************************************************************/
int PatternLV::
NumCycles() const

{
    return GetPatternCount();
}



/****************************************************************************/
/*                                                                            */
/****************************************************************************/
int PatternLV::
NumVectors() const

{
    return Size;
}

/****************************************************************************/
/*                                                                            */
/****************************************************************************/
int PatternLV::
NumPins() const

{
    return lv_pins.NumPins();
}

/****************************************************************************/
/*                                                                            */
/****************************************************************************/
int PatternLV::
NumLabels(int loc)

{
    return GetNumLabels(loc);
}

/****************************************************************************/
/*                                                                            */
/****************************************************************************/
const char* PatternLV::
GetVectorLabel(int loc, int index)

{
    return GetLabel(loc, index);
}  

/****************************************************************************/
/*                                                                          */
/****************************************************************************/
EVP_GlobalID &PatternLV::
GetGlobalID (int loc, int pin) {

    int32 gcell = GetGCellID (pin, loc);
    static EVP_GlobalID gid;
    gid.SetID(EVP_GlobalID::GCell_Vx125, gcell);
    return gid;
}

const EV_WFTidArray& PatternLV::GetWFTidArray() const 
{
    return GetWFTidArrayI();
}

//--------------------------------------------------------------------------------
// This method obtains a WFTNameId given a vector offset and returns it.
//--------------------------------------------------------------------------------
EV_WFTNameId PatternLV::
GetWFTNameID(int vector_offset)
  
{
  const char *waveform_ref = GetWaveformRef (vector_offset);
  tr_assert (waveform_ref != NULL)
  EV_WFTNameId wftname_id (waveform_ref, cpgid);
  return wftname_id;
}


//-------------------------------------------------------------------------------------------------------
// Get Status Loader Bits
//------------------------------------------------------------------------------------------------------- 
EVP_PatternLVStatus PatternLV::
GetLoaderStatus () 
{ 
  EVP_PatternLVStatus gen_status = EVP_Synced;
  EVP_PatternLVStatus loader_status =  (EVP_PatternLVStatus)GetLoaderStatusSubObj();
  loader_status = (EVP_PatternLVStatus)(gen_status | loader_status);

  return loader_status;
}



//-------------------------------------------------------------------------------------------------------
// Returns the a pointer to e LtoGCellIds.
//-------------------------------------------------------------------------------------------------------
const Int2dArray* PatternLV::
GetLtoGCellIds() const
{

  return (const Int2dArray*)&LCellIdToCellId;
}



//-------------------------------------------------------------------------------------------------------
// Returns the contents of the LtoGVectorIds  If  the LVectorIdtoVectorId does not exist it
// will be created and returned.
//-------------------------------------------------------------------------------------------------------
const IntArray* PatternLV::
GetLtoGVectorIds() const 
{ 
  return  (const IntArray*)&LVectorIdtoVectorId;
}


// ===========================================================================================
// ===========================================================================================
//  The following functions are by the pseq_loader
// ===========================================================================================
// ===========================================================================================





// ===========================================================================================
// ===========================================================================================
//  The following functions are for PatternReload
// ===========================================================================================
// ===========================================================================================

//-------------------------------------------------------------------------------------------------
// Set the force_pattern_reload, which would decide whether to override the current pattern for loading.
// This flag would override respective skip_loading flag.
//-------------------------------------------------------------------------------------------------
void PatternLV::
SetForcePatternReloadFlags (EVP_PatternLVStatus status)
{

  int32 force_pattern_reload = Getforce_pattern_reloadSubObj();
  force_pattern_reload = EVP_PatternLVStatus (force_pattern_reload | status);

}


//-------------------------------------------------------------------------------------------------
// Reset the force_pattern_reload, which would decide whether to override the current pattern for loading.
// This flag would override respective skip_loading flag.
//-------------------------------------------------------------------------------------------------
void PatternLV::
ResetForcePatternReloadFlags (EVP_PatternLVStatus status)
{
  int32& force_pattern_reload = Getforce_pattern_reloadSubObj();
  force_pattern_reload = EVP_PatternLVStatus (force_pattern_reload & ~status);
}




// ===========================================================================================
// ===========================================================================================
//  The following functions are for PatternReload
// ===========================================================================================
// ===========================================================================================



//==========================================================================================================
//  The following methods are support method for DNT Timing Validate.
//==========================================================================================================


//-------------------------------------------------------------------------------------------------------
// Returns the GCell for the specified pin and location. This method is used by the timing
// validate software to create the GCell-> GCell Transition list. This is done by fist checking 
// to see if the vector for the specified location is in the workspace. If it is the workspace 
// the GetLevelData method is called to get the Cellid, if it is not in the workspace, the
// vector data for that pin will be read from the .flex file. The cellid is then converted
// to a gcellid and the value of that gcellid is returned.
//-------------------------------------------------------------------------------------------------------
int PatternLV::
GetGCellID(EV_Pgid pin, int loc ,int *scan_cell, int scan_element_num)
{ 

    PatternLV * const non_const_ptr = (PatternLV* const) this; 
    int data_in_workspace = FALSE;
    int cell = EVP_ID_Invalid;
    const Int2dArray* lcelltocellid = GetLtoGCellIds();
    
    // check to see if pin is part of current pattern, if not return invalid id
    if (lv_pins.ElementOf (pin) == FALSE) return cell;
    
    // check to see if the work space is open for this pattern, if it is not open
    // create the work space object (the workspace will be empty) 
    
    bool opened_ws = FALSE;
    WSVectorDataStorage* ws_ptr	= non_const_ptr->GetWSPtr(opened_ws, TRUE);
    if (ws_ptr == NULL) return cell;
    
    if (opened_ws) {
	ws_ptr->DeselectAllVectorComponents ();
    }
    ws_ptr->SelectVectorComponent(EV_VECTOR_LEVELS);
    
    // get the block number where this vector is located.
    int block_num = ws_ptr->GetLocatorArrayIndex(loc);
    
    // read the data out of the workspace.
    cell = ws_ptr->GetLevelData(loc, pin, scan_cell, scan_element_num);
    int pgcellid = ((*lcelltocellid)[pin][cell] & 0x7FFFFFFF);
    
    if(scan_cell != NULL)
	{
	    unsigned32 gcelltypev = (*scan_cell) ? EVP_GCELL_SCAN : 0;
	    EVP_GCellType gcelltype(gcelltype);
	    return EVP_GCellID(pgcellid, cpgid, gcelltype);
	}
    else
	return EVP_GCellID(pgcellid, cpgid);
}


//=================================================================================================
//=================================================================================================
/// NOTE: the following methods are used to support the virtual memory version of the of object.
//        
//=================================================================================================
//=================================================================================================


/****************************************************************************/
/*  GetPatternTypeName   : return text for the pattern type                    */
/****************************************************************************/

const char* PatternLV::
GetPatternTypeName() const

{
    return Pattern_type.GetPatternTypeName();
}


/****************************************************************************/
/*                                                                            */ 
/****************************************************************************/
void PatternLV::
DumpMicroInstTable()

{
    if (Flags.p.MicroInstTableUsed)
    {
        MicroInstTable* micro_inst = MicroInstDataPtr.dref();
        if (micro_inst != NULL)
            micro_inst->DebugDump();
    }
}

/****************************************************************************/
/*                                                                            */ 
/****************************************************************************/
void PatternLV::
DumpMicroRefTable()

{
    if (Flags.p.ReferenceTableUsed)
    {
        MicroInstRefTable* refs	= ReferenceTablePtr.dref();
        if (refs != NULL)
            refs->DebugDump();
    }
}


/****************************************************************************/
/*  TranslateVector - This method is called by the source LV to cause a     */
//*                   partial pattern translation to be done on the DestLV  */
/****************************************************************************/
int PatternLV::
TranslateVector(UTL_TranslationType type, int loc, int num_pins, int16* vec_data)
{

    int status = 0;
    if (GetGenericPatternFlag() == FALSE && work_space_mode == EV_WS_SEQUENTIAL) return status;           
    if (Flags.p.SourceLV == FALSE || Size == 0) return status;                             // can only be called by source PatternLV

      {
	switch (TranslationState) {
	case LV_TranslationNeeded:
          if (TranslationStatus != LV_TranslationError)
	      break;
	case LV_TranslationDone:
	  {
	      EVO_TIPattern *tipat = GetParentObj();
	      SetTranslationState(LV_TranslationNeeded);
#if PHASE_EXEC_LIB

	      if (type != LV_CompleteTranslation) {
		  // do a partial translation for the vector data
		  EV_ASSERT0 (tipat != NULL, "Error, No TIPattern for source Pattern in TranslateVector");
		  tipat->TranslateVector(type, loc, SegmentId);
	      }
#else 
	    // The pattern has been modified from the patternTool either do a partial
	    // translation of the vector or a complete retranslation.
	    if (type != LV_CompleteTranslation) 
	      {
		// do a partial translation for the vector data
		EVO_TIPattern *tipat = GetParentObj();
		EV_ASSERT0 (tipat != NULL, "Error, No TIPattern for source Pattern in TranslateVector");
                tipat->TranslateVector(type, loc, SegmentId);

	      }
#endif
	    tipat->SetPatternDirty(true);
	  }
	  break;

	default:
	  break;
	}
      }

    return status;
}

//-------------------------------------------------------------------------------------------------------
// Returns the local VectorID which is stored in the pattern workspace
// given the global vectorid.
//-------------------------------------------------------------------------------------------------------
int  PatternLV::
GetLVectorId( int vectoridv, int mark_file_dirty)
{
  
  int lvectorid = -1;

  // DVM/evX2 and Normal mode vectorids are the same for VX4 testers.
  // They each reference the normal mode patternlvs veectorids.
  EVO_TIPattern* tipat = GetParentObj();
  int segment_index = tipat->GetSegmentIndex(SegmentId);

  IntArray* ltog_vectorid = (IntArray*)GetLtoGVectorIds();
  lvectorid = ltog_vectorid->FindValue(vectoridv);
  if (lvectorid == -1)
      {
	  // this is a new vector id, check to see if the signal header
	  // is new also
	  if (Pattern_type.GetDataRatio() <= 1)
	      {
		  EV_WFTNameId wftnameid;
		  EV_HeaderId header_id;
		  
		  EVP_VectorID vecid(vectoridv);
		  vecid.GetData(wftnameid, header_id);
		  int lheaderid = LSHIdtoGSHId.FindValue((int)header_id);
		  if (lheaderid == -1)
		      {
			  // this is a new header id, update the lookup
			  lheaderid = LSHIdtoGSHId.LargestDefined() +1;
			  LSHIdtoGSHId[lheaderid] = (int) header_id;
			  SetFileDirtyBits(LV_SignalHeadersDirty);
		      }
	      }
	  lvectorid = ltog_vectorid->LargestDefined() +1;
	  (*ltog_vectorid)[lvectorid] = vectoridv;
	  if (mark_file_dirty)
	      SetFileDirtyBits(LV_VectorIdsDirty);
      }
return lvectorid;
}


//-------------------------------------------------------------------------------------------------------
// Returns the Local WFTRefid which represents the specified wftrefid.
// If the wftrefd is new the LWFTRefIdToWFTRefID lookup array will be 
// updated with a new entry. NOTE: this should only be used if the
// file format is EPF. suppress_file_dirty is used for temporary changes
// made when adding ka transition vector.
//-------------------------------------------------------------------------------------------------------
int PatternLV::
GetLWFTRefID(WFTRefID& wftrefid, boolean suppress_file_dirty)
{
  int wftrefidv = (int) wftrefid;

  // check to see if this a new id or not
  int lwftrefid = LWFTRefIdtoGWFTRefId.FindValue(wftrefidv);
  if (lwftrefid == -1)
    {
      // add the lwftrefid to the lookup 
      lwftrefid = LWFTRefIdtoGWFTRefId.LargestDefined()+1;
      LWFTRefIdtoGWFTRefId[lwftrefid] = wftrefidv;
      if (suppress_file_dirty == FALSE)
	  SetFileDirtyBits(LV_WFTRefsDirty);
    }
  
  return lwftrefid;
}

//-------------------------------------------------------------------------------------------------------
// Returns the LocalLabelId for the specified global label. If the global label is
// new, a new local label will be created.
//-------------------------------------------------------------------------------------------------------
int PatternLV::
GetLocalLabelId(int glabelid)
{
  int local_label_id =  LLabelIdToGLabelId.FindValue(glabelid);
  if (local_label_id == -1)
    {
      local_label_id = LLabelIdToGLabelId.LargestDefined()+1;
      LLabelIdToGLabelId[local_label_id] = glabelid;
    }
  return local_label_id;
}

  //-------------------------------------------------------------------------------------------------------
  // Returns the Global LabelId for the specified local label.
  //-------------------------------------------------------------------------------------------------------
int PatternLV::
GetGlobalLabelId(int llabelid)
{
   return LLabelIdToGLabelId[llabelid];
}

//-------------------------------------------------------------------------------------------------------
// Checks the contents of the alias map to make sure it matches the contents of the 
// PatternGroupWaveform table symbol lookup table. (All the aliases defined in the
// alias map need to be in the pattern group waveform table with the same pairing.
// Returns 0, if the alias map is OK, -1 if the map is not consistent with the
// pattern group waveform table (displays warnings, if alias do not match).
//-------------------------------------------------------------------------------------------------------
#include <alloca.h>



//-------------------------------------------------------------------------------------------------------
// Reads the edit support data from the file. This data includes data only required
// while editting the pattern. This includes PatRefReqTable usage counts, etc.
//-------------------------------------------------------------------------------------------------------
int PatternLV::
ReadEditSupportData()
{
  // check to see if the transitions have already been read in or not.
  
  EVO_TIPattern* pat = (EVO_TIPattern*)TIPatternPtr.dref();
  PatternErrorObject* error_ptr = GetErrorPtr();
  
  int segment_index = pat->GetSegmentIndex(GetSegmentId());
  
  EVf_FlexToc* toc = NULL;
  EVf_FlexFile *fileptr = OpenFlexFile(file_open_mode, GetExt(), toc, segment_index);
  if (toc == NULL)
    {
      return -1;
    }
  
  int instance = 0;
  EVf_FlexToc* data_ratio_toc = GetDataRatioToc(segment_index, pat, toc, instance);
  EVf_FlexToc *lv_toc = data_ratio_toc->RetrieveSubToc(instance); // get load variation entry toc
  tr_assert(lv_toc != NULL);
  

  // Read the PatRefReqs for this pattern object.
  int num_user_pins = lv_pins.NumPins();
  IntArray* local_to_global_alias_grp_ids = NULL;
  EVP_PatternGroup *cpg = GetPGPtr();
   
  EVP_IDLookupTable*  gwid_table = NULL;

  const Int2dArray* ltog_cellids =  GetLtoGCellIds();
  int wftid_data_ratio = 1;

  // TRUE -> ReadOnlyUsageCounts is TRUE, only read the GCell Usage counts into the PatRefReqTable
  PatRefReqListData* pat_reqdata = new PatRefReqListData(lv_pins, ltog_cellids, &LWFTRefIdtoGWFTRefId,
							 &LWFTRefGroupIdtoGroupId, &m_GWIdSupport.GetLocalToGlobalIdLookup(),
                                                         local_to_global_alias_grp_ids,
                                                         num_user_pins, cpg, this, &lv_wftids, TRUE, FALSE, gwid_table);
  
  int section_data_ok = lv_toc->RetrieveSection(pat_reqdata);
  if (section_data_ok == -1)
    {
      delete pat_reqdata;
      return -1;
    }
  
  
  delete pat_reqdata;


  if (fileptr != NULL ) 
    {
      fileptr->CloseFile();                           // close the file for now, reopen to page
      delete fileptr;                                 // in block data to the work space.
    }

  Flags.p.EditSupportPagedIn = TRUE;

  lv_wftids.RecreateDependentWftids();
  // mark the dependent PatSetup objects so UpdateWFTids will be called.
  EVO_TIPattern* tipat = GetParentObj();

  return 0;

}

// ===========================================================================================
// ===========================================================================================
//  The following functions are to access to support TimingValidate
// ===========================================================================================
// ===========================================================================================

//--------------------------------------------------------------------------------
// ReadCellTransitions: Reads the PatternLV CellTransition information from
// the flex file. This should only be called when it is neccesary to have
// the CellTransition data in memory (when doing a DebugDump and When doing
// TimingValidate. When you are done using the data call RemoveCellTransitions
// to remove the data from shared memory.
//--------------------------------------------------------------------------------
int PatternLV::
ReadCellTransitions()
{
  // check to see if the transitions have already been read in or not.
  EVO_TIPattern* pat = (EVO_TIPattern*)TIPatternPtr.dref();
  if (pat == NULL) return -1;

  if (CellTransitionTable.TransitionsPagedIn() == TRUE || pat->GetNewPatternFlag())
    return 0;

  PatternErrorObject* error_ptr = GetErrorPtr();

  
  EVf_FlexToc* toc = NULL;
  int segment_index = pat->GetSegmentIndex(GetSegmentId());
  EVf_FlexFile *fileptr = OpenFlexFile(file_open_mode, GetExt(), toc, segment_index);
  if (toc == NULL)
    {
      return -1;
    }
  
  int instance = 0;
  EVf_FlexToc* data_ratio_toc = GetDataRatioToc(segment_index, pat, toc, instance);
  EVf_FlexToc *lv_toc = data_ratio_toc->RetrieveSubToc(instance); // get load variation entry toc
  tr_assert(lv_toc != NULL);

  DNT_CellTransitionFileData *cell_transit_info = NULL;

    // mixed signal patterns cell transistions are lcell to lcell in the object
  const Int2dArray* ltog_cellids = NULL;

  cell_transit_info = new DNT_CellTransitionFileData(&CellTransitionTable, lv_pins, ltog_cellids);

  lv_toc->RetrieveSection(cell_transit_info);        // read the cell transition data from the file
  delete cell_transit_info;

  if (fileptr != NULL ) 
    {
      fileptr->CloseFile();                           // close the file for now, reopen to page
      delete fileptr;                                 // in block data to the work space.
    }

  return 0;
}


//--------------------------------------------------------------------------------
// Returns a pointer to the CellTransitionTable for the specified pin.
// If the pin is not a pin in the pattern NULL will be returned. This is an
// inline method.
//--------------------------------------------------------------------------------

EV_IdTransitTbl* PatternLV::
GetCellTransitionTable(int pin)
{
  int status = ReadCellTransitions();

  if (status == 0)
    return CellTransitionTable.GetTransitionTable(pin);
  else
    return NULL;
}


//--------------------------------------------------------------------------------
// Remove the shared memory used by the CellTransition table, when the data is
// no longer required.
//--------------------------------------------------------------------------------
void PatternLV::
RemoveCellTransitions()
{
  // remove the cell transition table, if the transitions are not dirty.
  if (FileDirtyBitSet(LV_WFTransitInfoDirty) == FALSE)
    CellTransitionTable.RemoveMemory();
}


// -------------------------------------------------------------------------
// Returns an array of cellids for a given pin and workspace block
// The offset and size of vectors is also returned in the offset and size
// arguments.
// -------------------------------------------------------------------------
int16* PatternLV::
GetPinVectorBlock(int vec_offset, int target_pin, int& start_loc, int& size)
{

  // check to see if the work space is open for this pattern, if it is not open
  // create the work space object (the workspace will be empty) 
  bool opened_ws = FALSE;
  WSVectorDataStorage* ws_ptr	= GetWSPtr(opened_ws, TRUE);
  if (ws_ptr == NULL) return 0;
  
  if (opened_ws) {
      ws_ptr->DeselectAllVectorComponents ();
  }
  ws_ptr->SelectVectorComponent(EV_VECTOR_LEVELS);
  
  const VectorOffsetArray* vector_offsets = NULL;
  VectorOffsetData* vector_block = NULL;
  int64* scan_offsets = NULL;
  WSVectorDataStorage* scan_ws_ptr = NULL;
  int scan_chain_size = 0;
  int16*  PinScanIDToCellId = NULL;

  if (IsScanPattern()) {
      int block_num = ws_ptr->GetLocatorArrayIndex(vec_offset);

      EVP_ScanSupportData* scanSubObj = GetScanSupportData();
      if (scanSubObj != NULL) {
	  Word2dArray& scan_lookup =  scanSubObj->GetScanidToCellidLookup();
	  PinScanIDToCellId = (int16*)scan_lookup[target_pin].GetArray();
      }
      
      vector_offsets = ws_ptr->GetOffsetArray();
      vector_block = (*vector_offsets)[block_num].dref();
      scan_offsets = vector_block->GetScanOffsets();
      
      bool opened_ws = FALSE;
      scan_ws_ptr = GetScanWSPtr(opened_ws);
      if (scan_ws_ptr == NULL) {
	  PatternErrorObject* error_ptr = GetErrorPtr();
	  if (error_ptr != NULL)
	      error_ptr->SetErrorType(EVP_Error_EndVectorDataNoWS);
	  return NULL;
      }

      int numScanDefs = vector_block->GetNumScanDefintions();
      for (int sdef_index = 0; sdef_index < numScanDefs; sdef_index++) {
	  WSScanDefinition& scanDef = vector_block->GetScanDefintion(sdef_index);
	  scan_chain_size += scanDef.ScanChainLength-1;
      }
  }

  
  // allocate a buffer for one pin's vector data
  size = 0;
  start_loc = 0;
  int16* pin_vec_buf = NULL;

  EVP_PinSupportData* PinSupportDataSubObj = GetPinSupportData();
  if (PinSupportDataSubObj == NULL) return NULL;
  int maxpgid = 0;
  int* PerPinDataRatios = PinSupportDataSubObj->GetPerPinDataRatios(maxpgid);

  if (lv_pins.ElementOf(target_pin) == TRUE && PerPinDataRatios != NULL && target_pin <= maxpgid) {

      int data_ratio = PerPinDataRatios[target_pin];
      WSVectorDataStorage* ratio_ws_ptr = GetDataRatioWSPtr(data_ratio);
      if (ratio_ws_ptr == NULL) return NULL;
      
      int block_num = ratio_ws_ptr->GetLocatorArrayIndex(vec_offset*data_ratio);

      int parallel_block_size = 0;
      int16* pin_data = ratio_ws_ptr->GetPinVectorBlock (block_num, target_pin, start_loc, parallel_block_size);
      start_loc /= data_ratio;

      size = parallel_block_size + scan_chain_size;

      EVP_PatternGroup *cpg = GetPGPtr();
      if (cpg == NULL) return NULL;
      
      pin_vec_buf = new int16 [size* sizeof(int16)];


      const Int2dArray* lcelltocellid = GetLtoGCellIds();
      int *lCellToCellId = (*lcelltocellid)[target_pin].GetArray ();
      if (lCellToCellId != NULL)  {
	  int out_index = 0;
	  for (int index = 0; index < parallel_block_size; index++) {
	      if (scan_offsets != NULL && scan_offsets[index] != 0) {
		  // this vector is scan vector; We need to merge the scan data into the stream for the
		  // pin if it is a scan pin, otherwise fill in the background cell for all elements of
		  // the scan chain.
		  int scan_def_index = scan_offsets[index] & WS_SCAN_OFFSET_MASK;
		  WSScanDefinition& scanDef = vector_block->GetScanDefintion(scan_def_index);
		  
		  int16 background_cellid  = (int16) (lCellToCellId[pin_data[index]] & 0xFFFF);
		  int aliasid, wftrefid, usage = -1;
		  /*int status =*/ cpg->GetCellData (target_pin, background_cellid, aliasid, wftrefid, usage);
 		  
		  if (pin_types[target_pin] == EV_WS_SCAN_PIN) {
		      int16* scan_pin_data = NULL;
		      int scan_block = scanDef.ScanBlock;
		      int scan_entry_index =  scanDef.ScanBlockEntryIndex;
		      int numScanBlockEntries = scan_ws_ptr->GetNumScanBlockEntries(scan_block);
		      int scan_elements_remaing = -1;
		      int scan_block_offset =0;
		      bool new_block = true;
		      int sblock_offset = 0;
		      int ssize = 0;
		      while (scan_elements_remaing != 0) {
			  
			  if (scan_entry_index >= numScanBlockEntries) {
			      scan_entry_index = 0;
			      scan_block++;
			      numScanBlockEntries = scan_ws_ptr->GetNumScanBlockEntries(scan_block);
			      new_block = true;
			  }
			  WSScanBlockEntry& scanBlockEntry = scan_ws_ptr->GetScanBlockEntry(scan_block, scan_entry_index);
			  if (new_block)
			      // read the data from this scan block
			      scan_pin_data = scan_ws_ptr->GetPinVectorBlock (scan_block, target_pin, sblock_offset, ssize);
			  
			  scan_block_offset = scanBlockEntry.ScanBlockOffset;
			  scan_elements_remaing = scanBlockEntry.ScanElementsRemaining;
			  int num_scan_elements = scanBlockEntry.NumScanElements;
			  
			  
			  for (int scan_index = 0; scan_index < num_scan_elements; scan_index++) {
			      int scan_rec_index = (scan_index + scan_block_offset) / 4;
			      int scan_shift = ((scan_index + scan_block_offset) % 4)*2;
			      int16 data_mask = 0x3 << scan_shift;
			      int scanid = (scan_pin_data[scan_rec_index] & data_mask) >> scan_shift;
			      int scan_lcellid = PinScanIDToCellId[scanid];
			      int16 scan_cellid = (int16)(lCellToCellId[scan_lcellid] & 0xFFFF);

			      int scan_aliasid, scan_wftrefid, susage = -1;
			      /*status =*/ cpg->GetCellData (target_pin, scan_cellid, scan_aliasid, scan_wftrefid, susage);
			      int  new_scan_cellid = cpg->GetCellId(target_pin, scan_aliasid, wftrefid);
			      pin_vec_buf[out_index++] = (int16) new_scan_cellid;
			  }
			  scan_entry_index++;
		      }
		  }
		  else {
		      int scan_chain_len = scanDef.ScanChainLength;
		      int16 backgroud_cellid = (int16) (lCellToCellId[pin_data[index]] &0xFFFF);
		      for (int scan_index = 0; scan_index < scan_chain_len; scan_index++) {
			  pin_vec_buf[out_index++] = backgroud_cellid;
		      }
		  }
	      }
	      else {
		  // the vector is a parallel vector
		  pin_vec_buf[out_index++] = (int16) (lCellToCellId[pin_data[index]]&0xFFFF);
	      }
	  }
      }
  }

  return pin_vec_buf;
}



//-------------------------------------------------------------------------------------------------------
//  Returns the Location where the specified Gcell->GCell transition first occurs in the pattern object.
//  for the specified pin. This method loop through each block of data in the pattern and
//  check to see if that block is in the workspace. If the data is in the workspace, the
//  GetTransitionLocation() method will be called in the workspace to see if the transitions
//  occurs in that block. If the block is not in the workspace, the vector data will be read
//  from the flex file and checked for the specified transition. This process will continue
//  on each block of the pattern until the transition is found. This method is used by
//  Timing Validate to report the location of a timing error.
//-------------------------------------------------------------------------------------------------------
int PatternLV::
GetTransitionLocation (int pin, int from_gcell, int to_gcell) 

{ 

  if (Pattern_type.GetDataRatio() >= 2)
    return 0;

  EVP_PinSupportData* PinSupportDataSubObj = GetPinSupportData();
  if (PinSupportDataSubObj == NULL) return -1;
  int maxpgid = 0;
  int *PerPinDataRatios = PinSupportDataSubObj->GetPerPinDataRatios(maxpgid);
  if (PerPinDataRatios == NULL) return -1;
  int data_ratio = PerPinDataRatios[pin];

  int data_in_workspace = FALSE;
  int transition_found = FALSE;
  int transition_location = -1;
  int opened_file = FALSE;
  int cell = -1;

  EVf_FlexVToc* vtoc = NULL;
  EVf_FlexToc* wstoc = NULL;
  EVf_FlexFile* flexfile = NULL;

  // Get the cellid for the from_gcell
  EVP_GCellID fgcellid (from_gcell);
  int from_cell = 0;
  EV_Cpgid patgroupid;
  EVP_GCellType gcell_type;

  fgcellid.GetData(from_cell, patgroupid, gcell_type);

  // Get the cellid for the gcell_gcell
  EVP_GCellID tgcellid (to_gcell);
  int to_cell = 0; 
  tgcellid.GetData(to_cell, patgroupid, gcell_type);

  if (GetGenericPatternFlag())		// need to translation gcells to lcells
    {
       const Int2dArray *arr = GetLtoGCellIds();
       if ((arr != NULL) && (pin >= 0) && (pin < arr -> GetSize()) && ((*arr)[pin].GetSize() > 0))
         {
           int new_from = (*arr)[pin].FindValue(from_cell);
           if (new_from >= 0)
             from_cell = new_from;
           int new_to = (*arr)[pin].FindValue(to_cell);
           if (new_to >= 0)
             to_cell = new_to;
         }
    }

  // check to see if the work space is open for this pattern, if it is not open
  // create the work space object (the workspace will be empty) 
  bool opened_ws = FALSE;
  WSVectorDataStorage* ws_ptr	= GetWSPtr(opened_ws, TRUE);
  if (data_ratio > 1)
      ws_ptr = GetDataRatioWSPtr(data_ratio);

  if (ws_ptr == NULL) return 0;

  if (opened_ws) {
      ws_ptr->DeselectAllVectorComponents ();
  }
  ws_ptr->SelectVectorComponent(EV_VECTOR_LEVELS);

  // check each block for the first occurrence of the transition
  int num_blocks = ws_ptr->GetNumBlocks();
  int16 cellid = -1;
  for (int block_num = 0; block_num < num_blocks && transition_found == FALSE; block_num++)
    {

	// look for the transition in the workspace
	transition_location = ws_ptr->GetTransitionLocation(block_num, pin, from_cell, to_cell, cellid);
	if (transition_location != -1)
	    transition_found = TRUE;
    }


  return transition_location; 
}

//-----------------------------------------------------------------------------------
// Find a given string in the pattern base on the field that is specified.  Used
// for pattern debug tool.
//-----------------------------------------------------------------------------------
int PatternLV::
FindStringInField(const char* string, ev_FindInField field, int current_offset, int &alt_offset, int search_forward, int case_sensitive)
{
    switch(field) {
        case ev_FindFieldLabel:
	    return FindLabelOffset(string, current_offset, alt_offset, search_forward, case_sensitive);
        case ev_FindFieldUInst:
	    return FindMicroOffset(string, current_offset, alt_offset, search_forward, case_sensitive);
        default:
	    return -1;
    }
}


//-----------------------------------------------------------------------------------
// Find a given label in the pattern if it exists.  Used for searching for labels 
// within patternDebugTool.
// Go through the label table and look for the requested label. If the label is found
// retrieve the info for the label which contains the offset.
//-----------------------------------------------------------------------------------
int PatternLV::
FindLabelOffset(const char* label, int current_offset, int &alt_offset, int search_forward, int case_sensitive)
{
    int new_offset = -1;
    alt_offset = -1;
    if (label == NULL)
        return -1;
    size_t nchar_lab = strlen(label);
    if ( nchar_lab < 1 ) // empty string check
        return -1;

    TSLabelData &label_table = GetLabelTable();
    int num_labels = label_table.GetNumLabels();
    if (num_labels < 1)
        return -1;

    boolean found = FALSE;
    for (int ii = 0; ii < num_labels; ii++) {
        const char* loc_label = label_table.GetLabelNameI(ii);
	if (loc_label != NULL) {
	    size_t nchar_loc = strlen(loc_label);
	    if (case_sensitive) {
	        if ( strstr(loc_label, label) != NULL)
		    found = TRUE;
	    }
	    else {
	        // case insensitive
	      if ( evm_strcasestr (loc_label, label) != NULL ) // 99744
	          found = TRUE;
	    }
	}
	if (found) {
            int st_addr=0, stcount=0, end_addr=0, end_count=0, lstats = 0;
            const char* label_name = NULL;
            /*int status =*/ label_table.GetLabelInfoI(ii, label_name, st_addr, stcount, 
						   end_addr, end_count, lstats);
	    if (search_forward) {
	        // new_offset is greater or equal, alt_offset is always greater
	        if (end_addr >= current_offset && (new_offset == -1 || end_addr < new_offset)) {
		    new_offset = end_addr;
		}
		if (end_addr > current_offset && (alt_offset == -1 || end_addr < alt_offset))
		    alt_offset = end_addr;
	    }
	    else {
	        if ((st_addr <= current_offset || current_offset == -1) && (st_addr > new_offset)) {
		    new_offset = st_addr;
		}
	    }
	    found = FALSE;  // search for another possible hit
	}
    }

    return new_offset;
}



//-----------------------------------------------------------------------------------
// Find a given uinst in the pattern if it exists.  Used for searching for microinstructions
// within patternDebugTool.
// Go through the label table and look for the requested label. If the label is found
// retrieve the info for the label which contains the offset.
//-----------------------------------------------------------------------------------
int PatternLV::
FindMicroOffset(const char* uinst, int current_offset, int &alt_offset, int search_forward, int case_sensitive)
{

    int new_offset = -1;
    alt_offset = -1;
    if (uinst == NULL)
        return -1;
    if (strlen(uinst) < 1) // empty string check
        return -1;

    // check to see if the work space is open for this pattern, if it is not open
    // create the work space object (the workspace will be empty) 
    bool opened_ws = FALSE;
    WSVectorDataStorage* ws_ptr = GetWSPtr(opened_ws, TRUE);
    if (ws_ptr == NULL) return -1;

    // loop through blocks to find next match
    int num_blocks = ws_ptr->GetNumBlocks();
    boolean found = FALSE;
    boolean done = FALSE;
    for (int block_num = 0; block_num < num_blocks && done == FALSE; block_num++)
    {
        int offset = 0;
	int num_vecs = 0;
	int* uinst_array = ws_ptr->GetMicroInstBlockData (block_num, offset, num_vecs);

	if (uinst_array == NULL || num_vecs == 0)
	    continue;

	// skip whole block if searching is irrelevant
	if (search_forward && (current_offset > (offset + num_vecs)))
	    continue;
	if (search_forward == 0 && current_offset <= offset && current_offset != -1)
	    break;

	micro_instr_id micro_inst_id;
	for (int ii = 0; ii < num_vecs && done == FALSE; ii++) {
	    micro_inst_id.data = uinst_array[ii];
	    if (micro_inst_id.id.inst_id == MICRO_ID_NOP)  // no uinst, so skip
	        continue;
	    
	    int temp_offset = offset + ii;
	    if (search_forward && current_offset > temp_offset)
	        continue;
	    if (search_forward == 0 && current_offset < temp_offset && current_offset != -1)
	        break;

	    const char* loc_uinst = NULL;
	    if (micro_inst_id.id.inst_id < MICRO_ID_LAST) {
	        MicroInstTable* micro_inst_table = MicroInstDataPtr.dref();
		if (micro_inst_table != NULL)
		loc_uinst = micro_inst_table->GetMicroInstData(micro_inst_id.id.inst_id);
	    }
	    else if (micro_inst_id.id.repeat_count > 0) {
	        // generate a repeat microinstruction
	        loc_uinst = GetMicroInst(temp_offset);
	    }

	    if (loc_uinst != NULL) {
	        if (case_sensitive) {
		    if (strstr(loc_uinst, uinst) != NULL)
		        found = TRUE;
		}
		else {
		    // case insensitive
		    if (evm_strcasestr (loc_uinst, uinst) != NULL) // 99744
		        found = TRUE;
		}
	    }
	    if (found) {
	        if (search_forward) {
		    // new_offset is greater or equal, alt_offset is always greater
		    if (temp_offset >= current_offset) {
		        new_offset = temp_offset;
		    }

		    if (temp_offset > current_offset) {
		        alt_offset = temp_offset;
			done = TRUE;
		    }
		}
		else {
		    if (temp_offset <= current_offset || current_offset == -1) {
		        new_offset = temp_offset;
		    }
		    else
		      done = TRUE;
		}
		found = FALSE;  // search for another possible hit
	    }
	}
    }

    return new_offset;
}

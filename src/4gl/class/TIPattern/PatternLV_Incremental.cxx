//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: PatternLV_Incremental.cxx
// Created: Apr 25, 2000
// Description:
//

#include <TIPattern.hxx>
#include <PatternGroup.hxx>
#include <WFTData.hxx>
#include <unistd.h>
#include <filestuff.h>
#include <TriggerRefId.hxx>
#include <algorithm>
#include <regex.h>  


#if PHASE_EXEC_LIB
#define do_SEMAPHORE_CHECKS
#endif

#ifdef do_SEMAPHORE_CHECKS
#define CHECK_SEM tr_check_shm_sem_c CheckSem (__FILE__, __LINE__)
#else
#define CHECK_SEM
#endif






/****************************************************************************/
/*                                                                          */ 
/****************************************************************************/
void PatternLV::
SetOverlayMode( int pat_overlayed)

{
    Flags.p.OverlayedPat = pat_overlayed;
    if (Flags.p.OverlayedPat)
    {
	EVO_TIPattern* tipat = GetParentObj();
        std::string tmpUpfDir = EVO_TIPattern::GetTmpUpfDir();
        std::string cmd("mkdir -p ");
        cmd += tmpUpfDir;
        system(cmd.c_str());
	tipat->SetEpfPathName(tmpUpfDir.c_str());
    }
}


//-------------------------------------------------------------------------------------------------------
// This method sets the flag on the PatternWorkSpace to make it permanent. This method is called by the 
// TestProg MakeRemovableWSPermanent method.
//-------------------------------------------------------------------------------------------------------
void PatternLV::
MakeWorkSpacePermanent()
{
    // Mark all the workspaces permanent
    int num_ws = WorkSpaceArray.LargestDefined() + 1;
    for (int ii = 0; ii < num_ws; ++ii) {
        WSVectorDataStorage* ws_ptr = WorkSpaceArray[ii].dref();
        if ((ws_ptr != NULL) && (ws_ptr->WSRemovable())) {
            ws_ptr->MakeRemovableWSPermanent();
        }
    }
}


//-------------------------------------------------------------------------------------------------------
// Takes the WorkSpace for this PatternLV out of the removable workspace list (if it was removable)
// and sets the Flag in the workspace to make it permanent.  This method is checks to see if the
// Workspace is removable, if it is it calls TestProg_Stage2::MakeRemovableWSPermanent method to
// make the workspace permanent.
//-------------------------------------------------------------------------------------------------------
void  PatternLV::MakeWSPermanent()
{
  bool opened_ws = FALSE;
  WSVectorDataStorage* ws_ptr = GetWSPtr(opened_ws);     // update WSVectorDataStorage with the new cache path
  if (ws_ptr !=  NULL && ws_ptr->WSRemovable())
    {
      EV_CURTP->Stage2()->MakeRemovableWSPermanent(this);
    }
}



//************************************************************************************************/
// Returns true if the file needs to be updated. Also checks to make sure the .flex file and .cpg
// file exist or not and have write rights. Prompts the user to save the changes. If user answers
// do not save the changes or the pattern was not dirty, the function returns FALSE. If the 
// check_translations_rights is TRUE, the method will check for file existance and right 
// permission. 
//************************************************************************************************/
int PatternLV::
FileUpdateRequired(int check_translations_rights)
{
    bool opened_ws = FALSE;
    WSVectorDataStorage* ws_ptr	= GetWSPtr(opened_ws);
    int ws_dirty=0;
    EVP_PatternGroup* pg = GetPGPtr();
    tr_assert(pg != NULL);

    int lv_dirty = FALSE;


    if (ws_ptr == NULL)
	ws_dirty = FALSE;
    else
	ws_dirty = ws_ptr->FileUpdateRequired();

    lv_dirty = (LVFileDirtyBits != LV_GlobalDirtyBitsClear) || ws_dirty || Flags.p.OverlayedPat || check_translations_rights;

    if (lv_dirty)
    {
	EVO_TIPattern* pat = (EVO_TIPattern*)TIPatternPtr.dref();
	if (pat->GetPartialTranslationErrorFlag()) {
	  // there was a pattern translation error, prevent the file from being saveed. 
	  return FALSE;
	}


        // get the resolved path to the patternlv binary file
	char pat_file[PATH_MAX];
	const char* pat_path = pat->GetEpfPathName();
	sprintf (pat_file, "%s%s", EV_NS(pat->GetFileName()), GetExt());

	const char* tmp_pat_filepath = NULL;

	const char* loadFilePath = dir_part(pat->GetAioLoadFromFile());
	if(loadFilePath != NULL && strcmp(loadFilePath,"") != 0)
	  tmp_pat_filepath = ResolveObjectFile(pat_file, pat_path, FALSE, loadFilePath);

	if (tmp_pat_filepath == NULL)
	  tmp_pat_filepath = ResolveObjectFile(pat_file, pat_path, FALSE, GetAIODefaultPath());

        char* pat_filepath = NULL;
	char* pat_dirpath = NULL;

	int pat_file_exists = FALSE;
	if (tmp_pat_filepath != NULL && access(tmp_pat_filepath, F_OK) == 0)	// check to see if the PatternLV epf file exists
        {
           pat_file_exists = TRUE;
           pat_filepath = new char[ strlen( tmp_pat_filepath ) + 1 ];
           strcpy( pat_filepath, tmp_pat_filepath );
        }

	PatternErrorObject* error_ptr = GetErrorPtr();
	if (error_ptr != NULL)
	    error_ptr->SetObjectName(GetName());

	if (!pat_file_exists)	// cannot save the file, .epf file does not exist
        {
	    // Definite error if mode is Update, otherwise check permission on directory instead of .flex file
	    if (file_open_mode != EVf_Update)
	    {

	      // Check permission for directory here and if not available display error and return FALSE, otherwise continue
	      const char* tmp_pat_dirpath = NULL;
	      if(loadFilePath != NULL)
		  tmp_pat_dirpath = ResolveObjectFile("", pat_path, FALSE, loadFilePath);

	      if (tmp_pat_dirpath == NULL)
		tmp_pat_dirpath = ResolveObjectFile("", pat_path, FALSE, GetAIODefaultPath());

		if (tmp_pat_dirpath != NULL && access(tmp_pat_dirpath, F_OK) == 0)	// check to see if the PatternLV binary directory exists
                {
                   pat_file_exists = TRUE;
                   pat_dirpath = new char[ strlen( tmp_pat_dirpath ) + 1 ];
                   strcpy( pat_dirpath, tmp_pat_dirpath );
                }
	    }
	    if (!pat_file_exists)
	    {
	        char err_path[PATH_MAX];
		strcpy(err_path, pat_path);
		if (file_open_mode == EVf_Update)
		{
		    strcat(err_path,"/");
		    strcat(err_path, pat_file);
		}
		if (error_ptr != NULL)
		{
		    error_ptr->SetFileName(pat_file);
		    error_ptr->SetErrorData(err_path);
		    if (check_translations_rights == FALSE)
		      error_ptr->SetErrorType(EVP_Error_SaveFileInvalid);
		    else
		      error_ptr->SetErrorType(EVP_Error_TransFileInvalid);
		    (void)error_ptr->DisplayErrorMsg(0);
		}
                if( pat_filepath ) delete[] pat_filepath;
                if( pat_dirpath ) delete[] pat_dirpath;
		return FALSE;
	    }
        }

	int pat_write_access   = FALSE;	// check for write access for the file or path (in case of Create mode)


	int save_access_abort = TRUE;	// the first time through the while loop this var will cause the save 
        				// question to be asked. If the file did not have proper writes and the 
        				// user requests a retry, this var will prevent the save question from 
					// being asked twice if the problem was corrected.


	while (!pat_write_access)	// check for write access to the file or directory
        {
	    if ((pat_dirpath != NULL))	// pat_dirpath will be NULL, if Pattern file is already present (in which case check access permission for the Pattern file).
	    {
		if (access(pat_dirpath, W_OK) == 0)
		    pat_write_access = TRUE;	// pattern directory has write access
	    }
	    else
	    {
		if (access(pat_filepath, W_OK) == 0)
		    pat_write_access = TRUE;	// pattern file has write access
	    }


            {
		if (pat_write_access)
		{
		    if (error_ptr == NULL)
                    {
                       if( pat_filepath ) delete[] pat_filepath;
                       if( pat_dirpath ) delete[] pat_dirpath;
                       return FALSE;
                    }
		    if (!save_access_abort)
                    {
                       if( pat_filepath ) delete[] pat_filepath;
                       if( pat_dirpath ) delete[] pat_dirpath;
                       return TRUE;	// file previously did not have write access
								// but that problem was fixed, so don't 
								// ask the save question again
                    }

		    if (check_translations_rights == FALSE)
		      {
			// only prompt the user if saving is not from transation
			error_ptr->SetFileName(pat_file);
			error_ptr->SetErrorType(EVP_Error_SaveLV);
			int abort = error_ptr->DisplayErrorMsg(0);	// ask user if he wants to save changes
			error_ptr->ErrorCount = 0;
			if( pat_filepath ) delete[] pat_filepath;
			if( pat_dirpath ) delete[] pat_dirpath;
			if (abort)
			  return FALSE;	// user said, don't save
			else
			  return TRUE;	// user said yes, save the changes
		      }
		    else {
                      if( pat_filepath ) delete[] pat_filepath;
                      if( pat_dirpath ) delete[] pat_dirpath;
		      return TRUE;
		    }
                }
		else	// file/dir does not have write rights
                {
                   if (error_ptr == NULL)
                   {
                      if( pat_filepath ) delete[] pat_filepath;
                      if( pat_dirpath ) delete[] pat_dirpath;
                      return FALSE;
                   }
		    error_ptr->SetErrorData(pat_filepath);

		    if (check_translations_rights == FALSE)
		      error_ptr->SetErrorType(EVP_Error_SaveAccessLV);
		    else
		      error_ptr->SetErrorType(EVP_Error_SaveAccessTransLV);

		    save_access_abort = error_ptr->DisplayErrorMsg(0);	// prompt user to change the rights
		    error_ptr->ErrorCount = 0;
		    if (save_access_abort)
                    {
                       if( pat_filepath ) delete[] pat_filepath;
                       if( pat_dirpath ) delete[] pat_dirpath;
                       return FALSE;	// user said don't save changes
                    }
                }
            }
        }	// loop until the files/dirs have write access or the user says don't
		// save the changes (don't save will return out of this loop)
        if( pat_filepath ) delete[] pat_filepath;
        if( pat_dirpath ) delete[] pat_dirpath;
    }
    else
	return FALSE;	// no modifications have been made to this pattern
 
   return FALSE;
}

//-------------------------------------------------------------------------------------------------------
// ProcessCellUsageChanges - updates the contents of the CellTable and WFTID for the specified
//                           cellid and pin.
//-------------------------------------------------------------------------------------------------------
void PatternLV::
ProcessCellUsageChanges(int pin, int cellid, int wftid, EVP_PatternGroup* pg_ptr, 
			EV_WFTData* wftdata, int usage, int delete_cell)
{
  if (cellid < 0) return;
  if (delete_cell)
    // Remove one usage of the cell from the CellTable
    int new_usage = pg_ptr->RemoveCell(pin, cellid, 1, CPGPatternId);
  else {
    // Add one usage of the cell to the CellTable
    pg_ptr->IncCellUsage(pin, cellid, usage, CPGPatternId);
  }
  
  // Process the changes in the WFTID
  // First Get the global CellID of the old cell
  EVP_GCellType gcell_type (EVP_NormalId, ((Pattern_type.GetPatternContent() == UTL_KAP_PAT) ? TRUE : FALSE), FALSE);
  EVP_GCellID gcell_id(cellid, cpgid, gcell_type);
  int gcellid = (int)gcell_id;
      
  if (delete_cell)
      {
	  int removed_patrefdata=0;
	  // Remove one usage count from the WFTID., this method ripples through all the dependent
	  // wftids and also sets the dirty flag if that last usage of this gcellid was removed.
	  int new_cellid_usage  = wftdata->RemoveCellID(pin, gcellid, removed_patrefdata);
	  if (removed_patrefdata)
	      // remove the last entry in the WFTID, therefore remove the WFTID from the Pattern
	      RemoveWFTid(wftid);
      }
  else
      // Add one usage count to the WFTID
      wftdata->AddCellID(pin, gcellid, usage);
}


//-------------------------------------------------------------------------------------------------------
// This method adds/removes usages for the Cells on the specified vector to the CellTable and the
// WFTID. When a vector is inserted its contents are copied in the workspace, this method
// needs to be called to let the CellTable and WFTID know that the new vector is there.
//-------------------------------------------------------------------------------------------------------
void PatternLV::
ProcessCellUsageChanges(int vector, int usage, int delete_cell)
{
  bool opened_ws=0;
  WSVectorDataStorage* ws_ptr	= GetWSPtr(opened_ws);
  if (ws_ptr == NULL) return;

  EVP_PatternGroup* pg_ptr	= GetPGPtr();


  // Get the WFTID for this vector, first get vector id
  EVP_VectorID vector_id = GetVectorID(vector);
  
  EV_HeaderId header_id = vector_id.GetHeaderID();
  EVO_SignalHeader* sh = header_id.GetHeader();
  EV_ASSERT1(sh != NULL, "processing cell usage changes from Insert/Delete vector, vec = %d", vector);
  int max_scan_chain_size = sh->GetMaxScanChainLength();

  // check to see if this vector is a scan vector or not and set 
  // VectorContainsScanPins, and ScanChainLength (if needed).
  SetVectorType(sh);


  // Get the wftref name from the vectorid
  EV_WFTNameId wftnameid = vector_id.GetWFTNameId();
  const char* waveform_ref = wftnameid.GetName();

  // now get the wftid and the 
  EV_WFTid  wftid(waveform_ref, cpgid, this);
  EV_WFTData* wftdata = wftid.GetData();


  EVP_PinSupportData* PinSupportDataSubObj = GetPinSupportData();
  if (PinSupportDataSubObj == NULL) return;
  int maxpgid;
  int* PerPinDataRatios = PinSupportDataSubObj->GetPerPinDataRatios(maxpgid);

  // process the cell changes (non scan pins only) in the vector data
  int num_pins =0;
  int* pin_list = lv_pins.GetPinList(num_pins);
  int pin_index = 0;


  // now remove the vector data from the work space
  int num_ws = WorkSpaceArray.LargestDefined() + 1;
  for (int dataRatio = 0; dataRatio < num_ws; ++dataRatio) {
      WSVectorDataStorage* dr_ws_ptr = WorkSpaceArray[dataRatio].dref();
      if (dr_ws_ptr != NULL) {

	  EVP_PerPinVecData vec_data;
	  bool bstatus = dr_ws_ptr->GetDataRatioVectorData (vector, vec_data);
	  int num_dr_pins = vec_data.size();

	  const Int2dArray* ltogcellid = GetLtoGCellIds();
  	  for (int pin = 0; pin < num_dr_pins; pin++) {
	      // do not process the changes for duplicate pins or scan pins.
	      // duplicate pins do not add to the usage count for the CellTable
	      // or PatRefReqTable. ScanPins will be processed by the loop below.
	      if (pin_types[pin] == EV_WS_NORMAL_PIN && PerPinDataRatios[pin] == dataRatio)   {
		  std::vector<int16>& dr_vec_data = vec_data[pin];
		  std::vector<int16>::iterator cell_iter;
		  for (cell_iter = dr_vec_data.begin(); cell_iter != dr_vec_data.end(); cell_iter++) {
		      int cellid = *cell_iter;
		      if (cellid < 0) continue;
		      // convert the local cellid to a pattern group cellid.
		      cellid = ((*ltogcellid)[pin][cellid] & 0x7FFFFFFF);
		  
		      ProcessCellUsageChanges(pin, cellid, (int)wftid, pg_ptr, 
					      wftdata, usage, delete_cell);  
		  }
	      }
	  }
      }
  }


  // read the scan data from the vector into the ScanData array
  if (Flags.p.VectorContainsScanPins) {
      ReadScanChainsFromWS(vector, ws_ptr, sh, sh->GetMaxScanChainLength());
      for (pin_index = 0; pin_index < num_pins; pin_index++) {
	  int pin = pin_list[pin_index];
	  int16* scan_pin_data = NULL;
	  if (pin_types[pin] == EV_WS_SCAN_PIN)
	      scan_pin_data = (int16*)&MultiAliasData[pin][0];
	  
	  // only process scan pins
	  if (scan_pin_data != NULL)  {
	      for (int chain_index = 0; chain_index < max_scan_chain_size; chain_index++)
		  ProcessCellUsageChanges(pin, scan_pin_data[chain_index], (int)wftid, 
					  pg_ptr, wftdata, usage, delete_cell);  
	  }
      }
  }

}


//-------------------------------------------------------------------------------------------------------
// Increments/Decrements the CellTransition object for the from/to transition specified. Used
// when a vector is inserted or deleted.
//-------------------------------------------------------------------------------------------------------
void PatternLV::
ProcessCellTransitions (int from_vector, int to_vector, int usage, int increment, int insert)
{

  bool opened_ws=0;
  WSVectorDataStorage* ws_ptr	= GetWSPtr(opened_ws);
  if (ws_ptr == NULL) return;

  int num_pins = vector_data.GetSize();
  int to_data_created = FALSE;

  // read the vector data for the from vector
  VectorLevelsData *from_data = new VectorLevelsData(num_pins);
  int status  = ws_ptr->GetLevelsData(from_vector, *from_data);
  tr_assert(status == 0);


  // check to see if the from vector contains scan data
  EV_HeaderId from_id = GetHeaderId(from_vector);
  EVO_SignalHeader* from_sh = from_id.GetHeader();
  EV_ASSERT1(from_sh != NULL, "processing cell transitions from Insert/Delete vector, vec = %d", from_vector);

  // check to see if this vector is a scan vector or not and set 
  // VectorContainsScanPins, and ScanChainLength (if needed).
  SetVectorType(from_sh);


  // read the scan data from the from vector into the ScanData array
  // and prepare the contents of the from vector so it contains the
  // last element of the scan chain for each scan pin.
  if (Flags.p.VectorContainsScanPins)
    {
      // read the scan data for the from vector.
      ReadScanChainsFromWS(from_vector, ws_ptr, from_sh, from_sh->GetMaxScanChainLength());

      // prepare the from_data array for processing scan transitions. This
      // method copies the last scan cell into the from_data_array for each
      // scan pin. This makes the ProcessCellTranstions method process the transitions
      // between the last element of the scan chain for the previous vector and the
      // first element of the scan chain for the current vector. The transitions of
      // the elements in the chain are processed below.
      PrepareScanTransitions(from_sh, from_data->GetArray(), num_pins, TRUE);
    }
  else if (from_sh->GetMaxDataRatio() > 1)
    {
      // read the MultiAliasData for the workspace.
      ReadMultiAliasDataFromWS(from_vector);

      // prepare the from_data array for processing MultiAliasData transitions. This
      // method copies the last MultiAliasData cell into the from_data_array for each
      // pin with a DataRatio > 1. This makes the ProcessCellTranstions method process the transitions
      // between the last element of the MultiAliasData the previous vector and the
      // first element of the MultiAliasData for the current vector. The transitions of
      // the elements in the MultiAliasData pins processed below.
      PrepareMultiAliasDataTransitions(from_sh, from_data->GetArray(), num_pins, TRUE);
    }

  VectorLevelsData *to_data = from_data;

  // The from_vector will equal to vector from the case of inserting vectors. 
  // the number of vectors inserted is specified in the usage parameter
  if (from_vector != to_vector)
    {
      to_data = new VectorLevelsData(num_pins);
      to_data_created = TRUE;
      status  = ws_ptr->GetLevelsData(to_vector, *to_data);
      tr_assert(status == 0);
    }

  // check to see if the to vector contains scan data
  EV_HeaderId to_id = GetHeaderId(to_vector);
  EVO_SignalHeader* to_sh = to_id.GetHeader();
  EV_ASSERT1(to_sh != NULL, "processing cell transitions from Insert/Delete vector, vec = %d", to_vector);


  // check to see if this vector is a scan vector or not and set 
  // VectorContainsScanPins, and ScanChainLength (if needed).
  SetVectorType(to_sh);



  // read the scan data from the to vector into the ScanData array
  // and prepare the contents of the to vector so it contains the
  // first element of the scan chain for each scan pin.
  if (Flags.p.VectorContainsScanPins)
    {
      // copy the from_data to the to_data if the from and to vectors are
      // the same. (need to do this because of the scan pins (the from_data 
      // array will contain the last element of the scan chain, and the to_data 
      // array will contain the first element if the scan chain.
      if (from_vector == to_vector)	/* This will be true when InsertVector is called on a scan vector */
	{
	  to_data = new VectorLevelsData(*from_data);
	  to_data_created = TRUE;

	  // no need to read the scan data (from and to are the same, the scan data has already been
	  // read in by the from vector code.
	}
      else
	  // read the scan data for the to vector
          ReadScanChainsFromWS(to_vector, ws_ptr, to_sh, to_sh->GetMaxScanChainLength());

      // prepare the to_data array for processing scan transitions. This
      // method copies the first scan cell into the to_data_array for each
      // scan pin. This makes the ProcessCellTranstions method process the transitions
      // between the last element of the scan chain for the previous vector and the
      // first element of the scan chain for the current vector. The transitions of
      // the elements in the chain are processed below.
      PrepareScanTransitions(to_sh, to_data->GetArray(), num_pins, FALSE);


      // process the transitions in the scan chain for the from vector.
      if (increment == FALSE)
	{
	  // remove the transitions for the scan chain for the vector being removed.
	  ProcessScanTransitions(to_sh, num_pins, 1, FALSE);
	}
      else
	{
	  // process the scan transitions for the vector being inserted
	  if (insert)
	    ProcessScanTransitions(to_sh, num_pins, 1, TRUE);
	}
    }
  else if (to_sh->GetMaxDataRatio() > 1) {
      // copy the from_data to the to_data if the from and to vectors are
      // the same. (need to do this because the from_data array will contain 
      // the last element of the MultiAliasData array, and the to_data 
      // array will contain the first element if the MultiAliasData array.
      if (from_vector == to_vector)	/* This will be true when InsertVector is called on a MultiAliasData vector */
	{
	  to_data = new VectorLevelsData(*from_data);
	  to_data_created = TRUE;

	  // no need to read the scan data (from and to are the same, the scan data has already been
	  // read in by the from vector code.
	}
      else
	  // read the MulitAliasData data for the to vector
          ReadMultiAliasDataFromWS(to_vector);

      // prepare the to_data array for processing MultiAliasData transitions. This
      // method copies the first scan cell into the to_data_array for each
      // pin with a DataRatio > 1.
      PrepareMultiAliasDataTransitions(to_sh, to_data->GetArray(), num_pins, FALSE);


      // process the transitions in the MultiAliasData for the from vector.
      if (increment == FALSE)
	{
	  // remove the transitions for the MultiAliasData for the vector being removed.
	  ProcessMultiAliasDataTransitions(to_sh, num_pins, 1, FALSE);
	}
      else
	{
	  // process the MultiAliasData transitions for the vector being inserted
	  if (insert)
	    ProcessMultiAliasDataTransitions(to_sh, num_pins, 1, TRUE);
	}

  }
  
  // now modify the transitions for each pin

  int16* from_cell_ids = from_data->GetArray();
  int16* to_cell_ids = to_data->GetArray();
  ProcessCellTransitions(from_cell_ids, to_cell_ids, num_pins, usage, increment);
  
  delete from_data;
  if (to_data_created)
    delete to_data;



  
}


//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
int PatternLV::
CreateVector(int num_vectors, EV_HeaderId hdr_id, const char *wf_ref)
{
  CHECK_SEM;
  int st = 0;
  if (work_space_mode == EV_WS_SEQUENTIAL) return 0;
  
  NumInvalidVectors += num_vectors;
  bool opened_ws = FALSE;
  WSVectorDataStorage* ws_ptr = GetWSPtr(opened_ws);
  
  if (ws_ptr == NULL) 
    {
      PatternErrorObject* error_ptr = GetErrorPtr();
      if (error_ptr != NULL)
          error_ptr->SetErrorType(EVP_Error_CreateNoWS);
      return -1;
    }

  // Mark both CellTableDirty as well as PinListDirty
  // If vector contains only alias '0', CellTableDirty is not marked by CompileCell
  SetFileDirtyBits(LV_CellTableDirty | LV_PinListDirty);
  
  // this will recreate the vector_data (creates new virtual memory for the vector data)
  // CleanupVecotrData is called at end of the compile to delete this virtual memory. This
  // needs to be done because the next process that accesses this object may be at a 
  // different physical memory location.
  InitializeVMArrays();

  EVP_PatternGroup* pg_ptr = GetPGPtr();

  // Compile the new vector, this vector is created by using the spcified
  // wftref and the alias character represented by aliasid 0, and creating
  // a Cell for this in the CellTable. The usage counts of the cell are then
  // incremented for the specified num_vectors, the gcellid is created and
  // added to the patrefreq table and then the data (cellid per pin) is 
  // written to the workpace and the CellTranstions are updated.
  //


  EVO_SignalHeader *sig_hdr=NULL;
  EV_Pgid pins;
        
  int16* vec_data   = vector_data.GetArray();
  int vec_data_size  = vector_data.GetSize();
  sig_hdr = EV_HeaderId::GetHeader(hdr_id);
  int num_signals = sig_hdr->GetNumSignals();

  // Get the id that represents the pattern requirements for this wftref
  const char* waveform_ref = (wf_ref != NULL) ? wf_ref : "__NEWVECWFT__";
  WFTRefID wftref(waveform_ref);
  (void) GetLWFTRefID(wftref);

  // now create the vector_attr array to initialize all pins to aliaid 0
  sig_hdr = EV_HeaderId::GetHeader(hdr_id);
  for (int sig_index = 0; sig_index < num_signals; sig_index++) {
      const BaseSignalHeaderRec *rec = sig_hdr->GetSignalHeaderRec(sig_index);
      int pin_data_ratio = (rec != NULL) ? rec->GetDataRatio() : 1;
      ev_signal_header_type type = rec->GetType();
      if (type == EV_SIGNAL_HEADER_BUS_REC)  {
          int pins_in_bus = 0;
          SignalHeaderBusRec *srec = (SignalHeaderBusRec*)rec;
          EV_Pgid bus_pins  = srec->GetPgid();
          int* bus_pin_list = bus_pins.GetPinList(pins_in_bus); 
          int pin = -1;

          for (int pin_index = 0; pin_index < pins_in_bus; pin_index++) {
              pin = bus_pin_list[pin_index];
              vec_data[pin] = -1;
          }
      }
      else {
          int pin = rec->GetWSIndex();
          vec_data[pin] = -1;
      }
  }

  int domain_gwid_index = 0;
  EV_WFTNameId wftnameid = EV_WFTNameId(waveform_ref, cpgid);
  int wftnameidv = (int)wftnameid;
  EVP_VectorID vector_id (wftnameid, hdr_id, domain_gwid_index);
  // Mixed signal patterns are stored in the workspace as localids
  int lvectorid  = GetLVectorId(vector_id);

  // Create space in the workspace, and initialize the vectorid.
  // so that PatternTools will be able to come up.
  st = ws_ptr->CreateVector(lvectorid, num_vectors);
  if (st != 0) {
      PatternErrorObject* error_ptr = GetErrorPtr();
      if (error_ptr != NULL)
          error_ptr->SetErrorType(EVP_Error_InsertWSError);
      return st;
    }


  // write the cellids to the work space.
  VectorLevelsData *levels_data = new VectorLevelsData(vec_data_size, vec_data);
  for (int vec = 0; vec < num_vectors; vec++)
    // set the levels data in the work space
    ws_ptr->SetLevelsData(vec, *levels_data);

  // set the levels data array pointer null before destructing 
  levels_data->Zap();
  delete levels_data;

  Size = Size + num_vectors;
  PatternCount += num_vectors;
  ChangeNotify((EVP_PatternLVStatus)(EVP_PatternStale | EVP_ChangeLabel), EVP_PatLVMarkDirty);

  // cleanup the virtual pointers used by this method.
  CleanupVectorData();
  return st;
}


//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
int PatternLV::
InsertVector(int vector_number, int num_vectors)
{

  int status = 0;

  CHECK_SEM;
  if (work_space_mode == EV_WS_SEQUENTIAL) return 0;
  MakeWSPermanent();
  
  bool opened_ws = FALSE;

  // open the workspace if it does not exist, this will be true when a new pattern is created
  // from the tool.
  WSVectorDataStorage* ws_ptr	= GetWSPtr(opened_ws, TRUE);
  EVP_PatternGroup* pg_ptr	= GetPGPtr();
  
  PatternErrorObject* error_ptr = GetErrorPtr();
  if (ws_ptr == NULL) {
      if (error_ptr != NULL)
          error_ptr->SetErrorType(EVP_Error_InsertNoWS);
      return -1;
  }
  if (Size == 0) {
      status =  CreateVector(num_vectors, default_header_id, NULL);
      return status;
  }

  // now insert the vector data to the work space
  int num_ws = WorkSpaceArray.LargestDefined() + 1;
  for (int ii = 0; ii < num_ws; ++ii) {
    WSVectorDataStorage* ws_ptr = WorkSpaceArray[ii].dref();
    if (ws_ptr != NULL) {  
      int st = ws_ptr->InsertVector(vector_number, num_vectors);
      if (st != 0) {
        if (error_ptr != NULL)
          error_ptr->SetErrorType(EVP_Error_InsertWSError);
        return st;
      }
    }
  }
  Size = Size + num_vectors;
  ChangeNotify((EVP_PatternLVStatus)(EVP_InitialLoad | EVP_PatternStale | EVP_ChangeLabel), EVP_PatLVMarkDirty);
  
  PatternLabels.UpdateCountAndAddr(vector_number, num_vectors);    // add to the count and add of the labels
  LVFileDirtyBits |= LV_LabelTableDirty; 
  PatternCount    += num_vectors;
  NumInvalidVectors += num_vectors;
  if (Flags.p.ReferenceTableUsed)
    {
      ReferenceTablePtr->UpdateRefAddrs(vector_number, num_vectors);    // update address for references
      ReferenceTablePtr->UnresolveRefs(this, this);
      LVFileDirtyBits	|= LV_MicroInstRefTableDirty; 
    }


  // update the SegmentLookup data
  EV_SegmentLookup* segment_lookup = GetSegmentLookupI();
  if (segment_lookup != NULL)
    {
      for (int num_vecs = 0; num_vecs  < num_vectors; num_vecs++) {
	  int new_vec = vector_number + num_vecs;
	  EVP_VectorID vectorid = GetVectorID(new_vec);
	  int vectoridv = (int)vectorid;
	  segment_lookup->IncrementalEdit(new_vec, EV_SegIncInsert, vectoridv, 1);
      }
      LVFileDirtyBits |= LV_SegmentLookupDirty;
    }


  // increment vector offsets in the SyncRefUsages after vector_number by num_vectors.
  Int2dArray& syncref_usages_array = GetSyncRefUsagesSubObj();
  int num_syncref_ids = syncref_usages_array.LargestDefined()+1;
  for (int syncref_id = 0; syncref_id < num_syncref_ids; ++syncref_id) {
      int num_locs = syncref_usages_array[syncref_id].LargestDefined()+1;
      if(num_locs > 0) {
          IntArray& arr = syncref_usages_array[syncref_id];
          int *locs = arr.GetArray();
          for(int loc=0; loc<num_locs; ++loc) {
              if(locs[loc] >= vector_number)
                  locs[loc] += num_vectors;
          }
      }
  }

   if (Flags.p.SourceLV) status = TranslateVector(LV_InsertVector, 0);

  // cleanup the virtual pointers used by this method
  CleanupVectorData();
  return status;
}





//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
int PatternLV::
DeleteVector(int vector_number, int num_vectors)
{
  CHECK_SEM;
  int st = 0;
  if (work_space_mode == EV_WS_SEQUENTIAL) return 0;
  if (num_vectors <= 0) return 0;

  MakeWSPermanent();

  bool opened_ws = FALSE;
  WSVectorDataStorage* ws_ptr	= GetWSPtr(opened_ws);
  EVP_PatternGroup* pg_ptr	= GetPGPtr();
  if (vector_number < 0 || vector_number > Size)
    {
      PatternErrorObject* error_ptr = GetErrorPtr();
      if (error_ptr != NULL)
        {
	  error_ptr->SetErrorLocation(vector_number);
	  error_ptr->SetErrorType(EVP_Error_DeleteInvalidVector);
        }
      return -1;
    }
  
  if (ws_ptr == NULL) 
    {
      PatternErrorObject* error_ptr = GetErrorPtr();
      if (error_ptr != NULL)
	error_ptr->SetErrorType(EVP_Error_DeleteNoWS);
      return -1;
    }

  
  VectorLabelsData* ldp = new VectorLabelsData();
  
  // search through vectors to be removed to find the labels to remove, and to calculate the
  // repeat counts for the vectors that are being deleted.
  
  int addr = vector_number;
  for (addr = vector_number; addr < vector_number + num_vectors; addr++)
    {
      if ( ws_ptr->GetLabelsData(addr, *ldp) == 0)
        {
	  int num_labels = ldp->GetNumLabels();
	  for (int count = 0; count < num_labels; count++)
            {
	      int llabel_id = ldp->GetLabelId(count);
	      int label_id = GetGlobalLabelId(llabel_id);
	      PatternLabels.RemoveLabel(label_id);        // remove the label this vector is deleted
            }
        }
    }
  delete ldp;
  
  // search through vectors to be removed to find the micro instructions to remove
  
  int num_repeats = 0;        // this number will not include the vector itself (rpt 2 will be 1 rpt)
  for (addr = vector_number; addr < vector_number + num_vectors; addr++)
    {
      int micro_id = ws_ptr->GetMicroInstId(addr);
      if (micro_id != -1 )
        {
	  micro_instr_id ws_micro_id;
	  ws_micro_id.data = micro_id;
	  int repeat_count = GetMicroIdRptCount(this, ws_micro_id);
	  if (repeat_count > 0)
	    num_repeats = num_repeats + repeat_count -1;
	  
	  if (ws_micro_id.id.inst_id != MICRO_ID_NOP && ws_micro_id.id.inst_id < MICRO_ID_LAST)  // micro instruction is in the table
            {
	      if (Flags.p.ReferenceTableUsed)
		ReferenceTablePtr->RemoveRef(addr);        // remove reference associated with this vector if any
	      MicroInstDataPtr->RemoveMicroInst (ws_micro_id.id.inst_id); // remove the micro inst from the table
            }
	  
        }
      else if (IsScanPattern()) {
	  // if scan vector, the counts deleted is the chain length
	  EVO_SignalHeader* sh = GetHeaderId(addr).GetHeader();
	  if (sh->ContainsScanPins())
	      num_repeats += (sh->GetMaxScanChainLength() - 1);
      }
    }
  

  // update the SegmentLookup data
  EV_SegmentLookup* segment_lookup = GetSegmentLookupI();
  if (segment_lookup != NULL)
    {
      for (int num_vecs = 0; num_vecs < num_vectors; num_vecs++)
	// delete does not require vectorid, or rpt count
	segment_lookup->IncrementalEdit(vector_number, EV_SegIncDelete, 0, 1);
      LVFileDirtyBits |= LV_SegmentLookupDirty;
    }


  EVO_TIPattern *TIPat = GetParentObj ();

  // Deal with gwids if appropriate - usage counts need to be modified.
  if (Flags.p.EnableGWIDs) {
      EV_Cpgid cpgid = TIPat->GetCpgid();
      // process the cell changes (non scan pins only) in the vector data
      int num_pins = 0;
      int* pin_list = lv_pins.GetPinList(num_pins);
      int largestPin = (int)lv_pins.Largest() +1;

     for (addr = vector_number; addr < vector_number + num_vectors; addr++) {

	 VectorLevelsData levels_data(largestPin);
	 int status = ws_ptr->GetLevelsData(addr, levels_data);
	 //don't update usage counts for empty vectors
	 if (status ==  0 && levels_data[pin_list[0]] >= 0)  {

	    EVP_VectorID vector_id = GetVectorID(addr);
  
	    EV_WFTNameId wftnameid = vector_id.GetWFTNameId();
	    EV_HeaderId headerid = vector_id.GetHeaderID();
	    EVP_IdGWID gwid = vector_id.GetIdGWID();
	    
	    // Get the wftref name from the vectorid
	    const char* waveform_ref = wftnameid.GetName();
	    
	    // now get the wftid and the wft_data affiliated with it.
	    EV_WFTid  wftid(waveform_ref, cpgid, this);
	    EV_WFTData* wftdata = wftid.GetData();
	    
	    int gwidId = gwid.GetID();
	    int pos = wftdata->DecrementGwidUsage(gwidId);       
	    tr_assert (pos != -1);
	    EVP_IdGWID globalGwid(gwidId);
	    int usage_cnt = globalGwid.DecUsage();
	}
     }
  }

  // read the cell transition table into memory. If they are already in memory
  // this method will return immediately.
  ReadCellTransitions();

  for (addr = vector_number; addr <= vector_number + num_vectors; addr++)
    {
      if ((addr > 0) && (addr < ws_ptr->GetNumVectors())) 
	{
	  // remove the cellids used by these vectors
	  if (addr < vector_number + num_vectors)
	    // update the cell table and wfitd, TRUE -> delete cell
	    ProcessCellUsageChanges(addr, 1, TRUE);
	  
	  // remove the old cell transitions for the vectors that were deleted.
	  // decrement (FALSE) the CellTransitions for addr-1 to addr, by one
	  ProcessCellTransitions(addr-1, addr, 1, FALSE);
	}
    }


  // add a new cell transition from the previous vector to its new next vector.
  // (The new vector is the vector following the end of the block that was deleted.).

  if (vector_number != 0 && vector_number + num_vectors < ws_ptr->GetNumVectors())
    // increment (TRUE) the CellTransitions for vector_number to its new next vector by one
    ProcessCellTransitions(vector_number-1, vector_number + num_vectors, 1, TRUE);
 
  // remove vector offsets in the SyncRefUsages for the deleted vectors
  Int2dArray& syncref_usages_array = GetSyncRefUsagesSubObj();
  int num_syncref_ids = syncref_usages_array.LargestDefined()+1;
  for (int syncref_id = 0; syncref_id < num_syncref_ids; ++syncref_id) {
      int num_locs = syncref_usages_array[syncref_id].LargestDefined()+1;
      if(num_locs > 0) {
          IntArray& arr = syncref_usages_array[syncref_id];
          int *locs = arr.GetArray();
          for(int loc=0; loc<num_locs; ++loc) {
              if((locs[loc] >= vector_number) && (locs[loc] < vector_number + num_vectors))
                  arr.Squeeze(loc); // delete it
          }
      }
  }

  // decrement vector offsets in the SyncRefUsages after vector_number by num_vectors.
  for (int syncref_id = 0; syncref_id < num_syncref_ids; ++syncref_id) {
      int num_locs = syncref_usages_array[syncref_id].LargestDefined()+1;
      if(num_locs > 0) {
          IntArray& arr = syncref_usages_array[syncref_id];
          int *locs = arr.GetArray();
          for(int loc=0; loc<num_locs; ++loc) {
              if(locs[loc] >= vector_number)
                  locs[loc] -= num_vectors;
          }
      }
  }

  int invalid_vecs_removed = 0;

  // now remove the vector data from the work space
  int num_ws = WorkSpaceArray.LargestDefined() + 1;
  for (int ii = 0; ii < num_ws; ++ii) {
      WSVectorDataStorage* ws_ptr = WorkSpaceArray[ii].dref();
      if (ws_ptr != NULL) {
	  if (ws_ptr->GetDataRatio() == 1)
	      st = ws_ptr->DeleteVector(vector_number, num_vectors, invalid_vecs_removed);
	  else {
	      int ivr = 0;
	      st = ws_ptr->DeleteVector(vector_number, num_vectors, ivr);
	  }
          if (st != 0) {
              PatternErrorObject* error_ptr = GetErrorPtr();
              if (error_ptr != NULL)
                  error_ptr->SetErrorType(EVP_Error_DeleteWSError);
              return st;
          }
      }
  }

  NumInvalidVectors -= invalid_vecs_removed;
  Size = Size - num_vectors;
  ChangeNotify((EVP_PatternLVStatus)(EVP_InitialLoad | EVP_PatternStale | EVP_ChangeLabel), EVP_PatLVMarkDirty);
  
  if (Flags.p.ReferenceTableUsed)
    {
      ReferenceTablePtr->UpdateRefAddrs(vector_number, -num_vectors);    // update address for references
      ReferenceTablePtr->UnresolveRefs(this, this);
      LVFileDirtyBits	|= LV_MicroInstRefTableDirty; 
    }
  if (num_repeats > 0)
    {
      PatternLabels.UpdateCount(vector_number, -num_repeats);            // update the count by the number of repeats
      PatternCount -= num_repeats;                                    // update total pattern count
    }
  PatternLabels.UpdateCountAndAddr(vector_number, -num_vectors);        // update the counts and addrs by the number
  PatternCount    -= num_vectors;                                        // update total pattern count
  LVFileDirtyBits |= LV_LabelTableDirty;
  if (Flags.p.SourceLV) st = TranslateVector(LV_DeleteVector, 0);

 
  // cleanup the virtual pointers used by this method
  CleanupVectorData();
  return st;
}



//--------------------------------------------------------------------------------
// This methods will substitute the all uses of the from_header to the to_header  in the specified 
// range of vectors. For example, the call ChangeSignalHeader(0, 10, header0, header3) will cause
// all vectors in the range of 0-10 that contain header0 to be changed to header3.
//--------------------------------------------------------------------------------
int PatternLV::
ChangeSignalHeader (int start_vector,
		    int num_vectors,
		    const EV_HeaderId& from_id,
		    const EV_HeaderId& to_id)
{
  if ((work_space_mode == EV_WS_SEQUENTIAL) ||
      Pattern_type.GetDataRatio() >= 2)
    return 0;

  MakeWSPermanent();

  bool opened_ws = FALSE;
  WSVectorDataStorage* ws_ptr	= GetWSPtr(opened_ws);
  if (ws_ptr == NULL) 
    {
      PatternErrorObject* error_ptr = GetErrorPtr();
      if (error_ptr != NULL)
	error_ptr->SetErrorType(EVP_Error_ChangeSignalHeaderNoWS);
      return -1;
    }
  

  EVO_SignalHeader* orig_header = from_id.GetHeader();
  EVO_SignalHeader* new_header = to_id.GetHeader();
  if (orig_header == NULL || new_header == NULL) return -1;

  // modify the vector ids for the specified vectors  
  int headers_dirty = FALSE;
  for (int loc = start_vector; loc < start_vector + num_vectors; loc++)
    {
      // Get the current vector id from the workspace
      EVP_VectorID orig_vector_id = GetVectorID(loc);
      
      // Get the contents of the orignal vector id.
      EV_WFTNameId nameid;
      EV_HeaderId header_id;
      EVP_DomainGWID domain_gwid_id;
      int domain_gwidv = 0;

      orig_vector_id.GetData(nameid, header_id, domain_gwid_id);
      domain_gwidv = domain_gwid_id.GetIdIndex();

      // check to see if the header_id for this vector is the same as
      // the target headerid
      if (header_id == from_id)
	{

	  int new_lvector_idv = -1;
	  int new_vector_idv = -1;
	  
	  // create the vector id for these vectors.
	  const char* waveform_ref = nameid.GetName();
	  
	  
	  EV_WFTNameId wftnameid = EV_WFTNameId(waveform_ref, cpgid);
	  EVP_VectorID vector_id (wftnameid, to_id, domain_gwidv);
	  // Mixed signal patterns are stored in the workspace as localids
	  new_lvector_idv  = GetLVectorId(vector_id);
	  new_vector_idv = (int)vector_id;

	  
	  ws_ptr->SetIdNumber(loc, new_lvector_idv);
	  headers_dirty = TRUE;

	  // update the SegmentLook object
	  EV_SegmentLookup* lookup = GetSegmentLookupI();
	  if (lookup != NULL)
	    {
	      int repeat_count = 1;    
	      micro_instr_id micro_inst_id;
	      int micro_id = ws_ptr->GetMicroInstId(vec_offset);
	      if (micro_id != -1)
		{
		  micro_inst_id.data = micro_id;
		  repeat_count = GetMicroIdRptCount(this, micro_inst_id);
		}
	      
	      lookup->IncrementalEdit(loc, EV_SegIncChange, new_vector_idv, repeat_count);
	      LVFileDirtyBits |= LV_SegmentLookupDirty;
	    }
	}
      

      
      if (headers_dirty)
	ChangeNotify(EVP_StaleWSWFRefs, EVP_PatLVMarkDirty);
    }

  // cleanup the virtual pointers used by this method
  CleanupVectorData();
  return 0;
}
//=======================================================================================================
// Generic Pattern TriggerRef Edit methods, these methods allow the user to add, remove,
// or change the ordering of the trigger refs in a Generic pattern.
//=======================================================================================================
//=======================================================================================================




//-------------------------------------------------------------------------------------------------------
// Delete the TriggerRef at the specified index. If the index is inalid, -1 will
// be returned, otherwise 0 will be returned.
//-------------------------------------------------------------------------------------------------------
int PatternLV::
DeleteTriggerRef (int index)
{
  IntArray& TriggerRefIds = GetTriggerRefIdsSubObj();
  int numTriggerRefIds = TriggerRefIds.LargestDefined()+1;
  if (index < 0 || index >= numTriggerRefIds) return -1;
  int oldTrigRefId = TriggerRefIds[index];
  
  // remove the old  TrigRefid from the list
  TriggerRefIds.Squeeze(index);

  // remove the old trigger ref usage from the vector data 
  TriggerRefId oldTrigRef(oldTrigRefId);
  const char* old_name = oldTrigRef.GetName();
  ResolveTrigRefChanges(old_name, NULL);

  SetFileDirtyBits(LV_SignalHeadersDirty);
  return 0;
}

//-------------------------------------------------------------------------------------------------------
// Change the name of the the specified TriggerRef at the specified index. If the index
// is inalid, -1 will be returned, otherwise 0 will be returned.
//-------------------------------------------------------------------------------------------------------
int PatternLV::
SetTriggerRefName (int index, const char* trigger_ref_name)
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
    return -1;
  }

  IntArray& TriggerRefIds = GetTriggerRefIdsSubObj();
  int numTriggerRefIds = TriggerRefIds.LargestDefined()+1;
  if (index < 0 || index > numTriggerRefIds) return -1;


  int oldTrigRefId = TriggerRefIds[index];
  TriggerRefId oldTrigRef(oldTrigRefId);
  const char* old_name = oldTrigRef.GetName();

  TriggerRefId newTrigRef(trigger_ref_name);
  int newTrigRefIdV = (int)newTrigRef;
  TriggerRefIds[index] = newTrigRefIdV;
  ResolveTrigRefChanges(old_name, trigger_ref_name);
  UpdateTrigRefIdTrigRefSet(TRUE);

  SetFileDirtyBits(LV_SignalHeadersDirty);
  ChangeNotify(EVP_StaleSyncRefNames, EVP_PatLVMarkDirty);
  return 0;
}




/****************************************************************************/
/*                                                                            */ 
/****************************************************************************/
void PatternLV::
ChangeNotify(EVP_PatternLVStatus lv_status, EVP_PatternLVEvent change_type)
{
    //mark loader dirty
    SetLoaderStatus(lv_status);
    
    // do not sent notify durring pattern compile time, wait until the compile
    // is complete, CloseSession will resend the ChangeNotify.
    if (work_space_mode == EV_WS_SEQUENTIAL) return;
    
    // if we are in the process of doing a complete pattern translation, don't send the changes until
    // the translation is complete. The Thread will be notified by the translation when it is complete.
    if (TranslationState == LV_TranslationInProgress && TranslationType == LV_CompleteTranslation) return; 

    EVO_Status status(EVO_Status::ChangedSubObj);
    if (change_type & EVP_PatGwidChanged) {
	EVO_Status addStatus(EVO_Status::ChangedPwid);
	status.SetChangeBit(addStatus);
    }

    //set up data packet
    PatternLVStatusData status_data;
    status_data.SetPatternLVEvent(change_type);
    status_data.SetPatternLVStatus(lv_status);

    
    //set up EVO_Status object
    EVO_TIPattern* tipat = (EVO_TIPattern*)TIPatternPtr.dref();

    // Check for incremental edit on the Diamond prior to pattern load.
    // If we haven't loaded the pattern yet then the setup won't be complete.
    // Force a re-translation when we go to load the pattern.
    if (tipat != NULL) {
       bool setupComplete = tipat->GetSetupCompleteFlag();   
       if (!setupComplete && ((lv_status & EVP_PatternStale) != EVP_Synced)) {
          TranslationState = LV_TranslationNeeded;
       }
       tipat->IncTransactionCount();
    }

    int32& LoaderStatus  = GetLoaderStatusSubObj();
    if (((change_type & EVP_PatLVMarkDirty) == EVP_PatLVMarkDirty))
    {
        
        // propagate the changes to the thread
	tipat->NotifyThread(change_type, (EVP_PatternLVStatus)LoaderStatus, status, status_data);
	tipat->SetPatternLoadRequiredFlag(true);

	//propagate changes to all the other PatternLVs dependent on this
	int num_ancs = NumAncestors();
	BaseStatusObj *ancestor = NULL;
	for (int ii = 0; ii < num_ancs; ii++) 
        {
	    ancestor = GetAncestor(ii);
	    if (ancestor != NULL) 
            {
		if ((lv_status & EVP_ChangeLabel) && (ancestor->GetType() == EV_PATTERN_LV) && Flags.p.ContainsExternalLabel) 
                {
                    // When other patterns are dependent on this pattern, this means that those other
                    // patterns are referencing labels in this pattern in their micro instructions.
                    // Hence, we are marking the status of those patterns as being EVP_StaleUIRefs.

		  if (ancestor != this)
		    {
		      PatternLVStatusData lv_status_data;
		      lv_status_data.SetPatternLVEvent(EVP_PatLVMarkDirty);
		      lv_status_data.SetPatternLVStatus(lv_status);
		      ancestor->SetAncChange(this, status, &lv_status_data);
		    }
		  else
		    {
		      if (ReferenceTablePtr.dref() != NULL)
			ReferenceTablePtr->UnresolveRefs(this, this);		
		    }

                }
            }
        }
    } 
    else if ((change_type == EVP_PatDeallocated) || (change_type == EVP_CPMPatternOverlay) ||
	     (change_type == EVP_AutoGenUpdate) || (change_type == EVP_TriggersDirty))
    {
	/*
        * Force the thread to re-evaluate, reacting to a pattern being bypassed 
        * or cut from a thread. This might causes pattern to be deallocated from
        * memory, PID might change as a result. Hence, pattern exec object has to
        * be notified to re-evaluate its setup conditions.
        */
      tipat->NotifyThread(change_type, (EVP_PatternLVStatus)LoaderStatus,  status, status_data);
        
    }
}

/****************************************************************************/
/****************************************************************************/
void PatternLV::
SetAncChange__vtl (BaseStatusObj *descendent, const EVO_Status &des_status, EVO_StatusData *des_data)
{
    if (des_status.IsChangeBitSet(EVO_Status::ChangedSubObj)) 
    {
	if (des_data->GetType() == EVO_StatusData::LVPatternStatusData) 
        {
	    PatternLV *pat		  = (PatternLV*)descendent;
	    PatternLVStatusData *pat_data = (PatternLVStatusData*)des_data;
	    if ((pat_data->GetPatternLVEvent() & EVP_PatLVMarkDirty) == EVP_PatLVMarkDirty)
            {
		EVP_PatternLVStatus pat_status = pat_data->GetPatternLVStatus();
		if (pat_status & EVP_StaleUIRefs) 
                {
		    SetLoaderStatus(pat_status);
		    if (ReferenceTablePtr.dref() != NULL)
			ReferenceTablePtr->UnresolveRefs(this, pat);

                    //now tell the Thread and other objects of the change
                    ChangeNotify(pat_status, EVP_PatLVMarkDirty);    
                }
            }
        } 
    }

    if (des_status.IsChangeBitSet(EVO_Status::DeletedSubObj))
    {
        if ((descendent->GetType() == EV_NULL_SYMBOL) && (((EVO_NullSymbol *)descendent)->GetOldType() == EV_SIGNAL_HEADER))
        {
	    const EV_HeaderIdArray* lshid_to_gshid = GetLtoGSHIds();
	    int num_headers_used  = lshid_to_gshid->LargestDefined() + 1;
	    EVO_SignalHeader *sh = (EVO_SignalHeader *)descendent;

	    for (int header_index = 0; header_index < num_headers_used; header_index++) {
	        EV_HeaderId shid((*lshid_to_gshid)[header_index]);
		if (!shid.Valid())
		    continue;
		if (shid.GetHeader() == sh) {
		    LSHIdtoGSHId[header_index].Zap();
		    break;
		}
	    }
	    
	    GetParentObj()->Notify(EV_TI_PATTERN, EV_TIPAT_NT_REMAP, 0, 0);
	    DelAncestor(descendent);
	}
	else if (((EVO_NullSymbol *)descendent)->GetType() == EV_PATTERN_LV) {
	    // patternlv that is on this patterns ancestor list is destructing. Remove the pattern
	    // from my ancestor list.
	    DelAncestor(descendent);
	}
    }

    if (des_status.IsChangeBitSet (EVO_Status::ChangedPwid))
    {      
        // tell the thread a gwid was modified.
        EVO_TIPattern* tipat = (EVO_TIPattern*)TIPatternPtr.dref();
	int32& LoaderStatus  = GetLoaderStatusSubObj();
        tipat->NotifyThread(EVP_PatGwidChanged, (EVP_PatternLVStatus)LoaderStatus, des_status, *des_data);
    }

}


/****************************************************************************/
/*                                                                            */ 
/****************************************************************************/
void PatternLV::
InitTPCache__vtl(evc_prog_reset_t)
{
    int32 LoaderStatus  = GetLoaderStatusSubObj();
    LoaderStatus = (EVP_PatternLVStatus) (LoaderStatus | EVP_PatternStale);
}

//-------------------------------------------------------------------------------------------------------
// Returns True if the pin is dirty, False if not
//-------------------------------------------------------------------------------------------------------
boolean PatternLV::
PinDirty(int pgid) const
{
  int word = pgid >> 0x005;  // pin divided by 32
  unsigned int mask = 0x80000000 >> (pgid&0x1f);    // set the dirty mask to and with the int
  IntArray& PinDirtyBits = GetPinDirtyBitsSubObj();
  
  return (boolean)((PinDirtyBits[word] & mask) != 0);
  
}

//-------------------------------------------------------------------------------------------------------
// Sets the value of the PinDirty bit for the specified pin
//-------------------------------------------------------------------------------------------------------
void PatternLV::
SetPinDirtyBit(int pgid, boolean value_on)
{
  int word = pgid >> 0x05;                     // number divided by 132 = word that contains the pin
  unsigned int mask = 0x80000000 >> (pgid&0x1f);   // create pin mask (8000 shifted right number mod 32
  IntArray& PinDirtyBits = GetPinDirtyBitsSubObj();
  if (value_on)    
    PinDirtyBits[word] |= mask;
  else
    PinDirtyBits[word] &= ~mask;

}

//-------------------------------------------------------------------------------------------------------
// Returns True if the period LTSA is dirty for the specified wftnameid, False if not
//-------------------------------------------------------------------------------------------------------
boolean PatternLV::
PeriodLTSADirty(int wftnameid) const
{
  int word = wftnameid >> 0x005;  // wftnameid divided by 32
  unsigned int mask = 0x80000000 >> (wftnameid&0x1f);    // set the dirty mask to and with the int
  IntArray& PeriodLTSADirtyBits = GetPeriodLTSADirtyBitsSubObj();
  return (boolean)((PeriodLTSADirtyBits[word] & mask) != 0);
}

//-------------------------------------------------------------------------------------------------------
// Sets the value of the Period LTSA bit for the specified wftnameid
//-------------------------------------------------------------------------------------------------------
void PatternLV::
SetPeriodLTSADirtyBit(int wftnameid, boolean value)
{
  int word = wftnameid >> 0x05;                     // number divided by 132 = word that contains the wftnameid
  unsigned int mask = 0x80000000 >> (wftnameid&0x1f);   // create wftnameid mask (8000 shifted right number mod 32
  IntArray& PeriodLTSADirtyBits = GetPeriodLTSADirtyBitsSubObj();
  if (value)    
    PeriodLTSADirtyBits[word] |= mask;
  else
    PeriodLTSADirtyBits[word] &= ~mask;


  PeriodLTSADirtyBits[wftnameid] = value;
}


//-------------------------------------------------------------------------------------------------------
// Check to see if the specified gcell is part of this pattern, if it is mark the
// specified pin dirty. This is done by checking the wftids that this pattern uses
// to see if the gcell is used or not.
//-------------------------------------------------------------------------------------------------------
void PatternLV::
CheckAndSetPinDirty(int pin, EVP_GCellID& gcell)

{
  // Copied from original PatternLV.cxx with virtual function implementation
  int32& LoaderStatus  = GetLoaderStatusSubObj();
  if (!(LoaderStatus & EVP_InitialLoad))
  {
    if (lv_pins.ElementOf(pin) == FALSE) return;

    const char* gcell_wftrefname = gcell.GetWFTRef(pin);
    EV_WFTNameId gcell_nameid(gcell_wftrefname, cpgid);
    int gcellid = (int)gcell;

    // check all the wftids used in the pattern to see if this gcell is contained
    // in any of the wftids.
    int num_wftids = lv_wftids.LargestDefined() +1;
    int found = FALSE;
    for (int wftid_index = 0; wftid_index < num_wftids && found == FALSE; wftid_index++)
    {

      EV_WFTData* wft_data = lv_wftids[wftid_index].GetData();
      if (wft_data != NULL)
      {
        // check to see that the same wftref is used by this gcell and wftid.
        if (wft_data->GetWFTNameId() == gcell_nameid)
        {  
          int num_cells = 0;
          int* gcellids = wft_data->GetCellIDList(pin, num_cells);
          int cindex = 0;
          for (cindex = 0; cindex < num_cells && gcellids[cindex] != gcellid; cindex++);
              
          if (cindex < num_cells)
          {
            // found the gcellid, now get mark the pattern dirty for the specified pin
            // The pattern dirty may not need to be set if the background vector only
            // has been modified.
            // If the pattern is a scan pattern, completely reload since the load logic
            // is incorrect for loading a single pin in a scan pattern from file.
            if (IsScanPattern()) {
              ChangeNotify((EVP_PatternLVStatus)(EVP_InitialLoad | EVP_StaleVectors), EVP_PatLVMarkDirty);
            }
            else
	    {
              SetPinDirtyBit(pin, TRUE);
              ChangeNotify((EVP_PatternLVStatus)(EVP_StaleVectors | EVP_ReloadEntirePin), EVP_PatLVMarkDirty);
            }
            found = TRUE;
          } // if (cindex < num_cells)
        } // if (wft_data->GetWFTNameId() == gcell_nameid)
      } // if (wft_data != NULL)
    } // for (int wftid_index = 0; ...)
  } // if ((!(LoaderStatus & EVP_InitialLoad)) && ...)
}
    
//-------------------------------------------------------------------------------------------------------
// Check all patterns to see if the speficied wftnameid is used and mark the period
// corresponding to it dirty if it is used.
//-------------------------------------------------------------------------------------------------------
void PatternLV::
CheckAndSetPeriodDirty(int wftidname)
{
  int32& LoaderStatus  = GetLoaderStatusSubObj();
  if ((!(LoaderStatus & EVP_InitialLoad)) && (PeriodLTSADirty (wftidname) == FALSE))
  {
    EV_WFTNameId wftnameid(wftidname);

    // check all the wftids used in the pattern to see if this wftnameid is contained
    // in any of the wftids.
    int num_wftids = lv_wftids.LargestDefined() +1;
    int found = FALSE;
    for (int wftid_index = 0; wftid_index < num_wftids && found == FALSE; wftid_index++)
    {

      EV_WFTData* wft_data = lv_wftids[wftid_index].GetData();
      if (wft_data != NULL)
      {
        // check to see that the same wftref is used by this gcell and wftid.
        if (wft_data->GetWFTNameId() == wftnameid)
        {  
          SetPeriodLTSADirtyBit(wftidname, TRUE);
          ChangeNotify(EVP_StaleWFRefs, EVP_PatLVMarkDirty);
          found = TRUE;
        }
      } // if (wft_data != NULL)
    } // for (int wftid_index = 0; ...)
  } // if ((!(LoaderStatus & EVP_InitialLoad)) && ...)
}


/*		--------------------------
		********** NOTE **********
		--------------------------
   The implementation of pio and wio parsers had diverged from the main Ascii IO mechanism.
   For this reason the following save routine(s) can not use the main-stream Ascii IO
   mechanism. (e.g. 4gl/class/resource/EVResource.cxx does not reflect the necessary changes.)
   THE FOLLOWING IS A KLUDGE AND SHOULD BE IMPLEMENTED LIKE THE REST OF Ascii IO
*/
 


#define EVO_COMPRESS "EVO_COMPRESS"
#define EVO_UNCOMPRESS "EVO_UNCOMPRESS"
#define EVO_COMPRESS_EXT "EVO_COMPRESS_EXT"

//-------------------------------------------------------------------------------------------------------
// This method is called by TIPattern and evc_Pattern to save the PatternLV to the .epf file.
// The return value is the status, 0 for success, non zero if there is an error. If change_overlay_path 
// is TRUE and the pattern is Overlayed, the epf path will be set back to the original path when the epf 
// data is writen.
//-------------------------------------------------------------------------------------------------------
int PatternLV::
SaveEpfFile(boolean change_overlay_path)
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);
    TR_DEBUG0 (EV_OBJLOAD, BIT_26, FALSE, "ENTER  PatternLV::Save()");
    int status = 0;

    PatternErrorObject *error_ptr = ErrorPtr.dref();
    EVO_TIPattern* TIPat = GetParentObj();

    // no changes need to be saved for this pattern. If overlayed pattern update
    // the file transaction of the this file (this is needed to make sure the 
    // transaction counts stay in sync so Vx250 patterns will not be retranslated
    // after saving.
    if (PatternDirty() == FALSE && OverlayedPatternLV() == FALSE) return 0;
    

    //--------------------------------------------------------------------------------------------
    // Write the flex file to the disk. If pattern was created via pattern tool create
    // the file, otherwise update the contents of the file with the changes.
    //--------------------------------------------------------------------------------------------
        
    if (file_open_mode == EVf_Create)
      {
	// create the initial file structure
	status = InitPatternFlexFile();
	if (status == 0)
	  // write the pattern contents to the flex file and close the file.
	  status = UpdateFlexFileContents();
      }
    else
      status = WriteFlexFile(change_overlay_path); 

    if (status != 0)
      {
	int result = ((PatternErrorObject*)error_ptr)->DisplayErrorMsg(0);  /* Casting for C++3.0   Neela */
      }

    return status;
}

//-------------------------------------------------------------------------------------------------------
// Sets status bits for PatternLoading. 
//-------------------------------------------------------------------------------------------------------

void PatternLV::
SetLoaderStatus (int bits)
{
  int32& LoaderStatus  = GetLoaderStatusSubObj();
  LoaderStatus = LoaderStatus | bits;
}

//-------------------------------------------------------------------------------------------------------
// Reset status bits for PatternLoading. 
//-------------------------------------------------------------------------------------------------------
void PatternLV::
ResetLoaderStatus (int bits)
{

  int32& LoaderStatus  = GetLoaderStatusSubObj();
  //int32* GenericLoaderStatus = NULL;
  if (Pattern_type.GetDataRatio() != EVP_ExecuteSource) {
      PatternLV* genericlv = GetGenericPatternLV();
      /*GenericLoaderStatus = &*/ genericlv->GetLoaderStatusSubObj();
  }

  LoaderStatus = LoaderStatus & ~bits;
  //if (GenericLoaderStatus) (*GenericLoaderStatus) & ~bits;

}




//-------------------------------------------------------------------------------------------------
// Mark/Clear current pattern for reloading
// This will be hooked-up with PatternTool/PatternSequenceTool, so as end-user could
// select a pattern and ask to reload the same or cancel earlier marking for reloading.
//-------------------------------------------------------------------------------------------------
void PatternLV::
SetForcePatternReload (boolean reload_flag, ev_SiteNumber site)
{
    // Set/Clear the force_pattern_reload flags for Vectors, UI, UIRefs and WFRefs based on input passed
    if (reload_flag == TRUE)
	SetForcePatternReloadFlags (EVP_PatternStale);
    else
      // reset the force_pattern_reload flags for all cpgids 
      ResetForcePatternReloadFlags (EVP_PatternStale);

    // Notify Thread only for changes made to 1st site patterns or patterns used for all sites.
    if ((site == 1) || (site == ev_AllSites)) {
	EVO_Status dummy_status (EVO_Status::ChangedSubObj);
	PatternLVStatusData status_data;
	status_data.SetPatternLVEvent(EVP_ChangePatternForReload);
	status_data.SetPatternLVStatus(EVP_PatternStale);

	// propagate the change to the thread
	// Note : Can't call ChangeNotify (...) method on PatternLV, since it
	//        updates the LoaderStatus bits, where as we here it's not suppose
	//        to happen. Because of which we directly call NotifyThread (...).
	EVO_TIPattern* tipat = (EVO_TIPattern*)TIPatternPtr.dref();
	// Need to set the execution context to that of PatternLV, so as at thread level,
	// it would update status of respective Loader.
	ExecutionContextSet new_cxt (Pattern_type.GetDataRatio());
	tipat->NotifyThread (EVP_ChangePatternForReload, EVP_PatternStale, dummy_status, status_data);
    }
}



//---------------------------------------------------------------------------------
// Returns the name of the SignalHeader used at the specified vector for the specified.
// header number (normally there is only one signal header per vector and the header
// number will be 0).
//---------------------------------------------------------------------------------
const char* PatternLV::
GetHeaderName(int vector_offset)

{
  EV_HeaderId header_id = GetHeaderId(vector_offset);
  if ( header_id.Valid())
    return header_id.GetHeader()->GetName();
  else
    return NULL;
}


// header number.(normally there is only one signal header per vector and the header
// number will be 0).
//---------------------------------------------------------------------------------
const char* PatternLV::
GetWaveformRef(int vector_offset)

{
    
    EVP_VectorID vector_id = GetVectorID(vector_offset);
    EV_WFTNameId wftnameid = vector_id.GetWFTNameId();
    return wftnameid.GetName();

}




/****************************************************************************/
/*                                                                          */ 
/****************************************************************************/
int PatternLV::
GetVectorCount (int start_addr, int stop_addr, int &repeat_count, EVL_PatLabelUsage mode)
    
{
    int status			= 0;
    bool opened_ws = FALSE;
    WSVectorDataStorage* ws_ptr	= GetWSPtr(opened_ws, TRUE);  // create removable WS if not already open
    if (ws_ptr == NULL)
      return -1;

    repeat_count = 1;
    int count	 = 0;
    int microid	 = -1;
    micro_instr_id ws_micro_id;

    if (start_addr <= stop_addr)
    {
	// Need to update the start_addr and stop_addr used for the loop for
	// computing the cycles when label is used as Stop.
	int l_start_addr = start_addr + ((mode == EVL_UseAsStop) ? 1 : 0);
	int l_stop_addr  = stop_addr  + ((mode == EVL_UseAsStop) ? 1 : 0);
        for (int addr = l_start_addr; addr < l_stop_addr; addr++)
        {
            microid	= ws_ptr->GetMicroInstId(addr);
	    ws_micro_id.data = microid;
	    repeat_count = GetMicroIdRptCount(this, ws_micro_id);
	    count += repeat_count;
        }
    }
    else
    {
	// Need to update the start_addr and stop_addr used for the loop for
	// computing the cycles when label is used as Start.
	int l_start_addr = start_addr - (((mode == EVL_UseAsStart) && (start_addr > 0)) ? 1 : 0);
	int l_stop_addr  = stop_addr  - (((mode == EVL_UseAsStart) && (stop_addr  > 0)) ? 1 : 0);
        for (int addr = l_start_addr; addr > l_stop_addr; addr--)
        {
            microid	= ws_ptr->GetMicroInstId(addr);
	    ws_micro_id.data = microid;
	    repeat_count = GetMicroIdRptCount(this, ws_micro_id);
            count -= repeat_count;
        }
    }

    microid = ws_ptr->GetMicroInstId(stop_addr);
    ws_micro_id.data = microid;
    repeat_count = GetMicroIdRptCount(this, ws_micro_id);

    if (opened_ws) 
        // This method does not use any of the virtual arrays, only cleanup if the
        // workspace was created by this method.
        CleanupVectorData();
    
    return count;
}

/****************************************************************************/
/*                                                                          */ 
/****************************************************************************/

int PatternLV::
RemoveLabel (const char* label)
{
  int status = 0;
  MakeWSPermanent();

    bool opened_ws = FALSE;
    WSVectorDataStorage* ws_ptr	= GetWSPtr(opened_ws);
    if (ws_ptr == NULL)
    {
        PatternErrorObject* error_ptr = GetErrorPtr();
	if (error_ptr != NULL)
	    error_ptr->SetErrorType(EVP_Error_RemoveLabelNoWS);
	return -1;
    }
    


    int label_id		= PatternLabels.GetLabelId(label);
    if (label_id == -1) 
    {
        PatternErrorObject* error_ptr = GetErrorPtr();
        if (error_ptr != NULL)
        {
            error_ptr->SetErrorData(label);
            error_ptr->SetErrorType(EVP_Error_RemoveLabelInvalid);
        }
        return -1;
    }

    int start_addr = 0, start_count = 0, end_addr = 0, end_count = 0, lstats = 0;
    const char* label_name = NULL;
    status = PatternLabels.GetLabelInfo(label_id, label_name, start_addr, start_count, 
					    end_addr, end_count, lstats);
    if (status != 0) 
    {
        PatternErrorObject* error_ptr = GetErrorPtr();
        if (error_ptr != NULL)
            error_ptr->SetErrorType(EVP_Error_RemoveLabelGet);
        return -1;
    }

    VectorLabelsData *ldp = new VectorLabelsData();
    int st		  = ws_ptr->GetLabelsData(start_addr, *ldp);        // get the existing label data
    tr_assert (st == 0);

    int llabelid = -1;
    llabelid = GetLocalLabelId(label_id);

    ldp->RemoveLabelId(llabelid);                                    // remove the label from the work space
    if (ldp->GetNumLabels() == 0)
    {
        ws_ptr->RemoveLabelsData(start_addr);                // no remaining labels, remove labels from vector

	if (GetGenericPatternFlag())
	  // the pattern needs to be retranslated (split could change, mark everything dirty)
	  ChangeNotify(EVP_PatternWSStale, EVP_PatLVMarkDirty);
	else
	  ChangeNotify((EVP_PatternLVStatus)(EVP_StaleWSUIRefs | EVP_ChangeLabel), EVP_PatLVMarkDirty);
    }
    else
    {
        ws_ptr->SetLabelsData(start_addr, *ldp);
        ChangeNotify(EVP_ChangeLabel, EVP_PatLVMarkDirty);
    }
    delete ldp;

    if (Flags.p.SourceLV) status = TranslateVector(LV_LabelDelete, start_addr);

    // label changed resolve references before loading
    if (ReferenceTablePtr.dref() != NULL)
        ReferenceTablePtr->UnresolveRefs(this, this);		
    

    PatternLabels.RemoveLabel(label_id);                            // remove the label from the label table
    SetFileDirtyBits(LV_LabelTableDirty);
    return status;
}




/****************************************************************************/
/*                                                                          */ 
/****************************************************************************/
int PatternLV::
ValidateMicroInst(const char *micro_inst)
{

     MicroInstParser* parser = GetMicroInstParser();
        
    EVi_RefTable* label_rec = NULL;
    int num_labels = 0;
    int inst_type = 0;
    boolean ok = FALSE;

    // The validate method checks the syntax of the micro instruction and returns the catagory and 
    // label reference information if it is required. Mirco instrunctions that are repeats and NOPS
    // are encoded into the micro instuction id, all other micro instructions are stored in the 
    // micro instruction table.
    ok = parser->Validate(micro_inst, inst_type, num_labels, label_rec);
    if (num_labels > 0)
        FreeRefTable(label_rec, num_labels);
    return ok;
}


/****************************************************************************/
/*                                                                          */ 
/****************************************************************************/
const MicroInstParser* PatternLV::
ParseMicroInst(int vector_offset)

{
    const char* micro	= GetMicroInst(vector_offset);
    if (micro == NULL)
        return NULL;

    MicroInstParser* parser = GetMicroInstParser();
    int status = parser->Parse(micro); 
    return parser;
}


//-------------------------------------------------------------------------------------------------------
// Returns the user comment for a MultiState/MuxMode pattern. The vector_offset passed
// in is the offset in terms of the user_vector, the method returns the VectorCommentData
// for the specified user vector. If there is no comment at the specified location
// NULL will be returned.The comment_newed parameter will be TRUE if the VectorCommentData
  // object was newed by this method.
//-------------------------------------------------------------------------------------------------------
VectorCommentData* PatternLV::
GetUserComment(int vector_offset, int& comment_newed)
{
  if (Flags.p.CacheDecompileData)
    { 
      if (CachedCommentVectorNum == vector_offset)
	return CachedComment;

      // remove the old cached comment
      delete CachedComment;
    }


  bool opened_ws = FALSE;
  WSVectorDataStorage* ws_ptr	= GetWSPtr(opened_ws, TRUE);  // create removable WS if not already open
  if (ws_ptr == NULL)
    return NULL;

  if (opened_ws)
    {
      // This method does not use any of the virtual arrays, only cleanup if the
      // workspace was created by this method.
      CleanupVectorData();
    }

  int status = 0;
  VectorCommentData* comment_ptr = NULL;
  comment_newed = FALSE;

    {
      comment_ptr = new VectorCommentData;
      comment_newed = TRUE;
      status = ws_ptr->GetCommentData(vector_offset, *comment_ptr);
      if (status != 0) 
	{
	  delete comment_ptr;
	  return  NULL;
	}
    }

  if (Flags.p.CacheDecompileData)
    {
      CachedCommentVectorNum = vector_offset;
      CachedComment = comment_ptr;
      comment_newed = FALSE;
    }

  return comment_ptr;
}


//-------------------------------------------------------------------------------------------------------
// Returns all the comments for the specified vector. The comments parameter will be filled with the
// comment text, the comment_types parameter will contain the comment_types for each of the comments.
// The return value is the number of comments that are contained on the specified vector.
//-------------------------------------------------------------------------------------------------------
int PatternLV::
GetComments (int vector_offset, ConstCharPtrArray& comments, VIntArray& comment_types)
{
  int status = 0;
  int num_comments = 0;
  int comment_newed = FALSE;
  VectorCommentData* comment_data = GetUserComment(vector_offset, comment_newed);
  if (comment_data != NULL)
    {
      num_comments = comment_data->GetNumComments();
      comments.PreSize(num_comments);
      comment_types.PreSize(num_comments);
      for (int index = 0; index < num_comments; index++)
	{
          const char* comment = comment_data->GetCommentText(index);
	  EV_VectorCommentType comment_type = comment_data->GetCommentType(index);
	  comments[index] = EV_Buffer::Submit(comment);
	  comment_types[index] = comment_type;
	}
      
    }

  if (!Flags.p.CacheDecompileData)
  {
	  delete comment_data;
  }

  return num_comments;
}



/****************************************************************************/
/*                                                                          */ 
/****************************************************************************/
int PatternLV::
GetNumComments(int vector_offset)
{
    
    int num_comments = -1;
    int comment_newed = FALSE;
    VectorCommentData* comment_data = GetUserComment(vector_offset, comment_newed);
    if (comment_data != NULL)
      {
	num_comments = comment_data->GetNumComments();
      }
   if ((comment_newed && comment_data != NULL) || !(Flags.p.CacheDecompileData )) delete comment_data;

    return num_comments;
}
/****************************************************************************/
/*                                                                          */ 
/****************************************************************************/
const char* PatternLV::
GetComment (int vector_offset, EV_VectorCommentType *comment_type, int occurance)
{ 

    int comment_newed = FALSE;
    const char* comment_text_ptr = NULL;
    
    VectorCommentData* comment_data = GetUserComment(vector_offset, comment_newed);
    if (comment_data != NULL)
      {
	int num_comments = comment_data->GetNumComments();
	if (occurance >= num_comments) 
	  {
	    if (comment_newed || !(Flags.p.CacheDecompileData)) delete comment_data;
	    return NULL;
	  }
	
	*comment_type	     = comment_data->GetCommentType(occurance);
	const char* comment_text = comment_data->GetCommentText(occurance);
	comment_text_ptr = EV_Buffer::Submit(comment_text);
	if (comment_newed || !(Flags.p.CacheDecompileData)) delete comment_data;
      }
    
    return comment_text_ptr;
}

/****************************************************************************/
/*                                                                          */ 
/****************************************************************************/
int PatternLV::
RemoveComment (int vector_offset, int occurance,  EV_VectorCommentType comment_type)

{

    MakeWSPermanent();

    VectorCommentData comment_data;
    bool opened_ws = FALSE;
    WSVectorDataStorage* ws_ptr	= GetWSPtr(opened_ws);
    if (ws_ptr == NULL)
    {
        PatternErrorObject* error_ptr = GetErrorPtr();
	if (error_ptr != NULL)
	    error_ptr->SetErrorType(EVP_Error_RemoveCommentNoWS);
	return -1;
    }
    
    int status = ws_ptr->GetCommentData(vector_offset, comment_data);
    if (status == 0) 
    {
        int num_comments = comment_data.GetTypNumComment(comment_type);
        if (occurance < num_comments)
            comment_data.RemoveComment(occurance, comment_type);
        else
        {
            PatternErrorObject* error_ptr = GetErrorPtr();
            if (error_ptr != NULL)
                error_ptr->SetErrorType(EVP_Error_RemoveComment);
            return -1;
        }
	
	status = ws_ptr->SetCommentData(vector_offset, comment_data);
    }
    else
    {
        PatternErrorObject* error_ptr = GetErrorPtr();
        if (error_ptr != NULL)
            error_ptr->SetErrorType(EVP_Error_RemoveComment);
        return -1;
    }

    return 0;
}

/****************************************************************************/
/*                                                                          */ 
/****************************************************************************/
int PatternLV::
RemoveComment (int vector_offset)

{

    MakeWSPermanent();

    bool opened_ws = FALSE;
    WSVectorDataStorage* ws_ptr	= GetWSPtr(opened_ws);
    if (ws_ptr == NULL)
    {
        PatternErrorObject* error_ptr = GetErrorPtr();
	if (error_ptr != NULL)
	    error_ptr->SetErrorType(EVP_Error_RemoveCommentNoWS);
	return -1;
    }
    
    ws_ptr->RemoveCommentData(vector_offset);
    return 0;
}


//=======================================================================================================
// Pattern Tool support methods
//=======================================================================================================
//=======================================================================================================

// Label Methods

//-------------------------------------------------------------------------------------------------------
// Returns the label for the specified vectorOffset in the label string.. If there 
// is no label an empty string will be returned. The return value will be true if the 
// operation succeeded and false if there was an error.
//-------------------------------------------------------------------------------------------------------
bool PatternLV::
GetLabel(int vectorOffset, std::string& label) const
{
    bool status = true;
    const char* label_name = ((PatternLV*)this)->GetLabel(vectorOffset, 0);
    if (label_name == NULL)
	label.clear();
    else
	label = label_name;
    return status;
}
    
    
//-------------------------------------------------------------------------------------------------------
// Modifies the label for the specified vector. If the labelName is an empty string
// the label on that vector will be removed. Returns true if the operation succeeded
// and false if there was an error.
//-------------------------------------------------------------------------------------------------------
bool PatternLV::
SetLabel(int vectorOffset, const std::string& labelName)
{
    int istatus = -1;

    // check to see if this label exits in the pattern already, if it does
    // move the label to the vectorOffset specified.

    if (labelName.empty() == false) {
	int phase = 0;
	int old_vec_offset = GetLabelLoc (labelName.c_str(), phase);
	if (old_vec_offset >= 0) 
	    RemoveLabel(labelName.c_str());
    }

    // remove the existing label on the vector we are adding the label to if there is one
    std::string existing_label;
    bool bstatus = GetLabel(vectorOffset,existing_label);
    if (bstatus == false) return false;

    if (existing_label.empty() == false)
	istatus = RemoveLabel(existing_label.c_str());
    else
	istatus = 0;

    if (labelName.empty() == false) {
	istatus = AddLabel(vectorOffset, labelName.c_str());
	if (istatus != 0) {
	    // the add failed put back the original label
	    int status2 = SetLabel(vectorOffset, existing_label);
	}
    }
    
    return (istatus == 0);
}

//-------------------------------------------------------------------------------------------------------
// Checks the specified labelName to verify that it is not a duplicate label. Returns
// true if the label name is valid, and false if the label already exists in the pattern.
//-------------------------------------------------------------------------------------------------------
bool PatternLV::
ValidateLabel(const std::string labelName)
{
    bool status = false;
    int phase;
    if (labelName.empty()) return false;

    int label_loc = GetLabelLoc (labelName.c_str(), phase);
    return (label_loc == -1);
}
    
// SignalHeader Methods

//-------------------------------------------------------------------------------------------------------
// Returns the SignalHeader ID (EV_HeaderId) for the specified vectorOffset. 
//-------------------------------------------------------------------------------------------------------
EV_HeaderId  PatternLV::
GetSignalHeaderId(int vectorOffset) const
{
    return ((PatternLV*)this)->GetHeaderId(vectorOffset);
}

//-------------------------------------------------------------------------------------------------------
// Modifies the SignalHeader for the vector at the sepcified vectorOffset. Returns 
// true if the operation succeeded and  false if there was an error.
//-------------------------------------------------------------------------------------------------------
bool PatternLV::
SetSignalHeaderId(int vectorOffset, const EV_HeaderId& newHeaderId)
{
    bool status = false;
    EV_HeaderId origid = GetHeaderId(vectorOffset);
    if (newHeaderId == origid) return true;

    EVO_SignalHeader* origsh = origid.GetHeader();
    if (origsh == NULL) return status;
    EVO_SignalHeader* newsh = newHeaderId.GetHeader();
    if (newsh == NULL) return status;
    EV_Pgid origpgid = origsh->GetSignalPins();
    EV_Pgid newpgid = newsh->GetSignalPins();

    EV_Pgid overlaypgid = EV_CURTP->ev_GetCachedPgid();
    overlaypgid += origpgid;
    overlaypgid *= newpgid;
    int overlaypgidv = (int)overlaypgid;

    status = (ChangeSignalHeader (vectorOffset, 1, origid, newHeaderId) == 0);
    if (status == true) {
	// get the new vector string based on this newheaderId
	std::string new_vector;
	status = GetVectorAliases(vectorOffset, new_vector);
	if (status == true) {
	    
	    // cell ChangeVectorData with overlay_background vector true
	    int stat =  ChangeVectorData(vectorOffset, new_vector.c_str(), 0, TRUE, overlaypgidv);
	    status = (stat == 0);
	}
    }
    return status;
}



// VectorData methods

//-------------------------------------------------------------------------------------------------------
// Returns the string of vector alias characters for the vector at the speicified
// vectorOffset. The string will be in the order of the SignalHeader for that vector
// and will include spaces for sparators. The return value will be true if the 
// operation succeeded and false if there was an error.
//-------------------------------------------------------------------------------------------------------
bool PatternLV::
GetVectorAliases(int vectorOffset, std::string& vectorString) const
{
    const char* waveform_ref = NULL;
    EV_HeaderId headerid = ((PatternLV*)this)->GetHeaderId(vectorOffset);
    if (headerid.Valid() == FALSE) return false;

    EVO_SignalHeader*sh = headerid.GetHeader();
    if (sh == NULL) return false;
    int vector_str_size = sh->GetMaxVectorSize();

    int hide_scan_fills = FALSE;
    bool include_separators = true;
    vectorString.resize(vector_str_size+2);
    char* vector_str = (char*)&vectorString[0];
    int stat = ((PatternLV*)this)->GetVectorData(vectorOffset, vector_str, vector_str_size, &waveform_ref, headerid, NULL, hide_scan_fills, include_separators);
    return (stat == 0);
}

//-------------------------------------------------------------------------------------------------------
// Translates the contents of the a vector from one SignalHeader to another without
// saving the cellids into the workspace. The return result will be true upon success
// and false if there was an error with the conversion. If the new header has more 
// pins than the current header, the pins will be filled with the DefaultVector contents.
//-------------------------------------------------------------------------------------------------------
bool PatternLV::
SubsetPinTranslateVector(const std::string& currVectorStr, 
			 const EV_HeaderId& currHeaderId, 
			 const std::string& currWFTRefName, 
			 const EV_HeaderId& newHeaderId, 
			 std::string& newVectorStr)
{
    
    int status = 0;
    if (currHeaderId.GetHeader() == NULL) return false;
    
    // cannot change a vector to a scan vector
    EVO_SignalHeader *new_sh = newHeaderId.GetHeader();
    if (new_sh == NULL) return false;
    if (new_sh->ContainsScanPins()) return false;
    
    InitializeVMArrays();
    int16* VectorData = vector_data.GetArray();
    int vec_size = vector_data.GetSize();
    memset(VectorData, 0xFF, vec_size*sizeof(int16));

    // Process the default vector
    const char* default_vec  = DefaultVectorString.dref();
    if (default_vec && default_vec[0]  != '\0')
	status = CreateCellIds(default_vec, currWFTRefName.c_str(), default_header_id);
    if (status != 0) return false;

    // create cellids for the currVectorStr
    status = CreateCellIds(currVectorStr.c_str(), currWFTRefName.c_str(), currHeaderId);
    if (status != 0) return false;

    int vector_str_size = new_sh->GetMaxVectorSize();
    newVectorStr.resize(vector_str_size+2);
    std::string colors;
    colors.resize(vector_str_size+2);
    int hide_scan_fills = FALSE;
    bool include_separators = true;
    int16* vec_data   = vector_data.GetArray();
    char* new_vec = (char*)newVectorStr.c_str();
    char* new_colors = (char*)colors.c_str();
    status = GetVectorDataString(new_vec, vector_str_size, vec_data, new_sh, new_colors, hide_scan_fills, include_separators);
    if (status != 0) return false;

    return true;
}


//-------------------------------------------------------------------------------------------------------
// Returns the string of vector alias characters for the vector at the speicified
// vectorOffset. The string will be in the order of the SignalHeader for that vector
// and will include spaces for sparators. This method does not call CleanupVectorData
// at the end and thus is very dangerous. It is used by the PatternToolAPI unit test
// to verify the BackgroundVector and DefaultVectors are being compiled and changed
// correectly. . The return value will be true if the  operation succeeded and false
// if there was an error.  
//
// NOTE: Do not use this anywhere but the unit test.
//-------------------------------------------------------------------------------------------------------
bool PatternLV::
GetVectorAliasesDoNotCleanupVectorData(int vectorOffset, std::string& vectorString) const
{
    const char* waveform_ref = NULL;
    EV_HeaderId headerid = ((PatternLV*)this)->GetHeaderId(vectorOffset);
    if (headerid.Valid() == FALSE) return false;

    EVO_SignalHeader*sh = headerid.GetHeader();
    if (sh == NULL) return false;
    int vector_str_size = sh->GetMaxVectorSize();

    int hide_scan_fills = FALSE;
    bool include_separators = true;
    vectorString.resize(vector_str_size+2);
    char* vector_str = (char*)&vectorString[0];
    int stat = ((PatternLV*)this)->GetVectorData(vectorOffset, vector_str, vector_str_size, &waveform_ref, headerid, NULL, hide_scan_fills, include_separators, false);
    return (stat == 0);
}


//-------------------------------------------------------------------------------------------------------
// Modifies the vector at the specified vectorOffset using the vectorString. The 
// vectorString is required to have its pins in the order of the SignalHeader for
// that vector.  Returns true if the operation succeeded and false if there was an error.
//-------------------------------------------------------------------------------------------------------
bool PatternLV::
SetVectorAliases(int vectorOffset, const std::string& vectorString)
{
    if (vectorString.empty() == true)  return false;
    int stat =  ChangeVectorData(vectorOffset, vectorString.c_str(), 0);
    return (stat==0);
}

//-------------------------------------------------------------------------------------------------------
// Validate all the alias in the specified vector. The vector alias need to be 
// in the format defined by the headerId specified. The return string will contain
// spaces for any alias that is valid, the invalid aliases will remain in the string.
// Returns true if the vector aliases are valid and false if there are invalid aliases
// in the string.
//-------------------------------------------------------------------------------------------------------
bool PatternLV::
ValidateVectorAliases(const EV_HeaderId& headerId, std::string& vectorString)
{
    if (headerId.Valid() == FALSE) return false;
    if (vectorString.empty()) return false;
    
    EVO_SignalHeader* sh = headerId.GetHeader();
    if (sh == NULL) return false;
    
    int num_signals = 0;
    char* vector_string = (char*) vectorString.c_str();
    
    // initialize the signal header object for parsing the vector string, also check
    // the vector string for basic errors (too many signals, not enough signals,etc.)
    sh->SetErrorPtr(GetErrorPtr());
    int stat = sh->InitializeParsing(vector_string, num_signals);

    if (stat != SH_NO_PARSE_ERROR) {
	// cleanup up the parse, then return with the error.
	sh->ParsingComplete(-1);
	return false;
    }


  int max_scan_chain_size = sh->GetMaxScanChainLength();
  static char cell_name_buf[SH_MAX_CELL_NAME_SIZE];

  // if this signal header contains scan pins create a temporary
  // array that will be used to store the parsed scan elements cellids.
  int    warning = FALSE;
  EVP_PinAliasMapSupportData* AliasMapSubObj = GetPinAliasMapSupportData();
  if (AliasMapSubObj == NULL)  return false;

  PerPinAliasMap& AliasMap = AliasMapSubObj->GetPerPinAliasMap();

  for (int count = 0; count < num_signals; count++)  {
      int pin_pgid		  = 0;
      int hex_index		  = 0;
      int rec_index		  = 0;
      ev_signal_header_type signal_type;
      int more_scan_elements = TRUE;
      set<int> passingIndices;
      bool bus_direction_fail_flag = false;
      UNAM_DIR bus_direction = UNAM_DIR_UNDEF;
      
      // This loop is used to read all the elements of a scan chain. The loop will only
      // be executed once for non scan signals
      while (more_scan_elements)  {
	  
	  int status = sh->GetCellName((char*)&cell_name_buf, sizeof(cell_name_buf), hex_index,
			       rec_index, pin_pgid, signal_type, more_scan_elements, TRUE);
	  
	  if (status == SH_NO_PARSE_ERROR) {
 
	      switch (signal_type)  {
	      case EV_SIGNAL_HEADER_BUS_REC: {
		  SignalHeaderBusRec *rec	= (SignalHeaderBusRec*) sh->GetSignalHeaderRec(rec_index);
                  int pin_data_ratio    = rec->GetDataRatio();
		  int radix		= rec->GetDisplayRadix();
		  EV_Pgid pins		= rec->GetPgid();
		  if (radix < 2)  {
		      
		      // This bus is being display AsAlias
		      
		      int num_pins  = 0;
		      int* pin_list = pins.GetPinList(num_pins);
		      int buf_index	  = 0;
		      for (int cnt = 0; cnt < num_pins; cnt++)    {
			  int bpin_pgid = pin_list[cnt];
			  char alias  = cell_name_buf[buf_index++];
                          UNAM_DIR alias_direction = AliasMap.GetPatDir(bpin_pgid, alias, false);
			  int aliasid = AliasMap.GetAliasId(bpin_pgid, alias);
			  if (aliasid >= 0) {
			      int str_index = sh-> GetCellStringIndex() + cnt * pin_data_ratio;
			      // this alias is valid return a space for it.
                              passingIndices.insert(str_index);

                              // mask is output for purposes of this validation
                              if (alias_direction == UNAM_DIR_MASK) 
                                  alias_direction = UNAM_DIR_OUTPUT;
                              // initialize bus direciton if it has not been initialized already
                              if (bus_direction == UNAM_DIR_UNDEF)
                                  bus_direction = alias_direction;
                              // else make sure that this direction matches
                              else if (bus_direction != alias_direction)
                              {
                                  bus_direction_fail_flag = true; 
                                  stat = -1;
                              }
			  }
			  else {
			      stat = -1;
			  }
		      }
		  }
		  else {
		      char alias  = cell_name_buf[0];
		      int num_pins  = 0;
		      int* pin_list = pins.GetPinList(num_pins);
		      int aliasid = 0;
		      int lstat = 0;
		      for (int cnt = 0; cnt < num_pins && aliasid >= 0; cnt++)    {
			  // check all the pins in the bus to see if this aliasid is valid
			  int bpin_pgid = pin_list[cnt];
			  aliasid = AliasMap.GetAliasId(bpin_pgid, alias);
			  if (aliasid < 0)
			      lstat = -1;
		      }
		      if (lstat == 0) {
			  // check the content of the HEX or Binary values
			  int cellname_len = strlen(cell_name_buf);
			  int str_index = sh-> GetCellStringIndex();
                          passingIndices.insert(str_index);
			  for (int cell_index = 1; cell_index < cellname_len; cell_index++) {
			      int digit = 0;
			      if (cell_name_buf[cell_index] >= 'a' && cell_name_buf[cell_index] <= 'f')
				  digit = cell_name_buf[cell_index] - 'a' + 10;
			      else if (cell_name_buf[cell_index] >='A' && cell_name_buf[cell_index] <='F')
				  digit = cell_name_buf[cell_index] -'A' + 10;
			      else
				  digit	  = cell_name_buf[cell_index] - '0';
			      if (digit >= radix)
				  lstat = -1;
			      else
                                  passingIndices.insert(str_index+cell_index);
			  }
		      }
		      if (lstat != 0)
			  stat = -1;
		  }
	      }
	      break;
	      case EV_SIGNAL_HEADER_SCAN_REC: {
		  // more_scan_elements will be false when the end of the scan chain is found
		  // the cell_name is not valid for the last element. Check to see if a
		  // scan element needs to be compile.
		  if (more_scan_elements == TRUE) {
		      char alias  = cell_name_buf[0]; 
		      int aliasid = AliasMap.GetAliasId(pin_pgid, alias);
		      if (aliasid >= 0) {
			  int str_index = sh-> GetCellStringIndex();
			  // this alias is valid returna space for it.
                          passingIndices.insert(str_index);
		      }
		      else {
			  stat = -1;
		      }
		  }
	      }
		  break;

	      default:
		  {
		      char alias  = cell_name_buf[0];
		      int aliasid = AliasMap.GetAliasId(pin_pgid, alias);
		      if (aliasid >= 0) {
			  int str_index = sh-> GetCellStringIndex();
			  // this alias is valid returna space for it.
                          passingIndices.insert(str_index);
		      }
		      else {
			  stat = -1;
		      }
		  }
	      }
	    }
	  else
	      stat = -1;
      }
      if (!bus_direction_fail_flag)
      {
          for (auto passingIndicesIter = passingIndices.begin(); passingIndicesIter != passingIndices.end(); 
                passingIndicesIter++)
              vector_string[*passingIndicesIter] = ' ';
      }
  }


  stat |= sh->ParsingComplete(stat);
  return (stat == 0);
}

// WFTref methods

//-------------------------------------------------------------------------------------------------------
// Returns the WaveformRef for the specified vectorOffset in the wftrefName parameter.
// The return value will be true if the operation succeeded and false if there was an error.
//-------------------------------------------------------------------------------------------------------
bool PatternLV::
GetWFRef(int vectorOffset, std::string& wftrefName) const
{
    const char* waveform_ref = ((PatternLV*)this)->GetWaveformRef(vectorOffset);
    if (waveform_ref == NULL)
	wftrefName.clear();
    else
	wftrefName = waveform_ref;
    
    return true;
}

//-------------------------------------------------------------------------------------------------------
// Modifies the WaveformRef for the specified vector. The return value will be true 
// if the operation succeeded and false if there was an error.
//-------------------------------------------------------------------------------------------------------
bool PatternLV::
SetWFTRef(int vectorOffset, const std::string& wftrefName)
{

    EV_HeaderId shid = GetHeaderId(vectorOffset);
    EVO_SignalHeader* sh = shid.GetHeader();
    if(sh == NULL) return false;
	    
    int vec_data_size = sh->GetMaxVectorSize();
    std::string vector_string;
    vector_string.resize(vec_data_size+2);
    char* vec_data_buf = (char*)&vector_string[0];
    vec_data_buf[0] = '\0';
    const char *orig_wftref, *header;
    int stat = GetVectorData(vectorOffset, (char*)vec_data_buf, vec_data_size, &orig_wftref, &header, FALSE, false);
    if (stat == 0) {
	const char* waveform_ref = wftrefName.c_str();
	stat = ChangeWaveformRef(vectorOffset, vec_data_buf, waveform_ref);
    }
    return (stat == 0);
}

// PinReference methods

//-------------------------------------------------------------------------------------------------------
// Returns a string of all the pinRefs for the specified vector. The string is in the order
// of the PinReferences defined in the pattern. The string will contain space if the PinReference
// is not used on the vector, H, N, S, B, E, or A, dedending on the reference type and instruction 
// usage.  If the pattern does not contain PinReferences the pinRefs string will be empty.
// Returns true if the operation succeeded and false if there was an error.
//-------------------------------------------------------------------------------------------------------
bool  PatternLV::
GetPinReferences(int vectorOffset, std::string& pinRefs) const
{
    pinRefs.clear();
    int num_pin_refs = GetNumPinReferences();
    for (int pinref_index = 0; pinref_index < num_pin_refs; pinref_index++) {
	const char* pinref_instr = ((PatternLV*)this)->GetPinReferenceInst(vectorOffset,pinref_index);
	if (pinref_instr == NULL) {
	    pinRefs += ' ';
	}
	else {
	    pinRefs += pinref_instr[0];
	}
    }
    
    return true;
}

//-------------------------------------------------------------------------------------------------------
// Modifies the pinRefs for the specified vector. The pinRefs string must either an empty string
// which removes all PinReferences from the vector or a string containing space, H, N, S, B, or E.
// Returns true if the operation succeeded and false if there was an error.
//-------------------------------------------------------------------------------------------------------
bool  PatternLV::
SetPinReferences(int vectorOffset, const std::string& pinRefs)
{
    bool status = true;

    int num_pin_refs = GetNumPinReferences();
    // parse the old micro-instruction (TRUE) minus the trigger refs/syncrefs
    /*int stat =*/ InitReferenceParseInternal(vectorOffset);

    for (int pinref_index = 0; pinref_index < num_pin_refs; pinref_index++)  {

	if (pinRefs.empty()) {
	    /*stat =*/ SetPinReferenceInst(vectorOffset, pinref_index, NULL);
	}
	else {

	    switch (pinRefs[pinref_index]) {
	    case 'A': /*stat =*/ SetPinReferenceInst(vectorOffset, pinref_index, "ALIGN" );
		break;
	    case 'S': /*stat =*/ SetPinReferenceInst(vectorOffset, pinref_index, "START" );
		break;
	    case 'N': /*stat =*/ SetPinReferenceInst(vectorOffset, pinref_index, "NEXT" );
		break;
	    case 'H': /*stat =*/ SetPinReferenceInst(vectorOffset, pinref_index, "HOLD" );
		break;
	    case 'B': /*stat =*/ SetPinReferenceInst(vectorOffset, pinref_index, "BEGIN" );
		break;
	    case 'E': /*stat =*/ SetPinReferenceInst(vectorOffset, pinref_index, "END" );
		break;
	    case ' ': /*stat =*/ SetPinReferenceInst(vectorOffset, pinref_index, NULL);
	    }
	}
    }
    
    ReferenceParseComplete (vectorOffset); 
    return status;
}

// SyncRefs methods

//-------------------------------------------------------------------------------------------------------
// Returns the string in the syncRefs parameter which contains either space, R or T for each 
// of the syncrefs used in the pattern. The list is in the order of syncrefs defined in the pattern object. 
// If the pattern contains no syncrefs the syncRefs string will be empty. Returns true if the operation 
// succeeded and false if there was an error.
//-------------------------------------------------------------------------------------------------------
bool PatternLV::
GetSyncRefs(int vectorOffset, std::string& syncRefs) const
{
    syncRefs.clear();
    int num_sync_refs= GetNumTriggerRefs();
    for(int syncref_index=0; syncref_index < num_sync_refs; syncref_index++) {
	int syncrefid = GetTriggerRefId(syncref_index);
	const char* syncref_inst = ((PatternLV*)this)->GetTriggerInst (vectorOffset, syncrefid);
	if( syncref_inst != NULL ){
	    syncRefs += syncref_inst[0];
	}
	else {
	    syncRefs += ' ';
	}
    }
    return true;
}

//-------------------------------------------------------------------------------------------------------
// Modifies the Syncref usage for the specified vector. the syncRefs string must either be
// an empty string which causes all the syncRefs usages to be removed from the vector, or
// a string containing space, R or T.   Returns true if the operation succeeded and false 
// if there was an error.
//-------------------------------------------------------------------------------------------------------
bool PatternLV::
SetSyncRefs(int vectorOffset, const std::string& syncRefsIn)
{
    int stat = -1;
    int num_sync_refs= GetNumTriggerRefs();
    // parse the old micro-instruction
    stat = InitReferenceParseInternal(vectorOffset);
    if (stat != 0) return false;

    // SPR152750. Handle the case where user terminated the syncRefs string with delete key rather than space key.
    std::string syncRefs(syncRefsIn); // Make an editable copy
    int syncrefs_size(syncRefs.size());
    int num_missing_spaces(num_sync_refs-syncrefs_size);
    if(num_missing_spaces > 0)
        syncRefs.append((size_t)num_missing_spaces, ' ');

    for(int syncref_index=0; (stat == 0) && (syncref_index < num_sync_refs); syncref_index++) {
	int syncrefid = GetTriggerRefId(syncref_index);
	if (syncrefs_size == 0) {
	    stat = SetTriggerInst(vectorOffset, syncrefid, NULL);
	    RemoveSyncRefUsage(syncrefid, vectorOffset);
	}
	else {
	    if (syncRefs[syncref_index] == 'R') { // "RESYNC"
		stat = SetTriggerInst(vectorOffset, syncrefid, "INIT" );
		AddSyncRefUsage(syncrefid, vectorOffset);
	    }
	    else if (syncRefs[syncref_index] == 'T') {
		stat = SetTriggerInst(vectorOffset, syncrefid, "TRIG" );
		AddSyncRefUsage(syncrefid, vectorOffset);
	    }
	    else if (syncRefs[syncref_index] == ' ') {
		stat = SetTriggerInst(vectorOffset, syncrefid, NULL);
		RemoveSyncRefUsage(syncrefid, vectorOffset); 
	    }
	    else
		stat = -1;
	}
    }
    ReferenceParseComplete (vectorOffset);
	    
    return (stat == 0);
}

// Comments methods

//-------------------------------------------------------------------------------------------------------
// Returns the comment of the specified type for the vector at vectorOffset. If there is no
// comment of that type the comment parameter will contain an empty string.  Returns true 
// if the operation succeeded and false if there was an error.
//-------------------------------------------------------------------------------------------------------
bool  PatternLV::
GetComment(int vectorOffset, EV_VectorCommentType commentType, std::string& comment) const
{
    bool status = true;
    ConstCharPtrArray comments;
    VIntArray comment_types;
    comment.clear();
    int numComments = ((PatternLV*)this)->GetComments (vectorOffset, comments, comment_types);

    int* comment_type_arr = comment_types.GetArray();
    const char** comments_str = comments.GetArray();

    int num_target_comments = 0;
    for (int comment_index = 0; comment_index <  numComments; comment_index++) {
	if (comment_type_arr[comment_index] == commentType) {
	    if (num_target_comments > 0)
		comment += "\n";
	    const char* vec_comment = comments_str[comment_index];
	    comment += vec_comment;
	    num_target_comments++;
	}
    }

    return status;
}

//-------------------------------------------------------------------------------------------------------
// Modifies the comment for the speicifed commentType for the vector at vectorOffset. If the 
// string is an empty string, the comment of the specified commentType will be removed. Returns 
// true if the operation succeeded and false if there was an error.
//-------------------------------------------------------------------------------------------------------
bool  PatternLV::
SetComment(int vectorOffset, EV_VectorCommentType commentType, const std::string& comment)
{
    int stat = 0;
    std::string before_comment;
    std::string vec_comment;
    std::string after_comment;

    // get all the old comments for this vector;
    bool status = GetComment(vectorOffset, EV_COMMENT_BEFORE_VECTOR, before_comment);
    if (status == false) return false;
    status = GetComment(vectorOffset, EV_COMMENT_AT_VECTOR, vec_comment);
    if (status == false) return false;
    status = GetComment(vectorOffset, EV_COMMENT_AFTER_VECTOR, after_comment);
    if (status == false) return false;

    // replace specified comment type with new comment
    switch (commentType) {
    case EV_COMMENT_BEFORE_VECTOR:
	before_comment = comment;
	break;
    case EV_COMMENT_AT_VECTOR:
	vec_comment = comment;
	break;
    case EV_COMMENT_AFTER_VECTOR:
	after_comment = comment;
	break;
    }
    
    // remove all the comments for this vector
    stat = RemoveComment(vectorOffset);
    if (stat != 0) return false;
    
    // add the comments back to the vector
    if (before_comment.empty() == false) {
	stat = SetComment (vectorOffset, before_comment.c_str(), EV_COMMENT_BEFORE_VECTOR, -1);
	if (stat != 0) return false;
    }

    if (vec_comment.empty() == false) {
	stat = SetComment (vectorOffset, vec_comment.c_str(), EV_COMMENT_AT_VECTOR, -1);
	if (stat != 0) return false;
    }

    if (after_comment.empty() == false) {
	stat = SetComment (vectorOffset, after_comment.c_str(), EV_COMMENT_AFTER_VECTOR, -1);
	if (stat != 0) return false;
    }


    return (stat == 0);
}



// MicroInstructions

//-------------------------------------------------------------------------------------------------------
// Returns the MicroInstruction for the specified vectorOffset in the microInstrs parameter.
// The return value will be true if the operation succeeded and false if there was an error.
//-------------------------------------------------------------------------------------------------------
bool PatternLV::
GetMicroInstruction(int vectorOffset, std::string& microInstrs) const
{
    microInstrs.clear();
    const char* micro_inst = ((PatternLV*)this)->GetMicroInst (vectorOffset, TRUE);
    if (micro_inst != NULL)
	microInstrs = micro_inst;
    return true;
}

//-------------------------------------------------------------------------------------------------------
// Modifies the MicroInstruction for the specified vector. If the microInstrs is an empty string
// the label on that vector will be removed. Returns true if the operation succeeded
// and false if there was an error.
//-------------------------------------------------------------------------------------------------------
bool PatternLV::
SetMicroInstruction(int vectorOffset, const std::string& microInstrs)
{
    int stat = -1;
    if (microInstrs.empty() == false)
	stat = SetMicroInst(vectorOffset, microInstrs.c_str());
    else
	stat = SetMicroInst(vectorOffset, NULL);
    
    return (stat == 0);
}

//-------------------------------------------------------------------------------------------------------
// Checks the specified microInstrs to verify that it is a valid micro-instruction. Returns
// true if the microInstrs is valid, and false if it is not valid.
//-------------------------------------------------------------------------------------------------------
bool PatternLV::
ValidateMicroInstruction(const std::string& microInstrs) const
{
    if (microInstrs.empty()) return true;
    int stat = ((PatternLV*)this)->ValidateMicroInst(microInstrs.c_str());
    return (stat == TRUE);
}

//-------------------------------------------------------------------------------------------------------
// Returns the string of vector alias characters for the default vector in defVectorString.
// The string will be in the order of the default SignalHeader and will include spaces for separators.
// The return value will be true if the operation succeeded and false if there was an error.
//-------------------------------------------------------------------------------------------------------
bool PatternLV::
GetDefaultVectorAliases(std::string& defVectorString) const
{
    defVectorString.clear();
    const char* def_vector_str = GetDefaultVectorString();
    if (def_vector_str != NULL) {
        defVectorString = def_vector_str;
        return true;
    }
    return false;
}

//-------------------------------------------------------------------------------------------------------
// Modifies the default vector using the defVectorString.
// The defVectorString is required to have its pins in the order of the default SignalHeader.
// Returns true if the operation succeeded and false if there was an error.
//-------------------------------------------------------------------------------------------------------
bool PatternLV::
SetDefaultVectorAliases(const std::string& defVectorString)
{
    const char* def_wftref = GetDefaultWaveformRef();
    EVO_SignalHeader* def_signal_header = GetDefaultHeaderId().GetHeader();
    const char* def_header_name = (def_signal_header != NULL) ? def_signal_header->GetName() : NULL;
    if ((def_wftref != NULL) && (def_header_name != NULL)) {
        SetDefaultVector(defVectorString.c_str(), def_wftref, def_header_name);
    }

    bool bstatus = true;
    std::string vec_string;
    EVO_SignalHeader* def_sh = default_header_id.GetHeader();
    if (def_sh == NULL) return false;
    EV_Pgid defaultPins = def_sh->GetSignalPins();

    int numVecs = GetPatternSize();
    for (int vec_offset = 0; vec_offset < numVecs && bstatus == true; vec_offset++) {
	EV_HeaderId vec_shid = GetHeaderId(vec_offset);
	EVO_SignalHeader* vec_sh = vec_shid.GetHeader();
	if (vec_sh == NULL) 
	    bstatus = false;
	if (bstatus == true) {
	    EV_Pgid vecPins = vec_sh->GetSignalPins();
	    if (vecPins < defaultPins) {
		bstatus = GetVectorAliases(vec_offset, vec_string);
		if (bstatus == true)
		    // recompile the vector using the new default vector.cellids
		    bstatus = SetVectorAliases(vec_offset, vec_string);
	    }
	}
    }

    return bstatus;
}

//-------------------------------------------------------------------------------------------------------
// Returns the string of vector alias characters for the default scan background vector.
// The string will be in the order of the default SignalHeader.
// The return value will be true if the operation succeeded and false if there was an error.
//-------------------------------------------------------------------------------------------------------
bool PatternLV::
GetDefaultBackgroundVectorAliases(std::string& bgVectorString) const
{
    bgVectorString.clear();
    const char* def_bg_vector_str = GetBackgroundVectorString(NULL);
    if (def_bg_vector_str != NULL) {
        bgVectorString = def_bg_vector_str;
        return true;
    }
    return false;
}

//-------------------------------------------------------------------------------------------------------
// Modifies the default scan background vector using bgVectorString.
// The bgVectorString is required to have its pins in the order of the default SignalHeader.
// Returns true if the operation succeeded and false if there was an error.
//-------------------------------------------------------------------------------------------------------
bool PatternLV::
SetDefaultBackgroundVectorAliases(const std::string& bgVectorString)
{
    int status = SetBackgroundString(bgVectorString.c_str(), NULL, TRUE);
    return (status == 0);
}

//-------------------------------------------------------------------------------------------------------
// Returns the index'th scan backgrouond vector identifier (name).
// The return value will be true if the operation succeeded and false if there was an error.
//-------------------------------------------------------------------------------------------------------
bool PatternLV::
GetBackgroundVectorId(int bvIndex, std::string& bgVectorId) const
{
    bgVectorId.clear();
    const char* bg_vector_id = GetBackgroundId(bvIndex);
    if (bg_vector_id != NULL) {
        bgVectorId = bg_vector_id;
        return true;
    }
    return false;
}

//-------------------------------------------------------------------------------------------------------
// Modifies the index'th scan background vector identifier (name).
// Returns true if the operation succeeded and false if there was an error.
//-------------------------------------------------------------------------------------------------------
bool PatternLV::
SetBackgroundVectorId(int bvIndex, const std::string& bgVectorId)
{
    EVP_ScanSupportData* scan_support = GetScanSupportData();
    if (scan_support != NULL) {
        scan_support->SetBackgroundId(bvIndex, bgVectorId.c_str());
        return true;
    }
    return false;
}

//-------------------------------------------------------------------------------------------------------
// Returns the string of vector alias characters for the index'th scan background vector.
// The string will be in the order of the default SignalHeader.
// The return value will be true if the operation succeeded and false if there was an error.
//-------------------------------------------------------------------------------------------------------
bool PatternLV::
GetBackgroundVectorAliases(int bvIndex, std::string& bgVectorString) const
{
    bgVectorString.clear();
    const char* bg_vector_id = GetBackgroundId(bvIndex);
    if (bg_vector_id != NULL) {
        const char* def_bg_vector_str = GetBackgroundVectorString(bg_vector_id);
        if (def_bg_vector_str != NULL) {
            bgVectorString = def_bg_vector_str;
            return true;
        }
    }
    return false;
}

//-------------------------------------------------------------------------------------------------------
// Modifies the index'th scan background vector using bgVectorString.
// The bgVectorString is required to have its pins in the order of the default SignalHeader.
// Returns true if the operation succeeded and false if there was an error.
//-------------------------------------------------------------------------------------------------------
bool PatternLV::
SetBackgroundVectorAliases(int bvIndex, const std::string& bgVectorString)
{
    const char* bg_vector_id = GetBackgroundId(bvIndex);
    int status = -1;
    if (bg_vector_id != NULL) {
        status = SetBackgroundString(bgVectorString.c_str(), bg_vector_id, TRUE);
    }
    return (status == 0);
}



//--------------------------------------------------------------------------------
// Used by the PatternToolApi unit test to verify the contents of the compiled
// background vector and default vectors. Decompiles the data in vector_data using
// the default signal header to create either the background vector or the 
// default vector depending on whether the vector that created the vector_data cellids
// was a scan or parallel vector.
//--------------------------------------------------------------------------------
bool PatternLV::
GetDecompiledVectorAliases(std::string& vec_aliases)

{
    
    EVO_SignalHeader* def_signal_header = GetDefaultHeaderId().GetHeader();
    if (def_signal_header == NULL) return false;
    int vector_str_size = def_signal_header->GetMaxVectorSize();
    vec_aliases.resize(vector_str_size+2);
    std::string colors;
    colors.resize(vector_str_size+2);
    int hide_scan_fills = FALSE;
    bool include_separators = true;
    int16* vec_data   = vector_data.GetArray();
    char* new_vec = (char*)vec_aliases.c_str();
    char* new_colors = (char*)colors.c_str();
    int status = GetVectorDataString(new_vec, vector_str_size, vec_data, def_signal_header, new_colors, hide_scan_fills, include_separators);
    if (status != 0) return false;
    return true;
}


UTLPatVecFields toolFieldToObjField(int toolField)
{
    UTLPatVecFields objField;
    switch (toolField) {
    case UTLSearchPatLABEL:  objField = UTLPatLABEL;    break;
    case UTLSearchPatVECTOR: objField = UTLPatVECTOR;	break;
    case UTLSearchPatWFREF:  objField = UTLPatWFREF;	break;
    case UTLSearchPatMICRO:  objField = UTLPatMICRO;	break;
    case UTLSearchPatDSP:    objField = UTLPatDSP;	break;
    case UTLSearchPatSYNC:   objField = UTLPatSYNC;	break;
    case UTLSearchPatCOMMENT:objField = UTLPatCOMMENT;	break;
    }
    return objField;
}


//-------------------------------------------------------------------------------------------------------
// Search for a string in the pattern, or search for the string and replace it with another
// string. The method can search/replace a string in one field of mulitple fields, the startField
// specifies the first field to search/replace, and the endField specifies the last field. The search/replace
// will search/replace all fields between startField and endField (inclusive). If regExpression is true,
// the searchString can contain regular expressions. Returns the status of the operation (true -> string
// was found/ replace happened without error). Also returns the matchVec, matchField, matchIndex and
// matchLength.
//-------------------------------------------------------------------------------------------------------
bool PatternLV::
SearchReplaceHorz(std::string searchString,
		  std::string replaceString,
		  UTLPatReplaceMode replaceMode,
		  int startField,
		  int searchField,
		  int startVec,
		  int endVec, 
		  int startIndex,
		  int endIndex,
		  bool caseSensitive,
		  bool regExpression,
		  int& matchVec,
		  int& matchField,
		  int& matchIndex,
		  int& matchLength,
		  int& numOccurrences)
    
{

    numOccurrences = 0;
	    
    // do not support replace with reg expression
    if (regExpression && replaceMode != UTLPatReplaceNone)
	return false;

    std::string lcFindString(searchString);
    int findStringLen = lcFindString.size();
    if (caseSensitive == false)
	std::transform(lcFindString.begin(), lcFindString.end(), lcFindString.begin(), ::tolower);

    // Compile the regular expression.  If it fails, simply return as if
    // the expression was not found (errors should be pre-checked before
    // invoking this routine).
    regex_t re;
    if (regExpression && regcomp(&re, searchString.c_str(), (!caseSensitive ? REG_ICASE : 0) | REG_EXTENDED) != 0) {
	if (regExpression) 
	    regfree(&re);
       return false;
    }

    numOccurrences = 0;
    if (replaceMode == UTLPatReplaceNone)
	InitPatternDecompile(0, false);
    
    int numVectors = GetPatternSize();
    if (endVec > numVectors)
	endVec = numVectors;

    if (startVec < 0)
	startVec = 0;

    if (replaceMode == UTLPatReplaceAll) {
	startVec = 0;
	endVec = numVectors;
	startIndex = 0;
    }
    

    UTLPatVecFields startSearchField = UTLPatLABEL;
    UTLPatVecFields endSearchField = UTLPatMICRO;
    if (searchField != UTLSearchPatAllFields) {
	startSearchField = toolFieldToObjField(searchField);
	endSearchField = startSearchField;
	startField =  startSearchField;
    }
    else
	startField =  toolFieldToObjField(startField);
    

    int vecsToSearch = endVec - startVec;
    int progressMod =  5000;
    //    printf("Searcing for %s, startVec = %d, endVec = %d \n", searchString.c_str(), startVec, endVec);

    int progress_dots = 0;
    int percentDone = 0;
    bool updateProgress = true;

    bool found = false;
    bool abort = false;
    for (int vecIndex=startVec; vecIndex< endVec && abort == false && (found == false || replaceMode == UTLPatReplaceAll); vecIndex++) {
	
	if (updateProgress && ((vecIndex -startVec) % progressMod) == 0) {
		if (progress_dots < 20) {
		    progress_dots++;
		}
		else {
		    int percentd = (((vecIndex -startVec)*100) / vecsToSearch);
		    percentDone = (percentd/5)*5;
		    SetDisplayStatus(percentDone);
		    progress_dots = 0;
		}
	    }
	
	int firstField = startSearchField;
	bool status = true;
	if (vecIndex == startVec)
	    firstField = startField;
	for (int field= firstField; field < endSearchField+1 && status == true && abort == false && (found == false || replaceMode == UTLPatReplaceAll); field++) {
	    if (field != startField || vecIndex != startVec)
		startIndex = 0;
	    std::string lineString;
	    const char* line = NULL;
	    switch (field) {
	    case UTLPatLABEL:
		GetLabel(vecIndex, lineString);
		break;
	    case UTLPatVECTOR:
		GetVectorAliases(vecIndex, lineString);
		break;
	    case UTLPatDSP:
		GetPinReferences(vecIndex, lineString);
		break;
	    case UTLPatCOMMENT:
		GetComment(vecIndex, EV_COMMENT_AT_VECTOR, lineString);
		break;
	    case UTLPatCOMMENT_BEFORE:
		GetComment(vecIndex, EV_COMMENT_BEFORE_VECTOR, lineString);
		break;
	    case UTLPatCOMMENT_AFTER:
		GetComment(vecIndex, EV_COMMENT_AFTER_VECTOR,  lineString);
		break;
	    case UTLPatSYNC:
		GetSyncRefs(vecIndex, lineString);
		break;
	    case UTLPatWFREF:
		GetWFRef(vecIndex, lineString);
		break;
	    case UTLPatMICRO:
		GetMicroInstruction(vecIndex, lineString);
		break;
	    }

	    std::string searchString(lineString);
	    if (searchString.empty() == false && caseSensitive == false)
		std::transform(searchString.begin(), searchString.end(), searchString.begin(), ::tolower);

	    bool modified_string = false;
	    do {

		if (regExpression == false) {
		    std::string::size_type matchLoc = searchString.find(lcFindString, startIndex);
		    if (matchLoc!=std::string::npos) {
			matchIndex = matchLoc;
			matchLength = lcFindString.size();
			found = true;
		    }
		    else
			found = false;
		}
		else {
		    regmatch_t pmatch[1];
		    if (regexec(&re, &searchString[startIndex], 1, pmatch, 0) == 0) {
			found = true;
			matchIndex = pmatch[0].rm_so + startIndex;
			matchLength = pmatch[0].rm_eo - pmatch[0].rm_so;
		    }
		    else
			found = false;
		}
		
		if (found ) {
		    matchVec = vecIndex;
		    matchField = (UTLPatVecFields)field;
		    if (replaceMode != UTLPatReplaceNone) {
			// found the string, now replace it with the replaceString
			lineString.replace(matchIndex, matchLength, replaceString);
			startIndex = matchIndex + matchLength;
			numOccurrences++;
			modified_string = true;
		    }
		}
	    } while (found && replaceMode == UTLPatReplaceAll);

	    if (replaceMode == UTLPatReplaceAll)
		found = false;

			
	    if (replaceMode != UTLPatReplaceNone && modified_string) {
		status = false;
		switch (matchField) {
		case UTLPatLABEL:
		    status = SetLabel(vecIndex, lineString);
		    break;
		case UTLPatVECTOR:
		    status = SetVectorAliases(vecIndex, lineString);
		    break;
		case UTLPatDSP:
		    status = SetPinReferences(vecIndex, lineString);
		    break;
		case UTLPatCOMMENT:
		    status = SetComment(vecIndex, EV_COMMENT_AT_VECTOR, lineString);
		    break;
		case UTLPatCOMMENT_BEFORE:
		    status = SetComment(vecIndex, EV_COMMENT_BEFORE_VECTOR, lineString);
		    break;
		case UTLPatCOMMENT_AFTER:
		    status = SetComment(vecIndex, EV_COMMENT_AFTER_VECTOR,  lineString);
		    break;
		case UTLPatSYNC:
		    status = SetSyncRefs(vecIndex, lineString);
		    break;
		case UTLPatWFREF:
		    status = SetWFTRef(vecIndex, lineString);
		    break;
		case UTLPatMICRO:
		    status = SetMicroInstruction(vecIndex, lineString);
		    break;
		}
	    }
	    abort = tr_sp->abort_pattern_operation;
	    if (vecIndex==numVectors-1 && field == UTLPatLAST || abort) // don't go beyond endField
		break;
	    
	}
    }
    
    // done with search for label name
    if (replaceMode == UTLPatReplaceNone)
	EndPatternDecompile();

    tr_sp->abort_pattern_operation = false;

    if (found) {
	switch (matchField) {
	case UTLPatLABEL:
	    matchField = UTLSearchPatLABEL;
	    break;
	case UTLPatVECTOR:
	    matchField = UTLSearchPatVECTOR;
	    break;
	case UTLPatDSP:
	    matchField = UTLSearchPatDSP;
	    break;
	case UTLPatCOMMENT:
	    matchField = UTLSearchPatCOMMENT;
	    break;
	case UTLPatCOMMENT_BEFORE:
	    matchField = UTLSearchPatCOMMENT_BEFORE;
	    break;
	case UTLPatCOMMENT_AFTER:
	    matchField = UTLSearchPatCOMMENT_AFTER;
	    break;
	case UTLPatSYNC:
	    matchField = UTLSearchPatSYNC;
	    break;
	case UTLPatWFREF:
	    matchField = UTLSearchPatWFREF;
	    break;
	case UTLPatMICRO:
	    matchField = UTLSearchPatMICRO;
	    break;
	}
    }

    if (regExpression) 
	regfree(&re);

    bool rstatus = false; 
    if (replaceMode == UTLPatReplaceNone)
	rstatus = found;
    else
	rstatus =  (numOccurrences > 0);

    if (abort)
	rstatus = false;

    return rstatus;

}

//-------------------------------------------------------------------------------------------------------
// dispStatusProgress - percents of the find/replace progress 
// Sends the dispStatusProgress to patternTool which will indicate the progress of the find/replace action
// on the status window (one dot per every 10 percent)
//-------------------------------------------------------------------------------------------------------

void PatternLV::
SetDisplayStatus(int dispStatusProgress)
{
    EV_Comm_Container* commholder = EV_CURTP->GetCommContainer();
    if (commholder)
    {
        commholder->set_load_time();
        bool status = GetBlockNotify();
        SetBlockNotify(FALSE);
        commholder->broadcast(EV_INTERTOOL, EV_PAT_FIND_STATUS, dispStatusProgress, -1);
        SetBlockNotify(status);
    }
}



//-------------------------------------------------------------------------------------------------------
// Search or Search and Replace  a string vertically in the vector data. If regExpression is true,
// the searchString can contain regular expressions. Returns the status of the operation (true -> string
// was found/ replace happened without error). Also returns the matchVec, matchField, matchIndex and
// matchLength.
//-------------------------------------------------------------------------------------------------------
bool PatternLV::
SearchReplaceVert(std::string searchString,
		  std::string replaceString,
		  UTLPatReplaceMode replaceMode,
		  int startVector,
		  int endVector, 
		  int startIndex,
		  int endIndex,
		  bool caseSensitive,
		  bool regExpression,
		  int& matchVec,
		  int& matchIndex,
		  int& matchLength,
		  int& numOccurrences)
{

    const int VERT_SEARCH_BUF_LENGTH = 1024;
    const int MAX_VERT_SEARCH_MATCH = 1024;
    
    // do not support replace with reg expression, the vector data needs to have
    // aliases for all vectors.
    if (regExpression && replaceMode != UTLPatReplaceNone)
	return false;

    std::string lcFindString(searchString);
    int findStringLen = lcFindString.size();
    if (caseSensitive == false)
	std::transform(lcFindString.begin(), lcFindString.end(), lcFindString.begin(), ::tolower);


    regex_t re;
    if (regExpression) {
	// Compile the regular expression, adding a leading ^, so that the match
	// must begin at the beginning of the string.  Since we won't have the
	// whole buffer worth of data to search, searching is controlled vector
	// by vector.  If it fails, simply return as if the expression was not
	// found (errors should be pre-checked before invoking this routine).
	lcFindString.insert(0, "^",1);
	
	if (regcomp(&re, lcFindString.c_str(), (!caseSensitive ? REG_ICASE : 0) | REG_EXTENDED) != 0) {
	    if (regExpression) 
		regfree(&re);
	    return FALSE;
	}
    }

    if (replaceMode == UTLPatReplaceAll) {
	startVector = 0;
	startIndex = 0;
    }	


    numOccurrences = 0;
    if (replaceMode == UTLPatReplaceNone)
	InitPatternDecompile(0, false);
    
    EVO_SignalHeader* def_signal_header = GetDefaultHeaderId().GetHeader();
    int maxPatWidth = 0;
    int num_pins = def_signal_header->InitHeaderSearch(maxPatWidth, true);

    if (startVector < 0)
	startVector = 0;

    if (startIndex >= maxPatWidth) {
	startIndex = 0;
	startVector++;
    }


    // Allocate a buffer to hold vertically organized vector alias data.
    // Use the maximum width of any header in the pattern group, leave
    // extra vector worth of space for string terminators.
    int bufWidth = maxPatWidth;
    int numVectors = GetPatternSize();

    if (endVector > numVectors)
	endVector = numVectors;
    int bufLength = endVector - startVector +1; // extra vector for null separator after last vector
    if (regExpression) {
	if (endVector - startVector > VERT_SEARCH_BUF_LENGTH + MAX_VERT_SEARCH_MATCH)
	    bufLength =  VERT_SEARCH_BUF_LENGTH + MAX_VERT_SEARCH_MATCH+1;
    }
    else {
	if (endVector - startVector > VERT_SEARCH_BUF_LENGTH + findStringLen)
	    bufLength =  VERT_SEARCH_BUF_LENGTH + findStringLen+1;
    }

    char *searchBuf = new char[bufWidth * bufLength];

    // Loop, re-filling buffer, re-using MAX_VERT_SEARCH_MATCH bytes from the
    // last fill (if available), and searching
    int bufTopVector = startVector;
    int startFetchVector = startVector;
    int startCol = startIndex;
    bool found = false;
    int vecIndex = 0;
    bool status = true;
    bool abort = false;

    int vecsToSearch = endVector - startVector;
    int progressMod =  5000;
    int percentDone = 0;
    int progress_dots = 0;


    while(status == true) {
	int bufEndVector = endVector;
	if (endVector >bufTopVector + bufLength-1)
	    bufEndVector = bufTopVector + bufLength-1;
	
	int vecIndex =startFetchVector;
	std::string vectorString;
	for ( vecIndex=startFetchVector; vecIndex<bufEndVector && abort == false; vecIndex++) {
	    GetVectorAliases(vecIndex, vectorString);
	    if (vectorString.empty() == false && caseSensitive == false)
		std::transform(vectorString.begin(), vectorString.end(), vectorString.begin(), ::tolower);

	    int i=0;
	    for ( i=0; vectorString[i] != '\0' ; i++)
		searchBuf[i*bufLength+vecIndex-bufTopVector] = vectorString[i];
	    for (; i<bufWidth; i++)
		searchBuf[i*bufLength + vecIndex-bufTopVector] = '\0';
	}

	// Add string terminators to stop regular expression search at the
	// end of the buffer
	for (int i=0; i<bufWidth; i++)
	    searchBuf[i*bufLength + vecIndex-bufTopVector] = '\0';
	
	// Search buffer for string
	int bufEndSearchVector = bufEndVector - findStringLen +1; 

	//bool replaceAllComplete = false;
	for (vecIndex=0; vecIndex<bufEndSearchVector-bufTopVector && status == true  && abort == false && (found == false || replaceMode == UTLPatReplaceAll); vecIndex++) {

	    if (((vecIndex + bufTopVector -startVector) % progressMod) == 0) {
		if (progress_dots < 20) {
		    progress_dots++;
		}
		else {
		    int percentd = (((vecIndex + bufTopVector -startVector)*100) / vecsToSearch);
		    percentDone = (percentd/5)*5;
		    SetDisplayStatus(percentDone);
		    progress_dots = 0;
		}
		//		printf ("%s\n", progressString.c_str());
	    }

	    for (int col=startCol; col<bufWidth && status == true && abort == false && (found == false || replaceMode == UTLPatReplaceAll); col++) {
		if (replaceMode == UTLPatReplaceAll)
		    vecIndex = 0;
		do {
		    found = false;
		    if (regExpression) {
			regmatch_t pmatch[1];
			if (regexec(&re, &searchBuf[col*bufLength+vecIndex], 1, pmatch, 0)==0){
			    matchLength = pmatch[0].rm_eo - pmatch[0].rm_so;
			    found = true;
			}
		    }
		    else {
			if (strncmp(&searchBuf[col*bufLength+vecIndex], lcFindString.c_str(), findStringLen) == 0) {
			    matchLength = findStringLen;
			    found = true;
			}
		    }
		    if (found) {
			matchVec = vecIndex + bufTopVector;
			matchIndex = col;
			
			if (replaceMode != UTLPatReplaceNone) {
			    
			    // replace the vector data 
			    std::string modVec;
			    for (int vecOffset = 0; vecOffset < matchLength && status == true; vecOffset++) {
				GetVectorAliases(matchVec+vecOffset, modVec);
				modVec[matchIndex] = replaceString[vecOffset];
				status = SetVectorAliases(matchVec+vecOffset, modVec);
			    }
			    
			    numOccurrences++;
			    if (replaceMode == UTLPatReplaceAll) 
				vecIndex += matchLength;
			}
		    }
		    else if (replaceMode == UTLPatReplaceAll)
			vecIndex++;

		} while (vecIndex + bufTopVector <= bufEndSearchVector && replaceMode == UTLPatReplaceAll);

		if (replaceMode == UTLPatReplaceAll) 
		    found = false;

	    abort = tr_sp->abort_pattern_operation;
	    }
	    if (replaceMode == UTLPatReplaceAll) {
		//replaceAllComplete = true;
		break;
	    }

	    startCol = 0;
	}

	if (bufEndSearchVector == endVector - findStringLen+1 || found || abort)
	    break;
	
	// Re-use buffer entries for vectors which are still needed
	for (vecIndex=bufEndSearchVector; vecIndex<bufEndVector; vecIndex++)
	    for (int col=0; col<bufWidth; col++)
		searchBuf[col*bufLength + vecIndex-bufEndSearchVector] =
		    searchBuf[col*bufLength + vecIndex-bufTopVector];
	bufTopVector = bufEndSearchVector;
	startFetchVector = bufEndVector;
    }
    delete [] searchBuf;


    // done with search for label name
    if (replaceMode == UTLPatReplaceNone)
	EndPatternDecompile();

    if (replaceMode == UTLPatReplaceNone)
	status = found;

    if (regExpression) 
	regfree(&re);

    if (abort)
	status = false;

    tr_sp->abort_pattern_operation = false;

    return status;

}



// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:






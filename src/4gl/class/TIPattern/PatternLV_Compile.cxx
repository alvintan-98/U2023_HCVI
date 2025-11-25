/****************************************************************************
   Copyright (C) Trillium A Division of LTX 1990. All rights reserved.
 
   Module:
      PatternLV_Compile.cxx

   Created:
      3/15/93

   Purpose:
      Contains Compile/Decompile routines for the base load variation.

   History:
      8/16/93     GLT   Created
      2/12/01     YUX   DPRO 3GL+ project
      3/22/01     YUX   Added BIT_30 debug for DPRO 3GL+ data

***************************************************************************/

#include <algorithm>

#if !defined(STAND_ALONE)
#endif // !defined(STAND_ALONE)

#include <TIPattern.hxx>
#include <PatternGroup.hxx>
#include <alloca.h>
#include <tr_error_handler.h>
#include <ctype.h>
#include <TriggerRefId.hxx>
#include <string>

#if !defined(STAND_ALONE)
#include <WFTData.hxx>
#include <PatSetup.hxx>
#include <GenericMicroInstr.h>
#endif //!defined(STAND_ALONE)


const unsigned8 PIN_DATA_VALUE0	= 254;
const unsigned8 PIN_DATA_VALUE1	= 255;
 

static unsigned64 EV_CachedRMicro = 0;

/****************************************************************************/
/*                                                                          */
/****************************************************************************/
unsigned32* PatternLV::
CondensedAsciiToInt(char* data, int num_bits, int radix, int bits_per_char,
                    int &num_elements, int& num_bits_valid_per_word)
  
{
    int num_chars_per_word   = 32 / bits_per_char;
    num_bits_valid_per_word  = num_chars_per_word * bits_per_char;

    num_elements       = (num_bits -1) / num_bits_valid_per_word  +1;
    unsigned32 *values = new unsigned32[num_elements];

    int lsd	       = strlen(data) -1;
    for (int count = 0; count < num_elements; count++)
    {
        if (lsd - num_chars_per_word >= 0)
            lsd -= num_chars_per_word;        // get the least signifigant digit of the next element
        else
            lsd	      = -1;
        int index     = lsd + 1;            // index to start the conversion at
        values[count] = 0;            // initialize the value
        for (int char_count = 0; char_count < num_chars_per_word && data[index] != 0; char_count++)
        {
            int digit = 0;
            if (data[index] >= 'a' && data[index] <= 'f')
                digit = data[index] - 'a' + 10;
            else if (data[index] >='A' && data[index] <='F')
                digit = data[index] -'A' + 10;
            else
                digit	  = data[index] - '0';
            values[count] = values[count]* radix + digit;
            index++;
        }
        data[lsd+1] = 0;            // null terminate the next string
    }
    return values;
}

/****************************************************************************/
/*                                                                          */
/****************************************************************************/
void PatternLV::
IntToCondensedAscii(unsigned32 *data, int num_bits, int num_elements, int radix, int bits_per_char, char* char_data)
  
{
    int out_index	  = 0;
    int total_chars       = (num_bits -1) / bits_per_char +1;
    int num_chars_per_word   = 32 / bits_per_char;
    for (int count = num_elements-1; count >= 0; count--)
    {
        char temp[32];
        int tmp_index = 0;
        for (tmp_index = 0; data[count] >=0; tmp_index++)
        {
            int digit = data[count] % radix;
            if (digit < 10)
                temp[tmp_index]	= 48 + digit;
            else
                temp[tmp_index]	= 55 + digit;
            data[count]		= data[count] / radix;
            if (data[count] == 0) break;
        }

        // fill the string with leading 0's

        int index	    = tmp_index;
        int chars_remaining = total_chars - count*num_chars_per_word;
        if (num_chars_per_word < chars_remaining)
            chars_remaining = num_chars_per_word;

        while (index +1 < chars_remaining)
        {
            index++;
            temp[index]	= '0';
        }

        // copy the data into the output array (reverse the order also)
        for (int rindex = index; rindex >= 0; rindex--)
        {
            char_data[out_index] = temp[rindex];
            out_index++;
        }
    }
    char_data[out_index] = 0;        // null terminate the string
}


// ===========================================================================================
// ===========================================================================================
//  The following functions are used during pattern vector compile
// ===========================================================================================
// ===========================================================================================



//---------------------------------------------------------------------------------
// Sets the alias id in the vec_data array for the specified pin. The input name
// can contain a one or two characters. One character is the normal case (the alias
// character). The two character case will occur for bus data. The second character
// represents whether the data value for the alias character is a 0 or a 1 (Note
// when data is expressed in hex notation, the first character must represent the
// 0 data value).  I.e. if the waveform cell pairs A/B and the pattern data is  A21
// for an 8 pin bus, the data represented would be AABAAAAB. When the ParseVector
// parses A21 it is split up and sent to CompileCell as 8 calls with the name
// parameter set to  A0, A0, A1, A0, A0, A0, A0, A1. The data_index parameter specifies
// where the cellid will be written to in the vector_data array.
//---------------------------------------------------------------------------------

#if !defined (STAND_ALONE)

int PatternLV::
CompileCell(EVP_PatRefReqTable* refreqs,
	    int wftid,
	    int lwftrefid,
	    PerPinAliasMap& alias_map,
	    const char* name,
	    int pin,
	    int pin_data_ratio,
	    int data_index,
	    EVP_PatternGroup *pg,
	    int16* vec_data,
	    bool background_vec,
	    EVP_GCellType &gcell_type,
	    int bus_data,
	    bool create_cellids_only,
	    int old_wftid,
	    bool first_cell)
#else
int PatternLV::
CompileCell(EVP_PatRefReqTable* refreqs,
	    int lwftrefid,
	    PerPinAliasMap& alias_map,
	    const char* name,
	    int pin,
	    int pin_data_ratio,
	    int data_index,
	    EVP_PatternGroup *pg,
	    int16* vec_data,
	    bool background_vec,
	    EVP_GCellType &gcell_type,
	    int bus_data)
#endif // !defined (STAND_ALONE)


{

  // get the aliasid that represents this character, the new format for the pattern
  // file, stores the alias character, instead of the aliasid (this is faster than
  // doing a lookup for each alias every vector).
  int alias_id = 0;
  int check_id = 0;
  int scan_alias_id = -1;
  if (gcell_type. GetTypeContent() == EVP_ScanId) {
      scan_alias_id = alias_map.GetScanAliasId(pin, name[0]);
      if (scan_alias_id == -1) return -1;

  }


  bool background_scan_pin = (pin_types[pin] == EV_WS_SCAN_PIN && background_vec == true);



#if !defined(STAND_ALONE)
  alias_id = alias_map.GetAliasId(pin, name[0]);
  check_id = alias_id;
#else
  bool create_cellids_only = false;
  if (bus_data == FALSE)
    {
      // Do not check the alias, store the alias in the cell table
      // if the file format is .epf
      alias_id = name[0];
      check_id = alias_id;
    }
  else
    {
      // Check the alias to see if it is valid, if FlexCpg store,
      // aliasid, if .epf store alias char.
      check_id = alias_map.GetAliasId(pin, name[0]);
      alias_id = name[0];
    }
#endif // !defined(STAND_ALONE)

  int aliasGrpId = 0;
  // update AliasGrpId for first element of scan chain, or for non scan pins or scan pins not in a background vector.
  if (create_cellids_only == false && Flags.p.EnableGWIDs == TRUE && ((scan_alias_id >= 0 && data_index == 0) || (scan_alias_id == -1 && background_scan_pin == false))) {
      aliasGrpId = alias_map.GetAliasGroupId(pin, name[0]);
      PatternLV::sm_AliasGroupIdContainer.SetPatData(pin_data_ratio, (pin_data_ratio > 1) ? data_index : 0, pin, aliasGrpId);
  }

  if (create_cellids_only == false &&  Flags.p.EnablePSELIds == TRUE ) {
      UTL::PatSelField pselValue = UTL::InvalidPatSel;
      bool isScan = false;
      if ( Flags.p.VectorContainsScanPins && pin_types[pin] == EV_WS_SCAN_PIN )
          isScan = true;
      pselValue = alias_map.GetPatSel(pin, name[0], isScan);
      PatternLV::sm_PSelIdContainer.SetPatData(pin_data_ratio, (pin_data_ratio > 1) ? data_index : 0, pin, pselValue);
  }

  if (create_cellids_only == false &&  Flags.p.EnableDirIds == TRUE ) {
      UNAM_DIR dirValue = UNAM_DIR_UNDEF;
      bool isScan = ( Flags.p.VectorContainsScanPins && pin_types[pin] == EV_WS_SCAN_PIN ) ? true : false;
      dirValue = alias_map.GetPatDir(pin, name[0], isScan);
      PatternLV::sm_DirIdContainer.SetPatData(pin_data_ratio, (pin_data_ratio > 1) ? data_index : 0, pin, dirValue);
  }

  // check for an error in the alias, and give the user an error if the alias
  // is not valid and not in STAND_ALONE mode)
#if !defined(STAND_ALONE)
  if (check_id == EVW_InvalidAlias)
    {
      // invalid alias - WFCell not found
      PatternErrorObject* error_ptr = GetErrorPtr();
      if (error_ptr != NULL) {
	error_ptr->SetPinInfo(EVP_PinNameData, EV_Pgid (pin).GetName());
	error_ptr->SetErrorType(EVP_Error_ParseNoWFCell);
	error_ptr->SetErrorLocation((int)name[0]);
      }
      return -1;
    }

  if (aliasGrpId == EVW_InvalidAliasGrpId) 
    {
      // invalid aliasGrpId - expected entry in AliasToAliasGroupId table not found
      PatternErrorObject* error_ptr = GetErrorPtr();
      if (error_ptr != NULL) {
	error_ptr->SetPinInfo(EVP_PinNameData, EV_Pgid (pin).GetName());
	error_ptr->SetErrorType(EVP_Error_InvalidAlias);
	error_ptr->SetErrorLocation((int)name[0]);
      }
      return -1;
    }
#endif // !defined(STAND_ALONE)

  if (bus_data == TRUE)
    {
      // the data is a part of a bus, need to get the aliasid
      // based on the value of the target alias (name[0]), and the
      // data value (name[1]).  For bus data we need to lookup
      // alias ids whether we are compiling stand alone or not.

      int data_value = (int)name[1];
      alias_id = alias_map.GetPartnerAliasId(pin, check_id, data_value);
      check_id = alias_id;

#if defined(STAND_ALONE)

      // get the alias character to store in the cell table, in stand alone mode the aliasid is the alias

      if (check_id != EVW_InvalidAlias) {
          alias_id = alias_map.GetAlias(pin, check_id);
          check_id = alias_id;
      }
#endif // !defined(STAND_ALONE)

      if (check_id == EVW_InvalidAlias)
        {
          // invalid alias - WFCell needs high/low pair
          PatternErrorObject* error_ptr = GetErrorPtr();
          if (error_ptr != NULL) {
            error_ptr->SetPinInfo(EVP_PinNameData, EV_Pgid (pin).GetName());
            error_ptr->SetErrorType(EVP_Error_ParseBadWFCell);
          }
          return -1;
        }
     }

  // create the cell and add the cellid to the wftid data list
  int new_cellid = 0;
  int new_lcellid = 0;


#if !defined(STAND_ALONE)

  const Int2dArray* ltogcellid = NULL;
  EVP_PatternGroup* pg_ptr = pg;
  
    {

      ltogcellid = GetLtoGCellIds();
      int orig_lcellid = vec_data[data_index];
      
      if (work_space_mode == EV_WS_RANDOM) {
	  if (background_scan_pin == false) {
	      // get the cellid for the new alias
	      new_cellid = pg_ptr->GetCellId(pin, alias_id, lwftrefid);
	      new_lcellid = new_cellid;
	      
	      if (scan_alias_id != -1) {
		  
		  // we are compiling a scan chain, we need to convert the scan_aliasId from the workspace into
		  // a cellid for the original cell.
		  int scan_index = data_index / 4;
		  int scan_shift = (data_index % 4)*2;
		  int16 scan_mask = 0x3 << scan_shift;
		  int16 scan_aliasid = (vec_data[scan_index] & scan_mask);
		  //scan_aliasid >> scan_shift;
		  
		  EVP_ScanSupportData* scanSubObj = GetScanSupportData();
		  if (scanSubObj != NULL) {
		      Word2dArray& scan_lookup =  scanSubObj->GetScanidToCellidLookup();
		      orig_lcellid = scan_lookup[pin][scan_alias_id];
		  }
	      }
	      
	      int orig_cellid = orig_lcellid;
	      
	      if (new_cellid != -1)  {
		  // convert the cellid to a local cellid
		  new_lcellid = (*ltogcellid)[pin].FindValue(new_cellid);
		  if (new_lcellid == -1) {
		      // check to see if the cell was previously unused and change the contents of this lcellid
		      // back to the actual cellid without the unused bit
		      int unused_cellid = new_cellid | 0x80000000;
		      new_lcellid = (*ltogcellid)[pin].FindValue(unused_cellid);
		      if (new_lcellid >= 0) {
			  IntArray& ltogcells = (IntArray&)((*ltogcellid)[pin]);
			  // cellid is not used, do not process it when loading the pattern.
			  ltogcells[new_lcellid] = new_cellid;
		      }
		  }
		  
	      }
	      
	      
	      // check for a change in the cellid
	      //boolean read_usage_counts = FALSE;
	      if (create_cellids_only == false && (new_lcellid == -1 || new_lcellid != orig_lcellid))  {

		  // Read in the usage counts for the PatRefReqTable if not already read.
		  if (Flags.p.EditSupportPagedIn == FALSE) {
		      ReadEditSupportData();
		      //read_usage_counts = TRUE;
		  }
		      
		  // set the pin dirty (vector data has been modified on this pin).
		  SetPinDirtyBit(pin, TRUE);
		  int removed_patrefdata = 0;
		  EV_WFTid oldt_wftid = EV_WFTid(old_wftid);


		  if (orig_lcellid >= 0) {
		      // convert the orig_lcellid (cellids are local inside the workpsace) to
		      // lcellid (in terms of the pattern group object), needed for remove cellid
		      orig_cellid = (*ltogcellid)[pin][orig_lcellid];
		      
		      
		      // Remove one usage from the old cell in the pattern group cell table
		      int new_cell_usage = 0;
		      new_cell_usage = pg_ptr->RemoveCell(pin, orig_cellid, 1, CPGPatternId);
		      
		      
		      
		      // Get the global CellID of the old cell
		      EVP_GCellID gcell_id(orig_cellid, cpgid, gcell_type);
		      int gcellid = (int)gcell_id;
		  
		      EV_WFTData* old_wftdata = oldt_wftid.GetData();
		      
		      // Remove one usage count from the WFTID., this method ripples through all the dependent
		      // wftids and also sets the dirty flag if that last usage of this gcellid was removed.
		      int new_cellid_usage  = old_wftdata->RemoveCellID(pin, gcellid, removed_patrefdata);

		      if (gcell_type.GetTypeContent() == EVP_ScanId) {
			  // remove usage for  normal type gcellid and scan  type gcell id from the wftid list for scan pins
			  EVP_GCellType normal_gcelltype = gcell_type;
			  normal_gcelltype.SetTypeContent(EVP_NormalId);
			  
			  EVP_GCellID nomral_gcellid(orig_cellid, cpgid, normal_gcelltype);
			  int new_cellid_usage  = old_wftdata->RemoveCellID(pin, nomral_gcellid, removed_patrefdata);
		      }

		      if (new_cell_usage == 0) {
			  // remove the cellid from the ltogcellids list
			  IntArray& ltogcells = (IntArray&)((*ltogcellid)[pin]);
			  // cellid is not used, do not process it when loading the pattern.
			  ltogcells[orig_lcellid] |= 0x80000000;
		      }
		  }


		  // Add a usage for the new cell (alias/wftref), If the cell does not exist yet create
		  // a new cell.
		  new_cellid = pg_ptr->AddCell(pin, alias_id, lwftrefid, 1, CPGPatternId);
		  new_lcellid = new_cellid;
		  if (new_cellid != -1)
		      {
			  // convert the cellid to a local cellid
			  new_lcellid = (*ltogcellid)[pin].FindValue(new_cellid);
			  if (orig_lcellid == -1 && first_cell)
			      // this vector used to be blank (invalid) and is now valid reduce invalid vector count
			      // this is used to determine if the pattern can be saved or not
			      NumInvalidVectors--;
		      }
		  
		  
		  // Get the global CellID of the new cell
		  EVP_GCellID new_gcell_id(new_cellid, cpgid, gcell_type);
		  int new_gcellid = (int)new_gcell_id;
		  
		  // get the wdtdata for this wftid
		  EV_WFTid new_wftid(wftid);
		  EV_WFTData* new_wftdata = new_wftid.GetData();
		  
		  // add the cell to the list of requirements for this patrefid, this method
		  // will update all the dependent wftids and send the dirty message if needed.
		  new_wftdata->AddCellID(pin, new_gcellid);

		  if (gcell_type.GetTypeContent() == EVP_ScanId) {
		      // add normal type gcellid and scan  type gcell id to the wftid list for scan pins
		      EVP_GCellType normal_gcelltype = gcell_type;
		      normal_gcelltype.SetTypeContent(EVP_NormalId);
		      
		      EVP_GCellID normal_gcellid(new_cellid, cpgid, normal_gcelltype);
		      refreqs->AddGCellID(pin, (int)normal_gcellid);
		  }

		  
		  if (removed_patrefdata && new_wftid != oldt_wftid)
		    // all the cells for this pin are gone, remove the wftid from the list
		    RemoveWFTid(oldt_wftid);

		  SetFileDirtyBits(LV_WFTIDsDirty);
		  SetFileDirtyBits(LV_CellTableDirty);
		}
	    }

	}
      else
	{
	  
	  // workspace is sequential mode, and non STAND_ALONE
	  // Get The Cellid for the cell (lookup the cellid in the pattern group,
	  // using the alias_id and wftrefid.
	  new_cellid = pg_ptr->AddCell(pin, alias_id, lwftrefid, 1, CPGPatternId);

	  // convert the cellid to a local cellid
	  new_lcellid = (*ltogcellid)[pin].FindValue(new_cellid);
	  
	  // When the default vector is being compiled refreq will be NULL, the method
	  // ProcessDefaultVector will add the gcellid to the PatReqReqTable.
	  if (refreqs  != NULL)
	    {
	      // Get the global CellID of the old cell
	      EVP_GCellID gcell_id(new_cellid, cpgid, gcell_type);
	      
	      // add the cell to the list of requirements for this patrefid
	      refreqs->AddGCellID(pin, (int)gcell_id);

	      if (gcell_type.GetTypeContent() == EVP_ScanId) {
		  // add normal type gcellid and scan  type gcell id to the wftid list for scan pins
		  EVP_GCellType normal_gcelltype = gcell_type;
		  normal_gcelltype.SetTypeContent(EVP_NormalId);

		  EVP_GCellID normal_gcellid(new_cellid, cpgid, normal_gcelltype);
		  refreqs->AddGCellID(pin, (int)normal_gcellid);
	      }

	      
	    }

	}
    }
#else


      // when we are processing the default vector refreqs will be NULL, we
      // don't want to add the default vector gcellids to the list of refreqs
      if (refreqs != NULL && background_scan_pin == false)
	{

	    // Get the CellID for the cell (lookup the cellid in the pattern group,
	    // using the alias_id and wftrefid.
	    new_lcellid = pg->AddCell(pin, alias_id, lwftrefid);
    

	  // the cellid list is stored in the SAC_PatRefReqTable as the usage counts
	  // for each of the cells. for example, if this pin uses cell 0, and 3, the
	  // usage counts for celllist[0] and celllist[3] will be incremented. This
	  // is done to reduce the amout of memory required and to speed up adding
	  // cells to the list (to add a cell you simply increment the usage count
	  // for that id, no search is required). Because the GCellType information
	  // is required to receate the gcell, we need a way to store it in the celllist
	  // also. This is being done by modifiying the cellid that is stored in the list
	  // The id stored is the cellid shift left four ored with the cell type info. by
	  // doing this it is possible to create unique cells for all the GCellTypes
	  // and keep the same mechanism to each type of gcell.

	  int ref_cellid = new_lcellid << EVP_GCELL_TYPE_SIZE; // 4 bits of gcell type info
	  if (gcell_type.GetTypeContent() == EVP_ScanId) {
	      refreqs->AddCellID(pin, ref_cellid, 1);        // add non scan version of the gcellid
	      ref_cellid = ref_cellid | SAC_CELL_SCAN_FLAG;  // set scan flag to add the scan version of the gcellid 
	  }
	  else if (gcell_type.IsKeepAlive () == TRUE)
	    ref_cellid |= (((int) gcell_type) >> 28);
	  refreqs->AddCellID(pin, ref_cellid, 1);
	}
      else
	  if (background_scan_pin)
	      new_lcellid = 0;
#endif // !defined(STAND_ALONE)


  // set the aliasid for this pin
  //  if (new_cellid > 255)
  //  printf ("================ Gcell index = %d, pin = %d \n");

  // scan vector data
  if (scan_alias_id != -1) {
      // we are compiling a scan chain, the scan_alias_id is a 2 bit value that needs to be written
      // to the vec_data array. The index into the array is the data_index / 4 (4 ids per word) and
      // the bits to shift is data_index % 4;
      int scan_index = data_index / 4;
      int scan_shift = (data_index % 4)*2;
      if (scan_shift == 0)
	  vec_data[scan_index] = scan_alias_id;
      else
	  vec_data[scan_index] |= (scan_alias_id << scan_shift);

#if !defined(STAND_ALONE)
      EVP_ScanSupportData* scanSubObj = GetScanSupportData();
      if (scanSubObj != NULL) {
	  Word2dArray& scan_lookup =  scanSubObj->GetScanidToCellidLookup();
	  int tlcellid = scan_lookup[pin][scan_alias_id];
	  if (tlcellid == -1)
	      scan_lookup[pin][scan_alias_id] =  new_lcellid;
	  else
	      new_lcellid = tlcellid;
      }
#else
      int tlcellid = ScanIdToCellId[pin][scan_alias_id];
      if (tlcellid == -1)
	  ScanIdToCellId[pin][scan_alias_id] = new_lcellid;
      else
	  new_lcellid = tlcellid;
#endif //!defined(STAND_ALONE)


  }
  else
      // non scan data
      vec_data[data_index] = new_lcellid;

  return 0;
}




//---------------------------------------------------------------------------------
// parses the data in vector_string using the specified signal header.
// This method writes the aliasid for each pin in the vec_data array
// that is passed in.
//---------------------------------------------------------------------------------

int PatternLV::
#if !defined(STAND_ALONE)
ParseVector (EVO_SignalHeader* sh,
	     EVP_PatternGroup* pg_ptr,
	     const char* waveform_ref,
	     int wftrefidv,
	     std::vector<EVP_PatRefReqTable*>& refreq_array,
             const char* vector_str,
	     int16* vec_data,
	     EVP_VecType vec_type,
	     int chain_size_warning,
	     bool create_cellids_only,
	     int check_header,
	     bool checkDriveOnly,
	     const char* old_waveform_ref)
#else
  //-------------------------------------------------------------------------------------------------------
  // parses the data in vector_string using the specified signal header.
  // This method writes the aliasid for each pin in the vec_data array
  // that is passed in.
  //-------------------------------------------------------------------------------------------------------

ParseVector (EVO_SignalHeader* sh,
	     EVP_PatternGroup* pg_ptr,
             int domain_index,
	     const char* waveform_ref,
	     int wftrefidv,
	     std::vector<EVP_PatRefReqTable*>& refreq_array,
             const char* vector_str,
	     int16* vec_data,
	     EVP_VecType vec_type,
	     int chain_size_warning,
	     bool create_cellids_only,
	     int check_header,
	     bool checkDriveOnly,
	     const char* old_waveform_ref)


#endif


{
  static char cell_name_buf[SH_MAX_CELL_NAME_SIZE];
  int status = 0;
  ResizeMulitAliasData(sh);

  int saveGrpId = 0;

  EVO_TIPattern* tipat = GetParentObj();
  tipat->SetPatGenCheckType(EVP_PatGenCheckNeeded);

  // check to see if this header is part of the pattern group
  if (check_header && !pg_ptr->HeaderValid(sh->GetHeaderId()))
    {
      // add the signal header to the pattern group
      int header_index	      = pg_ptr->AddHeader(*sh);
      PatternErrorObject* error_ptr = GetErrorPtr();
      if (header_index == -1)
        {
	  if (error_ptr != NULL)
            {
	      error_ptr->SetErrorData(sh->GetName());
	      error_ptr->SetErrorType(EVP_Error_SetVectorDataSH_NameInvalid);
            }
	  // invalid signal header, does not have pins in the groups pin set
	  return -1;
        }

      if (work_space_mode == EV_WS_SEQUENTIAL)
	sh->EnableCache(error_ptr);
    }

  EVP_PinAliasMapSupportData* AliasMapSubObj = GetPinAliasMapSupportData();
  if (AliasMapSubObj == NULL) return -1;
  PerPinAliasMap& AliasMap = AliasMapSubObj->GetPerPinAliasMap();

  EVP_PinSupportData* PinSupportDataSubObj = GetPinSupportData();
  if (PinSupportDataSubObj == NULL) return -1;
  int maxpgid  = 0;
  int* PerPinDataRatios = PinSupportDataSubObj->GetPerPinDataRatios(maxpgid);


  SignalHeaderParseError st;
  int num_signals = 0;

  // initialize the signal header object for parsing the vector string, also check
  // the vector string for basic errors (too many signals, not enough signals,etc.)
  st = sh->InitializeParsing(vector_str, num_signals);

  if (st != SH_NO_PARSE_ERROR)
    {
      // cleanup up the parse, then return with the error.
      status = sh->ParsingComplete(-1);
      return status;
    }

  EVP_GCellType gcell_type (EVP_NormalId, ((Pattern_type.GetPatternContent() == UTL_KAP_PAT) ? TRUE : FALSE), FALSE);
  bool background_vec = (vec_type == EVP_VecBackground);

  // if this signal header contains scan pins create a temporary
  // array that will be used to store the parsed scan elements cellids.
  int    num_mulitdata_elements = 0;
  int    warning = FALSE;
  int16* pin_data = NULL;
  char   dataRatoAlias = ' ';
  bool   dataRatioAliasesDiffer = false;
  bool   aliasError = false;

  for (int signalIndex = 0; signalIndex < num_signals && status == 0; signalIndex++)  {
      int ws_index		  = 0;
      int hex_index		  = 0;
      int rec_index		  = 0;
      ev_signal_header_type signal_type;
      int more_elements = TRUE;
      num_mulitdata_elements = 0;
      UNAM_DIR busAliasDir = UNAM_DIR_UNDEF;
      UNAM_SOURCE busAliasSource = UNAM_SOURCE_UNDEF;

      // This loop is used to read all the elements of a scan chain. The loop will only
      // be executed once for non scan signals
      while (more_elements && status ==0)	{

	  st = sh->GetCellName((char*)&cell_name_buf, sizeof(cell_name_buf), hex_index,
			       rec_index, ws_index, signal_type, more_elements,
			       chain_size_warning);
	  int ws_index_data_ratio = PerPinDataRatios[ws_index];
	  if (st == SH_NO_PARSE_ERROR || st == SH_SCAN_CHAIN_SIZE_WARNING)  {
	      if (st == SH_SCAN_CHAIN_SIZE_WARNING)
		  warning = TRUE;
	      
	      if (ws_index_data_ratio > 1 && num_mulitdata_elements == 0)
		  dataRatoAlias = cell_name_buf[0];
	      if (ws_index_data_ratio > 1 && dataRatoAlias != cell_name_buf[0])
		  dataRatioAliasesDiffer = true;
#if !defined (STAND_ALONE)
	      
	      int old_wftidv = -1;
	      int wftid = -1;
	      EVP_PatRefReqTable* refreqs = NULL;
	      EV_WFTid  old_wftid;
	      if (create_cellids_only == false) {
		  if (old_waveform_ref != NULL) {
		      // Get the id that represents the pattern requirements for this wftref
		      old_wftid = EV_WFTid(old_waveform_ref, cpgid, this, ws_index_data_ratio);
		      old_wftidv = (int)old_wftid;
		  }
	      
	      // Get the id that represents the pattern requirements for this wftref
	      EV_WFTid  current_wftid(waveform_ref, cpgid, this, ws_index_data_ratio);

	      // add the wftid to the PatReqIDList
	      int newid=0;
	      AddWFTid((int)current_wftid, newid);
	      
	      
		  // get the pat reference requirements data for this WFTID
		  EV_WFTData* wft_data = current_wftid.GetData();
		  refreqs = &wft_data->GetPatRefReqTable();
		  tr_assert (refreqs != NULL);
		  wftid = (int) current_wftid;
	      }
#else	
	      WFTRefID wftrefid(wftrefidv, domain_index, ws_index_data_ratio);
	      
	      EVP_PatRefReqTable* refreqs = wftrefid.GetPatRefReqs(domain_index, ws_index_data_ratio);
	      lv_wftrefids.insert(wftrefidv);

#endif // !defined (STAND_ALONE)

	      if (refreqs != NULL) {
		  if (refreq_array[ws_index_data_ratio] == NULL) {
		      refreq_array[ws_index_data_ratio] = refreqs;
		  }
		  // PreSize the refreqs table for number of pins in the pattern
		  int num_pins = vector_data.GetSize();
		  if (refreqs->GetNumPins() < num_pins)
		      refreqs->Initialize(num_pins);
	      }

	      switch (signal_type)
		{
		case EV_SIGNAL_HEADER_BUS_REC:
		  {
		      SignalHeaderBusRec *rec	= (SignalHeaderBusRec*) sh->GetSignalHeaderRec(rec_index);
		      int radix		= rec->GetDisplayRadix();
		      EV_Pgid pins		= rec->GetPgid();
		      if (radix < 2)  {

			  // This bus is being display ByName
			  
			  int cell_size = 1;
			  int num_pins  = 0;
			  int* pin_list = pins.GetPinList(num_pins);
			  int buf_index	  = 0;
			  for (int busPinIndex = 0; busPinIndex < num_pins; busPinIndex++)    {
			      char cell_data[EV_NUM_PSINDEX +1];
			      int indx = 0;
			      for ( indx = 0; indx < cell_size; indx++)
				  cell_data[indx] = cell_name_buf[buf_index++];
			      cell_data[indx]   = '\0';
			      ws_index	    = pin_list[busPinIndex];
			      int alias_id = AliasMap.GetAliasId(ws_index, cell_data[0]);
			      if (busPinIndex == 0) { // first pin of the bus
				  int aliasData;
				  char ref_alias;
				  AliasMap.GetAliasData(ws_index, cell_data[0], busAliasSource, busAliasDir, aliasData, ref_alias);
				  if(busAliasDir == UNAM_DIR_BOTH) {
				      status = -1;
				  }
			      }
			      else {
				  UNAM_DIR aliasDir;
				  UNAM_SOURCE aliasSource;
				  int aliasData;
				  char ref_alias;
				  bool bstatus = AliasMap.GetAliasData(ws_index, cell_data[0], aliasSource, aliasDir, aliasData, ref_alias);
				  // verify the alias for this bus char is one of the valid aliad pairs)
				  if (bstatus == false || 
                                      !((aliasDir == busAliasDir) || 
					((aliasDir == UNAM_DIR_OUTPUT) && (busAliasDir == UNAM_DIR_MASK)) || 
					((aliasDir == UNAM_DIR_MASK) && (busAliasDir == UNAM_DIR_OUTPUT))) ||
				      aliasSource != busAliasSource) {
				      status = -1;
				  }
			      }
			      if(status == (-1)) {
				  // error invalid alias in the bus
				  PatternErrorObject* error_ptr = GetErrorPtr();
				  if (error_ptr != NULL) {
				      EV_String error_msgd;
				      if( ws_index_data_ratio > 1) {
					  error_msgd.sprintf("%s\'. Bus data for data ratio index %d is \'%s", vector_str, num_mulitdata_elements, cell_name_buf);
				      }
				      else {
					  error_msgd.sprintf("%s", vector_str);
				      }
				      int vector_index = sh->GetCellStringIndex();
				      error_ptr->SetErrorDataNum(rec->GetDisplayRadix());
				      error_ptr->SetErrorData (error_msgd);
				      error_ptr->SetPinInfo(EVP_PinGroupData, rec->GetSignalName());
				      error_ptr->SetErrorType(EVP_Error_IncomaptibleBusAlias);
				  }
				  break;
			      }
			      pin_data = vec_data;
			      if (ws_index_data_ratio > 1)
				  pin_data = &MultiAliasData[ws_index][0];

#if !defined (STAND_ALONE)
			      if (CompileCell(refreqs, wftid, wftrefidv, AliasMap, cell_data, ws_index, ws_index_data_ratio, 
					      (num_mulitdata_elements == 0 && more_elements == false) ? ws_index : num_mulitdata_elements,
					      pg_ptr, pin_data, background_vec,
					      gcell_type, FALSE, create_cellids_only, old_wftidv, (signalIndex == 0 && busPinIndex == 0 && num_mulitdata_elements ==0)) != 0) 
#else
				  if (CompileCell(refreqs, wftrefidv, AliasMap, cell_data, ws_index, ws_index_data_ratio, 
						  (num_mulitdata_elements == 0 && more_elements == false) ? ws_index : num_mulitdata_elements,
						  pg_ptr, pin_data, background_vec,
						  gcell_type, FALSE) != 0)
				      
#endif // !defined (STAND_ALONE)
			      {
				  PatternErrorObject* error_ptr = GetErrorPtr();
				  if (error_ptr != NULL) {
				      int vector_index = sh->GetCellStringIndex();
				      error_ptr->SetErrorDataNum(vector_index);
				      error_ptr->SetErrorData (vector_str);
				  }
				  status = -1;
				  break;
			      }
			  }
		      }
		    else
		      {
			  // get size of the hex (condensed) data
			  int hex_size    = strlen(cell_name_buf) - hex_index;
			  char* hex_data  = new char[hex_size+1];
			  int hdata_index = hex_index;
			  int cnt = 0;
			  
			  // check to make sure the data is valid
			  for (cnt = 0; cnt < hex_size; cnt++) {
			      int cell_value = 0;
			      if (cell_name_buf[hdata_index] >= '0' && cell_name_buf[hdata_index] <= '9')
				  cell_value = (int)(cell_name_buf[hdata_index] - '0');
			      else if (cell_name_buf[hdata_index] >= 'A' && cell_name_buf[hdata_index] <= 'F')
				  cell_value = (int)(cell_name_buf[hdata_index] - 'A') + 10;
			      else if (cell_name_buf[hdata_index] >= 'a' && cell_name_buf[hdata_index] <= 'f')
				  cell_value = (int)(cell_name_buf[hdata_index] - 'a') + 10;
			      else
				  status = -1;   // invalid hex data specfied
			      
			      if (cell_value >= radix)
				  status = -1;   // invalid hex data specified
			      else     {
				  hex_data[cnt] = cell_name_buf[hdata_index];
				  hdata_index++;
			      }

			      if (status == -1)  {
				  PatternErrorObject* error_ptr = GetErrorPtr();
				  if (error_ptr != NULL)  {
				      error_ptr->SetErrorData(cell_name_buf);
				      error_ptr->SetErrorDataNum(radix);
				      error_ptr->SetPinInfo(EVP_PinGroupData, pins.GetName());
				      error_ptr->SetErrorType(EVP_Error_ParseBusData);
				  }
				  break; // invalid signal header, does not have pins in the groups pin set
			      }
			  }

			  if (status == -1) {
			      delete[] hex_data;
			      break;               // stop the compile loop
			  }

			  hex_data[cnt] = 0;

			  int num_pins       = 0;
			  int* pin_list      = pins.GetPinList(num_pins);

			  // get the number of data bits for the base character of the bus data
			  int num_data_bits = AliasMap.GetNumDataBits(pin_list[0], cell_name_buf[0]);

			  int bits_per_char  = rec->GetBitsPerChar();
			  int num_elements   = 0;
			  int num_bits_valid_per_word = 0;

			  
			  // convert the ascci data into an array of unsigned32s
			  unsigned32 *values = CondensedAsciiToInt(hex_data, num_pins*num_data_bits, radix, bits_per_char,
			                                             num_elements, num_bits_valid_per_word);
			  delete[] hex_data;
			  
			  // start expansion from least signigicant pin
			  int pin_index	       = num_pins -1;
			  
			  // create the mask to mask out the number of data bits contains per alias
			  unsigned32  bit_mask = 0x0;
			  for (int bit_num = 0; bit_num < num_data_bits; bit_num++)
			      bit_mask = (bit_mask << 1) | 0x1;
			  
			  // terminate the cell name
			  cell_name_buf[hex_index+1] = 0;

			  for (int word_count = 0; word_count < num_elements; word_count++)  {
			      // start at pin 0 (least significant pin(bit)
			      unsigned32  value_per_word = values[word_count];

			      for (int bit_count = 0; bit_count < num_bits_valid_per_word && pin_index >= 0 && status == 0; bit_count+= num_data_bits)  {
				  
				  // get pin number of the pin.
				  ws_index = pin_list[pin_index];
			          int8 data_value = value_per_word & bit_mask;
			          // first char of cell_name is the base alias, second char is data_value
			          cell_name_buf[hex_index] = data_value;

				  // compile the pins data (BUS_data)
			          //cell_name_buf[hex_index];
#if !defined (STAND_ALONE)
			          if (CompileCell(refreqs, wftid, wftrefidv, AliasMap, cell_name_buf, ws_index, ws_index_data_ratio, ws_index, pg_ptr,
						  vec_data, background_vec, gcell_type, TRUE, create_cellids_only, old_wftid) != 0)
#else
				      if (CompileCell(refreqs, wftrefidv, AliasMap, cell_name_buf, ws_index, ws_index_data_ratio, ws_index, pg_ptr,
						  vec_data, background_vec, gcell_type, TRUE) != 0)
#endif // !defined (STAND_ALONE)
                                  {
			              PatternErrorObject* error_ptr = GetErrorPtr();

					  if (error_ptr != NULL)  {
					      int vector_index = sh->GetCellStringIndex();
					      error_ptr->SetErrorDataNum(vector_index - hex_size);
					      error_ptr->SetErrorData (vector_str);
					  }

					  status = -1;
				      }

				  // set the bit_mask for the next pin
			          value_per_word >>= num_data_bits;
				  pin_index--;
			      }
			  }

			  delete[] values;                        // free space for values array
			  cell_name_buf[hex_index+1] = '0';     // take out the null termination (for delete ???)
		      }
		  }
		break;
		case EV_SIGNAL_HEADER_SCAN_REC:
		  {
		      // we are processing scan vector / signal header pins. Set the gcell_type to indicate scan
		      gcell_type.SetTypeContent(EVP_ScanId);
		      if (num_mulitdata_elements==0 )  {
			  // fill in scan_elements with the contents of the MultiAliasData 
			  // that was read from the workspace
			  pin_data = &MultiAliasData[ws_index][0];
		      }


#if !defined (STAND_ALONE)
		      if (CompileCell(refreqs, wftid, wftrefidv, AliasMap, cell_name_buf, ws_index, ws_index_data_ratio, num_mulitdata_elements,
					  pg_ptr, pin_data, background_vec, gcell_type, FALSE, create_cellids_only, old_wftid) != 0)
#else
		      if (CompileCell(refreqs, wftrefidv, AliasMap, cell_name_buf, ws_index, ws_index_data_ratio, num_mulitdata_elements,
				      pg_ptr, pin_data, background_vec, gcell_type, FALSE) != 0)
#endif // !defined (STAND_ALONE)
		      {
			  PatternErrorObject* error_ptr = GetErrorPtr();
			  if (error_ptr != NULL)  {
			      int vector_index = sh->GetCellStringIndex();
			      error_ptr->SetErrorDataNum(vector_index);
			      error_ptr->SetErrorData (vector_str);
			      error_ptr->SetErrorLocation((int)cell_name_buf[0]);
			      error_ptr->SetPinInfo(EVP_PinNameData, EV_Pgid (ws_index).GetName());
			      error_ptr->SetErrorType(EVP_Error_InvalidScanAlias);
			  }
			  status = -1;
		      }
		      else {
			  if (num_mulitdata_elements == 0) {
			      saveGrpId = PatternLV::sm_AliasGroupIdContainer.GetPatData(ws_index_data_ratio, 0, ws_index);
			  }    
			  else {
			      // All scan vector cell elements must be part of the same aliasGrpId
			      if (saveGrpId != PatternLV::sm_AliasGroupIdContainer.GetPatData(ws_index_data_ratio, 0, ws_index)) {
				  PatternErrorObject* error_ptr = GetErrorPtr();
				  if (error_ptr != NULL) {
				      char error_message[1024];
				      snprintf (error_message, sizeof(error_message), "Unable to handle scan data character \'%s\' for element number %d in the scan vector.", cell_name_buf, num_mulitdata_elements);
				      error_ptr->SetErrorData (error_message);
				      error_ptr->SetErrorType(EVP_Error_ParseInValidGenericScan);
				  }
				  status = -1;
			      }
			  }
		      }
		  }
		break;

		  default:
		  {
		      if (num_mulitdata_elements == 0) {
			  pin_data = vec_data;
			  if (ws_index_data_ratio > 1)
			      pin_data = &MultiAliasData[ws_index][0];
		      }

		      if (checkDriveOnly && vec_type == EVP_VecDefault) {
			  UNAM_DIR aliasDir = AliasMap.GetPatDir(ws_index, cell_name_buf[0], false);
			  // verify the alias is an input or mask
			  if (aliasDir == UNAM_DIR_OUTPUT || aliasDir == UNAM_DIR_BOTH) {	
			      PatternErrorObject* error_ptr = GetErrorPtr();
			      if (error_ptr != NULL) {
				  EV_String error_msgd;
				  error_ptr->SetPinInfo(EVP_PinNameData, EV_Pgid (ws_index).GetName());
				  const char* aliasDirName = UNO_AliasMap::GetDirString(aliasDir);
				  
				  error_ptr->SetErrorData(aliasDirName);
				  error_ptr->SetErrorDataNum((int)cell_name_buf[0]);
				  
				  error_ptr->SetErrorType(EVP_Error_DefaultVecDriveOnly);
				  error_ptr->DisplayErrorMsg(0);
			      }
			      aliasError = true;
			  }

			  UNAM_SOURCE aliasSrc =  AliasMap.GetAliasSrc(ws_index, cell_name_buf[0]);
			  if (aliasSrc == UNAM_SOURCE_REGSEND || aliasSrc == UNAM_SOURCE_REGSEND_I || aliasSrc == UNAM_SOURCE_DSPSEND) {
			      PatternErrorObject* error_ptr = GetErrorPtr();
			      if (error_ptr != NULL) {
				  EV_String error_msgd;
				  error_ptr->SetPinInfo(EVP_PinNameData, EV_Pgid (ws_index).GetName());
				  const char* aliasDirName = UNO_AliasMap::GetSourceString(aliasSrc);
				  
				  error_ptr->SetErrorData(aliasDirName);
				  error_ptr->SetErrorDataNum((int)cell_name_buf[0]);
				  
				  error_ptr->SetErrorType(EVP_Error_DefaultVecSendAliases);
				  error_ptr->DisplayErrorMsg(0);
			      }
			      aliasError = true;
			  }
		      }
			      


		      // Not a bus character, just a single alias char
#if !defined (STAND_ALONE)
		      if (CompileCell(refreqs, wftid, wftrefidv, AliasMap, cell_name_buf, ws_index, ws_index_data_ratio,
				      (num_mulitdata_elements == 0 && more_elements == false) ? ws_index : num_mulitdata_elements,
				      pg_ptr, pin_data, background_vec, gcell_type, FALSE, create_cellids_only, old_wftid, (signalIndex == 0 && num_mulitdata_elements ==0)) != 0)
#else
		      if (CompileCell(refreqs, wftrefidv, AliasMap, cell_name_buf, ws_index, ws_index_data_ratio,
				      (num_mulitdata_elements == 0 && more_elements == false) ? ws_index : num_mulitdata_elements,
				      pg_ptr, pin_data, background_vec, gcell_type, FALSE) != 0)
#endif // !defined (STAND_ALONE)
		      {
			  PatternErrorObject* error_ptr = GetErrorPtr();
			  if (error_ptr != NULL) {
			      int vector_index = sh->GetCellStringIndex();
			      error_ptr->SetErrorDataNum(vector_index);
			      error_ptr->SetErrorData (vector_str);
			  }
			  status = -1;
		      }
		  }
		}

	      num_mulitdata_elements++;
	    }
	  else
	      status = -1;
      }
  }

  if (aliasError) 
      status = -1;
  status = sh->ParsingComplete(status);
  if (status != 0) return status;



  // a warning was found, change the status to reflect the warning so it
  // will be displayed at the end of the vector compilation.
  if (warning)
    status = 1;

  if (dataRatioAliasesDiffer)
      Flags.p.DataRatioAliasesDiffer = true;
  
  return status;
}






//---------------------------------------------------------------------------------
// This method is used to compile a vector. The vector_offset is the locations the
// vector will be compiled to. This method is used only for the original vector
// compile, recompiling existing vectors is done with the ChangeVectorData and
// ChangeWaveformRef methods
//---------------------------------------------------------------------------------
int PatternLV::
SetVectorData (int vector_offset, const char* vector_str, const char* waveform_ref,
	       const EV_HeaderId& header_id, int check_header, const char* background_id)
{


#if !defined (STAND_ALONE)
  if (work_space_mode == EV_WS_RANDOM)
    return 0;
#endif // !defined (STAND_ALONE)

  int data_ratio = Pattern_type.GetDataRatio();

  EVP_PatternGroup* pg_ptr = GetPGPtr();
  EVP_PatternGroup* domain_pins_pg_ptr = GetPGDomainPinsPtr();

  PatternErrorObject* error_ptr = GetErrorPtr();
  if (error_ptr != NULL)
    error_ptr->SetErrorLocation(vector_offset);

  bool opened_ws = FALSE;
  WSVectorDataStorage* ws_ptr	= GetWSPtr(opened_ws);
  if (ws_ptr == NULL)
    {
      if (error_ptr != NULL)
	error_ptr->SetErrorType(EVP_Error_SetVectorDataNoWS);
      return -1;
    }

  int status = 0;


  EVO_SignalHeader *sh = header_id.GetHeader();
  if (sh == NULL)
    {
      if (error_ptr != NULL)
        {
	  error_ptr->SetErrorData(vector_str);
	  error_ptr->SetErrorType(EVP_Error_SetVectorDataSH_IDInvalid);
        }
      return -1;
    }

  // set the error object in the signal header, this is used to report
  // parse errors found by the signal header parsing methods.
  if (error_ptr != NULL)
    sh->SetErrorPtr(error_ptr);

  bool contains_data_ratio_pins = (sh->GetMaxDataRatio() > 1);
  int domain_index = domain_pins_pg_ptr->GetDomainIndex(GetDomainId());

#if defined (STAND_ALONE)
  // check if there's a default signal header and a default vector.
  // if there is a default signal header but not a default vector then
  // check each signal header and make sure it has all the pins for the pattern.
  // if some of the pins are missing then give an advisory alert that some pins
  // are missing from the pattern.

  if ( GetDefaultHeaderId().Valid() && (DefaultVectorUsed() == FALSE) )
    {
      if (SignalHeaderUsed[header_id] == 0)
	{
	  SignalHeaderUsed[header_id] = 1;
	  EV_Pgid shpins = sh->GetSignalPins();
	  EV_Pgid pgpins = pg_ptr->GetUserPins();
	  int scan_pattern = sh->ContainsScanPins();

	  // Check if the the pingroups are not the same
	  if (shpins != pgpins && scan_pattern == FALSE)
	    {
	      char error_message[1024];
	      sprintf (error_message, "SubsetPins %s has less pins than the PinList and there is no Default Vector defined. ",
		       sh->GetDisplayName());

	      if (ContainsExtraPins(pgpins, shpins, error_message))
		return -1;

	    }
	}
    }

  WFTRefID  wftrefid(waveform_ref, domain_index);
#else
  WFTRefID  wftrefid(waveform_ref);
#endif


  int wftrefidv = (int)wftrefid;
  int wftnameidv = wftrefidv;

#if !defined (STAND_ALONE)

  // update the local to global lookup table, if the file format is EPF.
  // we don't care about the value of local wftrefid thus the void
  (void) GetLWFTRefID(wftrefid);

  EV_WFTNameId wftnameid(waveform_ref, cpgid);
  wftnameidv = (int)wftnameid;
  
#endif // !defined (STAND_ALONE)

  // check to see if this vector is a scan vector or not and set
  // VectorContainsScanPins, and ScanChainLength (if needed).
  status = SetVectorType(sh);
  if (status != 0) return status;

  // Parse the data contained in the vector_str variable
  int16* VectorData = vector_data.GetArray();
  int num_pins = vector_data.GetSize();
  bool usingDefaultVector = false;

  // Initialize the array prior to parsing vector.
  const std::vector<unsigned int>& UniqueSortedDataRatios = domain_pins_pg_ptr->GetDataRatios(domain_index);
  PatternLV::sm_AliasGroupIdContainer.PreSize(UniqueSortedDataRatios, num_pins+1); // +1 for storing WFTRef id
  PatternLV::sm_PSelIdContainer.PreSize(UniqueSortedDataRatios, num_pins);
  PatternLV::sm_DirIdContainer.PreSize(UniqueSortedDataRatios, num_pins+1); // +1 for storing Keep Alive flag

  // if the vector is a scan vector, initialize the vector data to the contents of the compiled background vector.


  if (Flags.p.VectorContainsScanPins) {
      status = SetBackgroundVector(waveform_ref, background_id, FALSE);
      if (status != 0) return status;
  }
  // else if the pattern uses the default vector, initialize the vector data to the contents of the compiled default vector.
  else if ((Flags.p.using_default_vec) && (sh->GetSignalPins() != lv_pins)) {
      status = ProcessDefaultVector(wftrefidv, pg_ptr, sh);
      if (status != 0) return status;
      usingDefaultVector = true;
  }

  std::vector<EVP_PatRefReqTable*> refreq_array((UniqueSortedDataRatios.size() > 0) ? UniqueSortedDataRatios[UniqueSortedDataRatios.size()-1]+1 : 0);

  // Parse the data contained in the vector_str variable, TRUE -> check for scan warnings
#if !defined (STAND_ALONE)
  status = ParseVector(sh, pg_ptr, waveform_ref, wftrefidv, refreq_array, vector_str, VectorData, EVP_VecPattern, TRUE, false, check_header);
#else
  status = ParseVector(sh, pg_ptr, domain_index, waveform_ref, wftrefidv, refreq_array, vector_str, VectorData, EVP_VecPattern, TRUE, false, check_header);
#endif // !defined (STAND_ALONE)

  int domain_gwid_index = 0;
  if (status == 0) {
    if (Flags.p.EnableGWIDs == TRUE) {
        domain_gwid_index = AddGWIdToList(vector_offset, num_pins, background_id, wftnameidv, UniqueSortedDataRatios, refreq_array);
    }

    if (Flags.p.EnablePSELIds == TRUE) {
        AddPSelIdToList(vector_offset, num_pins, background_id, UniqueSortedDataRatios);
    } 

    if (Flags.p.EnableDirIds == TRUE) {
      AddDirIdToList(vector_offset, num_pins, background_id, UniqueSortedDataRatios);
    }
  } // if (status == 0)

#if !defined (STAND_ALONE)
  // create vectorids using the domain gwid
  EV_WFTNameId wftnameid2(waveform_ref, cpgid);
  EVP_VectorID vectorid(wftnameid2, header_id, domain_gwid_index);
  // add an entry the the LtoGVectorids for this cpgid
  (void) GetLVectorId(vectorid);
  VectorIDdata = vectorid;
#else
  VectorIDdata = EVP_VectorID(wftrefidv, header_id, domain_gwid_index);
#endif // !defined (STAND_ALONE)

  // status > 0 is a warning, continue processing. Status == 0, ok.
  if (status >= 0)
    {
        EVO_SignalHeader* defSh = NULL;
        if (usingDefaultVector) {
            EV_HeaderId header_id = GetDefaultHeaderId();
            defSh = header_id.GetHeader();
        }

	{
	  if (Flags.p.FirstVector)
	    {
	      // set the contents of the previous vector data, this is used for determining
	      // the cell to cell transitions.
	      PrevVectorData = vector_data;
	      
	      if (Flags.p.VectorContainsScanPins)
		  // prepare the PrevVectorData array for processing scan transitions. This
		  // method copies the last scan cell into the PrevVectorData array for each
		  // scan pin. This makes the ProcessCellTranstions method process the transitions
		  // between the last element of the scan chain for the previous vector and the
		  // first element of the scan chain for the current vector. The transitions of
		  // the elements in the chain are processed below.
		  PrepareScanTransitions(sh, PrevVectorData.GetArray(), num_pins, TRUE);
	      else if (contains_data_ratio_pins) {


		  // process the transitions between the MultiAliasData cells on all pins with DataRatio > 1
		  ProcessMultiAliasDataTransitions((defSh != NULL) ? defSh : sh, num_pins, 1, TRUE);
		  
		  // prepare the PrevVectorData array for processing DataRatio transitions. This
		  // method copies the last MultiAliasData cell into the PrevVectorData for
		  // each pin with a DataRatio > 1
		  PrepareMultiAliasDataTransitions((defSh != NULL) ? defSh : sh, PrevVectorData.GetArray(), num_pins, TRUE);
	      }
	    }
	  else
	    {
	      
	      if (Flags.p.VectorContainsScanPins)
		  // prepare the VectorData array for processing scan transitions. This
		  // method copies the first scan cell into the VectorData array for each
		  // scan pin. This makes the ProcessCellTranstions method process the transitions
		  // between the last element of the scan chain for the previous vector and the
		  // first element of the scan chain for the current vector. The transitions of
		  // the elements in the chain are processed below.
		  PrepareScanTransitions(sh, VectorData, num_pins, FALSE);
	      else if (contains_data_ratio_pins) 
		  // prepare the VectorData array for processing DataRatio transitions. This
		  // method copies the first MultiAliasData cell into the VectorData for
		  // each pin with a DataRatio > 1
		  PrepareMultiAliasDataTransitions((defSh != NULL) ? defSh : sh, VectorData, num_pins, FALSE);
	      
	      // process the cell transitions between the previous vector and this vector
	      ProcessCellTransitions(PrevVectorData.GetArray(), VectorData, num_pins, 1, TRUE);
	      
	      if (Flags.p.VectorContainsScanPins) {
		  // process the transitions between the scan elements of the scan chain.
		  ProcessScanTransitions(sh, num_pins, 1, TRUE);

		  // process the cell transitions between the background vector pins on this vector
		  ProcessCellTransitions(VectorData, VectorData, num_pins, sh->GetMaxScanChainLength()-1, TRUE, false);

	      }
	      else if (contains_data_ratio_pins) {
		  // process the transitions between the MultiAliasData cells on all pins with DataRatio > 1
		  ProcessMultiAliasDataTransitions((defSh != NULL) ? defSh : sh, num_pins, 1, TRUE);
	      }
	    }
	}

#if !defined (STAND_ALONE)
      // update the local to global lookup table.
      // we don't care about the value of local vectorid thus the void
      (void) GetLVectorId(VectorIDdata);
#endif // !defined (STAND_ALONE)
    }

#ifdef STAND_ALONE
  else if (error_ptr->GetErrorType() == EVP_Error_ParseExtraData) {
      int ScanVector = FALSE;
      int max_vector_size = GetMaxVectorStringSize(ScanVector);
      int new_vector_size = (max_vector_size*9/10);
      int cur_vector_size = strlen(vector_str);
      if ((cur_vector_size >= new_vector_size) && (ScanVector == TRUE)) {
	  if (error_ptr != NULL)
	      error_ptr->SetErrorType(EVP_Error_ParseInValidScan);
	  return -1;
      }
  }
#endif

  return status;
}




//===================================================================================================
// The following methods are used for Access/Creation of the PinReferences used in the MSDI use model
//===================================================================================================

// -----------------------------------------------------------------------------
// Returns the number of PinReference used by this pattern object
// -----------------------------------------------------------------------------
int PatternLV::
GetNumPinReferences() const
{
  int num_pinrefs = 0;
  IntArray& PinReferenceIds = GetPinReferenceIdsSubObj();
  num_pinrefs = PinReferenceIds.LargestDefined() +1;
  
  return num_pinrefs;
}

// -----------------------------------------------------------------------------
// -----------------------------------------------------------------------------
UTL_ReferenceType PatternLV::
GetPinReferenceType(int index) const
{
  PatternLV* patlv = (PatternLV*)this;
  UTL_ReferenceType pinreftype = UTL_PAT_REF_Invalid;
  IntArray& PinReferenceIdTypes = GetPinReferenceIdTypesSubObj();
  pinreftype = (UTL_ReferenceType)PinReferenceIdTypes[index];

  return pinreftype;
 }


// -----------------------------------------------------------------------------
// Adds a PinReference to the Pattern object list.
// -----------------------------------------------------------------------------
int PatternLV::
AddPinReference(UTL_ReferenceType type, const char* name, EV_Pgid pgid, const char* pgid_pinlist) 
{
  int status = 0;

  if (Pattern_type.GetPatternContent() != UTL_LOGIC_PAT && Pattern_type.GetPatternContent() != UTL_USEQ_PAT) {
    PatternErrorObject* error_ptr = GetErrorPtr();
    if (error_ptr != NULL) {
      EV_String error_msgd;
      error_msgd.sprintf("%s. PinReferences are not supported for '%s' type pattern. They are only supported for pattern type: Logic, USeq", name, Pattern_type.GetPatternTypeName());
      error_ptr->SetErrorData(error_msgd);
      error_ptr->SetErrorType(EVP_Error_PinRefInvalidRef);
      error_ptr->DisplayErrorMsg(0);
    }
    return -1;
  }

  int num_pinrefs = GetNumPinReferences();

  PinReferenceId refid(name);
  int refidv = (int) refid;

  IntArray& PinReferenceIds = GetPinReferenceIdsSubObj();
  IntArray& PinReferenceIdTypes = GetPinReferenceIdTypesSubObj();
  IntArray& PinReferencePins = GetPinReferencePinsSubObj();
  ShmStringArray& PinReferencePinsString = GetPinReferencePinsStringSubObj();
  PinReferenceIds[num_pinrefs] = refid;
  PinReferenceIdTypes[num_pinrefs] = type;
  PinReferencePins[num_pinrefs] = (int)pgid;
  PinReferencePinsString.Submit(num_pinrefs, pgid_pinlist);
  SetFileDirtyBits(LV_PinReferencesDirty);
 
#if !defined(STAND_ALONE)
  if (type == UTL_PAT_REF_DSPSend) {
      SetDspSendDataDirty(true);
  }
#endif // !STAND_ALONE

  return status;
}

// -----------------------------------------------------------------------------
// Returns the PinReferenceType of the specified id.
// -----------------------------------------------------------------------------
UTL_ReferenceType PatternLV::
GetPinReferenceType(PinReferenceId pinrefid) const
{

  PatternLV* patlv = (PatternLV*)this;
  UTL_ReferenceType pinreftype = UTL_PAT_REF_Invalid;
  int num_pinrefs = GetNumPinReferences();
  int pinrefidv = (int)pinrefid;
  boolean found = FALSE;
  IntArray& PinReferenceIds = GetPinReferenceIdsSubObj();
  IntArray& PinReferenceIdTypes = GetPinReferenceIdTypesSubObj();
  for (int index = 0; index < num_pinrefs && found == FALSE; index++) {
      if (PinReferenceIds[index] == pinrefidv) {
          found = TRUE;
          pinreftype = (UTL_ReferenceType)PinReferenceIdTypes[index];
      }
  }

  return pinreftype;
}


// -----------------------------------------------------------------------------
// Returns the PinReferenceIndex of the specified id.
// -----------------------------------------------------------------------------
int PatternLV::
GetPinReferenceIndex(PinReferenceId pinrefid) const
{

  PatternLV* patlv = (PatternLV*)this;
  int pinrefindex = 0;
  int num_pinrefs = GetNumPinReferences();
  int pinrefidv = (int)pinrefid;
  boolean found = FALSE;
  IntArray& PinReferenceIds = GetPinReferenceIdsSubObj();
  for (int index = 0; index < num_pinrefs && found == FALSE; index++)	{
      if (PinReferenceIds[index] == pinrefidv) {
          found = TRUE;
          pinrefindex = index;
      }
  }

  return pinrefindex;
}

//-----------------------------------------------------------------------------
// Returns the PinReferenceId for the specified index.
//-----------------------------------------------------------------------------
int PatternLV::
GetPinReferenceId(int index) const
{ 
  int pin_refid = -1;
  PatternLV* patlv = (PatternLV*)this;
  IntArray& PinReferenceIds = GetPinReferenceIdsSubObj();
  pin_refid =  PinReferenceIds[index]; 

  return pin_refid;
}

// -----------------------------------------------------------------------------
// Returns the PinReference name for the specified index.
// -----------------------------------------------------------------------------
const char* PatternLV::
GetPinReferenceName(int index) const
{
  PatternLV* patlv = (PatternLV*)this;
  const char* pinrefname = NULL;
  IntArray& PinReferenceIds = GetPinReferenceIdsSubObj();
  int pinrefidv = PinReferenceIds[index];
  PinReferenceId pinrefid(pinrefidv);
  pinrefname =pinrefid.GetName();
  return pinrefname;
}

#if !defined(STAND_ALONE)
// -----------------------------------------------------------------------------
// Returns the PinReference name for the specified index.
// -----------------------------------------------------------------------------
const char* PatternLV::
GetPinReferencePins(int index) const
{
    const char* pinsString = NULL;
    ShmStringArray& PinReferencePinsString = GetPinReferencePinsStringSubObj();
    if ((index >= 0) && (index < PinReferencePinsString.GetSize())) {
        pinsString = PinReferencePinsString[index];
    }
    return (pinsString);
}


// -----------------------------------------------------------------------------
// Returns the a string for the type of the PinReference at the specified index.
// -----------------------------------------------------------------------------
const char* PatternLV::
GetPinReferenceTypeName(int index) const
{
  IntArray& PinReferenceIdTypes = GetPinReferenceIdTypesSubObj();
  return PatternLV::GetPinReferenceTypeNameByType((UTL_ReferenceType)(PinReferenceIdTypes[index]));
}



//-------------------------------------------------------------------------------------------------------
// Set the PinReference Ref name for the specified index. The return value 
// will be 0 if the index is valid (>=0 and < NumPinReferences), if the
// index is not valid -1 will be returned.
//-------------------------------------------------------------------------------------------------------
int PatternLV::
SetPinReferenceName(int index, const char* name)
{
  int status = 0;
  if (Pattern_type.GetPatternContent() != UTL_LOGIC_PAT && Pattern_type.GetPatternContent() != UTL_USEQ_PAT ) {
    PatternErrorObject* error_ptr = GetErrorPtr();
    if (error_ptr != NULL) {
      EV_String error_msgd;
      error_msgd.sprintf("%s. Pin Reference are not supported for '%s' type pattern. They are only supported for pattern type: Logic, Useq", name, Pattern_type.GetPatternTypeName());
      error_ptr->SetErrorData(error_msgd);
      error_ptr->SetErrorType(EVP_Error_PinRefInvalidRef);
      error_ptr->DisplayErrorMsg(0);
    }
    return -1;
  }
  SetPinReferenceConflictFlag(false);
  int num_pinrefs = GetNumPinReferences();
  if (index < 0 || index > num_pinrefs) return -1;
  PinReferenceId refid(name);
  int refidv = (int) refid;
  IntArray& PinReferenceIds = GetPinReferenceIdsSubObj();

  // Check to see if we already have a ref of this name.
  int pinref_index = PinReferenceIds.FindValue(refidv);
  if ((pinref_index != -1) && (pinref_index != index)) {
     PatternObjErrors errorCode = EVP_Error_DspRedefined;
     PatternErrorObject* error_ptr = GetErrorPtr();
     EV_String error_msgd;
     error_msgd.sprintf("Pin Reference '%s' has already been defined in this pattern. ", name);
     error_ptr->SetErrorData(error_msgd);
     error_ptr->SetErrorType(errorCode);
     error_ptr->DisplayErrorMsg(0);
     return -1;
  }

  int old_refid = PinReferenceIds[index];
  const char* old_name = NULL;
  if (old_refid >= 0)
    {
      PinReferenceId oldid(old_refid);
      old_name = oldid.GetName();
      ResolvePinReferenceChanges(old_name, name);
    }
  PinReferenceIds[index] = refidv;
  SetFileDirtyBits(LV_PinReferencesDirty);
  ChangeNotify((EVP_PatternLVStatus)(EVP_StaleWSUI | EVP_StalePinRefs), EVP_PatLVMarkDirty);
  return status;
}
 
//-------------------------------------------------------------------------------------------------------
// Set the PinReference Pins for the specified index. The return value 
// will be 0 if the index is valid (>=0 and < NumPinReferences), if the
// index is not valid -1 will be returned.
//-------------------------------------------------------------------------------------------------------
int PatternLV::
SetPinReferencePins(int index, const char* name)
{
  int status = 0;
  if (Pattern_type.GetPatternContent() != UTL_LOGIC_PAT && Pattern_type.GetPatternContent() != UTL_USEQ_PAT) {
    PatternErrorObject* error_ptr = GetErrorPtr();
    if (error_ptr != NULL) {
      EV_String error_msgd;
      error_msgd.sprintf("Pin Reference are not supported for '%s' type pattern. They are only supported for pattern type: Logic, USeq", Pattern_type.GetPatternTypeName());
      error_ptr->SetErrorData(error_msgd);
      error_ptr->SetErrorType(EVP_Error_PinRefInvalidRef);
      error_ptr->DisplayErrorMsg(0);
    }
    return -1;
  }
  SetPinReferenceConflictFlag(false);
  int num_pinrefs = GetNumPinReferences();
  if (index < 0 || index > num_pinrefs) return -1;

  Expr *ee = new(BASE_SHARED_SHMINFO) Expr ();
  ee -> FixType (EXPR_PIN);
  if (ee->Change(name) == FALSE)
    return -1;

  EV_Pgid pins = ee->GetPgid();
  int pgidv = (int) pins;
  IntArray& PinReferencePins = GetPinReferencePinsSubObj();
  ShmStringArray& PinReferencePinsString = GetPinReferencePinsStringSubObj();
  PinReferencePins[index]= pgidv;
  PinReferencePinsString.Submit(index, name);
  SetFileDirtyBits(LV_PinReferencesDirty);

  if ((UTL_ReferenceType)(GetPinReferenceIdTypesSubObj()[index]) == UTL_PAT_REF_DSPSend) {
      SetDspSendDataDirty(true);
  }

  ChangeNotify((EVP_PatternLVStatus)(EVP_StaleWSUI | EVP_StalePinRefs), EVP_PatLVMarkDirty);
  // Pin change needs to mark the patternlv dirty
  if (Flags.p.SourceLV) TranslateVector(LV_DspRefChange, 0);
  return status;
}

//-------------------------------------------------------------------------------------------------------
// Set the PinReference Ref type for the specified index. The return value 
// will be 0 if the index is valid (>=0 and < NumPinReferences), if the
// index is not valid -1 will be returned.
//-------------------------------------------------------------------------------------------------------
int PatternLV::
SetPinReferenceTypeName(int index, const char* reftype)
{
  int status = 0;
  if (Pattern_type.GetPatternContent() != UTL_LOGIC_PAT && Pattern_type.GetPatternContent() != UTL_USEQ_PAT) {
    PatternErrorObject* error_ptr = GetErrorPtr();
    if (error_ptr != NULL) {
      EV_String error_msgd;
      error_msgd.sprintf("Pin Reference are not supported for '%s' type pattern. They are only supported for pattern type: Logic, USeq", Pattern_type.GetPatternTypeName());
      error_ptr->SetErrorData(error_msgd);
      error_ptr->SetErrorType(EVP_Error_PinRefInvalidRef);
      error_ptr->DisplayErrorMsg(0);
    }
    return -1;
  }
  SetPinReferenceConflictFlag(false);
  UTL_ReferenceType pinreftype = UTL_PAT_REF_DSPSend;
  // if the type string was null or empty, clear the field by setting
  // a type of invalid. If there was a string, get the type enum for it
  if (reftype && strlen(reftype) > 0)
  {
      pinreftype = PatternLV::GetPinReferenceTypeByName(reftype);
      if (pinreftype ==  UTL_PAT_REF_Invalid) return -1; // string passed in was not a valid type, no change
  }

  int num_pinrefs = GetNumPinReferences();
  if (index < 0 || index > num_pinrefs) return -1;
  IntArray& PinReferenceIdTypes = GetPinReferenceIdTypesSubObj();
  int old_reftype = PinReferenceIdTypes[index];
  PinReferenceIdTypes[index] = pinreftype;
  SetFileDirtyBits(LV_PinReferencesDirty);
  ChangeNotify((EVP_PatternLVStatus)(EVP_StaleWSUI | EVP_StalePinRefs), EVP_PatLVMarkDirty);
  // Ref type needs to mark the patternlv dirty.
  if (Flags.p.SourceLV) TranslateVector(LV_DspRefChange, 0);
  return status;
}


//-------------------------------------------------------------------------------------------------------
// Delete the PinReference at the specified index. If the index is invalid, -1 will
// be returned, otherwise 0 will be returned.
//-------------------------------------------------------------------------------------------------------
int PatternLV::
DeletePinReference (int pinref_index)
{
  int status = 0;
  int num_pinrefs = GetNumPinReferences();
  if (pinref_index < 0 || pinref_index > num_pinrefs) return -1;

  IntArray& PinReferenceIds = GetPinReferenceIdsSubObj();
  IntArray& PinReferenceIdTypes = GetPinReferenceIdTypesSubObj();
  IntArray& PinReferencePins = GetPinReferencePinsSubObj();
  IntArray& PinReferenceConflicts = GetPinReferenceConflictsSubObj();
  ShmStringArray& PinReferencePinsString = GetPinReferencePinsStringSubObj();
  bool DspConflictFlag = GetPinReferenceConflictFlag();
  int old_refid = PinReferenceIds[pinref_index];
  const char* old_name = NULL;
  if (old_refid >= 0)
    {
      // remove the old dsp control vector data for this reference
      PinReferenceId oldid(old_refid);
      old_name = oldid.GetName();
      ResolvePinReferenceChanges(old_name, NULL);
    }
    
  if ((UTL_ReferenceType)(PinReferenceIdTypes[pinref_index]) == UTL_PAT_REF_DSPSend) {
      SetDspSendDataDirty(true);
  }


  PinReferenceIds.Squeeze(pinref_index);
  PinReferenceIdTypes.Squeeze(pinref_index);
  PinReferencePins.Squeeze(pinref_index);
  PinReferencePinsString.Squeeze(pinref_index);
  PinReferenceConflicts.Squeeze(pinref_index);
  SetFileDirtyBits(LV_PinReferencesDirty);
  ChangeNotify((EVP_PatternLVStatus)(EVP_StaleWSUI | EVP_StalePinRefs), EVP_PatLVMarkDirty);
  // Ref type needs to mark the patternlv dirty.
  if (Flags.p.SourceLV) TranslateVector(LV_DspRefChange, 0);

  return status;
}


//-------------------------------------------------------------------------------------------------------
// When a delete has taken place figure out if the delete was one of the conflicts.
// Check for more conflicts and if no more found then set the conflict flag back to false 
// for the pattern.
//-------------------------------------------------------------------------------------------------------
/* Not used now
void PatternLV::
ResolveConflictFlag ()
{
   bool found = FALSE;
   int num_pinrefs = GetNumPinReferences();
   IntArray& PinReferenceConflicts = GetPinReferenceConflictsSubObj();
   for (int j = 0; j < num_pinrefs || found; j++) {              
      if (PinReferenceConflicts[j] >= 0) 
         found = TRUE;  // found a conflict
   }
   if (!found) {  // conflicts are gone
      SetPinReferenceConflictFlag(false);
   }
}
*/

//----------------------------------------------------------------------------
// A Dsp Reference needs a name, type, and EV_Pgid to be considered qualified.
//----------------------------------------------------------------------------
bool PatternLV::
CheckFullyQualifiedDspRef(int local_index, int& pgidv, int& reftype)
{
   bool fullyQualified = false;
   IntArray& PinReferencePins = GetPinReferencePinsSubObj();
   pgidv = PinReferencePins[local_index];
   if (pgidv >= 0) {
      IntArray& PinReferenceIdTypes = GetPinReferenceIdTypesSubObj();
      reftype = PinReferenceIdTypes[local_index];
      if (reftype >= 0) {
         fullyQualified = TRUE; 
      }
   }
   return fullyQualified;
}

//----------------------------------------------------------------------------
// Try to add the dsp reference to the digital setup object storage contained 
// in the TestProg object.  If a conflict is seen then an error is reported.
//----------------------------------------------------------------------------
int PatternLV::
ResolveDspReferences(int namespace_id)
{
  int status = true;
  int num_pinrefs = GetNumPinReferences();

  SetPinReferenceConflictFlag(false);
  if (num_pinrefs > 0 ) { 
     IntArray& PinReferenceIds = GetPinReferenceIdsSubObj();
     IntArray& PinReferenceIdTypes = GetPinReferenceIdTypesSubObj();
     IntArray& PinReferencePins = GetPinReferencePinsSubObj();
     IntArray& PinReferenceConflicts = GetPinReferenceConflictsSubObj();
   
     PatternObjErrors errorCode = (PatternObjErrors) 0;
     for (int local_index = 0; local_index < num_pinrefs; local_index++) {
        int refidv = PinReferenceIds[local_index];
        PinReferenceId refId(refidv);
        if (refId.Valid()) {
           const char *pinrefname = refId.GetName();
           int pgidv = PinReferencePins[local_index];
           int reftype = PinReferenceIdTypes[local_index];
   
           // Check to see that the dsp reference is fully qualified.
           bool fullyQualified = CheckFullyQualifiedDspRef(local_index, pgidv, reftype);
           if (!fullyQualified) {
              status = false;
              errorCode = EVP_Error_DspIncompleteRef;
              PatternErrorObject* error_ptr = GetErrorPtr();
              //int total_len = strlen(pinrefname) + strlen(pinrefname) + sizeof("\nPin Reference '%s' must be fully specified.  This includes a reference type and a pin or list of pins.");
              EV_String pin_msg;
              if (pgidv == -1) {
                 pin_msg.sprintf( "This reference does not have an associated pin or pin list. ");
                 //total_len += strlen(pin_msg);
              } 
              EV_String ref_msg;
              if (reftype == -1) {
                 ref_msg.sprintf("This reference does not have a reference type.");
                 //total_len += strlen(ref_msg);
              }
              EV_String error_msgd; //  = new char[total_len + 1];
              if ((pgidv == -1) && (reftype == -1)) {
                 error_msgd.sprintf("Pin Reference '%s' must be fully specified. %s %s", pinrefname, pin_msg.getString(), ref_msg.getString());
              }
              else if (pgidv == -1) {
                 error_msgd.sprintf("Pin Reference '%s' must be fully specified. %s", pinrefname, pin_msg.getString());
              }
              else if (reftype == -1) {
                 error_msgd.sprintf("Pin Reference '%s' must be fully specified.  %s", pinrefname, ref_msg.getString());
              }
              error_ptr->SetErrorData(error_msgd);
              error_ptr->SetErrorType(errorCode);
              error_ptr->DisplayErrorMsg(0);
              PinReferenceConflicts[local_index] = (int)errorCode;
              SetPinReferenceConflictFlag(true);
           }
           else { 
              CharPtrArray errors;
              int refid = -1;
              errorCode = EV_CURTP->Stage2()->AddGlobalPinReference(pinrefname, reftype, pgidv, refid, namespace_id, errors);
              if ((int)errorCode > 0) {  // Problems with adding into global storage.
                 if (errors[refid] != NULL) {
                    PatternErrorObject* error_ptr = GetErrorPtr();
                    error_ptr->SetErrorData(errors[refid]);
                    error_ptr->SetErrorType(errorCode);
                    error_ptr->DisplayErrorMsg(0);
                    PinReferenceConflicts[local_index] = (int)errorCode;
                    SetPinReferenceConflictFlag(true);
                    status = false;
                 }
              }
           } //  fullyQualifed 
        } // refId.Valid()
     } // for  
  } // num_pinrefs > 0
  return status;
} // ResolvePinreferences


//-----------------------------------------------------------------------------
// Returns a merge list of pins that are used by the PinReferences for the
// specified ref type. The returned Pgid will be NIL Pgid, if there are no
// references of reftype in current Pattern. If there are one or more references
// of reftype, their Pins are merged in a temporary Pgid and returned.
//-----------------------------------------------------------------------------
EV_Pgid PatternLV::
GetPinReferencePins(UTL_ReferenceType reftype)
{

  EV_Pgid refpins;
  PatternLV* patlv = (PatternLV*)this;
  int num_pin_refs = GetNumPinReferences();
  bool allocate_pgid  = true;

  IntArray& PinReferenceIdTypes = GetPinReferenceIdTypesSubObj();
  IntArray& PinReferencePins = GetPinReferencePinsSubObj();
  for (int ref_index = 0; ref_index < num_pin_refs; ref_index++) {
      if (PinReferenceIdTypes[ref_index] == reftype)  {
          EV_Pgid lrefpins = PinReferencePins[ref_index];
          if (allocate_pgid == true) {
              // allocate the temp. Pgid, before filling it up (only for 1st valid reference)
              allocate_pgid = false;
              refpins = EV_CURTP -> ev_GetCachedPgid ();
          }
          refpins += lrefpins;
      }
  }
  
  return refpins;
}


//-----------------------------------------------------------------------------
// Returns a pgid that contains all the DspSend pins that are used by this patterns.
//-----------------------------------------------------------------------------
EV_Pgid PatternLV::
GetDspSendPins()
{
    EV_Pgid sendPins;
    PatternLV* patlv = (PatternLV*)this;
    if (Flags.p.DspSendDirtyFlag) {
	EV_Pgid dsp_pins = GetPinReferencePins(UTL_PAT_REF_DSPSend);
	SetDspSendPins(dsp_pins);
    }
    sendPins = GetDspSendPinsSubObj();
    return sendPins;
}

#endif // !defined(STAND_ALONE)

//-----------------------------------------------------------------------------
// Returns the PinReferencePgid name for the specified index.
//-----------------------------------------------------------------------------
int PatternLV::
GetPinReferencePgid(int index) const
{ 
  PatternLV* patlv = (PatternLV*)this;
  IntArray& PinReferencePins = GetPinReferencePinsSubObj();
  return PinReferencePins[index]; 
}



#if defined (STAND_ALONE)

static const char* trigger_instr_list = NULL;
static int trigger_instr_index =0;
static int current_trigger_index =0;

//-------------------------------------------------------------------------------------------------------
// initialize the header to parse the trigger data string.
//-------------------------------------------------------------------------------------------------------
void PatternLV::
InitializeTriggerParsing(const char* triggers_data)
{
  trigger_instr_list = triggers_data;
  trigger_instr_index = 0;
  current_trigger_index = 0;
}
        
//-------------------------------------------------------------------------------------------------------
// Returns the Trigger instruction string for the next trigger instruction found
// in the trigger_data. The trigger data is a comma separated list with TRIG, RESYNC
// or "," for each TriggerName contained in the SignalHeader. This method will return
// NULL when the end of the list is found, otherwise it will return the trigger instruction
// in the form or (EVTRIG or EVINIT) TriggerRefName. The returned status will be 
// 0 on success and non zero if there was a parse error.
//-------------------------------------------------------------------------------------------------------
const char* PatternLV::
GetNextTrigInstr(int& status)
{
  status = 0;
  char* trigger_cmd = NULL;
  int len = strlen(trigger_instr_list) +1;
  char* temp_word = new char[len];
  while (trigger_cmd == NULL && trigger_instr_list[trigger_instr_index] != '\0' && status == 0)
    {
      while (isspace(trigger_instr_list[trigger_instr_index])) trigger_instr_index++;
      int start_index = trigger_instr_index;
      while (isalpha(trigger_instr_list[trigger_instr_index]) || trigger_instr_list[trigger_instr_index] == '_') trigger_instr_index++;
      strcpy (temp_word, trigger_instr_list);
      char* trigger_str = &temp_word[start_index];
      temp_word[trigger_instr_index] = '\0';
      int trigger_str_len = strlen(trigger_str);
      if (trigger_str_len > 0 && strcmp(trigger_str, EVi_TRIG_UI_NAME) == 0 || strcmp(trigger_str, EVi_RESYNC_UI_NAME) == 0)
	{
	  TriggerRefId trigrefid = GetTriggerRefId (current_trigger_index);
	  const char* trigger_ref = trigrefid.GetName();
	  if (trigger_ref != NULL)
	    {
	      int trigger_cmd_len = 15 + strlen(trigger_ref);
	      trigger_cmd = new char[trigger_cmd_len];
	      if (trigger_str[0] == 'T')
		sprintf (trigger_cmd, "EVTRIG %s", trigger_ref);
	      else
		sprintf (trigger_cmd, "EVINIT %s", trigger_ref);
	    }
	}
      else
	{
	  // not TRIG or RESYNC look for comma
	  while (isspace(trigger_instr_list[trigger_instr_index])) trigger_instr_index++;
	  if (trigger_instr_list[trigger_instr_index] == ',' && trigger_str_len == 0)
	    {
	      current_trigger_index++;
	      trigger_instr_index++;
	    }
	  else
	    if ((trigger_instr_list[start_index] != '\0') && (trigger_str_len > 0))
	      {
		PatternErrorObject *error_ptr = GetErrorPtr();
		if (error_ptr != NULL)
		  {
		    error_ptr->SetErrorType(EVP_Error_InvalidTriggerInst);
		    error_ptr->SetErrorData(&trigger_instr_list[start_index]);   // report the vector string to the error obj
		  }
		status = -1;
	      }
	}
    }

  delete [] temp_word;
  return trigger_cmd;
}

//-------------------------------------------------------------------------------------------------------
// Done parsing the TriggerRef instruction, returns 0 if TriggerParsing completed
// without error.
//-------------------------------------------------------------------------------------------------------
void PatternLV::
TriggerRefParsingComplete()
{
  trigger_instr_list = NULL;
  trigger_instr_index = 0;
  current_trigger_index = 0;
}



//-------------------------------------------------------------------------------------------------------
// Parse the Trigger Instructions at Compile Time. This will take a string in the
// format of "TRIG,,INIT" and compile the individual EVTRIG or EVINIT instructions
// to add them to the overall micro-instruction
//-------------------------------------------------------------------------------------------------------
int PatternLV::
ParseTriggers (int vector_offset,
	       WSVectorDataStorage* ws_ptr,
	       EVO_SignalHeader* sh,
	       int micro_id,
	       const char* trigger_string)
{
  if (GetTriggerInstr().empty()) return 0;

  PatternErrorObject * error_ptr = GetErrorPtr();
  if(NULL != error_ptr)
    {
      error_ptr->SetErrorData(GetName());
      error_ptr->SetErrorLocation(TriggerInstrLine);
    }

  MicroInstParser* micro_parser = GetMicroInstParser();

  InitializeTriggerParsing(trigger_string);
  const char* trig_micro_instr = NULL;
  int status = 0;
  micro_parser->InitTriggerParse();

  // parse the Trigger string to get the Trigger/Sync instructions
  while ((trig_micro_instr = GetNextTrigInstr(status)) && status == 0)
    {
      // FALSE -> do not initialie trigger used bits.
      boolean ok = micro_parser->Parse(trig_micro_instr, FALSE);
      if (!ok)
	  // error parsing the trigger instruction, abort parsing loop
	  status = -1;
      delete[] trig_micro_instr;
    }

  TriggerRefParsingComplete();
  if (status == 0)
    {
        Int2dArray& SyncRefUsages = GetSyncRefUsagesSubObj();
        if (micro_parser->ContainsTrigger()) {
            VBitArray trigused = micro_parser->GetTrigUsed();
            VBitIterator bit_iterator(trigused);
            while (bit_iterator.Next()) {
                int syncrefid = bit_iterator.GetBitNumber();
                IntArray& trig_locs = SyncRefUsages[syncrefid];
                trig_locs[trig_locs.LargestDefined()+1] = vector_offset;
            }
        }
        if(micro_parser->ContainsTriggerInit()) {
            VBitArray initused = micro_parser->GetInitUsed();
            VBitIterator bit_iterator(initused);
            while (bit_iterator.Next()) {
                int syncrefid = bit_iterator.GetBitNumber();
                IntArray& init_locs = SyncRefUsages[syncrefid];
                init_locs[init_locs.LargestDefined()+1] = vector_offset;
            }
        }

      // get a pointer to the MicroInstruction Table
      if (!Flags.p.MicroInstTableUsed)
        {
	  Flags.p.MicroInstTableUsed = TRUE;
	  MicroInstDataPtr   = new MicroInstTable(); // create the micro instruction table
        }
      MicroInstTable* micro_inst_table = MicroInstDataPtr.dref();


      const char* orig_micro_instr = NULL;
      int orig_micro_instr_len = 0;
      micro_instr_id mid;
      if (micro_id != -1)

	mid.data = micro_id;
      else
	{
	  mid.id.inst_id	= MICRO_ID_NOP; // default the instruction to NOP
	  mid.id.is_const = 0;
	  mid.id.repeat_count	= 0;
	}
      if (mid.id.inst_id < MICRO_ID_LAST)
	{

	  // micro is other or rpt with other, get the string from the MicroInstTable
	  EVD_StateDataId microinstid(mid.id.inst_id);
	  orig_micro_instr =  micro_inst_table->GetMicroInstData (microinstid);
	  if (orig_micro_instr != NULL)
	    orig_micro_instr_len = strlen(orig_micro_instr);
	}
      else
	{
	  // micro instuction is NOP or some type of rpt
	  if (mid.id.inst_id != MICRO_ID_NOP)
	    {
	      orig_micro_instr = GetMicroInst(vector_offset);
	      if (orig_micro_instr != NULL)
		orig_micro_instr_len = strlen(orig_micro_instr);
	    }
	}

      int trig_str_len = 0;
      const char* trig_instr_string = micro_parser->GetTriggerSyncInstrs();
      if (trig_instr_string != NULL)
	// update the micro-instruction table with the new micro instruction string.
	trig_str_len = strlen(trig_instr_string);

      int new_instr_len = orig_micro_instr_len + trig_str_len + 5;
      char *new_instr = (char *)alloca(new_instr_len);
      new_instr[0] = '\0';

      if (orig_micro_instr != NULL)
	{

	  strcat(new_instr, orig_micro_instr);
	  strcat(new_instr, ", ");

	  // remove the orig_micro_instr from the table
	  bool removed = micro_inst_table->RemoveMicroInst(orig_micro_instr);
	  if (removed) {
	      // force the micro-instruction cache to be recreated for this pattern.
	      SetRemoveMicroCacheFlag(true);
	  }
	}

      if (trig_instr_string != NULL)
	strcat (new_instr, trig_instr_string);

      // get new micro-instruction id
      mid.id.inst_id = micro_inst_table->AddMicroInst(new_instr);

      // update the workspace with the new id.
      status = ws_ptr->SetMicroInstId(vector_offset, mid.data);

      // get the complete micro instruction (micro + trigger).
      CurrentMicroInstr = (char*)micro_inst_table->GetMicroInstData(mid.id.inst_id);

      delete[] trig_instr_string;
    }

  return status;
}


#endif // !defined (STAND_ALONE)



// -----------a------------------------------------------------------------------
// Returns the Trigger instruction for the specified vector and trigger ref index.
// The trigref_index is in terms of the pattern index. In this case the instruction
// will be NULL is the trigref_index represents a trigger ref that is not valid
// in the signal header for this vector.
// -----------------------------------------------------------------------------
const char* PatternLV::
GetTriggerInst (int vector_offset, TriggerRefId trigrefid)
{

  const char* trigger_inst = NULL;
  boolean contains_trigger = FALSE;
  // get the trigger part of the micro-instruction an parse it.
  // FALSE -> not parsing a trigger instruction, using Init for get don't set TriggerInstr
  int status = InitReferenceParseInternal(vector_offset);
  if (status == 0)
    {
      MicroInstParser* micro_parser = MicroInstParserArray[Pattern_type.GetPatternContent()];
      int trefidv = (int)trigrefid;
      trigger_inst = micro_parser->GetTriggerInst(trefidv);
    }

  return trigger_inst;
}

void PatternLV::
AddSyncRefUsage (int syncrefid, int vector_offset)
{
  Int2dArray& SyncRefUsages = GetSyncRefUsagesSubObj();
  IntArray& sync_ref_counts = SyncRefUsages[syncrefid];
  if (sync_ref_counts.FindValue(vector_offset) == -1){
    sync_ref_counts[sync_ref_counts.LargestDefined() +1] = vector_offset;
    SetFileDirtyBits(LV_SyncRefUsagesDirty);
  }
}

void PatternLV::
RemoveSyncRefUsage (int syncrefid, int vector_offset)
{
  Int2dArray& SyncRefUsages = GetSyncRefUsagesSubObj();
  IntArray& sync_ref_counts = SyncRefUsages[syncrefid];
  int index = sync_ref_counts.FindValue(vector_offset);
  if (index >= 0){
     sync_ref_counts.Squeeze(index);
     SetFileDirtyBits(LV_SyncRefUsagesDirty);
  }
}

// -----------------------------------------------------------------------------
// Returns the PinReference instruction for the specified vector and PinReferenceId.
// If the index is not valid/ the return value will be NULL.
// -----------------------------------------------------------------------------
const char* PatternLV::
GetPinReferenceInst (int vec, PinReferenceId pinref_id)
 {
   int pinrefidv = (int)pinref_id;
   IntArray& PinReferenceIds = GetPinReferenceIdsSubObj();
   int pinref_index = PinReferenceIds.FindValue(pinrefidv);
   if (pinref_index == -1) return NULL;

   return  GetPinReferenceInst(vec, pinref_index);
 }



// -----------------------------------------------------------------------------
// Returns the PinReference instruction for the specified vector and dsp control ref index.
// If the index is not valid/ the return value will be NULL.
// -----------------------------------------------------------------------------
 const char* PatternLV::
GetPinReferenceInst (int vec, int pinref_index)
{

  const char* pinref_inst = NULL;

  IntArray& PinReferenceIds = GetPinReferenceIdsSubObj();
  int refidv = PinReferenceIds[pinref_index];
  PinReferenceId refid(refidv);

  // get the trigger part of the micro-instruction an parse it.
  // FALSE -> not parsing a trigger instruction, using Init for get don't set TriggerInstr
  int status = InitReferenceParseInternal(vec);
  if (status == 0)
    {
      MicroInstParser* micro_parser = MicroInstParserArray[Pattern_type.GetPatternContent()];
      pinref_inst = micro_parser->GetPinReferenceInst(refidv);
    }

  return pinref_inst;
}



// -----------------------------------------------------------------------------
// This method gets the micro instruction for the specified vector (including
// trigger and dsp control info), and parses it if it contains triggers/dsp control. 
// The return status will be 0 if there were no errors, and non zero if errors. 
// -----------------------------------------------------------------------------int PatternLV::
int PatternLV::
InitReferenceParseInternal(int vector_offset)
{
  GetTriggerInstr().clear();
  int status = 0;

  MicroInstParser* micro_parser = GetMicroInstParser();
  micro_parser->InitTriggerParse();
  micro_parser->InitPinReferenceParse();

  const char* micro_str = GetMicroInst(vector_offset, FALSE);
  if (micro_str == NULL) return 0;

  // use the TriggerInstr data member to temporarily store the original
  // micro-instruction string from the micro-instruction table.
    GetTriggerInstr() = micro_str;

  boolean ok = micro_parser->Parse(micro_str);
  if (ok == FALSE)
    status = -1;

  return status;
}

// -----------------------------------------------------------------------------
// This is used to begin an incremental compile for the trigger refs on a vector.
// This method is called before the SetTriggerInst method is called. After calling
// this method call SetTriggerInst for each of the triggers that changed, then call
// TriggerParseComplete.
// -----------------------------------------------------------------------------
void PatternLV::
InitReferenceParse(int vector_offset)
{
  int status = InitReferenceParseInternal(vector_offset);
}




// -----------------------------------------------------------------------------
// Incrementally compile a trigger ref for the specified vector. The trigref_index
// is in terms of the Pattern (ie., the index into the TriggerRefList section
// of the PatternLV object. The instruction is "TRIG/SYNC/NOP" or NULL.The
// instruction is "TRIG/SYNC/NOP" or NULL. The return status will be 0 if there
// were no errors, and non-zero if there are errors.
// -----------------------------------------------------------------------------
int PatternLV::
SetTriggerInst (int vector_offset, TriggerRefId trigrefid, const char* instr)
{
  int status = 0;
  const char* trigger_ref_name = trigrefid.GetName();


  int trigrefval = (int) trigrefid;
  MicroInstParser* micro_parser = MicroInstParserArray[Pattern_type.GetPatternContent()];


  // clear the trigused bit for this TriggerRef
  micro_parser->SetTriggerIdUsed(trigrefval, FALSE);
  // clear the syncused bit for this TriggerRef
  micro_parser->SetTriggerInitIdUsed(trigrefval, FALSE);

  if (instr != NULL)
    {
      // create the micro instruction to parse the trigger instr
      int inst_len  = strlen(instr);

      bool opened_ws = FALSE;
      WSVectorDataStorage* ws_ptr	= GetWSPtr(opened_ws, TRUE);  // create removable WS if not already open
      if (ws_ptr == NULL)
	return -1;

      // get the SignalHeader and check to see if it contains th
      // trigger ref id that is being modfied
      int vectoridv     = ws_ptr->GetIdNumber(vector_offset);
      if (vectoridv == -1)
	return -1;

#if !defined (STAND_ALONE)

      const IntArray* ltog_vectorids = GetLtoGVectorIds();
      vectoridv = (*ltog_vectorids)[vectoridv];

#endif // !defined (STAND_ALONE)

      EVP_VectorID vector_id(vectoridv);
      EV_HeaderId shid = vector_id.GetHeaderID();
      EVO_SignalHeader* sh = shid.GetHeader();
      if (sh == NULL) return -1;

      // check to see if this trigger ref id is contained in this signal header.
      if (GetTriggerRefIndex(trigrefid) == -1 )
	// can not change the trigger, it is not valid on this vector.
	return -1;

      int trigger_ref_len = (trigger_ref_name != NULL) ? strlen(trigger_ref_name) : 0;
      char *micro_str = (char *)alloca(trigger_ref_len + inst_len + 4);  // +1 for \0
      sprintf (micro_str, "EV%s %s", instr, trigger_ref_name);

      // FALSE -> do not initialie trigger used bits.
      boolean ok = micro_parser->Parse(micro_str, FALSE);
      if (ok == FALSE)
	{
	  status = -1;
	}


#if !defined (STAND_ALONE)

      if (status == 0 && GetGenericPatternFlag())
	// the pattern needs to be retranslated (split could change, mark everything dirty)
	ChangeNotify(EVP_PatternStale, EVP_PatLVMarkDirty);

#endif // !defined (STAND_ALONE)
      
    }

  return status;
}


// -----------------------------------------------------------------------------
// Incrementally compile a dsp control ref for the specified vector. 
// The instruction is "START/NEXT/HOLD/ALIGN/NOP  or NULL. The
//
// -----------------------------------------------------------------------------
int PatternLV::
SetPinReferenceInst (int vector_offset, PinReferenceId refid, const char* instr)
{
  int status = 0;
  int refidv = (int)refid;
  MicroInstParser* micro_parser = MicroInstParserArray[Pattern_type.GetPatternContent()];

  // clear the dsp control bitst for this dsp control ref
  micro_parser->SetStartIdUsed(refidv, FALSE);
  micro_parser->SetNextIdUsed(refidv, FALSE);
  micro_parser->SetHoldIdUsed(refidv, FALSE);
  micro_parser->SetAlignIdUsed(refidv, FALSE);

  if (instr != NULL)
    {
      // create the micro instruction to parse the trigger instr
      int inst_len  = strlen(instr);

      const char* ref_name = refid.GetName();
      if (ref_name != NULL)
	{
	  int ref_len = (ref_name != NULL) ? strlen(ref_name) : 0;
	  char *micro_str = (char *)alloca(ref_len + inst_len + 3);
	  if (instr[0] != 'I')
	    sprintf (micro_str, "%s %s", instr, ref_name);
	  else
	    sprintf (micro_str, "INIT %s", &instr[1]);

	  // FALSE -> do not initialie trigger used bits.
	  boolean ok = micro_parser->Parse(micro_str, FALSE);
	  if (ok == FALSE)
	    {
	      status = -1;
	    }


	  // check for valid Pinref type for DSP Send
	  if (micro_parser->ContainsStart()) {
	  // make sure the Pinref Type is not SendRef (start can not be used for DSP Send);

	    EV_String errstring;
	    status = micro_parser->ValidStartPinRefType((const PatternLV*)this, errstring);
	    if (status != 0)
	      {
		// the Pinref was not valid for the start micro-instruction, display an error message.
		PatternErrorObject* error_ptr = GetErrorPtr();
		if (error_ptr != NULL)
		  {
		    error_ptr->SetErrorData(errstring.getString());
		    error_ptr->SetErrorLocation(vector_offset);
		    error_ptr->SetErrorType(EVP_Error_InvalidStartMicro);
		  }
		
		micro_parser->SetStartIdUsed(refidv, FALSE);
	      }
	  }
	}
      else
	status = -1;
    }

  return status;
}

// -----------------------------------------------------------------------------
// Incrementally compile a dsp control ref for the specified vector. 
// The instruction is "START/NEXT/HOLD/BEGIN/END/NOP  or NULL. The
// return status will be 0 if there were no errors, and non-zero if there are 
// errors.
// Eventually this needs to be ripped out and a combination of Generic and Tester 
// specific checks need  to be available through the micro instruction parser.
// -----------------------------------------------------------------------------
int PatternLV::
SetPinReferenceInst (int vec, int pinref_index, const char* instr)
{
    /*
      UDIG HELP- need to either check this at translation time, or come up with an
                 interface to do tester specific checks at edit time. This is not
                 the right way to do this check.

  if (instr != NULL) {
     // Don't let the user continue if the instruction isn't supported
     // on the tester.  Let the pattern tool tell the user it isn't supported.
     EVP_DigitalId dig_type("D96");
     if ((int)dig_type == (int)(Pattern_type.GetDigitalType())) {
        if (strcmp(instr, "NEXT") != 0) { 
           return -1;
        }
     }
  }
    */
  
  IntArray& PinReferenceIds = GetPinReferenceIdsSubObj();
  int refidv = PinReferenceIds[pinref_index];
  PinReferenceId refid(refidv);
  return SetPinReferenceInst(vec, refid, instr);
}



// -----------------------------------------------------------------------------
// Completew[] the incremental compile of the trigger/dsp constrol refs for the specified vector.
// -----------------------------------------------------------------------------
void PatternLV::
ReferenceParseComplete(int vector_offset)
{
#if !defined(STAND_ALONE)
  MakeWSPermanent();
#endif // !defined(STAND_ALONE)

  // Get the trigger instructions from the micro-instruction parser and
  // combine them with the normal micro-instructions. Then update the
  // micro-instruction id and table with the new values.

  MicroInstParser* micro_parser = MicroInstParserArray[Pattern_type.GetPatternContent()];
  const char* extra_instr_string = micro_parser->GetExtraInstructions();
  int extra_instr_len = (extra_instr_string != NULL) ? strlen(extra_instr_string) : 0;

  EVO_TIPattern* tipat = GetParentObj();
  tipat->SetPatGenCheckType(EVP_PatGenCheckNeeded);

  // get a pointer to the MicroInstruction Table
  if (!Flags.p.MicroInstTableUsed)
    {
      Flags.p.MicroInstTableUsed = TRUE;
#if !defined(STAND_ALONE)
      MicroInstDataPtr   = new(BASE_SHMINFO) MicroInstTable(); // create the micro instruction table
#else
      MicroInstDataPtr   = new MicroInstTable(); // create the micro instruction table

#endif // !defined(STAND_ALONE)
    }
  MicroInstTable* micro_inst_table = MicroInstDataPtr.dref();

  int trigger_start = -1;
  const char* micro_only = NULL;
  int micro_only_len = 0;
  std::string orig_inst;
  if (!GetTriggerInstr().empty())
    {
      orig_inst = GetTriggerInstr();
      micro_only = micro_parser->RemoveTriggerInsts(GetTriggerInstr().c_str());
      micro_only = micro_parser->RemovePinReferenceInsts(micro_only);
      if (micro_only != NULL)
	{
	  micro_only_len = strlen(micro_only);
          int empty_strng = TRUE;
	  for (int mi =0; mi < micro_only_len && empty_strng; mi++) 
	    if (isspace(micro_only[mi]) == FALSE)
	      empty_strng = FALSE;
	  if (empty_strng)
	    micro_only_len = 0;
	}
      else
	micro_only_len = 0;

    }


  char* total_instr = (char*) alloca(micro_only_len + extra_instr_len +4);
  total_instr[0] = '\0';
  if (micro_only_len > 0)
    {
      strcat(total_instr, micro_only);
      if (extra_instr_len > 0)
	strcat(total_instr, ", ");
    }

  if (extra_instr_len > 0)
    strcat(total_instr, extra_instr_string);


  bool opened_ws = FALSE;
  WSVectorDataStorage* ws_ptr	= GetWSPtr(opened_ws, TRUE);  // create removable WS if not already open
  if (ws_ptr == NULL)
    return;


  boolean remove_old_inst = FALSE;
  // remove the old micro_instruction from the micro-instruction table
  if (!GetTriggerInstr().empty() && strcmp (GetTriggerInstr().c_str(), total_instr) != 0)
    remove_old_inst = TRUE;


  if (remove_old_inst) {
      // do not remove the instruction if there were no Trigger or Dsp instructions
      bool removed = micro_inst_table->RemoveMicroInst(GetTriggerInstr().c_str());
      if (removed) {
	  // force the micro-instruction cache to be recreated for this pattern.
	  SetRemoveMicroCacheFlag(true);
      }
  }

  GetTriggerInstr().clear();


#if !defined(STAND_ALONE)
  if (opened_ws)
    {
      // This method does not use any of the virtual arrays, only cleanup if the
      // workspace was created by this method.
      CleanupVectorData();
    }
#endif // !defined(STAND_ALONE)


  int id = ws_ptr->GetMicroInstId(vector_offset);

  micro_instr_id mid;
  mid.data = id;

  // get new micro-instruction id
  if (total_instr[0] != '\0')
    {
      // combined instruction contains micro/trigger info
      if (orig_inst.empty() || remove_old_inst)
	// original either was a nop or was different than new combined instruction
	// need to add the new instruction to the MicroInstrTable.
	mid.id.inst_id = micro_inst_table->AddMicroInst(total_instr);
    }
  else
    mid.id.inst_id = MICRO_ID_NOP;   // default the instruction to NOP

  SetFileDirtyBits(LV_MicroInstTableDirty);

  // update the workspace with the new id.
  int status = ws_ptr->SetMicroInstId(vector_offset, mid.data);

#if !defined(STAND_ALONE)
  ChangeNotify((EVP_PatternLVStatus)(EVP_StaleWSUI | EVP_StalePinRefs), EVP_PatLVMarkDirty);

  if (Flags.p.SourceLV) TranslateVector(LV_DspRefChange, vector_offset);
  
#endif // !defined(STAND_ALONE)

}



/****************************************************************************/
/*                                                                          */
/****************************************************************************/
int PatternLV::
AddBlockToFile()
{
    if (Pattern_type.GetDataRatio() == EVP_ExecuteSource) {
        EVO_TIPattern* pat = (EVO_TIPattern*)TIPatternPtr.dref();
        if (pat == NULL) return -1;

        EVP_PatternGroup* domain_pins_pg_ptr = GetPGDomainPinsPtr();
        if (domain_pins_pg_ptr == NULL) return -1;

        int domain_index = domain_pins_pg_ptr->GetDomainIndex(GetDomainId());
        std::vector<unsigned int> UniqueSortedDataRatios = domain_pins_pg_ptr->GetDataRatios(domain_index);
        int num_data_ratios = UniqueSortedDataRatios.size();
        if (num_data_ratios <= 0) return -1;

        bool data_ratio_1_processed = false;
        for (int data_ratio_index = 0; ((data_ratio_index < num_data_ratios) || (data_ratio_1_processed == false)); ++data_ratio_index) {
            int data_ratio = (data_ratio_index < num_data_ratios) ? UniqueSortedDataRatios[data_ratio_index] : 1;
            if (data_ratio <= 0) return -1;
            if (data_ratio == 1) data_ratio_1_processed = true;

            WSVectorDataStorage* ratio_ws_ptr = GetDataRatioWSPtr(data_ratio);
            if (ratio_ws_ptr == NULL) return -1;

            // get the pointer to the PatternWS sub TOC
            EVf_FlexToc* cache_ws_toc = GetCacheWSToc(data_ratio);
            if (cache_ws_toc == NULL) return -1;

            // update the file, create all data
            if (ratio_ws_ptr->UpdateFile(cache_ws_toc, &GetLabelTable(), TRUE) != 0) return -1;
        }
    }
    else {
        bool opened_ws = FALSE;
        WSVectorDataStorage* ws_ptr = GetWSPtr(opened_ws);
        if (ws_ptr == NULL) return -1;

        int data_ratio = 0;
        EVf_FlexToc* cache_ws_toc = GetCacheWSToc(data_ratio);
        if (cache_ws_toc == NULL) return -1;

        // update file block data only
        if (ws_ptr->UpdateFile(cache_ws_toc, &GetLabelTable(), FALSE) != 0) return -1;
    }
    return 0;
}

//---------------------------------------------------------------------------------
//---------------------------------------------------------------------------------
int PatternLV::
EndVectorData(int vector_offset)
   
{
  return EndVectorData(vector_offset, vector_data.GetArray());
}

//-------------------------------------------------------------------------------------------------------
// Write the scan chains for the current vector (ScanData) to the workspace.
//-------------------------------------------------------------------------------------------------------
void PatternLV::
WriteScanChainsToWS(int vector_offset, WSVectorDataStorage* ws_ptr, EVO_SignalHeader* sh, int num_mulitdata_elements)
{
  int num_signals	= sh->GetNumSignals();
  int header_id = (int)sh->GetHeaderId();
  
  if (work_space_mode == EV_WS_SEQUENTIAL)
  {
    IntArray& NumScanVectors = GetNumScanVectorsSubObj();
    NumScanVectors[header_id]++;
  }

  EVP_ScanSupportData* scanSubObj = GetScanSupportData();
  if (scanSubObj == NULL) return;  

  bool opened_ws = FALSE;
  WSVectorDataStorage* scan_ws_ptr = GetScanWSPtr(opened_ws);
  if (scan_ws_ptr == NULL)
    {
      PatternErrorObject* error_ptr = GetErrorPtr();
      if (error_ptr != NULL)
	error_ptr->SetErrorType(EVP_Error_EndVectorDataNoWS);
      return;
    }

  int scanBlock = 0;
  int entryIndex = 0;

#if !defined(STAND_ALONE)
  if (work_space_mode == EV_WS_RANDOM) {
  // read the ScanDefinitionRec for this scan chain in the normal workspace.
      int block_num = ws_ptr->GetLocatorArrayIndex(vector_offset);
      int scan_def_index = ws_ptr->GetScanDefinitionIndex(vector_offset);
      WSScanDefinition& scanDef = ws_ptr->GetScanDefintion(block_num, scan_def_index);
      scanBlock = scanDef.ScanBlock;
      entryIndex = scanDef.ScanBlockEntryIndex;
  }
#endif // !defined(STAND_ALONE)
  

  // store the scan chain data in the scan workspace
  EV_Pgid scanPins  = sh->GetSignalPins();
  bool status = scan_ws_ptr->SetScanData(scanPins, MultiAliasData, num_mulitdata_elements, scanBlock, entryIndex);

  if (work_space_mode == EV_WS_SEQUENTIAL) {
      // update the ScanDefinitionRec for this scan chain in the normal workspace.
      int block_num = ws_ptr->GetLocatorArrayIndex(vector_offset);
      int scan_def_index = ws_ptr->GetScanDefinitionIndex();
      WSScanDefinition& scanDef = ws_ptr->GetScanDefintion(block_num);
      scanDef.ScanChainLength = num_mulitdata_elements;
      scanDef.ScanBlock = scanBlock;
      scanDef.ScanBlockEntryIndex = entryIndex;
      
      // update the ScanOffsets array in the normal workspace
      int64 scanOffsetdata = WS_VEC_TYPE_SCAN | CurrentBackgroundIndex << WS_BACKGROUND_SHIFT | scan_def_index;
      ws_ptr->SetScanOffsetData(vec_offset, scanOffsetdata);
  }

}





//---------------------------------------------------------------------------------
// Outputs compiled data to the WorkSpace ( and flex file) and udpates the
// pattern count (normal mode pattern)
//---------------------------------------------------------------------------------
int PatternLV::
EndVectorData(int vector_offset,
	      int16* vec_data,
	      int  translate_vector)

{
  int status	= 0;
  // set the global vec_offset data member
  vec_offset = vector_offset;

  bool opened_ws = FALSE;
#if !defined (STAND_ALONE)
  UTL_TranslationType translation_type;
#endif
  WSVectorDataStorage* ws_ptr	= GetWSPtr(opened_ws);
  if (ws_ptr == NULL)
    {
      PatternErrorObject* error_ptr = GetErrorPtr();
      if (error_ptr != NULL)
	error_ptr->SetErrorType(EVP_Error_EndVectorDataNoWS);
      return -1;
    }

  int vectoridv = -1;
  int lvectoridv = -1;
#if !defined (STAND_ALONE)
  vectoridv = (int)VectorIDdata;
  lvectoridv = GetLVectorId(VectorIDdata);

#else
  vectoridv = VectorIDdata.GetIdIndex();
  lvectoridv = vectoridv;
#endif // !defined (STAND_ALONE)

  int num_pins = vector_data.GetSize();

    {
      // the pattern is a Normal Mode pattern, get the micro-instruction and
      // update the PatternCount (if MultiState/MuxMode, ConvertMultiStateMuxVectors
      // will do this.
      int repeat_count = 1;
      micro_instr_id micro_inst_id;
      int micro_id = ws_ptr->GetMicroInstId(vec_offset);
      micro_inst_id.data = micro_id;
      repeat_count = GetMicroIdRptCount(this, micro_inst_id);

#if (STAND_ALONE)
      if (!GetTriggerInstr().empty())
	{
	  EV_HeaderId header_id = GetDefaultHeaderId();
	  EVO_SignalHeader* sh = header_id.GetHeader();
	  status = ParseTriggers (vector_offset, ws_ptr, sh, micro_id, GetTriggerInstr().c_str());
	  GetTriggerInstr().clear();
	  if (status != 0)
	    {
	      return status;
	    }
	}
#endif // (STAND_ALONE)

      if (Flags.p.VectorContainsScanPins)
        {
            EV_HeaderId header_id = VectorIDdata.GetHeaderID();
            EVO_SignalHeader* sh = header_id.GetHeader();
	    EV_ReducedMicro temp;
	    int scan_length = sh->GetMaxScanChainLength();
            temp.SetScanRpt (scan_length);
            EV_CachedRMicro = temp.Word;
	    repeat_count = scan_length;
        }
      if (work_space_mode == EV_WS_SEQUENTIAL)
	PatternCount += repeat_count;


#if defined(STAND_ALONE)

      // Add entry to SegmentLookup
      EV_SegmentLookup* lookup = GetSegmentLookupI();
      if (lookup != NULL)
	lookup->IncrementalEdit(vec_offset, EV_SegIncCompile, vectoridv, EV_CachedRMicro);
#else
      EVO_TIPattern* tipat = GetParentObj();
      int segment_index = tipat->GetSegmentIndex(SegmentId);

      // Add entry to SegmentLookup
      EV_SegmentLookup* lookup = GetSegmentLookupI();
      if (lookup != NULL)
	{
	  if (ArtSegmentTest)
	    {
	      if (lookup->CompileInProgress())
		lookup->IncrementalEdit(vec_offset, EV_SegIncCompile, vectoridv, EV_CachedRMicro);
	      else
		lookup->IncrementalEdit(vec_offset, EV_SegIncChange, vectoridv, EV_CachedRMicro);
	    }
	  else
	    {
	      if (work_space_mode == EV_WS_SEQUENTIAL)
		lookup->IncrementalEdit(vec_offset, EV_SegIncCompile, vectoridv, EV_CachedRMicro);
	      else
		lookup->IncrementalEdit(vec_offset, EV_SegIncChange, vectoridv, EV_CachedRMicro);
	      LVFileDirtyBits |= LV_SegmentLookupDirty;
	    }
	}
#endif


    }

  EV_CachedRMicro = 0;

    {
      EV_HeaderId header_id = VectorIDdata.GetHeaderID();
      EVO_SignalHeader* sh = header_id.GetHeader();
      bool contains_data_ratio_pins = (sh->GetMaxDataRatio() > 1);
      EVO_SignalHeader* defSh = NULL;
      if ((Flags.p.using_default_vec) && (sh->GetSignalPins() != lv_pins)) {
          EV_HeaderId header_id = GetDefaultHeaderId();
          defSh = header_id.GetHeader();
      }

#if !defined (STAND_ALONE)
      translation_type = LV_PatternVecData;
#endif
      // set the vectorid for this vector (using the wid number section of the workspace);
      ws_ptr->SetIdNumber(vec_offset, lvectoridv);

      // write the changes to the scan chains to the workspace if this pattern is
      // a scan pattern and this vector contains scan pins.
      if (Flags.p.VectorContainsScanPins)
	{

	  // write the scan chains for this vector to the workspace
	  WriteScanChainsToWS(vec_offset, ws_ptr, sh, sh->GetMaxScanChainLength());
	}

      
      // copy the vector data into the workspace
      VectorLevelsData *levels_data = new VectorLevelsData(num_pins, vec_data);
      ws_ptr->SetLevelsData(vec_offset, *levels_data);
      // set the levels data array pointer to null before destructing the object so the contents of
      // the levels data is not deleted from the PatternLV object
      levels_data->Zap();
      delete levels_data;
      
      int num_ws = WorkSpaceArray.LargestDefined() + 1;
      for (int ii = 0; ii < num_ws; ++ii) {
          WSVectorDataStorage* data_ratio_ws_ptr = WorkSpaceArray[ii].dref();
          if ((data_ratio_ws_ptr != NULL) && (data_ratio_ws_ptr->GetDataRatio() > 1)) {
              data_ratio_ws_ptr->SetDataRatioVectorData(vec_offset, MultiAliasData);
          }
      }

      if (work_space_mode == EV_WS_SEQUENTIAL && Flags.p.FirstVector == FALSE)
	 {
	   // change PrevVectorData to point to this vector for processing the next vectors cell transitions
	   PrevVectorData.ExchangeContents(vector_data);

	   // process the scan chains for this vector
	  if (Flags.p.VectorContainsScanPins)
	    {
	      EVO_SignalHeader* scan_sh = header_id.GetHeader();

	      // prepare the PrevVectorData array for processing scan transitions. This
	      // method copies the last scan cell into the PrevVectorData array for each
	      // scan pin. This makes the ProcessCellTranstions method process the transitions
	      // between the last element of the scan chain for the previous vector and the
	      // first element of the scan chain for the current vector. The transitions of
	      // the elements in the chain are processed below.
	      PrepareScanTransitions(scan_sh, PrevVectorData.GetArray(), num_pins, TRUE);
	    }
	  else if (contains_data_ratio_pins) {
	      // prepare the PrevVectorData array for processing DataRatio transitions. This
	      // method copies the last MultiAliasData cell into the PrevVectorData for
	      // each pin with a DataRatio > 1
	      PrepareMultiAliasDataTransitions((defSh != NULL) ? defSh : sh, PrevVectorData.GetArray(), num_pins, TRUE);
	  }

	 }
       Flags.p.FirstVector = FALSE;



#if !defined (STAND_ALONE)
      ChangeNotify(EVP_StaleWSVectors, EVP_PatLVMarkDirty);
      if (work_space_mode == EV_WS_RANDOM)
	// cleanup the virtual memory pointers used by this method
	CleanupVectorData();

      if (Flags.p.SourceLV && translate_vector) 
	{
	  status = TranslateVector(translation_type, vec_offset, num_pins, vec_data);
	}
#endif // !defined (STAND_ALONE)
    }

    CurrentMicroInstr = NULL;
    return status;
}







//---------------------------------------------------------------------------------
// Generates a reduced micro instruction used in the segment segment lookup.
//---------------------------------------------------------------------------------
unsigned64 PatternLV::
GetReducedMicro(int vector_offset)
{
    EV_ReducedMicro microid;
    unsigned64 reduced_micro = microid.Word;
    const char* microinst = GetMicroInst(vector_offset);

    if (microinst != NULL) {
	// need to make a copy of microinst because it could be a literal string which we can't write to
	// and Parse will try to overwrite it  -Brune 4/2004
	int temp_len = strlen(microinst);
	char *temp = (char *)alloca(temp_len +1);
	strcpy(temp, microinst);

	MicroInstParser* micro_parser = GetMicroInstParser();
	micro_parser->Parse((char*)temp);
	reduced_micro = micro_parser->GetReducedMicro(vector_offset, this);
    }

    return reduced_micro;
}



// ===========================================================================================
// ===========================================================================================
//  The following functions are for creating/compiling the DefaultVector
// ===========================================================================================
// ===========================================================================================

/****************************************************************************/
/*                                                                          */
/****************************************************************************/
void PatternLV::
SetDefaultHeaderId (const char* header)

{
    EVO_SignalHeader *sh = (EVO_SignalHeader *) TR_FindSymbol ( header, EV_SIGNAL_HEADER);
    if (sh == NULL)
        return;            // can not find the signal header
    default_header_id = sh->GetHeaderId();
    SetFileDirtyBits (LV_PatternDefaultsDirty);
}

/****************************************************************************/
/*                                                                          */
/****************************************************************************/
void PatternLV::
SetDefaultWaveformRef (const char* wftref)

{
#if !defined(STAND_ALONE)
    EV_WFTNameId  wftid_name_id(wftref, cpgid);
    DefaultWFTName = wftid_name_id;
    SetFileDirtyBits (LV_PatternDefaultsDirty);
#else
        EVP_PatternGroup* domain_pins_pg_ptr = GetPGDomainPinsPtr();
    int domainIndex = domain_pins_pg_ptr->GetDomainIndex(GetDomainId());
    DefaultWFTName = (int)WFTRefID(wftref, domainIndex);
#endif // !defined(STAND_ALONE)
}

/****************************************************************************/
/* returns the default waveform reference                                   */
/****************************************************************************/
const char* PatternLV::
GetDefaultWaveformRef() const
{
#if !defined(STAND_ALONE)
    if (((int)DefaultWFTName) != EV_NULL_WFTID) {
        return (DefaultWFTName.GetName());
    }
    return NULL;
#else
    return (DefaultWFTName.GetWFTRefName());
#endif // !defined(STAND_ALONE)
}


/****************************************************************************/
/*                                                                          */
/****************************************************************************/
void PatternLV::
SetDefaultVectorString(const char* vec_str)
{
    DefaultVectorString.strcpy(vec_str, BASE_TYPED_SHMINFO);
    SetFileDirtyBits (LV_PatternDefaultsDirty);
}


//---------------------------------------------------------------------------------
// Parse the DefaultVector and set the internal default_vector_data member
// with the aliasids represented by the default vector. Returns 0 upon successful
// completion.
//---------------------------------------------------------------------------------
int PatternLV::
SetDefaultVector(const char* vector_str, const char* waveform_ref, const char* header,  bool getCellidsOnly)

{

  EVP_PatternGroup* pg_ptr = GetPGPtr();
  EVP_PatternGroup* domain_pins_pg_ptr = GetPGDomainPinsPtr();
  PatternErrorObject* error_ptr = GetErrorPtr();
  int status			= 0;
  int domainIndex = domain_pins_pg_ptr->GetDomainIndex(GetDomainId());

  // Get the Signal header to use in parsing the default vector

  EVO_SignalHeader *sh = (EVO_SignalHeader *) TR_FindSymbol ( header, EV_SIGNAL_HEADER);
  if (sh == NULL)
    {
      if (error_ptr != NULL)
        {
	  error_ptr->SetErrorData(header);
          if (Pattern_type.GetPatternContent() == UTL_USEQ_PAT)
              error_ptr->SetErrorType(EVP_Error_SetVectorDataSH_UseqNameInvalid);
          else
              error_ptr->SetErrorType(EVP_Error_SetVectorDataSH_NameInvalid);
        }
      return -1;            // can not find the signal header
    }

  default_header_id = sh->GetHeaderId();

  if (error_ptr != NULL)
    sh->SetErrorPtr(error_ptr);            // set the error object in the signal header


  DefaultVectorString.strcpy(vector_str, BASE_TYPED_SHMINFO);

  const char* old_wftref = GetDefaultWaveformRef();
  SetDefaultWaveformRef(waveform_ref);
  
#if defined(STAND_ALONE)
  WFTRefID wftref_id(waveform_ref, domainIndex);
#else
  WFTRefID wftref_id(waveform_ref);
#endif
  int lwftrefid = (int)wftref_id;
  int wftnameidv = lwftrefid;

#if !defined (STAND_ALONE)
  // update the local to global lookup table.
  // we don't care about the value of local wftrefid thus the void

    (void) GetLWFTRefID(wftref_id);
    EV_WFTid current_wftid(waveform_ref, cpgid, this);

    // add the wftid to the PatReqIDList
    int newid = 0;
    AddWFTid((int)current_wftid, newid);

    EV_WFTNameId wftnameid(waveform_ref, cpgid);
    wftnameidv = (int)wftnameid;
#endif // !defined (STAND_ALONE)


  // allocate memory to compile a default vector with the specified wftrefid
  int16* DefVec = DefVectorData.AllocateVectorData(lwftrefid);
  int num_pins =  DefVectorData.GetNumPins();

#if !defined (STAND_ALONE)

  int16* VectorData = vector_data.GetArray();
  if (VectorData != NULL)
      memcpy(DefVec, VectorData, num_pins*sizeof(int16));

#endif // !defined (STAND_ALONE)

  // Initialize the array prior to parsing vector.
  int domain_index = domain_pins_pg_ptr->GetDomainIndex(GetDomainId());
  std::vector<unsigned int> UniqueSortedDataRatios = domain_pins_pg_ptr->GetDataRatios(domain_index);
  PatternLV::sm_AliasGroupIdContainer.PreSize(UniqueSortedDataRatios, num_pins+1); // +1 for storing WFTRef id
  PatternLV::sm_PSelIdContainer.PreSize(UniqueSortedDataRatios, num_pins);
  PatternLV::sm_DirIdContainer.PreSize(UniqueSortedDataRatios, num_pins+1); // +1 for storing Keep Alive flag

  std::vector<EVP_PatRefReqTable*> refreq_array((UniqueSortedDataRatios.size() > 0) ? UniqueSortedDataRatios[UniqueSortedDataRatios.size()-1]+1 : 0);

  // Parse the data contained in the vector_str variable, FALSE -> do not check for scan warnings
  bool checkDriveOnly = (Pattern_type.GetPatternContent() == UTL_USEQ_PAT);

#if !defined (STAND_ALONE)
  status = ParseVector(sh, pg_ptr, waveform_ref, lwftrefid, refreq_array, vector_str, DefVec, EVP_VecDefault, FALSE, false, TRUE, checkDriveOnly, old_wftref);
#else
  status = ParseVector(sh, pg_ptr, domain_index, waveform_ref, lwftrefid, refreq_array, vector_str, DefVec, EVP_VecDefault, FALSE, false, FALSE, checkDriveOnly);
#endif // !defined (STAND_ALONE)

  if (getCellidsOnly == false) {
      // Save the ids for the default vector
      DefVectorData.SetAliasGroupIdContainer(PatternLV::sm_AliasGroupIdContainer);
      DefVectorData.SetPSelIdContainer(PatternLV::sm_PSelIdContainer);
      DefVectorData.SetDirIdContainer(PatternLV::sm_DirIdContainer);
      
      
      if (status == 0) { 
          if (Flags.p.EnableGWIDs == TRUE) {
              AddGWIdToList(-1, num_pins, NULL, wftnameidv, UniqueSortedDataRatios, refreq_array);
          }
          if ( Flags.p.EnablePSELIds == TRUE ) {
              AddPSelIdToList(-1, num_pins, NULL, UniqueSortedDataRatios);
          }
          
          if ( Flags.p.EnableDirIds == TRUE ) {
              AddDirIdToList(-1, num_pins, NULL, UniqueSortedDataRatios);
          }
      }
  }
  
  if (status == 0)
    Flags.p.using_default_vec = TRUE;
  return status;
}


//-------------------------------------------------------------------------------------------------------
// This method performs all the processing needed to initialize the vector_data data
// member with the compiled default vector for the specified wftrefid. The signal_header
// passed in is the signal header for the vector being compiled (not the default vector
// signal header, this is used to determine which pins contents need to come from the
// default vector and which pins will be filled in by the compile. The patten group pointer
// is just passed in to so it does not have to be looked up again.
//-------------------------------------------------------------------------------------------------------
int PatternLV::
ProcessDefaultVector ( int lwftrefid, EVP_PatternGroup* pg, EVO_SignalHeader* sh)
{

  EVO_SignalHeader* default_sh  = NULL;
  int status = 0;
  if (DefaultVectorUsed() == FALSE) return status;
  EVP_PatternGroup* domain_pins_pg_ptr = GetPGDomainPinsPtr();

  WFTRefID wftref(lwftrefid);
  EVP_GCellType gcell_type (EVP_NormalId, ((Pattern_type.GetPatternContent() == UTL_KAP_PAT) ? TRUE : FALSE), FALSE);

  const char* wftref_name = wftref.GetWFTRefName();
  EV_ASSERT0(wftref_name != NULL, "Setting Default vector data, wftref_name = NULL");

  // Get the default header
  default_sh = default_header_id.GetHeader();
  EV_ASSERT0(default_sh != NULL, "Setting Default vector data, header = NULL");

  // check to see if the default vector has been compiled for this wftref
  int16* default_vector_data = DefVectorData.GetDefaultVectorData(lwftrefid);
  if (default_vector_data == NULL || default_sh->GetMaxDataRatio() > 1) {
      // the default vector needs to be compiled for this wftref
      const char* header_name = default_sh->GetName();

      // Get the default vector string
      const char* default_vec  = DefaultVectorString.dref();
      EV_ASSERT0(default_vec != NULL, "Setting Default vector data, default_vec = NULL");

      // compile the default vector
      status = SetDefaultVector (default_vec, wftref_name, header_name);
      if (status != 0) return status;

      // NOTE: The following Save has been removed from here, since its done inside SetDefaultVector() API.
      // // Save the ids for the default vector
      // DefVectorData.SetAliasGroupIdContainer(PatternLV::sm_AliasGroupIdContainer);
      // DefVectorData.SetPSelIdContainer(PatternLV::sm_PSelIdContainer);
      // DefVectorData.SetDirIdContainer(PatternLV::sm_DirIdContainer);

      // get the default vector data, this is a cellid per pin which represents the
      // contents of the default vector string compiled with the specified wftref_name.
      default_vector_data = DefVectorData.GetDefaultVectorData(lwftrefid);
      EV_ASSERT0(default_vector_data != NULL, "Setting Default vector data, default_vector_data = NULL");
  }
  else {
      // Restore the ids from the default vector
      PatternLV::sm_AliasGroupIdContainer = DefVectorData.GetAliasGroupIdContainer();
      PatternLV::sm_PSelIdContainer = DefVectorData.GetPSelIdContainer();
      PatternLV::sm_DirIdContainer = DefVectorData.GetDirIdContainer();
  }

  // copy the default vector data to the vector data array
  vector_data.SetArray(DefVectorData.GetNumPins(), default_vector_data);

  // increment the usage counts for the pins whose data is obtained from the default vector
  // (This includes updating the CellTable, the PatRefReqTable and the CellTransitionTable.
  EV_Pgid vector_pins = sh->GetSignalPins();
  EV_Pgid default_pins = default_sh->GetSignalPins();
  int total_pins = (int)default_pins.Largest() +1;

#if !defined (STAND_ALONE)
  // Read in the usage counts for the PatRefReqTable if not already read.
  if (Flags.p.EditSupportPagedIn == FALSE)
    ReadEditSupportData();

  EV_WFTid wftid (wftref_name, cpgid, this);

  // get the pat reference requirements data for this WFTID
  EV_WFTData* wft_data = wftid.GetData();
  EVP_PatRefReqTable* refreqs = &wft_data->GetPatRefReqTable();
  if (refreqs == NULL) return -1;
  // PreSize the refreqs table for number of pins in the pattern
  if (refreqs->GetNumPins() < total_pins)
    refreqs->Initialize(total_pins);
#else
  EVP_PinSupportData* PinSupportDataSubObj = GetPinSupportData();
  if (PinSupportDataSubObj == NULL) return -1;
  int maxpgid = 0;
  int *PerPinDataRatios = PinSupportDataSubObj->GetPerPinDataRatios(maxpgid);
  if (PerPinDataRatios == NULL) return -1;

#endif // !defined (STAND_ALONE)

  int16* VectorData = vector_data.GetArray();

  int num_default_pins=0;
  int* default_pin_list = default_pins.GetPinList(num_default_pins);
  const Int2dArray* ltogcellid = NULL;
  for (int pin_index = 0; pin_index < num_default_pins; pin_index++)
    {
      int pin = default_pin_list[pin_index];
      if (vector_pins.ElementOf(pin) == FALSE)
	{
	  // submit one usage for all pins that not an element of the vectors signal header.
	  // (i.e., these pins are being generated by the default vector.
	    
	  int lcellid = VectorData[pin];
	  int cellid = lcellid;

#if defined (STAND_ALONE)

          int data_ratio = PerPinDataRatios[pin];
	  int domainIndex = domain_pins_pg_ptr->GetDomainIndex(GetDomainId());
          EVP_PatRefReqTable* refreqs = wftref.GetPatRefReqs(domainIndex, data_ratio);
          if (refreqs == NULL) return -1;

          // PreSize the refreqs table for number of pins in the pattern
          if (refreqs->GetNumPins() < total_pins)
              refreqs->Initialize(total_pins);

	  pg->IncCellUsage(pin, cellid);

	  // the cellid list is stored in the SAC_PatRefReqTable as the usage counts
	  // for each of the cells. for example, if this pin uses cell 0, and 3, the
	  // usage counts for celllist[0] and celllist[3] will be incremented. This
	  // is done to reduce the amout of memory required and to speed up adding
	  // cells to the list (to add a cell you simply increment the usage count
	  // for that id, no search is required). Because the gcell type is required
	  // to receate the gcell, we need a way to store it in the celllist also.
	  // This is being done by modifiying the cellid that is stored in the list
	  // The id stored is the cellid shift left one ored with the gcell_type. by
	  // doing this it is possible to create unique cells for with any gcell type
	  // and keep the same mechanism to add the cells. The default vector is a
	  // normal mode gcell thus we are just doing the shift.

	  int ref_cellid = cellid << EVP_GCELL_TYPE_SIZE; // 4 bits of gcell type info
	  if (gcell_type.IsKeepAlive () == TRUE)
	    ref_cellid |= (((int) gcell_type) >> 28);

	  refreqs->AddCellID(pin, ref_cellid, 1);
#endif // !defined (STAND_ALONE)

	}
    }

  return status;
}


//--------------------------------------------------------------------------------
// Returns a per pin list of the cellids for the default vector. Each pin will have
// one or more cellids (1 if the pin is dataRatio 1, more if the pins dataRatio is
// > 1)
//--------------------------------------------------------------------------------
std::vector<std::vector<short int>> PatternLV::
GetDefaultVectorCellIds()
{

  vector_data.Recreate();
  vector_data.Zap();

    std::vector<std::vector<short int>> defaultVecCellIds;
    if (DefaultVectorUsed()) {

 
        const char* defaultVecStr = GetDefaultVectorString();
        EV_HeaderId& defaultHdrId = GetDefaultHeaderId();
        // waveformRef == NULL, get default WFTRef
        CreateCellIds(defaultVecStr, NULL, defaultHdrId);

        int16* dr1VecData = vector_data.GetArray();
        if (dr1VecData == NULL) return defaultVecCellIds;

        EVP_PinSupportData* PinSupportDataSubObj = GetPinSupportData();
        if (PinSupportDataSubObj == NULL) return defaultVecCellIds;
        int maxpgid  = 0;
        int* PerPinDataRatios = PinSupportDataSubObj->GetPerPinDataRatios(maxpgid);
        defaultVecCellIds.resize(maxpgid);
        for (int pgid = 0; pgid < maxpgid; pgid++) {
            int dataRatio = PerPinDataRatios[pgid];
            if (dataRatio == 1) {
                defaultVecCellIds[pgid].push_back(dr1VecData[pgid]);
            }
            else if (dataRatio > 1) {
                defaultVecCellIds[pgid].resize(dataRatio);
                for (int drIndex = 0; drIndex < dataRatio; drIndex++) {
                    defaultVecCellIds[pgid][drIndex] = MultiAliasData[pgid][drIndex];
                }
            }
        }
    }
    CleanupVectorData();
    return defaultVecCellIds;
}



//---------------------------------------------------------------------------------
// Set the Background vector string for storage and later compilation.
// Returns 0 upon successful completion.
//---------------------------------------------------------------------------------
int PatternLV::
SetBackgroundString(const char* vector_str, const char* background_id, int update_flag)
{

  int status = 0;

  EVP_ScanSupportData* scan_support = AllocateScanSupportData();
  if (!scan_support)
      return -1;
  scan_support->SetBackgroundString(vector_str, background_id);

  SetFileDirtyBits (LV_BackgroundVectorDirty);

  if (update_flag) {
      // compile the vector for the existing vectors
#if !defined(STAND_ALONE)
      int id_not_resolved = TRUE;
#endif
      int num_background = scan_support->GetNumBackgroundVectors();
      int16* back_index_array = scan_support->GetBackgroundStrIndexArray();
      int back_index = -1;
      if (num_background > 0) {
	  back_index = scan_support->GetBackgroundStrIndex(background_id);
	  for (int ii = 0; ii < num_background; ii++) {
	      if (back_index_array[ii] == back_index) {
		  int* vec_id = scan_support->GetVectorId(ii);
		  EVP_VectorID VecId = EVP_VectorID(*vec_id);
		  const char* waveform_ref = VecId.GetWFTName();
		  status = SetBackgroundVector(waveform_ref, background_id, TRUE);
#if !defined(STAND_ALONE)
		  SetForcePatternReload (TRUE,  ev_AllSites);
		  ChangeNotify(EVP_PatternWSStale, EVP_PatLVMarkDirty);
		  id_not_resolved = FALSE;
#endif
	      }
	  }
      }
#if !defined(STAND_ALONE)
      if (id_not_resolved && GetPatternSize() > 0) {
	  // adding a background vector to an existing pattern, need to find the
	  // first scan vector to get the waveform reference in order to compile it.
	  bool opened_ws = FALSE;
	  WSVectorDataStorage* ws_ptr = GetWSPtr(opened_ws, TRUE);
	  int num_blocks = ws_ptr->GetNumBlocks();
	  const char* waveform_ref = (const char*)NULL;
	  for (int block_num = 0; block_num < num_blocks; block_num++) {
	      // load scan offset data - list of vector offsets - a jump in the offsets
	      // indicates a scan vector
	      int offset = 0;
	      int num_vectors = 0;
	      int64* scan_offsets = ws_ptr->GetScanOffsetsBlock(block_num, offset, num_vectors);
	      for (int ii = 0; ii < num_vectors; ii++) {
		  if (scan_offsets[ii] & WS_VEC_TYPE_SCAN) {
		      waveform_ref = GetWaveformRef(offset+ii);
		      break;
		  }
	      }
	      if (waveform_ref)
		  break;
	  }
	  // found the waveform reference so compile the background vector
	  if (waveform_ref) {
	      status = SetBackgroundVector(waveform_ref, background_id, TRUE);
	      SetForcePatternReload (TRUE,  ev_AllSites);
	      ChangeNotify(EVP_PatternWSStale, EVP_PatLVMarkDirty);
	  }
      }


      if (id_not_resolved == FALSE) {
	  // id did already exists in the pattern, go and update the contents of any vector that used
	  // this id.

	  bool opened_ws = FALSE;
	  WSVectorDataStorage* ws_ptr = GetWSPtr(opened_ws, TRUE);
	  int num_blocks = ws_ptr->GetNumBlocks();
	  const char* waveform_ref = (const char*)NULL;
	  std::string vec_string;
	  int bstatus = true;
	  for (int block_num = 0; block_num < num_blocks && bstatus == true; block_num++) {
	      // load scan offset data - list of vector offsets - a jump in the offsets
	      // indicates a scan vector
	      int offset = 0;
	      int num_vectors = 0;
	      int64* scan_offsets = ws_ptr->GetScanOffsetsBlock(block_num, offset, num_vectors);
	      for (int voffset = 0; voffset < num_vectors && bstatus == true; voffset++) {
		  if (scan_offsets[voffset] & WS_VEC_TYPE_SCAN) {
		      int vec_bkgrnd_index = (scan_offsets[voffset] & WS_BACKGROUND_MASK) >> WS_BACKGROUND_SHIFT;
		      if (vec_bkgrnd_index > num_background-1) 
			  status = false;
		      else {
			  if (back_index_array[vec_bkgrnd_index] == back_index) {
			      // need to recompile this vector with the new background vector
			      bstatus = GetVectorAliases(voffset, vec_string);
			      if (bstatus == true)
				  // recompile the vector using the new background vector.cellids
				  bstatus = SetVectorAliases(voffset, vec_string);
			  }
		      }
		  }
	      }
	  }
	  status = (bstatus == true) ? 0 : -1;;
      }
#endif
  }




  return status;
}


//---------------------------------------------------------------------------------
// Parse the Background vector and compile the vector with the appropriate waveform
// reference.  Returns 0 upon successful completion.
//---------------------------------------------------------------------------------
int PatternLV::
SetBackgroundVector(const char* waveform_ref, const char* background_id, int force_compile)
{
    EVP_ScanSupportData* scan_support = GetScanSupportData();
    if (scan_support == NULL) {
      if (background_id == NULL)
	  return 0;  // background vector does not need to be define
      else {
	  tr_error_handler(ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_BACK_MISSING", 0, __FILE__, __LINE__,
			   EV_NS(background_id), EV_NS(GetName()));
	  return -1;
      }
  }

  EVP_PatternGroup* pg_ptr = GetPGPtr();
  EVP_PatternGroup* domain_pins_pg_ptr = GetPGDomainPinsPtr();
  PatternErrorObject* error_ptr = GetErrorPtr();
  int status			= 0;
  int data_ratio = Pattern_type.GetDataRatio();

  SetFileDirtyBits (LV_BackgroundVectorDirty);
#if !defined (STAND_ALONE)
  ChangeNotify(EVP_StaleAutoGen, EVP_AutoGenUpdate);
#endif // !defined (STAND_ALONE)

  // Get the Signal header to use in parsing the default vector

  EV_HeaderId header_id = GetDefaultHeaderId();
  EVO_SignalHeader *sh = header_id.GetHeader();
  if (sh == NULL)
    {
      if (error_ptr != NULL)
        {
	  error_ptr->SetErrorData(nullptr);
          if (Pattern_type.GetPatternContent() == UTL_USEQ_PAT)
              error_ptr->SetErrorType(EVP_Error_SetVectorDataSH_UseqNameInvalid);
          else
              error_ptr->SetErrorType(EVP_Error_SetVectorDataSH_NameInvalid);
        }
      return -1;            // can not find the signal header
    }

  if (sh && error_ptr != NULL)
    sh->SetErrorPtr(error_ptr);            // set the error object in the signal header

#if defined(STAND_ALONE)
  int domainIndex = domain_pins_pg_ptr->GetDomainIndex(GetDomainId());
  WFTRefID wftref_id(waveform_ref, domainIndex);
#else
  WFTRefID wftref_id(waveform_ref);
#endif


  int lwftrefid = (int)wftref_id;
  //int wftnameidv = lwftrefid;

#if !defined (STAND_ALONE)
  // update the local to global lookup table, if the file format is EPF.
  // we don't care about the value of local wftrefid thus the void
  (void) GetLWFTRefID(wftref_id);

  EV_WFTNameId wftnameid(waveform_ref, cpgid);
  //wftnameidv = (int)wftnameid;

  // Set the vector id data for this vector.
  EVP_VectorID vector_id = EVP_VectorID(wftnameid, header_id);
  int vec_id = vector_id;
#else

  EVP_VectorID vector_id = EVP_VectorID(lwftrefid, header_id);
  int vec_id = vector_id.GetIdIndex();
#endif // !defined (STAND_ALONE)

  int new_vec = 0;
  int background_index = scan_support->GetBackgroundIndex(background_id, vec_id, new_vec);
  if (background_index < 0) {
      // error condition - missing background vector
      tr_error_handler(ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_BACK_MISSING", 0, __FILE__, __LINE__,
		       EV_NS(background_id), EV_NS(GetName()));
      return -1;
  }
  CurrentBackgroundIndex = background_index;
  if (new_vec == 0 && force_compile == 0 && sh->GetMaxDataRatio() == 1) {
      if ( Flags.p.EnableGWIDs == TRUE ) {
	  // Restore the alias group ids from the background vector
	  VM_PatDataPerDataRatio bkVectorGWIdContainer(scan_support->GetDomainGwidId (background_index));
	  PatternLV::sm_AliasGroupIdContainer = bkVectorGWIdContainer;
      }
      if ( Flags.p.EnablePSELIds == TRUE ) {
	  // Restore the pattern select ids from the background vector
	  VM_PatDataPerDataRatio bkVectorPSelIdContainer(scan_support->GetDomainPSelId (background_index));
	  PatternLV::sm_PSelIdContainer = bkVectorPSelIdContainer;
      }
      if ( Flags.p.EnableDirIds == TRUE ) {
	  // Restore the direction ids from the background vector
	  VM_PatDataPerDataRatio bkVectorDirIdContainer(scan_support->GetDomainDirId (background_index));
	  PatternLV::sm_DirIdContainer = bkVectorDirIdContainer;
      }
  }
  else {
      int num_pins = pg_ptr->GetNumPins();
      // retrieve existing background cellids and reindex matching the pin list order
      int num_pins_lv;
      int max_pgid = lv_pins.Largest();
      int *pin_list = lv_pins.GetPinList(num_pins_lv);
      // Initialize before writing first background vector
      if (scan_support->GetNumBackgroundVectors() == 0)
	  scan_support->Initialize(num_pins_lv, 1, max_pgid);

      const char* vector_str = scan_support->GetBackgroundString(background_id);

      // Get the array at the specified indx for the compiled background vector
      int16* BackVec = scan_support->GetBackgroundVectorData (background_index);

      int domain_index = domain_pins_pg_ptr->GetDomainIndex(GetDomainId());
      std::vector<unsigned int> UniqueSortedDataRatios = domain_pins_pg_ptr->GetDataRatios(domain_index);
      std::vector<EVP_PatRefReqTable*> refreq_array((UniqueSortedDataRatios.size() > 0) ? UniqueSortedDataRatios[UniqueSortedDataRatios.size()-1]+1 : 0);


      // Initialize the array prior to parsing vector.
      PatternLV::sm_AliasGroupIdContainer.PreSize(UniqueSortedDataRatios, num_pins+1); // +1 for storing WFTRef id
      PatternLV::sm_PSelIdContainer.PreSize(UniqueSortedDataRatios, num_pins);
      PatternLV::sm_DirIdContainer.PreSize(UniqueSortedDataRatios, num_pins+1); // +1 for storing Keep Alive flag

      // Parse the data contained in the vector_str variable, FALSE -> do not check for scan warnings
#if !defined (STAND_ALONE)
      status = ParseVector(sh, pg_ptr, waveform_ref, lwftrefid, refreq_array, vector_str, BackVec, EVP_VecBackground, FALSE, false, TRUE, false, waveform_ref);
#else
      status = ParseVector(sh, pg_ptr, domain_index, waveform_ref, lwftrefid, refreq_array, vector_str, BackVec, EVP_VecBackground, FALSE, false, FALSE, false);
#endif // !defined (STAND_ALONE)

      if (Flags.p.EnablePSELIds == TRUE) {
	  AddPSelIdToList(-1, num_pins, background_id, UniqueSortedDataRatios);
      }
      if (Flags.p.EnableDirIds == TRUE) {
	  AddDirIdToList(-1, num_pins, background_id, UniqueSortedDataRatios);
      }

      int* VecId = scan_support->GetVectorId (background_index);
      *VecId = vec_id;
  }

  // copy the backgroup data into vector_data array
  int num_pins = scan_support->GetMaxPgid () +1;
  int16* BackVec = scan_support->GetBackgroundVectorData (background_index);
  // copy the default vector data to the vector data array
  vector_data.SetArray(num_pins, BackVec);

  return status;
}


//---------------------------------------------------------------------------------
// Save off the BG vector domain gwid because it is only parsed once but may be used many times.
//---------------------------------------------------------------------------------
int PatternLV::
SetBackgroundVectorGwid(int index, int domain_gwid, const char *background_id)
{
    int status = 0;
    EVP_ScanSupportData* scan_support = GetScanSupportData();
    if (scan_support == NULL) {
        tr_error_handler(ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_BACK_MISSING", 0, __FILE__, __LINE__, EV_NS(background_id), EV_NS(GetName()));
        return -1;
    }
    int previous_gwid = scan_support->GetDomainGwidId(index);
    if (previous_gwid == -1) {
        scan_support->SetDomainGwidId(index, domain_gwid);  
    }
    else {
        if (previous_gwid != domain_gwid) {
            const char* bgvec = "Default";
            if (background_id != NULL)
                bgvec = background_id;

            PatternErrorObject* error_ptr = GetErrorPtr();
            if (error_ptr != NULL) {
                error_ptr->SetErrorData(bgvec);
                error_ptr->SetErrorType(EVP_Error_InvalidBackgroundGwid);
		int abort = error_ptr->DisplayErrorMsg(0);        
                status = -1;
            }
        }
    }
    return status;
}

// ---------------------------------------------------------------------------
// Save off the BG vector domain pselid because it is only parsed once but may be used many times.
// ---------------------------------------------------------------------------
int PatternLV::SetBackgroundVectorPSelId(int index, int domain_pselid, const char *background_id)
{
    int status = 0;
    EVP_ScanSupportData* scan_support = GetScanSupportData();
    if (scan_support == NULL) {
        tr_error_handler(ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_BACK_MISSING", 0, __FILE__, __LINE__, EV_NS(background_id), EV_NS(GetName()));
        return -1;
    }
    int previous_domain_pselid = scan_support->GetDomainPSelId(index);
    if (previous_domain_pselid == -1) {
        scan_support->SetDomainPSelId(index, domain_pselid);
    }
    else {
        if (previous_domain_pselid != domain_pselid) {
            const char* bgvec = "Default";
            if (background_id != NULL)
                bgvec = background_id;

            PatternErrorObject* error_ptr = GetErrorPtr();
            if (error_ptr != NULL) {
                error_ptr->SetErrorData(bgvec);
                error_ptr->SetErrorType(EVP_Error_InvalidBackgroundPSelId);
                status = -1;
            }
        }
    }
    return status;
}

// ---------------------------------------------------------------------------
// Save off the BG vector domain direction id because it is only parsed once but may be used many times.
// ---------------------------------------------------------------------------
int PatternLV::SetBackgroundVectorDirId(int index, int domain_dirId, const char *background_id)
{
    int status = 0;
    EVP_ScanSupportData* scan_support = GetScanSupportData();
    if (scan_support == NULL) {
        tr_error_handler(ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_BACK_MISSING", 0, __FILE__, __LINE__, EV_NS(background_id), EV_NS(GetName()));
        return -1;
    }
    int previous_dirid = scan_support->GetDomainDirId(index);
    if (previous_dirid == -1) {
        scan_support->SetDomainDirId(index, domain_dirId);
    }
    else {
        if (previous_dirid != domain_dirId) {
            const char* bgvec = "Default";
            if (background_id != NULL)
                bgvec = background_id;

            PatternErrorObject* error_ptr = GetErrorPtr();
            if (error_ptr != NULL) {
                error_ptr->SetErrorData(bgvec);
                error_ptr->SetErrorType(EVP_Error_InvalidBackgroundPSelId);
                status = -1;
            }
        }
    }
    return status;
}

#if !defined(STAND_ALONE)

//-------------------------------------------------------------------------------------------------------
// This method updates to contents of the TriggerRefSet for TriggerRefIds based on the
// contents of the  SignalHeaders which are used in the pattern. This will be called
// only if a signal header trigger refid has been modified or a new signal header is
// added. Returns 0 if not action/sync TriggerRef errors, and non zero if errors.
//-------------------------------------------------------------------------------------------------------
int PatternLV::
UpdateTrigRefIdTrigRefSet(boolean send_notify,
			  boolean add_ancestor,
			  int sh_index)
{
  if (SegmentId == -1) return 0;

  EVO_TIPattern* tipat = GetParentObj();

  int status = 0;
  ev_TriggerReferenceSet tempset;
  // First copy the action ids that are used if any into the tempset
  ev_TriggerReferenceSet& TriggerRefSet = GetTriggerRefSetSubObj();

  int num_headers_used  = LSHIdtoGSHId.LargestDefined() +1;

  // copy the bit for the TR if it exists.
  if (TriggerRefSet.HasTriggerReference(0))
    tempset.SetTriggerReference(0);

  // Create a temporary TriggerRefSet that contains all the GlobalTriggerRefIds
  // currently used. Then compare this set to the current TriggerRefSet. If they
  // are different, copy the conents of the tempset and send the notifiy
  IntArray& TriggerRefIds = GetTriggerRefIdsSubObj();
  int num_trigger_refs = GetNumTriggerRefs();
  for (int trig_index =0; trig_index <num_trigger_refs; trig_index++)  {
		  TriggerRefId trigid;
      trigid = GetTriggerRefId(trig_index);
		  int trigval = (int)trigid;
		  if (TriggerRefIds.FindValue(trigval) < 0)
		    TriggerRefIds[TriggerRefIds.LargestDefined()+1] = trigval;

		  // Create GlobalTriggerRefIds and add them to the TriggerRefSet
		  GlobalTriggerRefId global_trigrefid(trigval, SegmentId);
		  if (global_trigrefid.Valid() == false) {
		      // error resolving syncrefs, the syncref  is in more than on domain
		      char buff1[512];
		      int domain_index = tipat->GetDomainIndex(SegmentId);
		      const char* domainName = tipat->GetDomainName(domain_index);
		      
		      sprintf (buff1,"Error resolving SyncRef '%s' for pattern '%s' in domain '%s'. The SyncRef name must be unique per domain. The SyncRef '%s' is used in more than one domain.",
			       trigid.GetName(), EV_NS(GetName()), EV_NS(domainName), trigid.GetName());
		      int ret = tr_error_handler(ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__,
						 buff1);
		      
		      continue;
		  }
		  int gtrigval =  (int)global_trigrefid;
		  tempset.SetTriggerReference(gtrigval);
		}

  // Check to see if the TriggerRefSet has been modified
  if (tempset != TriggerRefSet)
    {
      TriggerRefSet = tempset;
      if (send_notify)
	{
	  EV_CURTP->SetGlobalTriggerRefDirty();
	  ChangeNotify(EVP_StaleTriggers, EVP_TriggersDirty);
	}
      
      
      if (TriggerRefSet.HasActionTriggerReference() && TriggerRefSet.HasUserTriggerReference())
	  status = -1;
      
    }
  
  return status;
}


//-------------------------------------------------------------------------------------------------------
// This method resolves changes to the trigger ref ids in the pattern when changes are
// made to the signal header.  Adding a trigger ref id takes no work. Removing or renaming
// a trigger ref requires looping through all of the vectors to check the signal header and
// instruction for each.
//-------------------------------------------------------------------------------------------------------
void PatternLV::
ResolveTrigRefChanges(const char* old_name, const char* new_name)
{
    if (old_name == NULL) return;

    // The remaining removals or renames must be applied by checking each
    // vector.
    int num_vectors = GetPatternSize();
    TriggerRefId trigid = TriggerRefId(old_name);
        for (int ivec = 0; ivec < num_vectors; ivec++) {
	    const char* trig_inst = NULL;
	if (trig_inst = GetTriggerInst(ivec, trigid)) {
	        InitReferenceParse(ivec);
		SetTriggerInst(ivec, trigid, (const char*)NULL);  // remove
	    if (new_name != NULL) {
		TriggerRefId next_trigid = TriggerRefId(new_name);
		    SetTriggerInst(ivec, next_trigid, trig_inst); // rename
		}
		ReferenceParseComplete(ivec);
	    }
	}
    return;
}

//-------------------------------------------------------------------------------------------------------
// This method resolves changes to the PinReference ref ids in the pattern when changes are
// made to the PinReference.  Adding a PinReference takes no work. Removing or renaming need
// to update the pattern object with the changes. (when a reference is removed the new_name will
// be set to NULL).
//-------------------------------------------------------------------------------------------------------
void PatternLV::
ResolvePinReferenceChanges(const char* old_name, const char* new_name)
{
    boolean removeref_only = FALSE;
    // The remaining removals or renames must be applied by checking each
    // vector.
    int num_vectors = GetPatternSize();
    PinReferenceId old_refid = PinReferenceId(old_name);

    for (int ivec = 0; ivec < num_vectors; ivec++) {
        const char* ref_inst = NULL;
        if (ref_inst = GetPinReferenceInst(ivec, old_refid)) {
            InitReferenceParse(ivec);
            SetPinReferenceInst(ivec, old_refid, (const char*)NULL);  // remove
            if (removeref_only == FALSE) {
                PinReferenceId new_refid(new_name);
                SetPinReferenceInst(ivec, new_refid, ref_inst); // rename
            }
            ReferenceParseComplete(ivec);
        }
    }
}
 
#endif // !defined(STAND_ALONE)



//-------------------------------------------------------------------------------------------------------
// Returns TRUE if the pattern contains any dsp micro instructions. This is used to
// by pattern debug vector simulation to determine where to get the vector data from.
//-------------------------------------------------------------------------------------------------------
boolean PatternLV::
ContainsDspMicroInstr()
{

  boolean contains_dsp = FALSE;
  int num_dsp_refs = GetNumPinReferences();
  if (num_dsp_refs > 0)
      contains_dsp = TRUE;

  return contains_dsp;
}



//-------------------------------------------------------------------------------------------------------
// This method updates the usage counts of the CellTable for the cells that were created
// by compiling the default vector. When the pattern is compiling (using the default vector)
// these usage counts will all be 1 more than they should be. This method corrects these
// counts.
//-------------------------------------------------------------------------------------------------------
void PatternLV::
UpdateCellUsageCounts()

{
  EVP_PatternGroup* pg_ptr = GetPGPtr();

  int num_wftrefids = DefVectorData.GetNumWftrefids();
  for (int wftrefid = 0; wftrefid < num_wftrefids; wftrefid++)
    {
      int16* def_vector_data = DefVectorData.GetDefaultVectorData(wftrefid);
      if (def_vector_data != NULL)
	{
	  int num_pin_entries=0;
	  int* pin_list = lv_pins.GetPinList(num_pin_entries);
	  for (int pin_index = 0; pin_index < num_pin_entries; pin_index++)
	    {
	      int pin = pin_list[pin_index];
	      int cellid = def_vector_data[pin];
	      // remove 1 usage of this cellid, ignore return usage value
	      (void)pg_ptr->RemoveCell(pin, cellid, 1);
	    }
	}
    }

  // clear out the virtual pointers to the DNT Default vector data
  DefVectorData.Clear();
}



//---------------------------------------------------------------------------------
// Returns the name of the SignalHeader ID for the specified vector and the specified.
// header number (normally there is only one signal header per vector and the header
// number will be 0).
//---------------------------------------------------------------------------------
EV_HeaderId PatternLV::
GetHeaderId(int vector_offset)

{
    if (vector_offset < 0 || vector_offset > Size) {
	return default_header_id;
    }

    bool opened_ws = FALSE;
    WSVectorDataStorage* ws_ptr	= GetWSPtr(opened_ws, TRUE);  // create removable WS if not already open
    if (ws_ptr == NULL)
      return EV_HeaderId();

#if !defined(STAND_ALONE)
    if (opened_ws)
    {
	// This method does not use any of the virtual arrays, only cleanup if the
	// workspace was created by this method.
        CleanupVectorData();
    }
#endif // !defined(STAND_ALONE)

  
    EVP_VectorID vector_id = GetVectorID(vector_offset);
    return  vector_id.GetHeaderID();
}




// ===========================================================================================
// ===========================================================================================
//  The following functions are for compiling/modifying pattern labels
// ===========================================================================================
// ===========================================================================================


/****************************************************************************/
/*                                                                          */
/****************************************************************************/
int PatternLV::
GetNumLabels (int vector_offset)

{
    int num_labels=0;

    bool opened_ws = FALSE;
    WSVectorDataStorage* ws_ptr	= GetWSPtr(opened_ws, TRUE);  // create removable WS if not already open
    if (ws_ptr == NULL)
      return 0;

#if !defined(STAND_ALONE)
    if (opened_ws)
    {
        // This method does not use any of the virtual arrays, only cleanup if the
        // workspace was created by this method.
        CleanupVectorData();
    }
#endif // !defined(STAND_ALONE)


    VectorLabelsData *ldp	= new VectorLabelsData();
    int st			= ws_ptr->GetLabelsData(vector_offset, *ldp);     // get the existing label data
    if (st == -1)
        num_labels = 0;
    else
        num_labels = ldp->GetNumLabels();
    delete ldp;

    return num_labels;
}

/****************************************************************************/
/*                                                                          */
/****************************************************************************/
const char* PatternLV::
GetLabel (int vector_offset, int occurance)

{
    bool opened_ws = FALSE;
    WSVectorDataStorage* ws_ptr	= GetWSPtr(opened_ws, TRUE);  // create removable WS if not already open

    if (ws_ptr == NULL)
      return NULL;

    VectorLabelsData *ldp	= new VectorLabelsData();

    int st			= ws_ptr->GetLabelsData(vector_offset, *ldp);     // get the existing label data
    if (st == -1) {
	delete ldp;
        return NULL;
    }
    
    int copy_of_ldp_GetNumLabels = ldp->GetNumLabels(); 
    if ( !(occurance >=0 && occurance <= copy_of_ldp_GetNumLabels) )
    {
    	delete ldp;
    	tr_assert (occurance >=0 && occurance <= copy_of_ldp_GetNumLabels);
    }
    int llabelid = ldp->GetLabelId(occurance);
    delete ldp;

#if !defined(STAND_ALONE)
    int label_id = GetGlobalLabelId(llabelid);
#else
    int label_id = llabelid;
#endif // !defined(STAND_ALONE)
    const char* label_name =  PatternLabels.GetLabelName(label_id);



    // cleanup the virtual memory pointers for the label table.
    CleanupVectorData();
    return label_name;
}



//-------------------------------------------------------------------------------------------------------
// Adds the label to the label table and updates the PatternWorkSpace with
// the label id for this label. This method is called by ConvertVector and
// AddLabel. The method will return 0 upon successful completion and -1
// (non zero) if there is a error.
//-------------------------------------------------------------------------------------------------------
int PatternLV::
AddLabelInternal (int vector_offset,
		  WSVectorDataStorage* ws_ptr,
		  const char* label,
		  int start_count,
		  int stop_count)
{
  int status = 0;
  int lstats = 0;


  if (vector_offset == 0)
    lstats = lstats | EVL_FirstInPattern;

  int label_id = PatternLabels.AddLabel(label, vector_offset, start_count, vector_offset,
					stop_count, lstats);

  if (label_id == -1) return -1;  // error_ptr is set by PatternLabels.AddLabel

  VectorLabelsData *ldp = new VectorLabelsData();
  ws_ptr->GetLabelsData(vector_offset, *ldp);        // get the existing label data

  int llabelid = label_id;

#if !defined(STAND_ALONE)
  llabelid = GetLocalLabelId(label_id);
#endif // !defined(STAND_ALONE)

  ldp->AddLabelId(llabelid);                        // add the label to the work space at vector_offset
  ws_ptr->SetLabelsData(vector_offset, *ldp);
  delete ldp;

#if !defined(STAND_ALONE)

  if (Flags.p.SourceLV) status = TranslateVector(LV_LabelAdd, vector_offset, 0, (int16*)label);

  if (work_space_mode == EV_WS_RANDOM)
    PatternLabels.SortLabelTable();

#endif // !defined(STAND_ALONE)
  SetFileDirtyBits(LV_LabelTableDirty);

  return status;
}

/****************************************************************************/
/*                                                                          */
/****************************************************************************/

int PatternLV::
AddLabel (int vector_offset, const char* label)
{
#if !defined(STAND_ALONE)
    MakeWSPermanent();
#endif //!defined(STAND_ALONE)

    bool opened_ws = FALSE;
    WSVectorDataStorage* ws_ptr	= GetWSPtr(opened_ws);
    if (ws_ptr == NULL)
    {
        PatternErrorObject* error_ptr = GetErrorPtr();
	if (error_ptr != NULL)
	    error_ptr->SetErrorType(EVP_Error_AddLabelNoWS);
	return -1;
    }

    if (label == NULL) return 0;

    if (Pattern_type.GetPatternContent() == UTL_KAP_PAT)
    {
        PatternErrorObject* error_ptr = GetErrorPtr();
	if (error_ptr != NULL) {
            error_ptr->SetErrorData(label);
            error_ptr->SetErrorLocation(vector_offset);
	    error_ptr->SetErrorType(EVP_Error_AddLabelInKAP);
	}
	return -1;
    }


    // Get the repeat count for this vector
    int rpt_count = 1;
    int cycle_count = 0;
#if !defined(STAND_ALONE)
    if (work_space_mode == EV_WS_RANDOM)
    {
        int previous_label_index = PatternLabels.GetPreviousLabelIndex(vector_offset);
        if (previous_label_index == -1)
            cycle_count	= GetVectorCount(0, vector_offset, rpt_count);
        else
        {
            int staddr=0, stcount=0, end_addr=0, end_count=0, lstats = 0;
            const char* label_name = NULL;
            int status = PatternLabels.GetLabelInfoI(previous_label_index, label_name, staddr, stcount,
						     end_addr, end_count, lstats);
            if (status != 0)
            {
                PatternErrorObject* error_ptr = GetErrorPtr();
                if (error_ptr != NULL)
                    error_ptr->SetErrorType(EVP_Error_InternalLabelCount);
                return -1;
            }

            cycle_count	     = end_count;
            int start_addr   = end_addr +1;
            int count_offset = GetVectorCount(start_addr, vector_offset, rpt_count);
            cycle_count	    += count_offset;
        }
    }
    else
#endif // !defined(STAND_ALONE)
      cycle_count = PatternCount;

    return AddLabelInternal(vector_offset, ws_ptr, label, cycle_count, cycle_count+rpt_count);
}





/****************************************************************************/
/*                                                                          */
/****************************************************************************/
int PatternLV::
GetRepeatCount(int vector_offset, boolean& rptp_flag)

{
    EVO_TIPattern* tipat = GetParentObj();
    bool opened_ws = FALSE;
    rptp_flag = FALSE;
    WSVectorDataStorage* ws_ptr	= GetWSPtr(opened_ws);  // create removable WS if not already open
    if (ws_ptr == NULL) return 1;

    int id = ws_ptr->GetMicroInstId(vector_offset);
    if (id == -1)  // nop micro instruction
        return 1;
    micro_instr_id ws_micro_id;
    ws_micro_id.data = id;
    int rpt_count = GetMicroIdRptCount(this, ws_micro_id);
    if (rpt_count > 1 && ws_micro_id.id.inst_id != MICRO_ID_SHD)  // rpt, or rpt with other
    {
	if (ws_micro_id.id.inst_id == MICRO_ID_RPT_DPM)
	      rpt_count = tipat->GetSystemSendPipeline();
	
	if (ws_micro_id.id.inst_id == MICRO_ID_RPT_MATCH)
	    rpt_count = tipat->GetSystemMatchPipeline();

	return rpt_count;
    }

    return 1;  // not a repeat vector
}
 
 
// -----------------------------------------------------------------------------
// Returns the repeat count for generic patterns. Generic Pattern can have rpt counts
// greater than 65K  which is the limit of the microid for storing the count value.
// Because of this rpts which are greater than 65K will be stored in the micro
// instruction table. This method will reparse the instruction to get the rpt count.
// -----------------------------------------------------------------------------
int PatternLV::
GetGenericRptCount(micro_instr_id microid)
{
  int rptcount = 1;
    EVO_TIPattern* tipat = GetParentObj();
  if (microid.id.repeat_count)
    // normal repeat instruction < 65K
    rptcount = microid.id.repeat_count;
    else  {
        bool setCount = false;
	if (microid.id.inst_id == MICRO_ID_RPT_DPM) {
	    rptcount = tipat->GetSystemSendPipeline();
            setCount = true;
	}
	if (setCount == false && microid.id.inst_id == MICRO_ID_RPT_MATCH) {
	    rptcount = tipat->GetSystemMatchPipeline();
            setCount = true;
	}
        if (setCount == false) {
            // either not a rpt or a rpt > 65K, get the micro-instruction string
            // parse it and return the value if a rpt inst.
            MicroInstTable* micro_inst_table = MicroInstDataPtr.dref();
            if (micro_inst_table != NULL) {
                const char* micro = micro_inst_table->GetMicroInstData(microid.id.inst_id);
                if (micro != NULL)	{
                    EVi_RefTable* label_rec = NULL;
                    int num_labels = 0;
                    int inst_type =  0;
                    
                    MicroInstParser* parser = GetMicroInstParser();
                    boolean ok = parser->Validate(micro, inst_type, num_labels, label_rec);
                    if (((inst_type & EVi_INSTR_MASK) == EVi_VRPT_ONLY) || ((inst_type & EVi_INSTR_MASK) == EVi_VRPT_WITH_OTHER))
                    rptcount = parser->Value();
                    
                    FreeRefTable(label_rec, num_labels);
                }
            }
        }
    }
  
  return rptcount;
}


// ===========================================================================================
// ===========================================================================================
//  The following functions are for compiling/modifying pattern micro-instructions
// ===========================================================================================
// ===========================================================================================


//-------------------------------------------------------------------------------------------------------
// Returns the text representaion for the micro instruction a the specified vector.
// If no micro instruction is found at the vector specified a NULL will be returned.
//-------------------------------------------------------------------------------------------------------
const char* PatternLV::
GetMicroInst (int vector_offset, boolean remove_trigs)
 {
   bool opened_ws = FALSE;
   WSVectorDataStorage* ws_ptr	= GetWSPtr(opened_ws, TRUE);  // create removable WS if not already open
   if (ws_ptr == NULL)
     return NULL;
   
#if !defined(STAND_ALONE)
   if (opened_ws)
     {
       // This method does not use any of the virtual arrays, only cleanup if the
       // workspace was created by this method.
       CleanupVectorData();
     }
#endif // !defined(STAND_ALONE)
   
   
   int microinstid = ws_ptr->GetMicroInstId(vector_offset);

   boolean trigger_start = -1;
   if (microinstid == -1) return NULL;

   char rpt_str[20];
   const char* micro = NULL;
   
   micro_instr_id ws_micro_id;
   ws_micro_id.data = microinstid;
   if (ws_micro_id.id.repeat_count > 0 && ws_micro_id.id.inst_id == MICRO_ID_RPT)
     {
       sprintf (rpt_str, "RPT %d", ws_micro_id.id.repeat_count);
       return EV_Buffer::Submit(rpt_str);
     }
   else if (ws_micro_id.id.repeat_count == 0 && (ws_micro_id.id.inst_id == MICRO_ID_RPT_DPM ||
						ws_micro_id.id.inst_id == MICRO_ID_RPT_MATCH))
     {
       const char *name = NULL;
       if (ws_micro_id.id.inst_id == MICRO_ID_RPT_DPM)
	 name = "SendPipeline";
       else
	 name = "MatchPipeline";
       sprintf (rpt_str, "RPT %s", name);
     }
   else
     {
       if (ws_micro_id.id.inst_id != MICRO_ID_NOP)
	 {
	   MicroInstParser* micro_parser = GetMicroInstParser();
	   MicroInstTable* micro_inst_table = MicroInstDataPtr.dref();
	   if (micro_inst_table == NULL) return NULL;
	   micro = micro_inst_table->GetMicroInstData(ws_micro_id.id.inst_id);
	   if (remove_trigs && micro != NULL)
	     {
	       const char* stripped_micro = NULL;
	       
	       stripped_micro = micro_parser->RemoveTriggerInsts((char*)micro);
	       stripped_micro = micro_parser->RemovePinReferenceInsts(stripped_micro);
	       if (stripped_micro != NULL)
		 {
		   int micro_only_len = strlen(stripped_micro);
		   int empty_strng = TRUE;
		   for (int mi =0; mi < micro_only_len && empty_strng; mi++) 
		     if (isspace(stripped_micro[mi]) == FALSE)
		       empty_strng = FALSE;
		   if (empty_strng)
		     micro = NULL;
		   else
		     micro = stripped_micro;
		 }
	       else
		 micro = NULL;
	     }
	   
	   if (!ws_micro_id.id.is_const || micro == NULL)
	     {
	       const char* micro_str = micro;
	       if (trigger_start > 0)
		 micro_str = EV_Buffer::Submit(micro);
	       
	       return micro_str;
	     }
	 }
       else
	 return NULL;
     }
   
   
   if (micro)
     {
       const char* micro_str = micro;
       if (trigger_start > 0)
	 micro_str = EV_Buffer::Submit(micro);
       
       return micro_str;
     }
   else
     return EV_Buffer::Submit(rpt_str);
 }




#if !defined(STAND_ALONE)


//-------------------------------------------------------------------------------------------------------
// Returns the text representaion for the exceptioned micro instruction a the specified vector.
// If no micro instruction is found at the vector specified a NULL will be returned. This will
// get the values for rpt/loop instructions from the segment lookup table. It is used by PatternDebug.
//-------------------------------------------------------------------------------------------------------
const char* PatternLV::
GetExceptionedMicroInst (int vector_offset, boolean remove_trigs)
 {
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
   
   
   int microinstid = ws_ptr->GetMicroInstId(vector_offset);

   boolean trigger_start = -1;
   if (microinstid == -1) return NULL;

   char rpt_str[20];
   const char* micro = NULL;
   
   EV_ReducedMicro reduced_micro;
   micro_instr_id ws_micro_id;
   ws_micro_id.data = microinstid;
   EV_SegmentLookup* seglookup = GetSegmentLookup(0);
   reduced_micro.Word = seglookup->GetReducedMicro(vector_offset);
   if (reduced_micro.Valid() && !(reduced_micro.micro.Inst == EVm_Repeat && reduced_micro.GetRpt() ==1)) {
     if (reduced_micro.micro.Inst == EVm_Repeat || reduced_micro.micro.Inst == EVm_RptSendPipeline || reduced_micro.micro.Inst == EVP_RptMatchPipeline) {
	 sprintf (rpt_str, "RPT %d", reduced_micro.GetRpt());
         return EV_Buffer::Submit(rpt_str);
     }
     
     else if (reduced_micro.micro.Inst == EVm_LoopA || reduced_micro.micro.Inst == EVm_LoopB || 
	     reduced_micro.micro.Inst == EVm_LoopC || reduced_micro.micro.Inst == EVm_LoopD) {

       char loop_counter = 0;
       switch (reduced_micro.micro.Inst) {
       case EVm_LoopA: loop_counter = 'A'; break;
       case EVm_LoopB: loop_counter = 'B'; break;
       case EVm_LoopC: loop_counter = 'C'; break;
       case EVm_LoopD: loop_counter = 'D'; break;
       }
       sprintf (rpt_str, "Loop%c %d", loop_counter, reduced_micro.GetRpt());
       return EV_Buffer::Submit(rpt_str);
     }
   } 

   if (ws_micro_id.id.inst_id != MICRO_ID_NOP)
     {
       MicroInstParser* micro_parser = GetMicroInstParser();
       MicroInstTable* micro_inst_table = MicroInstDataPtr.dref();
       if (micro_inst_table == NULL) return NULL;
       micro = micro_inst_table->GetMicroInstData(ws_micro_id.id.inst_id);
       if (remove_trigs && micro != NULL)
	 {
	   const char* stripped_micro = NULL;
	   
	   stripped_micro = micro_parser->RemoveTriggerInsts((char*)micro);
	   stripped_micro = micro_parser->RemovePinReferenceInsts(stripped_micro);
	   if (stripped_micro != NULL)
	     {
	       int micro_only_len = strlen(stripped_micro);
	       int empty_strng = TRUE;
	       for (int mi =0; mi < micro_only_len && empty_strng; mi++) 
		 if (isspace(stripped_micro[mi]) == FALSE)
		   empty_strng = FALSE;
	       if (empty_strng)
		 micro = NULL;
	       else
		 micro = stripped_micro;
	     }
	   else
	     micro = NULL;
	 }
       
       if (!ws_micro_id.id.is_const || micro == NULL)
	 {
	   const char* micro_str = micro;
	   if (trigger_start > 0)
	     micro_str = EV_Buffer::Submit(micro);
	   
	   return micro_str;
	 }
     }
   else
     return NULL;
   
   if (micro)
     {
       const char* micro_str = micro;
       if (trigger_start > 0)
	 micro_str = EV_Buffer::Submit(micro);
       
       return micro_str;
     }
   else
     return EV_Buffer::Submit(rpt_str);
 }

#endif // !defined(STAND_ALONE)


//-------------------------------------------------------------------------------------------------------
// This method checks the loops to make sure the start/end types match. Returns true if the loops
// match and false if there is an error, also display error messages for error conditions. Used during
// patternEdit to verify loop
//-------------------------------------------------------------------------------------------------------
bool PatternLV::
CheckGenericLoops()
{
    bool loop_status = true;
    if (!Flags.p.ReferenceTableUsed) return true;
    MicroInstRefTable* ref_table = ReferenceTablePtr.dref();
    if (ref_table == NULL) return true;
    int status = 0;

    LoopErrorType LoopRefErr = LoopNoError;
    int numReferences  = ref_table->GetNumRefs();
    int addr = 0;
    int refType =0;
    MicroInstParser::ClearLoopCheck();
    for (int refIndex = 0; refIndex < numReferences && status ==0 && LoopRefErr == LoopNoError; refIndex++) {
	const char* name = NULL;
	PatternLV* ref_lv = NULL;
	int resolved_addr = 0;
	int ref_status = 0;
	    
	 status = ref_table->GetReferenceData (refIndex, name, addr, refType, ref_lv, resolved_addr, ref_status);
	 LoopRefErr = MicroInstParser::SubmitLoopRef(addr, refType);
    }
    if (LoopRefErr != LoopNoError || MicroInstParser::LoopCheckEmpty() == false) {
	// invalid loops found
	
	std::string loopInstr;
	std::string refInstr;
	PatternErrorObject* error_ptr = GetErrorPtr();
	if (error_ptr != NULL)  {
	    error_ptr->SetErrorLocation(addr);
	    refInstr = MicroInstParser::GetRefInstr(refType);
	    int loopStartLoc = -1;
	    int loopStartRefType = 0;
	    if (LoopRefErr == LoopNoError && MicroInstParser::LoopCheckEmpty() == false) {
		// the last loop start does not have a corresponding endloop
		MicroInstParser::PopLoopRef(loopStartLoc, loopStartRefType);
		loopInstr = MicroInstParser::GetRefInstr(loopStartRefType);
		error_ptr->SetErrorData(loopInstr.c_str());
		error_ptr->SetErrorLocation(loopStartLoc);
		error_ptr->SetErrorType(EVP_Error_MissingEndLoop);
		(void)error_ptr->CreateErrorMsg(0, TRUE, 0);
		return false;
	    }


	    
	    // error on loop /endloop
	    if (LoopRefErr != LoopMissingLoopStart && LoopRefErr != loopNestingError) {
		MicroInstParser::PopLoopRef(loopStartLoc, loopStartRefType);
		loopInstr = MicroInstParser::GetRefInstr(loopStartRefType);
	    }
		
	    switch (LoopRefErr) {
	    case LoopMismatchLoop: {
		error_ptr->SetErrorLocation(addr);
		error_ptr->SetErrorData(refInstr.c_str());
		error_ptr->SetPinInfo(EVP_PinNameUnused, loopInstr.c_str());
		error_ptr->SetErrorDataNum(loopStartLoc);
		error_ptr->SetErrorType(EVP_Error_LoopMismatch);
	        }
		break;
	    case LoopMissingLoopStart:
		error_ptr->SetErrorLocation(addr);
		error_ptr->SetErrorData(refInstr.c_str());
		error_ptr->SetErrorType(EVP_Error_LoopMissingLoopStart);
		break;
	    case loopNestingError: {
		MicroInstParser::PopLoopRef(loopStartLoc, loopStartRefType);
		MicroInstParser::CheckLoopTypes(loopStartRefType, loopStartLoc);
		LoopRefErr = MicroInstParser::SubmitLoopRef(addr, loopStartRefType);
		loopInstr = MicroInstParser::GetRefInstr(loopStartRefType);
		error_ptr->SetErrorLocation(addr);
		error_ptr->SetErrorData(loopInstr.c_str());
		error_ptr->SetErrorDataNum(loopStartLoc);
		error_ptr->SetErrorType(EVP_Error_LoopNesting);
	        }
		break;
	    }
	}
	
	(void)error_ptr->CreateErrorMsg(0, TRUE, 0);
	loop_status = false;
    }
    return loop_status;
}

  

/****************************************************************************/
/*                                                                          */
/****************************************************************************/
int PatternLV::
SetMicroInst (int vector_offset, const char* microinst, bool clearInst)

{
    int status = 0;

#if !defined(STAND_ALONE)
    MakeWSPermanent(); 
#endif // !defined(STAND_ALONE)

    if (microinst != NULL && (microinst[0] == '\0' || microinst[0] == ' ' && microinst[1] == '\0'))
    microinst = NULL;

  // save the current micro-instruction, it will be used to do the compile
  // time translation in the EndVectorData method.
  CurrentMicroInstr = microinst;

#if defined(STAND_ALONE)

#endif // defined(STAND_ALONE)

    MicroInstParser* micro_parser = GetMicroInstParser();
#if !defined(STAND_ALONE)
    UTL_TranslationType translation_type;
    translation_type  =  LV_MicroInstrOther;        

    micro_instr_id     previous_id;
#endif
    const char*              previous_inst	  = NULL;
    int                num_previous_refs  = 0;
    int                previous_ref_index = -1;

#if !defined(STAND_ALONE)
    previous_id.id.inst_id	= MICRO_ID_NOP;   // default the instruction to NOP
    previous_id.id.is_const = 1;    /* default to 1 for non other instructions (even if they are not const) */
    previous_id.id.repeat_count	= 0;
#endif
//    boolean is_action_changed = FALSE;
    bool opened_ws = FALSE;
    WSVectorDataStorage* ws_ptr	= GetWSPtr(opened_ws);
    if (ws_ptr == NULL)
    {
        PatternErrorObject* error_ptr = GetErrorPtr();
	if (error_ptr != NULL)
	    error_ptr->SetErrorType(EVP_Error_SetMicroInstNoWS);
	return -1;
    }


    const char* orig_extra_inst = NULL;
    int orig_extra_inst_len = 0;

#if !defined(STAND_ALONE)


    // the following code is used to determine if a micro instruction was previously used on this
    // vector and if so whether it had any references associated with it. This is used to determine
    // if the vectors micro instruction has to be modified, added or deleted.

    //int previous_rpt_count = 1;
    int id = ws_ptr->GetMicroInstId(vector_offset);        // get the previous micro inst for this vector
    if (id != -1)
    {
        previous_id.data = id;
        if (previous_id.id.inst_id != MICRO_ID_NOP && previous_id.id.inst_id < MICRO_ID_LAST)
        {                                                    // vector previously contained an micro instruction
            MicroInstTable* micro_inst_table = MicroInstDataPtr.dref();
            if (micro_inst_table != NULL)
            {
	        EVi_RefTable* label_rec = NULL;
		int num_labels = 0;

                previous_inst = micro_inst_table->GetMicroInstData(previous_id.id.inst_id);


		// Call Parse on previous micro instruction to set the type9 flag if there were type9 inst..
		// This causes Type9 micro instructions to be loaded and therefore reset
		// the apg bits. This will also set the TRIG/INIT/START/NEXT/HOLD/BEGIN/END bits if 
		// these instructions are used.
		int prev_inst_type = 0;
		micro_parser->Validate(previous_inst, prev_inst_type, num_labels, label_rec);
		if ((prev_inst_type & EVi_INSTR_MASK) == EVi_RPT_WITH_OTHER || (prev_inst_type & EVi_INSTR_MASK) == EVi_RPTP_WITH_OTHER ||
		    (prev_inst_type & EVi_INSTR_MASK) == EVi_VRPT_ONLY || (prev_inst_type & EVi_INSTR_MASK) == EVi_VRPT_WITH_OTHER) 
		  {
		    // previous instruction was a rpt get the repeat count value
		    //previous_rpt_count = micro_parser->Value();
		  }

		FreeRefTable(label_rec, num_labels);  
		if (clearInst == false) {
		    orig_extra_inst = micro_parser->GetExtraInstructions();
		    orig_extra_inst_len = (orig_extra_inst != NULL) ? strlen(orig_extra_inst) : 0;
		}
	    }

            MicroInstRefTable* ref_table = ReferenceTablePtr.dref();
            if (ref_table != NULL)
            {
                previous_ref_index = ref_table->GetRefIndex(vector_offset);
                if (previous_ref_index != -1)
                    num_previous_refs = ref_table->GetNumAddrRefs(previous_ref_index);
            }
        }
	/*else if (previous_id.id.repeat_count > 0)
	  // previous instruction was a rpt instruction
	  previous_rpt_count = previous_id.id.repeat_count;*/
	  
    }

    if (microinst == NULL)            // remove micro instruction, no new micro instruction was specified.
    {
        ws_ptr->RemoveMicroInstId(vector_offset);    // micro inst deleted, remove microinst id in work space
    }


#endif // !defined(STAND_ALONE)

    EVi_RefTable* label_rec = NULL;
    int num_labels = 0;
    int inst_type = 0;
    boolean ok = FALSE;
    char *parsed_micro = NULL;
    EVi_RefType ref_type = EVi_RefNone;

    if (microinst != NULL)
    {

	// The validate method checks the syntax of the micro instruction and returns the catagory and
	// label reference information if it is required. Mirco instrunctions that are repeats and NOPS
	// are encoded into the micro instuction id, all other micro instructions are stored in the
	// micro instruction table.

        // Create the parse_micro string big enough to Concatenate the trigger instructions if there
        // existed on the previous micro instr.  The concatenation will be done before submiting to
        // the micro-instruction table, this preserves the trailing , used for micro-instructions
        // which contain EVTRIG or EVINIT instructions.
	int parsed_micro_len = strlen(microinst);
	parsed_micro = (char *)alloca(parsed_micro_len +orig_extra_inst_len +3);
	strcpy(parsed_micro,microinst);
	ok = micro_parser->ParseAndUpdateMicoStr(parsed_micro, inst_type, num_labels, label_rec);
	if (!ok)
	{
	    PatternErrorObject* error_ptr = GetErrorPtr();
	    if (error_ptr != NULL)
	    {
		error_ptr->SetErrorData(microinst);
		error_ptr->SetErrorLocation(vector_offset);
		error_ptr->SetErrorType(EVP_Error_InvalidMicroInst);
	    }
        FreeRefTable(label_rec, num_labels);
	    return -1;
	}

#if !defined(STAND_ALONE)
	// check for invalid last vector in generic patterns.
	boolean invalid_last_instr = micro_parser->IsInvalidInstLastVector();
	if (Pattern_type.GetDataRatio() == EVP_ExecuteSource && invalid_last_instr && vector_offset == GetPatternSize() -1 )
	  {
	    int evo_line_number = 0;
	    GetEVOLineNumber(vector_offset, evo_line_number);

	    // get location where the micro instruction belongs.
	    PatternErrorObject* error_ptr = GetErrorPtr();
	    error_ptr->SetErrorData(microinst);
	    error_ptr->SetErrorDataNum(evo_line_number);
	    error_ptr->SetErrorType(EVP_Error_InvalidMicroInstLastVec);
	    status = -1;
	  }
	
#endif // !defined(STAND_ALONE)

	// check for valid Pinref type for DSP Send
	if (micro_parser->ContainsStart()) {
	  // make sure the Pinref Type is not SendRef (start can not be used for DSP Send);

	  EV_String errstring;
	  status = micro_parser->ValidStartPinRefType((const PatternLV*)this, errstring);
	  if (status != 0)
	    {
	      // the Pinref was not valid for the start micro-instruction, display an error message.
	      PatternErrorObject* error_ptr = GetErrorPtr();
	      if (error_ptr != NULL)
		{
		  error_ptr->SetErrorData(errstring.getString());
		  error_ptr->SetErrorLocation(vector_offset);
		  error_ptr->SetErrorType(EVP_Error_InvalidStartMicro);
		}
	    }
	}


        Int2dArray& SyncRefUsages = GetSyncRefUsagesSubObj();
        if (micro_parser->ContainsTrigger()) {
            VBitArray trigused = micro_parser->GetTrigUsed();
            VBitIterator bit_iterator(trigused);
            while (bit_iterator.Next()) {
                int syncrefid = bit_iterator.GetBitNumber();
                IntArray& trig_locs = SyncRefUsages[syncrefid];
		if (trig_locs.FindValue(vector_offset) < 0)
		    trig_locs[trig_locs.LargestDefined()+1] = vector_offset;
            }
        }
        if(micro_parser->ContainsTriggerInit()) {
            VBitArray initused = micro_parser->GetInitUsed();
            VBitIterator bit_iterator(initused);
            while (bit_iterator.Next()) {
                int syncrefid = bit_iterator.GetBitNumber();
                IntArray& init_locs = SyncRefUsages[syncrefid];
		if (init_locs.FindValue(vector_offset) < 0)
		    init_locs[init_locs.LargestDefined()+1] = vector_offset;
            }
        }



	EV_CachedRMicro = micro_parser->GetReducedMicro(vector_offset, this);
	ref_type = micro_parser->GetRefType();

#if defined(STAND_ALONE)
	// validate loop instructions
	LoopErrorType LoopRefStatus = MicroInstParser::SubmitLoopRef(vector_offset, ref_type);
	int loopStartLoc = -1;
	int loopStartRefType = 0;
	

	int uno_line_number = 0;
	std::string loopInstr;

	if (LoopRefStatus != LoopNoError) {

            PatternErrorObject* error_ptr = GetErrorPtr();
            if (error_ptr != NULL)  {
                error_ptr->SetErrorLocation(vector_offset);
		std::string  refInstr = MicroInstParser::GetRefInstr(ref_type);

		// error on loop /endloop
		if (LoopRefStatus != LoopMissingLoopStart && LoopRefStatus != loopNestingError) {
		    MicroInstParser::PopLoopRef(loopStartLoc, loopStartRefType);
		    GetEVOLineNumber(loopStartLoc, uno_line_number);
		    loopInstr = MicroInstParser::GetRefInstr(loopStartRefType);
		}
		
		switch (LoopRefStatus) {
		case LoopMismatchLoop: {
		    error_ptr->SetErrorData(refInstr.c_str());
		    error_ptr->SetPinInfo(EVP_PinNameUnused, loopInstr.c_str());
		    error_ptr->SetErrorDataNum(uno_line_number);
		    error_ptr->SetErrorType(EVP_Error_LoopMismatch);
 		    }
		    break;
		case LoopMissingLoopStart:
		    error_ptr->SetErrorData(refInstr.c_str());
		    error_ptr->SetErrorType(EVP_Error_LoopMissingLoopStart);
		    break;
		case loopNestingError: {
		    MicroInstParser::PopLoopRef(loopStartLoc, loopStartRefType);
		    MicroInstParser::CheckLoopTypes(loopStartRefType, loopStartLoc);
		    LoopRefStatus = MicroInstParser::SubmitLoopRef(vector_offset, ref_type);
		    GetEVOLineNumber(loopStartLoc, uno_line_number);
		    error_ptr->SetErrorData(refInstr.c_str());
		    error_ptr->SetErrorDataNum(uno_line_number);
		    error_ptr->SetErrorType(EVP_Error_LoopNesting);
		    }
		    break;
		}
	    }
            status = -1;

	}
#endif

	if (status == -1) 
	    return -1;

    }
    else
      {
	EV_CachedRMicro = 0;
	parsed_micro = (char *)alloca(orig_extra_inst_len +3);
	parsed_micro[0] = '\0';
      }

    micro_instr_id ws_micro_id;
    ws_micro_id.id.inst_id	= MICRO_ID_NOP; // default the instruction to NOP
    ws_micro_id.id.is_const = 1;    /* default to 1 for non other instructions (even if they are not const) */
    ws_micro_id.id.repeat_count	= 0;
    int repeat_count		= 1;                        // default to non repeating instruction count (1 count per inst)


    // now we create the micro instruction id by either encoding the RPT, NOP or adding
    // an entry to the micro instruction table and using the returned id. Note, that a
    // rpt instr that also contains a type2 or type3 instruction will be added to the
    // table and the repeat count will be encoded in the ID also.

    if (inst_type == EVi_OTHER || (inst_type & EVi_INSTR_MASK) == EVi_RPT_WITH_OTHER || (inst_type & EVi_INSTR_MASK) == EVi_RPTP_WITH_OTHER ||
	(inst_type & EVi_INSTR_MASK) == EVi_VRPT_ONLY || (inst_type & EVi_INSTR_MASK) == EVi_VRPT_WITH_OTHER ||
	(inst_type & EVi_INSTR_MASK) == EVi_SHD_WITH_OTHER || (orig_extra_inst_len > 0 && orig_extra_inst != NULL))

    {    // micro instruction is not NOP, store it in the table, (rpt with other instructions added to
        // it will also be stored in the table, i.e., rpt 10, dc1, if this case the repeat count will
        // also be stored in the micro inst id, so repeat values can be determined withoup parsing
        if (!Flags.p.MicroInstTableUsed)
        {
            Flags.p.MicroInstTableUsed = TRUE;
#if !defined(STAND_ALONE)
            MicroInstDataPtr   = new(BASE_TYPED_SHMINFO) MicroInstTable(); // create the micro instruction table
#else
            MicroInstDataPtr   = new MicroInstTable(); // create the micro instruction table
#endif // !defined(STAND_ALONE)
        }

        MicroInstTable* micro_inst_table = MicroInstDataPtr.dref();
        if (micro_inst_table == NULL)
        {
            PatternErrorObject* error_ptr = GetErrorPtr();
            if (error_ptr != NULL)
            {
                error_ptr->SetErrorData(microinst);
                error_ptr->SetErrorLocation(vector_offset);
                error_ptr->SetErrorType(EVP_Error_MicroInstInternalMicroTable);
            }
            return -1;
        }

#if !defined(STAND_ALONE)
        if (previous_inst == NULL || orig_extra_inst != NULL || strcmp(microinst, previous_inst) != 0)
        {

        // Concatenate the trigger instructions if there existed on the previous micro instr.
	if (orig_extra_inst_len > 0)
	  {
	    // add back the trigger instructions to the overall micro-instruction. The micro-instruction
	    // table stores both normal and trigger instructions, SetMicroInst only changes the normal
	    // micro-instructions, but we still need to store the origianl trigger instructions in the
	    // micro-instruction table. This code will add the trigger instructions back in.
	    if (parsed_micro[0] != '\0')
	      strcat(parsed_micro, ", ");
	    strcat(parsed_micro, orig_extra_inst);
	  }

            int id_inner		   = micro_inst_table->AddMicroInst(parsed_micro);        // new micro instruction for this vector
	    // previous_inst pointer is required to be updated if the total shared memory
	    // size is smaller than 64-byte. If the total shm size is smaller than 64-byte
	    // shm reallocation is happening by AddMicroInst method. This will cause
	    // previous_inst pinter to be strayed pointer. As a result, the previous
	    // instructor is not removed from microinstruction table on RemoveMicroInst method.
	    previous_inst = micro_inst_table->GetMicroInstData(previous_id.id.inst_id);

            ws_micro_id.id.inst_id = id_inner;
            if (previous_inst != NULL) {
                bool removed = micro_inst_table->RemoveMicroInst(previous_inst);    // micro inst modified, remove previous inst
		if (removed) {
		    // force the micro-instruction cache to be recreated for this pattern.
		    SetRemoveMicroCacheFlag(true);
		}
	    }
            SetFileDirtyBits(LV_MicroInstTableDirty);

            if (inst_type != EVi_OTHER)
            {
	      if ((inst_type & EVi_INSTR_MASK) == EVi_VRPT_ONLY || (inst_type & EVi_INSTR_MASK) == EVi_VRPT_WITH_OTHER)
		ws_micro_id.id.repeat_count = 0;
	      else
                ws_micro_id.id.repeat_count = micro_parser->Value();
	      
	      repeat_count          = micro_parser->Value();
            }
            // multiple instruction bit.
        }
        else
            ws_micro_id	= previous_id;                                // same micro instruction that was on this vector
#else
            int id_inner		   = micro_inst_table->AddMicroInst(parsed_micro);        // new micro instruction for this vector
            ws_micro_id.id.inst_id = id_inner;
            if (inst_type != EVi_OTHER)
            {
	      if ((inst_type & EVi_INSTR_MASK) == EVi_VRPT_ONLY || (inst_type & EVi_INSTR_MASK) == EVi_VRPT_WITH_OTHER)
		ws_micro_id.id.repeat_count = 0;
	      else
		ws_micro_id.id.repeat_count = micro_parser->Value();
	      repeat_count = micro_parser->Value();
            }
            SetFileDirtyBits(LV_MicroInstTableDirty);

#endif // !defined(STAND_ALONE)

        // set bit to zero for "other" instructions that do not contain repeat constants
	if (inst_type == EVi_OTHER || (inst_type & EVi_CONST_MASK) == 0) ws_micro_id.id.is_const = 0;

    }
    else
    {
        if (inst_type != EVi_NOP)
        {
  	    ws_micro_id.id.is_const = 0;
            repeat_count = micro_parser->Value();
            ws_micro_id.id.repeat_count	= repeat_count;
            if ((inst_type & EVi_INSTR_MASK) == EVi_RPT_ONLY)
            {
	        if ((inst_type & EVi_CONST_MASK) == EVi_DPMPIPELINE)
		{
  	           Flags.p.ContainsPiplelineInstrs = true;
		   ws_micro_id.id.inst_id = MICRO_ID_RPT_DPM;
 		   ws_micro_id.id.is_const = 1;    /* this is a symbolic const instruction. */
                   ws_micro_id.id.repeat_count = 0; // get the repeat value from the system pipeline.
		   if (Flags.p.ContainsMultipleSlices) {
		       // error RPT SendPipeline is not valid in a Multi time domain pattern
		       // get location where the micro instruction belongs.
		       PatternErrorObject* error_ptr = GetErrorPtr();
		       int evo_line_number = 0;
		       GetEVOLineNumber(vector_offset, evo_line_number);
		       error_ptr->SetErrorData(microinst);
		       error_ptr->SetErrorDataNum(evo_line_number);
		       error_ptr->SetErrorType(EVP_Error_InvalidMTDRptInstruction);
		       return -1;
		   }
		}
		else if ((inst_type & EVi_CONST_MASK) == EVi_MATCHPIPELINE)
		{
  	           Flags.p.ContainsPiplelineInstrs = true;
		   ws_micro_id.id.inst_id = MICRO_ID_RPT_MATCH;
		   ws_micro_id.id.is_const = 1;    /* this is a symbolic const instruction. */
                   ws_micro_id.id.repeat_count = 0; // get the repeat value from the system pipeline.
		   if (Flags.p.ContainsMultipleSlices) {
		       // error RPT SendPipeline is not valid in a Multi time domain pattern
		       PatternErrorObject* error_ptr = GetErrorPtr();
		       int evo_line_number = 0;
		       GetEVOLineNumber(vector_offset, evo_line_number);
		       error_ptr->SetErrorData(microinst);
		       error_ptr->SetErrorDataNum(evo_line_number);
		       error_ptr->SetErrorType(EVP_Error_InvalidMTDRptInstruction);
		       return -1;
		   }
		}
		else
		   ws_micro_id.id.inst_id = MICRO_ID_RPT;


#if !defined(STAND_ALONE)
		if (previous_id.id.inst_id == ws_micro_id.id.inst_id)
                {   // check to see if the change is from even -> even or odd -> odd count, otherwise retranslate
			translation_type = LV_MicroInstrRpt;
                }
#endif // !defined(STAND_ALONE)
            }
        }


#if !defined(STAND_ALONE)
        if (previous_inst != NULL)
        {
            MicroInstTable* micro_inst_table = MicroInstDataPtr.dref();
            if (micro_inst_table == NULL)
            {
                PatternErrorObject* error_ptr = GetErrorPtr();
                if (error_ptr != NULL)
                {
                    error_ptr->SetErrorData(microinst);
                    error_ptr->SetErrorLocation(vector_offset);
                    error_ptr->SetErrorType(EVP_Error_MicroInstInternalMicroTable);
                }
                return -1;
            }

            bool removed = micro_inst_table->RemoveMicroInst(previous_inst);        // micro inst changed to rpt or nop, remove previous
	    if (removed) {
		// force the micro-instruction cache to be recreated for this pattern.
		SetRemoveMicroCacheFlag(true);
	    }

            SetFileDirtyBits(LV_MicroInstTableDirty);
        }
#endif // !defined(STAND_ALONE)

        // instruction from the table.
    }


    if (ref_type != EVi_RefNone && !Flags.p.ReferenceTableUsed)
    {
        Flags.p.ReferenceTableUsed = TRUE;
#if !defined(STAND_ALONE)
        ReferenceTablePtr  = new(BASE_TYPED_SHMINFO) MicroInstRefTable();
#else
        ReferenceTablePtr  = new MicroInstRefTable();
#endif // !defined(STAND_ALONE)
    }

    int ref_sort_required = FALSE;
    boolean remove_old_ref = TRUE;
    if (ref_type != EVi_RefNone || num_previous_refs >0)
    {
        MicroInstRefTable* ref_table = ReferenceTablePtr.dref();
        if (ref_table == NULL)
        {
            FreeRefTable(label_rec, num_labels);    // num labels is newed by validate, this will remove it
            PatternErrorObject* error_ptr = GetErrorPtr();
            if (error_ptr != NULL)
            {
                error_ptr->SetErrorData(microinst);
                error_ptr->SetErrorLocation(vector_offset);
                error_ptr->SetErrorType(EVP_Error_MicroInstInternalRefTable);
            }
            return -1;
        }

	SetFileDirtyBits(LV_MicroInstRefTableDirty);

	if (num_labels == 0)
	  {
	    // we have a reference which does not directly contain a label (ie, EndLoopA)
              if (ref_type != EVi_RefNone)
              {
#if !defined(STAND_ALONE)
                  if (num_previous_refs  == 1) {
                      // change the existing reference type
                      ref_table->ChangeRef(previous_ref_index, NULL, ref_type);
                      remove_old_ref = FALSE;
                  }
                  else
#endif // !defined(STAND_ALONE)
                  {	
                      // add new reference
                      ref_table->AddRef(NULL, vector_offset, ref_type);
                      ref_sort_required = TRUE;
                  }
              }
	  }
	else {

	  // we now have the micro instruction id and the micro instruction table has been updated. Now
	  // update the micro instruction reference table. Depending on the previous micro instruction
	  // (if any) that was on the vector the reference table entry to be added, modified or removed.
	  
	  // add the new references or modify existing references.

	  int count = 0;
	  for (count = 0; count < num_labels; count++)
	    {
#if !defined(STAND_ALONE)
	      if (count < num_previous_refs)
		{                                // modify the data for the existing reference
		  ref_table->ChangeRef(previous_ref_index, label_rec[count].label, ref_type);
		  previous_ref_index++;
		}
	      else
#endif // !defined(STAND_ALONE)
		{

		  ref_table->AddRef(label_rec[count].label, vector_offset, ref_type);
		  ref_sort_required = TRUE;
		}

	    }
	}

#if !defined(STAND_ALONE)
        // remove old unused references

	for (int count = num_labels; count<num_previous_refs; count++)
        {
	  if (remove_old_ref) {
            ref_table->RemoveRefI(previous_ref_index);        // remove old unused references
	    previous_ref_index++;
	  }
        }
#endif // !defined(STAND_ALONE)

        if (ref_sort_required)
            if (work_space_mode == EV_WS_RANDOM)
                ref_table->SortRefTable();                        // reference was added, sort the table
    }


    FreeRefTable(label_rec, num_labels);                // num labels is newed by validate, this will remove it




#if defined (STAND_ALONE)

    int istatus = 0;
    if (microinst != NULL)
	istatus = ws_ptr->SetMicroInstId(vector_offset, ws_micro_id.data);     // set the workspace microinst id

    if (status == 0)
      status = istatus;

#endif // defined (STAND_ALONE)


#if !defined(STAND_ALONE)

    if (IsScanPattern())
      SetLoaderStatus(EVP_ScanMicroDirty);

    int istatus = 0;
    if (parsed_micro != NULL)
	istatus = ws_ptr->SetMicroInstId(vector_offset, ws_micro_id.data);     // set the workspace microinst id

    if (status == 0)
      status = istatus;

    if (status == 0)
      {
 	if (GetGenericPatternFlag())
	  // the pattern needs to be retranslated (split could change, mark everything dirty)
	  ChangeNotify(EVP_PatternStale, EVP_PatLVMarkDirty);
	else
	  ChangeNotify((EVP_PatternLVStatus)(EVP_StaleWSUI | EVP_StaleWSUIRefs), EVP_PatLVMarkDirty);
      }

    if (status == 0 && Flags.p.SourceLV && ws_micro_id.data != previous_id.data) status = TranslateVector(translation_type, vector_offset);
    if (status != 0) {
      // clear the bad micro-instruction, set it to a nop
      ws_micro_id.id.inst_id	= MICRO_ID_NOP; // default the instruction to NOP
      ws_micro_id.id.is_const = 1;    /* default to 1 for non other instructions (even if they are not const) */
      ws_micro_id.id.repeat_count	= 0;
      istatus = ws_ptr->SetMicroInstId(vector_offset, ws_micro_id.data);     // set the workspace microinst id
    }
      


    // update the SegmentLookup data
    EV_SegmentLookup* segment_lookup = GetSegmentLookupI();
    if (segment_lookup != NULL && (ArtSegmentTest == FALSE || segment_lookup->CompileInProgress() == FALSE) &&
	(work_space_mode == EV_WS_RANDOM || ArtSegmentTest == TRUE))
      {
	EVP_VectorID vectorid = GetVectorID(vector_offset);
	int vectoridv = (int)vectorid;
	segment_lookup->IncrementalEdit(vector_offset, EV_SegIncChange, vectoridv, EV_CachedRMicro);
	LVFileDirtyBits |= LV_SegmentLookupDirty;
      }


#endif // !defined(STAND_ALONE)

    return status;
}


// ===========================================================================================
// ===========================================================================================
//  The following functions are for compiling/modifying pattern vector comments
// ===========================================================================================
// ===========================================================================================


//-------------------------------------------------------------------------------------------------------
// This method Sets the comment data for a vector in the work space
// The method will return 0 upon successful completion and -1 (non zero) if there is a error.
//-------------------------------------------------------------------------------------------------------
int PatternLV::
AddComments (int vector_offset, 
	     ConstCharPtrArray* comments, 
	     VIntArray* comment_types,
	     int num_comments)
{
#if !defined(STAND_ALONE)
  MakeWSPermanent();
  if (Flags.p.CacheDecompileData)
      CachedCommentVectorNum = -1;
#endif // !defined(STAND_ALONE)
  
  int num_lcomments = comments->LargestDefined() +1;
  if (comments == NULL || comment_types == NULL || num_lcomments == 0)
    return 0;

  VectorCommentData comment_data;
  bool opened_ws = FALSE;
  WSVectorDataStorage* ws_ptr	= GetWSPtr(opened_ws);
  if (ws_ptr == NULL)
    {
      PatternErrorObject* error_ptr = GetErrorPtr();
      if (error_ptr != NULL)
	error_ptr->SetErrorType(EVP_Error_SetCommentNoWS);
      return -1;
    }
  
  int status	= ws_ptr->GetCommentData(vector_offset, comment_data);
  if (status == 0)
    {
      for (int comment_index = 0; comment_index < num_comments; comment_index++)
	{
	  const char* comment = (*comments)[comment_index];
	  EV_VectorCommentType comment_type =  (EV_VectorCommentType)(*comment_types)[comment_index];
	  comment_data.AddComment(comment, FALSE, comment_type);   // add the comment to the end of the list
	}
      
    }

  status = ws_ptr->SetCommentData(vector_offset, comment_data);
  if (status != 0)
    {
      PatternErrorObject* error_ptr = GetErrorPtr();
      if (error_ptr != NULL)
	error_ptr->SetErrorType(EVP_Error_InternalSetComment);
    }
  
  //    if (SourceLV) status = TranslateVector(LV_CommentChange, vector_offset);
  return status;
}


/****************************************************************************/
/*                                                                          */
/****************************************************************************/
int PatternLV::
SetComment (int vector_offset, const char* comment, EV_VectorCommentType comment_type, int occurance)

{
#if !defined(STAND_ALONE)
    MakeWSPermanent();
    if (Flags.p.CacheDecompileData)
	CachedCommentVectorNum = -1;
#endif // !defined(STAND_ALONE)

    if ((comment == NULL) || (strlen (comment) < 1))
	return 0;

    VectorCommentData comment_data;
    bool opened_ws = FALSE;
    WSVectorDataStorage* ws_ptr	= GetWSPtr(opened_ws);
    if (ws_ptr == NULL)
    {
        PatternErrorObject* error_ptr = GetErrorPtr();
	if (error_ptr != NULL)
	    error_ptr->SetErrorType(EVP_Error_SetCommentNoWS);
	return -1;
    }


    int status			= ws_ptr->GetCommentData(vector_offset, comment_data);
    if (status == 0)
    {
        int num_comments = comment_data.GetNumComments();
        int single_line = FALSE;
        if (occurance == num_comments || occurance == -1)
            comment_data.AddComment(comment, single_line, comment_type);   // add the comment to the end of the list
        else
        {
            if (occurance < num_comments)
                comment_data.ChangeCommentText(comment, occurance, comment_type);
            else
            {
                PatternErrorObject* error_ptr = GetErrorPtr();
                if (error_ptr != NULL)
                    error_ptr->SetErrorType(EVP_Error_SetCommentOccur);
                return -1;
            }
        }
    }
    else
    {
        int num_comments = comment_data.GetNumComments();
        int single_line = FALSE;
        comment_data.AddComment(comment, single_line, comment_type);     // no existing comment add the comment
    }


    status = ws_ptr->SetCommentData(vector_offset, comment_data);
    if (status != 0)
    {
        PatternErrorObject* error_ptr = GetErrorPtr();
        if (error_ptr != NULL)
            error_ptr->SetErrorType(EVP_Error_InternalSetComment);
    }

    return status;
}


//-------------------------------------------------------------------------------------------------------
// Returns a vector of WFTRefids for the pattern. This is needed when checking the domains in a tightly 
// coupled domain group.  The return value will be false if there is an error.
//-------------------------------------------------------------------------------------------------------
bool PatternLV::
GetWFRefIds(std::vector<int>& wftrefids)
{
    bool status = false;
    if (Pattern_type.GetDataRatio() != EVP_ExecuteSource) return false;
    bool opened_ws = FALSE;
    WSVectorDataStorage* ws_ptr	= GetWSPtr(opened_ws, TRUE);
    if (ws_ptr == NULL) return false;
    
    if (opened_ws)
	{
	    ws_ptr->DeselectAllVectorComponents ();
	    ws_ptr->SelectVectorComponent(EV_VECTOR_WIDNUM);
	}

    int* lvectorid_to_gvectorid = NULL;
#if !defined(STAND_ALONE)
    IntArray* ltog_vectorid = (IntArray*) GetLtoGVectorIds();
    if (ltog_vectorid != NULL) 
	lvectorid_to_gvectorid = ltog_vectorid->GetArray();
    if (lvectorid_to_gvectorid == NULL) return false;
#endif



    int num_blocks = ws_ptr->GetNumBlocks();
    for (int block = 0; block < num_blocks; block++) {
	int block_offset = 0;
	int block_size = 0;
	int* lvectorids = ws_ptr->GetIdNumberBlockData(block, block_offset, block_size);
	if (lvectorids == NULL) return false;
		
	// loop through all the vectors and the get the wftrefid for each vector.
	for (int vec_index = 0; vec_index < block_size; vec_index++) {
	    int lvectorid = lvectorids[vec_index];

#if defined(STAND_ALONE)
	    EVP_VectorID vector_id(lvectorid, EVP_ID_VectorID);
#else
	    EVP_VectorID vector_id(lvectorid_to_gvectorid[lvectorid]);
#endif

	    const char* wftname = vector_id.GetWFTName();
	    if (wftname == NULL) return false;

#if defined(STAND_ALONE)
            EVP_PatternGroup* domain_pins_pg_ptr = GetPGDomainPinsPtr();
	    int domainIndex = domain_pins_pg_ptr->GetDomainIndex(GetDomainId());
	    WFTRefID wftrefid(wftname, domainIndex);
#else
	    WFTRefID wftrefid(wftname);
#endif
	    int wftrefidv = (int)wftrefid;
	    wftrefids.push_back(wftrefidv);
	}
    }

    return true;
}


//-------------------------------------------------------------------------------------------------------
// Returns the vector count for each vector the pattern. This is needed when checking the domains in a tightly 
// coupled domain group.  The return value will be false if the pattern contains instructions other than
// rpt and nop.
//-------------------------------------------------------------------------------------------------------
bool PatternLV::
GetVecCounts(std::vector<int>& vec_counts)
{
    bool status = true;
    if (Pattern_type.GetDataRatio() != EVP_ExecuteSource) return false;
    bool opened_ws = FALSE;
    WSVectorDataStorage* ws_ptr	= GetWSPtr(opened_ws, TRUE);
    if (ws_ptr == NULL) return false;
    
    if (opened_ws) {
	ws_ptr->DeselectAllVectorComponents ();
	ws_ptr->SelectVectorComponent(EV_VECTOR_MICROINST);
    }
    
    int num_blocks = ws_ptr->GetNumBlocks();
    for (int block = 0; block < num_blocks && status == true; block++) {
	int block_offset = 0;
	int block_size = 0;
	int* microids = ws_ptr->GetMicroInstBlockData(block, block_offset, block_size);
	if (microids == NULL) return false;
	
	// loop through all the vectors and the get the wftrefid for each vector.
	for (int vec_index = 0; vec_index < block_size && status == true; vec_index++) {
	    micro_instr_id microid;
	    microid.data = microids[vec_index];
	    int count = GetMicroIdRptCount(this, microid);
	    if (count == 1 && microid.id.inst_id >= 0 && !(microid.id.inst_id == MICRO_ID_NOP || microid.id.inst_id == MICRO_ID_RPT))
		status = false;
	    
	    vec_counts.push_back(count);
	}
        
        // update the counts for scan patterns, the count for a scan vector is the ChainLen of that vector
        if (IsScanPattern() && status == true) {
            VectorOffsetData *vector_block = (*ws_ptr->GetOffsetArray())[block].dref();
            if (vector_block == NULL) return false;
            if (vector_block->IsScanBlock()) {
                int64* scan_offsets = vector_block->GetScanOffsets();
                if (scan_offsets == NULL) return false;
                for (int vec_index = 0; vec_index < block_size && status == true; vec_index++) {
                    if (scan_offsets[vec_index] != 0) {
                        // this vector is a scan vector, get the scanDefintion to determine the chainLen
                        int scan_def_index = scan_offsets[vec_index] & WS_SCAN_OFFSET_MASK;
                        WSScanDefinition& scanDef = vector_block->GetScanDefintion(scan_def_index);
                        int count = scanDef.ScanChainLength;
                        // update count for scan vectors.
                        vec_counts[vec_index+block_offset] = count;
                    }
                }
            }
        }
    }
    
    return status;
}




//=========================================================================================================================
//=========================================================================================================================
// The following methods are used to process cell transitions during vector compile
//=========================================================================================================================
//=========================================================================================================================

//-------------------------------------------------------------------------------------------------------
// ProcessScanCellTransitions - Increments/Decrements the CellTransition object for the
// from/to transition specified in the scan_chain.
//-------------------------------------------------------------------------------------------------------
void PatternLV::
ProcessScanCellTransitions (int pin, int16* scan_chain, int num_elements, int usage, int increment)
{
    if (Pattern_type.GetDataRatio() >= 2)
    return;

  CellTransitionTable.SetPagedIn(TRUE);
  EV_IdTransitTbl* transition_table = CellTransitionTable.GetTransitionTable(pin);


  int16*  PinScanIDToCellId = NULL;
  EVP_ScanSupportData* scanSubObj = GetScanSupportData();
  if (scanSubObj != NULL) {
      Word2dArray& scan_lookup =  scanSubObj->GetScanidToCellidLookup();
      PinScanIDToCellId = (int16*)scan_lookup[pin].GetArray();
  }

  if (transition_table != NULL)
    {
      for (int index = 0; index < num_elements-1; index++)
	{
	  // get the cellid of the from scan element

	  int fscan_rec_index = index / 4;
	  int fscan_shift = (index % 4)*2;
	  int16 fdata_mask = 0x3 << fscan_shift;
	  int fscanid = (scan_chain[fscan_rec_index] & fdata_mask) >> fscan_shift;
	  int from_cellid = PinScanIDToCellId[fscanid];

	  
	  int tscan_rec_index = (index +1) / 4;
	  int tscan_shift = ((index +1) % 4)*2;
	  int16 tdata_mask = 0x3 << tscan_shift;
	  int tscanid = (scan_chain[tscan_rec_index] & tdata_mask) >> tscan_shift;
	  int to_cellid = PinScanIDToCellId[tscanid];
	  
	  if (increment)
#if !defined(STAND_ALONE)
	    (*transition_table)[from_cellid][to_cellid] += usage;
	  else
	    (*transition_table)[from_cellid][to_cellid] -= usage;
#else
	    transition_table->IncrementUsage(from_cellid,to_cellid, usage);
	  else
	    transition_table->IncrementUsage(from_cellid,to_cellid, -usage);

#endif //!defined(STAND_ALONE)

	}
    }
}

//-------------------------------------------------------------------------------------------------------
// Process all the Cell to Cell transitions within the scan chains for all the
// scan pin the signal header.
//-------------------------------------------------------------------------------------------------------
void PatternLV::
ProcessScanTransitions(EVO_SignalHeader* sh,  int num_pins, int usage, int increment)
{
    if (Pattern_type.GetDataRatio() >= 2)
	return;

  int num_signals	= sh->GetNumSignals();
  int max_scan_chain_size = sh->GetMaxScanChainLength();

  for (int sig_index = 0; sig_index < num_signals; sig_index++)
    {
      const BaseSignalHeaderRec *rec = sh->GetSignalHeaderRec(sig_index);
      ev_signal_header_type type = rec->GetType();
      if (type == EV_SIGNAL_HEADER_SCAN_REC)
	{
	  int pin = rec->GetWSIndex();
	  if (pin < num_pins)
	    {
	      int16* scan_pin_data = &MultiAliasData[pin][0];
	      ProcessScanCellTransitions(pin, scan_pin_data, max_scan_chain_size, usage, increment);
	    }
	}
    }

  LVFileDirtyBits |= LV_WFTransitInfoDirty;
}


//-------------------------------------------------------------------------------------------------------
// PrepareScanTransitions - Prepares the vector data arrays that are used with the ProcessCellTransitions
// method so they contains the data to process the transitions between the last element of the
// scan chain for the previous vector to the first element of the chain for the current vector.
// The transitions in the scan chain are processed by the ProcessScanCellTransitions method.
// The sh prarameter is used to determine which pins are scan pins. The vector parameter is
// an I/O parameter in which the contents for the scan pins will be updated. If the from_vector
// parameter is TRUE, the method will copy the last element of the scan chain into the vector.
// if the from_vector is FALSE, the method will copy the first element of the scan chain into
// the vector.
//-------------------------------------------------------------------------------------------------------
void PatternLV::
PrepareScanTransitions(EVO_SignalHeader* sh, int16* vector, int num_pins, int from_vector)
{
    if (Pattern_type.GetDataRatio() >= 2)
    return;

  int num_signals	= sh->GetNumSignals();
  int max_scan_chain_size = sh->GetMaxScanChainLength();
  for (int sig_index = 0; sig_index < num_signals; sig_index++)
    {
      const BaseSignalHeaderRec *rec = sh->GetSignalHeaderRec(sig_index);
      ev_signal_header_type type = rec->GetType();
      if (type == EV_SIGNAL_HEADER_SCAN_REC)
	{
	  int pin = rec->GetWSIndex();
	  if (pin < num_pins)
	    {
	      int16* scan_pin_data = &MultiAliasData[pin][0];

	      int16*  PinScanIDToCellId = NULL;
	      EVP_ScanSupportData* scanSubObj = GetScanSupportData();
	      if (scanSubObj != NULL) {
		  Word2dArray& scan_lookup =  scanSubObj->GetScanidToCellidLookup();
		  PinScanIDToCellId = (int16*)scan_lookup[pin].GetArray();
	      }

	      if (from_vector) {
		  int scan_rec_index = (max_scan_chain_size-1) / 4;
		  int scan_shift = ((max_scan_chain_size-1) % 4)*2;
		  int16 data_mask = 0x3 << scan_shift;
		  int scanid = (scan_pin_data[scan_rec_index] & data_mask) >> scan_shift;
		  int lcellid = PinScanIDToCellId[scanid];

		  vector[pin] = lcellid;
	      }
	      else {
		  
		  int scanid = (scan_pin_data[0] & 0x3);
		  int lcellid = PinScanIDToCellId[scanid];
		  vector[pin] = lcellid;
	      }
	    }
	}
    }
}


//-------------------------------------------------------------------------------------------------------
// Process all the Cell to Cell transitions within the MultiAliasData for all pins with a 
// DataRatio > 2.
//-------------------------------------------------------------------------------------------------------
void PatternLV::
ProcessMultiAliasDataTransitions(EVO_SignalHeader* sh,  int num_pins, int usage, int increment)
{
    if (sh->GetMaxDataRatio() < 2)
	return;

  int num_signals	= sh->GetNumSignals();

  for (int sig_index = 0; sig_index < num_signals; sig_index++)
    {
      const BaseSignalHeaderRec *rec = sh->GetSignalHeaderRec(sig_index);
      int dataRatio = rec->GetDataRatio();
      if (dataRatio >= 2)
	{
	  int pin = rec->GetWSIndex();
	  if (pin < num_pins)
	    {
	      int16* pin_data = &MultiAliasData[pin][0];
	      ProcessMultiAliasDataCellTransitions(pin, pin_data, dataRatio, usage, increment);
	    }
	}
    }

  LVFileDirtyBits |= LV_WFTransitInfoDirty;
}



//-------------------------------------------------------------------------------------------------------
// ProcessMultiAliasDataCellTransitions - Increments/Decrements the CellTransition object for the 
// from/to transition specified in the MulitAliasData pin (DataRatio > 2). (from transition ma_vec_data[0]->ma_vec_data[1]
// is the first transition, the last transition is ma_vec_data[data_ratio -2] -> ma_vec_data[data_ratio -1].
//-------------------------------------------------------------------------------------------------------
void PatternLV::
ProcessMultiAliasDataCellTransitions (int pin, int16* ma_vec_data, int data_ratio, int usage, int increment)
{
    if (data_ratio < 2)
    
    CellTransitionTable.SetPagedIn(TRUE);
    EV_IdTransitTbl* transition_table = CellTransitionTable.GetTransitionTable(pin);

    if (transition_table != NULL) {
	for (int index = 0; index < data_ratio-1; index++)  {
	    // get the cellid of the from element
	    int from_cellid = ma_vec_data[index];
	    int to_cellid = ma_vec_data[index+1];
	    if (from_cellid == -1 || to_cellid == -1) continue;
	  
	    if (increment)
#if !defined(STAND_ALONE)
		(*transition_table)[from_cellid][to_cellid] += usage;
	    else
		(*transition_table)[from_cellid][to_cellid] -= usage;
#else
	        transition_table->IncrementUsage(from_cellid,to_cellid, usage);
	    else
	        transition_table->IncrementUsage(from_cellid,to_cellid, -usage);
	    
#endif //!defined(STAND_ALONE)
	    
	}
    }
}



//-------------------------------------------------------------------------------------------------------
// PrepareMultiAliasDataTransitions - Prepares the vector data arrays that are used with the ProcessCellTransitions
// method so they contains the data to process the transitions between the last element of the
// DataRatio for the previous vector to the first element of the DataRatio for the current vector.
// The transitions in the pins which have DataRatio > 1 are processed by the ProcessDataRatioCellTransitions 
// method.  The sh prarameter is used to determine which pins have DataRatio > 1. The vector parameter is
// an I/O parameter in which the contents for the pins with DataRato > 1 will be updated. If the from_vector
// parameter is TRUE, the method will copy the last element of the MultiAliasData into the vector.
// if the from_vector is FALSE, the method will copy the first element of the MultiAliasData into
// the vector.
//-------------------------------------------------------------------------------------------------------
void PatternLV::
PrepareMultiAliasDataTransitions(EVO_SignalHeader* sh, int16* vector, int num_pins, int from_vector)
{
    if (sh->GetMaxDataRatio() < 2)
	return;
    
    int num_signals	= sh->GetNumSignals();
    for (int sig_index = 0; sig_index < num_signals; sig_index++) {
	const BaseSignalHeaderRec *rec = sh->GetSignalHeaderRec(sig_index);
	int dataRatio = rec->GetDataRatio();
	if (dataRatio > 1) {
	    int pin = rec->GetWSIndex();
	    if (pin < num_pins) {
		int16* pin_data = &MultiAliasData[pin][0];
		if (from_vector) 
		    vector[pin] = pin_data[dataRatio-1];
		else 
		    vector[pin] = pin_data[0];
	    }
	}
    }
}


//-------------------------------------------------------------------------------------------------------
// Increments/Decrements the CellTransition object for the from/to transition specified.
//-------------------------------------------------------------------------------------------------------
void PatternLV::
ProcessCellTransitions (int16* from_cell_ids, int16* to_cell_ids, int num_pins, int usage, int increment, bool allpins)
{
    if (Pattern_type.GetDataRatio() >= 2)
    return;

  int* normal_pin_to_mux = NULL;

  CellTransitionTable.SetPagedIn(TRUE);
  for (int pin = 0; pin < num_pins; pin++)
    {
      // If the vector is a scan vector only get the transitions for the non scan pins.
      // If not a scan vector process the transitions for all pins.
	if ((Flags.p.VectorContainsScanPins == FALSE || allpins) || (Flags.p.VectorContainsScanPins && MultiAliasData[pin].empty() == true))
	{
	  EV_IdTransitTbl* transition_table = CellTransitionTable.GetTransitionTable(pin);
	  if (transition_table != NULL)
	    {
              int target_pin = pin;

	      // get the cellid of the from vector for this pin
	      int from_cellid = from_cell_ids[target_pin];
	      int to_cellid = from_cellid;
	      if (from_cell_ids != to_cell_ids)
		// get the cellid of the to vector for this pin
		to_cellid = to_cell_ids[target_pin];

	      if (to_cellid == -1 || from_cellid == -1) continue;
	      if (increment)
#if !defined(STAND_ALONE)
		(*transition_table)[from_cellid][to_cellid] += usage;
	      else
		(*transition_table)[from_cellid][to_cellid] -= usage;
#else
	      transition_table->IncrementUsage(from_cellid,to_cellid, usage);
	      else
		transition_table->IncrementUsage(from_cellid,to_cellid, -usage);

#endif //!defined(STAND_ALONE)
	    }
	}
    }
  LVFileDirtyBits |= LV_WFTransitInfoDirty;
}


//====================================================================================================================
//    The following functions are used for processing scan patterns.
//====================================================================================================================


//-------------------------------------------------------------------------------------------------------
// Returns TRUE if the specified signal header is compatible with the ScanHeaders that
// are already used by this program.
//-------------------------------------------------------------------------------------------------------
int PatternLV::
SignalHeaderCompatible(EVO_SignalHeader* sh)
{

  int compatible = TRUE;
  EV_Pgid new_header_pins = sh->GetSignalPins();
  EV_HeaderIdArray& ScanHeaderIds = GetScanHeaderIdsSubObj();
  int num_header_ids = ScanHeaderIds.LargestDefined() +1;
  int scan_header_index = 0;
  for  (scan_header_index = 0; scan_header_index < num_header_ids && compatible == TRUE; scan_header_index++)
    {
      if (ScanHeaderIds[scan_header_index].Valid())
	{
	  EVO_SignalHeader* old_sh = ScanHeaderIds[scan_header_index].GetHeader();
	  tr_assert(sh != NULL);
	  if (new_header_pins != old_sh->GetSignalPins())
	    {
	      compatible = FALSE;
	      PatternErrorObject* error_ptr = GetErrorPtr();
	      if (error_ptr != NULL)
		{
		  const char* old_sh_name = old_sh->GetName();
		  const char* sh_name = sh->GetName();
		  int message_len = strlen(old_sh_name) +2 + strlen(sh_name);
		  message_len += sizeof ("Incompatible scan signal header found, SignalHeader '%s', has different pins than SignalHeader '%s'");
		  char* message = new char[message_len+1];
		  sprintf (message, "Incompatible scan signal header found, SignalHeader '%s', has different pins than SignalHeader '%s'",
			   sh_name, old_sh_name);
		  error_ptr->SetErrorData(message);
		  error_ptr->SetErrorType(EVP_Error_IncompatibleScanHeader);
		  delete [] message;
		}
	    }
	}
    }

  return compatible;
}

//--------------------------------------------------------------------------------
// Update the contents of the pin_types array in PatternLV and the WorkSpace. This
// Method adds the ScanPin types to the pin_types array.
//--------------------------------------------------------------------------------
int PatternLV::
UpdatePinTypesForScan (EVO_SignalHeader* sh)
{
  EV_HeaderIdArray& ScanHeaderIds = GetScanHeaderIdsSubObj();
  int scan_chain_len = sh->GetMaxScanChainLength();
  int header_id = (int)sh->GetHeaderId();
  if (scan_chain_len > 0)
    {
      int orig_num_scan_headers = ScanHeaderIds.LargestDefined() +1;

      // make sure this signal header is compatible with the other scan
      // signal headers that are used in this pattern.
      if (SignalHeaderCompatible(sh) == FALSE)
	return -1;

      // update the pin_types for the scan pins that are contained in this
      // scan header.
      int num_signals = sh->GetNumSignals();
      for (int rindex = 0; rindex < num_signals; rindex++)
	{
	  BaseSignalHeaderRec* rec = sh->GetSignalHeaderRec(rindex);
	  if (rec->GetType() == EV_SIGNAL_HEADER_SCAN_REC)
	    {
	      int ws_index = rec->GetWSIndex();
	      pin_types[ws_index] = EV_WS_SCAN_PIN;
	    }
	}


#if !defined(STAND_ALONE)
      //// tell all the threads which contain this pattern that they contain
      //// scan patterns.
      //EVO_TIPattern* tipat = (EVO_TIPattern*)TIPatternPtr.dref();
      //int num_ancs = tipat->NumAncestors();
      //BaseStatusObj *ancestor = NULL;
      //for (int ii = 0; ii < num_ancs; ii++)
      //  {
      //    ancestor = tipat->GetAncestor(ii);
      //    if (ancestor != NULL)
      //      {
      //        if (ancestor->GetType() == EV_THREAD)
      //  	{
      //  	  EVO_Thread *thread = (EVO_Thread *) ancestor;
      //  	  thread -> IncScanPatternCount();
      //  	}
      //      }
      //  }
#endif // !defined(STAND_ALONE)
    }

  return 0;
}

//--------------------------------------------------------------------------------
// This method checks the signal header to see if this vector is a scan vector
// or not. If it is a scan vector and the ScanChainLength has not been set yet
// (i.e., this is the fist scan vector in the pattern), the ScanChainLegnth data
// member will also be set.
//--------------------------------------------------------------------------------
int PatternLV::
SetVectorType (EVO_SignalHeader* sh)
{
  int chain_len = sh->GetMaxScanChainLength();
  if (chain_len > 0)
    {
      EV_HeaderIdArray& ScanHeaderIds = GetScanHeaderIdsSubObj();
      Flags.p.VectorContainsScanPins = TRUE;
      int header_id = (int)sh->GetHeaderId();

      if (ScanHeaderIds[header_id].Valid() == FALSE)
	{
	  int status = UpdatePinTypesForScan(sh);
	  if (status != 0) return -1;

	  ScanHeaderIds[header_id] = sh->GetHeaderId();
	}
    }
  else
    Flags.p.VectorContainsScanPins = FALSE;
  return 0;
}



//=========================================================================================================================
//=========================================================================================================================
// The following code is used for the run-time version of the pattern compiler only.
//=========================================================================================================================
//=========================================================================================================================

#if !defined(STAND_ALONE)

//-------------------------------------------------------------------------------------------------------
// Adds the specified wftid to the lv_wftids. If it does not already
// exist the newid parameter will be set to TRUE.
//-------------------------------------------------------------------------------------------------------
void PatternLV::
AddWFTid(const EV_WFTid& wftid, int& newid)

{
  newid = lv_wftids.AddWFTid(wftid, SegmentId);
  if (newid)
    {
      SetFileDirtyBits(LV_WFTIDsDirty);

      // initialize cache data
      if (EVP_PatRefReqTable::CacheEnabled())
      {
	  EV_WFTData* wft_data = wftid.GetData();
	  if (wft_data != NULL)
	  {
	      EVP_PatRefReqTable& refreqs = wft_data->GetPatRefReqTable();
	      refreqs.CreatePatRefReqCache();
	  }
      }
    }
}

//-------------------------------------------------------------------------------------------------------
// Removes the specified wftid from the lv_wftid list.
//-------------------------------------------------------------------------------------------------------
void PatternLV::
RemoveWFTid(const EV_WFTid& wftid)

{
  int wftid_removed = lv_wftids.RemoveWFTid(wftid);
  if (wftid_removed == FALSE) return;

  SetFileDirtyBits(LV_WFTIDsDirty);
}


#endif // !defined(STAND_ALONE)


//---------------------------------------------------------------------------------
// Delete temporary virtual memory pointers used during the pattern compile. This
// needs to be the last step of a vector compile in Random Mode (sequential mode
// is gaurenteed to be in the same proecess thus this step is not needed in sequential
// mode.
//---------------------------------------------------------------------------------
void PatternLV::
CleanupVectorData()

{
#if !defined(STAND_ALONE)
  if (DecompileCacheEnabled() == FALSE)
#endif // !defined(STAND_ALONE)
    {
      vector_data.Clear();
      PatternLV::sm_AliasGroupIdContainer.Clear();
      PatternLV::sm_PSelIdContainer.Clear();
      PatternLV::sm_DirIdContainer.Clear();
      PatternLabels.DisableCache();   // clear cached pattern label table pointer

      if (Pattern_type.GetDataRatio() <= 1)
	{

	  PrevVectorData.Clear();
	  NextVectorData.Clear();

	  DeleteMulitAliasData();

	  // clear memory used to parse the default vector
	  if (Flags.p.using_default_vec)
	    DefVectorData.Clear();
	}
    }
}

//-------------------------------------------------------------------------------------------------------
// internal function used to Initialize Virtual Memory arrays prior to a vector compile or a
// GetVectorData. This functions recreates memory for the virtual memory arrays (after the previous compile
// the arrays memory was deleted, this is done to prevent problems with multiple processes trying to
// access the same memory) and intializes their contents.
//-------------------------------------------------------------------------------------------------------
void PatternLV::
InitializeVMArrays()
{


  // recreate the arrays (does not initialize, only allocates memory)
  vector_data.Recreate();
  vector_data.Zap();

  PatternLV::sm_AliasGroupIdContainer.Clear();
  PatternLV::sm_PSelIdContainer.Clear();
  PatternLV::sm_DirIdContainer.Clear();

  if (Pattern_type.GetDataRatio() <= 1)
    {

      PrevVectorData.Recreate();
      NextVectorData.Recreate();

      // initialize the contents of the vector data arrays
      PrevVectorData.Zap();
      NextVectorData.Zap();
    }

}


//-------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------
void PatternLV::
ResizeMulitAliasData(const EVO_SignalHeader* sh)
{
    if (sh == NULL) return;
    int max_scan_chain_length = sh->GetMaxScanChainLength();
    int max_data_ratio =  sh->GetMaxDataRatio();
    if (max_scan_chain_length == 0 && max_data_ratio == 1) return;

    if (sh->GetMaxScanChainLength() > 0) {
	EV_Pgid scanPins = sh->GetSignalPins();
	int num_pins = 0;
	int* pin_list = scanPins.GetPinList(num_pins);
	int largest_pin = *std::max_element(pin_list, pin_list+num_pins);
	if (MultiAliasData.size() < largest_pin+1) 
	    MultiAliasData.resize(largest_pin+1);
	for (int pin_index = 0; pin_index < num_pins; pin_index++) {
	    int pgid = pin_list[pin_index];
	    if (MultiAliasData[pgid].size() < max_scan_chain_length)
		MultiAliasData[pgid].resize(max_scan_chain_length+1);
	}
    }
    else {
	// check all pins in the pattern and resize if needed.
	int num_pins = 0;
	int* pin_list = lv_pins.GetPinList(num_pins);
	int largest_pin = *std::max_element(pin_list, pin_list+num_pins);
	if (MultiAliasData.size() < largest_pin+1) 
	    MultiAliasData.resize(largest_pin+1);
	for (int pin_index = 0; pin_index < num_pins; pin_index++) {
	    int pgid = pin_list[pin_index];
	    if (MultiAliasData[pgid].size() < max_data_ratio)
		MultiAliasData[pgid].resize(max_data_ratio);
	}	
    }
}

//-------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------
void PatternLV::
DeleteMulitAliasData()
{
    std::vector<std::vector<int16> >::iterator pinit;
    for (pinit = MultiAliasData.begin();  pinit != MultiAliasData.end(); pinit++) {
	std::vector<int16>& pin_array = *pinit;
	pin_array.clear();
    }
    MultiAliasData.clear();
}


//-------------------------------------------------------------------------------------------------------
// Read the scan chains for the current vector from the workspace into ScanData.
//-------------------------------------------------------------------------------------------------------
void PatternLV::
ReadScanChainsFromWS(int vector_offset, WSVectorDataStorage* ws_ptr, EVO_SignalHeader* sh, int num_mulitdata_elements)
{
  int num_signals	= sh->GetNumSignals();

#if !defined(STAND_ALONE)
  // If caching decompile data and the scan chain is bigger than the size currently allocated,
  // need to remove old arrays and recreate them the correct size.
  ResizeMulitAliasData(sh);
#endif // !defined(STAND_ALONE)

  int block_num = ws_ptr->GetLocatorArrayIndex(vector_offset);
  int scan_def_index = ws_ptr->GetScanDefinitionIndex(vector_offset);
  WSScanDefinition& scanDef = ws_ptr->GetScanDefintion(block_num, scan_def_index);
        
  bool opened_ws = FALSE;
  WSVectorDataStorage* scan_ws_ptr = GetScanWSPtr(opened_ws);
  if (scan_ws_ptr == NULL)
    {
      PatternErrorObject* error_ptr = GetErrorPtr();
      if (error_ptr != NULL)
	error_ptr->SetErrorType(EVP_Error_EndVectorDataNoWS);
      return;
    }

                              
  scan_ws_ptr->GetScanData(scanDef.ScanBlock, scanDef.ScanBlockEntryIndex, MultiAliasData);

}

//-------------------------------------------------------------------------------------------------------
// Read the MultiAliasData for the current vector from the workspace.
//-------------------------------------------------------------------------------------------------------
void PatternLV::
ReadMultiAliasDataFromWS(int vector_offset)
{
    int num_ws = WorkSpaceArray.LargestDefined() + 1;
    for (int ii = 0; ii < num_ws; ++ii) {
	WSVectorDataStorage* ws_ptr = WorkSpaceArray[ii].dref();
	if ((ws_ptr != NULL) && (ws_ptr->GetDataRatio() > 1)) {
	    ws_ptr->GetDataRatioVectorData(vector_offset, MultiAliasData);
	}
    }
}

//-------------------------------------------------------------------------------------------------------
// Returns the VectorID for the specified vector.
//-------------------------------------------------------------------------------------------------------
EVP_VectorID PatternLV::
GetVectorID(int vector_number, boolean DoPartial)

{

  bool opened_ws = FALSE;
  WSVectorDataStorage* ws_ptr	= GetWSPtr(opened_ws, TRUE);  // create removable WS if not already open
  if (ws_ptr == NULL || vector_number < 0)
    return EVP_VectorID();

  

#if !defined(STAND_ALONE)
  if (opened_ws)
  {
	// This method does not use any of the virtual arrays, only cleanup if the
	// workspace was created by this method.
        CleanupVectorData();
  }
#endif // !defined(STAND_ALONE)

  EVP_PatternGroup* pg_ptr = GetPGPtr();

  // get the vectorid from the workspace
  int vectoridv = ws_ptr->GetIdNumber(vector_number, DoPartial);
  if (vectoridv == -1) 
    return EVP_VectorID();

  int uservector_idv = vectoridv;

#if !defined(STAND_ALONE)
  const IntArray* ltog_vectorids = GetLtoGVectorIds();
  uservector_idv = (*ltog_vectorids)[uservector_idv];
#endif // !defined(STAND_ALONE)


  int data_ratio = Pattern_type.GetDataRatio();
#if !defined(STAND_ALONE)
  EVP_VectorID vector_id(uservector_idv);
#else
  EVP_VectorID vector_id(uservector_idv, EVP_ID_VectorID);
#endif // !defined(STAND_ALONE)

  return vector_id;
}


//---------------------------------------------------------------------------------
// This method gets the vector_data and VectorIDdata for the specified vector.
// It is used to preset these data members for compiles of partial vectors and
// to read the vector data as part of the GetVectorData method.
//---------------------------------------------------------------------------------
int PatternLV::
GetVectorInfo(EVP_PatternGroup*,
	      int vector_offset,
	      WSVectorDataStorage* ws_ptr,
	      int read_only_processing)

{
    int status			= 0;
    if (vector_offset < 0) return -1;

    // set the vector offset for this vector (vec_offset is a member of PatternLV)
    vec_offset = vector_offset;

    // this will recreate the vector_data (creates new virtual memory for the vector data)
    // CleanupVecotrData is called at end of the compile to delete this virtual memory. This
    // needs to be done because the next process that accesses this object may be at a
    // different physical memory location.
#if !defined(STAND_ALONE)
    const IntArray* ltog_vectorids = GetLtoGVectorIds();
    if (DecompileCacheEnabled() == FALSE)
#endif // !defined(STAND_ALONE)
      InitializeVMArrays();

    EVO_SignalHeader* sh = NULL;
    int orig_vectoridv = 0;
    int16 *vec_data   =  vector_data.GetArray();                    // get the vector data
    int data_ratio = Pattern_type.GetDataRatio();

    // The id number part of the work space is being used to store the VectorID
    orig_vectoridv     = ws_ptr->GetIdNumber(vector_offset);
    if (orig_vectoridv < 0) return -1;
    
#if !defined(STAND_ALONE)
    orig_vectoridv = (*ltog_vectorids)[orig_vectoridv];
    VectorIDdata = EVP_VectorID(orig_vectoridv);
#else
    VectorIDdata = EVP_VectorID(orig_vectoridv, EVP_ID_VectorID);
#endif // !defined(STAND_ALONE)
    
    // get the signal header and check to see if this vector has scan pins
    EV_HeaderId sh_id = VectorIDdata.GetHeaderID();
    sh = sh_id.GetHeader();
    
    // check to see if this vector is a scan vector or not and set
    // VectorContainsScanPins, and ScanChainLength (if needed).
    status = SetVectorType(sh);
    if (status != 0) return status;
    
#if !defined(STAND_ALONE)
    ResizeMulitAliasData(sh);
#endif // !defined(STAND_ALONE)

    // The following code is used to set the vector_data array with the contents of
    // the levels data in the work space. This is done by obtaining a pointer to the vector
    // data array int16s, setting the VectorLevelsData data pointer equal to this location
    // and calling GetLevelsData to fill the data in the VectorLevelsData object.


    int num_pins = vector_data.GetSize();
    VectorLevelsData *levels_data = new VectorLevelsData(num_pins, vec_data);
    status = ws_ptr->GetLevelsData(vector_offset, *levels_data);
    if(status != 0)
    {
    	delete levels_data;
    	tr_assert (status == 0);
    }

    levels_data->Zap();        // set levels data array pointer null before destructing the object
    delete levels_data;        // destruct the object, but not the data




    EVO_SignalHeader* defSh = NULL;
    if ((Flags.p.using_default_vec) && (sh->GetSignalPins() != lv_pins)) {
        EV_HeaderId header_id = GetDefaultHeaderId();
        defSh = header_id.GetHeader();
    }


    // read the previous vector and the next vector, to process modifying the
    // cell transitions.
    if (read_only_processing == FALSE)
      {

#if !defined(STAND_ALONE)
	// read the previous vector if this vector is not the first vector of the pattern
	  if (vector_offset > 0 )   // UDIG verify this works still 
	  {
	    int16 *prev_vec_data   = PrevVectorData.GetArray();                    // get the vector data

	    VectorLevelsData *prev_data = new VectorLevelsData(num_pins, prev_vec_data);
	    status  = ws_ptr->GetLevelsData(vector_offset-1, *prev_data);
	    tr_assert(status  == 0);

	    prev_data->Zap();        // set levels data array pointer null before destructing the object
	    delete prev_data;        // destruct the object, but not the data


	    // The id number part of the work space is being used to store the VectorID
	    int prev_vectoridv     = ws_ptr->GetIdNumber(vector_offset-1);
	    if (prev_vectoridv < 0) return -1;
	    prev_vectoridv = (*ltog_vectorids)[prev_vectoridv];

	    EVP_VectorID prev_vector_id(prev_vectoridv);

	    const EV_WFTNameId& wftnameid = prev_vector_id.GetWFTNameId();
	    const char* wftname = wftnameid.GetName();

	    WFTRefID wftrefid(wftname);
	    int  lwftrefid = (int) wftrefid;

	    // check to see if the previous vector contains scan pins.
	    EV_HeaderId prev_sh_id = prev_vector_id.GetHeaderID();
	    EVO_SignalHeader* prev_sh = prev_sh_id.GetHeader();
	    if (prev_sh->GetMaxScanChainLength() > 0)
	      {

		// read the scan vectors (or a the last element of the scan vectors) into
		// the ScanData array object.
		ReadScanChainsFromWS(vector_offset-1, ws_ptr, prev_sh, prev_sh->GetMaxScanChainLength());


	      // prepare the PrevVectorData array for processing scan transitions. This
	      // method copies the last scan cell into the PrevVectorData array for each
	      // scan pin. This makes the ProcessCellTranstions method process the transitions
	      // between the last element of the scan chain for the previous vector and the
	      // first element of the scan chain for the current vector. The transitions of
	      // the elements in the chain are processed below.
	      PrepareScanTransitions(prev_sh, PrevVectorData.GetArray(), num_pins, TRUE);
	      }
	    else if (prev_sh->GetMaxDataRatio() > 1) 
	      {

		// read the MulitAliasData (for the last element of the MultiAliasData vectors) into
		// the MulitAliasData object.
		ReadMultiAliasDataFromWS(vector_offset-1);

		// prepare the PrevVectorData array for processing DataRatio transitions. This
		// method copies the last MultiAliasData cell into the PrevVectorData for
		// each pin with a DataRatio > 1
		PrepareMultiAliasDataTransitions((defSh != NULL) ? defSh : prev_sh, PrevVectorData.GetArray(), num_pins, TRUE);
	      }


	  }
	  else
	      if (DecompileCacheEnabled() == FALSE)
		  PrevVectorData.Clear();    // PrevVectorData is not valid for this vector


	  // UDIG verify this works still 
	  if (vector_offset < ws_ptr->GetNumVectors() -1 && vector_offset >=0)
	  {
	    int16 *next_vec_data   = NextVectorData.GetArray();                    // get the vector data

	    VectorLevelsData *next_data = new VectorLevelsData(num_pins, next_vec_data);
	    status  = ws_ptr->GetLevelsData(vector_offset+1, *next_data);
	    tr_assert(status  == 0);

	    next_data->Zap();        // set levels data array pointer null before destructing the object
	    delete next_data;        // destruct the object, but not the data


	    // The id number part of the work space is being used to store the VectorID
	    int next_vectoridv     = ws_ptr->GetIdNumber(vector_offset+1);
	    if (next_vectoridv < 0) return -1;

	    next_vectoridv = (*ltog_vectorids)[next_vectoridv];

	    EVP_VectorID next_vector_id(next_vectoridv);

	    const EV_WFTNameId& wftnameid = next_vector_id.GetWFTNameId();

	    const char* wftname = wftnameid.GetName();
	    WFTRefID wftrefid(wftname);
	    int  lwftrefid = (int) wftrefid;

	    //	    NextWftrefid = lwftrefid;

	    // check to see if the next vector contains scan pins.
	    EV_HeaderId next_sh_id = next_vector_id.GetHeaderID();
	    EVO_SignalHeader* next_sh = next_sh_id.GetHeader();
	    if (next_sh->GetMaxScanChainLength() > 0)
	      {

		// read the scan vectors (or a the first element of the scan vectors) into
		// the ScanData array object.
		ReadScanChainsFromWS(vector_offset+1, ws_ptr, next_sh, 1);

	      // prepare the NextVectorData array for processing scan transitions. This
	      // method copies the first scan cell into the NextVectorData array for each
	      // scan pin. This makes the ProcessCellTranstions method process the transitions
	      // between the last element of the scan chain for the previous vector and the
	      // first element of the scan chain for the current vector.
	      PrepareScanTransitions(next_sh, NextVectorData.GetArray(), num_pins, FALSE);
	      }
	    else if (next_sh->GetMaxDataRatio() > 1) 
	      {

		// read the MulitAliasData (for the first element of the MutliAliasData) into
		// the MulitAliasData object.
		ReadMultiAliasDataFromWS(vector_offset+1);

		// prepare the PrevVectorData array for processing DataRatio transitions. This
		// method copies the first MultiAliasData cell into the NextVectorData for
		// each pin with a DataRatio > 1
		PrepareMultiAliasDataTransitions((defSh != NULL) ? defSh : next_sh, NextVectorData.GetArray(), num_pins, FALSE);
	      }


	  }
	else
	    if (DecompileCacheEnabled() == FALSE)
		NextVectorData.Clear();   // NextVectorData is not valid for this vector.
#endif // !defined(STAND_ALONE)

      }

    // read the scan data for this vector from the workspace
    if (Flags.p.VectorContainsScanPins) {
        // read the scan chains for all the scan pins
        ReadScanChainsFromWS(vector_offset, ws_ptr, sh, sh->GetMaxScanChainLength());

        // prepare the VectorData array for processing scan transitions. This
        // method copies the first scan cell into the VectorData array for each
        // scan pin. This makes the ProcessCellTranstions method process the transitions
        // between the last element of the scan chain for the previous vector and the
        // first element of the scan chain for the current vector.
        PrepareScanTransitions(sh, vec_data, num_pins, FALSE);
    }
    else {

	ReadMultiAliasDataFromWS(vector_offset);

	// prepare the VectorData array for processing DataRatio transitions. This
	// method copies the first MultiAliasData cell into the NextVectorData for
	// each pin with a DataRatio > 1
	PrepareMultiAliasDataTransitions((defSh != NULL) ? defSh : sh, vec_data, num_pins, FALSE);
    }

    return status;
}


/****************************************************************************/
/*                                                                          */
/****************************************************************************/
int PatternLV::
GetVectorData(int vector_offset, char* vector_str, int vector_str_size, const char** waveform_ref,
	      const char** header, int hide_scan_fills, bool include_separators)

{
    EV_HeaderId header_id;
    int status = GetVectorData(vector_offset, vector_str, vector_str_size, waveform_ref, header_id, NULL,
			       hide_scan_fills, include_separators, true);
    *header = header_id.GetHeader()->GetName();
    return status;
}


//---------------------------------------------------------------------------------
// This method decompiles the vector at the specified vector_offset. The header number
// parameter specifies which header to decompile. The occurance is currently set to
// 1 and is not used. The vector_str_siz should contain the size of the vector_str
// buffer. The return value is the status, 0 -> status OK, non 0 -> error. If the
// pattern has scan pins and hide_scan_fills is TRUE, the elements of the chain that
// were automatially filled in will not be returned (this will be how the EVO file
// will be written), if show_scan_fills is FALSE all the scan elements for each scan
// pin will be returned.
//---------------------------------------------------------------------------------
int PatternLV::
GetVectorData(int vector_offset, char* vector_str, int vector_str_size, const char** waveform_ref,
	      const EV_HeaderId& header_id, char* colors, int hide_scan_fills, bool include_separators,
	      bool cleanup_vm_arrays)

{
  int16 *vec_data   = NULL;
  EVP_PatternGroup* pg_ptr = GetPGPtr();

  bool opened_ws = FALSE;

  // create removable WS if not already open
  WSVectorDataStorage* ws_ptr	= GetWSPtr(opened_ws, TRUE);

  int status	   = 0;

  status = GetVectorInfo (pg_ptr, vector_offset, ws_ptr);
  if (status != 0) return status;

  vec_data   = vector_data.GetArray();

  // Get the wftref_name for this vector from the vectorid data

  (EV_HeaderId&)header_id = VectorIDdata.GetHeaderID();

#if !defined(STAND_ALONE)
  const EV_WFTNameId& wftnameid =  VectorIDdata.GetWFTNameId();
  const char* wftref_name = wftnameid.GetName();
#else
  int lwftrefidt = VectorIDdata.GetWFTNameId();
  WFTRefID wftrefidt(lwftrefidt);
  const char* wftref_name = wftrefidt.GetWFTRefName();
#endif // !defined(STAND_ALONE)

  // get a pointer to the SignalHeader
  EVO_SignalHeader *sh = header_id.GetHeader();
  tr_assert (sh != NULL);

  status = GetVectorDataString(vector_str, vector_str_size, vec_data, sh, colors, hide_scan_fills, include_separators);

  *waveform_ref = wftref_name;

  // cleanup the virtual pointers used by this method
  if (cleanup_vm_arrays)
      CleanupVectorData();
  return status;
}


int PatternLV::
GetVectorDataString(char* vector_str, int vector_str_size, int16* vec_data,
		    EVO_SignalHeader* sh, char* colors, int hide_scan_fills, 
		    bool include_separators)
{
  EVP_PatternGroup* pg_ptr = GetPGPtr();

  PatternErrorObject* error_ptr = GetErrorPtr();
  tr_assert (sh != NULL);
  if (error_ptr != NULL)
    // set the error object in the signal header
    sh->SetErrorPtr(error_ptr);

  EVP_ScanSupportData* scanSubObj = NULL;
  if (IsScanPattern()) {
      scanSubObj = GetScanSupportData();
      if (scanSubObj == NULL) return -1;  
  }

  int status	   = 0;
  // when displaying scan vectors to the pattern tool do not include the
  // seperators (pattern tool will not hide the scan fills, the whole chain
  // is displayed, we are keying of this to determine whether or not to
  // include the separators in the vector.

  if (hide_scan_fills == FALSE && sh->GetMaxScanChainLength() > 0)
    include_separators = FALSE;

  // get the header signals that are displayable and determine the
  // signals type and format. Then combine the EV_Attr data with the
  // levels data to get the cell name for the signal.



  int vector_size =0 ;
  int num_signals = sh->InitHeaderSearch(vector_size, include_separators);  // intialize search for displayable pins
  int string_size = vector_size;
  if (vector_size >= vector_str_size)
    string_size = vector_str_size;
  for (int str_ind = 0; str_ind < string_size; str_ind++)
    {
      if (colors) colors[str_ind] = 255;
      vector_str[str_ind] = ' ';
    }
  

#if !defined(STAND_ALONE)
  const Int2dArray* lcelltocellid = GetLtoGCellIds();
#endif // !defined(STAND_ALONE)

  int str_index = 0;
  for (int count = 0; count < num_signals && status == 0; count++)
    {
      int ws_index   = 0;
      int rec_index  = 0;
      int num_spaces = 0;
      int separator  = 0;
      int data_ratio = 0;
      rec_index      = sh->GetNextPin(ws_index , num_spaces, separator, data_ratio);

      if (rec_index != -1)
        {
	  if (separator && include_separators)
	    {
	      if (str_index < vector_str_size)
		{
		  if (colors)
		    colors[str_index] = 255;
		  vector_str[str_index] = ' ';
		  str_index++;
		}
	      else
		status = -3;
	    }

	  const BaseSignalHeaderRec *base_rec	= sh->GetSignalHeaderRec(rec_index);
	  tr_assert(base_rec != NULL);
	  int num_char_attrs = 1;
	  int signal_type    = base_rec->GetType();
	  int radix = 16;
	  switch (signal_type) {
	  case EV_SIGNAL_HEADER_PIN_REC:
	    {
	      char cell_name=' ';
	      char  color_value = ' ';

	      int16 *vec_data_ptr = (data_ratio > 1) ? MultiAliasData[ws_index].data() : &(vec_data[ws_index]);
	      for (int dr_index = 0; dr_index < data_ratio; ++dr_index) {
	      // The vector data contains Cell ids need to convert them to alias ids.
	      int16 cell_id = vec_data_ptr[dr_index];
	      if (cell_id == -1) return 0;       // cellid is -1 if this is an inserted vector that has not been updated yet return spaces
#if !defined(STAND_ALONE)
		  if (DecompileCacheEnabled())	{
		      cell_name = CellIdToAlias[ws_index][cell_id];
		      color_value = CellIdToColor[ws_index][cell_id];
		  }
		  else  {
		      int aliasid=0, lwftrefid=0, usage=0;
		      int pgcellid = cell_id;
		      
		      bool bad_alias = false;
		      if (cell_id < 0) {
			  bad_alias = true;
			  cell_name = '!';
			  color_value = 1;
		      }
		      else if (ws_index > (*lcelltocellid).GetSize()) {
			  bad_alias = true;
			  cell_name = '@';
			  color_value = 1;
		      }
		      else if (cell_id > (*lcelltocellid)[ws_index].GetSize()) {
			  bad_alias = true;
			  cell_name = '#';
			  color_value = 1;
		      }
		      if (bad_alias == false) {
			  
			  // convert the cellid to a pattern group cellid
			  pgcellid = (*lcelltocellid)[ws_index][cell_id];
			  
			  status = pg_ptr->GetCellData(ws_index, pgcellid, aliasid, lwftrefid, usage);
			  tr_assert (status == 0);
			  
			  cell_name = pg_ptr->GetAliasDef(ws_index, aliasid);
			  if (colors)
			      color_value = pg_ptr->GetColorID(aliasid, ws_index);
			  
		      }
		  }
#else
		  // get the alias character used by this cellid on the current pin.
		  cell_name = pg_ptr->GetAlias(ws_index, cell_id);
		  color_value = '\0';
#endif // !defined(STAND_ALONE)
		  if (str_index < vector_str_size)
		      {
			  vector_str[str_index] = cell_name;
			  if (colors)
			      colors[str_index] = color_value;
			  str_index++;
		      }
		  else
		      status = -3;
	      }
	    }
	  break;

	  case EV_SIGNAL_HEADER_BUS_REC:

	    {
	      int num_sigs = 1;        // default one signal, this is true for normal pins and buses with radix > 1
	      int  num_pins = 0;
	      int* pin_list = NULL;    // initalize pin list, not used unless bus rec and radix < 2

	      char cell_name=' ';
	      char  color_value = ' ';

	      SignalHeaderBusRec *rec	= (SignalHeaderBusRec*) sh->GetSignalHeaderRec(rec_index);
	      radix = rec->GetDisplayRadix();

	      EV_Pgid pins = rec->GetPgid();
	      pin_list = pins.GetPinList(num_pins);
	      
	      if (radix < 2) // bus record is to be displayed like individual pins
		  num_sigs = num_pins;

	      // decompile all pins if radix is byname, otherwise just decompile
	      // the data0 alias charcter for the beginning of the bus.
	      for (int sig_num = 0; sig_num < num_sigs && status == 0; sig_num++)  {  // loop through all the pins in the bus  
		  ws_index = pin_list[sig_num];
		  
		  int16 *vec_data_ptr = (data_ratio > 1) ? MultiAliasData[ws_index].data() : &(vec_data[ws_index]);
		  for (int dr_index = 0; dr_index < data_ratio; ++dr_index) {

		      // The vector data contains Cell ids need to convert them to alias ids.
		      int cell_id = vec_data_ptr[dr_index];
		      if (cell_id == -1) return 0;       // cellid is -1 if this is an inserted vector that has not been updated yet return spaces

		      int pgcellid = cell_id;
		      
#if !defined(STAND_ALONE)
		      // convert the cellid to a pattern group cellid
		      pgcellid = (*lcelltocellid)[ws_index][cell_id];
#endif // !defined(STAND_ALONE)
		      
		      int aliasid=0, lwftrefid=0, usage=0;
		      status = pg_ptr->GetCellData(ws_index, pgcellid, aliasid, lwftrefid, usage);
		      tr_assert (status == 0);
		      
#if !defined(STAND_ALONE)
		      if (radix > 1)
			  cell_name = pg_ptr->GetAliasDef(ws_index, pg_ptr->GetData0Index(aliasid, ws_index));
		      else
			  cell_name = pg_ptr->GetAliasDef(ws_index, aliasid);
		      
		      if (colors)
			  color_value = pg_ptr->GetColorID(aliasid, ws_index);
#else
		      // get the alias character used by this cellid on the current pin.
		      cell_name = pg_ptr->GetAlias(ws_index, cell_id);
		      color_value = '\0';
#endif
		      
		      if (cell_name != EVW_InvalidAlias)  {
			  if (str_index < vector_str_size) {
			      vector_str[str_index] = cell_name;
			      if (colors)
				  colors[str_index] = color_value;
			      str_index++;
			  }
			  else
			      status = -3; // vector string is not big enough
		      }
		  }
	      }

	      // if radix is not byname, decompile the remainder of the bus data.
	      if (radix > 1) {
		  const SignalHeaderBusRec *bus_rec = (const SignalHeaderBusRec*) base_rec;
		  int bits_per_char                 = bus_rec->GetBitsPerChar();
		  int num_chars_per_word            = 32 / bits_per_char;
		  int num_bits_valid_per_word       = num_chars_per_word * bits_per_char;
		  int num_bits_valid_this_word      = 0;
		  
	          // get the alias for the first pin and then get number of bits for that alias
		  int cell_id = vec_data[pin_list[0]];
		  int pgcellid = cell_id;
#if !defined(STAND_ALONE)
		  // convert the cellid to a pattern group cellid
		  pgcellid = (*lcelltocellid)[ws_index][cell_id];
#endif // !defined(STAND_ALONE)
		  
		  // get the number of data bits for this bus alias char
		  char alias = pg_ptr->GetAlias(ws_index, pgcellid);
		  int num_data_bits = pg_ptr->GetNumDataBits(ws_index, alias);
		  
		  unsigned32  bit_mask = 0x0;
		  
		  for (int bit_num = 0; bit_num < num_data_bits; bit_num++)
		      bit_mask = (bit_mask << 1) | 0x1;
		  
		  int num_elements      = (num_pins*num_data_bits -1) /num_bits_valid_per_word +1;         // get the number of unsigned ints needed to convert
		  unsigned32 *data	= new unsigned32 [num_elements];                                   // create an array of ints for pin data to convert
		  
		  for (int dcnt = 0; dcnt < num_elements; dcnt++) data[dcnt] = 0;
		  
		  int data_value = pg_ptr->GetAliasData(ws_index, alias);
		  
		  if (data_value >= 0) { // Not a masked alias
		      int pin_index = 0;
		      for (int element_count = 0; element_count < num_elements; element_count++)  {
			  if (element_count == 0)
			      num_bits_valid_this_word = (num_pins*num_data_bits - 1) % num_bits_valid_per_word + 1;
			  else
		              num_bits_valid_this_word = num_bits_valid_per_word;
			  
		          for (int bit_num = 0; bit_num < num_bits_valid_this_word && status == 0; bit_num += num_data_bits)  {
			      // The vector data contains Cell ids need to convert them to alias ids.
			      int pin = pin_list[pin_index];
			      int cell_id = vec_data[pin];
		              int pgcellid = cell_id;
#if !defined(STAND_ALONE)
		              // convert the cellid to a pattern group cellid
		              pgcellid = (*lcelltocellid)[pin][cell_id];
#endif // !defined(STAND_ALONE)
			      
		              char alias = pg_ptr->GetAlias(pin, pgcellid);
		              data_value = pg_ptr->GetAliasData(pin, alias);
		              if (data_value >= 0) {
				  data[element_count] = (data[element_count] << num_data_bits) | (data_value & bit_mask);
				  pin_index++;
		              }
		              else {
		                  // Masked hex data defaults to all 0s and cannot be mixed with 1|0 data.
				  status = -1;
		              }
		          }
		      }
		  }
		  
		  char*  ascii_data = new char [(num_pins*num_data_bits+bits_per_char-1)/bits_per_char+1];
		  IntToCondensedAscii (data, num_pins*num_data_bits, num_elements, bus_rec->GetDisplayRadix(), bits_per_char, ascii_data);
		  delete[] data;
		  int ascii_data_len  = strlen(ascii_data);
		  char bus_data_color = 1;
		  
		  for (int char_index = 0; char_index < ascii_data_len && status == 0; char_index++) {
		      if (str_index < vector_str_size) {
			  if (colors)
			      colors[str_index] = bus_data_color;
			  
			  vector_str[str_index] = ascii_data[char_index];
			  str_index++;
		      }
		  }
		  
		  delete[] ascii_data;
	      }
	    }
	  break;

	  case EV_SIGNAL_HEADER_SCAN_REC:
	    {
	      int scan_start_index = str_index;
	      const SignalHeaderScanRec *scan_rec = (const SignalHeaderScanRec*) base_rec;
	      const char* fill_alias = scan_rec->GetFillAlias();
	      SignalHeaderScanFillMode fill_mode = scan_rec->GetFillMode();
	      int num_elements = sh->GetMaxScanChainLength();
	      int16* scan_elements = &MultiAliasData[ws_index][0];

	      // create a two lookup tables, cellid to alias, and cellid to color
	      // so the scan chain can be decompiled at the fastest possible rate.
	      // If DecompileCacheEnable use it (just use the pointer for this pin).
	      char* LCellIdToAlias = NULL;
	      char* LCellIdToColor = NULL;
	      int16*  PinScanIDToCellId = NULL;
	      
#if !defined(STAND_ALONE)
	      if (DecompileCacheEnabled())  {
		  // use the cached cellidtoalias and cellidtocolor tables
		  LCellIdToAlias = CellIdToAlias[ws_index];
		  LCellIdToColor = CellIdToColor[ws_index];
		  // use the cached ScanIdToCellId for this pin
		  PinScanIDToCellId = ScanIdToCellId[ws_index];
	      }
	      else
#endif // !defined(STAND_ALONE)
		  {
		      // Create the LCellIdToAlias, LCellIdToColor locally
		      int num_cells = pg_ptr->GetNumCells(ws_index);
		      LCellIdToAlias = new char[num_cells];
		      LCellIdToColor = new char[num_cells];
		      int aliasid=0,wftrefid=0,usage=0;
		      for (int cellid = 0; cellid < num_cells; cellid++)
			  {
#if !defined(STAND_ALONE)
			      int status_inner = pg_ptr->GetCellData(ws_index, cellid, aliasid, wftrefid, usage);
			      if (status_inner == 0)
				  {
				      char alias = pg_ptr->GetAliasDef(ws_index, aliasid);
				      LCellIdToAlias[cellid] = alias;
				      if (colors)
					  LCellIdToColor[cellid] = pg_ptr->GetColorID(aliasid, ws_index);
				  }
#else
			      // get the alias character used by this cellid on the current pin.
			      LCellIdToAlias[cellid] = pg_ptr->GetAlias(ws_index, cellid);
			      LCellIdToColor[cellid] = '\0';
#endif // !defined(STAND_ALONE)
			  }

		      // Create the Get the ScanIdToCellId for this pin locally
		      Word2dArray& scan_lookup =  scanSubObj->GetScanidToCellidLookup();
		      PinScanIDToCellId = (int16*)scan_lookup[ws_index].GetArray();

		  }

	      // process the scan elements
	      int filling = (fill_mode == SCAN_PREFILL) && (hide_scan_fills);
	      for (int scan_index = 0; scan_index < num_elements && status == 0; scan_index++)
		{
		  char cell_name = ' ';
		  char  color_value = ' ';

		  int scan_rec_index = scan_index / 4;
		  int scan_shift = (scan_index % 4)*2;
		  int16 data_mask = 0x3 << scan_shift;
		  int scanid = (scan_elements[scan_rec_index] & data_mask) >> scan_shift;
		  int lcellid = PinScanIDToCellId[scanid];
		  int cellid = lcellid;
#if !defined(STAND_ALONE)
		  // convert the cellid to a pattern group cellid
		  if (DecompileCacheEnabled() == FALSE) 
		      // if DecompileCacheEnabled the lookup  is from local cellid, otherwise the lookup uses pgcellid
		      cellid = (*lcelltocellid)[ws_index][lcellid];
#endif // !defined(STAND_ALONE)
		  cell_name = LCellIdToAlias[cellid];

		  if (filling)
		    {
		      if (cell_name == fill_alias[0])
			continue;
		      else
			filling = FALSE;
		    }


		  if (cell_name != EVW_InvalidAlias)
		    {
		      if (str_index < vector_str_size)
			{
			    vector_str[str_index] = cell_name;
			    str_index++;
			}
		      else
			  status = -3;
		    }
		}

	      // had to create the table locally, delete it now
#if !defined(STAND_ALONE)
	      if (DecompileCacheEnabled() == FALSE)
		{
		  delete [] LCellIdToAlias;
		  delete [] LCellIdToColor;
		}
#else
	      delete [] LCellIdToAlias;
	      delete [] LCellIdToColor;
#endif // !defined(STAND_ALONE)


	      // process PostFill (remove fill alias from end of string ??)
	      if (fill_mode == SCAN_POSTFILL && hide_scan_fills && status == 0)
		{
		  // check the end of the array to see if the last elements are from filling
		  // the array.
		  int filling_inner = TRUE;
		  str_index--;
		  while (str_index > scan_start_index && filling_inner && status == 0)
		    if (str_index < vector_str_size)
		      {
			if (vector_str[str_index] == fill_alias[0])
			  {
			    vector_str[str_index] = '\0';
			    str_index--;
			  }
			else
			  filling_inner = FALSE;
		      }
		    else
		      status = -3;

		  str_index++;
		}

	      if (status == 0)
		{
		  vector_str[str_index] = ';';
		  str_index++;
		}

	    }
	    break;
	  }
	}
    }

  if (colors)
    colors[str_index] = 0;
  vector_str[str_index] = 0;


  return status;
}


//-------------------------------------------------------------------------------------------------------
// Get the alias character for a pin at the specified vector. 
// The scan_bit_number is used only if the pattern is scan pattern.
// Scan bit number starts at bit 0.
//-------------------------------------------------------------------------------------------------------
char PatternLV::
GetPinAlias(int vector_offset, int pin, int scan_bit_number)
{

  char aliasChar = '\0';
  if (pin < 0) return aliasChar;

  EVP_PatternGroup* pg_ptr = GetPGPtr();
  if (pg_ptr == NULL) return aliasChar;
  bool opened_ws = FALSE;
  // create removable WS if not already open 
  WSVectorDataStorage* ws_ptr	= GetWorkSpacePtr(opened_ws, true, false, false, true, pin); //  create_ws = true, contains_pin_data = true

  int lcellid = -1;
  if (scan_bit_number < 0) {
      // not a scan vector
      
      int scanCell;
      lcellid = ws_ptr->GetLevelData(vector_offset, pin, &scanCell);
  }
  else {
      EV_Pgid scan_pins = GetScanPinList();
      if (scan_pins.ElementOf(pin) == false) {
          int scanCell;
          lcellid = ws_ptr->GetLevelData(vector_offset, pin, &scanCell);
      }
      else {
          int block_num = ws_ptr->GetLocatorArrayIndex(vector_offset);
          int scan_def_index = ws_ptr->GetScanDefinitionIndex(vector_offset);
          WSScanDefinition& scanDef = ws_ptr->GetScanDefintion(block_num, scan_def_index);
      
          opened_ws = FALSE;
          WSVectorDataStorage* scan_ws_ptr = GetScanWSPtr(opened_ws);
          if (scan_ws_ptr == NULL)  {
              PatternErrorObject* error_ptr = GetErrorPtr();
              if (error_ptr != NULL)
	          error_ptr->SetErrorType(EVP_Error_EndVectorDataNoWS);
             return -1;
          }

          int scanCellId =  scan_ws_ptr->GetScanCellId(pin, scanDef.ScanBlock, scanDef.ScanBlockEntryIndex, scan_bit_number);
          if (scanCellId == -1)
	      return aliasChar;

          int16*  PinScanIDToCellId = NULL;
          EVP_ScanSupportData* scanSubObj = GetScanSupportData();
          if (scanSubObj != NULL) {
	      Word2dArray& scan_lookup =  scanSubObj->GetScanidToCellidLookup();
	      PinScanIDToCellId = (int16*)scan_lookup[pin].GetArray();
          }

          if (PinScanIDToCellId == NULL) return aliasChar;
          lcellid = PinScanIDToCellId[scanCellId];
      }
  }

  int cellid = lcellid;

#if !defined(STAND_ALONE)
  const Int2dArray* lcelltocellid = GetLtoGCellIds();
  if (lcelltocellid == NULL || lcellid < 0) return aliasChar;
  
  cellid = (*lcelltocellid)[pin][lcellid];
#endif

  aliasChar = pg_ptr->GetAlias(pin, cellid);
  
  return aliasChar;
}


//---------------------------------------------------------------------------------
// This method retrieves the background vector using the background_id.
//---------------------------------------------------------------------------------
const char* PatternLV::
GetBackgroundVectorString(const char* background_id) const
{
    const char* background_str = NULL;
    EVP_ScanSupportData* scan_support = GetScanSupportData();
    if (scan_support != NULL) {
	background_str = scan_support->GetBackgroundString(background_id);
    }
    return background_str;
}


#if !defined(STAND_ALONE)
//---------------------------------------------------------------------------------
// This method assigns a background id to a specific vector.
// Return 0 if successful.
//---------------------------------------------------------------------------------
int PatternLV::
SetVectorBackgroundId(int vector_offset, const char* background_id)
{

    MakeWSPermanent();

    EVP_ScanSupportData* scan_support = GetScanSupportData();
    if (vector_offset >= GetPatternSize() || scan_support == NULL)
	return -1;

    // retrieve background index for background id
    EVP_VectorID vector_id = GetVectorID(vector_offset);
    const char *wfref = vector_id.GetWFTName();

    EV_WFTid  wftid(wfref, cpgid, this);
    EV_WFTNameId wftnameid = wftid.GetWFTNameId();
    EV_HeaderId header_id = GetDefaultHeaderId();
    int data_ratio = Pattern_type.GetDataRatio();

    // Set the vector id data for this vector.
    vector_id = EVP_VectorID(wftnameid, header_id);
    int vec_id = vector_id;

    int new_vec;
    int background_index = scan_support->GetBackgroundIndex(background_id, vec_id, new_vec);

    // Catch the fact that the user specified a blank background vector field (default vector)
    // set the background index to 0 (background vector index) if the pattern specifies a
    // background vector
    if(background_index < 0) {
        if(0 == strcmp("", background_id)) {    // The background field (bnackground_id) is blank
	    int bg_vector_is_specified = scan_support->GetDefaultDefined();
	    if(bg_vector_is_specified) {
	        // There is a valid background vector, set the background index to 0
	        background_index = 0;
	    }
	}
    }
    

    if (background_index < 0) // invalid background_id
	return -1;

    // store background index to workspace
    bool opened_ws = FALSE;
    WSVectorDataStorage* ws_ptr = GetWSPtr(opened_ws, TRUE);
    ws_ptr->SetBackgroundIndex(vector_offset, background_index);

    // new vector needs to be compiled
    if (new_vec) {
	if (SetBackgroundVector(wfref, background_id, TRUE))
	    return -1;
    }

    ChangeNotify(EVP_StaleAutoGen, EVP_AutoGenUpdate);
    return 0;
}

//---------------------------------------------------------------------------------
// Checks the background_id to see if it is currently defined.
// Return 0 if successful.
//---------------------------------------------------------------------------------
boolean PatternLV::
IsValidBackgroundId(const char* background_id)
{
    EVP_ScanSupportData* scan_support = GetScanSupportData();
    if (scan_support == NULL)
	return FALSE;

    int background_index = scan_support->GetBackgroundStrIndex(background_id);
    if (background_index < 0) // invalid background_id
	return FALSE;
    return TRUE;
}

//---------------------------------------------------------------------------------
// This method decompiles the background vector with the specified index. The
// vector string must be freed by the calling method.  A null string is returned
// if the vector string cannot be generated.
// This is only needed to generate the string with older EPF files
//---------------------------------------------------------------------------------
const char* PatternLV::
GetBackgroundVectorString(int16* vec_data)
{
  //int status = 0;

  EV_HeaderId defaultHeaderID = GetDefaultHeaderId();
  EVO_SignalHeader *sh = defaultHeaderID.GetHeader();
  if (sh == NULL)
      return NULL;

  int vector_str_size = MAX_VECTOR_STR_SIZE;

  // translate data into pin index indexed array
  int num_pins_lv;
  int *pin_list = lv_pins.GetPinList(num_pins_lv);
  int16 *adj_vec_data = new int16[vector_str_size];
  for (int ii = 0; ii < num_pins_lv; ii++)
      adj_vec_data[pin_list[ii]] = vec_data[ii];

  // build new string
  char *vector_str = new char[vector_str_size];
  char *colors = new char[vector_str_size];
  /*status =*/ GetVectorDataString(vector_str, vector_str_size, adj_vec_data,
		      sh, colors, TRUE);
  delete[] adj_vec_data;
  delete[] colors;

  return vector_str;
}


//---------------------------------------------------------------------------------
// This method is used to recompile an existing vector when the vector data is
// modified. The vector_offset is the locations the vector will be compiled to.
// The return value is the status, 0 -> status OK, non 0 -> error.
//---------------------------------------------------------------------------------
int PatternLV::
ChangeVectorData(int vector_offset, const char* vector_str, int,
		 int translate_vector, int overlay_care_pins)

{

  MakeWSPermanent();

  if (work_space_mode == EV_WS_SEQUENTIAL)
    return 0;

  EVP_PatternGroup* pg_ptr = GetPGPtr();
  EVP_PatternGroup* domain_pins_pg_ptr = GetPGDomainPinsPtr();

  PatternErrorObject* error_ptr = GetErrorPtr();
  if (error_ptr != NULL)
    error_ptr->SetErrorLocation(vector_offset);    // report to the error handler the vector number.

  bool opened_ws = FALSE;
  WSVectorDataStorage* ws_ptr	= GetWSPtr(opened_ws);

  int status		     = 0;

  // read the cell transition table into memory. If they are already in memory
  // this method will return immediately.
  status = ReadCellTransitions();


  // get the vector_data, vector_attrs for this vector (FALSE -> get prev/next vector for processing transitions)
  status	   = GetVectorInfo(pg_ptr, vector_offset, ws_ptr, FALSE);
  if (status != 0)
    {
      return status;  // $$$$$$$$$$$$$ need to add error message
    }


  


  // Get the old contents of the VectorIDdata. This includes the old_wftrefid
  // and the old Headerid
  EV_WFTNameId wftnameid;
  EV_HeaderId headerid;
  EVP_DomainGWID old_domain_gwid_id;

  VectorIDdata.GetData(wftnameid, headerid, old_domain_gwid_id);
  const char* waveform_ref = wftnameid.GetName();

  EVO_SignalHeader *sh = headerid.GetHeader();
  tr_assert (sh != NULL);
  if (error_ptr != NULL)
    // set the error object in the signal header
    sh->SetErrorPtr(error_ptr);
  bool contains_data_ratio_pins = (sh->GetMaxDataRatio() > 1);
  EVO_SignalHeader* defSh = NULL;
  if ((Flags.p.using_default_vec) && (sh->GetSignalPins() != lv_pins)) {
      EV_HeaderId header_id = GetDefaultHeaderId();
      defSh = header_id.GetHeader();
  }
  

  WFTRefID  wftrefid(waveform_ref);
  int wftrefv = (int)wftrefid;

  // Get the id that represents the pattern requirements for this wftref
  int wftnameidv =  (int)wftnameid;

  // Parse the data contained in the vector_str variable
  int16* VectorData = vector_data.GetArray();
  int num_pins = vector_data.GetSize();

  if (overlay_care_pins != -1) {
      // copy the original vector data cellids
      std::vector<int> orig_cellids(VectorData, VectorData+num_pins);

      // set cellids to DefaultVector cellids
      status = ProcessDefaultVector(wftrefv, pg_ptr, sh);
      EV_Pgid shpgid(overlay_care_pins);

      // overlay the cellids for this signal header
      int num_sh_pins = 0;
      int* sh_pinlist = shpgid.GetPinList(num_sh_pins); 
      for (int pin_index = 0; pin_index < num_sh_pins; pin_index++) {
	  int pin = sh_pinlist[pin_index];
	  VectorData[pin] = orig_cellids[pin];
      }
  }

  // check to see if this vector is a scan vector or not and set
  // VectorContainsScanPins, and ScanChainLength (if needed).
  status = SetVectorType(sh);
  if (status != 0) return status;


  int16* prev_vector_data = NULL;
  int16* next_vector_data = NULL;

    {

      std::vector<int16> currentVector(VectorData, VectorData+num_pins);
      int16* currentVectorData = currentVector.data();

      prev_vector_data = PrevVectorData.GetArray();
      // remove cell transitions between the previous vector and this vector
      if (prev_vector_data != NULL)
	ProcessCellTransitions(prev_vector_data, currentVectorData, num_pins, 1, FALSE);

      if (Flags.p.VectorContainsScanPins)
	  // prepare the VectorData array for processing scan transitions. This
	  // method copies the last scan cell into the VectorData array for each
	  // scan pin. This makes the ProcessCellTranstions method process the transitions
	  // between the last element of the scan chain for this vector and the
	  // cellid of the next vector.
	  PrepareScanTransitions(sh, currentVectorData, num_pins, TRUE);
      else if (contains_data_ratio_pins) 
	  // prepare the VectorData array for processing DataRatio transitions. This
	  // method copies the last MultiAliasData cell into the PrevVectorData for
	  // each pin with a DataRatio > 1
	  PrepareMultiAliasDataTransitions((defSh != NULL) ? defSh : sh, currentVectorData, num_pins, TRUE);

      // remove cell transitions between the this vector and the next vector
      next_vector_data = NextVectorData.GetArray();
      if (next_vector_data != NULL)
	ProcessCellTransitions(currentVectorData, next_vector_data, num_pins, 1, FALSE);

      if (Flags.p.VectorContainsScanPins)
	  // remove cell transitions for the scan chain if this vector is a scan vector
	  ProcessScanTransitions(sh, num_pins, 1, FALSE);
      else if (contains_data_ratio_pins)
	  // remove cell transitions for the MultiAliasData if this vector contains pins with DataRatio > 1
	  ProcessMultiAliasDataTransitions((defSh != NULL) ? defSh : sh, num_pins, 1, FALSE);
	  
    }

  // Initialize the array prior to parsing vector.
  int domain_index = domain_pins_pg_ptr->GetDomainIndex(GetDomainId());
  std::vector<unsigned int> UniqueSortedDataRatios = domain_pins_pg_ptr->GetDataRatios(domain_index);
  PatternLV::sm_AliasGroupIdContainer.PreSize(UniqueSortedDataRatios, num_pins+1); // +1 for storing WFTRef id
  PatternLV::sm_PSelIdContainer.PreSize(UniqueSortedDataRatios, num_pins);
  PatternLV::sm_DirIdContainer.PreSize(UniqueSortedDataRatios, num_pins+1); // +1 for storing Keep Alive flag

  const char *background_id = NULL;
  if (Flags.p.VectorContainsScanPins) {
     background_id = GetVectorBackgroundId (vector_offset);
     status = SetBackgroundVector(waveform_ref, background_id, TRUE);
     if (status != 0) return status;
  }
  else if ((Flags.p.using_default_vec) && (sh->GetSignalPins() != lv_pins)) {
      status = ProcessDefaultVector(wftrefv, pg_ptr, sh);
      if (status != 0) return status;
  }

  std::vector<EVP_PatRefReqTable*> refreq_array((UniqueSortedDataRatios.size() > 0) ? UniqueSortedDataRatios[UniqueSortedDataRatios.size()-1]+1 : 0);

  // Parse the data contained in the vector_str variable, FALSE -> do not check for scan warnings
  status = ParseVector(sh, pg_ptr, waveform_ref, wftrefv, refreq_array, vector_str, VectorData, EVP_VecPattern, FALSE, false, FALSE, false, waveform_ref);

  if (status == 0) {
     if (Flags.p.EnableGWIDs == TRUE) {
    	 // update GWID/VectorId field for specified vector
	 ChangeVectorGWId(vector_offset, num_pins, background_id, wftnameidv, refreq_array, UniqueSortedDataRatios);
     }
     if (Flags.p.EnablePSELIds == TRUE) {
    	 // update PSEL field for specified vector
    	 ChangeVectorPSelId(vector_offset, num_pins, background_id, UniqueSortedDataRatios);
     }
     if (Flags.p.EnableDirIds == TRUE) {
    	 // update DIRId field for specified vector
    	 ChangeVectorDirId(vector_offset, num_pins, background_id, UniqueSortedDataRatios);
     }
  }

  PatternLV::sm_AliasGroupIdContainer.Clear();
  PatternLV::sm_PSelIdContainer.Clear();
  PatternLV::sm_DirIdContainer.Clear();

  // status > 0 is a warning, continue processing. Status == 0, ok.
  if (status < 0 ) {
      CleanupVectorData();
      return status;
  }

    {
	std::vector<int16> currentVector(VectorData, VectorData+num_pins);
	int16* currentVectorData = currentVector.data();


	if (Flags.p.VectorContainsScanPins)
	    // prepare the VectorData array for processing scan transitions. This
	    // method copies the first scan cell into the VectorData array for each
	    // scan pin. This makes the ProcessCellTranstions method process the transitions
	    // between the last element of the scan chain for the previous vector and the
	    // first element of the scan chain for the current vector.
	    PrepareScanTransitions(sh, VectorData, num_pins, FALSE);
	else if (contains_data_ratio_pins)
	    // prepare the VectorData array for processing MultiAliasData transitions. This
	    // method copies the first MultiAliasData into the VectorData array for each
	    // pin with DataRatio > 1.
	    PrepareMultiAliasDataTransitions((defSh != NULL) ? defSh : sh, VectorData, num_pins, FALSE);
	
	// add cell transitions between the previous vector and this vector
	if (prev_vector_data != NULL)
	    ProcessCellTransitions(prev_vector_data, VectorData, num_pins, 1, TRUE);

	if (Flags.p.VectorContainsScanPins)
	    // prepare the VectorData array for processing scan transitions. This
	    // method copies the last scan cell into the PrevVectorData array for each
	    // scan pin. This makes the ProcessCellTranstions method process the transitions
	    // between the last element of the scan chain for the previous vector and the
	    // first element of the scan chain for the current vector. The transitions of
	    // the elements in the chain are processed below.
	    PrepareScanTransitions(sh, currentVectorData, num_pins, TRUE);
	else if (contains_data_ratio_pins)
	    // prepare the VectorData array for processing MultiAliasData transitions. This
	    // method copies the last scan cell into the PrevVectorData array for each
	    // pin with a DataRatio > 1.
	    PrepareMultiAliasDataTransitions((defSh != NULL) ? defSh : sh, currentVectorData, num_pins, TRUE);

	
	// add cell transitions between the this vector and the next vector
	if (next_vector_data != NULL)
	    ProcessCellTransitions(currentVectorData, next_vector_data, num_pins, 1, TRUE);
	
	// add cell transitions for the scan chain if this vector is a scan vector
	if (Flags.p.VectorContainsScanPins)
	    ProcessScanTransitions(sh, num_pins, 1, TRUE);
	else if (contains_data_ratio_pins)
	    ProcessMultiAliasDataTransitions((defSh != NULL) ? defSh : sh, num_pins, 1, TRUE);
    }


  // set the cached micro for saving to the segment lookup.
  EV_CachedRMicro = GetReducedMicro(vector_offset);

  // update the work space with the changes.
  status = EndVectorData(vector_offset, vector_data.GetArray(), translate_vector);
  return status;
}

//---------------------------------------------------------------------------------
// This method is used to recompile an existing vector (when the waveform reference
// for the vector is modified. The vector_offset is the locations the
// vector will be compiled to. The return value is the status, 0 -> status OK,
// non 0 -> error.
//---------------------------------------------------------------------------------
int PatternLV::
ChangeWaveformRef(int vector_offset, const char* vector_str, const char* waveform_ref,
                       int translate_vector, int new_vector)

{


  if (work_space_mode == EV_WS_SEQUENTIAL)
    return 0;

  MakeWSPermanent();
      
  EVP_PatternGroup* pg_ptr = GetPGPtr();
  EVP_PatternGroup* domain_pins_pg_ptr = GetPGDomainPinsPtr();

  PatternErrorObject* error_ptr = GetErrorPtr();
  if (error_ptr != NULL)
    error_ptr->SetErrorLocation(vector_offset);    // report to the error handler the vector number.

  bool opened_ws = FALSE;
  WSVectorDataStorage* ws_ptr	= GetWSPtr(opened_ws);

  int status		     = 0;

  // read the cell transition table into memory. If they are already in memory
  // this method will return immediately.
  status = ReadCellTransitions();


  // get the vector_data, vector_attrs for this vector (FALSE -> get prev/next vector for processing transitions)
  status	   = GetVectorInfo(pg_ptr, vector_offset, ws_ptr, FALSE);
  if (status != 0)
      return status;
  

  EV_HeaderId header_id;
  EVP_DomainGWID old_domain_gwid_id;
  EV_WFTNameId old_wftnameid;
  VectorIDdata.GetData(old_wftnameid, header_id, old_domain_gwid_id);
  const char* old_waveform_ref = old_wftnameid.GetName();


  WFTRefID  old_wftrefid(old_waveform_ref);


  EVO_SignalHeader *sh = header_id.GetHeader();
  tr_assert (sh != NULL);
  if (error_ptr != NULL)
    // set the error object in the signal header
    sh->SetErrorPtr(error_ptr);
  bool contains_data_ratio_pins = (sh->GetMaxDataRatio() > 1);
  EVO_SignalHeader* defSh = NULL;
  if ((Flags.p.using_default_vec) && (sh->GetSignalPins() != lv_pins)) {
      EV_HeaderId header_id = GetDefaultHeaderId();
      defSh = header_id.GetHeader();
  }



  // Get the id that represents the pattern requirements for this wftref
  EV_WFTid  old_wftid(old_waveform_ref, cpgid, this);

  if (waveform_ref == NULL || waveform_ref[0] == '\0') {
      // setting the waveform ref to empty, when means the default waveform ref
      waveform_ref = GetDefaultWaveformRef();
      if (waveform_ref == NULL) {
	  // error not waveform ref or default waveform ref sepecified.
	  error_ptr->SetErrorType(EVP_Error_VectorNoWFTRef);
	  int abort = error_ptr->DisplayErrorMsg(vector_offset);        
	  return -1;
      }
  }

  // Get the new wftref id and from that the new patrefid.
  WFTRefID wftrefid(waveform_ref);
  int lwftrefv = (int)wftrefid;
  EV_WFTNameId wftnameid(waveform_ref, cpgid);
  int wftnameidv = (int)wftnameid;

  // update the local to global lookup table, if the file format is EPF.
  // we don't care about the value of local wftrefid thus the void

  (void) GetLWFTRefID(wftrefid);

  SetPeriodLTSADirtyBit(wftnameid, TRUE);

  // Parse the data contained in the vector_str variable
  int16* VectorData = vector_data.GetArray();
  int num_pins = vector_data.GetSize();

  // check to see if this vector is a scan vector or not and set
  // VectorContainsScanPins, and ScanChainLength (if needed).
  status = SetVectorType(sh);
  if (status != 0) return status;

  int16* prev_vector_data = NULL;
  int16* next_vector_data = NULL;

    {

      // remove cell transitions between the previous vector and this vector
      prev_vector_data = PrevVectorData.GetArray();
      if (prev_vector_data != NULL)
	ProcessCellTransitions(prev_vector_data, VectorData, num_pins, 1, FALSE);

      if (Flags.p.VectorContainsScanPins)
	  // prepare the VectorData array for processing scan transitions. This
	  // method copies the last scan cell into the VectorData array for each
	  // scan pin. This makes the ProcessCellTranstions method process the transitions
	  // between the last element of the scan chain for this vector and the
	  // cellid of the next vector.
	  PrepareScanTransitions(sh, vector_data.GetArray(), num_pins, TRUE);
      else
	  // prepare the VectorData array for processing MultiAliasData transitions. This
	  // method copies the last MultiAliasData into the VectorData array for each
	  // pin with DataRatio > 1.
	  PrepareMultiAliasDataTransitions((defSh != NULL) ? defSh : sh, vector_data.GetArray(), num_pins, TRUE);
      
      // remove cell transitions between the this vector and the next vector
      next_vector_data = NextVectorData.GetArray();
      if (next_vector_data != NULL)
	ProcessCellTransitions(VectorData, next_vector_data, num_pins, 1, FALSE);
      
      // remove cell transitions for the scan chain if this vector is a scan vector
      if (Flags.p.VectorContainsScanPins)
	  ProcessScanTransitions(sh, num_pins, 1, FALSE);
      else if (contains_data_ratio_pins)
	  ProcessMultiAliasDataTransitions((defSh != NULL) ? defSh : sh, num_pins, 1, FALSE);
    }

  // Initialize the array prior to parsing vector.
  int domain_index = domain_pins_pg_ptr->GetDomainIndex(GetDomainId());
  std::vector<unsigned int> UniqueSortedDataRatios = domain_pins_pg_ptr->GetDataRatios(domain_index);
  PatternLV::sm_AliasGroupIdContainer.PreSize(UniqueSortedDataRatios, num_pins+1); // +1 for storing WFTRef id
  PatternLV::sm_PSelIdContainer.PreSize(UniqueSortedDataRatios, num_pins);
  PatternLV::sm_DirIdContainer.PreSize(UniqueSortedDataRatios, num_pins+1); // +1 for storing Keep Alive flag

  const char *background_id = NULL;
  if (Flags.p.VectorContainsScanPins) {
     background_id = GetVectorBackgroundId (vector_offset);
     status = SetBackgroundVector(waveform_ref, background_id, TRUE);
     if (status != 0) return status;
  }
  else if ((Flags.p.using_default_vec) && (sh->GetSignalPins() != lv_pins)) {
      status = ProcessDefaultVector(lwftrefv, pg_ptr, sh);
      if (status != 0) return status;
  }

  std::vector<EVP_PatRefReqTable*> refreq_array((UniqueSortedDataRatios.size() > 0) ? UniqueSortedDataRatios[UniqueSortedDataRatios.size()-1]+1 : 0);

  // Parse the data contained in the vector_str variable, FALSE -> do not check for scan warnings
  status = ParseVector(sh, pg_ptr, waveform_ref, lwftrefv, refreq_array, vector_str, VectorData, EVP_VecPattern, FALSE, false, FALSE, false, old_waveform_ref);

  int domain_gwid_index = 0;
  if (status == 0) {
     if (Flags.p.EnableGWIDs == TRUE) {
    	 // update GWID/VectorId field for specified vector
	 domain_gwid_index = ChangeVectorGWId(vector_offset, num_pins, background_id, wftnameidv, refreq_array,  UniqueSortedDataRatios);
     }
     if (Flags.p.EnablePSELIds == TRUE) {
    	 // update PSEL field for specified vector
    	 ChangeVectorPSelId(vector_offset, num_pins, background_id, UniqueSortedDataRatios);
     }
     if (Flags.p.EnableDirIds == TRUE) {
    	 // update DIRId field for specified vector
    	 ChangeVectorDirId(vector_offset, num_pins, background_id, UniqueSortedDataRatios);
     }
  }

  PatternLV::sm_AliasGroupIdContainer.Clear();
  PatternLV::sm_PSelIdContainer.Clear();
  PatternLV::sm_DirIdContainer.Clear();

  // status > 0 is a warning, continue processing. Status == 0, ok.
  if (status < 0) return status;

  if (Flags.p.VectorContainsScanPins)
      // prepare the VectorData array for processing scan transitions. This
      // method copies the first scan cell into the VectorData array for each
      // scan pin. This makes the ProcessCellTranstions method process the transitions
      // between the last element of the scan chain for the previous vector and the
      // first element of the scan chain for the current vector.
      PrepareScanTransitions(sh, VectorData, num_pins, FALSE);
  else if (contains_data_ratio_pins)
      // prepare the VectorData array for processing MultiAliasData transitions. This
      // method copies the first MultiAliasData into the VectorData array for each
      // pin with DataRatio > 1.
    PrepareMultiAliasDataTransitions((defSh != NULL) ? defSh : sh, VectorData, num_pins, FALSE);

  // add cell transitions between the previous vector and this vector
  if (prev_vector_data != NULL)
    ProcessCellTransitions(prev_vector_data, VectorData, num_pins, 1, TRUE);

  if (Flags.p.VectorContainsScanPins)
      // prepare the VectorData array for processing scan transitions. This
      // method copies the last scan cell into the PrevVectorData array for each
      // scan pin. This makes the ProcessCellTranstions method process the transitions
      // between the last element of the scan chain for the previous vector and the
      // first element of the scan chain for the current vector. The transitions of
      // the elements in the chain are processed below.
      PrepareScanTransitions(sh, vector_data.GetArray(), num_pins, TRUE);
  else if (contains_data_ratio_pins)
      // prepare the VectorData array for processing MultiAliasData transitions. This
      // method copies the last MultiAliasData into the VectorData array for each
      // pin with DataRatio > 1.
      PrepareMultiAliasDataTransitions((defSh != NULL) ? defSh : sh, vector_data.GetArray(), num_pins, TRUE);

	
  // add cell transitions between the this vector and the next vector
  if (next_vector_data != NULL)
    ProcessCellTransitions(VectorData, next_vector_data, num_pins, 1, TRUE);
	
  // add cell transitions for the scan chain if this vector is a scan vector
  if (Flags.p.VectorContainsScanPins)
    ProcessScanTransitions(sh, num_pins, 1, TRUE);
  else if (contains_data_ratio_pins)
    ProcessMultiAliasDataTransitions((defSh != NULL) ? defSh : sh, num_pins, 1, TRUE);

  EV_WFTNameId dmsd_nameid(waveform_ref, cpgid);
  EVP_VectorID vectorid(dmsd_nameid, header_id, domain_gwid_index);
  // add an entry the the LtoGVectorids for this cpgid
  (void) GetLVectorId(vectorid);
  VectorIDdata = vectorid;

  EV_CachedRMicro = GetReducedMicro(vector_offset);
  
  // update the work space with the changes.
  status = EndVectorData(vector_offset, VectorData, translate_vector);
  if (old_wftrefid != wftrefid) {
    if (Flags.p.SourceLV) TranslateVector(LV_WFTidChange, vector_offset);
    ChangeNotify(EVP_StaleWSWFRefs, EVP_PatLVMarkDirty);	// make sure the dirty status made it to the PatSetup
  }
  return status;
}




#endif // !defined(STAND_ALONE)


//---------------------------------------------------------------------------------
// This method is used to compile the vector, and waveform_ref with the specified
// signal and create the cellids into the vector_data data member of PatternLV. This
// is used to translate vectors from one signal header to another without modifying 
// the workspace.
//---------------------------------------------------------------------------------
int PatternLV::
CreateCellIds(const char* vector_str, const char* waveform_ref, const EV_HeaderId& headerid)

{

  int status = 0;
  EVP_PatternGroup* pg_ptr = GetPGPtr();
  EVP_PatternGroup* domain_pins_pg_ptr = GetPGDomainPinsPtr();
  EVO_SignalHeader* sh = headerid.GetHeader();
  if (sh == NULL) return -1;

  if (waveform_ref == NULL || waveform_ref[0] == '\0') {
      // setting the waveform ref to empty, when means the default waveform ref
      waveform_ref = GetDefaultWaveformRef();
      if (waveform_ref == NULL) {
	  return -1;
      }
  }

  // Get the new wftref id and from that the new patrefid.
#if defined(STAND_ALONE)
  int domainIndex = domain_pins_pg_ptr->GetDomainIndex(GetDomainId());
  WFTRefID wftrefid(waveform_ref, domainIndex);
#else
  WFTRefID wftrefid(waveform_ref);
#endif
  int lwftrefv = (int)wftrefid;

  // Parse the data contained in the vector_str variable
  //  vector_data.

  // check to see if this vector is a scan vector or not and set
  // VectorContainsScanPins, and ScanChainLength (if needed).
  status = SetVectorType(sh);
  if (status != 0) return status;

  std::vector<unsigned int> UniqueSortedDataRatios = domain_pins_pg_ptr->GetDataRatios(pg_ptr->GetDomainIndex(GetDomainId()));
  std::vector<EVP_PatRefReqTable*> refreq_array((UniqueSortedDataRatios.size() > 0) ? UniqueSortedDataRatios[UniqueSortedDataRatios.size()-1]+1 : 0);
  int16* VectorData = vector_data.GetArray();

  // Parse the data contained in the vector_str variable, FALSE -> do not check for scan warnings

#if !defined (STAND_ALONE)
  status = ParseVector(sh, pg_ptr, waveform_ref, lwftrefv, refreq_array, vector_str, VectorData, EVP_VecPattern, FALSE, true, FALSE);
#else
  status = ParseVector(sh, pg_ptr, domainIndex, waveform_ref, lwftrefv, refreq_array, vector_str, VectorData, EVP_VecPattern, FALSE, true, FALSE);
#endif // !defined (STAND_ALONE)

 
  return status;
}



//-------------------------------------------------------------------------------------------------------
// Displays error message that the epf is corrupt.
//-------------------------------------------------------------------------------------------------------
void PatternLV::
DisplayCorruptFileError(int action) const
{
#if !defined(STAND_ALONE)
  if (tr_sp -> reset_flag != EVs_RUN_MODE) return; 
#endif // !defined(STAND_ALONE)

  PatternErrorObject* error_ptr = ErrorPtr.dref();
  if (error_ptr)
    {
      switch(action)
	{
	case EVP_CorruptFileKill:
	  error_ptr->SetErrorType(EVP_Error_CorruptEpfFileKill);
	  break;
	case EVP_CorruptFileContinue:
	default:
	  error_ptr->SetErrorType(EVP_Error_CorruptEpfFile);
	  break;
	}
      
      error_ptr->DisplayErrorMsg(0);
    }
}





/****************************************************************************/
/*                                                                            */
/****************************************************************************/
const char* PatternLV::
GetDataForPin (int pin_number,  const char* vector_str, int& data_index, EV_HeaderId& header_id, int target_data_ratio_index)

{
    static char cell_name[SH_MAX_CELL_NAME_SIZE];

    EVO_SignalHeader* sh = header_id.GetHeader();
    tr_assert (sh != NULL);

    data_index	    = 0;
    int num_signals = 0;
    sh->InitializeParsing(vector_str, num_signals);

    EVP_PinSupportData* PinSupportDataSubObj = GetPinSupportData();
    if (PinSupportDataSubObj == NULL) { 
	data_index = -1;
	return NULL;
    }
    int maxpgid  = 0;
    int* PerPinDataRatios = PinSupportDataSubObj->GetPerPinDataRatios(maxpgid);
  
    int found	    = FALSE;
    int RecStartIndex = 0;

    for (int count = 0; count < num_signals && found == false; count++) {
	int hex_index=0, rec_index=0, ws_index=0;
	ev_signal_header_type signal_type;
	int more_elements=TRUE;
	int dataRatioIndex =0;
	int dataRatio = 1;
	int numPins = 0;
	
	while (more_elements and found == false)	{
	SignalHeaderParseError st = sh->GetCellName((char*)&cell_name, sizeof (cell_name),
						    hex_index, rec_index, ws_index, signal_type, more_elements);

	    dataRatio = PerPinDataRatios[ws_index];
	//int bus_offset = 0;
	BaseSignalHeaderRec* rec = (BaseSignalHeaderRec*)sh->GetSignalHeaderRec(rec_index);
	    
	    switch (signal_type) {
		
	    case EV_SIGNAL_HEADER_BUS_REC: 
		{
		    if (rec->GetType() == EV_SIGNAL_HEADER_BUS_REC) {
			SignalHeaderBusRec *rec	= (SignalHeaderBusRec*) sh->GetSignalHeaderRec(rec_index);
			int radix		= rec->GetDisplayRadix();
			EV_Pgid pins		= rec->GetPgid();
			
			if (radix > 1) {
			    // this is not currently supported for the  GetDataForPin method
	    //bus_offset = 1;
			    return NULL;
			}
			else {
			    // radix is 1
			    numPins  = 0;
			    int pgid_pin =1;
			    int* pin_list = pins.GetPinList(numPins);
			    for (int busPinIndex = 0; busPinIndex < numPins && found == false; busPinIndex++)    {
				pgid_pin  = pin_list[busPinIndex];
				if (pgid_pin == pin_number && dataRatioIndex == target_data_ratio_index) {
				    found = true;
				    data_index = RecStartIndex + dataRatioIndex + busPinIndex*dataRatio;
				}
			    }
			}
		    }
		}
		break;
		
	    case EV_SIGNAL_HEADER_SCAN_REC:
		// not currently support need to implement this
		return NULL;
		break;
		
	    default:
		numPins = 1;
		if (ws_index == pin_number && dataRatioIndex == target_data_ratio_index) {
	    found = TRUE;
		    data_index = RecStartIndex + dataRatioIndex;
		    break;
		    
		}
		break;
	    }
	    
	    dataRatioIndex++;
	}

	RecStartIndex += (numPins * dataRatio);
    }

    sh->ParsingComplete(-1);

    if  (found) {
	cell_name[0] = vector_str[data_index];
	cell_name[1] = '\0';
	return cell_name;
    }
    else
	return NULL;
}

int PatternLV::
GetNumBackgroundVectors ()
{
    int num_vectors = 0;
    EVP_ScanSupportData* scan_support = GetScanSupportData();
    if (scan_support != NULL) {
	num_vectors = scan_support->GetNumBackgroundVectors();
    }
    return num_vectors;
}

int PatternLV::
GetDefaultBackgroundDefined ()
{
    int is_defined = 0;
    EVP_ScanSupportData* scan_support = GetScanSupportData();
    if (scan_support != NULL) {
	is_defined = scan_support->GetDefaultDefined();
    }
    return is_defined;
}

int16* PatternLV::
GetBackgroundVectorData (int index)
{
    int16* vec_data = NULL;
    EVP_ScanSupportData* scan_support = GetScanSupportData();
    if (scan_support != NULL) {
	vec_data = scan_support->GetBackgroundVectorData(index);
    }
    return vec_data;
}
int PatternLV::
GetNumBackgroundIds () const
{
    int num_ids = 0;
    EVP_ScanSupportData* scan_support = GetScanSupportData();
    if (scan_support != NULL) {
	num_ids = scan_support->GetNumBackgroundStrings();
    }
    return num_ids;
}

const char* PatternLV::
GetBackgroundId (int background_str_index) const
{
    const char* background_id = NULL;
    EVP_ScanSupportData* scan_support = GetScanSupportData();
    if (scan_support != NULL) {
	background_id = scan_support->GetBackgroundId(background_str_index);
    }
    return background_id;
}

int PatternLV::
GetBackgroundStrIndex (int index)
{
    int background_str_index = -1;
    EVP_ScanSupportData* scan_support = GetScanSupportData();
    if (scan_support != NULL) {
	background_str_index = scan_support->GetBackgroundStrIndex(index);
    }
    return background_str_index;
}

const char* PatternLV::
GetVectorBackgroundId (int vector_offset)
{
    const char* background_id = NULL;
    if (IsScanPattern() && vector_offset < GetPatternSize()) {
	bool opened_ws = FALSE;
	WSVectorDataStorage* ws_ptr = GetWSPtr(opened_ws, TRUE);
	int block_num = ws_ptr->GetLocatorArrayIndex(vector_offset);
	int64* scan_offsets;
	int size; 
	int start_loc;
	scan_offsets = ws_ptr->GetScanOffsetsBlock(block_num, start_loc, size);
	int local_offset = vector_offset - start_loc;
	if (scan_offsets[local_offset] & WS_VEC_TYPE_SCAN) {
	    int index = (scan_offsets[local_offset] & WS_BACKGROUND_MASK) >> WS_BACKGROUND_SHIFT;
	    int background_str_index = GetBackgroundStrIndex(index);
	    if (background_str_index > 0)
		background_id = GetBackgroundId(background_str_index);
	}
    }
    return background_id;
}

int PatternLV::
GetVectorBackgroundIndex (int vector_offset)
{
    int background_index = -1;
    if (IsScanPattern() && vector_offset < GetPatternSize()) {
	bool opened_ws = FALSE;
	WSVectorDataStorage* ws_ptr = GetWSPtr(opened_ws, TRUE);
	int block_num = ws_ptr->GetLocatorArrayIndex(vector_offset);
	int64* scan_offsets;
	int size;
	int start_loc;
	scan_offsets = ws_ptr->GetScanOffsetsBlock(block_num, start_loc, size);
	int local_offset = vector_offset - start_loc;
	if (scan_offsets[local_offset] & WS_VEC_TYPE_SCAN) {
	    background_index = (scan_offsets[local_offset] & WS_BACKGROUND_MASK) >> WS_BACKGROUND_SHIFT;
	}
    }
    return background_index;
}


//***************************************************************************
// Add GWId to RefReqs
//***************************************************************************
int PatternLV::
AddGWIdToList(int vector_offset, int num_pins, const char* background_id, int wft_nameid, 
              const std::vector<unsigned int>& uniqueDataRatios,
              const std::vector<EVP_PatRefReqTable*>& refreq_array)
    
{
    int num_data_ratios = uniqueDataRatios.size();
    if (num_data_ratios <= 0) return -1;

    std::vector<unsigned int> domainGWIdData; // Data: { NumSlices, DigSliceM, DRm_Id1, DRm_Id2, ..., DRm_IdM, DigSliceN, DRn_Id1, DRn_Id2, ..., DRn_IdN, ... }
    domainGWIdData.push_back(num_data_ratios);
    for (int data_ratio_index = 0; data_ratio_index < num_data_ratios; ++data_ratio_index) {
        int data_ratio = uniqueDataRatios[data_ratio_index];
        if (data_ratio <= 0) return -1;
        EVP_PatRefReqTable* refreqs = refreq_array[data_ratio];
        if (refreqs == NULL) return -1;

        WSVectorDataStorage* ratio_ws_ptr = GetDataRatioWSPtr(data_ratio);
        if (ratio_ws_ptr == NULL) return -1;

        domainGWIdData.push_back((int)UTLDigitalSlice(GetDomainId(), data_ratio));

        std::vector<int> ratio_ids;
        for (int data_ratio_phase = 0; data_ratio_phase < data_ratio; ++data_ratio_phase) {
            // Add the wft_nameid as last entry for AliasGroupId lookup
            PatternLV::sm_AliasGroupIdContainer.SetPatData(data_ratio, data_ratio_phase, num_pins, wft_nameid);
            // Get the AliasGroup values for each pins on a vector row for given DataRatio
            const Vector1dInt& aliasGrpValues = PatternLV::sm_AliasGroupIdContainer.GetPatDataVector(data_ratio, data_ratio_phase);
            EVP_IdGWID gwid(aliasGrpValues);
            int global_gwidid = gwid.GetID();
            domainGWIdData.push_back(global_gwidid);
            int localGWId = m_GWIdSupport.AddDataRatioId(data_ratio, global_gwidid, (vector_offset >= 0) ? 1 : 0);
            ratio_ids.push_back(localGWId);
#if !defined (STAND_ALONE)
            int pos;
	    // vector_offset == -1 for the DefaultVector, add the gwid for the DefaultVector also
	    if (vector_offset >= -1) (void)refreqs->AddGwidToList(global_gwidid, pos);
#else 
            if (vector_offset >= -1) (void)refreqs->AddGwidToList(global_gwidid);
#endif
        }
        if (vector_offset >= 0) ratio_ws_ptr->SetGWID(vector_offset, ratio_ids);
    }
    WSVectorDataStorage* ratio1_ws_ptr = GetDataRatioWSPtr(1);
    if (ratio1_ws_ptr == NULL) return -1;
    EVP_DomainGWID newGlobalDomainGWId(domainGWIdData);
    int new_local_domain_gwid = m_DomainGWIdSupport.AddDataRatioId(0, newGlobalDomainGWId.GetID(), (vector_offset >= 0) ? 1 : 0);
    ratio1_ws_ptr->SetDomainGWID(vector_offset, new_local_domain_gwid);

    // Save/Check DomainGWId off for later because BG Vector is only parsed once.
    if (Flags.p.VectorContainsScanPins) {
        SetBackgroundVectorGwid(this->CurrentBackgroundIndex, newGlobalDomainGWId.GetID(), background_id);
    }
    return (newGlobalDomainGWId.GetIdIndex());
} // PatternLV::AddGWIdToList()

//***************************************************************************
// Change vector GWid and save it in RefReqs
//***************************************************************************
int PatternLV::ChangeVectorGWId(int vector_offset, int num_pins, const char*backgroundId, int wft_nameid, 
                                const std::vector<EVP_PatRefReqTable*>& refreq_array,
                                const std::vector<unsigned int>& uniqueDataRatios)
{
    if (vector_offset < 0) return -1;
    int num_data_ratios = uniqueDataRatios.size();
    if (num_data_ratios <= 0) return -1;

    std::vector<unsigned int> newDomainGWIdData; // Data: { NumSlices, DigSliceM, DRm_Id1, DRm_Id2, ..., DRm_IdM, DigSliceN, DRn_Id1, DRn_Id2, ..., DRn_IdN, ... }
    newDomainGWIdData.push_back(num_data_ratios);
    for (int data_ratio_index = 0; data_ratio_index < num_data_ratios; ++data_ratio_index) {
        int data_ratio = uniqueDataRatios[data_ratio_index];
        if (data_ratio <= 0) return -1;
        // EVP_PatRefReqTable* refreqs = refreq_array[data_ratio];
        // if (refreqs == NULL) return -1;
        WSVectorDataStorage* ratio_ws_ptr = GetDataRatioWSPtr(data_ratio);
        if (ratio_ws_ptr == NULL) return -1;
        newDomainGWIdData.push_back((int)UTLDigitalSlice(GetDomainId(), data_ratio));
        std::vector<int> new_ratio_ids, old_ratio_ids;
        ratio_ws_ptr->GetGWID(vector_offset, old_ratio_ids);
        for (int data_ratio_phase = 0; data_ratio_phase < data_ratio; ++data_ratio_phase) {
            // Add the wft_nameid as last entry for AliasGroupId lookup
            PatternLV::sm_AliasGroupIdContainer.SetPatData(data_ratio, data_ratio_phase, num_pins, wft_nameid);
            // Get the AliasGroup values for each pins on a vector row for given DataRatio
            const Vector1dInt& aliasGrpValues = PatternLV::sm_AliasGroupIdContainer.GetPatDataVector(data_ratio, data_ratio_phase);
            EVP_IdGWID gwid(aliasGrpValues);
            int global_gwidid = gwid.GetID();
            newDomainGWIdData.push_back(global_gwidid);
            int oldDataRatioId = old_ratio_ids[data_ratio_phase];
            int localGWId = m_GWIdSupport.ChangeDataRatioId(data_ratio, oldDataRatioId, global_gwidid);
            new_ratio_ids.push_back(localGWId);
        }
        ratio_ws_ptr->SetGWID(vector_offset, new_ratio_ids);
    }
    WSVectorDataStorage* ratio1_ws_ptr = GetDataRatioWSPtr(1);
    if (ratio1_ws_ptr == NULL) return -1;
    int old_local_domain_gwid = ratio1_ws_ptr->GetDomainGWID(vector_offset);
    EVP_DomainGWID oldGlobalDomainGWId(m_DomainGWIdSupport.GetGlobalId(old_local_domain_gwid));
    EVP_DomainGWID newGlobalDomainGWId(newDomainGWIdData);
    if (newGlobalDomainGWId.GetID() != oldGlobalDomainGWId.GetID()) {
        int new_local_domain_gwid = m_DomainGWIdSupport.ChangeDataRatioId(0, old_local_domain_gwid, newGlobalDomainGWId.GetID());
        ratio1_ws_ptr->SetDomainGWID(vector_offset, new_local_domain_gwid);
        // Data: { NumSlices, DigSliceM, DRm_Id1, DRm_Id2, ..., DRm_IdM, DigSliceN, DRn_Id1, DRn_Id2, ..., DRn_IdN, ... }
        std::vector<unsigned int> oldDomainGWIdData = oldGlobalDomainGWId.GetData();
        if (oldDomainGWIdData.size() == newDomainGWIdData.size()) {
            std::vector<unsigned int>::const_iterator old_data_iter = oldDomainGWIdData.begin();
            std::vector<unsigned int>::const_iterator new_data_iter = newDomainGWIdData.begin();
            unsigned int old_num_slices = *old_data_iter; ++old_data_iter;
            unsigned int new_num_slices = *new_data_iter; ++new_data_iter;
            if ((old_num_slices == new_num_slices) || (old_data_iter != oldDomainGWIdData.end()) && (new_data_iter != newDomainGWIdData.end())) {
                for (int si = 0; ((si < new_num_slices) && (old_data_iter != oldDomainGWIdData.end()) && (new_data_iter != newDomainGWIdData.end())); ++si) {
                    UTLDigitalSlice old_slice(*old_data_iter); ++old_data_iter;
                    UTLDigitalSlice new_slice(*new_data_iter); ++new_data_iter;
                    int old_slice_data_ratio = old_slice.GetDataRatio();
                    int new_slice_data_ratio = new_slice.GetDataRatio();
                    if (old_slice_data_ratio == new_slice_data_ratio) {
                        EVP_PatRefReqTable* refreqs = refreq_array[new_slice_data_ratio];
                        if (refreqs == NULL) return -1;
                        for (int dr_phase = 0; ((dr_phase < new_slice_data_ratio) && (old_data_iter != oldDomainGWIdData.end()) && (new_data_iter != newDomainGWIdData.end())); ++dr_phase) {
                            EVP_IdGWID oldGwidId(*old_data_iter); ++old_data_iter;
                            EVP_IdGWID newGwidId(*new_data_iter); ++new_data_iter;
                            if (oldGwidId.GetID() != newGwidId.GetID()) {
                                // Unsubmit the oldGwidId and Submit the newGwidId
                                int oldDataRatioId = m_GWIdSupport.GetLocalId(oldGwidId.GetID());
                                m_GWIdSupport.ChangeDataRatioId(new_slice_data_ratio, oldDataRatioId, newGwidId.GetID());
                                // decrements Usage in the global table for old gwid.
#if !defined (STAND_ALONE)
                                int old_usage = 0;
                                refreqs->DecrementGwidUsage(oldGwidId, old_usage);
                                // increment Usage in the global table for new gwid.
                                int pos = 0;
                                if (vector_offset >= 0) (void)refreqs->AddGwidToList(newGwidId.GetID(), pos);
#else 
                                if (vector_offset >= 0) (void)refreqs->AddGwidToList(newGwidId.GetID());
#endif
                            }
                        } // for (int dr_phase = 0; ...)
                    } // if (old_slice_data_ratio == new_slice_data_ratio)
                } // for (int si = 0; ...)
            } // if ((old_num_slices == new_num_slices) ...)
        } // if (oldDomainGWIdData.size() == newDomainGWIdData.size())
#if !defined (STAND_ALONE)
	else if (oldDomainGWIdData.size() == 0) {
	    // creating a new vector there is no old usage yet, add the new usage, this is needed for InsertVector
            std::vector<unsigned int>::const_iterator new_data_iter = newDomainGWIdData.begin();
            unsigned int new_num_slices = *new_data_iter; ++new_data_iter;
	    for (int si = 0; si < new_num_slices &&  new_data_iter != newDomainGWIdData.end(); ++si) {
		UTLDigitalSlice new_slice(*new_data_iter); ++new_data_iter;
		int new_slice_data_ratio = new_slice.GetDataRatio();
		EVP_PatRefReqTable* refreqs = refreq_array[new_slice_data_ratio];
		if (refreqs == NULL) return -1;
		for (int dr_phase = 0; ((dr_phase < new_slice_data_ratio) && (new_data_iter != newDomainGWIdData.end())); ++dr_phase) {
		    EVP_IdGWID newGwidId(*new_data_iter); ++new_data_iter;
		    // Unsubmit the oldGwidId and Submit the newGwidId
		    m_GWIdSupport.ChangeDataRatioId(new_slice_data_ratio, -1, newGwidId.GetID());
		    // decrements Usage in the global table for old gwid.
		    // increment Usage in the global table for new gwid.
		    int pos = 0;
		    if (vector_offset >= 0) (void)refreqs->AddGwidToList(newGwidId.GetID(), pos);
		}
	    }
	}
#endif



        // VectorIDdata contains the old vector id at current vector location, replace it with new VectorId
        EV_WFTNameId wftnameid;
        EV_HeaderId headerid;
        EVP_DomainGWID vectorGlobalDomainGWId;
        VectorIDdata.GetData(wftnameid, headerid, vectorGlobalDomainGWId);
        EVP_VectorID vectorid(wftnameid, headerid, newGlobalDomainGWId.GetIdIndex());
#if !defined (STAND_ALONE)
        // add an entry the the LtoGVectorids for this cpgid
        (void) GetLVectorId(vectorid);
#endif
        VectorIDdata = vectorid;

        // Save/Check DomainGWId off for later because BG Vector is only parsed once.
        if (Flags.p.VectorContainsScanPins) {
            SetBackgroundVectorGwid(this->CurrentBackgroundIndex, newGlobalDomainGWId.GetID(), backgroundId);
        }
    } // if (newGlobalDomainGWId.GetID() != oldGlobalDomainGWId.GetID())
    return (newGlobalDomainGWId.GetIdIndex());
} // PatternLV::ChangeVectorGWId()

 

//***************************************************************************
// Add PSelId to PSelIdsList
//***************************************************************************
int PatternLV::AddPSelIdToList(int vector_offset, int /* num_pins */, const char* backgroundId, const std::vector<unsigned int>& uniqueDataRatios)
{
    int num_data_ratios = uniqueDataRatios.size();
    if (num_data_ratios <= 0) return -1;

    std::vector<unsigned int> domainPSelIdData; // Data: { NumSlices, DigSliceM, DRm_Id1, DRm_Id2, ..., DRm_IdM, DigSliceN, DRn_Id1, DRn_Id2, ..., DRn_IdN, ... }
    domainPSelIdData.push_back(num_data_ratios);
    for (int data_ratio_index = 0; data_ratio_index < num_data_ratios; ++data_ratio_index) {
        int data_ratio = uniqueDataRatios[data_ratio_index];
        if (data_ratio <= 0) return -1;

        WSVectorDataStorage* ratio_ws_ptr = GetDataRatioWSPtr(data_ratio);
        if (ratio_ws_ptr == NULL) return -1;

        domainPSelIdData.push_back((int)UTLDigitalSlice(GetDomainId(), data_ratio));

        std::vector<unsigned int> ratio_ids;
        for (int data_ratio_phase = 0; data_ratio_phase < data_ratio; ++data_ratio_phase) {
            // Get the PSel values for each pins on a vector row for given DataRatio
            const Vector1dInt& pselValues = PatternLV::sm_PSelIdContainer.GetPatDataVector(data_ratio, data_ratio_phase);
            EVP_PSELId pselId(pselValues);
            domainPSelIdData.push_back(pselId.GetID());
            int localPSelId = m_PSelIdSupport.AddDataRatioId(data_ratio, pselId.GetID(), (vector_offset >= 0) ? 1 : 0);
            ratio_ids.push_back(localPSelId);
        }
        if (vector_offset >= 0) ratio_ws_ptr->SetPSelNumber(vector_offset, ratio_ids);
    }
    WSVectorDataStorage* ratio1_ws_ptr = GetDataRatioWSPtr(1);
    if (ratio1_ws_ptr == NULL) return -1;
    EVP_DomainPSelId newDomainPSelId(domainPSelIdData);
    int new_local_domain_pselid = m_DomainPSelIdSupport.AddDataRatioId(0, newDomainPSelId.GetID(), (vector_offset >= 0) ? 1 : 0);
    ratio1_ws_ptr->SetDomainPSelId(vector_offset, new_local_domain_pselid);

    // Save/Check DomainPSelId off for later because BG Vector is only parsed once.
    if (Flags.p.VectorContainsScanPins) {
        SetBackgroundVectorPSelId(this->CurrentBackgroundIndex, newDomainPSelId.GetID(), backgroundId);
    }

    return (newDomainPSelId.GetID());
} // PatternLV::AddPSelIdToList()

// ---------------------------------------------------------------------------

// This method is used to return set of DomainPatSelId for the source pattern.
// Use UTLDomainPatSelIdSupport to get per slice PatSelIds for given DomainPatSelId.
// Returns empty set, for invalid source pattern or if pattern does not contain DomainPatSelId.
void PatternLV::GetPatSelIdsByDomain(std::set<unsigned int>& domainPatSelIdSupport) const
{
    domainPatSelIdSupport.clear();
    const IntArray& domain_pselid_usage = m_DomainPSelIdSupport.GetIdUsageCount();
    const int* domain_pselid_usage_array = (const int*)domain_pselid_usage.GetArray();
    const IntArray& domain_pselid_ltog_lookup = m_DomainPSelIdSupport.GetLocalToGlobalIdLookup();
    const int* domain_pselid_ltog_lookup_array = (const int*)domain_pselid_ltog_lookup.GetArray();
    int num_ids = domain_pselid_ltog_lookup.LargestDefined() + 1;
    for (int ii = 0; ii < num_ids; ++ii) {
        if (domain_pselid_usage_array[ii] > 0) {
            domainPatSelIdSupport.insert(domain_pselid_ltog_lookup_array[ii]); // add the global DomainPSelId
        }
    }
} // PatternLV::GetPatSelIdsByDomain()

// ---------------------------------------------------------------------------

// This method is used to return set of PatSelId for the given digital slice of the pattern.
// Use UTLPatSelectSupport to get additional information for given PatSelId.
// Returns empty set, for invalid source pattern, digital slice or if pattern does not contain PatSelId.
void PatternLV::GetPatSelIdsBySlice (const UTLDigitalSlice& digSlice, std::set<unsigned int>& patSelIdSupport) const
{
    patSelIdSupport.clear();
    const IntArray& slice_ids = m_PSelIdSupport.GetDataSliceIdSet(digSlice.GetDataRatio());
    int num_ids = slice_ids.LargestDefined() + 1;
    if (num_ids > 0) {
        const int* slice_ids_array = slice_ids.GetArray();
        for (int ii = 0; ii < num_ids; ++ii) {
            patSelIdSupport.insert(slice_ids_array[ii]); // add the global EVP_PSELId
        }
    }
} // PatternLV::GetPatSelIdsBySlice()

// ---------------------------------------------------------------------------

// This method is used to return set of DomainDirId for the source pattern.
// Use UTLDomainDirIdSupport to get per slice DirIds for given DomainDirId.
// Returns empty set, for invalid source pattern or if pattern does not contain DomainDirId.
void PatternLV::GetDirIdsByDomain (std::set<unsigned int>& domainDirIdSupport) const
{
    domainDirIdSupport.clear();
    const IntArray& domain_dirid_usage = m_DomainDirIdSupport.GetIdUsageCount();
    const int* domain_dirid_usage_array = (const int*)domain_dirid_usage.GetArray();
    const IntArray& domain_dirid_ltog_lookup = m_DomainDirIdSupport.GetLocalToGlobalIdLookup();
    const int* domain_dirid_ltog_lookup_array = (const int*)domain_dirid_ltog_lookup.GetArray();
    int num_ids = domain_dirid_ltog_lookup.LargestDefined() + 1;
    for (int ii = 0; ii < num_ids; ++ii) {
        if (domain_dirid_usage_array[ii] > 0) {
            domainDirIdSupport.insert(domain_dirid_ltog_lookup_array[ii]); // add the global DomainDirId
        }
    }
} // PatternLV::GetDirIdsByDomain()

// ---------------------------------------------------------------------------

// This method is used to return set of DirId for the given digital slice of the pattern.
// Use UTLDirIdSupport object to get additional information for given DirId.
// Returns empty set, for invalid source pattern, digital slice or if pattern does not contain DirId.
void PatternLV::GetDirIdsBySlice (const UTLDigitalSlice& digSlice, std::set<unsigned int>& dirIdSupport) const
{
    dirIdSupport.clear();
    const IntArray& slice_ids = m_DirIdSupport.GetDataSliceIdSet(digSlice.GetDataRatio());
    int num_ids = slice_ids.LargestDefined() + 1;
    if (num_ids > 0) {
        const int* slice_ids_array = slice_ids.GetArray();
        for (int ii = 0; ii < num_ids; ++ii) {
            dirIdSupport.insert(slice_ids_array[ii]); // add the global EVP_IdDir
        }
    }
} // PatternLV::GetDirIdsBySlice()

// ---------------------------------------------------------------------------

// This method is used to return set of DomainGWid for the source pattern.
// Use UTLDomainGWidSupport to get per slice GWids for given DomainGWid.
// Returns empty set, for invalid source pattern or if pattern does not contain DomainGWid.
void PatternLV::GetGWidsByDomain (std::set<unsigned int>& domainGWidSupport) const
{
    domainGWidSupport.clear();
    const IntArray& domain_gwid_usage = m_DomainGWIdSupport.GetIdUsageCount();
    const int* domain_gwid_usage_array = (const int*)domain_gwid_usage.GetArray();
    const IntArray& domain_gwid_ltog_lookup = m_DomainGWIdSupport.GetLocalToGlobalIdLookup();
    const int* domain_gwid_ltog_lookup_array = (const int*)domain_gwid_ltog_lookup.GetArray();
    int num_ids = domain_gwid_ltog_lookup.LargestDefined() + 1;
    for (int ii = 0; ii < num_ids; ++ii) {
        if (domain_gwid_usage_array[ii] > 0) {
            domainGWidSupport.insert(domain_gwid_ltog_lookup_array[ii]); // add the global DomainGWId
        }
    }
} // PatternLV::GetGWidsByDomain()

// ---------------------------------------------------------------------------

// This method is used to return set of GWid for the given digital slice of the pattern.
// Use UTLGWidSupport object to get additional information for given GWid.
// Returns empty set, for invalid source pattern, digital slice or if pattern does not contain GWid.
void PatternLV::GetGWidsBySlice (const UTLDigitalSlice& digSlice, std::set<unsigned int>& gwidSupport) const
{
    gwidSupport.clear();
    const IntArray& slice_ids = m_GWIdSupport.GetDataSliceIdSet(digSlice.GetDataRatio());
    int num_ids = slice_ids.LargestDefined() + 1;
    if (num_ids > 0) {
        const int* slice_ids_array = slice_ids.GetArray();
        for (int ii = 0; ii < num_ids; ++ii) {
            gwidSupport.insert(slice_ids_array[ii]); // add the global EVP_IdGWID
        }
    }
} // PatternLV::GetGWidsBySlice()

//***************************************************************************
// Get the global Direction Ids and usages.
// Note: The returned vector of DirIds and usage is across all digital slices of current source pattern domain.
//       Use GetDirIdsBySlice() API to get only set of DirIds used for any given digital slice of current source pattern.
//***************************************************************************
int PatternLV::GetDirIds(std::vector<int> &dirIds, std::vector<int> &usage) const
{
    dirIds.clear();
    usage.clear();
    const IntArray& ltog_dirid_lookup = m_DirIdSupport.GetLocalToGlobalIdLookup();
    const IntArray& ltog_dirid_usage = m_DirIdSupport.GetIdUsageCount();
    int numDirIds = ltog_dirid_lookup.LargestDefined() + 1;
    if (numDirIds > 0) {
	int* ltog_dirid_lookup_array = ltog_dirid_lookup.GetArray();
	int* ltog_dirid_usage_array = ltog_dirid_usage.GetArray();
	dirIds.assign(ltog_dirid_lookup_array, ltog_dirid_lookup_array+numDirIds);
	usage.assign(ltog_dirid_usage_array, ltog_dirid_usage_array+numDirIds);
    }
    return numDirIds;
} // PatternLV::GetDirIds()

//***************************************************************************
// Add DirId to DirIdsList
// List is made up of global ids
// Distinguishes between dirids in KA pattern by setting last bit in array.
//***************************************************************************
int PatternLV::AddDirIdToList(int vector_offset, int num_pins, const char* backgroundId, const std::vector<unsigned int>& uniqueDataRatios)
{
    int num_data_ratios = uniqueDataRatios.size();
    if (num_data_ratios <= 0) return -1;
    int keepAlive = (Pattern_type.GetPatternContent() == UTL_KAP_PAT) ? 1 : 0;

    std::vector<unsigned int> domainDirIdData; // Data: { NumSlices, DigSliceM, DRm_Id1, DRm_Id2, ..., DRm_IdM, DigSliceN, DRn_Id1, DRn_Id2, ..., DRn_IdN, ... }
    domainDirIdData.push_back(num_data_ratios);
    for (int data_ratio_index = 0; data_ratio_index < num_data_ratios; ++data_ratio_index) {
        int data_ratio = uniqueDataRatios[data_ratio_index];
        if (data_ratio <= 0) return -1;

        WSVectorDataStorage* ratio_ws_ptr = GetDataRatioWSPtr(data_ratio);
        if (ratio_ws_ptr == NULL) return -1;

        domainDirIdData.push_back((int)UTLDigitalSlice(GetDomainId(), data_ratio));

        std::vector<int> ratio_ids;
        for (int data_ratio_phase = 0; data_ratio_phase < data_ratio; ++data_ratio_phase) {
            // Add the KeepAlive flag as last entry for DirId lookup
            PatternLV::sm_DirIdContainer.SetPatData(data_ratio, data_ratio_phase, num_pins, keepAlive);
            // Get the DirId values for each pins on a vector row for given DataRatio
            const Vector1dInt& dirValues = PatternLV::sm_DirIdContainer.GetPatDataVector(data_ratio, data_ratio_phase);
            EVP_IdDir dirId(dirValues);
            domainDirIdData.push_back(dirId.GetID());
            int localDirId = m_DirIdSupport.AddDataRatioId(data_ratio, dirId.GetID(), (vector_offset >= 0) ? 1 : 0);
            ratio_ids.push_back(localDirId);
        }
        if (vector_offset >= 0) ratio_ws_ptr->SetDirId(vector_offset, ratio_ids);
    }
    WSVectorDataStorage* ratio1_ws_ptr = GetDataRatioWSPtr(1);
    if (ratio1_ws_ptr == NULL) return -1;
    EVP_DomainDirId newGlobalDomainDirId(domainDirIdData);
    int new_local_domain_dirid = m_DomainDirIdSupport.AddDataRatioId(0, newGlobalDomainDirId.GetID(), (vector_offset >= 0) ? 1 : 0);
    ratio1_ws_ptr->SetDomainDirId(vector_offset, new_local_domain_dirid);

    // Save/Check DomainDirId off for later because BG Vector is only parsed once.
    if (Flags.p.VectorContainsScanPins) {
        SetBackgroundVectorDirId(this->CurrentBackgroundIndex, newGlobalDomainDirId.GetID(), backgroundId);
    }

    return (newGlobalDomainDirId.GetID());
} // PatternLV::AddDirIdToList()

//***************************************************************************
// Change vector PSELId and save it in PSelIdsList
//***************************************************************************
int PatternLV::ChangeVectorPSelId(int vector_offset, int /* num_pins */, const char* backgroundId,
                                  const std::vector<unsigned int>& uniqueDataRatios)

{
    if (vector_offset < 0) return -1;
    int num_data_ratios = uniqueDataRatios.size();
    if (num_data_ratios <= 0) return -1;

    SetFileDirtyBits(LV_PSELIDsDirty);
    std::vector<unsigned int> domainPSelIdData; // Data: { NumSlices, DigSliceM, DRm_Id1, DRm_Id2, ..., DRm_IdM, DigSliceN, DRn_Id1, DRn_Id2, ..., DRn_IdN, ... }
    domainPSelIdData.push_back(num_data_ratios);
    for (int data_ratio_index = 0; data_ratio_index < num_data_ratios; ++data_ratio_index) {
        int data_ratio = uniqueDataRatios[data_ratio_index];
        if (data_ratio <= 0) return -1;

        WSVectorDataStorage* ratio_ws_ptr = GetDataRatioWSPtr(data_ratio);
        if (ratio_ws_ptr == NULL) return -1;

        domainPSelIdData.push_back((int)UTLDigitalSlice(GetDomainId(), data_ratio));

        std::vector<unsigned int> new_ratio_ids, old_ratio_ids;
        ratio_ws_ptr->GetPSelNumber(vector_offset, old_ratio_ids);
        for (int data_ratio_phase = 0; data_ratio_phase < data_ratio; ++data_ratio_phase) {
            // Get the PSel values for each pins on a vector row for given DataRatio
            const Vector1dInt& pselValues = PatternLV::sm_PSelIdContainer.GetPatDataVector(data_ratio, data_ratio_phase);
            EVP_PSELId pselId(pselValues);
            domainPSelIdData.push_back(pselId.GetID());
            int oldDataRatioId = old_ratio_ids[data_ratio_phase];
            int localPSelId = m_PSelIdSupport.ChangeDataRatioId(data_ratio, oldDataRatioId, pselId.GetID());
            new_ratio_ids.push_back(localPSelId);
        }
        ratio_ws_ptr->SetPSelNumber(vector_offset, new_ratio_ids);
    }
    WSVectorDataStorage* ratio1_ws_ptr = GetDataRatioWSPtr(1);
    if (ratio1_ws_ptr == NULL) return -1;
    int old_local_domain_pselid = ratio1_ws_ptr->GetDomainPSelId(vector_offset);
    EVP_DomainPSelId newDomainPSelId(domainPSelIdData);
    int new_local_domain_pselid = m_DomainPSelIdSupport.ChangeDataRatioId(0, old_local_domain_pselid, newDomainPSelId.GetID());
    ratio1_ws_ptr->SetDomainPSelId(vector_offset, new_local_domain_pselid);

    // Save/Check DomainPSelId off for later because BG Vector is only parsed once.
    if (Flags.p.VectorContainsScanPins) {
        SetBackgroundVectorPSelId(this->CurrentBackgroundIndex, newDomainPSelId.GetID(), backgroundId);
    }
    return (newDomainPSelId.GetID());
} // PatternLV::ChangeVectorPSelId()

#if !defined(STAND_ALONE)
//***************************************************************************
// Change vector direction id and save it in m_DomainDirIdSupport
//***************************************************************************
int PatternLV::ChangeVectorDirId(int vector_offset, int num_pins, const char* backgroundId,
                                 const std::vector<unsigned int>& uniqueDataRatios)
{
    if (vector_offset < 0) return -1;
    int num_data_ratios = uniqueDataRatios.size();
    if (num_data_ratios <= 0) return -1;
    int keepAlive = (Pattern_type.GetPatternContent() == UTL_KAP_PAT) ? 1 : 0;
    SetFileDirtyBits(LV_DirIDsDirty);

    std::vector<unsigned int> domainDirIdData; // Data: { NumSlices, DigSliceM, DRm_Id1, DRm_Id2, ..., DRm_IdM, DigSliceN, DRn_Id1, DRn_Id2, ..., DRn_IdN, ... }
    domainDirIdData.push_back(num_data_ratios);
    for (int data_ratio_index = 0; data_ratio_index < num_data_ratios; ++data_ratio_index) {
        int data_ratio = uniqueDataRatios[data_ratio_index];
        if (data_ratio <= 0) return -1;

        WSVectorDataStorage* ratio_ws_ptr = GetDataRatioWSPtr(data_ratio);
        if (ratio_ws_ptr == NULL) return -1;

        domainDirIdData.push_back((int)UTLDigitalSlice(GetDomainId(), data_ratio));

        std::vector<int> new_ratio_ids, old_ratio_ids;
        ratio_ws_ptr->GetDirId(vector_offset, old_ratio_ids);
        for (int data_ratio_phase = 0; data_ratio_phase < data_ratio; ++data_ratio_phase) {
            // Add the KeepAlive flag as last entry for DirId lookup
            PatternLV::sm_DirIdContainer.SetPatData(data_ratio, data_ratio_phase, num_pins, keepAlive);
            // Get the Dir values for each pins on a vector row for given DataRatio
            const Vector1dInt& dirValues = PatternLV::sm_DirIdContainer.GetPatDataVector(data_ratio, data_ratio_phase);
            EVP_IdDir dirId(dirValues);
            domainDirIdData.push_back(dirId.GetID());
            int oldDataRatioId = old_ratio_ids[data_ratio_phase];
            int localDirId = m_DirIdSupport.ChangeDataRatioId(data_ratio, oldDataRatioId, dirId.GetID());
            new_ratio_ids.push_back(localDirId);
        }
        ratio_ws_ptr->SetDirId(vector_offset, new_ratio_ids);
    }
    WSVectorDataStorage* ratio1_ws_ptr = GetDataRatioWSPtr(1);
    if (ratio1_ws_ptr == NULL) return -1;
    int old_local_domain_dirid = ratio1_ws_ptr->GetDomainDirId(vector_offset);
    EVP_DomainDirId newGlobalDomainDirId(domainDirIdData);
    int new_local_domain_dirid = m_DomainDirIdSupport.ChangeDataRatioId(0, old_local_domain_dirid, newGlobalDomainDirId.GetID());
    ratio1_ws_ptr->SetDomainDirId(vector_offset, new_local_domain_dirid);

    // Save/Check DomainDirId off for later because BG Vector is only parsed once.
    if (Flags.p.VectorContainsScanPins) {
        SetBackgroundVectorDirId(this->CurrentBackgroundIndex, newGlobalDomainDirId.GetID(), backgroundId);
    }
    return (newGlobalDomainDirId.GetID());
}  // end of ChangeVectorDirId

//-------------------------------------------------------------------------------------------------------
// This is used to do a quick parse of just the micro instructions seen in the epf to 
// determine if they are all valid.  This is called by the pattern loader and if !ok then 
// an error can be thrown against the micro instruction in microBuf.  This is used to catch
// out of date micro instructions that are no longer supported.  A recompile will be necessary
// to fix the problem.
//-------------------------------------------------------------------------------------------------------
boolean PatternLV::
CheckForValidMicroInstr(char* &microBuf, std::vector<int> &label_locations)
{
  label_locations.clear();
  EVi_RefTable* label_rec = NULL;
  int num_labels = 0;
  int inst_type = 0;

  boolean ok = TRUE;
  // set the bits for the TR micro-instructions used.
  if (Flags.p.MicroInstTableUsed)
    {
      MicroInstTable* micro_inst_table = MicroInstDataPtr.dref();
      if (micro_inst_table != NULL)
	{
	  int num_micro_insts = micro_inst_table->GetNumMicroInst();
	  for (int micro_index = 0; micro_index < num_micro_insts && ok; micro_index++)
	    {
	      const char* micro = micro_inst_table->GetMicroInstData(micro_index);
	      if (micro != NULL)
		{
		  MicroInstParser* micro_parser = GetMicroInstParser();
		  ok = micro_parser->Validate(micro, inst_type, num_labels, label_rec);
                  if (!ok) {
                     strcpy(microBuf, micro);
	          }
                  int instr = micro_parser->Instr();
                  if (instr == UTL_GENERIC_COND_JUMP) {
                     int phase = 0;
                     int loc = GetLabelLoc(label_rec->label, phase);
                     label_locations.push_back(loc);
                  }
                  if (instr == UTL_GENERIC_END_LOOP_CPU) {
                     label_locations.push_back(-1);  // placeholder label entry since no real label location
                  }

	       FreeRefTable(label_rec, num_labels);
	       }
	    }
        }
    }

  return ok;
}
#endif // !defined(STAND_ALONE)

// ---------------------------------------------------------------------------

EVf_FlexToc* PatternLV::
GetCacheWSToc(int data_ratio)
{
    EVf_FlexToc* cache_ws_toc = NULL;
    if (cache_ws_toc_array_ptr && (data_ratio >= 0) && (data_ratio < cache_ws_toc_array_ptr->size())) {
        cache_ws_toc = cache_ws_toc_array_ptr->at(data_ratio); // sbadalya 157754 05-20-2015
    }
    return (cache_ws_toc);
}

// ---------------------------------------------------------------------------

void PatternLV::
SetCacheWSToc(int data_ratio, EVf_FlexToc* dr_toc)
{
    // sbadalya 157754 05-20-2015
    if (cache_ws_toc_array_ptr == NULL)
    {
        cache_ws_toc_array_ptr = new std::vector<EVf_FlexToc*>;
    }

    if ((data_ratio >= 0) && (dr_toc != NULL)) {
        if (data_ratio >= cache_ws_toc_array_ptr->size()) {
            cache_ws_toc_array_ptr->resize(data_ratio + 1);
        }
        cache_ws_toc_array_ptr->at(data_ratio) = dr_toc;
    }
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

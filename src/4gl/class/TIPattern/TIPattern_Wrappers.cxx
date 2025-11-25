//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: TIPattern_Wrappers.cxx
// Created: Nov 04, 1996
// Description:
//


#include <TIPattern.hxx>



// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:


//=======================================================================================================
//=======================================================================================================
// The following methods are wrappers for the virtual functions of PWTBase. These wrappers will call
// the appropriate PatternLV object based on the current DataRatio
//=======================================================================================================
//=======================================================================================================


//-------------------------------------------------------------------------------------------------------
// indicates that this object can be cached or not
//-------------------------------------------------------------------------------------------------------
boolean EVO_TIPattern::
CacheableObject__vtl()

{
    return TRUE;
}


//-------------------------------------------------------------------------------------------------------
// Returns at pointer to the PatternLV object for this pattern based on the current execution mode.
// If not_found_normal is TRUE, and this pattern does not have a load variation for this execution mode, the pattern is returned
// for the normal execution mode, otherwise NULL will be returned if it is not found.
//-------------------------------------------------------------------------------------------------------
PatternLV* EVO_TIPattern::
GetPatternLV(int not_found_normal) const
{
  PatternLV* patlv = GetGenericPatternLVI(0);
  return patlv;
}



//-------------------------------------------------------------------------------------------------------
// Returns the EV_PatternType for the object for the current context.
//-------------------------------------------------------------------------------------------------------
EV_PatternType EVO_TIPattern::
GetPatternType__vtl () const

{
    PatternLV* patlv = GetPatternLV();
    if (patlv != NULL)
        return patlv->GetPatternType();
    else
        return EV_PatternType();
           
}


//-------------------------------------------------------------------------------------------------------
// Returns the Number of cycles (counts) for for the pattern object for the current context.
//-------------------------------------------------------------------------------------------------------
int EVO_TIPattern::
NumCycles__vtl () const

{
    PatternLV* patlv = GetPatternLV();
    if (patlv != NULL)
        return patlv->NumCycles();
    else
        return 0;
}

    
//-------------------------------------------------------------------------------------------------------
// Returns the Number of vectors (counts) for for the pattern object for the current context.
//-------------------------------------------------------------------------------------------------------
int EVO_TIPattern::
NumVectors__vtl () const

{
    PatternLV* patlv = GetPatternLV();
    if (patlv != NULL)
        return patlv->NumVectors();
    else
        return 0;
}

    
//-------------------------------------------------------------------------------------------------------
// Returns the Number of Pins for for the pattern object for the current context.
//-------------------------------------------------------------------------------------------------------
int EVO_TIPattern::
NumPins__vtl () const

{
    PatternLV* patlv = GetPatternLV();
    if (patlv != NULL)
        return patlv->NumPins();
    else
        return 0;
}

    
//-------------------------------------------------------------------------------------------------------
// Returns the GlobalID for the specified vector & pin of the pattern object in the current context.
//-------------------------------------------------------------------------------------------------------
EVP_GlobalID &EVO_TIPattern::
GetGlobalID__vtl (int loc, int pin) {

    PatternLV* patlv = GetPatternLV();
    EV_ASSERT1(patlv != NULL, "Cannot get global id, pattern lv does not exist for pattern %s", GetName());
    return patlv->GetGlobalID(loc, pin);
}

    
    
//-------------------------------------------------------------------------------------------------------
// Returns the GCell for the specified vector of the pattern object in the current context.
//-------------------------------------------------------------------------------------------------------
int EVO_TIPattern::
GetGCellID__vtl (EV_Pgid pin, int loc, int *scan_cell, int scan_element_num) const

{
    PatternLV* patlv = GetPatternLV();
    EV_ASSERT1(patlv != NULL, "Cannot get gcell, pattern lv does not exist for pattern %s", GetName());
    return patlv->GetGCellID(pin, loc, scan_cell, scan_element_num);
}
    
//-------------------------------------------------------------------------------------------------------
// Returns the WFTNameID for the specified vector of the pattern object in the current context.
//-------------------------------------------------------------------------------------------------------
EV_WFTNameId EVO_TIPattern::
GetWFTNameID__vtl (int loc) const

{
    PatternLV* patlv = GetPatternLV();
    EV_ASSERT1(patlv != NULL, "Cannot get WFTNameId, pattern lv does not exist for pattern %s", GetName());
    return patlv->GetWFTNameID(loc);
}
    
//-------------------------------------------------------------------------------------------------------
// Returns the 0/1 level data for the specified vector and pin, of the pattern object in the current context.
//-------------------------------------------------------------------------------------------------------
int EVO_TIPattern::
GetLevel__vtl (int loc, const EV_Pgid& pin) const

{
    PatternLV* patlv = GetPatternLV();
    return 0;
}


//-------------------------------------------------------------------------------------------------------
// Returns the Number of labels for the specified vector of the pattern object in the current context.
//-------------------------------------------------------------------------------------------------------
int EVO_TIPattern::
NumLabels__vtl(int loc)

{
    PatternLV* patlv = GetPatternLV();
    if (patlv != NULL)
        return patlv->NumLabels(loc);
    else
        return 0;
}


//-------------------------------------------------------------------------------------------------------
// Returns the label for the specified vector of the pattern object in the current context.
//-------------------------------------------------------------------------------------------------------
const char* EVO_TIPattern::
GetVectorLabel__vtl(int loc, int index)

{
    PatternLV* patlv = GetPatternLV();
    if (patlv != NULL)
        return patlv->GetVectorLabel(loc, index);
    else
        return NULL;
}

    //=======================================================================================================
    //=======================================================================================================
    // Initialization Methods
    //=======================================================================================================
    //=======================================================================================================

    
//-------------------------------------------------------------------------------------------------
// Initializes loader status TestProgram Cache
//-------------------------------------------------------------------------------------------------
void EVO_TIPattern::
InitTPCache__vtl(evc_prog_reset_t /*  mode   */)

{
     ev_VSegmentIterator iter (EV_CURTP->GetSegmentContext());
     int segmentid = iter.Start();
     int domain_index = GetSegmentIndex(segmentid);

     LVEntryRecArray* load_variation_array_ptr = load_variations[domain_index].dref();
     if (load_variation_array_ptr != NULL) {
	LVEntryRecArray& load_variation = *load_variation_array_ptr;
	int num_data_ratios = load_variation.LargestDefined() +1;
	for (int data_ratio =0; data_ratio < num_data_ratios; data_ratio++)	{
	    LVEntryRec* lvr = GetLVEntryRec(data_ratio, segmentid);
	    if (lvr != NULL) {
		PatternLV* patlv = lvr -> GetLVPtr ().dref ();
		if (patlv != NULL)
		    patlv -> InitTPCache ();
	    }
	}
    }
}

    
    //=======================================================================================================
    //=======================================================================================================
    // General Access Methods
    //=======================================================================================================
    //=======================================================================================================


    
//-------------------------------------------------------------------------------------------------------
// Returns a pointer to the PatternGroup object
//-------------------------------------------------------------------------------------------------------
EVP_PatternGroup* EVO_TIPattern::
GetPGPtr()

{
    PatternLV* patlv = NULL;
    if (Flags.p.ContainsGenericPat)
      patlv = GetGenericPatternLVI();
    else
      patlv = GetPatternLV();

    if (patlv != NULL)
        return patlv->GetPGPtr();
    else
        return NULL;
}

    



//-------------------------------------------------------------------------------------------------------
// Returns the CommonPatternGroupID for this load variation
//-------------------------------------------------------------------------------------------------------
EV_Cpgid EVO_TIPattern::
GetCpgid() const

{
    PatternLV* patlv = GetPatternLV();
    if (patlv != NULL)
        return patlv->GetCpgid();
    else
        return EV_Cpgid();
}




//-------------------------------------------------------------------------------------------------------
// Returns the number of vectors contained in this Load Variation
//-------------------------------------------------------------------------------------------------------
int EVO_TIPattern::
GetPatternSize()

{
    PatternLV* patlv = GetPatternLV();
    if (patlv != NULL)
        return patlv->GetPatternSize();
    else
        return 0;
}


    
    


//=======================================================================================================
//=======================================================================================================
// Flex file support methods
//=======================================================================================================
//=======================================================================================================


    
//-------------------------------------------------------------------------------------------------------
// Clears the Flex file dirty bits
//-------------------------------------------------------------------------------------------------------
void EVO_TIPattern::
ClearFileDirtyBits (int bits)

{
    PatternLV* patlv = GetPatternLV();
    if (patlv != NULL)
        ClearFileDirtyBits (bits);
}


//=======================================================================================================
//=======================================================================================================
// Vector Compilation  methods
//=======================================================================================================
//=======================================================================================================




    //=======================================================================================================
    //=======================================================================================================
    // Vector Access  methods
    //=======================================================================================================
    //=======================================================================================================


    
//-------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------
EV_HeaderId EVO_TIPattern::
GetHeaderId__vtl(int vector_offset)

{
    PatternLV* patlv = GetPatternLV();
    if (patlv != NULL)
        return patlv->GetHeaderId(vector_offset);
    return EV_HeaderId();
}


        
    //-------------------------------------------------------------------------------------------------------
    // returns the number of labels that are contained in the pattern.
    //-------------------------------------------------------------------------------------------------------
int EVO_TIPattern::
GetNumLabels () const

{
  PatternLV* patlv = ((EVO_TIPattern*)this)->GetGenericPatternLVI();
    if (patlv != NULL)
        return patlv->GetNumLabels ();
    else
        return 0;
}


//-------------------------------------------------------------------------------------------------------
// Returns the label string for the specified vector. The label_index parameter is used to 
// to specfy which label to return if the vector has more than one label on it.
// If this method is called on a vector that does not contain a label it will return NULL.
//-------------------------------------------------------------------------------------------------------
const char* EVO_TIPattern::
GetLabel (int vector_offset, int label_index)

{
    PatternLV* patlv = GetPatternLV();
    if (patlv != NULL)
        return patlv->GetLabel (vector_offset, label_index);
    else
        return NULL;
}


    //-------------------------------------------------------------------------------------------------------
    // returns the LabelID for th specified label.
    // This method will return -1 if the label name is not a valid label in this pattern.
    //-------------------------------------------------------------------------------------------------------
int EVO_TIPattern::
GetLabelId(const char* label_name)

{
    PatternLV* patlv = GetGenericPatternLVI();
    if (patlv != NULL)
        return patlv->GetLabelId(label_name);
    else
        return -1;
}


//-------------------------------------------------------------------------------------------------------
// Returns the information associated with the abel at the specified index (label table index)
// This method will return -1 if the label index is invalid.If tester_view is TRUE the counts
// and addresses will be returned in terms of the tester count and address. Normally this will
// be the same as the device, execept in the EFM patterns where the tester count/address is 1/2 the device.
// If get_validation_data is TRUE the start_addr and end_addr will contain a bit used to determine if
// the label is valid to be used as a start or stop label.
//-------------------------------------------------------------------------------------------------------
int EVO_TIPattern::
GetLabelInfo (int index,
              const char*& name,
              int& start_addr,
              int& start_count,
              int& end_addr,
              int& end_count,
              int& lstats)

{
    PatternLV* patlv = GetGenericPatternLVI();
    if (patlv != NULL)
        return patlv->GetLabelInfo (index, name, start_addr, start_count, end_addr, end_count,
                                    lstats);
    return -1;
}

    //=======================================================================================================
    //=======================================================================================================
    // Methods to modify the PatternLV_Label Table
    //=======================================================================================================
    //=======================================================================================================




//-------------------------------------------------------------------------------------------------------
// Returns the the label name of the label at the specified index in the label table.
//-------------------------------------------------------------------------------------------------------
const char* EVO_TIPattern::
GetLabelName(int index)

{
    PatternLV* patlv = GetGenericPatternLVI();
    if (patlv != NULL)
        return patlv->GetLabelName(index);
    else
        return NULL;
}

    
//=======================================================================================================
//=======================================================================================================
// PatternExec and PatternLoader Support methods
//=======================================================================================================
//=======================================================================================================

    


//-------------------------------------------------------------------------------------------------------
// Sets status bits (of type enum EVP_PatternLVStatus) for PatternLoading
//-------------------------------------------------------------------------------------------------------
void EVO_TIPattern::
SetLoaderStatus(int bits, int domain_index)
{
    int num_domains = GetNumDomains();
    for (int index = 0; index < num_domains; ++index) {
        if ((domain_index != -1) && (domain_index != index)) continue;
        PatternLV* patlv = GetGenericPatternLVI(index);
        if (patlv != NULL) {
            patlv->SetLoaderStatus(bits);
        }
    }
}

//-------------------------------------------------------------------------------------------------------
// Reset status bits (of type enum EVP_PatternLVStatus) for PatternLoading
//-------------------------------------------------------------------------------------------------------
void EVO_TIPattern::
ResetLoaderStatus(int bits, int domain_index)
{
    int num_domains = GetNumDomains();
    for (int index = 0; index < num_domains; ++index) {
        if ((domain_index != -1) && (domain_index != index)) continue;
        PatternLV* patlv = GetGenericPatternLVI(index);
        if (patlv != NULL) {
            patlv->ResetLoaderStatus(bits);
        }
    }
}

//-------------------------------------------------------------------------------------------------------
// Get the status bits (of type enum EVP_PatternLVStatus) for PatternLoading
//-------------------------------------------------------------------------------------------------------
EVP_PatternLVStatus EVO_TIPattern::
GetLoaderStatus(int domain_index) const
{
    // UDIG, WARNING: This logic needs correction to not simply bitwise-OR the status bits from different domains.
    //                Some flags should be treated as AND and only when all domains have that flag set, it should set it (e.g., EVP_PatternLoaded).
    //                Where as some flags could be safely ORed across all domains (e.g., EVP_StaleVectors).
    EVP_PatternLVStatus status = EVP_Synced;
    int num_domains = GetNumDomains();
    for (int index = 0; index < num_domains; ++index) {
        if ((domain_index != -1) && (domain_index != index)) continue;
        PatternLV* patlv = GetGenericPatternLVI(index);
        if (patlv != NULL) {
            status = (EVP_PatternLVStatus)(status | patlv->GetLoaderStatus());
        }
    }
    return (status);
}

    





    


//=======================================================================================================
//=======================================================================================================
// Misc. PatternLV methods
//=======================================================================================================
//=======================================================================================================



  //=======================================================================================================
  //=======================================================================================================
  // The following methods are used for loading/processing scan patterns.
  //=======================================================================================================
  //=======================================================================================================


//-------------------------------------------------------------------------------------------------------
// Returns TRUE if the pattern is a scan (DPM) pattern.
//-------------------------------------------------------------------------------------------------------
int EVO_TIPattern::
IsScanPattern() const
{
  PatternLV* patlv = GetGenericPatternLVI();
  if (patlv != NULL)
    return patlv->IsScanPattern();
  else
    return FALSE;
}

//##################################################################################################
// End of PatternLV wrapper Methods
//##################################################################################################

/***************************************************************************
   Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

   Module:
      PatternLV_MicroInstTable.cxx

   Created:
      8/5/93

   Purpose:
      Definition of the load variation micro instruction support objects . 

   History:
      8/5/93     GLT   Created

 ***************************************************************************/


#include <PatternLV.hxx>

#include <algorithm>


const int NUM_MICROINST_PARSE_STATES = 5;		// number of states to use in the label parser state machine


// ------------------------------------------- MicroInstRefTable class ---------------------------------------

 	/****************************************************************************/
	/*																			*/	
 	/****************************************************************************/
MicroInstRefTable::MicroInstRefTable()
  : BaseSharedObject(),
    RefNames(),
    SortArray(BASE_SHARED_SHMINFO, -1, 16, 0),
    Addrs(BASE_SHARED_SHMINFO, -1, 16, 0),

#if !defined(STAND_ALONE)
    InstrTypes(BASE_SHARED_SHMINFO, -1, 16, 0),
    RefLVs(BASE_SHARED_SHMINFO, 16, 0),
    ResolvedAddrs(BASE_SHARED_SHMINFO, -1, 16, 0),
    RefStatus(BASE_SHARED_SHMINFO, EVu_NotResolved, 16, 0)
#else
    InstrTypes(BASE_SHARED_SHMINFO, -1, 16, 0)
#endif // !defined(STAND_ALONE)
{
}


#if !defined(STAND_ALONE)


#endif // !defined(STAND_ALONE)

		
 	/****************************************************************************/
	/*																			*/	
 	/****************************************************************************/
MicroInstRefTable::
~MicroInstRefTable()

	{
	}
		
		
 	/****************************************************************************/
	/*																			*/	
 	/****************************************************************************/
void MicroInstRefTable::
DebugDump (FILE* file, int indent) const

	{
	int num_refs = SortArray.LargestDefined()+1;
	fprintf (file, "%sDebugDump of MicroInstRefTable\n", EV_NS(Indent(indent)));
	int* sort_array = SortArray.GetArray();
	int* addrs		= Addrs.GetArray();
	int* instr_type = InstrTypes.GetArray();

#if !defined(STAND_ALONE)
	int* resolved_addrs = ResolvedAddrs.GetArray();
	int* ref_status = RefStatus.GetArray();

#endif // !defined(STAND_ALONE)

	for (int count = 0; count < num_refs; count++)
		{
		int sort_index = sort_array[count];
		fprintf (file, "%sMicroInstRef[%d] = \n", EV_NS(Indent(indent)), count);
		fprintf (file, "%sName = '%s'\n", EV_NS(Indent(indent+1)), EV_NS(RefNames.GetName(sort_index)));
		fprintf (file, "%sAddress = '%d'\n", EV_NS(Indent(indent+1)), addrs[sort_index]);
		fprintf (file, "%sDataType = '%d'\n", EV_NS(Indent(indent+1)), instr_type[sort_index]);
#if !defined(STAND_ALONE)
		PatternLV* lv_ref = /*(PatternLV*)*/ RefLVs[sort_index].dref();
		if (lv_ref != NULL)
			fprintf (file, "%sLV Name = '%s'\n", EV_NS(Indent(indent+1)), EV_NS(lv_ref->GetName()));
		else
			fprintf (file, "%sLV Name = 'NULL'\n", EV_NS(Indent(indent+1)));
		fprintf (file, "%sResolvedAddress = '%d'\n", EV_NS(Indent(indent+1)), resolved_addrs[sort_index]);
		fprintf (file, "%sStatus = '%d'\n", EV_NS(Indent(indent+1)), ref_status[sort_index]);
#endif // !defined(STAND_ALONE)

		}
	}
								
		
 	/****************************************************************************/
	/*																			*/	
 	/****************************************************************************/
int MicroInstRefTable::
GetRefIndex(int ref_addr) const

	{
	int num_refs = SortArray.LargestDefined()+1;
	int top = 0;
	int bt = num_refs;
	int index = 0;
	int offset = (bt - top)/2;
	int found = FALSE;
	int search_done = FALSE;

    int* addrs = Addrs.GetArray();
	int* sort_array = SortArray.GetArray();

	while (!found && !search_done) 
		{
		index = index + offset;
		int address = addrs[sort_array[index]];
		if (address == ref_addr)
			found = TRUE;
		else
			if (address > ref_addr)
				{
				if (bt == index)
					search_done = TRUE; 	// already at the bottom
				else
					{
					bt = index;
					offset = (top -bt -1)/2; 
					}
				}
			else
				{
				if (top == index)
					search_done = TRUE;
				else
					{
					top = index;
					offset = (bt - top +1)/2;
					}
				}
		}

	if (!found)
		return -1;


	while (index >= 0 && addrs[sort_array[index]] == ref_addr)
		index--;
	return index+1;
	}

		
 	/****************************************************************************/
	/*																			*/	
 	/****************************************************************************/
int MicroInstRefTable::
AddRef  (const char* label_name, int addr, int data_type)

	{
	int ref_index = SortArray.LargestDefined() +1;
	SortArray[ref_index] = ref_index;
	if (label_name != NULL)
		RefNames.Rename(ref_index, label_name, BASE_SHARED_SHMINFO);
	else
		RefNames.Rename(ref_index, "", BASE_SHARED_SHMINFO);

	Addrs[ref_index] = addr;
	InstrTypes[ref_index] = data_type;

#if !defined(STAND_ALONE)
	RefLVs.Zap(ref_index);
	ResolvedAddrs[ref_index] = -1;
	RefStatus[ref_index] = EVu_NotResolved;
#endif // !defined(STAND_ALONE)
	return 0;
	}


#if !defined(STAND_ALONE)
		
 	/****************************************************************************/
	/*																			*/	
 	/****************************************************************************/
int MicroInstRefTable::
ChangeRef  (int index, const char* label_name, int data_type)

	{
	int ref_index = SortArray[index];
	if (label_name != NULL)
		RefNames.Rename(ref_index, label_name, BASE_SHARED_SHMINFO);
	else
		RefNames.Rename(ref_index, "", BASE_SHARED_SHMINFO);

	InstrTypes[ref_index] = data_type;
	RefLVs.Zap(ref_index);
	ResolvedAddrs[ref_index] = -1;
	RefStatus[ref_index] = EVu_NotResolved;
	return 0;
	}

 	/****************************************************************************/
	/*																			*/	
 	/****************************************************************************/
int MicroInstRefTable::
GetNumAddrRefs (int index)

	{
	int num_refs = 0;
	int addr_same = TRUE;
	int* addrs = Addrs.GetArray();
	int* sort_array = SortArray.GetArray();

	int addr = addrs[sort_array[index]];
	while (addr_same && index < SortArray.GetSize())
		{
		if (addrs[sort_array[index]] == addr)
			num_refs++;
		else
			addr_same = FALSE;
		index++;
		}
	return num_refs;
	}
		
 	/****************************************************************************/
	/*																			*/	
 	/****************************************************************************/
int MicroInstRefTable::
RemoveRef(int addr)

	{
	int index = GetRefIndex(addr);
	int* addrs = Addrs.GetArray();
	int* sort_array = SortArray.GetArray();

	if (index == -1)
		return -1;
	else
		{						// remove all reference data from the table, for the specified vector
		int addr_same = TRUE;
		while (addr_same && index < SortArray.GetSize())
			{
			int sort_index = sort_array[index];
			if (addrs[sort_index] == addr)
					{
					addr_same = TRUE;
					RemoveRefI(index);
					}
				else
					addr_same = FALSE;
			}
		}
		return 0;
	}

		
 	/****************************************************************************/
	/*																			*/	
 	/****************************************************************************/
int MicroInstRefTable::
RemoveRefI (int index)

	{
	int* sort_array = SortArray.GetArray();
	int num_refs = SortArray.LargestDefined();

	if (index < 0 || index > num_refs)
		return -1;

	int sort_index = sort_array[index];
	RefNames.SqueezeName(sort_index);
	Addrs.Squeeze(sort_index);
	InstrTypes.Squeeze(sort_index);
	ResolvedAddrs.Squeeze(sort_index);
	RefStatus.Squeeze(sort_index);
	RefLVs.Zap(sort_index);
	RefLVs.Squeeze(sort_index);
	SortArray.Squeeze(index);

	for (int sindex = 0; sindex < num_refs; sindex++)
		{
		if (sort_array[sindex] > sort_index)
			sort_array[sindex]--;
		}

	return 0;
	}

		


#endif // !defined(STAND_ALONE)

//-------------------------------------------------------------------------------------------------------
// Returns the pattern offset of the loop start  that corresponds to the refrence at the specified
// index. If the reference type at the index is not the specified type, or there is no corresponding
// startloop reference, -1 will be returned. 
//-------------------------------------------------------------------------------------------------------
int MicroInstRefTable::
GetLoopStartLocation(int index, EVi_RefType reftype)
{
    if (! (reftype == EVi_RefEndLoopA || reftype == EVi_RefEndLoopB || reftype == EVi_RefEndLoopC || 
           reftype == EVi_RefEndLoopD || reftype == EVi_RefEndLoopE || reftype == EVi_RefEndLoopF ||
           reftype == EVi_RefEndLoopG || reftype == EVi_RefEndLoopH || reftype == EVi_RefEndLoopCPU || 
           reftype == EVi_RefCEndLoopA || reftype == EVi_RefCEndLoopB || reftype == EVi_RefCEndLoopC || 
           reftype == EVi_RefCEndLoopD || reftype == EVi_RefCEndLoopE || reftype == EVi_RefCEndLoopF ||
           reftype == EVi_RefCEndLoopG || reftype == EVi_RefCEndLoopH)) {
        return -1;
    }
    int offset = -1;
    int ref_index = SortArray[index];
    if (InstrTypes[ref_index] == reftype) {
      // search for the matching begin loop reference
      
        int* instr_types = InstrTypes.GetArray();
	int* sort_array = SortArray.GetArray();
	int* addrs = Addrs.GetArray();
	
	boolean found = FALSE;
	for (int sindex = index-1;  found == FALSE && sindex >= 0; sindex--) {
	    ref_index = sort_array[sindex];
	    if ((reftype == EVi_RefEndLoopA && instr_types[ref_index] == EVi_RefLoopA) ||
	        (reftype == EVi_RefEndLoopB && instr_types[ref_index] == EVi_RefLoopB) ||
		(reftype == EVi_RefEndLoopC && instr_types[ref_index] == EVi_RefLoopC) ||
		(reftype == EVi_RefEndLoopD && instr_types[ref_index] == EVi_RefLoopD) ||
                (reftype == EVi_RefEndLoopE && instr_types[ref_index] == EVi_RefLoopE) ||
                (reftype == EVi_RefEndLoopF && instr_types[ref_index] == EVi_RefLoopF) ||
                (reftype == EVi_RefEndLoopG && instr_types[ref_index] == EVi_RefLoopG) ||
                (reftype == EVi_RefEndLoopH && instr_types[ref_index] == EVi_RefLoopH) ||
		(reftype == EVi_RefEndLoopCPU && instr_types[ref_index] == EVi_RefLoopCPU)  ||
	        (reftype == EVi_RefCEndLoopA && instr_types[ref_index] == EVi_RefCLoopA) ||
		(reftype == EVi_RefCEndLoopB && instr_types[ref_index] == EVi_RefCLoopB) ||
		(reftype == EVi_RefCEndLoopC && instr_types[ref_index] == EVi_RefCLoopC) ||
		(reftype == EVi_RefCEndLoopD && instr_types[ref_index] == EVi_RefCLoopD) ||
                (reftype == EVi_RefCEndLoopE && instr_types[ref_index] == EVi_RefCLoopE) ||
                (reftype == EVi_RefCEndLoopF && instr_types[ref_index] == EVi_RefCLoopF) ||
                (reftype == EVi_RefCEndLoopG && instr_types[ref_index] == EVi_RefCLoopG) ||
                (reftype == EVi_RefCEndLoopH && instr_types[ref_index] == EVi_RefCLoopH))  {
	        found = TRUE;
		offset = addrs[ref_index];
	    }
	}
    }

  return offset;
}


		
 	/****************************************************************************/
	/*																			*/	
 	/****************************************************************************/
int MicroInstRefTable::
GetReferenceData (int index, 
		  const char*& name, 
		  int& addr, 
		  int& ref_type, 
		  PatternLV*& ref_lv,
		  int& resolved_addr, 
		  int& ref_status) const


	{
	if (index < 0 || index > SortArray.LargestDefined())
		return -1;

	int sort_index = SortArray[index];
	name = RefNames.GetName(sort_index);
	addr = Addrs[sort_index];
	ref_type = InstrTypes[sort_index];

#if !defined(STAND_ALONE)
	ref_lv = /*(PatternLV*)*/ RefLVs[sort_index].dref();
	resolved_addr = ResolvedAddrs[sort_index];
	ref_status = RefStatus[sort_index];
#endif // !defined(STAND_ALONE)
	return 0;
	}





 	/****************************************************************************/
	/*																			*/	
 	/****************************************************************************/
int MicroInstRefTable::
NumReferences () const
{
    int num_refs = RefNames.NumNames ();
    return num_refs;
}
		

 	/*##########################################################################*/
	/*																			*/	
 	/*##########################################################################*/
extern "C"
{
int CompareRefLoc(const void *i1, const void* i2, void* ptr)

	{
	MicroInstRefTable* microRefClassPtr = (MicroInstRefTable*)ptr;
	int* sort_array = microRefClassPtr->GetSortArray();
	int* addrs = microRefClassPtr->GetAddrs();
	return (addrs[sort_array[*(int*)i1]] - addrs[sort_array[*(int*)i2]]);
	}
}

 	/****************************************************************************/
	/*																			*/	
 	/****************************************************************************/
void MicroInstRefTable::
SortRefTable()

	{
	int num_refs = SortArray.LargestDefined() +1;
	if (num_refs <= 1) return;

	int* sort_array = SortArray.GetArray();
	int* sorted_indexes = new int[num_refs];
	for (int sort_index = 0; sort_index < num_refs; sort_index++) sorted_indexes[sort_index] = sort_index;

    // after the sort, the index into the sort array is the new position of the reference in the ref table,
    // after the sort, the index into the sort array is the new position of the reference in the ref table,
    // after the sort, the index into the sort array is the new position of the reference in the ref table,
    // the contents of the sort array is the old index in the ref table that contained the reference

	qsort_r(sorted_indexes, num_refs, sizeof(int), CompareRefLoc, this); 	// sort the according to address

	int* temp = new int[num_refs];									// create temp copy of the sort array
	int index = 0;
	for (index = 0; index < num_refs; index++) temp[index] = sort_array[index];

    // now sort the SortArray according to the sorted_indexes

	for (index = 0; index < num_refs; index++)
		sort_array[index] = temp[sorted_indexes[index]];            // modify the sort_array according to the new sort

	delete[] sorted_indexes;
	delete[] temp;
	}


#if !defined(STAND_ALONE)

 	/****************************************************************************/
	/*																			*/	
 	/****************************************************************************/
void MicroInstRefTable::
UpdateRefAddrs(int target_address, int offset)

	{
	int num_refs = SortArray.LargestDefined()+1;
	int* addrs = Addrs.GetArray();

	for (int count = 0; count < num_refs; count++)
		{
		if (addrs[count] >= target_address)
			addrs[count] += offset;

		}
	}


/* ***************************************************************************** */

boolean MicroInstRefTable::
ResolveRefs (std::vector<PatternLV*>& PatSet, PatternLV *Parent, const char* ThreadName, bool displayErrors)


{
    tr_assert (Parent != NULL);
    boolean status = TRUE;

    int NumRefs = RefNames.NumNames ();
    if (NumRefs < 1)
	return TRUE;

    int NumPatSet = PatSet.size();

    int* stats = RefStatus.GetArray ();

    // need to do/check the pattern label resolve each time this method is called.
    // The label could be resolved by one thread, but not resolved in another thread.
    // need to catch this error.  Reseting the ResolvedComplete flag will make the 
    // resolve check to see if the label is resolved to the same pattern.
    int refs_resolved = 0;
    boolean all_resolved = FALSE;
    for (int ref_num = 0; ref_num < NumRefs; ref_num++) 
      {
	  stats[ref_num] = stats[ref_num] &  ( EVu_Resolved | EVu_MultiResolved) ;
      }

    RefNames.EnableCache(); // enable cache to speedup GetName().
    int* addrs = Addrs.GetArray ();
    int* res_addrs = ResolvedAddrs.GetArray ();
    int* ref_types = GetInsTypes ();

    if (displayErrors == true)
	// we are resolving labels for a burst, clear the status ExtRef it will be
	// set if the a label resolves to the External pattern. This is for incremental
	// updates
	Parent->ResetLoaderStatus(EVP_ContainsExtRefs);
    


    // there are labels that need to be resolved
    if (all_resolved == FALSE)
      {


	// if the pattern is a generic digital pattern we will first resolve all jsr/cjsr reference with the
	// locations in the Defined Subroutine table if there are any generic subroutines used in the program.
	if (Parent->GetGenericPatternFlag()) {
	  
	  // get the number of locally defined subrs plus the number of globally defined subrs.
	  int num_defined_subrs = 0;


          // Resolve any LoopCPU micro instructions so that we know where to loop back to.
          for (int index = 0; index < NumRefs; index++)  {
             int ref_index = SortArray[index];
             int ref_type = ref_types[ref_index];
             if (ref_type == EVi_RefLoopCPU) {  
                stats[ref_index] = EVu_Resolved;
                RefLVs[ref_index] = NULL;
                res_addrs[ref_index] = -2;  // give it a magic number setting so we can tell it apart.
                refs_resolved++;
             }
             if (ref_type == EVi_RefEndLoopCPU) {
                int resolved_addr = GetLoopStartLocation(index, (EVi_RefType)ref_type);
                stats[ref_index] = EVu_Resolved;
                RefLVs[ref_index] = *Parent;
                res_addrs[ref_index] = resolved_addr;
                refs_resolved++;
             }
          }
	}
		    
		    
	// take two passes to attempt to resolve all the references. The first
	// pass will resolve the labels using the parent patternlv, the second
	// pass will find the label in the list of patternlvs.
	
	for (int pass = 0; pass < 2; pass++)
	  {
	    PatternLV* pat = NULL;
	    int num_pats = 0;
	    if (pass == 0)
	      num_pats = 1;
	    else
		num_pats = PatSet.size();
	    
	    std::vector<PatternLV*>::iterator patit;
	    int pat_index = 0;
	    for (patit = PatSet.begin(); patit != PatSet.end() && pat_index < num_pats && refs_resolved < NumRefs; patit++) 
	      {
		if (pass == 0)
		  pat = Parent;
		else
		  pat  = *patit;	/* get one pattern  */
		if (pat != NULL) 
		  {
		    int n_labels = pat -> GetNumLabels ();			/* get the number of labels in it  */
		    if (n_labels < 1)
		      continue;		       /* if there are labels in this pattern then check them.  */
		    
		    // Enable Cache for PatLabelVariationTable and StringLookupTable.
		    // This should speedup resolving references.
		    TSLabelData &pat_var_table = pat->GetLabelTable();
		    pat_var_table.EnableCache();
		    GenericLabelData* pat_label_table = pat_var_table.GetGenericLabelData();
		    if(pat_label_table != NULL) 
		      pat_label_table->EnableResolveRefsCache();
		    
		    
		    for (int label_num = 0; label_num < NumRefs; label_num++) 
		      {
			if ((stats[label_num] & EVu_ResolveComplete) == 0) 
			  { 
			    // the label resolve is not complete  either not been resolved or it has been resolved but not locally.
			    // If the label has not been resolved you we will attempt to resolve it with the 
			    // current patternlv. If the label has been resolve (but not locally), and the label
			    // exists in different pattern than it was resolved in, this is an error.
			    const char *RefLabel = RefNames.GetName (label_num);
			    if (RefLabel != NULL && RefLabel[0] != '\0') 
			      {
				TR_DEBUG2 (PATTERN_LV, BIT_25, FALSE, "    In  MicroInstRefTable::ResolveRefs() Label[%d] = %s", label_num, RefLabel);
				int phase = 0;
				int tester_view = FALSE;
				if (pat->IsScanPattern()) tester_view = TRUE;
				
				// check to see if the label is in the current patternlv
				int LabelLoc = pat -> GetLabelLoc (RefLabel, phase, tester_view);
				if (LabelLoc >= 0) 
				  {
				      switch ((stats[label_num] & 0x7)) {
				    case EVu_Resolved: 
				      {
					PatternLV *PrevPat =  (PatternLV *)RefLVs[label_num].dref ();
					if (PrevPat != pat) 
					  {	/* multiple definitions */
					    RefNames.DisableCache(); // discache in case ABORT is pressed to stop Ev_exec.
					    
					    tr_error_handler (ERR_EVERROR, PATTERN_LV, ERR_TR, "PAT_DUP_LABEL_PATSETUP", 0,
							      __FILE__, __LINE__, EV_NS(ThreadName), EV_NS(Parent -> GetName ()), addrs[label_num],
							      RefLabel, EV_NS(PrevPat -> GetName ()), EV_NS(pat -> GetName ()));
						  
					    
					    RefNames.EnableCache(); // reenable cache to speedup GetName().
					    stats[label_num] = EVu_MultiResolved | EVu_ResolveComplete;
					    res_addrs[label_num] = 0;
					    status = FALSE;
					  }
				      }
				      break;
				    case EVu_NotResolved:
				      RefLVs[label_num] = *pat;
				      if (pat != Parent) {
					  
					  // Add calling pattern to ancestor list of pattern which contains the label so label pattern can notify 
					  // the calling pat on change of label locatoin 
					  pat -> AddAncestor (Parent);			
					  pat->SetExternalLabelFlag(TRUE);

					  // Add pattern which has label to ancestor list of calling pattern. 
					  // if calling pattern is deleted it will notify the pattern with the 
					  // label to remove calling pattern its ancestor list so it can be destructed later.
					  Parent->AddAncestor(pat);

					Parent->SetLoaderStatus(EVP_ContainsExtRefs);
				      }
				      res_addrs[label_num] = LabelLoc;
				      stats[label_num] |= EVu_Resolved;			/* mark as resolved */
				      if (pass == 0)
					{
					  // resolved in the Parent patternlv
					  stats[label_num] |= EVu_ResolveComplete;
					  refs_resolved++;
					}
				      
				      break;
				    case EVu_MultiResolved:				/* don't process error again */
				    default:
				      break;
				    }
				  }
			      }
			  }
		      }
		    
		    
		    // Disable Cache for PatLabelVariationTable and StringLookupTable.
		    // This was turned on above for speedup.
		    pat_var_table.DisableCache();
		    if(pat_label_table != NULL) 
		      pat_label_table->DisableResolveRefsCache();
		    
		  }
		pat_index++;
	      }
	    
	  }
      }
    
    // Test for complete resolve of the array passed in.  This checks to see if all labels have been 
    // resolved and that they are resolved by the patterns contained in the PatternList passed. in.

    for (int label_num = 0; label_num < NumRefs; label_num++) 
      {

	int reftype = ref_types[label_num];
	const char *RefedName = RefNames.GetName (label_num);
	boolean loop_ref = (reftype == EVi_RefLoopA || reftype == EVi_RefLoopB 
                    || reftype == EVi_RefLoopC || reftype == EVi_RefLoopD 
                    || reftype == EVi_RefLoopE || reftype == EVi_RefLoopF 
                    || reftype == EVi_RefLoopG || reftype == EVi_RefLoopH ||  reftype == EVi_RefLoopCPU 
                    || reftype == EVi_RefCLoopA ||  reftype == EVi_RefCLoopB
                    || reftype == EVi_RefCLoopC ||  reftype == EVi_RefCLoopD
                    || reftype == EVi_RefCLoopE ||  reftype == EVi_RefCLoopF
                    || reftype == EVi_RefCLoopG ||  reftype == EVi_RefCLoopH
                    || reftype == EVi_RefEndLoopA || reftype == EVi_RefEndLoopB 
                    || reftype == EVi_RefEndLoopC  || reftype == EVi_RefEndLoopD 
                    || reftype == EVi_RefEndLoopE || reftype == EVi_RefEndLoopF
                    || reftype == EVi_RefEndLoopG  || reftype == EVi_RefEndLoopH || reftype == EVi_RefEndLoopCPU
                    || reftype == EVi_RefCEndLoopA || reftype == EVi_RefCEndLoopB
                    || reftype == EVi_RefCEndLoopC || reftype == EVi_RefCEndLoopD
                    || reftype == EVi_RefCEndLoopE|| reftype == EVi_RefCEndLoopF
                    || reftype == EVi_RefCEndLoopG || reftype == EVi_RefCEndLoopH );
	
	if (loop_ref) continue;
	
	if (stats[label_num] == EVu_NotResolved) 
	  {
	    if (RefedName[0] == '\0') 
	      { //jump to .  
		RefLVs[label_num] = *Parent;
		Parent -> AddAncestor (Parent);
		res_addrs[label_num] = addrs[label_num]; // LTXun23694
		stats[label_num] = EVu_Resolved | EVu_ResolveComplete;
	      } 
	    else {
		if (displayErrors == true )  {  
		    // The label was not resolved, display and error message
		    RefNames.DisableCache(); // discache in case ABORT is pressed to stop Ev_exec.
		    // pattern is a mixed signal pattern create an error message for
		    // this mixed signal pattern.
		    const char* patsetup_name = ThreadName;
		    tr_error_handler (ERR_EVERROR, PATTERN_LV, ERR_TR, "PAT_REF_UNRES_PATSETUP", 0, __FILE__, __LINE__,
				      EV_NS(patsetup_name), EV_NS(Parent -> GetName ()), EV_NS(RefedName), addrs [label_num]);
		    
		}
		else {
		    // This is a signle pattern execution which has unresolved labels.
		    stats[label_num] |= EVu_SinglePat;
		}
		
		status = FALSE;
		RefNames.EnableCache(); // reenable cache to speedup GetName().
	    }
	  }
	else {
	    // The label was resolved by some pattern, verify that it was resolved by a pattern in the 
	    // current list. It could have been previously resolved by another burst.

	    if (displayErrors) {
		// verify resolved label is resolved by a pattern in the  PatternList passed in.
		PatternLV* ref_lv = /*(PatternLV*)*/ RefLVs[label_num].dref();
		std::vector<PatternLV*>::iterator patit;
		patit = std::find(PatSet.begin(), PatSet.end(), ref_lv);
		if (patit == PatSet.end()) {
		    // Label is resolved by a pattern not in the current pattern burst.
		    
		    RefNames.DisableCache(); // discache in case ABORT is pressed to stop Ev_exec.
		    // pattern is a mixed signal pattern create an error message for
		    // this mixed signal pattern.
		    const char* patsetup_name = ThreadName;
		    tr_error_handler (ERR_EVERROR, PATTERN_LV, ERR_TR, "PAT_REF_UNRES_PAT_BURST", 0, __FILE__, __LINE__,
				      EV_NS(patsetup_name), EV_NS(Parent -> GetName ()), EV_NS(RefedName), addrs [label_num]);
		    
		    status = FALSE;
		    RefNames.EnableCache(); // reenable cache to speedup GetName().
		}
	    }
	    else {
		// This is a Single pattern execution that has a label resolved already. Check to
		// see if the label was resolved in an external pattern which is an error.
		// The error will be displayed upon load. Mark the label unresolved
		// and set the SinglePat flag so the error can be displayed during load.
		EVP_PatternLVStatus lstatus = Parent->GetLoaderStatus();
		if ((lstatus & EVP_ContainsExtRefs) == EVP_ContainsExtRefs)
		    stats[label_num] = EVu_NotResolved | EVu_SinglePat;
	    }
	}
      }
 

    RefNames.DisableCache(); // turn off caching.
    return status;
}






/* ***************************************************************************** */

boolean MicroInstRefTable::
UnresolveRefs (PatternLV *Parent, PatternLV * Pat)
{
    boolean PatFound = FALSE;
    TR_DEBUG2 (PATTERN, BIT_24, FALSE, "Enter MicroInstRefTable::Unresolve(%s, %s)", Parent -> GetName (), Pat -> GetName ());

    int NumRefs = RefNames.NumNames ();
    EVu_ResolveStatus *stats = (EVu_ResolveStatus *) RefStatus.GetArray ();
    int *res_addrs = ResolvedAddrs.GetArray ();

    for (int ref_num = 0; ref_num < NumRefs; ref_num++) {
	PatternLV *RefPat = (PatternLV *) RefLVs[ref_num].dref ();
	if (RefPat == Pat) {
	    PatFound = TRUE;
	    RefLVs[ref_num].SetNull();
	    res_addrs[ref_num] = 0;
	    stats[ref_num] = EVu_NotResolved;
	    Pat -> DelAncestor (Parent);
	}
    }
    TR_DEBUG3 (PATTERN_LV, BIT_24, FALSE, "Exit  MicroInstRefTable::Unresolve(%s, %s) = %s", 
		Parent -> GetName (), Pat -> GetName (), BooleanName (PatFound));
    return PatFound;
}

#endif // !defined(STAND_ALONE)


// ------------------------------------------- MicroInstTable class ---------------------------------------

MicroInstTable::
MicroInstTable(): BaseSharedObject(),  LookupTable(NUM_MICROINST_PARSE_STATES)

	{
	}

 	/****************************************************************************/
	/*																			*/	
 	/****************************************************************************/
MicroInstTable::
~MicroInstTable()					// destructor for the pattern object	

	{
	}
								
 	/****************************************************************************/
	/*																			*/	
 	/****************************************************************************/
EVD_StateDataId MicroInstTable::
AddMicroInst (const char* inst) 

	{
	EVD_StateDataId inst_id;
	inst_id = LookupTable.Insert(inst);			// submit micro instruction to parse table
	if (!inst_id.Valid())
		{
		printf ("ERROR, unable to add the micro instruction, error in insert\n");
		return -1;
		}
	return inst_id;
	}


 	/****************************************************************************/
	/* Returns true if the instruction was removed from the table (usage == 0)																			*/	
 	/****************************************************************************/
bool MicroInstTable::
RemoveMicroInst (const char* micro_inst)

	{
	return LookupTable.Delete(micro_inst);
	}



 	/****************************************************************************/
	/* Returns true if the instruction was removed from the table (usage == 0)																			*/	
 	/****************************************************************************/
bool MicroInstTable::
RemoveMicroInst (const EVD_StateDataId& micro_inst_id)

	{
        bool inst_removed = false;
	if (micro_inst_id.Valid())
		{
		const char* name = LookupTable.GetName(micro_inst_id);
		inst_removed = LookupTable.Delete(name);
		}

	return inst_removed;
	}


 	/****************************************************************************/
	/*																			*/	
 	/****************************************************************************/
int MicroInstTable::
GetMicroInstRecIndex(const EVD_StateDataId& inst_id) const

	{
    if (!inst_id.Valid())
        {
//         printf ("ERROR, unable to get the index of the micro instruction %d\n",(int)inst_id);
        return -1;
        }
	const int* id_array = LookupTable.GetIdxArray();
	int num_unused_ids = 0;
	for (int count = 0; count < inst_id; count++)
		if (id_array[count] == -1) num_unused_ids++;
	return inst_id - num_unused_ids;
	}



 	/****************************************************************************/
	/*																			*/	
 	/****************************************************************************/
const char* MicroInstTable::
GetMicroInstData (const EVD_StateDataId& inst_id) const

	{
	if (inst_id.Valid())
		return LookupTable.GetName(inst_id);
	else
		return NULL;
	}
		
 	/****************************************************************************/
	/*																			*/	
 	/****************************************************************************/
void MicroInstTable::
DebugDump (FILE *file, int indent) const
	{
	fprintf (file, "%sDebugDump of MicroInstructionTable \n", EV_NS(Indent(indent)));
	for (int count = 0; count < LookupTable.IndexAllocated(); count++)
		fprintf (file, "%sInstr[%d] = %s\n", EV_NS(Indent(indent)), count, EV_NS(LookupTable.GetName(count)));
	fprintf (file, "\n");
        }
 	/****************************************************************************/
	/* returns the largest index of the array.				    */	
 	/****************************************************************************/
const int MicroInstTable::
GetNumMicroInst () const
	{
	int num =  LookupTable.IndexAllocated();
        int count = 0;
        for (int ii = 0; ii < num; ii++)
		{
		const char *name = LookupTable.GetName(ii);
		if ((name != NULL) && (strlen(name) > 0))
			count++;
		}
	return count;
	}

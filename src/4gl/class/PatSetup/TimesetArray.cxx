/* *************************************************************************
          Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

          Module: WFCompiler.cxx

          Created: Scott Slocum - Apr 15, 1993

          Purpose: 

          Bugs:

          Limitations & Side effects:

          Coding and Maintenance Information:

          History:
    08-20-99  RST  change exec_fp[xx] to get_execfp( xx ) because of possible
                   NULL pointer.

   ************************************************************************** */

#include "PatternLV.hxx"
#include "TimesetArray.hxx"

/* ***************************************************************************** */

struct EVw_TVPatUsage {
    unsigned int Spare1		: 7;
    unsigned int TransDone	: 1;
    unsigned int Usage		: 24;
};

EVw_TVPatTrans::
EVw_TVPatTrans () : Arr (BASE_SHMINFO,-1), Usage (BASE_SHMINFO,0)
{
}

EVw_TVPatTrans::
EVw_TVPatTrans (const EVw_TVPatTrans &other) : Arr (other.Arr), Usage (other.Usage)
{
}

EVw_TVPatTrans::
~EVw_TVPatTrans ()
{
}

EVw_TVPatTrans &EVw_TVPatTrans::
operator = (const EVw_TVPatTrans &other)
{
    Arr = other.Arr;
    Usage = other.Usage;
    return *this;
}

void EVw_TVPatTrans::
PreSize (int npins)
{
    if (npins >= 0)
    	(void) Arr[npins];
}

int EVw_TVPatTrans::
GetNumTransitions (int pin) const
{
    if ((pin >= 0) && (pin < Usage.GetSize ())) {
	return (Arr[pin].LargestDefined () + 1) >> 1;
    }
    return 0;
}

void EVw_TVPatTrans::
InitPinTransition (int pin, int num_trans)
{
    if (pin >= 0) {
	Arr[pin].PreSize ((num_trans << 1) - 1);
	Usage[pin] = 0;
    }
}

void EVw_TVPatTrans::
AddTransition (int pin, int from_id, int to_id)
{
    if ((pin >= 0) && (pin < Arr.GetSize ())) {
	EVw_TVPatUsage &usage = *((EVw_TVPatUsage *)&Usage[pin]);
	int offset = usage.Usage << 1;
	Arr[pin][offset + 1] = to_id;
	Arr[pin][offset] = from_id;
	usage.Usage++;
    }
}

boolean EVw_TVPatTrans::
GetTransition (int pin, int num, int &from_id, int &to_id) const
{
    if ((pin >= 0) && (pin < Usage.GetSize ())) {
	EVw_TVPatUsage &usage = *((EVw_TVPatUsage *)&Usage[pin]);
	if ((num >= 0) && (num < usage.Usage)) {
	    int offset = num << 1;
	    from_id = Arr[pin][offset];
	    to_id = Arr[pin][offset+1];
	    return TRUE;
	}
    }
    from_id = to_id = -1;
    return FALSE;
}

void EVw_TVPatTrans::
DoTranslation (int pin, PatternLV *pat)
{
    if ((pin >= 0) && (pin < Usage.GetSize ()) && (pat != NULL)) {
	EVw_TVPatUsage &usage = *((EVw_TVPatUsage *)&Usage[pin]);
	if (usage.TransDone == FALSE) {
	    int cpgid = int (pat -> GetCpgid ());
	    int *arr = Arr[pin].GetArray ();
	    if (pat->GetPatternType().GetPatternContent() ==  UTL_KAP_PAT) {
		EVP_GCellType gcell_type(EVP_NormalId, TRUE, FALSE);
		for (int ii = 0; ii < usage.Usage << 1; ii++) {
		    if (arr[ii] >= 0)
			arr[ii] = EVP_GCellID (arr[ii], cpgid, gcell_type).GetIdIndex ();
		}
	    }
	    else {
		for (int ii = 0; ii < usage.Usage << 1; ii++) {
		    if (arr[ii] >= 0)
			arr[ii] = EVP_GCellID (arr[ii], cpgid).GetIdIndex ();
		}
	    }
	    usage.TransDone = TRUE;
	}
    }
}

boolean EVw_TVPatTrans::
TranslationDone (int pin) const
{
    if ((pin >= 0) && (pin < Usage.GetSize ())) {
	EVw_TVPatUsage &usage = *((EVw_TVPatUsage *)&Usage[pin]);
	return usage.TransDone;
    }
    return TRUE;
}

/* ***************************************************************************** */

EVw_TVPatTransArray::
EVw_TVPatTransArray () : Trans (BASE_SHMINFO,0, -12), PatLVs (BASE_SHMINFO,0, -12)
{
}

EVw_TVPatTransArray::
EVw_TVPatTransArray (const EVw_TVPatTransArray &other) : Trans (BASE_SHMINFO,0, -12), PatLVs (other.PatLVs)
{
    int npats = other.PatLVs.LargestDefined () + 1;
    Trans.PreSize (npats);
    EVw_TVPatTrans **trans = (EVw_TVPatTrans **) Trans.GetArray ();
    EVw_TVPatTrans **otrans = (EVw_TVPatTrans **) other.Trans.GetArray ();
    for (int ii = 0; ii < npats; ii++) {
	if (otrans[ii] != NULL)
	    trans[ii] = new EVw_TVPatTrans (*otrans[ii]);
    }
}

EVw_TVPatTransArray::
~EVw_TVPatTransArray ()
{
    Zap ();
}

EVw_TVPatTransArray &EVw_TVPatTransArray::
operator = (const EVw_TVPatTransArray &other)
{
    Zap ();
    PatLVs = other.PatLVs;
    int npats = other.PatLVs.LargestDefined () + 1;
    Trans.PreSize (npats);
    EVw_TVPatTrans **trans = (EVw_TVPatTrans **) Trans.GetArray ();
    EVw_TVPatTrans **otrans = (EVw_TVPatTrans **) other.Trans.GetArray ();
    for (int ii = 0; ii < npats; ii++) {
	if (otrans[ii] != NULL)
	    trans[ii] = new EVw_TVPatTrans (*otrans[ii]);
    }
    return *this;
}

EVw_TVPatTrans &EVw_TVPatTransArray::
operator [] (int pat_num)
{
    if ((pat_num >= 0) && (pat_num < PatLVs.GetSize ())) {
	EVw_TVPatTrans *Tr = (EVw_TVPatTrans *)Trans[pat_num];
	if (Tr == NULL) {
	    Tr = new EVw_TVPatTrans ();
	    EVw_TVPatTrans **trans = (EVw_TVPatTrans **)Trans.GetArray ();
	    trans[pat_num] = Tr;
	}
	return *Tr;
    }
    return GetNullTrans ();
}

EVw_TVPatTrans *EVw_TVPatTransArray::
operator [] (int pat_num) const
{
    if ((pat_num >= 0) && (pat_num < PatLVs.GetSize ()))
	return (EVw_TVPatTrans *)Trans[pat_num];
    return NULL;
}

boolean EVw_TVPatTransArray::
TranslateGCells (int pat_num, int pin)
{
    if ((pat_num >= 0) && (pat_num < PatLVs.GetSize ())) {
	PatternLV *pat = (PatternLV *) PatLVs[pat_num];
	if (pat != NULL) {
	    EVw_TVPatTrans *Tr = (EVw_TVPatTrans *)Trans[pat_num];
	    if (Tr != NULL) {
		Tr -> DoTranslation (pin, pat);
	    	return TRUE;
	    }
	}
    }
    return FALSE;
}

int EVw_TVPatTransArray::
NumPatterns () const
{
    return PatLVs.LargestDefined () + 1;
}

void EVw_TVPatTransArray::
Zap ()
{
    int npats = Trans.LargestDefined () + 1;
    EVw_TVPatTrans **trans = (EVw_TVPatTrans **) Trans.GetArray ();
    for (int ii = 0; ii < npats; ii++) {
	if (trans[ii] != NULL) {
	    delete trans[ii];
	    trans[ii] = NULL;
	}
    }
    PatLVs.Zap ();
    Trans.Zap ();
}

void EVw_TVPatTransArray::
AddPattern (PatternLV *pat)
{
    if ((pat != NULL) && (PatLVs.FindValue(reinterpret_cast<intptr_t>(pat))) < 0) {
	int npats = PatLVs.LargestDefined () + 1;
	PatLVs[npats] = reinterpret_cast<intptr_t>(pat);
	    					/* Now go get all the transitions and submit them */
      	const EV_Pgid lv_pins = pat -> GetLVPins ();
      	int num_pins;
      	int* pin_list = lv_pins.GetPinList (num_pins);
        int max_pin = (int) lv_pins.Largest () + 1;

	EVw_TVPatTrans &trans = (*this)[npats];
	tr_assert (&trans != NullTrans);
	trans.PreSize (max_pin);
	int num_trasitions = 0;

        int status = pat -> ReadCellTransitions ();
        if (status == 0) {
            
            pat -> EnableCellTransitionCache ();	/* Cache shared memory pointers */
            const Int2dArray* ltog_cellids = pat->GetLtoGCellIds();
            
            TR_DEBUG1(WFCOMPILER, BIT_30, FALSE, "\nCollecting transitions for Pattern: %s and storing in EVw_TVPatTransArray (EVw_TValRec.PatInfo)", EV_NS(pat->GetName()));
            
            // read the cell transitions for this pattern and put them in the Trans list.
            for (int pin = 0; pin < num_pins; pin++) {
                EV_IdTransitTbl* LTable = pat -> GetCellTransitionTable (pin_list[pin]);
                if (LTable != NULL) {
                    int NumFromTrans = LTable -> LargestDefined () + 1;
                    num_trasitions += NumFromTrans;
                    EV_IdTransitArray *LArr = LTable -> GetIdTransitArrays ();
                    int from_id = 0, total_trans = 0;
                    for (from_id = 0; from_id < NumFromTrans; from_id++) {
                        int NumToTrans = LArr[from_id].GetSize ();
                        total_trans += NumToTrans;
                    }
                    if (total_trans > 0)  	/* will equal 0 on a pattern with only 1 vector */
                        trans.InitPinTransition (pin_list[pin], total_trans);
                    /* get the transitions and add them to the Trans list */
                    for (from_id = 0; from_id < NumFromTrans; from_id++) {
                        int NumToTrans = LArr[from_id].GetSize ();
                        if (NumToTrans > 0) {
                            IdTransitCell *TrArr = LArr[from_id].GetArray ();
                            for (int index = 0; index < NumToTrans; index++)
                                if (TrArr[index].usage > 0) {
                                    
                                    int from_pg_cellid = from_id;
                                    int to_pg_cellid = TrArr[index].to_id;
                                    if (pat->GetGenericPatternFlag()) {
                                        if (ltog_cellids != NULL) {
					    // for Generic patterns the transitions are stored in terms of local cellids.
					    // These need to be converted in the pattern group cellids.
					    to_pg_cellid = (*ltog_cellids)[pin_list[pin]][to_pg_cellid];
					    from_pg_cellid = (*ltog_cellids)[pin_list[pin]][from_pg_cellid];
                                        }
                                    }
                                    
                                    TR_DEBUG6(WFCOMPILER, BIT_30, FALSE, "  Pattern: %s, Transition for Pin: %d(%s) -> From: %d To: %d Usage:%d",
                                              EV_NS(pat->GetName()), pin_list[pin], EV_NS(EV_Pgid(pin_list[pin]).GetName()), from_id, TrArr[index].to_id, TrArr[index].usage );
                                    trans.AddTransition (pin_list[pin], from_pg_cellid, to_pg_cellid);
                                }
                        }
                    }
                }
            }

		pat -> DisableCellTransitionCache ();	/* Disable caching */
		pat -> RemoveCellTransitions ();
	    }

	if (num_trasitions == 0)
	  {
	    // pattern does not contain transition data it needs to be recompiled before timing validate
	    // can be done.

	    char temp_buffer[1024];
	    sprintf (temp_buffer, "\nPattern %s does not contain TimingValidate data, recompile the pattern to generate"
		     "\nthe data then re-execute TimingValidate.", EV_NS(pat->GetName()));
	    tr_error_handler (ERR_CONTINUE, WFCOMPILER, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, temp_buffer);

	  }
    }
}

EVw_TVPatTrans *EVw_TVPatTransArray::NullTrans = NULL;

EVw_TVPatTrans &EVw_TVPatTransArray::
GetNullTrans ()
{
    if (NullTrans == NULL)
	NullTrans = new EVw_TVPatTrans ();
    return *NullTrans;
}

/* ***************************************************************************** */
/* ***************************************************************************** */

#define EVW_TIMEDATA_SIZE	(sizeof (EVw_TimingData) / sizeof (int))

EVw_TValTiming::
EVw_TValTiming () : NumMarkers (0), Data (BASE_SHMINFO,0, EVW_TIMEDATA_SIZE)
{
}

EVw_TValTiming::
EVw_TValTiming (const EVw_TValTiming &other) : NumMarkers (other.NumMarkers), Data (other.Data)
{
}

EVw_TValTiming::
~EVw_TValTiming ()
{
}

EVw_TValTiming &EVw_TValTiming::
operator = (const EVw_TValTiming &other)
{
    NumMarkers = other.NumMarkers;
    Data = other.Data;
    return *this;
}


#define EVW_TIMESETDATA_SIZE (sizeof (EVw_TimesetData)/sizeof (int32))

EVw_TimesetArray::
EVw_TimesetArray () : Data (BASE_SHMINFO,0, EVW_TIMESETDATA_SIZE)
{
}

EVw_TimesetArray::
EVw_TimesetArray (const EVw_TimesetArray &other) : Data (other.Data)
{
}

EVw_TimesetArray::
~EVw_TimesetArray ()
{
}

EVw_TimesetArray &EVw_TimesetArray::
operator = (const EVw_TimesetArray &other)
{
    Data = other.Data;
    return *this;
}

void EVw_TimesetArray::
Config (int num_timesets)
{
    if (num_timesets >= 0) {
	Data.PreSize (num_timesets * EVW_TIMESETDATA_SIZE);
    }
}

EVw_TimesetData *EVw_TimesetArray::
GetTimeset (int ts) const
{
    int num_timesets = GetNumTimesets ();
    if (ts < num_timesets) {
	EVw_TimesetData *data = GetData ();
	return &data[ts];
    }
    return NULL;
}

EVw_TimesetData *EVw_TimesetArray::
GetData () const
{
    return (EVw_TimesetData *) Data.GetArray ();
}
int EVw_TimesetArray::
GetNumTimesets () const
{
    int largest = Data.LargestDefined ();
    if (largest < 0) {
	return 0;
    }
    return ((largest / EVW_TIMESETDATA_SIZE) + 1);
}
void EVw_TimesetArray::
Print (FILE *, int) const
{
}

void EVw_TimesetArray::
Print_dbg () const
{
    Print (stderr, 0);
}

void EVw_TimesetArray::
Zap ()
{
    Data.Zap ();
}


//
// Utility functions
void StripWhiteSpaces (const char *old_name, char* new_name)
{
    if (old_name != NULL) {
	boolean done = FALSE;
	int len = strlen (old_name) + 1;
	int ii = 0;
	int jj = 0;
	done = FALSE;
	while ((ii < len) && (!done)) {
	    if (old_name[ii] == '\0')
	        done = TRUE;
	    if (old_name[ii] != ' ')
	        new_name[jj++] = old_name[ii];
	    ii++;
	}
    }
    else
	new_name[0] = '\0';
} /* StripWhiteSpaces */


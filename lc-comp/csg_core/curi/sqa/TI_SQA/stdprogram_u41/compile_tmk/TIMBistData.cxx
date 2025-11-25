/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIMBistData.cxx                
        VERSION NO.     : 1.3
        FILE CREATED    : 11/29/12 14:31:34
        PREVIOUS DELTA  : 04/01/04 22:42:04
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIMBistData.cxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/


/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIMBistData.cxx                  ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     04/09/03    First release of TIMBistData to      ***/
/***                            standard program.                    ***/
/***  dvo   1.2     03/29/03    Fixes for R6 compiler                ***/
/***  dvo   1.3     04/01/04    Change loop variable decs to maintain***/
/***                            R6 and pre-R6 compatibility          ***/
/***********************************************************************/

/******************************************************************************

  Module : TIMBistData.cxx
  Purpose: Source file for TIMBistData

 *******************************************************************************/

#include "TIMBistData.hxx"
#include "TIMBistData.mid"
#include <MemoryBitMap.hxx>
#include <evc_RunTime.hxx>
#include <RunTimeData.hxx>
#include <PSeq.hxx>

/*******************************************************************************/

class ev_MBistUnpack {
    public:
	ev_MBistUnpack ();
	~ev_MBistUnpack ();

	boolean Match (const char *str) const;
	void SetFormat (const char *str, int data_mask, boolean do_print);

	boolean Ready (EV_BitMapContainer &BM, BaseSymbol *MemDesc, boolean Accum) const;
	int Process (EV_BitMapContainer &BM, int site, int *Arr, int Len, int ULen, int MemNum, boolean Print = FALSE) const;
	void Finish (EV_BitMapContainer &BMC);
    private:
	char Format[8192];
	VIntArray Cmds;
	VIntArray MemCmds;
	int32 Mask;
	short NBits;
	short NMod16Bits;
	short NWords;
	short NCmds;
	short NumData;
	char IsValid;
	char NumQ;
	short NMemCmds;

	void Zap ();
	
	
	ev_MBistUnpack (const ev_MBistUnpack &);		/* So they can't be used */
	ev_MBistUnpack &operator = (const ev_MBistUnpack &);
};

/* ***************************************************************************** */

class ev_MBistCache {
    public:
	ev_MBistCache ();
	~ev_MBistCache ();

	ev_MBistUnpack *Find (int memid, const char *str) const;
	ev_MBistUnpack *Alloc (int memid, const char *str, int data_mask, boolean do_print);
    private:
	VInt2dArray List;

	ev_MBistCache (const ev_MBistCache &);			/* So they can't be used */
	ev_MBistCache &operator = (const ev_MBistCache &);
};

static ev_MBistCache *MBCache = NULL;				/* Global cache variable */

static ev_MBistCache &GetCache ()
{
    if (MBCache == NULL)
	MBCache = new ev_MBistCache ();
    return *MBCache;
}

/* ***************************************************************************** */

static boolean ev_FromExec = FALSE;

ev_multi_int32 TIMBistData::
Execute (void)
{
    ev_FromExec = TRUE;
    if (ParamCheck () == FALSE)
	return PARAM_FAIL;

    ev_multi_int32 status = PASS;
    EV_BitMapContainer *BMC = (EV_BitMapContainer *) Bitmap;
    int BMId = BMC -> MemoryId ();
    ev_MBistUnpack *MBist = GetCache ().Alloc (BMId, Format, DataMask, Print_results);
    if (MBist != NULL) {
	if (MBist -> Ready (*BMC, Memory, Accumulate_results)) {
	    ev_ArrayId *data_array = ev_ArrayId::Translate (BistData);
	    int len = (data_array != NULL) ? data_array -> GetNumPoints () : 0;
	    ev_SiteIterator Iter (EV_CURTP -> GetActiveSites ());
	    for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
		
		ev_ArrayInt *data = (data_array != NULL) ? data_array -> GetIntArray (site) : NULL;
		if (MBist -> Process (*BMC, site, data, len, DataSize[site], MemoryNum, Print_results) > 0)
		    status[site] = FAIL;
	    }
	    MBist -> Finish (*BMC);
	}
    }

    return status;
} 

/* ***************************************************************************** */

void TIMBistData::
StartUp (void)
{
} 

/* ***************************************************************************** */

boolean TIMBistData::
ParamCheck (void)
{
    boolean status = TRUE;
    if (Bitmap == NULL) {
	if (ev_FromExec)
	    fprintf (stdout, "%30s - Row %3d : Bitmap field not specified. Unable to execute\n",
		EV_NS (evc_RunTime::GetMicroFlowName ()), evc_RunTime::GetActiveMicroFlowRow () + 1);
	else
	    EVm_error ("Bitmap field must be specified.", __FILE__, __LINE__);
	status = FALSE;
    }
    if (Format == NULL) {
	if (ev_FromExec)
	    fprintf (stdout, "%30s - Row %3d : Formatting string not specified. Unable to execute\n",
		EV_NS (evc_RunTime::GetMicroFlowName ()), evc_RunTime::GetActiveMicroFlowRow () + 1);
	else
	    EVm_error ("Formatting string must be specified.", __FILE__, __LINE__);
	
	status = FALSE;
    }
    ev_FromExec = FALSE;
    return status;
}

/* ***************************************************************************** */

void TIMBistData::
Reset( void )
{
} 

/* ***************************************************************************** */

const char* TIMBistData::
CompileDate (void)
{
   return( __DATE__ " " __TIME__ );
} 

/* ***************************************************************************** */
/* ev_MBistCache class */

ev_MBistCache::
ev_MBistCache () : List ()
{
}

ev_MBistCache::
~ev_MBistCache ()
{
    int num = List.LargestDefined () + 1;
    for (int ii = 0; ii < num; ii++) {
	int len = List[ii].GetSize ();
	ev_MBistUnpack **arr = (ev_MBistUnpack **) List[ii].GetArray ();
	for (int zz = 0; zz < len; zz++) {
	    if (arr[zz] != NULL) {
		delete arr[zz];
		arr[zz] = NULL;
	    }
	}
    }
}

ev_MBistUnpack *ev_MBistCache::
Find (int memid, const char *str) const
{
    if ((memid >= 0) && (str != NULL) && (memid < List.GetSize ())) {
	ev_MBistUnpack **arr = (ev_MBistUnpack **) List[memid].GetArray ();
	if (arr != NULL) {
	    int len = List[memid].GetSize ();
	    for (int ii = 0; ii < len; ii++)
		if ((arr[ii] != NULL) && (arr[ii] -> Match (str)))
		    return arr[ii];
	}
    }
    return NULL;
}

ev_MBistUnpack *ev_MBistCache::
Alloc (int memid, const char *str, int data_mask, boolean do_print)
{
    if ((memid >= 0) && (str != NULL) && (strlen (str) > 0)) {
	ev_MBistUnpack **arr = (ev_MBistUnpack **) List[memid].GetArray ();
	if (arr != NULL) {
	    int len = List[memid].GetSize ();
	    for (int ii = 0; ii < len; ii++)
		if ((arr[ii] != NULL) && (arr[ii] -> Match (str)))
		    return arr[ii];
	}
	int loc = List[memid].FindEmpty ();
	(void) List[memid][loc];
	arr = (ev_MBistUnpack **) List[memid].GetArray ();
	arr[loc] = new ev_MBistUnpack ();
	arr[loc] -> SetFormat (str, data_mask, do_print);
	return arr[loc];
    }
    return NULL;
}

/* ***************************************************************************** */
/* ev_MBistUnpack class */

ev_MBistUnpack::
ev_MBistUnpack () : Cmds ()
{
    Zap ();
    memset (Format, char (0), sizeof (Format));
}

ev_MBistUnpack::
~ev_MBistUnpack ()
{
    Zap ();
}

boolean ev_MBistUnpack::
Match (const char *str) const
{
    if ((str != NULL) && (strcmp (str, Format) == 0))
	return TRUE;
    return FALSE;
}

#define FTokens  " |'`\n\r/:,"
#define FMaxRegs	(1 + 1 + 1 + 16)
#define MSLOT		-1
#define XSLOT		0
#define YSLOT		1
#define DSLOT		2
#define QSLOT		3

static struct {
    char Upper;
    char Lower;
    int BitOffset;
    int BitSize;
    int WordNum;
    int NumWords;
} ev_BitInfo[] = {
    {	'X',	'x',	XSLOT*16,	16,	XSLOT,	1	},
    {	'Y',	'y',	YSLOT*16,	16,	YSLOT,	1	},
    {	'D',	'd',	DSLOT*16,	8,	DSLOT,	1	},
    {	'Q',	'q',	QSLOT*16,	256,	QSLOT,	1	},
    {	'N',	'n',	QSLOT*16-1,	1,	-1,	16	},
    {	'M',	'm',	MSLOT*16,	16,	MSLOT,	1	}
};

struct ev_CmdInfo {
   int16 InWNum;	/* Input Word Number */
   int8 InShift;	/* Right shift  */
   int8 OutShift;	/* Left shift  */
   unsigned16 Mask;	/* ANDing mask */
   int16 OutWNum;	/* Output Word Number */
};

#define EV_CMD_INFO_SIZE	(sizeof (ev_CmdInfo) / sizeof (int))

void ev_MBistUnpack::
SetFormat (const char *str, int data_mask, boolean do_print)
{
    if (str != NULL) {
	Zap ();
	strcpy (Format, str);
							/* Parse the string */
	int BitNums[1024];
	int OutWords[1024];
	int BitCounts[EV_DIM (ev_BitInfo)] = { 0, 0, 0, 0, 0 };
	int BitHighest[EV_DIM (ev_BitInfo)] = { 0, 0, 0, 0, 0 };
	int NMems = 0;
	Mask = data_mask;
	char buff[sizeof (Format)];
	strcpy (buff, str);
	char *tok = strtok (buff, FTokens);
	while (tok != NULL) {
	    for (int ii = 0; ii < EV_DIM (ev_BitInfo); ii++) {
		if ((tok[0] == ev_BitInfo[ii].Upper) || (tok[0] == ev_BitInfo[ii].Lower)) {
		    if (ev_BitInfo[ii].BitSize > 1) {
		    	int bnum = atoi (&tok[1]);
			if ((bnum >= 0) && (bnum < ev_BitInfo[ii].BitSize)) {
			    OutWords[NBits] = ev_BitInfo[ii].WordNum + (bnum >> 4);
			    BitNums[NBits++] = bnum & 0xF;
			    BitCounts[ii]++;
			    if (ev_BitInfo[ii].WordNum < 0)
				NMems++;
			    else if (bnum > BitHighest[ii])
				BitHighest[ii] = bnum;
			}
		    }
		    else {
			OutWords[NBits] = -2;
			BitNums[NBits++] = 0;
			BitCounts[ii]++;
		    }
		}
	    }
	    tok = strtok (NULL, FTokens);
	}
	int InBitsPer = 0;
	int RealBits[32];
        int ii;
	for ( ii = 31; ii >= 0; ii--)
	    if (Mask & (1 << ii))
		RealBits[InBitsPer++] = ii;
	if ((NBits > 0) && (InBitsPer > 0)) {
	    int InNBits = ((32 - InBitsPer) * ((NBits + InBitsPer - 1) / InBitsPer)) + NBits;
	    NMod16Bits = (InNBits + 15) & 0xFFFF0;
	    NWords = NMod16Bits >> 4;
	    NumQ = (BitCounts[QSLOT] + 15) >> 4;
	    NumData = (BitCounts[QSLOT] > 0) ? BitCounts[QSLOT] : (1 << BitCounts[DSLOT]);
							/* Work through the bits and build the functions */
	    Cmds.PreSize (NMod16Bits * EV_CMD_INFO_SIZE);
	    ev_CmdInfo *cmds = (ev_CmdInfo *) Cmds.GetArray ();
	    MemCmds.PreSize (NMems * EV_CMD_INFO_SIZE);
	    ev_CmdInfo *mem_cmds = (ev_CmdInfo *) MemCmds.GetArray ();
	    for ( ii = 0; ii < NBits; ii++) {
		if (OutWords[ii] >= 0) {			/* NOPs will be -2, MemNums will be -1 */
		    int real_bit = RealBits[ii % InBitsPer];
		    cmds[NCmds].InWNum = ((ii / InBitsPer) * 2) + ((real_bit < 16) ? 1 : 0);
		    cmds[NCmds].InShift = real_bit & 0xF;
		    cmds[NCmds].Mask = 1 << BitNums[ii];
		    cmds[NCmds].OutWNum = OutWords[ii];
		    cmds[NCmds].OutShift = BitNums[ii];
		    boolean NoComp = TRUE;
		    int PN = NCmds;
		    if (NCmds > 0) {
			int to = NCmds - 1;
			int from = NCmds;
			if ((cmds[to].InWNum == cmds[from].InWNum) &&
			   (cmds[to].OutWNum == cmds[from].OutWNum) &&
			   ((cmds[to].InShift - cmds[from].InShift) == 1) &&
			   ((cmds[to].OutShift - cmds[from].OutShift) == 1)) {
			    cmds[to].InShift--;
			    cmds[to].OutShift--;
			    cmds[to].Mask |= cmds[from].Mask;
			    NoComp = FALSE;
			    PN = to;
			}
		    }
		    if (NoComp)
		    	NCmds++;
		    if (do_print)
  			fprintf (stdout, "%3d : InWord %2d, Mask 0x%04X, OutWord %2d, InShift %2d, OutShift %d\n", 
				PN, cmds[PN].InWNum, cmds[PN].Mask, cmds[PN].OutWNum, 
				cmds[PN].InShift, cmds[PN].OutShift);
		}
		else if (OutWords[ii] == MSLOT) {
		    int real_bit = RealBits[ii % InBitsPer];
		    mem_cmds[NMemCmds].InWNum = ((ii / InBitsPer) * 2) + ((real_bit < 16) ? 1 : 0);
		    mem_cmds[NMemCmds].InShift = real_bit & 0xF;
		    mem_cmds[NMemCmds].Mask = 1 << BitNums[ii];
		    mem_cmds[NMemCmds].OutWNum = OutWords[ii];
		    mem_cmds[NMemCmds].OutShift = BitNums[ii];
		    if (do_print)
  			fprintf (stdout, "%3d : InWord %2d, Mask 0x%04X, Memory Num, InShift %2d, OutShift %d\n", 
				NMemCmds, mem_cmds[NMemCmds].InWNum, mem_cmds[NMemCmds].Mask,
				mem_cmds[NMemCmds].InShift, mem_cmds[NMemCmds].OutShift);
		    NMemCmds++;
		}
	    }
	    if (NCmds > 0)
	    	IsValid = TRUE;
  	}
	if (IsValid == char (FALSE)) {
            fprintf (stdout, "%30s - Row %3d : Invalid Format. Unable to execute\n",
                EV_NS (evc_RunTime::GetMicroFlowName ()), evc_RunTime::GetActiveMicroFlowRow () + 1);
	    fprintf (stdout, "        %s\n", EV_NS (str));
	}
    }
}

extern ev_VMBitMapArray ev_MemDescBitMaps;

int ev_MBistUnpack::
Process (EV_BitMapContainer &BMC, int site, int *Arr, int Len, int ULen, int MemNum, boolean Print) const
{
    if ((Arr != NULL) && (Len != 0)) {
	int ret = 0;
	int BMId = BMC.MemoryId ();
	ev_VMBitMap &BM = ev_MemDescBitMaps[BMId];
	unsigned16 *SArr = (unsigned16 *)Arr;
	int len1 = Len * 2;
	int len2 = (ULen < TR_NO_INT) ? ULen * NWords : 0xFFFFFF;
	int SLen = (len1 < len2) ? len1 : len2;
	int ii = 0;
	ev_CmdInfo *cmds = (ev_CmdInfo *) Cmds.GetArray ();
	ev_CmdInfo *mem_cmds = (ev_CmdInfo *) MemCmds.GetArray ();
	for (; ii < SLen;) {
	    boolean GoodData = FALSE;
            int zz;
	    for ( zz = 0; zz < NWords; zz++) {
		if ((SArr[ii + zz] != 0) && (SArr[ii + zz] != 0xFFFF)) {
		    GoodData = TRUE;
		    break;
		}
	    }
	    if (GoodData == FALSE)
		break;
	    if (GoodData && (NMemCmds > 0)) {		/* Unpack memory ids and test them against mem num */
		unsigned16 *In = &SArr[ii];
		unsigned16 MemData = 0;
		for ( zz = 0; zz < NMemCmds; zz++)
		    MemData |= (((In[mem_cmds[zz].InWNum] >> mem_cmds[zz].InShift) << mem_cmds[zz].OutShift) & mem_cmds[zz].Mask);
		if (MemData != MemNum)
		    GoodData = FALSE;
	    }
	    if (GoodData) {
		unsigned16 *In = &SArr[ii];
		unsigned16 Regs[FMaxRegs];
		memset (Regs, char (0), (QSLOT + NumQ) * sizeof (unsigned16));
		for ( zz = 0; zz < NCmds; zz++) {
		    Regs[cmds[zz].OutWNum] |= (((In[cmds[zz].InWNum] >> cmds[zz].InShift) << cmds[zz].OutShift) &
						cmds[zz].Mask);
		}
		if (NumQ > 0) {
		    for ( zz = 0; zz < NumQ; zz++) {
			if (Regs[QSLOT + zz] != 0) {
			    for (int bit = 0; bit < 16; bit++) {
				if (Regs[QSLOT + zz] & (1 << bit)) {
				    int db = (zz * 16) + bit;
		    		    if (BM.AddFail (site - 1, db, Regs[XSLOT], Regs[YSLOT]))
					ret++;
		    		    if (Print)
					fprintf (stdout, "    %20s : site %2d : X%-4d, Y%-4d, D%d\n", 
						EV_NS (BMC.GetName ()), site, Regs[XSLOT], Regs[YSLOT], db);
				}
			    }
			}
		    }
		}
		else {
		    if (BM.AddFail (site - 1, Regs[DSLOT], Regs[XSLOT], Regs[YSLOT]))
			ret++;
		    if (Print)
			fprintf (stdout, "    %20s : site %2d : X%-4d, Y%-4d, D%d\n", 
					EV_NS (BMC.GetName ()), site, Regs[XSLOT], Regs[YSLOT], Regs[DSLOT]);
		}
	    }
	    ii += NWords;
	}
	BMC.GenBitMap (BM);
	return ret;
    }
    return -1;
}

void ev_MBistUnpack::
Finish (EV_BitMapContainer &BMC)
{
    int BMId = BMC.MemoryId ();
    ev_VMBitMap &BM = ev_MemDescBitMaps[BMId];
    BM.ProcessFails ();
    BMC.GenBitMap (BM);
}

boolean ev_MBistUnpack::
Ready (EV_BitMapContainer &BMC, BaseSymbol *MemDesc, boolean Accum) const
{
    EV_MemoryDescriptor *mem_descr = (EV_MemoryDescriptor *)MemDesc;
    if (mem_descr == NULL) {
    	int NumPSeqs = ev_RunTime.GetNumPSeqs ();
    	if (NumPSeqs < 1) {
            fprintf (stdout, "%30s - Row %3d : Unable to find previous pattern execution.\n",
                EV_NS (evc_RunTime::GetMicroFlowName ()), evc_RunTime::GetActiveMicroFlowRow () + 1);
	    fprintf (stdout, "        Unable to Install fails into %s.\n", EV_NS (BMC.GetName ()));
	    return FALSE;
    	}
    	EVO_PSeq *seq = ev_RunTime.GetPSeq (0);
    	EV_ASSERT0 (seq != NULL, "No run-time pattern sequence found");
    	EVO_Thread *thread = seq -> GetThread (seq -> GetActiveThreadIndex ());
    	if (thread == NULL) {
            fprintf (stdout, "%30s - Row %3d : Unable to find previous pattern execution.\n",
                EV_NS (evc_RunTime::GetMicroFlowName ()), evc_RunTime::GetActiveMicroFlowRow () + 1);
	    fprintf (stdout, "        Unable to Install fails into %s.\n", EV_NS (BMC.GetName ()));
	    return FALSE;
    	}
    	PatternLV *pat = thread -> GetLoader ().GetPattern (0);
    	mem_descr = (pat != NULL) ? pat -> GetMemoryDescriptor () : NULL;
    	if (mem_descr == NULL) {
            fprintf (stdout, "%30s - Row %3d : Unable to find MemoryDesriptor in first pattern.\n",
                EV_NS (evc_RunTime::GetMicroFlowName ()), evc_RunTime::GetActiveMicroFlowRow () + 1);
	    fprintf (stdout, "        Unable to Install fails into %s.\n", EV_NS (BMC.GetName ()));
	    return FALSE;
    	}
    }
    else
	mem_descr -> ExecPrep ();		/* Might not be part of the patterns */
    BMC.SetDescriptor (mem_descr);
    int BMId = BMC.MemoryId ();
    ev_VMBitMap &BM = ev_MemDescBitMaps[BMId];
    BM.Config (EV_CURTP -> GetLoadedSites ().GetMaxSite (), BMC, NumData);
    if (Accum == FALSE)
	BM.Reset ();
    return TRUE;
}

void ev_MBistUnpack::
Zap ()
{
    Cmds.Zap ();
    MemCmds.Zap ();
    NBits = 0;
    NMod16Bits = 0;
    NWords = 0;
    NCmds = 0;
    NMemCmds = 0;
    NumQ = 0;
    NumData = 0;
    Mask = 0xFFFFFFFF;
    IsValid = FALSE;
}



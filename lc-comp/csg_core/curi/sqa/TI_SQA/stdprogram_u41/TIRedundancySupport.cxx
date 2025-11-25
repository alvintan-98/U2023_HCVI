/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIRedundancySupport.cxx                
        VERSION NO.     : 1.18
        FILE CREATED    : 11/29/12 14:31:34
        PREVIOUS DELTA  : 02/22/11 17:10:31
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIRedundancySupport.cxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/


/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIRedundancySupport.cxx          ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     04/09/03    First release of TIRedundancySupport ***/
/***                            to standard program.                 ***/
/***  dvo   1.2     08/13/03    Add our own assert functions         ***/
/***  hho   1.3     09/02/03    Update the assert functions          ***/
/***  hho   1.4     09/29/03    Update the assert functions with     ***/
/***                            condition for the expr argument.     ***/
/***  hho   1.5     09/29/03    Update comments                      ***/
/***  msh   1.6     01/15/04    Change decl of evSort... functions to***/
/***                            have const void* as req'd by qsort.  ***/
/***                            Compile failed in SC5.0 w/ 4.x compat***/
/***                            Fix up file & line in assert funcs.  ***/
/***                            & change "resolved to %d" to "failed"***/
/***                            since exp can never be anything but 0***/
/***                            (false) when message prints (its the ***/
/***                            boolean result of conditional exp).  ***/
/***  dvo   1.7     03/29/04    Fix R6 compile issues                ***/
/***  dvo   1.8     04/01/04    Change loop variable decs to maintain***/
/***                            R6 and pre-R6 compatibility          ***/
/***  hho   1.9     10/12/04    Change evSortAscendingAddr,          ***/
/***                            evSortDescendingSize,                ***/
/***                            evSortAscendingCategory from         ***/
/***                            extern "C" int func. to static int.  ***/
/***                            Change NUMSORT from 4096 to 16384.   ***/
/***  hho   1.10    10/12/04    Change static int back to extern "C" ***/
/***                            int.                                 ***/
/***  dvo   1.11    05/19/06    Updates for Linux                    ***/
/***  hho   1.12    07/21/06    Use 0 instead of -1 to initialize    ***/
/***                            C.Elem in Init func. to prevent      ***/
/***                            compile warning on Linux.            ***/
/***  MED   1.13    02/01/07    Added odd / even address domain      ***/
/***                            support.                             ***/
/***  GLM           04/13/07    Corrected stale test result issue in ***/
/***                            evS_VMRedContSite.                   ***/
/***  hho           11/12/07    Added IsSparcPgm to sync up with     ***/
/***                            SPARC's file.                        ***/
/***                            Comment out CondenseByMod and qsort  ***/
/***                            calls in DoBitRep func. to fix the   ***/
/***                            Weight issue.                        ***/
/***  hho           09/10/08    Update union function evS_SortFailRec***/
/***                            to resolve the little-endian vs      ***/
/***                            big-endian issue, a Solaris/Linux    ***/
/***                            compatibility issue.                 ***/
/***  hho           09/10/08    Add include file mtp_endian.hxx      ***/
/***  dvo   1.16    09/17/08    Correct BITFIELD3 and BITFIELD1      ***/
/***                            structure definitions                ***/
/***  hho   1.17    03/12/09    Add [] to remove dynamic allocations ***/
/***                            of the array variables.  These changes**/
/***                            are needed to resolve the crash issue***/
/***                            during test program unload.          ***/
/***  dua   1.18    02/22/11    Eliminate memory leak in Config()    ***/
/***********************************************************************/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <tr_typedefs.h>
#include <MemoryBitMap.hxx>
#include "TIRedundancySupport.hxx"
#include <tm_globals.hxx>
#include <MFMid.hxx>
#include <primitives.h>
#include <mtplib/mtp_endian.hxx>

#ifdef  ASSERT
#       undef  ASSERT
#endif
#define ASSERT(exp)           _Assert_((exp), "(" #exp ")", __FILE__ , __LINE__)

#ifdef  ASSERT_REDUNDANCY
#       undef  ASSERT_REDUNDANCY
#endif
#define ASSERT_REDUNDANCY(exp, Fname)           _AssertRed_((exp), "(" #exp ")", Fname , __FILE__, __LINE__)

inline void _AssertRed_(boolean exp, const char* expstr, const char* cfg_file, const char* file, int line)
{
    if (!exp) {
        char buff[8192];        
        sprintf(buff, "Assertion: \"%s\" failed while loading Redundancy config File - %s", expstr, cfg_file);
        EVm_error(buff, file, line);
    }
}

inline void _Assert_(boolean exp, const char* expstr, const char* file, int line)
{
    if (!exp) {
         char buff[8192];
         sprintf(buff, "Assertion: \"%s\" failed", expstr);
         EVm_error(buff, file, line);
    }
}
 
#define MAXDOMAINS 256
#define NUMSORT 16384

/**** Very important line.  Instantiates a global containier for all ***/
/**** processing and storing redundancy information.  This container ***/
/**** is externed by TIRedundancy.cxx to collect and fill soln data. ***/
/**** TITranslateSolutions.cxx allows manuipulation of the solution  ***/
/**** data for the user's needs (usually used for translating soln   ***/
/**** data for use with ESI laser).  TIEfuseRepair.cxx uses it to    ***/
/**** transfer data into efuses on the device, thereby performing    ***/
/**** on-line repair.                                                ***/

evS_RedundancyContainer RedundancyInfo;

static boolean IsSparcPgm() {       
      const char* ProgDeviceName = EV_CURTP->GetDevice(); 
      fprintf(stdout, "\nThis Program's Device Name is: %s\n", EV_NS(ProgDeviceName)); 
      if (ProgDeviceName != NULL) 
        fprintf(stdout, "\n  This Program's Device Name is: %s\n", EV_NS(ProgDeviceName)); 
           if ((strstr (ProgDeviceName,"SME")) || (strstr (ProgDeviceName,"SU")))  
                return TRUE; 
      return FALSE; 
} 
 

/* ***************************************************************************** */
/*   Stuff another MemCacheData based on a section or slice of a larger cache    */
/* ***************************************************************************** */

int ev_ImageFailsBySlice (ev_MemCacheData &Fails, ev_MemCacheData &Data, int MaxFailRows, 
                          int row_start, int col_start, int row_end, int col_end)
{
    Data.Config (row_end - row_start + 1, col_end - col_start + 1, 1, 0);
    Data.Reset ();
    ev_MemCacheAxis *XAxis = Fails.GetAxis (EV_XAddress);
    ASSERT(XAxis != NULL);
    EV_SortFailRec *Rec = new EV_SortFailRec[MaxFailRows + 1];
    int nfails = XAxis -> BuildNumFails (Rec, MaxFailRows, EV_XAddress, 0);
    int nfailrows = 0;
    for (int ii = 0; ii < nfails; ii++) {
        int elem = Rec[ii].F.Elem;
        if ((elem >= row_start) && (elem <= row_end)) {
            int r_elem = elem - row_start;
            ev_MemCacheElement *ElemData = XAxis -> GetElem (elem);
            if (ElemData != NULL) {
                unsigned32 data = ElemData -> GetWord (col_start >> 5);
                for (int ybit = col_start; ybit <= col_end; ybit++) {
                    int bit = ybit & 0x1F;
                    if (bit == 0) { 
                        data = ElemData -> GetWord (ybit >> 5);
                    }
                    if ((0x80000000 >> bit) & data) {
                        Data.AddFail (r_elem, ybit - col_start);
                    }
                }
            }
        }
    }
    delete [] Rec; // add [] - gm 110308
    return Data.NumFails ();
}
union evS_SortFailRec {
    unsigned32 words[2];
    struct {
      BITFIELD2 (
        EV_FailRecordStatus Type    : 4,
        unsigned32 Elem             : 28
      )
      BITFIELD1 (
        unsigned32 NFails           : 32
      )
    } F;
    struct {
      BITFIELD3 (
        EV_FailRecordStatus Type    : 4,
        unsigned32 Category         : 8,
        int32      Elem             : 20
      )
      BITFIELD1 (
        unsigned32 NFails           : 32
      )
    } C;

	evS_SortFailRec &operator = (const evS_SortFailRec &other) {
	  for (int ii = 0; ii < 2; ii++) 
	    words[ii] = other.words[ii];
	  C.NFails = 0;
	  return *this;
	}
    void Init () {
	  for (int ii = 0; ii < 2; ii++) 
	    words[ii] = 0;
	  C.Elem = 0; 
    }
};


static int evSortDecendingAddr (const void *from, const void *to)
{
    evS_SortFailRec &From = *((evS_SortFailRec *) from);
    evS_SortFailRec &To   = *((evS_SortFailRec *) to);

    if (To.F.Elem == From.F.Elem) {
        return To.F.NFails - From.F.NFails;
    }
    return To.F.Elem - From.F.Elem;
}

extern "C" int evSortAscendingAddr (const void *from, const void *to)
{
    evS_SortFailRec &From = *((evS_SortFailRec *) from);
    evS_SortFailRec &To   = *((evS_SortFailRec *) to);

    if (To.F.NFails == 0) return -1;
    if (To.F.Elem == From.F.Elem) {
        return To.F.NFails - From.F.NFails;
    }
    return From.F.Elem - To.F.Elem;
}

extern "C" int evSortDescendingSize (const void *from, const void *to)
{
    evS_SortFailRec &From = *((evS_SortFailRec *) from);
    evS_SortFailRec &To   = *((evS_SortFailRec *) to);

    if (To.C.NFails == From.C.NFails) {
        return From.C.Elem - To.C.Elem;
    }
    return To.C.NFails - From.C.NFails;
}

extern "C" int evSortAscendingCategory (const void *from, const void *to)
{
    evS_SortFailRec &From = *((evS_SortFailRec *) from);
    evS_SortFailRec &To   = *((evS_SortFailRec *) to);

    if (To.F.NFails == From.F.NFails) {
        return From.F.Elem - To.F.Elem;
    }
    return To.F.NFails - From.F.NFails;
}


static struct {
    int32 Match;
    int32 And;
    int32 NDomains;
} evS_DomainConfig[] = {
    { -1,	0x1,	2 },
    { -2,	0x1,	4 },
    { -3,	0x1,    6 },
    { -4,	0x1,    8 },
    { -5,	0x1,    10 },
    { -6,	0x1,    12 },
    { -7,	0x1,    14 },
    { -8,	0x1,    16 },
    { -9,	0x1,    18 },
    { -10,	0x1,    20 },
    { -11,	0x1,    22 },
    { -12,	0x1,    24 },
    { -13,	0x1,    26 },
    { -14,	0x1,    28 },
    { -15,	0x1,    30 },
    { -16,	0x1,    32 }
};

inline int32 IAbs(int32 val)		{ return (val < 0) ? (val * -1) : val; }
inline int32 ActD(int32 val)		{ return (val < 0) ? (val * -1) << 1 : val; }

static int32 evS_MatchDomConfig(int32 domains, int32 &and_val)
{
   if (domains < 0) {
      for (int ii = 0; ii < EV_DIM(evS_DomainConfig); ii++) {
         if (evS_DomainConfig[ii].Match == domains) {
            and_val = evS_DomainConfig[ii].And;
            return evS_DomainConfig[ii].NDomains;
         }
      }
   }
   and_val = 0;
   return IAbs(domains);
}

static int32 evS_ReverseDomConfig(int32 ndom, int32 and_val)
{
   if (and_val > 0)
      for (int ii = 0; ii < EV_DIM(evS_DomainConfig); ii++)
         if (evS_DomainConfig[ii].And == and_val)
            return evS_DomainConfig[ii].Match;
      return ndom;
}

/*********************************************************************************/
/*  evS_RedundancyContainer and evS_VMRedContArray are effectively dynamically   */
/*  sized arrays indexed by BMId (memoryarray) and site respectively.  These two */
/*  arrays are built by first creating an array of ponters to ints.  Then As we  */
/*  need them, cast these pointers to evS_VMRedContArray ans evS_VMRedContSite   */
/*  as neccessary. We overload the '[]' operator to allocate memory for          */
/*  additional elements when needed.  This method to create an array that can be */
/*  sized dynamically at run time.						                         */
/*  Alternatively, in evS_VMRedContSite we create an array of Slices 		     */
/*  (Slice = smallest independently repairable section of memory) by allocating  */
/*  it all in one contiguous chunk on the heap, and using '[]' as it was meant   */
/*  to be used.  This is a cleaner implementation, but you need to know how many */
/*  elements you need at allocation time. SivaP	 				                 */
/*********************************************************************************/

evS_RedunSlice::
evS_RedunSlice(const evS_RedunSlice &other) {
    Config(other.Ystart, other.Ystart, other.Xstart, other.Xstop,
           other.NumRepRows, other.NumRepCols, 
           evS_ReverseDomConfig(other.RowDomains, other.RowEvenOdd),
           evS_ReverseDomConfig(other.ColDomains, other.ColEvenOdd)); 
}

evS_RedunSlice::
~evS_RedunSlice() {
  if(SliceSolns!=NULL) {
	delete [] SliceSolns;  // add [] - gm 110308
	SliceSolns = NULL;
  }
}	    	

void evS_RedunSlice::
Config(int32 ystart, int32 ystop, int32 xstart, int32 xstop,
       int32 reprows, int32 repcols, int32 rowdomains, int32 coldomains) {
	Xstart = xstart;
	Xstop = xstop;
	Ystart = ystart;
	Ystop = ystop;
	RowDomains = evS_MatchDomConfig(rowdomains, RowEvenOdd);
	ColDomains = evS_MatchDomConfig(coldomains, ColEvenOdd);
	
	ASSERT(Xstart < Xstop);
	ASSERT(Ystart < Ystop);
        // allocate space for proper number of total solutions per Array
        // Initialize them to -1 to indicate unused.
	int16 numsolns = (reprows + repcols);	
	if (numsolns > 0) {
	     /* don't set these sizes until previous size is checked */
	     /* against new requested size                     */
	    if (numsolns != (NumRepRows+NumRepCols)) {
	       if (SliceSolns != NULL) delete [] SliceSolns; 
	       SliceSolns = new EV_RedunSolnRec[numsolns];
	       NumRepRows = reprows; 
	       NumRepCols = repcols; 
	      
	    }
	}

	for (int ii = 0; ii < (NumRepRows+NumRepCols); ii++) {
	  SliceSolns[ii].Type = EVM_ColSoln;
	  SliceSolns[ii].Value = -1;
	  SliceSolns[ii].Domain = -1;
	}
	return;
}

void evS_RedunSlice::
ZapSolns() {
    for (int ii = 0; ii < (NumRepRows+NumRepCols); ii++) {
      SliceSolns[ii].Type = EVM_ColSoln;
      SliceSolns[ii].Value = -1;
      SliceSolns[ii].Domain = -1;
    }
}

boolean evS_RedunSlice::
redcol_available(int32 cdomn) {
	boolean ret = FALSE;
	int32 count = 0;
	int32 repcolsperdomn = NumRepCols / ColDomains;
	int32 domain_count[MAXDOMAINS];

	for (int jj = 0; jj < (ColDomains) ; jj++) 
	   domain_count[jj] = 0;

	for (int ii = 0; ii < (NumRepRows + NumRepCols); ii++) 
	   if ((SliceSolns[ii].Type == EVM_ColSoln)&&(SliceSolns[ii].Value>-1)) {
		  count++;
		  int32 domn = SliceSolns[ii].Domain;
		  if ( domn > -1) domain_count[domn]++;
	   }
	if ((count < NumRepCols)&&(domain_count[cdomn] < repcolsperdomn)) return TRUE;
	return ret;
}

boolean evS_RedunSlice::
redrow_available(int32 rdomn) {
    boolean ret = FALSE;
    int32 count=0;
    int32 reprowsperdomn = NumRepRows / RowDomains;
    int32 domain_count[MAXDOMAINS];

    for (int jj = 0; jj < (RowDomains); jj++)
       domain_count[jj] = 0;

    for (int ii = 0; ii < (NumRepRows + NumRepCols); ii++) 
       if ((SliceSolns[ii].Type == EVM_RowSoln)&&(SliceSolns[ii].Value>-1)) {
          count++;
          int32 domn = SliceSolns[ii].Domain;
          if (domn > -1) domain_count[domn]++;
       }
    if ((count < NumRepRows)&&(domain_count[rdomn] < reprowsperdomn)) return TRUE;
    return ret;
}

int evS_RedunSlice::
assign_repcol(int cnum)  { 
    int32 cdomn = GetDomain(cnum,EVM_ColSoln);
    if (redcol_available(cdomn)) {
        int soln = Next_Available();
        if ((soln > -1) && (soln < (NumRepRows + NumRepCols))) {
           SliceSolns[soln].Type = EVM_ColSoln;       	
           SliceSolns[soln].Value = cnum;
           SliceSolns[soln].Domain = cdomn;
           return soln;
        }
    }
    return -1;
}	

int evS_RedunSlice::
assign_reprow(int rnum)  {  
    int32 rdomn = GetDomain(rnum,EVM_RowSoln);
    if (redrow_available(rdomn)) {
        int soln = Next_Available();
        if ((soln > -1) && (soln < (NumRepRows + NumRepCols))) {
    	   SliceSolns[soln].Type = EVM_RowSoln;       	
           SliceSolns[soln].Value = rnum;
           SliceSolns[soln].Domain = rdomn;
           return soln;
        }
    }
    return -1;
}

void  evS_RedunSlice::
GetSoln(int32 soln, EV_RedunSolType &type, int32 &value) {
	if (soln <= Next_Available()) { 
           type = SliceSolns[soln].Type;
           value = SliceSolns[soln].Value;
	}

}

int32  evS_RedunSlice::
GetDomain(int32 num, EV_RedunSolType type) 
{ 
    if (type == EVM_RowSoln) {
       if (RowEvenOdd > 0)
          return ((num / ((Xstop - Xstart + 1) / (RowDomains >> 1))) << 1) | (num & 1);
       return (num / ((Xstop - Xstart + 1) / RowDomains));
    }
    if (ColEvenOdd > 0)
       return ((num / ((Ystop - Ystart + 1) / (ColDomains >> 1))) << 1) | (num & 1);
    return (num / ((Ystop - Ystart + 1) / ColDomains));      //type == EVM_ColSoln 
}

int32 evS_RedunSlice::
Next_Available(EV_RedunSolType type) {
    int32 ret_val,ret = 0;
    for (int ii = 0; ii < (NumRepRows + NumRepCols); ii++) {
       if (SliceSolns[ii].Value != -1) {
          if (SliceSolns[ii].Type == type) {
             ret++;
             ret_val=ii;
          }
       } else {
          if ((type == EVM_ColSoln) && (ret < NumRepCols)) return ret_val;
          else if ((type == EVM_RowSoln) && (ret < NumRepRows)) return ret_val;
          else return -1;
       }
	}  
	return ret;
}		   	

int32 evS_RedunSlice::
Next_Available() {
	int32 ret = 0;
	for (int ii = 0; ii < (NumRepRows + NumRepCols); ii++) {
	  if (SliceSolns[ii].Value != -1) ret++;
	  else return ret;
	}  
	if (ret == (NumRepRows + NumRepCols)) return ret;
	return -1;
}		   	

void evS_RedunSlice::
CheckAdjacency(int32 elemstocheck, EV_RedunSolType type, 
               int32 &assign, ev_MemCacheData &SliceFails) {
	ev_MemCacheElement *Element;
	int ret = assign;
	EV_FailRecordStatus fail_type = (type == EVM_RowSoln) ? EV_XAddress:EV_YAddress;
	for (int elem = assign-1; elem > (assign-elemstocheck); elem--) {
	   /* Make sure we don't walk across a Slice or domain boundary */
	   if ((elem>-1)&&(GetDomain(assign,type)==GetDomain(elem,type))) {
	      Element = SliceFails.GetElement(fail_type,elem);
	      if (Element->NumFails() > 0) ret = elem;
	   }
	}
	assign = ret;
}

void evS_RedunSlice::
GetSize(int32 &xstart, int32 &xstop, int32 &ystart, int32 &ystop) {
	xstart = Xstart;
	xstop = Xstop;
	ystart = Ystart;
	ystop = Ystop;
	return;
}
/****************************************************************************** */

evS_VMRedContSite::
evS_VMRedContSite(): ArraySolns(NULL), Slices(NULL), NumSlices(0), NumXSlices(0), NumYSlices(0),
		SliceColDim(0), SliceRowDim(0), RepRowsPerSlice(0), RepColsPerSlice(0),
		RepRowSize(0), RepColSize(0), NumArraySolns(0), RepRowMod(1), RepColMod(1),
		RowDomains(1), ColDomains(1), BMId(-1), Result(EV_Error), MaxRepairs(0), 
		MaxRepairableFails(0), ExecuteMustRow(FALSE), ExecuteBitRep(FALSE), 
		ExecuteMustCol(FALSE), TypeOfBitrep(EV_LargestFail), TimeStamp (-1), EnableAdjChk(0),
        Configured (0), ColsPerColRep(0), RowsPerRowRep(0), ResultSerialNum(0) {
   memset (FullPath, char (0), sizeof (FullPath));
};

evS_VMRedContSite::
evS_VMRedContSite(const evS_VMRedContSite &other) : TimeStamp (other.TimeStamp), 
	ExecuteMustCol(other.ExecuteMustCol), ExecuteMustRow(other.ExecuteMustRow), 
	ExecuteBitRep(other.ExecuteBitRep), TypeOfBitrep(other.TypeOfBitrep), 
	EnableAdjChk(other.EnableAdjChk) {
   Config(other.NumSlices, other.SliceColDim, other.SliceRowDim, other.RepRowsPerSlice,
         other.RepColsPerSlice, other.RepRowSize, other.RepColSize, other.NumArraySolns,
         other.RepRowMod, other.RepColMod, other.RowDomains, other.ColDomains, 
         other.NumXSlices, other.NumYSlices, other.BMId, other.Result);
   strcpy (FullPath, other.FullPath);
}

evS_VMRedContSite::
~evS_VMRedContSite() {
   if (ArraySolns!=NULL) {
	  delete [] ArraySolns; // add [] - gm 110308
      ArraySolns = NULL;
   }
   if (Slices!=NULL) {
	  delete [] Slices; // add [] - gm 110308
      Slices = NULL;
   }
}


void evS_VMRedContSite::
Config (int32  numslices, int32 slicecoldim, int32 slicerowdim, int32 reprowsperslice, 
        int32 repcolsperslice, int32 reprowsize, int32 repcolsize, int32 numarraysolns, 
        int32 reprowmod, int32 repcolmod, int32 numxslices, int32 numyslices, 
        int32 rowdomains, int32 coldomains, int32 bmid = 0, EV_RepResult result = EV_Error) {

    NumSlices = numslices;
    SliceColDim = slicecoldim;
    SliceRowDim  = slicerowdim;
    RepRowsPerSlice = reprowsperslice;
    RepColsPerSlice = repcolsperslice;
    RepRowSize = reprowsize;
    RepColSize = repcolsize;
    RepRowMod = reprowmod; 
    RepColMod = repcolmod; 
    /* NumArraySolns set below */ 
    RowDomains = rowdomains;
    ColDomains = coldomains;
    NumXSlices = numxslices;
    NumYSlices = numyslices;
    BMId = bmid; 
    Result = result; //But not used - SivaP
    /* ColsPerColRep and RowsPerRowRep set below */

    /* These are set to one by constructor, so user MUST */
    /* have set them to zero			     */
    ASSERT_REDUNDANCY(RepRowMod > 0, FullPath);
    ASSERT_REDUNDANCY(RepColMod > 0, FullPath);
    int32 dummy = 0;
    ASSERT_REDUNDANCY(evS_MatchDomConfig(RowDomains, dummy) > 0, FullPath);
    ASSERT_REDUNDANCY(evS_MatchDomConfig(ColDomains, dummy) > 0, FullPath);

    /* If these are zero, we have no repair, and we shouldn't  */
    /* here to begin with. 					   */
    ASSERT_REDUNDANCY( NumSlices > 0, FullPath);
    ASSERT_REDUNDANCY( (NumXSlices + NumYSlices) > 0, FullPath);
    ASSERT_REDUNDANCY( SliceColDim > 0, FullPath);
    ASSERT_REDUNDANCY( SliceRowDim > 0, FullPath);
    ASSERT_REDUNDANCY( (RepRowsPerSlice + RepColsPerSlice) > 0, FullPath);
    ASSERT_REDUNDANCY( (RepRowSize + RepColSize) > 0, FullPath);    
    
    /* Check that There are enough RepRows(Cols) in the slice */
    /* to go around evenly to all the domains.                */
    if (RepRowsPerSlice) ASSERT_REDUNDANCY((!(RepRowsPerSlice%ActD(RowDomains))) && (RepRowsPerSlice/ActD(RowDomains)), FullPath);
    if (RepColsPerSlice) ASSERT_REDUNDANCY((!(RepColsPerSlice%ActD(ColDomains))) && (RepColsPerSlice/ActD(ColDomains)), FullPath);

    /* Check that the total number of slices and the slice configuration agree */
    ASSERT_REDUNDANCY(NumSlices == (NumXSlices * NumYSlices), FullPath);

    /* Check that the Repairable size divides evenly with dimensions of Slice */
    /* If there are domains, ColsPerColRep is negative.			  */
    if ((RepColSize<SliceColDim) && (RepColSize)) {  /* There are column domains */
    	ASSERT_REDUNDANCY((SliceColDim%RepColSize == 0)&&(SliceColDim/RepColSize > 1)&&(ActD(ColDomains) > 1), FullPath);
    	ColsPerColRep =  (-1 * (SliceColDim/RepColSize));
    } else if (RepColSize>=SliceColDim) {
    	ASSERT_REDUNDANCY(RepColSize%SliceColDim == 0, FullPath);
    	ColsPerColRep =  (RepColSize/SliceColDim);
    } else {  //RepColSize must == 0
    	ColsPerColRep = 0;
    	//Guarantee that we don't run Column Rep or Bitrep if we were
    	//silly enough to set RepRowsPerSlice > 0 and ColsPerColRep = 0
    	ExecuteMustCol = FALSE;
    	ExecuteBitRep = FALSE;
    }
    if ((RepRowSize<SliceRowDim) && (RepRowSize)){  /* There are row domains */
    	ASSERT_REDUNDANCY((SliceRowDim%RepRowSize == 0)&&(SliceRowDim%RepRowSize > 1)&&(ActD(RowDomains) > 1), FullPath);
    	RowsPerRowRep =  (-1 * (SliceRowDim/RepRowSize));
    } else if (RepRowSize>=SliceRowDim) {
    	ASSERT_REDUNDANCY(RepRowSize%SliceRowDim == 0, FullPath);
    	RowsPerRowRep =  (RepRowSize/SliceRowDim);
    } else {  //RepRowSize must == 0
    	RowsPerRowRep = 0;
    	//Guarantee that we don't run Column Rep or Bitrep if we were
    	//silly enough to set RepRowsPerSlice > 0 and ColsPerColRep = 0
    	ExecuteMustRow = FALSE;
    	ExecuteBitRep = FALSE;
    }

    /* Check that the total number of repairs and the repair configuration agree */
    ASSERT_REDUNDANCY((NumSlices * (RepRowsPerSlice + RepColsPerSlice) == numarraysolns),FullPath);

    MaxRepairs = ((RowsPerRowRep*RepRowsPerSlice) + (ColsPerColRep*RepColsPerSlice)*4) * NumSlices;
    MaxRepairableFails = ((RepRowsPerSlice * RepRowSize) + (RepColsPerSlice * RepColSize)) * NumSlices;

        /* allocate space for proper number of total solutions per Array */
    /* Initialize them to -1 to indicate unused.                     */
    int16 numsolns = NumSlices * (RepRowsPerSlice + RepColsPerSlice);
    if (numsolns > 0) {
       if ((numsolns != NumArraySolns) || (ArraySolns == NULL)) {
          if (ArraySolns != NULL) delete [] ArraySolns; // add [] - gm 110308
          ArraySolns = new EV_RedunSolnRec[numsolns];
          NumArraySolns = numsolns;
       }
      for (int ii = 0; ii < NumArraySolns; ii++) {
         ArraySolns[ii].Type = EVM_ColSoln;
         ArraySolns[ii].Value = -1;
      }
    }

    // Allocate space for the required number of evS_RedunSlice objects

    if (NumSlices > 0) {
       if (Slices != NULL)
          delete [] Slices; // add [] - gm 110308
       Slices = new evS_RedunSlice[NumSlices];
       int ii = 0;
       for (int xx = 1; xx <= NumXSlices; xx++) {
          for (int yy = 1; yy <= NumYSlices; yy++) {
             Slices[ii++].Config ((SliceRowDim*(yy-1)), ((SliceRowDim*yy)-1), (SliceColDim*(xx-1)),
                                 ((SliceColDim*xx)-1), RepRowsPerSlice, RepColsPerSlice, RowDomains, ColDomains);
          }
       }
    }
    Configured = 1;
    return;
}

boolean evS_VMRedContSite::
CheckForChange () const
{
   if ((TimeStamp >= 0) && (strlen (FullPath) > 0)) {
      struct stat rec;
      if (stat (FullPath, &rec) == 0) {
         if (TimeStamp < rec.st_mtim.tv_sec)
         return TRUE;
      }
   }
   return FALSE;
}
			
int evS_VMRedContSite::
ReadRedunFile(char *name, int32 bmid) {
   if ((name != NULL) && (strlen (name) > 0)) {
      if ((CheckForChange()) || (!Configured)) {
         char buff[sizeof (FullPath)];
         if ((name[0] != '\0') && (name[0] != '/') && (name[0] != '~')) {
            strcpy (buff, EV_CURTP -> GetDir ());
            char *ptr = strrchr (buff, '/');
            if (ptr != NULL) *(ptr + 1) = '\0';
            else  buff[0] = '\0';
            strcat (buff, name);
         }
         else sprintf (buff, "%s", name);
      	
         strcpy (FullPath, buff);
         struct stat rec;
         if (stat (FullPath, &rec) == 0) {
            TimeStamp = rec.st_mtim.tv_sec;
            FILE *redfile = fopen(FullPath,"r");

            char *key,*data;
            int datai,type = 0;
            int Weighting  = 0;

            fgets(buff,512,redfile);
            while (!feof(redfile)) {
               if (strstr(buff,"=")) {
                  key = strtok(buff,"=");
                  data = strtok(NULL,"=");
                  datai = atoi(data);
                  if ((strstr(key,"NumSlices"))) {NumSlices = datai; type++;}
                  if ((strstr(key,"SliceColDim"))) {SliceColDim = datai; type++;}
                  if ((strstr(key,"SliceRowDim"))) {SliceRowDim  = datai; type++;}
                  if ((strstr(key,"RepRowsPerSlice"))) {RepRowsPerSlice = datai; type++;}
                  if ((strstr(key,"RepColsPerSlice"))) {RepColsPerSlice = datai; type++;}
                  if ((strstr(key,"RepRowSize"))) {RepRowSize = datai; type++;}
                  if ((strstr(key,"RepColSize"))) {RepColSize = datai; type++;}
                  if ((strstr(key,"NumArraySolns"))) {NumArraySolns = datai; type++;}
                  if ((strstr(key,"RepRowMod"))) {RepRowMod = datai; type++;}
                  if ((strstr(key,"RepColMod"))) {RepColMod = datai; type++;}
                  if ((strstr(key,"RowDomains"))) {RowDomains = datai; type++;}
                  if ((strstr(key,"ColDomains"))) {ColDomains = datai; type++;}
                  if ((strstr(key,"NumXSlices"))) {NumXSlices = datai; type++;}
                  if ((strstr(key,"NumYSlices"))) {NumYSlices = datai; type++;}
                  if ((strstr(key,"Weight"))) {Weighting = datai; type++;}
                  if ((strstr(key,"EnableCheckAjacency"))) {EnableAdjChk = datai; type++;}
                  if (!type) {
                      printf("WARNING! evS_VMRedContSite::ReadRedFile: ");
                      printf ("Couldn't recognize entry in Redundancy Parameter file\n");
                  }
               }
               fgets(buff,512,redfile);
               type = 0;
            }
            fclose(redfile);

            //Since We're reloading the file, we want to default all FALSE.
            ExecuteMustRow = ExecuteMustCol = ExecuteBitRep = FALSE;

            if (RepRowsPerSlice) ExecuteMustRow = TRUE;
            if (RepColsPerSlice) ExecuteMustCol = TRUE;
            if (RepRowsPerSlice&&RepColsPerSlice) ExecuteBitRep = TRUE;
            TypeOfBitrep = EV_LargestFail;

            if (!ExecuteMustRow && !ExecuteMustCol && !ExecuteBitRep) {
               printf ("ERROR! evS_VMRedContSite::ReadRedFile: ");
               printf ("No Redundancy requested, please check Redundancy Parameter file\n");
               return -1;
            }

            if (Weighting) {
               if (Weighting ==1) TypeOfBitrep = EV_RowOriented;
               else if (Weighting ==2) TypeOfBitrep = EV_ColOriented;
               else {
                  printf ("WARNING! evS_VMRedContSite::ReadRedFile: ");
                  printf ("Valid Weightings include: \n\t0=LargestFail, \n\t2=ColOriented, ");
                  printf ("\n\t2=RowOriented, \n\t Using DEFAULT=LargestFail\n\n ");
               }
            }
	

            /* set the remainder of data members and config the slices */
            Config (NumSlices, SliceColDim, SliceRowDim, RepRowsPerSlice, RepColsPerSlice,  
                    RepRowSize, RepColSize, NumArraySolns, RepRowMod, RepColMod, 
                    NumXSlices, NumYSlices, RowDomains, ColDomains, bmid, EV_Nominal);
            /*Loaded File properly */
            return 1;
         } 
         else {
            fprintf (stdout,  "ERROR: Unable to find %s\n", FullPath);
            return -1;
         }
      }
      ZapSolns();
      for (int kk = 0; kk < NumSlices ; kk++)
         Slices[kk].ZapSolns();
      return 2; //Already Configured
   }
   return -1; //Bad Arguments
}

boolean evS_VMRedContSite::
SetSoln(EV_RedunSolType type, int32 value) {
   int soln = (Largest_assigned () + 1);
   if (soln <  NumArraySolns) {
      ArraySolns[soln].Type = type;
      ArraySolns[soln].Value = value;
      return TRUE;
   }
   return FALSE;
}

boolean evS_VMRedContSite::
SetSoln(int32 soln, EV_RedunSolType type, int32 value) {
   if (soln <  NumArraySolns) {
      ArraySolns[soln].Type = type;
      ArraySolns[soln].Value = value;
      return TRUE;
   }
   return FALSE;
}
	
void evS_VMRedContSite::
GetSoln(int soln, EV_RedunSolType &type, int32 &value) {
   if ( soln <  NumArraySolns) {
      type = ArraySolns[soln].Type;
      value = ArraySolns[soln].Value;
      return;
   }
   return;
}

void evS_VMRedContSite::
ZapSolns() {
   int32 tmp=Largest_assigned();
   for (int ii = 0; ii < tmp; ii++) {
      ArraySolns[ii].Type = EVM_ColSoln;
      ArraySolns[ii].Value = -1;
   }
} 

void evS_VMRedContSite::
ZapSolns(EV_RedunSolType type) {
   /* give me all solns of type */
   int32 tmp=Largest_assigned(type);
   int ii;
   for ( ii = 0; ii < tmp; ii++) {
      if (ArraySolns[ii].Type == type) {
         ArraySolns[ii].Type = EVM_ColSoln;
         ArraySolns[ii].Value = -1;
      }
   }
   /* condense */
   int32 solns = Largest_assigned();
   EV_RedunSolnRec *temp;
   temp = new EV_RedunSolnRec[solns];
   for ( ii = 0; ii < solns; ii++) {
      if (ArraySolns[ii].Type != 0) {
         temp[ii].Type = ArraySolns[ii].Type;
         temp[ii].Value = ArraySolns[ii].Value;
      }
   }
   delete [] ArraySolns; // add [] - gm 110308
   ArraySolns = temp;
   return;
}
		

int evS_VMRedContSite::
Largest_assigned () {
   int32 ret = 0;
   for (int ii = 0; ii < NumArraySolns ; ii++) {
      if (ArraySolns[ii].Value != -1) ret++;
      else return ret;
   }
   return ret;
}
	
int32 evS_VMRedContSite::
Largest_assigned (EV_RedunSolType type) {
   int32 ret = 0;
   for (int ii = 0; ii < NumArraySolns ; ii++) {
      if (ArraySolns[ii].Value != -1) {
         if (ArraySolns[ii].Type == type) ret++;
      } else {
         return ret;
      }
   }
   return ret;
}
	    
int evS_VMRedContSite::
BuildSolutions () {	
   ZapSolns();
   /* note: we've overloaded '=' operator for EV_RedunSolnRec struct */
   int jj=0;
   for (int kk = 0; kk < NumSlices ; kk++)
      for (int ii = 0; ii < Slices[kk].Next_Available(); ii++) {
         if (jj < NumArraySolns ) {
            int value; EV_RedunSolType type;
            Slices[kk].GetSoln(ii, type, value);
            ArraySolns[jj].Type = type;
            ArraySolns[jj++].Value = (type == EVM_RowSoln) ? ((kk*SliceColDim)+value) : ((kk*SliceRowDim)+value);
         }
      }
   return jj;
}
		
boolean evS_VMRedContSite::
redrow_available(int slicenum)  {
   boolean ret = FALSE;
   if (slicenum < NumSlices)
      ret = Slices[slicenum].redrow_available();
   return ret;
}

boolean evS_VMRedContSite::
redcol_available(int slicenum) {
   boolean ret = FALSE;
   if (slicenum < NumSlices)
      ret = Slices[slicenum].redcol_available();
   return ret;
}

int evS_VMRedContSite::
assign_reprow(int slicenum, int rnum)  {  
   if (slicenum < NumSlices)
      return (Slices[slicenum].assign_reprow(rnum));
   return -1;
}

int evS_VMRedContSite::
assign_repcol(int slicenum, int cnum)  {  
   if (slicenum < NumSlices)
      return (Slices[slicenum].assign_repcol(cnum));
   return -1;
}

void evS_VMRedContSite::
SetResult(EV_RepResult result) {
   Result = result;
   ResultSerialNum = EV_CURTP->GetCurSerial();
}

EV_RepResult evS_VMRedContSite::
GetResult() { 
   if (EV_CURTP->GetCurSerial()==ResultSerialNum) 
      return(Result); 
   else 
      return(EV_Nominal);
}

void evS_VMRedContSite::
SetResult(int slicenum, EV_RepResult result) {
   Slices[slicenum].SetResult(result);
}

void evS_VMRedContSite::
GetRedunInfo(int32 &numslices, int32 &slicecoldim, int32 &slicerowdim, 
             int32 &reprowsperslice, int32 &repcolsperslice, int32 &reprowsize, 
             int32 &repcolsize, int32 &reprowmod, int32 &repcolmod, 
             int32 &rowdomains, int32 &coldomains, 
             int32 &colspercolrep, int32 &rowsperrowrep) {

   numslices = NumSlices;
   slicecoldim = SliceColDim;
   slicerowdim = SliceRowDim;
   reprowsperslice = RepRowsPerSlice;
   repcolsperslice = RepColsPerSlice;
   reprowsize = RepRowSize;
   repcolsize = RepColSize;
   reprowmod = RepRowMod;
   repcolmod = RepColMod;
   rowdomains = ActD(RowDomains); 
   coldomains = ActD(ColDomains); 
   colspercolrep = ColsPerColRep;
   rowsperrowrep = RowsPerRowRep;
}

void evS_VMRedContSite::
CheckAdjacency(int32 slicenum, EV_RedunSolType type, int32 &assign, ev_MemCacheData &SliceFails) {
   if (EnableAdjChk) {
      int elemstocheck = (type == EVM_RowSoln) ? RowsPerRowRep:ColsPerColRep;
      Slices[slicenum].CheckAdjacency(elemstocheck,type,assign,SliceFails);
   }
}

void evS_VMRedContSite::
GetSize(int32 slicenum,int32 &xstart,int32 &xstop,int32 &ystart,int32 &ystop) {
   Slices[slicenum].GetSize(xstart,xstop,ystart,ystop);
}

int32 evS_VMRedContSite::
SetMaxRepairs(int32 maxreps) {
   if (maxreps > 0) {
      MaxRepairs = maxreps;
      return MaxRepairs;
   }
   return 0;
}

int32 evS_VMRedContSite::
SetMaxRepableFails(int32 maxrepablefails) {
   if (maxrepablefails > 0) {
      MaxRepairableFails = maxrepablefails;
      return MaxRepairableFails;
   }
   return 0;
}

EV_RepResult evS_VMRedContSite::
DoMustCols(int32 slice, ev_MemCacheData &SliceFails) {

   /* ****************************************** */
   /* ***********   Do Must_Cols   ************* */
   /* ****************************************** */

   /* We Don't do MustCols  with this Array's Redundancy Configuration */
   if (!ExecuteMustCol) return EV_Unknown;

   /* Create an array of fails that we'll use for sorting */
   /* The fails in various insightful ways.               */
   EV_SortFailRec Info[NUMSORT+1];
   int32 numfails;
 

   for (int xx = 0; xx <= (NUMSORT); xx ++) Info[xx].Init();
      numfails = SliceFails.SortFailures(EVM_ColOnly, Info, MaxRepairs+1, RowsPerRowRep*RepRowsPerSlice);
   if (numfails >  MaxRepairs) {
      return EV_NonRepairable;
   } else if (numfails == 0) {
      return EV_Unknown;
   } else if (numfails < 0) {
      return EV_Error;
   } else {
      /* sort Info by ascending addresses */
      qsort (Info, NUMSORT, sizeof (EV_SortFailRec),  evSortAscendingAddr);

      /* set the first column up for sure  assignment */
      int assign = (-1);
      int ii=-1, still_repable = 1;

      while ((++ii < numfails) && (still_repable)) {
         if ((Info[ii].F.Elem > (assign + (ColsPerColRep-1)))||(assign <0)) {
            assign = (((Info[ii].F.Elem)/RepColMod) * RepColMod);
            CheckAdjacency(slice, EVM_ColSoln, assign, SliceFails);
            if (assign_repcol(slice,assign) > -1)
               for (int jj = assign; jj < (assign + ColsPerColRep); jj++)
                  SliceFails.RemoveFails(EV_YAddress, jj);
            else still_repable = 0;
         } /*if Info*/
      } /*while*/

      if (still_repable) return EV_Repairable;
      else return EV_NonRepairable;
   } /* if (numfails)*/
}

EV_RepResult evS_VMRedContSite::
DoMustRows(int32 slice, ev_MemCacheData &SliceFails) {

   /* ****************************************** */
   /* ***********   Do Must_Rows   ************* */
   /* ****************************************** */

   /* We Don't do MustRows  with this Array's Redundancy Configuration */
   if (!ExecuteMustRow) return EV_Unknown;

   /* Create an array of fails that we'll use for sorting */
   /* The fails in various insightful ways.               */
   EV_SortFailRec Info[NUMSORT+1];
   int32 numfails;

   for (int xx = 0; xx <= (NUMSORT); xx ++) Info[xx].Init();
      numfails = SliceFails.SortFailures(EVM_RowOnly,Info,(MaxRepairs+1),ColsPerColRep*RepColsPerSlice);
   if (numfails >  MaxRepairs) {
      return EV_NonRepairable;
   } else if (numfails == 0) {
      return EV_Unknown;
   } else if (numfails < 0) {
      return EV_Error;
   } else {

      /* sort Info by ascending addresses */
      qsort (Info, MaxRepairs+1, sizeof (EV_SortFailRec), evSortAscendingAddr);

      /* set the first row up for sure  assignment */
      /* the first time through the while loop     */
      int32 assign = (-1);
      int32 ii=-1, still_repable = 1;

      while ((++ii < numfails) && (still_repable)) {
         if ((Info[ii].F.Elem > (assign + (RowsPerRowRep-1)))||(assign <0)) {
            assign = (((Info[ii].F.Elem)/RepRowMod) * RepRowMod);
            CheckAdjacency(slice, EVM_RowSoln, assign, SliceFails);
            if (assign_reprow(slice,assign) > -1)
               for (int jj = assign; jj < (assign + RowsPerRowRep); jj++)
                  SliceFails.RemoveFails(EV_XAddress, jj);
            else still_repable = 0;
         } /*if Info*/
      } /*while*/

      if (still_repable) return EV_Repairable;
      else return EV_NonRepairable;
   } /* if (numfails)*/
}

void evS_VMRedContSite::
CondenseByMod(void *Info, int32 numrecs) {

   evS_SortFailRec * Source = ((evS_SortFailRec *)Info);
   int32 size = NUMSORT+1;
   evS_SortFailRec * Target = new evS_SortFailRec[size];

   int32 ii;
   for (ii = 0; ii < size ; ii++)
      Target[ii].Init();

   Target[0] = Source[0];

   int32 newrecs = 0;
   for ( ii = 0 ; ii < numrecs; ii++) {

      int Mod = (Source[ii].C.Type == EV_XAddress) ? RepRowMod : RepColMod;
      int PerRep = (Source[ii].C.Type == EV_XAddress) ? RowsPerRowRep : ColsPerColRep;

      if (Source[ii].C.Type == Target[newrecs].C.Type) {
         if (Source[ii].C.Elem/PerRep != Target[newrecs].C.Elem/PerRep)
            Target[++newrecs] = Source[ii];
      }
      else {
         Target[++newrecs] = Source[ii];
      }
      Target[newrecs].C.Elem = ((Target[newrecs].C.Elem/Mod)*Mod);
      Target[newrecs].C.NFails += Source[ii].C.NFails;

   }

   qsort (Target, NUMSORT, sizeof (evS_SortFailRec),  evSortDescendingSize);

   for ( ii = 0; ii < size ; ii++) {
      Source[ii] = Target[ii];
      Source[ii].C.NFails = Target[ii].C.NFails;
   }

   delete Target;
   Target = NULL;

}


/* Without reptype arg, use TypeOfBitrep slected in */
/* the Redundancy config File Or defaulted    */
EV_RepResult evS_VMRedContSite::
DoBitRep(int32 slice, ev_MemCacheData &SliceFails) {
   return DoBitRep(slice, SliceFails, TypeOfBitrep);
}

EV_RepResult evS_VMRedContSite::
DoBitRep(int32 slice, ev_MemCacheData &SliceFails, EV_BitRepType reptype) {

   /* ****************************************** */
   /* ***********   Do Bit_rep     ************* */
   /* ****************************************** */

   /* We Don't do bitrep with this Array's Redundancy Configuration */
   if (!ExecuteBitRep) return EV_Unknown;

   /* Create an array of fails that we'll use for sorting */
   /* The fails in various insightful ways.               */
   EV_SortFailRec Info[NUMSORT+1];
   int32 numfails;

   for (int xx = 0; xx <= (NUMSORT); xx ++) Info[xx].Init();

   switch(reptype) {
      case EV_ColOriented :
           numfails = SliceFails.SortFailures(EVM_ColThenRow,Info,(MaxRepairs+1), 0);
           break;
      case EV_RowOriented :
           numfails = SliceFails.SortFailures(EVM_RowThenCol,Info,(MaxRepairs+1), 0);
           break;
      case EV_LargestFail :
           numfails = SliceFails.SortFailures(EVM_MostFails,Info,(MaxRepairs+1), 0);
           break;
      default :
           printf("DoBitRep: Error, Bitrep Type not recognized in call to Bitrep()\n");
           return EV_Error;
   }

   if (numfails == 0) {
      return EV_Unknown;
   } else if (numfails < 0) {
      return EV_Error;
   }
   else {

      int32 LoopCount = 1;
      int32 still_repable = 1;
      int32 assign = (-1);

      while ((numfails) && (still_repable) && (LoopCount <99)) {

        // CondenseByMod((void *)Info, numfails);
        // qsort (Info, NUMSORT, sizeof (EV_SortFailRec),  evSortAscendingCategory);

        /* ************************************************************** */
        /*The quality of this redundancy algo is only as good as the sort */
        /*routines (since we assign off the top of the list).  That's why */
        /*There are multiple sort routines.                               */
        /* ************************************************************** */
        /*If the largest fail is an Xoriented fail, try to repair it with */
        /*a RepRow first.  If this isn't possible, try to repair each bit */
        /*in the row with a ColRep.  If this isn't possible bug out.      */
        /* ************************************************************** */
        if (Info[0].F.Type == EV_XAddress) {
           assign = (((Info[0].F.Elem)/RepRowMod) * RepRowMod);
           CheckAdjacency(slice, EVM_RowSoln, assign, SliceFails);
           if (assign_reprow(slice, assign) > -1) {
              for (int jj = assign; jj < (assign + RowsPerRowRep); jj++)
                 SliceFails.RemoveFails(EV_XAddress, jj);
           }
           else {
             /* Compensate for the Condense above */
             ev_MemCacheElement *Element;
             for (int ii = 0; ii < (RepRowMod); ii++) {
                Element = SliceFails.GetElement(EV_XAddress,Info[0].F.Elem+ii);
                if (Element->NumFails()) break;
             }
             if (!(Element->NumFails())) { /* should never get here */
                printf("TIRedundancySupport.cxx: ERROR Bitrep() couldn't\n \
                       find any Row Elements from %d to %d with any fails\n",
                       Info[0].F.Elem, (Info[0].F.Elem+RepRowMod-1));
                return EV_Error;
             }

             int32 numwords = Element->NumWords();
             unsigned32 data = 0;

             for (int jj = 0; (jj < numwords) && (still_repable); jj++)
                if (data = Element->GetWord(jj))  {
                   for (int zz = 0; (zz < 32) && (still_repable); zz++)
                      if (data & (0x80000000 >> zz)) {
                         assign = ((((jj*32)+zz)/RepColMod) * RepColMod);
                         CheckAdjacency(slice, EVM_ColSoln, assign, SliceFails);
                         if (assign_repcol(slice, assign) > -1)
                            for (int kk = assign; kk < (assign + ColsPerColRep); kk++) {
                               data &= (0x80000000 >> (kk%32));
                               SliceFails.RemoveFails(EV_YAddress, kk);
                            }
                         else still_repable = 0;
                      } /* if zz */
                } /* if data */
           }  
             
           /* ************************************************************** */
           /*If the largest fail is an Yoriented fail, try to repair it with */
           /*a RepCol first.  If this isn't possible, try to repair each bit */
           /*in the col with a RowRep.  If this isn't possible bug out.      */
           /* ************************************************************** */
        } 
        else if (Info[0].F.Type == EV_YAddress) {
           assign = (((Info[0].F.Elem)/RepColMod) * RepColMod);
           CheckAdjacency(slice, EVM_ColSoln, assign, SliceFails);
           if (assign_repcol(slice, assign) > -1) {
              for (int jj = assign; jj < (assign + ColsPerColRep); jj++)
                 SliceFails.RemoveFails(EV_YAddress, jj);
           }
           else {
              /* Compensate for the Condense above */
              ev_MemCacheElement *Element;
              for (int ii = 0; ii < (RepColMod); ii++) {
                 Element = SliceFails.GetElement(EV_YAddress,Info[0].F.Elem+ii);
                 if (Element->NumFails()) break;
              }
              if (!(Element->NumFails())) { /* should never get here */
                 printf("TIRedundancySupport.cxx: ERROR Bitrep() couldn't\n \
                        find any Row Elements from %d to %d with any fails\n",
                        Info[0].F.Elem, (Info[0].F.Elem+RepColMod-1));
                 return EV_Error;
              }

              int32 numwords = Element->NumWords();
              unsigned32 data = 0;
              for (int jj = 0; (jj < numwords) && (still_repable); jj++)
                 if (data = Element->GetWord(jj))  {
                    for (int zz = 0; (zz < 32) && (still_repable); zz++)
                       if (data & (0x80000000 >> zz)) {
                          assign = ((((jj*32)+zz)/RepRowMod) * RepRowMod);
                          CheckAdjacency(slice, EVM_RowSoln, assign, SliceFails);
                          if (assign_reprow(slice, assign) > -1)
                             for (int kk = assign; kk < (assign + RowsPerRowRep); kk++) {
                                data &= (0x80000000 >> (kk%32));
                                SliceFails.RemoveFails(EV_XAddress, kk);
                             }
                          else still_repable = 0;
                       } /* if zz */
                 } /* if data */
           }
        }
        else {  /* Not XorY oriented fail - Shouldn't happen */
           still_repable = 0;
           printf("Bitrep: Sortfails returned a Fail which was not classified as a Row or Column\n");
           return EV_Error;
        }

        /* RemoveFails above may have affected our sort. need to re-sort */
        for (int ll = 0; ll <= (NUMSORT); ll ++) Info[ll].Init();
        switch(reptype) {
           case EV_ColOriented :
              numfails = SliceFails.SortFailures(EVM_ColThenRow,Info,(MaxRepairs+1), 0);
              break;
           case EV_RowOriented :
              numfails = SliceFails.SortFailures(EVM_RowThenCol,Info,(MaxRepairs+1), 0);
              break;
           case EV_LargestFail :
              numfails = SliceFails.SortFailures(EVM_MostFails,Info,(MaxRepairs+1), 0);
              break;
           default :
              printf("DoBitRep: Error, Bitrep Type not recognized in call to Bitrep()\n");
              return EV_Error;
        }
        LoopCount++;
      } /*while*/

      if (LoopCount > 98) {
         printf("TIRedundancySupport.cxx: ERROR Bitrep() timed out after 99 iterations\n");
         return EV_Error;
      }

      if (still_repable) return EV_Repairable;
      else return EV_NonRepairable;
   } /* if (numfails)*/
}


/*******************************************************************************/
evS_VMRedContArray::
evS_VMRedContArray () : Arr (0, 8)
{ }

evS_VMRedContArray::
evS_VMRedContArray (const evS_VMRedContArray &other) : Arr (0, 8)
{
   int num = other.Arr.LargestDefined () + 1;
   /* get a pointer to the array of pointers... */
   evS_VMRedContSite **ovmr = (evS_VMRedContSite **) other.Arr.GetArray ();
   evS_VMRedContSite **vmr = (evS_VMRedContSite **) Arr.GetArray ();
   /* Make sure 'copy_to' Array is large enough */
   Arr.PreSize (num);
   /* Allocate new evS_VMRedContSite(s) on the heap and copy */
   /* valid evS_VMRedContSite(s) from other*/
   for (int ii = 0; ii < num; ii++) {
      if (ovmr[ii] != NULL)
        vmr[ii] = new evS_VMRedContSite (*(ovmr[ii]));
   }
}

evS_VMRedContArray::
~evS_VMRedContArray ()
{
   int num = Arr.LargestDefined () + 1;
   /* get a pointer to the array of pointers... */
   evS_VMRedContSite **vmr = (evS_VMRedContSite **) Arr.GetArray ();
   /* free valid evS_VMRedContSite(s) from heap and NULL the pointer */
   for (int ii = 0; ii < num; ii++) {
      if (vmr[ii] != NULL) {
        delete (vmr[ii]);
        vmr[ii] = NULL;
      }
   }
}

evS_VMRedContArray &evS_VMRedContArray::
operator = (const evS_VMRedContArray &other)
{   
   /* Same as copy constructor, except set array of pointers to DefaultValue (NULL) first */
   Arr.Zap();
   int num = other.Arr.LargestDefined () + 1;
   evS_VMRedContSite **ovmr = (evS_VMRedContSite **) other.Arr.GetArray ();
   evS_VMRedContSite **vmr = (evS_VMRedContSite **) Arr.GetArray ();
   Arr.PreSize (num);
   for (int ii = 0; ii < num; ii++) {
      if (ovmr[ii] != NULL)
        vmr[ii] = new evS_VMRedContSite (*(ovmr[ii]));
   }
   return *this;
}

evS_VMRedContSite &evS_VMRedContArray::
operator [] (int site)
{   
   /*return pointer to evS_VMRedContSite pointed to by memoryarray.  Create it if needed.*/
   Arr.PreSize (site);
   evS_VMRedContSite **vmr = (evS_VMRedContSite **) Arr.GetArray ();
   if (vmr[site] == NULL)
     vmr[site] = new evS_VMRedContSite ();
   return *(vmr[site]);
}

/*******************************************************************************/

	
evS_RedundancyContainer::
evS_RedundancyContainer () : Arr (0, 8)
{ }

evS_RedundancyContainer::
evS_RedundancyContainer (const evS_RedundancyContainer &other) : Arr (0, 8)
{
   int num = other.Arr.LargestDefined () + 1;
   /* get a pointer to the array of pointers... */
   evS_VMRedContArray **ovmr = (evS_VMRedContArray **) other.Arr.GetArray ();
   evS_VMRedContArray **vmr = (evS_VMRedContArray **) Arr.GetArray ();
   /* Make sure 'copy_to' Array is large enough */
   Arr.PreSize (num);
   /* Allocate new evS_VMRedContArray(s) on the heap and copy */
   /* valid evS_VMRedContArray(s) from other*/
   for (int ii = 0; ii < num; ii++) {
      if (ovmr[ii] != NULL)
        vmr[ii] = new evS_VMRedContArray (*(ovmr[ii]));
   }
}

evS_RedundancyContainer::
~evS_RedundancyContainer ()
{
   int num = Arr.LargestDefined () + 1;
   /* get a pointer to the array of pointers... */
   evS_VMRedContArray **vmr = (evS_VMRedContArray **) Arr.GetArray ();
   /* free valid evS_VMRedContArray(s) from heap and NULL the pointer */
   for (int ii = 0; ii < num; ii++) {
      if (vmr[ii] != NULL) {
        delete (vmr[ii]);
        vmr[ii] = NULL;
     }
   }
}

evS_RedundancyContainer &evS_RedundancyContainer::
operator = (const evS_RedundancyContainer &other)
{   
   /* Same as copy constructor, except set array of pointers to DefaultValue (NULL) first */
   Arr.Zap ();
   int num = other.Arr.LargestDefined () + 1;
   evS_VMRedContArray **ovmr = (evS_VMRedContArray **) other.Arr.GetArray ();
   evS_VMRedContArray **vmr = (evS_VMRedContArray **) Arr.GetArray ();
   Arr.PreSize (num);
   for (int ii = 0; ii < num; ii++) {
      if (ovmr[ii] != NULL)
        vmr[ii] = new evS_VMRedContArray (*(ovmr[ii]));
   }
   return *this;
}

int32 evS_RedundancyContainer::
LargestDefined()
{
   return Arr.LargestDefined () + 1;
}

evS_VMRedContArray &evS_RedundancyContainer::
operator [] (int memoryarray)
{   
   /*return pointer to evS_VMRedContArray pointed to by index.  Create it if needed.*/
   Arr.PreSize (memoryarray);
   evS_VMRedContArray **vmr = (evS_VMRedContArray **) Arr.GetArray ();
   if (vmr[memoryarray] == NULL)
      vmr[memoryarray] = new evS_VMRedContArray ();
   return *(vmr[memoryarray]);
}



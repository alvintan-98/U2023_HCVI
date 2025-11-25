/***********************************************************************
                        SCCS    INFO                                 

        MODULE          : TIMbistDataND.cxx                
        VERSION NO.     : 1.17
        FILE CREATED    : 11/29/12 14:31:36
        PREVIOUS DELTA  : 11/15/12 14:15:52
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIMbistDataND.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIMbistDataND.cxx                ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     10/06/04    First release of TIMbistDataND       ***/
/***  dvo   1.2     12/09/04    Loop int changes for R11 compatible  ***/
/***  hho   1.3     12/13/04    Remove the break from loop in the    ***/
/***                            Process function when the Data array ***/
/***                            contains zero fail word and add the  ***/
/***                            print statement to the dataviewer    ***/
/***                            warning there is zero fail word in   ***/
/***                            the data array.                      ***/
/***  hho   1.4     11/21/05    Fix SPR105031: Bitmap accummulation. ***/
/***  hho   1.5     11/22/05    Update to support the bit slicing.   ***/
/***  med   1.6     02/06/06    Fixed bug related to bit slicing     ***/
/***                            on Q bus values greater than 32.     ***/
/***  med   1.7     09/26/06    Opened M bus to 32 bits. Fixed way   ***/
/***                            that non recognized tokens work.     ***/
/***  hho   1.8     03/21/07    Remove the local func. StuffBitMap & ***/
/***                            use the enVision StuffBitMap etic.   ***/
/***  hho   1.9     09/08/08    Increase QSlot limitation from       ***/
/***                            256 to 1024.                         ***/
/***  hho   1.10    03/26/09    Add TWPDLBitmap function to send     ***/
/***                            FailBMArray name and # of fails.     ***/
/***                            Add #define DEBUG variable.          ***/
/***                            Add #include of TWPDLGlobals.hxx &   ***/
/***                            TWPDLexterns.hxx.                    ***/
/***                            Change do_print type in SetFormat    ***/
/***                            and Alloc funcs.from boolean to int. ***/
/***                            In Alloc func. replace variable      ***/
/***                            ExtDlog with DEBUG.                  ***/
/***                            Turn on/off the dataviewer print of  ***/
/***                            memory info in the SetFormat func    ***/
/***                            using the DEBUG value.               ***/
/***  hho   1.11    03/26/09    Update TWPDLBitmap func. to remove   ***/
/***                            FailBMArray name.                    ***/
/***  lwx   1.12    03/31/09    Add MemAddrStart & MemAddrEnd in     ***/
/***                            Process func. to enable logging of   ***/
/***                            memories with the same               ***/
/***                            DataFilterMemNum.                    ***/
/***  lwx   1.13    04/01/09    Correction in Process function:      ***/
/***                            MemAddrStart < MemAddrEnd            ***/
/***  hho   1.14    04/23/09    Print GoodData, MemAddrStart,        ***/
/***                            MemAddrEnd only when DEBUG is set.   ***/
/***  lwx   1.15    02/09/10    Remove GoodData, MemAddrStart,       ***/
/***                            MemAddrEnd printout.                 ***/
/***                            Add PBIST's Address Combined RGS/RDS ***/
/***                            memories support.                    ***/
/***  lwx   1.16    11/14/12    Print "Start execute",               ***/ 
/***                            "EV_BitMapContainer created" and     ***/
/***                            "evMBistUnpack Alloc called" only if ***/
/***                            DEBUG is set.                        ***/
/***********************************************************************/

// ****************************************************************************
// * This program is developed by Siva Paramanandam, LTX software engineer
// *
// * This routine is supported by enVision R14.1.X OS and later
// * Module : TIMbistDataND.cxx
// * Purpose: Source file for TIMbistDataND
// * TESTER MODEL: LTX FUSION VX250 / VX3 / VX4 / EX
// *   
// * Revision History:
// * HongHo     10/06/04       First release of TIMbistDataND 
// * HongHo     12/09/04       Loop int changes for R11 compatible
// * HongHo     12/13/04       Remove the break from loop in the Process function 
// *                           when the Data array contains zero fail word and add 
// *                           the print statement to the dataviewer warning there 
// *                           is zero fail word in the data array.
// * HongHo     11/21/05       Add local function StuffBitMap to temporarily fix 
// *                           the Bitmap accumulation issue. The StuffBitMap
// *                           function will be in R14.1 OS release.  The 
// *                           StuffBitMap function will be removed from this file
// *                           When R14.1 OS is released WW.
// * HongHo     11/22/05       Update to support the bit slicing. 
// * MarkDeome  02/06/06       Fixed bug related to bit slicing on Q bus values  
// *                           greater than 32.
// * MarkDeome  09/26/06       Opened M bus to 32 bits. Fixed way that non   
// *                           recognized tokens work.
// * HongHo     03/21/07       Remove the local func. StuffBitMap &
// *                           use the enVision StuffBitMap etic.
// * HongHo     09/08/08       Increase QSlot limitation from 256 to 1024.
// * HongHo     09/08/08       Increase QSlot limitation from 256 to 1024.
// * HongHo     03/26/09       Add TWPDLBitmap function to send FailBMArray name 
// *                           and # of fails.
// *                           Add #define DEBUG variable.
// *                           Add #include of TWPDLGlobals.hxx & TWPDLexterns.hxx.
// *                           Change do_print type in SetFormat
// *                           and Alloc funcs.from boolean to int.
// *                           In Alloc func. replace variable ExtDlog with DEBUG.
// *                           Turn on/off the dataviewer print of memory info 
// *                           in the SetFormat func using the DEBUG value.
// *                           Update TWPDLBitmap func. to remove FailBMArray name.
// * L.Wilcox   03/31/09       Add MemAddrStart & MemAddrEnd in Process func. to
// *                           enable logging of memories with the same DataFilterMemNum.
// * L.Wilcox   04/01/09       Correction in Process function: MemAddrStart < MemAddrEnd.
// * HongHo     04/23/09       Print GoodData, MemAddrStart, MemAddrEnd only when DEBUG is set.  
// * L.Wilcox   02/09/10       Remove GoodData, MemAddrStart, MemAddrEnd printout.
// *                           Add PBIST's Address Combined RGS/RDS memories support.
// * L.Wilcox   11/14/12       Print "Start execute", "EV_BitMapContainer created" and    
// *                           "evMBistUnpack Alloc called" only if DEBUG is set.
// ****************************************************************************


#include "TIMbistDataND.hxx"
#include "TIMbistDataND.mid"
#include <MemoryBitMap.hxx>
#include <evc_RunTime.hxx>
#include <RunTimeData.hxx>
#include <PSeq.hxx>
#include "TWPDLGlobals.hxx"
#include "TWPDLexterns.hxx"

#define MAX_ADDR_OFFSET 16
#define IN_BITS_DATA_MASK 0xffffffff
#define DEBUG 0
/******************************************************************************/

static ev_MBistCache *MBCache = NULL;				/* Global cache variable */

static ev_MBistCache &GetCache () {
    if (MBCache == NULL)
	MBCache = new ev_MBistCache ();
    return *MBCache;
}

boolean TWPDLBitmap (EV_BitMapContainer &BMC, int NumFails, int site) {

 const char *BMName = EV_NS (BMC.GetName());
 char ArrayNameVar[50] = "";

 sprintf(ArrayNameVar, "%s", BMName);  

 int rowindexoffset = (int) lastTWDataType;     /* Number of TWDataTypes in list, will point to row numbers of "OK" values */
 evc_Log ControlLog (TWPDLControlName, TRUE);   /* get a pointer to the control record             */
 TWPDLControlData = &ControlLog;
 evc_Log Log (TWPDLRecordName, TRUE);           /* get a pointer to the data record                */
 TWPDLData = &Log;

 //Log Testware Data
 if (TWPDLData->GetMaxColumnIndex() >= evLogDataValue) {  /* If columns are built, record is ready for use */
    if (atoi(EV_NS(TWPDLControlData->GetValue(evLogDataValue, TWMinimumData+rowindexoffset, site))) == 1) { /* OK to log */
      const char *Units = NULL; int N = 0;
      boolean r[32]; 
     
      r[N++] = LogData(TWPDLData, ArrayNameVar, NumFails, TWMinimumData, Units, site);
      
    } // end if
 } // end if 

 return TRUE;
 
}  // end TWPDLBitmap    

static boolean ev_FromExec = FALSE;

//------------------------------------------------------------------------------
ev_multi_int32 TIMbistDataND::Execute (void) {
    int earlyT; 
    ev_FromExec = TRUE;
    if (ParamCheck () == FALSE)
      return PARAM_FAIL;
    if (DEBUG)  
      cout<<"start execute\n";
    
    ev_multi_int32 status = PASS;
    EV_BitMapContainer *BMC = (EV_BitMapContainer *) Bitmap;
    if (DEBUG)
      cout<<"EV_BitMapContainer created\n";
    int BMId = BMC -> MemoryId ();
    boolean ExtDlog = EV_CURTP->GetExtendedDlog();
    int NumFails = 0;
    if (DEBUG)
      cout<<"ev_MBistUnpack Alloc called\n";
    
    ev_MBistUnpack *MBist = GetCache ().Alloc (BMId, DataFilterFormat, IN_BITS_DATA_MASK, DEBUG);
    if (MBist != NULL) {
        if (MBist -> Ready (*BMC, MemoryDesc, AccumRslt)) {  //build bitmap happens here - don't do in new code
         //if no MaxFailToLog arg passed, use total bits in memory
         if ((MaxFailToLog == TR_NO_INT) || (MaxFailToLog < 0)) 
             MaxFailToLog = BMC-> GetDescriptor() -> GetTotalFails ();
	     ev_ArrayId *data_array = ev_ArrayId::Translate (BistData);
	     int len = (data_array != NULL) ? data_array -> GetNumPoints () : 0;
	     ev_SiteIterator Iter (EV_CURTP -> GetActiveSites ());

	     for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {

	        ev_ArrayInt *data = (data_array != NULL) ? data_array -> GetIntArray (site) : NULL;
	        NumFails = MBist -> Process (*BMC, site, data, len, DataFilterMemNum,
                           MaxFailToLog, Timeout, XAddrOffset, YAddrOffset, ExtDlog, earlyT,
                           MemAddrStart, MemAddrEnd);
	        if (NumFails > 0) {
	            status[site] = FAIL;
	            if (TWDatalog) TWPDLBitmap (*BMC, NumFails, site);
	        }
	        if (earlyT == EVMD_TerminateByFails)
	            BMC->SetTermStatus(site, EVMD_TerminateByFails);
	        if (earlyT == EVMD_TerminateByTimeout)
	            BMC->SetTermStatus(site, EVMD_TerminateByTimeout);
	     }
         
	     MBist -> Finish (*BMC);
	  }
    }
    return status;
} 

/* ***************************************************************************** */

void TIMbistDataND:: StartUp (void)
{ } 

/* ***************************************************************************** */

boolean TIMbistDataND::ParamCheck (void) {
    boolean status = TRUE;
    if (Bitmap == NULL) {
	  if (ev_FromExec)
	    fprintf (stdout, "%30s - Row %3d : Bitmap field not specified. Unable to execute\n",
                     EV_NS (evc_RunTime::GetMicroFlowName ()), evc_RunTime::GetActiveMicroFlowRow () + 1);
	  else
            EVm_error ("Bitmap field must be specified.", __FILE__, __LINE__);
	  status = FALSE;
    }
    if ( DataFilterFormat == NULL) {
	  if (ev_FromExec)
	    fprintf (stdout, "%30s - Row %3d : Formatting string not specified. Unable to execute\n",
                     EV_NS (evc_RunTime::GetMicroFlowName ()), evc_RunTime::GetActiveMicroFlowRow () + 1);
	  else
	    EVm_error ("Formatting string must be specified.", __FILE__, __LINE__);
	
	  status = FALSE;
    }

    if ( (XAddrOffset == TR_NO_INT) || (XAddrOffset < 0) ) XAddrOffset = 0;
    if ( XAddrOffset > MAX_ADDR_OFFSET ) {
      if (ev_FromExec)
        fprintf (stdout, "%30s - Row %3d : XAddrOffset should be less than %d\n",
                 EV_NS (evc_RunTime::GetMicroFlowName ()), evc_RunTime::GetActiveMicroFlowRow () + 1, MAX_ADDR_OFFSET);
      else
        EVm_error ("XAddrOffset invalid.", __FILE__, __LINE__);
      status = FALSE;
    }

    if ( (YAddrOffset == TR_NO_INT) || (YAddrOffset < 0) )  YAddrOffset = 0;
    if ( YAddrOffset > MAX_ADDR_OFFSET ) {
      if (ev_FromExec)
        fprintf (stdout, "%30s - Row %3d : YAddrOffset should be less than %d\n",
                 EV_NS (evc_RunTime::GetMicroFlowName ()), evc_RunTime::GetActiveMicroFlowRow () + 1, MAX_ADDR_OFFSET);
      else
        EVm_error ("YAddrOffset invalid.", __FILE__, __LINE__);
      status = FALSE;
    }

    ev_FromExec = FALSE;
    return status;
}

/* ***************************************************************************** */

void TIMbistDataND:: Reset( void )
{ } 

/* ***************************************************************************** */

const char* TIMbistDataND:: CompileDate (void)
{
   return( __DATE__ " " __TIME__ );
} 

/* ***************************************************************************** */
/* ev_MBistCache class */

ev_MBistCache::
ev_MBistCache () : List ()
{ }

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
Alloc (int memid, const char *str, int data_mask, int do_print)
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
          cout<<"SetFormat\n";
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

#define FTokens  " |'`\n\r\t/:,"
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
    {	'X',	'x',	XSLOT*16,	16,	  XSLOT,	1	},
    {	'Y',	'y',	YSLOT*16,	16,	  YSLOT,	1	},
    {	'D',	'd',	DSLOT*16,	8,	  DSLOT,	1	},
    {	'Q',	'q',	QSLOT*16,   1024, QSLOT,    1	},
    {	'N',	'n',	QSLOT*16-1,	1,	  -1,	    16	},
    {	'M',	'm',	MSLOT*16,	32,	  MSLOT,	1	}
};

struct ev_CmdInfo {
   int16 InWNum;	/* Input Word Number */
   int16 InShift;	/* Right shift  */
   int16 OutShift;	/* Left shift  */
   unsigned32 Mask;	/* ANDing mask */
   int16 OutWNum;	/* Output Word Number */
};

#define EV_CMD_INFO_SIZE	(sizeof (ev_CmdInfo) / sizeof (int))


void ev_MBistUnpack::
SetFormat (const char *str, int data_mask, int do_print)
{
    do_print = 1;
    
    int ii;
    if (str != NULL) {
	  Zap ();
	  strcpy (Format, str);
          int NA_index = 0;
          for (ii = 0; ii < EV_DIM (ev_BitInfo); ii++)
            if (ev_BitInfo[ii].Upper == 'N')
              NA_index = ii;
							/* Parse the string */
	  int BitNums[1024];
	  int OutWords[1024];
	  int BitCounts[EV_DIM (ev_BitInfo)] = { 0, 0, 0, 0, 0, 0 };
	  int BitHighest[EV_DIM (ev_BitInfo)] = { 0, 0, 0, 0, 0, 0 };
	  int NMems = 0;
	  Mask = data_mask;
	  char buff[sizeof (Format)];
	  strcpy (buff, str);
	  char *tok = strtok (buff, FTokens); //Split the FormatString into n Elements

	  while (tok != NULL) {  //for all the elements
	    boolean Found = FALSE;
	    for (ii = 0; ii < EV_DIM (ev_BitInfo); ii++) {  //for each supported element type, X, Y, Q etc.
		  if ((tok[0] == ev_BitInfo[ii].Upper) || (tok[0] == ev_BitInfo[ii].Lower)) { //If element is of a type supported.
		    if (ev_BitInfo[ii].BitSize > 1) { //If element is not NA. 
		      int bnum = atoi (&tok[1]); //get bitnumber of element
		      if ((bnum >= 0) && (bnum < ev_BitInfo[ii].BitSize)) { //each bus can only be so wide. 
			    OutWords[NBits] = ev_BitInfo[ii].WordNum + (bnum >> 5); //store the WordNum for this element. Remember, only Q has bnum > 32
			    BitNums[NBits++] = bnum & 0xFF; //store the BitNum for this element. NBits counts valid elments. Q goes up to 0xFF
			    BitCounts[ii]++;  //tracks number of valid elemets of each type
			    if (ev_BitInfo[ii].WordNum < 0)
			       NMems++;      //tracks number of valid MemNum elements
			    else if (bnum > BitHighest[ii])
			       BitHighest[ii] = bnum; //tracks the highest valued element for each element type
			    Found = TRUE;
			  }
			  else {
			    fprintf (stdout, "%30s - Row %3d : Invalid token in DataFilterFormat: %s should be between %c%d and %c%d.\n",
			             EV_NS (evc_RunTime::GetMicroFlowName ()), evc_RunTime::GetActiveMicroFlowRow () + 1, 
			             EV_NS(tok), tok[0], 0, tok[0], ev_BitInfo[ii].BitSize - 1);
			    OutWords[NBits] = -2; //WordNum = -1 for MemNumber type.  -2 for NA type.
			    BitNums[NBits++] = 0; //BitNum = 0 for NA type.
			    BitCounts[NA_index]++;      //Log another NA type element
			    Found = TRUE;
			  }
		    }
		    else { //if element is NA
			  OutWords[NBits] = -2; //WordNum = -1 for MemNumber type.  -2 for NA type.
			  BitNums[NBits++] = 0; //BitNum = 0 for NA type.
			  BitCounts[ii]++;      //Log another NA type element
			  Found = TRUE;
		    }
		  }
	    }
	    if (Found == FALSE) {	/* non recognized bit, put out warning and make it a NA */
		  fprintf (stdout, "%30s - Row %3d : Invalid token in DataFilterFormat: %s.\n",
		           EV_NS (evc_RunTime::GetMicroFlowName ()), evc_RunTime::GetActiveMicroFlowRow () + 1, EV_NS(tok));
		  OutWords[NBits] = -2; //WordNum = -1 for MemNumber type.  -2 for NA type.
		  BitNums[NBits++] = 0; //BitNum = 0 for NA type.
		  BitCounts[NA_index]++;      //Log another NA type element
	    }
	    tok = strtok (NULL, FTokens); //Get the next element
	  } //process all elements in Format String

	  int InBitsPer = 0;
	  int RealBits[32];
	  for (ii = 31; ii >= 0; ii--)
	    if (Mask & (1 << ii))   //InBitsPer = number of valid bits per word of data
		  RealBits[InBitsPer++] = ii;

	  if ((NBits > 0) && (InBitsPer > 0)) { //Configure the ev_MBistUnpack object 
	    int InNBits = ((32 - InBitsPer) * ((NBits + InBitsPer - 1) / InBitsPer)) + NBits; //Number of total bits per frame 
	    NMod32Bits = (InNBits + 31) & 0xFFFe0; //round up to even number of bits (IE divisible by 32)
	    NWords = NMod32Bits >> 5; //Number of words
	    NumQ = (BitHighest[QSLOT] >> 5) + 1; //Number of Q words
	    NumData = (BitCounts[QSLOT] > 0) ? BitCounts[QSLOT] : (1 << BitCounts[DSLOT]);
							/* Work through the bits and build the functions */
	    Cmds.PreSize (NMod32Bits * EV_CMD_INFO_SIZE);
	    ev_CmdInfo *cmds = (ev_CmdInfo *) Cmds.GetArray ();
	    MemCmds.PreSize (NMems * EV_CMD_INFO_SIZE);
	    ev_CmdInfo *mem_cmds = (ev_CmdInfo *) MemCmds.GetArray ();
	    for (ii = 0; ii < NBits; ii++) {
		  if (OutWords[ii] >= 0) {			/* NAs will be -2, MemNums will be -1 */
		    int real_bit = RealBits[ii % InBitsPer];
		    cmds[NCmds].InWNum = (ii / InBitsPer);
		    cmds[NCmds].InShift = real_bit & 0x1F;
		    cmds[NCmds].Mask = 1 << (BitNums[ii] & 0x1F);
		    cmds[NCmds].OutWNum = OutWords[ii];
		    cmds[NCmds].OutShift = BitNums[ii] & 0x1F;
		    boolean NoComp = TRUE;
		    int PN = NCmds;
		    if (NCmds > 0) {
			  int to = NCmds - 1; //Try to compress the newly added cmd to the previous one.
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
		    	NCmds++; //If we couldn't compress it, move onto next command
		    if (do_print)
  			  fprintf (stdout, "%3d : InWord %2d, Mask 0x%04X, OutWord %2d, InShift %2d, OutShift %d\n", 
				       PN, cmds[PN].InWNum, cmds[PN].Mask, cmds[PN].OutWNum, 
				       cmds[PN].InShift, cmds[PN].OutShift);
		  }
		  else if (OutWords[ii] == MSLOT) { 
		    int real_bit = RealBits[ii % InBitsPer];
		    mem_cmds[NMemCmds].InWNum = (ii / InBitsPer); 
		    mem_cmds[NMemCmds].InShift = real_bit & 0x1F;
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

extern ev_VMBitMapArray ev_MemDescBitMaps; //Contains Virtual Memory Bitmaps

int ev_MBistUnpack::
Process (EV_BitMapContainer &BMC, int site, int *Arr, int Len, int MemNum, int maxfails, 
         tr_float_t timeout, int xoffset, int yoffset, boolean Print, int &earlyT,
         int MemAddrStart, int MemAddrEnd) const  {
    int zz;   
    if ((Arr != NULL) && (Len != 0) && (maxfails !=0) && (NWords > 0)) {
	  int ret = 0;
	  earlyT = 0;
	  double start = ev_GetTime();
	  int BMId = BMC.MemoryId ();
	  ev_VMBitMap &BM = ev_MemDescBitMaps[BMId];
	  unsigned32 *SArr = (unsigned32 *)Arr;
  	  int SLen = ((Len / NWords) * NWords); //Guarantee 'SArr[ii+zz]' below will always be valid
	  int ii = 0;
	  int ZeroData = 0;
	  ev_CmdInfo *cmds = (ev_CmdInfo *) Cmds.GetArray ();
	  ev_CmdInfo *mem_cmds = (ev_CmdInfo *) MemCmds.GetArray ();
	  for (; ii < SLen && !earlyT && maxfails > 0;) {
	    boolean GoodData = FALSE;
	    for (zz = 0; zz < NWords; zz++) {
		  if (SArr[ii + zz] != 0)  {
		    GoodData = TRUE;
		    break;
		  }
	    }
	    if (GoodData == FALSE) { 
	       ZeroData++;
	    }
	    if (GoodData && (NMemCmds > 0)) {		/* Unpack memory ids and test them against mem num */
		  unsigned32 *In = &SArr[ii];
		  unsigned32 MemData = 0;
		  for (zz = 0; zz < NMemCmds; zz++)
		    MemData |= (((In[mem_cmds[zz].InWNum] >> mem_cmds[zz].InShift) << mem_cmds[zz].OutShift) & mem_cmds[zz].Mask);
		  if (MemData != MemNum)
		    GoodData = FALSE;
	    }
	    if (DEBUG) {
          cout<<"GoodData: "<<GoodData<<" MemAddrStart "<<MemAddrStart<<" MemAddrEnd "<<MemAddrEnd<<endl;
        }

        unsigned32 numYShift = 0;
        
        if (GoodData && MemAddrStart >= 0 and MemAddrEnd > MemAddrStart ) {
                    unsigned32 *In = &SArr[ii];
                    unsigned32 Regs1[FMaxRegs] = {0};
                    unsigned32 addr = 0;
                    unsigned32 addrX = 0;
                    unsigned32 addrY = 0;
                    unsigned32 tmpMask;
                    unsigned32 tmp1=0;
                    unsigned32 tmp2=0;
                    unsigned32 tmp3=0;
                    unsigned32 tmp4=0;
                    
                    for (zz = 0; zz < NCmds; zz++) {
                        tmp1 = In[cmds[zz].InWNum] >> cmds[zz].InShift;
                        tmp2 = tmp1 << cmds[zz].OutShift;
                        tmp3 = tmp2 & cmds[zz].Mask;
                            //tmp4 |= tmp3;
                        Regs1[cmds[zz].OutWNum] |= tmp3;
                        
                        if(cmds[zz].OutWNum == YSLOT) {
                            tmpMask = cmds[zz].Mask;
                            for(int jj=0;jj<16;jj++) {
                                if(tmpMask>0) {
                                    if(tmpMask % 2 == 1) {
                                        numYShift++;
                                    }
                                    tmpMask = tmpMask>>1;
                                } else {
                                    jj = 16;
                                }
                            }
                        }
                    }
                    addrX = Regs1[XSLOT];
                    addrY = Regs1[YSLOT];
                    addr = ( addrX << numYShift) | addrY;
                    
                    if( addr < MemAddrStart or addr > MemAddrEnd )
                        GoodData = FALSE;
	    }

	    if (GoodData) {
		  unsigned32 *In = &SArr[ii];
		  unsigned32 Regs[FMaxRegs];
		  memset (Regs, char (0), (QSLOT + NumQ) * sizeof (unsigned32));
		  for (zz = 0; zz < NCmds; zz++) {
		    Regs[cmds[zz].OutWNum] |= (((In[cmds[zz].InWNum] >> cmds[zz].InShift) << cmds[zz].OutShift) &
						cmds[zz].Mask);
		  }
          
		  if (MemAddrStart >= 0 and MemAddrStart < MemAddrEnd) {
                      // need to subtract MemAddrStart from X and Y
                      int yMask = (1 << numYShift)-1;
                      int xMask = ( MemAddrStart >> numYShift );
                      Regs[YSLOT] &= yMask;
                      Regs[XSLOT] ^= xMask;
		  }
          
		  if (NumQ > 0) {
		    for (zz = 0; zz < NumQ && !earlyT; zz++) {
		      if (Regs[QSLOT + zz] != 0) {
		        for (int bit = 0; bit < 32 && !earlyT; bit++) {
		          if (Regs[QSLOT + zz] & (1 << bit)) {
		            int db = (zz << 5) | (bit & 0x1F);
		            if (BM.AddFail (site - 1, db, Regs[XSLOT] + xoffset, Regs[YSLOT] + yoffset))
		              ret++;
		            if (BM.NumberOfFails(site - 1) >= maxfails)
		              earlyT = EVMD_TerminateByFails;
		            if (Print)
		              fprintf (stdout, "MicroFlow:%s, Row %d - Adding fail to %s: site %2d : X%-4d, Y%-4d, D%d\n",
                               EV_NS (evc_RunTime::GetMicroFlowName ()), evc_RunTime::GetActiveMicroFlowRow () + 1,
                               EV_NS (BMC.GetName ()), site, Regs[XSLOT] + xoffset, Regs[YSLOT] + yoffset, db);
		          }
		        }
		      }
		    }
		  }
		  else {
		    if (BM.AddFail (site - 1, Regs[DSLOT], Regs[XSLOT] + xoffset, Regs[YSLOT] + yoffset)) 
		      ret++;
		    if (BM.NumberOfFails(site - 1) >= maxfails)
		      earlyT = EVMD_TerminateByFails;
		    if (Print)
		      fprintf (stdout, "MicroFlow:%s, Row %d - Adding fail to %s: site %2d : X%-4d, Y%-4d, D%d\n",     
			           EV_NS (evc_RunTime::GetMicroFlowName ()), evc_RunTime::GetActiveMicroFlowRow () + 1,
			           EV_NS (BMC.GetName ()), site, Regs[XSLOT] + xoffset, Regs[YSLOT] + yoffset, Regs[DSLOT]);
		  }
	    }
	    ii += NWords;
	    if ( (timeout != TR_NO_FLOAT) && (timeout > 0.0) &&  ((ev_GetTime() - start) >= timeout) ) 
	      earlyT = EVMD_TerminateByTimeout;
               
      } //BM.ProcessFails ();

      if (ZeroData > 0) printf("WARNING!!! Data Array contains %d Zero failed words from the SLOG.\n", ZeroData);
      //BMC.GenBitMap (BM);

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
Ready (EV_BitMapContainer &BMC, BaseSymbol *MemDesc, boolean Accum ) const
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
    else mem_descr -> ExecPrep ();		/* Might not be part of the patterns */
    BMC.SetDescriptor (mem_descr);
    int BMId = BMC.MemoryId ();
    // Get the temp bitmap and configure to the bigger 
    // of mem_desc or NumData From the DataFilter Arg
    ev_VMBitMap &BM = ev_MemDescBitMaps[BMId];
    const evM_AddressPack &BMPack =  mem_descr->GetPackedAddrs ();
    int numq = 1 << ( BMPack.GetXYZD().GetNumD() );
    if (NumData > numq) numq = NumData; 
    BM.Config (EV_CURTP -> GetLoadedSites ().GetMaxSite (), BMC, numq);
    if (Accum) BM.StuffBitMap(&BMC); 
    else BM.Reset();
    return TRUE;
}

void ev_MBistUnpack::
Zap ()
{
    Cmds.Zap ();
    MemCmds.Zap ();
    NBits = 0;
    NMod32Bits = 0;
    NWords = 0;
    NCmds = 0;
    NMemCmds = 0;
    NumQ = 0;
    NumData = 0;
    Mask = 0xFFFFFFFF;
    IsValid = FALSE;
}

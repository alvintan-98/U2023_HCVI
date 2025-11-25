/*****************************************************************************************

  Module : PSCStart.cxx
  Purpose: UserFunction file PSCStart

  19.10.2000   Changed    Added "tr_sem_c shm_blk(SHM_ONLY);" 
                          infront of each TR_FindSymbol, as advised by Jim Ponopolous for 
                          unknown crash, in R10.4.2.p3

                          Chris Mitchell.

  07.05.2001	Changed	  HASHTAB definition for R10.8	

			  Andi Steiger

 *****************************************************************************************/

#include	<stdio.h>
#include	<errno.h>
#include	<string.h>
#include	<unistd.h>
#include	<sys/types.h>
#include	<sys/ioctl.h>
#include	<fcntl.h>
#include	<limits.h>
#include	<netdb.h>
#include	<sys/socket.h>
#include	<sys/stat.h>
#include	<netinet/in.h>
#include	<arpa/inet.h>

//#include	<list.hxx>

#include	"PSCStart.hxx"
#include	"PSCStart.mid"

#include	"PSCConfig.h"

#include	"PSCCommon.ixx"		/* Common code; mainly debugging stuff	*/

EV_SCCS_STRINGS	(SCCS_PSCStart_CXX, "%Z% %G% %I% %M% LTX")

/*** Forward declarations ------------------------------------------------------*/

static boolean	setAdapterBoard(char *tdp_drw_nr, char *package, char *handler);
static boolean	setInterFace(char *handler_setup);
static boolean	setBinMap(char *handler_setup);

static void	clrtable(boolean release);

static boolean	info2log(void);
static char	*info2file(void);
static boolean	buf2info(char *buf, int flag);

static boolean	log2info(void);
static boolean	file2info(char *dir, char *ext);

static boolean	check_mandatory(void);
static boolean	check_runtime(void);
static boolean	check_info(void);

/*** Internal (global) variables -----------------------------------------------*/

static boolean	InfoCallStat	= FALSE;	/* Read Info hasn't been called	*/
static boolean	InfoReadStat	= FALSE;	/* Read Info hasn't suceeded	*/

/*** Code section: Standard enVision(++) class routines for Process ------------*/

void PSCStart::ProcessStart(void)
{
	boolean OK	= TRUE;
	char	*ptr;

	LogHandle(PSCInfo);

	if (TRACING) {
		sprintf(errbuf, "PSCStart::ProcessStart: Here I am !\n");
		printtrace(errbuf);
	}
	/*** Check for necessary environment variables -------------------------*/

	if (((ptr = getenv("HOME")) == NULL) || (*ptr == '\0')) {
		sprintf(errbuf, "PSCStart::ProcessStart: `HOME' not set in environment.\n");
		(void)	warning(__LINE__);
	}
	if (((ptr = getenv("PHILIPS_INFOFILE_EXT")) == NULL) || (*ptr == '\0')) {
		sprintf(errbuf, "PSCStart::ProcessStart: `PHILIPS_INFOFILE_EXT' not set in environment.\n");
		(void)	warning(__LINE__);
	}
	if (((ptr = getenv("PSC_QUERY")) == NULL) || (*ptr == '\0')) {
		sprintf(errbuf, "PSCStart::ProcessStart: `PSC_QUERY' not set in environment.\n");
		(void)	warning(__LINE__);
	}
	if (access(ptr, X_OK) != 0) {
		sprintf(errbuf, "PSCStart::ProcessStart: `PSC_QUERY=%s' not executable.\n", ptr);
		(void)	warning(__LINE__);
	}
	/*** Check whether LogObject exists and read it to data space ----------*/
	/*** Otherwise fill the data space (initially) from file ---------------*/

	if (PSCInfo.GetMaxRowIndex(ItemCol) > 0) {	/* LogObject exists !	*/

		if (TRACING) {
			sprintf(errbuf, "PSCStart::ProcessStart:log2info: Here I am !\n");
			printtrace(errbuf);
		}
		/*** Fill table from LogObject ---------------------------------*/

		if (log2info() == FALSE) {
			sprintf(errbuf, "PSCStart::ProcessStart: LogObject read error.\n");
			(void)	fatal(__LINE__);
		}
		InfoCallStat	= TRUE;

		/*** Erase the log object --------------------------------------*/

		PSCInfo.Zap(ItemCol);	PSCInfo.Zap(ValueCol);	PSCInfo.Zap(FixedCol);

		/*** Check whether PSC_STATUS == UNLOADED ----------------------*/

		if (pscCmpInfo(PSC_STATUS, UNLOADED) == TRUE) {
			/*** Data no longer valid as program unloaded ----------*/

			InfoCallStat	= InfoReadStat	= FALSE;

			clrtable(TRUE);		/* Clear hash table entries	*/

			PSCInfo.Zap(ItemCol);	PSCInfo.Zap(ValueCol);	PSCInfo.Zap(FixedCol);

			sprintf(errbuf, "PSCStart::ProcessStart: Need new Startup.\n");
			(void)	warning(__LINE__);
		}
		if (InfoReadStat == TRUE) {
			(void)	pscSetInfo(PSC_STATUS, LOT_INIT);
		}
	} else {
		/*** Data no longer valid as program unloaded ------------------*/

		InfoCallStat	= InfoReadStat	= FALSE;
	}
	/*** That's it ! -------------------------------------------------------*/

	if (TRACING) {
		sprintf(errbuf, "PSCStart::ProcessStart: Finished.\n");
		printtrace(errbuf);
	}
} /*----------------------------------------------------------------------------*/

void	PSCStart::ProcessEnd(void)
{
	boolean	OK	= TRUE;
	char	*ptr;

	LogHandle(PSCInfo);

	if (TRACING) {
		sprintf(errbuf, "PSCStart::ProcessEnd: Here I am !\n");
		printtrace(errbuf);
	}
	/*** Erase the LogObject -----------------------------------------------*/

	PSCInfo.Zap(ItemCol);	PSCInfo.Zap(ValueCol);	PSCInfo.Zap(FixedCol);

	/*** Check whether data space valid ------------------------------------*/

	if (InfoReadStat == TRUE) {
		if (((ptr = pscGetInfo("psc_control")) == NULL) || (strlen(ptr) != 5)) {
			sprintf(errbuf, "PSCStart::ProcessEnd: PSC data space corrupted.\n", ptr);
			(void)	fatal(__LINE__);
		}
		/*** Save data space to LogObject ------------------------------*/

		if (info2log() == FALSE) {
			sprintf(errbuf, "PSCStart::ProcessEnd: LogObject write error.\n", ptr);
			(void)	fatal(__LINE__);
		}
	}
	clrtable(TRUE);				/* Clear hash table entries	*/

	/*** That's it ! -------------------------------------------------------*/

	if (TRACING) {
		sprintf(errbuf, "PSCStart::ProcessEnd: Finished.\n");
		printtrace(errbuf);
	}
} /*----------------------------------------------------------------------------*/

/*** Code section: Standard enVision(++) class routines for Program ------------*/

void	PSCStart::ProgramLoad(void)
{
	boolean	OK	= TRUE;
	char	*ptr;
	char	buf[_POSIX_PATH_MAX];

	if (TRACING) {
		sprintf(errbuf, "PSCStart::ProgramLoad: Here I am !\n");
		printtrace(errbuf);
	}
	/*** Check for mandatory items in data space ---------------------------*/

//AWB	GetProgName() is subject to changes by user: don't use !!!
//AWB
//AWB	if (pscCmpInfo("program_name", (char *) EV_CURTP->GetProgName()) == FALSE) {
//AWB		sprintf(errbuf, "PSCStart::ProgramLoad: `program_name' forged <%s:%s>.\n",
//AWB			pscGetInfo("program_name"), EV_CURTP->GetProgName());
//AWB		(void)	fatal(__LINE__);
//AWB	}
	if (pscCmpInfo("program_name", (char *) EV_CURTP->GetAioDefaultFile()) == FALSE) {
		sprintf(errbuf, "PSCStart::ProgramLoad: `program_name' forged <%s:%s>.\n",
			((ptr = pscGetInfo("program_name")) ? ptr : "%"), EV_CURTP->GetAioDefaultFile());
		(void)	warning(__LINE__);
	}
	if (((ptr = pscGetInfo("handler_setup")) == NULL) || (*ptr == '\0')) {
		sprintf(errbuf, "PSCStart::ProgramLoad: No `handler_setup' available\n");
		(void)	warning(__LINE__);
	}
	if (((ptr = pscGetInfo("handler")) == NULL) || (*ptr == '\0')) {
		sprintf(errbuf, "PSCStart::ProgramLoad: No `handler' available\n");
		(void)	warning(__LINE__);
	}
	if (((ptr = pscGetInfo("package")) == NULL) || (*ptr == '\0')) {
		sprintf(errbuf, "PSCStart::ProgramLoad: No `package' available\n");
		(void)	warning(__LINE__);
	}
	if (((ptr = pscGetInfo("tdp_drw_nr")) == NULL) || (*ptr == '\0')) {
		sprintf(errbuf, "PSCStart::ProgramLoad: No `tdp_drw_nr' available\n");
		(void)	warning(__LINE__);
	}
	/*** Inform enVision about data space content --------------------------*/

	if (ptr = pscGetInfo("device_name")) {
		EV_CURTP->SetDevice(ptr);
	}
	if (ptr = pscGetInfo("rom_code")) {
		EV_CURTP->SetProdId(ptr);
	}
	if (ptr = pscGetInfo("handler_id")) {
		EV_CURTP->SetPHId(ptr);
	}
	if (ptr = pscGetInfo("diffusion_center")) {
		EV_CURTP->SetFabId(ptr);
	}
	if (ptr = pscGetInfo("operator")) {
		EV_CURTP->SetUser(ptr);
		EV_CURTP->SetOperator(ptr);
	}
	/*** Setup hardware related stuff from data space ----------------------*/

	if (setAdapterBoard(pscGetInfo("tdp_drw_nr"), pscGetInfo("package"), pscGetInfo("handler")) != TRUE) {
		sprintf(errbuf, "PSCStart::ProgramLoad: Unable to set AdaptorBoard.\n");
		(void)	severe(__LINE__);
	}
	if (setInterFace(pscGetInfo("handler_setup")) != TRUE) {
		sprintf(errbuf, "PSCStart::ProgramLoad: Unable to set External Interface.\n");
		(void)	severe(__LINE__);
	}
	if (setBinMap(pscGetInfo("handler_setup")) != TRUE) {
		sprintf(errbuf, "PSCStart::ProgramLoad: Unable to set BinMap.\n");
		(void)	severe(__LINE__);
	}
	/*** Setup test system items in data space -----------------------------*/

	(void)	pscSetInfo("tester_nr", EV_CURTP->GetTcName());

	sprintf(buf, "%d", EV_CURTP->GetHead() + 1);

	(void)	pscSetInfo("testhead_nr", buf);

	/*** Leave status for following functions ------------------------------*/

	(void)	pscSetInfo(PSC_STATUS, LOT_INIT);

	/*** That's it ! -------------------------------------------------------*/

	if (TRACING) {
		sprintf(errbuf, "PSCStart::ProgramLoad: Finished.\n");
		printtrace(errbuf);
	}
} /*----------------------------------------------------------------------------*/

void	PSCStart::ProgramUnLoad(void)
{
	if (TRACING) {
		sprintf(errbuf, "PSCStart::ProgramUnLoad: Here I am.\n");
		printtrace(errbuf);
	}
	/*** Leave status for following functions ------------------------------*/

// This caused a fatal error during unload
	//if (InfoReadStat == TRUE) {
	//	(void)	pscSetInfo(PSC_STATUS, UNLOADED);
	//}
	/*** That's it ! -------------------------------------------------------*/

	if (TRACING) {
		sprintf(errbuf, "PSCStart::ProgramUnLoad: Finished.\n");
		printtrace(errbuf);
	}
} /*----------------------------------------------------------------------------*/

/*** Code section: Standard enVision(++) class routines ------------------------*/

boolean PSCStart::Execute(void)
{
	boolean	OK;

	if (TRACING) {
		sprintf(errbuf, "PSCStart::Execute: Here I am.\n");
		printtrace(errbuf);
	}
	/*** Check for PSC_STATUS ----------------------------------------------*/

	OK	= pscCmpInfo(PSC_STATUS, TESTDONE);

	/*** That's it ! -------------------------------------------------------*/

	if (TRACING) {
		sprintf(errbuf, "PSCStart::Execute: Finished.\n");
		printtrace(errbuf);
	}
	return(OK);

} /*----------------------------------------------------------------------------*/

void	PSCStart::ResetRecover(void)
{
	if (TRACING) {
		sprintf(errbuf, "PSCStart::ResetRecover: Here I am.\n");
		printtrace(errbuf);
	}
	/*** That's it ! -------------------------------------------------------*/

	if (TRACING) {
		sprintf(errbuf, "PSCStart::ResetRecover: Finished.\n");
		printtrace(errbuf);
	}
} /*----------------------------------------------------------------------------*/

const char*	PSCStart::CompileDate(void)
{
	return(__DATE__ " " __TIME__);

} /*----------------------------------------------------------------------------*/

/*** Code section: `philips.info': THE data space and low-level access ---------*/

/*** The DESCRIPTION-CONTENT pairs are stored in a closed hash table -----------*/

typedef struct {
	char	*Item;			/* (malloced !) DESCRIPTION string	*/
	char	*Value;			/* (malloced !) CONTENT string		*/
	int	flag;			/* TRUE means set from `philips.info'	*/
}	HASHTAB;

/*** Table size must be prime (e.g. 67, 131, 257, 521) and, for speed ----------*/
/*** reasons, at least 20% greater than the number of assumed pairs ------------*/

#define	TABSIZE		257		/* Don't decrease (AWB, TPG) !!!	*/

// R10.8 changes, AS 070501
//static HASHTAB	htab[TABSIZE]	= {	NULL, NULL, FALSE,	};
static HASHTAB	htab[TABSIZE]	= {	 
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE },
   { NULL, NULL, FALSE }
};

/*** Define the characters valid for Items in the data space -------------------*/

static char	*desc_chars	= "_abcdefghijklmnopqrstuvwxyz0123456789";

static void	clrtable(boolean release)
{
	register int	hval;

	for (hval = 0; hval < TABSIZE; ++hval) {
		if (release == TRUE) {
			free(htab[hval].Item);		/* Avoid memory leaks	*/
		}
		if (release == TRUE) {
			free(htab[hval].Value);		/* Avoid memory leaks	*/
		}
		htab[hval].Item		= NULL;		/* Preset table		*/
		htab[hval].Value	= NULL;		/* Preset table		*/
		htab[hval].flag		= FALSE;	/* Preset table		*/
	}
	InfoCallStat	= FALSE;			/* Nothing read in	*/

} /*----------------------------------------------------------------------------*/

static HASHTAB	*getentry(const char *Item)
{
	register unsigned int	hval;
	register unsigned int	init;
	register unsigned int	count	= (TABSIZE * 8) / 10;

	if (*Item == '\0') {		/* Special; Item[1] has instable values	*/
		Item	= "\0\0";
	}
	init	= hval	= (((unsigned int) Item[0] << 5) ^ (unsigned int) Item[1]) % TABSIZE;

	do {	if (htab[hval].Item == NULL) {		/* Item not yet present	*/
			return(&htab[hval]);
		}
		if (strcmp(htab[hval].Item, Item) == 0) {
			return(&htab[hval]);		/* Matched Item !!!	*/
		}
		/* Determine next entry to be checked.				*/

		hval	= (hval + (TABSIZE / 5)) % TABSIZE;

	} while ((hval != init) && (--count > 0));	return(NULL);

} /*----------------------------------------------------------------------------*/

static boolean	putentry(const char *Item, const char *Value, int flag)
{
	HASHTAB	*hptr	= getentry(Item);		/* Get an entry pointer	*/

	if (hptr == NULL) {				/* Table is full !!!	*/
		return(FALSE);
	}
	if (hptr->Item == NULL) {			/* New stuff to store	*/
		hptr->Item	= strdup(Item);		/* Copy DESCRIPTION	*/
		hptr->Value	= strdup(Value);	/* Copy CONTENT		*/
		hptr->flag	= flag;			/* Set overwrite flag	*/
		return(TRUE);
	}
	if (flag != FALSE) {				/* Forced overwrite	*/
		free(hptr->Value);			/* Discard old CONTENT	*/
		hptr->Value	= strdup(Value);	/* Copy CONTENT		*/
		hptr->flag	= flag;			/* Set overwrite flag	*/
		return(TRUE);
	}
	if (hptr->flag == FALSE) {			/* Allowed overwriting	*/
		free(hptr->Value);			/* Discard old CONTENT	*/
		hptr->Value	= strdup(Value);	/* Copy CONTENT		*/
		hptr->flag	= flag;			/* Set overwrite flag	*/
		return(TRUE);
	}
	return(FALSE);					/* Any kind of error	*/

} /*----------------------------------------------------------------------------*/

/*** Code section: `philips.info' data space access ----------------------------*/

char	*pscGetInfo(char *Item)
{
	static char	*drum[16] = { NULL, };		/* malloc'd strings	*/
	static int	dindex = 0;
	HASHTAB		*hptr;

	if (Item == NULL) {
		if (DEBUGGING) {
			sprintf(errbuf, "PSCGetInfo::Execute: Item illegal.\n");
			printtrace(errbuf);
		}
		return(NULL);
	}
	if (check_info() == FALSE) {
		sprintf(errbuf, "PSCGetInfo::Execute: Internal error: PSC data space empty.\n");
		(void)	fatal(__LINE__);
		return(NULL);
	}
	if ((hptr = getentry(Item)) == NULL) {
		sprintf(errbuf, "PSCGetInfo::Execute: Internal error: PSC data space full.\n");
		(void)	fatal(__LINE__);
		return(NULL);
	}
	if (hptr->Item == NULL) {
		if (DEBUGGING) {
			sprintf(errbuf, "PSCGetInfo::Execute: Item not found: <%s>.\n", Item);
			printtrace(errbuf);
		}
		return(NULL);
	}
	dindex	%= (sizeof(drum) / sizeof(drum[0]));

	if (drum[dindex] != NULL) {
		free(drum[dindex]);
	}
	drum[dindex]	= strdup(hptr->Value);		/* Copy CONTENT		*/

	if (DEBUGGING) {
		sprintf(errbuf, "PSCGetInfo::Execute: Item found: <%s:%s>.\n", Item, drum[dindex]);
		printtrace(errbuf);
	}
	return(drum[dindex++]);

} /*----------------------------------------------------------------------------*/

boolean	pscCmpInfo(char *Item, char *Value)
{
	HASHTAB	*hptr;

	if ((Item == NULL) || (Value == NULL)) {
		if (DEBUGGING) {
			sprintf(errbuf, "PSCCmpInfo::Execute: Item or Value illegal.\n");
			printtrace(errbuf);
		}
		return(FALSE);
	}
	if (check_info() == FALSE) {
		sprintf(errbuf, "PSCCmpInfo::Execute: Internal error: PSC data space empty.\n");
		(void)	fatal(__LINE__);
		return(FALSE);
	}
	if ((hptr = getentry(Item)) == NULL) {
		sprintf(errbuf, "PSCCmpInfo::Execute: Internal error: PSC data space full.\n");
		(void)	fatal(__LINE__);
		return(FALSE);
	}
	if (hptr->Item == NULL) {
		if (DEBUGGING) {
			sprintf(errbuf, "PSCCmpInfo::Execute: Item not found: <%s>.\n", Item);
			printtrace(errbuf);
		}
		return(FALSE);
	}
	if (strcmp(hptr->Value, Value)) {		/* Compare CONTENT	*/
		if (DEBUGGING) {
			sprintf(errbuf, "PSCCmpInfo::Execute: No Match: <%s:%s=%s>\n",
				Item, Value, hptr->Value);
			printtrace(errbuf);
		}
		return(FALSE);
	}
	if (DEBUGGING) {
		sprintf(errbuf, "PSCCmpInfo::Execute: Matched: <%s:%s=%s>\n",
			Item, Value, hptr->Value);
		printtrace(errbuf);
	}
	return(TRUE);

} /*----------------------------------------------------------------------------*/

boolean	pscSetInfo(char *Item, char *Value)
{
	char	*ptr	= Item;
	boolean	OK;

	if ((Item == NULL) || (Value == NULL)) {
		if (DEBUGGING) {
			sprintf(errbuf, "PSCSetInfo::Execute: Item or Value illegal.\n");
			printtrace(errbuf);
		}
		return(FALSE);
	}
	if (check_info() == FALSE) {
		sprintf(errbuf, "PSCSetInfo::Execute: Internal error: PSC data space empty.\n");
		(void)	fatal(__LINE__);
		return(FALSE);
	}
	ptr	+= strspn(Item, desc_chars);	/* Check for legal characters	*/

	if ((ptr == Item) || (*ptr != '\0')) {
		if (DEBUGGING) {
			sprintf(errbuf, "PSCSetInfo::Execute: Item name illegal: <%s>.\n", Item);
			printtrace(errbuf);
		}
		return(FALSE);
	}
	OK	= putentry(Item, Value, FALSE);	/* Don't fix Item in data space	*/

	if (DEBUGGING) {
		if (OK == TRUE) {
			sprintf(errbuf, "PSCSetInfo::Execute: Item set: <%s:%s>\n", Item, Value);
		} else {
			sprintf(errbuf, "PSCSetInfo::Execute: Item not set: <%s:%s>\n", Item, Value);
		}
		printtrace(errbuf);
	}
	return(OK);

} /*----------------------------------------------------------------------------*/

static void	build_args(char *argv[], int in_port, char *filename)
{
	static char	cmds[_POSIX_PATH_MAX + 1 + _POSIX_PATH_MAX];
	static char	port[16];
	int		argc	= -1;

	sprintf(port, "%d", in_port);
	strcat(strcat(strcpy(cmds, getenv("PSC_QUERY")), " "), filename);

	argv[++argc]	= "xterm";
	argv[++argc]	= "-title";
	argv[++argc]	= "PSC Query";
	argv[++argc]	= "-name";
	argv[++argc]	= "PSC_Query";
	argv[++argc]	= "-e";
	argv[++argc]	= "ChildClient";	/* ChildClient has to be in PATH (customer/bin)	*/
	argv[++argc]	= port;
	argv[++argc]	= cmds;
	argv[++argc]	= NULL;			/* terminate argument array for execvp reasons	*/

} /*----------------------------------------------------------------------------*/

#define		SERV_HOST_ADDR	"127.0.0.1"	/* localhost, always on same host	*/
#define		SERV_TCP_PORT	0		/* Let system pick port # for socket 	*/
#define		AcceptDelay	11		/* seconds until client has to respond 	*/

EXTERN_FUNCTION	(int getdtablesize,(void));

boolean	pscGetData(void)
{
	int			i, n, m, length, sockfd, newsockfd, clilen;
	char			*ptr, *file;
	char			*Pargv[100];
	boolean			OK	= FALSE;
	struct sockaddr_in	server, cli_addr, serv_addr;

	/*** Open a TCP socket (an Internet stream socket )	*/

	if (TRACING) {
		sprintf(errbuf, "PSCStart::pscGetData: Here I am !\n");
		printtrace(errbuf);
	}
	if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0 ) {
		sprintf(errbuf, "PSCStart::pscGetData: Can't open stream socket.\n");
		(void)	warning(__LINE__);
		return(FALSE);
	}
	/*** Bind our local address so that the client can sent to us. -----------------*/

	memset((char *) &serv_addr, (char) 0, sizeof(serv_addr));

	serv_addr.sin_family      = AF_INET;
	serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
	serv_addr.sin_port        = htons(0); /* let sys pick number	*/

	if ((bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0 )) {
		close(sockfd);
		sprintf(errbuf, "PSCStart::pscGetData: Could not Bind to socket.\n");
		(void)	warning(__LINE__);
		return(FALSE);
	}
	length = sizeof(server);
	clilen = sizeof(cli_addr);

	/*** Getting socket name and prepare to listen to it. --------------------------*/

	if (getsockname(sockfd, (struct sockaddr *) &server, (socklen_t *) &length) < 0) {
		close(sockfd);
		sprintf(errbuf, "PSCStart::pscGetData: Could not Getsockname of socket.\n");
		(void)	warning(__LINE__);
		return(FALSE);
	}
	if (listen(sockfd, 5) != 0) {
		close(sockfd);
		sprintf(errbuf, "PSCStart::pscGetData: Could not Listen to socket.\n");
		(void)	warning(__LINE__);
		return(FALSE);
	}
	/*** Build up the command to execute. stderr will go to the xterm,		*/
	/*** stdout back to the socket here.						*/

	if ((file = info2file()) == NULL) {
		close(sockfd);
		sprintf(errbuf, "PSCStart::pscGetData: Could not dump PSCInfo dataspace.\n");
		(void)	warning(__LINE__);
		return(FALSE);
	}
	build_args(Pargv, ntohs(server.sin_port), file);

	if (DEBUGGING) {
		for (i = 0; Pargv[i]; ++i) {
			sprintf(errbuf, "PSCStart::pscGetData: argv[%2d] = '%s'\n", i, Pargv[i]);
			printtrace(errbuf);
		}
	}

	/*** Fork off the child client to actually do the query. -----------------------*/

	switch (fork()) {
	case -1:
		unlink(file);
		close(sockfd);
		sprintf(errbuf, "PSCStart::pscGetData: fork error");
		(void)	warning(__LINE__);
		return(FALSE);

	case 0:	/*** Child Code: Spawn the XTerm ---------------------------------------*/
		setsid();
		n = getdtablesize();

		for (i = 4; i < n; ++i)
			close(i);     /* Close all I/O except for STDIO, STDOUT, STDERR	*/

		execvp("xterm", Pargv);		/* This is the actual xterm, spawn	*/

		/* never reached, Child morfed into xterm or ChildClient		*/

		sprintf(errbuf, "PSCStart::pscGetData: Could not exec $PSC_QUERY.\n");
		(void)	warning(__LINE__);
		_exit(0); 
	}
	/*** Parent code: Wait for client connection -----------------------------------*/

	for (newsockfd = -1, i = 0; (newsockfd < 0) && (i < AcceptDelay); ++i) {
		if (DEBUGGING) {
			sprintf(errbuf, "PSCStart::pscGetData: Attempt (%d) to accept socket.\n", i + 1);
			printtrace(errbuf);
		}
		sleep(1);
		newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, (socklen_t *) &clilen);
	}
	if (newsockfd < 0) { /* Never connected, get out with error and return false	*/
		unlink(file);
		close(sockfd);
		sprintf(errbuf, "PSCStart::pscGetData: Could not Accept socket.\n");
		(void)	warning(__LINE__);
		return(FALSE);
	}
	/*** Read lines from the socket ------------------------------------------------*/

#define	CHUNKSIZE	256			/* size of newly allocated strings	*/

	if ((ptr = (char *) malloc((n = 1) * CHUNKSIZE)) == NULL) {
		close(newsockfd);
		unlink(file);
		close(sockfd);
		sprintf(errbuf, "PSCStart::pscGetData: Can't allocate string buffer.\n");
		(void) severe(__LINE__);
	}
	ptr[0]	= '\n';	ptr[1]	= '\0';		/* just push in a sentinel :-)		*/

	for (i = 1, m = 1; m != EOF; ++i) {
		if (i >= ((n * CHUNKSIZE) - 2)) {
			char	*nptr;

			if ((nptr = (char *) realloc(ptr, (++n) * CHUNKSIZE)) == NULL) {
				free(ptr);
				close(newsockfd);
				unlink(file);
				close(sockfd);
				sprintf(errbuf, "PSCStart::pscGetData: Can't allocate string buffer.\n");
				(void) severe(__LINE__);
			}
			ptr = nptr;
		}
		switch (m = read(newsockfd, &ptr[i], 1)) {
		case 0:		ptr[i]	= '\n';	/* just push in a sentinel :-)		*/
		case 1:		break;
		default:	free(ptr);
				close(newsockfd);
				unlink(file);
				close(sockfd);
				sprintf(errbuf, "PSCStart::pscGetData: read() error.\n");
				(void) severe(__LINE__);
		}
		ptr[i + 1]	= '\0';		/* keep string correctly terminated	*/

		if ((ptr[i] == '\n') && (i >= 13)) {
			if (strcmp(&ptr[i - 13], "\npsc_query:OK\n") == 0) {
				ptr[i - 13] = '\0';			/* terminate ..	*/
				if (*ptr) {				/* info present	*/
					OK = buf2info(ptr, FALSE);	/* .. do it !!!	*/
				} else {
					OK = TRUE;
				}
				break;
			} elif (m == 0) {
				sprintf(errbuf, "PSCStart::pscGetData: Input not correctly terminated.\n");
				(void) warning(__LINE__);
				break;
			}
		}
	}
#undef	CHUNKSIZE
	/*** Do the cleanup and return to caller -------------------------------*/

	free(ptr);
	close(newsockfd);
	//unlink(file); // why the hell would you want to do this?
	close(sockfd);

	/*** That's it ! -------------------------------------------------------*/

	if (TRACING) {
		sprintf(errbuf, "PSCStart::pscGetData: Finished.\n");
		printtrace(errbuf);
	}
	return(OK);

} /*----------------------------------------------------------------------------*/

/*** Code section: Helpers for `philips.info' data space I/O -------------------*/

static boolean	info2log(void)
{
	HASHTAB		*hptr;
	int		i, j, ret, Last;

	LogHandle(PSCInfo);

	/*** Check whether data space is (somehow) valid -----------------------*/

	if ((hptr = getentry("psc_control")) == NULL) {
		sprintf(errbuf, "PSCStart::ProcessEnd: Internal error: PSC data space full.\n");
		(void)	fatal(__LINE__);
		return(FALSE);
	}
	if ((hptr->Item == NULL) || (hptr->Value == NULL) || (strlen(hptr->Value) != 5)) {
		sprintf(errbuf, "PSCStart::ProcessEnd: Internal error: PSC data space corrupted.\n");
		(void)	fatal(__LINE__);
		return(FALSE);
	}
	/*** Create LogObject to dump data space to ----------------------------*/

	PSCInfo.SetTitle("PSC Info Dataspace");

	PSCInfo.Zap(ItemCol);				/* Clear Columns	*/
	PSCInfo.Zap(ValueCol);
	PSCInfo.Zap(FixedCol);

	ret =	PSCInfo.DefineColumn(ItemCol, "Item", evc_Log::STRING)
	&&	PSCInfo.DefineColumn(ValueCol, "Value", evc_Log::STRING)
	&&	PSCInfo.DefineColumn(FixedCol, "Fixed", evc_Log::STRING);

	if (! ret) {
		sprintf(errbuf, "PSCStart::ProcessEnd: Internal error: LogObject create error.\n");
		(void)	fatal(__LINE__);
		return(FALSE);
	}
	/*** Dump all table entries to file (starting with psc_control) --------*/

	Last	=	i	= hptr - &htab[0];	j	= 0;

	do {	if ((htab[i].Item != NULL) && (htab[i].Value != NULL)) {
			ret =	PSCInfo.SetValue(ItemCol, j, htab[i].Item)
			&&	PSCInfo.SetValue(ValueCol, j, htab[i].Value)
			&&	PSCInfo.SetValue(FixedCol, j, ((htab[i].flag == FALSE) ? "Free" : "Fixed"));

			if (! ret) {
				sprintf(errbuf, "PSCStart::ProcessEnd: Internal error: LogObject write error.\n");
				(void)	fatal(__LINE__);
				return(FALSE);
			}
			++j;
		}
		i	= (++i) % TABSIZE;

	} while (i != Last);	clrtable(TRUE);		return(TRUE);

} /*----------------------------------------------------------------------------*/

EXTERN_FUNCTION	(int mkstemp, (char *));

static char	*info2file(void)
{
	FILE		*file;
	HASHTAB		*hptr;
	int		i, Last;
	static char	name[_POSIX_PATH_MAX];

	/*** Check whether data space is (somehow) valid -----------------------*/

	if ((hptr = getentry("psc_control")) == NULL) {
		sprintf(errbuf, "StartOfTest::pscGetData: Internal error: PSC data space full.\n");
		(void)	fatal(__LINE__);
		return(NULL);
	}
	if ((hptr->Item == NULL) || (hptr->Value == NULL) || (strlen(hptr->Value) != 5)) {
		sprintf(errbuf, "StartOfTest::pscGetData: PSC data space corrupted.\n");
		(void)	fatal(__LINE__);
		return(FALSE);
	}
	/*** Create temporary file to dump data space to -----------------------*/

	i = mkstemp(strcpy(name, "/tmp/psc~query~XXXXXX"));

	if ((file = fdopen(i, "w")) == NULL) {
		return(NULL);
	}
	/*** Dump all table entries to file (starting with psc_control) --------*/

	Last	= i	= hptr - &htab[0];

	do {	if ((htab[i].Item != NULL) && (htab[i].Value != NULL)) {
			fprintf(file, "%s%c%s\n",
				htab[i].Item,
				((htab[i].flag == FALSE) ? ':' : '#'),
				htab[i].Value
			);
		}
		i	= (++i) % TABSIZE;

	} while (i != Last);	fclose(file);		return(name);

} /*----------------------------------------------------------------------------*/

static boolean	buf2info(char *buf, int flag)
{
	register char	*nptr, *vptr, *fptr = buf;

	do {	if	(*fptr == '#') {		/* COMMENT line		*/
			fptr	+= strcspn(fptr, "\n");
		} elif	(*fptr == '\n') {		/* Empty line		*/
			++fptr;
		} else {				/* (Valid?) Record line	*/
			fptr	+= strspn((nptr = fptr), desc_chars);

			if ((fptr == nptr) || (*fptr != ':')) {
				sprintf(errbuf, "philips.info: Item name illegal: <%s>\n", nptr);
				(void) fatal(__LINE__);
				return(FALSE);		/* No valid DESCRIPTION	*/
			}
			*fptr++	= '\0';			/* Delimit DESCRIPTION	*/

			fptr	+= strcspn((vptr = fptr), "\n");

			if (*fptr == '\n') {		/* Could be '\0' !	*/
				*fptr++	= '\0';		/* Delimit CONTENT	*/
			}
			if (putentry(nptr, vptr, flag) == FALSE) {
				sprintf(errbuf, "philips.info: Data space write error for <%s>\n", nptr);
				(void) fatal(__LINE__);
				return(FALSE);
			}
		}
	} while (fptr && *fptr);			return(TRUE);

} /*----------------------------------------------------------------------------*/

static boolean	log2info(void)
{
	int		i, Last;
	boolean		OK	= TRUE;

	LogHandle(PSCInfo);

	clrtable(TRUE);				/* Clear hash table entries	*/

	/*** Check whether LogObject is (somehow) valid ------------------------*/

	if ((Last = PSCInfo.GetMaxRowIndex(ItemCol)) <= 0) {
		sprintf(errbuf, "PSCStart::ProcessStart: Internal error: LogObject corrupted.\n");
		(void)	fatal(__LINE__);
		return(FALSE);
	}
	/*** Read all table entries from LogObject -----------------------------*/

	for (i = 0; i <= Last; ++i) {
		if (strcmp(PSCInfo.GetValue(FixedCol, i), "Fixed") == 0) {
			OK = putentry(PSCInfo.GetValue(ItemCol, i), PSCInfo.GetValue(ValueCol, i), TRUE);
		} else {
			OK = putentry(PSCInfo.GetValue(ItemCol, i), PSCInfo.GetValue(ValueCol, i), FALSE);
		}
		if (! OK) {
			sprintf(errbuf, "PSCStart::ProcessStart: Data space write error for <%s>\n",
				PSCInfo.GetValue(ItemCol, i));
			(void)	fatal(__LINE__);
			return(FALSE);
		}
	}
	return(InfoReadStat = TRUE);

} /*----------------------------------------------------------------------------*/

static boolean	check_info(void)
{
	if (InfoCallStat == FALSE) {		/* Not yet tried to read !!!	*/

		if ((InfoReadStat = file2info(getenv("HOME"), getenv("PHILIPS_INFOFILE_EXT"))) == FALSE) {
			sprintf(errbuf, "philips.info: Can't read philips.info file\n");
			(void)	fatal(__LINE__);
			return(InfoReadStat);
		}
		/*** Now set the `done' flag, as the following routines will ---*/
		/*** call psc-routines again (and thereby this routine) --------*/

		InfoCallStat	= TRUE;		/* Only try to read once !	*/

		/*** Check whether all mandatory (s. TPR) items are there ------*/

		if ((InfoReadStat = check_mandatory()) == FALSE) {
			sprintf(errbuf, "philips.info: Mandatory items missing in philips.info !\n");
			(void)	fatal(__LINE__);
			return(InfoReadStat);
		}
		/*** Check whether one of the runtime (s. TPR) items is there --*/

		if ((InfoReadStat = check_runtime()) == FALSE) {
			sprintf(errbuf, "philips.info: Run-time items fixed in philips.info !\n");
			(void)	fatal(__LINE__);
			return(InfoReadStat);
		}
	}
	return(InfoReadStat);			/* Sucessfully read to memory	*/

} /*----------------------------------------------------------------------------*/

static boolean	file2info(char *dir, char *ext)
{
	struct stat	sbuf;
	char		*buf, nl, name[_POSIX_PATH_MAX];
	int		file, _major, _minor;
	boolean		OK = TRUE;

	clrtable(FALSE);			/* Clear hash table entries	*/

	if (dir && *dir && ext && *ext) {
		sprintf(name, "%s/philips.info_%s", dir, ext);

		if (TRACING) {
			sprintf(errbuf, "philips.info: Trying <%s>.\n", name);
			printtrace(errbuf);
		}
	} else {
		sprintf(errbuf, "philips.info: Illegal parameters in environment.");
		(void)	fatal(__LINE__);
		return(FALSE);
	}
	if (stat(name, &sbuf) != 0) {
		sprintf(errbuf, "philips.info: stat() failure on %s.", name);
		(void)	warning(__LINE__);
		return(FALSE);
	}
	if ((buf = (char *) malloc((unsigned int) (sbuf.st_size + 2))) == NULL) {
		sprintf(errbuf, "philips.info: malloc() failure");
		(void)	warning(__LINE__);
		return(FALSE);
	}
	if ((file = open(name, O_RDONLY)) <= 0) {
		free(buf);
		sprintf(errbuf, "philips.info: open() failure on %s.", name);
		(void)	warning(__LINE__);
		return(FALSE);
	}
	if (read(file, buf, (int) (sbuf.st_size + 1)) != sbuf.st_size) {
		close(file);
		free(buf);
		sprintf(errbuf, "philips.info: read() failure on %s.", name);
		(void)	warning(__LINE__);
		return(FALSE);
	}
	buf[sbuf.st_size]	= '\0';			/* Delimit buffer	*/

	if	(sscanf(buf, "psc_control:%02d.%02d%c", &_major, &_minor, &nl) != 3) {

		OK	= FALSE;
		sprintf(errbuf, "philips.info: Error in Line 1 of %s.", name);
		(void)	warning(__LINE__);

	} elif	(nl != '\n') {

		OK	= FALSE;
		sprintf(errbuf, "philips.info: Error in Line 1 of %s.", name);
		(void)	warning(__LINE__);

	} elif	(_major != MAJOR_REV) {

		OK	= FALSE;
		sprintf(errbuf, "philips.info: Unsupported MAJOR version in %s.", name);
		(void)	warning(__LINE__);

	} elif	(buf2info(buf, TRUE) != TRUE) {

		OK	= FALSE;
		sprintf(errbuf, "philips.info: Syntax error in %s.", name);
		(void)	warning(__LINE__);
	}
	close(file);
	//unlink(name);
	free(buf);

	if (TRACING) {
		sprintf(errbuf, "philips.info: Trying <%s> finished.\n", name);
		printtrace(errbuf);
	}
	return(InfoReadStat = OK);

} /*----------------------------------------------------------------------------*/

/*** Code section: Helpers for `philips.info' data space consistancy -----------*/

static boolean	check_mandatory(void)
{
	int	ret;
	char	*ptr;
	char	buf[_POSIX_PATH_MAX];

	if (TRACING) {
		sprintf(errbuf, "PSCStart::SomeWhere: Checking for mandatory items.\n");
		printtrace(errbuf);
	}
	/*** Check initial content of mandatory items in data space ------------*/

	ret =	((ptr = pscGetInfo("product_groupname"))!= NULL) && (*ptr != '\0')
	&&	((ptr = pscGetInfo("test_center"))	!= NULL) && (*ptr != '\0')
	&&	((ptr = pscGetInfo("ev_release"))	!= NULL) && (*ptr != '\0')
	&&	((ptr = pscGetInfo("program_name"))	!= NULL) && (*ptr != '\0')
	&&	((ptr = pscGetInfo("device_name"))	!= NULL) && (*ptr != '\0')
	&&	((ptr = pscGetInfo("rom_code"))		!= NULL) && (*ptr != '\0')
	&&	((ptr = pscGetInfo("handler"))		!= NULL) && (*ptr != '\0')
	&&	((ptr = pscGetInfo("package"))		!= NULL) && (*ptr != '\0')
	&&	((ptr = pscGetInfo("sotf"))		!= NULL) && (*ptr != '\0');

	if (! ret) {
		return(FALSE);
	}
	/*** Verify initial content of mandatory items in data space -----------*/

	if (ptr = strchr(strcpy(buf, ev_GetBuildId()), ':')) {
		if (ptr = strchr(++ptr, ':')) {
			strcpy(buf, ++ptr);
		}
	}
	ptr = pscGetInfo("ev_release");

	if (strncmp(ptr, buf, strlen(ptr))) {
		sprintf(errbuf, "philips.info: `ev_release' doesn't confirm with BuildId (%s:%s).\n", ptr, buf);
		(void)	warning(__LINE__);
		return(FALSE);
	}
	/*** That's it ! -------------------------------------------------------*/

	if (TRACING) {
		sprintf(errbuf, "PSCStart::SomeWhere: Checking for mandatory items finished.\n");
		printtrace(errbuf);
	}
	return(TRUE);

} /*----------------------------------------------------------------------------*/

static boolean	check_runtime(void)
{
	int	ret;
	char	*ptr;

	if (TRACING) {
		sprintf(errbuf, "PSCStart::SomeWhere: Checking for run-time items finished.\n");
		printtrace(errbuf);
	}
	/*** Check initial content of run-time items in data space -------------*/

	ret =	((ptr = pscGetInfo("base_program_name"))!= NULL)
	||	((ptr = pscGetInfo("program_version"))	!= NULL)
	||	((ptr = pscGetInfo("handler_setup"))	!= NULL)
	||	((ptr = pscGetInfo("full_logging"))	!= NULL)
	||	((ptr = pscGetInfo("partial_logging"))	!= NULL)
	||	((ptr = pscGetInfo("tester_nr"))	!= NULL)
	||	((ptr = pscGetInfo("testhead_nr"))	!= NULL)
	||	((ptr = pscGetInfo("wafer_id"))		!= NULL)
	||	((ptr = pscGetInfo(PSC_STATUS))		!= NULL);

	if (ret) {
		return(FALSE);
	}
	/*** That's it ! -------------------------------------------------------*/

	if (TRACING) {
		sprintf(errbuf, "PSCStart::SomeWhere: Checking for run-time items finished.\n");
		printtrace(errbuf);
	}
	return(TRUE);

} /*----------------------------------------------------------------------------*/

/*** Code section: Helpers for ProgramLoad() -----------------------------------*/

static boolean	setAdapterBoard(char *tdp_drw_nr, char *package, char *handler)
{
	BaseSymbol	**objlist;
	int		i, len, num;
	const char	*ptr;
	char		buf[_POSIX_PATH_MAX];

	if (TRACING) {
		sprintf(errbuf, "PSCStart::ProgramLoad: Setting Adapterboard.\n");
		printtrace(errbuf);
	}
	/*** Construct name of AdapterBoard ------------------------------------*/

	strcat(strcpy(buf, "_"), tdp_drw_nr);
	strcat(strcat(buf, "_"), package);
	strcat(strcat(buf, "_"), handler);

	/*** Find AdapterBoard specified and set ActiveLoadboard ---------------*/

	len	= strlen(buf);

	num	= EV_CURTP->GetSymbolTable().GetNumOfNames(EV_LOADBOARD);
	objlist	= (BaseSymbol **) malloc(num * sizeof(BaseSymbol *));

	EV_CURTP->GetSymbolTable().GetObjectPtrList(objlist, num, EV_LOADBOARD);

	/*** Look through all of the loaded AdapterBoards and see if any match	*/
	/*** the combination of tdp_drw_nr, package and handler loaded from	*/
	/*** the philips.info file.						*/

	for (i = 0; i < num; ++i) {
		ptr	= objlist[i]->GetName();

		if (len >= strlen(ptr)) {
			continue;
		}
		if (strcmp(buf, ptr + (strlen(ptr) - len)) != 0) {
			continue;
		}
		EV_CURTP->SetActiveLoadboard(objlist[i]);

		/*** That's it ! -----------------------------------------------*/

		if (TRACING) {
			sprintf(errbuf, "PSCStart::ProgramLoad: Setting Adapterboard complete (%s)\n",
				objlist[i]->GetName());
			printtrace(errbuf);
		}
		return(TRUE);
	}
	sprintf(errbuf, "PSCStart::ProgramLoad: No AdapterBoard matching <%s>\n", buf);
	(void)	warning(__LINE__);
	return(FALSE);

} /*----------------------------------------------------------------------------*/

static boolean	setInterFace(char *handler_setup)
{
	BaseSymbol	*sym;
	char		buf[_POSIX_PATH_MAX];

	if (TRACING) {
		sprintf(errbuf, "PSCStart::ProgramLoad: Setting EIM.\n");
		printtrace(errbuf);
	}
	/*** Construct name of EIM, look it up & enable it ---------------------*/

	strcat(strcpy(buf, handler_setup), "EIM");

        tr_sem_c shm_blk(SHM_ONLY);		// Added line because of Hang Problem in PSK (AS 19.10.00)
	sym	= TR_FindSymbol(buf, EV_EXTINTF);

	if (sym == NULL) {
		sprintf(errbuf, "PSCStart::ProgramLoad: No EIM matching <%s>\n", buf);
		(void)	warning(__LINE__);
		return(FALSE);
	}
	EV_CURTP->SetActiveExtIntf(sym);

	/*** That's it ! -------------------------------------------------------*/

	if (TRACING) {
		sprintf(errbuf, "PSCStart::ProgramLoad: Setting EIM complete (%s).\n", buf);
		printtrace(errbuf);
	}
	return(TRUE);

} /*----------------------------------------------------------------------------*/

static boolean	setBinMap(char *handler_setup)
{
	BaseSymbol	*sym;
	char		buf[_POSIX_PATH_MAX];

	if (TRACING) {
		sprintf(errbuf, "PSCStart::ProgramLoad: Setting BinMap.\n");
		printtrace(errbuf);
	}
	/*** Construct name of BinMap, look it up & enable it ------------------*/

	strcat(strcpy(buf, handler_setup), "BinMap");

        tr_sem_c shm_blk(SHM_ONLY);		// Added line because of Hang Problem in PSK (AS 19.10.00)
	sym	= TR_FindSymbol(buf, EV_BIN_MAP);

	if (sym == NULL) {
		sprintf(errbuf, "PSCStart::ProgramLoad: No BinMap matching <%s>\n", buf);
		(void)	severe(__LINE__);
		return(FALSE);
	}
	EV_CURTP->SetActiveBinMap(sym);

	/*** That's it ! -------------------------------------------------------*/

	if (TRACING) {
		sprintf(errbuf, "PSCStart::ProgramLoad: Setting BinMap complete (%s).\n", buf);
		printtrace(errbuf);
	}
	return(TRUE);

} /*----------------------------------------------------------------------------*/

/*** EOF -----------------------------------------------------------------------*/

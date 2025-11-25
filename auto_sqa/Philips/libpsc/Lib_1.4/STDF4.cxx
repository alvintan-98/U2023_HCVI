/*****************************************************************************************

  Module : STDF4.cxx
  Purpose: DatalogFormat file STDF4
  
  
  History:
  	03.05.2000		CSM		Added Site_SummaryOutput and changed code 
  						in the Summary section to do :
  								
  						1) Create a seperate output file  *.sum_persite
  						which is per site. So you get the summary file 
  						from each site. This is done in STDFio.ixx.

  						2) Handle the Creation of "wafer_id" when 
  						the OCR code is used and the tester is testing wafers.
  						
  						3) Add into the Summary file the PGDW 
  						(Possible Good Die per Wafer).
 
  07.05.2001			Andi Steiger	Changes because of R10.8	

  28.01.2002 			Andi Steiger	Query call is done in wafer test stage after each 
						wafer. 
 *****************************************************************************************/

#include	<math.h>
#include	<time.h>
#include	<stdio.h>
#include	<errno.h>
#include	<string.h>
#include	<unistd.h>
#include	<sys/types.h>
#include	<limits.h>
#include	<sys/time.h>

#include	<rtts_stubs.h>
#include	<rtus_stubs.h>

#include	<TestProg.hxx>
#include	<WaferDescriptor.hxx>
#include	<evc_Pgid.hxx>
#include	<evc_RunTime.hxx>
#include	<ev_datalog.hxx>
#include	<DlogTestId.hxx>
#include	<evc_Log.hxx>

#include <gpib.hxx>
#include <mtplib/ev_iostream.hxx>




#include	"STDF4.hxx"
#include	"STDF4.mid"

#include	"PSCConfig.h"

#include	"STDF4records.h"

#include	"PSCCommon.ixx"		/* Common code; mainly debugging stuff	*/

EV_SCCS_STRINGS (SCCS_STDF4_CXX, "%Z% %G% %I% %M% LTX")

/*** Forward declarations & global variables -----------------------------------*/

#define		MaxHWBins	16	/* max hardbins def'd in dataPOWER TPR	*/
#define		MaxSWBins	1024	/* max softbins defined			*/
#define   	NOSWBIN         65535


// This macro checks the size of a char array and copies no more than the
// maximum available characters into it.  It also checks for NULL input.
// (Written as a macro to allow sizeof() to correctly determine the target
// array's size.)  NOTE: tgt must be a fixed-length char array, not a
// dynamically allocated string.
#define safecpy(tgt, src) \
if (src) \
{ \
    int s = sizeof(tgt) - 1; \
    strncpy(tgt, src, s); \
    tgt[s] = '\0'; \
} \
else \
    tgt[0] = '\0'




static void	preset_dataspace(void);
static int	evalLoggingOptions(char *log);
static char	*setLoggingOptions(char *log, char *def);

static FILE	*STDFfile	= NULL;
static void	setFileName(time_t clock);
static void	setFileNamePOST(time_t clock);

static void	STDFopen(EV_TestDlog &dlog, time_t clock);
static void	STDFclose(EV_SummaryDlog &dlog, time_t clock);
static void	STDFdiscard(EV_ResetDlog &dlog);

static int	collect		= 0;
static void	write_PIR_record(EV_TestDlog &dlog);
static void	write_PRR_record(EV_EndOfTestDlog &dlog);

static int    DevicePasses[ev_MaxSite+1];       // [0] for all-site counts
static int    DeviceFails[ev_MaxSite+1];






boolean 	reset_occured = FALSE; 


/*** Code section: Standard enVision(++) class routines for Ev_exec ------------*/

// changed by AS for R10.8 070501
//void	STDF4::ExecStart(EV_ExecStartDlog&dlog,FILE*fout,boolean immediate,void*ptr)
void	STDF4::ExecStart(EV_ExecStartDlog& ,FILE* ,boolean ,void* )
{
	if (TRACING) {
		sprintf(errbuf, "STDF4::ExecStart: Here I am !\n");
		printtrace(errbuf);
	}
	/*** That's it ! -------------------------------------------------------*/

	if (TRACING) {
		sprintf(errbuf, "STDF4::ExecStart: Finished.\n");
		printtrace(errbuf);
	}
} /*----------------------------------------------------------------------------*/

// changed by AS for R10.8 080501
//void	STDF4::ExecEnd(EV_ExecEndDlog&dlog,FILE*fout,boolean immediate,void*ptr)
void	STDF4::ExecEnd(EV_ExecEndDlog& ,FILE* ,boolean ,void* )
{
	if (TRACING) {
		sprintf(errbuf, "STDF4::ExecEnd: Here I am !\n");
		printtrace(errbuf);
	}
	/*** That's it ! -------------------------------------------------------*/

	if (TRACING) {
		sprintf(errbuf, "STDF4::ExecEnd: Finished.\n");
		printtrace(errbuf);
	}
} /*----------------------------------------------------------------------------*/

/*** Code section: Standard enVision(++) class routines for Process ------------*/

void	STDF4::ProcessStart(void)
{
	boolean OK	= TRUE;
	char	*ptr;

// changed by AS for R10.8 070501
//	char	buf[_POSIX_PATH_MAX];

	if (TRACING) {
		sprintf(errbuf, "STDF4::ProcessStart: Here I am !\n");
		printtrace(errbuf);
	}
	/*** Check for necessary environment variables -------------------------*/

	if (((ptr = getenv("DT_DATA")) == NULL) || (*ptr == '\0')) {
		sprintf(errbuf, "STDF4::ProcessStart: `DT_DATA' not set in environment.\n");
		(void)	fatal(__LINE__);
	}
	if (access(ptr, W_OK) != 0) {
		sprintf(errbuf, "STDF4::ProcessStart: `DT_DATA=%s' not writable.\n", ptr);
		(void)	fatal(__LINE__);
	}
	/*** That's it ! -------------------------------------------------------*/

	if (TRACING) {
		sprintf(errbuf, "STDF4::ProcessStart: Finished.\n");
		printtrace(errbuf);
	}
} /*----------------------------------------------------------------------------*/

void	STDF4::ProcessEnd(void)
{
	boolean OK	= TRUE;

// changed by AS for R10.8 070501
//	char	*ptr;
//	char	buf[_POSIX_PATH_MAX];

	if (TRACING) {
		sprintf(errbuf, "STDF4::ProcessEnd: Here I am !\n");
		printtrace(errbuf);
	}
	/*** That's it ! -------------------------------------------------------*/

	if (TRACING) {
		sprintf(errbuf, "STDF4::ProcessEnd: Finished.\n");
		printtrace(errbuf);
	}
} /*----------------------------------------------------------------------------*/

/*** Code section: Standard enVision(++) class routines for Program ------------*/

void	STDF4::ProgramLoad(void)
{
	boolean OK	= TRUE;
	char	*ptr;

	if (TRACING) {
		sprintf(errbuf, "STDF4::ProgramLoad: Here I am !\n");
		printtrace(errbuf);
	}
	/*** Make all known items available within the data space --------------*/

	preset_dataspace();

	/*** partial_ & full_logging handling ----------------------------------*/

	ptr	= setLoggingOptions(pscGetInfo("full_logging"), DEFAULT_FULL_DATALOGGING);
	(void)	pscSetInfo("full_logging", ptr);

	ptr	= setLoggingOptions(pscGetInfo("partial_logging"), DEFAULT_PARTIAL_DATALOGGING);
	(void)	pscSetInfo("partial_logging", ptr);

	/*** BaseProgramName / ProgramVersion preset ---------------------------*/

	if ((ptr = pscGetInfo("base_program_name")) && (*ptr != '\0') && (*ptr != '%')
	&&	(ptr = pscGetInfo("program_version")) && (*ptr != '\0') && (*ptr != '%')) {

		;	/* Seems to contain some data; don't overwrite	*/

	} elif (((ptr = pscGetInfo("test_stage")) == NULL) || (*ptr == '\0')) {
		sprintf(errbuf, "STDF4::ProgramLoad: `base_program_name' NOT setup (correctly)\n");
		(void)	fatal(__LINE__);

	} else {
		char		buf1[_POSIX_PATH_MAX];
		char		buf2[_POSIX_PATH_MAX];

	        ev_SiteInfo	&LoadedSites = EV_CURTP->GetLoadedSites();
	        ev_SiteIterator	nSites (&LoadedSites);
		int		sites	= LoadedSites.NumberOfSites();

		strcat(strcpy(buf1, ((ptr = pscGetInfo("device_name"))	? ptr : "%")), "_");
		strcat(strcat(buf1, ((ptr = pscGetInfo("rom_code"))	? ptr : "%")), "_");
		strcat(strcat(buf1, ((ptr = pscGetInfo("test_stage"))	? ptr : "%")), "_");
		strcat(strcat(buf1, ((ptr = pscGetInfo("handler"))	? ptr : "%")), "_");
		strcat(strcat(buf1, ((ptr = pscGetInfo("package"))	? ptr : "%")), "_");

	        sprintf(buf1, "%s%d", buf1, sites);

		/*** Scanning program_name: Nummeric part before the (standard	*/
		/*** extension (.eva / .evc) is taken as program_version;	*/
		/*** everything else goes into base_program_name		*/

		buf2[0]	= '_';	/* used as delimiter & sentinel for below loop	*/
		strcpy(&buf2[1], ((ptr = pscGetInfo("program_name"))	? ptr : "%"));

		if ((ptr = strrchr(buf2, '.'))
		&&	((strcmp(ptr, ".eva") == 0) || (strcmp(ptr, ".evc") == 0))) {
			*ptr	= '\0';		/* chop off extension		*/

			while (isdigit(*--ptr)) {
				;		/* find last non-numeric char	*/
			}
			(void)	pscSetInfo("program_version", ++ptr);
			*ptr	= '\0';		/* chop off written part	*/
		} else {
			(void)	pscSetInfo("program_version", "%");
		}
		strcat(buf1, buf2);

		(void)	pscSetInfo("base_program_name", buf1);
	}
	/*** Setup lot information items in data space	------------------------*/

	if (ptr = pscGetInfo("lot_id")) {
		EV_CURTP->SetLotId(ptr);
	}
	if (ptr = pscGetInfo("sublot_id")) {
		EV_CURTP->SetSublotId(ptr);
	}
	/*** if not wafer-testing, preset `wafer_id'	------------------------*/

//	if (pscCmpInfo("package", "000") == TRUE) {
//		(void)	pscSetInfo("wafer_id", "9999");
//		
//	} elif (ptr = pscGetInfo("sublot_id")) {
//		(void)	pscSetInfo("wafer_id", ptr);
//	} else {
//		(void)	pscSetInfo("wafer_id", "9999");
//	}
//	
//	ptr	= pscGetInfo("wafer_id");

	
	
	

	EV_CURTP->SetWaferId(ptr);
	EV_CURTP->SetNextWaferId(ptr);

	/*** Preset miscelleanous stuff	----------------------------------------*/

	EV_CURTP->SetFirstSerial(FIRSTDEVICE);
	EV_CURTP->SetCurSerial(FIRSTDEVICE);
	EV_CURTP->SetNextSerial(FIRSTDEVICE);

	EV_CURTP->SetLotStatusToUnknown();

	if (((ptr = pscGetInfo("datalog_rate")) == NULL) || (atoi(ptr) <= 0)) {
		if (pscSetInfo("datalog_rate", "1") == FALSE) {
			sprintf(errbuf, "STDF4::ProgramLoad: `datalog_rate' illegal.\n");
			(void)	fatal(__LINE__);
		}
	}
	/*** Summary / Datalog controlling -------------------------------------*/

//NEP	Can prevent summaries from being created !!!!
//NEP	EV_CURTP->SetDlgSamplingSize(atoi(pscGetInfo("datalog_rate")));

	EV_CURTP->SetClearFinal(TRUE);
	EV_CURTP->SetClearPartial(TRUE);

	/*** Leave status for following functions ------------------------------*/

	(void)	pscSetInfo(PSC_STATUS, LOT_INIT);

	/*** That's it ! -------------------------------------------------------*/

	if (TRACING) {
		sprintf(errbuf, "STDF4::ProgramLoad: Finished.\n");
		printtrace(errbuf);
	}
} /*----------------------------------------------------------------------------*/

void	STDF4::ProgramUnLoad(void)
{
	if (TRACING) {
		sprintf(errbuf, "STDF4::ProgramUnLoad: Here I am.\n");
		printtrace(errbuf);
	}
	/*** That's it ! -------------------------------------------------------*/

	if (TRACING) {
		sprintf(errbuf, "STDF4::ProgramUnLoad: Finished.\n");
		printtrace(errbuf);
	}
} /*----------------------------------------------------------------------------*/

/*** Code section: Standard enVision(++) class routines for Reset --------------*/

void	STDF4::ResetRecover(void)
{
	if (TRACING) {
		sprintf(errbuf, "STDF4::ResetRecover: Here I am.\n");
		printtrace(errbuf);
	}
	/*** That's it ! -------------------------------------------------------*/

	if (TRACING) {
		sprintf(errbuf, "STDF4::ResetRecover: Here I am.\n");
		printtrace(errbuf);
	}
} /*----------------------------------------------------------------------------*/

/*** Code section: Standard enVision(++) class routines for Testruns -----------*/

static int	DeviceNumber	= FIRSTDEVICE;

// changed by AS for R10.8 070501
//void	STDF4::StartOfTest(EV_TestDlog&dlog,FILE*fout,boolean immediate,void*ptr)
//{
//	boolean		OK	= TRUE;
//	char		*pscptr	= pscGetInfo(PSC_STATUS);
//	char		buf[_POSIX_PATH_MAX];
//
//	static int	DatalogRate;
//	static int	FullLogging;
//	static int	PartialLogging;
//
//	struct timeval	StartTime;
//
void	STDF4::StartOfTest(EV_TestDlog&dlog,FILE* ,boolean ,void* )
{
	boolean		OK	= TRUE;
	char		*pscptr	= pscGetInfo(PSC_STATUS);
	char		buf[_POSIX_PATH_MAX];

	static int	FullLogging;
#if	(SUPPORTS_datalog_rate	== TRUE)
	static int	PartialLogging;
	static int	DatalogRate;
#endif

	struct timeval	StartTime;

	if (TRACING) {
		sprintf(errbuf, "STDF4::StartOfTest: Here I am.\n");
		printtrace(errbuf);
	}
	/*** On any type of init, do some pre-requisites -----------------------*/

	if (strcmp(pscptr, TESTDONE) != 0) {
//AWB	Nothing required for the moment
		;
	}
	/*** Check whether (full) initialisation is required -------------------*/

	if (strcmp(pscptr, LOT_INIT) == 0) {	/* From Summary() or 1st Start	*/
		char			*sptr;
		struct EV_LOTSTATUS	lotstatus	= EV_CURTP->GetLotStatus();

		/*** Assume starting values for `tested-device' counter --------*/

		DeviceNumber	= FIRSTDEVICE;

		/*** Query the operator for data of all un-fixed items ---------*/

		while (pscGetData() == FALSE) {
			sprintf(errbuf, "STDF4::StartOfTest: Insufficient data\n");
			(void)	warning(__LINE__);
		}
		if (pscCmpInfo("package", "000") != TRUE) {
			(void)	pscSetInfo("wafer_id", ((sptr = pscGetInfo("sublot_id")) ? sptr : "%"));
		}
		EV_CURTP->SetLotId((sptr = pscGetInfo("lot_id")) ? sptr : "%");
		EV_CURTP->SetSublotId((sptr = pscGetInfo("sublot_id")) ? sptr : "%");
		EV_CURTP->SetWaferId((sptr = pscGetInfo("wafer_id")) ? sptr : "%");
		EV_CURTP->SetNextWaferId((sptr = pscGetInfo("wafer_id")) ? sptr : "%");

		EV_CURTP->SetFirstSerial(DeviceNumber);
		EV_CURTP->SetCurSerial(DeviceNumber);
		EV_CURTP->SetNextSerial(DeviceNumber);

		lotstatus.test	= EV_NEW_TEST;
		lotstatus.burn	= EV_UNKNOWN_BURN;
		EV_CURTP->SetLotStatus(lotstatus);

		EV_CURTP->SetClearFinal(TRUE);
		EV_CURTP->SetClearPartial(TRUE);

		/*** Get the actual datalog related info -----------------------*/

		FullLogging	= evalLoggingOptions(pscGetInfo("full_logging"));

#if	(SUPPORTS_datalog_rate	== TRUE)	/* Local customs !!!		*/

		PartialLogging	= evalLoggingOptions(pscGetInfo("partial_logging"));

		DatalogRate	= atoi(pscGetInfo("datalog_rate"));

//NEP		Can prevent summaries from being created !!!!
//NEP		EV_CURTP->SetDlgSamplingSize(DatalogRate);
#endif
		/*** Initialize the time related stuff -------------------------*/

		gettimeofday(&StartTime, NULL);
		strcpy(buf, ctime(&StartTime.tv_sec));

		sptr	= strchr(buf, '\n');
		*sptr	= '\0';

		EV_CURTP->SetOpTime(buf);
		(void)	pscSetInfo("start_time", buf);

		(void)	setFileName(StartTime.tv_sec);
		(void)	STDFopen(dlog, StartTime.tv_sec);
	}
	/*** Check whether (partial) initialisation is required	----------------*/

	if (strcmp(pscptr, WAF_INIT) == 0) {	/* Set at end-of-wafer !!!	*/
		char			*sptr;
		struct EV_LOTSTATUS	lotstatus	= EV_CURTP->GetLotStatus();

		/*** Assume starting values for `tested-device' counter	--------*/

		DeviceNumber = FIRSTDEVICE;

		/*** Assume correct setup to `wafer_id' by EIM !!! -------------*/

		EV_CURTP->SetWaferId((sptr = pscGetInfo("wafer_id")) ? sptr : "%");
		EV_CURTP->SetNextWaferId((sptr = pscGetInfo("wafer_id")) ? sptr : "%");

		EV_CURTP->SetFirstSerial(DeviceNumber);
		EV_CURTP->SetCurSerial(DeviceNumber);
		EV_CURTP->SetNextSerial(DeviceNumber);

		lotstatus.test	= EV_NEW_TEST;
		lotstatus.burn	= EV_UNKNOWN_BURN;
		EV_CURTP->SetLotStatus(lotstatus);

		EV_CURTP->SetClearFinal(TRUE);
		EV_CURTP->SetClearPartial(TRUE);

		/*** Initialize the time related stuff -------------------------*/

		gettimeofday(&StartTime, NULL);
		strcpy(buf, ctime(&StartTime.tv_sec));

		sptr	= strchr(buf, '\n');
		*sptr	= '\0';

		EV_CURTP->SetOpTime(buf);
		(void)	pscSetInfo("start_time", buf);

		(void)	setFileName(StartTime.tv_sec);
		(void)	STDFopen(dlog, StartTime.tv_sec);
	}
	/*** Write PIR record --------------------------------------------------*/

	if (STDFfile != NULL) {
		write_PIR_record(dlog);
	}
	/*** Handle the actual datalog options ---------------------------------*/

#if	(SUPPORTS_datalog_rate	== TRUE)	/* Local customs !!!		*/

	if (( (DeviceNumber - FIRSTDEVICE) % DatalogRate) == 0) {

		/*** If device is within sample, log all test data -------------*/

		collect	= FullLogging;
	} else {
		/*** Otherwise, log failure data only --------------------------*/

		collect	= PartialLogging;
	}
#else
	collect	= FullLogging;
#endif
	/*** Leave status for following functions ------------------------------*/

	(void)	pscSetInfo(PSC_STATUS, TESTDONE);

	/*** That's it ! -------------------------------------------------------*/

	if (TRACING) {
		sprintf(errbuf, "STDF4::StartOfTest: Finished.\n");
		printtrace(errbuf);
	}
} /*----------------------------------------------------------------------------*/

// changed by AS for R10.8 070501
//void	STDF4::Setup(EV_SetupDlog&dlog,FILE*fout,boolean immediate,void*ptr)
void	STDF4::Setup(EV_SetupDlog& ,FILE*,boolean ,void* )
{
	if (TRACING) {
		sprintf(errbuf, "STDF4::Setup: Here I am.\n");
		printtrace(errbuf);
	}
	/*** That's it ! -------------------------------------------------------*/

	if (TRACING) {
		sprintf(errbuf, "STDF4::Setup: Finished.\n");
		printtrace(errbuf);
	}
} /*----------------------------------------------------------------------------*/

// changed by AS for R10.8 070501
//void	STDF4::EndOfTest(EV_EndOfTestDlog&dlog,FILE*fout,boolean immediate,void*ptr)
void	STDF4::EndOfTest(EV_EndOfTestDlog&dlog ,FILE*,boolean ,void* )
{
	if (TRACING) {
		sprintf(errbuf, "STDF4::EndOfTest: Here I am.\n");
		printtrace(errbuf);
	}
	/*** Write PRR record --------------------------------------------------*/

	if (STDFfile != NULL) {
		write_PRR_record(dlog);
	}
	/*** Tested a (well, maybe more ;-) part -------------------------------*/

	++DeviceNumber;

	/*** Leave status for following functions ------------------------------*/

	(void)	pscSetInfo(PSC_STATUS, TESTDONE);

	/*** That's it ! -------------------------------------------------------*/

	if (TRACING) {
		sprintf(errbuf, "STDF4::EndOfTest: Finished.\n");
		printtrace(errbuf);
	}
} /*----------------------------------------------------------------------------*/

/*** Code section: enVision(++) class routines for Summaries (& helpers) -------*/

// changed by AS for R10.8 070501
//static void	SummaryOutput(EV_SummaryDlog&dlog, FILE *fp, time_t clock)
static void	SummaryOutput(EV_SummaryDlog&dlog, FILE *fp, time_t )
{
	char	*ptr;

	fprintf(fp, "\nPhilips envision SUMMARY\n");
	fprintf(fp, "\n========================\n\n\n");

	fprintf(fp, "psc_control:%s\n",		((ptr = pscGetInfo("psc_control")) ? ptr : "%"));
	fprintf(fp, "ev_release:%s\n",		((ptr = pscGetInfo("ev_release")) ? ptr : "%"));
	fprintf(fp, "start_time:%s\n",		((ptr = pscGetInfo("start_time")) ? ptr : "%"));
	fprintf(fp, "stop_time:%s\n",		((ptr = pscGetInfo("stop_time")) ? ptr : "%"));

	fprintf(fp, "product_groupname:%s\n",	((ptr = pscGetInfo("product_groupname")) ? ptr : "%"));
	fprintf(fp, "test_center:%s\n",		((ptr = pscGetInfo("test_center")) ? ptr : "%"));
	fprintf(fp, "lot_id:%s\n",		((ptr = pscGetInfo("lot_id")) ? ptr : "%"));
	fprintf(fp, "sublot_id:%s\n",		((ptr = pscGetInfo("sublot_id")) ? ptr : "%"));
	fprintf(fp, "wafer_id:%s\n",		((ptr = pscGetInfo("wafer_id")) ? ptr : "%"));

	fprintf(fp, "base_program_name:%s\n",	((ptr = pscGetInfo("base_program_name")) ? ptr : "%"));
	fprintf(fp, "program_version:%s\n",	((ptr = pscGetInfo("program_version")) ? ptr : "%"));
	fprintf(fp, "device_name:%s\n",		((ptr = pscGetInfo("device_name")) ? ptr : "%"));
	fprintf(fp, "rom_code:%s\n",		((ptr = pscGetInfo("rom_code")) ? ptr : "%"));

	fprintf(fp, "handler_setup:%s\n",	((ptr = pscGetInfo("handler_setup")) ? ptr : "%"));
	fprintf(fp, "handler:%s\n",		((ptr = pscGetInfo("handler")) ? ptr : "%"));
	fprintf(fp, "package:%s\n",		((ptr = pscGetInfo("package")) ? ptr : "%"));
	fprintf(fp, "tdp_drw_nr:%s\n",		((ptr = pscGetInfo("tdp_drw_nr")) ? ptr : "%"));
	fprintf(fp, "card_drw_nr:%s\n",		((ptr = pscGetInfo("card_drw_nr")) ? ptr : "%"));

	fprintf(fp, "test_stage:%s\n",		((ptr = pscGetInfo("test_stage")) ? ptr : "%"));
	fprintf(fp, "test_code:%s\n",		((ptr = pscGetInfo("test_code")) ? ptr : "%"));
	fprintf(fp, "test_temperature:%s\n",	((ptr = pscGetInfo("test_temperature")) ? ptr : "%"));

	fprintf(fp, "sotf:%s\n",		((ptr = pscGetInfo("sotf")) ? ptr : "%"));
	fprintf(fp, "fast_mode:%s\n",		((ptr = pscGetInfo("fast_mode")) ? ptr : "%"));

	fprintf(fp, "datalog_rate:%s\n",	((ptr = pscGetInfo("datalog_rate")) ? ptr : "%"));
	fprintf(fp, "full_logging:%s\n",	((ptr = pscGetInfo("full_logging")) ? ptr : "%"));
	fprintf(fp, "partial_logging:%s\n",	((ptr = pscGetInfo("partial_logging")) ? ptr : "%"));

	fprintf(fp, "tester_nr:%s\n",		((ptr = pscGetInfo("tester_nr")) ? ptr : "%"));
	fprintf(fp, "testhead_nr:%s\n",		((ptr = pscGetInfo("testhead_nr")) ? ptr : "%"));

	fprintf(fp, "diffusion_center:%s\n",	((ptr = pscGetInfo("diffusion_center")) ? ptr : "%"));
	fprintf(fp, "process_code:%s\n",	((ptr = pscGetInfo("process_code")) ? ptr : "%"));
	fprintf(fp, "date_code:%s\n",		((ptr = pscGetInfo("date_code")) ? ptr : "%"));
	fprintf(fp, "wafer_layout:%s\n",	((ptr = pscGetInfo("wafer_layout")) ? ptr : "%"));
	fprintf(fp, "handler_id:%s\n",		((ptr = pscGetInfo("handler_id")) ? ptr : "%"));
	fprintf(fp, "tpd_id:%s\n",		((ptr = pscGetInfo("tdp_id")) ? ptr : "%"));
	fprintf(fp, "card_id:%s\n",		((ptr = pscGetInfo("card_id")) ? ptr : "%"));
	fprintf(fp, "lot_size:%s\n",		((ptr = pscGetInfo("lot_size")) ? ptr : "%"));
	fprintf(fp, "operator:%s\n",		((ptr = pscGetInfo("operator")) ? ptr : "%"));

	fprintf(fp, "psc_control:%s\n",		((ptr = pscGetInfo("psc_control")) ? ptr : "%"));

	fprintf(fp, "===================================================================\n\n");


	if (((ptr = pscGetInfo("pgdw")) != NULL) && (*ptr != '\0')) {
		fprintf(fp, "pgdw:%s\n",		((ptr = pscGetInfo("pgdw")) ? ptr : "%"));
	}
	
	
	fprintf(fp, "===================================================================\n\n");
	fprintf(fp, "===================================================================\n\n");

	/*** Copied from ev_summary_dlog.cxx with changes to variable names ----*/

	int 	site		= ValidSite(ev_AllSites) ? ev_AllSites : 0;	/* what is ValidSite?? */
	int 	TotalPassed	= dlog.GetTotalPassFinal(site);
	int 	TotalFailed	= dlog.GetTotalFailFinal(site);
	int	TotalTested	= TotalPassed + TotalFailed;
	double 	PassRatio	= (TotalTested > 0) ? ((double) TotalPassed * 100.0) / TotalTested : 0.0;
	double 	FailRatio	= (TotalTested > 0) ? ((double) TotalFailed * 100.0) / TotalTested : 0.0;

	fprintf(fp, " P/F   Test    Bin   Bin Name                             Count       Percent\n");
	fprintf(fp, "-------------------------------------------------------------------------------\n");

	for (int bin = 0; bin < dlog.GetNumberOfEntries(); ++bin) {
		fprintf(fp, "%4s   %5d   %5d   %-34s   %-10d %7.2f%%\n",
			dlog.GetDescription(bin),
			dlog.GetSoftBinNumber(bin),
			dlog.GetHardBinNumber(bin),
			dlog.GetSoftBinName(bin),
			dlog.GetFinalCount(bin, ev_AllSites),
			((TotalTested > 0) ? ((double) dlog.GetFinalCount(bin, ev_AllSites) * 100.0) / TotalTested : 0.0)
		);
	}
	fprintf(fp, "-------------------------------------------------------------------------------\n");

	fprintf(fp, "                                             Total Passed : %-10d %7.2f%%\n", TotalPassed, PassRatio);
	fprintf(fp, "                                             Total Failed : %-10d %7.2f%%\n", TotalFailed, FailRatio);
	fprintf(fp, "                                             Total Tested : %-10d\n\n", TotalTested);

} /*----------------------------------------------------------------------------*/





/*** Code section: enVision(++) class routines for Summaries (& helpers) -------*/

// changed by AS for R10.8 080501
//static void	Site_SummaryOutput(EV_SummaryDlog&dlog, FILE *fp, time_t clock)
static void	Site_SummaryOutput(EV_SummaryDlog&, FILE *fp, time_t )
{
 	char	*ptr;

	fprintf(fp, "\nPhilips envision SUMMARY\n");
	fprintf(fp, "\n========================\n\n\n");

	fprintf(fp, "psc_control:%s\n",		((ptr = pscGetInfo("psc_control")) ? ptr : "%"));
	fprintf(fp, "ev_release:%s\n",		((ptr = pscGetInfo("ev_release")) ? ptr : "%"));
	fprintf(fp, "start_time:%s\n",		((ptr = pscGetInfo("start_time")) ? ptr : "%"));
	fprintf(fp, "stop_time:%s\n",		((ptr = pscGetInfo("stop_time")) ? ptr : "%"));

	fprintf(fp, "product_groupname:%s\n",	((ptr = pscGetInfo("product_groupname")) ? ptr : "%"));
	fprintf(fp, "test_center:%s\n",		((ptr = pscGetInfo("test_center")) ? ptr : "%"));
	fprintf(fp, "lot_id:%s\n",		((ptr = pscGetInfo("lot_id")) ? ptr : "%"));
	fprintf(fp, "sublot_id:%s\n",		((ptr = pscGetInfo("sublot_id")) ? ptr : "%"));
	fprintf(fp, "wafer_id:%s\n",		((ptr = pscGetInfo("wafer_id")) ? ptr : "%"));

	fprintf(fp, "base_program_name:%s\n",	((ptr = pscGetInfo("base_program_name")) ? ptr : "%"));
	fprintf(fp, "program_version:%s\n",	((ptr = pscGetInfo("program_version")) ? ptr : "%"));
	fprintf(fp, "device_name:%s\n",		((ptr = pscGetInfo("device_name")) ? ptr : "%"));
	fprintf(fp, "rom_code:%s\n",		((ptr = pscGetInfo("rom_code")) ? ptr : "%"));

	fprintf(fp, "handler_setup:%s\n",	((ptr = pscGetInfo("handler_setup")) ? ptr : "%"));
	fprintf(fp, "handler:%s\n",		((ptr = pscGetInfo("handler")) ? ptr : "%"));
	fprintf(fp, "package:%s\n",		((ptr = pscGetInfo("package")) ? ptr : "%"));
	fprintf(fp, "tdp_drw_nr:%s\n",		((ptr = pscGetInfo("tdp_drw_nr")) ? ptr : "%"));
	fprintf(fp, "card_drw_nr:%s\n",		((ptr = pscGetInfo("card_drw_nr")) ? ptr : "%"));

	fprintf(fp, "test_stage:%s\n",		((ptr = pscGetInfo("test_stage")) ? ptr : "%"));
	fprintf(fp, "test_code:%s\n",		((ptr = pscGetInfo("test_code")) ? ptr : "%"));
	fprintf(fp, "test_temperature:%s\n",	((ptr = pscGetInfo("test_temperature")) ? ptr : "%"));

	fprintf(fp, "sotf:%s\n",		((ptr = pscGetInfo("sotf")) ? ptr : "%"));
	fprintf(fp, "fast_mode:%s\n",		((ptr = pscGetInfo("fast_mode")) ? ptr : "%"));

	fprintf(fp, "datalog_rate:%s\n",	((ptr = pscGetInfo("datalog_rate")) ? ptr : "%"));
	fprintf(fp, "full_logging:%s\n",	((ptr = pscGetInfo("full_logging")) ? ptr : "%"));
	fprintf(fp, "partial_logging:%s\n",	((ptr = pscGetInfo("partial_logging")) ? ptr : "%"));

	fprintf(fp, "tester_nr:%s\n",		((ptr = pscGetInfo("tester_nr")) ? ptr : "%"));
	fprintf(fp, "testhead_nr:%s\n",		((ptr = pscGetInfo("testhead_nr")) ? ptr : "%"));

	fprintf(fp, "diffusion_center:%s\n",	((ptr = pscGetInfo("diffusion_center")) ? ptr : "%"));
	fprintf(fp, "process_code:%s\n",	((ptr = pscGetInfo("process_code")) ? ptr : "%"));
	fprintf(fp, "date_code:%s\n",		((ptr = pscGetInfo("date_code")) ? ptr : "%"));
	fprintf(fp, "wafer_layout:%s\n",	((ptr = pscGetInfo("wafer_layout")) ? ptr : "%"));
	fprintf(fp, "handler_id:%s\n",		((ptr = pscGetInfo("handler_id")) ? ptr : "%"));
	fprintf(fp, "tpd_id:%s\n",		((ptr = pscGetInfo("tdp_id")) ? ptr : "%"));
	fprintf(fp, "card_id:%s\n",		((ptr = pscGetInfo("card_id")) ? ptr : "%"));
	fprintf(fp, "lot_size:%s\n",		((ptr = pscGetInfo("lot_size")) ? ptr : "%"));
	fprintf(fp, "operator:%s\n",		((ptr = pscGetInfo("operator")) ? ptr : "%"));

	fprintf(fp, "psc_control:%s\n",		((ptr = pscGetInfo("psc_control")) ? ptr : "%"));

	fprintf(fp, "===================================================================\n\n");
  

	if (((ptr = pscGetInfo("pgdw")) != NULL) && (*ptr != '\0')) {
		fprintf(fp, "pgdw:%s\n",		((ptr = pscGetInfo("pgdw")) ? ptr : "%"));
	}
	
	
	fprintf(fp, "===================================================================\n\n");
	fprintf(fp, "===================================================================\n\n");

    	boolean SBRPerSite = EV_CURTP->GetUpdateBreakout();
    	int BinIndex = 0;
    

    	BaseSymbol *BinsList[MaxSWBins];                                    // declare BinsList array
    	memset( BinsList, 0, sizeof( BinsList ));
    	int NumSWBins = EV_GetObjectPtrList(BinsList, MaxSWBins, EV_BIN);   // get all EV_BIN objects, put into BinsList
    	int total_cnt = 0;
    	int grand_total_cnt = 0;
	double PassRatio,FailRatio;

    	char bin_num_str[6] = "";
    	char percent_str[7] = "";

    	SBR_record.head_num = SBRPerSite ? (EV_CURTP->GetHead()+1):255;

    	ev_SiteInfo &LoadedSites = EV_CURTP->GetLoadedSites();              // get LoadedSites
    	ev_SiteIterator nSites (&LoadedSites);

    	int first_site_flag = 0;
    	DevicePasses[0] = 0;
    	DeviceFails[0] = 0;
    	for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
        	if (SBRPerSite) SBR_record.site_num = site; else
            	SBR_record.site_num = 0;

        	if (SBRPerSite)
                	fprintf(fp, "\nSoftware Bin Summary for Head %d, Site %d:\n",
                        	SBR_record.head_num, SBR_record.site_num);
        	else
                	fprintf(fp, "\nSoftware Bin Summary for all Sites:\n");

          
	    	fprintf(fp, " P/F   Test    Bin   Bin Name                             Count       Percent\n");
	    	fprintf(fp, "-------------------------------------------------------------------------------\n");


        	// first sum up total device count for all bins so we can figure the
        	// percentages later...
        	total_cnt = 0;
		
        	
        	for (BinIndex = 0; (BinIndex < NumSWBins); BinIndex++)
        	{
            		EVO_Bin *BinPtr = (EVO_Bin *) BinsList[BinIndex];
            		if (BinPtr != NULL)
            		{
                		if (SBRPerSite)
                    			total_cnt += BinPtr->GetPerSiteCount(site);
                		else
                    			total_cnt += BinPtr->GetCount();
            		}
        	}

        	DevicePasses[site] = 0;
        	DeviceFails[site] = 0;
        	for (BinIndex = 0; (BinIndex < NumSWBins); BinIndex++)
        	{        // iterate thru bins_list array
            		EVO_Bin *BinPtr = (EVO_Bin *) BinsList[BinIndex];
            		if (BinPtr != NULL)
            		{
                		SBR_record.sbin_num = BinPtr->GetSoftBinNumber();
                		if (SBRPerSite)
                    			SBR_record.sbin_cnt = BinPtr->GetPerSiteCount(site);
                		else
                    		SBR_record.sbin_cnt = BinPtr->GetCount();
                		if (BinPtr->GetBinType() == EVB_PASS)
                		{
                    			SBR_record.sbin_pf = 'P';
                    			if (SBRPerSite)
                        			DevicePasses[site] += BinPtr->GetPerSiteCount(site);
                    			if (!first_site_flag)
                        			DevicePasses[0] += BinPtr->GetCount();   // only get all-sites count once
                		} else
                    			if (BinPtr->GetBinType() == EVB_FAIL) {
                        			SBR_record.sbin_pf = 'F';
                        			if (SBRPerSite)
                            				DeviceFails[site] += BinPtr->GetPerSiteCount(site);
                        			if (!first_site_flag)
                            			DeviceFails[0] += BinPtr->GetCount();    // only get all-sites count once
                    			}
                    			else
                        			SBR_record.sbin_pf = ' ';  // update Passes or Fails ?

	                safecpy(SBR_record.sbin_nam, BinPtr->GetName());
	
	                if(SBR_record.sbin_num == NOSWBIN)
        	        	strcpy(bin_num_str, "  N/A");
                	else
				sprintf(bin_num_str, "%5d", SBR_record.sbin_num);

                	if(total_cnt)
                    		sprintf(percent_str, "%6.2f",((float)SBR_record.sbin_cnt / (float)total_cnt)* 100.0);
                	else
                   		strcpy(percent_str, "   N/A");

				fprintf(fp, "%c   %5s   %5s   %-34s   %-10d %s\n",SBR_record.sbin_pf,
			   	bin_num_str,bin_num_str,SBR_record.sbin_nam,SBR_record.sbin_cnt,percent_str);
            		}
        	}
        	first_site_flag++;


    
		PassRatio	= (total_cnt > 0) ? ((double) DevicePasses[site] * 100.0) / total_cnt : 0.0;
		FailRatio	= (total_cnt > 0) ? ((double) DeviceFails[site] * 100.0) / total_cnt : 0.0;
	
        	fprintf(fp, "-------------------------------------------------------------------------------\n");
		fprintf(fp, "Total Pass                                               %d         %7.2f%%\n",DevicePasses[site],PassRatio);
		fprintf(fp, "Total Fail                                               %d         %7.2f%%\n",DeviceFails[site],FailRatio);
		fprintf(fp, "Total Total                                              %d       \n",total_cnt);	
		fprintf(fp, "-------------------------------------------------------------------------------\n");

		grand_total_cnt = grand_total_cnt + total_cnt; 

        	if (!SBRPerSite) break;
	} // for (site)


	PassRatio	= (grand_total_cnt > 0) ? ((double) DevicePasses[0] * 100.0) / grand_total_cnt : 0.0;
	FailRatio	= (grand_total_cnt > 0) ? ((double) DeviceFails[0] * 100.0) / grand_total_cnt : 0.0;

	fprintf(fp, "\n");
	fprintf(fp, "\n");
	fprintf(fp, "\n");
	fprintf(fp, "-------------------------------------------------------------------------------\n");
	fprintf(fp, "--------------------------- Grand Total (All Sites) --------------------------\n");
	fprintf(fp, "-------------------------------------------------------------------------------\n");
	fprintf(fp, "\n");

	fprintf(fp, "-------------------------------------------------------------------------------\n");
	fprintf(fp, "Total Pass                                               %d         %7.2f%%\n",DevicePasses[0],PassRatio);
	fprintf(fp, "Total Fail                                               %d         %7.2f%%\n",DeviceFails[0],FailRatio);
	fprintf(fp, "Total Total(all sites)                                   %d         \n",grand_total_cnt);
	fprintf(fp, "-------------------------------------------------------------------------------\n");


	/* If pwgdw defined then show calculation */
	if (((ptr = pscGetInfo("pgdw")) != NULL) && (*ptr != '\0')) {

		/* convert to integer, use previously defined var for this... */
		grand_total_cnt = atoi(ptr);

		if (grand_total_cnt > 0) {
		
			PassRatio	= (grand_total_cnt > 0) ? ((double) DevicePasses[0] * 100.0) / grand_total_cnt : 0.0;
			FailRatio	= (grand_total_cnt > 0) ? ((double) DeviceFails[0] * 100.0) / grand_total_cnt : 0.0;


			fprintf(fp, "\n");
			fprintf(fp, "\n");
			fprintf(fp, "\n");
			fprintf(fp, "-------------------------------------------------------------------------------\n");
			fprintf(fp, "--------------------------- PGDW Aligned Total (All Sites) --------------------------\n");
			fprintf(fp, "-------------------------------------------------------------------------------\n");
			fprintf(fp, "\n");

			fprintf(fp, "-------------------------------------------------------------------------------\n");
			fprintf(fp, "Total Pass                                               %d         %7.2f%%\n",DevicePasses[0],PassRatio);
			fprintf(fp, "Total Fail                                               %d         %7.2f%%\n",DeviceFails[0],FailRatio);
			fprintf(fp, "Total Total(all sites)                                   %d         \n",grand_total_cnt);
			fprintf(fp, "--------------------------------------------------------------------------------\n");
		}
	}
}


// changed by AS for R10.8 070501
//void	STDF4::Summary(EV_SummaryDlog&dlog, FILE*fout, boolean immediate, void*ptr)
void	STDF4::Summary(EV_SummaryDlog&dlog, FILE*, boolean , void*)
{
	char 		filename_open[_POSIX_PATH_MAX],
			filename_locked[_POSIX_PATH_MAX],
			buf[_POSIX_PATH_MAX],
			*sptr;
	FILE 		*file;
	struct timeval	StopTime;			/* *Local* finish time	*/
	
//	int		Site_summary,No_of_loaded_sites;
//	char		*Site_summary_string;
//	char		checking_psc_parameters[_POSIX_PATH_MAX];
	

	if (TRACING) {
		sprintf(errbuf, "STDF4::Summary: Here I am.\n");
		printtrace(errbuf);
	}
	/*** Obtain the finish time of this job --------------------------------*/

	gettimeofday(&StopTime, NULL);
	strcpy(buf, ctime(&StopTime.tv_sec));

	sptr	= strchr(buf, '\n');
	*sptr	= '\0';

	(void)	pscSetInfo("stop_time", buf);

	/*** Close the STDF file (incl. flush of postamble records) ------------*/


	STDFclose(dlog, StopTime.tv_sec);

	/*** Check whether something was tested at all -------------------------*/

	if (pscCmpInfo(PSC_STATUS, TESTDONE) != TRUE) {
		if (TRACING) {
			sprintf(errbuf, "STDF4::Summary: Finished (nothing to do).\n");
			printtrace(errbuf);
		}
		return;
	}
	/*** Make sure summary counters get cleared after dumping to disk ------*/

	EV_CURTP->SetClearFinal(TRUE);
	EV_CURTP->SetClearPartial(TRUE);


	/*** Construct summary's filename --------------------------------------*/


	strcpy(filename_locked, ((sptr = pscGetInfo(TDF_DIRECTORY)) ? sptr : "/tmp"));
	strcat(filename_locked, "/");
	strcat(filename_locked, ((sptr = pscGetInfo(TDF_FILE_NAME_POST)) ? sptr : "junk"));
	

	fprintf(stderr,"summary: TDF_FILE_NAME_POST	%s\n",filename_locked);

	strcat(filename_locked, ".sum");

	strcpy(filename_open, filename_locked);
	strcat(filename_open, "_inc");

	if ((file = fopen(filename_open, "w")) == NULL) {
		sprintf(errbuf, "Can't open summary file: %s\nUsing DataViewer as fallback\n", filename_open);
		(void)	warning(__LINE__);
		file	= stderr;
	}
	SummaryOutput(dlog, file, StopTime.tv_sec);	/* Dump Summary	*/

	if (file != stderr) {
		fclose(file);			/* close summary file	*/
	}
	rename(filename_open, filename_locked);
		
	
        /* Code for Summary by Site  basically a repeat of abouve code, but   */   
	/* calls site_summary and opens a filename with _persite as extension.*/

	/*** Construct summary's filename --------------------------------------*/

	strcpy(filename_locked, ((sptr = pscGetInfo(TDF_DIRECTORY)) ? sptr : "/tmp"));
	strcat(filename_locked, "/");
	strcat(filename_locked, ((sptr = pscGetInfo(TDF_FILE_NAME_POST)) ? sptr : "junk"));
	
	
	strcat(filename_locked, ".sum_persite");

	strcpy(filename_open, filename_locked);
	strcat(filename_open, "_inc");

	if ((file = fopen(filename_open, "w")) == NULL) {
		sprintf(errbuf, "Can't open summary file: %s\nUsing DataViewer as fallback\n", filename_open);
		(void)	warning(__LINE__);
		file	= stderr;
	}
	Site_SummaryOutput(dlog, file, StopTime.tv_sec);	/* Dump Summary	*/

	if (file != stderr) {
		fclose(file);			/* close summary file	*/
	}
	rename(filename_open, filename_locked);
	
	

	
	
#if     (NEED_SUMMARY_ON_PAPER == TRUE)

	if (getenv("SUMMARY_PRINT") && (file != stderr)) {
		char	command[_POSIX_PATH_MAX];

		if	(access(getenv("SUMMARY_PRINT"), X_OK) == 0) {
			strcat(strcpy(command, SUMMARY_PRINT), " ");
		} elif	(access("/usr/ucb/lpr", X_OK) == 0) {
			strcpy(command, "/usr/ucb/lpr ");
		} elif	(access("/usr/bin/lp", X_OK) == 0) {
			strcpy(command, "/usr/bin/lp ");
		} elif	(access("/bin/lp", X_OK) == 0) {
			strcpy(command, "/bin/lp ");
		} else {
			sprintf(errbuf, "Can't print summary file: %s\n", filename_locked);
			(void)	warning(__LINE__);
			command[0] = '\0';
		}

		if (command[0]) {
			system(strcat(command, filename_locked));
		}

	}
#endif

#if	(CUT_ZERO_PERCENT == TRUE)  
        if (getenv("CUT_ZERO_COMMAND") && (file != stderr)) {
              char    command[_POSIX_PATH_MAX];

              if      (access(CUT_ZERO_COMMAND, X_OK) == 0) {
        	      strcat(strcpy(command, CUT_ZERO_COMMAND), " ");
              }

              if (command[0]) {
        	      system(strcat(command, filename_locked));

              sprintf(errbuf, "STDF4:: command %s ...	filename%s\n",command,filename_locked);
              printtrace(errbuf);
              }
              //system(strcat(/export/home/superuse/Fusion/PSK/bin/fusionsummary,filename_locked) ;	 
        }


#endif




	/*** Leave status for following events: In general, invoking Summary ---*/
	/*** means to stop the actual lot. Exception: End-Of-Wafer signals -----*/
	/*** just end the wafer, not the whole lot. As The ::Wafer() method is -*/
	/*** called after the ::Summary() method, we keep it simple and always -*/
	/*** assume End-Of-Lot and let the ::Wafer() method overwrite that. ----*/

                
//	Changed back by AS 28.1.02, after each wafer the Query call should come up                
//      strcpy(checking_psc_parameters,pscGetInfo("test_stage"));	
			
//	if (checking_psc_parameters[0] != 'w' ) {
		(void)	pscSetInfo(PSC_STATUS, LOT_INIT);
//	}
//	else
//	{
//	        (void)	pscSetInfo(PSC_STATUS, WAF_INIT);
//	}



	
	

	/*** That's it ! -------------------------------------------------------*/

	if (TRACING) {
		sprintf(errbuf, "STDF4::Summary: Finished.\n");
		printtrace(errbuf);
	}
} /*----------------------------------------------------------------------------*/

/*** Code section: Standard enVision(++) class routines for (Op-Tool) events ---*/

// changed by AS for R10.8 070501
//void	STDF4::Wafer(EV_WaferDlog&dlog, FILE*fout, boolean immediate, void*ptr)
void	STDF4::Wafer(EV_WaferDlog&, FILE*, boolean , void*)
{
	if (TRACING) {
		sprintf(errbuf, "STDF4::Wafer: Here I am.\n");
		printtrace(errbuf);
	}
	/*** Overwrite LOT_INIT from ::Summary() with WAF_INIT -----------------*/

	(void)	pscSetInfo(PSC_STATUS, WAF_INIT);

	/*** That's it ! -------------------------------------------------------*/

	if (TRACING) {
		sprintf(errbuf, "STDF4::Wafer: Finished.\n");
		printtrace(errbuf);
	}
} /*----------------------------------------------------------------------------*/

// changed by AS for R10.8 070501
//void	STDF4::Release(EV_ReleaseDlog&dlog,FILE*fout,boolean immediate,void*ptr)
void	STDF4::Release(EV_ReleaseDlog& ,FILE*, boolean ,void* )
{
	if (TRACING) {
		sprintf(errbuf, "STDF4::Release: Here I am.\n");
		printtrace(errbuf);
	}
	/*** That's it ! -------------------------------------------------------*/

	if (TRACING) {
		sprintf(errbuf, "STDF4::Release: Finished.\n");
		printtrace(errbuf);
	}
} /*----------------------------------------------------------------------------*/

// changed by AS for R10.8 070501
//void	STDF4::Reset(EV_ResetDlog&dlog,FILE*fout,boolean immediate,void*ptr)
void	STDF4::Reset(EV_ResetDlog& ,FILE*,boolean ,void* )
{
// Defined But Not Used Error in R10.8		BaseSymbol	*BinsList[MaxSWBins];
// Defined But Not Used Error in R10.8		int		BinIndex, NumSWBins;

	if (TRACING) {
		sprintf(errbuf, "STDF4::Reset: Here I am.\n");
		printtrace(errbuf);
	}
	/*** Discard datalogging results ---------------------------------------*/
	
#if     (RESET_BUTTON == TRUE)


	if (reset_occured == TRUE) {
	
		STDFdiscard(dlog);
	
		/*** Discard summary results -------------------------------------------*/
	
		EV_CURTP->SetTotalPass(0);		/* partial result's counts	*/
		EV_CURTP->SetTotalFail(0);
	
		EV_CURTP->SetTotalPassFinal(0);		/* final result's counts	*/
		EV_CURTP->SetTotalFailFinal(0);
	
		ev_SiteInfo &LoadedSites = EV_CURTP->GetLoadedSites();
		ev_SiteIterator nSites (&LoadedSites);
	
		for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
	
			EV_CURTP->SetTotalPass(0, site);	/* partial result	*/
			EV_CURTP->SetTotalFail(0, site);
	
			EV_CURTP->SetTotalPassFinal(0, site);	/* final result		*/
			EV_CURTP->SetTotalFailFinal(0, site);
		}
		/*** Clear all per-bin counters ----------------------------------------*/
	
		NumSWBins	= EV_GetObjectPtrList(BinsList, MaxSWBins, EV_BIN);
	
		for (BinIndex = 0; BinIndex < NumSWBins; ++BinIndex) {
			EVO_Bin	*BinPtr	= (EVO_Bin *) BinsList[BinIndex];
	
			if (BinPtr) {
				BinPtr->ResetCounts();
				BinPtr->ResetFinalCounts();
			}
		}
		/*** Leave status for following functions ------------------------------*/
		/*** Sideeffect (appreciated !!!): Prevents dumping summaries ----------*/
	
		(void)	pscSetInfo(PSC_STATUS, LOT_INIT);
			
		reset_occured = FALSE;
	
	}

#endif

	/*** That's it ! -------------------------------------------------------*/



	if (TRACING) {
		sprintf(errbuf, "STDF4::Reset: Finished.\n");
		printtrace(errbuf);
	}

} /*----------------------------------------------------------------------------*/

const char*	STDF4::CompileDate()	// const
{
	return(__DATE__ " " __TIME__);

} /*----------------------------------------------------------------------------*/

/*** Code section: Routines dealing with the STDF4 file ------------------------*/

/* This has been out-sourced for maintainability reasons. Disadvantage: The	*/
/* Makefile doesn't properly handle changes made to the included file. Delete	*/
/* the STDF4.o before starting make !						*/

#include	"STDF4io.ixx"

/*** Code section: Standard enVision(++) class routines for Test results -------*/

/* This has been out-sourced for maintainability reasons. Disadvantage: The	*/
/* Makefile doesn't properly handle changes made to the included file. Delete	*/
/* the STDF4.o before starting make !						*/

#include	"STDF4tests.ixx"

/*** Code section: Helpers for `philips.info' data space consistancy -----------*/

static int	evalLoggingOptions(char *log)
{
	int	flags	= 0;

	if (log) {
		while (*log) {
			switch (*log) {
			case 'F':	flags	|= FCPass;	break;
			case 'P':	flags	|= DCPass;	break;
			case 'f':	flags	|= FCFail;	break;
			case 'p':	flags	|= DCFail;	break;
			}
			++log;
		}
	}
	return(flags);

} /*----------------------------------------------------------------------------*/

static char	*setLoggingOptions(char *log, char *def)
{
	static char	buf[8];
	int		i;

	strcpy(buf, def);

	if (log) {
		while (*log) {
			if (strchr(buf, *log) == NULL) {
				buf[i = strlen(buf)] = *log;
				buf[i + 1] = '\0';
			}
			++log;
		}
	}
	return(buf);

} /*----------------------------------------------------------------------------*/

static void	preset_dataspace(void)
{
	boolean OK	= TRUE;
	char	*ptr;

// changed by AS for R10.8 070501
//	char	buf[_POSIX_PATH_MAX];

	/*** Setup initial content of all items in data space ------------------*/

#define	preset_psc_info(name)	\
	(void)	pscSetInfo(name, ((ptr = pscGetInfo(name)) ? ptr : "%"))

	preset_psc_info("psc_control");
	preset_psc_info("ev_release");
	preset_psc_info("product_groupname");
	preset_psc_info("test_center");
	preset_psc_info("lot_id");
	preset_psc_info("sublot_id");
	preset_psc_info("wafer_id");
	preset_psc_info("program_name");
	preset_psc_info("device_name");
	preset_psc_info("rom_code");
	preset_psc_info("handler");
	preset_psc_info("package");
	preset_psc_info("tdp_drw_nr");
	preset_psc_info("crd_drw_nr");
	preset_psc_info("card_drw_nr");
	preset_psc_info("test_stage");
	preset_psc_info("test_code");
	preset_psc_info("test_temperature");
	preset_psc_info("sotf");
	preset_psc_info("fast_mode");
	preset_psc_info("datalog_rate");
	preset_psc_info("tester_nr");
	preset_psc_info("testhead_nr");
	preset_psc_info("diffusion_center");
	preset_psc_info("process_code");
	preset_psc_info("date_code");
	preset_psc_info("wafer_layout");
	preset_psc_info("handler_id");
	preset_psc_info("tdp_id");
	preset_psc_info("card_id");
	preset_psc_info("lot_size");
	preset_psc_info("operator");

	/*** The following should have been setup by the test program itself ---*/

//AWB	preset_psc_info("base_program_name");	TP only !!!
//AWB	preset_psc_info("program_version");	TP only !!!
//AWB	preset_psc_info("handler_setup");	TP only !!!
//AWB	preset_psc_info("full_logging");	TP only !!!
//AWB	preset_psc_info("partial_logging");	TP only !!!

#undef	preset_psc_info

} /*----------------------------------------------------------------------------*/

/*** EOF -----------------------------------------------------------------------*/

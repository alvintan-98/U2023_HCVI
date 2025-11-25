/*****************************************************************************************

  Module      : sred_STDFV4_BinaryDL.cxx
  Purpose     : DatalogFormat file sred_STDFV4_BinaryDL
  History     :
                970730  wmk  Rev0.1  Original coding.
                971204  wmk          Changed type of c1_string from c1_string[2] to char (single char). This affected
	                                  MIR.mode_cod/rtst_cod/prot_cod/cmod_cod, MRR.disp_cod, HBR.hbin_pf,
			                            SBR.sbin_pf, WCR.wf_flat/pos_x/pos_y, and TSR.test_typ.
                991103  vas          Revised calls to EV_FrequencyDlog::GetValue() (SPR LTXun007349).
                000228  cjp          Added special data collection for TI.
                000918  mjf          Added code to parse program name into correct sas variables

  Limitations :
  o
  o
  o

  Using TR_DEBUG1 to output STDF record data in Ev_exec. To invoke:
    %shmem bits +Cx ghost 0x8000


 *****************************************************************************************/

#include "sred_STDFV4_BinaryDL.hxx"
#include "sred_STDFV4_BinaryDL.mid"

#include <math.h>
#include <time.h>
#include <search.h>
#include <TestProg.hxx>
#include <VirtArray.hxx>
#include <WaferDescriptor.hxx>
#include <evc_Pgid.hxx>
#include <evc_RunTime.hxx>
#include <ev_datalog.hxx>
#include <DlogTestId.hxx>
#include <TestId.hxx>
#include <evc_Log.hxx>
#include <rtts_stubs.h>
#include <rtus_stubs.h>

#include <Levels.hxx>
#include "STDFV4_records_declarations.h"

#include <evxa/ProgramControl.hxx>
#include <evxa/TestheadConnection.hxx>
#include <evxa/EVX_Types.hxx>
#include <evxa/EVXA_Structs.hxx>

EV_SCCS_STRINGS (SCCS_sred_STDFV4_BinaryDL_CXX, "%Z% %G% %I% %M% LTX")

#define   REV         "R1.0"

#define   MaxSWBins    1024                     // 4096
#define   NOSWBIN     65535
#define   NOPARTCNT  4294967295

// default formats for MPR/PTR test_txt fields...
#define   DFLT_TEST_TXT_FORMAT_3 "%s | %s | %s"
#define   DFLT_TEST_TXT_FORMAT_4 "%s | %s | %s | %s"

FILE          *STDF_FILE;
char          STDF_filename[100];
char          STDF_flowpath[100];
char          STDF_difflot[100];
char          STDF_smslot[100];
char          STDF_filename_opened[100];
char          STDF_filename_locked[100];
char          STDF_oldlotid[100];
char          STDF_newlotid[100];

boolean       ATDF_format = FALSE;
char          ATDF_filename_opened[100];
FILE          *ATDF_FILE;

boolean       debug = FALSE;
char          start_date_stamp[14];
char          part_date_stamp[15];
boolean       WaferSort = FALSE;

static char   *output_file_name;                // passed in as correct fout?
static int    stdf_file_open;                   // 0 = file closed, 1 = file open
static boolean UserSpecifiedFile;               // 1 = STDF file specified in I/O Streams pop-up, 0 = STDF filename is auto-generated
static int    NumPartsTested[ev_MaxSite+1];
static int    NumPartsRetested[ev_MaxSite+1];
static int    NumPartsPassed[ev_MaxSite+1];
static int    NumTestsExecuted[ev_MaxSite+1];
static int    DevicePasses[ev_MaxSite+1];             // [0] for all-site counts
static int    DeviceFails[ev_MaxSite+1];

static char   rtn_stat_array[512];                      // half of tester
static short  rtn_indx_array[EV_NUM_LOGIC_PINS];
static float  rtn_rslt_array[EV_NUM_LOGIC_PINS];

VInt2dArray   PMRIndexLUT(0, 200, 200, ev_MaxSite+1, ev_MaxSite+1);                 // initialize PMRIndex LookUpTable array
                                                                                    // the array content is a pointer to a TSR_record structure.
static TSR_record_table TSR_records;

struct TSR_record_t *TSR_record_ptr;

static int TSR_by_site = FALSE;

enum PTR_ParmFlagBit {
    MEAS_EQ_HI_LIMIT  = 128,
    MEAS_EQ_LO_LIMIT  =  64,
    PASS_ALT_LIMITS   =  32,
    MEAS_LT_LO_LIMIT  =  16,
    MEAS_GT_HI_LIMIT  =   8,
    OSC_DETECT        =   4,
    DRIFT_ERROR       =   2,
    SCALE_ERROR       =   1
};
enum PTR_OptFlagBit {
    NO_HI_LIMIT        = 128,
    NO_LO_LIMIT        =  64,
    NO_HI_SPEC_LIMIT   =   8,
    NO_LO_SPEC_LIMIT   =   4,
    PTR_RESERVED_BIT_1  =  2
};
enum FTR_OptFlagBit {
    FTR_RESERVED_BIT_7 = 128,
    FTR_RESERVED_BIT_6 =  64,
    VECT_OFF_INVALID   =  32,
    XYFAIL_AD_INVALID  =  16,
    NUM_FAIL_INVALID   =   8,
    REPT_CNT_INVALID   =   4,
    REL_VADR_INVALID   =   2,
    CYCL_CNT_INVALID   =   1
};
enum TSR_OptFlagBit {
    TSR_RESERVED_BIT_7= 128,
    TSR_RESERVED_BIT_6=  64,
    TST_SQRS_INVALID  =  32,
    TST_SUMS_INVALID  =  16,
    TSR_RESERVED_BIT_3=   8,
    TEST_TIM_INVALID  =   4,
    TEST_MAX_INVALID  =   2,
    TEST_MIN_INVALID  =   1
};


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


static int GetScale(const float test_results);
static int GetScaleFromUnits(const float test_results,
                             const char *units_in, char *units_out,
                             int &autoscale, const int intval = FALSE);
static void set_record_limits(int mpr_rec, double min, double max,
                              int autoscale = TRUE, int intval = FALSE);
static void update_TSR_record(int site, char TestType, int TestID, char* TestName, boolean TestResult, float TestValue);
static void update_TSR_record(int site, char TestType, int TestID, char* TestName, int k_ResultCount, char *TSR_kResults_ptr, float *TSR_kValues_ptr);
static void update_TSR_record(int site, char TestType, int TestID, char* TestName, boolean TestResult);
static void clear_TSR_record();
static int compare_TSR_records(void *p1, void *p2);
static int compare_TSR_records_by_site(void *p1, void *p2);
static void write_one_TSR_record(const void *vr, VISIT order, int level);

const double  BADNUM = -9999999.0;
const char * GetExprStr(const char *ExprName, const char * Default);
double       GetExprVal(const char *ExprName, ev_SiteNumber site, double Default);

static void writeSTDF_datafield (char *address, int length)
{
    if (stdf_file_open) {
        if (UserSpecifiedFile) {
	}

	if (fwrite((char *)address, (int)length, 1, STDF_FILE) == 0) {
	    if (ferror(STDF_FILE))                                       // check if write error
	        fprintf(stderr, "Can't write to output file %s\n", output_file_name);
	}
    }
}

// Convert string to string with byte count in char[1] ---------------------
static void writeSTDF_var_datafield (char *address, int length)
{
    if (stdf_file_open) {
        int single_byte = 1;
	char length_string = (char)length;
	if (fwrite((char *)&length_string, (int)single_byte, 1, STDF_FILE) == 0) {
	    if (ferror(STDF_FILE))                                       // check if write error
	        fprintf(stderr, "Can't write to output file %s\n", output_file_name);
	}
	if (length > 0) {
	    if (fwrite((char *)address, (int)length, 1, STDF_FILE) == 0) {
	        if (ferror(STDF_FILE))                                   // check if write error
		    fprintf(stderr, "Can't write to output file %s\n", output_file_name);
	    }
	}
    }
}

// Convert string to string with byte count in char[1] ---------------------
static void writeSTDF_bit_encoded_datafield (char *address, int length)
{
    if (stdf_file_open) {
        int double_byte = 2;
	char length_string = (char)length;
	if (fwrite((char *)&length_string, (int)double_byte, 1, STDF_FILE) == 0) {
	    if (ferror(STDF_FILE))                                       // check if write error
	        fprintf(stderr, "Can't write to output file %s\n", output_file_name);
	}
	if (length > 0) {
	    if (fwrite((char *)address, (int)length, 1, STDF_FILE) == 0) {
	        if (ferror(STDF_FILE))                                   // check if write error
		    fprintf(stderr, "Can't write to output file %s\n", output_file_name);
	    }
	}
    }
}

static void open_STDF_file()
{
    UserSpecifiedFile = 0;                                              // initialize UserSpecifiedFile

    // Check to see whether User has specified a .std file via the OpTool/Setup/IOStreams pop-up

    // Find out which dlogN has been assigned to "sred_STDFV4_BinaryDL" in the EVX Dlog Datalog Setup pop-up
    tr_sem_c lock_sem(SHM_ONLY);
    int Selected_dlogN, NumOfDatalogTags;
    NumOfDatalogTags = 10;                                  // system const somewhere?
    EVO_DLMid1d *immed = EV_CURTP->GetImmediateArray();
    EVO_DLMid1d *buff  = EV_CURTP->GetBufferedArray();

    if (TR_DEBUG(GHOST, BIT_15, 0)) { fprintf(stderr, "Datalog Index  Immediate        Buffered\n"); }
    for (int dlogN = 0; dlogN < NumOfDatalogTags; dlogN++) {
        if (TR_DEBUG(GHOST, BIT_15, 0)) { fprintf(stderr, "dlog%-11d", dlogN); }
	if (immed != NULL) {
	    if ((*immed)[dlogN].dref()->GetName() != NULL) {
	        if (!strcmp((*immed)[dlogN].dref()->GetName(), "sred_STDFV4_BinaryDL")) { Selected_dlogN = dlogN; }
	    }
	    if (TR_DEBUG(GHOST, BIT_15, 0)) { fprintf(stderr, "%-17s", ((*immed)[dlogN].dref()->GetName()) ? ((*immed)[dlogN].dref()->GetName()) : ""); }
	}
	if (buff != NULL) {
	    if ((*buff)[dlogN].dref()->GetName() != NULL) {
	        if (!strcmp((*buff)[dlogN].dref()->GetName(), "sred_STDFV4_BinaryDL")) { Selected_dlogN = dlogN; }
	    }
	    if (TR_DEBUG(GHOST, BIT_15, 0)) { fprintf(stderr, "%-17s", ((*buff)[dlogN].dref()->GetName()) ? ((*buff)[dlogN].dref()->GetName()) : ""); }
	}
	if (TR_DEBUG(GHOST, BIT_15, 0)) { fprintf(stderr, "\n"); }
    }
    if (TR_DEBUG(GHOST, BIT_15, 0)) { fprintf(stderr, "sred_STDFV4_BinaryDL has been assigned to dlog%d\n", Selected_dlogN); }

    // To be safe, do not cache the ProgramControl pointer as it gets re-instantiated after a reset occurs,
    // so old values will be invalid.
    ProgramControl *PrgCtrlPtr = EV_CURTP->GetProgramControlPtr();
    if (PrgCtrlPtr) {                                                   // if the PrgCtrlPtr is valid
	TestheadConnection *THCPtr = PrgCtrlPtr->getTestheadConnection();  // get the handle to the TestheadConnection object
	if (THCPtr) {                                                   // if the pointer is valid
	    char          clientName[MAX_CLIENT_NAME];
	    EV_IO_TYPE    io_type  = EV_IO_TYPE_BEGIN;
	    EV_IO_FLUSH   io_flush = EV_IO_FLUSH_BEGIN;
	    long unsigned stream   = 0;
	    char          apath[MAXPATHLEN];
	    long          pid      = 0;

	    int col, num_columns = THCPtr->getNumClients();             // get number of columns defined in I/O Streams pop-up
	    if (TR_DEBUG(GHOST, BIT_15, 0)) { fprintf(stderr, "Number of I/O Streams columns : %d\n", num_columns); }
	    if (num_columns > 0) {
		for (col = 0; col < num_columns; col++) {               // iterate through columns
		    clientName[0]  = '\0';                              // clear strings before filling
		    apath[0]       = '\0';
		    EVXAStatus IOStreamSetup = THCPtr->getClient(col,           // which column is it
								 clientName,    // name of column
								 &io_type,      // what type (DataViewer, File, Printer, Socket)
								 &io_flush,     // when to output
								 &stream,       // what is selected
								 apath,         // complete file pathname
								 &pid);         // pid, if it is a program
		    if (IOStreamSetup == EVXA::OK) {
			if (io_type == EV_IO_TYPE_FILE) {               // output to a FILE stream
			    if (TR_DEBUG(GHOST, BIT_15, 0)) {
			        fprintf(stderr, "evxio column %d is a file :\n", col);
				if (clientName) fprintf(stderr, "The filename is %s\n", clientName); else
				                fprintf(stderr, "The filename is NULL\n");
			    }

			    if (TR_DEBUG(GHOST, BIT_15, 0)) { fprintf(stderr, "DLUSER%d = %0x\n", Selected_dlogN, (DLUSER0 >> Selected_dlogN)); }
			    if (stream & (DLUSER0 >> Selected_dlogN)) {
			      if (TR_DEBUG(GHOST, BIT_15, 0)) { fprintf(stderr, "sred_STDFV4_BinaryDL (dlog%d) is setup for FileI/O\n", Selected_dlogN); }
				UserSpecifiedFile = 1;
			    }
			    if (TR_DEBUG(GHOST, BIT_15, 0)) {
			        if (stream & DLUSER0) fprintf(stderr, "DLUSER0 is set\n");
				if (stream & DLUSER1) fprintf(stderr, "DLUSER1 is set\n");
				if (stream & DLUSER2) fprintf(stderr, "DLUSER2 is set\n");
				if (stream & DLUSER3) fprintf(stderr, "DLUSER3 is set\n");
				if (stream & DLUSER4) fprintf(stderr, "DLUSER4 is set\n");
				if (stream & DLUSER5) fprintf(stderr, "DLUSER5 is set\n");
				if (stream & DLUSER6) fprintf(stderr, "DLUSER6 is set\n");
				if (stream & DLUSER7) fprintf(stderr, "DLUSER7 is set\n");
				if (stream & DLUSER8) fprintf(stderr, "DLUSER8 is set\n");
				if (stream & DLUSER9) fprintf(stderr, "DLUSER9 is set\n");
			    }
			    // FYI: EVX_Streams.hxx says that there are ONLY 10 dlog settings, not 20.
			}
		    } else {
		        fprintf(stderr, "An error occurred reading evxio column %d\n", col);
		    }
		}
	    }
	}
    }

    // So...
    //if (!UserSpecifiedFile) {
        //fprintf(stderr, "Opening STDF file ...\n");

    // Get start date stamp.
    time_t start_time = time((time_t *)0);
    struct tm *sts = localtime(&start_time);
    strftime(start_date_stamp, sizeof(start_date_stamp), "%Y%m%d%H%M%S", sts);    // Y2K compliant with "Y"


    /* Philips implementation
    // Open up STDFV4 file "$STDF_PATH/<lot_id>_<sub_lot_id>_<yymmddhhmmss>.std"
    char *env;
    if ((env = getenv("STDF_PATH")) != NULL)                 // Check for environment variable 'STDF_PATH'
        strcpy(STDF_filename, env); else                     // if present, use it
        strcpy(STDF_filename, "/tmp");                       // if not, write to /tmp
        // Error message??

    strcat(STDF_filename, "/");
    */

    if ((EV_CURTP->GetActiveNewFlow())->GetName() != NULL) strcpy (STDF_flowpath, EV_CURTP->GetActiveNewFlow()->GetName()); else
							   strcpy (STDF_flowpath, "NoFlow");

    if (EV_CURTP->GetLotId() != NULL)    strcpy(STDF_difflot, EV_CURTP->GetLotId()); else
                                         strcpy(STDF_difflot, "NoLotID");


    sprintf(STDF_filename, "./datalog/%s/%s.", STDF_flowpath, STDF_difflot);          // generate path  "/ltx/testers/hf03|kordes_sim/dlog/"
    //d fprintf(stderr, "tr_sp->tester_name : %s,  STDF_filename : %s\n", tr_sp->tester_name, STDF_filename);

    if (EV_CURTP->GetSublotId() != NULL) strcat(STDF_filename, EV_CURTP->GetSublotId()); else
                                         strcat(STDF_filename, "NoSubLotID");

    strcat(STDF_filename, ".");
    strcat(STDF_filename, tr_sp->tester_name);


    strcat(STDF_filename, "_");
    strcat(STDF_filename, start_date_stamp);

    strcpy(STDF_filename_opened, STDF_filename);
    strcat(STDF_filename_opened, ".std_open");
    if ((STDF_FILE = fopen(STDF_filename_opened, "ab")) != NULL) {
        stdf_file_open = 1;
	fprintf(stderr, "STDF(v4) file \"%s.std_open\" opened. \n", STDF_filename);   // better fprintf ??
    } else {
        fprintf(stderr, "Can't open STDF(v4) file : \"%s\"\n\a\a\a", STDF_filename_opened);
        stdf_file_open = 0;
    }

    // Check for ATDF request and open file if required.
    char TO_buffer[32];
    if (TR_SymbolExists("ATDF")) {                              // Get value of TestOption: ATDF
        Expr Test_Options("ATDF");
	safecpy(TO_buffer, Test_Options.GetValue(NATURAL_FORMAT));
	if (!strcmp(TO_buffer, "TRUE")) {
	    ATDF_format = TRUE;
	    strcpy(ATDF_filename_opened, STDF_filename);
	    strcat(ATDF_filename_opened, ".atd");
	    if ((ATDF_FILE = fopen(ATDF_filename_opened, "w")) != NULL) {
	    } else {
	    }
	} else
	    ATDF_format = FALSE;
    }
        if (ATDF_format) fprintf(stderr, "ATDF Format requested\n");
    //}  // if !UserSpecifiedFile

        safecpy(STDF_oldlotid,EV_CURTP->GetLotId());
        safecpy(STDF_newlotid,STDF_oldlotid);
}

static void close_STDF_file()
{
    if (stdf_file_open) {
        fprintf(stderr, "\nSTDF(v4) file closed.\n");
	fclose(STDF_FILE);
	if (ATDF_format) fclose(ATDF_FILE);

	strcpy(STDF_filename_locked, STDF_filename);
	strcat(STDF_filename_locked, ".std");               // create final 'locked' filename
	//char* command;
	char command[300];
	strcpy(command, "/bin/mv ");                        // build up command '/bin/mv open_file locked_file'
	strcat(command, STDF_filename_opened);
	strcat(command, " ");
	strcat(command, STDF_filename_locked);
	//d fprintf(stderr, "Command : '%s'\n", command);
	system(command);

	stdf_file_open = 0;
    }
}

static int GetScale(const float value)
{
    if (value == 0.0)
        return 0;

    int scale_factor;
    for (scale_factor = -15; scale_factor <= 12; scale_factor += 3)
    {
        double tmp = fabs(value) * pow(10,scale_factor);

        // allow for rounding error when value nearly 1.0...
        if (tmp >= 0.9999994999 && tmp < 1000.0)
            break;
    }
    return(scale_factor);
}

static int GetScaleFromUnits(const float value,
                             const char *units_in, char *units_out,
                             int &autoscale, const int intval)
{
    int scale_factor;
    char prefixes[] = "PTGMK=munpf";

    if (units_in && units_in[0] != '\0')
    {
        // Search for a legitimate magnitude prefix in units.  A prefix of '='
        // indicates no magnitude, but no scaling should be performed.
        for (int i = 0; i < sizeof(prefixes); i++)
        {
            if (units_in[0] == prefixes[i])
            {
                // STDF units field must be in base units - eliminate
                // prefix...
                autoscale = FALSE;
                strcpy(units_out, units_in + 1);
                scale_factor = (i - 5) * 3;
                return(scale_factor);
            }
        }
    }

    // If we get here, the units had no magnitude specified, so we
    // autoscale...
    
    // BUT - No autoscaling for integers...
    if (intval)
    {
        autoscale = FALSE;
        if(units_in)
            strcpy(units_out, units_in);
        else
            strcpy(units_out, "");
        return 0;
    }

    autoscale = TRUE;
    scale_factor = GetScale(value);
    if(units_in)
        strcpy(units_out, units_in);
    else
        strcpy(units_out, "");

    return(scale_factor);
}

int32 TestIDNumber(const DlogTestId &STDF_TestID, const char* TestObjectName)
{
    char EVt_temp_msg[EVt_MAX_SIZE_OF_ERR_MSG * 2];
    // per discussion with Mike Carney (990901), need to get ID from dlog.xxx (GetTestId()), pull
    // out Major/MinorIDs, check to make sure they are ints, then add them. Create unique TestNums?
    // Check out SPR LTXtr04207

    if (TR_DEBUG(GHOST, BIT_15, 0)) {
        if (STDF_TestID.GetMajorIdType() == ev_TestId::IsInteger)
	    fprintf(stderr, "MajorID > Int, %i\n", STDF_TestID.GetMajorIdInt()); else
	    fprintf(stderr, "MajorID > Str, %s\n", STDF_TestID.GetMajorId());
	fprintf(stderr, "MinorID > Int, %i\n", STDF_TestID.GetMinorIdInt());
    }
    if (STDF_TestID.GetMajorIdType() == ev_TestId::IsInteger) {
        return(STDF_TestID.GetMajorIdInt()+STDF_TestID.GetMinorIdInt());
    } else {
        // fprintf(stderr, "STDF(v4) Warning: MajorId \"%s\" for TestObject:%s is not of type Int\n", EV_NS(STDF_TestID.GetMajorId()), EV_NS(TestObjectName));
	sprintf(EVt_temp_msg, "\n\tMajorId \"%s\" for TestObject:%s is not of type Int.\n\t(PTR|MPR|FTR).test_num TestIDs may not be valid.\n", EV_NS(STDF_TestID.GetMajorId()), EV_NS(TestObjectName));
	tr_error_handler(ERR_ADVISORY, TEST_METHOD, TR, "ERROR_1_STR", 0,  __FILE__, __LINE__, EVt_temp_msg);
        return(STDF_TestID.GetMinorIdInt());
    }
}

static void set_record_limits(int mpr_rec, double min, double max,
                              int autoscale, int intval)
{
    // Since STDF records store limits as floats, we need to do bounds
    // checking here...

    double absmin = fabs(min);
    double absmax = fabs(max);
    double noval = intval ? TR_NO_INT : TR_NO_FLOAT;

    if(mpr_rec)
    {
        if (absmin >= FLT_MAX || absmin == noval)
        {

            MPR_record.opt_flag |= NO_LO_LIMIT;
            MPR_record.lo_limit = -FLT_MAX;
            MPR_record.llm_scal = 0;
        }
        else
        {
            MPR_record.lo_limit = (float)min;
            MPR_record.llm_scal
                = autoscale ? GetScale(MPR_record.lo_limit)
                            : MPR_record.res_scal;
        }

        if (absmax >= FLT_MAX || absmax == noval)
        {
            MPR_record.opt_flag |= NO_HI_LIMIT;
            MPR_record.hi_limit = FLT_MAX;
            MPR_record.hlm_scal = 0;
        }
        else
        {
            MPR_record.hi_limit = (float)max;
            MPR_record.hlm_scal
                = autoscale ? GetScale(MPR_record.hi_limit)
                            : MPR_record.res_scal;
        }
    }
    else
    {
        if (absmin >= FLT_MAX || absmin == noval)
        {
            PTR_record.opt_flag |= NO_LO_LIMIT;
            PTR_record.lo_limit = -FLT_MAX;
            PTR_record.llm_scal = 0;
        }
        else
        {
            PTR_record.lo_limit = (float)min;
            PTR_record.llm_scal
                = autoscale ? GetScale(PTR_record.lo_limit)
                            : PTR_record.res_scal;
        }

        if (absmax >= FLT_MAX || absmax == noval)
        {
            PTR_record.opt_flag |= NO_HI_LIMIT;
            PTR_record.hi_limit = FLT_MAX;
            PTR_record.hlm_scal = 0;
        }
        else
        {
            PTR_record.hi_limit = (float)max;
            PTR_record.hlm_scal
                = autoscale ? GetScale(PTR_record.hi_limit)
                            : PTR_record.res_scal;
        }
    }
}

static void initialize_STDF_data()
{
    clear_TSR_record();

    // MIR record
    MIR_record.stat_num = EV_CURTP->GetHead()+1;
    // safecpy(MIR_record.node_nam, dlog.GetTesterName());
    safecpy(MIR_record.node_nam, EV_CURTP->GetTcName());             // Returns '???', LTXsj22763, Fixed in R6.0.3C
    safecpy(MIR_record.tstr_typ, evR_get_tester_name(ev_ts->UserConfig.tester_type));
    // safecpy(MIR_record.job_nam, EV_CURTP->GetDir());
//    safecpy(MIR_record.job_nam, EV_CURTP->GetProgName());
    sprintf(MIR_record.job_nam, "SAPREDLTXA2");
    strcpy(MIR_record.exec_typ, "enVision++");                      // if R10, set to enVision++, use ifdef?
    // safecpy(MIR_record.exec_ver, getenv("TARGET_NAME"));
    safecpy(MIR_record.exec_ver, ev_GetTargetName());
    strcpy(MIR_record.serl_num, "n/a");
    // MRR record
    MRR_record.disp_cod = ' ';                  // Need way for User input ! 0-9,A-Z
    strcpy(MRR_record.exc_desc, "");            // Need way for User input !
    // PCR record
    PCR_record.head_num = MIR_record.stat_num;
    PCR_record.rtst_cnt = NOPARTCNT;           // these fields not used
    PCR_record.abrt_cnt = NOPARTCNT;
    PCR_record.func_cnt = NOPARTCNT;
    // HBR record
    // SBR record
    // PMR record
    PMR_record.chan_typ = 0;                    // Channel type, default = 0
    strcpy(PMR_record.log_nam, "");             // Logical name of pin, not used.
    PMR_record.head_num = MIR_record.stat_num;
    // SDR record
    SDR_record.head_num = MIR_record.stat_num;
    SDR_record.site_grp = 1;                    // there is no STDF-defined default
    strcpy(SDR_record.card_typ, "");
    strcpy(SDR_record.card_id,  "");
    strcpy(SDR_record.cabl_typ, "");
    strcpy(SDR_record.cabl_id,  "");
    strcpy(SDR_record.cont_typ, "");
    strcpy(SDR_record.cont_id,  "");
    strcpy(SDR_record.lasr_typ, "");
    strcpy(SDR_record.lasr_id,  "");
    strcpy(SDR_record.extr_typ, "");
    strcpy(SDR_record.extr_id,  "");
    // WIR record
    WIR_record.head_num = MIR_record.stat_num;
    WIR_record.site_grp = SDR_record.site_grp;  // default = 255 (n/u)
    // WRR record
    WRR_record.head_num = MIR_record.stat_num;
    WRR_record.site_grp = SDR_record.site_grp;  // default = 255 (n/u)
    WRR_record.part_cnt = 0;
    WRR_record.rtst_cnt = NOPARTCNT;           // these fields not used
    WRR_record.abrt_cnt = NOPARTCNT;
    WRR_record.func_cnt = NOPARTCNT;
    strcpy(WRR_record.fabwf_id, "");
    strcpy(WRR_record.frame_id, "");
    strcpy(WRR_record.mask_id,  "");
    strcpy(WRR_record.usr_desc, "");
    // PIR record
    PIR_record.head_num = MIR_record.stat_num;
    // PRR record
    PRR_record.head_num = MIR_record.stat_num;
    strcpy(PRR_record.part_txt, "");
    strcpy(PRR_record.part_fix, "");
    // TSR record
    TSR_record.head_num = MIR_record.stat_num;
    // PTR record
    PTR_record.head_num = MIR_record.stat_num;
    strcpy(PTR_record.alarm_id, "");
    PTR_record.lo_spec = 0;                     //no Low/High Specs set    dlog.GetMin();?
    PTR_record.hi_spec = 0;                     //                         dlog.GetMax();?
    // MPR record
    MPR_record.head_num = MIR_record.stat_num;
    strcpy(MPR_record.alarm_id, "");
    MPR_record.lo_spec = 0;                     //no Low/High Specs set    dlog.GetMin();?
    MPR_record.hi_spec = 0;                     //                         dlog.GetMax();?
    // FTR record
    FTR_record.head_num = MIR_record.stat_num;
    FTR_record.xfail_ad = 0;
    FTR_record.yfail_ad = 0;
    FTR_record.vect_off = 0;
    strcpy(FTR_record.time_set, "");
    strcpy(FTR_record.op_code,  "");
    strcpy(FTR_record.alarm_id, "");
    strcpy(FTR_record.rslt_txt, "");
    FTR_record.patg_num = 255;                  // Pattern generator number, default = 255
    strcpy(FTR_record.spin_map, "");

    for (int site = 0; site <= ev_MaxSite; site++) {
        NumPartsTested[site]   = 0;
	NumPartsRetested[site] = 0;
	NumPartsPassed[site]   = 0;
        DevicePasses[site]     = 0;
        DeviceFails[site]      = 0;
    }

    if (EV_CURTP->GetWaferId() != NULL) WaferSort = TRUE; else
                                        WaferSort = FALSE;
}

/*  Write FAR record  ------------------------------------------------------- */
static void write_FAR_record()
{
    if (FAR_Enable) {
        FAR_record.rec_len  = sizeof(FAR_record)-4;
        writeSTDF_datafield ((char *) &(FAR_record), (int)sizeof(FAR_record));

	if (ATDF_format) {
	  fprintf(ATDF_FILE, "FAR:A|4|2|S\n");          // U (Unscaled) or S (scaled)?
	}
    }
}

/*  Write MIR record  ------------------------------------------------------- */
static void write_MIR_record()
{
    char temp_buffer[32];
//    char aux_filename[100];
//    FILE *AUX_FILE;
    if (MIR_Enable) {

        /*
        // Check for Auxiliary Data File in (...) directory. Filename nomenclature "xxxx.stdf_aux".
        strcpy(aux_filename, "xxxx.stdf_aux");
	if ((AUX_FILE = fopen(aux_filename, "r")) != NULL) {
	    fprintf(stderr, "Opening and parsing STDF Auxiliary Data File \"%s\"\n", aux_filename);
	    // read aux data file content
	    strcpy(MIR_record.aux_file, aux_filename);

	    // frm here ...
	    char aux_data_record[30], aux_data_value[50];
	    while (fscanf(AUX_FILE, "%s:%s", aux_data_record, aux_data_value) != EOF) {
	        fprintf(stderr, "aux_data = %s:%s\n", aux_data_record, aux_data_value);

		if (!strcmp(aux_data_record, "MIR.pkg_typ")) strcpy(MIR_record.pkg_typ, aux_data_value);

	    }
	    // ...to here
	    char aux_data[60], aux_data_record[30], aux_data_value[50];
	    while (fgets(aux_data, sizeof(aux_data), AUX_FILE) != NULL) {
	        // fprintf(stderr, "1. aux_data = %s\n", aux_data);
	        aux_data[strlen(aux_data)-1] = '\0';
		// fprintf(stderr, "aux_data = %s\n", aux_data);
		sscanf(aux_data, "%s : %s", aux_data_record, aux_data_value);
	        fprintf(stderr, "aux_data = %s :: %s\n", aux_data_record, aux_data_value);

	    }


	    fclose(AUX_FILE);
        } else {
	    strcpy(MIR_record.aux_file, "");
	    fprintf(stderr, "Can't open STDF Auxiliary Data file : \"%s\"\n\a\a\a", aux_filename);
	}
        */

        // MIR_record.setup_t  = time((time_t *)0);                     // captured at ProgramLoad event
        MIR_record.start_t  = time((time_t *)0);
        // MIR_record.stat_num = dlog.GetTestHead();
        // MIR_record.stat_num = EV_CURTP->GetHead()+1;                 // set in initialize_STDF_data()

        if (TR_SymbolExists("TestCode")) {      // Get value of TestOption:TestCode
            Expr Test_Options("TestCode");
	    safecpy(temp_buffer, Test_Options.GetValue(NATURAL_FORMAT));
            MIR_record.mode_cod = temp_buffer[0];
        } else MIR_record.mode_cod = ' ';
	switch (EV_CURTP->GetLotStatus().test) {
            case EV_NEW_TEST     : MIR_record.rtst_cod = 'N'; break;
            case EV_RETEST       : MIR_record.rtst_cod = 'Y'; break;
            case EV_UNKNOWN_TEST : MIR_record.rtst_cod = ' '; break;
	}
	MIR_record.prot_cod = ' ';
	MIR_record.burn_tim = 65535;            // Default value

        /*  Philips implementation
        EV_FILTER_TYPE OverrideState;
        OverrideState = EV_CURTP->GetFailOverRideFilter();
        switch (OverrideState) {                // STDF spec is for single character [0-9,A-Z]
          case EV_FILTER_ON      :
          case EV_FILTER_AS_TRIG : MIR_record.cmod_cod = '1'; break;  // if Override On or Trigger, set to '1'
          case EV_FILTER_OFF     : MIR_record.cmod_cod = '0'; break;  // if Override Off, set to '0'
          default                : MIR_record.cmod_cod = ' '; break;
        }
	*/
	MIR_record.cmod_cod = ' ';

        if (EV_CURTP->GetLotId() != NULL)
            safecpy(MIR_record.lot_id, EV_CURTP->GetLotId()); else
            strcpy(MIR_record.lot_id, "");
        if (EV_CURTP->GetDevice() != NULL)
            safecpy(MIR_record.part_typ, EV_CURTP->GetDevice()); else
            strcpy(MIR_record.part_typ, "");

        //if (STDFV4LogObjPtr->GetValue(StringCol, MIR_JOB_REV) != NULL)
        //    safecpy(MIR_record.job_rev, STDFV4LogObjPtr->GetValue(StringCol, MIR_JOB_REV));
        //else
            strcpy(MIR_record.job_rev, "");

        if (EV_CURTP->GetSublotId() != NULL)
            safecpy(MIR_record.sblot_id, EV_CURTP->GetSublotId()); else
            strcpy(MIR_record.sblot_id, "");
        if (EV_CURTP->GetOperator() != NULL)
            safecpy(MIR_record.oper_nam, EV_CURTP->GetOperator()); else
            strcpy(MIR_record.oper_nam, "");

        //if (STDFV4LogObjPtr->GetValue(StringCol, MIR_TEST_COD) != NULL)
	//    safecpy(MIR_record.test_cod, STDFV4LogObjPtr->GetValue(StringCol, MIR_TEST_COD));
	//else
	    strcpy(MIR_record.test_cod, "");

        strcpy(MIR_record.tst_temp, "");
        strcpy(MIR_record.user_txt, "");
	// strcpy(MIR_record.aux_file, "");

        if (strlen(MIR_record.pkg_typ) == 0) strcpy(MIR_record.pkg_typ,  "");    // Getting from Aux file

	if (EV_CURTP->GetProdId() != NULL)
	    safecpy(MIR_record.famly_id, EV_CURTP->GetProdId()); else
	    strcpy(MIR_record.famly_id, "");

	//if (STDFV4LogObjPtr->GetValue(StringCol, MIR_DATE_COD) != NULL)
	//    safecpy(MIR_record.date_cod, STDFV4LogObjPtr->GetValue(StringCol, MIR_DATE_COD));
	//else
	    strcpy(MIR_record.date_cod, "");

        strcpy(MIR_record.facil_id, "");

	strcpy(MIR_record.floor_id, "");

	if (EV_CURTP->GetFabId() != NULL)
	    safecpy(MIR_record.proc_id, EV_CURTP->GetFabId()); else
	    strcpy(MIR_record.proc_id,  "");

	strcpy(MIR_record.oper_frq, "");
        strcpy(MIR_record.spec_nam, "");
	strcpy(MIR_record.spec_ver, "");

	if ((EV_CURTP->GetActiveNewFlow())->GetName() != NULL)
	    safecpy(MIR_record.flow_id, (EV_CURTP->GetActiveNewFlow())->GetName()); else
	    strcpy(MIR_record.flow_id, "");

        strcpy(MIR_record.setup_id, "");
        strcpy(MIR_record.dsgn_rev, "");
        strcpy(MIR_record.eng_id,   "");

        /*
	if (TR_SymbolExists("ROMCode")) {       // Get value of TestOption:ROMCode
            Expr Test_Options("ROMCode");
            safecpy(MIR_record.rom_cod, Test_Options.GetValue(NATURAL_FORMAT));
        } else strcpy(MIR_record.rom_cod, "");
	*/
	//if (STDFV4LogObjPtr->GetValue(StringCol, MIR_ROM_COD) != NULL)
	//    safecpy(MIR_record.rom_cod, STDFV4LogObjPtr->GetValue(StringCol, MIR_ROM_COD));
	//else
	    strcpy(MIR_record.rom_cod, "");

	strcpy(MIR_record.supr_nam, "");

        MIR_record.rec_len  = 15+strlen(MIR_record.lot_id)+1
                              +strlen(MIR_record.part_typ)+1
                              +strlen(MIR_record.node_nam)+1
                              +strlen(MIR_record.tstr_typ)+1
                              +strlen(MIR_record.job_nam)+1
                              +strlen(MIR_record.job_rev)+1
                              +strlen(MIR_record.sblot_id)+1
                              +strlen(MIR_record.oper_nam)+1
                              +strlen(MIR_record.exec_typ)+1
                              +strlen(MIR_record.exec_ver)+1
                              +strlen(MIR_record.test_cod)+1
                              +strlen(MIR_record.tst_temp)+1
                              +strlen(MIR_record.user_txt)+1
                              +strlen(MIR_record.aux_file)+1
                              +strlen(MIR_record.pkg_typ)+1
                              +strlen(MIR_record.famly_id)+1
                              +strlen(MIR_record.date_cod)+1
                              +strlen(MIR_record.facil_id)+1
                              +strlen(MIR_record.floor_id)+1
                              +strlen(MIR_record.proc_id)+1
                              +strlen(MIR_record.oper_frq)+1
                              +strlen(MIR_record.spec_nam)+1
                              +strlen(MIR_record.spec_ver)+1
                              +strlen(MIR_record.flow_id)+1
                              +strlen(MIR_record.setup_id)+1
                              +strlen(MIR_record.dsgn_rev)+1
                              +strlen(MIR_record.eng_id)+1
                              +strlen(MIR_record.rom_cod)+1
                              +strlen(MIR_record.serl_num)+1
                              +strlen(MIR_record.supr_nam)+1;
        writeSTDF_datafield ((char *) &(MIR_record), 4);
        writeSTDF_datafield ((char *) &MIR_record.setup_t, 4);
        writeSTDF_datafield ((char *) &MIR_record.start_t, 4);
        writeSTDF_datafield ((char *) &MIR_record.stat_num, 1);
        writeSTDF_datafield ((char *) &MIR_record.mode_cod, 1);
        writeSTDF_datafield ((char *) &MIR_record.rtst_cod, 1);
        writeSTDF_datafield ((char *) &MIR_record.prot_cod, 1);
        writeSTDF_datafield ((char *) &MIR_record.burn_tim, 2);
        writeSTDF_datafield ((char *) &MIR_record.cmod_cod, 1);
        writeSTDF_var_datafield ((char *) &MIR_record.lot_id,   strlen(MIR_record.lot_id));
        writeSTDF_var_datafield ((char *) &MIR_record.part_typ, strlen(MIR_record.part_typ));
        writeSTDF_var_datafield ((char *) &MIR_record.node_nam, strlen(MIR_record.node_nam));
        writeSTDF_var_datafield ((char *) &MIR_record.tstr_typ, strlen(MIR_record.tstr_typ));
        writeSTDF_var_datafield ((char *) &MIR_record.job_nam,  strlen(MIR_record.job_nam));
        writeSTDF_var_datafield ((char *) &MIR_record.job_rev,  strlen(MIR_record.job_rev));
        writeSTDF_var_datafield ((char *) &MIR_record.sblot_id, strlen(MIR_record.sblot_id));
        writeSTDF_var_datafield ((char *) &MIR_record.oper_nam, strlen(MIR_record.oper_nam));
        writeSTDF_var_datafield ((char *) &MIR_record.exec_typ, strlen(MIR_record.exec_typ));
        writeSTDF_var_datafield ((char *) &MIR_record.exec_ver, strlen(MIR_record.exec_ver));
        writeSTDF_var_datafield ((char *) &MIR_record.test_cod, strlen(MIR_record.test_cod));
        writeSTDF_var_datafield ((char *) &MIR_record.tst_temp, strlen(MIR_record.tst_temp));
        writeSTDF_var_datafield ((char *) &MIR_record.user_txt, strlen(MIR_record.user_txt));
        writeSTDF_var_datafield ((char *) &MIR_record.aux_file, strlen(MIR_record.aux_file));
        writeSTDF_var_datafield ((char *) &MIR_record.pkg_typ,  strlen(MIR_record.pkg_typ));
        writeSTDF_var_datafield ((char *) &MIR_record.famly_id, strlen(MIR_record.famly_id));
        writeSTDF_var_datafield ((char *) &MIR_record.date_cod, strlen(MIR_record.date_cod));
        writeSTDF_var_datafield ((char *) &MIR_record.facil_id, strlen(MIR_record.facil_id));
        writeSTDF_var_datafield ((char *) &MIR_record.floor_id, strlen(MIR_record.floor_id));
        writeSTDF_var_datafield ((char *) &MIR_record.proc_id,  strlen(MIR_record.proc_id));
        writeSTDF_var_datafield ((char *) &MIR_record.oper_frq, strlen(MIR_record.oper_frq));
        writeSTDF_var_datafield ((char *) &MIR_record.spec_nam, strlen(MIR_record.spec_nam));
        writeSTDF_var_datafield ((char *) &MIR_record.spec_ver, strlen(MIR_record.spec_ver));
        writeSTDF_var_datafield ((char *) &MIR_record.flow_id,  strlen(MIR_record.flow_id));
        writeSTDF_var_datafield ((char *) &MIR_record.setup_id, strlen(MIR_record.setup_id));
        writeSTDF_var_datafield ((char *) &MIR_record.dsgn_rev, strlen(MIR_record.dsgn_rev));
        writeSTDF_var_datafield ((char *) &MIR_record.eng_id,   strlen(MIR_record.eng_id));
        writeSTDF_var_datafield ((char *) &MIR_record.rom_cod,  strlen(MIR_record.rom_cod));
        writeSTDF_var_datafield ((char *) &MIR_record.serl_num, strlen(MIR_record.serl_num));
        writeSTDF_var_datafield ((char *) &MIR_record.supr_nam, strlen(MIR_record.supr_nam));

        if (TR_DEBUG(GHOST, BIT_15, 0)) {
            fprintf(stderr, "------ MIR Record ------\n");
            fprintf(stderr, "Job Setup    : %i\n", MIR_record.setup_t);
            fprintf(stderr, "1st Device   : %i\n", MIR_record.start_t);
            fprintf(stderr, "Station Num  : %i\n", MIR_record.stat_num);
            fprintf(stderr, "Mode Code    : %c\n", MIR_record.mode_cod);
            fprintf(stderr, "Lot Retest   : %c\n", MIR_record.rtst_cod);
            fprintf(stderr, "Data Prot    : %c\n", MIR_record.prot_cod);
            fprintf(stderr, "Burn Time    : %i\n", MIR_record.burn_tim);
            fprintf(stderr, "Command Mode : %c\n", MIR_record.cmod_cod);
            fprintf(stderr, "Lot ID       : %s\n", MIR_record.lot_id);
            fprintf(stderr, "Part Type    : %s\n", MIR_record.part_typ);
            fprintf(stderr, "Node Name    : %s\n", MIR_record.node_nam);
            fprintf(stderr, "Tester Type  : %s\n", MIR_record.tstr_typ);
            fprintf(stderr, "Job Name     : %s\n", MIR_record.job_nam);
            fprintf(stderr, "Job Rev      : %s\n", MIR_record.job_rev);
            fprintf(stderr, "Sublot ID    : %s\n", MIR_record.sblot_id);
            fprintf(stderr, "Operator ID  : %s\n", MIR_record.oper_nam);
            fprintf(stderr, "Tester Exec  : %s\n", MIR_record.exec_typ);
            fprintf(stderr, "Exec Version : %s\n", MIR_record.exec_ver);
            fprintf(stderr, "Test Cond    : %s\n", MIR_record.test_cod);
            fprintf(stderr, "Test Temp    : %s\n", MIR_record.tst_temp);
            fprintf(stderr, "User Text    : %s\n", MIR_record.user_txt);
            fprintf(stderr, "Aux Data File: %s\n", MIR_record.aux_file);
            fprintf(stderr, "Pkge Type    : %s\n", MIR_record.pkg_typ);
            fprintf(stderr, "Family ID    : %s\n", MIR_record.famly_id);
            fprintf(stderr, "Date Code    : %s\n", MIR_record.date_cod);
            fprintf(stderr, "Facility ID  : %s\n", MIR_record.facil_id);
            fprintf(stderr, "Floor ID     : %s\n", MIR_record.floor_id);
            fprintf(stderr, "Process ID   : %s\n", MIR_record.proc_id);
            fprintf(stderr, "Oper Freq    : %s\n", MIR_record.oper_frq);
            fprintf(stderr, "Spec Name    : %s\n", MIR_record.spec_nam);
            fprintf(stderr, "Spec Version : %s\n", MIR_record.spec_ver);
            fprintf(stderr, "Flow ID      : %s\n", MIR_record.flow_id);
            fprintf(stderr, "Setup ID     : %s\n", MIR_record.setup_id);
            fprintf(stderr, "Design Rev   : %s\n", MIR_record.dsgn_rev);
            fprintf(stderr, "Engr ID      : %s\n", MIR_record.eng_id);
            fprintf(stderr, "ROM Code     : %s\n", MIR_record.rom_cod);
            fprintf(stderr, "Tester SerNum: %s\n", MIR_record.serl_num);
            fprintf(stderr, "Supervisor   : %s\n", MIR_record.supr_nam);
        }

	if (ATDF_format) {
	    char ATDF_record_setup_t[32];
	    char ATDF_record_start_t[32];

	    time_t setup_time = MIR_record.setup_t;
	    struct tm *sts = localtime(&setup_time);
	    strftime(ATDF_record_setup_t, sizeof(ATDF_record_setup_t), "%H:%M:%S %d-%b-%Y", sts);

	    time_t start_time = MIR_record.start_t;
	    sts = localtime(&start_time);
	    strftime(ATDF_record_start_t, sizeof(ATDF_record_start_t), "%H:%M:%S %d-%b-%Y", sts);

	    fprintf(ATDF_FILE, "MIR:%s|%s|%s|%s|%s|%s|%s|%s|%c|%i|\n %s|%s|%c|%s|%s|%s|%c|%c|%i|%s|\n %s|%s|%s|%s|%s|%s|%s|%s|%s|%s|\n %s|%s|%s|%s|%s|%s|%s|%s\n",
		    MIR_record.lot_id, MIR_record.part_typ, MIR_record.job_nam, MIR_record.node_nam, MIR_record.tstr_typ,
		    ATDF_record_setup_t, ATDF_record_start_t, MIR_record.oper_nam, MIR_record.mode_cod, MIR_record.stat_num,
		    MIR_record.sblot_id, MIR_record.test_cod, MIR_record.rtst_cod, MIR_record.job_rev, MIR_record.exec_typ,
		    MIR_record.exec_ver, MIR_record.prot_cod, MIR_record.cmod_cod, MIR_record.burn_tim, MIR_record.tst_temp,
		    MIR_record.user_txt, MIR_record.aux_file, MIR_record.pkg_typ, MIR_record.famly_id, MIR_record.date_cod,
		    MIR_record.facil_id, MIR_record.floor_id, MIR_record.proc_id, MIR_record.oper_frq, MIR_record.spec_nam,
		    MIR_record.spec_ver, MIR_record.flow_id, MIR_record.setup_id, MIR_record.dsgn_rev, MIR_record.eng_id,
		    MIR_record.rom_cod, MIR_record.serl_num, MIR_record.supr_nam);
	}

    }
}

/*  Write MRR record  ------------------------------------------------------- */
static void write_MRR_record()
{
    if (MRR_Enable) {
        MRR_record.finish_t = time((time_t *)0);
        if (EV_CURTP->GetLotDesc() != NULL)
            // put LotDescription text in .usr_desc (vs. .exc_desc) since the
            // text is from Operator, not the test program.
            safecpy(MRR_record.usr_desc, EV_CURTP->GetLotDesc()); else
            strcpy(MRR_record.usr_desc, "");

	// The following records are initialized in initialize_STDF_data() :
	// disp_cod, exc_desc

        MRR_record.rec_len  = 5+strlen(MRR_record.usr_desc)+1
                              +strlen(MRR_record.exc_desc)+1;
        writeSTDF_datafield ((char *) &(MRR_record), 4);
        writeSTDF_datafield ((char *) &MRR_record.finish_t, 4);
        writeSTDF_datafield ((char *) &MRR_record.disp_cod, 1);
        writeSTDF_var_datafield ((char *) &MRR_record.usr_desc, strlen(MRR_record.usr_desc));
        writeSTDF_var_datafield ((char *) &MRR_record.exc_desc, strlen(MRR_record.exc_desc));

        if (TR_DEBUG(GHOST, BIT_15, 0)) {
            fprintf(stderr, "------ MRR Record ------\n");
            fprintf(stderr, "Last Device  : %i\n", MRR_record.finish_t);
            fprintf(stderr, "Disp Code    : %c\n", MRR_record.disp_cod);
            fprintf(stderr, "Lot DescriptU: %s\n", MRR_record.usr_desc);
            fprintf(stderr, "Lot DescriptE: %s\n", MRR_record.exc_desc);
        }

	if (ATDF_format) {
	    time_t finish_time = time((time_t *)0);
	    struct tm *sts = localtime(&finish_time);
	    char ATDF_record_finish_t[32];
	    strftime(ATDF_record_finish_t, sizeof(ATDF_record_finish_t), "%H:%M:%S %d-%b-%Y", sts);
	    // ATDF_record.finish_t
	    fprintf(ATDF_FILE, "MRR:%s|%c|%s|%s\n",
		    ATDF_record_finish_t, MRR_record.disp_cod, MRR_record.usr_desc, MRR_record.exc_desc);
	}

    }
}

/*  Write RDR record  ------------------------------------------------------- */
static void write_RDR_record()
{
    if (!RDR_Enable) return;

    RDR_record.num_bins = 0;

    RDR_record.rec_len  = 2+(RDR_record.num_bins*2);
    writeSTDF_datafield ((char *) &(RDR_record), 4);
    writeSTDF_datafield ((char *) &RDR_record.num_bins, 2);


    if (TR_DEBUG(GHOST, BIT_15, 0)) {
        fprintf(stderr, "------ RDR Record ------\n");
	fprintf(stderr, "Number Bins  : %i\n", RDR_record.num_bins);
	for (int NumRetestBins = 0; NumRetestBins < RDR_record.num_bins; RDR_record.num_bins++) {
	    fprintf(stderr, "Retest Bin#  : %1\n", RDR_record.rtst_bin);
	}
    }
    if (ATDF_format) {
        fprintf(ATDF_FILE, "RDR:\n");
    }
}

/*  Write SDR record  ------------------------------------------------------- */
static void write_SDR_record()
{
    if (SDR_Enable) {
        //SDR_record.head_num = dlog.GetTestHead();                     // Set after MIR

        ev_SiteInfo &LoadedSites = EV_CURTP->GetLoadedSites();          // get LoadedSites
        ev_SiteIterator nSites (&LoadedSites);
        SDR_record.site_cnt = LoadedSites.NumberOfSites();

	for (int site_no = 1; site_no <= SDR_record.site_cnt; site_no++) {
	    SDR_record.site_num[site_no-1] = site_no;
	}

	strcpy(SDR_record.hand_typ, "");
        if (EV_CURTP->GetPHId() != NULL)
            safecpy(SDR_record.hand_id, EV_CURTP->GetPHId()); else
            strcpy(SDR_record.hand_id, "");

        strcpy(SDR_record.load_typ, "");
	strcpy(SDR_record.load_id,  "");

	strcpy(SDR_record.dib_typ,  "");
	safecpy(SDR_record.dib_id, (EV_CURTP->GetActiveLoadboard())->GetName());

	// The following records are initialized in initialize_STDF_data() :
	// site_grp, card_typ, card_id, cabl_typ, cabl_id, cont_typ, cont_id,
	// lasr_typ, lasr_id, extr_typ, extr_id

        SDR_record.rec_len  = 3
	                      +(SDR_record.site_cnt*1)                  // site_cnt(k) * U*1
                              +strlen(SDR_record.hand_typ)+1
                              +strlen(SDR_record.hand_id)+1
                              +strlen(SDR_record.card_typ)+1
                              +strlen(SDR_record.card_id)+1
                              +strlen(SDR_record.load_typ)+1
                              +strlen(SDR_record.load_id)+1
                              +strlen(SDR_record.dib_typ)+1
                              +strlen(SDR_record.dib_id)+1
                              +strlen(SDR_record.cabl_typ)+1
                              +strlen(SDR_record.cabl_id)+1
                              +strlen(SDR_record.cont_typ)+1
                              +strlen(SDR_record.cont_id)+1
                              +strlen(SDR_record.lasr_typ)+1
                              +strlen(SDR_record.lasr_id)+1
                              +strlen(SDR_record.extr_typ)+1
                              +strlen(SDR_record.extr_id)+1;
        writeSTDF_datafield ((char *) &(SDR_record), 4);
        writeSTDF_datafield ((char *) &SDR_record.head_num, 1);
        writeSTDF_datafield ((char *) &SDR_record.site_grp, 1);
        writeSTDF_datafield ((char *) &SDR_record.site_cnt, 1);
	for (site_no = 1; site_no <= SDR_record.site_cnt; site_no++) {
	  writeSTDF_datafield ((char *) &SDR_record.site_num[site_no-1], 1);
	}
        writeSTDF_var_datafield ((char *) &SDR_record.hand_typ, strlen(SDR_record.hand_typ));
        writeSTDF_var_datafield ((char *) &SDR_record.hand_id, strlen(SDR_record.hand_id));
        writeSTDF_var_datafield ((char *) &SDR_record.card_typ, strlen(SDR_record.card_typ));
        writeSTDF_var_datafield ((char *) &SDR_record.card_id, strlen(SDR_record.card_id));
        writeSTDF_var_datafield ((char *) &SDR_record.load_typ, strlen(SDR_record.load_typ));
        writeSTDF_var_datafield ((char *) &SDR_record.load_id, strlen(SDR_record.load_id));
        writeSTDF_var_datafield ((char *) &SDR_record.dib_typ, strlen(SDR_record.dib_typ));
        writeSTDF_var_datafield ((char *) &SDR_record.dib_id, strlen(SDR_record.dib_id));
        writeSTDF_var_datafield ((char *) &SDR_record.cabl_typ, strlen(SDR_record.cabl_typ));
        writeSTDF_var_datafield ((char *) &SDR_record.cabl_id, strlen(SDR_record.cabl_id));
        writeSTDF_var_datafield ((char *) &SDR_record.cont_typ, strlen(SDR_record.cont_typ));
        writeSTDF_var_datafield ((char *) &SDR_record.cont_id, strlen(SDR_record.cont_id));
        writeSTDF_var_datafield ((char *) &SDR_record.lasr_typ, strlen(SDR_record.lasr_typ));
        writeSTDF_var_datafield ((char *) &SDR_record.lasr_id, strlen(SDR_record.lasr_id));
        writeSTDF_var_datafield ((char *) &SDR_record.extr_typ, strlen(SDR_record.extr_typ));
        writeSTDF_var_datafield ((char *) &SDR_record.extr_id, strlen(SDR_record.extr_id));

        if (TR_DEBUG(GHOST, BIT_15, 0)) {
            fprintf(stderr, "------ SDR Record ------\n");
            fprintf(stderr, "Head Num     : %i\n", SDR_record.head_num);
            fprintf(stderr, "Site Group   : %i\n", SDR_record.site_grp);
            fprintf(stderr, "Site Count   : %i\n", SDR_record.site_cnt);
	    fprintf(stderr, "Site Num     :");
	    for (site_no = 1; site_no <= SDR_record.site_cnt; site_no++) {
	        //fprintf(stderr, " %i", SDR_record.site_num[site_no-1]);
	    }
	    fprintf(stderr, "\n");
            fprintf(stderr, "Hand/Prb Type: %s\n", SDR_record.hand_typ);
            fprintf(stderr, "Hand/PrbID   : %s\n", SDR_record.hand_id);
            fprintf(stderr, "ProbeCard Typ: %s\n", SDR_record.card_typ);
            fprintf(stderr, "ProbeCardID  : %s\n", SDR_record.card_id);
            fprintf(stderr, "LoadBd Type  : %s\n", SDR_record.load_typ);
            fprintf(stderr, "LoadBdID     : %s\n", SDR_record.load_id);
            fprintf(stderr, "DIB Type     : %s\n", SDR_record.dib_typ);
            fprintf(stderr, "DIBID        : %s\n", SDR_record.dib_id);
            fprintf(stderr, "IntfCable Typ: %s\n", SDR_record.cabl_typ);
            fprintf(stderr, "IntfCableID  : %s\n", SDR_record.cabl_id);
            fprintf(stderr, "Contactor Typ: %s\n", SDR_record.cont_typ);
            fprintf(stderr, "ContactorID  : %s\n", SDR_record.cont_id);
            fprintf(stderr, "Laser Type   : %s\n", SDR_record.lasr_typ);
            fprintf(stderr, "LaserID      : %s\n", SDR_record.lasr_id);
            fprintf(stderr, "ExtraEquip   : %s\n", SDR_record.extr_typ);
            fprintf(stderr, "ExtraEquipID : %s\n", SDR_record.extr_id);
        }

	if (ATDF_format) {
	    fprintf(ATDF_FILE, "SDR:%i|%i|", SDR_record.head_num, SDR_record.site_grp);
	    for (site_no = 1; site_no <= SDR_record.site_cnt; site_no++) {
	        fprintf(ATDF_FILE, "%i", SDR_record.site_num[site_no-1]);
		if (site_no < SDR_record.site_cnt) fprintf(ATDF_FILE, ",");
	    }
	    fprintf(ATDF_FILE, "|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s\n",
		    SDR_record.hand_typ, SDR_record.hand_id, SDR_record.card_typ, SDR_record.card_id,
		    SDR_record.load_typ, SDR_record.load_id, SDR_record.dib_typ, SDR_record.dib_id,
		    SDR_record.cabl_typ, SDR_record.cabl_id, SDR_record.cont_typ, SDR_record.cont_id,
		    SDR_record.lasr_typ, SDR_record.lasr_id, SDR_record.extr_typ, SDR_record.extr_id);
	}

    }
}

/*  Write PMR record  ------------------------------------------------------- */
static void write_PMR_record()
{
    // Even if PMR_Enable is FALSE, we still need to check the pins &
    // connections and build the PMRIndexLUT so that MPR records can index
    // into it.
    int num_pins;
    Loadboard *AdptrBd = (Loadboard*)EV_CURTP->GetActiveLoadboard();
    PackagePin *PinPtr = NULL;
    if (AdptrBd) num_pins = AdptrBd->NumOfPins();
    // fprintf(stderr, "(NumPins)    : %i\n", num_pins);

    int num_sites = AdptrBd->GetMaxSite();
    // fprintf(stderr, "num_sites    : %i\n", num_sites);

    ev_SiteInfo &LoadedSites = EV_CURTP->GetLoadedSites();       // get SelectedSites  // use Loaded Sites?
    ev_SiteIterator nSites (&LoadedSites);

    int PMRIndex = 1;

    if (TR_DEBUG(GHOST, BIT_15, 0)) {
        fprintf(stderr, "------ PMR Record(s) ------\n");
        fprintf(stderr, "(NumPins)    : %i\n", num_pins);
        fprintf(stderr, "Head Num     : %i\n", PMR_record.head_num);
    }

    for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
        PMR_record.site_num = site;
        for (int PinIndex = 0; PinIndex < num_pins; PinIndex++) {
            PinPtr = AdptrBd->GetPin(PinIndex);
            if (PinPtr && PinPtr->GetPinName())
            {
                safecpy(PMR_record.phy_nam, (char*)PinPtr->GetPinName());

                int num_connections = PinPtr->GetNumConnections();
                for (int ConnectionIndex = 0; ConnectionIndex < num_connections; ConnectionIndex++) {

                    PMR_record.pmr_indx = PMRIndex++;

                    Connection *ConnectionPtr
                        = PinPtr->GetConnection(ConnectionIndex);
                    if (ConnectionPtr && (ConnectionPtr->GetPgid() >= 0)) {
                        if (PMR_Enable)
                        {
                            if (ConnectionPtr->GetName()) {
                                // fprintf(stderr, "\t%s : %s\n", EV_NS(ConnectionPtr->GetName()), EV_NS((char*)ConnectionPtr->GetTCStr(site)));
                                safecpy(PMR_record.chan_nam, EV_NS((char*)ConnectionPtr->GetTCStr(site)));
                                if (strlen(ConnectionPtr->GetName()) > 0) {
                                    sprintf(PMR_record.phy_nam, "%s.%s", EV_NS((char*)PinPtr->GetPinName()), EV_NS(ConnectionPtr->GetName()));
                                } else {
                                    sprintf(PMR_record.phy_nam, "%s", EV_NS((char*)PinPtr->GetPinName()));
                                }
                            }

                            PMR_record.rec_len  = 6+strlen(PMR_record.chan_nam)+1
                                                  +strlen(PMR_record.phy_nam)+1
                                                  +strlen(PMR_record.log_nam)+1;

                            writeSTDF_datafield ((char *) &(PMR_record), 4);
                            writeSTDF_datafield ((char *) &PMR_record.pmr_indx, 2);
                            writeSTDF_datafield ((char *) &PMR_record.chan_typ, 2);
                            writeSTDF_var_datafield ((char *) &PMR_record.chan_nam, strlen(PMR_record.chan_nam));
                            writeSTDF_var_datafield ((char *) &PMR_record.phy_nam, strlen(PMR_record.phy_nam));
                            writeSTDF_var_datafield ((char *) &PMR_record.log_nam, strlen(PMR_record.log_nam));
                            writeSTDF_datafield ((char *) &PMR_record.head_num, 1);
                            writeSTDF_datafield ((char *) &PMR_record.site_num, 1);

                            if (TR_DEBUG(GHOST, BIT_15, 0)) {
                                fprintf(stderr, "Index        : %5i   Chan Name : %-8s   Site Num  : %i   Pin Name  : %s  (LTX internal Pgid : %i)\n",
                                        PMR_record.pmr_indx, PMR_record.chan_nam, PMR_record.site_num, PMR_record.phy_nam, ConnectionPtr->GetPgid());
                            }

                            if (ATDF_format) {
                                fprintf(ATDF_FILE, "PMR:%i|%i|%s|%s|%s|%i|%i\n",
                                        PMR_record.pmr_indx, PMR_record.chan_typ, PMR_record.chan_nam, PMR_record.phy_nam,
                                        PMR_record.log_nam, PMR_record.head_num, PMR_record.site_num);
                            }
                        }

                        PMRIndexLUT[ConnectionPtr->GetPgid()][site]
                            = PMR_record.pmr_indx;
                        //PMRIndexLUT[ConnectionPtr->GetPgid()][7]    = PMR_record.pmr_indx;  // for pintest.eva
                        //PMRIndexLUT[ConnectionPtr->GetPgid()][11]   = PMR_record.pmr_indx;

                    }
                }  // end of connection iteration
            }
        }  // end of pin iteration
    }  // end of site iteration

    /*
      for (ii = 0; ii < 40; ii++) {
      fprintf(stderr, "[%3i]  ", ii);
      for (int jj = 0; jj < ev_MaxSite; jj++) { fprintf(stderr, "%5i ", PMRIndexLUT[ii][jj]); }
      fprintf(stderr, "\n");
      }
    */
}

/*  Write PGR record  ------------------------------------------------------- */
static void write_PGR_record()
{
    if (PGR_Enable) {
	int NumGroups = TR_GetNumOfNames(EV_PIN_GROUP);
	// fprintf(stderr, "NumGroups : %i\n", NumGroups);

	if (NumGroups > 0) {
	    char** PinGroupList = new char*[NumGroups];
	    for (int PGIndex = 0; PGIndex < NumGroups; PGIndex++) {
	        PinGroupList[PGIndex] = new char[81];
	    }

	    int PGRIndex = 32768;                                       // starting Group Index (range 32768..65535)

	    TR_GetNameList(PinGroupList, NumGroups, 80, EV_PIN_GROUP);  // get all User-defined PinGroups
	    for (PGIndex = 0; PGIndex < NumGroups; PGIndex++) {
	        PGR_record.grp_indx = PGRIndex++;
		safecpy(PGR_record.grp_nam, PinGroupList[PGIndex]);
		EV_Pgid PGPgid(EV_Pgid::NameToPin(PinGroupList[PGIndex]));  // get Pgid of this PinGroup
		//d PGPgid.DebugDump();
		int NumPins = PGPgid.NumPins();
		PGR_record.indx_cnt = NumPins;

		if (NumPins > 0) {

		    PGR_record.rec_len  = 4
		                          +strlen(PGR_record.grp_nam)+1
		                          +(PGR_record.indx_cnt*2);
		    writeSTDF_datafield ((char *) &(PGR_record), 4);
		    writeSTDF_datafield ((char *) &PGR_record.grp_indx, 2);
		    writeSTDF_var_datafield ((char *) &PGR_record.grp_nam, strlen(PGR_record.grp_nam));
		    writeSTDF_datafield ((char *) &PGR_record.indx_cnt, 2);

		    if (TR_DEBUG(GHOST, BIT_15, 0)) {
		        fprintf(stderr, "------ PGR Record ------\n");
			fprintf(stderr, "Group Index  : %5i\n", PGR_record.grp_indx);
			fprintf(stderr, "Group Name   : %s\n",  PGR_record.grp_nam);
			fprintf(stderr, "Index Count  : %i\n",  PGR_record.indx_cnt);
		    }

		    if (ATDF_format) fprintf(ATDF_FILE, "PGR:%i|%s|",
					     PGR_record.grp_indx, PGR_record.grp_nam);

		    for (int PGIndex2 = 0; PGIndex2 < NumPins; PGIndex2++) {
		        EV_Pgid PinPgid = PGPgid.GetPgid(PGIndex2);
			PGR_record.pmr_indx = PMRIndexLUT[PinPgid][1];  // Always getting PMR Indexes from Site 1 (PGR has no site field)

			writeSTDF_datafield ((char *) &PGR_record.pmr_indx, 2);

			if (TR_DEBUG(GHOST, BIT_15, 0)) fprintf(stderr, "PMR Index    : %5i (%s)  (LTX internal Pgid : %i)\n",
								PGR_record.pmr_indx, PinPgid.GetName(), (int)PinPgid);
			if (ATDF_format) fprintf(ATDF_FILE, "%i,", PGR_record.pmr_indx);      // *****
		    }

		    if (ATDF_format) fprintf(ATDF_FILE, "\n");
		}
	    }
	    delete PinGroupList;
	}
    }
}

/*  Write WCR record  ------------------------------------------------------- */
static void write_WCR_record()
{
    if (WCR_Enable) {
        BaseSymbol *wafermap = EV_CURTP->GetActiveWaferMap();
        if (wafermap != NULL) {
            //d fprintf(stderr, "The ActiveWaferMap is : %s\n", wafermap->GetName());

            // for reference, see 4gl_tools/wafermap_motif/enVisionInit.cxx
            EVO_WaferDescriptor *waferdescrptr = (EVO_WaferDescriptor*)wafermap;

            WCR_record.wafr_siz = waferdescrptr->GetDiamterExpr()->GetValue();
            WCR_record.die_ht   = waferdescrptr->GetDieYExpr()->GetValue();
            WCR_record.die_wid  = waferdescrptr->GetDieXExpr()->GetValue();

            // If units for Diameter, height (Y) and width (X) are all the same, set wf_units to this unit
            if ((waferdescrptr->GetDiamterExpr()->GetUnit() == waferdescrptr->GetDieYExpr()->GetUnit()) &&
                (waferdescrptr->GetDiamterExpr()->GetUnit() == waferdescrptr->GetDieXExpr()->GetUnit())) {
                // STDF spec : 0-Unknown, 1-inches, 2-centimeters, 3-millimeters, 4-mils
                // but enVision WaferDescriptor only supports [Inch|Meter]
                if (!strcmp(waferdescrptr->GetDiamterExpr()->GetUnit(), "Inch"))  WCR_record.wf_units = 1; else
                if (!strcmp(waferdescrptr->GetDiamterExpr()->GetUnit(), "Meter")) WCR_record.wf_units = 3; else
                                                                                  WCR_record.wf_units = 0;
                //d fprintf(stderr, "Units are the same, Unit : %i\n", WCR_record.wf_units);
            } else {
            // Units for Diameter, height (Y) and width (X) are not the same, set wf_units to Unknown
                WCR_record.wf_units = 0;
                //d fprintf(stderr, "Units are not same, Unit : %i\n", WCR_record.wf_units);
            }

            switch (waferdescrptr->Orientation()) {
              case Undefined_direction: WCR_record.wf_flat = ' '; break;
              case Left:                WCR_record.wf_flat = 'L'; break;
              case Right:               WCR_record.wf_flat = 'R'; break;
              case Top:                 WCR_record.wf_flat = 'U'; break;
              case Bottom:              WCR_record.wf_flat = 'D'; break;
            }

            // XCoord1stDie()/YCoord1stDie() gives coordinate system
            // XPosition1stDie()/YPosition1stDie() gives 1st tested die position on wafer
            WCR_record.center_x = waferdescrptr->XCoord1stDie();
            WCR_record.center_y = waferdescrptr->YCoord1stDie();

            switch (waferdescrptr->IncreasingXDirection()) {
                // " "-Unknown, L-Left, R-Right
              case Undefined_direction: WCR_record.pos_x = ' '; break;
              case Left:                WCR_record.pos_x = 'L'; break;
              case Right:               WCR_record.pos_x = 'R'; break;
            }
            switch (waferdescrptr->IncreasingYDirection()) {
                // " "-Unknown, U-Up, D-Down
              case Undefined_direction: WCR_record.pos_y = ' '; break;
              case Top:                 WCR_record.pos_y = 'U'; break;
              case Bottom:              WCR_record.pos_y = 'D'; break;
            }
        } else {
	    // Set default (Missing/Invalid) Data
	    //d fprintf (stderr, "Don't know ActiveWaferMap name!\n");
            WCR_record.wafr_siz = 0;
            WCR_record.die_ht   = 0;
            WCR_record.die_wid  = 0;
            WCR_record.wf_units = 0;
            WCR_record.wf_flat  = ' ';
            WCR_record.center_x = -32768;
            WCR_record.center_y = -32768;
            WCR_record.pos_x    = ' ';
            WCR_record.pos_y    = ' ';
        }

        WCR_record.rec_len = 20;
        writeSTDF_datafield ((char *) &(WCR_record), 4);
        writeSTDF_datafield ((char *) &WCR_record.wafr_siz, 4);
        writeSTDF_datafield ((char *) &WCR_record.die_ht, 4);
        writeSTDF_datafield ((char *) &WCR_record.die_wid, 4);
        writeSTDF_datafield ((char *) &WCR_record.wf_units, 1);
        writeSTDF_datafield ((char *) &WCR_record.wf_flat, 1);
        writeSTDF_datafield ((char *) &WCR_record.center_x, 2);
        writeSTDF_datafield ((char *) &WCR_record.center_y, 2);
        writeSTDF_datafield ((char *) &WCR_record.pos_x, 1);
        writeSTDF_datafield ((char *) &WCR_record.pos_y, 1);

        if (TR_DEBUG(GHOST, BIT_15, 0)) {
            fprintf(stderr, "------ WCR Record ------\n");
            fprintf(stderr, "Wafer Size   : %i\n", WCR_record.wafr_siz);
            fprintf(stderr, "Die Height   : %i\n", WCR_record.die_ht);
            fprintf(stderr, "Die Width    : %i\n", WCR_record.die_wid);
            fprintf(stderr, "Wafer Units  : %i\n", WCR_record.wf_units);
            fprintf(stderr, "Wafer Flat   : %c\n", WCR_record.wf_flat);
            fprintf(stderr, "XCoord-Center: %i\n", WCR_record.center_x);
            fprintf(stderr, "YCoord-Center: %i\n", WCR_record.center_y);
            fprintf(stderr, "PositiveXDir : %c\n", WCR_record.pos_x);
            fprintf(stderr, "PositiveYDir : %c\n", WCR_record.pos_y);
        }

	if (ATDF_format) {
	    fprintf(ATDF_FILE, "WCR:%c|%c|%c|%i|%i|%i|%i|%i|%i\n",
		    WCR_record.wf_flat, WCR_record.pos_x, WCR_record.pos_y, WCR_record.wafr_siz, WCR_record.die_ht,
		    WCR_record.die_wid, WCR_record.wf_units, WCR_record.center_x, WCR_record.center_y);
	}

    }
}

/*  Write WIR record  ------------------------------------------------------- */
static void write_WIR_record()
{
    if (WIR_Enable) {
        WIR_record.start_t  = time((time_t *)0);
        if (EV_CURTP->GetWaferId() != NULL)
            safecpy(WIR_record.wafer_id, EV_CURTP->GetWaferId()); else
            strcpy(WIR_record.wafer_id, "");

	// The following records are initialized in initialize_STDF_data() :
	// site_grp

        WIR_record.rec_len = 6+strlen(WIR_record.wafer_id)+1;
        writeSTDF_datafield ((char *) &(WIR_record), 4);
        writeSTDF_datafield ((char *) &WIR_record.head_num, 1);
        writeSTDF_datafield ((char *) &WIR_record.site_grp, 1);
        writeSTDF_datafield ((char *) &WIR_record.start_t, 4);
        writeSTDF_var_datafield ((char *) &WIR_record.wafer_id, strlen(WIR_record.wafer_id));

        if (TR_DEBUG(GHOST, BIT_15, 0)) {
            fprintf(stderr, "------ WIR Record ------\n");
            fprintf(stderr, "Head Num     : %i\n", WIR_record.head_num);
            fprintf(stderr, "Site Group   : %i\n", WIR_record.site_grp);
            fprintf(stderr, "1st Device   : %i\n", WIR_record.start_t);
            fprintf(stderr, "Wafer ID     : %s\n", WIR_record.wafer_id);
        }

	if (ATDF_format) {
	    time_t start_time = time((time_t *)0);
	    struct tm *sts = localtime(&start_time);
	    char ATDF_record_start_t[32];
	    strftime(ATDF_record_start_t, sizeof(ATDF_record_start_t), "%H:%M:%S %d-%b-%Y", sts);
	    // ATDF_record.start_t
	    fprintf(ATDF_FILE, "WIR:%i|%s|%i|%s\n",
		    WIR_record.head_num, ATDF_record_start_t, WIR_record.site_grp, WIR_record.wafer_id);
	}

    }
}

/*  Write WRR record  ------------------------------------------------------- */
static void write_WRR_record()
{
    if (WRR_Enable) {
        WRR_record.finish_t = time((time_t *)0);

	for (int site = 0; site <= ev_MaxSite; site++) {
	  WRR_record.part_cnt += NumPartsTested[site];        // stop-gap until other WRR/HBR/SBR/PCR/Summary decisions made
	}
        WRR_record.good_cnt = NOPARTCNT;                     // DevicePasses[] and DeviceFails[] are not calculated until after
                                                              // the HBR/SBR records are generated and output. The WRR is output prior
	                                                      // to these records, so will use default value for .good_cnt. Defer
	                                                      // to later.
        //safecpy(WRR_record.wafer_id, WIR_record.wafer_id);
        if (EV_CURTP->GetWaferId() != NULL)
            safecpy(WRR_record.wafer_id, EV_CURTP->GetWaferId()); else
            strcpy(WRR_record.wafer_id, "");

        if ((EV_CURTP->GetActiveWaferMap()) != NULL)
            // put active wafermap name in .exc_desc (vs. .usr_desc) since the
            // name is from the test program (vs. User-entered)
            safecpy(WRR_record.exc_desc, (EV_CURTP->GetActiveWaferMap())->GetName()); else
            strcpy(WRR_record.exc_desc, "");

	// The following records are initialized in initialize_STDF_data() :
	// site_grp, rtst_cnt, abrt_cnt, func_cnt, fabwf_id, frame_id, mask_id, usr_desc

        WRR_record.rec_len = 26+strlen(WRR_record.wafer_id)+1
                             +strlen(WRR_record.fabwf_id)+1
                             +strlen(WRR_record.frame_id)+1
                             +strlen(WRR_record.mask_id)+1
                             +strlen(WRR_record.usr_desc)+1
                             +strlen(WRR_record.exc_desc)+1;
        writeSTDF_datafield ((char *) &(WRR_record), 4);
        writeSTDF_datafield ((char *) &WRR_record.head_num, 1);
        writeSTDF_datafield ((char *) &WRR_record.site_grp, 1);
        writeSTDF_datafield ((char *) &WRR_record.finish_t, 4);
        writeSTDF_datafield ((char *) &WRR_record.part_cnt, 4);
        writeSTDF_datafield ((char *) &WRR_record.rtst_cnt, 4);
        writeSTDF_datafield ((char *) &WRR_record.abrt_cnt, 4);
        writeSTDF_datafield ((char *) &WRR_record.good_cnt, 4);
        writeSTDF_datafield ((char *) &WRR_record.func_cnt, 4);
        writeSTDF_var_datafield ((char *) &WRR_record.wafer_id, strlen(WRR_record.wafer_id));
        writeSTDF_var_datafield ((char *) &WRR_record.fabwf_id, strlen(WRR_record.fabwf_id));
        writeSTDF_var_datafield ((char *) &WRR_record.frame_id, strlen(WRR_record.frame_id));
        writeSTDF_var_datafield ((char *) &WRR_record.mask_id, strlen(WRR_record.mask_id));
        writeSTDF_var_datafield ((char *) &WRR_record.usr_desc, strlen(WRR_record.usr_desc));
        writeSTDF_var_datafield ((char *) &WRR_record.exc_desc, strlen(WRR_record.exc_desc));

        if (TR_DEBUG(GHOST, BIT_15, 0)) {
            fprintf(stderr, "------ WRR Record ------\n");
            fprintf(stderr, "Head Num     : %i\n", WRR_record.head_num);
            fprintf(stderr, "Site Group   : %i\n", WRR_record.site_grp);
            fprintf(stderr, "Last Device  : %i\n", WRR_record.finish_t);
            fprintf(stderr, "Parts Tested : %i\n", WRR_record.part_cnt);
            fprintf(stderr, "# Retested   : %i\n", WRR_record.rtst_cnt);
            fprintf(stderr, "# of Aborts  : %i\n", WRR_record.abrt_cnt);
            fprintf(stderr, "# of Good    : %i\n", WRR_record.good_cnt);
            fprintf(stderr, "# of FuncPart: %i\n", WRR_record.func_cnt);
            fprintf(stderr, "Wafer ID     : %s\n", WRR_record.wafer_id);
            fprintf(stderr, "FabWF ID     : %s\n", WRR_record.fabwf_id);
            fprintf(stderr, "Frame ID     : %s\n", WRR_record.frame_id);
            fprintf(stderr, "Mask ID      : %s\n", WRR_record.mask_id);
            fprintf(stderr, "Wfr DescriptU: %s\n", WRR_record.usr_desc);
            fprintf(stderr, "Wfr DescriptE: %s\n", WRR_record.exc_desc);
        }

	if (ATDF_format) {
	    time_t finish_time = time((time_t *)0);
	    struct tm *sts = localtime(&finish_time);
	    char ATDF_record_finish_t[32];
	    strftime(ATDF_record_finish_t, sizeof(ATDF_record_finish_t), "%H:%M:%S %d-%b-%Y", sts);
	    // ATDF_record.finish_t
	    fprintf(ATDF_FILE, "WRR:%i|%s|%i|%s|%i|%i|%i|%i|%i|%s|%s|%s|%s|%s\n",
		    WRR_record.head_num, ATDF_record_finish_t, WRR_record.part_cnt, WRR_record.wafer_id, WRR_record.site_grp,
		    WRR_record.rtst_cnt, WRR_record.abrt_cnt, WRR_record.good_cnt, WRR_record.func_cnt, WRR_record.fabwf_id,
		    WRR_record.frame_id, WRR_record.mask_id, WRR_record.usr_desc, WRR_record.exc_desc);
	}

    }
}

/*  Write PTR record  ------------------------------------------------------- */
static void write_PTR_record()
{
    // The following records are initialized in initialize_STDF_data() :
    // head_num, alarm_id, lo_spec, hi_spec

    PTR_record.rec_len  = 32+strlen(PTR_record.test_txt)+1
                          +strlen(PTR_record.alarm_id)+1
                          +strlen(PTR_record.units)+1
                          +strlen(PTR_record.c_resfmt)+1
                          +strlen(PTR_record.c_llmfmt)+1
                          +strlen(PTR_record.c_hlmfmt)+1;
    writeSTDF_datafield ((char *) &(PTR_record), 4);
    writeSTDF_datafield ((char *) &PTR_record.test_num, 4);
    writeSTDF_datafield ((char *) &PTR_record.head_num, 1);
    writeSTDF_datafield ((char *) &PTR_record.site_num, 1);
    writeSTDF_datafield ((char *) &PTR_record.test_flg, 1);
    writeSTDF_datafield ((char *) &PTR_record.parm_flg, 1);
    writeSTDF_datafield ((char *) &PTR_record.result, 4);
    writeSTDF_var_datafield ((char *) &PTR_record.test_txt, strlen(PTR_record.test_txt));
    writeSTDF_var_datafield ((char *) &PTR_record.alarm_id, strlen(PTR_record.alarm_id));
    writeSTDF_datafield ((char *) &PTR_record.opt_flag, 1);
    writeSTDF_datafield ((char *) &PTR_record.res_scal, 1);
    writeSTDF_datafield ((char *) &PTR_record.llm_scal, 1);
    writeSTDF_datafield ((char *) &PTR_record.hlm_scal, 1);
    writeSTDF_datafield ((char *) &PTR_record.lo_limit, 4);
    writeSTDF_datafield ((char *) &PTR_record.hi_limit, 4);
    writeSTDF_var_datafield ((char *) &PTR_record.units, strlen(PTR_record.units));
    writeSTDF_var_datafield ((char *) &PTR_record.c_resfmt, strlen(PTR_record.c_resfmt));
    writeSTDF_var_datafield ((char *) &PTR_record.c_llmfmt, strlen(PTR_record.c_llmfmt));
    writeSTDF_var_datafield ((char *) &PTR_record.c_hlmfmt, strlen(PTR_record.c_hlmfmt));
    writeSTDF_datafield ((char *) &PTR_record.lo_spec, 4);
    writeSTDF_datafield ((char *) &PTR_record.hi_spec, 4);

    if (TR_DEBUG(GHOST, BIT_15, 0)) {
        fprintf(stderr, "------ PTR Record ------\n");
        fprintf(stderr, "Test Num     : %i\n", PTR_record.test_num);  //<--
        fprintf(stderr, "Head Num     : %i\n", PTR_record.head_num);  //<--
        fprintf(stderr, "Site Num     : %i\n", PTR_record.site_num);  //<--
        fprintf(stderr, "Test Flags   : 0x%02x\n", PTR_record.test_flg);
        fprintf(stderr, "Parm TestFlag: 0x%02x\n", PTR_record.parm_flg);
        fprintf(stderr, "Test Result  : %13.9f\n", PTR_record.result);
        fprintf(stderr, "Test Descrpt : %s\n", PTR_record.test_txt);  //<--
        fprintf(stderr, "Alarm Name   : %s\n", PTR_record.alarm_id);
        fprintf(stderr, "Opt Data Flag: 0x%02x\n", PTR_record.opt_flag);
        fprintf(stderr, "Result Scale : %i\n", PTR_record.res_scal);
        fprintf(stderr, "LowLmt Scale : %i\n", PTR_record.llm_scal);
        fprintf(stderr, "HighLmt Scale: %i\n", PTR_record.hlm_scal);
        fprintf(stderr, "Low Limit    : %13.9f\n", PTR_record.lo_limit);
        fprintf(stderr, "High Limit   : %13.9f\n", PTR_record.hi_limit);
        fprintf(stderr, "Units        : %s\n", PTR_record.units);
        fprintf(stderr, "Result Format: %s\n", PTR_record.c_resfmt);
        fprintf(stderr, "LowLimit Fmt : %s\n", PTR_record.c_llmfmt);
        fprintf(stderr, "HighLimit Fmt: %s\n", PTR_record.c_hlmfmt);
        fprintf(stderr, "Low Spec     : %13.9f\n", PTR_record.lo_spec);
        fprintf(stderr, "High Spec    : %13.9f\n", PTR_record.hi_spec);
    }

    if (ATDF_format) {
        int  PassFailFlag    = ' ';       // PTR_record.test_flg (bits 6-' ', 7-P|F), PTR_record.parm_flg (bit 5-A)
	char AlarmFlags[11]  = "";        // PTR_record.test_flg (bits 0-A, 2-U, 3-T, 4-N, 5-X), PTR_record.parm_flg (bits 0-S, 1-D, 2-O, 3-H, 4-L)
	char LimitCompare[3] = "";        // PTR_record.parm_flg (bits 6-L, 7-H)

	PassFailFlag = (PTR_record.test_flg & 0x80) ? 'F' : 'P';                // bit7 of PTR_record.test_flg is the only bit set

	if (PTR_record.parm_flg & MEAS_LT_LO_LIMIT) strcat(AlarmFlags, "L");    // bit4 of PTR_record.parm_flg
	if (PTR_record.parm_flg & MEAS_GT_HI_LIMIT) strcat(AlarmFlags, "H");    // bit3 of PTR_record.parm_flg

	if (PTR_record.parm_flg & MEAS_EQ_LO_LIMIT) strcat(LimitCompare, "L");  // bit6 of PTR_record.parm_flg (always set)
	if (PTR_record.parm_flg & MEAS_EQ_HI_LIMIT) strcat(LimitCompare, "H");  // bit7 of PTR_record.parm_flg (always set)

        fprintf(ATDF_FILE, "PTR:%i|%i|%i|%13.9f|%c|%s|%s|%s|%s|%s|%13.9f|%13.9f|%s|%s|%s|%13.9f|%13.9f|%i|%i|%i\n",
		PTR_record.test_num, PTR_record.head_num, PTR_record.site_num, PTR_record.result, PassFailFlag, AlarmFlags,
		PTR_record.test_txt, PTR_record.alarm_id, LimitCompare, PTR_record.units, PTR_record.lo_limit, PTR_record.hi_limit,
		PTR_record.c_resfmt, PTR_record.c_llmfmt, PTR_record.c_hlmfmt,
		PTR_record.lo_spec, PTR_record.hi_spec,
		PTR_record.res_scal, PTR_record.llm_scal, PTR_record.hlm_scal);
    }
}

/*  Write MPR record  ------------------------------------------------------- */
static void write_MPR_record()
{
    // The following records are initialized in initialize_STDF_data() :
    // head_num, alarm_id, lo_spec, hi_spec
    int j, k;
    int rtn_stat_bytes = (MPR_record.rtn_icnt % 2 == 0) ? (MPR_record.rtn_icnt/2) : (MPR_record.rtn_icnt/2 + 1);
    MPR_record.rec_len  = 40
                          +(rtn_stat_bytes)
                          +(MPR_record.rslt_cnt*4)
                          +(MPR_record.rtn_icnt*2)
                          +strlen(MPR_record.test_txt)+1
                          +strlen(MPR_record.alarm_id)+1
                          +strlen(MPR_record.units)+1
                          +strlen(MPR_record.units_in)+1
                          +strlen(MPR_record.c_resfmt)+1
                          +strlen(MPR_record.c_llmfmt)+1
                          +strlen(MPR_record.c_hlmfmt)+1;
    writeSTDF_datafield ((char *) &(MPR_record), 4);
    writeSTDF_datafield ((char *) &MPR_record.test_num, 4);
    writeSTDF_datafield ((char *) &MPR_record.head_num, 1);
    writeSTDF_datafield ((char *) &MPR_record.site_num, 1);
    writeSTDF_datafield ((char *) &MPR_record.test_flg, 1);
    writeSTDF_datafield ((char *) &MPR_record.parm_flg, 1);
    writeSTDF_datafield ((char *) &MPR_record.rtn_icnt, 2);
    writeSTDF_datafield ((char *) &MPR_record.rslt_cnt, 2);
    char *rtn_stat_array_ptr = &rtn_stat_array[0];
    for (j = 0; j < rtn_stat_bytes; j++)      { writeSTDF_datafield ((char *) (rtn_stat_array_ptr+j), 1); }
    float *rtn_rslt_array_ptr = &rtn_rslt_array[0];
    for (k = 0; k < MPR_record.rslt_cnt; k++) { writeSTDF_datafield ((char *) (rtn_rslt_array_ptr+k), 4); }
    writeSTDF_var_datafield ((char *) &MPR_record.test_txt, strlen(MPR_record.test_txt));
    writeSTDF_var_datafield ((char *) &MPR_record.alarm_id, strlen(MPR_record.alarm_id));
    writeSTDF_datafield ((char *) &MPR_record.opt_flag, 1);
    writeSTDF_datafield ((char *) &MPR_record.res_scal, 1);
    writeSTDF_datafield ((char *) &MPR_record.llm_scal, 1);
    writeSTDF_datafield ((char *) &MPR_record.hlm_scal, 1);
    writeSTDF_datafield ((char *) &MPR_record.lo_limit, 4);
    writeSTDF_datafield ((char *) &MPR_record.hi_limit, 4);
    writeSTDF_datafield ((char *) &MPR_record.start_in, 4);
    writeSTDF_datafield ((char *) &MPR_record.incr_in,  4);
    short *rtn_indx_array_ptr = &rtn_indx_array[0];
    for (j = 0; j < MPR_record.rtn_icnt; j++) { writeSTDF_datafield ((char *) (rtn_indx_array_ptr+j), 2); }
    writeSTDF_var_datafield ((char *) &MPR_record.units, strlen(MPR_record.units));
    writeSTDF_var_datafield ((char *) &MPR_record.units_in, strlen(MPR_record.units_in));
    writeSTDF_var_datafield ((char *) &MPR_record.c_resfmt, strlen(MPR_record.c_resfmt));
    writeSTDF_var_datafield ((char *) &MPR_record.c_llmfmt, strlen(MPR_record.c_llmfmt));
    writeSTDF_var_datafield ((char *) &MPR_record.c_hlmfmt, strlen(MPR_record.c_hlmfmt));
    writeSTDF_datafield ((char *) &MPR_record.lo_spec, 4);
    writeSTDF_datafield ((char *) &MPR_record.hi_spec, 4);

    if (TR_DEBUG(GHOST, BIT_15, 0)) {
        fprintf(stderr, "------ MPR Record ------\n");
	fprintf(stderr, "Test Num     : %i\n", MPR_record.test_num);
        fprintf(stderr, "Head Num     : %i\n", MPR_record.head_num);
        fprintf(stderr, "Site Num     : %i\n", MPR_record.site_num);
        fprintf(stderr, "Test Flags   : 0x%02x\n", MPR_record.test_flg);
        fprintf(stderr, "Parm TestFlag: 0x%02x\n", MPR_record.parm_flg);
        fprintf(stderr, "Count,PMR Ind: %i\n", MPR_record.rtn_icnt);
        fprintf(stderr, "Count,Results: %i\n", MPR_record.rslt_cnt);
	for (j = 0; j < rtn_stat_bytes; j++)      { fprintf(stderr, "Ret States   : 0x%02x\n", rtn_stat_array[j]); }
	for (k = 0; k < MPR_record.rslt_cnt; k++) { fprintf(stderr, "Ret Results  : %13.9f\n", rtn_rslt_array[k]); }
        fprintf(stderr, "Test Descrpt : %s\n", MPR_record.test_txt);
        fprintf(stderr, "Alarm Name   : %s\n", MPR_record.alarm_id);
        fprintf(stderr, "Opt Data Flag: 0x%02x\n", MPR_record.opt_flag);
        fprintf(stderr, "Result Scale : %i\n", MPR_record.res_scal);
        fprintf(stderr, "LowLmt Scale : %i\n", MPR_record.llm_scal);
        fprintf(stderr, "HighLmt Scale: %i\n", MPR_record.hlm_scal);
        fprintf(stderr, "Low Limit    : %13.9f\n", MPR_record.lo_limit);
        fprintf(stderr, "High Limit   : %13.9f\n", MPR_record.hi_limit);
        fprintf(stderr, "Start In     : %13.9f\n", MPR_record.start_in);
        fprintf(stderr, "Incr In      : %13.9f\n", MPR_record.incr_in);
	for (j = 0; j < MPR_record.rtn_icnt; j++) { fprintf(stderr, "PMR Indexes  : %i\n", rtn_indx_array[j]); }
        fprintf(stderr, "Units        : %s\n", MPR_record.units);
        fprintf(stderr, "Units In     : %s\n", MPR_record.units_in);
        fprintf(stderr, "Result Format: %s\n", MPR_record.c_resfmt);
        fprintf(stderr, "LowLimit Fmt : %s\n", MPR_record.c_llmfmt);
        fprintf(stderr, "HighLimit Fmt: %s\n", MPR_record.c_hlmfmt);
        fprintf(stderr, "Low Spec     : %13.9f\n", MPR_record.lo_spec);
        fprintf(stderr, "High Spec    : %13.9f\n", MPR_record.hi_spec);
    }
}

/*  Update TSR record  ------------------------------------------------------ */
// Variation 1 for PTRs:
static void update_TSR_record(int site, char TestType, int TestID, char* TestName, boolean TestResult, float TestValue)
{
    char key[16];
    TSR_record_c *found_TSR;

    sprintf(key, "%012d@%02d", TestID,site);

    if (!(found_TSR = TSR_records.lookup(key)))
    {
        // This TSR isn't in the hash table - Create and initialize the record...
        TSR_record_ptr = (struct TSR_record_t *) new struct TSR_record_t;

        TSR_record_ptr->head_num = MIR_record.stat_num;
        TSR_record_ptr->site_num = site;
        TSR_record_ptr->test_typ = TestType;
        TSR_record_ptr->test_num = TestID;
        TSR_record_ptr->exec_cnt = 0;        // initialize exec_/fail_/alrm_cnts
        TSR_record_ptr->fail_cnt = 0;
        TSR_record_ptr->alrm_cnt = NOPARTCNT;
        safecpy(TSR_record_ptr->test_nam, TestName);
        strcpy(TSR_record_ptr->seq_name, "");
        strcpy(TSR_record_ptr->test_lbl, "");
        TSR_record_ptr->opt_flag = TSR_RESERVED_BIT_7 + TSR_RESERVED_BIT_6 + TSR_RESERVED_BIT_3 + TEST_TIM_INVALID;
        TSR_record_ptr->test_tim = 0;
        TSR_record_ptr->test_min = TestValue;
        TSR_record_ptr->test_max = TestValue;
        TSR_record_ptr->tst_sums = 0;
        TSR_record_ptr->tst_sqrs = 0;

        // Now create the table data struct and add it to the table...
        found_TSR = new TSR_record_c(key, TSR_record_ptr);
        TSR_records.add(key, found_TSR);
    }

    // Now update the record...
    TSR_record_ptr = found_TSR->getRecord();

    TSR_record_ptr->exec_cnt++;
    if (!TestResult) TSR_record_ptr->fail_cnt++;
    if (TestValue < TSR_record_ptr->test_min) TSR_record_ptr->test_min = TestValue;   // set new test minimum value
    if (TestValue > TSR_record_ptr->test_max) TSR_record_ptr->test_max = TestValue;   // set new test maximum value
    TSR_record_ptr->tst_sums += TestValue;
    TSR_record_ptr->tst_sqrs += (TestValue * TestValue);
}

// Variation 2 for MPRs:
static void update_TSR_record(int site, char TestType, int TestID, char* TestName, int k_ResultCount, char *TSR_kResults_ptr, float *TSR_kValues_ptr)
{
    char key[16];
    TSR_record_c *found_TSR;

    sprintf(key, "%012d@%02d", TestID,site);

    if (!(found_TSR = TSR_records.lookup(key)))
    {
        // This TSR isn't in the hash table - Create and initialize the record...
        TSR_record_ptr = (struct TSR_record_t *) new struct TSR_record_t;

        TSR_record_ptr->head_num = MIR_record.stat_num;
        TSR_record_ptr->site_num = site;
        TSR_record_ptr->test_typ = TestType;
        TSR_record_ptr->test_num = TestID;
        TSR_record_ptr->exec_cnt = 0;                                   // initialize exec_/fail_/alrm_cnts
        TSR_record_ptr->fail_cnt = 0;
        TSR_record_ptr->alrm_cnt = NOPARTCNT;
        safecpy(TSR_record_ptr->test_nam, TestName);
        strcpy(TSR_record_ptr->seq_name, "");
        strcpy(TSR_record_ptr->test_lbl, "");
        TSR_record_ptr->opt_flag = TSR_RESERVED_BIT_7 + TSR_RESERVED_BIT_6 + TSR_RESERVED_BIT_3 + TEST_TIM_INVALID;
        TSR_record_ptr->test_tim = 0;
        TSR_record_ptr->test_min = *(TSR_kValues_ptr);                  // start off with first TestValue in array
        TSR_record_ptr->test_max = *(TSR_kValues_ptr);
        TSR_record_ptr->tst_sums = 0;
        TSR_record_ptr->tst_sqrs = 0;

        // Now create the table data struct and add it to the table...
        found_TSR = new TSR_record_c(key, TSR_record_ptr);
        TSR_records.add(key, found_TSR);
    }

    // Now update the record...
    TSR_record_ptr = found_TSR->getRecord();

    // per discussion with Raffaele Lembo (990125), for 'k' results of an MPR record, the
    // .exec_cnt field will be incremented by 'k', and 'k' results will be processed into
    // the .tst_sums and .tst_sqrs fields.
    TSR_record_ptr->exec_cnt += k_ResultCount;

    for (int k = 0; k < k_ResultCount; k++) {
        int ResultsIndex = k / 2;
        char TwoNibbleStatus = *(TSR_kResults_ptr+ResultsIndex);
        if (k % 2 == 0) {
            if (!((TwoNibbleStatus & 0x0F) == 0x02)) TSR_record_ptr->fail_cnt++;
        } else {
            if (!(((TwoNibbleStatus >> 4) & 0x0F) == 0x02)) TSR_record_ptr->fail_cnt++;
        }

        float TestValue = *(TSR_kValues_ptr+k);
        if (TestValue < TSR_record_ptr->test_min) TSR_record_ptr->test_min = TestValue;   // set new test minimum value
        if (TestValue > TSR_record_ptr->test_max) TSR_record_ptr->test_max = TestValue;   // set new test maximum value
        TSR_record_ptr->tst_sums += TestValue;
        TSR_record_ptr->tst_sqrs += (TestValue * TestValue);
    }
}

// Variation 3 for FTRs:
static void update_TSR_record(int site, char TestType, int TestID, char* TestName, boolean TestResult)
{
    char key[16];
    TSR_record_c *found_TSR;

    sprintf(key, "%012d@%02d", TestID,site);

    if (!(found_TSR = TSR_records.lookup(key)))
    {
        // This TSR isn't in the hash table - Create and initialize the record...
        TSR_record_ptr = (struct TSR_record_t *) new struct TSR_record_t;

        TSR_record_ptr->head_num = MIR_record.stat_num;
        TSR_record_ptr->site_num = site;
        TSR_record_ptr->test_typ = TestType;
        TSR_record_ptr->test_num = TestID;
        TSR_record_ptr->exec_cnt = 0;                                   // initialize exec_/fail_/alrm_cnts
        TSR_record_ptr->fail_cnt = 0;
        TSR_record_ptr->alrm_cnt = NOPARTCNT;
        safecpy(TSR_record_ptr->test_nam, TestName);
        strcpy(TSR_record_ptr->seq_name, "");
        strcpy(TSR_record_ptr->test_lbl, "");
        TSR_record_ptr->opt_flag = TSR_RESERVED_BIT_7 + TSR_RESERVED_BIT_6 + TST_SQRS_INVALID +
                                   TST_SUMS_INVALID + TSR_RESERVED_BIT_3 + TEST_TIM_INVALID +
                                   TEST_MAX_INVALID + TEST_MIN_INVALID;
        TSR_record_ptr->test_tim = 0;
        TSR_record_ptr->test_min = 0;
        TSR_record_ptr->test_max = 0;
        TSR_record_ptr->tst_sums = 0;
        TSR_record_ptr->tst_sqrs = 0;

        // Now create the table data struct and add it to the table...
        found_TSR = new TSR_record_c(key, TSR_record_ptr);
        TSR_records.add(key, found_TSR);
    }

    // Now update the record...
    TSR_record_ptr = found_TSR->getRecord();

    TSR_record_ptr->exec_cnt++;
    if (!TestResult) TSR_record_ptr->fail_cnt++;
}

/*  Clear TSR records  ------------------------------------------------------ */
static void clear_TSR_record()
{
    struct TSR_record_c *entry;
    char *key;

    entry = TSR_records.iterate();
    while (entry != NULL)
    {
        key = entry->getKey();
        TSR_records.rm(key);
        delete entry;
        entry = TSR_records.next();
    }
}

/* Compare routines for binary tree insertion... */
static int compare_TSR_records(void *p1, void *p2)
{
    TSR_record_c *t1 = (TSR_record_c *)p1;
    TSR_record_c *t2 = (TSR_record_c *)p2;

    return (strcmp(t1->getKey(), t2->getKey()));
}

static int compare_TSR_records_by_site(void *p1, void *p2)
{
    TSR_record_c *t1 = (TSR_record_c *)p1;
    TSR_record_c *t2 = (TSR_record_c *)p2;

    char *key1 = t1->getKey();
    char *key2 = t2->getKey();
    char *site1 = strchr(key1, '@') + 1;
    char *site2 = strchr(key2, '@') + 1;

    int ret = strcmp(site1, site2);

    if(ret)   // Sites are different, return the difference...
        return ret;
    else
        // Sites are the same, compare the whole keys (starting with the
        // TestID).
        return (strcmp(key1, key2));
}

// Print function used by twalk() to output one record from the sorted tree.
static void write_one_TSR_record(const void *vr, VISIT order, int level)
{

level = 0; // for warning free

    if ((order == postorder) || (order == leaf) && (vr != NULL))
    {
        TSR_record_c *entry = *(TSR_record_c **)vr;

        if((TSR_record_ptr = entry->getRecord()) == NULL)
            return;

        TSR_record.rec_len  = 40+strlen(TSR_record_ptr->test_nam)+1
                              +strlen(TSR_record_ptr->seq_name)+1
                              +strlen(TSR_record_ptr->test_lbl)+1;

        writeSTDF_datafield ((char *) &(TSR_record), 4);
        writeSTDF_datafield ((char *) &TSR_record_ptr->head_num, 1);
        writeSTDF_datafield ((char *) &TSR_record_ptr->site_num, 1);
        writeSTDF_datafield ((char *) &TSR_record_ptr->test_typ, 1);
        writeSTDF_datafield ((char *) &TSR_record_ptr->test_num, 4);
        writeSTDF_datafield ((char *) &TSR_record_ptr->exec_cnt, 4);
        writeSTDF_datafield ((char *) &TSR_record_ptr->fail_cnt, 4);
        writeSTDF_datafield ((char *) &TSR_record_ptr->alrm_cnt, 4);
        writeSTDF_var_datafield ((char *) &TSR_record_ptr->test_nam, strlen(TSR_record_ptr->test_nam));
        writeSTDF_var_datafield ((char *) &TSR_record_ptr->seq_name, strlen(TSR_record_ptr->seq_name));
        writeSTDF_var_datafield ((char *) &TSR_record_ptr->test_lbl, strlen(TSR_record_ptr->test_lbl));
        writeSTDF_datafield ((char *) &TSR_record_ptr->opt_flag, 1);
        writeSTDF_datafield ((char *) &TSR_record_ptr->test_tim, 4);
        writeSTDF_datafield ((char *) &TSR_record_ptr->test_min, 4);
        writeSTDF_datafield ((char *) &TSR_record_ptr->test_max, 4);
        writeSTDF_datafield ((char *) &TSR_record_ptr->tst_sums, 4);
        writeSTDF_datafield ((char *) &TSR_record_ptr->tst_sqrs, 4);

        if (TR_DEBUG(GHOST, BIT_15, 0)) {
            fprintf(stderr, "------ TSR Record ------\n");
            fprintf(stderr, "Head Num     : %i\n", TSR_record_ptr->head_num);
            fprintf(stderr, "Site Num     : %i\n", TSR_record_ptr->site_num);
            fprintf(stderr, "Test Typ     : %c\n", TSR_record_ptr->test_typ);
            fprintf(stderr, "Test Num     : %i\n", TSR_record_ptr->test_num);
            fprintf(stderr, "Exec Count   : %i\n", TSR_record_ptr->exec_cnt);
            fprintf(stderr, "Fail Count   : %i\n", TSR_record_ptr->fail_cnt);
            fprintf(stderr, "Alarm Count  : %i\n", TSR_record_ptr->alrm_cnt);
            fprintf(stderr, "Test Name    : %s\n", TSR_record_ptr->test_nam);
            fprintf(stderr, "Seq Name     : %s\n", TSR_record_ptr->seq_name);
            fprintf(stderr, "Test Label   : %s\n", TSR_record_ptr->test_lbl);
            fprintf(stderr, "Opt Data Flag: 0x%02x\n", TSR_record_ptr->opt_flag);
            fprintf(stderr, "Test Time    : %13.9f\n", TSR_record_ptr->test_tim);
            fprintf(stderr, "Min Test Val : %13.9f\n", TSR_record_ptr->test_min);
            fprintf(stderr, "Max Test Val : %13.9f\n", TSR_record_ptr->test_max);
            fprintf(stderr, "Sum Test Val : %13.9f\n", TSR_record_ptr->tst_sums);
            fprintf(stderr, "SumSqrs Vals : %13.9f\n", TSR_record_ptr->tst_sqrs);
        }

        if (ATDF_format)
        {
        }
    }
}

/*  Write TSR record  ------------------------------------------------------- */
static void write_TSR_record()
{
    struct TSR_record_c *entry;

    // for sorting data in binary tree...
    void *root = NULL;

    if (!TSR_Enable)
        return;

    if(!(entry = TSR_records.iterate()))
        return;

    TSR_by_site = EV_CURTP->GetUpdateBreakout();

    while (entry != NULL)
    {
        if ((TSR_record_ptr = entry->getRecord()) == NULL)
            continue;

        // Add the current TSR record to the binary tree for sorting...
        (void) tsearch(entry, &root,
                       TSR_by_site ? compare_TSR_records_by_site
                                   : compare_TSR_records);

        entry = TSR_records.next();
    } // end while()

    // Now output the sorted records...
    twalk(root, write_one_TSR_record);

    free(root);
}

/*  Write HBR record  ------------------------------------------------------- */
static void write_HBR_record()
{
    boolean HBRPerSite = EV_CURTP->GetUpdateBreakout();
#define MaxHWBins   256
    // #define MaxHbins    32768                                            // 0..32767 allowed in STDF
    int HdwrBinArray[ev_MaxSite][MaxHWBins];
    char HdwrBinPFArray[MaxHWBins];
    int BinIndex;
    int HdwrBinNum;
    if (HBR_Enable) {
        BaseSymbol *BinsList[MaxSWBins];                                    // declare BinsList array
        int NumSWBins = EV_GetObjectPtrList(BinsList, MaxSWBins, EV_BIN);   // get all EV_BIN objects, put into BinsList

        // if (HBRPerSite) HBR_record.head_num = EV_CURTP->GetHead()+1; else
        //                 HBR_record.head_num = 255;
        HBR_record.head_num = HBRPerSite ? (EV_CURTP->GetHead()+1):255;

        ev_SiteInfo &LoadedSites = EV_CURTP->GetLoadedSites();              // get LoadedSites
        ev_SiteIterator nSites (&LoadedSites);

        // initialize HdwrBinArray
        for (int SiteIndex = 0; SiteIndex < ev_MaxSite; SiteIndex++) {
            for (BinIndex = 0; BinIndex < MaxHWBins; BinIndex++) HdwrBinArray[SiteIndex][BinIndex] = -1;
            if (!HBRPerSite) break;                                         // if not HBRPerSite, only initialize SiteIndex = 0
        }

        for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
            if (HBRPerSite) HBR_record.site_num = site; else
                            HBR_record.site_num = 0;

            // build up HdwrBinArray; if there is a HardBinNumber, then set element to 0 and add GetCount
            for (BinIndex = 0; (BinIndex < NumSWBins); BinIndex++) {        // iterate thru bins_list array
                EVO_Bin *BinPtr = (EVO_Bin *) BinsList[BinIndex];           // Get pointer to this Bin
                if (BinPtr != NULL) {
                    HdwrBinNum = BinPtr->GetHWBin();

                    if (HdwrBinArray[HBR_record.site_num][HdwrBinNum] == -1) HdwrBinArray[HBR_record.site_num][HdwrBinNum] = 0;
                    if (HBRPerSite) HdwrBinArray[HBR_record.site_num][HdwrBinNum] += BinPtr->GetPerSiteCount(site); else
                                    HdwrBinArray[HBR_record.site_num][HdwrBinNum] += BinPtr->GetCount();

                    if (HdwrBinNum > -1) {
                        if (BinPtr->GetBinType() == EVB_PASS) HdwrBinPFArray[HdwrBinNum] = 'P'; else
                        if (BinPtr->GetBinType() == EVB_FAIL) HdwrBinPFArray[HdwrBinNum] = 'F'; else
                                                              HdwrBinPFArray[HdwrBinNum] = ' ';
                        // switch (BinPtr->GetBinType()) {
                        //   case EVB_PASS : strcpy(HdwrBinPFArray[HdwrBinNum], "P");  break;  // Passing bin
                        //   case EVB_FAIL : strcpy(HdwrBinPFArray[HdwrBinNum], "F");  break;  // Failing bin
                        //   default       : strcpy(HdwrBinPFArray[HdwrBinNum], " ");  break;  // Unknown
                        // }
                    }
                }
            }
            if (TR_DEBUG(GHOST, BIT_15, 0)) fprintf(stderr, "------ HBR Record ------\n");
            for (BinIndex = 0; BinIndex < MaxHWBins; BinIndex++) {
                if (HdwrBinArray[HBR_record.site_num][BinIndex] > -1) {
                    HBR_record.hbin_num = BinIndex;
                    HBR_record.hbin_cnt = HdwrBinArray[HBR_record.site_num][BinIndex];
                    HBR_record.hbin_pf = HdwrBinPFArray[BinIndex];
                    strcpy(HBR_record.hbin_nam, "");                            // No Hdwr bin names used, unless read in or use Sftwr bin names

                    HBR_record.rec_len = 9+strlen(HBR_record.hbin_nam)+1;
                    writeSTDF_datafield ((char *) &(HBR_record), 4);
                    writeSTDF_datafield ((char *) &HBR_record.head_num, 1);
                    writeSTDF_datafield ((char *) &HBR_record.site_num, 1);
                    writeSTDF_datafield ((char *) &HBR_record.hbin_num, 2);
                    writeSTDF_datafield ((char *) &HBR_record.hbin_cnt, 4);
                    writeSTDF_datafield ((char *) &HBR_record.hbin_pf, 1);
                    writeSTDF_var_datafield ((char *) &HBR_record.hbin_nam, strlen(HBR_record.hbin_nam));

                    if (TR_DEBUG(GHOST, BIT_15, 0)) {
                        fprintf(stderr, "Head Num : %i   Site Num : %i   HW Bin Num : %3d   HW Bin Count : %4d   HW P/F : %c   HW Bin Name : %s\n",
                                HBR_record.head_num, HBR_record.site_num, HBR_record.hbin_num,
                                HBR_record.hbin_cnt, HBR_record.hbin_pf, HBR_record.hbin_nam);
                    }

		    if (ATDF_format) {
		        fprintf(ATDF_FILE, "HBR:%i|%i|%d|%d|%c|%s\n",
				HBR_record.head_num, HBR_record.site_num, HBR_record.hbin_num,
				HBR_record.hbin_cnt, HBR_record.hbin_pf, HBR_record.hbin_nam);
		    }

                }
            }
            if (!HBRPerSite) break;
        } // for (site)
    } // if (HBR_Enable)
}

int EVs_SWBinSort(const void *ref, const void *to)
{
    struct EVO_Bin *Ref = (struct EVO_Bin *)ref;
    struct EVO_Bin *To  = (struct EVO_Bin *)to;
    return(Ref->GetSoftBinNumber() <= To->GetSoftBinNumber()) ? -1 : 1;
}

/*  Write SBR record  ------------------------------------------------------- */
static void write_SBR_record()
{
    boolean SBRPerSite = EV_CURTP->GetUpdateBreakout();
    int BinIndex;
    if (SBR_Enable) {
        BaseSymbol *BinsList[MaxSWBins];                                    // declare BinsList array
        int NumSWBins = EV_GetObjectPtrList(BinsList, MaxSWBins, EV_BIN);   // get all EV_BIN objects, put into BinsList

        SBR_record.head_num = SBRPerSite ? (EV_CURTP->GetHead()+1):255;

        ev_SiteInfo &LoadedSites = EV_CURTP->GetLoadedSites();              // get LoadedSites
        ev_SiteIterator nSites (&LoadedSites);

        // qsort(BinArray, NumberOfEntries, sizeof(struct BinData), EVs_SWBinSort);
        //qsort(BinsList, NumSWBins, sizeof(struct EVO_Bin), EVs_SWBinSort);

        int first_site_flag = 0;
        DevicePasses[0] = 0;
        DeviceFails[0] = 0;

        for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
            if (SBRPerSite) SBR_record.site_num = site; else
                            SBR_record.site_num = 0;

            if (TR_DEBUG(GHOST, BIT_15, 0)) fprintf(stderr, "------ SBR Record ------\n");

            for (BinIndex = 0; (BinIndex < NumSWBins); BinIndex++) {        // iterate thru bins_list array
                EVO_Bin *BinPtr = (EVO_Bin *) BinsList[BinIndex];           // get pointer to this Bin
                if (BinPtr != NULL) {

                    SBR_record.sbin_num = BinPtr->GetSoftBinNumber();
                    if (SBRPerSite) SBR_record.sbin_cnt = BinPtr->GetPerSiteCount(site); else
                                    SBR_record.sbin_cnt = BinPtr->GetCount();
                    if (BinPtr->GetBinType() == EVB_PASS) {
                        SBR_record.sbin_pf = 'P';
                        if (SBRPerSite) DevicePasses[site] += BinPtr->GetPerSiteCount(site);
                        if (!first_site_flag) DevicePasses[0] += BinPtr->GetCount();   // only get all-sites count once
                    } else
                    if (BinPtr->GetBinType() == EVB_FAIL) {
                        SBR_record.sbin_pf = 'F';
                        if (SBRPerSite) DeviceFails[site] += BinPtr->GetPerSiteCount(site);
                        if (!first_site_flag) DeviceFails[0] += BinPtr->GetCount();    // only get all-sites count once
                    } else
                        SBR_record.sbin_pf = ' ';  // update Passes or Fails ?

                    safecpy(SBR_record.sbin_nam, BinPtr->GetName());

                    SBR_record.rec_len = 9+strlen(SBR_record.sbin_nam)+1;
                    writeSTDF_datafield ((char *) &(SBR_record), 4);
                    writeSTDF_datafield ((char *) &SBR_record.head_num, 1);
                    writeSTDF_datafield ((char *) &SBR_record.site_num, 1);
                    writeSTDF_datafield ((char *) &SBR_record.sbin_num, 2);
                    writeSTDF_datafield ((char *) &SBR_record.sbin_cnt, 4);
                    writeSTDF_datafield ((char *) &SBR_record.sbin_pf, 1);
                    writeSTDF_var_datafield ((char *) &SBR_record.sbin_nam, strlen(SBR_record.sbin_nam));

                    if (TR_DEBUG(GHOST, BIT_15, 0)) {
                        fprintf(stderr, "Head Num : %i   Site Num : %i   SW Bin Num : %3d   SW Bin Count : %4d   SW P/F : %c   SW Bin Name : %s\n",
                                SBR_record.head_num, SBR_record.site_num, SBR_record.sbin_num,
                                SBR_record.sbin_cnt, SBR_record.sbin_pf, SBR_record.sbin_nam);
                    }

		    if (ATDF_format) {
		        fprintf(ATDF_FILE, "SBR:%i|%i|%d|%d|%c|%s\n",
				SBR_record.head_num, SBR_record.site_num, SBR_record.sbin_num,
				SBR_record.sbin_cnt, SBR_record.sbin_pf, SBR_record.sbin_nam);
		    }

                }
            }
	    first_site_flag++;
            if (!SBRPerSite) break;
        } // for (site)
    } // if (SBR_Enable)
}

void output_PCR()
{
    PCR_record.rec_len = 22;
    writeSTDF_datafield ((char *) &(PCR_record), 4);
    writeSTDF_datafield ((char *) &PCR_record.head_num, 1);
    writeSTDF_datafield ((char *) &PCR_record.site_num, 1);
    writeSTDF_datafield ((char *) &PCR_record.part_cnt, 4);
    writeSTDF_datafield ((char *) &PCR_record.rtst_cnt, 4);
    writeSTDF_datafield ((char *) &PCR_record.abrt_cnt, 4);
    writeSTDF_datafield ((char *) &PCR_record.good_cnt, 4);
    writeSTDF_datafield ((char *) &PCR_record.func_cnt, 4);
    if (TR_DEBUG(GHOST, BIT_15, 0)) {
        fprintf(stderr, "------ PCR Record ------\n");
	fprintf(stderr, "Head Num     : %i\n", PCR_record.head_num);
	fprintf(stderr, "Site Num     : %i\n", PCR_record.site_num);
	fprintf(stderr, "Parts Tested : %i\n", PCR_record.part_cnt);
	fprintf(stderr, "# Retested   : %i\n", PCR_record.rtst_cnt);
	fprintf(stderr, "# of Aborts  : %i\n", PCR_record.abrt_cnt);
	fprintf(stderr, "# of Good    : %i\n", PCR_record.good_cnt);
	fprintf(stderr, "# of FuncPart: %i\n", PCR_record.func_cnt);
    }

    if (ATDF_format) {
        fprintf(ATDF_FILE, "PCR:%i|%i|%i|%i|%i|%i|%i\n",
		PCR_record.head_num, PCR_record.site_num, PCR_record.part_cnt, PCR_record.rtst_cnt,
		PCR_record.abrt_cnt, PCR_record.good_cnt, PCR_record.func_cnt);
    }
}

/*  Write PCR record  ------------------------------------------------------- */
static void write_PCR_record()
{
    if (PCR_Enable) {
        boolean PCRPerSite = EV_CURTP->GetUpdateBreakout();

	// The following records are initialized in initialize_STDF_data() :
	// head_num, rtst_cnt, abrt_cnt, func_cnt

	// if Summaries per-site, then output PCR per-site.
        if (PCRPerSite) {
	    ev_SiteInfo &LoadedSites = EV_CURTP->GetLoadedSites();      // get LoadedSites
	    ev_SiteIterator nSites (&LoadedSites);
	    for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
	        PCR_record.site_num = site;

		PCR_record.part_cnt = DevicePasses[site]+DeviceFails[site];
		PCR_record.good_cnt = DevicePasses[site];

		output_PCR();
	    } // for (site)
	}
	// if Summaries per-site or all-sites, then output PCR w/ TH=255.
	PCR_record.head_num = 255;
	PCR_record.site_num = 0;

	PCR_record.part_cnt = DevicePasses[0]+DeviceFails[0];
	PCR_record.good_cnt = DevicePasses[0];

	output_PCR();
    }
}


/*  Write DTR record  ------------------------------------------------------- */
//static void write_DTR_record(char monkey[100])
static void write_DTR_record()
{

//  fprintf(stderr, "%s", monkey);

    if (DTR_Enable) {
//        char DatalogComment[100];
//	strcpy(DatalogComment, monkey);
//        safecpy(DTR_record.text_dat, DatalogComment);

	DTR_record.rec_len  = strlen(DTR_record.text_dat)+1;
	writeSTDF_datafield ((char *) &(DTR_record), 4);
	writeSTDF_var_datafield ((char *) &DTR_record.text_dat, strlen(DTR_record.text_dat));

        if (TR_DEBUG(GHOST, BIT_15, 0)) {
            fprintf(stderr, "------ DTR Record ------\n");
            fprintf(stderr, "Text Data    : %s\n", DTR_record.text_dat);
	}

	if (ATDF_format) {
	    fprintf(ATDF_FILE, "DTR:%s\n", DTR_record.text_dat);
	}
    }
}


void sred_STDFV4_BinaryDL::Setup(EV_SetupDlog&dlog,FILE*fout,boolean immediate,void*ptr)
{
    fprintf(stderr, "\nSTDF(v4) Datalogger, %s\n\n", REV);
    open_STDF_file();

    initialize_STDF_data();

    write_FAR_record();
    write_MIR_record();
    if (MIR_record.rtst_cod == 'Y') write_RDR_record();

    write_SDR_record();
    write_PMR_record();
    write_PGR_record();

    // if (!strcmp(STDFV4LogObjPtr->GetValue(StringCol, MIR_TEST_COD), "000")) {
    if (WaferSort) {
        write_WCR_record();
        write_WIR_record();
    }
}

void sred_STDFV4_BinaryDL::ExecStart(EV_ExecStartDlog&dlog,FILE*fout,boolean immediate,void*ptr)
{
    fprintf(stderr, "\nSTDF(v4) Datalogger, %s\n\n", REV);

    //open_STDF_file();
}

void sred_STDFV4_BinaryDL::ExecEnd(EV_ExecEndDlog&dlog,FILE*fout,boolean immediate,void*ptr)
{
    if (TR_DEBUG(GHOST, BIT_15, 0)) { fprintf(stderr, "sred_STDFV4_BinaryDL::ExecEnd()\n"); }
    if (stdf_file_open) close_STDF_file();
}

void sred_STDFV4_BinaryDL::StartOfTest(EV_TestDlog&dlog,FILE*fout,boolean immediate,void*ptr)
{

    if (!stdf_file_open) {
        open_STDF_file();

	initialize_STDF_data();

        write_FAR_record();
        write_MIR_record();
	if (MIR_record.rtst_cod == 'Y') write_RDR_record();

        write_SDR_record();
        write_PMR_record();
	write_PGR_record();

        if (WaferSort) {
            write_WCR_record();
            write_WIR_record();
        }

    }

    else {
        safecpy(STDF_newlotid,EV_CURTP->GetLotId());
        if (strcmp(STDF_newlotid,STDF_oldlotid) != 0) {

//          fprintf(stderr, "IF STATEMENT WORKED\n\n");

        safecpy(STDF_oldlotid,EV_CURTP->GetLotId());
        if (TR_DEBUG(GHOST, BIT_15, 0)) { fprintf(stderr, "sred_STDFV4_BinaryDL::Summary()\n"); }
        if (WaferSort) {
            write_WRR_record();
        }
        write_TSR_record();
        write_HBR_record();
        write_SBR_record();
        write_PCR_record();
        write_MRR_record();
        close_STDF_file();

        open_STDF_file();

	initialize_STDF_data();

        write_FAR_record();
        write_MIR_record();
	if (MIR_record.rtst_cod == 'Y') write_RDR_record();

        write_SDR_record();
        write_PMR_record();
	write_PGR_record();

        if (WaferSort) {
            write_WCR_record();
            write_WIR_record();
        }

        safecpy(STDF_oldlotid,EV_CURTP->GetLotId());

       }
    }

    ev_SiteInfo &SelectedSites = EV_CURTP->GetSelectedSites();          // get SelectedSites
    ev_SiteIterator nSites (&SelectedSites);
    for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
        NumTestsExecuted[site] = 0;                                     // initialize number of tests for each site
    }

   //  TI time and date

//    time_t start_time = time((time_t *)0);
//    struct tm *sts = localtime(&start_time);
//    strftime(PRR_record.part_txt, sizeof(PRR_record.part_txt), "%H:%M:%S %d-%a-%Y", sts);

   //  TI time and date

    if (PIR_Enable) {
        /*  Write PIR record  ------------------------------------------------------- */

	// The following records are initialized in initialize_STDF_data() :
	// head_num

        for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
            PIR_record.site_num = site;

            PIR_record.rec_len  = sizeof(PIR_record)-4;
            writeSTDF_datafield ((char *) &(PIR_record), (int)sizeof(PIR_record));

            if (TR_DEBUG(GHOST, BIT_15, 0)) {
                fprintf(stderr, "------ PIR Record ------\n");
                fprintf(stderr, "Head Num     : %i\n", PIR_record.head_num);
                fprintf(stderr, "Site Num     : %i\n", PIR_record.site_num);
            }

	    if (ATDF_format) {
	        fprintf(ATDF_FILE, "PIR:%i|%i\n",
			PIR_record.head_num, PIR_record.site_num);
	    }

        }

    time_t part_time = time((time_t *)0);
    struct tm *sts = localtime(&part_time);
    strftime(part_date_stamp, sizeof(part_date_stamp), "%Y%m%d%H%M%S", sts);    // Y2K compliant with "Y"

//    safecpy(DTR_record.text_dat, part_date_stamp);
    strcpy(DTR_record.text_dat, "PART_TIME:");
    strcat(DTR_record.text_dat, part_date_stamp);
    write_DTR_record();

    }
}

void sred_STDFV4_BinaryDL::EndOfTest(EV_EndOfTestDlog&dlog,FILE*fout,boolean immediate,void*ptr)
{
//    write_DTR_record("TESTING NEW CALL");     // bogus call, just to prove that a DTR can be written and processed correctly
    int  part_flag_field;
    if (PRR_Enable) {
        /*  Write PRR record  ------------------------------------------------------- */
	// The following records are initialized in initialize_STDF_data() :
	// head_num, num_test, part_txt, part_fix

        EVO_Flow *FlowPtr = (EVO_Flow *) EV_CURTP->GetActiveNewFlow();   // get pointer to active Flow
        ev_SiteInfo &SelectedSites = EV_CURTP->GetSelectedSites();       // get SelectedSites
        ev_SiteIterator nSites (&SelectedSites);
        for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
            PRR_record.site_num = site;
            part_flag_field = 0;
            part_flag_field = (part_flag_field | ((dlog.GetResult(site) ? 0:1) << 3));      // GetResult = 1 if PASS, = 0 if FAIL. Bit 3 = 0 if part passed, = 1 if part failed.
            //  Bits 2...0 of part_flg (cannot) be determined at this time (971113). Set to 0.
            PRR_record.part_flg = part_flag_field;
	    PRR_record.num_test = NumTestsExecuted[site];

            const EVO_Bin *BinPtr = FlowPtr->GetBin(site);          // get the last bin/site
            if (BinPtr != NULL) {
                PRR_record.hard_bin = BinPtr->GetHWBin();
                PRR_record.soft_bin = BinPtr->GetSoftBinNumber();
            } else {
                PRR_record.hard_bin = 0;                            // there is no STDF-defined default
                PRR_record.soft_bin = NOSWBIN;
            }
            // Only one pair of X/Y coordinates are available. For multi-site applications,
            // sites 2..n, will contain the same X/Y coordinates as site 1. STDF data processing
            // must use the X/Y coordinates of site 1 and the site number, to calculate
            // the X/Y coordinates of sites 2..n.
            PRR_record.x_coord  = EV_CURTP->GetWaferXCoord();       // missing value: -32768, legal values: -32767..32767
            PRR_record.y_coord  = EV_CURTP->GetWaferYCoord();

            PRR_record.test_t   = (FlowPtr->GetLastExecTimeExpr()->GetValue(site)*1000);    // elapsed time (test time)

            // sprintf(PRR_record.part_id, "%d", dlog.GetSerialNumber(site));    removed 25feb00 cjp

    // TI mods for non-standard data

            sprintf(PRR_record.part_id, "%d:%.0f:%.0f:%.0f:%.0f", 
                    dlog.GetSerialNumber(site),
                    GetExprVal("IDLot",   site, BADNUM),
                    GetExprVal("WaferID", site, BADNUM),
                    GetExprVal("xID",     site, BADNUM),
                    GetExprVal("yID",     site, BADNUM));

            sprintf(PRR_record.part_txt, "%s:%.2f:%.2f:%.2f:%.2f:%.2f:%.2f:%.2f:%.2f:%.2f:%.2f:%.2f:%.2f:%.2f:%.2f", 
                    GetExprStr("BoardID", "BoardID"),             //  delete when board id works
       //           GetExprVal("BoardID",    site, BADNUM),       //  use when board id test works
		    GetExprVal("biddc1",   site, BADNUM),
		    GetExprVal("biddc2",   site, BADNUM),
		    GetExprVal("biddc3",   site, BADNUM),
		    GetExprVal("biddvddh",   site, BADNUM),
                    GetExprVal("biddTemp1",   site, BADNUM),
                    GetExprVal("stressTemp1",   site, BADNUM),
                    GetExprVal("n_dense", site, BADNUM),
                    GetExprVal("p_dense", site, BADNUM),
                    GetExprVal("n_iso", site, BADNUM),
                    GetExprVal("p_min", site, BADNUM),
                    GetExprVal("n_min", site, BADNUM),
                    GetExprVal("repwring", site, BADNUM),
                    GetExprVal("ser_ring", site, BADNUM),
                    GetExprVal("freq_cpu", site, BADNUM));

    // TI mods for non-standard data

            PRR_record.rec_len  = 17+strlen(PRR_record.part_id)+1
                                  +strlen(PRR_record.part_txt)+1
                                  +strlen(PRR_record.part_fix)+1;
            writeSTDF_datafield ((char *) &(PRR_record), 4);
            writeSTDF_datafield ((char *) &PRR_record.head_num, 1);
            writeSTDF_datafield ((char *) &PRR_record.site_num, 1);
            writeSTDF_datafield ((char *) &PRR_record.part_flg, 1);
            writeSTDF_datafield ((char *) &PRR_record.num_test, 2);
            writeSTDF_datafield ((char *) &PRR_record.hard_bin, 2);
            writeSTDF_datafield ((char *) &PRR_record.soft_bin, 2);
            writeSTDF_datafield ((char *) &PRR_record.x_coord, 2);
            writeSTDF_datafield ((char *) &PRR_record.y_coord, 2);
            writeSTDF_datafield ((char *) &PRR_record.test_t, 4);
            writeSTDF_var_datafield ((char *) &PRR_record.part_id, strlen(PRR_record.part_id));
            writeSTDF_var_datafield ((char *) &PRR_record.part_txt, strlen(PRR_record.part_txt));
            writeSTDF_var_datafield ((char *) &PRR_record.part_fix, strlen(PRR_record.part_fix));

            if (TR_DEBUG(GHOST, BIT_15, 0)) {
                fprintf(stderr, "------ PRR Record ------\n");
                fprintf(stderr, "Head Num     : %i\n", PRR_record.head_num);
                fprintf(stderr, "Site Num     : %i\n", PRR_record.site_num);
                fprintf(stderr, "Part InfoFlag: 0x%02x\n", PRR_record.part_flg);
                fprintf(stderr, "Num of Tests : %i\n", PRR_record.num_test);
                fprintf(stderr, "Hdwr Bin     : %i\n", PRR_record.hard_bin);
                fprintf(stderr, "Sfwr Bin     : %i\n", PRR_record.soft_bin);
                fprintf(stderr, "X Coord      : %i\n", PRR_record.x_coord);
                fprintf(stderr, "Y Coord      : %i\n", PRR_record.y_coord);
                fprintf(stderr, "Test Time    : %imS\n", PRR_record.test_t);
                fprintf(stderr, "Part ID      : %s\n", PRR_record.part_id);
                fprintf(stderr, "Part Descrpt : %s\n", PRR_record.part_txt);
                fprintf(stderr, "Part RprInfo : %s\n", PRR_record.part_fix);
            }

	    if (ATDF_format) {
	        fprintf(ATDF_FILE, "PRR:%i|%i|%s|%i|",
			PRR_record.head_num, PRR_record.site_num, PRR_record.part_id, PRR_record.num_test);
		if (PRR_record.part_flg & 0x08) fprintf(ATDF_FILE, "F|"); else
		                                fprintf(ATDF_FILE, "P|");
		fprintf(ATDF_FILE, "%i|%i|%i|%i|",
			PRR_record.hard_bin, PRR_record.soft_bin, PRR_record.x_coord, PRR_record.y_coord);
		if (PRR_record.part_flg & 0x03) fprintf(ATDF_FILE, "I-or-C|"); else
		                                fprintf(ATDF_FILE, "|");
		if (PRR_record.part_flg & 0x04) fprintf(ATDF_FILE, "Y|"); else
		                                fprintf(ATDF_FILE, "|");
		fprintf(ATDF_FILE, "%i|%s|%s\n",
			PRR_record.test_t, PRR_record.part_txt, PRR_record.part_fix);
	    }

	    NumPartsTested[site]++;
        }
    }
}

void sred_STDFV4_BinaryDL::Reset(EV_ResetDlog&dlog,FILE*fout,boolean immediate,void*ptr)
{
    if (TR_DEBUG(GHOST, BIT_15, 0)) { fprintf(stderr, "sred_STDFV4_BinaryDL::Reset()\n"); }
}

void sred_STDFV4_BinaryDL::Summary(EV_SummaryDlog&dlog, FILE*fout, boolean immediate, void*ptr)
{
    if (TR_DEBUG(GHOST, BIT_15, 0)) { fprintf(stderr, "sred_STDFV4_BinaryDL::Summary()\n"); }
    if (WaferSort) {
        write_WRR_record();
    }
    write_TSR_record();
    write_HBR_record();
    write_SBR_record();
    write_PCR_record();
    write_MRR_record();
    close_STDF_file();
}

void sred_STDFV4_BinaryDL::Wafer(EV_WaferDlog&dlog, FILE*fout, boolean immediate, void*ptr)
{
    if (TR_DEBUG(GHOST, BIT_15, 0)) { fprintf(stderr, "sred_STDFV4_BinaryDL::Wafer()\n"); }
}

void sred_STDFV4_BinaryDL::Characterize(EV_CharacterizeDlog&dlog, FILE*fout, boolean immediate, void*ptr)
{
    if (TR_DEBUG(GHOST, BIT_15, 0)) { fprintf(stderr, "sred_STDFV4_BinaryDL::Characterize()\n"); }
}

void sred_STDFV4_BinaryDL::Release(EV_ReleaseDlog&dlog,FILE*fout,boolean immediate,void*ptr)
{
    if (TR_DEBUG(GHOST, BIT_15, 0)) { fprintf(stderr, "sred_STDFV4_BinaryDL::Release()\n"); }
}

void sred_STDFV4_BinaryDL::TestVoltagePMU(EV_VoltagePMUDlog&dlog,FILE*fout,boolean immediate,void*ptr)
{
    char test_description[256];

    if (TR_DEBUG(GHOST, BIT_15, 0)) { fprintf(stderr, "sred_STDFV4_BinaryDL::TestVoltagePMU()\n"); }

    if (dlog.GetResultSize() > 1) {
        if (MPR_Enable) {
	    MPR_record.test_num = TestIDNumber(dlog.GetTestId(), dlog.GetTestObject());
	    // MPR_record.head_num = dlog.GetTestHead();                // Set after MIR

        MPR_record.opt_flag = 0 | PTR_RESERVED_BIT_1 | NO_LO_SPEC_LIMIT | NO_HI_SPEC_LIMIT;   // no Low/High Specs set
        set_record_limits(TRUE, dlog.GetMin(), dlog.GetMax());

	    ev_PackedSiteInfo &datalog_site = dlog.GetDLogSite();
	    ev_PackedSiteIterator nSites (datalog_site);
	    for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
	        MPR_record.site_num = site;
	    }

	    int test_flag_field = 0;
	    test_flag_field = (test_flag_field | ((dlog.GetResult() ? 0:1) << 7));
	    MPR_record.test_flg = test_flag_field;

	    int parm_flag_field = 0;
	    parm_flag_field += (MEAS_EQ_LO_LIMIT + MEAS_EQ_HI_LIMIT);               // 'Pass' if result == lo_limit or result == hi_limit
	    MPR_record.parm_flg = parm_flag_field;

	    MPR_record.rtn_icnt = dlog.GetResultSize();
	    MPR_record.rslt_cnt = dlog.GetResultSize();

	    int  PinIndex, ArrayIndex;
	    int  FailStat;
	    int  PassStat = 0x2;
	    for (PinIndex = 0; PinIndex < MPR_record.rtn_icnt; PinIndex++) {
	        ArrayIndex = PinIndex / 2;
		if (dlog.GetValue(PinIndex) < MPR_record.lo_limit) { FailStat = 0x5; }
		if (dlog.GetValue(PinIndex) > MPR_record.hi_limit) { FailStat = 0x6; }
		if (PinIndex % 2 == 0) {
		    // rtn_stat_array[ArrayIndex] = (dlog.GetResult(PinIndex)) ? PassStat : FailStat;
		    rtn_stat_array[ArrayIndex] = (dlog.GetAttr(PinIndex)) ? PassStat : FailStat;
		} else {
		    // rtn_stat_array[ArrayIndex] = rtn_stat_array[ArrayIndex] | (((dlog.GetResult(PinIndex)) ? PassStat : FailStat) << 4);
		    rtn_stat_array[ArrayIndex] = rtn_stat_array[ArrayIndex] | (((dlog.GetAttr(PinIndex)) ? PassStat : FailStat) << 4);
		}

		// rtn_indx_array[PinIndex] = PMRIndexLUT[dlog.GetPinDef(PinIndex)][MPR_record.site_num];
		rtn_indx_array[PinIndex] = PMRIndexLUT[dlog.GetPins(PinIndex)][MPR_record.site_num];
	    }

	    for (PinIndex = 0; PinIndex < MPR_record.rslt_cnt; PinIndex++) {
	        rtn_rslt_array[PinIndex] = dlog.GetValue(PinIndex);
	    }

           //  TI special formatting for voltage

                sprintf(test_description, "%s:%s:%4.2f",
                        EV_NS(dlog.GetTestColTitle()),                  // testtype
                        GetExprStr("dcCategoryName", "NotFound"),       // levels
                        GetExprVal("Vddnom", site, BADNUM));            // voltage

                safecpy(FTR_record.test_txt, test_description);

           //  TI special formatting for voltage

    //  sprintf(test_description, DFLT_TEST_TXT_FORMAT_3,
    //          "PMU",
    //          EV_NS(dlog.GetTestObject()),
    //          EV_NS(dlog.GetTestColTitle()));

        safecpy(MPR_record.test_txt, test_description);

	    // Non-site specific record data
	    MPR_record.res_scal = GetScale(dlog.GetValue(0));           // get res_scal from first returned value
	    MPR_record.start_in = 0;
	    MPR_record.incr_in  = 0;

	    strcpy(MPR_record.units, "VOLTS");
	    strcpy(MPR_record.units_in, "");

	    strcpy(MPR_record.c_resfmt, "%7.3f");
	    strcpy(MPR_record.c_llmfmt, "%7.3f");
	    strcpy(MPR_record.c_hlmfmt, "%7.3f");

	    write_MPR_record();
	    NumTestsExecuted[MPR_record.site_num]++;
	    char  *TSR_kResults_ptr = &rtn_stat_array[0];
	    float *TSR_kValues_ptr  = &rtn_rslt_array[0];
	    update_TSR_record(MPR_record.site_num, 'M', MPR_record.test_num, MPR_record.test_txt, MPR_record.rslt_cnt, TSR_kResults_ptr, TSR_kValues_ptr);
	}
    } else {
        if (PTR_Enable) {
	    PTR_record.test_num = TestIDNumber(dlog.GetTestId(), dlog.GetTestObject());
	    // PTR_record.head_num = dlog.GetTestHead();                    // Set after MIR

        PTR_record.opt_flag = 0 | PTR_RESERVED_BIT_1 | NO_LO_SPEC_LIMIT | NO_HI_SPEC_LIMIT;   // no Low/High Specs set
        set_record_limits(FALSE, dlog.GetMin(), dlog.GetMax());


	    // Non-site specific record data
	    strcpy(PTR_record.units, "VOLTS");
	    strcpy(PTR_record.c_resfmt, "%7.3f");
	    strcpy(PTR_record.c_llmfmt, "%7.3f");
	    strcpy(PTR_record.c_hlmfmt, "%7.3f");


	    //evc_Pgid TotalPins = evc_RunTime::GetAllPins();
	    //evc_Pgid IndPin = TotalPins.GetPin(dlog.GetPinDef());
	    //if (IndPin.Valid()) {
	    //    if (IndPin.IsPin()) fprintf(stderr, "Pin   : %s\n", IndPin.GetName());
	    //    else {
	    //    fprintf(stderr, "Its a group\n");
	    //    if (IndPin.IsGroup()) {
	    //        fprintf(stderr, "Group : %s of %i pins\n", IndPin.GetName(), IndPin.NumPins());
	    //    }
	    //    }
	    //} else fprintf(stderr, "no Valid pin\n");

	    int NumOfPins = dlog.GetResultSize();
	    //if (NumOfPins == 1) {
              // fprintf(stderr, "Testing single pin %s\n", evR_get_pin_name(dlog.GetPins(0)));
	    //} else {
              // fprintf(stderr, "Testing PinGroup '%s' of %i pins:\n", evR_get_pin_name(dlog.GetPinDef()), NumOfPins);
	      //    for (int PinIndex = 0; PinIndex < NumOfPins; PinIndex++) {
	            // fprintf(stderr, "\tPin is %s\n", evR_get_pin_name(dlog.GetPins(PinIndex)));
	      //    }
	    //}

  //       All commented out
	    /*
	    ev_SiteInfo &SelectedSites = EV_CURTP->GetSelectedSites();           // get SelectedSites
	    ev_SiteIterator nSites (&SelectedSites);
	    for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
               PTR_record.site_num = site;

	       for (int PinIndex = 0; PinIndex < NumOfPins; PinIndex++) 
          {
	          //fprintf(stderr, "\tPin is %s\n", evR_get_pin_name(dlog.GetPins(PinIndex)));

		       safecpy(PTR_record.test_txt, test_description);
		       strcat(PTR_record.test_txt, "/");
		       strcat(PTR_record.test_txt, evR_get_pin_name(dlog.GetPins(PinIndex))); // concat PinName

		       double TestResult = dlog.GetValue(0);  // per site, each pin??

		       int test_flag_field = 0;
		       test_flag_field = (test_flag_field | ((dlog.GetResult() ? 0:1) << 7));   // per site, each pin??
		       PTR_record.test_flg = test_flag_field;

		       int parm_flag_field = 0;
		       if (TestResult < PTR_record.lo_limit) parm_flag_field |= MEAS_LT_LO_LIMIT;
		       if (TestResult > PTR_record.hi_limit) parm_flag_field |= MEAS_GT_HI_LIMIT;
		       PTR_record.parm_flg = parm_flag_field;

		       PTR_record.result = TestResult;
		       PTR_record.res_scal = GetScale(TestResult);

		       write_PTR_record();
	       }   // for each pin

	   }   // for each site
	   */
  //        End of commented out section

	    ev_PackedSiteInfo &datalog_site = dlog.GetDLogSite();
	    ev_PackedSiteIterator nSites (datalog_site);
	    for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
	        //fprintf(stderr, "%2d ", site);
	        PTR_record.site_num = site;
	    }

        for (int PinIndex = 0; PinIndex < NumOfPins; PinIndex++)
        {
           //  TI special formatting for voltage

                sprintf(test_description, "%s:%s:%4.2f:%s",
                        EV_NS(dlog.GetTestColTitle()),                      // testtype
                        GetExprStr("dcCategoryName", "NotFound"),           // levels
                        GetExprVal("Vddnom", site, BADNUM),                 // voltage
                        EV_NS(evR_get_pin_name(dlog.GetPins(PinIndex))));   // pin

                safecpy(FTR_record.test_txt, test_description);

           //  TI special formatting for voltage

      //    sprintf(test_description, DFLT_TEST_TXT_FORMAT_4,
      //            "PMU",
      //            EV_NS(dlog.GetTestObject()),
      //            EV_NS(dlog.GetTestColTitle()),
      //            EV_NS(evR_get_pin_name(dlog.GetPins(PinIndex))));

      //    safecpy(PTR_record.test_txt, test_description);

		double TestResult = dlog.GetValue(PinIndex);  // per site, each pin??

		int test_flag_field = 0;
		test_flag_field = (test_flag_field | ((dlog.GetResult() ? 0:1) << 7));  // per site, each pin??
		PTR_record.test_flg = test_flag_field;

		int parm_flag_field = 0;
		parm_flag_field += (MEAS_EQ_LO_LIMIT + MEAS_EQ_HI_LIMIT);               // 'Pass' if result == lo_limit or result == hi_limit
		if (TestResult < PTR_record.lo_limit) parm_flag_field |= MEAS_LT_LO_LIMIT;
		if (TestResult > PTR_record.hi_limit) parm_flag_field |= MEAS_GT_HI_LIMIT;
		PTR_record.parm_flg = parm_flag_field;

		PTR_record.result = TestResult;
		PTR_record.res_scal = GetScale(TestResult);

		write_PTR_record();
		NumTestsExecuted[PTR_record.site_num]++;
		update_TSR_record(PTR_record.site_num, 'P', PTR_record.test_num, PTR_record.test_txt, dlog.GetResult(), TestResult);
	    }   // for each pin
	}
	//fprintf(stderr, "Pin : %s\n", TotalPins.GetPin(dlog.GetPinDef())->GetName());
    }
}

void sred_STDFV4_BinaryDL::TestVoltageADC(EV_VoltageAdcDlog&dlog, FILE* fout, boolean immediate, void* ptr)
{
    char test_description[256];

    if (TR_DEBUG(GHOST, BIT_15, 0)) { fprintf(stderr, "sred_STDFV4_BinaryDL::TestVoltageADC()\n"); }

    if (dlog.GetResultSize() > 1) {
        if (MPR_Enable) {
	    MPR_record.test_num = TestIDNumber(dlog.GetTestId(), dlog.GetTestObject());
	    // MPR_record.head_num = dlog.GetTestHead();                // Set after MIR

        MPR_record.opt_flag = 0 | PTR_RESERVED_BIT_1 | NO_LO_SPEC_LIMIT | NO_HI_SPEC_LIMIT;   // no Low/High Specs set
        set_record_limits(TRUE, dlog.GetMin(), dlog.GetMax());

	    ev_PackedSiteInfo &datalog_site = dlog.GetDLogSite();
	    ev_PackedSiteIterator nSites (datalog_site);
	    for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
	        MPR_record.site_num = site;
	    }

	    int test_flag_field = 0;
	    test_flag_field = (test_flag_field | ((dlog.GetResult() ? 0:1) << 7));
	    MPR_record.test_flg = test_flag_field;

	    int parm_flag_field = 0;
	    parm_flag_field += (MEAS_EQ_LO_LIMIT + MEAS_EQ_HI_LIMIT);               // 'Pass' if result == lo_limit or result == hi_limit
	    MPR_record.parm_flg = parm_flag_field;

	    MPR_record.rtn_icnt = dlog.GetResultSize();
	    MPR_record.rslt_cnt = dlog.GetResultSize();

	    int  PinIndex, ArrayIndex;
	    int  FailStat;
	    int  PassStat = 0x2;
	    for (PinIndex = 0; PinIndex < MPR_record.rtn_icnt; PinIndex++) {
	        ArrayIndex = PinIndex / 2;
		if (dlog.GetValue(PinIndex) < MPR_record.lo_limit) { FailStat = 0x5; }
		if (dlog.GetValue(PinIndex) > MPR_record.hi_limit) { FailStat = 0x6; }
		if (PinIndex % 2 == 0) {
		    // rtn_stat_array[ArrayIndex] = (dlog.GetResult(PinIndex)) ? PassStat : FailStat;
		    rtn_stat_array[ArrayIndex] = (dlog.GetAttr(PinIndex)) ? PassStat : FailStat;
		} else {
		    // rtn_stat_array[ArrayIndex] = rtn_stat_array[ArrayIndex] | (((dlog.GetResult(PinIndex)) ? PassStat : FailStat) << 4);
		    rtn_stat_array[ArrayIndex] = rtn_stat_array[ArrayIndex] | (((dlog.GetAttr(PinIndex)) ? PassStat : FailStat) << 4);
		}

		// rtn_indx_array[PinIndex] = PMRIndexLUT[dlog.GetPinDef(PinIndex)][MPR_record.site_num];
		rtn_indx_array[PinIndex] = PMRIndexLUT[dlog.GetPins(PinIndex)][MPR_record.site_num];
	    }

	    for (PinIndex = 0; PinIndex < MPR_record.rslt_cnt; PinIndex++) {
	        rtn_rslt_array[PinIndex] = dlog.GetValue(PinIndex);
	    }

           //  TI special formatting for voltage

                sprintf(test_description, "%s:%s:%4.2f",
                        EV_NS(dlog.GetTestColTitle()),                  // testtype
                        GetExprStr("dcCategoryName", "NotFound"),       // levels
                        GetExprVal("Vddnom", site, BADNUM));            // voltage

                safecpy(FTR_record.test_txt, test_description);

           //  TI special formatting for voltage

   //   sprintf(test_description, DFLT_TEST_TXT_FORMAT_3,
   //           "ADC",
   //           EV_NS(dlog.GetTestObject()),
   //           EV_NS(dlog.GetTestColTitle()));

   //   safecpy(MPR_record.test_txt, test_description);


	    // Non-site specific record data
	    MPR_record.res_scal = GetScale(dlog.GetValue(0));           // get res_scal from first returned value
	    MPR_record.start_in = 0;
	    MPR_record.incr_in  = 0;

	    strcpy(MPR_record.units, "VOLTS");
	    strcpy(MPR_record.units_in, "");

	    strcpy(MPR_record.c_resfmt, "%7.3f");
	    strcpy(MPR_record.c_llmfmt, "%7.3f");
	    strcpy(MPR_record.c_hlmfmt, "%7.3f");

	    write_MPR_record();
	    NumTestsExecuted[MPR_record.site_num]++;
	    char  *TSR_kResults_ptr = &rtn_stat_array[0];
	    float *TSR_kValues_ptr  = &rtn_rslt_array[0];
	    update_TSR_record(MPR_record.site_num, 'M', MPR_record.test_num, MPR_record.test_txt, MPR_record.rslt_cnt, TSR_kResults_ptr, TSR_kValues_ptr);
	}
    } else {
        if (PTR_Enable) {
	    PTR_record.test_num = TestIDNumber(dlog.GetTestId(), dlog.GetTestObject());
	    // PTR_record.head_num = dlog.GetTestHead();                    // Set after MIR

        PTR_record.opt_flag = 0 | PTR_RESERVED_BIT_1 | NO_LO_SPEC_LIMIT | NO_HI_SPEC_LIMIT;   // no Low/High Specs set
        set_record_limits(FALSE, dlog.GetMin(), dlog.GetMax());


	    // Non-site specific record data
	    strcpy(PTR_record.units, "VOLTS");
	    strcpy(PTR_record.c_resfmt, "%7.3f");
	    strcpy(PTR_record.c_llmfmt, "%7.3f");
	    strcpy(PTR_record.c_hlmfmt, "%7.3f");

	    int NumOfPins = dlog.GetResultSize();

	    ev_PackedSiteInfo &datalog_site = dlog.GetDLogSite();
	    ev_PackedSiteIterator nSites (datalog_site);
	    for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
	        PTR_record.site_num = site;
	    }
	    for (int PinIndex = 0; PinIndex < NumOfPins; PinIndex++) 
       {
           //  TI special formatting for voltage

                sprintf(test_description, "%s:%s:%4.2f:%s",
                        EV_NS(dlog.GetTestColTitle()),                      // testtype
                        GetExprStr("dcCategoryName", "NotFound"),           // levels
                        GetExprVal("Vddnom", site, BADNUM),                 // voltage
                        EV_NS(evR_get_pin_name(dlog.GetPins(PinIndex))));   // pin

                safecpy(FTR_record.test_txt, test_description);

           //  TI special formatting for voltage

   //       sprintf(test_description, DFLT_TEST_TXT_FORMAT_4,
   //               "ADC",
   //               EV_NS(dlog.GetTestObject()),
   //               EV_NS(dlog.GetTestColTitle()),
   //               EV_NS(evR_get_pin_name(dlog.GetPins(PinIndex))));

   //       safecpy(PTR_record.test_txt, test_description);

        double TestResult = dlog.GetValue(PinIndex);  // per site, each pin??

		int test_flag_field = 0;
		test_flag_field = (test_flag_field | ((dlog.GetResult() ? 0:1) << 7));  // per site, each pin??
		PTR_record.test_flg = test_flag_field;

		int parm_flag_field = 0;
		parm_flag_field += (MEAS_EQ_LO_LIMIT + MEAS_EQ_HI_LIMIT);               // 'Pass' if result == lo_limit or result == hi_limit
		if (TestResult < PTR_record.lo_limit) parm_flag_field |= MEAS_LT_LO_LIMIT;
		if (TestResult > PTR_record.hi_limit) parm_flag_field |= MEAS_GT_HI_LIMIT;
		PTR_record.parm_flg = parm_flag_field;

		PTR_record.result = TestResult;
		PTR_record.res_scal = GetScale(TestResult);

		write_PTR_record();
		NumTestsExecuted[PTR_record.site_num]++;
		update_TSR_record(PTR_record.site_num, 'P', PTR_record.test_num, PTR_record.test_txt, dlog.GetResult(), TestResult);
	    }   // for each pin
	}
    }
}

void sred_STDFV4_BinaryDL::TestCurrentPMU(EV_CurrentPMUDlog&dlog, FILE* fout, boolean immediate, void* ptr)
{
    char test_description[256];

    if (TR_DEBUG(GHOST, BIT_15, 0)) { fprintf(stderr, "sred_STDFV4_BinaryDL::TestCurrentPMU()\n"); }

    if (dlog.GetResultSize() > 1) 
    {
        if (MPR_Enable) 
        {
	        MPR_record.test_num = TestIDNumber(dlog.GetTestId(), dlog.GetTestObject());
	        // MPR_record.head_num = dlog.GetTestHead();                // Set after MIR

           MPR_record.opt_flag = 0 | PTR_RESERVED_BIT_1 | NO_LO_SPEC_LIMIT | NO_HI_SPEC_LIMIT;   // no Low/High Specs set
           set_record_limits(TRUE, dlog.GetMin(), dlog.GetMax());

	        ev_PackedSiteInfo &datalog_site = dlog.GetDLogSite();
	        ev_PackedSiteIterator nSites (datalog_site);
	        for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) { MPR_record.site_num = site; }

	        int test_flag_field = 0;
           test_flag_field = (test_flag_field | ((dlog.GetResult() ? 0:1) << 7));
           MPR_record.test_flg = test_flag_field;

	        int parm_flag_field = 0;
	        parm_flag_field += (MEAS_EQ_LO_LIMIT + MEAS_EQ_HI_LIMIT);     // 'Pass' if result == lo_limit or result == hi_limit
	        MPR_record.parm_flg = parm_flag_field;

	        MPR_record.rtn_icnt = dlog.GetResultSize();
	        MPR_record.rslt_cnt = dlog.GetResultSize();

	        int  PinIndex, ArrayIndex;
	        int  FailStat;
	        int  PassStat = 0x2;
	        for (PinIndex = 0; PinIndex < MPR_record.rtn_icnt; PinIndex++) 
           {
	           ArrayIndex = PinIndex / 2;
		        if (dlog.GetValue(PinIndex) < MPR_record.lo_limit) { FailStat = 0x5; }
		        if (dlog.GetValue(PinIndex) > MPR_record.hi_limit) { FailStat = 0x6; }
		        if (PinIndex % 2 == 0)
              {
		           // rtn_stat_array[ArrayIndex] = (dlog.GetResult(PinIndex)) ? PassStat : FailStat;
		           rtn_stat_array[ArrayIndex] = (dlog.GetAttr(PinIndex)) ? PassStat : FailStat;
		        } 
              else 
              {
		           // rtn_stat_array[ArrayIndex] = rtn_stat_array[ArrayIndex] | (((dlog.GetResult(PinIndex)) ? PassStat : FailStat) << 4);
		           rtn_stat_array[ArrayIndex] = rtn_stat_array[ArrayIndex] | (((dlog.GetAttr(PinIndex)) ? PassStat : FailStat) << 4);
		        }

		        // rtn_indx_array[PinIndex] = PMRIndexLUT[dlog.GetPinDef(PinIndex)][MPR_record.site_num];
		        rtn_indx_array[PinIndex] = PMRIndexLUT[dlog.GetPins(PinIndex)][MPR_record.site_num];
	        }

	        for (PinIndex = 0; PinIndex < MPR_record.rslt_cnt; PinIndex++) { rtn_rslt_array[PinIndex] = dlog.GetValue(PinIndex); }

           //  TI special formatting for current

                sprintf(test_description, "%s:%s:%4.2f",
                        EV_NS(dlog.GetTestColTitle()),                  // testtype
                        GetExprStr("dcCategoryName", "NotFound"),       // levels
                        GetExprVal("Vddnom", site, BADNUM));            // voltage

                safecpy(FTR_record.test_txt, test_description);

           //  TI special formatting for current

    //     sprintf(test_description, DFLT_TEST_TXT_FORMAT_3,
    //          "PMU",
    //          EV_NS(dlog.GetTestObject()),
    //          EV_NS(dlog.GetTestColTitle()));

    //     safecpy(MPR_record.test_txt, test_description);

	        // Non-site specific record data
	        MPR_record.res_scal = GetScale(dlog.GetValue(0));           // get res_scal from first returned value
	        MPR_record.start_in = 0;
	        MPR_record.incr_in  = 0;

	        strcpy(MPR_record.units, "AMPS");
	        strcpy(MPR_record.units_in, "");

	        strcpy(MPR_record.c_resfmt, "%7.3f");
	        strcpy(MPR_record.c_llmfmt, "%7.3f");
	        strcpy(MPR_record.c_hlmfmt, "%7.3f");

	        write_MPR_record();
	        NumTestsExecuted[MPR_record.site_num]++;
	        char  *TSR_kResults_ptr = &rtn_stat_array[0];
	        float *TSR_kValues_ptr  = &rtn_rslt_array[0];
	        update_TSR_record(MPR_record.site_num, 'M', MPR_record.test_num, MPR_record.test_txt, MPR_record.rslt_cnt, TSR_kResults_ptr, TSR_kValues_ptr);
	     }
    }
    else 
    {
        if (PTR_Enable)
        {
	        PTR_record.test_num = TestIDNumber(dlog.GetTestId(), dlog.GetTestObject());
	        // PTR_record.head_num = dlog.GetTestHead();                    // Set after MIR

           PTR_record.opt_flag = 0 | PTR_RESERVED_BIT_1 | NO_LO_SPEC_LIMIT | NO_HI_SPEC_LIMIT;   // no Low/High Specs set
           set_record_limits(FALSE, dlog.GetMin(), dlog.GetMax());


	        // Non-site specific record data
	        strcpy(PTR_record.units, "AMPS");
	        strcpy(PTR_record.c_resfmt, "%7.3f");
	        strcpy(PTR_record.c_llmfmt, "%7.3f");
	        strcpy(PTR_record.c_hlmfmt, "%7.3f");

	        int NumOfPins = dlog.GetResultSize();

	        ev_PackedSiteInfo &datalog_site = dlog.GetDLogSite();
	        ev_PackedSiteIterator nSites (datalog_site);
	        for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) { PTR_record.site_num = site; }
	        for (int PinIndex = 0; PinIndex < NumOfPins; PinIndex++)
           {

           //  TI special formatting for current

                sprintf(test_description, "%s:%s:%4.2f",
                        EV_NS(dlog.GetTestColTitle()),                  // testtype
                        GetExprStr("dcCategoryName", "NotFound"),       // levels
                        GetExprVal("Vddnom", site, BADNUM));            // voltage

                safecpy(FTR_record.test_txt, test_description);

           //  TI special formatting for current

          //   sprintf(test_description, DFLT_TEST_TXT_FORMAT_4,
          //           "PMU",
          //           EV_NS(dlog.GetTestObject()),
          //           EV_NS(dlog.GetTestColTitle()),
          //           EV_NS(evR_get_pin_name(dlog.GetPins(PinIndex))));

          //   safecpy(PTR_record.test_txt, test_description);

		         double TestResult = dlog.GetValue(PinIndex);  // per site, each pin??

		         int test_flag_field = 0;
		         test_flag_field = (test_flag_field | ((dlog.GetResult() ? 0:1) << 7));  // per site, each pin??
		         PTR_record.test_flg = test_flag_field;

		         int parm_flag_field = 0;
		         parm_flag_field += (MEAS_EQ_LO_LIMIT + MEAS_EQ_HI_LIMIT);      // 'Pass' if result == lo_limit or result == hi_limit
		         if (TestResult < PTR_record.lo_limit) parm_flag_field |= MEAS_LT_LO_LIMIT;
		         if (TestResult > PTR_record.hi_limit) parm_flag_field |= MEAS_GT_HI_LIMIT;
		         PTR_record.parm_flg = parm_flag_field;

		         PTR_record.result = TestResult;
		         PTR_record.res_scal = GetScale(TestResult);

		         write_PTR_record();
		         NumTestsExecuted[PTR_record.site_num]++;
		         update_TSR_record(PTR_record.site_num, 'P', PTR_record.test_num, PTR_record.test_txt, dlog.GetResult(), TestResult);
	        }   // for each pin

           // check mode of test
           //if (Method_of_test_arg[column] == PINS_GANGED
           //|| Method_of_test_arg[column] == IN_SERIAL
           //|| Method_of_test_arg[column] == GANGED_SERIAL_ON_FAIL)
           //PARALLEL_SERIAL_ON_FAIL
           //enum Itest_Method {
           //    PINS_GANGED = 0,
           //    IN_PARALLEL = 1,
           //    IN_SERIAL = 2,
           //    GANGED_SERIAL_ON_FAIL = 3,
           //    PARALLEL_SERIAL_ON_FAIL = 4
           //};
	    }
   }
}

void sred_STDFV4_BinaryDL::TestCurrentPS(EV_CurrentPSDlog&dlog, FILE* fout, boolean immediate, void* ptr)
{
    char test_description[256];

    if (TR_DEBUG(GHOST, BIT_15, 0)) { fprintf(stderr, "sred_STDFV4_BinaryDL::TestCurrentPS()\n"); }
    if (PTR_Enable) {
        PTR_record.test_num = TestIDNumber(dlog.GetTestId(), dlog.GetTestObject());
        // PTR_record.head_num = dlog.GetTestHead();                    // Set after MIR

        PTR_record.opt_flag = 0 | PTR_RESERVED_BIT_1 | NO_LO_SPEC_LIMIT | NO_HI_SPEC_LIMIT;   // no Low/High Specs set
        set_record_limits(FALSE, dlog.GetMin(), dlog.GetMax());

    //  sprintf(test_description, DFLT_TEST_TXT_FORMAT_4,
    //          "PS",
    //          EV_NS(dlog.GetTestObject()),
    //          EV_NS(dlog.GetTestColTitle()),
    //          EV_NS(evR_get_pin_name(dlog.GetPinDef())));

    //  safecpy(PTR_record.test_txt, test_description);


        // Non-site specific record data
        strcpy(PTR_record.units, "AMPS");
        strcpy(PTR_record.c_resfmt, "%7.3f");
        strcpy(PTR_record.c_llmfmt, "%7.3f");
        strcpy(PTR_record.c_hlmfmt, "%7.3f");

        int NumOfPins = dlog.GetResultSize();

	ev_PackedSiteInfo &datalog_site = dlog.GetDLogSite();
	ev_PackedSiteIterator nSites (datalog_site);
	for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
	    PTR_record.site_num = site;
	}

           //  TI special formatting for current

                sprintf(test_description, "%s:%s:%4.2f",
                        EV_NS(dlog.GetTestColTitle()),                  // testtype
                        GetExprStr("dcCategoryName", "NotFound"),       // levels
                        GetExprVal("Vddnom", site, BADNUM));            // voltage

                safecpy(FTR_record.test_txt, test_description);

           //  TI special formatting for current

	//for (int PinIndex = 0; PinIndex < NumOfPins; PinIndex++) {
	//safecpy(PTR_record.test_txt, test_description);
	//strcat(PTR_record.test_txt, "/");
	//strcat(PTR_record.test_txt, evR_get_pin_name(dlog.GetPins(PinIndex))); // concat PinName

	double TestResult = dlog.GetValue(0);  // per site, each pin??

	int test_flag_field = 0;
	test_flag_field = (test_flag_field | ((dlog.GetResult() ? 0:1) << 7));  // per site, each pin??
	PTR_record.test_flg = test_flag_field;

	int parm_flag_field = 0;
	parm_flag_field += (MEAS_EQ_LO_LIMIT + MEAS_EQ_HI_LIMIT);               // 'Pass' if result == lo_limit or result == hi_limit
	if (TestResult < PTR_record.lo_limit) parm_flag_field |= MEAS_LT_LO_LIMIT;
	if (TestResult > PTR_record.hi_limit) parm_flag_field |= MEAS_GT_HI_LIMIT;
	PTR_record.parm_flg = parm_flag_field;

	PTR_record.result = TestResult;
	PTR_record.res_scal = GetScale(TestResult);

	write_PTR_record();
	NumTestsExecuted[PTR_record.site_num]++;
	update_TSR_record(PTR_record.site_num, 'P', PTR_record.test_num, PTR_record.test_txt, dlog.GetResult(), TestResult);
	//}   // for each pin
    }
}

void sred_STDFV4_BinaryDL::TestCurrentPSPattern(EV_CurPSPatDlog&dlog, FILE* fout, boolean immediate, void* ptr)
{
    char test_description[256];

    if (TR_DEBUG(GHOST, BIT_15, 0)) { fprintf(stderr, "sred_STDFV4_BinaryDL::TestCurrentPSPattern()\n"); }
    if (PTR_Enable) {
        PTR_record.test_num = TestIDNumber(dlog.GetTestId(), dlog.GetTestObject());
        // PTR_record.head_num = dlog.GetTestHead();                    // Set after MIR

        PTR_record.opt_flag = 0 | PTR_RESERVED_BIT_1 | NO_LO_SPEC_LIMIT | NO_HI_SPEC_LIMIT;   // no Low/High Specs set
        set_record_limits(FALSE, dlog.GetMin(), dlog.GetMax());

    //  sprintf(test_description, DFLT_TEST_TXT_FORMAT_4,
    //          "PSPAT",
    //          EV_NS(dlog.GetTestObject()),
    //          EV_NS(dlog.GetTestColTitle()),
    //          EV_NS(evR_get_pin_name(dlog.GetPinDef())));

    //  safecpy(PTR_record.test_txt, test_description);


        // Non-site specific record data
        strcpy(PTR_record.units, "AMPS");
        strcpy(PTR_record.c_resfmt, "%7.3f");
        strcpy(PTR_record.c_llmfmt, "%7.3f");
        strcpy(PTR_record.c_hlmfmt, "%7.3f");

        int NumOfPins = dlog.GetResultSize();

	ev_PackedSiteInfo &datalog_site = dlog.GetDLogSite();
	ev_PackedSiteIterator nSites (datalog_site);
	for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
	    PTR_record.site_num = site;
	}

	//for (int PinIndex = 0; PinIndex < NumOfPins; PinIndex++) {
	//safecpy(PTR_record.test_txt, test_description);
	//strcat(PTR_record.test_txt, "/");
	//strcat(PTR_record.test_txt, evR_get_pin_name(dlog.GetPins(PinIndex))); // concat PinName

           //  TI special formatting for current

                sprintf(test_description, "%s:%s:%4.2f",
                        EV_NS(dlog.GetTestColTitle()),                  // testtype
                        GetExprStr("dcCategoryName", "NotFound"),       // levels
                        GetExprVal("Vddnom", site, BADNUM));            // voltage

                safecpy(FTR_record.test_txt, test_description);

           //  TI special formatting for current

	double TestResult = dlog.GetValue(0);  // per site, each pin??

	int test_flag_field = 0;
	test_flag_field = (test_flag_field | ((dlog.GetResult() ? 0:1) << 7));  // per site, each pin??
	PTR_record.test_flg = test_flag_field;

	int parm_flag_field = 0;
	parm_flag_field += (MEAS_EQ_LO_LIMIT + MEAS_EQ_HI_LIMIT);               // 'Pass' if result == lo_limit or result == hi_limit
	if (TestResult < PTR_record.lo_limit) parm_flag_field |= MEAS_LT_LO_LIMIT;
	if (TestResult > PTR_record.hi_limit) parm_flag_field |= MEAS_GT_HI_LIMIT;
	PTR_record.parm_flg = parm_flag_field;

	PTR_record.result = TestResult;
	PTR_record.res_scal = GetScale(TestResult);

	write_PTR_record();
	NumTestsExecuted[PTR_record.site_num]++;
	update_TSR_record(PTR_record.site_num, 'P', PTR_record.test_num, PTR_record.test_txt, dlog.GetResult(), TestResult);
	//}   // for each pin
    }
}

void sred_STDFV4_BinaryDL::TestPatterns(EV_PatsDlog&dlog, FILE* fout, boolean immediate, void* ptr)
{
    char test_description[256];

    if (TR_DEBUG(GHOST, BIT_15, 0)) { fprintf(stderr, "sred_STDFV4_BinaryDL::TestPatterns()\n"); }
    /*  Write FTR record  ------------------------------------------------------- */

    if (FTR_Enable) {
        FTR_record.test_num = TestIDNumber(dlog.GetTestId(), dlog.GetTestObject());

        // The following records are initialized in initialize_STDF_data() :
        // head_num, xfail_ad, yfail_ad, vect_off, time_set, op_code, alarm_id, rslt_txt, patg_num, spin_map

        // Non-site specific record data
 //     sprintf(test_description, DFLT_TEST_TXT_FORMAT_3,  \
 //             "PATTERNS",                                 \
 //             EV_NS(dlog.GetTestObject()),                  removed 29feb99 cjp
 //             EV_NS(dlog.GetTestColTitle()));             /  
 //                                                        /
 //     safecpy(FTR_record.test_txt, test_description);   /

	ev_PackedSiteInfo &datalog_site = dlog.GetDLogSite();
	ev_PackedSiteIterator nSites (datalog_site);
	for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) 
   {
	    FTR_record.site_num = site;
	}

	int test_flag_field = 0;
	test_flag_field = (test_flag_field | ((dlog.GetResult() ? 0:1) << 7));
	FTR_record.test_flg = test_flag_field;

    // For now, assume that rel_vadr and cycl_cnt will be valid...
    FTR_record.opt_flag = (FTR_RESERVED_BIT_7 | FTR_RESERVED_BIT_6
                           | VECT_OFF_INVALID | XYFAIL_AD_INVALID
                           | NUM_FAIL_INVALID | REPT_CNT_INVALID);

	FTR_record.cycl_cnt = dlog.GetCount();
    if (FTR_record.cycl_cnt < 0)
        FTR_record.opt_flag |= CYCL_CNT_INVALID;
    
    FTR_record.rel_vadr = 0;
	FTR_record.rept_cnt = 0;
	FTR_record.num_fail = 0;

	FTR_record.rtn_icnt = 0;
	FTR_record.pgm_icnt = 0;

	strcpy(FTR_record.fail_pin, "");
	strcpy(FTR_record.vect_nam, "");



	//fprintf(stderr, "GetFileName     : %s\n", dlog.GetFileName());
	//fprintf(stderr, "GetFailType     : %i\n", dlog.GetFailType());
	//fprintf(stderr, "GetPinDef       : %i\n", dlog.GetPinDef());
	//fprintf(stderr, "GetCpmAddr      : %s\n", dlog.GetCpmAddr());
	//fprintf(stderr, "GetDpmAddr      : %s\n", dlog.GetDpmAddr());
	//fprintf(stderr, "GetDataA        : %s\n", dlog.GetDataA());

    char pattern_name[100];
    char *offset_ptr;
    safecpy(pattern_name, dlog.GetDpmAddr());
    if (pattern_name[0] != '\0' && strcmp(pattern_name, "Not used") != 0)
    {
        // fprintf(stderr, "This is a DPM pattern only\n");
    }
    else
    {
        safecpy(pattern_name, dlog.GetCpmAddr());
        if (pattern_name[0] != '\0' && strcmp(pattern_name, "Not used") != 0)
        {
            // fprintf(stderr, "This is a CPM pattern only\n");
        }
        else
        {
            pattern_name[0] = '\0';
            FTR_record.opt_flag |= REL_VADR_INVALID;
            FTR_record.rel_vadr = 0;
        }
    }
    
    if ((offset_ptr = strstr(pattern_name, " + ")) != NULL)
    {
        *offset_ptr = '\0';  // terminate pattern name
        offset_ptr += 3;     // skip over the " + " to get offset
        FTR_record.rel_vadr = atol(offset_ptr);
    }
    
    safecpy(FTR_record.vect_nam, pattern_name);
    
	const char *fail_log;
	fail_log = dlog.GetDataA();
	if (fail_log != NULL) {
	    // fprintf(stderr, "DataA Log = '%s'\n", fail_log);
	    for(int Indx = 0; Indx < strlen(fail_log); Indx++) {

	        if (fail_log[Indx] == '*' || fail_log[Indx] == '-' || fail_log[Indx] == 'F' || fail_log[Indx] == 'V' ||
		    fail_log[Indx] == '/' || fail_log[Indx] == '\\' || fail_log[Indx] == ',' || fail_log[Indx] == '?') {

		     FTR_record.num_fail++;
		}

	    }
	}


   //  TI special formatting for functional

        sprintf(test_description, "%s:%s:%5.2f:%s:%4.2f",
                EV_NS(dlog.GetTestColTitle()),                  // funcgroup
                evc_RunTime::GetPatternSequenceName(),          // waveform
                (GetExprVal("period", site, BADNUM)*(1e9/2)),   // period
                GetExprStr("dcCategoryName", "NotFound"),       // category
                GetExprVal("Vddnom", site, BADNUM));            // voltage

        safecpy(FTR_record.test_txt, test_description);

   //  TI special formatting for functional

	FTR_record.rec_len  = 39
	                      +(FTR_record.rtn_icnt*2)                  // rtn_icnt(j) * U*2
	                      +(FTR_record.rtn_icnt*1)                  // rtn_icnt(j) * N*1
                              +(FTR_record.pgm_icnt*2)                  // pgm_icnt(k) * U*2
                              +(FTR_record.pgm_icnt*1)                  // pgm_icnt(k) * N*1
	                      +strlen(FTR_record.fail_pin)+2            // D*n
	                      +strlen(FTR_record.vect_nam)+1
	                      +strlen(FTR_record.time_set)+1
	                      +strlen(FTR_record.op_code)+1
	                      +strlen(FTR_record.test_txt)+1
	                      +strlen(FTR_record.alarm_id)+1
	                      +strlen(FTR_record.prog_txt)+1
	                      +strlen(FTR_record.rslt_txt)+1
	                      +strlen(FTR_record.spin_map)+2;           // D*n
	writeSTDF_datafield ((char *) &(FTR_record), 4);
	writeSTDF_datafield ((char *) &FTR_record.test_num, 4);
	writeSTDF_datafield ((char *) &FTR_record.head_num, 1);
	writeSTDF_datafield ((char *) &FTR_record.site_num, 1);
	writeSTDF_datafield ((char *) &FTR_record.test_flg, 1);
	writeSTDF_datafield ((char *) &FTR_record.opt_flag, 1);
	writeSTDF_datafield ((char *) &FTR_record.cycl_cnt, 4);
	writeSTDF_datafield ((char *) &FTR_record.rel_vadr, 4);
	writeSTDF_datafield ((char *) &FTR_record.rept_cnt, 4);
	writeSTDF_datafield ((char *) &FTR_record.num_fail, 4);
	writeSTDF_datafield ((char *) &FTR_record.xfail_ad, 4);
	writeSTDF_datafield ((char *) &FTR_record.yfail_ad, 4);
	writeSTDF_datafield ((char *) &FTR_record.vect_off, 2);
	writeSTDF_datafield ((char *) &FTR_record.rtn_icnt, 2);
	writeSTDF_datafield ((char *) &FTR_record.pgm_icnt, 2);
        writeSTDF_bit_encoded_datafield ((char *) &FTR_record.fail_pin, strlen(FTR_record.fail_pin));
	writeSTDF_var_datafield ((char *) &FTR_record.vect_nam, strlen(FTR_record.vect_nam));
	writeSTDF_var_datafield ((char *) &FTR_record.time_set, strlen(FTR_record.time_set));
	writeSTDF_var_datafield ((char *) &FTR_record.op_code, strlen(FTR_record.op_code));
	writeSTDF_var_datafield ((char *) &FTR_record.test_txt, strlen(FTR_record.test_txt));
	writeSTDF_var_datafield ((char *) &FTR_record.alarm_id, strlen(FTR_record.alarm_id));
	writeSTDF_var_datafield ((char *) &FTR_record.prog_txt, strlen(FTR_record.prog_txt));
	writeSTDF_var_datafield ((char *) &FTR_record.rslt_txt, strlen(FTR_record.rslt_txt));
	writeSTDF_datafield ((char *) &FTR_record.patg_num, 1);
	writeSTDF_bit_encoded_datafield ((char *) &FTR_record.spin_map, strlen(FTR_record.spin_map));

        if (TR_DEBUG(GHOST, BIT_15, 0)) {
	    fprintf(stderr, "------ FTR Record ------\n");
	    fprintf(stderr, "Test Num     : %i\n", FTR_record.test_num);  //<--  y
	    fprintf(stderr, "Head Num     : %i\n", FTR_record.head_num);  //<--  y
	    fprintf(stderr, "Site Num     : %i\n", FTR_record.site_num);  //<--  y
	    fprintf(stderr, "Test Flags   : 0x%02x\n", FTR_record.test_flg);
	    fprintf(stderr, "Opt Data Flag: 0x%02x\n", FTR_record.opt_flag);
	    fprintf(stderr, "CycCount     : %i\n", FTR_record.cycl_cnt);
	    fprintf(stderr, "RelVectorAddr: %i\n", FTR_record.rel_vadr);  //<--  n
	    fprintf(stderr, "RptCount     : %i\n", FTR_record.rept_cnt);
	    fprintf(stderr, "Num of Fail  : %i\n", FTR_record.num_fail);
	    fprintf(stderr, "X-LogFailAddr: %i\n", FTR_record.xfail_ad);
	    fprintf(stderr, "Y-LogFailAddr: %i\n", FTR_record.yfail_ad);
	    fprintf(stderr, "Vector Offset: %i\n", FTR_record.vect_off);
	    fprintf(stderr, "Count,PMR Ind: %i\n", FTR_record.rtn_icnt);
	    fprintf(stderr, "Count,ProgInd: %i\n", FTR_record.pgm_icnt);
	    fprintf(stderr, "Fail Pin     : %s\n", FTR_record.fail_pin);
	    fprintf(stderr, "Pattern Name : %s\n", FTR_record.vect_nam);
	    fprintf(stderr, "TimeSet Name : %s\n", FTR_record.time_set);
	    fprintf(stderr, "Vector OpCode: %s\n", FTR_record.op_code);
	    fprintf(stderr, "Test Descrpt : %s\n", FTR_record.test_txt);  //<--  y
	    fprintf(stderr, "Alarm Name   : %s\n", FTR_record.alarm_id);
	    fprintf(stderr, "Program Info : %s\n", FTR_record.prog_txt);
	    fprintf(stderr, "Result Info  : %s\n", FTR_record.rslt_txt);
	    fprintf(stderr, "PatGen Number: %i\n", FTR_record.patg_num);
	    fprintf(stderr, "SPin Map     : %s\n", FTR_record.spin_map);
	}

	if (ATDF_format) {
	    int  PassFailFlag    = ' ';       // FTR_record.test_flg (bits 6-' ', 7-P|F)
	    char AlarmFlags[6]   = "";        // FTR_record.test_flg (bits 0-A, 2-U, 3-T, 4-N, 5-X)

	    PassFailFlag = (FTR_record.test_flg & 0x80) ? 'F' : 'P';                // bit7 of FTR_record.test_flg is the only bit set

	    fprintf(ATDF_FILE, "FTR:%i|%i|%i|%c|%s|%s|%s|%i|%08x|%i|%i|%i|%i|%i|||||||||||\n",
		    FTR_record.test_num, FTR_record.head_num, FTR_record.site_num, PassFailFlag, AlarmFlags,
		    FTR_record.vect_nam, FTR_record.time_set, FTR_record.cycl_cnt, FTR_record.rel_vadr,
		    FTR_record.rept_cnt, FTR_record.num_fail, FTR_record.xfail_ad, FTR_record.yfail_ad,
		    FTR_record.vect_off);
	}

	NumTestsExecuted[FTR_record.site_num]++;
	update_TSR_record(FTR_record.site_num, 'F', FTR_record.test_num, FTR_record.test_txt, dlog.GetResult());
    }
}

void sred_STDFV4_BinaryDL::TestPins(EV_PinsDlog&dlog, FILE* fout, boolean immediate, void* ptr)
{
    char test_description[256];

    if (TR_DEBUG(GHOST, BIT_15, 0)) { fprintf(stderr, "sred_STDFV4_BinaryDL::TestPins()\n"); }

    if (FTR_Enable) {
        FTR_record.test_num = TestIDNumber(dlog.GetTestId(), dlog.GetTestObject());

        // Non-site specific record data
        sprintf(test_description, DFLT_TEST_TXT_FORMAT_3,
                "PINS",
                EV_NS(dlog.GetTestObject()),
                EV_NS(dlog.GetTestColTitle()));

        safecpy(FTR_record.test_txt, test_description);

	ev_PackedSiteInfo &datalog_site = dlog.GetDLogSite();
	ev_PackedSiteIterator nSites (datalog_site);
	for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
	    FTR_record.site_num = site;
	}

	int test_flag_field = 0;
	test_flag_field = (test_flag_field | ((dlog.GetResult() ? 0:1) << 7));
	FTR_record.test_flg = test_flag_field;

    FTR_record.opt_flag = (FTR_RESERVED_BIT_7 | FTR_RESERVED_BIT_6
                           | VECT_OFF_INVALID | XYFAIL_AD_INVALID
                           | NUM_FAIL_INVALID | REPT_CNT_INVALID
                           | REL_VADR_INVALID | CYCL_CNT_INVALID);
    
	FTR_record.cycl_cnt = 0;    // No valid cycle counts for TestPins, marked Invalid for opt_flag
	FTR_record.rel_vadr = 0;    // No valid relative vector address for TestPins, marked Invalid for opt_flag
	FTR_record.rept_cnt = 0;
	FTR_record.num_fail = 0;

	FTR_record.rtn_icnt = 0;
	FTR_record.pgm_icnt = 0;


	FTR_record.rec_len  = 39
	                      +(FTR_record.rtn_icnt*2)                  // rtn_icnt(j) * U*2
	                      +(FTR_record.rtn_icnt*1)                  // rtn_icnt(j) * N*1
                              +(FTR_record.pgm_icnt*2)                  // pgm_icnt(k) * U*2
                              +(FTR_record.pgm_icnt*1)                  // pgm_icnt(k) * N*1
	                      +strlen(FTR_record.fail_pin)+2            // D*n
	                      +strlen(FTR_record.vect_nam)+1
	                      +strlen(FTR_record.time_set)+1
	                      +strlen(FTR_record.op_code)+1
	                      +strlen(FTR_record.test_txt)+1
	                      +strlen(FTR_record.alarm_id)+1
	                      +strlen(FTR_record.prog_txt)+1
	                      +strlen(FTR_record.rslt_txt)+1
	                      +strlen(FTR_record.spin_map)+2;           // D*n
	writeSTDF_datafield ((char *) &(FTR_record), 4);
	writeSTDF_datafield ((char *) &FTR_record.test_num, 4);
	writeSTDF_datafield ((char *) &FTR_record.head_num, 1);
	writeSTDF_datafield ((char *) &FTR_record.site_num, 1);
	writeSTDF_datafield ((char *) &FTR_record.test_flg, 1);
	writeSTDF_datafield ((char *) &FTR_record.opt_flag, 1);
	writeSTDF_datafield ((char *) &FTR_record.cycl_cnt, 4);
	writeSTDF_datafield ((char *) &FTR_record.rel_vadr, 4);
	writeSTDF_datafield ((char *) &FTR_record.rept_cnt, 4);
	writeSTDF_datafield ((char *) &FTR_record.num_fail, 4);
	writeSTDF_datafield ((char *) &FTR_record.xfail_ad, 4);
	writeSTDF_datafield ((char *) &FTR_record.yfail_ad, 4);
	writeSTDF_datafield ((char *) &FTR_record.vect_off, 2);
	writeSTDF_datafield ((char *) &FTR_record.rtn_icnt, 2);
	writeSTDF_datafield ((char *) &FTR_record.pgm_icnt, 2);
        writeSTDF_bit_encoded_datafield ((char *) &FTR_record.fail_pin, strlen(FTR_record.fail_pin));
	writeSTDF_var_datafield ((char *) &FTR_record.vect_nam, strlen(FTR_record.vect_nam));
	writeSTDF_var_datafield ((char *) &FTR_record.time_set, strlen(FTR_record.time_set));
	writeSTDF_var_datafield ((char *) &FTR_record.op_code, strlen(FTR_record.op_code));
	writeSTDF_var_datafield ((char *) &FTR_record.test_txt, strlen(FTR_record.test_txt));
	writeSTDF_var_datafield ((char *) &FTR_record.alarm_id, strlen(FTR_record.alarm_id));
	writeSTDF_var_datafield ((char *) &FTR_record.prog_txt, strlen(FTR_record.prog_txt));
	writeSTDF_var_datafield ((char *) &FTR_record.rslt_txt, strlen(FTR_record.rslt_txt));
	writeSTDF_datafield ((char *) &FTR_record.patg_num, 1);
	writeSTDF_bit_encoded_datafield ((char *) &FTR_record.spin_map, strlen(FTR_record.spin_map));

        if (TR_DEBUG(GHOST, BIT_15, 0)) {
	    fprintf(stderr, "------ FTR Record ------\n");
	    fprintf(stderr, "Test Num     : %i\n", FTR_record.test_num);  //<--  y
	    fprintf(stderr, "Head Num     : %i\n", FTR_record.head_num);  //<--  y
	    fprintf(stderr, "Site Num     : %i\n", FTR_record.site_num);  //<--  y
	    fprintf(stderr, "Test Flags   : 0x%02x\n", FTR_record.test_flg);
	    fprintf(stderr, "Opt Data Flag: 0x%02x\n", FTR_record.opt_flag);
	    fprintf(stderr, "CycCount     : %i\n", FTR_record.cycl_cnt);
	    fprintf(stderr, "RelVectorAddr: %i\n", FTR_record.rel_vadr);  //<--  n
	    fprintf(stderr, "RptCount     : %i\n", FTR_record.rept_cnt);
	    fprintf(stderr, "Num of Fail  : %i\n", FTR_record.num_fail);
	    fprintf(stderr, "X-LogFailAddr: %i\n", FTR_record.xfail_ad);
	    fprintf(stderr, "Y-LogFailAddr: %i\n", FTR_record.yfail_ad);
	    fprintf(stderr, "Vector Offset: %i\n", FTR_record.vect_off);
	    fprintf(stderr, "Count,PMR Ind: %i\n", FTR_record.rtn_icnt);
	    fprintf(stderr, "Count,ProgInd: %i\n", FTR_record.pgm_icnt);
	    fprintf(stderr, "Fail Pin     : %s\n", FTR_record.fail_pin);
	    fprintf(stderr, "Pattern Name : %s\n", FTR_record.vect_nam);
	    fprintf(stderr, "TimeSet Name : %s\n", FTR_record.time_set);
	    fprintf(stderr, "Vector OpCode: %s\n", FTR_record.op_code);
	    fprintf(stderr, "Test Descrpt : %s\n", FTR_record.test_txt);  //<--  y
	    fprintf(stderr, "Alarm Name   : %s\n", FTR_record.alarm_id);
	    fprintf(stderr, "Program Info : %s\n", FTR_record.prog_txt);
	    fprintf(stderr, "Result Info  : %s\n", FTR_record.rslt_txt);
	    fprintf(stderr, "PatGen Number: %i\n", FTR_record.patg_num);
	    fprintf(stderr, "SPin Map     : %s\n", FTR_record.spin_map);
	}

	if (ATDF_format) {
	    int  PassFailFlag    = ' ';       // FTR_record.test_flg (bits 6-' ', 7-P|F)
	    char AlarmFlags[6]   = "";        // FTR_record.test_flg (bits 0-A, 2-U, 3-T, 4-N, 5-X)

	    PassFailFlag = (FTR_record.test_flg & 0x80) ? 'F' : 'P';                // bit7 of FTR_record.test_flg is the only bit set

	    fprintf(ATDF_FILE, "FTR:%i|%i|%i|%c|%s|%s|%s|%i|%08x|%i|%i|%i|%i|%i|||||||||||\n",
		    FTR_record.test_num, FTR_record.head_num, FTR_record.site_num, PassFailFlag, AlarmFlags,
		    FTR_record.vect_nam, FTR_record.time_set, FTR_record.cycl_cnt, FTR_record.rel_vadr,
		    FTR_record.rept_cnt, FTR_record.num_fail, FTR_record.xfail_ad, FTR_record.yfail_ad,
		    FTR_record.vect_off);
	}

	NumTestsExecuted[FTR_record.site_num]++;
	update_TSR_record(FTR_record.site_num, 'F', FTR_record.test_num, FTR_record.test_txt, dlog.GetResult());
    }
}

void sred_STDFV4_BinaryDL::TestPinsSeq (EV_PSeqDlog&dlog, FILE* fout, boolean immediate, void* ptr)
{
    if (TR_DEBUG(GHOST, BIT_15, 0)) { fprintf(stderr, "sred_STDFV4_BinaryDL::TestPinsSeq()\n"); }
}

void sred_STDFV4_BinaryDL::TestPinsType(EV_PinsTypeDlog&dlog, FILE* fout, boolean immediate, void* ptr)
{
    if (TR_DEBUG(GHOST, BIT_15, 0)) { fprintf(stderr, "sred_STDFV4_BinaryDL::TestPinsType()\n"); }
}

void sred_STDFV4_BinaryDL::TestFloat(EV_FloatDlog&dlog, FILE* fout, boolean immediate, void* ptr)
{
    char test_description[256];
    int autoscale;
    
    if (TR_DEBUG(GHOST, BIT_15, 0)) { fprintf(stderr, "sred_STDFV4_BinaryDL::TestFloat()\n"); }

    if (dlog.GetMode() == EV_FloatDlog::MULTI) {
        //d fprintf(stderr, "TestFloat in MULTI mode\n");
	if (MPR_Enable) {
	    MPR_record.test_num = TestIDNumber(dlog.GetTestId(), dlog.GetTestObject());
	    // MPR_record.head_num = dlog.GetTestHead();                // Set after MIR

        MPR_record.opt_flag = 0 | PTR_RESERVED_BIT_1 | NO_LO_SPEC_LIMIT | NO_HI_SPEC_LIMIT;   // no Low/High Specs set

        // get res_scal from first returned value
        MPR_record.res_scal = GetScaleFromUnits(dlog.GetValue(0),
                                                dlog.GetUnit(),
                                                MPR_record.units,
                                                autoscale);

        set_record_limits(TRUE, dlog.GetMin(), dlog.GetMax(), autoscale);

	    ev_PackedSiteInfo &datalog_site = dlog.GetDLogSite();
	    ev_PackedSiteIterator nSites (datalog_site);
	    for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
	        MPR_record.site_num = site;
	    }

	    int test_flag_field = 0;
	    test_flag_field = (test_flag_field | ((dlog.GetResult() ? 0:1) << 7));
	    MPR_record.test_flg = test_flag_field;

	    int parm_flag_field = 0;
	    parm_flag_field += (MEAS_EQ_LO_LIMIT + MEAS_EQ_HI_LIMIT);               // 'Pass' if result == lo_limit or result == hi_limit
	    MPR_record.parm_flg = parm_flag_field;

	    MPR_record.rtn_icnt = dlog.GetNumValues();
	    MPR_record.rslt_cnt = dlog.GetNumValues();

	    int  PinIndex, ArrayIndex;
	    int  FailStat;
	    int  PassStat = 0x2;
	    for (PinIndex = 0; PinIndex < MPR_record.rtn_icnt; PinIndex++) {
	        ArrayIndex = PinIndex / 2;
		if (dlog.GetValue(PinIndex) < MPR_record.lo_limit) { FailStat = 0x5; }
		if (dlog.GetValue(PinIndex) > MPR_record.hi_limit) { FailStat = 0x6; }
		if (PinIndex % 2 == 0) {
		    rtn_stat_array[ArrayIndex] = (dlog.GetResult(PinIndex)) ? PassStat : FailStat;
		} else {
		    rtn_stat_array[ArrayIndex] = rtn_stat_array[ArrayIndex] | (((dlog.GetResult(PinIndex)) ? PassStat : FailStat) << 4);
		}

		rtn_indx_array[PinIndex] = PMRIndexLUT[dlog.GetPinDef(PinIndex)][MPR_record.site_num];
	    }

	    for (PinIndex = 0; PinIndex < MPR_record.rslt_cnt; PinIndex++) {
	        rtn_rslt_array[PinIndex] = dlog.GetValue(PinIndex);
	    }

        sprintf(test_description, DFLT_TEST_TXT_FORMAT_3,
                EV_NS(dlog.GetInstrument()),
                EV_NS(dlog.GetTestObject()),
                EV_NS(dlog.GetTestColTitle()));

        safecpy(MPR_record.test_txt, test_description);

        // Non-site specific record data
        MPR_record.start_in = 0;
        MPR_record.incr_in  = 0;

	    strcpy(MPR_record.units_in, "");

	    strcpy(MPR_record.c_resfmt, "%7.3f");
	    strcpy(MPR_record.c_llmfmt, "%7.3f");
	    strcpy(MPR_record.c_hlmfmt, "%7.3f");

	    /*
	for (int PinIndex = 0; PinIndex < MPR_record.rtn_icnt; PinIndex++) {
	    fprintf(stderr, "MPR_record.rtn_stat[%d] = %i, MPR_record.rtn_rslt[%d] = %10.3f, MPR_record.rtn_indx[%d] = %s\n",
		    PinIndex, dlog.GetResult(PinIndex),
		    PinIndex, dlog.GetValue(PinIndex),
		    PinIndex, evR_get_pin_name(dlog.GetPinDef(PinIndex))
		    );
	}

	//MPR_record.rtn_stat
	int rtn_stat;
	rtn_stat = 0x5;   //
	rtn_stat = rtn_stat | (0x6 << 4);   //
	fprintf(stderr, "6 5 rtn_stat : 0x%02x\n", rtn_stat);
	rtn_stat = 0x1;   //
	rtn_stat = rtn_stat | (0xa << 4);   //
	fprintf(stderr, "a 1 rtn_stat : 0x%02x\n", rtn_stat);
	rtn_stat = 0xa;   //
	rtn_stat = rtn_stat | (0x5 << 4);   //
	fprintf(stderr, "5 a rtn_stat : 0x%02x\n", rtn_stat);

	int  rtn_stat_array[200];
	int  rtn_icnt = dlog.GetNumValues();
	fprintf(stderr, "rtn_icnt       : %d\n", rtn_icnt);
	int  nibbles = rtn_icnt;
	fprintf(stderr, "nibbles needed : %d\n", nibbles);
	int  bytes_allocated = (nibbles % 2 == 0) ? (nibbles/2) : (nibbles/2 + 1);
	fprintf(stderr, "bytes_allocated: %d\n", bytes_allocated);
	int  ArrayIndex;
	for (PinIndex = 0; PinIndex < rtn_icnt; PinIndex++) {
	    ArrayIndex = PinIndex / 2;
	    if (PinIndex % 2 == 0) {
	        rtn_stat_array[ArrayIndex] = (dlog.GetResult(PinIndex)) ? 0x2 : 0x5;
	    } else {
	        rtn_stat_array[ArrayIndex] = rtn_stat_array[ArrayIndex] | (((dlog.GetResult(PinIndex)) ? 0x2 : 0x5) << 4);
	    }
	}

	for (PinIndex = 0; PinIndex < bytes_allocated; PinIndex++) {
	    fprintf(stderr, "rtn_stat_array[%d] : 0x%02x\n", PinIndex, rtn_stat_array[PinIndex]);
	}
	*/
	    write_MPR_record();
	    NumTestsExecuted[MPR_record.site_num]++;
	    char  *TSR_kResults_ptr = &rtn_stat_array[0];
	    float *TSR_kValues_ptr  = &rtn_rslt_array[0];
	    update_TSR_record(MPR_record.site_num, 'M', MPR_record.test_num, MPR_record.test_txt, MPR_record.rslt_cnt, TSR_kResults_ptr, TSR_kValues_ptr);
	}  // if MPR_Enable

    } else if (dlog.GetMode() == EV_FloatDlog::SINGLE) {
        //d fprintf(stderr, "TestFloat in SINGLE mode\n");


    if (PTR_Enable) {
        PTR_record.test_num = TestIDNumber(dlog.GetTestId(), dlog.GetTestObject());
        // PTR_record.head_num = dlog.GetTestHead();                    // Set after MIR

        PTR_record.opt_flag = 0 | PTR_RESERVED_BIT_1 | NO_LO_SPEC_LIMIT | NO_HI_SPEC_LIMIT;   // no Low/High Specs set

        sprintf(test_description, DFLT_TEST_TXT_FORMAT_4,
                EV_NS(dlog.GetInstrument()),
                EV_NS(dlog.GetTestObject()),
                EV_NS(dlog.GetTestColTitle()),
                EV_NS(evR_get_pin_name(dlog.GetPinDef())));

        safecpy(PTR_record.test_txt, test_description);

        // Non-site specific record data
        strcpy(PTR_record.c_resfmt, "%7.3f");
        strcpy(PTR_record.c_llmfmt, "%7.3f");
        strcpy(PTR_record.c_hlmfmt, "%7.3f");

	ev_PackedSiteInfo &datalog_site = dlog.GetDLogSite();
	ev_PackedSiteIterator nSites (datalog_site);
	for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
	    PTR_record.site_num = site;
	}
	double TestResult = dlog.GetValue();  // per site, each pin??

    PTR_record.res_scal = GetScaleFromUnits(TestResult,
                                            dlog.GetUnit(),
                                            PTR_record.units,
                                            autoscale);
    set_record_limits(FALSE, dlog.GetMin(), dlog.GetMax(), autoscale);

	int test_flag_field = 0;
	test_flag_field = (test_flag_field | ((dlog.GetResult() ? 0:1) << 7));  // per site, each pin??
	PTR_record.test_flg = test_flag_field;

	int parm_flag_field = 0;
	parm_flag_field += (MEAS_EQ_LO_LIMIT + MEAS_EQ_HI_LIMIT);               // 'Pass' if result == lo_limit or result == hi_limit
	if (TestResult < PTR_record.lo_limit) parm_flag_field |= MEAS_LT_LO_LIMIT;
	if (TestResult > PTR_record.hi_limit) parm_flag_field |= MEAS_GT_HI_LIMIT;
	PTR_record.parm_flg = parm_flag_field;

	PTR_record.result = TestResult;

	write_PTR_record();
	NumTestsExecuted[PTR_record.site_num]++;
	update_TSR_record(PTR_record.site_num, 'P', PTR_record.test_num, PTR_record.test_txt, dlog.GetResult(), TestResult);
    }

    } else {
        //d fprintf(stderr, "TestFloat in SINGLE (default) mode\n");
    }
}

void sred_STDFV4_BinaryDL::TestInt(EV_IntDlog&dlog, FILE* fout, boolean immediate, void* ptr)
{
    char test_description[256];
    int autoscale;
    
    if (TR_DEBUG(GHOST, BIT_15, 0)) { fprintf(stderr, "sred_STDFV4_BinaryDL::TestInt()\n"); }

    if (dlog.GetMode() == EV_IntDlog::MULTI) {
        //d fprintf(stderr, "TestInt in MULTI mode\n");
        if (MPR_Enable) {
	    MPR_record.test_num = TestIDNumber(dlog.GetTestId(), dlog.GetTestObject());
	    // MPR_record.head_num = dlog.GetTestHead();                // Set after MIR

        MPR_record.opt_flag = 0 | PTR_RESERVED_BIT_1 | NO_LO_SPEC_LIMIT | NO_HI_SPEC_LIMIT;   // no Low/High Specs set

        // get res_scal from first returned value
        MPR_record.res_scal = GetScaleFromUnits(dlog.GetValue(0),
                                                dlog.GetUnit(),
                                                MPR_record.units,
                                                autoscale,
                                                TRUE);
        set_record_limits(TRUE, dlog.GetMin(), dlog.GetMax(), autoscale, TRUE);

	    ev_PackedSiteInfo &datalog_site = dlog.GetDLogSite();
	    ev_PackedSiteIterator nSites (datalog_site);
	    for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
	        MPR_record.site_num = site;
	    }

	    int test_flag_field = 0;
	    test_flag_field = (test_flag_field | ((dlog.GetResult() ? 0:1) << 7));
	    MPR_record.test_flg = test_flag_field;

	    int parm_flag_field = 0;
	    parm_flag_field += (MEAS_EQ_LO_LIMIT + MEAS_EQ_HI_LIMIT);               // 'Pass' if result == lo_limit or result == hi_limit
	    MPR_record.parm_flg = parm_flag_field;

	    MPR_record.rtn_icnt = dlog.GetNumValues();
	    MPR_record.rslt_cnt = dlog.GetNumValues();

	    int  PinIndex, ArrayIndex;
	    int  FailStat;
	    int  PassStat = 0x2;
	    for (PinIndex = 0; PinIndex < MPR_record.rtn_icnt; PinIndex++) {
	        ArrayIndex = PinIndex / 2;
		if (dlog.GetValue(PinIndex) < MPR_record.lo_limit) { FailStat = 0x5; }
		if (dlog.GetValue(PinIndex) > MPR_record.hi_limit) { FailStat = 0x6; }
		if (PinIndex % 2 == 0) {
		    rtn_stat_array[ArrayIndex] = (dlog.GetResult(PinIndex)) ? PassStat : FailStat;
		} else {
		    rtn_stat_array[ArrayIndex] = rtn_stat_array[ArrayIndex] | (((dlog.GetResult(PinIndex)) ? PassStat : FailStat) << 4);
		}

		rtn_indx_array[PinIndex] = PMRIndexLUT[dlog.GetPinDef(PinIndex)][MPR_record.site_num];
	    }
	    for (PinIndex = 0; PinIndex < MPR_record.rslt_cnt; PinIndex++) {
	        rtn_rslt_array[PinIndex] = dlog.GetValue(PinIndex);
	    }

        sprintf(test_description, DFLT_TEST_TXT_FORMAT_3,
                EV_NS(dlog.GetInstrument()),
                EV_NS(dlog.GetTestObject()),
                EV_NS(dlog.GetTestColTitle()));

        safecpy(MPR_record.test_txt, test_description);

        // Non-site specific record data
        MPR_record.start_in = 0;
        MPR_record.incr_in  = 0;

	    strcpy(MPR_record.units_in, "");

	    strcpy(MPR_record.c_resfmt, "%7.3f");
	    strcpy(MPR_record.c_llmfmt, "%7.3f");
	    strcpy(MPR_record.c_hlmfmt, "%7.3f");

	    write_MPR_record();
	    NumTestsExecuted[MPR_record.site_num]++;
	    char  *TSR_kResults_ptr = &rtn_stat_array[0];
	    float *TSR_kValues_ptr  = &rtn_rslt_array[0];
	    update_TSR_record(MPR_record.site_num, 'M', MPR_record.test_num, MPR_record.test_txt, MPR_record.rslt_cnt, TSR_kResults_ptr, TSR_kValues_ptr);
	}  // if MPR_Enable

    } else if (dlog.GetMode() == EV_IntDlog::SINGLE) {
        //d fprintf(stderr, "TestInt in SINGLE mode\n");

    if (PTR_Enable) {
        PTR_record.test_num = TestIDNumber(dlog.GetTestId(), dlog.GetTestObject());
        // PTR_record.head_num = dlog.GetTestHead();                    // Set after MIR

        PTR_record.opt_flag = 0 | PTR_RESERVED_BIT_1 | NO_LO_SPEC_LIMIT | NO_HI_SPEC_LIMIT;   // no Low/High Specs set

        sprintf(test_description, DFLT_TEST_TXT_FORMAT_4,
                EV_NS(dlog.GetInstrument()),
                EV_NS(dlog.GetTestObject()),
                EV_NS(dlog.GetTestColTitle()),
                EV_NS(evR_get_pin_name(dlog.GetPinDef())));

        safecpy(PTR_record.test_txt, test_description);

        // Non-site specific record data
        strcpy(PTR_record.c_resfmt, "%7.3f");
        strcpy(PTR_record.c_llmfmt, "%7.3f");
        strcpy(PTR_record.c_hlmfmt, "%7.3f");

	ev_PackedSiteInfo &datalog_site = dlog.GetDLogSite();
	ev_PackedSiteIterator nSites (datalog_site);
	for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
	    PTR_record.site_num = site;
	}
	double TestResult = dlog.GetValue();  // per site, each pin??

	PTR_record.res_scal = GetScaleFromUnits(TestResult,
                                            dlog.GetUnit(),
                                            PTR_record.units,
                                            autoscale,
                                            TRUE);
    
    set_record_limits(FALSE, dlog.GetMin(), dlog.GetMax(), autoscale, TRUE);

    int test_flag_field = 0;
	test_flag_field = (test_flag_field | ((dlog.GetResult() ? 0:1) << 7));  // per site, each pin??
	PTR_record.test_flg = test_flag_field;

	int parm_flag_field = 0;
	parm_flag_field += (MEAS_EQ_LO_LIMIT + MEAS_EQ_HI_LIMIT);               // 'Pass' if result == lo_limit or result == hi_limit
	if (TestResult < PTR_record.lo_limit) parm_flag_field |= MEAS_LT_LO_LIMIT;
	if (TestResult > PTR_record.hi_limit) parm_flag_field |= MEAS_GT_HI_LIMIT;
	PTR_record.parm_flg = parm_flag_field;

	PTR_record.result = TestResult;

	write_PTR_record();
	NumTestsExecuted[PTR_record.site_num]++;
	update_TSR_record(PTR_record.site_num, 'P', PTR_record.test_num, PTR_record.test_txt, dlog.GetResult(), TestResult);
    }
    
    }
    else {
        //d fprintf(stderr, "TestInt in SINGLE (default) mode\n");
    }
}

/*   Removed in ~R10.3.0.SJ0917, SPR LTXun06618 to re-install?
void sred_STDFV4_BinaryDL::TestCurrentPPMU(EV_CurrentPPMUDlog&dlog, FILE* fout, boolean immediate, void* ptr)
{
    if (TR_DEBUG(GHOST, BIT_15, 0)) { fprintf(stderr, "sred_STDFV4_BinaryDL::TestCurrentPPMU()\n"); }
    if (PTR_Enable) {
        PTR_record.test_num = TestIDNumber(dlog.GetTestId(), dlog.GetTestObject());
    }
}

void sred_STDFV4_BinaryDL::TestVoltagePPMU(EV_VoltagePPMUDlog&dlog,FILE*fout,boolean immediate,void*ptr)
{
    if (TR_DEBUG(GHOST, BIT_15, 0)) { fprintf(stderr, "sred_STDFV4_BinaryDL::TestVoltagePPMU()\n"); }
    if (PTR_Enable) {
        PTR_record.test_num = TestIDNumber(dlog.GetTestId(), dlog.GetTestObject());
    }
}
*/

void sred_STDFV4_BinaryDL::TestCapacitance(EV_CapacitanceDlog &dlog, FILE* fout, boolean immediate, void* ptr)
{
    char test_description[256];

    if (TR_DEBUG(GHOST, BIT_15, 0)) { fprintf(stderr, "sred_STDFV4_BinaryDL::TestCapacitance()\n"); }

    if (dlog.GetResultSize() > 1) {
        if (MPR_Enable) {
	    MPR_record.test_num = TestIDNumber(dlog.GetTestId(), dlog.GetTestObject());
	    // MPR_record.head_num = dlog.GetTestHead();                // Set after MIR

        MPR_record.opt_flag = 0 | PTR_RESERVED_BIT_1 | NO_LO_SPEC_LIMIT | NO_HI_SPEC_LIMIT;   // no Low/High Specs set
        set_record_limits(TRUE, dlog.GetMin(), dlog.GetMax());

	    ev_PackedSiteInfo &datalog_site = dlog.GetDLogSite();
	    ev_PackedSiteIterator nSites (datalog_site);
	    for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
	        MPR_record.site_num = site;
	    }

	    int test_flag_field = 0;
	    test_flag_field = (test_flag_field | ((dlog.GetResult() ? 0:1) << 7));
	    MPR_record.test_flg = test_flag_field;

	    int parm_flag_field = 0;
	    parm_flag_field += (MEAS_EQ_LO_LIMIT + MEAS_EQ_HI_LIMIT);               // 'Pass' if result == lo_limit or result == hi_limit
	    MPR_record.parm_flg = parm_flag_field;

	    MPR_record.rtn_icnt = dlog.GetResultSize();
	    MPR_record.rslt_cnt = dlog.GetResultSize();

	    int  PinIndex, ArrayIndex;
	    int  FailStat;
	    int  PassStat = 0x2;
	    for (PinIndex = 0; PinIndex < MPR_record.rtn_icnt; PinIndex++) {
	        ArrayIndex = PinIndex / 2;
		if (dlog.GetValue(PinIndex) < MPR_record.lo_limit) { FailStat = 0x5; }
		if (dlog.GetValue(PinIndex) > MPR_record.hi_limit) { FailStat = 0x6; }
		if (PinIndex % 2 == 0) {
		    // rtn_stat_array[ArrayIndex] = (dlog.GetResult(PinIndex)) ? PassStat : FailStat;
		    rtn_stat_array[ArrayIndex] = (dlog.GetAttr(PinIndex)) ? PassStat : FailStat;
		} else {
		    // rtn_stat_array[ArrayIndex] = rtn_stat_array[ArrayIndex] | (((dlog.GetResult(PinIndex)) ? PassStat : FailStat) << 4);
		    rtn_stat_array[ArrayIndex] = rtn_stat_array[ArrayIndex] | (((dlog.GetAttr(PinIndex)) ? PassStat : FailStat) << 4);
		}

		// rtn_indx_array[PinIndex] = PMRIndexLUT[dlog.GetPinDef(PinIndex)][MPR_record.site_num];
		rtn_indx_array[PinIndex] = PMRIndexLUT[dlog.GetPins(PinIndex)][MPR_record.site_num];
	    }

	    for (PinIndex = 0; PinIndex < MPR_record.rslt_cnt; PinIndex++) {
	        rtn_rslt_array[PinIndex] = dlog.GetValue(PinIndex);
	    }

        sprintf(test_description, DFLT_TEST_TXT_FORMAT_3,
                "CAPACITANCE",
                EV_NS(dlog.GetTestObject()),
                EV_NS(dlog.GetTestColTitle()));

        safecpy(MPR_record.test_txt, test_description);


	    // Non-site specific record data
	    MPR_record.res_scal = GetScale(dlog.GetValue(0));           // get res_scal from first returned value
	    MPR_record.start_in = 0;
	    MPR_record.incr_in  = 0;

	    strcpy(MPR_record.units, "FARAD");
	    strcpy(MPR_record.units_in, "");

	    strcpy(MPR_record.c_resfmt, "%7.3f");
	    strcpy(MPR_record.c_llmfmt, "%7.3f");
	    strcpy(MPR_record.c_hlmfmt, "%7.3f");

	    write_MPR_record();
	    NumTestsExecuted[MPR_record.site_num]++;
	    char  *TSR_kResults_ptr = &rtn_stat_array[0];
	    float *TSR_kValues_ptr  = &rtn_rslt_array[0];
	    update_TSR_record(MPR_record.site_num, 'M', MPR_record.test_num, MPR_record.test_txt, MPR_record.rslt_cnt, TSR_kResults_ptr, TSR_kValues_ptr);
	}
    } else {
        if (PTR_Enable) {
	    PTR_record.test_num = TestIDNumber(dlog.GetTestId(), dlog.GetTestObject());
	    // PTR_record.head_num = dlog.GetTestHead();                    // Set after MIR

        PTR_record.opt_flag = 0 | PTR_RESERVED_BIT_1 | NO_LO_SPEC_LIMIT | NO_HI_SPEC_LIMIT;   // no Low/High Specs set
        set_record_limits(FALSE, dlog.GetMin(), dlog.GetMax());


	    // Non-site specific record data
	    strcpy(PTR_record.units, "FARAD");

	    strcpy(PTR_record.c_resfmt, "%7.3f");
	    strcpy(PTR_record.c_llmfmt, "%7.3f");
	    strcpy(PTR_record.c_hlmfmt, "%7.3f");

	    int NumOfPins = dlog.GetResultSize();

	    ev_PackedSiteInfo &datalog_site = dlog.GetDLogSite();
	    ev_PackedSiteIterator nSites (datalog_site);
	    for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
	        PTR_record.site_num = site;
	    }
	    for (int PinIndex = 0; PinIndex < NumOfPins; PinIndex++) {
            sprintf(test_description, DFLT_TEST_TXT_FORMAT_4,
                    "CAPACITANCE",
                    EV_NS(dlog.GetTestObject()),
                    EV_NS(dlog.GetTestColTitle()),
                    EV_NS(evR_get_pin_name(dlog.GetPins(PinIndex))));

            safecpy(PTR_record.test_txt, test_description);

		double TestResult = dlog.GetValue(PinIndex);  // per site, each pin??

		int test_flag_field = 0;
		test_flag_field = (test_flag_field | ((dlog.GetResult() ? 0:1) << 7));  // per site, each pin??
		PTR_record.test_flg = test_flag_field;

		int parm_flag_field = 0;
		parm_flag_field += (MEAS_EQ_LO_LIMIT + MEAS_EQ_HI_LIMIT);               // 'Pass' if result == lo_limit or result == hi_limit
		if (TestResult < PTR_record.lo_limit) parm_flag_field |= MEAS_LT_LO_LIMIT;
		if (TestResult > PTR_record.hi_limit) parm_flag_field |= MEAS_GT_HI_LIMIT;
		PTR_record.parm_flg = parm_flag_field;

		PTR_record.result = TestResult;
		PTR_record.res_scal = GetScale(TestResult);

		write_PTR_record();
		NumTestsExecuted[PTR_record.site_num]++;
		update_TSR_record(PTR_record.site_num, 'P', PTR_record.test_num, PTR_record.test_txt, dlog.GetResult(), TestResult);
	    }   // for each pin
	}
    }
}

void sred_STDFV4_BinaryDL::TestLinearity(EV_LinearityDlog&dlog, FILE* fout, boolean immediate, void* ptr)
{
    if (TR_DEBUG(GHOST, BIT_15, 0)) { fprintf(stderr, "sred_STDFV4_BinaryDL::TestLinearity()\n"); }
    if (PTR_Enable) {
        PTR_record.test_num = TestIDNumber(dlog.GetTestId(), dlog.GetTestObject());
    }
}

/*  R6.0.5. No longer used. TestFloat used instead.  ~R10.3.0.SJ0917, now back in.  */
void sred_STDFV4_BinaryDL::TestFrequency(EV_FrequencyDlog&dlog, FILE* fout, boolean immediate, void* ptr)
{
    char test_description[256];

    if (TR_DEBUG(GHOST, BIT_15, 0)) { fprintf(stderr, "sred_STDFV4_BinaryDL::TestFrequency()\n"); }

    if (dlog.GetResultSize() > 1) {
        if (MPR_Enable) {
	    MPR_record.test_num = TestIDNumber(dlog.GetTestId(), dlog.GetTestObject());
	    // MPR_record.head_num = dlog.GetTestHead();                // Set after MIR

        MPR_record.opt_flag = 0 | PTR_RESERVED_BIT_1 | NO_LO_SPEC_LIMIT | NO_HI_SPEC_LIMIT;   // no Low/High Specs set
        set_record_limits(TRUE, dlog.GetMin(), dlog.GetMax());

	    ev_PackedSiteInfo &datalog_site = dlog.GetDLogSite();
	    ev_PackedSiteIterator nSites (datalog_site);
	    for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
	        MPR_record.site_num = site;
	    }

	    int test_flag_field = 0;
	    test_flag_field = (test_flag_field | ((dlog.GetResult() ? 0:1) << 7));
	    MPR_record.test_flg = test_flag_field;

	    int parm_flag_field = 0;
	    parm_flag_field += (MEAS_EQ_LO_LIMIT + MEAS_EQ_HI_LIMIT);               // 'Pass' if result == lo_limit or result == hi_limit
	    MPR_record.parm_flg = parm_flag_field;

	    MPR_record.rtn_icnt = dlog.GetResultSize();
	    MPR_record.rslt_cnt = dlog.GetResultSize();

	    int  PinIndex, ArrayIndex;
	    int  FailStat;
	    int  PassStat = 0x2;
	    for (PinIndex = 0; PinIndex < MPR_record.rtn_icnt; PinIndex++) {
	        ArrayIndex = PinIndex / 2;
		if (dlog.GetValue(PinIndex) < MPR_record.lo_limit) { FailStat = 0x5; }
		if (dlog.GetValue(PinIndex) > MPR_record.hi_limit) { FailStat = 0x6; }
		if (PinIndex % 2 == 0) {
		    // rtn_stat_array[ArrayIndex] = (dlog.GetResult(PinIndex)) ? PassStat : FailStat;
		    rtn_stat_array[ArrayIndex] = (dlog.GetAttr(PinIndex)) ? PassStat : FailStat;
		} else {
		    // rtn_stat_array[ArrayIndex] = rtn_stat_array[ArrayIndex] | (((dlog.GetResult(PinIndex)) ? PassStat : FailStat) << 4);
		    rtn_stat_array[ArrayIndex] = rtn_stat_array[ArrayIndex] | (((dlog.GetAttr(PinIndex)) ? PassStat : FailStat) << 4);
		}

		// rtn_indx_array[PinIndex] = PMRIndexLUT[dlog.GetPinDef(PinIndex)][MPR_record.site_num];
		rtn_indx_array[PinIndex] = PMRIndexLUT[dlog.GetPins(PinIndex)][MPR_record.site_num];
	    }

	    for (PinIndex = 0; PinIndex < MPR_record.rslt_cnt; PinIndex++) {
	        rtn_rslt_array[PinIndex] = dlog.GetValue(PinIndex);
	    }

        sprintf(test_description, DFLT_TEST_TXT_FORMAT_3,
                "FREQUENCY",
                EV_NS(dlog.GetTestObject()),
                EV_NS(dlog.GetTestColTitle()));

        safecpy(MPR_record.test_txt, test_description);


	    // Non-site specific record data
	    MPR_record.res_scal = GetScale(dlog.GetValue(0));           // get res_scal from first returned value
	    MPR_record.start_in = 0;
	    MPR_record.incr_in  = 0;

	    strcpy(MPR_record.units, "HERTZ");
	    strcpy(MPR_record.units_in, "");

	    strcpy(MPR_record.c_resfmt, "%7.3f");
	    strcpy(MPR_record.c_llmfmt, "%7.3f");
	    strcpy(MPR_record.c_hlmfmt, "%7.3f");

	    write_MPR_record();
	    NumTestsExecuted[MPR_record.site_num]++;
	    char  *TSR_kResults_ptr = &rtn_stat_array[0];
	    float *TSR_kValues_ptr  = &rtn_rslt_array[0];
	    update_TSR_record(MPR_record.site_num, 'M', MPR_record.test_num, MPR_record.test_txt, MPR_record.rslt_cnt, TSR_kResults_ptr, TSR_kValues_ptr);
	}
    } else {
        if (PTR_Enable) {
	    PTR_record.test_num = TestIDNumber(dlog.GetTestId(), dlog.GetTestObject());
	    // PTR_record.head_num = dlog.GetTestHead();                    // Set after MIR

        PTR_record.opt_flag = 0 | PTR_RESERVED_BIT_1 | NO_LO_SPEC_LIMIT | NO_HI_SPEC_LIMIT;   // no Low/High Specs set
        set_record_limits(FALSE, dlog.GetMin(), dlog.GetMax());

        sprintf(test_description, DFLT_TEST_TXT_FORMAT_4,
                "FREQUENCY",
                EV_NS(dlog.GetTestObject()),
                EV_NS(dlog.GetTestColTitle()),
                EV_NS(evR_get_pin_name(dlog.GetPinDef())));

        safecpy(PTR_record.test_txt, test_description);


	    // Non-site specific record data
	    strcpy(PTR_record.units, "HERTZ");

	    strcpy(PTR_record.c_resfmt, "%7.3f");
	    strcpy(PTR_record.c_llmfmt, "%7.3f");
	    strcpy(PTR_record.c_hlmfmt, "%7.3f");

	    ev_PackedSiteInfo &datalog_site = dlog.GetDLogSite();
	    ev_PackedSiteIterator nSites (datalog_site);
	    for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
	        PTR_record.site_num = site;
	    }
	    double TestResult = dlog.GetValue(0);  // per site, each pin??

	    int test_flag_field = 0;
	    test_flag_field = (test_flag_field | ((dlog.GetResult() ? 0:1) << 7));  // per site, each pin??
	    PTR_record.test_flg = test_flag_field;

	    int parm_flag_field = 0;
	    parm_flag_field += (MEAS_EQ_LO_LIMIT + MEAS_EQ_HI_LIMIT);               // 'Pass' if result == lo_limit or result == hi_limit
	    if (TestResult < PTR_record.lo_limit) parm_flag_field |= MEAS_LT_LO_LIMIT;
	    if (TestResult > PTR_record.hi_limit) parm_flag_field |= MEAS_GT_HI_LIMIT;
	    PTR_record.parm_flg = parm_flag_field;

	    PTR_record.result = TestResult;
	    PTR_record.res_scal = GetScale(TestResult);

	    write_PTR_record();
	    NumTestsExecuted[PTR_record.site_num]++;
	    update_TSR_record(PTR_record.site_num, 'P', PTR_record.test_num, PTR_record.test_txt, dlog.GetResult(), TestResult);
	}
    }
}

void sred_STDFV4_BinaryDL::ProgramLoad(void)
{
    if (TR_DEBUG(GHOST, BIT_15, 0)) { fprintf(stderr, "sred_STDFV4_BinaryDL::ProgramLoad()\n"); }

    MIR_record.setup_t  = time((time_t *)0);
}

void sred_STDFV4_BinaryDL::ProgramUnLoad(void)
{
}

void sred_STDFV4_BinaryDL::ProcessStart(void)
{
}

void sred_STDFV4_BinaryDL::ProcessEnd(void)
{
}

void sred_STDFV4_BinaryDL::ResetRecover(void)
{
}

void sred_STDFV4_BinaryDL::TestRedundancy(EV_RedundancyDlog&dlog, FILE* fout, boolean immediate, void* ptr)
{
    if (TR_DEBUG(GHOST, BIT_15, 0)) { fprintf(stderr, "sred_STDFV4_BinaryDL::TestRedundancy()\n"); }
}


const char* sred_STDFV4_BinaryDL::CompileDate ()
{
	return __DATE__ " " __TIME__;
}  

const char * GetExprStr(const char *ExprName, const char * Default)
{
   Expr *pex = BaseSymbol::ExprLookup(ExprName);
   if (pex && pex->GetExprType() == EXPR_STRING)              // short circuit evaluation (&&)
   {  const char * s = pex->GetValue(NATURAL_FORMAT, 0);
      if (s) { return s; }
   }
   return Default;
}
double GetExprVal(const char *ExprName, ev_SiteNumber site, double Default)
{
   Expr *pex = BaseSymbol::ExprLookup(ExprName);
   if (pex && pex->GetExprType() != EXPR_STRING)              // short circuit evaluation (&&)
   {
      double result = pex->GetValue(site);
      if (result == TR_NO_FLOAT || result == BAD_FLOAT_NUMBER) { return Default; }
      return result;
   }
   return Default;
}

///////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mark Zimarowski
//
// generate_STDFV4_records.cxx  --
//
//     Routines for populating STDF record structures (defined in
//     STDFV4_records_definitions.h).  Calls STDFV4_formatter class methods to
//     output contents of records.
//
// Revision History:
//
//     000824  zim     Initial version (culled from code in STDFV4_BinaryDL.cxx
//                     and enVisionDlist.cxx).
//
//////////////////////////////////////////////////////////////////////

#include <tm_globals.hxx>
#include <tester_struct.h>
#include <WaferDescriptor.hxx>
#include <ev_datalog.hxx>
#include <time.h>

#include <generate_STDFV4_records.hxx>


//////////////////////////////////////////////////////////////////////

// Hash table constructor
StoreDataPTR::StoreDataPTR (TEXT *key, PTR_redundant_t * record)  //rb20100202
	: LL_ENTRY(),
	  keystr( NULL ),
	  rptr ( NULL )
{
     keystr = strdup(key);
     rptr = record;
}

// Hash table destructor
void STDF_generator::DeleteRedundantHash ()
{
  struct StoreDataPTR *entry = NULL;
  char *key = NULL;
  
  entry = ptr_redundant_hash.iterate();
  while (entry != NULL)
  {
     key = entry->getKey();
     ptr_redundant_hash.rm(key);
     struct StoreDataPTR *killed = entry;
     entry = ptr_redundant_hash.next();
     delete killed; 
  }
}

//////////////////////////////////////////////////////////////////////

// The following routines and variables have to be declared outside of the
// class due to requirements of the tsearch and twalk UNIX functions...
base_STDF_formatter *TSR_fmtr;
FILE *TSR_fout;
TSR_record_t *TSR_record_ptr = NULL;
int TSR_by_site;
extern long timezone;

extern "C"
{
// Print function used by twalk() to output one record from the sorted tree.
void write_one_TSR_record(const void *vr, VISIT order, int)
{
    if ((order == postorder) || (order == leaf))
    {
        if (vr != NULL)
        {
            TestSummaryData *entry = *(TestSummaryData **)vr;

            if ((TSR_record_ptr = entry->getRecord()) != NULL)
            {
                if (TR_DEBUG(GHOST, BIT_15, 0))
                {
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

                TSR_fmtr->write_TSR_record(TSR_fout,
                                           TSR_record_ptr,
                                           TSR_by_site);
            }
        }
    }
}


// Comparison routines used to sort TSR records by Test Number or Site Number...
static int compare_TSR_records(const void *p1, const void *p2)
{
    TestSummaryData *t1 = (TestSummaryData *)p1;
    TestSummaryData *t2 = (TestSummaryData *)p2;

    return (strcmp(t1->getKey(), t2->getKey()));
}

static int compare_TSR_records_by_site(const void *p1, const void *p2)
{
    TestSummaryData *t1 = (TestSummaryData *)p1;
    TestSummaryData *t2 = (TestSummaryData *)p2;

    char *key1 = t1->getKey();
    char *key2 = t2->getKey();
    char *site1 = strchr(key1, '@') + 1;
    char *site2 = strchr(key2, '@') + 1;

    int ret = strcmp(site1, site2);

    if (ret)   // Sites are different, return the difference...
        return ret;
    else
        // Sites are the same, compare the whole keys (starting with the
        // TestID)...
        return (strcmp(key1, key2));
}
}    //extern "C"


//////////////////////////////////////////////////////////////////////////////
////////////////////////////// PRIVATE METHODS ///////////////////////////////
//////////////////////////////////////////////////////////////////////////////

int STDF_generator::GetScale(const float value)
{
    if (value == 0.0)
        return 0;

    int scale_factor = -15;
    for (scale_factor = -15; scale_factor <= 12; scale_factor += 3)
    {
        double tmp = fabs(value) * pow(10.,scale_factor);

        // allow for rounding error when value nearly 1.0...
        if (tmp >= 0.9999994999 && tmp < 1000.0)
            break;
    }

    return(scale_factor);
}


int STDF_generator::GetScaleFromUnits(const float value, const char *units_in,
                                      char *units_out, int &autoscale,
                                      const int intval)
{
    int scale_factor = 0;
    char prefixes[] = "PTGMK=munpf";

    // No autoscaling for integers...
    if (intval)
    {
        autoscale = FALSE;
        if (units_in)
            strcpy(units_out, units_in);
        else
            strcpy(units_out, "");
        return 0;
    }

    autoscale = TRUE;

    // A prefix of '=' indicates that the requested magnitude is zero (base
    // units), and that no scaling should be performed...
    if (units_in && units_in[0] == '=')
    {
        autoscale = FALSE;
        units_in++;
    }

    // Check for a magnitude prefix even if an '=' was already found, in case
    // the user specified both (e.g. "=mV"), in which case we just ignore the
    // '='...
    if (units_in && units_in[0] != '\0')
    {
        // Search for a legitimate magnitude prefix...
        for (int i = 0; i < sizeof(prefixes); i++)
        {
            if (units_in[0] == prefixes[i])
            {
                // STDF units field must be in base units - eliminate
                // prefix...
                autoscale = FALSE;
                units_in++;
                scale_factor = (i - 5) * 3;
                break;
            }
        }
    }

    if (autoscale)
        scale_factor = GetScale(value);

    if (units_in)
        strcpy(units_out, units_in);
    else
        strcpy(units_out, "");

    return(scale_factor);
}

boolean STDF_generator::ScaleValueForSpecialUnits(double &multiple, \
                                                  const char* units_in, char* units_out)
{
  boolean multiple_found = FALSE;
  boolean enable = (getenv("LTX_SCALE_UNITS") == NULL) ? FALSE : TRUE;

  if(enable && units_in && units_out)
    {
      const char* units_in_ptr; 
      
      // Handle scaling..."==<units>" and "=<units>".
      if((units_in[0] == '=') && (units_in[1] == '='))
        units_in_ptr = units_in + 2;
      else if(units_in[0] == '=')
        units_in_ptr = units_in + 1;
      else
        units_in_ptr = units_in;
      
      // Handle all special case scale factors which are already in
      // their normalized form: percent, ppm, etc.
      //
      // Example: 
      // 
      //   135% is in the form 1.35 for operations, since 5V * 135% = 5V * 1.35 
      //
      //   To display 1.35 in it's true form, we need to multiply by 100.
      //
      if((strcmp(units_in_ptr, "percent") == 0) ||
         (strcmp(units_in_ptr, "pct") == 0) ||
         (strcmp(units_in_ptr, "%FS") == 0) ||
         (strcmp(units_in_ptr, "%") == 0))
        {
          multiple = 100.0;     // Value is in 1e-2 (percent), multiply by 100      
          multiple_found = TRUE;
        }
      else if(strcmp(units_in_ptr, "ppm") == 0)
        {
          multiple = 1000000.0; // Value is in 1e-6 (ppm), multiply by 1e6.
          multiple_found = TRUE; 
        }
      // These units should NEVER be autoscaled, so prevent it here.
      else if((strcmp(units_in_ptr, "Meters") == 0) ||
              (strcmp(units_in_ptr, "Meter") == 0) ||
              (strcmp(units_in_ptr, "n_ratio") == 0))
        {
          multiple = 1.0;
          multiple_found = TRUE;
        }

      if(multiple_found)
        sprintf(units_out, "==%s", units_in_ptr); // Prevents any autoscaling
    }
  
  return(multiple_found);
}

void STDF_generator::print_bitfield(FILE *fout, long bitfield, int length)
{
    long mask = 1;

    for (int i = 1; i <= length; i++)
    {
        fprintf(fout, "%d", bitfield & mask ? 1 : 0);
        if (i % 8 == 0)
            fprintf(fout, " ");
        mask *= 2;
    }
}

// Return TRUE if char c represents a passing status, else return FALSE.  Also, return the
// appropriate FTR rtn_stat value in stat_code.
boolean STDF_generator::get_pin_status(char c, char *stat_code)
{
    boolean pin_passed = TRUE;
    // Initialize local stat to 0x4 = "undetermined"...
    char rtn_stat = 0x4;

    switch (c)
    {
        // Passing states...
      case '0': case '<':
        rtn_stat = 0x0;
        break;
      case '1': case '>':
        rtn_stat = 0x1;
        break;
      case '~':
        rtn_stat = 0x2;
        break;
      case '.': case '+': case '=':
        rtn_stat = 0x4;
        break;

        // Failing states...
      case '*': case 'L':
        rtn_stat = 0x5;
        pin_passed = FALSE;
        break;
      case '-': case 'H':
        rtn_stat = 0x6;
        pin_passed = FALSE;
        break;
      case 'F': case 'f':
        rtn_stat = 0x7;
        pin_passed = FALSE;
        break;
      case '/': case '\\': case 'V': case '?': case 'D': case ',':
        rtn_stat = 0x4;
        pin_passed = FALSE;
        break;

      default:
        rtn_stat = 0x4;
    }

    if (stat_code != NULL)
        *stat_code = rtn_stat;

    return pin_passed;
}


// Return TRUE if all pins in segment passed.
boolean STDF_generator::get_segment_status(EV_DlogFuncBase &dlog, int seg)
{
    boolean status = TRUE;
    int i;
    int pincount = dlog.GetSegmentPinCount(seg);
    const char *dataA = dlog.GetDataA();
    const char *dataB = dlog.GetDataB();

    if (dataA != NULL)
    {
        dataA += dlog.GetSegmentPinOffset(seg);
        for (i = 0; i < pincount; i++)
        {
            if ((status = get_pin_status(dataA[i])) == FALSE)
                break;
        }
    }

    if (status == TRUE && dataB != NULL)
    {
        dataB += dlog.GetSegmentPinOffset(seg);
        for (i = 0; i < pincount; i++)
        {
            if ((status = get_pin_status(dataB[i])) == FALSE)
                break;
        }
    }

    return status;
}

void STDF_generator::set_record_limits(int mpr_rec, double min, double max, 
                                       int autoscale, int multiply, double multiplier)
{
    // Since STDF records store limits as floats, we need to do bounds
    // checking here...

    double absmin = fabs(min);
    double absmax = fabs(max);

    MPR_record_t *MPR = fmtr->get_MPR();
    PTR_record_t *PTR = fmtr->get_PTR();

    if (mpr_rec)
    {
        if (min == TR_NO_FLOAT || absmin >= FLT_MAX)
        {

            MPR->opt_flag |= NO_LO_LIMIT;
            MPR->lo_limit = -FLT_MAX;
            MPR->llm_scal = 0;
        }
        else
        {
            MPR->lo_limit = multiply ? ((float)multiplier * (float)min) : (float)min;
            MPR->llm_scal
                = autoscale ? GetScale(MPR->lo_limit)
                : MPR->res_scal;
        }

        if (max == TR_NO_FLOAT || absmax >= FLT_MAX )
        {
            MPR->opt_flag |= NO_HI_LIMIT;
            MPR->hi_limit = FLT_MAX;
            MPR->hlm_scal = 0;
        }
        else
        {
            MPR->hi_limit = multiply ? ((float)multiplier * (float)max) : (float)max;
            MPR->hlm_scal
                = autoscale ? GetScale(MPR->hi_limit)
                : MPR->res_scal;
        }

        // Apply uniform scale factors as needed
        if (EV_DlogProgInfo::GetUniformDlogUnitsScaling() == TRUE)
          {
            if(!(MPR->opt_flag & NO_HI_LIMIT))
              {
                MPR->res_scal = MPR->hlm_scal;
                MPR->llm_scal = MPR->hlm_scal;
              }
            else if(!(PTR->opt_flag & NO_LO_LIMIT))
              {
                MPR->res_scal = MPR->llm_scal;
                MPR->hlm_scal = MPR->llm_scal;
              }
            else
              {
                MPR->hlm_scal = MPR->res_scal;
                MPR->llm_scal = MPR->res_scal;
              }          
          }
    }
    else  // ptr record...
    {
        if (min == TR_NO_FLOAT || absmin >= FLT_MAX )
        {
            PTR->opt_flag |= NO_LO_LIMIT;
            PTR->lo_limit = -FLT_MAX;
            PTR->llm_scal = 0;
        }
        else
        {
            PTR->lo_limit = multiply ? ((float)multiplier * (float)min) : (float)min;
            PTR->llm_scal
                = autoscale ? GetScale(PTR->lo_limit)
                : PTR->res_scal;
        }

        if (max == TR_NO_FLOAT || absmax >= FLT_MAX)
        {
            PTR->opt_flag |= NO_HI_LIMIT;
            PTR->hi_limit = FLT_MAX;
            PTR->hlm_scal = 0;
        }
        else
        {
            PTR->hi_limit = multiply ? ((float)multiplier * (float)max) : (float)max;
            PTR->hlm_scal
                = autoscale ? GetScale(PTR->hi_limit)
                : PTR->res_scal;
        }

        // Apply uniform scale factors as needed
        if (EV_DlogProgInfo::GetUniformDlogUnitsScaling() == TRUE)
          {
            if(!(PTR->opt_flag & NO_HI_LIMIT))
              {
                PTR->res_scal = PTR->hlm_scal;
                PTR->llm_scal = PTR->hlm_scal;
              }
            else if(!(PTR->opt_flag & NO_LO_LIMIT))
              {
                PTR->res_scal = PTR->llm_scal;
                PTR->hlm_scal = PTR->llm_scal;
              }
            else
              {
                PTR->hlm_scal = PTR->res_scal;
                PTR->llm_scal = PTR->res_scal;
              }          
          }
    }
}

int32 STDF_generator::TestIDNumber(const DlogTestId &STDF_TestID)
{
    char EVt_temp_msg[EVt_MAX_SIZE_OF_ERR_MSG * 2] = "";

    // per discussion with Mike Carney (990901), need to get ID from dlog.xxx
    // (GetTestId()), pull out Major/MinorIDs, check to make sure they are
    // ints, then add them. Create unique TestNums?  Check out SPR LTXtr04207

    if (TR_DEBUG(GHOST, BIT_15, 0))
    {
        if ((int)STDF_TestID.GetMajorIdType() == (int)ev_TestId::IsInteger)
            fprintf(stderr, "MajorID > Int, %i\n",
                    STDF_TestID.GetMajorIdInt());
        else
            fprintf(stderr, "MajorID > Str, %s\n", STDF_TestID.GetMajorId());

        fprintf(stderr, "MinorID > Int, %i\n", STDF_TestID.GetMinorIdInt());
    }

    if (FirstRun && !NonIntIds
        && ((int)STDF_TestID.GetMajorIdType() != (int)ev_TestId::IsInteger))
    {
        IssueNonIntIdWarning = TRUE;
        NonIntIds = TRUE;
    }

    // The "TRUE" flag will force GetTestIdInt() to return an integer id even
    // if the MajorID is non-integer...
    return (STDF_TestID.GetTestIdInt(TRUE));
}


void STDF_generator::dump_PTR_record(PTR_record_t *PTR)
{
    fprintf(stderr, "------ PTR Record ------\n");
    fprintf(stderr, "Test Num     : %i\n", PTR->test_num);
    fprintf(stderr, "Head Num     : %i\n", PTR->head_num);
    fprintf(stderr, "Site Num     : %i\n", PTR->site_num);
    fprintf(stderr, "Test Flags   : 0x%02x\n", PTR->test_flg);
    fprintf(stderr, "Parm TestFlag: 0x%02x\n", PTR->parm_flg);
    fprintf(stderr, "Test Result  : %13.9f\n", PTR->result);
    fprintf(stderr, "Test Descrpt : %s\n", PTR->test_txt);
    fprintf(stderr, "Alarm Name   : %s\n", PTR->alarm_id);
    fprintf(stderr, "Opt Data Flag: 0x%02x\n", PTR->opt_flag);
    fprintf(stderr, "Result Scale : %i\n", PTR->res_scal);
    fprintf(stderr, "LowLmt Scale : %i\n", PTR->llm_scal);
    fprintf(stderr, "HighLmt Scale: %i\n", PTR->hlm_scal);
    fprintf(stderr, "Low Limit    : %13.9f\n", PTR->lo_limit);
    fprintf(stderr, "High Limit   : %13.9f\n", PTR->hi_limit);
    fprintf(stderr, "Units        : %s\n", PTR->units);
    fprintf(stderr, "Result Format: %s\n", PTR->c_resfmt);
    fprintf(stderr, "LowLimit Fmt : %s\n", PTR->c_llmfmt);
    fprintf(stderr, "HighLimit Fmt: %s\n", PTR->c_hlmfmt);
    fprintf(stderr, "Low Spec     : %13.9f\n", PTR->lo_spec);
    fprintf(stderr, "High Spec    : %13.9f\n", PTR->hi_spec);
}


void STDF_generator::dump_MPR_record(MPR_record_t *MPR)
{
    int i;
    int rtn_stat_bytes = (MPR->rtn_icnt % 2 == 0)
                         ? (MPR->rtn_icnt/2)
                         : (MPR->rtn_icnt/2 + 1);

    fprintf(stderr, "------ MPR Record ------\n");
    fprintf(stderr, "Test Num     : %i\n", MPR->test_num);
    fprintf(stderr, "Head Num     : %i\n", MPR->head_num);
    fprintf(stderr, "Site Num     : %i\n", MPR->site_num);
    fprintf(stderr, "Test Flags   : 0x%02x\n", MPR->test_flg);
    fprintf(stderr, "Parm TestFlag: 0x%02x\n", MPR->parm_flg);
    fprintf(stderr, "Count,PMR Ind: %i\n", MPR->rtn_icnt);
    fprintf(stderr, "Count,Results: %i\n", MPR->rslt_cnt);

    for (i = 0; i < rtn_stat_bytes; i++)
    {
        fprintf(stderr, "Ret States   : 0x%02x\n", fmtr->MPR_get_stat(i));
    }

    for (i = 0; i < MPR->rslt_cnt; i++)
    {
        fprintf(stderr, "Ret Results  : %13.9f\n", fmtr->MPR_get_rslt(i));
    }

    fprintf(stderr, "Test Descrpt : %s\n", MPR->test_txt);
    fprintf(stderr, "Alarm Name   : %s\n", MPR->alarm_id);
    fprintf(stderr, "Opt Data Flag: 0x%02x\n", MPR->opt_flag);
    fprintf(stderr, "Result Scale : %i\n", MPR->res_scal);
    fprintf(stderr, "LowLmt Scale : %i\n", MPR->llm_scal);
    fprintf(stderr, "HighLmt Scale: %i\n", MPR->hlm_scal);
    fprintf(stderr, "Low Limit    : %13.9f\n", MPR->lo_limit);
    fprintf(stderr, "High Limit   : %13.9f\n", MPR->hi_limit);
    fprintf(stderr, "Start In     : %13.9f\n", MPR->start_in);
    fprintf(stderr, "Incr In      : %13.9f\n", MPR->incr_in);

    for (i = 0; i < MPR->rtn_icnt; i++)
    {
        fprintf(stderr, "PMR Indexes  : %i\n", fmtr->MPR_get_indx(i));
    }

    fprintf(stderr, "Units        : %s\n", MPR->units);
    fprintf(stderr, "Units In     : %s\n", MPR->units_in);
    fprintf(stderr, "Result Format: %s\n", MPR->c_resfmt);
    fprintf(stderr, "LowLimit Fmt : %s\n", MPR->c_llmfmt);
    fprintf(stderr, "HighLimit Fmt: %s\n", MPR->c_hlmfmt);
    fprintf(stderr, "Low Spec     : %13.9f\n", MPR->lo_spec);
    fprintf(stderr, "High Spec    : %13.9f\n", MPR->hi_spec);
}


//////////////////////////////////////////////////////////////////////////////
////////////////////////////// PUBLIC METHODS ////////////////////////////////
//////////////////////////////////////////////////////////////////////////////

STDF_generator::STDF_generator(base_STDF_formatter *formatter)
{
    fmtr = formatter;

    PMRIndexLUT = new VInt2dArray (BASE_SHMINFO, 0, 200, 200, ev_MaxSite+1, ev_MaxSite+1);

    TSR_fout = NULL;
    TSR_fmtr = fmtr;
    TSR_record_ptr = NULL;
    TSR_by_site = 0;

    WaferSort = FALSE;
    NonIntIds = FALSE;
    DuplicateIds = FALSE;
    IssueNonIntIdWarning = FALSE;
    IssueDuplicateIdWarning = FALSE;
    FirstRun = TRUE;
    ImmediateMode = TRUE;

    initialize_STDF_data();
}


void STDF_generator::initialize_STDF_data(EV_DlogBase &dlog)
{
    // Call generic version to init most of data...
    initialize_STDF_data();

    // Now set event-specific data...
    MIR_record_t *MIR = fmtr->get_MIR();

    // Setup time is supposed to include program load time, so if setup_t was
    // set at the ProgramLoad event we don't want to overwrite it...
    if (MIR->setup_t == 0)
      MIR->setup_t = convert_time_gmt_to_local((u4_integer)dlog.GetTime());
}


void STDF_generator::initialize_STDF_data()
{
    datalog_control().read_config(); // reread config at start of file in case user makes changes
    const char *temp;
    fmtr->initialize();
    FirstRun = TRUE;
    NonIntIds = FALSE;
    DuplicateIds = FALSE;
    IssueNonIntIdWarning = FALSE;
    IssueDuplicateIdWarning = FALSE;

    memset( NumTestsExecuted, 0, sizeof( NumTestsExecuted ));
    memset( DevicePasses, 0, sizeof( DevicePasses ));
    memset( DeviceFails, 0, sizeof( DeviceFails ));


    // MIR record
    MIR_record_t *MIR = fmtr->get_MIR();
    MIR->stat_num = EV_DlogProgInfo::GetTestHead();
    safecpy(MIR->node_nam, EV_DlogProgInfo::GetTcName());
    safecpy(MIR->tstr_typ, EV_DlogProgInfo::GetTstrTyp());
    safecpy(MIR->job_nam, EV_DlogProgInfo::GetTestProgName());

    temp = EV_DlogProgInfo::GetSystemName();
    if (temp && *temp)
        safecpy(MIR->exec_typ, temp);
    else
        strcpy(MIR->exec_typ, "enVision");

    temp = EV_DlogProgInfo::GetTargetName();
    if (temp && *temp)
        safecpy(MIR->exec_ver, temp);
    else
        safecpy(MIR->exec_ver, ev_GetTargetName());

    safecpy(MIR->serl_num, EV_DlogProgInfo::GetTesterSerNum());

    // MRR record
    MRR_record_t *MRR = fmtr->get_MRR();
    MRR->disp_cod = ' ';
    strcpy(MRR->exc_desc, "");

    // PCR record
    PCR_record_t *PCR = fmtr->get_PCR();
    PCR->rtst_cnt = NOPARTCNT;           // these fields not used
    PCR->abrt_cnt = NOPARTCNT;
    PCR->func_cnt = NOPARTCNT;

    // HBR record
    // SBR record

    // PMR record
    PMR_record_t *PMR = fmtr->get_PMR();
    PMR->chan_typ = 0;                    // Channel type, default = 0
    strcpy(PMR->log_nam, "");             // Logical name of pin, not used.
    PMR->head_num = MIR->stat_num;

    // SDR record
    SDR_record_t *SDR = fmtr->get_SDR();
    SDR->head_num = MIR->stat_num;
    SDR->site_grp = 1;                    // there is no STDF-defined default
    strcpy(SDR->card_typ, "");
    strcpy(SDR->card_id,  "");
    strcpy(SDR->cabl_typ, "");
    strcpy(SDR->cabl_id,  "");
    strcpy(SDR->cont_typ, "");
    strcpy(SDR->cont_id,  "");
    strcpy(SDR->lasr_typ, "");
    strcpy(SDR->lasr_id,  "");
    strcpy(SDR->extr_typ, "");
    strcpy(SDR->extr_id,  "");

    // WIR record
    WIR_record_t *WIR = fmtr->get_WIR();
    WIR->head_num = MIR->stat_num;
    WIR->site_grp = SDR->site_grp;

    // WRR record
    WRR_record_t *WRR = fmtr->get_WRR();
    WRR->head_num = MIR->stat_num;
    WRR->site_grp = SDR->site_grp;

    initialize_wafer();  // reset wafer-specific data

    // PIR record
    PIR_record_t *PIR = fmtr->get_PIR();
    PIR->head_num = MIR->stat_num;

    // PRR record
    PRR_record_t *PRR = fmtr->get_PRR();
    PRR->head_num = MIR->stat_num;
    strcpy(PRR->part_txt, "");
    strcpy(PRR->part_fix, "");

    // TSR record
    TSR_record_t *TSR = fmtr->get_TSR();
    TSR->head_num = MIR->stat_num;

    // PTR record
    PTR_record_t *PTR = fmtr->get_PTR();
    PTR->head_num = MIR->stat_num;
    strcpy(PTR->alarm_id, "");
    PTR->lo_spec = 0;                  // no Low/High Specs set
    PTR->hi_spec = 0;                  //   (use dlog.GetMin()/GetMax() ?)

    // MPR record
    MPR_record_t *MPR = fmtr->get_MPR();
    MPR->head_num = MIR->stat_num;
    strcpy(MPR->alarm_id, "");
    MPR->lo_spec = 0;                  //no Low/High Specs set
    MPR->hi_spec = 0;

    // FTR record
    FTR_record_t *FTR = fmtr->get_FTR();
    FTR->head_num = MIR->stat_num;
    FTR->rtn_icnt = 0;
    FTR->pgm_icnt = 0;
    FTR->xfail_ad = 0;
    FTR->yfail_ad = 0;
    FTR->vect_off = 0;
    strcpy(FTR->fail_pin, "");
    strcpy(FTR->vect_nam, "");
    strcpy(FTR->time_set, "");
    strcpy(FTR->op_code,  "");
    strcpy(FTR->test_txt, "");
    strcpy(FTR->alarm_id, "");
    strcpy(FTR->rslt_txt, "");
    strcpy(FTR->prog_txt, "");

    FTR->patg_num = 255;             // Pattern generator number, default = 255
    strcpy(FTR->spin_map, "");

    // PSR (Pin State Record - LTX-specific record type, based on STDF GDR)
    PSR_record_t *PSR = fmtr->get_PSR();
    PSR->head_num = MIR->stat_num;

    fmtr->clear_PSR_record();

    // PSR fields for future use...

    strcpy(PSR->prog_txt, "");
    strcpy(PSR->rslt_txt, "");

    // FSR (Functional Segment Record - LTX-specific record type, based on STDF GDR)
    // Since there can be multiple FSRs, they need to be allocated dynamically.  To
    // initialize, we'll just remove any left-over record structs...
    fmtr->clear_FSR_records();

    for (int site_no = 0; site_no <= ev_MaxSite; site_no++)
    {
        DevicePasses[site_no] = 0;
        DeviceFails[site_no]  = 0;
    }

    WaferSort = (EV_DlogProgInfo::GetWaferID() != NULL
                 && strlen(EV_DlogProgInfo::GetWaferID())) ? TRUE : FALSE;
}


void STDF_generator::initialize_wafer()
{
    WRR_record_t *WRR = fmtr->get_WRR();
    WRR->part_cnt = 0;
    WRR->rtst_cnt = NOPARTCNT;           // these fields not used
    WRR->abrt_cnt = NOPARTCNT;
    WRR->func_cnt = NOPARTCNT;
    strcpy(WRR->fabwf_id, "");
    strcpy(WRR->frame_id, "");
    strcpy(WRR->mask_id,  "");
    strcpy(WRR->usr_desc, "");
}


void STDF_generator::initialize_test(boolean immediate)
{
    // put anything that needs to happen at StartOfTest here...
    ImmediateMode = immediate;
    fmtr->set_enabled(TSR_REC, DlogTestInfo::GetTestSummaryEnabled());
}


void STDF_generator::generate_FAR_record(FILE *fout)
{
    if (fmtr->get_enabled(FAR_REC))
    {
        (fmtr->get_FAR())->rec_len  = sizeof(FAR_record_t)-4;
        fmtr->write_FAR_record(fout);
    }
}


void STDF_generator::generate_MIR_record(FILE *fout, EV_DlogBase &dlog)
{
    if (fmtr->get_enabled(MIR_REC))
    {
        const char *temp = NULL;

        MIR_record_t *MIR = fmtr->get_MIR();
        MIR->start_t = convert_time_gmt_to_local((u4_integer)dlog.GetTime());

        // New method - use system variable.
        temp = EV_DlogProgInfo::GetTestMode();
        if (temp && *temp)
            MIR->mode_cod = *temp;
        else if (TR_SymbolExists("TestCode"))
        {   // For backwards compatibility, fall back to the TestOption
            char temp_buffer[32] = "";
            Expr Test_Options("TestCode");
            safecpy(temp_buffer, Test_Options.GetValue(NATURAL_FORMAT));
            MIR->mode_cod = temp_buffer[0];
        }
        else MIR->mode_cod = ' ';

        const char *lotstat = EV_DlogProgInfo::GetLotStatus();

        if (strcmp(lotstat, "New Test") == 0)
            MIR->rtst_cod = 'N';
        else if (strcmp(lotstat, "Retest") == 0)
            MIR->rtst_cod = 'R';
        else
            MIR->rtst_cod = 'U';

        temp = EV_DlogProgInfo::GetProtectionCode();
        if (temp && *temp)
            MIR->prot_cod = *temp;
        else
            MIR->prot_cod = ' ';

        int burntime = EV_DlogProgInfo::GetLotBurnInTime();
        if (burntime < 0 || burntime > NOSWBIN)
            MIR->burn_tim = NOSWBIN;         // STDF default
        else
            MIR->burn_tim = burntime;

        temp = EV_DlogProgInfo::GetCommandMode();
        if (temp && *temp)
            MIR->cmod_cod = *temp;
        else
            MIR->cmod_cod = ' ';

        safecpy(MIR->lot_id,   EV_DlogProgInfo::GetLotID());
        safecpy(MIR->part_typ, EV_DlogProgInfo::GetDeviceName());
        safecpy(MIR->job_rev,  EV_DlogProgInfo::GetFileNameRev());
        safecpy(MIR->sblot_id, EV_DlogProgInfo::GetSubLotID());
        safecpy(MIR->oper_nam, EV_DlogProgInfo::GetOperatorID());
        safecpy(MIR->test_cod, EV_DlogProgInfo::GetTestPhase());
        safecpy(MIR->tst_temp, EV_DlogProgInfo::GetTestTemp());
        safecpy(MIR->user_txt, EV_DlogProgInfo::GetUserText());
        safecpy(MIR->aux_file, EV_DlogProgInfo::GetAuxDataFile());
        safecpy(MIR->pkg_typ,  EV_DlogProgInfo::GetPackage());
        safecpy(MIR->famly_id, EV_DlogProgInfo::GetProductID());
        safecpy(MIR->date_cod, EV_DlogProgInfo::GetDateCode());
        safecpy(MIR->facil_id, EV_DlogProgInfo::GetTestFacility());
        safecpy(MIR->floor_id, EV_DlogProgInfo::GetTestFloor());
        safecpy(MIR->proc_id,  EV_DlogProgInfo::GetFabID());
        safecpy(MIR->oper_frq, EV_DlogProgInfo::GetOperFreq());
        safecpy(MIR->spec_nam, EV_DlogProgInfo::GetTestSpecName());
        safecpy(MIR->spec_ver, EV_DlogProgInfo::GetTestSpecRev());
        safecpy(MIR->flow_id,  EV_DlogProgInfo::GetActiveFlow());
        safecpy(MIR->setup_id, EV_DlogProgInfo::GetTestSetup());
        safecpy(MIR->dsgn_rev, EV_DlogProgInfo::GetDesignRev());
        safecpy(MIR->eng_id,   EV_DlogProgInfo::GetEngrLotId());
        safecpy(MIR->rom_cod,  EV_DlogProgInfo::GetRomCode());
        safecpy(MIR->supr_nam, EV_DlogProgInfo::GetSupervisor());

        MIR->rec_len = 15
                       + strlen(MIR->lot_id) + 1
                       + strlen(MIR->part_typ) + 1
                       + strlen(MIR->node_nam) + 1
                       + strlen(MIR->tstr_typ) + 1
                       + strlen(MIR->job_nam) + 1
                       + strlen(MIR->job_rev) + 1
                       + strlen(MIR->sblot_id) + 1
                       + strlen(MIR->oper_nam) + 1
                       + strlen(MIR->exec_typ) + 1
                       + strlen(MIR->exec_ver) + 1
                       + strlen(MIR->test_cod) + 1
                       + strlen(MIR->tst_temp) + 1
                       + strlen(MIR->user_txt) + 1
                       + strlen(MIR->aux_file) + 1
                       + strlen(MIR->pkg_typ) + 1
                       + strlen(MIR->famly_id) + 1
                       + strlen(MIR->date_cod) + 1
                       + strlen(MIR->facil_id) + 1
                       + strlen(MIR->floor_id) + 1
                       + strlen(MIR->proc_id) + 1
                       + strlen(MIR->oper_frq) + 1
                       + strlen(MIR->spec_nam) + 1
                       + strlen(MIR->spec_ver) + 1
                       + strlen(MIR->flow_id) + 1
                       + strlen(MIR->setup_id) + 1
                       + strlen(MIR->dsgn_rev) + 1
                       + strlen(MIR->eng_id) + 1
                       + strlen(MIR->rom_cod) + 1
                       + strlen(MIR->serl_num) + 1
                       + strlen(MIR->supr_nam) + 1;

        if (TR_DEBUG(GHOST, BIT_15, 0))
        {
            fprintf(stderr, "------ MIR Record ------\n");
            fprintf(stderr, "Job Setup    : %i\n", MIR->setup_t);
            fprintf(stderr, "1st Device   : %i\n", MIR->start_t);
            fprintf(stderr, "Station Num  : %i\n", MIR->stat_num);
            fprintf(stderr, "Mode Code    : %c\n", MIR->mode_cod);
            fprintf(stderr, "Lot Retest   : %c\n", MIR->rtst_cod);
            fprintf(stderr, "Data Prot    : %c\n", MIR->prot_cod);
            fprintf(stderr, "Burn Time    : %i\n", MIR->burn_tim);
            fprintf(stderr, "Command Mode : %c\n", MIR->cmod_cod);
            fprintf(stderr, "Lot ID       : %s\n", MIR->lot_id);
            fprintf(stderr, "Part Type    : %s\n", MIR->part_typ);
            fprintf(stderr, "Node Name    : %s\n", MIR->node_nam);
            fprintf(stderr, "Tester Type  : %s\n", MIR->tstr_typ);
            fprintf(stderr, "Job Name     : %s\n", MIR->job_nam);
            fprintf(stderr, "Job Rev      : %s\n", MIR->job_rev);
            fprintf(stderr, "Sublot ID    : %s\n", MIR->sblot_id);
            fprintf(stderr, "Operator ID  : %s\n", MIR->oper_nam);
            fprintf(stderr, "Tester Exec  : %s\n", MIR->exec_typ);
            fprintf(stderr, "Exec Version : %s\n", MIR->exec_ver);
            fprintf(stderr, "Test Cond    : %s\n", MIR->test_cod);
            fprintf(stderr, "Test Temp    : %s\n", MIR->tst_temp);
            fprintf(stderr, "User Text    : %s\n", MIR->user_txt);
            fprintf(stderr, "Aux Data File: %s\n", MIR->aux_file);
            fprintf(stderr, "Pkge Type    : %s\n", MIR->pkg_typ);
            fprintf(stderr, "Family ID    : %s\n", MIR->famly_id);
            fprintf(stderr, "Date Code    : %s\n", MIR->date_cod);
            fprintf(stderr, "Facility ID  : %s\n", MIR->facil_id);
            fprintf(stderr, "Floor ID     : %s\n", MIR->floor_id);
            fprintf(stderr, "Process ID   : %s\n", MIR->proc_id);
            fprintf(stderr, "Oper Freq    : %s\n", MIR->oper_frq);
            fprintf(stderr, "Spec Name    : %s\n", MIR->spec_nam);
            fprintf(stderr, "Spec Version : %s\n", MIR->spec_ver);
            fprintf(stderr, "Flow ID      : %s\n", MIR->flow_id);
            fprintf(stderr, "Setup ID     : %s\n", MIR->setup_id);
            fprintf(stderr, "Design Rev   : %s\n", MIR->dsgn_rev);
            fprintf(stderr, "Engr ID      : %s\n", MIR->eng_id);
            fprintf(stderr, "ROM Code     : %s\n", MIR->rom_cod);
            fprintf(stderr, "Tester SerNum: %s\n", MIR->serl_num);
            fprintf(stderr, "Supervisor   : %s\n", MIR->supr_nam);
        }

        fmtr->write_MIR_record(fout);
    }
}


void STDF_generator::generate_MRR_record(FILE *fout)
{
    if (fmtr->get_enabled(MRR_REC))
    {
        MRR_record_t *MRR = fmtr->get_MRR();

        // reset lot setup time...
        (fmtr->get_MIR())->setup_t = 0;

        const char *temp = EV_DlogProgInfo::GetDispCode();
        if (temp && *temp)
            MRR->disp_cod = *temp;
        else
            MRR->disp_cod = ' ';

        // put LotDescription text in .usr_desc (vs. .exc_desc) since the
        // text is from Operator, not the test program.
        safecpy(MRR->usr_desc, EV_DlogProgInfo::GetLotDescription());
        safecpy(MRR->exc_desc, EV_DlogProgInfo::GetExecDesc());

        MRR->rec_len  = 5
                        + strlen(MRR->usr_desc) + 1
                        + strlen(MRR->exc_desc) + 1;

        if (TR_DEBUG(GHOST, BIT_15, 0))
        {
            fprintf(stderr, "------ MRR Record ------\n");
            fprintf(stderr, "Last Device  : %i\n", MRR->finish_t);
            fprintf(stderr, "Disp Code    : %c\n", MRR->disp_cod);
            fprintf(stderr, "Lot DescriptU: %s\n", MRR->usr_desc);
            fprintf(stderr, "Lot DescriptE: %s\n", MRR->exc_desc);
        }

        fmtr->write_MRR_record(fout);
    }
}


void STDF_generator::generate_PCR_record(FILE *fout, EV_DlogBase &dlog)
{
    if (fmtr->get_enabled(PCR_REC))
    {
        PCR_record_t *PCR = fmtr->get_PCR();
        boolean PCRPerSite = datalog_control().summary_by_site(); // SPR:108216/108986

        // need to reset head_num here, since it may have been overwritten
        // with the "all sites" flag (255) the last time a PCR record was
        // generated...

        PCR->head_num = (fmtr->get_MIR())->stat_num;
        PCR->rec_len = 22;

        // if Summaries per-site, then output PCR per-site.
        if (PCRPerSite)
        {
            //            ev_SiteInfo &LoadedSites = EV_DlogProgInfo::GetLoadedSites();
            //            ev_SiteIterator nSites (&LoadedSites);
            const ev_SiteInfo &LoadedSites = dlog.GetDLogSiteInfo();
            ev_SiteIterator nSites (LoadedSites);

            for (ev_SiteNumber site = nSites.Start();
                 !nSites.Done();
                 site = nSites.Next())
            {
                PCR->site_num = site;
                PCR->part_cnt = DevicePasses[site]+DeviceFails[site];
                PCR->good_cnt = DevicePasses[site];

                fmtr->write_PCR_record(fout);
            }
        }

        // if Summaries per-site or all-sites, then output aggregate
        // PCR w/ TH=255.
        PCR->head_num = 255;
        PCR->site_num = 255;

        PCR->part_cnt = DevicePasses[0]+DeviceFails[0];
        PCR->good_cnt = DevicePasses[0];

        if (TR_DEBUG(GHOST, BIT_15, 0))
        {
            fprintf(stderr, "------ PCR Record ------\n");
            fprintf(stderr, "Head Num     : %i\n", PCR->head_num);
            fprintf(stderr, "Site Num     : %i\n", PCR->site_num);
            fprintf(stderr, "Parts Tested : %i\n", PCR->part_cnt);
            fprintf(stderr, "# Retested   : %i\n", PCR->rtst_cnt);
            fprintf(stderr, "# of Aborts  : %i\n", PCR->abrt_cnt);
            fprintf(stderr, "# of Good    : %i\n", PCR->good_cnt);
            fprintf(stderr, "# of FuncPart: %i\n", PCR->func_cnt);
        }

        fmtr->write_PCR_record(fout);
    }
}

void STDF_generator::generate_HBR_record(FILE *fout, EV_SummaryDlog &dlog, bool is_partial)
{
    if (!fmtr->get_enabled(HBR_REC)) { return; }

        HBR_record_t *HBR = fmtr->get_HBR();

    // either all-site, per-site or both - preserve old behavior with GetUpdateBreakout (per-site w/o all-site)
    // base behavior: optool 'Summary By Site': true - do per-site not all-site; false - do all-site
    // now with config force_summary_by_site  : true - do per-site and all-site; false - base behavior
    // note: summary_by_site() is true if either config force_summary_by_site or optool 'Summary By Site' is true
    boolean HBRAllSite = TRUE; // SPR:113003
        boolean HBRPerSite = datalog_control().summary_by_site(); // SPR:108216/108986
    if (HBRPerSite && !datalog_control().force_summary_by_site()) { HBRAllSite = FALSE; }
        int bincount = dlog.GetNumberOfEntries();
        char *HdwrBinPFArray = NULL;
        int *HdwrBinArray = NULL;
    int BinIndex;
        int MaxHdwrBin = 0;
        int HdwrBinNum = 0;
        BaseSymbol **BinsList = new BaseSymbol*[bincount];
        memset( BinsList, 0, sizeof( BinsList ));
        int NumSWBins = EV_GetObjectPtrList(BinsList, bincount, EV_BIN);
    boolean exec_only = (is_partial) ? TRUE : datalog_control().final_summary_fails_only();

    for (;;)
    {
        int total_cnt = 0;
        int temp_cnt;
        float percent;

        if (!HdwrBinArray)
        {
            // Find out the number of the highest HW Bin so we can allocate arrays.
        for (BinIndex = 0; (BinIndex < NumSWBins); BinIndex++)
        {
            EVO_Bin *BinPtr = (EVO_Bin *) BinsList[BinIndex];
            if (BinPtr != NULL)
            {
                if (MaxHdwrBin < BinPtr->GetHWBin())
                    MaxHdwrBin = BinPtr->GetHWBin();
            }
        }

        HdwrBinArray = new int[MaxHdwrBin + 1];
        HdwrBinPFArray = new char[MaxHdwrBin + 1];
        }
        HBR->head_num = HBRPerSite
                        ? (EV_DlogProgInfo::GetTestHead())
                        : 255;

        const ev_SiteInfo &LoadedSites = dlog.GetDLogSiteInfo();
        ev_SiteIterator nSites (LoadedSites);

        for (ev_SiteNumber site = nSites.Start();
             !nSites.Done();
             site = nSites.Next())
        {
            if (HBRPerSite)
                HBR->site_num = site;
            else
                HBR->site_num = 255;

            for(BinIndex = 0; BinIndex <= MaxHdwrBin; BinIndex++)
            {
                HdwrBinArray[BinIndex] = -1;
                HdwrBinPFArray[BinIndex] = '\0';
            }

            // build up HdwrBinArray; if there is a HardBinNumber, then set
            // element to 0 and add GetCount
            for (BinIndex = 0; (BinIndex < NumSWBins); BinIndex++)
            {
                EVO_Bin *BinPtr = (EVO_Bin *) BinsList[BinIndex];
                if (BinPtr != NULL)
                {
                    HdwrBinNum = BinPtr->GetHWBin();

                    if (HdwrBinNum >= 0)
                    {
                        if (HdwrBinArray[HdwrBinNum] != TR_NO_INT)
                        {
                            if (HdwrBinArray[HdwrBinNum] == -1)
                                HdwrBinArray[HdwrBinNum] = 0;

                            if (HBRPerSite)
                                temp_cnt = BinPtr->GetPerSiteCount(site);
                            else
                                temp_cnt = BinPtr->GetCount();

                            if (temp_cnt >= 0)
                                HdwrBinArray[HdwrBinNum] += temp_cnt;
                            else
                                // We've encountered a negative count.  Flag this HW bin
                                // count as unreliable...
                                HdwrBinArray[HdwrBinNum] = TR_NO_INT;
                        }

                        if (BinPtr->GetBinType() == EVB_PASS)
                            HdwrBinPFArray[HdwrBinNum] = 'P';
                        else if (BinPtr->GetBinType() == EVB_FAIL)
                            HdwrBinPFArray[HdwrBinNum] = 'F';
                        else
                            HdwrBinPFArray[HdwrBinNum] = ' ';
                    }
                }
            }

            // first sum up total device count for all bins so we can figure
            // the percentages later...
            total_cnt = 0;
            for (BinIndex = 0; BinIndex <= MaxHdwrBin; BinIndex++)
            {
                if (HdwrBinArray[BinIndex] != TR_NO_INT
                    && HdwrBinArray[BinIndex] != -1)
                    total_cnt += HdwrBinArray[BinIndex];
            }

            if (TR_DEBUG(GHOST, BIT_15, 0))
                fprintf(stderr, "------ HBR Record ------\n");

            for (BinIndex = 0; BinIndex <= MaxHdwrBin; BinIndex++)
            {
                if ((HdwrBinArray[BinIndex] >= 0) && ((exec_only == FALSE) || (HdwrBinArray[BinIndex] > 0)))
                {
                    HBR->hbin_num = BinIndex;
                    HBR->hbin_cnt = HdwrBinArray[BinIndex];
                    HBR->hbin_pf = HdwrBinPFArray[BinIndex];
                    strcpy(HBR->hbin_nam, EV_DlogProgInfo::GetHWBinName(BinIndex));

                    if (total_cnt && (HBR->hbin_cnt != TR_NO_INT))
                        percent = ((float)HBR->hbin_cnt / (float)total_cnt) * 100.0;
                    else
                        percent = -1.0;

                    HBR->rec_len = 9 + strlen(HBR->hbin_nam) + 1;

                    if (TR_DEBUG(GHOST, BIT_15, 0))
                    {
                        fprintf(stderr, "Head Num : %i   Site Num : %i   HW Bin Num : %3d   HW Bin Count : %4d   HW P/F : %c   HW Bin Name : %s\n",
                                HBR->head_num, HBR->site_num, HBR->hbin_num,
                                HBR->hbin_cnt, HBR->hbin_pf, HBR->hbin_nam);
                    }

                    fmtr->write_HBR_record(fout, percent);
                }
            }
            if (!HBRPerSite) break;
        } // for (site)

        // per-site (if enabled) is done first
        if (!HBRPerSite || !HBRAllSite) break;
        HBRPerSite = FALSE; // repeat loop for all-site summary
    } // for
        delete [] HdwrBinArray;
        delete [] HdwrBinPFArray;
        delete [] BinsList;
    }

// Generate Software Bin Record (SBR)
void STDF_generator::generate_SBR_record(FILE *fout, EV_SummaryDlog &dlog, bool is_partial)
{
    if (!fmtr->get_enabled(SBR_REC)) { return; }

    SBR_record_t *SBR = fmtr->get_SBR();
    // either all-site, per-site or both - preserve old behavior with GetUpdateBreakout (per-site w/o all-site)
    // base behavior: optool 'Summary By Site': true - do per-site not all-site; false - do all-site
    // now with config force_summary_by_site  : true - do per-site and all-site; false - base behavior
    // note: summary_by_site() is true if either config force_summary_by_site or optool 'Summary By Site' is true
    boolean SBRAllSite = TRUE; // SPR:113003
    boolean SBRPerSite = datalog_control().summary_by_site(); // SPR:108216/108986
    if (SBRPerSite && !datalog_control().force_summary_by_site()) { SBRAllSite = FALSE; }
    int bincount = dlog.GetNumberOfEntries();
    int BinIndex = 0;
    float percent;
    boolean exec_only = (is_partial) ? TRUE : datalog_control().final_summary_fails_only();

    BaseSymbol **BinsList = (BaseSymbol **) new BaseSymbol*[bincount];

    memset( BinsList, 0, sizeof( BinsList ));
    int NumSWBins = EV_GetObjectPtrList(BinsList, bincount, EV_BIN);

    // Calculate total number of device passed or failed across all sites and all bins.
    // Site index zero is used for all sites. Site index 1 for first site, 2 for second site and so on.
    int passFailCount = 0;
    DevicePasses[0] = 0;
    DeviceFails[0] = 0;
    for (BinIndex = 0; (BinIndex < NumSWBins); BinIndex++)
    {
        EVO_Bin *BinPtr = (EVO_Bin *) BinsList[BinIndex];
        if (BinPtr != NULL)
        {
            passFailCount = BinPtr->GetCount();

            if (passFailCount > 0)
            {
                if (BinPtr->GetBinType() == EVB_PASS)
                    DevicePasses[0] += passFailCount;
                else if (BinPtr->GetBinType() == EVB_FAIL)
                    DeviceFails[0] += passFailCount;
            }
        }
    }

    for (;;)
    {
        int total_cnt = 0;
        int temp_cnt = 0;

        SBR->head_num = SBRPerSite
                        ? (EV_DlogProgInfo::GetTestHead())
                        : 255;

        const ev_SiteInfo LoadedSites = dlog.GetDLogSiteInfo();
        ev_SiteIterator nSites (LoadedSites);

        for (ev_SiteNumber site = nSites.Start();
             !nSites.Done();
             site = nSites.Next())
        {
            if (SBRPerSite)
                SBR->site_num = site;
            else
                SBR->site_num = 255;

            if (TR_DEBUG(GHOST, BIT_15, 0))
                fprintf(stderr, "------ SBR Record ------\n");

            // first sum up total device count for all bins so we can figure
            // the percentages later...
            total_cnt = 0;
            for (BinIndex = 0; (BinIndex < NumSWBins); BinIndex++)
            {
                EVO_Bin *BinPtr = (EVO_Bin *) BinsList[BinIndex];
                if (BinPtr != NULL)
                {
                    if (SBRPerSite)
                        temp_cnt = BinPtr->GetPerSiteCount(site);
                    else
                        temp_cnt = BinPtr->GetCount();

                    if (temp_cnt > 0)
                        total_cnt += temp_cnt;
                }
            }

            if (SBRPerSite) 
            {
                DevicePasses[site] = 0;
                DeviceFails[site] = 0;
            }

            for (BinIndex = 0; (BinIndex < NumSWBins); BinIndex++)
            {
                EVO_Bin *BinPtr = (EVO_Bin *) BinsList[BinIndex];
                if (BinPtr != NULL)
                {
                    SBR->sbin_num = BinPtr->GetSoftBinNumber();
                    if (SBRPerSite)
                        temp_cnt = BinPtr->GetPerSiteCount(site);
                    else
                        temp_cnt = BinPtr->GetCount();

                    if (exec_only && (temp_cnt < 1))
                        continue;

                    SBR->sbin_cnt = (temp_cnt >= 0) ? temp_cnt : TR_NO_INT;

                    if (BinPtr->GetBinType() == EVB_PASS)
                    {
                        SBR->sbin_pf = 'P';
                        if (SBRPerSite)
                            DevicePasses[site] += BinPtr->GetPerSiteCount(site);
                    }
                    else if (BinPtr->GetBinType() == EVB_FAIL)
                    {
                        SBR->sbin_pf = 'F';
                        if (SBRPerSite)
                            DeviceFails[site] += BinPtr->GetPerSiteCount(site);
                    }
                    else
                        SBR->sbin_pf = ' ';

                    safecpy(SBR->sbin_nam, BinPtr->GetName());

                    if (total_cnt && (SBR->sbin_cnt != TR_NO_INT))
                        percent = ((float)SBR->sbin_cnt / (float)total_cnt) * 100.0;
                    else
                        percent = -1.0;

                    SBR->rec_len = 9 + strlen(SBR->sbin_nam)+1;

                    if (TR_DEBUG(GHOST, BIT_15, 0))
                    {
                        fprintf(stderr, "Head Num : %i   Site Num : %i   SW Bin Num : %3d   SW Bin Count : %4d   SW P/F : %c   SW Bin Name : %s\n",
                                SBR->head_num, SBR->site_num, SBR->sbin_num,
                                SBR->sbin_cnt, SBR->sbin_pf, SBR->sbin_nam);
                    }

                    // Call to log Software Bin Record
                    fmtr->write_SBR_record(fout, percent);
                }
            }
            if (!SBRPerSite) break;
        } // for (site)

        // per-site (if enabled) is done first
        if (!SBRPerSite || !SBRAllSite) break;
        SBRPerSite = FALSE; // repeat loop for all-site summary
    } // for
    delete [] BinsList;
}


void STDF_generator::generate_PMR_record(FILE *fout)
{
    PMR_record_t *PMR = fmtr->get_PMR();

    int num_pins = EV_DlogProgInfo::GetNumPins();
    int num_sites = EV_DlogProgInfo::GetMaxSite();

    ev_SiteInfo LoadedSites = EV_DlogProgInfo::GetLoadedSites();
    ev_SiteIterator nSites (&LoadedSites);

    int PMRIndex = 1;

    if (TR_DEBUG(GHOST, BIT_15, 0))
    {
        fprintf(stderr, "------ PMR Record(s) ------\n");
        fprintf(stderr, "(NumPins)    : %i\n", num_pins);
        fprintf(stderr, "Head Num     : %i\n", PMR->head_num);
    }

    for (ev_SiteNumber site = nSites.Start();
         !nSites.Done();
         site = nSites.Next())
    {
        PMR->site_num = site;
        for (int PinIndex = 0; PinIndex < num_pins; PinIndex++)
          {
            if (EV_DlogProgInfo::GetCachedPinName(PinIndex))
              {
                safecpy(PMR->phy_nam, EV_DlogProgInfo::GetCachedPinName(PinIndex));
                
                PgidCxnInfo* ConnectionPtr = EV_DlogProgInfo::GetPgidCxnInfo(PinIndex);
                if(ConnectionPtr)
                  {
                    int num_connections = ConnectionPtr->getNumConnections();
                    for (int ConnectionIndex = 0;
                         ConnectionIndex < num_connections;
                         ConnectionIndex++)
                      {                        
                        PMR->pmr_indx = PMRIndex++;
                        if (ConnectionPtr->getCxnName(ConnectionIndex))
                          {
                            safecpy(PMR->chan_nam,
                                    EV_NS((char*)ConnectionPtr->getTCStr(site, ConnectionIndex)));
                            
                            safecpy(PMR->phy_nam, EV_DlogProgInfo::GetCachedPinName(PinIndex));
                            
                            const char *conn_name = ConnectionPtr->getCxnName(ConnectionIndex);
                            if (conn_name && strlen(conn_name) > 0)
                              {
                                safecat(PMR->phy_nam, ".");
                                safecat(PMR->phy_nam, conn_name);
                              }
                          }
                        else
                          strcpy(PMR->chan_nam, "");
                        
                        PMR->rec_len  = 6+strlen(PMR->chan_nam)+1
                          +strlen(PMR->phy_nam)+1
                          +strlen(PMR->log_nam)+1;
                        
                        if (TR_DEBUG(GHOST, BIT_15, 0))
                          {
                            fprintf(stderr, "Index        : %5i   Chan Name : %-8s   Site Num  : %i   Pin Name  : %s  (LTX internal Pgid : %i)\n",
                                    PMR->pmr_indx, PMR->chan_nam, PMR->site_num, PMR->phy_nam, ConnectionPtr->getPgid());
                          }
                        
                        // save the pin name so we can display it when
                        // indexing in from PGR and MPR records...
                        fmtr->PMR_add_pin(PMR->pmr_indx, PMR->phy_nam);
                        
                        if (fmtr->get_enabled(PMR_REC))
                          fmtr->write_PMR_record(fout);
                        
                        (*PMRIndexLUT)[ConnectionPtr->getPgid()][PMR->site_num]
                          = PMR->pmr_indx;
                      }
                  }  // end of connection iteration              
              }
          }  // end of pin iteration
    }  // end of site iteration
}


void STDF_generator::generate_PGR_record(FILE *fout)
{
    if (fmtr->get_enabled(PGR_REC))
    {
        PGR_record_t *PGR = fmtr->get_PGR();

        int NumGroups = EV_DlogProgInfo::GetNumPinGroups();

        if (NumGroups > 0)
        {
            int PGIndex = 0;
            for (PGIndex = 0; PGIndex < NumGroups; PGIndex++)
            {
		const EV_DlogPgid *PGInfo = EV_DlogProgInfo::GetPinGroup(PGIndex);
		if (PGInfo != NULL)
		{
                    PGR->grp_indx = PGInfo -> GetPgid();
                    safecpy(PGR->grp_nam, PGInfo->GetName());

                    int NumPins = PGInfo -> NumPins();
                    PGR->indx_cnt = NumPins;

                    if (NumPins > 0)
                    {
                        if (TR_DEBUG(GHOST, BIT_15, 0))
                    	{
                            fprintf(stderr, "------ PGR Record ------\n");
                            fprintf(stderr, "Group Index  : %5i\n", PGR->grp_indx);
                            fprintf(stderr, "Group Name   : %s\n",  PGR->grp_nam);
                            fprintf(stderr, "Index Count  : %i\n",  PGR->indx_cnt);
                    	}

                    	for (int PGIndex2 = 0; PGIndex2 < NumPins; PGIndex2++)
                    	{
                            int PinPgid = PGInfo -> GetPgid(PGIndex2);

                        // Always get PMR Indexes from Site 1 (PGR has no site
                        // field)
                            int pgr_index = PinPgid >= 0 ? fmtr->PGR_add_pin((*PMRIndexLUT)[PinPgid][1]) : 0;

                            if (TR_DEBUG(GHOST, BIT_15, 0))
                            {
                            	int pgr_pin = fmtr->PGR_get_pin(pgr_index);
                            	fprintf(stderr,
                                    "PMR Index    : %5i (%s)  (LTX internal Pgid : %i)\n",
                                    pgr_pin,
                                    EV_NS(fmtr->PMR_get_pin(pgr_pin)),
                                    (int)PinPgid);
                            }
                    	}
                    }
                    PGR->rec_len  = 4
                                + strlen(PGR->grp_nam) + 1
                                + (PGR->indx_cnt*2);

                    fmtr->write_PGR_record(fout);
                    fmtr->PGR_clear_pins();
		}	
            }
        }
    }
}


void STDF_generator::generate_RDR_record(FILE *fout)
{
    if (fmtr->get_enabled(RDR_REC))
    {
        RDR_record_t *RDR = fmtr->get_RDR();
        RDR->num_bins = 0;
        RDR->rec_len  = 2 + (RDR->num_bins * 2);

        if (TR_DEBUG(GHOST, BIT_15, 0))
        {
            fprintf(stderr, "------ RDR Record ------\n");
            fprintf(stderr, "Number Bins  : %i\n", RDR->num_bins);

            // NYI - need to walk through array of retest bins and print out...
            for (int bin = 0; bin < RDR->num_bins; bin++)
            {
                fprintf(stderr, "Retest Bin#  : %1d\n", RDR->rtst_bin);
            }
        }

        fmtr->write_RDR_record(fout);
    }
}


void STDF_generator::generate_SDR_record(FILE *fout)
{
    if (fmtr->get_enabled(SDR_REC))
    {
        const char *temp;

        SDR_record_t *SDR = fmtr->get_SDR();

        // We can use EV_DlogProgInfo::GetLoadedSites() here because the loaded sites
        // will not change between the time the dlog event is buffered and the
        // time the data is processed (at end of test).
        ev_SiteInfo LoadedSites = EV_DlogProgInfo::GetLoadedSites();
        ev_SiteIterator nSites (LoadedSites);

        int site_cnt = 0;
        for (int site = nSites.Start(); !nSites.Done(); site = nSites.Next())
        {
            SDR->site_num[site_cnt++] = site;
        }

        SDR->site_cnt = site_cnt;

        safecpy(SDR->hand_typ, EV_DlogProgInfo::GetHandlerType());
        safecpy(SDR->hand_id,  EV_DlogProgInfo::GetPHID());
        safecpy(SDR->card_typ, EV_DlogProgInfo::GetCardType());
        safecpy(SDR->card_id,  EV_DlogProgInfo::GetCardId());
        safecpy(SDR->load_typ, EV_DlogProgInfo::GetLoadBrdType());
        safecpy(SDR->load_id,  EV_DlogProgInfo::GetLoadBrdId());
        safecpy(SDR->dib_typ,  EV_DlogProgInfo::GetDIBType());
        safecpy(SDR->cabl_typ, EV_DlogProgInfo::GetIfCableType());
        safecpy(SDR->cabl_id,  EV_DlogProgInfo::GetIfCableId());
        safecpy(SDR->cont_typ, EV_DlogProgInfo::GetContactorType());
        safecpy(SDR->cont_id,  EV_DlogProgInfo::GetContactorId());
        safecpy(SDR->lasr_typ, EV_DlogProgInfo::GetLaserType());
        safecpy(SDR->lasr_id,  EV_DlogProgInfo::GetLaserId());
        safecpy(SDR->extr_typ, EV_DlogProgInfo::GetExtEquipType());
        safecpy(SDR->extr_id,  EV_DlogProgInfo::GetExtEquipId());
        safecpy(SDR->dib_typ,  EV_DlogProgInfo::GetDIBType());

        temp = EV_DlogProgInfo::GetActiveLoadBoard();
        if (temp && *temp)
            strcpy(SDR->dib_id, temp);
        else
            strcpy(SDR->dib_id, "");

        SDR->rec_len  = 3
                        + (SDR->site_cnt * 1)     // site_cnt(k) * U*1
                        + strlen(SDR->hand_typ) + 1
                        + strlen(SDR->hand_id) + 1
                        + strlen(SDR->card_typ) + 1
                        + strlen(SDR->card_id) + 1
                        + strlen(SDR->load_typ) + 1
                        + strlen(SDR->load_id) + 1
                        + strlen(SDR->dib_typ) + 1
                        + strlen(SDR->dib_id) + 1
                        + strlen(SDR->cabl_typ) + 1
                        + strlen(SDR->cabl_id) + 1
                        + strlen(SDR->cont_typ) + 1
                        + strlen(SDR->cont_id) + 1
                        + strlen(SDR->lasr_typ) + 1
                        + strlen(SDR->lasr_id) + 1
                        + strlen(SDR->extr_typ) + 1
                        + strlen(SDR->extr_id) + 1;

        if (TR_DEBUG(GHOST, BIT_15, 0))
        {
            fprintf(stderr, "------ SDR Record ------\n");
            fprintf(stderr, "Head Num     : %i\n", SDR->head_num);
            fprintf(stderr, "Site Group   : %i\n", SDR->site_grp);
            fprintf(stderr, "Site Count   : %i\n", SDR->site_cnt);
            // fprintf(stderr, "Site Num     :");
            // for (int site_no = 1; site_no <= SDR->site_cnt; site_no++)
            // {
            //     fprintf(stderr, " %i", SDR->site_num[site_no-1]);
            // }
            // fprintf(stderr, "\n");
            fprintf(stderr, "Hand/Prb Type: %s\n", SDR->hand_typ);
            fprintf(stderr, "Hand/PrbID   : %s\n", SDR->hand_id);
            fprintf(stderr, "ProbeCard Typ: %s\n", SDR->card_typ);
            fprintf(stderr, "ProbeCardID  : %s\n", SDR->card_id);
            fprintf(stderr, "LoadBd Type  : %s\n", SDR->load_typ);
            fprintf(stderr, "LoadBdID     : %s\n", SDR->load_id);
            fprintf(stderr, "DIB Type     : %s\n", SDR->dib_typ);
            fprintf(stderr, "DIBID        : %s\n", SDR->dib_id);
            fprintf(stderr, "IntfCable Typ: %s\n", SDR->cabl_typ);
            fprintf(stderr, "IntfCableID  : %s\n", SDR->cabl_id);
            fprintf(stderr, "Contactor Typ: %s\n", SDR->cont_typ);
            fprintf(stderr, "ContactorID  : %s\n", SDR->cont_id);
            fprintf(stderr, "Laser Type   : %s\n", SDR->lasr_typ);
            fprintf(stderr, "LaserID      : %s\n", SDR->lasr_id);
            fprintf(stderr, "ExtraEquip   : %s\n", SDR->extr_typ);
            fprintf(stderr, "ExtraEquipID : %s\n", SDR->extr_id);
        }
        fmtr->write_SDR_record(fout);
    }
}


void STDF_generator::generate_WIR_record(FILE *fout, EV_DlogBase &dlog)
{
    if (fmtr->get_enabled(WIR_REC) && WaferSort)
    {
        WIR_record_t *WIR = fmtr->get_WIR();

        WIR->start_t = convert_time_gmt_to_local((u4_integer)dlog.GetTime());

        safecpy(WIR->wafer_id, EV_DlogProgInfo::GetWaferID());

        WIR->rec_len = 6+strlen(WIR->wafer_id)+1;

        if (TR_DEBUG(GHOST, BIT_15, 0))
        {
            fprintf(stderr, "------ WIR Record ------\n");
            fprintf(stderr, "Head Num     : %i\n", WIR->head_num);
            fprintf(stderr, "Site Group   : %i\n", WIR->site_grp);
            fprintf(stderr, "1st Device   : %i\n", WIR->start_t);
            fprintf(stderr, "Wafer ID     : %s\n", WIR->wafer_id);
        }

        fmtr->write_WIR_record(fout);
    }
}


void STDF_generator::generate_WRR_record(FILE *fout, EV_WaferDlog &dlog)
{
    if (fmtr->get_enabled(WRR_REC) && WaferSort)
    {
        WRR_record_t *WRR = fmtr->get_WRR();

        WRR->part_cnt = dlog.GetNumTested();
        WRR->good_cnt = dlog.GetNumPass();
        WRR->rtst_cnt = dlog.GetNumRetest();

        safecpy(WRR->wafer_id, EV_DlogProgInfo::GetWaferID());
        safecpy(WRR->fabwf_id, EV_DlogProgInfo::GetFabWaferId());
        safecpy(WRR->frame_id, EV_DlogProgInfo::GetFabWaferFrame());
        safecpy(WRR->mask_id,  EV_DlogProgInfo::GetWaferMask());
        safecpy(WRR->usr_desc, EV_DlogProgInfo::GetWaferUserDesc());

        // put active wafermap name in .exc_desc (vs. .usr_desc) since the
        // name is from the test program (vs. User-entered)
        const char *temp = EV_DlogProgInfo::GetActiveWaferMapName();
        if (temp && *temp)
            strcpy(WRR->exc_desc, temp);
        else
            strcpy(WRR->exc_desc, "");

        WRR->rec_len = 26
                       + strlen(WRR->wafer_id) + 1
                       + strlen(WRR->fabwf_id) + 1
                       + strlen(WRR->frame_id) + 1
                       + strlen(WRR->mask_id) + 1
                       + strlen(WRR->usr_desc) + 1
                       + strlen(WRR->exc_desc) + 1;

        if (TR_DEBUG(GHOST, BIT_15, 0))
        {
            fprintf(stderr, "------ WRR Record ------\n");
            fprintf(stderr, "Head Num     : %i\n", WRR->head_num);
            fprintf(stderr, "Site Group   : %i\n", WRR->site_grp);
            fprintf(stderr, "Last Device  : %i\n", WRR->finish_t);
            fprintf(stderr, "Parts Tested : %i\n", WRR->part_cnt);
            fprintf(stderr, "# Retested   : %i\n", WRR->rtst_cnt);
            fprintf(stderr, "# of Aborts  : %i\n", WRR->abrt_cnt);
            fprintf(stderr, "# of Good    : %i\n", WRR->good_cnt);
            fprintf(stderr, "# of FuncPart: %i\n", WRR->func_cnt);
            fprintf(stderr, "Wafer ID     : %s\n", WRR->wafer_id);
            fprintf(stderr, "FabWF ID     : %s\n", WRR->fabwf_id);
            fprintf(stderr, "Frame ID     : %s\n", WRR->frame_id);
            fprintf(stderr, "Mask ID      : %s\n", WRR->mask_id);
            fprintf(stderr, "Wfr DescriptU: %s\n", WRR->usr_desc);
            fprintf(stderr, "Wfr DescriptE: %s\n", WRR->exc_desc);
        }

        fmtr->write_WRR_record(fout);
    }
}


void STDF_generator::generate_WCR_record(FILE *fout)
{
    if (fmtr->get_enabled(WCR_REC) && WaferSort)
    {
        WCR_record_t *WCR = fmtr->get_WCR();

        BaseSymbol *wafermap = EV_CURTP->GetActiveWaferMap();
        if (wafermap != NULL)
        {
            // for reference, see 4gl_tools/wafermap_motif/enVisionInit.cxx
            EVO_WaferDescriptor *waferdescrptr = (EVO_WaferDescriptor*)wafermap;

            WCR->wafr_siz = waferdescrptr->GetDiamterExpr()->GetValue();
            WCR->die_ht   = waferdescrptr->GetDieYExpr()->GetValue();
            WCR->die_wid  = waferdescrptr->GetDieXExpr()->GetValue();

            // If units for Diameter, height (Y) and width (X) are all the
            // same, set wf_units to this unit
			enum { units_unknown = 0, units_inch = 1, units_cm = 2, units_mm = 3, units_mil = 4 };
			WCR->wf_units = units_unknown; // default to unknown
			const char* diam_units = waferdescrptr->GetDiamterExpr()->GetUnit();
            if (diam_units && *diam_units != '\0' &&
                strcmp(diam_units, EV_NS(waferdescrptr->GetDieYExpr()->GetUnit())) == 0 &&
                strcmp(diam_units, EV_NS(waferdescrptr->GetDieXExpr()->GetUnit())) == 0)
            {
                // STDF spec : 0-Unknown, 1-inches, 2-centimeters,
                //             3-millimeters, 4-mils
                // but enVision WaferDescriptor only supports [Inch|Meter]

                if (strcmp(diam_units, "Inch") == 0)
                {
                    WCR->wf_units = units_inch;
                }
                else if (strcmp(diam_units, "Meter") == 0)
                {
                    WCR->wf_units = units_mm;
                    // convert enVision dimensions (meter) to STDF (mm)
                    WCR->wafr_siz *= 1.0e3;
                    WCR->die_ht   *= 1.0e3;
                    WCR->die_wid  *= 1.0e3;
                }
            }

            switch (waferdescrptr->Orientation())
            {
              case Undefined_direction:
                WCR->wf_flat = ' ';
                break;
              case Left:
                WCR->wf_flat = 'L';
                break;
              case Right:
                WCR->wf_flat = 'R';
                break;
              case Top:
                WCR->wf_flat = 'U';
                break;
              case Bottom:
                WCR->wf_flat = 'D';
                break;
            }

            // XCoord1stDie()/YCoord1stDie() gives coordinate system
            // XPosition1stDie()/YPosition1stDie() gives 1st tested die
            // position on wafer
            WCR->center_x = waferdescrptr->XCoord1stDie();
            WCR->center_y = waferdescrptr->YCoord1stDie();

            switch (waferdescrptr->IncreasingXDirection())
            {
                // " "-Unknown, L-Left, R-Right
              case Undefined_direction:
                WCR->pos_x = ' ';
                break;
              case Left:
                WCR->pos_x = 'L';
                break;
              case Right:
                WCR->pos_x = 'R';
                break;
            }

            switch (waferdescrptr->IncreasingYDirection())
            {
                // " "-Unknown, U-Up, D-Down
              case Undefined_direction:
                WCR->pos_y = ' ';
                break;
              case Top:
                WCR->pos_y = 'U';
                break;
              case Bottom:
                WCR->pos_y = 'D';
                break;
            }
        }
        else
        {
            // Set default (Missing/Invalid) Data
            WCR->wafr_siz = 0;
            WCR->die_ht   = 0;
            WCR->die_wid  = 0;
            WCR->wf_units = 0;
            WCR->wf_flat  = ' ';
            WCR->center_x = -32768;
            WCR->center_y = -32768;
            WCR->pos_x    = ' ';
            WCR->pos_y    = ' ';
        }

        WCR->rec_len = 20;

        if (TR_DEBUG(GHOST, BIT_15, 0))
        {
            fprintf(stderr, "------ WCR Record ------\n");
            fprintf(stderr, "Wafer Size   : %-10.2f\n", WCR->wafr_siz);
            fprintf(stderr, "Die Height   : %-10.2f\n", WCR->die_ht);
            fprintf(stderr, "Die Width    : %-10.2f\n", WCR->die_wid);
            fprintf(stderr, "Wafer Units  : %i\n", WCR->wf_units);
            fprintf(stderr, "Wafer Flat   : %c\n", WCR->wf_flat);
            fprintf(stderr, "XCoord-Center: %i\n", WCR->center_x);
            fprintf(stderr, "YCoord-Center: %i\n", WCR->center_y);
            fprintf(stderr, "PositiveXDir : %c\n", WCR->pos_x);
            fprintf(stderr, "PositiveYDir : %c\n", WCR->pos_y);
        }

        fmtr->write_WCR_record(fout);
    }
}


void STDF_generator::generate_PIR_record(FILE *fout, EV_DlogBase &dlog)
{
    PIR_record_t *PIR = fmtr->get_PIR();
    ev_SiteNumber site;

    //    ev_SiteInfo &SelectedSites = EV_DlogProgInfo::GetSelectedSites();
    //    ev_SiteIterator nSites (&SelectedSites);
    const ev_SiteInfo &SelectedSites = dlog.GetDLogSiteInfo();
    ev_SiteIterator nSites (SelectedSites);
    for (site = nSites.Start(); !nSites.Done(); site = nSites.Next())
    {
        NumTestsExecuted[site] = 0;
    }

    if (fmtr->get_enabled(PIR_REC))
    {
        for (site = nSites.Start(); !nSites.Done(); site = nSites.Next())
        {
            PIR->site_num = site;
            PIR->rec_len  = sizeof(PIR_record_t)-4;

            if (TR_DEBUG(GHOST, BIT_15, 0))
            {
                fprintf(stderr, "------ PIR Record ------\n");
                fprintf(stderr, "Head Num     : %i\n", PIR->head_num);
                fprintf(stderr, "Site Num     : %i\n", PIR->site_num);
            }

            fmtr->write_PIR_record(fout);
        }
    }
}


void STDF_generator::generate_PRR_record(FILE *fout, EV_EndOfTestDlog& dlog)
{
    PRR_record_t *PRR = fmtr->get_PRR();
    char part_flag_field = 0;
    u4_integer max_exec_time=0, exec_time;

    FirstRun = FALSE;

    const ev_SiteInfo &SelectedSites = dlog.GetDLogSiteInfo();

    ev_SiteIterator nSites (SelectedSites);
    if (datalog_control().prr_testt_perpart_disabled())
    {
        for (ev_SiteNumber site = nSites.Start();
             !nSites.Done();
             site = nSites.Next())
        {
            exec_time = (u4_integer)(dlog.GetTestTime(site) * 1000);
            if (exec_time > max_exec_time)
                max_exec_time=exec_time;
        }
        nSites.Reset();
    }

    for (ev_SiteNumber site = nSites.Start();
         !nSites.Done();
         site = nSites.Next())
    {
        if (fmtr->get_enabled(PRR_REC))
        {
            PRR->site_num = site;
            part_flag_field = 0;

            // GetResult: 1 = PASS, 0 = FAIL.
            // Bit 3 = 0 if part passed, 1 if part failed.
            part_flag_field |= ((dlog.GetResult(site) ? 0:1) << 3);

            // Bit 0 = 1 if this part was retested...
            part_flag_field |= (EV_DlogProgInfo::GetRunMode() == EV_TP_RETEST) ? 1 : 0;

            PRR->part_flg = part_flag_field;

            const char * part_text = dlog.GetPartText(site);
            if (part_text != NULL)
                strncpy(PRR->part_txt,part_text,sizeof(PRR->part_txt));

            PRR->num_test = NumTestsExecuted[site];

            PRR->hard_bin = (dlog.GetHardBinNumber(site) >= 0)
                            ? dlog.GetHardBinNumber(site)
                            : 0;  // No STDF-defined default for HW bin
            PRR->soft_bin = (dlog.GetSoftBinNumber(site) >= 0)
                            ? dlog.GetSoftBinNumber(site)
                            : NOSWBIN;

            // Only one pair of X/Y coordinates are available. For multi-site
            // applications, sites 2..n, will contain the same X/Y coordinates
            // as site 1. STDF data processing must use the X/Y coordinates of
            // site 1 and the site number, to calculate the X/Y coordinates of
            // sites 2..n.

            // missing value: -32768, legal values: -32767..32767
            PRR->x_coord = dlog.GetWaferXCoord(site);
            PRR->y_coord = dlog.GetWaferYCoord(site);

            // elapsed time (test time)
            PRR->test_t = datalog_control().prr_testt_perpart_disabled() ? max_exec_time : (u4_integer)(dlog.GetTestTime(site) * 1000);

            sprintf(PRR->part_id, "%d", dlog.GetSerialNumber(site));

            PRR->rec_len = 17
                           + strlen(PRR->part_id) + 1
                           + strlen(PRR->part_txt) + 1
                           + strlen(PRR->part_fix) + 1;

            if (TR_DEBUG(GHOST, BIT_15, 0))
            {
                fprintf(stderr, "------ PRR Record ------\n");
                fprintf(stderr, "Head Num     : %i\n", PRR->head_num);
                fprintf(stderr, "Site Num     : %i\n", PRR->site_num);
                fprintf(stderr, "Part InfoFlag: 0x%02x\n", PRR->part_flg);
                fprintf(stderr, "Num of Tests : %i\n", PRR->num_test);
                fprintf(stderr, "Hdwr Bin     : %i\n", PRR->hard_bin);
                fprintf(stderr, "Sfwr Bin     : %i\n", PRR->soft_bin);
                fprintf(stderr, "X Coord      : %i\n", PRR->x_coord);
                fprintf(stderr, "Y Coord      : %i\n", PRR->y_coord);
                fprintf(stderr, "Test Time    : %imS\n", PRR->test_t);
                fprintf(stderr, "Part ID      : %s\n", PRR->part_id);
                fprintf(stderr, "Part Descrpt : %s\n", PRR->part_txt);
                fprintf(stderr, "Part RprInfo : %s\n", PRR->part_fix);
            }

            fmtr->write_PRR_record(fout);
        }

        // Update lot and wafer finish time...
        (fmtr->get_MRR())->finish_t = convert_time_gmt_to_local((u4_integer)dlog.GetTime());
        if(WaferSort)
          (fmtr->get_WRR())->finish_t = convert_time_gmt_to_local((u4_integer)dlog.GetTime());
    }
}

void STDF_generator::generate_TSR_record(FILE *fout, bool is_partial)
{
    if (fmtr->get_enabled(TSR_REC))
    {
        struct TestSummaryData *entry = NULL;
        TestSummaryTable *TSR_table = DlogTestInfo::GetSummaryTable();
	boolean final_fails_only = (is_partial) ? FALSE : datalog_control().final_summary_fails_only();
  	boolean final_show_red = (is_partial) ? FALSE : datalog_control().final_summary_show_redundant();
	bool fails_only = (is_partial || final_fails_only) ? true : false;

        if (entry = TSR_table->iterate())
        {
            // for sorting data in binary tree...
            void *root = NULL;

            // Set global pointers so they can be accessed by write_one_TSR_record().
            // (twalk() won't allow write_one_TSR_record() to take nonstandard args)
            TSR_fout = fout;
            TSR_fmtr = fmtr;
            TSR_by_site = (datalog_control().summary_by_site()) ? 1 : 0; // SPR:108216/108986
            if (is_partial || final_fails_only)
                TSR_by_site |= 0x10000;
            if (is_partial || final_show_red)
                TSR_by_site |= 0x20000;

            while (entry != NULL)
            {
                if (!entry->getValidRecord()
                    || ((TSR_record_ptr = entry->getRecord()) == NULL)
                    || (fails_only && (entry -> getRecord() != NULL) && (entry -> getRecord() -> fail_cnt == 0)))
                {
                    entry = TSR_table->next();
                    continue;
                }

                TSR_record_ptr->rec_len  = 40
                                           + strlen(TSR_record_ptr->test_nam) + 1
                                           + strlen(TSR_record_ptr->seq_name) + 1
                                           + strlen(TSR_record_ptr->test_lbl) + 1;

                // Add the current TSR record to the binary tree for sorting...
                (void) tsearch(entry, &root,
                               (TSR_by_site & 1) ? compare_TSR_records_by_site
                               : compare_TSR_records);

                entry = TSR_table->next();
            }

            // Now output the sorted records...
            twalk(root, write_one_TSR_record);

            free(root);
        }
    }
}


void STDF_generator::generate_one_PTR_record(FILE *fout, EV_DlogParamBase& dlog,
                                             const char *units,
                                             PTR_record_t *PTR)
{
    EV_DATALOG_ENUM event = dlog.GetEvent();

    double noval = (event == EV_INT_DLOG) ? TR_NO_INT : TR_NO_FLOAT;
    double TestResult = dlog.GetValue(0, PTR->site_num);

    StoreDataPTR *found_TestData = NULL;  //rb20100202
    PTR_redundant_t *PTR_redundant_ptr = NULL; //rb20100202
    boolean enable_ptr_compress = FALSE; //rb20100202
    boolean ptr_found = FALSE; //rb20100202
    char key[16] = ""; //rb20100202
    u4_integer TestNum = PTR->test_num; //rb20100202
    
    boolean fails_only = (dlog.GetDlogFilterBits(dlog.GetDlogFormatIndex())
                          & EV_DLOG_NO_ENGR);
    // Skip this site if we're doing FAILS ONLY and this site passed...
    if (fails_only && (dlog.GetResult(PTR->site_num) == TRUE))
        return;

    // LTXun22099 - We need to store the condition of the fails_only flag into the MPR
    // record so it can be used for ASCII formatting later (enVision_ASCII, stlist). There
    // are no user defined flags in the MPR spec so we are using a bit of a hack in that
    // we don't use the lo_spec field in our approach and mark it as invalid in the opt_flag
    // field meaning that no generic reader should be looking at that field. So I'm putting
    // a binary one into the lo_spec field (which is a float) if the fails_only flag is true, 
    // zero if not. This way all the measurements continue to go into the record (reducing the 
    // risk of this change) yet our formatting routines will show the correct thing. Filtering 
    // the fail only data at the input here will break the multicolumn formatter down stream 
    // so if you decide to filter the data out of the file, you will need to deal with that. .MED.
    *((int *)&(PTR -> lo_spec)) = fails_only ? 1 : 0;

    ptr_found = TRUE;
    PTR_redundant_ptr = found_TestData->getRecord();

    boolean units_match = FALSE; // if units in blank then system send NULL address
    // use this code to prevent seg fault in case of NULL units
    if (units == NULL) {
        if ( strcmp(PTR_redundant_ptr->units, "") == 0 )
            units_match = TRUE;
        } 
        else {
            if ( strcmp(PTR_redundant_ptr->units, units) == 0 )
                units_match = TRUE;
	}
        if ((strcmp(PTR_redundant_ptr->test_txt, PTR->test_txt) == 0) &&
             PTR_redundant_ptr->min == dlog.GetMin(PTR->site_num) &&
             PTR_redundant_ptr->max == dlog.GetMax(PTR->site_num) &&
             units_match ) 
        {
            enable_ptr_compress = TRUE;
        }
    }
    

    double multiplier = 1.0;
    

    if (!enable_ptr_compress) //rb20100202
    {
	if(event == EV_INT_DLOG || event == EV_FLOAT_DLOG)
	{
	    boolean autoscale = FALSE;
	    boolean special_units = FALSE;

	    special_units = ScaleValueForSpecialUnits(multiplier,
						      units, 
						      PTR->units);
	    if(special_units)
		TestResult = TestResult * multiplier;
        
	    PTR->res_scal = GetScaleFromUnits(TestResult,
					      special_units ? PTR->units : units,
					      PTR->units,
					      autoscale,
					      (event == EV_INT_DLOG));
	    set_record_limits(FALSE,
			      dlog.GetMin(PTR->site_num),
			      dlog.GetMax(PTR->site_num),
			      autoscale, 
			      special_units, 
			      multiplier);
	}
	else
	{
	    strcpy(PTR->units, units);
	    PTR->res_scal = GetScale(TestResult);
	    set_record_limits(FALSE,
			      dlog.GetMin(PTR->site_num),
			      dlog.GetMax(PTR->site_num));
	}

       // Apply 1st PTR setup to next one... 
       safecpy(PTR->units, PTR_redundant_ptr->dlog_units);
       PTR->res_scal = PTR_redundant_ptr->res_scal;
       PTR->llm_scal = PTR_redundant_ptr->llm_scal;
       PTR->hlm_scal = PTR_redundant_ptr->hlm_scal;
       PTR->lo_limit = PTR_redundant_ptr->lo_limit;
       PTR->hi_limit = PTR_redundant_ptr->hi_limit;
       PTR->opt_flag = PTR_redundant_ptr->opt_flag;
	  
       TestResult = TestResult * PTR_redundant_ptr->multiplier;
    }

    int test_flag_field = 0;
    test_flag_field = (test_flag_field
                       | ((dlog.GetResult(PTR->site_num) ? 0 : 1) << 7));

    int parm_flag_field = 0;
    // 'Pass' if result == lo_limit or result == hi_limit
    parm_flag_field += (MEAS_EQ_LO_LIMIT + MEAS_EQ_HI_LIMIT);

    if (TestResult == noval)
    {
        test_flag_field |= RESULT_INVALID;
        test_flag_field |= NO_PASS_FAIL;
    }
    else
    {
        if (TestResult < PTR->lo_limit)
            parm_flag_field |= MEAS_LT_LO_LIMIT;
        if (TestResult > PTR->hi_limit)
            parm_flag_field |= MEAS_GT_HI_LIMIT;
    }

    PTR->test_flg = test_flag_field;
    PTR->parm_flg = parm_flag_field;

    PTR->result = TestResult;

    if (!enable_ptr_compress) //rb20100202
    {
	PTR->rec_len  = 32 + strlen(PTR->test_txt) + 1
	    + strlen(PTR->alarm_id) + 1
	    + strlen(PTR->units) + 1
	    + strlen(PTR->c_resfmt) + 1
	    + strlen(PTR->c_llmfmt) + 1
	    + strlen(PTR->c_hlmfmt) + 1;

    } else {
        PTR->rec_len  = 12 + strlen(PTR->test_txt) + 1
	                   + strlen(PTR->alarm_id) + 1; // Default size when every optional fields are discarded
    }

    if (TR_DEBUG(GHOST, BIT_15, 0))
        dump_PTR_record(PTR);

    fmtr->write_PTR_record(fout);

    NumTestsExecuted[PTR->site_num]++;
}



void STDF_generator::generate_PTR_record(FILE *fout, EV_DlogParamBase& dlog,
                                         const char *test, const char *units)
{
    if (fmtr->get_enabled(PTR_REC))
    {
        PTR_record_t *PTR = fmtr->get_PTR();
        EV_DATALOG_ENUM event = dlog.GetEvent();

        PTR->test_num = TestIDNumber(dlog.GetTestId());

        PTR->opt_flag = 0 | PTR_RESERVED_BIT_1
                        | NO_LO_SPEC_LIMIT | NO_HI_SPEC_LIMIT;


        // Non-site specific record data
        int32 pin_def = dlog.GetPinDef();

        // We use the DlogTestInfo function to formulate the test name so we can be sure it
        // agrees with the name assigned to the corresponding TSR...
        safecpy(PTR->test_txt, DlogTestInfo::GetCurrentTestDescription(test, TRUE, pin_def));

        if (event == EV_INT_DLOG)
        {
            strcpy(PTR->c_resfmt, DFLT_INT_FORMAT);
            strcpy(PTR->c_llmfmt, DFLT_INT_FORMAT);
            strcpy(PTR->c_hlmfmt, DFLT_INT_FORMAT);
        }
        else
        {
            strcpy(PTR->c_resfmt, DFLT_FLT_FORMAT);
            strcpy(PTR->c_llmfmt, DFLT_FLT_FORMAT);
            strcpy(PTR->c_hlmfmt, DFLT_FLT_FORMAT);
        }

        PTR->site_num = dlog.GetDLogSiteNum();

        if (PTR->site_num == ev_AllSites)
        {
            ev_SiteIterator Iter(dlog.GetDLogSiteInfo());
            for (PTR->site_num = Iter.Start();
                 Iter.Done() == FALSE;
                 PTR->site_num = Iter.Next())
            {
                generate_one_PTR_record(fout, dlog, units, PTR);
            }
        }
        else
        {
            generate_one_PTR_record(fout, dlog, units, PTR);
        }

        if(FirstRun && !DuplicateIds && DlogTestInfo::GetDuplicateIds())
        {
            DuplicateIds = TRUE;
            IssueDuplicateIdWarning = TRUE;
        }
    }
}


void STDF_generator::generate_one_MPR_record(FILE *fout, EV_DlogParamBase& dlog,
                                             const char *units,
                                             MPR_record_t *MPR)
{
    EV_DATALOG_ENUM event = dlog.GetEvent();

    int rtn_stat_bytes = 0;
    char   MPR_stat;
    float  MPR_rslt;
    short  MPR_indx;
    boolean special_units = FALSE;
    double multiplier = 1.0;
    double TestResult = 0.0;

    boolean fails_only = (dlog.GetDlogFilterBits(dlog.GetDlogFormatIndex())
                          & EV_DLOG_NO_ENGR);

    // Skip this site if we're doing FAILS ONLY and this site passed...
    if (fails_only && (dlog.GetResult(MPR->site_num) == TRUE))
        return;

    fmtr->MPR_clear_results();

    // LTXun22099 - We need to store the condition of the fails_only flag into the MPR
    // record so it can be used for ASCII formatting later (enVision_ASCII, stlist). There
    // are no user defined flags in the MPR spec so we are using a bit of a hack in that
    // we don't use the lo_spec field in our approach and mark it as invalid in the opt_flag
    // field meaning that no generic reader should be looking at that field. So I'm putting
    // a binary one into the lo_spec field (which is a float) if the fails_only flag is true, 
    // zero if not. This way all the measurements continue to go into the record (reducing the 
    // risk of this change) yet our formatting routines will show the correct thing. Filtering 
    // the fail only data at the input here will break the multicolumn formatter down stream 
    // so if you decide to filter the data out of the file, you will need to deal with that. .MED.
    *((int *)&(MPR -> lo_spec)) = fails_only ? 1 : 0;

    if (event == EV_FLOAT_DLOG || event == EV_INT_DLOG)
    {
        boolean autoscale = FALSE;

        TestResult = dlog.GetValue(0, MPR->site_num);        
        special_units = ScaleValueForSpecialUnits(multiplier,
                                                  units, 
                                                  MPR->units);

        if(special_units)
          TestResult = TestResult * multiplier;

        // get res_scal from first returned value
        MPR->res_scal = GetScaleFromUnits(TestResult,
                                          special_units ? MPR->units : units,
                                          MPR->units,
                                          autoscale,
                                          (event == EV_INT_DLOG));
        set_record_limits(TRUE,
                          dlog.GetMin(MPR->site_num),
                          dlog.GetMax(MPR->site_num),
                          autoscale,
                          special_units,
                          multiplier);
    }
    else
    {
        // get scale from first returned value...
        MPR->res_scal = GetScale(dlog.GetValue(0, MPR->site_num));
        strcpy(MPR->units, units);
        set_record_limits(TRUE,
                          dlog.GetMin(MPR->site_num),
                          dlog.GetMax(MPR->site_num));
    }

    int test_flag_field = 0;
    test_flag_field = (test_flag_field
                       | ((dlog.GetResult(MPR->site_num) ? 0:1) << 7));
    MPR->test_flg = test_flag_field;

    int  PinIndex = 0, StatIndex = 0;
    int  FailStat = 0;
    int  PassStat = 0x2;
    int  Result = 0;
    for (PinIndex = 0; PinIndex < MPR->rtn_icnt; PinIndex++)
    {
        StatIndex = PinIndex / 2;
        if (dlog.GetValue(PinIndex, MPR->site_num) < MPR->lo_limit)
            FailStat = 0x5;
        if (dlog.GetValue(PinIndex, MPR->site_num) > MPR->hi_limit)
            FailStat = 0x6;

        if (event == EV_FLOAT_DLOG || event == EV_INT_DLOG)
            Result = dlog.GetMultiResult(PinIndex, MPR->site_num);
        else
            Result = dlog.GetAttr(PinIndex, MPR->site_num);

        if (PinIndex % 2 == 0)
        {
            MPR_stat = Result ? PassStat : FailStat;
        }
        else
        {
            MPR_stat = fmtr->MPR_get_stat(StatIndex)
                       | ((Result ? PassStat : FailStat)
                          << 4);
        }

        // HACK - If pin index for this site is invalid, get the index for
        // site 1...
        if ((*PMRIndexLUT)[dlog.GetPins(PinIndex)][MPR->site_num] > 0)
            MPR_indx = (*PMRIndexLUT)[dlog.GetPins(PinIndex)][MPR->site_num];
        else
            MPR_indx = (*PMRIndexLUT)[dlog.GetPins(PinIndex)][1];

        TestResult = dlog.GetValue(PinIndex, MPR->site_num);
        MPR_rslt = special_units ? (TestResult * multiplier) : TestResult;

        fmtr->MPR_add_stat(StatIndex, MPR_stat);
        fmtr->MPR_add_rslt(PinIndex, MPR_rslt);
        fmtr->MPR_add_indx(PinIndex, MPR_indx);
    }

    rtn_stat_bytes = (MPR->rtn_icnt % 2 == 0)
                     ? (MPR->rtn_icnt/2)
                     : (MPR->rtn_icnt/2 + 1);

    MPR->rec_len = 40
                   + (rtn_stat_bytes)
                   + (MPR->rslt_cnt*4)
                   + (MPR->rtn_icnt*2)
                   + strlen(MPR->test_txt) + 1
                   + strlen(MPR->alarm_id) + 1
                   + strlen(MPR->units) + 1
                   + strlen(MPR->units_in) + 1
                   + strlen(MPR->c_resfmt) + 1
                   + strlen(MPR->c_llmfmt) + 1
                   + strlen(MPR->c_hlmfmt) + 1;

    if (TR_DEBUG(GHOST, BIT_15, 0))
        dump_MPR_record(MPR);

    fmtr->write_MPR_record(fout);

    NumTestsExecuted[MPR->site_num]++;
}


void STDF_generator::generate_MPR_record(FILE *fout, EV_DlogParamBase& dlog,
                                         const char *test, const char *units)
{
    if (fmtr->get_enabled(MPR_REC))
    {
        MPR_record_t *MPR = fmtr->get_MPR();
        EV_DATALOG_ENUM event = dlog.GetEvent();

        MPR->test_num = TestIDNumber(dlog.GetTestId());

        safecpy(MPR->test_txt, DlogTestInfo::GetCurrentTestDescription(test));

        MPR->opt_flag = 0 | PTR_RESERVED_BIT_1
                        | NO_LO_SPEC_LIMIT | NO_HI_SPEC_LIMIT;

        int parm_flag_field = 0;
        // 'Pass' if result == lo_limit or result == hi_limit...
        parm_flag_field += (MEAS_EQ_LO_LIMIT + MEAS_EQ_HI_LIMIT);
        MPR->parm_flg = parm_flag_field;

        MPR->rtn_icnt = dlog.GetResultSize();
        MPR->rslt_cnt = dlog.GetResultSize();


        MPR->start_in = 0;
        MPR->incr_in  = 0;

        strcpy(MPR->units_in, "");

        if (event == EV_INT_DLOG)
        {
            strcpy(MPR->c_resfmt, DFLT_INT_FORMAT);
            strcpy(MPR->c_llmfmt, DFLT_INT_FORMAT);
            strcpy(MPR->c_hlmfmt, DFLT_INT_FORMAT);
        }
        else
        {
            strcpy(MPR->c_resfmt, DFLT_FLT_FORMAT);
            strcpy(MPR->c_llmfmt, DFLT_FLT_FORMAT);
            strcpy(MPR->c_hlmfmt, DFLT_FLT_FORMAT);
        }

        MPR->site_num = dlog.GetDLogSiteNum();

        if (MPR->site_num == ev_AllSites)
        {
            ev_SiteIterator Iter(dlog.GetDLogSiteInfo());
            for (MPR->site_num = Iter.Start();
                 Iter.Done() == FALSE;
                 MPR->site_num = Iter.Next())
            {
                generate_one_MPR_record(fout, dlog, units, MPR);
            }
        }
        else
        {
            generate_one_MPR_record(fout, dlog, units, MPR);
        }

        if(FirstRun && !DuplicateIds && DlogTestInfo::GetDuplicateIds())
        {
            DuplicateIds = TRUE;
            IssueDuplicateIdWarning = TRUE;
        }
    }
}

void STDF_generator::generate_PSR_record(FILE *fout, FTR_record_t *FTR,
                                         char *data_a, char *data_b)
{
    if (fmtr->get_enabled(PSR_REC))
    {
        int pin_count = 0;
        const char *temp;

        PSR_record_t *PSR = fmtr->get_PSR();
        PSR->test_num = FTR->test_num;
        PSR->site_num = FTR->site_num;

        temp = data_a;
        if (temp && strlen(temp))
        {
            pin_count = strlen(temp);
            PSR->data_a = new char[pin_count + 1];
            strcpy (PSR->data_a, temp);

            PSR->pin_cnt = pin_count;
            PSR->datA_cnt = (pin_count / MAX_CN_LEN);
            if (pin_count % MAX_CN_LEN)
                (PSR->datA_cnt)++;
        }
        else
        {
            PSR->data_a = NULL;
            PSR->datA_cnt = 0;
            PSR->pin_cnt = 0;
        }

        temp = data_b;
        if (temp && strlen(temp))
        {
            pin_count = strlen(temp);
            PSR->data_b = new char[pin_count + 1];
            strcpy (PSR->data_b, temp);

            PSR->datB_cnt = (pin_count / MAX_CN_LEN);
            if (pin_count % MAX_CN_LEN)
                (PSR->datB_cnt)++;

            if (PSR->pin_cnt <= 0)
                PSR->pin_cnt = pin_count;
        }
        else
        {
            PSR->data_b = NULL;
            PSR->datB_cnt = 0;
        }

        PSR->fld_cnt = 15 + PSR->datA_cnt + PSR->datB_cnt;

        PSR->rec_len
            = 16                                       // Total data space for fixed-length fields
            + PSR->fld_cnt                             // + one byte per field for data type code
            + LTX_FLAG_LEN + 1                         // + length of test_flg field (incl. length byte)
            + PSR->datA_cnt                            // + one length byte for each data_a field
            + (PSR->data_a ? strlen(PSR->data_a) : 0)  // + total length for all of data_a
            + PSR->datB_cnt                            // + one length byte for each data_b field
            + (PSR->data_b ? strlen(PSR->data_b) : 0)  // + total length for all of data_b
            + strlen(PSR->prog_txt) + 1                // + length of prog_text (incl. length byte)
            + strlen(PSR->rslt_txt) + 1;               // + length of rslt_text (incl. length byte)

        if (PSR->pin_cnt)
            fmtr->write_PSR_record(fout);

        if (TR_DEBUG(GHOST, BIT_15, 0))
        {
            fprintf(stderr, "------ PSR Record ------\n");
            fprintf(stderr, "LTX Type     : %i\n", PSR->ltx_typ);
            fprintf(stderr, "LTX Subtype  : %i\n", PSR->ltx_sub);
            fprintf(stderr, "Test Num     : %i\n", PSR->test_num);
            fprintf(stderr, "Head Num     : %i\n", PSR->head_num);
            fprintf(stderr, "Site Num     : %i\n", PSR->site_num);
            fprintf(stderr, "Test Flags   : 0x");
            for (int i = 0; i < LTX_FLAG_LEN; i++)
                fprintf(stderr, "%02x", PSR->test_flg[i]);
            fprintf(stderr, "\n");
            fprintf(stderr, "Pin Count    : %i\n", PSR->pin_cnt);
            fprintf(stderr, "DataA Count  : %i\n", PSR->datA_cnt);
            fprintf(stderr, "DataB Count  : %i\n", PSR->datB_cnt);
            fprintf(stderr, "DataA        : %s\n", EV_NS(PSR->data_a));
            fprintf(stderr, "DataB        : %s\n", EV_NS(PSR->data_b));
            fprintf(stderr, "Prog Text    : %s\n", PSR->prog_txt);
            fprintf(stderr, "Result Text  : %s\n", PSR->rslt_txt);
        }
    }
}


void STDF_generator::generate_FSR_records(FILE *fout, EV_DlogFuncBase& dlog, int num_segments,
                                          int *seg_offsets, int *seg_pin_counts)
{
    int dlogged_segments = 0;
    int seg;

    for (seg = 0; seg < num_segments; seg++)
    {
        // If the Dlog All Segments switch is off, we only dlog the first segment and any
        // failing segments...
        if ((EV_DlogProgInfo::GetDlogAllSegmentInfo() == FALSE)
            && ((seg > 0) && (get_segment_status(dlog, seg) == TRUE)))
            continue;

        FSR_record_t *FSR = fmtr->add_FSR_record();
        safecpy(FSR->seg_name, dlog.GetSegmentName(seg));
        FSR->seg_num = seg;
        FSR->pin_off = seg_offsets[seg];
        FSR->pin_cnt = seg_pin_counts[seg];
        safecpy(FSR->cpm_addr, dlog.GetCpmAddr(seg));
        safecpy(FSR->dpm_addr, dlog.GetDpmAddr(seg));
        safecpy(FSR->cpm_evoa, dlog.GetCpmEVOAddr(seg));
        safecpy(FSR->dpm_evoa, dlog.GetDpmEVOAddr(seg));
        FSR->cycl_cnt = dlog.GetCount(seg);
        FSR->inhb_cnt = dlog.GetInhibitCount(seg);

        FSR->fld_cnt = 26;

        FSR->rec_len
            = 26                                       // Total data space for fixed-length fields (incl FLD_CNT)
            + FSR->fld_cnt                             // + one byte per field for data type code
            + LTX_FLAG_LEN + 1                         // + length of test_flg field (incl. length byte)
            + strlen(FSR->seg_name) + 1                // + length of variable length fields (incl. length byte)...
            + strlen(FSR->cpm_addr) + 1                // + length of variable length fields (incl. length byte)...
            + strlen(FSR->dpm_addr) + 1
            + strlen(FSR->cpm_evoa) + 1
            + strlen(FSR->dpm_evoa) + 1
            + strlen(FSR->prog_txt) + 1
            + strlen(FSR->rslt_txt) + 1;

        dlogged_segments++;
    }
    // Update FSR fields with data from FTR struct and calculate segment pin counts...
    fmtr->update_FSR_data();

    // Now we can actually output the FSRs...
    for (seg = 0; seg < dlogged_segments; seg++)
        fmtr->write_FSR_record(fout, seg);
}


// Strip down pin arrays used to build FTR record to eliminate passing pins...
int STDF_generator::filter_FTR_fails(int32 **pins, char **dataA_ptr, char **dataB_ptr,
                                     int **offset_ptr, int **pin_count_ptr,
                                     int total_pin_count, int num_segments)
{
    int i = 0;
    int seg = 0;
    int total_fail_pins = 0;
    int segment_fail_pins = 0;
    int32 *pinlist = *pins;

    int *fail_pin_index = new int[total_pin_count];
    char *dataA = (dataA_ptr ? *dataA_ptr : NULL);
    char *dataB = (dataB_ptr ? *dataB_ptr : NULL);
    int *offsets = (offset_ptr ? *offset_ptr : NULL);
    int *pin_counts = (pin_count_ptr ? *pin_count_ptr : NULL);

    boolean dataA_valid = (dataA && strlen(dataA) >= total_pin_count);
    boolean dataB_valid = (dataB && strlen(dataB) >= total_pin_count);

    boolean FailFound = FALSE;

    if (!dataA_valid && !dataB_valid)
        return total_pin_count;

    if (offsets == NULL || pin_counts == NULL)
    {
        // No segment data - just go through the data strings and collect the failing pins...
        for (i = 0; i < total_pin_count; i++)
        {
            if ((dataA_valid && get_pin_status(dataA[i]) == FALSE)
                || (dataB_valid && get_pin_status(dataB[i]) == FALSE))
            {
                fail_pin_index[total_fail_pins] = i;
                total_fail_pins++;
            }
        }
    }
    else
    {
        for (seg = 0; seg < num_segments; seg++)
        {
            int new_offset = total_fail_pins;

            segment_fail_pins = 0;
            for (i = offsets[seg]; i < (offsets[seg] + pin_counts[seg]); i++)
            {
                if ((dataA_valid && get_pin_status(dataA[i]) == FALSE)
                    || (dataB_valid && get_pin_status(dataB[i]) == FALSE))
                {
                    fail_pin_index[total_fail_pins] = i;
                    total_fail_pins++;
                    segment_fail_pins++;
                }
            }
            offsets[seg] = new_offset;
            pin_counts[seg] = segment_fail_pins;
        }

    }

    // If all pins failed, the input arrays don't need to be reduced and we're done,
    // otherwise we need to copy just the failing pin info back into the appropriate
    // arrays...
    if (total_fail_pins < total_pin_count)
    {
        for (i = 0; i < total_fail_pins; i++)
        {
            pinlist[i] = pinlist[fail_pin_index[i]];

            if (dataA_valid)
                dataA[i] = dataA[fail_pin_index[i]];

            if (dataB_valid)
                dataB[i] = dataB[fail_pin_index[i]];
        }

        if (dataA_valid)
            dataA[total_fail_pins] = '\0';

        if (dataB_valid)
            dataB[total_fail_pins] = '\0';
    }

    delete [] fail_pin_index;

    return total_fail_pins;
}

void STDF_generator::generate_one_FTR_record(FILE *fout, EV_DlogFuncBase& dlog,
                                             const char *test, FTR_record_t *FTR)
{
    int PinIndex, StatIndex;
    int FailPinIndex, FailPinBit;
    int rtn_stat_bytes = 0;
    int pgm_stat_bytes = 0;
    int pmr_pincount = fmtr->PMR_return_max_index();
    int pmr_bitfield_bytes = 0;
    char rtn_stat;
    char FTR_rtn_stat;
    short FTR_rtn_indx;

    int test_flag_field = 0;

    int fail_type = dlog.GetFailType();
    char fail_char = 'U';
    int pin_count = dlog.GetResultSize();

    int32 *pins = new int32[pin_count];
    char *fail_logA = NULL;
    char *fail_logB = NULL;
    int num_segments = dlog.GetNumSegments();
    int seg = 0;
    int *seg_offsets = NULL;
    int *seg_pin_counts = NULL;


    memcpy(pins, dlog.GetPins(), pin_count * sizeof(int32));

    if (dlog.GetDataA() && strlen(dlog.GetDataA()))
    {
        fail_logA = new char[pin_count + 1];
        strncpy(fail_logA, dlog.GetDataA(), pin_count);
        fail_logA[pin_count] = '\0';
    }
    if (dlog.GetDataB() && strlen(dlog.GetDataB()))
    {
        fail_logB = new char[pin_count + 1];
        strncpy(fail_logB, dlog.GetDataB(), pin_count);
        fail_logB[pin_count] = '\0';
    }

    seg_offsets = new int[num_segments];
    seg_pin_counts = new int[num_segments];

    if (num_segments == 1)
    {
        seg_offsets[0] = 0;
        seg_pin_counts[0] = pin_count;
    }
    else
    {
        for (seg = 0; seg < num_segments; seg++)
        {
            seg_offsets[seg] = dlog.GetSegmentPinOffset(seg);
            seg_pin_counts[seg] = dlog.GetSegmentPinCount(seg);
        }
    }

    boolean fails_only = (dlog.GetDlogFilterBits(dlog.GetDlogFormatIndex())
                          & EV_DLOG_NO_ENGR);

    // If we're dlogging FAILS ONLY...
    //    ...if this site PASSED - skip it entirely.
    //    ...if this site FAILED - remove passing pins from pin info arrays
    if (fails_only)
    {
        if(dlog.GetResult(FTR->site_num) == TRUE)
        {
            return;
        }
        else
        {
            FTR->rtn_icnt = filter_FTR_fails(&pins, &fail_logA, &fail_logB,
                                             &seg_offsets, &seg_pin_counts,
                                             pin_count, num_segments);
        }
    }

    int dataA_len = fail_logA ? strlen(fail_logA) : 0;
    int dataB_len = fail_logB ? strlen(fail_logB) : 0;

    memset( FTR->rtn_indx, 0, sizeof(FTR->rtn_indx));
    memset( FTR->rtn_stat, 0, sizeof(FTR->rtn_stat));
    memset( FTR->fail_pin, 0, sizeof(FTR->fail_pin));
    memset( FTR->spin_map, 0, sizeof(FTR->spin_map));

    char tmp[32] = "";

    int32 inhibit_count = dlog.GetInhibitCount();
    int32 scan_bit = dlog.GetScanBit();

    test_flag_field = (test_flag_field
                       | ((dlog.GetResult(FTR->site_num) ? 0:1) << 7));
    FTR->test_flg = test_flag_field;

    // For now, assume that rel_vadr and cycl_cnt will be valid...
    FTR->opt_flag = (FTR_RESERVED_BIT_7 | FTR_RESERVED_BIT_6
                     | VECT_OFF_INVALID | REPT_CNT_INVALID);

    FTR->rel_vadr = 0;
    FTR->rept_cnt = 0;
    FTR->pgm_icnt = 0;


    // PROG_TXT field consists of the fields listed below.  Fields are flagged with a single
    // character prefix followed by a colon, as follows:
    //
    //           C: = CPM Address
    //           D: = DPM Address
    //           P: = Pattern Sequence Name
    //           I: = Inhibit Count              Only specified if > 0
    //           S: = Scan Bit                   Only specified if > 0

    // if generic addr exists then there is no need for cpm and dpm addresses
    boolean generic_addr_exists = FALSE;
    if (dlog.GetGenericAddr() != NULL)
        generic_addr_exists = TRUE;

    if (!generic_addr_exists) {
        safecpy(FTR->prog_txt, "D:");
	safecat(FTR->prog_txt, EV_NS(dlog.GetDpmAddr()));
	safecat(FTR->prog_txt, FTR_TXT_DELIMITER);
	safecat(FTR->prog_txt, "C:");
	safecat(FTR->prog_txt, EV_NS(dlog.GetCpmAddr()));
    }
    else {
        safecpy(FTR->prog_txt, "G:");
	safecat(FTR->prog_txt, EV_NS(dlog.GetGenericAddr()));
    }

    if (dlog.GetDLType () == EV_DLTestPatterns)
    {
        safecat(FTR->prog_txt, FTR_TXT_DELIMITER);
        safecat(FTR->prog_txt, "P:");
        safecat(FTR->prog_txt, EV_NS(dlog.GetPatternSequenceName()));
    }

    if (inhibit_count > 0)
    {
        sprintf(tmp, "%sI:%d", FTR_TXT_DELIMITER, inhibit_count);
        safecat(FTR->prog_txt, tmp);
    }

    if (scan_bit > 0)
    {
        sprintf(tmp, "%sS:%d", FTR_TXT_DELIMITER, scan_bit);
        safecat(FTR->prog_txt, tmp);
    }

    // RSLT_TXT field consists of the fields listed below.  Fields are flagged with a single
    // character prefix followed by a colon, as follows:
    //
    //           F: = Fail Type                  Passed as a single character flag basd on
    //                                           RTLS_func_fail_type enum type (defined in
    //                                           stage_dependencies.h).
    //           O: = Override Flag              Only specified when true.
    //           H: = Header                     Internal flag used to indicate to the
    //                                           enVision formatting method that header
    //                                           information for this record has already
    //                                           been output as part of a preceding record.

    switch (fail_type)
    {
      case PATTERN_EXECUTION_PASS:
        fail_char = 'P';
        break;
      case EXTERNAL_SYNC_TIMEOUT_FAIL:
        fail_char = 'S';
        break;
      case CONTINUOUS_MODE_FAIL:
        fail_char = 'C';
        break;
      case STOP_MICRO_INST_FAIL:
        fail_char = 'M';
        break;
      case PATTERN_EXECUTION_FAIL:
        fail_char = 'F';
        break;
      case PATTERN_IN_CONTINUOUS_MODE:
        fail_char = 'c';
        break;
      default:
        fail_char = 'U';
        break;
    }

    sprintf(FTR->rslt_txt, "F:%c", fail_char);

    if (dlog.GetCompositeResult() & EV_DLOG_OVERRIDE_FAIL)
    {
        sprintf(tmp, "%sO:", FTR_TXT_DELIMITER);
        safecat(FTR->rslt_txt, tmp);
    }

    if (dlog.GetPinHeader())
    {
        sprintf(tmp, "%sH:", FTR_TXT_DELIMITER);
        safecat(FTR->rslt_txt, tmp);
    }


    // if there is a pin state string for this FTR, create a Pin State Record...
    if (dataA_len || dataB_len)
    {
        generate_PSR_record(fout, FTR, fail_logA, fail_logB);
    }


    FTR->rtn_icnt = dlog.GetResultSize();
    FTR->num_fail = 0;

    if (fail_logA == NULL && fail_logB == NULL)
    {
        FTR->opt_flag |= NUM_FAIL_INVALID;

        // Set rtn_stat for all pins to 0x4 ("undetermined")...
        for(PinIndex = 0; PinIndex < FTR->rtn_icnt; PinIndex++)
        {
            StatIndex = PinIndex / 2;

            rtn_stat = 0x4;

            if ((*PMRIndexLUT)[pins[PinIndex]][FTR->site_num] > 0)
                FTR_rtn_indx = (*PMRIndexLUT)[pins[PinIndex]][FTR->site_num];
            else
                FTR_rtn_indx = (*PMRIndexLUT)[pins[PinIndex]][1];

            if (PinIndex % 2 == 0)
            {
                FTR_rtn_stat = rtn_stat;
            }
            else
            {
                FTR_rtn_stat = FTR->rtn_stat[StatIndex] | rtn_stat << 4;
            }

            FTR->rtn_stat[StatIndex] = FTR_rtn_stat;
            FTR->rtn_indx[PinIndex] = FTR_rtn_indx;
        }
    }
    else
    {
        boolean pin_status = TRUE;

        for(PinIndex = 0; PinIndex < FTR->rtn_icnt; PinIndex++)
        {
            StatIndex = PinIndex / 2;

            pin_status = get_pin_status(fail_logA[PinIndex], &rtn_stat);

            if (fail_logA && PinIndex < dataA_len)
                pin_status = get_pin_status(fail_logA[PinIndex], &rtn_stat);

            // If no fail found in dataA, check dataB...
            if (pin_status && fail_logB != NULL && PinIndex < dataB_len)
                pin_status = get_pin_status(fail_logB[PinIndex], &rtn_stat);

            // HACK - If pin index for this site is invalid, get the index for
            // site 1...

            if ((*PMRIndexLUT)[pins[PinIndex]][FTR->site_num] > 0)
                FTR_rtn_indx = (*PMRIndexLUT)[pins[PinIndex]][FTR->site_num];
            else
                FTR_rtn_indx = (*PMRIndexLUT)[pins[PinIndex]][1];

            if (PinIndex % 2 == 0)
            {
                FTR_rtn_stat = rtn_stat;
            }
            else
            {
                FTR_rtn_stat = FTR->rtn_stat[StatIndex] | rtn_stat << 4;
            }

            FTR->rtn_stat[StatIndex] = FTR_rtn_stat;
            FTR->rtn_indx[PinIndex] = FTR_rtn_indx;

            if (pin_status == FALSE)
            {
                FTR->num_fail++;

                FailPinIndex = FTR_rtn_indx / 8;
                FailPinBit = FTR_rtn_indx % 8;
                FTR->fail_pin[FailPinIndex] |= (1 << FailPinBit);
            }
        }
    }

    FTR->xfail_ad = dlog.GetXFailAddr();
    FTR->yfail_ad = dlog.GetYFailAddr();

    if (FTR->xfail_ad == TR_NO_INT || FTR->yfail_ad == TR_NO_INT)
    {
        FTR->opt_flag |= XYFAIL_AD_INVALID;
        FTR->xfail_ad = 0;
        FTR->yfail_ad = 0;
    }

    // Event-specific data...
    if (dlog.GetDLType () == EV_DLTestPins)
    {
        // No valid cycle counts for TestPins, marked Invalid for opt_flag
        FTR->opt_flag |= (REL_VADR_INVALID | CYCL_CNT_INVALID);
        FTR->cycl_cnt = 0;
        strcpy(FTR->vect_nam, "");
    }
    else if (dlog.GetDLType () == EV_DLTestPatterns)
    {
        FTR->cycl_cnt = dlog.GetCount();
        if (FTR->cycl_cnt < 0)
            FTR->opt_flag |= CYCL_CNT_INVALID;

        char pattern_name[100] = "";
        char *offset_ptr = NULL;
	if (generic_addr_exists)
	    safecpy(pattern_name, dlog.GetGenericAddr());
	else
	    safecpy(pattern_name, dlog.GetDpmAddr());
        if (pattern_name[0] != '\0'
            && strcmp(pattern_name, "Not used") != 0)
        {
            // fprintf(stderr, "This is a DPM pattern only\n");
        }
        else
        {
            safecpy(pattern_name, dlog.GetCpmAddr());
            if (pattern_name[0] != '\0'
                && strcmp(pattern_name, "Not used") != 0)
            {
                // fprintf(stderr, "This is a CPM pattern only\n");
            }
            else
            {
                pattern_name[0] = '\0';
                FTR->opt_flag |= REL_VADR_INVALID;
                FTR->rel_vadr = 0;
            }
        }

        if ((offset_ptr = strstr(pattern_name, " + ")) != NULL)
        {
            *offset_ptr = '\0';  // terminate pattern name
            offset_ptr += 3;     // skip over the " + " to get offset
            FTR->rel_vadr = atol(offset_ptr);
        }

        safecpy(FTR->vect_nam, pattern_name);

    }

    generate_FSR_records(fout, dlog, num_segments, seg_offsets, seg_pin_counts);

    rtn_stat_bytes = (FTR->rtn_icnt % 2 == 0)
                     ? (FTR->rtn_icnt/2)
                     : (FTR->rtn_icnt/2 + 1);

    pgm_stat_bytes = (FTR->pgm_icnt % 2 == 0)
                     ? (FTR->pgm_icnt/2)
                     : (FTR->pgm_icnt/2 + 1);

    // For fail_pin and spin_map bitfields...
    pmr_bitfield_bytes = (pmr_pincount % 8 == 0)
                         ? (pmr_pincount / 8)
                         : (pmr_pincount / 8) + 1;

    FTR->rec_len  = 39
                    + (FTR->rtn_icnt*2)  // rtn_indx = rtn_icnt * U*2
                    + rtn_stat_bytes
                    + (FTR->pgm_icnt*2)  // pgm_indx = pgm_icnt * U*2
                    + pgm_stat_bytes
                    + pmr_bitfield_bytes + 2  // fail_pin D*n
                    + strlen(FTR->vect_nam) +1
                    + strlen(FTR->time_set) +1
                    + strlen(FTR->op_code) + 1
                    + strlen(FTR->test_txt) + 1
                    + strlen(FTR->alarm_id) + 1
                    + strlen(FTR->prog_txt) + 1
                    + strlen(FTR->rslt_txt) + 1
                    // + pmr_bitfield_bytes + 2; // spin_map D*n
                    + 2; // spin_map NYI

    if (TR_DEBUG(GHOST, BIT_15, 0))
    {
        fprintf(stderr, "------ FTR Record ------\n");
        fprintf(stderr, "Test Num     : %i\n", FTR->test_num);
        fprintf(stderr, "Head Num     : %i\n", FTR->head_num);
        fprintf(stderr, "Site Num     : %i\n", FTR->site_num);
        fprintf(stderr, "Test Flags   : 0x%02x\n", FTR->test_flg);
        fprintf(stderr, "Opt Data Flag: 0x%02x\n", FTR->opt_flag);
        fprintf(stderr, "CycCount     : %i\n", FTR->cycl_cnt);
        fprintf(stderr, "RelVectorAddr: %i\n", FTR->rel_vadr);
        fprintf(stderr, "RptCount     : %i\n", FTR->rept_cnt);
        fprintf(stderr, "Num of Fail  : %i\n", FTR->num_fail);
        fprintf(stderr, "X-LogFailAddr: %i\n", FTR->xfail_ad);
        fprintf(stderr, "Y-LogFailAddr: %i\n", FTR->yfail_ad);
        fprintf(stderr, "Vector Offset: %i\n", FTR->vect_off);
        fprintf(stderr, "Count,PMR Ind: %i\n", FTR->rtn_icnt);
        fprintf(stderr, "Count,ProgInd: %i\n", FTR->pgm_icnt);
        fprintf(stderr, "Fail Pin     : %s\n", FTR->fail_pin);
        fprintf(stderr, "Pattern Name : %s\n", FTR->vect_nam);
        fprintf(stderr, "TimeSet Name : %s\n", FTR->time_set);
        fprintf(stderr, "Vector OpCode: %s\n", FTR->op_code);
        fprintf(stderr, "Test Descrpt : %s\n", FTR->test_txt);
        fprintf(stderr, "Alarm Name   : %s\n", FTR->alarm_id);
        fprintf(stderr, "Program Info : %s\n", FTR->prog_txt);
        fprintf(stderr, "Result Info  : %s\n", FTR->rslt_txt);
        fprintf(stderr, "PatGen Number: %i\n", FTR->patg_num);
        fprintf(stderr, "SPin Map     : %s\n", FTR->spin_map);
    }

    fmtr->write_FTR_record(fout);

    // Reset the supplemental records associated with this FTR...
    fmtr->clear_PSR_record();
    fmtr->clear_FSR_records();

    delete [] pins;
    delete [] fail_logA;
    delete [] fail_logB;
    delete [] seg_offsets;
    delete [] seg_pin_counts;

    NumTestsExecuted[FTR->site_num]++;
}


void STDF_generator::generate_FTR_record(FILE *fout, EV_DlogFuncBase& dlog,
                                         const char *test)
{
    if (fmtr->get_enabled(FTR_REC))
    {
        FTR_record_t *FTR = fmtr->get_FTR();

        FTR->test_num = TestIDNumber(dlog.GetTestId());

        safecpy(FTR->test_txt, DlogTestInfo::GetCurrentTestDescription(test));

        FTR->site_num = dlog.GetDLogSiteNum();

        if (FTR->site_num == ev_AllSites)
        {
            ev_SiteIterator Iter(dlog.GetDLogSiteInfo());
            for (FTR->site_num = Iter.Start();
                 Iter.Done() == FALSE;
                 FTR->site_num = Iter.Next())
            {
                generate_one_FTR_record(fout, dlog, EV_NS(test), FTR);
            }
        }
        else
        {
            generate_one_FTR_record(fout, dlog, EV_NS(test), FTR);
        }

        if(FirstRun && !DuplicateIds && DlogTestInfo::GetDuplicateIds())
        {
            DuplicateIds = TRUE;
            IssueDuplicateIdWarning = TRUE;
        }
    }
}


void STDF_generator::generate_DTR_record(FILE *fout, EV_TextDlog& dlog)
{
    if (fmtr->get_enabled(DTR_REC))
    {
        DTR_record_t *DTR = fmtr->get_DTR();

        safecpy(DTR->text_dat, dlog.GetDlogText());
        DTR->rec_len = strlen(DTR->text_dat)+1;

        if (TR_DEBUG(GHOST, BIT_15, 0))
        {
            fprintf(stderr, "------ DTR Record ------\n");
            fprintf(stderr, "Text Data    : %s\n", DTR->text_dat);
        }

        fmtr->write_DTR_record(fout);
    }
}
 
// Convenience function to convert a standard UNIX base time_t (GMT Epoch-Secs)
// into localtime_r Epoch-Secs per the STDFV4 spec. 
u4_integer convert_time_gmt_to_local(u4_integer gmt)
{
  long newtime = gmt; // time in GMT Epoch-Secs
  
  if(getenv("LTX_STDF_GMT_TIME") == NULL) // Don't convert if this is set
    {   
      tm t;
      long offset = timezone;
      time_t mytime = time((time_t *)0); // localtime_r in GMT Epoch-secs
      tm* tmp = localtime_r(&mytime, &t); // localtime_r in tm structure (current timezone)
      
      // Take daylight saving time into account and get offset
      // Since the altzone variable is not found on all platforms, we need to calculate 
      // it's value here by flipping the daylight savings time flag and noting the 
      // time difference in the current time.
      time_t now1, now2;
      struct tm local;
      
      if (tmp->tm_isdst == 1) {  //it's daylight savings and it's used so calcuate offset
	  now1 = time(NULL);
	  local = *(localtime_r(&now1, &t));
      
	  /* Force opposite daylight savings time rules and recalculate time */
	  local.tm_isdst = !local.tm_isdst;
	  now2 = mktime(&local);
	  offset = timezone + (now1-now2); /* Apply daylight savings time difference */
      }
      newtime -= offset; // time is now in current timezone Epoch-secs
    }
 
  return(newtime);
}

// End of file.


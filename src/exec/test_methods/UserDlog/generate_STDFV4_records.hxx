//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mark Zimarowski
// generate_STDFV4_records.hxx  --
//
//    STDF record population routines (shared by the STDFV4_BinaryDL and
//    enVision_AsciiDL datalog formatters).
//
//////////////////////////////////////////////////////////////////////
#ifndef GENERATE_STDFV4_RECORDS_HXX
#define GENERATE_STDFV4_RECORDS_HXX

#include <search.h>

#include "include/ll.hxx"
#include "include/list.hxx"
#include "include/hash.hxx"

#include <dev/VirtArray.h>
#include "STDFV4_formatter_classes.hxx"


// The following constants are included for backwards compatibility with
// customer dataloggers.  The standard enVision dataloggers dynamically
// allocate space for bin information and thus can handle any number of
// bins...
#define   MaxHWBins   256
#define   MaxSWBins   1024                      // 4096

// Convenience function to convert a standard UNIX base time_t (GMT Epoch-Secs)
// into localtime Epoch-Secs per the STDFV4 spec. 
u4_integer convert_time_gmt_to_local(u4_integer gmt);

//rb20100202
// Create HASH table to track PTR redundant content for run to run
struct PTR_redundant_t {

     // Fields that needs to be common
     char		test_txt[100];
     r4_float		min;
     r4_float		max;
     char		units[32];

     // Fields that are store to keep same value accross lot execution
     double		multiplier;
     char		dlog_units[32];
     i1_integer		res_scal;
     i1_integer		llm_scal;
     i1_integer		hlm_scal;
     r4_float		lo_limit;
     r4_float		hi_limit;
     b1_bit_encoded	opt_flag;
};

class StoreDataPTR : public LL_ENTRY
{
    TEXT *keystr;
    PTR_redundant_t *rptr;
    
  public:
    
    StoreDataPTR (TEXT *key, PTR_redundant_t *record);
    
    //gnu wants virtual
    virtual ~StoreDataPTR()
        {
	     if (keystr)
	     {
	         free( keystr ); // using strdup, need to use free
	     }
	     if (rptr)
	         delete rptr;
	}

    // compare functions required by LL_ENTRY
    INT compare (const char *str)
        { return strcmp (str, keystr); }
    INT compare (INT)
        { return 0; }
    INT compare (const LL_ENTRY *)
        { return 0; }
    INT compare (VOID *, WORD )
        { return 0; }

    TEXT *getKey()
        { return keystr; }
	
    PTR_redundant_t *getRecord()
    	{ return rptr; }	
};

// This will define the class for the PTR's hash table. Will be used to compress PTR redundant information.
DEFINE_HASH ( StoreDataPTR, StoreDataPTR_HASH);


class STDF_generator
{
  private:

    StoreDataPTR_HASH ptr_redundant_hash; //rb20100202
    
    base_STDF_formatter *fmtr;

    // Parts/tests counters.  Element [0] used for total counts over all sites.
    int  NumPartsTested[ev_MaxSite+1];
    int  NumPartsRetested[ev_MaxSite+1];
    int  NumPartsPassed[ev_MaxSite+1];
    int  NumTestsExecuted[ev_MaxSite+1];
    int  DevicePasses[ev_MaxSite+1];
    int  DeviceFails[ev_MaxSite+1];

    // PMRIndex LookUpTable array...
    VInt2dArray *PMRIndexLUT;

    boolean  WaferSort;
    boolean  NonIntIds;
    boolean  DuplicateIds;
    boolean  IssueNonIntIdWarning;
    boolean  IssueDuplicateIdWarning;
    boolean  FirstRun;
    boolean  ImmediateMode;

    // Local function prototypes...
    int GetScale(const float value);
    int GetScaleFromUnits(const float value,
                          const char *units_in, char *units_out,
                          int &autoscale, const int intval = FALSE);
    boolean ScaleValueForSpecialUnits(double& multiple, 
                                      const char* units_in, char* units_out);
    boolean get_pin_status(char c, char *stat_code = NULL);
    boolean get_segment_status(EV_DlogFuncBase &dlog, int seg);
    void print_bitfield(FILE *fout, signed int bitfield, int length);
    void set_record_limits(int mpr_rec, double min, double max,
                           int autoscale = TRUE, int multiply = FALSE, double multiplier = 1.0);
    int32 TestIDNumber(const DlogTestId &STDF_TestID);

    void check_duplicate_testnums(const char *test_name, TestSummaryData *TSR);
    void update_TSR_record(int site, int TestID, char* TestName,
                           boolean TestResult, float TestValue);
    void update_TSR_record(int site, int TestID, char* TestName);
    void update_TSR_record(int site, int TestID, char* TestName,
                           boolean TestResult);

    void clear_TSR_records();

    void dump_PTR_record(PTR_record_t *PTR);
    void dump_MPR_record(MPR_record_t *MPR);

  public:

    STDF_generator(base_STDF_formatter *formatter);

    ~STDF_generator()
        { delete PMRIndexLUT; }

    void initialize_STDF_data();
    void initialize_STDF_data(EV_DlogBase &dlog);
    void initialize_wafer();
    void initialize_test(boolean immediate = TRUE);

    void set_non_int_id_flag(boolean state)
        { NonIntIds = state; }
    boolean get_non_int_id_flag()
        { return NonIntIds; }

    void set_duplicate_id_flag(boolean state)
        { DuplicateIds = state; }
    boolean get_duplicate_id_flag()
        { return DuplicateIds; }

    void set_non_int_id_warning_flag(boolean state)
        { IssueNonIntIdWarning = state; }
    boolean get_non_int_id_warning_flag()
        { return IssueNonIntIdWarning; }

    void set_duplicate_id_warning_flag(boolean state)
        { IssueDuplicateIdWarning = state; }
    boolean get_duplicate_id_warning_flag()
        { return IssueDuplicateIdWarning; }

    void generate_FAR_record(FILE *fout);

    void generate_MIR_record(FILE *fout, EV_DlogBase &dlog);
    void generate_MRR_record(FILE *fout);
    void generate_PCR_record(FILE *fout, EV_DlogBase &dlog);
    void generate_HBR_record(FILE *fout, EV_SummaryDlog &dlog, bool is_partial = false);
    void generate_SBR_record(FILE *fout, EV_SummaryDlog &dlog, bool is_partial = false);
    void generate_PMR_record(FILE *fout);
    void generate_PGR_record(FILE *fout);
    void generate_RDR_record(FILE *fout);
    void generate_SDR_record(FILE *fout);

    void generate_WIR_record(FILE *fout, EV_DlogBase &dlog);
    void generate_WRR_record(FILE *fout, EV_WaferDlog &dlog);
    void generate_WCR_record(FILE *fout);

    void generate_PIR_record(FILE *fout, EV_DlogBase &dlog);
    void generate_PRR_record(FILE *fout, EV_EndOfTestDlog& dlog);

    void generate_TSR_record(FILE *fout, bool is_partial = false);

    void generate_one_PTR_record(FILE *fout, EV_DlogParamBase& dlog,
                                 const char *units, PTR_record_t *PTR);
    void generate_PTR_record(FILE *fout, EV_DlogParamBase& dlog,
                             const char *test, const char *units);

    void generate_one_MPR_record(FILE *fout, EV_DlogParamBase& dlog,
                                 const char *units, MPR_record_t *MPR);
    void generate_MPR_record(FILE *fout, EV_DlogParamBase& dlog,
                             const char *test, const char *units);

    // LTX-specific functional record types...
    void generate_PSR_record(FILE *fout, FTR_record_t *FTR,
                             char *data_a, char *data_b);

    void generate_FSR_records(FILE *fout, EV_DlogFuncBase& dlog, int num_segments,
                              int *seg_offsets, int *seg_pin_counts);


    int filter_FTR_fails(int32 **pins, char **dataA_ptr, char **dataB_ptr,
                         int **offset_ptr, int **pin_count_ptr,
                         int total_pin_count, int num_segments);

    void generate_one_FTR_record(FILE *fout, EV_DlogFuncBase& dlog,
                                 const char *test, FTR_record_t *FTR);
    void generate_FTR_record(FILE *fout, EV_DlogFuncBase& dlog, const char *test);

    void generate_DTR_record(FILE *fout, EV_TextDlog& dlog);
    
    void DeleteRedundantHash ();
};

#endif

// end of file


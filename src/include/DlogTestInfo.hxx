//////////////////////////////////////////////////////////////////////
//             Copyright 2004, LTX Corporation, Westwood, MA
//
// Author: Mark Zimarowski
// TestInfo.hxx  -- Defines class used to update and maintain per-test summary
//                  statistics (i.e. STDF Test Synopsis Record data).
//
//////////////////////////////////////////////////////////////////////
#ifndef TESTINFO_HXX
#define TESTINFO_HXX

class ev_TestId;

#include "Multi_Int32.hxx"

// For per-test summary record hash table...
#include "include/hash.hxx"
#include "STDFV4_record_types.hxx"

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

// Similar to safecpy, but concatenates src to tgt...
#define safecat(tgt, src) \
if (src) \
{ \
    int s = (sizeof(tgt) - strlen(tgt)) - 1; \
    strncat(tgt, src, s); \
} \
else \
    tgt[0] = '\0'

// Pointer version of safecpy macro...
#define safeptrcpy(tgt, src, len) \
if (src) \
{ \
    int s = len - 1; \
    strncpy(tgt, src, s); \
    tgt[s] = '\0'; \
} \
else \
    tgt[0] = '\0'

// Pointer versions of safecat macro...
#define safeptrcat(tgt, src, len) \
if (src) \
{ \
    int s = (len - strlen(tgt)) - 1; \
    strncat(tgt, src, s); \
} \
else \
    tgt[0] = '\0'

// The following class is for maintaining a hash table of per-test summary statistics.  This 
// was moved here from the datalog formatting code so the stats will be available even when
// datalogging is turned off.

class TestSummaryData : public LL_ENTRY
{
    TEXT *keystr;
    TSR_record_t *rptr;
    boolean duplicate_id;
    boolean valid_record;

  public:

    TestSummaryData (TEXT *key, TSR_record_t *record);

    // gnu wants virtual
    virtual ~TestSummaryData()
        {
            if (keystr)
            {
                free( keystr );  // using strdup, need to use free
            }
            if (rptr)
                delete rptr;
        }
  
    // compare functions required by LL_ENTRY
    INT compare (const char *str)
        {
        return strcmp (str, keystr);
        }
    INT compare (INT)
        { return 0; }
    INT compare (const LL_ENTRY *)
        { return 0; }
    INT compare (VOID *, WORD )
        { return 0; }

    TEXT *getKey()
        { return keystr; }

    TSR_record_t *getRecord()
        { return rptr; }

    boolean getDuplicateId()
        { return duplicate_id; }
    void setDuplicateId(boolean flag)
        { duplicate_id = flag; }

    boolean getValidRecord()
        { return valid_record; }
    void setValidRecord(boolean flag)
        { valid_record = flag; }
};

// This will define the class for the actual hash table...
DEFINE_HASH (TestSummaryData, TestSummaryTable);


class DlogTestInfo
{
  private:

    static TestSummaryTable test_summary_records;

    static boolean test_summary_enabled;
    static boolean duplicate_ids_found;
    static boolean testid_error_checking_enabled;

  public:

    DlogTestInfo();
    ~DlogTestInfo();

    static void  DebugDump();

    static void Initialize();

    // Thread-safe version
    static void GetTestDescription(char* test_txt, const char *test, \
                                   boolean single_val = FALSE, 
                                   int32 pin_def = -1,
                                   boolean immediate = TRUE,
                                   char* test_block=NULL,
                                   char* test_column=NULL);

    static void SetTestSummaryEnabled(boolean state) { test_summary_enabled = state; }
    static boolean GetTestSummaryEnabled() { return test_summary_enabled; }

    static TestSummaryTable* GetSummaryTable() { return &test_summary_records; }

    // For updating parametric test stats...
    static void UpdateSummaryRecord(unsigned char site,
                                    const char* test,
                                    unsigned short numvals,
                                    boolean *TestStatus, float *TestValues,
                                    int32 pin_def = -1,
                                    boolean immed = TRUE,
                                    char* test_block=NULL,
                                    char* test_column=NULL,
                                    ev_TestId* testid=NULL);


    static void ClearSummaryRecords();

    static void CheckDuplicateTestnums(const char *test_name, TestSummaryData *data);
    static boolean GetDuplicateIds() { return duplicate_ids_found; }
    static void SetDuplicateIds(boolean state) { duplicate_ids_found = state; }
    static boolean GetTestIdErrorChecking() { return testid_error_checking_enabled; }
    static void SetTestIdErrorChecking(boolean state) { testid_error_checking_enabled = state; }
};



// This class provides a way to configure dataloggers via a file
// It reads the configuration file at instantiation and sets internal
// variables accordingly. It is intended that a single instance be used
// though this is not a requirement. The file can be re-read by calling
// the read_config() function. The class operates regardless of whether
// or not the configuration file exists or is readable. It uses the
// CfgProfile class which has query functions that cannot fail (they
// return defaults instead).
class datalog_control_config
{
	public:
	datalog_control_config(const char* file_name, const char* section);
	datalog_control_config() { read_config(); }
	~datalog_control_config() {}

	// read_config: true if the file was read
	boolean read_config(const char* file_name = "/opt/ltx/site/options.cfg", const char* section = "datalog");
	boolean file_was_read() const;	// true if a file has been found/read

	boolean tsr_summaries_enabled() const;
	boolean tsr_summaries_enabled(boolean f);
	boolean force_summary_by_site() const;
	boolean force_summary_by_site(boolean f);
	boolean final_summary_show_redundant() const;
	boolean final_summary_show_redundant(boolean f);
	boolean output_text_fails_only() const;
	boolean output_text_fails_only(boolean f);
        boolean prr_testt_perpart_disabled() const;
        boolean prr_testt_perpart_disabled(boolean f);

	private:
	boolean tsr_summaries_enabled_;
	boolean force_summary_by_site_;
	boolean file_was_read_;
	boolean final_summary_show_redundant_;
        boolean output_text_fails_only_;
        boolean prr_testt_perpart_disabled_;
};


inline datalog_control_config::datalog_control_config(const char* file_name, const char* section)
{
	read_config(file_name, section);
}
inline boolean datalog_control_config::file_was_read() const
{
	return file_was_read_;
}
inline boolean datalog_control_config::tsr_summaries_enabled() const
{
	return tsr_summaries_enabled_;
}
inline boolean datalog_control_config::tsr_summaries_enabled(boolean f)
{
	return tsr_summaries_enabled_ = f;
}
inline boolean datalog_control_config::force_summary_by_site() const
{
	return force_summary_by_site_;
}
inline boolean datalog_control_config::force_summary_by_site(boolean f)
{
	return force_summary_by_site_ = f;
}
inline boolean datalog_control_config::final_summary_show_redundant() const
{
	return final_summary_show_redundant_;
}
inline boolean datalog_control_config::final_summary_show_redundant(boolean f)
{
	return final_summary_show_redundant_ = f;
}
inline boolean datalog_control_config::output_text_fails_only() const
{
	return output_text_fails_only_;
}
inline boolean datalog_control_config::output_text_fails_only(boolean f)
{
	return output_text_fails_only_ = f;
}
inline boolean datalog_control_config::prr_testt_perpart_disabled() const
{
	return prr_testt_perpart_disabled_;
}
inline boolean datalog_control_config::prr_testt_perpart_disabled(boolean f)
{
	return prr_testt_perpart_disabled_ = f;
}
// access static instance
datalog_control_config& datalog_control();


//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif


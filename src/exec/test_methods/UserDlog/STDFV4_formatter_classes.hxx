//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mark Zimarowski
// STDFV4_formatter_classes.hxx  --
//
//////////////////////////////////////////////////////////////////////
#ifndef STDFV4_FORMATTER_CLASSES_HXX
#define STDFV4_FORMATTER_CLASSES_HXX

#include <stdio.h>
#include <string.h>
#include <ostream>
#include <vector>
#include <sstream>
#include <sys/param.h>

#include <mtplib/mtp_boolean.h>

#ifdef PHASE_EXEC_TOOLS
#else
#include <limits.h>
#define EV_NS(s) (s) ? s : "(null)"
const int ev_MaxSite = 256;
#endif

#include <STDFV4_record_types.hxx>

#define   MAX_UNIT_LEN   6
#define   DFLT_PIN_NAME_LEN  15

#define   DFLT_FLT_FORMAT  "%9.3f"
// TestInt values are stored as floats but displayed as ints...
#define   DFLT_INT_FORMAT  "%9.0f"

// The following definitions are left for backwards compatibility.  They have been
// superseded by DFLT_TEST_TXT_DELIMITER and FTR_TXT_DELIMITER...
#define   DFLT_TEST_TXT_FORMAT_2 "%s/%s"
#define   DFLT_TEST_TXT_FORMAT_3 "%s/%s/%s"
#define   DFLT_TEST_TXT_FORMAT_4 "%s/%s/%s/%s"
#define   FTR_TXT_DELIM '\t'

enum STDF_REC_TYPE {
    FAR_REC,
    ATR_REC,
    MIR_REC,
    PCR_REC,
    HBR_REC,
    SBR_REC,
    PMR_REC,
    PGR_REC,
    PLR_REC,
    RDR_REC,
    SDR_REC,
    WIR_REC,
    WRR_REC,
    WCR_REC,
    PIR_REC,
    PRR_REC,
    TSR_REC,
    PTR_REC,
    MPR_REC,
    FTR_REC,
    BPS_REC,
    EPS_REC,
    GDR_REC,
    DTR_REC,
    MRR_REC,

    // LTX-specific record types...
    PSR_REC,
    FSR_REC,

    VUR_REC,
    RPS_REC,			// STDFv4 2007 introduced a Pattern Sequence Record (PSR) but we have an LTX specific version of PSR
    STR_REC,

    MAX_STDF_REC
};

struct MPR_pin_data
{
    // For MPR record pin results... (Valid indices start at 0)
    char   stat_array[PMR_MAX_PIN_SIZE/2];
    float  rslt_array[PMR_MAX_PIN_SIZE];
    short  indx_array[PMR_MAX_PIN_SIZE];
};


//////////////////////////////////////////////////////////////////////
//
// Supporting classes...
//
//////////////////////////////////////////////////////////////////////

// ParametricTestData class is used by the ASCII formatter to buffer test
// results when printing PTR and MPR records in multicolumn format
class ParametricTestData
{
  friend class ascii_STDF_formatter;

  private:
    boolean     initialized;
    boolean     multi;        // TRUE when working with MPRs, FALSE for PTRs
    boolean     fails_only;   // TRUE when fails_only mode was true at logging of data
    u4_integer  test_num;
    int         rslt_cnt;
    u2_integer  rtn_icnt;
    r4_float    lo_limit;
    r4_float    hi_limit;
    i1_integer  res_scal;
    i1_integer  llm_scal;
    i1_integer  hlm_scal;
    char        units[MAX_CN_LEN + 1];
    char        c_resfmt[MAX_CN_LEN + 1];
    char        c_llmfmt[MAX_CN_LEN + 1];
    char        c_hlmfmt[MAX_CN_LEN + 1];
    char        test_txt[MAX_CN_LEN + 1];
    b1_bit_encoded  opt_flag;

    // Site-specific information...
    MPR_pin_data *SiteData[ev_MaxSite + 1];   // array element 0 not used.
    b1_bit_encoded test_flg[ev_MaxSite + 1];
    r4_float result[ev_MaxSite + 1];
    boolean valid_record[ev_MaxSite + 1];

    void ClearSiteData();
    void ClearSiteData(int site);
    char get_stat(int site, int index);
    float get_rslt(int site, int index);
    short get_indx(int site, int index);
    void UpdateSiteData(MPR_record_t *MPR,
                        MPR_pin_data *pindata);

  public:
    ParametricTestData();
    ~ParametricTestData();

    void SetInitializedFlag(boolean flag) { initialized = flag; }
    boolean GetInitializedFlag() { return initialized; }
    void AddSiteData(int site);
    void Update(PTR_record_t *PTR);
    void Update(MPR_record_t *MPR,
                MPR_pin_data *pindata);
    void DeleteSiteData();
    boolean GetValidRecordFlag(int site);
    boolean MatchLastRec(PTR_record_t *PTR);
    boolean MatchLastRec(MPR_record_t *MPR);
    boolean GetFailsOnlyFlag()	{ return fails_only; }
};


// FSR (Functional Segment Record) stuff.  There can be more than one of these active before
// they're all printed out, so they need to be dynamically allocated.

class FSR_data
{
  private:
    FSR_record_t FSR;
    FSR_data *next;

  public:
    FSR_data();

    int get_display_width();
    FSR_record_t *get_FSR_record() { return &FSR; }
    FSR_data *GetNext() { return next; }
    void SetNext(FSR_data *data) { next = data; }
};

class FSR_list
{
  private:
    FSR_data *head;
    FSR_data *tail;
    int seg_count;

  public:
    FSR_list();
    ~FSR_list();

    FSR_record_t *add_FSR_record();
    FSR_data *get_FSR_data(int index);
    FSR_record_t *get_FSR_record(int index);
    int get_FSR_count() { return seg_count; }
    void clear_FSR_records();
    void clear_last_FSR_record();
    void update(int test_num, int head_num, int site,
                unsigned short *rtn_indx, char *fail_pins);
    int get_display_width(int index = -1);
};


//////////////////////////////////////////////////////////////////////
//
// Formatter classes...
//
//////////////////////////////////////////////////////////////////////

class base_STDF_formatter
{
  private:

    // Pin indices start at 1, element 0 is unused...
    std::vector<std::string> PMR_names;
    int PMR_max_index;
    int PGR_pins[PMR_MAX_PIN_SIZE + 1];
    int PGR_count;


  protected:

    MPR_pin_data MPRdata;

    // STDF record structures (defined in STDFV4_record_types.hxx)...
    FAR_record_t  FAR_record;
    ATR_record_t  ATR_record;
    MIR_record_t  MIR_record;
    MRR_record_t  MRR_record;
    PCR_record_t  PCR_record;
    HBR_record_t  HBR_record;
    SBR_record_t  SBR_record;
    PMR_record_t  PMR_record;
    PGR_record_t  PGR_record;
//  PLR_record_t  PLR_record;
    RDR_record_t  RDR_record;
    SDR_record_t  SDR_record;
    WIR_record_t  WIR_record;
    WRR_record_t  WRR_record;
    WCR_record_t  WCR_record;
    PIR_record_t  PIR_record;
    PRR_record_t  PRR_record;
    TSR_record_t  TSR_record;
    PTR_record_t  PTR_record;
    MPR_record_t  MPR_record;
    FTR_record_t  FTR_record;
    BPS_record_t  BPS_record;
    EPS_record_t  EPS_record;
    GDR_record_t  GDR_record;
    DTR_record_t  DTR_record;

    // LTX-specific record types...
    PSR_record_t  PSR_record;
    FSR_list      FSR_records;

    // enable flags for each record type...
    boolean enabled[MAX_STDF_REC];

    std::string dlog_program_name;
    std::string dlog_program_rev;

  public:

    base_STDF_formatter(const std::string & formatter_name,
                        const std::string & formatter_rev);

    ~base_STDF_formatter();

    FAR_record_t *get_FAR() { return &FAR_record; }
    ATR_record_t *get_ATR() { return &ATR_record; }
    MIR_record_t *get_MIR() { return &MIR_record; }
    MRR_record_t *get_MRR() { return &MRR_record; }
    PCR_record_t *get_PCR() { return &PCR_record; }
    HBR_record_t *get_HBR() { return &HBR_record; }
    SBR_record_t *get_SBR() { return &SBR_record; }
    PMR_record_t *get_PMR() { return &PMR_record; }
    PGR_record_t *get_PGR() { return &PGR_record; }
//  PLR_record_t *get_PLR() { return &PLR_record; }
    RDR_record_t *get_RDR() { return &RDR_record; }
    SDR_record_t *get_SDR() { return &SDR_record; }
    WIR_record_t *get_WIR() { return &WIR_record; }
    WRR_record_t *get_WRR() { return &WRR_record; }
    WCR_record_t *get_WCR() { return &WCR_record; }
    PIR_record_t *get_PIR() { return &PIR_record; }
    PRR_record_t *get_PRR() { return &PRR_record; }
    TSR_record_t *get_TSR() { return &TSR_record; }
    PTR_record_t *get_PTR() { return &PTR_record; }
    MPR_record_t *get_MPR() { return &MPR_record; }
    FTR_record_t *get_FTR() { return &FTR_record; }
    BPS_record_t *get_BPS() { return &BPS_record; }
    EPS_record_t *get_EPS() { return &EPS_record; }
    GDR_record_t *get_GDR() { return &GDR_record; }
    DTR_record_t *get_DTR() { return &DTR_record; }

    PSR_record_t *get_PSR() { return &PSR_record; }
    FSR_record_t *get_FSR(int index);

    void clear_PSR_record();

    void clear_FSR_records();
    void clear_last_FSR_record();
    FSR_record_t *add_FSR_record();
    void update_FSR_data();

    void set_enabled(STDF_REC_TYPE type, boolean state)
        { enabled[type] = state; }

    boolean get_enabled(STDF_REC_TYPE type)
        { return enabled[type]; }

    boolean PMR_add_pin(const int index, std::string pin_name);
    const std::string PMR_get_pin(const int index);
    int PMR_return_max_index() { return PMR_max_index; }
    void PMR_clear_pins();


    int PGR_add_pin(int PMR_index);
    int PGR_get_pin(int index);
    int PGR_return_count() { return PGR_count; }
    void PGR_clear_pins();

    boolean MPR_add_stat(int index, char stat);
    boolean MPR_add_rslt(int index, float rslt);
    boolean MPR_add_indx(int index, short indx);
    char MPR_get_stat(int index);
    float MPR_get_rslt(int index);
    short MPR_get_indx(int index);
    void MPR_clear_results();

    virtual void write_FAR_record(std::ostream & fout) = 0;
    virtual void write_MIR_record(std::ostream & fout) = 0;
    virtual void write_MRR_record(std::ostream & fout) = 0;
    virtual void write_PCR_record(std::ostream & fout) = 0;
    virtual void write_HBR_record(std::ostream & fout, float percent = -1.0) = 0;
    virtual void write_SBR_record(std::ostream & fout, float percent = -1.0) = 0;
    virtual void write_PMR_record(std::ostream & fout, int num_pins = -1) = 0;
    virtual void write_PGR_record(std::ostream & fout) = 0;
    virtual void write_RDR_record(std::ostream & fout) = 0;
    virtual void write_SDR_record(std::ostream & fout) = 0;
    virtual void write_WIR_record(std::ostream & fout) = 0;
    virtual void write_WRR_record(std::ostream & fout) = 0;
    virtual void write_WCR_record(std::ostream & fout) = 0;
    virtual void write_PIR_record(std::ostream & fout) = 0;
    virtual void write_PRR_record(std::ostream & fout) = 0;
    virtual void write_TSR_record(std::ostream & fout,
                                  TSR_record_t *TSR_rec_ptr,
                                  boolean sort_by_site) = 0;
    virtual void write_PTR_record(std::ostream & fout) = 0;
    virtual void write_MPR_record(std::ostream & fout) = 0;
    virtual void write_PSR_record(std::ostream & fout) = 0;
    virtual void write_FSR_record(std::ostream & fout, int segment) = 0;
    virtual void write_FTR_record(std::ostream & fout) = 0;
    virtual void write_DTR_record(std::ostream & fout) = 0;
};


class ascii_STDF_formatter : public base_STDF_formatter
{
  private:

    void format_value(int invalid, std::ostream & ostr,
                      const float value, const char *units,
                      const char *num_format, const int scaling_exp);

    void set_pin_name_format();
    void write_pin_name_header(std::ostream & fout, int indent);
    void write_FTR_header(std::ostream & fout);
    void write_FTR_record_line1(std::ostream & fout,
                                const char *fail_desc,
                                boolean override);
    void write_FTR_pin_data(std::ostream & fout, char *data, int indent);
    void write_PTR_MPR_header(std::ostream & fout, const char *resfmt = DFLT_FLT_FORMAT,
                              const char *llmfmt = DFLT_FLT_FORMAT,
                              const char *hlmfmt = DFLT_FLT_FORMAT);
    void write_HBR_header(std::ostream & fout, boolean all_sites);
    void write_SBR_header(std::ostream & fout, boolean all_sites);

    // Multicolumn formatting methods and data...
    void write_multicolumn_header(std::ostream & fout);
    void write_multicolumn_PTR_records(std::ostream & fout);
    void write_multicolumn_MPR_records(std::ostream & fout);
    void flush_multicolumn_data(std::ostream & fout);

    void convert_time(u4_integer time, std::ostream & timeout);

    ParametricTestData MCdata;
    std::stringstream  mc_hdr_1;   // save multicolumn header lines so we
    std::stringstream  mc_hdr_2;   // only have to generate them once.

    std::stringstream  sc_hdr_1;   // save single column header lines so we
    std::stringstream  sc_hdr_2;   // only have to generate them once.

  protected:

    enum STDF_REC_TYPE last_rec_type;
    boolean FTR_column_header;  // FALSE if a new column header needs to be printed.
    int last_TSR_num;
    std::string last_TSR_name;
    char last_test_object[MAX_CN_LEN + 1];
    u2_integer last_FTR_rtn_indx[EV_NUM_LOGIC_PINS + 1];
    int max_pin_name_length;
    std::string pin_name_format;
    boolean multicolumn;

  public:

    ascii_STDF_formatter(const std::string & formatter_name,
                         const std::string & formatter_rev);
    void reset_record_headers()
        { last_rec_type = MAX_STDF_REC; }

    void set_multicolumn_flag(boolean flag)
        { multicolumn = flag; }
    boolean get_multicolumn_flag()
        { return (multicolumn); }

    void write_FAR_record(std::ostream & fout);
    void write_MIR_record(std::ostream & fout);
    void write_MRR_record(std::ostream & fout);
    void write_PCR_record(std::ostream & fout);
    void write_HBR_record(std::ostream & fout, float percent = -1.0);
    void write_SBR_record(std::ostream & fout, float percent = -1.0);
    void write_PMR_record(std::ostream & fout, int num_pins = -1);
    void write_PGR_record(std::ostream & fout);
    void write_RDR_record(std::ostream & fout);
    void write_SDR_record(std::ostream & fout);
    void write_WIR_record(std::ostream & fout);
    void write_WRR_record(std::ostream & fout);
    void write_WCR_record(std::ostream & fout);
    void write_PIR_record(std::ostream & fout);
    void write_PRR_record(std::ostream & fout);
    void write_TSR_record(std::ostream & fout,
                          TSR_record_t *TSR_rec_ptr = NULL,
                          boolean sort_by_site = FALSE);
    void write_PTR_record(std::ostream & fout);
    void write_MPR_record(std::ostream & fout);
    void write_PSR_record(std::ostream & fout);
    void write_FSR_record(std::ostream & fout, int segment);
    void write_FTR_record(std::ostream & fout);
    void write_DTR_record(std::ostream & fout);
};




#endif
// end of file

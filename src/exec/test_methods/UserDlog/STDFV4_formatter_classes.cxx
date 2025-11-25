/////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mark Zimarowski
// STDFV4_formatter_classes.cxx  --
//
//     Classes for outputting the contents of STDF record structures in
//     various formats.
//
//     This file currently contains three derived formatter classes:
//
//       1. binary_STDF_formatter.  Outputs STDF records in the standard STDF
//                                  (version 4) binary format.
//       2. ascii_STDF_formatter.   Outputs STDF records in a humanly readible
//                                  ascii format.
//       3. ATDF_formatter.         Outputs data in standard ATDF ascii
//                                  format (basically an unformatted ascii
//                                  dump of the record contents).
//
//
// Revision History:
//
//     000825  zim     Initial revision (code culled from STDFV4_BinaryDL.cxx
//                     and enVisionDList.cxx).
//
//////////////////////////////////////////////////////////////////////

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <alloca.h>
#include <errno.h>
#include <time.h>
#include <STDFV4_formatter_classes.hxx>
#include "mtplib/evx_typedefs.hxx"
#include <iomanip>
#include <cstdio>
#include <string>

using namespace std;

namespace {
    // check bit6 = 0 & bit7 = 1
    inline bool testFailed(b1_bit_encoded test_flg) { return ((test_flg & 0xc0) == 0x80); }
}


const int SL_STDF_MAX_SITE = 256; // SPR 158396
const int SL_STDF_HEAD_SKIP = 16; // SPR 158396

//////////////////////////////////////////////////////////////////////
//
// Supporting classes...
//
//////////////////////////////////////////////////////////////////////

// ParametricTestData class.  Used by the  ascii_STDF_formatter to buffer
// parametric test results when generating data in multicolumn format.

ParametricTestData::ParametricTestData()
    : initialized(FALSE), fails_only(FALSE), test_num(0)
{
    for (int i = 0; i <= ev_MaxSite; i++)
    {
        SiteData[i] = NULL;
    }

    multi = FALSE;
    test_txt[0] = 0;
}

ParametricTestData::~ParametricTestData()
{
    for (int i = 0; i <= ev_MaxSite; i++)
        if (SiteData[i])
            delete SiteData[i];
}

void ParametricTestData::ClearSiteData()
{
    for (int i = 0; i <= ev_MaxSite; i++)
    {
        if (SiteData[i])
        {
            memset(SiteData[i], 0, sizeof(MPR_pin_data));
        }
        valid_record[i] = FALSE;
    }
}

void ParametricTestData::ClearSiteData(int site)
{
    if (site >= 0 && site <= ev_MaxSite)
    {
        if (SiteData[site])
        {
            memset(SiteData[site], 0, sizeof(MPR_pin_data));
        }
        valid_record[site] = FALSE;
    }
}

void ParametricTestData::AddSiteData(int site)
{
    if (site >= 0 && site <= ev_MaxSite)
    {
        if (!SiteData[site])
        {
            SiteData[site] = new MPR_pin_data;
        }
        ClearSiteData(site);
    }
}

char ParametricTestData::get_stat(int site, int index)
{
    if (site >= 0 && site <= ev_MaxSite
        && index >= 0 && index < PMR_MAX_PIN_SIZE/2)
        return (SiteData[site]->stat_array[index]);
    else
        return '\0';
}

float ParametricTestData::get_rslt(int site, int index)
{
    if (site >= 0 && site <= ev_MaxSite
        && index >= 0 && index < PMR_MAX_PIN_SIZE)
        return (SiteData[site]->rslt_array[index]);
    else
        return 0.0;
}

short ParametricTestData::get_indx(int site, int index)
{
    if (site >= 0 && site <= ev_MaxSite
        && index >= 0 && index < PMR_MAX_PIN_SIZE)
        return (SiteData[site]->indx_array[index]);
    else
        return 0;
}

void ParametricTestData::UpdateSiteData(MPR_record_t *MPR,
                                        MPR_pin_data *pindata)
{
    int site = (((MPR->head_num / SL_STDF_HEAD_SKIP) * SL_STDF_MAX_SITE) + MPR->site_num);
    if (site >= 0 && site <= ev_MaxSite)
    {
        // If the SiteData struct wasn't created for this site when the SDR was
        // processed, ignore the record.  (This should never happen!)
        if (!SiteData[site])
        {
            return;  // This should never happen.
        }

        if (pindata)
        {
            memcpy(SiteData[site],
               pindata,
               sizeof(MPR_pin_data));
        }
    }
}

void ParametricTestData::Update(PTR_record_t *PTR)
{
    multi = FALSE;
    fails_only = (*((int *)&(PTR->lo_spec)) == 1) ? TRUE : FALSE;
    test_num = PTR->test_num;
    rslt_cnt = 1;
    rtn_icnt = 1;
    lo_limit = PTR->lo_limit;
    hi_limit = PTR->hi_limit;
    res_scal = PTR->res_scal;
    llm_scal = PTR->llm_scal;
    hlm_scal = PTR->hlm_scal;
    strncpy(units, PTR->units, sizeof(units));
    strncpy(c_resfmt, PTR->c_resfmt, sizeof(c_resfmt));
    strncpy(c_llmfmt, PTR->c_llmfmt, sizeof(c_llmfmt));
    strncpy(c_hlmfmt, PTR->c_hlmfmt, sizeof(c_hlmfmt));
    strncpy(test_txt,  PTR->test_txt, sizeof(test_txt));
    opt_flag = PTR->opt_flag;

    int site_num = (((PTR->head_num / SL_STDF_HEAD_SKIP) * SL_STDF_MAX_SITE) + PTR->site_num);
    result[site_num] = PTR->result;
    test_flg[site_num] = PTR->test_flg;

    ClearSiteData(site_num);   // clear MPR record arrays
    valid_record[site_num] = TRUE;
}

void ParametricTestData::Update(MPR_record_t *MPR, MPR_pin_data *pin_data)
{
    multi = TRUE;
    fails_only = (*((int *)&(MPR->lo_spec)) == 1) ? TRUE : FALSE;
    test_num = MPR->test_num;
    rslt_cnt = MPR->rslt_cnt;
    rtn_icnt = MPR->rtn_icnt;
    lo_limit = MPR->lo_limit;
    hi_limit = MPR->hi_limit;
    res_scal = MPR->res_scal;
    llm_scal = MPR->llm_scal;
    hlm_scal = MPR->hlm_scal;
    strncpy(units, MPR->units, sizeof(units));
    strncpy(c_resfmt, MPR->c_resfmt, sizeof(c_resfmt));
    strncpy(c_llmfmt, MPR->c_llmfmt, sizeof(c_llmfmt));
    strncpy(c_hlmfmt, MPR->c_hlmfmt, sizeof(c_hlmfmt));
    strncpy(test_txt, MPR->test_txt, sizeof(test_txt));
    opt_flag = MPR->opt_flag;

    int site_num = (((MPR->head_num / SL_STDF_HEAD_SKIP) * SL_STDF_MAX_SITE) + MPR->site_num);
    result[site_num] = 0;    // result field is only used for PTRs.
    test_flg[site_num] = MPR->test_flg;
    valid_record[site_num] = TRUE;

    UpdateSiteData(MPR, pin_data);
}

void ParametricTestData::DeleteSiteData()
{
    for (int i = 0; i < ev_MaxSite; i++)
    {
        delete SiteData[i];
        SiteData[i] = NULL;
        valid_record[i] = FALSE;
    }
}

boolean ParametricTestData::GetValidRecordFlag(int site)
{
    if (site >= 0 && site <= ev_MaxSite)
        return valid_record[site];

    return FALSE;
}

boolean ParametricTestData::MatchLastRec(PTR_record_t *PTR)
{
    if (multi == TRUE
        || PTR->test_num != test_num
        || PTR->lo_limit != lo_limit
        || PTR->hi_limit != hi_limit
        || strncmp(PTR->test_txt, test_txt, MAX_CN_LEN) != 0)
        return FALSE;
    else
        return TRUE;
}

boolean ParametricTestData::MatchLastRec(MPR_record_t *MPR)
{
    boolean mpr_fails_only = (*((int *)&(MPR->lo_spec)) == 1) ? TRUE : FALSE;
    if ((multi == FALSE)
        || (MPR->test_num != test_num)
        || (mpr_fails_only != fails_only)
        || (MPR->rslt_cnt != rslt_cnt)
        || (MPR->lo_limit != lo_limit)
        || (MPR->hi_limit != hi_limit)
        || (strncmp(MPR->test_txt, test_txt, MAX_CN_LEN) != 0))
        return FALSE;
    else
        return TRUE;
}


// FSR (Functional Segment Record) stuff.  There can be more than one of these active before
// they're all printed out, so they need to be dynamically allocated.

FSR_data::FSR_data()
{
    FSR.rec_typ = 50;
    FSR.rec_sub = 10;   // STDF Generic Data Record;
    FSR.ltx_typ = 15;
    FSR.ltx_sub = 22;
    FSR.seg_name[0] = '\0';
    FSR.cpm_addr[0] = '\0';
    FSR.dpm_addr[0] = '\0';                    ;
    FSR.cpm_evoa[0] = '\0';
    FSR.dpm_evoa[0] = '\0';                    ;
    if (FSR.test_flg)
        memset(FSR.test_flg, 0, LTX_FLAG_LEN);
    FSR.prog_txt[0] = '\0';
    FSR.rslt_txt[0] = '\0';
    next = NULL;
}


// Return total number of columns needed to display pin data for this segment...
int FSR_data::get_display_width()
{
    int name_len = strlen(FSR.seg_name);

    if (FSR.pin_cnt == 0)
        return 0;

    return (name_len > FSR.pin_cnt) ? name_len : FSR.pin_cnt;
}


FSR_list::FSR_list()
{
    head = NULL;
    tail = NULL;
    seg_count = 0;
}

FSR_list::~FSR_list()
{
    clear_FSR_records();
}

FSR_record_t *FSR_list::add_FSR_record()
{
    FSR_record_t *record = NULL;

    if (seg_count == 0)
    {
        head = new FSR_data;
        tail = head;
    }
    else
    {
        FSR_data *temp = new FSR_data;
        tail->SetNext(temp);
        tail = temp;
    }
    record = tail->get_FSR_record();
    seg_count++;
    return record;
}


FSR_data *FSR_list::get_FSR_data(int index)
{
    int i = 0;
    FSR_data *data = head;

    for (i = 0; i < index; i++)
    {
        if (data == NULL)
            break;

        data = data->GetNext();
    }

    return data;
}


FSR_record_t *FSR_list::get_FSR_record(int index)
{
    FSR_data *data = get_FSR_data(index);

    if (data)
        return data->get_FSR_record();
    else
        return NULL;
}


void FSR_list::clear_FSR_records()
{
    FSR_data *data = head;
    FSR_data *temp;

    while (data)
    {
        temp = data;
        data = data->GetNext();
        delete temp;
    }
    head = NULL;
    tail = NULL;
    seg_count = 0;
}


void FSR_list::clear_last_FSR_record()
{
    FSR_data *data;

    switch (seg_count)
    {
      case 0:
        break;

      case 1:
        delete head;
        head = NULL;
        tail = NULL;
        seg_count = 0;
        break;

      default:
        data = head;
        while (data && data->GetNext() != tail)
        {
            data = data->GetNext();
        }
        data->SetNext(NULL);
        delete tail;
        tail = data;
        seg_count--;
    }
}


void FSR_list::update(int test_num, int head_num, int site,
                      unsigned short *rtn_indx, char *fail_pins)
{
    int i, j, pin_index, pin_byte, pin_bit, fail_count;
    FSR_record_t *curr_FSR;

    for (i = 0; i < seg_count; i++)
    {
        curr_FSR = get_FSR_record(i);
        curr_FSR->test_num = test_num;
        curr_FSR->head_num = head_num;
        curr_FSR->site_num = site;

        fail_count = 0;

        for (j = curr_FSR->pin_off;
             j < curr_FSR->pin_off + curr_FSR->pin_cnt;
             j++)
        {
            pin_index = rtn_indx[j];
            pin_byte = pin_index / 8;
            pin_bit = pin_index % 8;
            if (fail_pins[pin_byte] & (1 << pin_bit))
                fail_count++;
        }
        curr_FSR->num_fail = fail_count;
    }
}


// Return number of columns needed to display one or all segments...
int FSR_list::get_display_width(int index)
{
    int width;

    if (index >= seg_count)
        return 0;

    if (index >= 0)
    {
        FSR_data *data = get_FSR_data(index);
        width = data->get_display_width();
    }
    else // index defaults to -1: return total width needed for all segments...
    {
        int i;
        int segments = 0;
        width = 0;

        for (i = 0; i < seg_count; i++)
        {
            FSR_data *data = get_FSR_data(i);
            int seg_width = data->get_display_width();
            if (seg_width)
            {
                width += seg_width;
                segments++;
            }
        }
        if (width > 0)
            width += (segments - 1);  // add room for spaces between segments
    }
    return width;
}


//////////////////////////////////////////////////////////////////////
//
// base_STDF_formatter - base class for all formatter classes...
//
//////////////////////////////////////////////////////////////////////

base_STDF_formatter::base_STDF_formatter(const string & formatter_name,
                                         const string & formatter_rev)
    : PMR_names(PMR_MAX_PIN_SIZE + 1)
    , FAR_record{}
    , ATR_record{}
    , MIR_record{}
    , MRR_record{}
    , PCR_record{}
    , HBR_record{}
    , SBR_record{}
    , PMR_record{}
    , PGR_record{}
    , RDR_record{}
    , SDR_record{}
    , WIR_record{}
    , WRR_record{}
    , WCR_record{}
    , PIR_record{}
    , PRR_record{}
    , TSR_record{}
    , PTR_record{}
    , MPR_record{}
    , FTR_record{}
    , BPS_record{}
    , EPS_record{}
    , GDR_record{}
    , DTR_record{}
    , PSR_record{}
{
    // STDF record struct initializations...

#if defined(LINUX)
    FAR_record.cpu_type = 2;    // Cpu type: 1 = Sun, 2 = IBM PC
#else
    FAR_record.cpu_type = 1;
#endif
    FAR_record.stdf_ver = 4;

    FAR_record.rec_typ =  0;     FAR_record.rec_sub = 10;
    ATR_record.rec_typ =  0;     ATR_record.rec_sub = 20;

    MIR_record.rec_typ =  1;     MIR_record.rec_sub = 10;
    MRR_record.rec_typ =  1;     MRR_record.rec_sub = 20;
    PCR_record.rec_typ =  1;     PCR_record.rec_sub = 30;
    HBR_record.rec_typ =  1;     HBR_record.rec_sub = 40;
    SBR_record.rec_typ =  1;     SBR_record.rec_sub = 50;
    PMR_record.rec_typ =  1;     PMR_record.rec_sub = 60;
    PGR_record.rec_typ =  1;     PGR_record.rec_sub = 62;
    //  PLR_record.rec_typ =  1;     PLR_record.rec_sub = 63;
    RDR_record.rec_typ =  1;     RDR_record.rec_sub = 70;
    SDR_record.rec_typ =  1;     SDR_record.rec_sub = 80;

    WIR_record.rec_typ =  2;     WIR_record.rec_sub = 10;
    WRR_record.rec_typ =  2;     WRR_record.rec_sub = 20;
    WCR_record.rec_typ =  2;     WCR_record.rec_sub = 30;

    PIR_record.rec_typ =  5;     PIR_record.rec_sub = 10;
    PRR_record.rec_typ =  5;     PRR_record.rec_sub = 20;

    TSR_record.rec_typ = 10;     TSR_record.rec_sub = 30;

    PTR_record.rec_typ = 15;     PTR_record.rec_sub = 10;
    MPR_record.rec_typ = 15;     MPR_record.rec_sub = 15;
    FTR_record.rec_typ = 15;     FTR_record.rec_sub = 20;

    BPS_record.rec_typ = 20;     BPS_record.rec_sub = 10;
    EPS_record.rec_typ = 20;     EPS_record.rec_sub = 20;

    GDR_record.rec_typ = 50;     GDR_record.rec_sub = 10;
    DTR_record.rec_typ = 50;     DTR_record.rec_sub = 30;

    MIR_record.setup_t = 0;

    // initialize record type enable flags...
    set_enabled(FAR_REC, TRUE);
    set_enabled(ATR_REC, FALSE);
    set_enabled(MIR_REC, TRUE);
    set_enabled(PCR_REC, TRUE);
    set_enabled(HBR_REC, TRUE);
    set_enabled(SBR_REC, TRUE);
    set_enabled(PMR_REC, TRUE);
    set_enabled(PGR_REC, TRUE);
    set_enabled(PLR_REC, FALSE);
    set_enabled(RDR_REC, TRUE);
    set_enabled(SDR_REC, TRUE);
    set_enabled(WIR_REC, TRUE);
    set_enabled(WRR_REC, TRUE);
    set_enabled(WCR_REC, TRUE);
    set_enabled(PIR_REC, TRUE);
    set_enabled(PRR_REC, TRUE);
    set_enabled(TSR_REC, TRUE);
    set_enabled(PTR_REC, TRUE);
    set_enabled(MPR_REC, TRUE);
    set_enabled(FTR_REC, TRUE);
    set_enabled(BPS_REC, FALSE);
    set_enabled(EPS_REC, FALSE);
    set_enabled(GDR_REC, FALSE);
    set_enabled(DTR_REC, TRUE);
    set_enabled(MRR_REC, TRUE);

    // initialize LTX-specific record types...
    PSR_record.rec_typ = 50;     PSR_record.rec_sub = 10;
    PSR_record.ltx_typ = 15;     PSR_record.ltx_sub = 21;
    PSR_record.data_a = NULL;
    PSR_record.data_b = NULL;

    // FSR records are created dynamically.
    //   Their type fields are initialized when they are created.

    set_enabled(PSR_REC, TRUE);
    set_enabled(FSR_REC, TRUE);


    PMR_max_index = 0;
    PGR_count = 0;

    dlog_program_name = formatter_name;
    dlog_program_rev = formatter_rev;

    PMR_clear_pins();
    PGR_clear_pins();
    MPR_clear_results();
}


base_STDF_formatter::~base_STDF_formatter()
{
    PMR_clear_pins();
}

// Methods for manipulating arrays...
boolean base_STDF_formatter::PMR_add_pin(const int index, string pin_name)
{
    int zeroBasedIndex = index - 1;
    if ((PMR_record.pmr_indx > 0)
        && (PMR_record.pmr_indx <= PMR_MAX_PIN_SIZE))
    {
        PMR_names[zeroBasedIndex] = pin_name;

        if (PMR_record.pmr_indx > PMR_max_index)
            PMR_max_index = PMR_record.pmr_indx;

        return TRUE;
    }
    return FALSE;
}

const string base_STDF_formatter::PMR_get_pin(const int index)
{
    int zeroBasedIndex = index - 1;
    if (zeroBasedIndex >= 0 && zeroBasedIndex < PMR_names.size())
	    return PMR_names[zeroBasedIndex];
    else
        return "";
}

void base_STDF_formatter::PMR_clear_pins()
{
    PMR_names.clear();
    PMR_names.resize(PMR_MAX_PIN_SIZE + 1);
    PMR_max_index = 0;
}

int base_STDF_formatter::PGR_add_pin(int PMR_index)
{
    if(PGR_count < PMR_MAX_PIN_SIZE)
    {
        PGR_pins[++PGR_count] = PMR_index;
        return PGR_count;
    }
    else
        return 0;
}

int base_STDF_formatter::PGR_get_pin(int index)
{
    if (index > 0 && index <= PMR_MAX_PIN_SIZE)
        return(PGR_pins[index]);
    else
        return 0;
}

void base_STDF_formatter::PGR_clear_pins()
{
    memset(PGR_pins, 0, sizeof(PGR_pins));
    PGR_count = 0;
}


// MPR_add_stat adds one full char per call (i.e,, TWO MPR stat fields).
// It is up to the calling program to calculate the correct value for BOTH
// halves of the "stat" char before calling this method.
boolean base_STDF_formatter::MPR_add_stat(int index, char stat)
{
    if(index >= 0 && index < (PMR_MAX_PIN_SIZE/2))
    {
        MPRdata.stat_array[index] = stat;
        return TRUE;
    }
    else
        return FALSE;
}

boolean base_STDF_formatter::MPR_add_rslt(int index, float rslt)
{
    if(index >= 0 && index < PMR_MAX_PIN_SIZE)
    {
        MPRdata.rslt_array[index] = rslt;
        return TRUE;
    }
    else
        return FALSE;
}

boolean base_STDF_formatter::MPR_add_indx(int index, short indx)
{
    if(index >= 0 && index < PMR_MAX_PIN_SIZE)
    {
        MPRdata.indx_array[index] = indx;
        return TRUE;
    }
    else
        return FALSE;
}

char base_STDF_formatter::MPR_get_stat(int index)
{
    if(index >= 0 && index < PMR_MAX_PIN_SIZE/2)
        return (MPRdata.stat_array[index]);
    else
        return '\0';
}

float base_STDF_formatter::MPR_get_rslt(int index)
{
    if(index >= 0 && index < PMR_MAX_PIN_SIZE)
        return (MPRdata.rslt_array[index]);
    else
        return 0.0;
}

short base_STDF_formatter::MPR_get_indx(int index)
{
    if(index >= 0 && index < PMR_MAX_PIN_SIZE)
        return (MPRdata.indx_array[index]);
    else
        return 0;
}

void base_STDF_formatter::MPR_clear_results()
{
    memset(&MPRdata, 0, sizeof(MPRdata));
}


void base_STDF_formatter::clear_PSR_record()
{
    PSR_record.rec_len = 36;
    PSR_record.fld_cnt = 11;
    PSR_record.test_num = 0;
    PSR_record.head_num = 1;
    PSR_record.site_num = 1;
    if (PSR_record.test_flg)
        memset(PSR_record.test_flg, 0, LTX_FLAG_LEN);
    PSR_record.pin_cnt = 0;
    PSR_record.datA_cnt = 0;
    PSR_record.datB_cnt = 0;
    if (PSR_record.data_a)
    {
        delete [] (PSR_record.data_a);
        PSR_record.data_a = NULL;
    }
    if (PSR_record.data_b)
    {
        delete [] (PSR_record.data_b);
        PSR_record.data_b = NULL;
    }
    PSR_record.prog_txt[0] = '\0';
    PSR_record.rslt_txt[0] = '\0';
}


void base_STDF_formatter::clear_FSR_records()
{
    FSR_records.clear_FSR_records();
}

void base_STDF_formatter::clear_last_FSR_record()
{
    FSR_records.clear_last_FSR_record();
}

FSR_record_t *base_STDF_formatter::add_FSR_record()
{
    return FSR_records.add_FSR_record();
}

FSR_record_t *base_STDF_formatter::get_FSR(int index)
{
    return FSR_records.get_FSR_record(index);
}

// update_FSR_data() updates the individual FSR records with data from the FTR record.  This
// routine must be called once after the FSR and FTR record structs have been populated but
// before the FSR records are actually written out.
void base_STDF_formatter::update_FSR_data()
{
    FSR_records.update(FTR_record.test_num, FTR_record.head_num,
                       FTR_record.site_num, FTR_record.rtn_indx, FTR_record.fail_pin);
}


//////////////////////////////////////////////////////////////
// Some text formatting utilities used by the ASCII formatter:

// return a string of length "size" filled with character "c"
static string fill_string(const char c, int size)
{
    return string(size, c);
}

// return a blank-padded string of length "total_width" with substring "text" centered
// within it.
static string center_string(string text, int total_width)
{
    static string ret;
    int padLen = total_width - text.length();
    if (padLen <= 0)
        return text;
    int padSide = padLen / 2;
    ret = string(padSide, ' ') + text + string(padSide, ' ');

    // pad length is odd, we will be short on space. so add another
    if (ret.length() < total_width)
        ret += ' ';

    return ret;
}


//////////////////////////////////////////////////////////////////////
//
// ascii_STDF_formatter - outputs records in ASCII format.
//
//////////////////////////////////////////////////////////////////////

ascii_STDF_formatter::ascii_STDF_formatter(const string & formatter_name,
                                           const string & formatter_rev)
  : base_STDF_formatter(formatter_name, formatter_rev)
  , mc_hdr_1()
  , mc_hdr_2()
  , sc_hdr_1()
  , sc_hdr_2()
  , last_TSR_name()
  , last_test_object()
{
    last_rec_type = MAX_STDF_REC;
    last_TSR_num = -1;
    memset(last_FTR_rtn_indx, 0, sizeof(last_FTR_rtn_indx));

    // override base class defaults for record type enable flags...
    FTR_column_header = FALSE;
    multicolumn = FALSE;
    set_enabled(ATR_REC, FALSE);
    set_enabled(BPS_REC, FALSE);
    set_enabled(EPS_REC, FALSE);
    set_enabled(GDR_REC, FALSE);
    set_enabled(PGR_REC, FALSE);
    set_enabled(PIR_REC, FALSE);
    set_enabled(PLR_REC, FALSE);
    set_enabled(PMR_REC, FALSE);
    set_enabled(RDR_REC, FALSE);
}


// Utility routines...
void ascii_STDF_formatter::format_value(int invalid, ostream & ostr,
                                        const float value, const char *units,
                                        const char *num_format, const int scaling_exp)
{
    char prefixes[] = "PTGMK=munpf";
    char format[256] {};
    char buf[512] {};

    if(invalid)
    {
        // value is invalid.  Figure out the combined field width for the
        // value and units and set the string to an empty string of that
        // length.
        int numwidth = 0;
        int i = 0;

        while (!isdigit(num_format[i]))
            i++;

        numwidth = strtol(num_format + i, NULL, 10);
        snprintf(format, sizeof(format), "%%%ds %%%ds", numwidth, MAX_UNIT_LEN);

        snprintf(buf, sizeof(buf), format, "", "");

    }
    else
    {
        float value2 = value;
        int scaling_exp2 = scaling_exp;
        snprintf(format, sizeof(format), "%s %%-%d.%ds",
                num_format, MAX_UNIT_LEN, MAX_UNIT_LEN);

        if ((units != NULL) && (strcmp(units, "ppm") == 0)) {
            value2 = value * 1e6;
            scaling_exp2 = (scaling_exp >= -6) ? scaling_exp - 6 : -12;
        }
        if (scaling_exp2 == 0)
            snprintf(buf, sizeof(buf), format, value2, units);
        else if ((units != NULL) && (units[0] != '\0') && (units[0] == '%') && (scaling_exp2 == 2))
        {
            snprintf(buf, sizeof(buf), format, value2 * 1e2, units);
        }
        else
        {
            char newunits[256] {};
            snprintf(newunits, sizeof(newunits), "%c%s",  prefixes[(scaling_exp2)/3 + 5], units);
            snprintf(buf, sizeof(buf), format,
                    value2 * pow(10, scaling_exp2), newunits);
        }
    }
    ostr << buf;
}

void ascii_STDF_formatter::convert_time(u4_integer timein, ostream & timeout)
{
    time_t working_time = (time_t)timein;
    char time_buf[128];

    if (getenv("LTX_STDF_GMT_TIME") != NULL)
    {
        // The variable is set, so time is in GMT Epoch Secs (old way)
        // Convert using the standard localtime_r conversion.
        timeout << ctime_r(&working_time, time_buf); 
    }
    else
    {
        // Time is in localtime_r Epoch Sec (STDF spec way)
        // Convert using gmtime() to avoid timezone conversion
        struct tm t;
        struct tm *tmp = &t;
        timeout << asctime_r(gmtime_r(&working_time, tmp), time_buf); 
    }
}

void ascii_STDF_formatter::set_pin_name_format()
{
    int len;
    max_pin_name_length = DFLT_PIN_NAME_LEN;
    for (int i = 1; i <= PMR_return_max_index(); i++)
    {
        len = PMR_get_pin(i).length();
        if (len > max_pin_name_length)
            max_pin_name_length = len;
    }
    char buf[max_pin_name_length];
    snprintf(buf, sizeof(buf), "%%-%d.%ds", max_pin_name_length, max_pin_name_length);
    pin_name_format = buf;
}


void ascii_STDF_formatter::write_pin_name_header(ostream & fout, int indent)
{
    int i, k;
    int length = 0;
    int maxlength = 0;
    int offset = 0;
    char num_segments = FSR_records.get_FSR_count();
    string pin_name;
    char format[12];

    int lineSize = FSR_records.get_display_width(-1);
    if (lineSize < PMR_MAX_PIN_SIZE + 1)
        lineSize = PMR_MAX_PIN_SIZE + 1;
    string line;
    line.resize(lineSize);


    // If this is a multiple domain test, print out the segment names first...
    if (num_segments > 0)
    {
        int seg;
        char top_separator[PMR_MAX_PIN_SIZE+1];
        char bot_separator[PMR_MAX_PIN_SIZE+1];
        char *startlineptr = &(line[0]);
        char *lineptr = &(line[0]);
        char *topsepptr = &top_separator[0];
        char *botsepptr = &bot_separator[0];
        int pin_count = 0;
        int seg_width = 0;

        memset(top_separator, ' ', sizeof(top_separator));
        memset(bot_separator, ' ', sizeof(bot_separator));
        int linePtrMoveWidth = 0;
        for (seg = 0; seg < num_segments; seg++)
        {
            seg_width = FSR_records.get_display_width(seg);
            if (seg_width)
            {
                FSR_record_t *FSR_rec = get_FSR(seg);

                snprintf(format, sizeof(format), "%%-%ds\n", seg_width);
                snprintf(lineptr, line.length() - linePtrMoveWidth, format, FSR_rec->seg_name);

                memset(topsepptr, '-', seg_width);
                memset(botsepptr, '-', FSR_rec->pin_cnt);

                lineptr += seg_width;
                linePtrMoveWidth += seg_width;
                if (seg < (num_segments - 1))
                {
                    // allow one empty column between segments
                    *lineptr++ = ' ';
                    linePtrMoveWidth++;

                    topsepptr += (seg_width + 1);
                    botsepptr += (seg_width + 1);
                }
                else
                {
                    topsepptr += seg_width;
                    botsepptr += FSR_rec->pin_cnt;
                }
            }
        }
        *lineptr = '\0';
        *topsepptr = '\0';
        *botsepptr = '\0';

        // Don't print the column headers if there's only one unnamed segment...
        if (num_segments > 1 || strlen(get_FSR(0)->seg_name))
        {
            fout << setw(indent) << ' ' << line.c_str() << "\n";
            fout << setw(indent) << ' ' << top_separator << "\n";
        }

        // Next, calculate the number of rows we'll need for the pin names...
        for (seg = 0; seg < FSR_records.get_FSR_count(); seg++)
        {
            FSR_record_t *FSR_rec = get_FSR(seg);
            for (k = 0; k < FSR_rec->pin_cnt; k++)
            {
                pin_name = PMR_get_pin(FTR_record.rtn_indx[FSR_rec->pin_off + k]);

                length = pin_name.length();

                if (length > maxlength)
                    maxlength = length;
            }
        }

        // ...now print the actual pin names...
        for (i = 0; i < maxlength; i++)
        {
            lineptr = &line[0];
            for (seg = 0; seg < FSR_records.get_FSR_count(); seg++)
            {
                FSR_record_t *FSR_rec = get_FSR(seg);
                if (FSR_rec->pin_cnt)
                {
                    seg_width = FSR_records.get_display_width(seg);

                    for (k = 0; k < seg_width; k++)
                    {
                        if (k < FSR_rec->pin_cnt)
                        {
                            pin_name = PMR_get_pin(FTR_record.rtn_indx[FSR_rec->pin_off + k]);

                            offset = maxlength - pin_name.length();

                            if (i >= offset)
                                *(lineptr + k) = pin_name[i - offset];
                            else
                                *(lineptr + k) = ' ';
                        }
                        else
                        {
                            // If the segment name is longer than the number of pins in the
                            // segment, we have to pad out the remaining columns...
                            *(lineptr + k) = ' ';
                        }
                    }
                    lineptr += seg_width;
                    *(lineptr++) = ' ';    // add empty column between segments
                }
            }
            *lineptr = '\0';
            fout << setw(indent) << ' ' << line.c_str() << "\n";

        }
        fout << setw(indent) << ' ' << bot_separator << "\n";
    }
    else  // No segment data defined.  Use the traditional format...
    {
        for (k = 0; k < FTR_record.rtn_icnt; k++)
        {
            pin_name = PMR_get_pin(FTR_record.rtn_indx[k]);

            length = pin_name.length();

            if (length > maxlength)
                maxlength = length;
        }

        for (i = 0; i < maxlength; i++)
        {
            for (k = 0; k < FTR_record.rtn_icnt; k++)
            {
                pin_name = PMR_get_pin(FTR_record.rtn_indx[k]);

                offset = maxlength - pin_name.length();

                if (i >= offset)
                    line[k] = pin_name[i - offset];
                else
                    line[k] = ' ';
            }
            line[k] = '\0';

            fout << setw(indent) << ' ' << line.c_str() << "\n";
        }

        // print separator line...
        fout << setw(indent) << ' ' << string(FTR_record.rtn_icnt, '-') << "\n";
    }
}


void ascii_STDF_formatter::write_FTR_header(ostream & fout)
{
    fout << "\n  Test No.  P/F  Site  Ovrd  Result Description            Test Description\n"
         << "  --------  ---  ----  ----  ------------------            ----------------\n"; 
}


void ascii_STDF_formatter::write_PTR_MPR_header(ostream & fout, const char *resfmt,
                                                const char *llmfmt,const char *hlmfmt)
{
    if(sc_hdr_1.str().empty() || sc_hdr_2.str().empty())  // regenerate header lines.
    {
        int reswidth = 0;
        int llmwidth = 0;
        int hlmwidth = 0;
        int i = 0;

        if(max_pin_name_length == 0)
            set_pin_name_format();

        while (*resfmt != '\0' && !isdigit(*resfmt))
            resfmt++;
        reswidth = strtol(resfmt, NULL, 10);

        while (*llmfmt != '\0' && !isdigit(*llmfmt))
            llmfmt++;
        llmwidth = strtol(llmfmt, NULL, 10);

        while (*hlmfmt != '\0' && !isdigit(*hlmfmt))
            hlmfmt++;
        hlmwidth = strtol(hlmfmt, NULL, 10);

        sc_hdr_1 << "  Test No.  P/F  Site  " << setw(llmwidth) << "Minimum" << "        " << setw(reswidth) << "Measured" << "        "
                 << setw(hlmwidth) << "Maximum" << "        " << left << setw(max_pin_name_length) << "Pin Name" << " Test Description\n";
        sc_hdr_2 << "  --------  ---  ----  " << setw(llmwidth) << "-------" << "        " << setw(reswidth) << "--------" << "        "
                 << setw(hlmwidth) << "-------" << "        " << left << setw(max_pin_name_length) << "--------" << " ----------------\n";
    }

    fout << "\n" << sc_hdr_1.str() << sc_hdr_2.str();
}


void ascii_STDF_formatter::write_HBR_header(ostream & fout, boolean all_sites)
{
    if (all_sites)
    {
        fout << "\nHardware Bin Summary for all Sites:\n";
    }
    else
    {
    	unsigned site_num = (HBR_record.head_num < 255) ? 
    	    (((HBR_record.head_num / SL_STDF_HEAD_SKIP) * SL_STDF_MAX_SITE) + HBR_record.site_num) : HBR_record.site_num;
    	unsigned head_num = (HBR_record.head_num < 255) ? (HBR_record.head_num % SL_STDF_HEAD_SKIP) : HBR_record.head_num;
        fout << "\nHardware Bin Summary for Head " << head_num << ", Site " << site_num << ":\n";
    }
    fout << "  HW Bin No.    P/F     Device Count    Percent     Hardware Bin Name\n"
         << "  ----------    ---     ------------    -------     -----------------\n";
}


void ascii_STDF_formatter::write_SBR_header(ostream & fout, boolean all_sites)
{
    if (all_sites)
    {
        fout << "\nSoftware Bin Summary for all Sites:\n";
    }
    else
    {
    	unsigned site_num = (SBR_record.head_num < 255) ? 
    	    (((SBR_record.head_num / SL_STDF_HEAD_SKIP) * SL_STDF_MAX_SITE) + SBR_record.site_num) : SBR_record.site_num;
    	unsigned head_num = (SBR_record.head_num < 255) ? (SBR_record.head_num % SL_STDF_HEAD_SKIP) : SBR_record.head_num;
        fout << "\nSoftware Bin Summary for Head " << head_num << ", Site " << site_num << ":\n";
    }

    fout << "  SW Bin No.    P/F     Device Count    Percent     Software Bin Name\n"
         << "  ----------    ---     ------------    -------     -----------------\n";
}


// Record output routines (public)...

void ascii_STDF_formatter::write_FAR_record(ostream & fout)
{
    int width;
    stringstream id_string;

    MCdata.DeleteSiteData();
    MCdata.rslt_cnt = 0;
    MCdata.SetInitializedFlag(FALSE);

    // Don't print header if no program name was specified...
    if (dlog_program_name.length() > 0)
    {
        id_string << dlog_program_name;

        if(dlog_program_rev.length() > 0)
        {
            id_string << ",  Version " << dlog_program_rev;
        }

        string id_string_str = id_string.str();

        fout << "\n--------------------------------------------------------------------------------\n";
        fout << setw(id_string_str.length() / 2 + 40) << id_string_str << "\n";
        fout << "--------------------------------------------------------------------------------\n";
    }
    last_rec_type = FAR_REC;
}


void ascii_STDF_formatter::write_MIR_record(ostream & fout)
{
    max_pin_name_length = 0;     // force recalculation of pin name format for PTRs/MPRs
    stringstream timeout;
    convert_time(MIR_record.start_t, timeout);
    fout << "\n" << left << setw(27) << "Program Name:" << MIR_record.job_nam << "\n"
         << setw(27) << "Start Time:" << timeout.str()
         << setw(27) << "Device Name:" << MIR_record.part_typ << "\n"
         << setw(27) << "Lot Retest:" << MIR_record.rtst_cod << "\n"
         << setw(27) << "Lot ID:" << MIR_record.lot_id << "\n"
         << setw(27) << "Sublot ID:" << MIR_record.sblot_id << "\n"
         << setw(27) << "Tester Node Name:" << MIR_record.node_nam << "\n"
         << setw(27) << "Test Head:" << static_cast<unsigned>(MIR_record.stat_num) << "\n"
         << setw(27) << "Tester Type:" << MIR_record.tstr_typ << "\n"
         << setw(27) << "Serial Number:" <<  MIR_record.serl_num << "\n"
         << setw(27) << "Operator ID: " << MIR_record.oper_nam << "\n"
         << setw(27) << "Software Version:" << MIR_record.exec_ver << "\n"
         << setw(27) << "FAB ID:" << MIR_record.proc_id << "\n"
         << setw(27) << "Active Flow:" << MIR_record.flow_id << "\n";

    last_rec_type = MIR_REC;
}


void ascii_STDF_formatter::write_MRR_record(ostream & fout)
{
    if (multicolumn)
        flush_multicolumn_data(fout);

    stringstream timeout;
    convert_time(MRR_record.finish_t, timeout);
    MCdata.SetInitializedFlag(FALSE);

    fout << "\n\nLot Finish Time:           " << timeout.str()
         << "Lot Description:           " << MRR_record.usr_desc << "\n\n";

    last_rec_type = MRR_REC;
}


void ascii_STDF_formatter::write_PCR_record(ostream & fout)
{
    string percent_str;
    string site_str;

    if (multicolumn)
        flush_multicolumn_data(fout);

    if (last_rec_type != PCR_REC)
    {
        fout << "\nDevice Count Summary:\n"
             << "  Site     Devices Tested     Devices Passed    % Passed\n"
             << "  ----     --------------     --------------    --------\n";
    }

    if(PCR_record.head_num == 255)  // all-site summary
        site_str = " ALL";
    else {
	int site_num = (((PCR_record.head_num / SL_STDF_HEAD_SKIP) * SL_STDF_MAX_SITE) + PCR_record.site_num);
        stringstream ss;
        ss << setw(4) << site_num;
        site_str = ss.str();
    }

    if (PCR_record.part_cnt)
    {
        char buf[10];
        snprintf(buf, sizeof(buf), "%6.2f", ((float)PCR_record.good_cnt / (float)PCR_record.part_cnt) * 100.0);
        percent_str = buf;
    }
    else
        percent_str = "   N/A";

    fout << "  " << site_str << "       " << setw(12) << PCR_record.part_cnt << "       " << setw(12) << PCR_record.good_cnt << "      " << percent_str << "\n";

    last_rec_type = PCR_REC;
}


void ascii_STDF_formatter::write_HBR_record(ostream & fout, float percent)
{
    boolean all_sites = (HBR_record.head_num == 255);
    string percent_str;
    string bin_cnt_str;
    static int last_site_num = -1;

    if (multicolumn)
        flush_multicolumn_data(fout);

    int site_num = (HBR_record.head_num < 255) ? 
	(((HBR_record.head_num / SL_STDF_HEAD_SKIP) * SL_STDF_MAX_SITE) + HBR_record.site_num) : HBR_record.site_num;

    if ((last_rec_type != HBR_REC)
        || (last_site_num != site_num))
        write_HBR_header(fout, all_sites);


    last_site_num = site_num;

    if (percent >= 0)
    {
        char buf[10];
        snprintf(buf, sizeof(buf), "%6.2f", percent);
        percent_str = buf;
    }
    else
        percent_str = "   N/A";

    if (HBR_record.hbin_cnt == TR_NO_INT)
        bin_cnt_str = "       N/A";
    else
    {
        stringstream ss;
        ss << setw(10) << HBR_record.hbin_cnt;
        bin_cnt_str = ss.str();
    }

    char hbin_num_buf[6];
    snprintf(hbin_num_buf, sizeof(hbin_num_buf), "%5hu", HBR_record.hbin_num);

    fout << "       " << hbin_num_buf << "     " << HBR_record.hbin_pf << "        " << bin_cnt_str
         << "     " << percent_str << "     " << HBR_record.hbin_nam << "\n";

    last_rec_type = HBR_REC;
}


void ascii_STDF_formatter::write_SBR_record(ostream & fout, float percent)
{
    boolean all_sites = (SBR_record.head_num == 255);
    string percent_str;
    char bin_num_str[6];
    string bin_cnt_str;
    static int last_site_num = -1;

    if (multicolumn)
        flush_multicolumn_data(fout);

    int site_num = (SBR_record.head_num < 255) ? 
	(((SBR_record.head_num / SL_STDF_HEAD_SKIP) * SL_STDF_MAX_SITE) + SBR_record.site_num) : SBR_record.site_num;
   
    if ((last_rec_type != SBR_REC)
        || (last_site_num != site_num))
        write_SBR_header(fout, all_sites);

    last_site_num = site_num;

    if (SBR_record.sbin_num == NOSWBIN)
        strncpy(bin_num_str, "  N/A", sizeof(bin_num_str));
    else
        snprintf(bin_num_str, sizeof(bin_num_str), "%5hu", SBR_record.sbin_num);

    if (percent >= 0)
    {
        char buf[10];
        snprintf(buf, sizeof(buf), "%6.2f", percent);
        percent_str = buf;
    }
    else
        percent_str = "   N/A";

    if (SBR_record.sbin_cnt == TR_NO_INT)
        bin_cnt_str = "       N/A";
    else
    {
        stringstream ss;
        ss << setw(10) << SBR_record.sbin_cnt;
        bin_cnt_str = ss.str();
    }

    fout << "       " << bin_num_str << "     " << SBR_record.sbin_pf << "        " << bin_cnt_str << "     " << percent_str << "     " << SBR_record.sbin_nam << "\n";

    last_rec_type = SBR_REC;
}


void ascii_STDF_formatter::write_PMR_record(ostream & fout, int num_pins)
{
    if (multicolumn)
        flush_multicolumn_data(fout);

    if (PMR_record.pmr_indx)
    {
        if (last_rec_type != PMR_REC)
        {
            fout << "\nPin Map Description:\n";

            if(num_pins >= 0)
                fout << "  Total Pin Count: " << num_pins << "\n";

            fout << "  Index       Site   Tester Channel   Pin Name\n"
                 << "  -----       ----   --------------   --------\n";

            last_rec_type = PMR_REC;
        }

	unsigned site_num = (PMR_record.head_num < 255) ? 
	    (((PMR_record.head_num / SL_STDF_HEAD_SKIP) * SL_STDF_MAX_SITE) + PMR_record.site_num) : PMR_record.site_num;
        char buf[32];
        snprintf(buf, sizeof(buf), "%-15.15s", PMR_record.chan_nam);
        fout << setw(7) << PMR_record.pmr_indx << setw(11) << site_num << "   " << buf << "  " << PMR_record.phy_nam << "\n";
    }
}


void ascii_STDF_formatter::write_PGR_record(ostream & fout)
{
    if (multicolumn)
        flush_multicolumn_data(fout);

    fout << "\nPin Group: " << PGR_record.grp_nam << "    Pin Count: " << PGR_record.indx_cnt << "\n"
         << "  Index    Pin Name\n"
         << "  -----    --------\n";

    for (int i = 1; i <= PGR_record.indx_cnt; i++)
    {
        int PMR_index = PGR_get_pin(i);
        fout << setw(7) << PMR_index << "    " << PMR_get_pin(PMR_index) << "\n";
    }
    last_rec_type = PGR_REC;
}


void ascii_STDF_formatter::write_RDR_record(ostream & fout)
{
    if (multicolumn)
        flush_multicolumn_data(fout);

    fout << "\nRetest Data:\n"
         << "  Number of Bins:         " << RDR_record.num_bins << "\n";

    // NYI - need to walk through array of retest bins and print out...
    for (int bin = 0; bin < RDR_record.num_bins; bin++)
    {
        fout << "    Retest Bin No:        " << RDR_record.rtst_bin << "\n";
    }

    last_rec_type = RDR_REC;
}


void ascii_STDF_formatter::write_SDR_record(ostream & fout)
{
    fout << "\nSite Description:\n"
         << "  Site Count:              " << static_cast<unsigned>(SDR_record.site_cnt) << "\n"
         << "  Site Numbers:           ";

    MCdata.DeleteSiteData();
    mc_hdr_1.str(string());      // force regeneration of headers
    mc_hdr_2.str(string());      // based on new site information

    sc_hdr_1.str(string());
    sc_hdr_2.str(string());

    for (int site_no = 0; site_no < SDR_record.site_cnt; site_no++)
    {
        fout << ' ' << static_cast<unsigned>(SDR_record.site_num[site_no]);
        MCdata.AddSiteData(SDR_record.site_num[site_no]);
    }
    MCdata.SetInitializedFlag(TRUE);

    fout << "\n"
         << "  Prober/Handler ID:       " << SDR_record.hand_id << "\n"
         << "  Active Adapter Board:    " << SDR_record.dib_id << "\n";

    last_rec_type = SDR_REC;
}


void ascii_STDF_formatter::write_WIR_record(ostream & fout)
{
    if (multicolumn)
        flush_multicolumn_data(fout);

    stringstream timeout;
    convert_time(WIR_record.start_t, timeout);
    fout << "\nWafer Information:\n"
         << "  Wafer ID:                " << WIR_record.wafer_id << "\n"
         << "  Start Time:              " << timeout.str();

    last_rec_type = WIR_REC;
}


void ascii_STDF_formatter::write_WRR_record(ostream & fout)
{
    if (multicolumn)
        flush_multicolumn_data(fout);

    stringstream timeout;
    convert_time(WRR_record.finish_t, timeout);
    fout << "\nWafer Results:\n"
         << "  Finish Time:             " << timeout.str()
         << "  Devices Tested:          " << setw(10) << WRR_record.part_cnt << "\n"
         << "  Passed Devices:          " << setw(10) << WRR_record.good_cnt << "\n" 
         << "  Retested Devices:        " << setw(10) << WRR_record.rtst_cnt << "\n"
         << "  Wafer ID:                " << WRR_record.wafer_id << "\n"
         << "  Fab Wafer ID:            " << WRR_record.fabwf_id << "\n"
         << "  Wafer Frame ID:          " << WRR_record.frame_id << "\n"
         << "  Wafer Mask ID:           " << WRR_record.mask_id << "\n"
         << "  User Description:        " << WRR_record.usr_desc << "\n"
         << "  Exec Description:        " << WRR_record.exc_desc << "\n";

    last_rec_type = WRR_REC;
}


void ascii_STDF_formatter::write_WCR_record(ostream & fout)
{
    if (multicolumn)
        flush_multicolumn_data(fout);

    fout << "\nWafer Configuration:\n"
         << "  Wafer Diameter           " << setw(10) << right << fixed << setprecision(3) << WCR_record.wafr_siz << "\n"
         << "  Die Height:              " << setw(10) << right << fixed << setprecision(3) << WCR_record.die_ht << "\n"
         << "  Die Width:               " << setw(10) << right << fixed << setprecision(3) << WCR_record.die_wid << "\n"
         << "  Wafer Units:             " << setw(10) << right << static_cast<unsigned>(WCR_record.wf_units) << "\n"
         << "  Wafer Flat Orientation:           " << WCR_record.wf_flat << "\n"
         << "  XCoord-Center:           " << setw(10) << right << WCR_record.center_x << "\n"
         << "  YCoord-Center:           " << setw(10) << right << WCR_record.center_y << "\n"
         << "  PositiveXDir:                     " << WCR_record.pos_x << "\n"
         << "  PositiveYDir:                     " << WCR_record.pos_y << "\n";

    last_rec_type = WCR_REC;
}


void ascii_STDF_formatter::write_PIR_record(ostream & fout)
{
    if (multicolumn)
        flush_multicolumn_data(fout);

    if (last_rec_type != PIR_REC)
    {
        fout << "\n\n";
        last_rec_type = PIR_REC;
    }
}


void ascii_STDF_formatter::write_PRR_record(ostream & fout)
{
    char bin_num_str[6] = "  N/A";
    char x_coord_str[7] = "      ";
    char y_coord_str[7] = "      ";

    if (multicolumn)
        flush_multicolumn_data(fout);

    if(last_rec_type != PRR_REC)
    {
        fout << "\n\nDevice Results:\n"
             << "  Site  Device ID       X Coord  Y Coord   P/F  SW Bin No.    HW Bin No.  Test Count  Status  Device Description\n"
             << "  ----  ---------       -------  -------   ---  ----------    ----------  ----------  ------  ------------------\n";
    }

    if (PRR_record.soft_bin != NOSWBIN)
        snprintf(bin_num_str, sizeof(bin_num_str), "%5hu", PRR_record.soft_bin);

    if (PRR_record.x_coord != NOCOORD)
        snprintf(x_coord_str, sizeof(x_coord_str), "%6hd", PRR_record.x_coord);

    if (PRR_record.y_coord != NOCOORD)
        snprintf(y_coord_str, sizeof(y_coord_str), "%6hd", PRR_record.y_coord);

    unsigned site_num = (PRR_record.head_num < 255) ? 
	(((PRR_record.head_num / SL_STDF_HEAD_SKIP) * SL_STDF_MAX_SITE) + PRR_record.site_num) : PRR_record.site_num;

    fout << "   " << right << setw(3) << site_num << "  " << left << setw(15) << setprecision(15) << PRR_record.part_id
         << "  " << x_coord_str << "   " << y_coord_str << "    " << ((PRR_record.part_flg & (1 << 3)) ? 'F' : ' ')
         << "        " << bin_num_str << "    " << right << setw(10) << PRR_record.hard_bin << "  " << setw(10) << PRR_record.num_test
         << "  " << setw(6) << ((PRR_record.part_flg & 1) ? "RETEST" : "      ") << "  " << PRR_record.part_txt << "\n";

    last_rec_type = PRR_REC;
}


void ascii_STDF_formatter::write_TSR_record(ostream & fout,
                                            TSR_record_t *TSR_rec_ptr,
                                            boolean flags)
{
    char percent_str[7] {};
    char site_str[5] {};
    char TestID_str[11] {};
    string name_ptr;

    // No TSR's requested
    if(getenv("LTX_ASCII_TSR_NONE"))
      return;

    boolean sort_by_site = (flags & 1) ? TRUE : FALSE;
    boolean fails_percentage = (flags & 0x10000) ? TRUE : FALSE;
    boolean show_red = (flags & 0x20000) ? TRUE : FALSE;

    if (multicolumn)
        flush_multicolumn_data(fout);

    if (TSR_rec_ptr == NULL)
        TSR_rec_ptr = &TSR_record;

    // Fail only TSR's requested
    if(getenv("LTX_ASCII_TSR_FAILS") && (TSR_rec_ptr->fail_cnt == 0))
      return;

    if (TSR_rec_ptr->exec_cnt) {
        if (fails_percentage)
            snprintf(percent_str, sizeof(percent_str), "%6.2f",
                ((float)TSR_rec_ptr->fail_cnt / (float)TSR_rec_ptr->exec_cnt) * 100.0);
        else
            snprintf(percent_str, sizeof(percent_str), "%6.2f",
                ((float)(TSR_rec_ptr->exec_cnt
                         - TSR_rec_ptr->fail_cnt)
                 / (float)TSR_rec_ptr->exec_cnt) * 100.0);
    }
    else
        strncpy(percent_str, "   N/A", sizeof(percent_str));

    int site_num = (TSR_record.head_num < 255) ? 
	(((TSR_record.head_num / SL_STDF_HEAD_SKIP) * SL_STDF_MAX_SITE) + TSR_record.site_num) : TSR_record.site_num;
    if (last_rec_type != TSR_REC)
    {
        fout << "\n\nTest Result Summary:\n"
             << "  Test No.   Site  Type   Executions    Failures  % " << (fails_percentage ? "Failed" : "Passed") << "   Test Name\n"
             << "  --------   ----  ----   ----------    --------  --------   ---------\n";

        snprintf(TestID_str, sizeof(TestID_str),"%10u", (unsigned)TSR_rec_ptr->test_num);
	if (TSR_rec_ptr->head_num == 255)
	     strncpy(site_str, "ALL", sizeof(site_str));
	else {
	    snprintf(site_str, sizeof(site_str), "%4u", (unsigned)site_num);
	}
        name_ptr = TSR_rec_ptr->test_nam;
    }
    else
    {
        if (sort_by_site)
        {
            snprintf(TestID_str, sizeof(TestID_str), "%10u", TSR_rec_ptr->test_num);
            name_ptr = TSR_rec_ptr->test_nam;

            if ((last_TSR_num == site_num) && (show_red == FALSE))
                strncpy(site_str, "   ", sizeof(site_str));
            else if(TSR_rec_ptr->head_num == 255)
                strncpy(site_str, "ALL", sizeof(site_str));
            else
                snprintf(site_str, sizeof(site_str), "%4u", (unsigned)site_num);
        }
        else
        {
            if ((last_TSR_num != TSR_rec_ptr->test_num) || show_red)
            {
                snprintf(TestID_str, sizeof(TestID_str), "%10u", TSR_rec_ptr->test_num);
                name_ptr = TSR_rec_ptr->test_nam;
            }
            else
            {
                strncpy(TestID_str, "          ", sizeof(TestID_str));

                if (strcmp(last_TSR_name.c_str(), TSR_rec_ptr->test_nam) == 0)
                    name_ptr.clear();
                else
                    name_ptr = TSR_rec_ptr->test_nam;
            }

            snprintf(site_str, sizeof(site_str), "%4hu", site_num);
        }
    }

    fout << TestID_str << "   " << setw(4) << site_str << "    " << TSR_rec_ptr->test_typ << "    " << setw(10) << TSR_rec_ptr->exec_cnt
         << "  " << setw(10) << TSR_rec_ptr->fail_cnt << "    " << percent_str << "   " << name_ptr << "\n";

    if (sort_by_site)
    {
        last_TSR_num = site_num;
    }
    else
    {
        last_TSR_num = TSR_rec_ptr->test_num;
        last_TSR_name = TSR_rec_ptr->test_nam;
    }

    last_rec_type = TSR_REC;
}


void ascii_STDF_formatter::write_PTR_record(ostream & fout)
{
    stringstream res_string;
    stringstream llim_string;
    stringstream hlim_string;

    char test_txt[MAX_CN_LEN+1] = "";
    char *token = NULL;
    char pin_name[MAX_CN_LEN+1] = "";
    char test_object[MAX_CN_LEN+1] = "";
    int token_count = 1;

    if (multicolumn && MCdata.GetInitializedFlag())
    {
        // If this record doesn't match the last, flush the old data and
        // buffer the new...
        if (!MCdata.MatchLastRec(&PTR_record))
            flush_multicolumn_data(fout);

        MCdata.Update(&PTR_record);
        return;
    }

			// fails only is hidden in the invalid lo_spec field
    boolean fails_only = (*((int *)&PTR_record.lo_spec) == 1) ? TRUE : FALSE;

    if (fails_only && !testFailed(PTR_record.test_flg))
	return;					// don't print anything on passes in fail only mode

    res_string.str(string());
    format_value(PTR_record.test_flg & RESULT_INVALID,
                 res_string,
                 PTR_record.result,
                 PTR_record.units,
                 PTR_record.c_resfmt,
                 PTR_record.res_scal);

    llim_string.str(string());
    format_value(PTR_record.opt_flag & NO_LO_LIMIT,
                 llim_string,
                 PTR_record.lo_limit,
                 PTR_record.units,
                 PTR_record.c_llmfmt,
                 PTR_record.llm_scal);

    hlim_string.str(string());
    format_value(PTR_record.opt_flag & NO_HI_LIMIT,
                 hlim_string,
                 PTR_record.hi_limit,
                 PTR_record.units,
                 PTR_record.c_hlmfmt,
                 PTR_record.hlm_scal);

    // Use strtok() to extract the enVision ObjectName from the test_txt field so we can
    // determine whether we need to print a new header row. (We'll look for both the old
    // ("|") and new ("/") test_txt delimiters.)
    strncpy(test_txt, PTR_record.test_txt, sizeof(test_txt));
    test_txt[MAX_CN_LEN] = '\0';

    // a delimiter at the end implies no pin name.  We'll force strtok to treat it as an
    // empty field by appending a space...
    int len = strlen(test_txt);
    if (test_txt[len-1] == '/' || test_txt[len-1] == '|')
        strcat(test_txt, " ");

    char* l;
    token = strtok_r(test_txt, "/|", &l);
    while (token != NULL)
    {
        if (token_count == 2)
        {
            strncpy(test_object, token, sizeof(test_object));
        }
        token = strtok_r(NULL, "/|", &l);
        if (token)
            token_count++;
    }

    // If there aren't exactly 4 fields in the test_txt, we can't assume the second is the
    // object name...)
    if (token_count != 4)
        strncpy(test_object, "", sizeof(test_object));

    if(((last_rec_type != PTR_REC) && (last_rec_type != MPR_REC))
        || strcmp(test_object, last_test_object) != 0)
    {
        write_PTR_MPR_header(fout, PTR_record.c_resfmt,
                             PTR_record.c_llmfmt, PTR_record.c_hlmfmt);
        strncpy(last_test_object, test_object, sizeof(last_test_object));
    }

    // enVision stores the pin name at the end of the test_txt field,
    // delimited by a slash ('/').  Here we Extract the pin name from the
    // test_txt field so we can show it in its own column...
    strncpy(test_txt, PTR_record.test_txt, sizeof(test_txt));
    test_txt[MAX_CN_LEN] = '\0';

    if ((token = strrchr(test_txt, '/')))
    {
        *token = '\0';   // terminate test_txt before the pin name
        token++;         // skip over the delimiter...
        snprintf(pin_name, sizeof(pin_name), pin_name_format.c_str(), token);
    }
    // '/' not found.  Now we'll Look for old enVision delimiter.(" | ")
    else if ((token = strrchr(test_txt, '|')))
    {
        *token = '\0';
        token += 2;       // skip over the delimiter and following space (" | ")...
        snprintf(pin_name, sizeof(pin_name), pin_name_format.c_str(), token);
    }
    else  // No delimiter - we're probably reading a non-enVision .std file.
        snprintf(pin_name, sizeof(pin_name), pin_name_format.c_str(), "");

    unsigned site_num = (PTR_record.head_num < 255) ? 
	(((PTR_record.head_num / SL_STDF_HEAD_SKIP) * SL_STDF_MAX_SITE) + PTR_record.site_num) : PTR_record.site_num;

    fout << setw(10) << right << PTR_record.test_num << "   " << (testFailed(PTR_record.test_flg) ? 'F' : ' ') << "    "
         << setw(3) << right << site_num << "  " << llim_string.str() << ' ' << res_string.str() << ' ' << hlim_string.str() << ' '
         << pin_name << ' ' << test_txt << "\n";

    last_rec_type = PTR_REC;
}


void ascii_STDF_formatter::write_MPR_record(ostream & fout)
{
    int j = 0, k = 0;
    int rtn_stat_bytes = (MPR_record.rtn_icnt % 2 == 0)
                         ? (MPR_record.rtn_icnt/2)
                         : (MPR_record.rtn_icnt/2 + 1);

    stringstream res_string;
    stringstream llim_string;
    stringstream hlim_string;

    char pin_name[MAX_CN_LEN+1] = "";
    char test_txt[MAX_CN_LEN+1] = "";
    char *token = NULL;
    char test_object[MAX_CN_LEN+1] = "";
    int token_count = 1;

    if (multicolumn & MCdata.GetInitializedFlag())
    {
        if (!MCdata.MatchLastRec(&MPR_record))
            flush_multicolumn_data(fout);

        MCdata.Update(&MPR_record, &MPRdata);
        return;
    }
			// fails only is hidden in the invalid lo_spec field
    boolean fails_only = (*((int *)&MPR_record.lo_spec) == 1) ? TRUE : FALSE;

    // Use strtok() to extract the enVision ObjectName from the test_txt field so we can
    // determine whether we need to print a new header row.  (We'll look for both
    // the old ("|") and new ("/") test_txt delimiters.)
    strncpy(test_txt, MPR_record.test_txt, sizeof(test_txt));
    test_txt[MAX_CN_LEN] = '\0';

    char* l;
    token = strtok_r(test_txt, "/|", &l);
    while (token != NULL)
    {
        if (token_count == 2)
        {
            strncpy(test_object, token, sizeof(test_object));
        }
        token = strtok_r(NULL, "/|", &l);
        if (token)
            token_count++;
    }

    // If there aren't exactly 3 fields in the test_txt, we can't assume the second is the
    // object name...)
    if (token_count != 3)
        strncpy(test_object, "", sizeof(test_object));

    boolean first_rec = TRUE;
    for (k = 0; k < MPR_record.rslt_cnt; k++)
    {
        char state = '\0';
        char state_ch = '\0';

        j = k / 2;
        state = (k % 2 == 0) ? (MPR_get_stat(j) & 0xf) : ((MPR_get_stat(j) >> 4) & 0xf);
	if (fails_only && (state != 0x5) && (state != 0x6))
	    continue;					// don't print anything on passes in fail only mode

        float result = MPR_get_rslt(k);

        res_string.str(string());
        format_value((result == TR_NO_FLOAT || result == TR_NO_INT),
                     res_string,
                     result,
                     MPR_record.units,
                     MPR_record.c_resfmt,
                     MPR_record.res_scal);

        switch (state)
        {
          case 0x2:
            // To make failures stand out, we won't output the 'P' for passes...
            state_ch = ' ';
            break;
          case 0x5:
          case 0x6:
            state_ch = 'F';
            break;
          default:
            state_ch = '?';
            break;
        }

        string tmp = PMR_get_pin(MPR_get_indx(k));

        if (first_rec == TRUE)
        {
    	    set_pin_name_format();
	    snprintf(pin_name, sizeof(pin_name), pin_name_format.c_str(), tmp.c_str());

    	    if(((last_rec_type != PTR_REC) && (last_rec_type != MPR_REC))
	        || strcmp(test_object, last_test_object) != 0)
	    {
	        write_PTR_MPR_header(fout, MPR_record.c_resfmt,
	                             MPR_record.c_llmfmt, MPR_record.c_hlmfmt);
	        strncpy(last_test_object, test_object, sizeof(last_test_object));
	    }
            llim_string.str(string());
            format_value(MPR_record.opt_flag & NO_LO_LIMIT,
                         llim_string,
                         MPR_record.lo_limit,
                         MPR_record.units,
                         MPR_record.c_llmfmt,
                         MPR_record.llm_scal);

            hlim_string.str(string());
            format_value(MPR_record.opt_flag & NO_HI_LIMIT,
                         hlim_string,
                         MPR_record.hi_limit,
                         MPR_record.units,
                         MPR_record.c_hlmfmt,
                         MPR_record.hlm_scal);

	    unsigned site_num = (MPR_record.head_num < 255) ? 
		(((MPR_record.head_num / SL_STDF_HEAD_SKIP) * SL_STDF_MAX_SITE) + MPR_record.site_num) : MPR_record.site_num;

            fout << setw(10) << right << MPR_record.test_num << "   " << state_ch << "    " << setw(3) << right << site_num << "  " << llim_string.str() << ' '
                 << res_string.str() << ' ' << hlim_string.str() << ' ' << pin_name << ' ' << MPR_record.test_txt << "\n";

            // Now that we've printed the first value with the limits, set the
            // limit strings blank for subsequent results...
            llim_string.str(string());
            format_value(TRUE,         // TRUE invalid flag returns blank string
                         llim_string,
                         MPR_record.lo_limit,
                         MPR_record.units,
                         MPR_record.c_llmfmt,
                         MPR_record.llm_scal);
            hlim_string.str(string());
            format_value(TRUE,
                         hlim_string,
                         MPR_record.hi_limit,
                         MPR_record.units,
                         MPR_record.c_hlmfmt,
                         MPR_record.hlm_scal);
	    first_rec = FALSE;
        }
        else
        {
            snprintf(pin_name, sizeof(pin_name), pin_name_format.c_str(), tmp.c_str());
 
            fout << "             " << state_ch << "         " << llim_string.str() << ' ' << res_string.str() << ' '
                 << hlim_string.str() << ' ' << pin_name << "\n";
        }
        last_rec_type = MPR_REC;
    }
}


void ascii_STDF_formatter::write_PSR_record(ostream &)
{
    // For the ASCII formatter, the PSR records are written out with the FTR record.
}


void ascii_STDF_formatter::write_FSR_record(ostream &, int)
{
    // For the ASCII formatter, the FSR records are written out with the FTR record.
}


void ascii_STDF_formatter::write_FTR_record_line1(ostream & fout,
                                                  const char *fail_desc,
                                                  boolean override)
{
    char test_txt[MAX_CN_LEN+1] = "";
    char *token = NULL;
    char test_object[MAX_CN_LEN+1] = "";
    int token_count = 1;

    // Use strtok() to extract the enVision ObjectName from the test_txt field so we can
    // determine whether we need to force printing of a new header row.  (We'll look for
    // both the old ("|") and new ("/") test_txt delimiters.)
    strncpy(test_txt, FTR_record.test_txt, sizeof(test_txt));
    test_txt[MAX_CN_LEN] = '\0';

    char* l;
    token = strtok_r(test_txt, "/|", &l);
    while (token != NULL)
    {
        if (token_count == 2)
        {
            strncpy(test_object, token, sizeof(test_object));
        }
        token = strtok_r(NULL, "/|", &l);
        if (token)
            token_count++;
    }

    // If there aren't exactly 3 fields in the test_txt, we can't assume the second is the
    // object name...)
    if (token_count != 3)
        strncpy (test_object, "", sizeof(test_object));

    if(strcmp(test_object, last_test_object) != 0)
    {
        // Force a new column header to be displayed...
        FTR_column_header = FALSE;
        strncpy(last_test_object, test_object, sizeof(last_test_object));
    }
    else if (last_rec_type != FTR_REC)
    {
        // Force a new column header to be displayed...
        FTR_column_header = FALSE;
    }

    if(!FTR_column_header)
    {
        write_FTR_header(fout);
        FTR_column_header = TRUE;
    }

    unsigned site_num = (FTR_record.head_num < 255) ? 
	(((FTR_record.head_num / SL_STDF_HEAD_SKIP) * SL_STDF_MAX_SITE) + FTR_record.site_num) : FTR_record.site_num;

    fout << setw(10) << right << FTR_record.test_num << "   " << (testFailed(FTR_record.test_flg) ? 'F' : ' ') << "   " << setw(3) << site_num
         << "   " << (override ? "OVRD" : "    ") << "  " << left << setw(28) << fail_desc << "  " << FTR_record.test_txt << "\n";
}


void ascii_STDF_formatter::write_FTR_pin_data(ostream & fout, char *data, int indent)
{
    if (data)
    {
        const string label = "Data: ";
        int num_segments = FSR_records.get_FSR_count();
        int padlen = indent - label.length();
        int total_len = 0;

        if (num_segments > 0)
        {
            int seg;

            total_len = FSR_records.get_display_width() + indent + 1;
            fout << string(total_len, ' ') << label;

            for (seg = 0; seg < num_segments; seg++)
            {
                FSR_record_t *FSR_rec = get_FSR(seg);
                if (FSR_rec->pin_cnt)
                {
                    fout << (data + FSR_rec->pin_off);
                }
            }
            fout << "\n";
        }
        else  // No segments defined, just print out the data...
        {
            fout << string(padlen, ' ');
            fout << label << data << "\n";
        }
    }
}


#define EVe_INVALID_SCAN_BIT  0x40000   /* needs to match define in pattern_exec.hxx */

void ascii_STDF_formatter::write_FTR_record(ostream & fout)
{
    char vect_addr[512] = "";

    char local_prog_txt[PMR_MAX_PIN_SIZE * 3] = "";
    char local_rslt_txt[PMR_MAX_PIN_SIZE * 3] = "";

    char *dpm_addr = NULL;
    char *cpm_addr = NULL;
    char *generic_addr = NULL;
    char *pat_sequence = NULL;
    int inhibit_count = -1;
    int scan_bit = -1;
    char fail_char = 'U';
    const char *fail_desc = "";
    char *data_a = NULL;
    char *data_b = NULL;

    int seg;
    int num_segments = FSR_records.get_FSR_count();

    boolean override = FALSE;
    boolean pin_header = FALSE;
    boolean pin_test = FALSE;

    char delimiter[2] = "";
    snprintf(delimiter, sizeof(delimiter), "%c", FTR_TXT_DELIM);

    if (multicolumn)
        flush_multicolumn_data(fout);

    // For enVision-generated stdf records, parse PROG_TXT and RSLT_TXT strings:
    // See generate_STDFV4_records.cxx for definition of field flags.

    pin_test = (strstr(FTR_record.test_txt, "PINS") != NULL);

    strncpy(local_prog_txt, FTR_record.prog_txt, sizeof(local_prog_txt));

    char* l;
    char *token = strtok_r(local_prog_txt, delimiter, &l);
    while (token)
    {
        // make sure token is a recognized flag...
        if (strlen(token) < 2 || token[1] != ':')
        {
            token = strtok_r(NULL, delimiter, &l);
            continue;
        }

        switch (token[0])
        {
          case 'D':
            dpm_addr = token + 2;     // Skip over "D:" flag.
            break;
          case 'C':
            cpm_addr = token + 2;
	    break;
	  case 'G':
	    generic_addr = token + 2;
	    break; 
          case 'P':
            pat_sequence = token + 2;
            break;
          case 'I':
            inhibit_count = strtol(token + 2, NULL, 10);
            break;
          case 'S':
            scan_bit = strtol(token + 2, NULL, 10);
            break;
          default:
            break;
        }
        token = strtok_r(NULL, delimiter, &l);
    }

    strncpy(local_rslt_txt, FTR_record.rslt_txt, sizeof(local_rslt_txt));
    token = strtok_r(local_rslt_txt, delimiter, &l);
    while (token)
    {
        if (strlen(token) < 2 || token[1] != ':')
        {
            token = strtok_r(NULL, delimiter, &l);
            continue;
        }

        switch (token[0])
        {
          case 'F':
            fail_char = token[2];
            break;
          case 'O':
            override = TRUE;
          case 'A':
            data_a = token + 2;
            break;
          case 'B':
            data_b = token + 2;
            break;
          case 'H':
            pin_header = TRUE;
            break;
          default:
            break;
        }
        token = strtok_r(NULL, delimiter, &l);
    }

    // If a Pin State Record was generated for this FTR, we'll use the data_a and data_b
    // strings from it instead of the RSLT_TXT field...
    if (PSR_record.pin_cnt > 0)
    {
        if (PSR_record.datA_cnt > 0)
            data_a = PSR_record.data_a;

        if (PSR_record.datB_cnt > 0)
            data_b = PSR_record.data_b;
    }

    char pin_buff[8192] = "";
    if ((data_a == NULL) && (data_b == NULL) && strlen(FTR_record.vect_nam)) {
	for (int ii = 0; ii < FTR_record.rtn_icnt; ii++) {
	    char state = FTR_record.rtn_stat[ii] & 0xF;
	    pin_buff[ii] = ((state >= 5) && (state <= 10)) ? 'F' : '.';
	}
	data_a = pin_buff;
    }
    if (FTR_record.vect_nam[0] == '\0'
        || FTR_record.opt_flag & REL_VADR_INVALID)
        strncpy(vect_addr, "", sizeof(vect_addr));
    else  // Vector name and offset are valid
    {
        if (FTR_record.rel_vadr)
            snprintf(vect_addr, sizeof(vect_addr), "%s + %u", FTR_record.vect_nam,
                    FTR_record.rel_vadr);
        else
            strncpy(vect_addr, FTR_record.vect_nam, sizeof(vect_addr));
    }

    boolean generic_addr_exists = FALSE;
    if (generic_addr != NULL)
        generic_addr_exists = TRUE;


    if (fail_char == 'c')
    {
        write_FTR_record_line1(fout, "Pattern in continuous mode", override);
    }
    else
    {
        if (testFailed(FTR_record.test_flg))  // Test failed.
        {
            switch(fail_char)
            {
              case 'S':
                write_FTR_record_line1(fout, "External sync timeout", override);
                break;
              case 'C':
                write_FTR_record_line1(fout, "Patterns in continuous mode", override);
                break;
              case 'M':
                write_FTR_record_line1(fout, "Stop fail micro-instruction", override);

                if (pin_test)
                {
                    if (num_segments > 0)
                    {
                        for (seg = 0; seg < num_segments; seg++)
                        {
                            FSR_record_t *FSR_rec = get_FSR(seg);

                            // Don't print the segment name if there's only one unnamed segment...
                            if (!strlen(FSR_rec->seg_name) && num_segments == 1)
                                fout << "\n";
                            else
                                fout << "\n" << setw(29) << ' ' << "Segment Name: " << FSR_rec->seg_name << "\n";

			    if (strlen(vect_addr))
                    fout << setw(29) << ' ' << "Count: " << FTR_record.cycl_cnt << ",  PAT: " << string(vect_addr) << "\n";
			    else if (generic_addr_exists)
                    fout << setw(29) << ' ' << "Count: " << FSR_rec->cycl_cnt << ",  PAT: " << string(EV_NS(generic_addr)) << "\n";
			    else
                    fout << setw(29) << ' ' << "Count: " << FSR_rec->cycl_cnt << ",  DPM: " << FSR_rec->dpm_addr << ",  CPM: " << FSR_rec->cpm_addr << "\n";

                            if (FSR_rec->inhb_cnt > 0)
                            {
                                fout << setw(29) << ' ' << "Inhibit Count: " << FSR_rec->inhb_cnt << "\n";
                            }
                        }
                    }
                    else  // No segments defined - use the old format...
                    {
			if (strlen(vect_addr))
                fout << setw(29) << ' ' << "Count: " << FTR_record.cycl_cnt << ",  PAT: " << string(vect_addr) << "\n";
		        else if (generic_addr_exists)
                fout << setw(29) << "Count: " << FTR_record.cycl_cnt << ",  PAT: " << string(EV_NS(generic_addr)) << "\n";
			else
                fout << setw(29) << ' ' << "Count: " << FTR_record.cycl_cnt << ",  DPM: " << string(EV_NS(dpm_addr)) << ",  CPM: " << string(EV_NS(cpm_addr)) << "\n";

                        if(inhibit_count > 0)
                        {
			    if (scan_bit == EVe_INVALID_SCAN_BIT)
                                fout << setw(29) << ' ' <<  "Inhibit Count: " << inhibit_count << ",  Scan Bit: Not supported\n";
                            else if (scan_bit > 0)
                                fout << setw(29) << ' ' << "Inhibit Count: " << inhibit_count << ",  Scan Bit: " << scan_bit << "\n";
                            else
                                fout << setw(29) << ' ' << "Inhibit Count: " << inhibit_count << "\n";
                        }
                        else
                        {
			    if (scan_bit == EVe_INVALID_SCAN_BIT)
                                fout << setw(29) << ' ' << "Scan Bit: Not supported\n";
                            else if (scan_bit > 0)
                                fout << setw(29) << ' ' << "Scan Bit: " << scan_bit << "\n";
                        }
                    }
                    fout << "\n";
                }
                break;
              case 'F':
              default:
                if (!pin_header)
                    write_FTR_record_line1(fout, "Pattern execution failed", override);

                if(FTR_record.rtn_icnt <= 0)
                    break;

                if (pin_test)
                {
                    fout << "\n";

                    if (!pin_header || (memcmp(last_FTR_rtn_indx, FTR_record.rtn_indx,
                                               sizeof(last_FTR_rtn_indx)) != 0))
                    {
                        write_pin_name_header(fout, 29);
                        FTR_column_header = FALSE;      // print a new column header for the next FTR
                        memcpy(last_FTR_rtn_indx, FTR_record.rtn_indx, sizeof(last_FTR_rtn_indx));
                    }
                    write_FTR_pin_data(fout, data_a, 29);
                    write_FTR_pin_data(fout, data_b, 29);
                }
                else
                {
                    fout << "\n";

                    if (num_segments > 0)
                    {
                        if (!pin_header || (memcmp(last_FTR_rtn_indx, FTR_record.rtn_indx,
                                                   sizeof(last_FTR_rtn_indx)) != 0))
                        {
                            write_pin_name_header(fout, 29);
                            FTR_column_header = FALSE;
                            memcpy(last_FTR_rtn_indx, FTR_record.rtn_indx, sizeof(last_FTR_rtn_indx));
                        }

                        write_FTR_pin_data(fout, data_a, 29);

                        for (seg = 0; seg < num_segments; seg++)
                        {
                            FSR_record_t *FSR_rec = get_FSR(seg);
                            if (FSR_rec->pin_cnt)
                            {
                                // Don't print the segment name if there's only one unnamed segment...
                                if (!strlen(FSR_rec->seg_name) && num_segments == 1)
                                    fout << "\n";
                                else
                                    fout << "\n" << setw(29) << ' ' << "Segment Name: " << FSR_rec->seg_name << "\n";

                                fout << setw(29) << ' ' << "Count: " << left << setw(8) << FSR_rec->cycl_cnt << "\n";
		        	if (strlen(vect_addr))
                        fout << setw(29) << ' ' << "PAT: " << string(vect_addr) << "\n";
				else if (generic_addr_exists)
                    fout << setw(29) << ' ' << "PAT: " << string(EV_NS(generic_addr)) << "\n";
				else {
                    fout << setw(29) << ' ' << "CPM: " << FSR_rec->cpm_addr << "\n"
                         << setw(29) << ' ' << "DPM: " << FSR_rec->dpm_addr << "\n";
				}
                                if (FSR_rec->inhb_cnt > 0)
                                    fout << setw(29) << ' ' << "Inhibit Count: " << FSR_rec->inhb_cnt << "\n";
                                if (FSR_rec->seg_num == 0 && scan_bit > 0) {
				    if (scan_bit == EVe_INVALID_SCAN_BIT)
                        fout << setw(29) << ' ' << "Scan Bit: Not supported\n";
				    else
                        fout << setw(29) << ' ' << "Scan Bit: " << scan_bit << "\n";
				}
                                fout << setw(29) << ' ' << "Failed Pins: " << FSR_rec->num_fail << "\n";
                            }
                        }
                    }
                    else  // No segments defined - use the old format...
                    {
                        if (!pin_header || (memcmp(last_FTR_rtn_indx, FTR_record.rtn_indx,
                                                   sizeof(last_FTR_rtn_indx)) != 0))
                        {
                            write_pin_name_header(fout, 35);
                            FTR_column_header = FALSE;
                            memcpy(last_FTR_rtn_indx, FTR_record.rtn_indx, sizeof(last_FTR_rtn_indx));
                        }

                        fout << setw(10) << ' ' << "Count: " << left << setw(8) << FTR_record.cycl_cnt;
                        write_FTR_pin_data(fout, data_a, 10);

		        if (strlen(vect_addr))
                fout << setw(10) << ' ' << "PAT: " << string(vect_addr) << "\n";
			else if (generic_addr_exists)
                fout << setw(10) << ' ' << "PAT: " << string(EV_NS(generic_addr)) << "\n";
			else {
                fout << setw(10) << ' ' << "CPM: " << string(EV_NS(cpm_addr)) << "\n"
                     << setw(10) << ' ' << "DPM: " << string(EV_NS(dpm_addr)) << "\n";
			}
                        if (inhibit_count > 0)
                            fout << setw(10) << ' ' << "Inhibit Count: " << inhibit_count << "\n";
			if (scan_bit == EVe_INVALID_SCAN_BIT)
                            fout << setw(10) << ' ' << "Scan Bit: Not supported\n";
                        else if (scan_bit > 0)
                            fout << setw(10) << ' ' << "Scan Bit: " << scan_bit << "\n";
                        fout << setw(10) << ' ' << "Failed Pins: " << FTR_record.num_fail << "\n";
                    }
                }
                break;
              case 'P':
                // This should never happen when the test_flg fail bit is set, but we'll
                // include a case for it to facilitate debugging...
                write_FTR_record_line1(fout, "Pattern execution passed", override);
                break;
            }
        }
        else  // Test passed
        {
            write_FTR_record_line1(fout, "", override);

            if (!pin_test)
            {
                if (num_segments > 0)
                {
                    for (seg = 0; seg < num_segments; seg++)
                    {
                        FSR_record_t *FSR_rec = get_FSR(seg);

                        if (strlen(FSR_rec->seg_name))
                            fout << setw(29) << ' ' << "Segment: " << FSR_rec->seg_name << "\n";

		        if (strlen(vect_addr))
                    fout << setw(29) << ' ' << "Count: " << FTR_record.cycl_cnt << ",  PAT: " << string(vect_addr) << "\n";
			else if (generic_addr_exists)
                fout << setw(29) << ' ' << "Count: " << FSR_rec->cycl_cnt << ",  PAT: " << string(EV_NS(generic_addr)) << "\n";
			else
                fout << setw(29) << ' ' << "Count: " << FSR_rec->cycl_cnt << ",  DPM: " << FSR_rec->dpm_addr << ",  CPM: " << FSR_rec->cpm_addr << "\n";

                        if(FSR_rec->inhb_cnt > 0)
                        {
			    if (num_segments == 1 && scan_bit > 0) {
			        if (scan_bit == EVe_INVALID_SCAN_BIT)
                    fout << setw(29) << ' ' << "Inhibit Count: " << FSR_rec->inhb_cnt << ",  Scan Bit: Not supported\n";
				else
                    fout << setw(29) << ' ' << "Inhibit Count: " << FSR_rec->inhb_cnt << ",  Scan Bit: " << scan_bit << "\n";
			    }
                            else
                                fout << setw(29) << ' ' << "Inhibit Count: " << FSR_rec->inhb_cnt << "\n";
                        }
                        else
                        {
			    if (num_segments == 1 && scan_bit > 0) {
			        if (scan_bit == EVe_INVALID_SCAN_BIT)
                    fout << setw(29) << ' ' << "Scan Bit: Not supported\n";
				else
                    fout << setw(29) << ' ' << "Scan Bit: " << scan_bit << "\n";
			    }
                        }
                        fout << "\n";
                    }
                }
                else  // No segments defined - use the old format...
                {
		    if (strlen(vect_addr))
                    fout << setw(29) << ' ' << "Count: " << FTR_record.cycl_cnt << ",  PAT: " << string(vect_addr) << "\n";
		    else if (generic_addr_exists)
                fout << setw(29) << ' ' << "Count: " << FTR_record.cycl_cnt << ",  PAT: " << string(EV_NS(generic_addr)) << "\n";
		    else 
                fout << setw(29) << ' ' << "Count: " << FTR_record.cycl_cnt << ",  DPM: " << string(EV_NS(dpm_addr)) << ",  CPM: " << string(EV_NS(cpm_addr)) << "\n";

                    if(inhibit_count > 0)
                    {
		        if (scan_bit > 0) {
			    if (scan_bit == EVe_INVALID_SCAN_BIT)
                    fout << setw(29) << ' ' << "Inhibit Count: " << inhibit_count << "Scan Bit: Not supported\n";
			    else
                    fout << setw(29) << ' ' << "Inhibit Count: " << inhibit_count << ",  Scan Bit: " << scan_bit << "\n";
			}
                        else
                            fout << setw(29) << ' ' << "Inhibit Count: " << inhibit_count << "\n";
                    }
                    else
                    {
		        if (scan_bit > 0) {
			    if (scan_bit == EVe_INVALID_SCAN_BIT)
                    fout << setw(29) << ' ' << "Scan Bit: Not supported\n";
			    else
                    fout << setw(29) << ' ' << "Scan Bit: " << scan_bit << "\n";
			}
                    }
                    fout << "\n";
                }
            }
#ifdef PHASE_EXEC_TOOLS
            if (TR_DEBUG(TRIGGER,BIT_15,0) && FTR_record.rtn_icnt > 0)
            {
                if (!pin_header || (memcmp(last_FTR_rtn_indx, FTR_record.rtn_indx,
                                           sizeof(last_FTR_rtn_indx)) != 0))
                {
                    write_pin_name_header(fout, 29);
                    memcpy(last_FTR_rtn_indx, FTR_record.rtn_indx, sizeof(last_FTR_rtn_indx));
                }
                write_FTR_pin_data(fout, data_a, 29);
                write_FTR_pin_data(fout, data_b, 29);
                fout << "\n";
            }
#endif
        }
    }
    last_rec_type = FTR_REC;
}


void ascii_STDF_formatter::write_DTR_record(ostream & fout)
{
    if (multicolumn)
        flush_multicolumn_data(fout);

    // if text field is empty, treat it as a newline...
    if (strlen (DTR_record.text_dat) > 1)
        fout << DTR_record.text_dat;
    else
        fout << "\n";

    last_rec_type = DTR_REC;
}

///////////////////////////////////////////////////////////////////////////////
// Multicolumn format output routines...

void ascii_STDF_formatter::write_multicolumn_header(ostream & fout)
{
    if(mc_hdr_1.str().empty() || mc_hdr_2.str().empty())  // regenerate header lines.
    {
        char *fmtptr = NULL;
        int i = 0;
        int site;
        int reswidth = 0;
        int llmwidth = 0;
        int hlmwidth = 0;

        if(max_pin_name_length == 0)
            set_pin_name_format();

        fmtptr = MCdata.c_resfmt;
        while (*fmtptr != '\0' && !isdigit(*fmtptr))
            fmtptr++;
        reswidth = strtol(fmtptr, NULL, 10);

        fmtptr = MCdata.c_llmfmt;
        while (*fmtptr != '\0' && !isdigit(*fmtptr))
            fmtptr++;
        llmwidth = strtol(fmtptr, NULL, 10);

        fmtptr = MCdata.c_hlmfmt;
        while (*fmtptr != '\0' && !isdigit(*fmtptr))
            fmtptr++;
        hlmwidth = strtol(fmtptr, NULL, 10);

        mc_hdr_1 << "  Test No. " << center_string("Minimum", llmwidth + 7) << ' ' << center_string("Maximum", hlmwidth + 7);
        mc_hdr_2 << " --------- " << fill_string('-', llmwidth + 7) << ' ' << fill_string('-', hlmwidth + 7);

        for (site = 1; site <= ev_MaxSite; site++)
        {
            if (MCdata.SiteData[site])
            {
                char temp[256];
                snprintf(temp, sizeof(temp), "Site %d", site);
                mc_hdr_1 << "  " << center_string(temp, reswidth + 9);
                mc_hdr_2 << "  " << fill_string('-', reswidth + 9);
            }
        }

        string temp = fill_string(' ', max_pin_name_length - 7);
        mc_hdr_1 << "  Pin Name" << temp;
        mc_hdr_2 << "  --------" << temp;

        temp = "Test Description";
        mc_hdr_1 << temp;
        mc_hdr_2 << fill_string('-', temp.length());
    }

    fout << "\n" << mc_hdr_1.str() << "\n" << mc_hdr_2.str() << "\n";
}


void ascii_STDF_formatter::write_multicolumn_PTR_records(ostream & fout)
{
    stringstream output_line;
    stringstream res_string;
    stringstream llim_string;
    stringstream hlim_string;
    char test_txt[MAX_CN_LEN+1] = "";
    char *pin_name = NULL;
    boolean fails_only = MCdata.GetFailsOnlyFlag();

    int site;

    if((last_rec_type != PTR_REC) && (last_rec_type != MPR_REC))
        write_multicolumn_header(fout);

    llim_string.str(string());
    format_value(MCdata.opt_flag & NO_LO_LIMIT,
                 llim_string,
                 MCdata.lo_limit,
                 MCdata.units,
                 MCdata.c_llmfmt,
                 MCdata.llm_scal);

    hlim_string.str(string());
    format_value(MCdata.opt_flag & NO_HI_LIMIT,
                 hlim_string,
                 MCdata.hi_limit,
                 MCdata.units,
                 MCdata.c_hlmfmt,
                 MCdata.hlm_scal);

    char buf[11];
    snprintf(buf, sizeof(buf), "%10u", MCdata.test_num);
    output_line << buf << ' ' << llim_string.str() << ' ' << hlim_string.str();

    for (site = 1; site <= ev_MaxSite; site++)
    {
        if (MCdata.SiteData[site] == NULL)
            continue;

	boolean suppress = FALSE;
        if (MCdata.GetValidRecordFlag(site) && testFailed(MCdata.test_flg[site]))
            output_line << "  F ";
        else {
	    if (fails_only && MCdata.GetValidRecordFlag(site)) 
		suppress = TRUE;
            output_line << "    ";
	}

        res_string.str(string());
        format_value(!MCdata.GetValidRecordFlag(site)
                     || (suppress == TRUE)
                     || (MCdata.test_flg[site] & RESULT_INVALID),
                     res_string,
                     MCdata.result[site],
                     MCdata.units,
                     MCdata.c_resfmt,
                     MCdata.res_scal);

        output_line << res_string.str();
    }

    // enVision stores the pin name at the end of the test_txt field,
    // delimited by a slash ('/').  Here we Extract the pin name from the
    // test_txt field so we can show it in its own column...
    strncpy(test_txt, MCdata.test_txt, sizeof(test_txt));
    test_txt[MAX_CN_LEN] = '\0';

    if ((pin_name = strrchr(test_txt, '/')))
    {
        *pin_name = '\0';   // terminate test_txt before the pin name
        pin_name ++;        // skip over the "/" before the pin name
    }
    // '/' not found.  Now we'll Look for old enVision delimiter.(" | ")
    else if ((pin_name = strrchr(test_txt, '|')))
    {
        *pin_name = '\0';
        pin_name += 2;    // skip over " | " before pin name.
    }

    char tmpPinName[MAX_CN_LEN + 1];
    output_line << "  ";
    snprintf(tmpPinName, sizeof(tmpPinName), pin_name_format.c_str(), pin_name ?: "");
    output_line << tmpPinName;
    output_line << ' ' << test_txt;

    fout << output_line.str() << "\n";

    last_rec_type = PTR_REC;
}

void ascii_STDF_formatter::write_multicolumn_MPR_records(ostream & fout)
{
    stringstream output_line;

    int j, k, site;
    int rtn_stat_bytes = (MCdata.rtn_icnt % 2 == 0)
                         ? (MCdata.rtn_icnt/2)
                         : (MCdata.rtn_icnt/2 + 1);

    stringstream llim_string;
    stringstream hlim_string;
    stringstream res_string;
    char state = '\0';
    float pin_result;
    int first_site = 0;
    boolean fails_only = MCdata.GetFailsOnlyFlag();

    if((last_rec_type != PTR_REC) && (last_rec_type != MPR_REC))
        write_multicolumn_header(fout);

    boolean first_row = TRUE;
    for (k = 0; k < MCdata.rslt_cnt; k++)
    {
        output_line.str(string());
        j = k / 2;
	if (fails_only) {		// check each site's data to see if any failures are present.
	    boolean has_fails = FALSE;
            for (site = 1; site <= ev_MaxSite; site++) {
            	if (MCdata.SiteData[site] == NULL)
                    continue;
                state = (k % 2 == 0) ? (MCdata.get_stat(site, j) & 0xf) : ((MCdata.get_stat(site, j) >> 4) & 0xf);
		if ((state == 0x5) || (state == 0x6)) {
		    has_fails = TRUE;
		    break;
		}
	    }
	    if (has_fails == FALSE)
		continue;		// don't print anything on passes in fails only mode
	}

        if (first_row)
        {
            llim_string.str(string());
            format_value(MCdata.opt_flag & NO_LO_LIMIT,
                         llim_string,
                         MCdata.lo_limit,
                         MCdata.units,
                         MCdata.c_llmfmt,
                         MCdata.llm_scal);

            hlim_string.str(string());
            format_value(MCdata.opt_flag & NO_HI_LIMIT,
                         hlim_string,
                         MCdata.hi_limit,
                         MCdata.units,
                         MCdata.c_hlmfmt,
                         MCdata.hlm_scal);

            char buf[11];
            snprintf(buf, sizeof(buf), "%10u", MCdata.test_num);
            output_line << buf << ' ' << llim_string.str() << ' ' << hlim_string.str();
	    first_row = FALSE;
        }
        else
        {
            // This is the blank fill for rows that have no test #/min/max strings. 
            // If the MAX_UNIT_LEN changes, this must also change. We should change
            // this fill to be dynamic instead of static... 
            output_line << "                                            ";
        }


        for (site = 1; site <= ev_MaxSite; site++)
        {
            if (MCdata.SiteData[site] == NULL)
                continue;

            if (!first_site && MCdata.GetValidRecordFlag(site))
                first_site = site;

            stringstream temp;

            state = (k % 2 == 0) ? (MCdata.get_stat(site, j) & 0xf) : ((MCdata.get_stat(site, j) >> 4) & 0xf);
            pin_result = MCdata.get_rslt(site, k);
 	    boolean suppress = fails_only ? ((state != 0x5) && (state != 0x6)) ? TRUE : FALSE : FALSE;

            res_string.str(string());
            format_value((pin_result == TR_NO_FLOAT
                          || pin_result == TR_NO_INT
                          || suppress == TRUE
                          || !MCdata.GetValidRecordFlag(site)),
                         res_string,
                         pin_result,
                         MCdata.units,
                         MCdata.c_resfmt,
                         MCdata.res_scal);

            if (!MCdata.GetValidRecordFlag(site))
                temp << "    " << res_string.str();
            else
            {
                switch (state)
                {
                  case 0x2:
                    // To make failures stand out, we'll omit the the 'P' for
                    // passes.
                    temp << "    " << res_string.str();
                    break;
                  case 0x5:
                  case 0x6: 
                    temp << "  F " << res_string.str();
                    break;
                  default:
                    temp << "  ? " << res_string.str();
                    break;
                }
            }
            output_line << temp.str();
        }

        // get pin name from first valid site...
        string pin_name;

        if (first_site < 1)
        {
            pin_name = "";
        }
        else
        {
            pin_name = PMR_get_pin(MCdata.get_indx(first_site, k));
        }

        char tmpPinName[MAX_CN_LEN + 1];
        output_line << "  ";
        snprintf(tmpPinName, sizeof(tmpPinName), pin_name_format.c_str(), pin_name.c_str());
        output_line << tmpPinName;

        if (k == 0)
        {
            output_line << ' ' << MCdata.test_txt;
        }
        output_line << "\n";
        fout << output_line.str();
    }
    last_rec_type = MPR_REC;
}

void ascii_STDF_formatter::flush_multicolumn_data(ostream & fout)
{
    if (MCdata.rslt_cnt == 0)
        return;

    if (MCdata.multi)
        write_multicolumn_MPR_records(fout);
    else
        write_multicolumn_PTR_records(fout);

    MCdata.ClearSiteData();
    MCdata.rslt_cnt = 0;
};



// end of file

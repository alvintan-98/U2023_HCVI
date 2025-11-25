#pragma once
/*************************************************************************\
* (c) Copyright 2000-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

#include <stdio.h>
#include <string.h>
#ifndef WIN32
#include <sys/param.h>
#else
#include <common_def.h>
#endif

#include "DCV_STDFV4_record_types.h"    // for FAR_record_t, etc.

namespace DCV {

#define   MAX_UNIT_LEN   6
#define   DFLT_PIN_NAME_LEN  15

#define   DFLT_FLT_FORMAT  "%9.6f"
// TestInt values are stored as floats but displayed as ints...
#define   DFLT_INT_FORMAT  "%9.0f"

enum STDF_REC_TYPE {
    FAR_REC,
    MIR_REC,
    PMR_REC,
    SDR_REC,
    PIR_REC,
    PRR_REC,
    MPR_REC,
    MRR_REC,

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
// Formatter classes...
//
//////////////////////////////////////////////////////////////////////

class base_STDF_formatter
{
  private:

    // Pin indices start at 1, element 0 is unused...
    char *PMR_names[PMR_MAX_PIN_SIZE + 1];
    int PMR_max_index;

    char *alloc_cpy(const char *str);

  protected:

    MPR_pin_data MPRdata;

    FAR_record_t  FAR_record;
    MIR_record_t  MIR_record;
    MRR_record_t  MRR_record;
    PMR_record_t  PMR_record;
    SDR_record_t  SDR_record;
    PIR_record_t  PIR_record;
    PRR_record_t  PRR_record;
    MPR_record_t  MPR_record;

    char *dlog_program_name;
    char *dlog_program_rev;

  public:

    base_STDF_formatter(const char *formatter_name,
                        const char *formatter_rev);

    ~base_STDF_formatter();

    void initialize();

    FAR_record_t *get_FAR() { return &FAR_record; }
    MIR_record_t *get_MIR() { return &MIR_record; }
    MRR_record_t *get_MRR() { return &MRR_record; }
    PMR_record_t *get_PMR() { return &PMR_record; }
    SDR_record_t *get_SDR() { return &SDR_record; }
    PIR_record_t *get_PIR() { return &PIR_record; }
    PRR_record_t *get_PRR() { return &PRR_record; }
    MPR_record_t *get_MPR() { return &MPR_record; }

    bool PMR_add_pin(const int index, const char *pin_name);
    int PMR_return_max_index() { return PMR_max_index; }
    void PMR_clear_pins();

    bool MPR_add_stat(int index, char stat);
    bool MPR_add_rslt(int index, float rslt);
    bool MPR_add_indx(int index, short indx);
    char MPR_get_stat(int index);
    float MPR_get_rslt(int index);
    short MPR_get_indx(int index);
    void MPR_clear_results();

    virtual void write_FAR_record(FILE *fout) = 0;
    virtual void write_MIR_record(FILE *fout) = 0;
    virtual void write_MRR_record(FILE *fout) = 0;
    virtual void write_PMR_record(FILE *fout, int num_pins = -1) = 0;
    virtual void write_SDR_record(FILE *fout) = 0;
    virtual void write_PIR_record(FILE *fout) = 0;
    virtual void write_PRR_record(FILE *fout) = 0;
    virtual void write_MPR_record(FILE *fout) = 0;
};


class binary_STDF_formatter : public base_STDF_formatter
{
  private:

    char output_file_name[MAXPATHLEN+1];

    int output_buffer_size;
    char *output_buffer;
    char *curr_buffer_pos;
    char *output_buffer_end;

    void writeSTDF_datafield (FILE *fout, char *address, int length);
    void writeSTDF_var_datafield (FILE *fout, char *address, int length);
    void add_data_to_buffer(FILE *fout, void *address, int length);

  public:

    void flush_output_buffer(FILE *fout);

    binary_STDF_formatter(const char *formatter_name,
                          const char *formatter_rev);

    ~binary_STDF_formatter();

    void set_output_file_name(const char *fname)
    {
            strncpy(output_file_name, fname, MAXPATHLEN);
            output_file_name[MAXPATHLEN] = '\0';
    }

    char *get_output_file_name()
    {
        return(output_file_name);
    }

    void write_FAR_record(FILE *fout);
    void write_MIR_record(FILE *fout);
    void write_MRR_record(FILE *fout);
    void write_PMR_record(FILE *fout, int num_pins = -1);
    void write_SDR_record(FILE *fout);
    void write_PIR_record(FILE *fout);
    void write_PRR_record(FILE *fout);
    void write_MPR_record(FILE *fout);
};

}; // end namespace DCV


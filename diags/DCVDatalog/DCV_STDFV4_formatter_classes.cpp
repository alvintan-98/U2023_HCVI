/*************************************************************************\
* (c) Copyright 2000-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

/////////////////////////////////////////////////////////////////////
// DCV_STDFV4_formatter_classes.cxx  --
//
//     Classes for outputting the contents of STDF record structures
//
//     This file currently contains:
//
//       1. binary_STDF_formatter.  Outputs STDF records in the standard STDF
//                                  (version 4) binary format.
//
//////////////////////////////////////////////////////////////////////

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#ifndef WIN32
#include <alloca.h>
#else
#include <malloc.h>
#endif
#include <errno.h>
#include <time.h>

#include "DCV_STDFV4_formatter_classes.hxx"

using namespace DCV;

//////////////////////////////////////////////////////////////////////
//
// base_STDF_formatter - base class for all formatter classes...
//
//////////////////////////////////////////////////////////////////////

base_STDF_formatter::base_STDF_formatter(const char *formatter_name,
                                         const char *formatter_rev)
{
    // STDF record struct initializations...

#if defined(LINUX)
    FAR_record.cpu_type = 2;    // Cpu type: 1 = Sun, 2 = IBM PC
#else
    FAR_record.cpu_type = 2;
#endif
    FAR_record.stdf_ver = 4;

    FAR_record.rec_typ =  0;     FAR_record.rec_sub = 10;

    MIR_record.rec_typ =  1;     MIR_record.rec_sub = 10;
    MRR_record.rec_typ =  1;     MRR_record.rec_sub = 20;
    PMR_record.rec_typ =  1;     PMR_record.rec_sub = 60;
    SDR_record.rec_typ =  1;     SDR_record.rec_sub = 80;

    PIR_record.rec_typ =  5;     PIR_record.rec_sub = 10;
    PRR_record.rec_typ =  5;     PRR_record.rec_sub = 20;

    MPR_record.rec_typ = 15;     MPR_record.rec_sub = 15;

    MIR_record.setup_t = 0;

    PMR_max_index = 0;

    dlog_program_name = alloc_cpy(formatter_name);
    dlog_program_rev = alloc_cpy(formatter_rev);

    PMR_clear_pins();
    MPR_clear_results();
}


base_STDF_formatter::~base_STDF_formatter()
{
    if (dlog_program_name)
        delete [] (dlog_program_name);

    if (dlog_program_rev)
        delete [] (dlog_program_rev);

    PMR_clear_pins();
}


// Utility routines...
void base_STDF_formatter::initialize()
{
    PMR_clear_pins();
    MPR_clear_results();
}

char *base_STDF_formatter::alloc_cpy(const char *src)
{
    char *tgt;

    if(src)
    {
        tgt = new char[strlen(src) + 1];
        strcpy(tgt, src);
    }
    else
    {
        tgt = new char[1];
        tgt[0] = '\0';
    }
    return tgt;
}

// Methods for manipulating arrays...
bool base_STDF_formatter::PMR_add_pin(const int index, const char *pin_name)
{
    if ((PMR_record.pmr_indx > 0)
        && (PMR_record.pmr_indx <= PMR_MAX_PIN_SIZE))
    {
        // The array slot for this index should be empty, but we'll check just
        // to make sure...
        if (PMR_names[index])
        {
            delete [] (PMR_names[index]);
            PMR_names[index] = NULL;
        }

        PMR_names[index] = alloc_cpy(pin_name);

        if (PMR_record.pmr_indx > PMR_max_index)
            PMR_max_index = PMR_record.pmr_indx;

        return true;
    }
    return false;
}


void base_STDF_formatter::PMR_clear_pins()
{
    while(PMR_max_index > 0)
    {
        if (PMR_names[PMR_max_index])
        {
            delete [] (PMR_names[PMR_max_index]);
        }
        PMR_max_index--;
    }
    memset(PMR_names, 0, sizeof(PMR_names));
}


// MPR_add_stat adds one full char per call (i.e,, TWO MPR stat fields).
// It is up to the calling program to calculate the correct value for BOTH
// halves of the "stat" char before calling this method.
bool base_STDF_formatter::MPR_add_stat(int index, char stat)
{
    if(index >= 0 && index < (PMR_MAX_PIN_SIZE/2))
    {
        MPRdata.stat_array[index] = stat;
        return true;
    }
    else
        return false;
}

bool base_STDF_formatter::MPR_add_rslt(int index, float rslt)
{
    if(index >= 0 && index < PMR_MAX_PIN_SIZE)
    {
        MPRdata.rslt_array[index] = rslt;
        return true;
    }
    else
        return false;
}

bool base_STDF_formatter::MPR_add_indx(int index, short indx)
{
    if(index >= 0 && index < PMR_MAX_PIN_SIZE)
    {
        MPRdata.indx_array[index] = indx;
        return true;
    }
    else
        return false;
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


//////////////////////////////////////////////////////////////////////
//
// binary_STDF_formatter - outputs records in STDF (binary) format.
//
//////////////////////////////////////////////////////////////////////

binary_STDF_formatter::binary_STDF_formatter(const char *formatter_name,
                                             const char *formatter_rev)
  :base_STDF_formatter(formatter_name, formatter_rev)
{
	// The buffer size is arbitrary.
    // 4000 was originally selected to optimize performance with the DSP_MSG class,
    // which was once used to transfer the data to evxio.
    output_buffer_size = 4000;
    output_buffer = new char[output_buffer_size];
    curr_buffer_pos = output_buffer;
    output_buffer_end = output_buffer + output_buffer_size;
}

binary_STDF_formatter::~binary_STDF_formatter()
{
    delete output_buffer;
}


// Utility routines (private)...

// The following two routines managed the data buffer used to store data for each record.
// This is done to avoid the overhead of calling fwrite for each individual field in the
// record.
//

// Add "length" bytes of data located at "address" to the buffer...
void binary_STDF_formatter::add_data_to_buffer(FILE *fout, void *address, int length)
{
    if (address == NULL || length <= 0)
        return;

    if(curr_buffer_pos + length <= output_buffer_end)
    {
        memcpy(curr_buffer_pos, address, length);
        curr_buffer_pos += length;
    }
    else   // flush buffer and copy new data to beginning of buffer...
    {
        if (fout == NULL)
        {
            fprintf(stderr,
                "%s, line %d:\n "
                "Can't write to output file %s - file is not open yet!\n",
                __FILE__, __LINE__,
                output_file_name);
        }
        else if (fwrite(output_buffer, curr_buffer_pos - output_buffer, 1, fout) == 0)
        {
            char errBuf[256];
            strerror_r(errno, errBuf, sizeof(errBuf));
            fprintf(stderr,
                "%s, line %d:\n "
                "Can't write to STDF output file %s - %s\n",
                __FILE__, __LINE__,
                output_file_name, errBuf);
        }
        else
        {
            curr_buffer_pos = output_buffer;

            // if the current data block is too large to put in the buffer, fill the buffer
            // and make a recursive call to process the rest of the data...
            if (length > output_buffer_size)
            {
                char *newaddress = (char *)address + output_buffer_size;
                memcpy(output_buffer, address, output_buffer_size);
                curr_buffer_pos = output_buffer_end;
                add_data_to_buffer(fout, newaddress, length - output_buffer_size);
            }
            else
            {
                memcpy(output_buffer, address, length);
                curr_buffer_pos = output_buffer + length;
            }
        }
    }
}


// Write the data currently in the buffer to fout and reset the current position to the
// beginning of the buffer...
void binary_STDF_formatter::flush_output_buffer(FILE *fout)
{
    if (fout && curr_buffer_pos > output_buffer)
    {
        if (fwrite(output_buffer, curr_buffer_pos - output_buffer, 1, fout) == 0)
        {
            if (ferror(fout))
            {
                fprintf(stderr,
                    "%s, line %d:\n "
                    "Can't write to output file %s\n",
                    __FILE__, __LINE__,
                    output_file_name);
            }
        }
    }
    curr_buffer_pos = output_buffer;
    fflush(fout);
}

void binary_STDF_formatter::writeSTDF_datafield (FILE *fout, char *address, int length)
{
    add_data_to_buffer(fout, address, length);
}


// Convert string to string with byte count in char[1] ---------------------
void binary_STDF_formatter::writeSTDF_var_datafield (FILE *fout, char *address, int length)
{
    // Since the size is stored in one unsigned byte, the maximum allowed length is 255...
    if (length > MAX_CN_LEN)
        length = MAX_CN_LEN;

    char length_string = (char)length;
    add_data_to_buffer(fout, (char *)&length_string, 1);

    if (length > 0)
    {
        add_data_to_buffer(fout, address, (int)length);
    }
}


// Record output routines (public)...

void binary_STDF_formatter::write_FAR_record(FILE *fout)
{
    writeSTDF_datafield(fout, (char *) &(FAR_record), (int)sizeof(FAR_record));
    flush_output_buffer(fout);
}


void binary_STDF_formatter::write_MIR_record(FILE *fout)
{
    writeSTDF_datafield(fout, (char *) &(MIR_record), 4);
    writeSTDF_datafield(fout, (char *) &MIR_record.setup_t, 4);
    writeSTDF_datafield(fout, (char *) &MIR_record.start_t, 4);
    writeSTDF_datafield(fout, (char *) &MIR_record.stat_num, 1);
    writeSTDF_datafield(fout, (char *) &MIR_record.mode_cod, 1);
    writeSTDF_datafield(fout, (char *) &MIR_record.rtst_cod, 1);
    writeSTDF_datafield(fout, (char *) &MIR_record.prot_cod, 1);
    writeSTDF_datafield(fout, (char *) &MIR_record.burn_tim, 2);
    writeSTDF_datafield(fout, (char *) &MIR_record.cmod_cod, 1);
    writeSTDF_var_datafield(fout, (char *) &MIR_record.lot_id,   strlen(MIR_record.lot_id));
    writeSTDF_var_datafield(fout, (char *) &MIR_record.part_typ, strlen(MIR_record.part_typ));
    writeSTDF_var_datafield(fout, (char *) &MIR_record.node_nam, strlen(MIR_record.node_nam));
    writeSTDF_var_datafield(fout, (char *) &MIR_record.tstr_typ, strlen(MIR_record.tstr_typ));
    writeSTDF_var_datafield(fout, (char *) &MIR_record.job_nam,  strlen(MIR_record.job_nam));
    writeSTDF_var_datafield(fout, (char *) &MIR_record.job_rev,  strlen(MIR_record.job_rev));
    writeSTDF_var_datafield(fout, (char *) &MIR_record.sblot_id, strlen(MIR_record.sblot_id));
    writeSTDF_var_datafield(fout, (char *) &MIR_record.oper_nam, strlen(MIR_record.oper_nam));
    writeSTDF_var_datafield(fout, (char *) &MIR_record.exec_typ, strlen(MIR_record.exec_typ));
    writeSTDF_var_datafield(fout, (char *) &MIR_record.exec_ver, strlen(MIR_record.exec_ver));
    writeSTDF_var_datafield(fout, (char *) &MIR_record.test_cod, strlen(MIR_record.test_cod));
    writeSTDF_var_datafield(fout, (char *) &MIR_record.tst_temp, strlen(MIR_record.tst_temp));
    writeSTDF_var_datafield(fout, (char *) &MIR_record.user_txt, strlen(MIR_record.user_txt));
    writeSTDF_var_datafield(fout, (char *) &MIR_record.aux_file, strlen(MIR_record.aux_file));
    writeSTDF_var_datafield(fout, (char *) &MIR_record.pkg_typ,  strlen(MIR_record.pkg_typ));
    writeSTDF_var_datafield(fout, (char *) &MIR_record.famly_id, strlen(MIR_record.famly_id));
    writeSTDF_var_datafield(fout, (char *) &MIR_record.date_cod, strlen(MIR_record.date_cod));
    writeSTDF_var_datafield(fout, (char *) &MIR_record.facil_id, strlen(MIR_record.facil_id));
    writeSTDF_var_datafield(fout, (char *) &MIR_record.floor_id, strlen(MIR_record.floor_id));
    writeSTDF_var_datafield(fout, (char *) &MIR_record.proc_id,  strlen(MIR_record.proc_id));
    writeSTDF_var_datafield(fout, (char *) &MIR_record.oper_frq, strlen(MIR_record.oper_frq));
    writeSTDF_var_datafield(fout, (char *) &MIR_record.spec_nam, strlen(MIR_record.spec_nam));
    writeSTDF_var_datafield(fout, (char *) &MIR_record.spec_ver, strlen(MIR_record.spec_ver));
    writeSTDF_var_datafield(fout, (char *) &MIR_record.flow_id,  strlen(MIR_record.flow_id));
    writeSTDF_var_datafield(fout, (char *) &MIR_record.setup_id, strlen(MIR_record.setup_id));
    writeSTDF_var_datafield(fout, (char *) &MIR_record.dsgn_rev, strlen(MIR_record.dsgn_rev));
    writeSTDF_var_datafield(fout, (char *) &MIR_record.eng_id,   strlen(MIR_record.eng_id));
    writeSTDF_var_datafield(fout, (char *) &MIR_record.rom_cod,  strlen(MIR_record.rom_cod));
    writeSTDF_var_datafield(fout, (char *) &MIR_record.serl_num, strlen(MIR_record.serl_num));
    writeSTDF_var_datafield(fout, (char *) &MIR_record.supr_nam, strlen(MIR_record.supr_nam));
    flush_output_buffer(fout);
}


void binary_STDF_formatter::write_MRR_record(FILE *fout)
{
    writeSTDF_datafield(fout, (char *) &(MRR_record), 4);
    writeSTDF_datafield(fout, (char *) &MRR_record.finish_t, 4);
    writeSTDF_datafield(fout, (char *) &MRR_record.disp_cod, 1);
    writeSTDF_var_datafield(fout, (char *) &MRR_record.usr_desc, strlen(MRR_record.usr_desc));
    writeSTDF_var_datafield(fout, (char *) &MRR_record.exc_desc, strlen(MRR_record.exc_desc));
    flush_output_buffer(fout);
}


void binary_STDF_formatter::write_PMR_record(FILE *fout, int)
{
        writeSTDF_datafield(fout, (char *) &(PMR_record), 4);
        writeSTDF_datafield(fout, (char *) &PMR_record.pmr_indx, 2);
        writeSTDF_datafield(fout, (char *) &PMR_record.chan_typ, 2);
        writeSTDF_var_datafield(fout, (char *) &PMR_record.chan_nam, strlen(PMR_record.chan_nam));
        writeSTDF_var_datafield(fout, (char *) &PMR_record.phy_nam, strlen(PMR_record.phy_nam));
        writeSTDF_var_datafield(fout, (char *) &PMR_record.log_nam, strlen(PMR_record.log_nam));
        writeSTDF_datafield(fout, (char *) &PMR_record.head_num, 1);
        writeSTDF_datafield(fout, (char *) &PMR_record.site_num, 1);
    flush_output_buffer(fout);
}


void binary_STDF_formatter::write_SDR_record(FILE *fout)
{
    writeSTDF_datafield(fout, (char *) &(SDR_record), 4);
    writeSTDF_datafield(fout, (char *) &SDR_record.head_num, 1);
    writeSTDF_datafield(fout, (char *) &SDR_record.site_grp, 1);
    writeSTDF_datafield(fout, (char *) &SDR_record.site_cnt, 1);

    for (int site_no = 0; site_no < SDR_record.site_cnt; site_no++)
    {
        writeSTDF_datafield(fout, (char *) &SDR_record.site_num[site_no], 1);
    }

    writeSTDF_var_datafield(fout, (char *) &SDR_record.hand_typ, strlen(SDR_record.hand_typ));
    writeSTDF_var_datafield(fout, (char *) &SDR_record.hand_id, strlen(SDR_record.hand_id));
    writeSTDF_var_datafield(fout, (char *) &SDR_record.card_typ, strlen(SDR_record.card_typ));
    writeSTDF_var_datafield(fout, (char *) &SDR_record.card_id, strlen(SDR_record.card_id));
    writeSTDF_var_datafield(fout, (char *) &SDR_record.load_typ, strlen(SDR_record.load_typ));
    writeSTDF_var_datafield(fout, (char *) &SDR_record.load_id, strlen(SDR_record.load_id));
    writeSTDF_var_datafield(fout, (char *) &SDR_record.dib_typ, strlen(SDR_record.dib_typ));
    writeSTDF_var_datafield(fout, (char *) &SDR_record.dib_id, strlen(SDR_record.dib_id));
    writeSTDF_var_datafield(fout, (char *) &SDR_record.cabl_typ, strlen(SDR_record.cabl_typ));
    writeSTDF_var_datafield(fout, (char *) &SDR_record.cabl_id, strlen(SDR_record.cabl_id));
    writeSTDF_var_datafield(fout, (char *) &SDR_record.cont_typ, strlen(SDR_record.cont_typ));
    writeSTDF_var_datafield(fout, (char *) &SDR_record.cont_id, strlen(SDR_record.cont_id));
    writeSTDF_var_datafield(fout, (char *) &SDR_record.lasr_typ, strlen(SDR_record.lasr_typ));
    writeSTDF_var_datafield(fout, (char *) &SDR_record.lasr_id, strlen(SDR_record.lasr_id));
    writeSTDF_var_datafield(fout, (char *) &SDR_record.extr_typ, strlen(SDR_record.extr_typ));
    writeSTDF_var_datafield(fout, (char *) &SDR_record.extr_id, strlen(SDR_record.extr_id));
    flush_output_buffer(fout);
}

void binary_STDF_formatter::write_PIR_record(FILE *fout)
{
    writeSTDF_datafield (fout, (char *) &(PIR_record), (int)sizeof(PIR_record));
    flush_output_buffer(fout);
}


void binary_STDF_formatter::write_PRR_record(FILE *fout)
{
    writeSTDF_datafield(fout, (char *) &(PRR_record), 4);
    writeSTDF_datafield(fout, (char *) &PRR_record.head_num, 1);
    writeSTDF_datafield(fout, (char *) &PRR_record.site_num, 1);
    writeSTDF_datafield(fout, (char *) &PRR_record.part_flg, 1);
    writeSTDF_datafield(fout, (char *) &PRR_record.num_test, 2);
    writeSTDF_datafield(fout, (char *) &PRR_record.hard_bin, 2);
    writeSTDF_datafield(fout, (char *) &PRR_record.soft_bin, 2);
    writeSTDF_datafield(fout, (char *) &PRR_record.x_coord, 2);
    writeSTDF_datafield(fout, (char *) &PRR_record.y_coord, 2);
    writeSTDF_datafield(fout, (char *) &PRR_record.test_t, 4);
    writeSTDF_var_datafield(fout, (char *) &PRR_record.part_id,  strlen(PRR_record.part_id));
    writeSTDF_var_datafield(fout, (char *) &PRR_record.part_txt, strlen(PRR_record.part_txt));
    writeSTDF_var_datafield(fout, (char *) &PRR_record.part_fix, strlen(PRR_record.part_fix));
    flush_output_buffer(fout);
}


void binary_STDF_formatter::write_MPR_record(FILE *fout)
{
    int j = 0, k = 0;
    int rtn_stat_bytes = (MPR_record.rtn_icnt % 2 == 0)
                         ? (MPR_record.rtn_icnt/2)
                         : (MPR_record.rtn_icnt/2 + 1);

    writeSTDF_datafield(fout, (char *) &(MPR_record), 4);
    writeSTDF_datafield(fout, (char *) &MPR_record.test_num, 4);
    writeSTDF_datafield(fout, (char *) &MPR_record.head_num, 1);
    writeSTDF_datafield(fout, (char *) &MPR_record.site_num, 1);
    writeSTDF_datafield(fout, (char *) &MPR_record.test_flg, 1);
    writeSTDF_datafield(fout, (char *) &MPR_record.parm_flg, 1);
    writeSTDF_datafield(fout, (char *) &MPR_record.rtn_icnt, 2);
    writeSTDF_datafield(fout, (char *) &MPR_record.rslt_cnt, 2);

    char state = '\0';
    for (j = 0; j < rtn_stat_bytes; j++)
    {
        state = MPR_get_stat(j);
        writeSTDF_datafield(fout, (char *) &state, 1);
    }

    float result = 0.0;
    for (k = 0; k < MPR_record.rslt_cnt; k++)
    {
        result = MPR_get_rslt(k);
        writeSTDF_datafield(fout, (char *) &result, 4);
    }

    writeSTDF_var_datafield(fout, (char *) &MPR_record.test_txt, strlen(MPR_record.test_txt));
    writeSTDF_var_datafield(fout, (char *) &MPR_record.alarm_id, strlen(MPR_record.alarm_id));
    writeSTDF_datafield(fout, (char *) &MPR_record.opt_flag, 1);
    writeSTDF_datafield(fout, (char *) &MPR_record.res_scal, 1);
    writeSTDF_datafield(fout, (char *) &MPR_record.llm_scal, 1);
    writeSTDF_datafield(fout, (char *) &MPR_record.hlm_scal, 1);
    writeSTDF_datafield(fout, (char *) &MPR_record.lo_limit, 4);
    writeSTDF_datafield(fout, (char *) &MPR_record.hi_limit, 4);
    writeSTDF_datafield(fout, (char *) &MPR_record.start_in, 4);
    writeSTDF_datafield(fout, (char *) &MPR_record.incr_in,  4);

    short index = 0;
    for (j = 0; j < MPR_record.rtn_icnt; j++)
    {
        index = MPR_get_indx(j);
        writeSTDF_datafield(fout, (char *) &index, 2);
    }

    writeSTDF_var_datafield(fout, (char *) &MPR_record.units, strlen(MPR_record.units));
    writeSTDF_var_datafield(fout, (char *) &MPR_record.units_in, strlen(MPR_record.units_in));
    writeSTDF_var_datafield(fout, (char *) &MPR_record.c_resfmt, strlen(MPR_record.c_resfmt));
    writeSTDF_var_datafield(fout, (char *) &MPR_record.c_llmfmt, strlen(MPR_record.c_llmfmt));
    writeSTDF_var_datafield(fout, (char *) &MPR_record.c_hlmfmt, strlen(MPR_record.c_hlmfmt));
    writeSTDF_datafield(fout, (char *) &MPR_record.lo_spec, 4);
    writeSTDF_datafield(fout, (char *) &MPR_record.hi_spec, 4);
    flush_output_buffer(fout);
}

// end of file

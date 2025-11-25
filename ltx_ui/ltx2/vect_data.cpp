/* VECT_DATA.CXX 
 *
 *          Copyright 1988 - 1991, LTX Corporation
 */

/*******************************************************************************
 *  REVISION HISTORY   : most recent first
 *                                      
 *  95-04-13    Ken     Added ssd_pin = '<fmt>' and ssd_pin = <pin> capability
 *  19-May-94   alb     fixed gnu warning  in proc_trk_data
 *  02-09-94    Leo     Removed include of patrn.h
 *  12-29-93    alb     get_cpm/dpm_data: added checks for uninitialized
 *                      varying data area
 *  11-23-93    Ken     Correct the ssd record data initialization
 *  08-04-93    Ken     Don't init SSD data area on DPM vector
 *  07-20-93    Ken     Added ssd capability
 *  07-10-93    jhp     changed calculation of the number of words required
 *                      to store x pins of data to (x + 15) >> 4
 *  07-07-93    alb     get_v_data: added another CHECK_STS
 *  06-08-93    alb     get_hex: changed calculation of number of hex bits
 *                      expected to properly parse vectors with 
 *                      (char*n,n format); 
 *                      use_hex: added check on wrong data width for pin
 *  04-07-93    Ken     Added SHD_ENABLED bit as part of the wcm value so that
 *                       the TC will be able to know which pins are participating
 *                       in the shift.
 *  11-22-91    Ken     Fixed problem with WCM byte_size calculation
 *  11-06-91    EYM     Removed prototype.hxx; 
 *                      Made get_cpm_data() check for read_obj global before
 *                      printing out WCMs.
 *  08-21-91    Ken     Removed references to wcm characters [now based on values]
 *  08-15-91    Ken     Added tracking pin handling, WCM value calculations
 *  06-30-91    JHP     changed calls to lookup_fmt to pass sts parameter
 *  06-14-91    Ken     Put if() around print statements... controlled by -dq
 *  06-13-91    Ken     Changed cpm_vect.hxx to cpm_vector.hxx
 *  06-04-91    Ken     Fixed a warning
 *  06-01-91    JHP     Changed check for a format being defined from the value 
 *                      of the format character to the DECL_DEFINED bit
 *  05-23-91    Ken     Fixed bug with format checking
 *                      Added sts to calls
 *                      Added expression evaluation to cpm ucode
 *  04-26-91    JHP     Changed print to accept STRM and STS arguments
 *  03-21-91    Ken     Created file to hold methods for pattern compiler objects
 *******************************************************************************
 */

 
#include <util/ltx_trans_path.h>
#include <stdio.h>
#include <stdarg.h>
#include <setjmp.h>
#include <string.h>

#include "include/ltx2_error.h"
#include "include/cmanag.h"
#include "include/ltx_std.h"
#include "include/util.h"
#include "include/dp_pattern.h"
#include "include/patrn_defs.h"
#include "include/globals.h"
#include "include/symbol.h"

#include "include/psym.hxx"
#include "include/psym_tbl.hxx"
#include "include/wcm.hxx"
#include "include/lbl_term.hxx"
#include "include/pin_tbl.hxx"
#include "include/fmt_tbl.hxx"
#include "include/pat_data.hxx"
#include "include/pat_info.hxx"
#include "include/cpm_vector.hxx"
#include "include/dpm_vector.hxx"
#include "include/pat_stmt.hxx"
#include "include/sts.hxx"
#include "include/kset.hxx"

extern "C" {
IMPORT (subs)        BOOL            found(LEX_VAL t);
IMPORT (subs)        COUNT           next_pos();
IMPORT (subs)        BOOL            found_id(const char  *id);
}

IMPORT (main)        BOOL         debug_sq;
IMPORT (main)        BOOL         read_obj;

/* Make all these variables private because they are used only in this file, it's very
   likely they may collide with other variables with the same name in other libraries (e.g
   bit is defined in util/tc_util.c as an array) - yux
*/
PRIVATE WORD                   *ssd_d, *ssd_cl, *ssd_ch, *ssd_r;
PRIVATE WORD                    ssd_mstr_limit;
PRIVATE WORD                    ssd_drv_bit;
PRIVATE WORD                    ssd_cmp_bit;
PRIVATE WORD                    num_ssd_cols;

PRIVATE WORD                   *d_a, *d_b;
PRIVATE FMT_DECL                *fmt_tmp;
PRIVATE WORD                    bit;
PRIVATE LWORD                   hdata, hdata2;
PRIVATE PIN_DATA_LL            *pd_ll;
PRIVATE PIN_DATA               *pd;
PRIVATE WORD                    d_src;
PRIVATE WORD                    data_limit;
PRIVATE WORD                   *wcms;
PRIVATE WORD                    wcm_idx;
PRIVATE WORD                    hex1, hex2;
PRIVATE TEXT                    c, hex_c,msg[60];
PRIVATE WORD                    cols, c_need;
PRIVATE WORD                    hex_left;
PRIVATE WORD                    fmt_cnt;
PRIVATE WORD                    cntr, dcntr;
PRIVATE WORD                    wcm_id_a, wcm_id_b, hex_wcm_a, hex_wcm_b;
PRIVATE CPM_VECT_USE_INFO       *cui;
PRIVATE DPM_VECT_USE_INFO       *dui;
PRIVATE PAT_HDR                 *phdr;

//
// MACRO to check sts.ok and return if bad
//

#define CHECK_STS   if(!sts.ok()) return




/*-h-   LWORD get_hex_pattern (bits, STS &sts) 
 * 
 *      WORD     bits       - number of bits of data defined
 * 
 *      get_hex_pattern accumulates and returns a n bit wide hex number
 *                      where 2 <= n <= 32
 */ 
 
LWORD get_hex_pattern (WORD  bits, STS &sts)
    { 

    TEXT                    pat_c;
    LWORD                   data;
    WORD                    hex_digs;
    WORD                    hex_cntr;


/*
 *  Get the number of hex digits required to define 'bits' 
 */           
    hex_digs = bits / 4;
    if (bits % 4)
        hex_digs++;
/*
 *  Main loop to pick up the hex digits
 */           
    for (data = 0, hex_cntr = 1; hex_cntr <= hex_digs; hex_cntr++)
        {
        pat_c = get_char_nsp();
        if ((pat_c >= 'A') && (pat_c <= 'F'))
            {
            data = (data * 16) + (pat_c - '7');      /* 'A' - '7' = 10 */ 
            }
        else if ((pat_c >= 'a') && (pat_c <= 'f'))
            {
            data = (data * 16) + (pat_c - 'W');      /* 'a' - 'W' = 10 */ 
            }
        else
            {
            if ((pat_c < '0') || (pat_c > '9'))
            sts.error (BAD_FMT_CHAR, "Illegal hex digit found");
            else
                data = (data * 16) + (pat_c - '0');
            }   
        }   
    return (data);
    }


/*-h- BOOL get_fmt(STS &sts)
 */
BOOL get_fmt(STS &sts)
    {
    c = get_char_nsp();

    if ((c == '*') || (c == '\n'))
        return(NO);

    fmt_tmp = pc_info->lookup_fmt (c, sts);

    return(YES);
    }


/*-h- VOID proc_dual_fmt(STS &sts)
 */
VOID proc_dual_fmt(STS &sts)
    {
    if (c_need != 2)
        {
        sts.error (BAD_VCTR_FMT,"Format data width does not match pin");
        return;
        }

    if (fmt_tmp->ch_data.data & 0x02)
        {
        d_a[dcntr] |= bit;
        }
    if (fmt_tmp->ch_data.data & 0x01)
        {
        d_b[dcntr] |= bit;
        }
    pd->trk_data = (BYTE)(fmt_tmp->ch_data.data);   
    cols -= 2;
  
    wcms[wcm_idx++] = pd->wcm_val1 = wcm_id_a;                   // The WCM value to use
    wcms[wcm_idx++] = pd->wcm_val2 = wcm_id_b;                   // The WCM value to use

    return;
    }

/*-h- BOOL proc_single_fmt(STS &sts)
 */
BOOL proc_single_fmt(STS &sts)
    {
    if (c_need == 1)            /* We only need one, but gotta fill 2 */
        {
        if (fmt_tmp->ch_data.data & 0x01)
            {
            d_a[dcntr] |= bit;
            d_b[dcntr] |= bit;
            pd->trk_data = 0x03;
            }
        else   
            pd->trk_data = 0;
  
        wcms[wcm_idx++] = pd->wcm_val1 = wcm_id_a;                   // The WCM value to use
        wcms[wcm_idx++] = pd->wcm_val2 = wcm_id_b;                   // The WCM value to use

        cols--;
        }   
  
    else       /* We need two pieces of data */
        {
        if (fmt_tmp->ch_data.data & 0x01)
            {
            d_a[dcntr] |= bit;
            pd->trk_data = 0x02;
            }
        else
            pd->trk_data = 0;
  
        cols--;
        wcms[wcm_idx++] = pd->wcm_val1 = wcm_id_a;                   // The WCM value to use
  
        /*
         *  Get the 2nd format character and check for the end of the vectors
         */                                      
  
        if (!get_fmt(sts))
            return (NO);               //Termination character found
        if(!sts.ok()) return(YES);
  
        /*
         *  If hex_data is set, or it's a dual data format then it's an error.
         */           
  
        if (fmt_tmp->ch_data.flags & (HEX_DATA | DATA_2BIT))
            {
            sts.error (BAD_VCTR_FMT,"Format field width not on pin boundary");
            return(YES);
            }
  
        if (fmt_tmp->ch_data.data & 0x01)
            {
            d_b[dcntr] |= bit;
            pd->trk_data |= 0x01;
            }
        cols--;
        wcm_id_a = fmt_tmp->fmt_val.fmt_a;
        wcm_id_b = fmt_tmp->fmt_val.fmt_b;

        if (fmt_tmp->fmt_val.flags & A_PAT_SOURCE_MASK) 
            wcm_id_a |= d_src;
        if (fmt_tmp->fmt_val.flags & B_PAT_SOURCE_MASK) 
            wcm_id_b |= d_src;

        if (fmt_tmp->fmt_val.flags & A_SHD_ENABLE_MASK) 
            wcm_id_a |= SHD_ENABLED;
        if (fmt_tmp->fmt_val.flags & B_SHD_ENABLE_MASK) 
            wcm_id_b |= SHD_ENABLED;

        wcms[wcm_idx++] = pd->wcm_val2 = wcm_id_b;    
  
        } /* end of single/dual c_need */
  
    return(YES);
    }

/*-h- VOID proc_const_pin(STS &sts)
 */
VOID proc_const_pin(STS &sts)
    {
    c = pd->const_fmt1;
    fmt_tmp = pc_info->lookup_fmt(c, sts);
    if (!sts.ok()) 
        return;
                    
    if (fmt_tmp->ch_data.flags & DATA_2BIT)              /* Dual data format = dual pin */
        {
        if (fmt_tmp->ch_data.data & 0x02)
            {
            d_a[dcntr] |= bit;
            }
        if (fmt_tmp->ch_data.data & 0x01)   
            {
            d_b[dcntr] |= bit;
            }
        pd->trk_data = (BYTE)(fmt_tmp->ch_data.data);   
        }
    else                                    /* Single data format = single pin */
        {
        if (fmt_tmp->ch_data.data & 0x01)   
            {
            d_a[dcntr] |= bit;
            d_b[dcntr] |= bit;
            pd->trk_data = 0x03;
            }
        else   
            pd->trk_data = 0;
        }   
    wcm_id_a = fmt_tmp->fmt_val.fmt_a;
    wcm_id_b = fmt_tmp->fmt_val.fmt_b;

    if (fmt_tmp->fmt_val.flags & A_PAT_SOURCE_MASK) 
        wcm_id_a |= d_src;
    if (fmt_tmp->fmt_val.flags & B_PAT_SOURCE_MASK) 
        wcm_id_b |= d_src;

    if (fmt_tmp->fmt_val.flags & A_SHD_ENABLE_MASK) 
        wcm_id_a |= SHD_ENABLED;
    if (fmt_tmp->fmt_val.flags & B_SHD_ENABLE_MASK) 
        wcm_id_b |= SHD_ENABLED;

    wcms[wcm_idx++] = pd->wcm_val1 = wcm_id_a;    
    wcms[wcm_idx++] = pd->wcm_val2 = wcm_id_b;    

    if (!(bit >>= 1))
        {
        bit = 0x8000;
        dcntr++;
        }
    return;
    }               

/*-h- VOID proc_ssd_const_pin(STS &sts)
 */
VOID proc_ssd_const_pin(STS &sts)
    {
    c = pd->const_fmt1;
                    
    if (pd->ssd_drv_pin())            
        {
        if (c == '1')
            *ssd_d = ssd_drv_bit;
        else if ((c == '0') || (c == '.'))   
            *ssd_d = 0;
        else
            {
            sts.error (BAD_VCTR_FMT,"Only '1', '0', and '.' are legal characters");
            return;
            }
        pd->trk_data = *ssd_d++;
        }   
    else if (pd->ssd_cmp_pin())       
        {
        if ((c == 'H') || (c == 'h') || (c == 'Z') || (c == 'z'))   
            *ssd_cl |= ssd_cmp_bit;
        if ((c == 'L') || (c == 'l') || (c == 'Z') || (c == 'z'))   
            *ssd_ch |= ssd_cmp_bit; 
        else if ((c != 'H') && (c != 'h') && (c != 'X') && (c != 'x') && (c != '.'))   
            {
            sts.error (BAD_VCTR_FMT,"Only 'H', 'L', 'Z', 'X' and '.' are legal characters");
            return;
            }
        pd->wcm_val1 = *ssd_cl++;
        pd->wcm_val2 = *ssd_ch++;
        }
    else if (pd->ssd_rec_pin())       
        {
        if ((c == 'R') || (c == 'r'))
            {
            ssd_r[pd->ssd_rec_off] |= pd->ssd_rec_bit;
            }
        else if ((c != '-') && (c != '.'))   
            {
            sts.error (BAD_VCTR_FMT,"Only 'R', 'r', '-' and '.' are legal characters");
            return;
            }
        pd->trk_data = ssd_r[pd->ssd_rec_off];
        }
    return;
    }               


/*-h- VOID    get_hex(STS &sts)
 */
VOID    get_hex(STS &sts)
    {       
    hex_c = c;
    hex_wcm_a = fmt_tmp->fmt_val.fmt_a;
    hex_wcm_b = fmt_tmp->fmt_val.fmt_b;

    if (fmt_tmp->fmt_val.flags & A_PAT_SOURCE_MASK) 
        hex_wcm_a |= d_src;
    if (fmt_tmp->fmt_val.flags & B_PAT_SOURCE_MASK) 
        hex_wcm_b |= d_src;

    if (fmt_tmp->fmt_val.flags & A_SHD_ENABLE_MASK) 
        hex_wcm_a |= SHD_ENABLED;
    if (fmt_tmp->fmt_val.flags & B_SHD_ENABLE_MASK) 
        hex_wcm_b |= SHD_ENABLED;

    hex1 = fmt_tmp->ch_data.hex_data;
    if (fmt_tmp->ch_data.flags & HEX_DATA2)
        hex2 = hex1;
    else
        hex2 = 0; 

    hex_left = hex1 + hex2;

    /*
     *  Make sure we have room left for the hex data.
     */           

    if (cols < (hex1 + hex2))
        {
        sts.error(BAD_VCTR_FMT, "Not enough columns for %c format, %d declared in header", c, pd->cols);
        return;
        }

    hdata = get_hex_pattern (fmt_tmp->ch_data.hex_data, sts);

    if (fmt_tmp->ch_data.flags & HEX_DATA2)
        hdata2 = get_hex_pattern(fmt_tmp->ch_data.hex_data, sts);


    hdata <<= (32 - hex1);      /* Left Justify the field */
    if (hex2)
        hdata2 <<= (32 - hex2);
    }


/*-h- VOID    use_hex(STS &sts)
 */
VOID    use_hex(STS &sts)
    {       
    if (c_need > hex_left)
        {
        sts.error (BAD_VCTR_FMT,"Hex field width not on pin boundary");
        return;
        }

    hex_left -= c_need;         /* Use up the data we need */

    if (c_need == 2)            /* Dual Pin? */
        {
        if (hdata & 0x80000000)
            {
            d_a[dcntr] |= bit;
            pd->trk_data |= 0x02;
            }
        hdata <<= 1;   
        if (hex2)
            {
            if (hdata2 & 0x80000000)
                {
                d_b[dcntr] |= bit;
                pd->trk_data |= 0x01;
                }
            hdata2 <<= 1;   
            }
        else   
            {
            if (hdata & 0x80000000)
                {
                d_b[dcntr] |= bit;
                pd->trk_data |= 0x01;
                }
            hdata <<= 1;   
            }
        }
           
    else   // Need only one bit
        {
        if (fmt_tmp->ch_data.flags & (HEX_DATA2 | DATA_2BIT))           
            {
            sts.error (BAD_VCTR_FMT,"Format data width does not match pin"); 
            return;
            }
        if (hdata & 0x80000000)
            {
            d_a[dcntr] |= bit;
            d_b[dcntr] |= bit;
            pd->trk_data |= 0x03;
            }
        hdata <<= 1;   
        }

    cols -= c_need;                 /* Decr the required # of bits */

    wcms[wcm_idx++] = pd->wcm_val1 = hex_wcm_a;                   // The WCM value to use
    wcms[wcm_idx++] = pd->wcm_val2 = hex_wcm_b;                   // The WCM value to use
    }


/*-h- VOID process_trking(STS &sts)
 */
VOID proc_trk_data(STS &sts)
    {       
    PIN_DATA_LL            *td_ll = pd_ll;
    PIN_DATA               *td;
    WORD                    size = pd_ll->size();
    WORD                    ref;
    WORD                    i;

    for (ref = pd->ref_pin, i = 0; i < size ; i++)
        {
        td = (*td_ll)[i];
        if (td->pin_no == ref) 
            {
            if (pd->cols == 2)
                {
                if (td->trk_data & 0x02)
                    d_a[dcntr] |= bit;
    
                if (td->trk_data & 0x01)   
                    d_b[dcntr] |= bit;
                }
            else   
                {
                if (td->trk_data & 0x01)   
                    {
                    d_a[dcntr] |= bit;
                    d_b[dcntr] |= bit;
                    }
                }   
            if (!(bit >>= 1))
                {
                bit = 0x8000;  // gnu: changed from 0x80000000
                dcntr++;
                }
            wcms[wcm_idx++] = pd->wcm_val1 = td->wcm_val1;
            wcms[wcm_idx++] = pd->wcm_val2 = td->wcm_val2;
            return;
            }
        }
    sts.error(BAD_VCTR_FMT, "Pin %d referenced by pin %d is not found in header", pd->ref_pin, pd->pin_no);
    return;
    }
/*-h- VOID proc_ssd_trk_data(STS &sts)
 */
VOID proc_ssd_trk_data(STS &sts)
    {       
    PIN_DATA_LL            *td_ll = pd_ll;
    PIN_DATA               *td;
    WORD                    size = pd_ll->size();
    WORD                    ref;
    WORD                    i;

    for (ref = pd->ref_pin, i = 0; i < size ; i++)
        {
        td = (*td_ll)[i];
        if (td->pin_no == ref) 
            {
            if (!(td->ssd_pin()))   // Is this a ssd pin?
                {
                sts.error(BAD_VCTR_FMT, "Pin %d referenced by pin %d is not an ssd pin.", pd->ref_pin, pd->pin_no); 
                }
            if (pd->ssd_drv_pin() && td->ssd_drv_pin())
                {
                *ssd_d++ = td->trk_data;
                }
            else if (pd->ssd_cmp_pin() && td->ssd_cmp_pin())
                {
                *ssd_cl++ = td->wcm_val1;
                *ssd_ch++ = td->wcm_val2;
                }
            else if (pd->ssd_rec_pin() && td->ssd_rec_pin())
                {
                ssd_r[pd->ssd_rec_off] = td->trk_data;
                }
            else 
                {
                sts.error(BAD_VCTR_FMT, "SSD pin %d referenced by pin %d is not the same type", pd->ref_pin, pd->pin_no);
                }
            return;
            }
        }
    sts.error(BAD_VCTR_FMT, "Pin %d referenced by pin %d is not found in header", pd->ref_pin, pd->pin_no);
    return;
    }

/*-h- VOID get_v_data(WORD data_src, STS &sts)
 *
 *  Sequence through the format characters in the vector, and simultaneously through
 *      the list of pins defined in the header. Stop on either an EOL,
 *      the terminating '*', when we've got all the data we need, or when we run
 *      out of pins that need data.
 *
 */
VOID get_v_data(WORD data_src, STS &sts)
    {
    d_src = data_src;
    fmt_cnt = 0;
    wcm_idx = 0;
    hex1 = 0;
    hex2 = 0;
    hdata = 0;
    hdata2 = 0;
    dcntr = 0;
    bit = 0x8000;
    hex_left = 0;

    // Clear out the data space for the std vector info

    data_limit = (pc_info->get_num_pins() + 15) >> 4;
    for (cntr = 0; cntr < data_limit; cntr++)
        {
        d_a[cntr] = 0;
        d_b[cntr] = 0;
        }

    if (!(data_src == DATA_DPM))   // If it's not DPM, then init ssd
        {
        // Clear out the ssd data space
        // At 1 bit/mstr chan 
        ssd_mstr_limit = (pc_info->get_num_ssd_mstr() + 15) >> 4;
        for (cntr = 0; cntr < ssd_mstr_limit; cntr++)
            ssd_r[cntr] = 0;
    
        *ssd_cl = 0;
        *ssd_ch = 0;
        }

    cols = pc_info->get_num_cols();
    if (data_src == DATA_DPM)
        cols -= pc_info->get_num_ssd_cols();

    if (!pd_ll)
        {
        sts.error(BAD_VCTR_FMT, "No active header.");
        return;
        }

    for (pd = pd_ll->iterate(); pd; pd = pd_ll->next())
        {
        if (!(pd->ssd_pin()))   // Is this a std pin, or an SSD
            {
            pd->trk_data = 0;
            c_need = pd->cols;                          // # of bits required by pin def    

            if (pd->flags & REF_PIN)                    // Reference Pin: Process it.
                {
                proc_trk_data(sts);
                CHECK_STS;
                }
    
            else if (pd->flags & CONST_PIN)                  // Constant Pin: Process it
                {
                proc_const_pin(sts);
                CHECK_STS;
                }
            else                                        // Standard Pin: Process it.
                {
                if (hex_left)   // Use hex data if any left           
                    {
                    use_hex(sts);
                    CHECK_STS;
                    }
                else            // OK, we need a char or two! 
                    {
                    if (!get_fmt(sts))
                        { 
                        CHECK_STS;
                        break;               //Termination character found
                        } 
                    CHECK_STS;
                    if (fmt_tmp->ch_data.flags & HEX_DATA)
                        {
                        get_hex(sts); 
                        CHECK_STS;
                        use_hex(sts);
                        CHECK_STS;
                        }   
                    else  // not HEX_DATA
                        {
                        wcm_id_a = fmt_tmp->fmt_val.fmt_a;
                        wcm_id_b = fmt_tmp->fmt_val.fmt_b;
    
                        if (fmt_tmp->fmt_val.flags & A_PAT_SOURCE_MASK) 
                            wcm_id_a |= d_src;
                        if (fmt_tmp->fmt_val.flags & B_PAT_SOURCE_MASK) 
                            wcm_id_b |= d_src;
    
                        if (fmt_tmp->fmt_val.flags & A_SHD_ENABLE_MASK) 
                            wcm_id_a |= SHD_ENABLED;
                        if (fmt_tmp->fmt_val.flags & B_SHD_ENABLE_MASK) 
                            wcm_id_b |= SHD_ENABLED;
    
                        if (fmt_tmp->ch_data.flags & DATA_2BIT) // Dual format?  
                            {
                            proc_dual_fmt(sts);
                            CHECK_STS;
                            }   
                        else                            /* We gotta do 'em one at a time */
                            {
                            if (!proc_single_fmt(sts))
                                {
                                CHECK_STS;
                                break;               //Termination character found
                                }
                            CHECK_STS;
                            }
                        }  // not HEX_DATA
                    }   // hex_left is 0
        
                if (!(bit >>= 1))
                    {
                    bit = 0x8000;
                    dcntr++;
                    }
                }  // not REF or CONST pin
            }   // not pd->ssd pin

        else if (data_src == DATA_CPM)   // Yes, it's an SSD pin.... Is it a CPM pattern?
            {
            if (pd->flags & REF_PIN)                    // Reference Pin: Process it.
                {
                proc_ssd_trk_data(sts);
                CHECK_STS;
                }
    
            else if (pd->flags & CONST_PIN)                  // Constant Pin: Process it
                {
                proc_ssd_const_pin(sts);
                CHECK_STS;
                }
            else                                        // Standard Pin: Process it.
                {
                if (hex_left)
                    {
                    sts.error (BAD_VCTR_FMT,"Super Speed Data pin not allowed in hex field");
                    return;
                    }
                c = get_char_nsp();
            
                if ((c == '*') || (c == '\n'))
                    break;
    
                if (pd->ssd_drv_pin())            
                    {
                    if (c == '1')
                        *ssd_d = ssd_drv_bit;
                    else if ((c == '0') || (c == '.'))   
                        *ssd_d = 0;
                    else
                        {
                        sts.error (BAD_VCTR_FMT,"Only '1', '0', and '.' are legal characters");
                        return;
                        }
                    pd->trk_data = *ssd_d++;
                    cols--;
                    }   
                else if (pd->ssd_cmp_pin())       
                    {
                    if ((c == 'H') || (c == 'h') || (c == 'Z') || (c == 'z'))   
                        *ssd_cl |= ssd_cmp_bit;
                    if ((c == 'L') || (c == 'l') || (c == 'Z') || (c == 'z'))   
                        *ssd_ch |= ssd_cmp_bit; 
                    else if ((c != 'H') && (c != 'h') && (c != 'X') && (c != 'x') && (c != '.'))   
                        {
                        sts.error (BAD_VCTR_FMT,"Only 'H', 'L', 'Z', 'X' and '.' are legal characters");
                        return;
                        }
                    pd->wcm_val1 = *ssd_cl++;
                    pd->wcm_val2 = *ssd_ch++;
                    cols--;
                    }
                else if (pd->ssd_rec_pin())       
                    {
                    if ((c == 'R') || (c == 'r'))
                        {
                        ssd_r[pd->ssd_rec_off] |= pd->ssd_rec_bit;
                        }
                    else if ((c != '-') && (c != '.'))   
                        {
                        sts.error (BAD_VCTR_FMT,"Only 'R', 'r', '-' and '.' are legal characters");
                        return;
                        }
                    pd->trk_data = ssd_r[pd->ssd_rec_off];
                    cols--;
                    }
                }
            } // ssd pin
        }   // for pd

/*
 *  Check for a mismatch between the # of pins needing data, and the # of columns
 */           
    if ((cols != 0) || ( get_char_nsp() != '*'))
        {
        sts.error(BAD_VCTR_FMT, "# of columns do not match header, %d expected.", pc_info->get_num_cols());
        return;
        }
    }   // end of get_v_data


/*-h- VOID get_ssd_v_data(STS &sts)
 *
 *  Sequence through the format characters in the vector, and simultaneously through
 *      the list of pins defined in the header. Stop on either an EOL,
 *      the terminating '*', when we've got all the data we need, or when we run
 *      out of pins that need data.
 *
 */
VOID get_ssd_v_data(STS &sts)
    {
    if (!pd_ll)
        {
        sts.error(BAD_VCTR_FMT, "No active header.");
        return;
        }

    for (pd = pd_ll->iterate(); pd; pd = pd_ll->next())
        {
        if (pd->ssd_pin())   // Is this a std pin, or an SSD
            {
            if (pd->flags & REF_PIN)                    // Reference Pin: Process it.
                {
                proc_ssd_trk_data(sts);
                CHECK_STS;
                }
    
            else if (pd->flags & CONST_PIN)                  // Constant Pin: Process it
                {
                proc_ssd_const_pin(sts);
                CHECK_STS;
                }
            else                                        // Standard Pin: Process it.
                {
                c = get_char_nsp();
            
                if ((c == '*') || (c == '\n'))
                    break;

                if (pd->ssd_drv_pin())            
                    {
                    if (c == '1')
                        *ssd_d |= ssd_drv_bit;
                    else if ((c != '0') && (c != '.'))   
                        {
                        sts.error (BAD_VCTR_FMT,"Only '1', '0', and '.' are legal characters");
                        return;
                        }
                    pd->trk_data = *ssd_d++;
                    }   
                       
                else if (pd->ssd_cmp_pin())       
                    {
                    if ((c == 'H') || (c == 'h') || (c == 'Z') || (c == 'z'))   
                        *ssd_cl |= ssd_cmp_bit;
                    if ((c == 'L') || (c == 'l') || (c == 'Z') || (c == 'z'))   
                        *ssd_ch |= ssd_cmp_bit; 
                    else if ((c != 'H') && (c != 'h') && (c != 'X') && (c != 'x') && (c != '.'))   
                        {
                        sts.error (BAD_VCTR_FMT,"Only 'H', 'L', 'Z', 'X' and '.' are legal characters");
                        return;
                        }
                    pd->wcm_val1 = *ssd_cl++;
                    pd->wcm_val2 = *ssd_ch++;
                    }
                else if (pd->ssd_rec_pin())       
                    {
                    if ((c == 'R') || (c == 'r'))
                        {
                        ssd_r[pd->ssd_rec_off] |= pd->ssd_rec_bit;
                        pd->trk_data = ssd_r[pd->ssd_rec_off];
                        }
                    else if ((c != '-') && (c != '.'))   
                        {
                        sts.error (BAD_VCTR_FMT,"Only 'R', 'r', '-' and '.' are legal characters");
                        return;
                        }
                    }
                }
            }
        }
    }

/*-h- VOID print_wcm (WORD* w, WORD max)
 */
VOID print_wcm (WORD* w, WORD max)
    {
    WORD    counter;
    WORD    line;

    for (line = 1, counter = 0; counter < max; line++ ,counter += 2)
        {
        printf ("A[%04X] B[%04X]  ", *(w + counter), *(w + counter + 1));
        if (line == 5)
            {
            printf ("\n"); 
            line = 0;
            }
        }
    printf ("\n");   
    }

/*-h- VOID get_dpm_data(DPM_VECTOR *v, DPM_VECT_USE_INFO *ui, STS &sts)
 */
VOID get_dpm_data(DPM_VECTOR *v, DPM_VECT_USE_INFO *ui, STS &sts)
    {
    pd_ll = pc_info->dpm_pin_def();

    d_a = v->data_a();  

    // this can happen when one pattern including a define header is pasted
    // into a second pattern and there is a header switch during compilation
    if (d_a == 0)
        {
        sts.error (STS_ERROR,
        "vector does not match current pattern header or channel definitions");
        return;
        }

    d_b = v->data_b();

    wcms =  ui->wcm_list;

    get_v_data(DATA_DPM, sts);

    CHECK_STS;

    ui->byte_size = wcm_idx * sizeof(WORD);

    if (debug_sq)
        {
        printf("WCM Values for DPM vector [%d entries]\n", wcm_idx >> 1);
        print_wcm (wcms, wcm_idx);
        }
    }

/*-h- VOID get_cpm_data(CPM_VECTOR *v, CPM_VECT_USE_INFO *ui, STS &sts)
 */
VOID get_cpm_data(CPM_VECTOR *v, CPM_VECT_USE_INFO *ui, STS &sts)
    {
    pd_ll = pc_info->cpm_pin_def();
            
    d_a = v->data_a(); 

    // this can happen when one pattern including a define header is pasted
    // into a second pattern and there is a header switch during compilation
    if (d_a == 0)
        {
        sts.error (STS_ERROR,
        "vector does not match current pattern header or channel definitions");
        return;
        }

    d_b = v->data_b();
    ssd_d = v->ssd_drv();
    ssd_cl = v->ssd_cmp();
    ssd_ch = ssd_cl + pc_info->get_num_ssd_cmp();
    ssd_r = v->ssd_rec();

    ssd_drv_bit = 0x8000;
    ssd_cmp_bit = 1 << (pc_info->ssd_rate() - 1 );

    wcms =  ui->wcm_list;

    get_v_data(DATA_CPM, sts);

    CHECK_STS;

    ui->byte_size = wcm_idx * sizeof(WORD);

    if (debug_sq && (!read_obj))
        {
        printf("WCM Values for CPM vector [%d entries]\n", wcm_idx >> 1);
        print_wcm (wcms, wcm_idx);
        }
    }
/*-h- VOID get_ssd_data(CPM_VECTOR *v, INT ssd_loop_cnt, STS &sts)
 */
VOID get_ssd_data(CPM_VECTOR *v, INT ssd_loop_cnt, STS &sts)
    {
    if (!found(O_TIMES))
        {
        sts.error(BAD_VCTR_FMT, "ssd field must start with an '*'.");
        return;
        }
    pd_ll = pc_info->cpm_pin_def();
            
    ssd_d = v->ssd_drv();  

    // this can happen when one pattern including a define header is pasted
    // into a second pattern and there is a header switch during compilation
    if (ssd_d == 0)
        {
        sts.error (STS_ERROR,
        "vector does not match current pattern header or channel definitions");
        return;
        }
        

    ssd_cl = v->ssd_cmp();
    ssd_ch = ssd_cl + pc_info->get_num_ssd_cmp();
    ssd_r = v->ssd_rec();

    ssd_drv_bit = 0x8000 >> ssd_loop_cnt;
    ssd_cmp_bit = 1 << (pc_info->ssd_rate() - (1 + ssd_loop_cnt));

    get_ssd_v_data(sts);

    CHECK_STS;
/*
 *  Check for a mismatch between the # of pins needing data, and the # of columns
 */           
    if ( get_char_nsp() != '*')
        {
        sts.error(BAD_VCTR_FMT, "# of ssd columns do not match header, %d expected.", pc_info->get_num_ssd_cols());
        return;
        }
    }


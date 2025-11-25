/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1990, LTX Corporation, Westwood, MA
 *
 *************************************************************/
 
/*
 *  dp_asm.h - function prototype for file ../ltx2/cad_dp_asm.cxx
 */

/*  Revision History:
 *  09-02-94    Ken     Fixed Sun Alignment problems
 *  02-09-94    Leo     Removed a lot of things made obsolete by the new pattern
 *                      compiler. Updated a few comments in this file to reflect
 *                      the current situation.
 *  06-Nov-91   Wendy	ANSI task force 
 * 	??           ??     created
 */

#ifndef DP_ASM_H 
#define DP_ASM_H 

#include <util/ltx_trans_path.h>
#include "include/ltx2.h"


/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif



typedef struct dsp_microcode
    {
    WORD cpm_data_word:16 ALIGN_WORD;
    WORD cpy_sel:3 ALIGN_WORD;       
    WORD mea_tgen_en:1;
    WORD mea_tgen_start:1;
    WORD src_tgen_en:1;
    WORD src_tgen_start:1;
    WORD start_meas:1;
    WORD cpm_serial_clk:1;
    WORD cpm_serial_data:1;
    WORD cpm_serial_sel:1;
    WORD src_fifo_out:1;
    WORD src_fifo_ld:1;
    WORD src_tgen_clk:1;
    WORD src_tgen_adr:1;
    WORD src_adr_load:1;
    LWORD dsp_input_offset ALIGN_WORD;
    } DSP_MICROCODE;



 
/*
 *  prototype only in ANSI C and C++
 */
 
#ifdef  _LTX_PROTOTYPES

extern     BOOL    get_dsp_microcode 
	(
	DSP_MICROCODE *microcode, 
	WORD *conflict, 
	BOOL pattern
	);

extern     E_TERM          *cpm_dpm_map (SYMBOL *sym, TEXT *name, LCOUNT pos);

#else

extern     VOID    get_dsp_microcode ();
extern     E_TERM          *cpm_dpm_map ();
 
#endif

#ifdef  _LTX_CXX
    }
#endif

#endif /* DP_ASM_H */


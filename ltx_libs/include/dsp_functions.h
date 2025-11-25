/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1991, LTX Corporation, Westwood, MA
 *
 *************************************************************/
/*
 *  dsp_functions.h - function prototype for file ../ltx2/dsp_functions.cxx
 */
/*  Revision History: 
 *      02-09-94    Leo       Removed a bunch of obsolete prototypes
 *      11-07-91   Wendy    ANSI task force
 *      05/03/91    EYM     - Added dsp_convert_dims() and dsp_convert_trans() 
 *                              as externs; needed for pat_data.cxx
 *      02/28/91    EYM     - Created
 */

                                               
#ifndef DSP_FUNCTIONS_H 
#define DSP_FUNCTIONS_H 

#include <util/ltx_trans_path.h>
#include "include/io_blocks.hxx"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif


/*
 *  prototype only in ANSI C and C++
 */                                 

#ifdef _LTX_PROTOTYPES

extern  E_TERM *dsp_reduce(E_TERM *expr, INPUT_PARAMETERS *input_parms);
extern  VOID           dsp_convert_trans
	(
	LWORD n, 
	TRANSFORMATIONS *transformations, 
	E_TERM *expr_base, 
	PROC *proc_base, 
	ARG_LIST *arg_base 
	);
extern  VOID           dsp_convert_dims
	(
	LWORD n, 
	OUTPUT_PARAMETERS *outputs, 
	E_TERM *expr_base, 
	PROC *proc_base, 
	ARG_LIST *arg_base 
	);

#else
      
extern  E_TERM        *dsp_reduce();
extern  VOID           dsp_convert_dims();
extern  VOID           dsp_convert_trans();

#endif



#ifdef  _LTX_CXX
    }
#endif
                            

#endif /* DSP_FUNCTIONS_H */

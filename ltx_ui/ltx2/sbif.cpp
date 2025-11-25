/* 
 *  Sbif.c  -  Routines that parse built-in functions whose  
 *             parameters are too complex to parse in the normal 
 *             built-in procedure table 
 *
 *          Copyright 1988 - 1991, LTX Corporation
 * 
 *  Revision History:
 *  08-12-18    Albert  Added complex_to_real and real_to_complex BIF
 *  02-10-22    son     Alignment project: Removed p_pif_cmd(), p_pif_string().
 *
 *  02-08-18    son     Added ADC and DAC parsers(LTXun22649)
 *  02-06-14    son     Modified sbif_polar to take in an optional argument (LTXun21638)
 *  02-06-18    son     Added the parsing routines cartesian_to_polar() and polar_to_cartesian() 
 *                      (LTXun21638) 
 *  02-03-15    phud    Added CAST_OK to E_TERM pointer conversion in p_dimsize() 
 *  02-03-28    son     Added pack_words_into_lword and split_lword_into_words (LTXun20030)
 *  01-07-11    osam    Added p_mask_bits (LTXun14776) 
 *  01-04-17    ll      frac_to_float() et al. error checking improvement (LTXun14870)
 *  00-11-02    jjl     Added pick_segments bif
 *  00-10-06    jjl     changed get_socket_adapter to return serial number info
 *  00-08-25    jjl     Added pick_elements bif
 *  97-12-10    pstucki Added parser to handle the evaluation of enVision
 *                      expressions: p_evx_eval_expression. 
 *  
 *  97-06-17    gjr     Fixed restricted_get_board and iu_present so they
 *                      only allow sets, not words.
 *  97-01-31    gjr     Added restricted_board_chans
 *  97-01-27    gjr     Changed restricted_get_board to restricted_get_boards
 *  96-08-12    gjr     Added updated names and formats for inventory bifs.
 *  96-05-30    gjr     Added restricted_get_board and iu_present for inventory
 *  96-04-26    rfw     Initialized all TMP tmp local variable fields to zero
 *                      SPRs 8691, 8686.
 *  96-04-26    bnk     Added pif sbifs and constants.
 *  96-03-14    dano    Init 'typ' in dft() so that there is no UMR.
 *  95-03-21    jfs     Fixed p_dimsize to handle its two different calling
 *                         sequences, one for func call and one for proc call.
 *                         (spr 5933).
 *  01/01/95    Ken     Broke up long dereference chain for gnu 94q4 compiler quirk
 *  08-03-94    Ken     Fixed Sun alignment with "typ.dim = &dim1_anysize;"
 *  01-Mar-94   alski   Changed new_lcalloc to calloc.
 *  15-Apr-92   FLB     Added p_f_tm_list.
 *  24-Dec-91   JHP     Removed rms, sum, and avg -- they are no longer used
 *  12-Dec-91	judd	ANSI Task Force: renamed 'polar' to 'sbif_polar'.
 *  07-Nov-91   Wendy	ANSI task force
 *  12-18-90    EYM     Converted into C++
 *  10-11-90    FLB     Added p_tm_loadname
 *  08/06/90    JHP     Added transpose
 *  06/11/90    JHP     Added p_dimsize to parse the dimsize built-in for 
 *                      conformant arrays
 */ 
 
#include <util/ltx_trans_path.h>
#include <stdarg.h>
#include <stdlib.h>
#include <assert.h>

#include <math.h>
#include <errno.h>
#include "include/reduce.h"
#include "include/mathfct.h"

#include "include/ltx_std.h"
#include "include/sbif.h"
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h" 
#include "include/dseg.h"
#include "include/gen.h"                                           
#include "include/globals.h"
#include "include/bif.h"
#include "include/ltx2_error.h"
#include "include/func_tab.h"
#include "include/statement.h"
#include "include/subs.h"
#include "include/expr.h"
#include "include/teststmts.h"
#include "include/panic.h"
#include "include/decs.h"
#include "include/iostmt.h"
#include "include/expr.h"
#include "include/t_stmts_util.h"
#include "include/inv_comm_defs.h"
#include "include/tsc_subs.h"
#include "include/tm_data_types.h"
#include "include/ltx2_debug.h"
#include "../ltx_mtp/mtplib/mtp_proc_info.hxx"
#include "include/pin_stmts.h"
#include "include/fracfct.ph"
#include "include/directed_calibration.h"
#include "include/gsym.hxx"

#include "util/directed_cal_util.h"
#include "include/tm_macros.h"
#include "include/gen_lib.h"
#include "include/c_library.h"

#define PIF_NO_RESPONSE "no response"

/* Type definition for set_arr and read_arr 
 * A one dimension word array of any length 
 */
PRIVATE DIM_LIST    wrd_dim_list = {0, 2, NULL};
PRIVATE TDEF        wrd_arr = {ST_WORD, &wrd_dim_list, NULL};

/* Type definition for abs */
PRIVATE DIM_LIST    abs_input_dim = dim1_anysize;   // or is it dimx_anysize ?
PRIVATE TDEF        abs_input_typ = { ST_SHORT + ST_INTEGER + ST_FLOAT + ST_DOUBLE, &abs_input_dim, NULL };  

/* Type definition for the polar and fftfunctions. 
 * A two dimension array where the second dimension is exactly 2  
 */
PRIVATE DIM_LIST    dim2  = {2, 0, NULL};
PRIVATE DIM_LIST    dim1  = {0, 0, &dim2};
PRIVATE DIM_LIST    dim_2 = {0, 0, NULL};
PRIVATE DIM_LIST    dim_1 = {2, 0, &dim_2};

PRIVATE TDEF        typ_nby_2 = {ST_REAL, &dim_1, NULL};
PRIVATE TDEF        typ_nby2  = {ST_REAL, &dim1, NULL};

/* Type definition for the array crunching functions.  All these 
 * functions accept any sized array over the numeric types 
 */ 

/* Type definitions for real arrays of any size 
 */ 
PRIVATE TDEF        real_dim1_anysize = {ST_REAL, &dim1_anysize, NULL};

/* flags for DAC and ADC functions */
typedef enum {
    // DAC Functions
    FLG_DEA,        // dac_endpoint_analysis()
    FLG_DEC,        // dac_endpont_charactization()
    FLG_DBFA,       // dac_best_fit_analysis() 
    FLG_DBFC,       // dac_best_fit_characterization()
    // ADC functions
    FLG_AEA,        // adc_endpoint_analysis()
    FLG_AEC,        // adc_endpoint_chararitization()
    FLG_ABFA,       // adc_best_fit_analysis() 
    FLG_ABFC        // adc_best_fit_characterization()
} FuncFlg;

// flags for determining use of characterization and/or equalizer features
// with "gtoml" bifs, which are hardware independent routines that caculate
// jitter and time based measurements.
typedef enum {
    FLG_USE_EQ     = 1, // use equalizer algorithm for calc_wave_ac_params or calc_eye_ddj
    FLG_DO_CHAR    = 2, // return debug/characterization data
    FLG_DO_BOTH    = 3, // utilize features for both equalizer and characterization
    FLG_NOT_EITHER = 4  // not using equalizer or charaterization features
} ProcFlg;

typedef enum{
    FRAC_TO_FLOAT,
    FLOAT_TO_FRAC,
    FLOAT_TO_WORD_FRAC,
    FLOAT_TO_LWORD_FRAC,
    FRAC_TO_DOUBLE,
    DOUBLE_TO_FRAC,
    DOUBLE_TO_WORD_FRAC,
    DOUBLE_TO_LWORD_FRAC
}FracFunc;

PRIVATE VOID p_frac_float_func(BOOL func, E_TERM *term, FracFunc proc_num, const char *func_name);
PRIVATE VOID ParseADCFunc( STMT *s, FuncFlg flg );
PRIVATE VOID ParseDACFunc( STMT *s, FuncFlg flg );

PRIVATE VOID ParseCalcWaveAcProc( STMT *s, ProcFlg flg);
PRIVATE VOID ParseCalcRandJitProc (STMT *s, ProcFlg flg);
PRIVATE VOID ParseCalcEyeDdjProc (STMT *s, ProcFlg flg);
PRIVATE VOID ParseCalcJitSpectrmProc (STMT *s, ProcFlg flg);
PRIVATE VOID ParseCalcTjBerProc(STMT *s, ProcFlg flg);


/*-h-   DOUBLE unit_circle (val) 
 * 
 *      DOUBLE      val     - value to converge to the unit circle 
 * 
 *      Unit_circle converges values larger than 2pi to their 
 *      equivalent value less than 2pi.  It will not work correctly 
 *      for values that are more than maxint times 2pi. 
 */ 
 
#define unit_circle(val) (val - (((int) (val / (2.0 * PI))) * (2.0 * PI)))

  /*-h-   VOID set_arr (func, s) 
 * 
 *      BOOL    func    - YES if a function call / NO if proc call
 *      STMT    *s      - stmt to contain the set_arr call 
 * 
 *      Set_arr parses the set_arr built-in function and correctly
 *      fills s to reflect the call.   
 * 
 *      The set_arr built-in sets sequences of addresses in memory 
 *      according to the contents of an array.  Set_arr accepts  
 *      three parameters: 
 *
 *          1) The address to set (unsigned, value) 
 *          2) The array to use  (word, 1 dimension any length, reference) 
 *          3) The number of elements of the array to use (integer, value)
 */ 
VOID set_arr (BOOL func, STMT *s)
    { 
    ARG_LIST    *addr;
    ARG_LIST    *arr; 
    ARG_LIST    *size;    
     
  /*make sure this a function and not a procedure*/ 
    if (func) 
        p_error_str (NOT_A_FUNCTION, "set_arr");        
 
  /*get the address to set*/ 
    addr = need_expr_arg (unsigned_typ, DEFAULT_TC); 
    need (O_COMMA); 
 
  /*get the array to use as input*/ 
    addr->next = arr = need_lval_arg (&wrd_arr);
    need (O_COMMA);

  /*get the number of elements user wants to send*/ 
    arr->next = size = need_expr_arg (lword_typ, DEFAULT_TC);
    need (O_RPAREN);
 
  /*fill up the statement definition*/ 
    s->s_type = PROC_CALL; 
    s->typ.proc.typ.base_typ = 0; 
    s->typ.proc.args = addr; 
    s->typ.proc.proc_no = F_SET_ARR;
    }   


/*-h-   VOID read_arr (func, s) 
 * 
 *      BOOL        func    - YES if function call / NO if proc call
 *      STMT        *s      - statement to contain the read_arr call
 * 
 *      Read_arr parses the read_arr call and fills s accordingly 
 *
 *      The read_arr built-in reads sequences of addresses in memory 
 *      and fills an array with their values .  Read_arr accepts  
 *      three parameters: 
 *
 *          1) The first address to read (unsigned, value) 
 *          2) The array to fill  (word, 1 dimension any length, reference) 
 *          3) The number of words to read (integer, value)
 */ 
VOID read_arr (BOOL func, STMT *s)
    { 
    ARG_LIST    *addr;
    ARG_LIST    *arr; 
    ARG_LIST    *size;    
     
  /*make sure this a function and not a procedure*/ 
    if (func) 
        p_error_str (NOT_A_FUNCTION, "read_arr");        
 
  /*get the address to set*/ 
    addr = need_expr_arg (unsigned_typ, DEFAULT_TC);  
    need (O_COMMA); 
 
  /*get the array to fill*/ 
    addr->next = arr = need_lval_arg (&wrd_arr);
    need (O_COMMA);

  /*get the number of elements user wants to read*/ 
    arr->next = size = need_expr_arg (integer_typ, DEFAULT_TC);
    need (O_RPAREN);
 
  /*fill up the statement definition*/ 
    s->s_type = PROC_CALL; 
    s->typ.proc.typ.base_typ = 0; 
    s->typ.proc.args = addr; 
    s->typ.proc.proc_no = F_READ_ARR;
    }    
 
/*-h-   VOID sbif_polar (func, term)
 * 
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the 
 *                                polar call
 * 
 *      sbif_polar parses the polar function call and sets the expr term
 *      accordingly. 
 * 
 *      sbif_polar converts from cartesian coordinates to polar coordinates. 
 *      It accepts one array argument and returns an array of 
 *      the same type.  The array can be a two dimensional array  
 *      with only 2 elements in the second dimension (eg arr[*,2]) 
 *      where the the x coordinate is arr[*,1] and the y coordinate 
 *      is arr[*,2] or a one dimensional array where the x coordinates
 *      are on the odd indices and the y coordinates on the even 
 *      indices.   The base type of the arrays can be either floating
 *      or double. 
 *      
 *      The flag 'return_type' was added (LTXun21638) to indicate whether
 *      the unit in radian to be returned or the unit in degree
 *      to be returned
 */ 
VOID sbif_polar (BOOL func, E_TERM*term)
    { 
    ARG_LIST        *arr; 
    ARG_LIST        *return_type;
    ARG_LIST        *arr_dim;
    LEX_VAL         t; 
    COUNT           pos;
    E_TERM          *e;
 
  /*make sure this a function and not a procedure*/ 
    if (!func) 
        p_error_str (NOT_A_PROCEDURE, "sbif_polar");        

  /*remember where the argument started*/ 
    t = get_tok();
    pos = curval.pos;
    back_tok (t);

  /*get the array argument*/
    arr = need_expr_arg (typ_nby_2, DEFAULT_TC + ANY_ARRAY); 
    e = arr->arg.xpr;
  
  /*make sure it is the right type*/ 
    set_error_pos (pos); 
    if (e->typ.dim->next) 
        check_dims (&typ_nby_2, &e->typ, 0);
    set_error_pos (-1); 

    if (e->typ.dim->next)
        arr_dim = fill_expr_arg(fill_int_expr(ST_LWORD, 2)); /* two-demension array */
    else
        arr_dim = fill_expr_arg(fill_int_expr(ST_LWORD, 1)); /* one-demension array  */

    if (found(O_COMMA)) 
    {
	/* if return_type == TRUE, radian is returned, otherwise degree is returned */
	return_type = need_expr_arg(bool_typ, DEFAULT_TC);
    }
    else /* default, return_type is radian */
    {
	return_type = fill_expr_arg(fill_bool_expr(FALSE));
    }
 
  /*get the closing paren*/ 
    need (O_RPAREN);
    
    /* set the links in the linked list */
    /*
    arr->next     = arr_dim;
    arr_dim->next = return_type;
    */

  /*fill up the expression with the results*/
    term->typ = e->typ; 
    term->value.vals.func->args = arr; 
    term->value.vals.func->proc_no = (term->typ.base_typ & ST_FLOAT) ? F_POLAR_FLOAT : F_POLAR_DOUBLE;
 
    }

VOID cartesian_to_polar(BOOL func, E_TERM *term)
{
    ARG_LIST        *arr; 
    ARG_LIST        *return_type;
    ARG_LIST        *arr_dim;
    LEX_VAL         t; 
    COUNT           pos;
    E_TERM          *e;
 
  /*make sure this a function and not a procedure*/ 
    if (!func) 
        p_error_str (NOT_A_PROCEDURE, "sbif_polar");        

  /*remember where the argument started*/ 
    t = get_tok();
    pos = curval.pos;
    back_tok (t);
  /*get the array argument*/
    arr = need_expr_arg (typ_nby_2, DEFAULT_TC + ANY_ARRAY); 
    e = arr->arg.xpr;

  /*make sure it is the right type*/ 
    set_error_pos (pos); 
    if (e->typ.dim->next) 
        check_dims (&typ_nby_2, &e->typ, 0);
    set_error_pos (-1); 
    if (e->typ.dim->next)
	arr_dim = fill_expr_arg(fill_int_expr(ST_LWORD, 2)); /* two-demension array */
    else 
	arr_dim = fill_expr_arg(fill_int_expr(ST_LWORD, 1)); /* one-demension array  */

    if (found(O_COMMA)) 
    {
	/* if return_type == TRUE, radian is returned, otherwise degree is returned */
	return_type = need_expr_arg(bool_typ, DEFAULT_TC);
    }
    else /* default, return_type is radian */
    {
	return_type = fill_expr_arg(fill_bool_expr(TRUE));
    }
 
  /*get the closing paren*/ 
    need (O_RPAREN);
  /* set the links in the linked list */
    arr->next     = arr_dim;
    arr_dim->next = return_type;

  /*fill up the expression with the results*/
    term->typ = e->typ; 
    term->value.vals.func->args = arr; 
    term->value.vals.func->proc_no = (term->typ.base_typ & ST_FLOAT) ? F_CARTESIAN_TO_POLAR_FLOAT : F_CARTESIAN_TO_POLAR_DOUBLE;

}

VOID polar_to_cartesian(BOOL func, E_TERM *term)
{
    ARG_LIST        *arr; 
    ARG_LIST        *accept_type;
    ARG_LIST        *arr_dim;
    LEX_VAL         t; 
    COUNT           pos;
    E_TERM          *e;
 
  /*make sure this a function and not a procedure*/ 
    if (!func) 
        p_error_str (NOT_A_PROCEDURE, "sbif_polar");        

  /*remember where the argument started*/ 
    t = get_tok();
    pos = curval.pos;
    back_tok (t);
  /*get the array argument*/
    arr = need_expr_arg (typ_nby_2, DEFAULT_TC + ANY_ARRAY); 
    e = arr->arg.xpr;

  /*make sure it is the right type*/ 
    set_error_pos (pos); 
    if (e->typ.dim->next) 
        check_dims (&typ_nby_2, &e->typ, 0);
    set_error_pos (-1); 
    if (e->typ.dim->next)
	arr_dim = fill_expr_arg(fill_int_expr(ST_LWORD, 2)); /* two-demension array */
    else 
	arr_dim = fill_expr_arg(fill_int_expr(ST_LWORD, 1)); /* one-demension array  */


    if (found(O_COMMA)) 
    {
	/* if return_type == TRUE, radian is returned, otherwise degree is returned */
	accept_type = need_expr_arg(bool_typ, DEFAULT_TC);
    }
    else /* default, return_type is radian */
    {
	accept_type = fill_expr_arg(fill_bool_expr(TRUE));
    }
 
  /*get the closing paren*/ 
    need (O_RPAREN);
  /* set the links in the linked list */
    arr->next     = arr_dim;
    arr_dim->next = accept_type;

  /*fill up the expression with the results*/
    term->typ = e->typ; 
    term->value.vals.func->args = arr; 
    term->value.vals.func->proc_no = (term->typ.base_typ & ST_FLOAT) ? F_POLAR_TO_CARTESIAN_FLOAT : F_POLAR_TO_CARTESIAN_DOUBLE;

}

/*-h-   VOID fft (func, term)
 * 
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the call
 * 
 *      Fft parses the fft function call and sets the expr term  
 *      accordingly. 
 * 
 *      Fft performs an fft calculation on its array argument.  It 
 *      returns an array of the same type.  The array can be a two  
 *      dimensional array with only 2 elements in the second dimension  
 *      (eg arr[*,2]) or a one dimensional array of even dimension. 
 *      The base type of the arrays can be either floating or double. 
 * 
 *      Gen_fft is used to make the actual function call, since all 
 *      of the fft functions have the same basic syntax. 
 */ 
VOID fft (BOOL func, E_TERM *term)
    { 
    gen_fft (func, term, NO, NO); 
    }

/*-h-   VOID inverse_fft (func, term)
 * 
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the call
 * 
 *      Inverse_fft parses the inverse_fft function call and sets the 
 *      expr term accordingly. 
 * 
 *      Inverse_fft performs an inverse fft calculation on its array  
 *      argument.  It returns an array of the same type.  The array  
 *      can be a two dimensional array with only 2 elements in the  
 *      second dimension (eg arr[*,2]) or a one dimensional array of  
 *      even dimension.  The base type of the arrays can be either  
 *      floating or double. 
 * 
 *      Gen_fft is used to make the actual function call, since all 
 *      of the fft functions have the same basic syntax. 
 */ 
VOID inverse_fft (BOOL func, E_TERM *term)
    { 
    gen_fft (func, term, YES, NO); 
    }

/*-h-   VOID complex_fft (func, term)
 * 
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the call
 * 
 *      Complex_fft parses the complex_fft function call and sets the 
 *      expr term accordingly. 
 * 
 *      Complex_fft performs an complex fft calculation on its array  
 *      argument.  It returns an array of the same type.  The array  
 *      can be a two dimensional array with only 2 elements in the  
 *      second dimension (eg arr[*,2]) or a one dimensional array of  
 *      even dimension.  The base type of the arrays can be either  
 *      floating or double. 
 * 
 *      Gen_fft is used to make the actual function call, since all 
 *      of the fft functions have the same basic syntax. 
 */ 
VOID complex_fft (BOOL func, E_TERM *term)
    { 
    gen_fft (func, term, NO, YES); 
    }

/*-h-   VOID inverse_complex_fft (func, term)
 * 
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the call
 * 
 *      Inverse_complex_fft parses the inverse complex_fft function  
 *      call and sets the expr term accordingly. 
 * 
 *      Inverse_complex_fft performs an inverse complex fft calculation  
 *      on its array argument.  It returns an array of the same type.   
 *      The array can be a two dimensional array with only 2 elements  
 *      in the second dimension (eg arr[*,2]) or a one dimensional array  
 *      of even dimension.  The base type of the arrays can be either  
 *      floating or double. 
 * 
 *      Gen_fft is used to make the actual function call, since all 
 *      of the fft functions have the same basic syntax. 
 */ 
VOID inverse_complex_fft (BOOL func, E_TERM *term)
    { 
    gen_fft (func, term, YES, YES); 
    }

/*-h-   VOID gen_fft (func, term, inverse, complex)
 * 
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the call
 *      BOOL        inverse     - YES if this is the inverse call, 
 *                                no otherwise
 *      BOOL        complex     - YES if this is a complex call, 
 *                                no otherwise
 * 
 *      Gen_fft parses the fft functions (inverse and complex) 
 *      and sets the expr term accordingly. 
 * 
 *      Gen_fft performs an fft calculation on its array argument.  It 
 *      returns an array of the same type.  The array can be a two  
 *      dimensional array with only 2 elements in the second dimension  
 *      (eg arr[*,2]) or a one dimensional array of even dimension. 
 *      The base type of the arrays can be either floating or double. 
 * 
 *      There is one built-in function for both fft and inverse fft.
 *      The second argument to this function is a boolean that  
 *      specifies whether or not the function is inverse or not.
 */ 
VOID gen_fft (BOOL func, E_TERM *term, BOOL inverse, BOOL complex)
    { 
    ARG_LIST        *arr; 
    ARG_LIST        *inv;
    LEX_VAL         t; 
    COUNT           pos;
    E_TERM          *e;
    LWORD           alen;

  /*make sure this is a function and not a procedure*/ 
    if (!func) 
        if (complex)
            p_error_str (NOT_A_PROCEDURE, (TEXT*)(inverse ? "inverse_complex_fft" : "complex_fft"));        
        else /* not complex */
            p_error_str (NOT_A_PROCEDURE, (TEXT*)(inverse ? "inverse_fft" : "fft"));        

  /*remember where the argument started*/ 
    t = get_tok();
    pos = curval.pos;
    back_tok (t);

  /*get the array argument*/
    arr = need_expr_arg (typ_nby2, DEFAULT_TC + ANY_ARRAY); 
    e = arr->arg.xpr;

  /*make sure it is the right type*/ 
    set_error_pos (pos); 
    if (e->typ.dim->next) 
        check_dims (&typ_nby2, &e->typ, 0);

  /*if the size is known -- check it here*/
    if (b_size_expr (e)) 
        {
        alen = b_size_expr (e) / get_size (e->typ.base_typ);
        check_fft_len (alen, complex); 
        }
    set_error_pos (-1); 
 
  /*get the closing paren*/ 
    need (O_RPAREN);

  /*create the inverse argument */
    arr->next = inv = (ARG_LIST *) calloc (1, sizeof(ARG_LIST)); 
    inv->is_xpr = YES; 
    inv->arg.xpr = fill_bool_expr (inverse); 

  /*fill up the expression with the results*/
    term->typ = e->typ; 
    term->value.vals.func->args = arr; 
    if (complex)
        term->value.vals.func->proc_no =
            (term->typ.base_typ & ST_FLOAT) ? F_COMPLX_FFT_FLOAT : F_COMPLX_FFT_DOUBLE;
    else /* not complex */
        term->value.vals.func->proc_no =
            (term->typ.base_typ & ST_FLOAT) ? F_FFT_FLOAT : F_FFT_DOUBLE;
 
    }

/*-h-   VOID power_fft (func, term)            
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the call
 *
 *      Power_fft generates the call to the power_fft builtin function and fills
 *      in the expression term properly.  Power_fft returns an array half the
 *      size of the input array, plus one element, of the same base type.
 */
EXPORT VOID power_fft (BOOL func, E_TERM *term)
    {
    gen_power_fft (func, term, NO);
    }

/*-h-   VOID mag_fft (func, term)            
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the call
 *
 *      Mag_fft generates the call to the mag_fft builtin function and fills
 *      in the expression term properly.  Mag_fft returns an array half the
 *      size of the input array, plus one element, of the same base type.
 */
EXPORT VOID mag_fft (BOOL func, E_TERM *term)
    {
    gen_power_fft (func, term, YES);
    }

/*-h-   VOID power_cfft (func, term)            
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the call
 *
 *      power_cfft generates the call to the power_cfft builtin function and fills
 *      in the expression term properly.  power_cfft returns an array half the
 *      size of the input array, plus one element, of the same base type.
 */
EXPORT VOID power_cfft (BOOL func, E_TERM *term)
    {
    gen_power_complex_fft (func, term, NO);
    }

/*-h-   VOID mag_cfft (func, term)            
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the call
 *
 *      mag_cfft generates the call to the mag_cfft builtin function and fills
 *      in the expression term properly.  mag_cfft returns an array half the
 *      size of the input array, plus one element, of the same base type.
 */
EXPORT VOID mag_cfft (BOOL func, E_TERM *term)
    {
    gen_power_complex_fft (func, term, YES);
    }

/*-h-   VOID gen_power_complex_fft (func, term, mag)
 * 
 *      BOOL        func        - YES if function call, NO if procedure
 *                                call
 *      E_TERM      *term       - expression to fill up with the 
 *                                power_fft or mag_fft call
 *      BOOL        mag         - YES if this is the mag_fft call, 
 *                                no if power_fft
 * 
 *      gen_power_complex_fft parses the power_cfft and mag_cfft functions
 *      and sets the expr term accordingly. 
 * 
 *      gen_power_complex_fft performs an fft calculation on its array argument.  It 
 *      returns an array of the same base type.  The array can be a two  
 *      dimensional array with only 2 elements in the second dimension  
 *      (eg arr[*,2]) or a one dimensional array of even dimension. 
 *      The base type of the array must be float.
 * 
 *      There is one built-in function for both power_cfft and mag_cfft.
 *      The third argument to this function is a boolean that  
 *      specifies whether or not the function is mag_cfft.
 */ 
EXPORT VOID gen_power_complex_fft (BOOL func, E_TERM *term, BOOL mag)
    { 
    ARG_LIST       *arr; 
    ARG_LIST       *inv;
    LEX_VAL         t; 
    COUNT           pos;
    E_TERM         *e;
    DIM_LIST       *f_dim;
    LWORD           alen;

  /*make sure this is a function and not a procedure*/ 
    if (!func) 
        p_error_str (NOT_A_PROCEDURE, (TEXT*)(mag ? "mag_cfft" : "power_cfft"));        

  /*remember where the argument started*/ 
    t = get_tok();
    pos = curval.pos;
    back_tok (t);

  /*get the array argument*/
    arr = need_expr_arg (typ_nby2, DEFAULT_TC + ANY_ARRAY); 
    e = arr->arg.xpr;

  /*make sure it is the right type*/ 
    set_error_pos (pos); 
    if (e->typ.dim->next) 
        check_dims (&typ_nby2, &e->typ, 0);

  /*if the array size is known, check it here*/
    alen = b_size_expr (e) / get_size (e->typ.base_typ);
    if (b_size_expr (e)) 
        check_fft_len (alen, NO);
    set_error_pos (-1); 

  /*get the closing paren*/ 
    need (O_RPAREN);

  /*create the mag argument */
    arr->next = inv = (ARG_LIST *) calloc (1, sizeof(ARG_LIST)); 
    inv->is_xpr = YES; 
    inv->arg.xpr = fill_bool_expr (mag); 

  /* the type of the function should be properly dimensioned at the dimension
   * of the data array divided by two (ie:  n/2).  Build appropriate
   * TDEF and DIM_LIST.  If the input is a conf/slice array, the function 
   * dimensions are also unknown
   */

    f_dim = (DIM_LIST *) calloc (1, sizeof (DIM_LIST));
    if (alen)
        f_dim->hi   = alen / 2; 
    else 
        f_dim->hi = ANY_HI;
    f_dim->size = get_size (e->typ.base_typ);
    f_dim->next = NULL;

  /*fill up the expression with the results*/
    term->typ.base_typ = e->typ.base_typ; 
    term->typ.dim = f_dim;
    term->value.vals.func->args = arr; 

    if (mag)
    {
       term->value.vals.func->proc_no = 
        (term->typ.base_typ & ST_FLOAT) ? F_MAG_COMPLEX_FFT_FLOAT : F_MAG_COMPLEX_FFT_DOUBLE;
    }
    else
    {
       term->value.vals.func->proc_no = 
        (term->typ.base_typ & ST_FLOAT) ? F_POWER_COMPLEX_FFT_FLOAT : F_POWER_COMPLEX_FFT_DOUBLE;
    }
 
    }


/*-h-   VOID gen_power_fft (func, term, mag)
 * 
 *      BOOL        func        - YES if function call, NO if procedure
 *                                call
 *      E_TERM      *term       - expression to fill up with the 
 *                                power_fft or mag_fft call
 *      BOOL        mag         - YES if this is the mag_fft call, 
 *                                no if power_fft
 * 
 *      Gen_power_fft parses the power_fft and mag_fft functions
 *      and sets the expr term accordingly. 
 * 
 *      Gen_power_fft performs an fft calculation on its array argument.  It 
 *      returns an array of the same base type.  The array can be a two  
 *      dimensional array with only 2 elements in the second dimension  
 *      (eg arr[*,2]) or a one dimensional array of even dimension. 
 *      The base type of the array must be float.
 * 
 *      There is one built-in function for both power_fft and mag_fft.
 *      The third argument to this function is a boolean that  
 *      specifies whether or not the function is mag_fft.
 */ 
EXPORT VOID gen_power_fft (BOOL func, E_TERM *term, BOOL mag)
    { 
    ARG_LIST       *arr; 
    ARG_LIST       *inv;
    LEX_VAL         t; 
    COUNT           pos;
    E_TERM         *e;
    DIM_LIST       *f_dim;
    LWORD           alen;

  /*make sure this is a function and not a procedure*/ 
    if (!func) 
        p_error_str (NOT_A_PROCEDURE, (TEXT*)(mag ? "mag_fft" : "power_fft"));        

  /*remember where the argument started*/ 
    t = get_tok();
    pos = curval.pos;
    back_tok (t);

  /*get the array argument*/
    arr = need_expr_arg (typ_nby2, DEFAULT_TC + ANY_ARRAY); 
    e = arr->arg.xpr;

  /*make sure it is the right type*/ 
    set_error_pos (pos); 
    if (e->typ.dim->next) 
        check_dims (&typ_nby2, &e->typ, 0);

  /*if the array size is known, check it here*/
    alen = b_size_expr (e) / get_size (e->typ.base_typ);
    if (b_size_expr (e)) 
        check_fft_len (alen, NO);
    set_error_pos (-1); 

  /*get the closing paren*/ 
    need (O_RPAREN);

  /*create the mag argument */
    arr->next = inv = (ARG_LIST *) calloc (1, sizeof(ARG_LIST)); 
    inv->is_xpr = YES; 
    inv->arg.xpr = fill_bool_expr (mag); 

  /* the type of the function should be properly dimensioned at the dimension
   * of the data array divided by two, plus one. (n/2 + 1).  Build appropriate
   * TDEF and DIM_LIST.  If the input is a conf/slice array, the function 
   * dimensions are also unknown
   */

    f_dim = (DIM_LIST *) calloc (1, sizeof (DIM_LIST));
    if (alen)
        f_dim->hi   = alen / 2 + 1; 
    else 
        f_dim->hi = ANY_HI;
    f_dim->size = get_size (e->typ.base_typ);
    f_dim->next = NULL;

  /*fill up the expression with the results*/
    term->typ.base_typ = e->typ.base_typ; 
    term->typ.dim = f_dim;
    term->value.vals.func->args = arr; 
    term->value.vals.func->proc_no = 
        (term->typ.base_typ & ST_FLOAT) ? F_PWR_FFT_FLOAT : F_PWR_FFT_DOUBLE;
 
    }

/*-h-   VOID check_fft_len (len, complex)
 *
 *      LWORD   len     - the length of an fft argument array
 *      BOOL    complex - flag for complex fft
 *
 *      Makes sure that the length of an argument to any of the fft functions
 *      is at least 4 (8 for complex ffts), and a power of two. Calls the
 *      error handler if not.
 */
VOID check_fft_len (LWORD   len, BOOL complex)
    {
    COUNT   shcnt = 0;

    /* make sure length is a power of 2 */
    
    /* take out the check for power of 2 - spr 81848 */
    /*
    while (!(len & 1))
        {
        len >>= 1;
        ++shcnt;
        }
    
    if (len != 1)
        p_error (BAD_FFT_LEN, complex ? 8 : 4);
     */

    /* make sure length is at least 4 (normal) or 8 (complex) */
    if (len < (complex ? 8 : 4))
        p_error (BAD_FFT_LEN, complex ? 8 : 4);
    }

/*-h-   VOID fir_filter (func, term)
 * 
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the 
 *                                polar call
 * 
 *      Fir_filter parses the finite impulse response filter function  
 *      call and sets the expr term accordingly. 
 * 
 *      Fir_filter accepts two real array arguments.  Each of the 
 *      arguments must be of the same type.  It returns an array 
 *      of the same type as the first argument.
 */ 
VOID fir_filter (BOOL func, E_TERM *term)
    { 
    DIM_LIST    *d_ptr;
    ARG_LIST    *x; 
    TDEF        typ = {0, NULL, NULL};
 
  /*make sure this is a function and not a procedure*/ 
    if (!func) 
        p_error_str (NOT_A_PROCEDURE, "fir_filter");        

  /*get the first argument*/
    x = need_expr_arg (real_dim1_anysize, DEFAULT_TC);
 
  /*second argument must be an array of the same type as the first*/    
    need (O_COMMA);
    typ.base_typ = x->arg.xpr->typ.base_typ; 
    d_ptr = &dim1_anysize;
    typ.dim = d_ptr;
    x->next = need_expr_arg (typ, DEFAULT_TC);
    
  /*get the closing paren*/ 
    need (O_RPAREN);

  	/*fill up the term*/
    term->typ = cpy_typ (x->arg.xpr->typ); 
    term->value.vals.func->args = x; 
    term->value.vals.func->proc_no =
        (typ.base_typ == ST_FLOAT) ? F_FIR_FILTER_FLOAT : F_FIR_FILTER_DOUBLE;    

    }
 
/*-h-   VOID fir_filter_open (func, term)
 * 
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the 
 *                                polar call
 * 
 *      Fir_filter_open  parses the open finite impulse response filter  
 *      function call and sets the expr term accordingly. 
 * 
 *      Fir_filter_open accepts two real array arguments.  Each 
 *      argument must be of the same type.  It returns an array of 
 *      the same base type whose length is the sum of the number of 
 *      elements in each of the arguments minus one.  If either input array 
 *      is a conf/slice array, the resulting length is unknown.
 */ 
VOID fir_filter_open (BOOL func, E_TERM *term)
    { 
    DIM_LIST    *d_ptr;
    ARG_LIST    *x; 
    ARG_LIST    *y;

  /* typ needs to be initialized to zero for its fields to satisfy purify */
    TDEF        typ = {0, NULL, NULL};
 
  /*make sure this is a function and not a procedure*/ 
    if (!func) 
        p_error_str (NOT_A_PROCEDURE, "fir_filter_open");        

  /*get the first argument*/
    x = need_expr_arg (real_dim1_anysize, DEFAULT_TC);
 
  /*second argument must be an array of the same type as the first*/    
    need (O_COMMA);
    typ.base_typ = x->arg.xpr->typ.base_typ; 
    d_ptr = &dim1_anysize;
    typ.dim = d_ptr;
    x->next = y = need_expr_arg (typ, DEFAULT_TC);
    
  /*get the closing paren*/ 
    need (O_RPAREN);

  /*fill up the term*/
    term->typ = cpy_typ (x->arg.xpr->typ); 
    if ((x->arg.xpr->typ.dim->hi == ANY_HI) || (y->arg.xpr->typ.dim->hi == ANY_HI))
        term->typ.dim->hi = ANY_HI;
    else 
        term->typ.dim->hi = x->arg.xpr->typ.dim->hi + y->arg.xpr->typ.dim->hi - 1;
    term->value.vals.func->args = x; 
    term->value.vals.func->proc_no =
        (typ.base_typ == ST_FLOAT) ? F_FIR_FOPEN_FLOAT : F_FIR_FOPEN_DOUBLE;    
    }

/*-h-   VOID demodulation_80211b (func, term)
 * 
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the 
 *                                polar call
 * 
 *      is a conf/slice array, the resulting length is unknown.
 */ 
VOID demodulation_80211b (BOOL func, E_TERM *term)
    { 
    DIM_LIST    *d_ptr;
    ARG_LIST    *x; 
    ARG_LIST    *y;
    ARG_LIST    *z;
    ARG_LIST    *w;
    ARG_LIST    *flag     = NULL;
    ARG_LIST *constellation     = NULL;
    BOOL      is_constellation  = FALSE;
    ARG_LIST *rms     = NULL;
    BOOL      is_rms  = FALSE;
    ARG_LIST *evm     = NULL;
    BOOL      is_evm  = FALSE;
    BOOL      done=FALSE;
    INT       flg=0;

  /* typ needs to be initialized to zero for its fields to satisfy purify */
    TDEF        typ = {0, NULL, NULL};
 
  /*make sure this is a function and not a procedure*/ 
    if (!func) 
        p_error_str (NOT_A_PROCEDURE, "demodulation_80211b");        

  /*get the first argument*/
    w = need_expr_arg (real_dim1_anysize, DEFAULT_TC);
 
  /*second argument must be an array of the same type as the first*/    
    need (O_COMMA);
    typ.base_typ = w->arg.xpr->typ.base_typ; 
    d_ptr = &dim1_anysize;
    typ.dim = d_ptr;
    w->next = x = need_expr_arg (typ, DEFAULT_TC);
    need (O_COMMA);

  /*get the third argument- data_rate*/
    x->next=y= need_expr_arg (integer_typ, DEFAULT_TC);
 
    need (O_COMMA);

  /*get the fourth argument oversample*/
    y->next=z = need_expr_arg (integer_typ, DEFAULT_TC);
 
    z->next=NULL;
    
    if(found(O_COMMA))
    {
        if(found_id("con"))
        {
            constellation = need_expr_arg( flt_arr_any_2_typ, ARRAY_MUST_BE_LVAL );
            is_constellation = TRUE;
            flg|=1;
        }
        else if(found_id("evm"))
        {
            evm = need_expr_arg( std_flt_array_typ, ARRAY_MUST_BE_LVAL );
            is_evm = TRUE;
            flg|=2;
        }
        else if(found_id("rms"))
        {
	    rms=getf_lval_arg(all_num_array_typ, SCALAR+ANY_ARRAY+FORCE_TYP);
            is_rms = TRUE;
            flg|=4;
        }
        else
            p_error( GENERIC, "Must be con or evm or rms" );
    }
    else
    {    
        need (O_RPAREN);
        done=TRUE;
    }
    if(done==FALSE)
    {
        if(found(O_COMMA))
	{
            if(found_id("con"))
            {
                if(is_constellation==FALSE)
                {
                    constellation = need_expr_arg( flt_arr_any_2_typ, ARRAY_MUST_BE_LVAL );
                    is_constellation = TRUE;
                    flg|=1;
                }
                else
                    p_error( GENERIC, "con is specified twice" );
            }
            else if(found_id("evm"))
            {
                if(is_evm==FALSE)
	        {
                    evm = need_expr_arg( std_flt_array_typ, ARRAY_MUST_BE_LVAL );
                    is_evm = TRUE;
                    flg|=2;
	        }
                else
                    p_error( GENERIC, "evm is specified twice" );
            }
            else if(found_id("rms"))
            {
                if(is_rms==FALSE)
                {
	            rms=getf_lval_arg(all_num_array_typ, SCALAR+ANY_ARRAY+FORCE_TYP);
                    is_rms = TRUE;
                    flg|=4;
    	         }
                else
                    p_error( GENERIC, "rms is specified twice" );
            }
            else
                p_error( GENERIC, "Must be con or evm or rms" );
        }
        else  
        {  
            need (O_RPAREN);
            done=TRUE;
        }
    }
    if(done==FALSE)
    {
        if(found(O_COMMA))
	{
            if(found_id("con"))
            {
                if(is_constellation==FALSE)
                {
                    constellation = need_expr_arg( flt_arr_any_2_typ, ARRAY_MUST_BE_LVAL );
                    is_constellation = TRUE;
                    flg|=1;
                }
                else
                    p_error( GENERIC, "con is specified twice" );
            }
            else if(found_id("evm"))
            {
                if(is_evm==FALSE)
	        {
                    evm = need_expr_arg( std_flt_array_typ, ARRAY_MUST_BE_LVAL );
                    is_evm = TRUE;
                    flg|=2;
	        }
                else
                    p_error( GENERIC, "evm is specified twice" );
            }
            else if(found_id("rms"))
            {
                if(is_rms==FALSE)
                {
	            rms=getf_lval_arg(all_num_array_typ, SCALAR+ANY_ARRAY+FORCE_TYP);
                    is_rms = TRUE;
                    flg|=4;
    	         }
                else
                    p_error( GENERIC, "rms is specified twice" );
            }
            else
                p_error( GENERIC, "Must be con or evm or rms" );
        }
        else  
        {  
            need (O_RPAREN);
            done=TRUE;
        }
    }
    if(done==false)
        need (O_RPAREN);

    flag = fill_expr_arg(fill_int_expr(ST_INTEGER,flg));
    flag->next=NULL;
    if(rms)
        rms->next=flag;
    else if(evm)
        evm->next=flag;
    else if(constellation)
        constellation->next=flag;
    else
        z->next=flag;
    
    if(rms)
    {
        if(evm)
            evm->next=rms;
        else if(constellation)
            constellation->next=rms;
        else
            z->next=rms;
    }
    if(evm)
    {
        if(constellation)
            constellation->next=evm;
        else 
            z->next=evm;
    }
    if(constellation)
        z->next=constellation;

  /*fill up the term*/
    term->typ.base_typ = w->arg.xpr->typ.base_typ; 
    //    term->typ.dim->size=sizeof(float);
    //    term->typ.dim = NULL;
    //    if ((w->arg.xpr->typ.dim->hi == ANY_HI) || (x->arg.xpr->typ.dim->hi == ANY_HI))
    //  term->typ.dim->hi = ANY_HI;
    //    else 
    //  term->typ.dim->hi = w->arg.xpr->typ.dim->hi + x->arg.xpr->typ.dim->hi - 1;
    term->value.vals.func->args = w; 
    term->value.vals.func->proc_no =
        ( w->arg.xpr->typ.base_typ == ST_FLOAT) ? F_DEMOD_80211B_FLOAT : F_DEMOD_80211B_DOUBLE;    
    }
/*-h-   VOID correlation (func, term)
 * 
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the 
 *                                polar call
 * 
 *      Correlation parses the scalar correlation function call  
 *      and sets the expr term accordingly. 
 * 
 *      Correlation accepts two real array arguments.  Each 
 *      argument must be of the same type.  It returns a scalar of 
 *      the same base type as the arguments.
 */ 
VOID correlation (BOOL func, E_TERM *term)
    { 
    DIM_LIST    *d_ptr;
    ARG_LIST    *x; 
    TDEF        typ = {0, NULL, NULL};
 
  /*make sure this is a function and not a procedure*/ 
    if (!func) 
        p_error_str (NOT_A_PROCEDURE, "correlation");

  /*get the first argument*/
    x = need_expr_arg (real_dim1_anysize, DEFAULT_TC);
 
  /*second argument must be an array of the same type as the first*/    
    need (O_COMMA);
    typ.base_typ = x->arg.xpr->typ.base_typ; 
    d_ptr = &dim1_anysize;
    typ.dim = d_ptr;
    x->next = need_expr_arg (typ, DEFAULT_TC);
    
  /*get the closing paren*/ 
    need (O_RPAREN);

  /*fill up the term*/
    term->typ.base_typ = x->arg.xpr->typ.base_typ; 
    term->typ.dim = NULL;
    term->value.vals.func->args = x; 
    term->value.vals.func->proc_no =
        (typ.base_typ == ST_FLOAT) ? F_CORREL_S_FLOAT : F_CORREL_S_DOUBLE;
    }

/*-h-   VOID dft (func, s)
 * 
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      STMT        *s          - statement to fill up with the 
 *                                polar call
 * 
 *      dft parses the dft procedure call and fills the statement
 *      accordingly. 
 * 
 *      Dft accepts the following arguments: 
 *           
 *          A       - real array (lval)
 *          B       - real array
 *          Ft      - integer 
 *          Fs      - integer 
 *          N       - integer 
 * 
 *      A and B must be of the same base type.  All restrictions on 
 *      the actual sizes of A and B are enforced by the runtime.
 */ 
VOID dft (BOOL func, STMT *s)
    { 
    DIM_LIST    *d_ptr;
    ARG_LIST    *a; 
    ARG_LIST    *b; 
    ARG_LIST    *ft; 
    ARG_LIST    *fs; 
    
    TDEF        typ = {0, NULL, NULL};
 
  /*make sure this is a procedure and not a function*/ 
    if (func) 
        p_error_str (NOT_A_FUNCTION, "dft"); 

  /*get the first argument*/
    a = need_lval_arg (&real_dim1_anysize);
 
  /*second argument must be an array of the same type as the first*/    
    need (O_COMMA);
    typ.base_typ = a->arg.lval->typ.base_typ; 
    d_ptr = &dim1_anysize;
    typ.dim = d_ptr;
    a->next = b = need_expr_arg (typ, DEFAULT_TC);
    
  /*remaining three arguments are all integers*/ 
    need (O_COMMA);
    b->next = ft = need_expr_arg (integer_typ, DEFAULT_TC); 
    need (O_COMMA);
    ft->next = fs = need_expr_arg (integer_typ, DEFAULT_TC); 
    need (O_COMMA);
    fs->next = need_expr_arg (integer_typ, DEFAULT_TC);

  /*get the closing paren*/ 
    need (O_RPAREN);

  /*fill up the statement*/
    s->s_type = PROC_CALL; 
    s->typ.proc.typ.base_typ = 0; 
    s->typ.proc.typ.dim = NULL; 
    s->typ.proc.args = a; 
    s->typ.proc.proc_no = (typ.base_typ == ST_FLOAT) ? F_DFT_FLOAT : F_DFT_DOUBLE;
    }
 
/*-h-   VOID correlated (func, s)
 * 
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      STMT        *s          - statement to fill up with the 
 *                                polar call
 * 
 *      Correlated parses the array correlation procedure call  
 *      and sets the statement accordingly. 
 * 
 *      Correlated accepts the following arguments: 
 *           
 *          C       - real array (lval)
 *          A       - real array  
 *          B       - real array
 *          S1      - integer 
 *          S2      - integer
 * 
 *      C, A and B must be of the same base type.  All restrictions on 
 *      the actual sizes of C, A and B are enforced by the runtime.
 */ 
VOID correlated (BOOL func, STMT *s)
    { 
    DIM_LIST    *d_ptr;
    ARG_LIST    *c; 
    ARG_LIST    *a;
    ARG_LIST    *b; 
    ARG_LIST    *s1; 
    
    TDEF        typ = {0, NULL, NULL};
 
  /*make sure this is a procedure and not a function*/ 
    if (func) 
        p_error_str (NOT_A_FUNCTION, "correlated");

  /*get the first argument*/
    c = need_lval_arg (&real_dim1_anysize);
 
  /*second and third arguments must be an array of the same type as the first*/    
    need (O_COMMA);
    typ.base_typ = c->arg.lval->typ.base_typ; 
    d_ptr = &dim1_anysize;
    typ.dim = d_ptr;
    c->next = a = need_expr_arg (typ, DEFAULT_TC);
    need (O_COMMA);
    a->next = b = need_expr_arg (typ, DEFAULT_TC);
    
  /*remaining two arguments are integers*/ 
    need (O_COMMA);
    b->next = s1 = need_expr_arg (integer_typ, DEFAULT_TC); 
    need (O_COMMA);
    s1->next = need_expr_arg (integer_typ, DEFAULT_TC);

  /*get the closing paren*/ 
    need (O_RPAREN);

  /*fill up the statement*/
    s->s_type = PROC_CALL; 
    s->typ.proc.typ.base_typ = 0; 
    s->typ.proc.typ.dim = NULL; 
    s->typ.proc.args = c; 
    s->typ.proc.proc_no =
        (typ.base_typ == ST_FLOAT) ? F_CORREL_A_FLOAT : F_CORREL_A_DOUBLE;
    }
 
/*-h-   VOID correlated_open (func, s)
 * 
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      STMT        *s          - statement to fill up with the 
 *                                polar call
 * 
 *      Correlated_open parses the array open correlation procedure call  
 *      and sets the statement accordingly. 
 * 
 *      Correlated_open  accepts the following arguments: 
 *           
 *          C       - real array (lval)
 *          A       - real array  
 *          B       - real array
 *          S1      - integer 
 *          S2      - integer
 * 
 *      C, A and B must be of the same base type.  All restrictions on 
 *      the actual sizes of C, A and B are enforced by the runtime.
 */ 
VOID correlated_open (BOOL func, STMT *s)
    { 
    DIM_LIST    *d_ptr;
    ARG_LIST    *c; 
    ARG_LIST    *a;
    ARG_LIST    *b; 
    ARG_LIST    *s1; 
    
    TDEF        typ = {0, NULL, NULL};
 
  /*make sure this is a procedure and not a function*/ 
    if (func) 
        p_error_str (NOT_A_FUNCTION, "correlated");

  /*get the first argument*/
    c = need_lval_arg (&real_dim1_anysize);
 
  /*second and third arguments must be an array of the same type as the first*/    
    need (O_COMMA);
    typ.base_typ = c->arg.lval->typ.base_typ; 
    d_ptr = &dim1_anysize;
    typ.dim = d_ptr;
    c->next = a = need_expr_arg (typ, DEFAULT_TC);
    need (O_COMMA);
    a->next = b = need_expr_arg (typ, DEFAULT_TC);
    
  /*remaining two arguments are integers*/ 
    need (O_COMMA);
    b->next = s1 = need_expr_arg (integer_typ, DEFAULT_TC); 
    need (O_COMMA);
    s1->next = need_expr_arg (integer_typ, DEFAULT_TC);

  /*get the closing paren*/ 
    need (O_RPAREN);

  /*fill up the statement*/
    s->s_type = PROC_CALL; 
    s->typ.proc.typ.base_typ = 0; 
    s->typ.proc.typ.dim = NULL; 
    s->typ.proc.args = c; 
    s->typ.proc.proc_no =
        (typ.base_typ == ST_FLOAT) ? F_OCORREL_A_FLOAT : F_OCORREL_A_DOUBLE;
    }

/*-h-   VOID p_dimsize (is_func, arg2)
 *
 *      BOOL        is_func     - YES is function call, NO if procedure
 *                                call.
 *      VOID       *arg2        - points to an E_TERM if is_func is true
 *                                points to a  STMT   if is_func is false
 * 
 *      p_dimsize parses the dimsize function, which takes two arguments, a 
 *      conformant array lval and the dimension whose upper bound is desired,
 *      returning the upper bound of the specified dimension. 
 *      
 */ 
 
VOID p_dimsize (BOOL is_func, VOID *arg2)
    { 
    ARG_LIST    *arr;
    BOOL         flag_bool;
    WORD         flag_val;
    SYMBOL      *sym_ptr;
    E_TERM      *term;
    STMT        *s;

  /* make the choice between E_TERM and STMT * for arg2 */
    term = (is_func? (CAST_OK E_TERM *)arg2:    NULL);

    /* Called from parse_proc(STMBOL*,STMT*). -- ALIGNMENT project */
    s    = (is_func? NULL:              (CAST_OK STMT *)arg2);
    

  /*get the array lval and make sure its a conformant array*/ 
    arr = need_lval_arg (&all_typ_arrays);    
    sym_ptr =  arr->arg.lval->sym;
    flag_val =  sym_ptr->flags;
    flag_bool =  ((flag_val & ST_CONF_ARR) != 0);
    if (!(flag_bool)) 
        p_error (CONF_ARG_ONLY, arr->arg.lval->sym->name); 
    need (O_COMMA);
 
  /*get the dimension number*/ 
    arr->next = need_expr_arg (integer_typ, DEFAULT_TC);
 
  /* We do different things in function than procedure calls */
    if (is_func) /*fill up the expression*/ 
        {
        term->typ.base_typ = ST_INTEGER; 
        term->value.vals.func->args = arr; 
        term->value.vals.func->proc_no = F_GET_DIM_SIZE; 
      }
    else
      {
        s->typ.proc.typ.base_typ = ST_INTEGER;
        s->typ.proc.args         = arr;
        s->typ.proc.proc_no      = F_GET_DIM_SIZE;
      }
    need (O_RPAREN);
  }

/*-h-   VOID transpose (func, s) 
 * 
 *      BOOL        func        - TRUE if function call, FALSE if procedure call 
 *      STMT        *s          - statement to fill up with the transpose call 
 * 
 *      transpose parses the transpose procedure call and sets the statement 
 *      accordingly.  It accepts the following arguments: 
 * 
 *          IN  src_arr[?,?]    - source array 
 *          OUT dst_arr[?,?]    - destination array 
 * 
 *      The rows and columns from the source array are swapped to form the 
 *      destination array.  If the dimensions are known at compile time,  
 *      they will be checked to insure that dim1 of src_arr matches dim2 of 
 *      dst_arr and vice-versa.  If the dimensions are not known, the runtime 
 *      will only check to insure that the sizes of the source and destination 
 *      are the same. 
 */ 
VOID transpose (BOOL    func, STMT    *s)
    { 
    PRIVATE TDEF    all_dim2_anysize = {ST_ALL, &dim2_anysize, NULL};
    TDEF            typ = {0, NULL, NULL}; 
    ARG_LIST        *src; 
    DIM_LIST        loc_dim1;
    DIM_LIST        loc_dim2;
    INT             size;
     
  /*make sure this is a procedure and not a function*/ 
    if (func) 
        p_error_str (NOT_A_FUNCTION, "transpose"); 
 
  /*get the first array*/ 
    src = need_expr_arg (all_dim2_anysize, DEFAULT_TC); 
    need (O_COMMA); 
 
  /*determine the type for the second array*/ 
    typ.base_typ = src->arg.xpr->typ.base_typ;  /* base type is the same */
    loc_dim1 = *(src->arg.xpr->typ.dim->next);      /* second dimension first */
    loc_dim2 = *(src->arg.xpr->typ.dim);            /* first dimension second */
    loc_dim1.next = &loc_dim2; 
    loc_dim2.next = NULL;
    typ.dim = &loc_dim1; 
    size = (INT)loc_dim1.size; 
    loc_dim1.size = loc_dim2.size; 
    loc_dim2.size = size;
 
  /*get the second array*/ 
    src->next = need_lval_arg (&typ); 
 
  /*get the closing paren*/ 
    need (O_RPAREN); 
 
  /*fill up the statement*/ 
    s->s_type = PROC_CALL; 
    s->typ.proc.typ.base_typ = 0; 
    s->typ.proc.typ.dim = NULL; 
    s->typ.proc.args = src;
    s->typ.proc.proc_no = F_TRANSPOSE; 
    }


/*-h-   ARG_LIST *need_expr_arg (typ, flags) 
 *
 *      TDEF    typ         - type of expression desired
 *      WORD    flags       - flags that define how type checking 
 *                            should be done on the resulting expression 
 *                            The flags are those for get_expr()
 *
 *  return a parsed and reduced expression in an argument
 */
ARG_LIST *need_expr_arg (TDEF typ, WORD flags)
    { 
    ARG_LIST    *arg; 
 
    arg = (ARG_LIST *) calloc (1, sizeof (ARG_LIST));     
    arg->arg.xpr = get_expr (typ, flags); 
    arg->is_xpr = YES; 
 
    return (arg); 
    } 
 
/*-h-   VOID p_tm_load_file (func, term)
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the call
 * 
 *      p_tm_load_file parses the tm_load_file function.  It accepts two arguments, a 
 *      TM name and optionally a string used to identify which sub-section load file
 *      for the TM is desired.
 *      It returns a string containing the load file name truncated to MAX_STR_LEN and 
 *      a zero length string when the indicated file name is not found.
 */ 
EXPORT VOID p_tm_load_file (BOOL    func, E_TERM *term)
    { 
    ARG_LIST    *tmid;
    ARG_LIST    *tag;
    E_TERM      *nterm;

        /* make sure this is a function and not a procedure */ 
    if (!func) 
        p_error_str (NOT_A_PROCEDURE, "tm_load_file");

    tmid = fill_expr_arg (get_tmid());

    if (found(O_COMMA))
        {
        tag = need_expr_arg (string_typ , DEFAULT_TC);
        }
    else
        {
#ifdef REQ_2ND_ARG
        tag = need_expr_arg (string_typ , DEFAULT_TC);
#else
        nterm = tree(L_SCON, curval.pos, NULL, NULL);
        nterm->value.vals.str.slen = 0;
        nterm->value.vals.str.sptr = NULL;
        tag = fill_expr_arg(nterm) ;
#endif
        }
    tmid->next = tag;
    need (O_RPAREN);

        /* fill up the expression */ 
    term->typ.base_typ              = ST_STRING; 
    term->value.vals.func->args     = tmid; 
    term->value.vals.func->proc_no  = F_TM_LOAD_FILE;
    }

/*-h- EXPORT VOID p_f_tm_list (func, term)
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the call
 * 
 *      p_tm_list parses the tm_list function.  It accepts a user defined number of
 *      arguments.  All arguments must correspond to TM names.  This function must
 *      pass these to the BIF as WORDs on the stack followed by a WORD indicating the
 *      the number of arguments being passed.
 *      It returns a list containing the TMIDs provided as arguments.
 */ 
EXPORT VOID p_f_tm_list 
    (
    BOOL    func, 
    E_TERM *term
    )
    { 
    ARG_LIST    *tmid;
    ARG_LIST    *arg_list;
    ARG_LIST    *tag;
    COUNT       arg_cnt;

        /* make sure this is a function and not a procedure */ 
    if (!func) 
        p_error_str (NOT_A_PROCEDURE, "tm_list");

    arg_list = tmid = fill_expr_arg (get_tmid());
    arg_cnt  = 1;

    while (found(O_COMMA))
        {
        tag = fill_expr_arg (get_tmid());
        tmid->next = tag;
        tmid = tag;
        arg_cnt++;
        }
    need (O_RPAREN);

    tag = fill_expr_arg (fill_int_expr (ST_WORD, arg_cnt));
    tmid->next = tag;
    tmid = tag;

        /* fill up the expression */ 
    term->typ.base_typ              = ST_LIST; 
    term->value.vals.func->args     = arg_list; 
    term->value.vals.func->proc_no  = F_TM_LIST;
    }


/*-h- ARG_LIST *pif_get_args ()
 *********************************************************************************
 *
 *    PURPOSE:      pif_get_args constructs an argument list.  The first argument
 *                  is mandatory.  All other arguments are optional.  Optional
 *                  arguments not supplied by the user are flagged to the TC bif 
 *                  as follows:
 *
 *                  no status argument:    NULL pointer
 *                  no response argument:  "no response" string value
 *                  no data argument:      NULL string value (i.e. "")
 *
 *                  If an optional argument is not supplied by the user, the 
 *                  default argument is constucted.
 *
 *
 *    ASSUMPTIONS:  The argument list is assumed to be: 
 *
 *                  proc (array, array, array, lword)
 *
 *    ARGUMENTS:    None.
 *
 *    RETURNS:      The final argument list.
 *
 *********************************************************************************
 */
ARG_LIST *pif_get_args ()
    {

    ARG_LIST    *cmd_array;
    ARG_LIST    *data_array;
    ARG_LIST    *response_array;
    ARG_LIST    *status_arg;

    /* get the command */
    cmd_array = need_expr_arg(string_typ , DEFAULT_TC);

    /* Get the optional data array.  If no data supplied, construct the */
    /* default argument to indicate this to the TC.                     */
    if  (found(O_COMMA) )
        {
        data_array = need_expr_arg(string_typ , DEFAULT_TC);
        }
    else
        {
        data_array = fill_expr_arg (fill_str_expr(""));
        }

    cmd_array->next = data_array;

    /* Get the optional response array. If no response variable supplied, */
    /* construct the default argument to indicate this to the TC.         */
    if  (found(O_COMMA) )
        {
        response_array = need_string_lval();
        }
    else
        {
        response_array = fill_expr_arg (fill_str_expr(PIF_NO_RESPONSE));
        }

    data_array->next = response_array;

    /* Get the status LWORD.  If no status variable supplied, construct the */
    /* default argument to indicate this to the TC.                         */
    if  (found(O_COMMA) )
        {
        status_arg = need_lval_arg (&lword_typ);
        }
    else
        {
        status_arg = fill_expr_arg (fill_int_expr(ST_LWORD, 0));
        status_arg->next = NULL;
        }

    response_array->next = status_arg;

    /* Get the right parentheses */
    need (O_RPAREN);
    return(cmd_array);
    }

/*-h-   ARG_LIST *need_string_lval ()
 *********************************************************************************
 *
 *    PURPOSE:    need_string_lval returns a pointer to an argument that describes
 *                a string.  The string array must be an lvalue.
 *
 *    ARGUMENTS:  None.
 *
 *    RETURNS:    ARG_LIST* -  pointer to the constructed string argument list.
 *
 *********************************************************************************
 */
ARG_LIST *need_string_lval()
{

    ARG_LIST *arg;

    /* Allocate space for the argument and the corresponding lval */
    arg = (ARG_LIST *) calloc (1, sizeof (ARG_LIST));
    arg->arg.lval = (LVAL *) calloc (1, sizeof (LVAL));

    /* Get the string lval from the argument list and assign a pointer to it */
    /* The argument list is the list of arguments supplied in the bif call   */
    /* and currently being parsed  (e.g.  proc (arg1, arg2, arg3) ).         */
    need_lval (&string_typ, arg->arg.lval);

    /* The argument is not an expression */
    arg->is_xpr = NO;
    return (arg);
}


/*-h- VOID p_restricted_get_boards (BOOL func, E_TERM *term)
 *********************************************************************************
 *
 *
 *    PURPOSE:      p_restricted_get_board parses the argument list for the
 *                  restricted_get_board BIF.  Only the first argument of the
 *                  argument list is required to be supplied.                 
 *
 *    SYNTAX :                              mandatory           optional
 *    <list_var> = restricted_get_boards ( <string_im_name> [,<set_chan#> [, string filter] ] )
 *
 *
 *    ARGUMENTS:    BOOL        func        - YES is function call, NO if procedure
 *                                            call.
 *                  STMT        *s          - statement to fill up with the
 *                                            string call
 *    RETURNS:      None.
 *
 *********************************************************************************
 */
EXPORT VOID p_restricted_get_boards (BOOL func, E_TERM *term)
    {
    ARG_LIST    *iu_string;
    ARG_LIST    *chan_set;
    ARG_LIST    *filter_string;
    ARG_LIST    *head_number;
    
    if (!func) 
        {
        p_error_str (NOT_A_PROCEDURE, "p_restricted_get_boards");     
        }   

    /* Get the string for the IU name .  */
    iu_string = need_expr_arg(string_typ , DEFAULT_TC); 

    /* get the optional set */
    if  ( found(O_COMMA) )
        {
        chan_set = need_expr_arg( set_typ, DEFAULT_TC);
        }
    else  /* if no set is specified, set the channel number to 1 */
        {
        chan_set = fill_expr_arg ( fill_set_expr ( (WORD) 1, (LWORD) 1 ) );
        }

    /* get the optional filter word */
    if  ( found(O_COMMA) )
        {
        filter_string = need_expr_arg(string_typ , DEFAULT_TC);
        }
    else
        {
        filter_string = fill_expr_arg ( fill_str_expr ( ALL_FILTERS ) );
        }

    /* get the optional head number */
    if  ( found(O_COMMA) )
        {
        head_number = need_expr_arg(word_typ, DEFAULT_TC);
        }
    else  /* if no head is specified, set the head number to the default head */
        {
        head_number = fill_expr_arg (fill_int_expr (ST_WORD, 0));
        }
    

    /*get the closing paren*/ 
     need (O_RPAREN);
    
    /* Set the links in the linked list */
    iu_string->next = chan_set;
    chan_set->next  = filter_string; 
    filter_string->next = head_number;
    
    /* fill up the expression */ 
    term->typ.base_typ              = ST_LIST; 
    term->value.vals.func->args     = iu_string; 
    term->value.vals.func->proc_no  = F_RESTRICTED_GET_BOARDS;

    }



/*-h- VOID p_iu_present (BOOL func, E_TERM *term)
 *********************************************************************************
 *
 *    PURPOSE:      p_iu_present parses the argument list for the iu_present BIF.
 *                  Only the first argument of the argument list is required to 
 *                  be supplied.
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the call
 * 
 *    SYNTAX :
 *                                mandatory         optional      optional
 *    <bool_var> = iu_present (<string_iu_name> [, set_chan# [, string_fault_mode ]])
 *
 *
 *********************************************************************************
 */
EXPORT VOID p_iu_present (BOOL func, E_TERM *term)
    {
    ARG_LIST    *iu_string;
    ARG_LIST    *chan_set;
    ARG_LIST    *f_mode_string;

    if (!func) 
        {
        p_error_str (NOT_A_PROCEDURE, "p_iu_present");     
        }   

    /* get the string */
    iu_string = need_expr_arg(string_typ , DEFAULT_TC);
    
    /* get the optional set */
    if  (found(O_COMMA) )
        {
        chan_set = need_expr_arg( set_typ, DEFAULT_TC);
        }
    else  /* if no set is specified, set the channel number to 1 */
        {
        chan_set = fill_expr_arg (fill_set_expr( (WORD) 1, (LWORD) 1 ));
        }

    /* get the optional fault mode */
    if  (found(O_COMMA) )
        {
        f_mode_string = need_expr_arg( string_typ, DEFAULT_TC);
        }
    else  /* if no string expression is specified, set the default to  */
        {
        f_mode_string = fill_expr_arg (fill_str_expr( IU_PRESENT_SILENT ) );
        }

    /*get the closing paren*/ 
    need (O_RPAREN);

    iu_string->next = chan_set;
    chan_set->next  = f_mode_string;

    /* fill up the expression */ 
    term->typ.base_typ              = ST_BOOLEAN; 
    term->value.vals.func->args     = iu_string; 
    term->value.vals.func->proc_no  = F_IU_PRESENT_FAULT;
    }



/*-h- VOID p_get_scm_chans (BOOL func, E_TERM *term)
 *********************************************************************************
 *
 *
 *    PURPOSE:      p_get_sms_chans parses the argument list for the
 *                  get_scm_chans BIF.  Only the first argument of the
 *                  argument list is required to be supplied.                 
 *
 *    SYNTAX :                              mandatory  optional        
 *    <list_var> = get_sms_chans ( <string_iu_name>  [, word head ] )
 *
 *    ARGUMENTS:    BOOL        func        - YES is function call, NO if procedure
 *                                            call.
 *                  E_TERM      *term       - expression to fill up with the call
 *
 *    RETURNS:      None.
 *
 *********************************************************************************
 */
EXPORT VOID p_get_scm_chans (BOOL func, E_TERM *term )
    {
    ARG_LIST    *iu_string;
    ARG_LIST    *scm_connect;
    ARG_LIST    *head_number;

    if (!func) 
        {
        p_error_str (NOT_A_PROCEDURE, "p_get_scm_chans");     
        }   

    
    
    /* Get the string for the IU name .  */
    iu_string = need_expr_arg(string_typ , DEFAULT_TC); 

   
    scm_connect = fill_expr_arg ( fill_bool_expr ( FALSE ) );

    /* get the optional head number */
    if  (found(O_COMMA) )
        {
        head_number = need_expr_arg(word_typ, DEFAULT_TC);
        }
    else  /* if no set is specified, set the channel number to 1 */
        {
        head_number = fill_expr_arg (fill_int_expr (ST_WORD, 0));
        }

    /*get the closing paren*/ 
     need (O_RPAREN);
    
    /* Set the links in the linked list */
    iu_string->next = scm_connect; 
    scm_connect->next=head_number;

    /* fill up the expression */ 
    term->typ.base_typ              = ST_SET; 
    term->value.vals.func->args     = iu_string; 
    term->value.vals.func->proc_no  = F_SCM_INVENTORY;

    }

/*-h- VOID p_get_scm_connected_chans (BOOL func, E_TERM *term)
 *********************************************************************************
 *
 *
 *    PURPOSE:      get_sms_connected_chans parses the argument list for the
 *                  get_sms_connected_chans BIF.  Only the first argument of the
 *                  argument list is required to be supplied.                 
 *
 *    SYNTAX :                              mandatory    optional      
 *    <list_var> = get_sms_connected_chans ( <string_iu_name> [ word head ]  )
 *
 *
 *    ARGUMENTS:    BOOL        func        - YES is function call, NO if procedure
 *                                            call.
 *                  E_TERM      *term       - expression to fill up with the call
 * 
 *   RETURNS:      None.
 *
 *********************************************************************************
 */
EXPORT VOID p_get_scm_connected_chans (BOOL func, E_TERM *term )
    {
    ARG_LIST    *iu_string;
    ARG_LIST    *scm_connect;
    ARG_LIST    *head_number;

    
    if (!func) 
        {
        p_error_str (NOT_A_PROCEDURE, "p_get_scm_connected_chans");     
        }   


    /* Get the string for the IU name .  */
    iu_string = need_expr_arg(string_typ , DEFAULT_TC); 

     
    scm_connect = fill_expr_arg ( fill_bool_expr ( TRUE ) );
        
    /* get the optional head number */
    if  (found(O_COMMA) )
        {
        head_number = need_expr_arg(word_typ, DEFAULT_TC);
        }
    else  /* if no set is specified, set the channel number to 1 */
        {
        head_number = fill_expr_arg (fill_int_expr (ST_WORD, 0));
        }

    /*get the closing paren*/ 
     need (O_RPAREN);
    
    /* Set the links in the linked list */
    iu_string->next = scm_connect;
    scm_connect->next=head_number;
    
    /* fill up the expression */ 
    term->typ.base_typ              = ST_SET; 
    term->value.vals.func->args     = iu_string; 
    term->value.vals.func->proc_no  = F_SCM_INVENTORY;

    }


/*-h- VOID p_get_socket_adapter (BOOL func, STMT *s)
 *********************************************************************************
 *
 *    PURPOSE:      p_get_socket_adapter parses the argument list for the 
 *                  get_socket_adapter bif.  The first two arguments are required.
 *                  The second two are optional.
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      STMT        *s          - statement to fill up with the
 *                                call 
 * 
 *    SYNTAX :
 *                           mandatory         mandatory        optional          optional
 *    get_socket_adapter ( <in_word_level> <out_word_part> [, <out_word_var> [,<out_string_rev> ] 
 *                         [, out_serial_string] [, date_string]] )
 *
 *
 *********************************************************************************
 */
EXPORT VOID p_get_socket_adapter (BOOL func, STMT *s)
    {
    ARG_LIST    *level_word;
    ARG_LIST    *part_addr;
    ARG_LIST    *var_addr;
    ARG_LIST    *rev_addr;
    ARG_LIST    *serial_number;
    ARG_LIST    *date;

    if (func)
        {
        p_error_str (NOT_A_FUNCTION, "p_get_socket_adapter");
        }

    /* get the level number */
    level_word = need_expr_arg(word_typ, DEFAULT_TC);

    /* get the part number variable's address */
    need (O_COMMA); 
    part_addr = need_lval_arg (&word_typ);

    /* get the optional variation variable's address */
    if  (found(O_COMMA) )
        {
        var_addr = need_lval_arg (&word_typ);
        }
    else  /* send zero as default */
        {
        var_addr = fill_expr_arg (fill_int_expr( ST_LWORD , 0 ));
        }

    /* get the optional revision variable's address */
    if  (found(O_COMMA) )
        {
        rev_addr = need_lval_arg (&string_typ);
        }
    else
      {
	rev_addr = fill_expr_arg (fill_int_expr( ST_LWORD , 0 ));
      }
    /* get the optional serial number */
    if ( found(O_COMMA) )
      {
	serial_number = need_lval_arg (&string_typ);
      }
    else  /* send zero as default */
        {
	  serial_number = fill_expr_arg (fill_int_expr(ST_LWORD , 0 ));
        }
    /* get the optional date string */
    if  (found(O_COMMA) )
        {
        date = need_lval_arg (&string_typ);
        }
    else
      {
	date = fill_expr_arg (fill_int_expr( ST_LWORD , 0 ));
      }

    /*get the closing paren*/ 
    need (O_RPAREN);

    /* Set the links in the linked list */
    level_word->next    = part_addr;
    part_addr->next     = var_addr; 
    var_addr->next      = rev_addr;
    rev_addr->next      = serial_number;
    serial_number->next = date;
    date->next          = NULL;

    /*  fill up the statement  */
    s->s_type = PROC_CALL;
    s->typ.proc.typ.base_typ = 0;
    s->typ.proc.typ.dim = NULL;
    s->typ.proc.args = level_word;
    s->typ.proc.proc_no = F_GET_SOCKET_ADAPTER;

    return;
    }


/*-h- VOID p_restricted_board_chans (BOOL func, E_TERM *term)
 *********************************************************************************
 *
 *    PURPOSE:      p_restricted_board_chans parses the argument list for the
 *                  restricted_board_chans BIF.
 *                  Only the first argument of the argument list is required to 
 *                  be supplied.
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the call
 * 
 *    SYNTAX :
 *                           
 * <set_var> =                 mandatory     mandatory       optional
 *    restricted_board_chans ( <string IU>, <word handle> [, word head ] )
 *
 *********************************************************************************
 */
EXPORT  VOID p_restricted_board_chans (BOOL func, E_TERM *term)
    {
    ARG_LIST    *iu_string;
    ARG_LIST    *handle;
    ARG_LIST    *head_number;

    if (!func) 
        {
        p_error_str (NOT_A_PROCEDURE, "p_restricted_board_chans");     
        }   

    /* get the string */
    iu_string = need_expr_arg(string_typ , DEFAULT_TC);
    
    /* get the board handle */
    need (O_COMMA); 
    handle = need_expr_arg(word_typ, DEFAULT_TC);
    
    /* get the optional head number */
    if  (found(O_COMMA) )
        {
        head_number = need_expr_arg(word_typ, DEFAULT_TC);
        }
    else  /* if no set is specified, set the channel number to 1 */
        {
        head_number = fill_expr_arg (fill_int_expr (ST_WORD, 0));
        }

    /*get the closing paren*/ 
    need (O_RPAREN);

    /* make the links in the linked list. */
    iu_string->next = handle;
    handle->next = head_number;

    /* fill up the expression */ 
    term->typ.base_typ              = ST_SET; 
    term->value.vals.func->args     = iu_string; 
    term->value.vals.func->proc_no  = F_RESTRICTED_BOARD_CHANS;

    }

/*-h-   PRIVATE VOID p_float_or_array_and_float(func, term,
                                                proc_num_arg, func_name)
 *
 *      BOOL    func         - YES is a function call, NO if procedure call.
 *      E_TERM  *term        - expression to fill up with the call
 *      COUNT   proc_num_arg     - process number of function that
 *                               calls on p_float_or_array_and_float
 *      const char    func_name    - name of function that calls on
 *                               p_float_or_array_and_float
 *
 *      P_float_or_array_and_float parses out a function that takes as its
 *      first argument either a float or array of floats and the second argument
 *      as a float, and returns either a float or array of floats, depending
 *      on the type of the first argument.
 *
 *      In order for the tc to interpret which is which, a flag is passed
 *      denoting a float (0) or an array of floats (1).  This sets up the
 *      expression term so that first the address of the array, or value of
 *      the float is pushed on the stack, then the flag denoting which it is,
 *      then the size of the first argument, and then the value of the second
 *      argument.
 */

PRIVATE VOID p_float_or_array_and_float(BOOL func, E_TERM *term,
                                       COUNT proc_num_arg, const char *func_name)
    {
    ARG_LIST *float_or_float_array;
    ARG_LIST *size_val;
    ARG_LIST *flag_val;
    ARG_LIST *float_var;

    if(!func)
        {
        p_error_str(NOT_A_PROCEDURE, func_name);
        }

    /* get the float or float array */
    float_or_float_array = need_expr_arg(flt_array_typ, 
                                         SCALAR + ANY_ARRAY + ARRAY_MUST_BE_LVAL);

    /* get the following word */
    need (O_COMMA);
    float_var = need_expr_arg(float_typ, DEFAULT_TC);

    /* get the closing paren */
    need (O_RPAREN);

    /* make the links in the linked list. */
    
    /* If it is an array input for the first argument */
    if(float_or_float_array->arg.xpr->typ.dim != NULL)
        {
        /* sets the array flag */
        flag_val = fill_expr_arg(fill_int_expr(ST_INTEGER, 0));

        float_or_float_array->next = flag_val;  
        flag_val->next = float_var;
        float_var->next = NULL;
        }

    /* If it is a float input for the first argument */
    else
        {
        size_val = fill_expr_arg(fill_int_expr(ST_LWORD, 4));
        flag_val = fill_expr_arg(fill_int_expr(ST_INTEGER, 1));
  
        float_or_float_array->next = size_val;
        size_val->next = flag_val;
        flag_val->next = float_var;
        float_var->next = NULL;
        }

    /* fill up the expression */
    term->typ = cpy_typ (float_or_float_array->arg.xpr->typ);
    term->value.vals.func->args = float_or_float_array;
    term->value.vals.func->proc_no = proc_num_arg;
    }

/*-h-   PRIVATE VOID p_float_or_array(func, term,
                                      proc_num_arg, func_name)
 *
 *      BOOL    func         - YES is a function call, NO if procedure call.
 *      E_TERM  *term        - expression to fill up with the call
 *      COUNT   proc_num_arg     - process number of function that
 *                               calls on p_float_or_array_and_float
 *      TEXT    func_name    - name of function that calls on
 *                               p_float_or_array_and_float
 *
 *      P_float_or_array  parses out a function that takes as its argument
 *      either a float or array of floats, and returns either a float or
 *      array of floats respectively.
 *
 *      In order for the tc to interpret which is which, a flag is passed
 *      denoting a float (0) or an array of floats (1).  This sets up the
 *      expression term so that first the address of the array, or value of
 *      the float is pushed on the stack, then the flag denoting which it is,
 *      and then the size of the first argument.
 */

PRIVATE VOID p_float_or_array(BOOL func, E_TERM *term,
                              COUNT proc_num_arg, const char *func_name)
    {
    ARG_LIST *float_or_float_array;
    ARG_LIST *size_val;
    ARG_LIST *flag_val;

    if(!func)
        {
        p_error_str(NOT_A_PROCEDURE, func_name);
        }

    /* get the float or float array */
    float_or_float_array = need_expr_arg(flt_array_typ, 
                                         SCALAR + ANY_ARRAY + ARRAY_MUST_BE_LVAL);

    /* get the closing paren */
    need (O_RPAREN);

    /* make the links in the linked list. */
    
    /* If it is an array input for the first argument */
    if(float_or_float_array->arg.xpr->typ.dim != NULL)
        {
        /* sets the array flag */
        flag_val = fill_expr_arg(fill_int_expr(ST_INTEGER, 0));

        float_or_float_array->next = flag_val;  
        flag_val->next = NULL;
        }

    /* If it is a float input for the first argument */
    else
        {
        size_val = fill_expr_arg(fill_int_expr(ST_LWORD, 4));
        flag_val = fill_expr_arg(fill_int_expr(ST_INTEGER, 1));
  
        float_or_float_array->next = size_val;
        size_val->next = flag_val;
        flag_val->next = NULL;
        }
    
    /* fill up the expression */
    term->typ = cpy_typ (float_or_float_array->arg.xpr->typ);
    term->value.vals.func->args = float_or_float_array;
    term->value.vals.func->proc_no = proc_num_arg;
    }

/*-h-   VOID p_volts_to_dbm(func, term)
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the call
 *
 *      P_volts_to_dbm parses the volts_to_dbm function call by making use
 *      of the p_float_or_array_and_float parsing function.
 */

EXPORT VOID p_volts_to_dbm(BOOL func, E_TERM *term)
    {
    COUNT proc_num_arg= F_VOLTS_TO_DBM;
    const char *func_name="p_volts_to_dbm";

    p_float_or_array_and_float(func, term, proc_num_arg, func_name);
    }

/*-h-   VOID p_dbm_to_volts(func, term)
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the call
 *
 *      P_dbm_to_volts parses the dbm_to_volts function call by making use
 *      of the p_float_or_array_and_float parsing function.
 */

EXPORT VOID p_dbm_to_volts(BOOL func, E_TERM *term)
    {
    COUNT proc_num_arg=F_DBM_TO_VOLTS;
    const char *func_name="p_dbm_to_volts";

    p_float_or_array_and_float(func, term, proc_num_arg, func_name);
    }    

/*-h-   VOID p_db_to_mag_ratio(func, term)
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the call
 *
 *      P_db_to_mag_ratio parses the db_to_mag_ratio function call by making
 *      use of the p_float_or_array  parsing function.
 */

EXPORT VOID p_db_to_mag_ratio(BOOL func, E_TERM *term)
    {
    COUNT proc_num_arg=F_DB_TO_MAG_RATIO;
    const char *func_name="p_db_to_mag_ratio";

    p_float_or_array(func, term, proc_num_arg, func_name);
    }

/*-h-   VOID p_mag_ratio_to_db(func, term)
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the call
 *
 *      P_mag_ratio_to_db parses the mag_ratio_to_db function call by making
 *      use of the p_float_or_array  parsing function.
 */

EXPORT VOID p_mag_ratio_to_db(BOOL func, E_TERM *term)
    {
    COUNT proc_num_arg=F_MAG_RATIO_TO_DB;
    const char *func_name="p_mag_ratio_to_db";

    p_float_or_array(func, term, proc_num_arg, func_name);
    }

/*-h-   VOID p_db_to_power_ratio(func, term)
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the call
 *
 *      P_db_to_power_ratio parses the db_to_power_ratio function call by making
 *      use of the p_float_or_array  parsing function.
 */

EXPORT VOID p_db_to_power_ratio(BOOL func, E_TERM *term)
    {
    COUNT proc_num_arg=F_DB_TO_POWER_RATIO;
   const char *func_name="p_db_to_power_ratio";

    p_float_or_array(func, term, proc_num_arg, func_name);
    }

/*-h-   VOID p_power_ratio_to_db(func, term)
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the call
 *
 *      P_power_ratio_to_db parses the power_ratio_to_db function call by making
 *      use of the p_float_or_array  parsing function.
 */

EXPORT VOID p_power_ratio_to_db(BOOL func, E_TERM *term)
    {
    COUNT proc_num_arg=F_POWER_RATIO_TO_DB;
    const char *func_name="p_power_ratio_to_db";

    p_float_or_array(func, term, proc_num_arg, func_name);
    }


EXPORT VOID p_convert_multisite(BOOL func, STMT *s)
    {
    TEXT      error_string[256];
    TDEF      def_typ = {0, NULL, NULL};

    if (func)
        p_error_str (NOT_A_FUNCTION, "convert_multisite");

    ARG_LIST *pPins = NULL, *pData = NULL, *pDefault = NULL, *pElemPerPin = NULL,
             *pDataType = NULL, *pOptions = NULL, *pArgList = NULL;

    LWORD tmType, options = 0;

    // Parse pin or pin list.
    pPins = need_expr_arg(list_pin_typ, DEFAULT_TC);
    assert (pPins != NULL);
    assert (pPins->arg.xpr->typ.base_typ == ST_PIN ||
            pPins->arg.xpr->typ.base_typ == ST_PIN_LIST);
    if (pPins->arg.xpr->typ.base_typ == ST_PIN_LIST) // A list?
        options |= cmPinList;

    need(O_COMMA);

    // Parse the data array.
    pData = getf_lval_arg(all_num_bool_array_typ, SCALAR);
    assert (pData != NULL);
    assert (pData->is_xpr == FALSE);

    // Make sure it's multisite.
    if (!is_multisite_type(pData->arg.lval->typ.base_typ))
        p_error(MUST_BE_MULTISITE, pData->arg.lval->sym->name);

    if (num_dims(pData->arg.lval->typ) > 2)
        p_error(MULT_MSCAL_M1D, pData->arg.lval->sym->name);

    assert(pData->arg.lval->typ.dim->hi == MAX_SITES);

    // Look for optional arguments.
    if (found(O_COMMA))
        {
        // Get optional default data.
        def_typ.base_typ = simple_type(pData->arg.lval->typ.base_typ);
        pDefault = need_expr_arg(def_typ, DEFAULT_TC);
        assert (pDefault != NULL);
        assert (pDefault->is_xpr == TRUE);

        // Make sure the default value and the data array are the same type.
        // "simple_type" removes any multisite modifier on the data array.
        //if (simple_type(pData->arg.xpr->typ.base_typ) !=
        //    simple_type(pDefault->arg.xpr->typ.base_typ))
        //    p_error(GENERIC, "Default value and data array must be "
        //                     "the same numeric type");


        options |= cmDefaultSpecified; // Defined in include/pin_stmts.h
        }

    // Get optional elements-per-pin
    if (found(O_COMMA))
        {
        pElemPerPin = need_expr_arg(word_typ, DEFAULT_TC);
        assert (pElemPerPin != NULL);
        assert (pElemPerPin->is_xpr == TRUE);

        options |= cmElemPerPinSpecified; // Defined in include/pin_stmts.h
        }

    need(O_RPAREN);

    // Create options argument.
    pOptions = fill_expr_arg(fill_int_expr(ST_LWORD, options));
    assert (pOptions != NULL);

    // Create argument for symbol base type.
    tmType = st_to_tm(simple_type(pData->arg.lval->typ.base_typ));
    if (tmType == TM_UNDEFINED)
        {
        sprintf(error_string, "Unsupported argument type %8X found in convert_multisite\n", (int)tmType);
        p_error (GENERIC, error_string);
        }

    assert (tmType != TM_UNDEFINED);
    pDataType = fill_expr_arg(fill_int_expr(ST_LWORD, tmType));
    assert (pDataType != NULL);

    // Assemble the arg list.
    tsc_link_al(pArgList, 6, pDataType, pOptions, pPins, pData, pDefault,
                pElemPerPin);
    assert (pArgList != NULL);

    // Set up the statement.
    s->s_type = PROC_CALL;
    fill_proc_call(s, F_CONVERT_MULTISITE, no_typ, pArgList);
    }


/*-h-   VOID p_frac_float_func(func, term, proc_num_arg, func_name)
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the call
 *
 *      The actual parsing for frac_to_float, frac_to_double, double_to_frac, float_to_frac
 */

PRIVATE VOID p_frac_float_func(BOOL func, E_TERM *term, FracFunc frac_func, const char *func_name)
    {
    ARG_LIST *first_argument;
    ARG_LIST *nr_bits;
    ARG_LIST *scale_factor;
    ARG_LIST *flag;
    ARG_LIST *size;
    BASE_TYP return_typ = 0;
    TDEF     arg_type;
    COUNT    elem_size = 0;
    LEX_VAL  lex_val_bits;
    LCOUNT   bits_val;
    TEXT     err_buf[256];
    COUNT    proc_num_arg = 0;

    
    if( !func )
        {
        p_error_str( NOT_A_PROCEDURE, func_name);
        }

    /* the type of the first argument depends on which bif is being called */
    arg_type = ( frac_func == FRAC_TO_FLOAT || frac_func == FRAC_TO_DOUBLE ) ? int_lwrd_wrd_array_typ :
               ( frac_func == FLOAT_TO_FRAC || frac_func == FLOAT_TO_WORD_FRAC || frac_func == FLOAT_TO_LWORD_FRAC) 
               ? flt_array_typ : dbl_array_typ;
    
    /* get the first argument */
    first_argument = need_expr_arg(arg_type, SCALAR + ANY_ARRAY);

    need( O_COMMA );

    /* get the number of bits */
    nr_bits = need_expr_arg( integer_typ, CAST_WIDER_NUM );

    if( nr_bits->is_xpr )
        {
        lex_val_bits = nr_bits->arg.xpr->e_type;
        if( lex_val_bits == L_ICON || lex_val_bits == L_UCON || lex_val_bits == L_WCON )
            {
            bits_val = nr_bits->arg.xpr->value.vals.val;
            if( bits_val < FRACT_MIN_BITS )
                {
                sprintf( err_buf, "%s requires at least %d bits", func_name, FRACT_MIN_BITS );
                p_error( GENERIC, err_buf );
                }
            if(((( frac_func == FRAC_TO_FLOAT || frac_func == FRAC_TO_DOUBLE) && 
                 (first_argument->arg.xpr->typ.base_typ == ST_WORD)) || ( frac_func == FLOAT_TO_WORD_FRAC)
                || (frac_func == DOUBLE_TO_WORD_FRAC)) && ( bits_val > FRACT_WORD_MAX_BITS ))
                {
                sprintf( err_buf, "Exceeds the maximum allowable nr_bits %d", FRACT_WORD_MAX_BITS );
                p_error( GENERIC, err_buf );
                }

            if( ( frac_func == FRAC_TO_FLOAT || frac_func == FLOAT_TO_FRAC || 
                  frac_func == FLOAT_TO_LWORD_FRAC) && ( bits_val > FRACT_FLOAT_MAX_BITS ) )
                {
                sprintf( err_buf, "Exceeds the maximum allowable nr_bits %d", FRACT_FLOAT_MAX_BITS );
                p_error( GENERIC, err_buf );
                }
            if( ( frac_func == DOUBLE_TO_FRAC || frac_func == FRAC_TO_DOUBLE 
                  || frac_func == DOUBLE_TO_LWORD_FRAC) && ( bits_val > FRACT_DOUBLE_MAX_BITS ) )
                {
                sprintf( err_buf, "Exceeds the maximum allowable nr_bits %d", FRACT_DOUBLE_MAX_BITS );
                p_error( GENERIC, err_buf );
                }
            }
        }
    if( frac_func == FRAC_TO_FLOAT)
    {
        return_typ = ST_FLOAT;
        switch(one_type(simple_type(first_argument->arg.xpr->typ.base_typ)))
        {   
            case ST_WORD:
                proc_num_arg = F_W_FRAC_TO_FLOAT;
                elem_size = sizeof(WORD);
                break;
            case ST_LWORD:
                proc_num_arg = F_LW_FRAC_TO_FLOAT;
                elem_size = sizeof(LWORD);
                break;
            case ST_INTEGER:
                proc_num_arg = F_INT_FRAC_TO_FLOAT;
                elem_size = sizeof(LCOUNT);
                break;
            default: //impossible to be here
                break;
        }
        
    }
    else if( frac_func == FRAC_TO_DOUBLE)
    {
        return_typ = ST_DOUBLE;
        switch(one_type(simple_type(first_argument->arg.xpr->typ.base_typ)))
        {   
            case ST_WORD:
                proc_num_arg = F_W_FRAC_TO_DOUBLE;
                elem_size = sizeof(WORD);
                break;
            case ST_LWORD:
                proc_num_arg = F_LW_FRAC_TO_DOUBLE;
                elem_size = sizeof(LWORD);
                break;
            case ST_INTEGER:
                proc_num_arg = F_INT_FRAC_TO_DOUBLE;
                elem_size = sizeof(LCOUNT);
                break;
            default: //impossible to be here
                break;
        }
    }
    else
    {
        switch(frac_func)
        {
            case FLOAT_TO_WORD_FRAC:
                proc_num_arg = F_FLOAT_TO_W_FRAC;
                return_typ = ST_WORD;
                elem_size = sizeof(FLOAT);
                break;

            case FLOAT_TO_LWORD_FRAC:
                proc_num_arg = F_FLOAT_TO_LW_FRAC;
                return_typ = ST_LWORD;
                elem_size = sizeof(FLOAT);
                break;
            case FLOAT_TO_FRAC:
                proc_num_arg = F_FLOAT_TO_INT_FRAC;
                return_typ = ST_INTEGER;
                elem_size = sizeof(FLOAT);
                break;
            case DOUBLE_TO_WORD_FRAC:
                proc_num_arg = F_DOUBLE_TO_W_FRAC;
                return_typ = ST_WORD;
                elem_size = sizeof(DOUBLE);
                break;
            case DOUBLE_TO_LWORD_FRAC:
                proc_num_arg = F_DOUBLE_TO_LW_FRAC;
                return_typ = ST_LWORD;
                elem_size = sizeof(DOUBLE);
                break;
            case DOUBLE_TO_FRAC:
                proc_num_arg = F_DOUBLE_TO_INT_FRAC;
                return_typ = ST_INTEGER;
                elem_size = sizeof(DOUBLE);
                break;
            default: //impossible to be here
                break;
        }
     
    }

    /* get or set scale factor */
    if( found( O_COMMA ) )
        {
        scale_factor = need_expr_arg( double_typ, CAST_NUMERIC );
        }
    else
        {
        scale_factor = fill_expr_arg( fill_flt_expr( ST_DOUBLE, 1.0 ) );
        }

    /* get the closing parenthesis */
    need( O_RPAREN );

    /* prepare additional info about first argument */
    if( first_argument->arg.xpr->typ.dim != NULL )
        {
        /* the first argument is an array */
        flag = fill_expr_arg( fill_int_expr( ST_INTEGER, 0 ) );
        first_argument->next = flag;
        }
    else
        {
        /* the first argument is a variable */
        flag = fill_expr_arg( fill_int_expr( ST_INTEGER, 1 ) );
        size = fill_expr_arg( fill_int_expr( ST_INTEGER, elem_size ) );
        first_argument->next = size;
        size->next = flag;
        }
    
    /* prepare the rest of the arguments */
    flag->next = nr_bits;
    nr_bits->next = scale_factor;
    scale_factor->next = NULL;

    /* prepare return type */
    term->typ = cpy_typ( first_argument->arg.xpr->typ );
    term->typ.base_typ = return_typ;

    /* fill in the first term */
    term->value.vals.func->args = first_argument;

    /* fill in procedure number */
    term->value.vals.func->proc_no = proc_num_arg;
    }

/*-h-   VOID p_frac_to_float(func, term)
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the call
 *
 *      p_frac_to_float parses the frac_to_float function call by making
 *      use of the p_frac_float_func parsing function.
 */

EXPORT VOID p_frac_to_float(BOOL func, E_TERM *term)
    {
    FracFunc frac_func = FRAC_TO_FLOAT;
    const char  *func_name = "frac_to_float";

    p_frac_float_func( func, term, frac_func, func_name );
    }


/*-h-   VOID p_float_to_frac(func, term)
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the call
 *
 *      p_float_to_frac parses the float_to_frac function call by making
 *      use of the p_frac_float_func parsing function.
 */

EXPORT VOID p_float_to_frac(BOOL func, E_TERM *term)
    {
    FracFunc frac_func = FLOAT_TO_FRAC;
    const char  *func_name = "float_to_frac";

    p_frac_float_func( func, term, frac_func, func_name );
    }


/*-h-   VOID p_float_to_word_frac(func, term)
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the call
 *
 *      p_float_to_word_frac parses the float_to_word_frac function call by making
 *      use of the p_frac_float_func parsing function.
 */

EXPORT VOID p_float_to_word_frac(BOOL func, E_TERM *term)
    {
    FracFunc frac_func = FLOAT_TO_WORD_FRAC;
    const char  *func_name = "float_to_word_frac";

    p_frac_float_func( func, term, frac_func, func_name );
    }


/*-h-   VOID p_float_to_lword_frac(func, term)
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the call
 *
 *      p_float_to_lword_frac parses the float_to_lword_frac function call by making
 *      use of the p_frac_float_func parsing function.
 */

EXPORT VOID p_float_to_lword_frac(BOOL func, E_TERM *term)
    {
    FracFunc frac_func = FLOAT_TO_LWORD_FRAC;
    const char  *func_name = "float_to_lword_frac";

    p_frac_float_func( func, term, frac_func, func_name );
    }

/*-h-   VOID p_frac_to_double(func, term)
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the call
 *
 *      p_frac_to_double parses the frac_to_double function call by making
 *      use of the p_frac_float_func parsing function.
 */

EXPORT VOID p_frac_to_double(BOOL func, E_TERM *term)
    {
    FracFunc frac_func = FRAC_TO_DOUBLE;
    const char  *func_name = "frac_to_double";

    p_frac_float_func( func, term, frac_func, func_name );
    }

/*-h-   VOID p_double_to_frac(func, term)
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the call
 *
 *      p_double_to_frac parses the double_to_frac function call by making
 *      use of the p_frac_float_func parsing function.
 */

EXPORT VOID p_double_to_frac(BOOL func, E_TERM *term)
    {
    FracFunc frac_func = DOUBLE_TO_FRAC;
    const char  *func_name = "double_to_frac";

    p_frac_float_func( func, term, frac_func, func_name );
    }


/*-h-   VOID p_double_to_word_frac(func, term)
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the call
 *
 *      p_double_to_word_frac parses the double_to_word_frac function call by making
 *      use of the p_frac_float_func parsing function.
 */

EXPORT VOID p_double_to_word_frac(BOOL func, E_TERM *term)
    {
    FracFunc frac_func = DOUBLE_TO_WORD_FRAC;
    const char  *func_name = "double_to_word_frac";

    p_frac_float_func( func, term, frac_func, func_name );
    }


/*-h-   VOID p_double_to_lword_frac(func, term)
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the call
 *
 *      p_double_to_lword_frac parses the double_to_lword_frac function call by making
 *      use of the p_frac_float_func parsing function.
 */

EXPORT VOID p_double_to_lword_frac(BOOL func, E_TERM *term)
    {
    FracFunc frac_func = DOUBLE_TO_LWORD_FRAC;
    const char  *func_name = "double_to_lword_frac";

    p_frac_float_func( func, term, frac_func, func_name );
    }


/*-h-   VOID pick_elements_func(BOOL func, STMT *s)
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      STMT      *s           - expression to fill up with the call
 *
 */

extern VOID pick_elements_func(BOOL func, STMT *s)
    {
    ARG_LIST *input_array;
    ARG_LIST *start1;
    ARG_LIST *inc1;
    ARG_LIST *output_array;
    ARG_LIST *start2;
    ARG_LIST *inc2;
    ARG_LIST *length;
    ARG_LIST *wrap_at;
    COUNT    elem_size;
    DIM_LIST    *d_ptr;
    TDEF        typ = {0, NULL, NULL};
    
    /*make sure this is a procedure and not a function*/ 
    if (func) 
        p_error_str (NOT_A_FUNCTION, "pick_elements");     
     
    /* get the first argument -the input array of either double or float type*/
    input_array = need_expr_arg(all_typ_arrays,  DEFAULT_TC);
    need( O_COMMA );

    /* get start1 */
    input_array->next = start1 = need_expr_arg( integer_typ, ST_INTEGER );
    need( O_COMMA );

    /* get inc1 */
    start1->next = inc1 = need_expr_arg( integer_typ, ST_INTEGER );
    need( O_COMMA );

    /* get wrap_at */
    inc1->next = wrap_at = need_expr_arg( integer_typ, ST_INTEGER );
    need( O_COMMA );

    typ.base_typ = input_array->arg.xpr->typ.base_typ; 

    typ.base_typ = input_array->arg.xpr->typ.base_typ; 
    d_ptr = &dim1_anysize;
    typ.dim = d_ptr;
    
    /* -the output array of the same type as the input */
    wrap_at->next = output_array = need_expr_arg(typ , DEFAULT_TC);
    need( O_COMMA );

    /* get start2 */
    output_array->next = start2 = need_expr_arg( integer_typ, ST_INTEGER );
    need( O_COMMA );

    /* get inc2 */
    start2->next = inc2 = need_expr_arg( integer_typ, ST_INTEGER );
    need( O_COMMA );
    
    /* get length */
    inc2->next = length = need_expr_arg( integer_typ, ST_INTEGER );
    need( O_RPAREN ); 

    /* the type of the first argument depends on which bif is being called */
    if ( input_array->arg.xpr->typ.base_typ == ST_FLOAT )
      {
	elem_size = sizeof(FLOAT);
	s->typ.proc.proc_no = F_PICK_ELEMENTS_F;
      }
    else if ( input_array->arg.xpr->typ.base_typ == ST_DOUBLE )
      {
	elem_size = sizeof(DOUBLE);     
	s->typ.proc.proc_no = F_PICK_ELEMENTS_D;
      }
    else if ( (input_array->arg.xpr->typ.base_typ == ST_INTEGER) ||
              (input_array->arg.xpr->typ.base_typ == ST_LWORD ) )
      {	
	elem_size = sizeof(LCOUNT);
	s->typ.proc.proc_no = F_PICK_ELEMENTS_I;
      }
    else if ( ( input_array->arg.xpr->typ.base_typ == ST_WORD ) ||
              ( input_array->arg.xpr->typ.base_typ == ST_SHORT ) )
      {
        elem_size = sizeof(WORD);
        s->typ.proc.proc_no = F_PICK_ELEMENTS_W;
      }
    
    /*fill up the statement*/
    s->s_type = PROC_CALL; 
    s->typ.proc.typ.base_typ = 0; 
    s->typ.proc.typ.dim = NULL; 
    s->typ.proc.args = input_array; 
   
}





/*-h-   VOID pick_segments_func(BOOL func, STMT *s)
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      STMT      *s           - expression to fill up with the call
 *
 */

extern VOID pick_segments_func(BOOL func, STMT *s)
    {
    ARG_LIST *input_array;
    ARG_LIST *start1;
    ARG_LIST *seg_len;
    ARG_LIST *output_array;
    ARG_LIST *start2;
    ARG_LIST *seg_space2;
    ARG_LIST *length;
    ARG_LIST *seg_space1;
    COUNT    elem_size;
    DIM_LIST    *d_ptr;
    TDEF        typ = {0, NULL, NULL};
    
    /*make sure this is a procedure and not a function*/ 
    if (func) 
        p_error_str (NOT_A_FUNCTION, "pick_elements");     
     
    /* get the first argument -the input array of either double or float type*/
    input_array = need_expr_arg(all_typ_arrays,  DEFAULT_TC);
    need( O_COMMA );

    /* get start1 */
    input_array->next = start1 = need_expr_arg( integer_typ, ST_INTEGER );
    need( O_COMMA );

    /* get seg_len */
    start1->next = seg_len = need_expr_arg( integer_typ, ST_INTEGER );
    need( O_COMMA );

    /* get seg_space1 */
    seg_len->next = seg_space1 = need_expr_arg( integer_typ, ST_INTEGER );
    need( O_COMMA );

    typ.base_typ = input_array->arg.xpr->typ.base_typ; 

    typ.base_typ = input_array->arg.xpr->typ.base_typ; 
    d_ptr = &dim1_anysize;
    typ.dim = d_ptr;
    
    /* -the output array of the same type as the input */
    seg_space1->next = output_array = need_expr_arg(typ , DEFAULT_TC);
    need( O_COMMA );

    /* get start2 */
    output_array->next = start2 = need_expr_arg( integer_typ, ST_INTEGER );
    need( O_COMMA );

    /* get seg_space2 */
    start2->next = seg_space2 = need_expr_arg( integer_typ, ST_INTEGER );
    need( O_COMMA );
    
    /* get length */
    seg_space2->next = length = need_expr_arg( integer_typ, ST_INTEGER );
    need( O_RPAREN ); 

    /* the type of the first argument depends on which bif is being called */
    if ( input_array->arg.xpr->typ.base_typ == ST_FLOAT )
      {
	elem_size = sizeof(FLOAT);
	s->typ.proc.proc_no = F_PICK_SEGMENTS_F;
      }
    else if ( input_array->arg.xpr->typ.base_typ == ST_DOUBLE )
      {
	elem_size = sizeof(DOUBLE);     
	s->typ.proc.proc_no = F_PICK_SEGMENTS_D;
      }
    else if ( (input_array->arg.xpr->typ.base_typ == ST_INTEGER) ||
              (input_array->arg.xpr->typ.base_typ == ST_LWORD) )
      {	
	elem_size = sizeof(LCOUNT);
	s->typ.proc.proc_no = F_PICK_SEGMENTS_I;
      }
    else if ( (input_array->arg.xpr->typ.base_typ == ST_WORD) ||
              (input_array->arg.xpr->typ.base_typ == ST_SHORT) )
      {
        elem_size = sizeof(WORD);
        s->typ.proc.proc_no = F_PICK_SEGMENTS_W;
      }
    
    /*fill up the statement*/
    s->s_type = PROC_CALL; 
    s->typ.proc.typ.base_typ = 0; 
    s->typ.proc.typ.dim = NULL; 
    s->typ.proc.args = input_array; 
   
}



/*-h- PRIVATE VOID p_ltx_get_calspecs(BOOL func, E_TERM *term, COUNT proc_num_arg) 
 * 
 *       func     - If it is a function
 *       *term    - The e-term to set up
 *       proc_num_arg - The command to send to the TC
 *
 *   This function parses the following bifs, which have the same format:
 *       ltx_get_user_calspecs   
 *       ltx_get_calfile_calspecs
 *       ltx_get_append_calspecs 
 *       ltx_get_loaded_calspecs 
 */
PRIVATE VOID p_ltx_get_calspecs(BOOL func, E_TERM *term, COUNT proc_num_arg)
    {
    const char      *func_name = "ltx_get_calspecs";
    E_TERM    *tmid_eterm;
    WORD       tmid;
    ARG_LIST  *arg;
    ARG_LIST  *ptr;           /* This pointer walks the arg list */
    LWORD      caltype;
    LWORD      sts;
    DIR_CAL_DATA_TYPES *param_arr;
    WORD                num_params;
    WORD       i;
    
    if(!func)  p_error_str(NOT_A_PROCEDURE, func_name);

    /* Get the tmid and the caltype first to figure out what else is needed. */
    tmid_eterm = get_tmid();
    tmid       = (WORD)tmid_eterm->value.vals.val;
    arg        = fill_expr_arg (tmid_eterm);
    ptr        = arg;

    need( O_COMMA );
    get_tok();
    sts = get_caltype_from_id_str( tmid, curval.vals.id, &caltype );
    if (STS_OK != sts) p_error(GENERIC,"Invalid TM/Caltype combination");
    ptr->next = fill_expr_arg( fill_int_expr( ST_LWORD, caltype ) );
    ptr = ptr->next;
    
    /* Get TM/Caltype info and pass on to the TC */
    get_caltype_num_params( tmid, caltype, &num_params );
    get_caltype_param_arr ( tmid, caltype, &param_arr  );

    ptr->next = fill_expr_arg( fill_int_expr( ST_WORD, num_params ) );
    ptr = ptr->next;

    for (i = 0; i < num_params; i++)
        {
        ptr->next = fill_expr_arg( fill_int_expr( ST_LWORD, param_arr[i] ) );
        ptr = ptr->next;
        }
        

    /* For each parameter, get min/max and returned min/max array */
    TDEF    typ = NULL_INIT_TDEF;
    E_TERM *p;
    LVAL   *lval;

    /* fill in data type,  min/max pair */
    for (i = 0; i < num_params; i++)
        {
        need( O_COMMA );
        typ.base_typ = 0;
        if (param_arr[i] & DIR_CAL_ANY_WORD  ) typ.base_typ |= ST_WORD;
        if (param_arr[i] & DIR_CAL_ANY_LWORD ) typ.base_typ |= ST_LWORD;
        if (param_arr[i] & DIR_CAL_ANY_LCOUNT) typ.base_typ |= ST_INTEGER;
        if (param_arr[i] & DIR_CAL_ANY_FLOAT ) typ.base_typ |= ST_FLOAT;
        if (param_arr[i] & DIR_CAL_ANY_DOUBLE) typ.base_typ |= ST_DOUBLE;

        typ.dim = &dim1_2;
        p  = get_expr(typ, DEFAULT_TC);
        ptr->next = fill_expr_arg( fill_int_expr( ST_LWORD, st_to_tm(p->typ.base_typ) ) );
        ptr = ptr->next;
        ptr->next = fill_expr_arg( p );
        ptr = ptr->next;
        }

    /* Get the maximum number of answers expected back */
    need( O_COMMA );
    ptr->next = need_expr_arg(lword_typ, DEFAULT_TC);
    ptr = ptr->next;
    
    /* Fill in data type, min/max array to return */
    for (i = 0; i < num_params; i++)
        {
        need( O_COMMA );
        typ.base_typ = 0;
        if (param_arr[i] & DIR_CAL_ANY_WORD  ) typ.base_typ |= ST_WORD;
        if (param_arr[i] & DIR_CAL_ANY_LWORD ) typ.base_typ |= ST_LWORD;
        if (param_arr[i] & DIR_CAL_ANY_LCOUNT) typ.base_typ |= ST_INTEGER;
        if (param_arr[i] & DIR_CAL_ANY_FLOAT ) typ.base_typ |= ST_FLOAT;
        if (param_arr[i] & DIR_CAL_ANY_DOUBLE) typ.base_typ |= ST_DOUBLE;

        typ.dim = &dim2_any_2;
        lval = (LVAL *) calloc (1, sizeof (LVAL)); 
        get_lval( &typ, lval, DEFAULT_TC);
        ptr->next = fill_expr_arg( fill_int_expr( ST_LWORD, st_to_tm(lval->typ.base_typ) ) );
        ptr = ptr->next;
        ptr->next = fill_lval_arg( lval );
        ptr = ptr->next;
        }
    
    /*Get the closing paren*/
    need(O_RPAREN);

    /* prepare return type */
    term->typ.base_typ = ST_LWORD;

    /* fill in the first term after reversing the arguments.
     * We reverse the args so they pop off the TC stack in this order.
     */
    term->value.vals.func->args = reverse_args(arg);
    //term->value.vals.func->args = arg;

    /* fill in procedure number */
    term->value.vals.func->proc_no = proc_num_arg;
    }

/*-h- EXPORT VOID p_ltx_get_calfile_calspecs(BOOL func, E_TERM *term) 
 * 
 *  This bif takes a call to get calspecs from a calfactors file, and
 *  returns the search results.
 */
EXPORT VOID p_ltx_get_calfile_calspecs(BOOL func, E_TERM *term)
    {
    p_ltx_get_calspecs(func, term, F_DC_GET_CALFILE_CALSPECS);
    }

/*-h- EXPORT VOID p_ltx_get_append_calspecs (BOOL func, E_TERM *term) 
 * 
 *  This bif takes a call to get calspecs from a user file and calfactors
 *  file, and returns the differences.
 */
EXPORT VOID p_ltx_get_append_calspecs (BOOL func, E_TERM *term)
    {
    p_ltx_get_calspecs(func, term, F_DC_GET_APPEND_CALSPECS);
    }

/*-h- EXPORT VOID p_ltx_get_loaded_calspecs (BOOL func, E_TERM *term) 
 * 
 *  This bif takes a call to get calspecs from a user file and calfactors
 *  file, and returns the differences.
 */
EXPORT VOID p_ltx_get_loaded_calspecs (BOOL func, E_TERM *term)
    {
    p_ltx_get_calspecs(func, term, F_DC_GET_LOADED_CALSPECS);
    }

/*-h- EXPORT VOID p_ltx_get_user_calspecs(BOOL func, E_TERM *term) 
 * 
 *  This bif takes a call to get calspecs from a user file, and
 *  returns the search results.
 */
EXPORT VOID p_ltx_get_user_calspecs(BOOL func, E_TERM *term)
    {
    p_ltx_get_calspecs(func, term, F_DC_GET_USER_CALSPECS);
    }

/*-h- EXPORT VOID p_ltx_open_calfile (BOOL func, E_TERM *term) 
 * 
 *  Opens a calfile based upon TM/caltype parameters.
 */
EXPORT VOID p_ltx_open_calfile        (BOOL func, STMT *s)
    {
    ARG_LIST    *fv;
    ARG_LIST    *access;
    E_TERM      *tmid_eterm;
    WORD         tmid;
    LWORD        caltype;

    /*make sure this is a procedure and not a function*/
    if (func)   p_error_str (NOT_A_FUNCTION, "ltx_open_calfile");

    /*get the filevar argument*/ 
    fv = need_filevar(); 
    need (O_COMMA);

    /*get the TM/caltype, and whether it depends on the SCM */ 
    tmid_eterm = get_tmid();
    tmid       = (WORD)tmid_eterm->value.vals.val;
    fv->next   = fill_expr_arg (tmid_eterm);

    need( O_COMMA );
    get_tok();
    if (STS_OK != get_caltype_from_id_str( tmid, curval.vals.id, &caltype ))
        {
        p_error(GENERIC,"Invalid TM/Caltype combination");
        }
    fv->next->next   = fill_expr_arg( fill_int_expr( ST_LWORD, caltype ) );

    /*get the access string*/ 
    if (found (O_COMMA))        access = get_expr_arg (string_typ, DEFAULT_TC); 
    else /* no access string present */ 
        {  
        access = (ARG_LIST *) calloc (1, sizeof (ARG_LIST)); 
        access->is_xpr = YES; 
        access->arg.xpr = fill_str_expr ("");    
        } 
    fv->next->next->next = access;
    need (O_RPAREN);
 
    /*fill the statement with the call*/
    s->s_type = PROC_CALL; 
    s->typ.proc.typ.base_typ = 0; 
    s->typ.proc.args = reverse_args(fv); 
    s->typ.proc.proc_no = F_DC_OPEN_CALFILE;
    }


/*-h- EXPORT VOID p_ltx_write_calfactor (BOOL func, STMT *s) 
 * 
 *  This statement writes a calfactor to a file:
 *
 *  ltx_write_calfactor ( <calfile ptr>, <internal_cal_type>, <vars> )
 *
 *  It differs from the println command in that it takes an
 *  internal cal_type argument, and it prints the arguments
 *  in a comma-separated form.
 */
EXPORT VOID p_ltx_write_calfactor     (BOOL func, STMT *s)
    {
    ARG_LIST    *fv;
    ARG_LIST    *ptr;
    ARG_LIST    *args;
    ARG_LIST    *carg;
    INT         frec_size;

    /*make sure this is a procedure and not a function*/
    if (func)  p_error_str (NOT_A_FUNCTION, "ltx_write_calfactor");
        
    /*get the filexpr argument*/ 
    fv = need_filexpr();
    ptr = fv;
    
    /* Get the string calfactor type */
    need (O_COMMA);
    ptr->next = get_expr_arg (string_typ, DEFAULT_TC);
    ptr = ptr->next;

    /* Get the variables */
    need (O_COMMA);
    args = p_println_args (YES, &frec_size);

    /*append the filevar argument to the argument list*/ 
    for (carg = args; carg->next; carg = carg->next) 
        ; 
    carg->next = fv;
 
    /*fill the statement with the call*/ 
    s->s_type = PROC_CALL; 
    s->typ.proc.typ.base_typ = 0; 
    s->typ.proc.args = args; 
    s->typ.proc.proc_no = F_DC_WRITE_CALFACTOR;
    }


/*-h- EXPORT VOID p_ltx_add_cal_inventory (BOOL func, STMT *s) 
 * 
 *  Adds the input cal inventory to the open caltype file:
 *
 *      ltx_add_cal_inventory( <calfile ptr>, TM, caltype, <N>,<ranges>)
 */
EXPORT VOID p_ltx_add_cal_inventory   (BOOL func, STMT *s)
    {
    ARG_LIST    *fv;
    E_TERM    *tmid_eterm;
    WORD       tmid;
    ARG_LIST  *ptr;           /* This pointer walks the arg list */
    LWORD      caltype;
    LWORD      sts;
    DIR_CAL_DATA_TYPES *param_arr;
    WORD                num_params;
    WORD       i;

    /*make sure this is a procedure and not a function*/
    if (func) p_error_str (NOT_A_FUNCTION, "ltx_all_cal_inventory");

    /*get the filexpr argument*/ 
    fv = need_filexpr();
    ptr = fv;

    /* Get the tmid and the caltype first to figure out what else is needed. */
    need (O_COMMA);
    tmid_eterm = get_tmid();
    tmid       = (WORD)tmid_eterm->value.vals.val;
    ptr->next  = fill_expr_arg (tmid_eterm);
    ptr        = ptr->next;

    need( O_COMMA );
    get_tok();
    sts = get_caltype_from_id_str( tmid, curval.vals.id, &caltype );
    if (STS_OK != sts) p_error(GENERIC,"Invalid TM/Caltype combination");
    ptr->next = fill_expr_arg( fill_str_expr( curval.vals.id ) );
    ptr = ptr->next;
    
    /* Get the number of ranges passed in */
    need( O_COMMA );
    ptr->next = need_expr_arg(lword_typ, DEFAULT_TC);
    ptr = ptr->next;
    
    /* Get TM/Caltype info and pass on to the TC */
    get_caltype_num_params( tmid, caltype, &num_params );
    get_caltype_param_arr ( tmid, caltype, &param_arr  );

    ptr->next = fill_expr_arg( fill_int_expr( ST_WORD, num_params ) );
    ptr = ptr->next;

    for (i = 0; i < num_params; i++)
        {
        ptr->next = fill_expr_arg( fill_int_expr( ST_LWORD, param_arr[i] ) );
        ptr = ptr->next;
        }

    /* For each parameter, send min/max array */
    TDEF    typ = NULL_INIT_TDEF;
    E_TERM *p;

    /* fill in data type,  min/max pair */
    for (i = 0; i < num_params; i++)
        {
        need( O_COMMA );
        typ.base_typ = 0;
        if (param_arr[i] & DIR_CAL_ANY_WORD  ) typ.base_typ |= ST_WORD;
        if (param_arr[i] & DIR_CAL_ANY_LWORD ) typ.base_typ |= ST_LWORD;
        if (param_arr[i] & DIR_CAL_ANY_LCOUNT) typ.base_typ |= ST_INTEGER;
        if (param_arr[i] & DIR_CAL_ANY_FLOAT ) typ.base_typ |= ST_FLOAT;
        if (param_arr[i] & DIR_CAL_ANY_DOUBLE) typ.base_typ |= ST_DOUBLE;

        typ.dim = &dim2_any_2;
        p  = get_expr(typ, DEFAULT_TC);
        ptr->next = fill_expr_arg( fill_int_expr( ST_LWORD, st_to_tm(p->typ.base_typ) ) );
        ptr = ptr->next;
        ptr->next = fill_expr_arg( p );
        ptr = ptr->next;
        }

    /*Get the closing paren*/
    need(O_RPAREN);

    /*fill the statement with the call*/
    s->s_type = PROC_CALL; 
    s->typ.proc.typ.base_typ = 0; 
    s->typ.proc.args = reverse_args(fv); 
    s->typ.proc.proc_no = F_DC_ADD_CAL_INVENTORY;
    }


/*-h- EXPORT VOID p_is_calfactor_present (BOOL func, E_TERM *term) 
 * 
 *  <boolean> = is_calfactor_present( tm, caltype, <param_string> )
 */
EXPORT VOID p_is_calfactor_present     (BOOL func, E_TERM *term)
    {
    LWORD      sts = STS_OK;

    E_TERM    *tmid_eterm;
    WORD       tmid;
    ARG_LIST  *arg;
    ARG_LIST  *ptr;           /* This pointer walks the arg list */
    LWORD      caltype;
    
    if(!func)  p_error_str(NOT_A_PROCEDURE, "is_calfactor_present");

    /* Get the tmid  */
    tmid_eterm = get_tmid();
    tmid       = (WORD)tmid_eterm->value.vals.val;
    arg        = fill_expr_arg (tmid_eterm);
    ptr        = arg;

    /* Get the caltype */
    need( O_COMMA );
    get_tok();
    sts = get_caltype_from_id_str( tmid, curval.vals.id, &caltype );
    if (STS_OK != sts) p_error(GENERIC,"Invalid TM/Caltype combination");
    ptr->next = fill_expr_arg( fill_int_expr( ST_LWORD, caltype ) );
    ptr = ptr->next;

    /* Get the param string */
    need (O_COMMA);
    ptr->next = get_expr_arg (string_typ, DEFAULT_TC);
    ptr = ptr->next;

    need(O_RPAREN);

    /* prepare return type */
    term->typ.base_typ = ST_BOOLEAN;
    term->value.vals.func->args = reverse_args(arg);
    term->value.vals.func->proc_no = F_DC_IS_CAL_PRESENT;
    }

/*-h- EXPORT VOID p_ltx_get_cal_age_days (BOOL func, E_TERM *term) 
 * 
 * <lword> = ltx_get_cal_age_in_days ( <calfile ptr> )
 */
EXPORT VOID p_ltx_get_cal_age_days    (BOOL func, E_TERM *term)
    {
    E_TERM     *tmid_eterm;
    WORD        tmid;
    LWORD       caltype;
    ARG_LIST   *arg;
    LWORD      sts = STS_OK;
    
    if(!func)  p_error_str(NOT_A_PROCEDURE, "ltx_get_cal_age_days");

    tmid_eterm = get_tmid();
    tmid       = (WORD)tmid_eterm->value.vals.val;
    arg        = fill_expr_arg (tmid_eterm);

    need( O_COMMA );
    get_tok();
    sts = get_caltype_from_id_str( tmid, curval.vals.id, &caltype );
    if (STS_OK != sts) p_error(GENERIC,"Invalid TM/Caltype combination");
    arg->next = fill_expr_arg( fill_int_expr( ST_LWORD, caltype ) );

    need(O_RPAREN);

    /* prepare return type */
    term->typ.base_typ = ST_LWORD;
    term->value.vals.func->args = reverse_args(arg);
    term->value.vals.func->proc_no = F_DC_GET_CAL_AGE_DAYS;
    }

/*-h- EXPORT VOID p_mask_bits (BOOL func, STMT *s) 
 * 
 * Parsing part of mask_bits function
 */
EXPORT VOID p_mask_bits(BOOL func, STMT *s)
{
    COUNT proc_num_arg = F_MASK_BITS;
    const char  *func_name = "mask_bits";
    ARG_LIST *input_array;
    ARG_LIST *mask;
    ARG_LIST *mask_len;
    ARG_LIST *incr1;
    ARG_LIST *output_array;
    ARG_LIST *start2;
    ARG_LIST *incr2;
    ARG_LIST *len;
    TEXT err_buf[256];
    LCOUNT max_val,a = 0,b = 0;
    LCOUNT max_inp, max_out;
    LCOUNT num_elem = 0;
    LEX_VAL len_lex_val_bits, start2_lex_val_bits, mask_len_lex_val_bits, incr1_lex_val_bits, incr2_lex_val_bits;

    /*make sure this a function and not a procedure*/ 
    if (func) 
       p_error_str (NOT_A_FUNCTION, "mask_bits");  

    /* get first argument : input array */
    input_array = need_expr_arg(long_array_typ, ANY_ARRAY);
    need(O_COMMA);

    /* get mask */ 
    input_array->next = mask = need_expr_arg(integer_typ, ST_INTEGER);
    need(O_COMMA);

    /* get mask_len */
    mask->next = mask_len = need_expr_arg(integer_typ, ST_INTEGER);
    mask_len_lex_val_bits = mask_len->arg.xpr->e_type;

    /* if mask_len is constant */
    if( mask_len_lex_val_bits == L_ICON || mask_len_lex_val_bits == L_UCON || mask_len_lex_val_bits == L_WCON )
    {
       if ( mask_len->arg.xpr->value.vals.val < 0 || mask_len->arg.xpr->value.vals.val > 32 ) 
       {
             sprintf(err_buf,"mask length must be greater than or equal to 0 and less than or equal to 32"); 
             p_error(GENERIC,err_buf);
       }
       if ( mask_len->arg.xpr->value.vals.val == 0 )
          mask_len->arg.xpr->value.vals.val = 32;  
    }
    need(O_COMMA);
  
    /* get incr1 */
    mask_len->next = incr1 = need_expr_arg(integer_typ, ST_INTEGER);
    incr1_lex_val_bits = incr1->arg.xpr->e_type;

    /* if incr1 is constant */
    if ( incr1_lex_val_bits == L_ICON || incr1_lex_val_bits == L_UCON || incr1_lex_val_bits == L_WCON )
    {
       if ( incr1->arg.xpr->value.vals.val < 1 )
       {
          sprintf(err_buf,"first increment (incr1) must be greater than 0"); 
          p_error(GENERIC,err_buf);
       }

       /* if length of input array is known, and mask_len are constant.  If we've made it here, we know incr1 is constant */
       if ((input_array->arg.xpr->typ.dim->hi) &&
           ( mask_len_lex_val_bits == L_ICON || mask_len_lex_val_bits == L_UCON || mask_len_lex_val_bits == L_WCON )) 
       {
             max_val = LCOUNT((input_array->arg.xpr->typ.dim->hi*32)/mask_len->arg.xpr->value.vals.val);
             if ( incr1->arg.xpr->value.vals.val >= max_val )
             {
                   sprintf(err_buf,"first increment (incr1) must be greater than 0 and less than %d",int(max_val) ); 
                   p_error(GENERIC,err_buf);
             }
       }
    }
    need(O_COMMA);

    /* get an output array */
    incr1->next = output_array = need_expr_arg(long_array_typ, ANY_ARRAY);
    need(O_COMMA);

    /* get start word to write int */
    output_array->next = start2 = need_expr_arg(integer_typ, ST_INTEGER);
    need(O_COMMA);

    /* get incr2 */
    start2->next = incr2 = need_expr_arg(integer_typ, ST_INTEGER);
    incr2_lex_val_bits = incr2->arg.xpr->e_type;
    need(O_COMMA);

    /* get len */
    incr2->next = len = need_expr_arg(integer_typ, ST_INTEGER);
    len_lex_val_bits = len->arg.xpr->e_type;
 
    /* if length of input and output array is known */ 
    if (input_array->arg.xpr->typ.dim->hi && output_array->arg.xpr->typ.dim->hi ) 
    {
       if ( (incr2->arg.xpr->value.vals.val != 0) &&
            ( incr2_lex_val_bits == L_ICON || incr2_lex_val_bits == L_UCON || incr2_lex_val_bits == L_WCON ) )
       { 

          /* ----- Normal Operating Mode (Per-Element Output Mode) ----- */
          /* Checking size of output array, but only if mask_len and incr1 are constant */
          if( ( mask_len_lex_val_bits == L_ICON || mask_len_lex_val_bits == L_UCON || mask_len_lex_val_bits == L_WCON )
               &&
              ( incr1_lex_val_bits == L_ICON || incr1_lex_val_bits == L_UCON || incr1_lex_val_bits == L_WCON ) )
          {
             a = input_array->arg.xpr->typ.dim->hi * 32;
             b = mask_len->arg.xpr->value.vals.val * incr1->arg.xpr->value.vals.val;
             max_val = LCOUNT(a / b);
             if ( (a % b) >= mask_len->arg.xpr->value.vals.val ) 
                max_val++;
             if (output_array->arg.xpr->typ.dim->hi < max_val)
             {
                sprintf(err_buf,"output array size must be greater or equal to %d",(int)max_val ); 
                p_error(GENERIC,err_buf);
             }
          }
             
          /* Checking start2, but only if it's constant */
          start2_lex_val_bits = start2->arg.xpr->e_type;
          if( start2_lex_val_bits == L_ICON || start2_lex_val_bits == L_UCON || start2_lex_val_bits == L_WCON )
          {
             if (start2->arg.xpr->value.vals.val > output_array->arg.xpr->typ.dim->hi || start2->arg.xpr->value.vals.val < 1)
             {
                sprintf(err_buf,"start2 parameter must be greater than 0 and less than or equal to %d",(int)output_array->arg.xpr->typ.dim->hi ); 
                p_error(GENERIC,err_buf);
             }
          }
              
          /* Checking incr2, but only if incr2 and start2 are constant */
          if( 
              ( incr2_lex_val_bits == L_ICON || incr2_lex_val_bits == L_UCON || incr2_lex_val_bits == L_WCON ) &&
              ( start2_lex_val_bits == L_ICON || start2_lex_val_bits == L_UCON || start2_lex_val_bits == L_WCON )  )
          {
             max_val = output_array->arg.xpr->typ.dim->hi - start2->arg.xpr->value.vals.val;
             if (!max_val)
                max_val = 1;
             if (incr2->arg.xpr->value.vals.val > max_val || incr2->arg.xpr->value.vals.val < 0)
             {
                sprintf(err_buf,"second increment (incr2) must be greater than or equal to 0 and less than or equal to %d",(int)max_val ); 
                p_error(GENERIC,err_buf);
             }
          }
       
          /* Checking len, but only if len, incr2 and start2 are constant */
          if( ( len_lex_val_bits == L_ICON || len_lex_val_bits == L_UCON || len_lex_val_bits == L_WCON ) &&
              ( incr2_lex_val_bits == L_ICON || incr2_lex_val_bits == L_UCON || incr2_lex_val_bits == L_WCON ) &&
              ( start2_lex_val_bits == L_ICON || start2_lex_val_bits == L_UCON || start2_lex_val_bits == L_WCON )  )
          {
             max_inp = LCOUNT(a / b);
             if ( (a % b) >= mask_len->arg.xpr->value.vals.val ) 
                max_inp++;
             a = output_array->arg.xpr->typ.dim->hi - start2->arg.xpr->value.vals.val + 1;
             b = incr2->arg.xpr->value.vals.val;
             max_out = LCOUNT(a / b);
             if (a % b)
                max_out++;
             max_val = MIN(max_inp, max_out);
             if (len->arg.xpr->value.vals.val > max_val || len->arg.xpr->value.vals.val < 1)
             {
                sprintf(err_buf,"len must be greater than 0 and less than or equal to %d",(int)max_val); 
                p_error(GENERIC,err_buf);
             }
          }
      }
      else 
      {
          /* ----- Bit Stream Mode ----- */
          /* Checking size of output array, but only if mask_len and incr1 are constants */
          if( ( mask_len_lex_val_bits == L_ICON || mask_len_lex_val_bits == L_UCON || mask_len_lex_val_bits == L_WCON )
               &&
              ( incr1_lex_val_bits == L_ICON || incr1_lex_val_bits == L_UCON || incr1_lex_val_bits == L_WCON ) )
          {
             a = input_array->arg.xpr->typ.dim->hi * 32;
             b = mask_len->arg.xpr->value.vals.val * incr1->arg.xpr->value.vals.val;
             num_elem = LCOUNT(a / b);
             if ( (a % b) >= mask_len->arg.xpr->value.vals.val ) 
                num_elem++;
             max_val = LCOUNT(num_elem * mask_len->arg.xpr->value.vals.val / 32);  
             if ((num_elem * mask_len->arg.xpr->value.vals.val) % 32) 
                max_val++;
             if (output_array->arg.xpr->typ.dim->hi < max_val)
             {
                sprintf(err_buf,"output array size must be greater than or equal to %d",(int)max_val ); 
                p_error(GENERIC,err_buf);
             }
          }

          /* Checking len, but only if it's constant */
          if( len_lex_val_bits == L_ICON || len_lex_val_bits == L_UCON || len_lex_val_bits == L_WCON )
          {
             if (len->arg.xpr->value.vals.val > num_elem || len->arg.xpr->value.vals.val < 1)
             {
                sprintf(err_buf,"len must be greater than 0 and less than or equal to %d",(int)num_elem); 
                p_error(GENERIC,err_buf);
             }
          }
      }
    }
  
    len->next = NULL;
    need (O_RPAREN);
 
    /*fill up the statement definition*/ 
    s->s_type = PROC_CALL; 
    s->typ.proc.typ.base_typ = 0; 
    s->typ.proc.args = input_array; 
    s->typ.proc.proc_no = F_MASK_BITS;
}

/*-h-  VOID p_flip_bits( BOOL func, E_TERM *term )
 *
 *  a parsing function for flip_bits BIF
 */
VOID p_flip_bits( BOOL func, E_TERM *term )
{
    const TEXT  func_name[] = "flip_bits";
    ARG_LIST    *array_arg;
    ARG_LIST    *flag;
    ARG_LIST    *msb = NULL;
    ARG_LIST    *lsb = NULL;
    LCOUNT      msb_val = 0;
    LCOUNT      lsb_val = 0;
    LWORD       base_typ;
    WORD        max_msb;
    TEXT        err_buf[256];
    COUNT       proc_nr;

    if( !func )
        {
        p_error_str( NOT_A_PROCEDURE, (char*)&func_name[0] );
        }

    /* the first argument is mandatory */
    array_arg = need_expr_arg( int_array_typ, SCALAR + ANY_ARRAY );

    /* return the same type as the first argument */
    term->typ = cpy_typ( array_arg->arg.xpr->typ );

    /* calculate the max number of bits */
    base_typ = term->typ.base_typ;
    if( base_typ == ST_LWORD || base_typ == ST_INTEGER )
        {
        max_msb = 8*sizeof(LWORD)-1;
        proc_nr = F_FLIP_BITS_LWD;
        }
    else
        {
        max_msb = 8*sizeof(WORD)-1;
        proc_nr = F_FLIP_BITS_WD;
        }

    /* set a flag */
    if( array_arg->arg.xpr->typ.dim != NULL )
        {
        /* the first argument is an array */
        flag = fill_expr_arg( fill_int_expr( ST_INTEGER, 0 ) );
        }
    else
        {
        /* the argument is a variable */
        flag = fill_expr_arg( fill_int_expr( ST_INTEGER, 1 ) );
        }


    if( found( O_COMMA ) )
        {
        msb = need_expr_arg( integer_typ, CAST_WIDER_NUM );
        if( msb->is_xpr )
            {
            if( msb->arg.xpr->e_type == L_ICON || msb->arg.xpr->e_type == L_UCON || 
                msb->arg.xpr->e_type == L_WCON )
                {
                msb_val = msb->arg.xpr->value.vals.val;
                if( msb_val > max_msb || msb_val < 1 )
                    {
                    sprintf( err_buf, "msb parameter should be in range <%d, 1>", max_msb );
                    p_error( GENERIC, err_buf );
                    }
                }
            }
        if( found( O_COMMA ) )
            {
            lsb = need_expr_arg( integer_typ, CAST_WIDER_NUM );
            if( lsb->is_xpr )
                {
                if( lsb->arg.xpr->e_type == L_ICON || lsb->arg.xpr->e_type == L_UCON || 
                    lsb->arg.xpr->e_type == L_WCON )
                    {
                    lsb_val = lsb->arg.xpr->value.vals.val;
                    if( lsb_val < 0 )
                        {
                        sprintf( err_buf, "lsb parameter should be in range <%d, 0>", max_msb-1 );
                        p_error( GENERIC, err_buf );
                        }
                    if (( msb_val != 0) && ( lsb_val > msb_val ))
                        {
                        sprintf( err_buf, "msb parameter must be greater than lsb");
                        p_error( GENERIC, err_buf );
                        }
                    }
   
                }
            }
        }

    if( !msb )
        {
        msb = fill_expr_arg( fill_int_expr( ST_INTEGER, max_msb ) );
        }

    if( !lsb )
        {
        lsb = fill_expr_arg( fill_int_expr( ST_INTEGER, 0 ) );
        }
    
    /* we need closing parenthesis at this point */
    need( O_RPAREN );

    /* prepare arguments */
    term->value.vals.func->args = array_arg;
    array_arg->next = flag;
    flag->next = msb;
    msb->next = lsb;
    lsb->next = NULL;

    /* fill in the function number */
    term->value.vals.func->proc_no = proc_nr;
}
/*-h- VOID pack_words_into_lword (BOOL func, E_TERM *term)
 *********************************************************************************
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the call
 *             
 *
 *********************************************************************************
 */

EXPORT VOID pack_words_into_lword(BOOL func, E_TERM *term)
{
    ARG_LIST *word_array;
    ARG_LIST *flag      ; /* 0,1: return type is an lword, 2: return type is an lword array */
    ARG_LIST *bigendian ; /* if bigendian equals true (default) then the first word will be */
                          /* put in the first half of the lword */
  
    /* make sure this is a function not a procedure */
    if(!func)
    {
      p_error_str(NOT_A_PROCEDURE, "pack_words_into_lword");  
    }
  
    /* get the word array */
    word_array = need_expr_arg(wd_array_typ, SCALAR + ANY_ARRAY + DEFAULT_TC);
    
    /* check the input word array to determine the return type */
    /* If its conformant or variable slice treat as array > 2 [SPR 116668]*/
    if((word_array->arg.xpr->typ.dim != NULL) &&
       ((word_array->arg.xpr->typ.dim->hi > 2)|| (word_array->arg.xpr->typ.dim->hi == 0))) 
 
    {
	/* lword array returned */
	 flag = fill_expr_arg(fill_int_expr(ST_INTEGER, 2));
    }
    else if(word_array->arg.xpr->typ.dim != NULL && word_array->arg.xpr->typ.dim->hi == 2) 
    {
	/* lword returned */
	flag = fill_expr_arg(fill_int_expr(ST_INTEGER, 1));
    }

    else /* lword returned */
	flag = fill_expr_arg(fill_int_expr(ST_INTEGER, 0));
    
    /* get optional argument */
    if (found(O_COMMA)) 
    {
	bigendian = need_expr_arg(bool_typ, DEFAULT_TC);
    }
    else /* default, bigendian is true */
    {
	bigendian = fill_expr_arg(fill_bool_expr(TRUE));
    }

    /* get the closing paren */
    need (O_RPAREN);

    /* set the links in the linked list */
    word_array->next = flag;
    flag->next = bigendian;
    bigendian->next = NULL;
    if(word_array->arg.xpr->typ.dim && 
        ((word_array->arg.xpr->typ.dim->hi > 2)|| (word_array->arg.xpr->typ.dim->hi == 0)))
    term->typ = lwd_array_typ;
    else
        term->typ = lword_typ;
    term->value.vals.func->args = word_array;
    term->value.vals.func->proc_no = F_WORDS_INTO_LWORD;

}

/*-h- VOID split_lword_into_words (BOOL func, E_TERM *term)
 *********************************************************************************
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the call
 *             
 *
 *********************************************************************************
 */

EXPORT VOID split_lword_into_words(BOOL func, E_TERM *term)
{
    ARG_LIST *lword_or_lword_array;
    ARG_LIST *flag;       /* this is to indicate whether or not the input is the lword array */
    ARG_LIST *bigendian ; /* if bigendian equals true (default) then the first half of the lword */
                          /* will be put in the first of the two words */


    /* make sure this is a function not a procedure */
    if(!func)
    {
      p_error_str(NOT_A_PROCEDURE, "split_lword_into_words");  
    }
   

    /* get the lword or lword array */
    lword_or_lword_array = need_expr_arg(lwd_array_typ, SCALAR + ANY_ARRAY + DEFAULT_TC);

    /* is it an lword or an lword array */
    if(lword_or_lword_array->arg.xpr->typ.dim != NULL)
        {
        /* sets the array flag */
        flag = fill_expr_arg(fill_int_expr(ST_INTEGER, 1));
        }
    else
	{
	flag = fill_expr_arg(fill_int_expr(ST_INTEGER, 0));
        }

    /* get optional argument */
    if (found(O_COMMA)) 
    {
	bigendian = need_expr_arg(bool_typ, DEFAULT_TC);
    }
    else /* default, bigendian is true */
    {
	bigendian = fill_expr_arg(fill_bool_expr(TRUE));
    }

    /* get the closing paren */
    need (O_RPAREN);

    /* set the links in the linked list */
    lword_or_lword_array->next = flag;
    flag->next = bigendian;
    bigendian->next   = NULL;

    term->typ = wd_array_typ; /* return type is word array */
    term->value.vals.func->args = lword_or_lword_array;
    term->value.vals.func->proc_no = F_LWORD_INTO_WORDS;

}
/*-h- VOID adc_endpoint_analysis (BOOL func, STMT *s)
 *********************************************************************************
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      STMT        *s          - statement to fill up with the call
 *             
 *
 *********************************************************************************
 */

EXPORT VOID p_adc_endpoint_analysis(BOOL func, STMT *s)
{

    FuncFlg flg = FLG_AEA;

    if(func)
     {
	 p_error_str(NOT_A_FUNCTION, "adc_endpoint_analysis");  
     }

    ParseADCFunc(s, flg);
}

/*-h- VOID adc_endpoint_characterization (BOOL func, STMT *s)
 *********************************************************************************
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      STMT        *s          - statement to fill up with the call
 *             
 *
 *********************************************************************************
 */

EXPORT VOID p_adc_endpoint_characterization(BOOL func, STMT *s)
{
    FuncFlg flg = FLG_AEC;
   
     if(func)
     {
	 p_error_str(NOT_A_FUNCTION, "adc_endpoint_characterization");  
     }

    ParseADCFunc(s, flg);
    
}

/*-h- VOID adc_best_fit_analysis (BOOL func, STMT *s)
 *********************************************************************************
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      STMT        *s          - statement to fill up with the call
 *             
 *
 *********************************************************************************
 */

EXPORT VOID p_adc_best_fit_analysis(BOOL func, STMT *s)
{
    FuncFlg flg = FLG_ABFA ;
    
    if(func)
	{
	 p_error_str(NOT_A_FUNCTION, "adc_best_fit_analysis");  
	}

    ParseADCFunc(s, flg);
}

/*-h- VOID adc_best_fit_characterization (BOOL func, STMT *s)
 *********************************************************************************
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      STMT        *s          - statement to fill up with the call
 *             
 *
 *********************************************************************************
 */

EXPORT VOID p_adc_best_fit_characterization(BOOL func, STMT *s)
{
    FuncFlg flg = FLG_ABFC;
   
     if(func)
     {
	 p_error_str(NOT_A_FUNCTION, "adc_best_fit_characterization");  
     }

    ParseADCFunc(s, flg);
}

/*-h- VOID ParseADCFunc (STMT *s, FuncFlg flg)
 *********************************************************************************
 *
 *
 *      STMT        *s          - statement to fill up with the call
 *
 *      FuncFlg     flg         - indicates which adc functions is being parsed
 *             
 *
 *********************************************************************************
 */

VOID ParseADCFunc (STMT *s, FuncFlg flg )
{
    ARG_LIST        *out;
    ARG_LIST        *in;
    ARG_LIST        *n;
    ARG_LIST        *vm;
    ARG_LIST        *vp;
    ARG_LIST        *inl = NULL;
    ARG_LIST        *dnl = NULL;
    BOOL            ok = TRUE;
    LWORD           N;

    /* get the input array */
    in  = need_expr_arg(integer_array_typ, DEFAULT_TC);
    need (O_COMMA); 
    /* get n */
    n   = need_expr_arg(integer_typ, DEFAULT_TC); 
    need (O_COMMA);
    /* get vm */
    vm  = need_expr_arg(real_typ, DEFAULT_TC);
    need (O_COMMA);
    /* get vp */
    vp  = need_expr_arg(real_typ, DEFAULT_TC); 
    need (O_COMMA);
    /* get the output array */
    out = need_expr_arg(real_array_typ, DEFAULT_TC); 
    if( flg == FLG_AEC || flg == FLG_ABFC )
	{
	need (O_COMMA);
	/* get INL array */ 
	inl  = need_expr_arg(real_array_typ, DEFAULT_TC);
	need (O_COMMA);
	/* get DNL array */
	dnl  = need_expr_arg(real_array_typ, DEFAULT_TC);
	}
    need (O_RPAREN);
    
    /* making sure arguments match */
     if(vm->arg.xpr->typ.base_typ != vp->arg.xpr->typ.base_typ
       || vm->arg.xpr->typ.base_typ != out->arg.xpr->typ.base_typ)
	{
	 ok = FALSE;
	}
     if( ( flg == FLG_AEC || flg == FLG_ABFC ) && ( vm->arg.xpr->typ.base_typ != inl->arg.xpr->typ.base_typ
                                                 || vm->arg.xpr->typ.base_typ != dnl->arg.xpr->typ.base_typ))

	 {
	 ok = FALSE;
	 }
     if(!ok)
	 {
	 if( flg == FLG_AEC || FLG_ABFC )
	     {
	      p_error( GENERIC,"Parameter 3rd, 4th and 5th must be of the same type");
	     }
	 else
	     {
	      p_error( GENERIC,"Parameter 3rd, 4th, 5th, 6th and 7th must be of the same type");
	     }

	 }
     /* checking sizes */
     if(( flg == FLG_AEA || flg == FLG_AEC ) && out->arg.xpr->typ.dim && out->arg.xpr->typ.dim->hi != 11)
	{
         p_error( GENERIC,"The size of the 5th parameter must be 11");
	}
     if( ( flg == FLG_ABFA || flg == FLG_ABFC ) && out->arg.xpr->typ.dim && out->arg.xpr->typ.dim->hi != 12)
	 {
	 p_error( GENERIC, "The size of the 5th parameter must be 12");
	 }
     if( ( flg == FLG_AEC || flg == FLG_ABFC ) && n->arg.xpr->e_type == L_ICON )
	 {
	 N = n->arg.xpr->value.vals.val;
	 if((inl->arg.xpr->typ.dim && inl->arg.xpr->typ.dim->hi != N) 
	    || (dnl->arg.xpr->typ.dim && inl->arg.xpr->typ.dim->hi != N))
	     {
	     p_error( GENERIC, "The size of the parameter 6th and 7th must be the same as value of the 2nd one");
	     }

	 }
    /* link the arguments together */
    in->next = n;
    n->next  = vm;
    vm->next = vp;
    vp->next = out;
    if( flg == FLG_AEC || flg == FLG_ABFC )
	{
	out->next = inl;
	inl->next = dnl;
	}
	
    /*fill up the statement definition*/ 
    s->s_type = PROC_CALL; 
    s->typ.proc.typ.base_typ = 0; 
    s->typ.proc.args = in; 
    switch (flg)
	{
	case FLG_AEA:
	    s->typ.proc.proc_no = (out->arg.xpr->typ.base_typ == ST_FLOAT) ? F_ADC_ENDPOINT_ANALYSIS_F  : F_ADC_ENDPOINT_ANALYSIS_D;
	    break;
	case FLG_AEC:
	    s->typ.proc.proc_no = (out->arg.xpr->typ.base_typ == ST_FLOAT) ? F_ADC_ENDPOINT_CHARACTER_F : F_ADC_ENDPOINT_CHARACTER_D;
	    break;
	case FLG_ABFA:
	    s->typ.proc.proc_no = (out->arg.xpr->typ.base_typ == ST_FLOAT) ? F_ADC_BEST_FIT_ANALYSIS_F  : F_ADC_BEST_FIT_ANALYSIS_D;
	    break;
	case FLG_ABFC:
	    s->typ.proc.proc_no = (out->arg.xpr->typ.base_typ == ST_FLOAT) ? F_ADC_BEST_FIT_CHARACTER_F : F_ADC_BEST_FIT_CHARACTER_D;
	    break;
	default:
	    break;
	}

}

/*-h- VOID dac_endpoint_analysis (BOOL func, STMT *s)
 *********************************************************************************
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      STMT        *s          - statement to fill up with the call
 *             
 *
 *********************************************************************************
 */

EXPORT VOID p_dac_endpoint_analysis(BOOL func, STMT *s)
{

    FuncFlg flg = FLG_DEA;

    if(func)
     {
	 p_error_str(NOT_A_FUNCTION, "dac_endpoint_analysis");  
     }

    ParseDACFunc(s, flg);
}

/*-h- VOID dac_endpoint_characterization (BOOL func, STMT *s)
 *********************************************************************************
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      STMT        *s          - statement to fill up with the call
 *             
 *
 *********************************************************************************
 */

EXPORT VOID p_dac_endpoint_characterization(BOOL func, STMT *s)
{
    FuncFlg flg = FLG_DEC;
   
     if(func)
     {
	 p_error_str(NOT_A_FUNCTION, "dac_endpoint_characterization");  
     }

    ParseDACFunc(s, flg);
    
}

/*-h- VOID dac_best_fit_analysis (BOOL func, STMT *s)
 *********************************************************************************
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      STMT        *s          - statement to fill up with the call
 *             
 *
 *********************************************************************************
 */

EXPORT VOID p_dac_best_fit_analysis(BOOL func, STMT *s)
{
    FuncFlg flg = FLG_DBFA ;
    
    if(func)
	{
	 p_error_str(NOT_A_FUNCTION, "dac_best_fit_analysis");  
	}

    ParseDACFunc(s, flg);
}

/*-h- VOID dac_best_fit_characterization (BOOL func, STMT *s)
 *********************************************************************************
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      STMT        *s          - statement to fill up with the call
 *             
 *
 *********************************************************************************
 */

EXPORT VOID p_dac_best_fit_characterization(BOOL func, STMT *s)
{
    FuncFlg flg = FLG_DBFC;
   
     if(func)
     {
	 p_error_str(NOT_A_FUNCTION, "dac_best_fit_characterization");  
     }

    ParseDACFunc(s, flg);
}

/*-h- VOID ParseDACFunc (STMT *s, FuncFlg flg)
 *********************************************************************************
 *
 *
 *      STMT        *s          - statement to fill up with the call
 *
 *      FuncFlg     flg         - indicates which dac functions is being parsed
 *             
 *
 *********************************************************************************
 */

VOID ParseDACFunc (STMT *s, FuncFlg flg )
{
    ARG_LIST        *out;
    ARG_LIST        *in;
    ARG_LIST        *inl = NULL;
    ARG_LIST        *dnl = NULL;

    /* get the input array */
    in  = need_expr_arg(real_array_typ, DEFAULT_TC);
    need (O_COMMA); 
    /* get the output array */
    out = need_expr_arg(real_array_typ, DEFAULT_TC); 
    if( flg == FLG_DEC || flg == FLG_DBFC )
	{
	need (O_COMMA);
	/* get INL array */ 
	inl  = need_expr_arg(real_array_typ, DEFAULT_TC);
	need (O_COMMA);
	/* get DNL array */
	dnl  = need_expr_arg(real_array_typ, DEFAULT_TC);
	}
    need (O_RPAREN);
    
    /* making sure arguments match */
     if(in->arg.xpr->typ.base_typ != out->arg.xpr->typ.base_typ)
	{
	 p_error( GENERIC,"First and second parameters must be of the same type");
	}
     /* check for the size of the output array */
     if( ( flg == FLG_DEA || flg == FLG_DEC ) && ( out->arg.xpr->typ.dim && out->arg.xpr->typ.dim->hi != 11))
	 {
	 p_error( GENERIC,"The size of the second parameter must be 11");
	 }
     else if ( ( flg == FLG_DBFA || flg == FLG_DBFC ) && ( out->arg.xpr->typ.dim && out->arg.xpr->typ.dim->hi != 12))
	 {
	 p_error( GENERIC,"The size of the second parameter must be 12");
	 }
     if( flg == FLG_DEC || flg == FLG_DBFC )
	 {

	 if((in->arg.xpr->typ.base_typ != inl->arg.xpr->typ.base_typ) 
	    || (in->arg.xpr->typ.base_typ != dnl->arg.xpr->typ.base_typ))
	     {
	     p_error( GENERIC, "All parameters must be of the same type");
	     } 
	 if((in->arg.xpr->typ.dim && inl->arg.xpr->typ.dim && in->arg.xpr->typ.dim->hi != inl->arg.xpr->typ.dim->hi)
	    || (in->arg.xpr->typ.dim && dnl->arg.xpr->typ.dim && in->arg.xpr->typ.dim->hi != dnl->arg.xpr->typ.dim->hi))
	     {
	     p_error( GENERIC, "The size of the 1st, 3rd and 4th parameters must be the same");
	     }
	 }
    /* link the arguments together */
    in->next = out;
    if( flg == FLG_DEC || flg == FLG_DBFC )
	{
	out->next = inl;
	inl->next = dnl;
	}
	
    /*fill up the statement definition*/ 
    s->s_type = PROC_CALL; 
    s->typ.proc.typ.base_typ = 0; 
    s->typ.proc.args = in; 

    switch (flg)
	{
	case FLG_DEA:
	    s->typ.proc.proc_no = (in->arg.xpr->typ.base_typ == ST_FLOAT) ? F_DAC_ENDPOINT_ANALYSIS_F  : F_DAC_ENDPOINT_ANALYSIS_D;
	    break;
	case FLG_DEC:
	    s->typ.proc.proc_no = (in->arg.xpr->typ.base_typ == ST_FLOAT) ? F_DAC_ENDPOINT_CHARACTER_F : F_DAC_ENDPOINT_CHARACTER_D;
	    break;
	case FLG_DBFA:
	    s->typ.proc.proc_no = (in->arg.xpr->typ.base_typ == ST_FLOAT) ? F_DAC_BEST_FIT_ANALYSIS_F  : F_DAC_BEST_FIT_ANALYSIS_D;
	    break;
	case FLG_DBFC:
	    s->typ.proc.proc_no = (in->arg.xpr->typ.base_typ == ST_FLOAT) ? F_DAC_BEST_FIT_CHARACTER_F : F_DAC_BEST_FIT_CHARACTER_D;
	    break;
	default:
	    break;
	}

}






/*-h- VOID p_tally (BOOL func, STMT *s)
 *********************************************************************************
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      STMT        *s          - statement to fill up with the call
 *             
 *
 *********************************************************************************
 */

EXPORT VOID p_tally(BOOL func, STMT *s)
{
  ARG_LIST        *out;
  ARG_LIST        *in;
  
  BOOL            ok = TRUE;
  
  if (func)
    {
      p_error_str(NOT_A_FUNCTION, "tally");  
    }
  
  /* get the output array */
  out  = need_expr_arg(all_num_1arr_typ, DEFAULT_TC);    // or std_num_arrayx_type for dimx
  need (O_COMMA); 
  
  /* get the input array */
  in   = need_expr_arg(all_num_1arr_typ, DEFAULT_TC); 
  need (O_RPAREN);
  
  /* making sure arguments match */
  if ( in->arg.xpr->typ.base_typ != out->arg.xpr->typ.base_typ )
    {
      ok = FALSE;
      p_error( GENERIC,"1st and 2nd parameters must be of the same type");
    }
  
  /* link the arguments together */
  in->next = out;
  
  /*fill up the statement definition*/ 
  s->s_type = PROC_CALL; 
  s->typ.proc.typ.base_typ = 0; 
  s->typ.proc.args = in; 
  
  switch (out->arg.xpr->typ.base_typ)
    {
    case ST_WORD:
      s->typ.proc.proc_no = F_TALLY_W;
      break;
    case ST_LWORD:
      s->typ.proc.proc_no = F_TALLY_LW;
      break;
    case ST_SHORT:
      s->typ.proc.proc_no = F_TALLY_S;
      break;
    case ST_INTEGER:
      s->typ.proc.proc_no = F_TALLY_I;
      break;
    case ST_FLOAT:
      s->typ.proc.proc_no = F_TALLY_F;
      break;
    case ST_DOUBLE:
      s->typ.proc.proc_no = F_TALLY_D;
      break;
    
    default:
      break;
    }
}



/*-h- VOID p_weight (BOOL func, STMT *s)
 *********************************************************************************
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      STMT        *s          - statement to fill up with the call
 *             
 *
 *********************************************************************************
 */

EXPORT VOID p_weight(BOOL func, STMT *s)
{
  ARG_LIST        *out;
  ARG_LIST        *in;
  
  BOOL            ok = TRUE;
  
  if (func)
    {
      p_error_str(NOT_A_FUNCTION, "weight");  
    }
  
  /* get the output array */
  out  = need_expr_arg(all_num_1arr_typ, DEFAULT_TC);    // or std_num_arrayx_type for dimx
  need (O_COMMA); 
  
  /* get the input array */
  in   = need_expr_arg(all_num_1arr_typ, DEFAULT_TC); 
  need (O_RPAREN);
  
  /* making sure arguments match */
  if ( in->arg.xpr->typ.base_typ != out->arg.xpr->typ.base_typ )
    {
      ok = FALSE;
      p_error( GENERIC,"1st and 2nd parameters must be of the same type");
    }
  
  /* link the arguments together */
  in->next = out;
  
  /*fill up the statement definition*/ 
  s->s_type = PROC_CALL; 
  s->typ.proc.typ.base_typ = 0; 
  s->typ.proc.args = in; 
  
  switch (out->arg.xpr->typ.base_typ)
    {
    case ST_WORD:
      s->typ.proc.proc_no = F_WEIGHT_W;
      break;
    case ST_LWORD:
      s->typ.proc.proc_no = F_WEIGHT_LW;
      break;
    case ST_SHORT:
      s->typ.proc.proc_no = F_WEIGHT_S;
      break;
    case ST_FLOAT:
      s->typ.proc.proc_no = F_WEIGHT_F;
      break;
    case ST_DOUBLE:
      s->typ.proc.proc_no = F_WEIGHT_D;
      break;
    case ST_INTEGER:
      s->typ.proc.proc_no = F_WEIGHT_I;
      break;
    default:
      break;
    }
}



/*-h- VOID linear_regression (BOOL func, E_TERM *term)
 *********************************************************************************
 *
 *      STMT        *s          - statement to fill up with the call
 *
 *********************************************************************************
 */

VOID linear_regression (BOOL func, E_TERM *term)
{
    ARG_LIST        *in_x;
    ARG_LIST        *in_y;

    LEX_VAL         t;
    COUNT           pos;
    
    /* make sure this is a function */
    if ( ! func )
    {
      p_error_str(NOT_A_PROCEDURE, "linear_regression");  
    }

    /* remember where the argument started */
    t   = get_tok();
    pos = curval.pos;
    back_tok (t);
    
    /* get the input array x and y */
    in_x = need_expr_arg(std_num_array_typ, DEFAULT_TC);    
    need (O_COMMA);
    in_y = need_expr_arg(std_num_array_typ, DEFAULT_TC);    
    need (O_RPAREN);

    /* make sure first and second params match */
    if ( in_x->arg.xpr->typ.base_typ != in_y->arg.xpr->typ.base_typ )
      {
        p_error( GENERIC,"1st and 2nd parameters must be of the same type");
      }
    if ( in_x->arg.xpr->typ.dim->hi  != in_y->arg.xpr->typ.dim->hi )
      {
        p_error( GENERIC,"1st and 2nd parameters must be of the same size");
      }
    

    /* Set the links in the linked list */
    in_x->next = in_y;

    /* fill up the expression with the results */
    term->typ = in_x->arg.xpr->typ;
    term->value.vals.func->args = in_x;

    switch (term->typ.base_typ)
      {
	case ST_FLOAT:
          term->value.vals.func->proc_no = F_LINEAR_REGRESSION_F;
          break;                             
	case ST_DOUBLE:                      
          term->value.vals.func->proc_no = F_LINEAR_REGRESSION_D;
          break;                             
	case ST_INTEGER:                     
          term->value.vals.func->proc_no = F_LINEAR_REGRESSION_I;
          break;
	default:
          break;
      }

}





/*-h- VOID p_average_every_n (BOOL func, STMT *s)
 *********************************************************************************
 *
 *      STMT        *s          - statement to fill up with the call
 *
 *********************************************************************************
 */

VOID p_average_every_n (BOOL func, STMT *s)
{
  ARG_LIST        *in;
  ARG_LIST        *out;
  ARG_LIST        *avg_length;
  
  /* make sure this is a function */
  if ( func )
    {
      p_error_str(NOT_A_FUNCTION, "average_every_n");  
    }

  /* get the input array x and y */
  out        = need_expr_arg(std_num_array_typ, DEFAULT_TC);    
  need (O_COMMA);
  in         = need_expr_arg(std_num_array_typ, DEFAULT_TC);    
  need (O_COMMA);
  avg_length = need_expr_arg(integer_typ,       DEFAULT_TC);
  need (O_RPAREN);

  /* size of the input array must be divisible by the avg_length */
  if ( (in->arg.xpr->typ.dim->hi) % (avg_length->arg.xpr->value.vals.val) )
    {
      p_error( GENERIC, "array size of the 2nd parameter must be divisible by the 3rd parameter");
    }
  
  /* output array size should be equal to (input array size) / (avg_length) */
  if ( ( (in->arg.xpr->typ.dim->hi) / (avg_length->arg.xpr->value.vals.val) ) != ( out->arg.xpr->typ.dim->hi ) )
    {
      p_error( GENERIC, "array size of the 1st parameter is incorrect" );
    }

  
  /* Set the links in the linked list */
  avg_length->next = in;
  in->next         = out;
  
  /* fill up the statement definition */
  s->s_type = PROC_CALL;
  s->typ.proc.typ.base_typ = 0;
  s->typ.proc.args = avg_length;

  switch ( in->arg.xpr->typ.base_typ )
    {
    case ST_FLOAT:
      {
        switch ( out->arg.xpr->typ.base_typ )
          {
          case ST_FLOAT:
            s->typ.proc.proc_no = F_AVERAGE_EVERY_N_FF;
            break;
          case ST_DOUBLE:
            s->typ.proc.proc_no = F_AVERAGE_EVERY_N_DF;
            break;
          case ST_INTEGER:
            s->typ.proc.proc_no = F_AVERAGE_EVERY_N_IF;
            break;
          }
      }
      break;
    case ST_DOUBLE:
      {
        switch ( out->arg.xpr->typ.base_typ )
          {
          case ST_FLOAT:
            s->typ.proc.proc_no = F_AVERAGE_EVERY_N_FD;
            break;
          case ST_DOUBLE:
            s->typ.proc.proc_no = F_AVERAGE_EVERY_N_DD;
            break;
          case ST_INTEGER:
            s->typ.proc.proc_no = F_AVERAGE_EVERY_N_ID;
            break;
          }
      }
      break;
    case ST_INTEGER:
      {
        switch ( out->arg.xpr->typ.base_typ )
          {
          case ST_FLOAT:
            s->typ.proc.proc_no = F_AVERAGE_EVERY_N_FI;
            break;
          case ST_DOUBLE:
            s->typ.proc.proc_no = F_AVERAGE_EVERY_N_DI;
            break;
          case ST_INTEGER:
            s->typ.proc.proc_no = F_AVERAGE_EVERY_N_II;
            break;
          }
      }
      break;
    default:
      break;

    }
  
}




/*-h- VOID p_running_average (BOOL func, STMT *s)
 *********************************************************************************
 *
 *      STMT        *s          - statement to fill up with the call
 *
 *********************************************************************************
 */

VOID p_running_average (BOOL func, STMT *s)
{
  ARG_LIST        *out;
  ARG_LIST        *in;
  ARG_LIST        *avg_length;
  
  
  /* make sure this is a function */
  if ( func )
    {
      p_error_str(NOT_A_FUNCTION, "running_average");  
    }

  /* get the input array x and y */
  out        = need_expr_arg(std_num_array_typ, DEFAULT_TC);    
  need (O_COMMA);
  in         = need_expr_arg(std_num_array_typ, DEFAULT_TC);    
  need (O_COMMA);
  avg_length = need_expr_arg(integer_typ,       DEFAULT_TC);
  need (O_RPAREN);

  /* check the array sizes */
  if ( ( in->arg.xpr->typ.dim->hi ) != ( out->arg.xpr->typ.dim->hi ) )
    {
      p_error( GENERIC, "1st and 2nd parameters should be arrays of the same size" );
    }
  
  /* Set the links in the linked list */
  avg_length->next = in;
  in->next         = out;
  
  /* fill up the statement definition */
  s->s_type = PROC_CALL;
  s->typ.proc.typ.base_typ = 0;
  s->typ.proc.args = avg_length;

  switch ( in->arg.xpr->typ.base_typ )
    {
    case ST_FLOAT:
      {
        switch ( out->arg.xpr->typ.base_typ )
          {
          case ST_FLOAT:
            s->typ.proc.proc_no = F_RUNNING_AVERAGE_FF;
            break;
          case ST_DOUBLE:
            s->typ.proc.proc_no = F_RUNNING_AVERAGE_DF;
            break;
          case ST_INTEGER:
            s->typ.proc.proc_no = F_RUNNING_AVERAGE_IF;
            break;
          }
      }
      break;
    case ST_DOUBLE:
      {
        switch ( out->arg.xpr->typ.base_typ )
          {
          case ST_FLOAT:
            s->typ.proc.proc_no = F_RUNNING_AVERAGE_FD;
            break;
          case ST_DOUBLE:
            s->typ.proc.proc_no = F_RUNNING_AVERAGE_DD;
            break;
          case ST_INTEGER:
            s->typ.proc.proc_no = F_RUNNING_AVERAGE_ID;
            break;
          }
      }
      break;
    case ST_INTEGER:
      {
        switch ( out->arg.xpr->typ.base_typ )
          {
          case ST_FLOAT:
            s->typ.proc.proc_no = F_RUNNING_AVERAGE_FI;
            break;
          case ST_DOUBLE:
            s->typ.proc.proc_no = F_RUNNING_AVERAGE_DI;
            break;
          case ST_INTEGER:
            s->typ.proc.proc_no = F_RUNNING_AVERAGE_II;
            break;
          }
      }
      break;
    default:
      break;

    }
  
}


/*-h- VOID cadence_abs (BOOL func, E_TERM *term)
 *********************************************************************************
 *
 *      STMT        *s          - statement to fill up with the call
 *
 *********************************************************************************
 */

VOID cadence_abs (BOOL func, E_TERM *term)
{
  ARG_LIST        *in;

  LEX_VAL         t;
  COUNT           pos;
  E_TERM          *e;
  
  /* make sure this is a function */
  if ( ! func )
    {
      p_error_str(NOT_A_PROCEDURE, "abs");  
    }
  
  /* remember where the argument started */
  t   = get_tok();
  pos = curval.pos;
  back_tok (t);
  
  /* get the input for abs() */
  /* valid input : float, double, int, float array, double array, int array */
  in = need_expr_arg(abs_input_typ, SCALAR + ANY_ARRAY);    
  e  = in->arg.xpr;
  need (O_RPAREN);
  
  /* if constant reduce the term here at compile time*/
  if ( L_ICON == e->e_type )
    {
      reduce_int_term ( term, L_ICON, abs((int)dbl(e)) );
      return;
    }
  else if ( L_FCON == e->e_type )
    {
      reduce_real_term ( term, L_FCON, fabs(dbl(e)) );
      return;
    }

  /* fill up the expression with the results */
  term->typ = e->typ;
  term->value.vals.func->args = in;
  
  if ( e->typ.dim )
    {
      /* handle arrays here */
      switch ( e->typ.base_typ )
        {
        case ST_FLOAT:    term->value.vals.func->proc_no = F_ABS_ARRAY_F;   break;
        case ST_DOUBLE:   term->value.vals.func->proc_no = F_ABS_ARRAY_D;   break;
        case ST_SHORT:    term->value.vals.func->proc_no = F_ABS_ARRAY_S;   break;
        case ST_INTEGER:  term->value.vals.func->proc_no = F_ABS_ARRAY_I;   break;
        default:   break;   // should never end up here
        }
    }
  else
    {
      /* handle scalars here */
      switch ( e->typ.base_typ )
        {
        case ST_FLOAT:    term->value.vals.func->proc_no = F_ABS_FLOAT;     break;
        case ST_DOUBLE:   term->value.vals.func->proc_no = F_ABS_DOUBLE;    break;
        case ST_SHORT:    term->value.vals.func->proc_no = F_ABS_SHORT;     break;
        case ST_INTEGER:  term->value.vals.func->proc_no = F_ABS_INTEGER;   break;
        default:   break;   // should never end up here
        }
    }

  return;
  
}

/*-h- VOID cadence_acs (BOOL func, E_TERM *term)
 *********************************************************************************
 *
 *
 *********************************************************************************
 */

VOID cadence_acs (BOOL func, E_TERM *term)
{
  ARG_LIST        *in;

  LEX_VAL         t;
  COUNT           pos;
  E_TERM          *e;
  
  /* make sure this is a function */
  if ( ! func )
    {
      p_error_str(NOT_A_PROCEDURE, "acs");  
    }
  
  /* remember where the argument started */
  t   = get_tok();
  pos = curval.pos;
  back_tok (t);
  
  /* get the input for abs() */
  /* valid input : float, double, int, float array, double array, int array */
  in = need_expr_arg(real_array_typ, SCALAR + ANY_ARRAY);    
  e  = in->arg.xpr;
  need (O_RPAREN);
  
  /* if constant reduce the term here at compile time*/
  if ( L_FCON == e->e_type )
    {
      errno = 0;
      reduce_real_term ( term, L_FCON, acos(dbl(e)) );
      if ( errno )
        {
          errno = 0;
          p_error_pos (BAD_BIF_VAL, e->ch_pos, "acs");
        }
      return;                               
    }                                       

  /* fill up the expression with the results */
  term->typ = e->typ;
  term->value.vals.func->args = in;
  
  if ( e->typ.dim )
    {
      /* handle arrays here */
      switch ( e->typ.base_typ )
        {
        case ST_FLOAT:    term->value.vals.func->proc_no = F_ACS_ARRAY_F;   break;
        case ST_DOUBLE:   term->value.vals.func->proc_no = F_ACS_ARRAY_D;   break;
        default:   break;   // should never end up here
        }
    }
  else
    {
      /* handle scalars here */
      switch ( e->typ.base_typ )
        {
        case ST_FLOAT:    term->value.vals.func->proc_no = F_ACS_FLOAT;     break;
        case ST_DOUBLE:   term->value.vals.func->proc_no = F_ACS_DOUBLE;    break;
        default:   break;   // should never end up here
        }
    }
  
  return;
  
}




/*-h- VOID cadence_asn (BOOL func, E_TERM *term)
 *********************************************************************************
 *
 *
 *********************************************************************************
 */

VOID cadence_asn (BOOL func, E_TERM *term)
{
  ARG_LIST        *in;

  LEX_VAL         t;
  COUNT           pos;
  E_TERM          *e;
  
  /* make sure this is a function */
  if ( ! func )
    {
      p_error_str(NOT_A_PROCEDURE, "asn");  
    }
  
  /* remember where the argument started */
  t   = get_tok();
  pos = curval.pos;
  back_tok (t);
  
  /* get the input for asn() */
  /* valid input : float, double, int, float array, double array, int array */
  in = need_expr_arg(real_array_typ, SCALAR + ANY_ARRAY);    
  e  = in->arg.xpr;
  need (O_RPAREN);
  
  /* if constant reduce the term here at compile time*/
  if ( L_FCON == e->e_type )
    {
      errno = 0;
      reduce_real_term ( term, L_FCON, asin( dbl(e)) );
      if ( errno )
        {
          errno = 0;
          p_error_pos (BAD_BIF_VAL, e->ch_pos, "asn");
        }
      return;
    }

  /* fill up the expression with the results */
  term->typ = e->typ;
  term->value.vals.func->args = in;
  
  if ( e->typ.dim )
    {
      /* handle arrays here */
      switch ( e->typ.base_typ )
        {
        case ST_FLOAT:    term->value.vals.func->proc_no = F_ASN_ARRAY_F;   break;
        case ST_DOUBLE:   term->value.vals.func->proc_no = F_ASN_ARRAY_D;   break;
        default:   break;   // should never end up here
        }
    }
  else
    {
      /* handle scalars here */
      switch ( e->typ.base_typ )
        {
        case ST_FLOAT:    term->value.vals.func->proc_no = F_ASN_FLOAT;     break;
        case ST_DOUBLE:   term->value.vals.func->proc_no = F_ASN_DOUBLE;    break;
        default:   break;   // should never end up here
        }
    }

  return;
  
}




/*-h- VOID cadence_atn (BOOL func, E_TERM *term)
 *********************************************************************************
 *
 *
 *********************************************************************************
 */

VOID cadence_atn (BOOL func, E_TERM *term)
{
  ARG_LIST        *in;

  LEX_VAL         t;
  COUNT           pos;
  E_TERM          *e;
  
  /* make sure this is a function */
  if ( ! func )
    {
      p_error_str(NOT_A_PROCEDURE, "atn");  
    }
  
  /* remember where the argument started */
  t   = get_tok();
  pos = curval.pos;
  back_tok (t);
  
  /* get the input for atn() */
  /* valid input : float, double, int, float array, double array, int array */
  in = need_expr_arg(real_array_typ, SCALAR + ANY_ARRAY);    
  e  = in->arg.xpr;
  need (O_RPAREN);
  
  /* if constant reduce the term here at compile time*/
  if ( L_FCON == e->e_type )
    {
      errno = 0;
      reduce_real_term ( term, L_FCON, atan(dbl(e)) );
      if ( errno )
        {
          errno = 0;
          p_error_pos (BAD_BIF_VAL, e->ch_pos, "atn");
        }
      return;
    }

  /* fill up the expression with the results */
  term->typ = e->typ;
  term->value.vals.func->args = in;
  
  if ( e->typ.dim )
    {
      /* handle arrays here */
      switch ( e->typ.base_typ )
        {
        case ST_FLOAT:    term->value.vals.func->proc_no = F_ATN_ARRAY_F;   break;
        case ST_DOUBLE:   term->value.vals.func->proc_no = F_ATN_ARRAY_D;   break;
        default:   break;   // should never end up here
        }
    }
  else
    {
      /* handle scalars here */
      switch ( e->typ.base_typ )
        {
        case ST_FLOAT:    term->value.vals.func->proc_no = F_ATN_FLOAT;     break;
        case ST_DOUBLE:   term->value.vals.func->proc_no = F_ATN_DOUBLE;    break;
        default:   break;   // should never end up here
        }
    }
  

  return;
}



/*-h- VOID cadence_atn2 (BOOL func, E_TERM *term)
 *********************************************************************************
 *
 *
 *********************************************************************************
 */

VOID cadence_atn2 (BOOL func, E_TERM *term)
{
  ARG_LIST        *in1, *in2;

  LEX_VAL         t;
  COUNT           pos;
  E_TERM          *e1, *e2;
  
  /* make sure this is a function */
  if ( ! func )
    {
      p_error_str(NOT_A_PROCEDURE, "atn2");  
    }
  
  /* remember where the argument started */
  t   = get_tok();
  pos = curval.pos;
  back_tok (t);
  
  /* get the input for atn2() */
  /* valid input : float, double, float array, double array */
  in1 = need_expr_arg(real_array_typ, SCALAR + ANY_ARRAY);    
  e1  = in1->arg.xpr;

  need (O_COMMA);

  in2 = need_expr_arg(real_array_typ, SCALAR + ANY_ARRAY);    
  e2  = in2->arg.xpr;

  need (O_RPAREN);

  /* if constant reduce the term here at compile time*/
  if ( ( L_FCON == e1->e_type ) && ( L_FCON == e2->e_type ) )
    {
      errno = 0;
      reduce_real_term ( term, L_FCON, atan2(dbl(e1), dbl(e2)) );
      if ( errno )
        {
          errno = 0;
          p_error_pos (BAD_BIF_VAL, e1->ch_pos, "atn2");
        }
      return;
    }

  /* fill up the expression with the results */
  in1->next = in2;
  term->typ = e1->typ;
  term->value.vals.func->args = in1;
  
  if ( e1->typ.dim )
    {

      /* check the array sizes */
      if ( ( in1->arg.xpr->typ.dim->hi ) != ( in2->arg.xpr->typ.dim->hi ) )
        {
          p_error( GENERIC, "1st and 2nd parameters should be arrays of the same size" );
        }
      
      /* making sure argument types match */
      if(in1->arg.xpr->typ.base_typ != in2->arg.xpr->typ.base_typ)
        {
          p_error( GENERIC,"First and second parameters must be of the same type");
        }

  
      /* handle arrays here */
      switch ( e1->typ.base_typ )
        {
        case ST_FLOAT:    term->value.vals.func->proc_no = F_ATN2_ARRAY_F;   break;
        case ST_DOUBLE:   term->value.vals.func->proc_no = F_ATN2_ARRAY_D;   break;
        default:   break;   // should never end up here
        }
    }
  else
    {
      /* handle scalars here */
      switch ( e1->typ.base_typ )
        {
        case ST_FLOAT:    term->value.vals.func->proc_no = F_ATN2_FLOAT;     break;
        case ST_DOUBLE:   term->value.vals.func->proc_no = F_ATN2_DOUBLE;    break;
        default:   break;   // should never end up here
        }
    }
  

  return;
}



/*-h- VOID cadence_cos (BOOL func, E_TERM *term)
 *********************************************************************************
 *
 *
 *********************************************************************************
 */

VOID cadence_cos (BOOL func, E_TERM *term)
{
  ARG_LIST        *in;

  LEX_VAL         t;
  COUNT           pos;
  E_TERM          *e;
  
  /* make sure this is a function */
  if ( ! func )
    {
      p_error_str(NOT_A_PROCEDURE, "cos");  
    }
  
  /* remember where the argument started */
  t   = get_tok();
  pos = curval.pos;
  back_tok (t);
  
  /* get the input for abs() */
  /* valid input : float, double, int, float array, double array, int array */
  in = need_expr_arg(real_array_typ, SCALAR + ANY_ARRAY);    
  e  = in->arg.xpr;
  need (O_RPAREN);
  
  /* if constant reduce the term here at compile time*/
  if ( L_FCON == e->e_type )
    {
      errno = 0;
      reduce_real_term ( term, L_FCON, cos(dbl(e)) );
      if ( errno )
        {
          errno = 0;
          p_error_pos (BAD_BIF_VAL, e->ch_pos, "cos");
        }
      return;
    }

  /* fill up the expression with the results */
  term->typ = e->typ;
  term->value.vals.func->args = in;
  
  if ( e->typ.dim )
    {
      /* handle arrays here */
      switch ( e->typ.base_typ )
        {
        case ST_FLOAT:    term->value.vals.func->proc_no = F_COS_ARRAY_F;   break;
        case ST_DOUBLE:   term->value.vals.func->proc_no = F_COS_ARRAY_D;   break;
        default:   break;   // should never end up here
        }
    }
  else
    {
      /* handle scalars here */
      switch ( e->typ.base_typ )
        {
        case ST_FLOAT:    term->value.vals.func->proc_no = F_COS_FLOAT;     break;
        case ST_DOUBLE:   term->value.vals.func->proc_no = F_COS_DOUBLE;    break;
        default:   break;   // should never end up here
        }
    }
  
  return;
}






/*-h- VOID cadence_deg (BOOL func, E_TERM *term)
 *********************************************************************************
 *
 *
 *********************************************************************************
 */

VOID cadence_deg (BOOL func, E_TERM *term)
{
  ARG_LIST        *in;

  LEX_VAL         t;
  COUNT           pos;
  E_TERM          *e;
  
  /* make sure this is a function */
  if ( ! func )
    {
      p_error_str(NOT_A_PROCEDURE, "deg");  
    }
  
  /* remember where the argument started */
  t   = get_tok();
  pos = curval.pos;
  back_tok (t);
  
  /* get the input for abs() */
  /* valid input : float, double, int, float array, double array, int array */
  in = need_expr_arg(real_array_typ, SCALAR + ANY_ARRAY);    
  e  = in->arg.xpr;
  need (O_RPAREN);
  
  /* if constant reduce the term here at compile time*/
  if ( L_FCON == e->e_type )
    {
      reduce_real_term ( term, L_FCON, ( dbl(e) * RAD_TO_DEG ) );
      return;
    }

  /* fill up the expression with the results */
  term->typ = e->typ;
  term->value.vals.func->args = in;
  
  if ( e->typ.dim )
    {
      /* handle arrays here */
      switch ( e->typ.base_typ )
        {
        case ST_FLOAT:    term->value.vals.func->proc_no = F_DEG_ARRAY_F;   break;
        case ST_DOUBLE:   term->value.vals.func->proc_no = F_DEG_ARRAY_D;   break;
        default:   break;   // should never end up here
        }
    }
  else
    {
      /* handle scalars here */
      switch ( e->typ.base_typ )
        {
        case ST_FLOAT:    term->value.vals.func->proc_no = F_DEG_FLOAT;     break;
        case ST_DOUBLE:   term->value.vals.func->proc_no = F_DEG_DOUBLE;    break;
        default:   break;   // should never end up here
        }
    }
  
  return;
}



/*-h- VOID cadence_exp (BOOL func, E_TERM *term)
 *********************************************************************************
 *
 *
 *********************************************************************************
 */

VOID cadence_exp (BOOL func, E_TERM *term)
{
  ARG_LIST        *in;

  LEX_VAL         t;
  COUNT           pos;
  E_TERM          *e;
  
  /* make sure this is a function */
  if ( ! func )
    {
      p_error_str(NOT_A_PROCEDURE, "exp");  
    }
  
  /* remember where the argument started */
  t   = get_tok();
  pos = curval.pos;
  back_tok (t);
  
  /* valid input : float, double, float array, double array */
  in = need_expr_arg(real_array_typ, SCALAR + ANY_ARRAY);    
  e  = in->arg.xpr;
  need (O_RPAREN);
  
  /* if constant reduce the term here at compile time*/
  if ( L_FCON == e->e_type )
    {
      errno = 0;
      reduce_real_term ( term, L_FCON, exp ( dbl(e) ) );
      if (errno)
        {
          errno = 0;
          p_error_pos (BAD_BIF_VAL, e->ch_pos, "exp");
        }
      return;
    }

  /* fill up the expression with the results */
  term->typ = e->typ;
  term->value.vals.func->args = in;
  
  if ( e->typ.dim )
    {
      /* handle arrays here */
      switch ( e->typ.base_typ )
        {
        case ST_FLOAT:    term->value.vals.func->proc_no = F_EXP_ARRAY_F;   break;
        case ST_DOUBLE:   term->value.vals.func->proc_no = F_EXP_ARRAY_D;   break;
        default:   break;   // should never end up here
        }
    }
  else
    {
      /* handle scalars here */
      switch ( e->typ.base_typ )
        {
        case ST_FLOAT:    term->value.vals.func->proc_no = F_EXP_FLOAT;     break;
        case ST_DOUBLE:   term->value.vals.func->proc_no = F_EXP_DOUBLE;    break;
        default:   break;   // should never end up here
        }
    }
  
  return;
}




/*-h- VOID cadence_ln (BOOL func, E_TERM *term)
 *********************************************************************************
 *
 *
 *********************************************************************************
 */

VOID cadence_ln (BOOL func, E_TERM *term)
{
  ARG_LIST        *in;

  LEX_VAL         t;
  COUNT           pos;
  E_TERM          *e;
  
  /* make sure this is a function */
  if ( ! func )
    {
      p_error_str(NOT_A_PROCEDURE, "ln");  
    }
  
  /* remember where the argument started */
  t   = get_tok();
  pos = curval.pos;
  back_tok (t);
  
  /* valid input : float, double, float array, double array */
  in = need_expr_arg(real_array_typ, SCALAR + ANY_ARRAY);    
  e  = in->arg.xpr;
  need (O_RPAREN);
  
  /* if constant reduce the term here at compile time*/
  if ( L_FCON == e->e_type )
    {
      errno = 0;
      reduce_real_term ( term, L_FCON, ( log10 (dbl(e)) * FACTOR ) );
      if (errno)
        {
          errno = 0;
          p_error_pos (BAD_BIF_VAL, e->ch_pos, "ln");
        }
      return;
    }

  /* fill up the expression with the results */
  term->typ = e->typ;
  term->value.vals.func->args = in;
  
  if ( e->typ.dim )
    {
      /* handle arrays here */
      switch ( e->typ.base_typ )
        {
        case ST_FLOAT:    term->value.vals.func->proc_no = F_LN_ARRAY_F;   break;
        case ST_DOUBLE:   term->value.vals.func->proc_no = F_LN_ARRAY_D;   break;
        default:   break;   // should never end up here
        }
    }
  else
    {
      /* handle scalars here */
      switch ( e->typ.base_typ )
        {
        case ST_FLOAT:    term->value.vals.func->proc_no = F_LN_FLOAT;     break;
        case ST_DOUBLE:   term->value.vals.func->proc_no = F_LN_DOUBLE;    break;
        default:   break;   // should never end up here
        }
    }
  
  return;
}




VOID cadence_log (BOOL func, E_TERM *term)
{
  ARG_LIST        *in;

  LEX_VAL         t;
  COUNT           pos;
  E_TERM          *e;
  
  /* make sure this is a function */
  if ( ! func )
    {
      p_error_str(NOT_A_PROCEDURE, "log");  
    }
  
  /* remember where the argument started */
  t   = get_tok();
  pos = curval.pos;
  back_tok (t);
  
  /* valid input : float, double, float array, double array */
  in = need_expr_arg(real_array_typ, SCALAR + ANY_ARRAY);    
  e  = in->arg.xpr;
  need (O_RPAREN);
  
  /* if constant reduce the term here at compile time*/
  if ( L_FCON == e->e_type )
    {
      errno = 0;
      reduce_real_term ( term, L_FCON, ( log10 (dbl(e)) ) );
      if (errno)
        {
          errno = 0;
          p_error_pos (BAD_BIF_VAL, e->ch_pos, "log");
        }
      return;
    }

  /* fill up the expression with the results */
  term->typ = e->typ;
  term->value.vals.func->args = in;
  
  if ( e->typ.dim )
    {
      /* handle arrays here */
      switch ( e->typ.base_typ )
        {
        case ST_FLOAT:    term->value.vals.func->proc_no = F_LOG_ARRAY_F;   break;
        case ST_DOUBLE:   term->value.vals.func->proc_no = F_LOG_ARRAY_D;   break;
        default:   break;   // should never end up here
        }
    }
  else
    {
      /* handle scalars here */
      switch ( e->typ.base_typ )
        {
        case ST_FLOAT:    term->value.vals.func->proc_no = F_LOG_FLOAT;     break;
        case ST_DOUBLE:   term->value.vals.func->proc_no = F_LOG_DOUBLE;    break;
        default:   break;   // should never end up here
        }
    }
  
  return;
}

EXPORT TDEF max_arg_typ = { ST_SET + ST_LIST + ST_NUMERIC, &dim1_anysize, NULL };

VOID cadence_max (BOOL func, E_TERM *term)
{
  ARG_LIST        *in;

  LEX_VAL         t;
  COUNT           pos;
  E_TERM          *e;
  
  /* make sure this is a function */
  if ( ! func )
    {
      p_error_str(NOT_A_PROCEDURE, "max");  
    }
  
  /* remember where the argument started */
  t   = get_tok();
  pos = curval.pos;
  back_tok (t);
  
  /* valid input : short array, integer array, word array, lword array, float array, double array */
  in = need_expr_arg(max_arg_typ, SCALAR + ANY_ARRAY);    
  e  = in->arg.xpr;
  need (O_RPAREN);

  /* if not set/list, must be an array */
  if ( (ST_LIST != e->typ.base_typ) && (ST_SET != e->typ.base_typ) && (!e->typ.dim) )
    {
      p_error( GENERIC, "argument must be a set, a list or an array" );
    }

  /* fill up the expression with the results */
  term->typ = e->typ;
  switch(e->typ.base_typ)
    {
    case ST_LIST:      // returns an integer when list or set is passed in - fall thru to ST_SET is intentional
    case ST_SET:      term->typ.base_typ = ST_INTEGER;  break;
    case ST_SHORT:    term->typ.base_typ = ST_SHORT;    break;
    case ST_INTEGER:  term->typ.base_typ = ST_INTEGER;  break;
    case ST_WORD:     term->typ.base_typ = ST_WORD;     break;
    case ST_LWORD:    term->typ.base_typ = ST_LWORD;    break;
    case ST_FLOAT:    term->typ.base_typ = ST_FLOAT;    break;
    case ST_DOUBLE:   term->typ.base_typ = ST_DOUBLE;   break;
    default:
      break;
    }
  term->typ.dim               = NULL;
  term->value.vals.lval.typ   = term->typ;
  term->value.vals.func->args = in;

  if ( e->typ.dim )
    {
      /* handle arrays here */
      switch ( e->typ.base_typ )
        {
        case ST_SHORT:    term->value.vals.func->proc_no = F_MAX_ARRAY_SHORT;    break;
        case ST_INTEGER:  term->value.vals.func->proc_no = F_MAX_ARRAY_INTEGER;  break;
        case ST_WORD:     term->value.vals.func->proc_no = F_MAX_ARRAY_WORD;     break;
        case ST_LWORD:    term->value.vals.func->proc_no = F_MAX_ARRAY_LWORD;    break;
        case ST_FLOAT:    term->value.vals.func->proc_no = F_MAX_ARRAY_FLOAT;    break;
        case ST_DOUBLE:   term->value.vals.func->proc_no = F_MAX_ARRAY_DOUBLE;   break;
        default:   break;   // should never end up here
        }
    }
  else
    {
      /* handle scalars here */
      switch ( e->typ.base_typ )
        {
        case ST_SET:   term->value.vals.func->proc_no = F_MAX_SET;    break;
        case ST_LIST:  term->value.vals.func->proc_no = F_MAX_LIST;   break;
        default:   break;   // should never end up here
        }
    }
  
  return;
}



EXPORT TDEF min_arg_typ = { ST_SET + ST_LIST + ST_NUMERIC, &dim1_anysize, NULL };

VOID cadence_min (BOOL func, E_TERM *term)
{
  ARG_LIST        *in;

  LEX_VAL         t;
  COUNT           pos;
  E_TERM          *e;
  
  /* make sure this is a function */
  if ( ! func )
    {
      p_error_str(NOT_A_PROCEDURE, "min");  
    }
  
  /* remember where the argument started */
  t   = get_tok();
  pos = curval.pos;
  back_tok (t);
  
  /* valid input : short array, integer array, word array, lword array, float array, double array */
  in = need_expr_arg(min_arg_typ, SCALAR + ANY_ARRAY);    
  e  = in->arg.xpr;
  need (O_RPAREN);

  /* if not set/list, must be an array */
  if ( (ST_LIST != e->typ.base_typ) && (ST_SET != e->typ.base_typ) && (!e->typ.dim) )
    {
      p_error( GENERIC, "argument must be a set, a list or an array" );
    }

  /* fill up the expression with the results */
  term->typ = e->typ;
  switch(e->typ.base_typ)
    {
    case ST_LIST:      // returns an integer when list or set is passed in - fall thru to ST_SET is intentional
    case ST_SET:      term->typ.base_typ = ST_INTEGER;  break;
    case ST_SHORT:    term->typ.base_typ = ST_SHORT;    break;
    case ST_INTEGER:  term->typ.base_typ = ST_INTEGER;  break;
    case ST_WORD:     term->typ.base_typ = ST_WORD;     break;
    case ST_LWORD:    term->typ.base_typ = ST_LWORD;    break;
    case ST_FLOAT:    term->typ.base_typ = ST_FLOAT;    break;
    case ST_DOUBLE:   term->typ.base_typ = ST_DOUBLE;   break;
    default:
      break;
    }
  term->typ.dim               = NULL;
  term->value.vals.lval.typ   = term->typ;
  term->value.vals.func->args = in;

  if ( e->typ.dim )
    {
      /* handle arrays here */
      switch ( e->typ.base_typ )
        {
        case ST_SHORT:    term->value.vals.func->proc_no = F_MIN_ARRAY_SHORT;    break;
        case ST_INTEGER:  term->value.vals.func->proc_no = F_MIN_ARRAY_INTEGER;  break;
        case ST_WORD:     term->value.vals.func->proc_no = F_MIN_ARRAY_WORD;     break;
        case ST_LWORD:    term->value.vals.func->proc_no = F_MIN_ARRAY_LWORD;    break;
        case ST_FLOAT:    term->value.vals.func->proc_no = F_MIN_ARRAY_FLOAT;    break;
        case ST_DOUBLE:   term->value.vals.func->proc_no = F_MIN_ARRAY_DOUBLE;   break;
        default:   break;   // should never end up here
        }
    }
  else
    {
      /* handle scalars here */
      switch ( e->typ.base_typ )
        {
        case ST_SET:   term->value.vals.func->proc_no = F_MIN_SET;    break;
        case ST_LIST:  term->value.vals.func->proc_no = F_MIN_LIST;   break;
        default:   break;   // should never end up here
        }
    }
  
  return;
}





/*-h- VOID cadence_rad (BOOL func, E_TERM *term)
 *********************************************************************************
 *
 *
 *********************************************************************************
 */

VOID cadence_rad (BOOL func, E_TERM *term)
{
  ARG_LIST        *in;

  LEX_VAL         t;
  COUNT           pos;
  E_TERM          *e;
  
  /* make sure this is a function */
  if ( ! func )
    {
      p_error_str(NOT_A_PROCEDURE, "rad");  
    }
  
  /* remember where the argument started */
  t   = get_tok();
  pos = curval.pos;
  back_tok (t);
  
  /* get the input for abs() */
  /* valid input : float, double, int, float array, double array, int array */
  in = need_expr_arg(real_array_typ, SCALAR + ANY_ARRAY);    
  e  = in->arg.xpr;
  need (O_RPAREN);
  
  /* if constant reduce the term here at compile time*/
  if ( L_FCON == e->e_type )
    {
      reduce_real_term ( term, L_FCON, ( dbl(e) * DEG_TO_RAD ) );
      return;
    }

  /* fill up the expression with the results */
  term->typ = e->typ;
  term->value.vals.func->args = in;
  
  if ( e->typ.dim )
    {
      /* handle arrays here */
      switch ( e->typ.base_typ )
        {
        case ST_FLOAT:    term->value.vals.func->proc_no = F_RAD_ARRAY_F;   break;
        case ST_DOUBLE:   term->value.vals.func->proc_no = F_RAD_ARRAY_D;   break;
        default:   break;   // should never end up here
        }
    }
  else
    {
      /* handle scalars here */
      switch ( e->typ.base_typ )
        {
        case ST_FLOAT:    term->value.vals.func->proc_no = F_RAD_FLOAT;     break;
        case ST_DOUBLE:   term->value.vals.func->proc_no = F_RAD_DOUBLE;    break;
        default:   break;   // should never end up here
        }
    }
  
  return;
}




PRIVATE DIM_LIST    sgn_input_dim = dim1_anysize;   // or is it dimx_anysize ?
PRIVATE TDEF        sgn_input_typ = { ST_SHORT + ST_INTEGER + ST_FLOAT + ST_DOUBLE, &abs_input_dim, NULL };  

/*-h- VOID cadence_sgn (BOOL func, E_TERM *term)
 *********************************************************************************
 *
 *      STMT        *s          - statement to fill up with the call
 *
 *********************************************************************************
 */

VOID cadence_sgn (BOOL func, E_TERM *term)
{
  ARG_LIST        *in;

  LEX_VAL         t;
  COUNT           pos;
  E_TERM          *e;
  COUNT           result;
  
  /* make sure this is a function */
  if ( ! func )
    {
      p_error_str(NOT_A_PROCEDURE, "sgn");  
    }
  
  /* remember where the argument started */
  t   = get_tok();
  pos = curval.pos;
  back_tok (t);
  
  /* get the input for sgn() */
  /* valid input : float, double, short, int, float array, double array, short array, int array */
  in = need_expr_arg(abs_input_typ, SCALAR + ANY_ARRAY);    
  e  = in->arg.xpr;
  need (O_RPAREN);
  
  /* if constant reduce the term here at compile time*/
  if ( ( L_FCON == e->e_type ) || ( L_ICON == e->e_type ) )
    {
      if ( 0.0 == dbl(e) )
        {
          result = 0;
        }
      else
        {
          result = (dbl(e)>0.0) ? 1 : -1;
        }
      reduce_int_term ( term, L_ICON, (INT)result );
      return;
    }

  /* fill up the expression with the results */
  term->typ = e->typ;
  term->typ.base_typ = ST_INTEGER;         /* sgn returns the results as integer */
  term->value.vals.func->args = in;
  
  if ( e->typ.dim )
    {
      /* handle arrays here */
      switch ( e->typ.base_typ )
        {
        case ST_FLOAT:    term->value.vals.func->proc_no = F_SGN_ARRAY_F;   break;
        case ST_DOUBLE:   term->value.vals.func->proc_no = F_SGN_ARRAY_D;   break;
        case ST_SHORT:    term->value.vals.func->proc_no = F_SGN_ARRAY_S;   break;
        case ST_INTEGER:  term->value.vals.func->proc_no = F_SGN_ARRAY_I;   break;
        default:   break;   // should never end up here
        }
    }
  else
    {
      /* handle scalars here */
      switch ( e->typ.base_typ )
        {
        case ST_FLOAT:    term->value.vals.func->proc_no = F_SGN_FLOAT;           break;
        case ST_DOUBLE:   term->value.vals.func->proc_no = F_SGN_DOUBLE;          break;
        case ST_SHORT:    term->value.vals.func->proc_no = F_SGN_SHORT_TO_INT;    break;
        case ST_INTEGER:  term->value.vals.func->proc_no = F_SGN_INTEGER;         break;
        default:   break;   // should never end up here
        }
    }

  return;
  
}




/*-h- VOID cadence_sin (BOOL func, E_TERM *term)
 *********************************************************************************
 *
 *
 *********************************************************************************
 */

VOID cadence_sin (BOOL func, E_TERM *term)
{
  ARG_LIST        *in;

  LEX_VAL         t;
  COUNT           pos;
  E_TERM          *e;
  
  /* make sure this is a function */
  if ( ! func )
    {
      p_error_str(NOT_A_PROCEDURE, "sin");  
    }
  
  /* remember where the argument started */
  t   = get_tok();
  pos = curval.pos;
  back_tok (t);
  
  /* get the input for sin() */
  /* valid input : float, double, int, float array, double array, int array */
  in = need_expr_arg(real_array_typ, SCALAR + ANY_ARRAY);    
  e  = in->arg.xpr;
  need (O_RPAREN);
  
  /* if constant reduce the term here at compile time*/
  if ( L_FCON == e->e_type )
    {
      errno = 0;
      reduce_real_term ( term, L_FCON, sin(dbl(e)) );
      if ( errno )
        {
          errno = 0;
          p_error_pos (BAD_BIF_VAL, e->ch_pos, "sin");
        }
      return;
    }

  /* fill up the expression with the results */
  term->typ = e->typ;
  term->value.vals.func->args = in;
  
  if ( e->typ.dim )
    {
      /* handle arrays here */
      switch ( e->typ.base_typ )
        {
        case ST_FLOAT:    term->value.vals.func->proc_no = F_SIN_ARRAY_F;   break;
        case ST_DOUBLE:   term->value.vals.func->proc_no = F_SIN_ARRAY_D;   break;
        default:   break;   // should never end up here
        }
    }
  else
    {
      /* handle scalars here */
      switch ( e->typ.base_typ )
        {
        case ST_FLOAT:    term->value.vals.func->proc_no = F_SIN_FLOAT;     break;
        case ST_DOUBLE:   term->value.vals.func->proc_no = F_SIN_DOUBLE;    break;
        default:   break;   // should never end up here
        }
    }
  
  return;
}




/*-h- VOID cadence_tan (BOOL func, E_TERM *term)
 *********************************************************************************
 *
 *
 *********************************************************************************
 */

VOID cadence_tan (BOOL func, E_TERM *term)
{
  ARG_LIST        *in;

  LEX_VAL         t;
  COUNT           pos;
  E_TERM          *e;

  DOUBLE          val;
  
  /* make sure this is a function */
  if ( ! func )
    {
      p_error_str(NOT_A_PROCEDURE, "tan");  
    }
  
  /* remember where the argument started */
  t   = get_tok();
  pos = curval.pos;
  back_tok (t);
  
  /* get the input for tan() */
  /* valid input : float, double, int, float array, double array, int array */
  in = need_expr_arg(real_array_typ, SCALAR + ANY_ARRAY);    
  e  = in->arg.xpr;
  need (O_RPAREN);
  
  /* if constant reduce the term here at compile time*/
  if ( L_FCON == e->e_type )
    {
      errno = 0;
      val = unit_circle (dbl(e));
      if ((fabs (val - PI_OVER_2) < (0.000000001 * PI_OVER_2)) || 
          (fabs (val - NEG_PI_OVER_2) < (0.000000001 * NEG_PI_OVER_2)))
        {
          reduce_real_term ( term, L_FCON, MAX_DBL );
        }
      else
        {
          reduce_real_term ( term, L_FCON, tan(dbl(e)) );
          if ( errno )
            {
              errno = 0;
              p_error_pos (BAD_BIF_VAL, e->ch_pos, "tan");
            }
        }
      return;
    }

  /* fill up the expression with the results */
  term->typ = e->typ;
  term->value.vals.func->args = in;
  
  if ( e->typ.dim )
    {
      /* handle arrays here */
      switch ( e->typ.base_typ )
        {
        case ST_FLOAT:    term->value.vals.func->proc_no = F_TAN_ARRAY_F;   break;
        case ST_DOUBLE:   term->value.vals.func->proc_no = F_TAN_ARRAY_D;   break;
        default:   break;   // should never end up here
        }
    }
  else
    {
      /* handle scalars here */
      switch ( e->typ.base_typ )
        {
        case ST_FLOAT:    term->value.vals.func->proc_no = F_TAN_FLOAT;     break;
        case ST_DOUBLE:   term->value.vals.func->proc_no = F_TAN_DOUBLE;    break;
        default:   break;   // should never end up here
        }
    }
  
  return;
}



/*-h- VOID cadence_sqr (BOOL func, E_TERM *term)
 *********************************************************************************
 *
 *
 *********************************************************************************
 */

VOID cadence_sqr (BOOL func, E_TERM *term)
{
  ARG_LIST        *in;

  LEX_VAL         t;
  COUNT           pos;
  E_TERM          *e;
  
  /* make sure this is a function */
  if ( ! func )
    {
      p_error_str(NOT_A_PROCEDURE, "sqr");  
    }
  
  /* remember where the argument started */
  t   = get_tok();
  pos = curval.pos;
  back_tok (t);
  
  /* get the input for sin() */
  /* valid input : float, double, int, float array, double array, int array */
  in = need_expr_arg(all_num_array_typ, SCALAR + ANY_ARRAY);    
  e  = in->arg.xpr;
  need (O_RPAREN);
  
  /* if constant reduce the term here at compile time*/
  if ( ( L_FCON == e->e_type ) || ( L_ICON == e->e_type ) )
    {
      errno = 0;
      if ( L_ICON == e->e_type )
        {
          reduce_int_term ( term, L_ICON, (LCOUNT)sqrt(dbl(e)) );
        }
      else
        {
          reduce_real_term ( term, L_FCON, sqrt(dbl(e)) );
        }

      if ( errno )
        {
          errno = 0;
          p_error_pos (BAD_BIF_VAL, e->ch_pos, "sqr");
        }
      return;
    }

  /* fill up the expression with the results */
  term->typ = e->typ;
  term->value.vals.func->args = in;
  
  if ( e->typ.dim )
    {
      /* handle arrays here */
      switch ( e->typ.base_typ )
        {
        case ST_WORD:     term->value.vals.func->proc_no = F_SQR_ARRAY_W;   break;
        case ST_LWORD:    term->value.vals.func->proc_no = F_SQR_ARRAY_L;   break;
        case ST_SHORT:    term->value.vals.func->proc_no = F_SQR_ARRAY_S;   break;
        case ST_INTEGER:  term->value.vals.func->proc_no = F_SQR_ARRAY_I;   break;
        case ST_FLOAT:    term->value.vals.func->proc_no = F_SQR_ARRAY_F;   break;
        case ST_DOUBLE:   term->value.vals.func->proc_no = F_SQR_ARRAY_D;   break;
        default:   break;   // should never end up here
        }
    }
  else
    {
      /* handle scalars here */
      switch ( e->typ.base_typ )
        {
        case ST_WORD:     term->value.vals.func->proc_no = F_SQR_WORD;      break;
        case ST_LWORD:    term->value.vals.func->proc_no = F_SQR_UNSIGNED;  break;
        case ST_SHORT:    term->value.vals.func->proc_no = F_SQR_SHORT;     break;
        case ST_INTEGER:  term->value.vals.func->proc_no = F_SQR_INTEGER;   break;
        case ST_FLOAT:    term->value.vals.func->proc_no = F_SQR_FLOAT;     break;
        case ST_DOUBLE:   term->value.vals.func->proc_no = F_SQR_DOUBLE;    break;
        default:   break;   // should never end up here
        }
    }
  
  return;
}

/*-h- VOID p_ofdm_evm (BOOL func, E_TERM *term )
 *********************************************************************************
 *
 *    PURPOSE:      p_ofdm_evm parses the argument list for the 
 *                  ofdm_evm bif.  The first five arguments are required.
 *                  The last one is optional.
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the call
 * 
 *    SYNTAX :
 *                 mandatory    mandatory    mandatory       mandatory        optional
 *    ofdm_evm ( <data_array>, <ref_array>, <sample_rate>, <nr_of_symbols> [, constellation ] )
 *
 *
 *********************************************************************************
 */
EXPORT VOID p_ofdm_evm (BOOL func, E_TERM *term )
{
    ARG_LIST *in_array          = NULL;
    ARG_LIST *ref_array         = NULL;
    ARG_LIST *sample_rate       = NULL;
    ARG_LIST *nr_symbols        = NULL;
    ARG_LIST *flag              = NULL;
    ARG_LIST *constellation     = NULL;
    BOOL      is_constellation  = FALSE;
    LEX_VAL   lv;
    FLOAT     sr_val;
    INT       ns_val;


    if (! func)
	{
        p_error_str (NOT_A_PROCEDURE, "p_ofdm_evm" );
	}

    /* get the input array */
    in_array = need_expr_arg(flt_array_typ, DEFAULT_TC);
    
    /* get the reference array */
    need( O_COMMA );
    in_array->next = ref_array = need_expr_arg(flt_array_typ, DEFAULT_TC);

    /* check array sizes if they are known at the compile time */
    if( in_array->arg.xpr->typ.dim->hi && ref_array->arg.xpr->typ.dim->hi &&
        in_array->arg.xpr->typ.dim->hi != ref_array->arg.xpr->typ.dim->hi )
        {
        p_error(GENERIC,"The data array and the reference array must be of the same size");
        }

    /* get the sample rate */
    need( O_COMMA );
    ref_array->next = sample_rate = need_expr_arg(float_typ, CAST_NUMERIC );
    
    /* check for incorrect value if constant */
    if( sample_rate->is_xpr )
        {
        lv = sample_rate->arg.xpr->e_type;
        if( lv == L_FCON || lv == L_DCON || lv == L_ICON || lv == L_SCON )
            {
            sr_val = sample_rate->arg.xpr->value.vals.val;
            if( sr_val < 0.0 )
                {
                p_error( GENERIC, "Sample rate cannot be negative" );
                }
            }
        }


    /* get number of symbols */
    need( O_COMMA );
    sample_rate->next = nr_symbols = need_expr_arg(integer_typ, CAST_NUMERIC );

    /* check for incorrect value if constant */
    if( nr_symbols->is_xpr )
        {
        lv = nr_symbols->arg.xpr->e_type;
        if( lv == L_FCON || lv == L_DCON || lv == L_ICON || lv == L_SCON || lv == L_UCON || lv == L_WCON )
            {
            ns_val = nr_symbols->arg.xpr->value.vals.val;
            if( ns_val < 0 )
                {
                p_error( GENERIC, "Nr of symbols cannot be negative" );
                }
            }
        }

    /* check for an optional parameter */
    if ( found(O_COMMA))
        {
        constellation = need_expr_arg( flt_arr_any_2_typ, ARRAY_MUST_BE_LVAL );
        is_constellation = TRUE;
        }


    /* set the constellation array flag */
    if( is_constellation )
        {
        nr_symbols->next = constellation;
        constellation->next = flag = fill_expr_arg(fill_int_expr(ST_INTEGER,1));
        }
    else
        {
        nr_symbols->next  = flag = fill_expr_arg(fill_int_expr(ST_INTEGER,0));
        }

    flag->next = NULL;

    /* get the closing parenthesis */
    need(O_RPAREN);


    /* fill out the term */
    term->typ = float_typ;
    term->value.vals.func->args = in_array;
    term->value.vals.func->proc_no = F_OFDM_EVM_F;

    return;
}

/*-h- VOID p_ofdm_evm_2 (BOOL func, E_TERM *term )
 *********************************************************************************
 *
 *    PURPOSE:      p_ofdm_evm_2 parses the argument list for the 
 *                  ofdm_evm bif.  The first five arguments are required.
 *                  The last one is optional.
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the call
 * 
 *    SYNTAX :
 *                 mandatory    mandatory    mandatory       mandatory        optional
 *    ofdm_evm ( <data_array>, <ref_array>, <sample_rate>, <nr_of_symbols> [, constellation ] )
 *
 *
 *    IDENTICAL to above bif except different algorithem in TC
 *
 *********************************************************************************
 */
EXPORT VOID p_ofdm_evm_2 (BOOL func, E_TERM *term )
{
    ARG_LIST *in_array          = NULL;
    ARG_LIST *ref_array         = NULL;
    ARG_LIST *sample_rate       = NULL;
    ARG_LIST *nr_symbols        = NULL;
    ARG_LIST *flag              = NULL;
    ARG_LIST *constellation     = NULL;
    BOOL      is_constellation  = FALSE;
    LEX_VAL   lv;
    FLOAT     sr_val;
    INT       ns_val;


    if (! func)
	{
        p_error_str (NOT_A_PROCEDURE, "p_ofdm_evm" );
	}

    /* get the input array */
    in_array = need_expr_arg(flt_array_typ, DEFAULT_TC);
    
    /* get the reference array */
    need( O_COMMA );
    in_array->next = ref_array = need_expr_arg(flt_array_typ, DEFAULT_TC);

    /* check array sizes if they are known at the compile time */
    if( in_array->arg.xpr->typ.dim->hi && ref_array->arg.xpr->typ.dim->hi &&
        in_array->arg.xpr->typ.dim->hi != ref_array->arg.xpr->typ.dim->hi )
        {
        p_error(GENERIC,"The data array and the reference array must be of the same size");
        }

    /* get the sample rate */
    need( O_COMMA );
    ref_array->next = sample_rate = need_expr_arg(float_typ, CAST_NUMERIC );
    
    /* check for incorrect value if constant */
    if( sample_rate->is_xpr )
        {
        lv = sample_rate->arg.xpr->e_type;
        if( lv == L_FCON || lv == L_DCON || lv == L_ICON || lv == L_SCON )
            {
            sr_val = sample_rate->arg.xpr->value.vals.val;
            if( sr_val < 0.0 )
                {
                p_error( GENERIC, "Sample rate cannot be negative" );
                }
            }
        }


    /* get number of symbols */
    need( O_COMMA );
    sample_rate->next = nr_symbols = need_expr_arg(integer_typ, CAST_NUMERIC );

    /* check for incorrect value if constant */
    if( nr_symbols->is_xpr )
        {
        lv = nr_symbols->arg.xpr->e_type;
        if( lv == L_FCON || lv == L_DCON || lv == L_ICON || lv == L_SCON || lv == L_UCON || lv == L_WCON )
            {
            ns_val = nr_symbols->arg.xpr->value.vals.val;
            if( ns_val < 0 )
                {
                p_error( GENERIC, "Nr of symbols cannot be negative" );
                }
            }
        }

    /* check for an optional parameter */
    if ( found(O_COMMA))
        {
        constellation = need_expr_arg( flt_arr_any_2_typ, ARRAY_MUST_BE_LVAL );
        is_constellation = TRUE;
        }


    /* set the constellation array flag */
    if( is_constellation )
        {
        nr_symbols->next = constellation;
        constellation->next = flag = fill_expr_arg(fill_int_expr(ST_INTEGER,1));
        }
    else
        {
        nr_symbols->next  = flag = fill_expr_arg(fill_int_expr(ST_INTEGER,0));
        }

    flag->next = NULL;

    /* get the closing parenthesis */
    need(O_RPAREN);


    /* fill out the term */
    term->typ = float_typ;
    term->value.vals.func->args = in_array;
    term->value.vals.func->proc_no = F_OFDM_EVM_2_F;

    return;
}

//p_settling_time_calc
/*-h- VOID p_settling_time_calc (BOOL func, E_TERM *term )
 *********************************************************************************
 *
 *    PURPOSE:      p_settling_time_calc parses the argument list for the 
 *                  setting time.  The first seven arguments are required.
 *                  The last one is optional.
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the call
 * 
 *    SYNTAX :
 * float       : settling_time                 -- Returned value from the function. 
 * integer     : which_calc                    -- 1 = Level settling  ,  2 = Freq settling
 * float       : data_array      [SAMPLES]     -- Time domain capture
 * float       : sample_freq                   -- Digitizer frequency
 * integer     : smooth_sz                     -- Moving average filter for noisy data.  This is # of samples to average.  0 = no smoothing.
 * float       : settled_pct                   -- Expressed as a raw number, i.e. 80.
 * float       : output_vs_time   [SAMPLES]     -- Output plot for debug, scaled to correct frequency.
 *
 *                          mandatory    mandatory    mandatory       mandatory      mandatory    mandatory 
 *    settling_time_calc ( <which_calc>, <data_array>, <sample_freq>, <smooth_sz>, <settled_pct>, <output_vs_time>)
 * 
 *
 *    
 *
 *********************************************************************************
 */
EXPORT VOID p_settling_time_calc (BOOL func, E_TERM *term )
{
    ARG_LIST *which_calc        = NULL;
    ARG_LIST *data_array        = NULL;
    ARG_LIST *sample_freq       = NULL;
    ARG_LIST *smooth_sz         = NULL;
    ARG_LIST *settled_pct       = NULL;
    ARG_LIST *level_vs_time     = NULL;
    ARG_LIST *in_arry           = NULL;
    
    LEX_VAL   lv;
    FLOAT     sr_val;
    INT       ns_val;


    if (! func)
	{
        p_error_str (NOT_A_PROCEDURE, "p_settling_time_calc" );
	}

    /* check for incorrect value if constant */
    which_calc = need_expr_arg(integer_typ, CAST_NUMERIC );

    if( which_calc->is_xpr )
        {
        lv = which_calc->arg.xpr->e_type;
        if( lv == L_FCON || lv == L_DCON || lv == L_ICON || lv == L_SCON || lv == L_UCON || lv == L_WCON )
         {
            ns_val = which_calc->arg.xpr->value.vals.val;

            if( ns_val < 0 )
            {
                p_error( GENERIC, "The calculation type must be 1 = Level settling  or  2 = Freq settling" );
            }            

          }
        }
        
    /* get the input array */
    need( O_COMMA );
    which_calc->next = data_array = need_expr_arg(flt_array_typ, DEFAULT_TC);
    
        /* get number of sample_freq */
    need( O_COMMA );
    data_array->next = sample_freq = need_expr_arg(float_typ, CAST_NUMERIC );

    
    if( sample_freq->is_xpr )
        {
        lv = sample_freq->arg.xpr->e_type;
        if( lv == L_FCON || lv == L_DCON || lv == L_ICON || lv == L_SCON )
            {
            sr_val = sample_freq->arg.xpr->value.vals.val;
            if( sr_val < 0.0 )
                {
                p_error( GENERIC, "Sample rate cannot be negative" );
                }
            }
        }
        
     need( O_COMMA );   
      /* check for incorrect value if constant */
    sample_freq->next = smooth_sz = need_expr_arg(integer_typ, CAST_NUMERIC );
 
    if( smooth_sz->is_xpr )
        {
        lv = smooth_sz->arg.xpr->e_type;
        if( lv == L_FCON || lv == L_DCON || lv == L_ICON || lv == L_SCON || lv == L_UCON || lv == L_WCON )
            {
            ns_val = smooth_sz->arg.xpr->value.vals.val;
            if( ns_val < 0 )
                {
                p_error( GENERIC, "smooth_sz cannot be negative" );
                }
            }
        }  
  
//settled_pct
//if = 80 this means data is settled when it reaches 80% of its final value.
    /* get the settled_pct */
    need( O_COMMA );
    smooth_sz->next = settled_pct = need_expr_arg(float_typ, CAST_NUMERIC );
    
    /* check for incorrect value if constant */
    if( settled_pct->is_xpr )
        {
        lv = settled_pct->arg.xpr->e_type;
        if( lv == L_FCON || lv == L_DCON || lv == L_ICON || lv == L_SCON )
            {
            sr_val = settled_pct->arg.xpr->value.vals.val;
            if( sr_val < 0.0 )
                {
                p_error( GENERIC, "settled percent cannot be negative" );
                }
            }
        }

    /* get the level_vs_time array */
    need( O_COMMA );
    settled_pct->next = level_vs_time = need_expr_arg(flt_array_typ, DEFAULT_TC);

    /* check array sizes if they are known at the compile time */
    if( level_vs_time->arg.xpr->typ.dim->hi && level_vs_time->arg.xpr->typ.dim->hi &&
        level_vs_time->arg.xpr->typ.dim->hi != level_vs_time->arg.xpr->typ.dim->hi )
        {
        p_error(GENERIC,"The data array and the envelope array must be of the same size");
        }

    /* get the closing parenthesis */
    need(O_RPAREN);


    /* fill out the term */
    term->typ = float_typ;
    term->value.vals.func->args = which_calc;
    term->value.vals.func->proc_no = F_SETTLING_TIME_CALC_F;

    return;
}

static LWORD c_lib_proc_no=F_CALL_C_LIBRARY; //Default value

//New function added in R14.3.0
VOID p_call_c_library_qsafe(BOOL func, E_TERM *term)
{
    c_lib_proc_no=F_CALL_C_LIBRARY_QSAFE;
    p_call_c_library(func, term);
}
VOID p_call_c_library_handle(BOOL func, E_TERM *term)
{
    c_lib_proc_no=F_CALL_C_LIBRARY_HANDLE;
    p_call_c_library(func, term);
}
/*-h-   VOID p_call_c_library (func, term)
 * 
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the 
 *                                polar call
 * 
 *      is a conf/slice array, the resulting length is unknown.
 *     Syntax is:
 *       call_c_library(library_handle,func_name, cin, numeric_scalar_or_array,.......numeric_scalar_or_array,
 *                                                cout, numeric_scalar_or_array,.......numeric_scalar_or_array)
 *       must have library handle and function_name.
 *       can have up to LTX_MAX_C_PARMS input and output numeric types either scalar or arrays.
 *       
 */ 
VOID p_call_c_library (BOOL func, E_TERM *term)
{
    ARG_LIST *library_handle;
    ARG_LIST *num_param;
    ARG_LIST *param[LTX_MAX_C_PARMS]={NULL};
    ARG_LIST *param_flags[LTX_MAX_C_PARMS];
    BASE_TYP param_typ[LTX_MAX_C_PARMS];
    BOOL done=0;
    INT first=-1;
    WORD param_idx=0;
    INT i;
    BOOL need_lval;  
     

    if(!func)
        {
        p_error_str(NOT_A_PROCEDURE, "call_c_library");
        }

    /* get the float or float array */
    if(c_lib_proc_no==F_CALL_C_LIBRARY)
        library_handle = need_expr_arg(string_typ, DEFAULT_TC);
    else
        library_handle = need_expr_arg(integer_typ, DEFAULT_TC);
    if(found(O_RPAREN))
        done=TRUE;
    while(!done)
    {
        need(O_COMMA);
        if(param_idx<LTX_MAX_C_PARMS)
        {
            if(found(O_AND))
	    {
	     	param[param_idx]=getf_lval_arg(all_num_bool_array_typ, SCALAR+ANY_ARRAY+FORCE_TYP);
                need_lval=1;
	    }
            else
	    {
	        param[param_idx]=need_expr_arg(num_str_bool_array_typ, SCALAR+ANY_ARRAY+FORCE_TYP);
                need_lval=0;
	    }
            param_typ[param_idx]=param[param_idx]->arg.xpr->typ.base_typ;
            param_typ[param_idx]&=0xff;
            if(is_const(param[param_idx]->arg.xpr->e_type))
                param_typ[param_idx]|=LTX_IS_VALUE;
            else if((param[param_idx]->arg.xpr->typ.dim) && (param[param_idx]->arg.xpr->typ.base_typ ==ST_STRING))
                  p_error(GENERIC, "String arrays not allowed in this bif");
            else if(param[param_idx]->arg.xpr->typ.dim)
	    {
                param_typ[param_idx]|=LTX_IS_ARRAY;
                if(need_lval)
                    p_error (GENERIC, "& not allowed with array");
	    }
            else if(need_lval)
                param_typ[param_idx]|=LTX_IS_POINTER;

             param_idx++;
        }
        else                   
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "Maximum of LTX_MAX_C_PARMS paramaters");
           
        if(found(O_RPAREN))
            done=TRUE;
    }

    num_param=fill_expr_arg(fill_int_expr(ST_WORD,param_idx));

    if(param_idx)
    {
        first=param_idx-1;
        for(i=param_idx-1; i>=0; i--)
	{
            param_flags[i]=fill_expr_arg(fill_int_expr(ST_WORD,(WORD)param_typ[i]));
            param[i]->next=param_flags[i];
            if(i)
                param_flags[i]->next=param[i-1];
            else
                param_flags[i]->next=num_param;
	}
    }
    num_param->next=library_handle;
    library_handle->next=NULL;

    term->typ = int_typ;
    if(first==-1)
        term->value.vals.func->args = num_param; 
    else
        term->value.vals.func->args = param[first]; 

    term->value.vals.func->proc_no = c_lib_proc_no;
    c_lib_proc_no=F_CALL_C_LIBRARY; //set back to default
}

/*-h- VOID p_phase_noise (BOOL func, E_TERM *term )
 *********************************************************************************
 *
 *    PURPOSE:      p_phase_noise parses the argument list for the 
 *                  phase_noise bif.  The first five arguments are required.
 *                  The last one is optional.
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the call
 * 
 *    SYNTAX :
 *        
 *    phase_n oise ( <signal_array>, <sample_rate>, <freq_msr>, <video_bw>,
 *                   <offset_freq_array>, <window_on>, <return_what>)
 *
 *          Note: freq_msr is a float returned by the bif
 *
 *
 *
 *********************************************************************************
 */
EXPORT VOID p_phase_noise (BOOL func, E_TERM *term )
{
    ARG_LIST *signal_array        = NULL;
    ARG_LIST *sample_rate         = NULL;
    ARG_LIST *freq_msr_array      = NULL;
    ARG_LIST *video_bw            = NULL;
    ARG_LIST *offset_freq_array   = NULL;
    ARG_LIST *window_on           = NULL;
    ARG_LIST *return_what         = NULL;

    ARG_LIST *flag              = NULL;
    ARG_LIST *constellation     = NULL;
    BOOL      is_constellation  = FALSE;
    LEX_VAL   lv;
    FLOAT     sr_val;
    E_TERM    *e1;
    DIM_LIST  *f_dim;


    if (! func)
	{
        p_error_str (NOT_A_PROCEDURE, "p_phase_noise" );
	}

    /* get the signal array */
    signal_array = need_expr_arg(flt_array_typ, DEFAULT_TC);
    
    /* get the sample rate */
    need( O_COMMA );
    signal_array->next = sample_rate = need_expr_arg(float_typ, CAST_NUMERIC );
    e1=signal_array->arg.xpr;

    /* check for incorrect value if constant */
    if( sample_rate->is_xpr )
        {
        lv = sample_rate->arg.xpr->e_type;
        if( lv == L_FCON || lv == L_DCON || lv == L_ICON || lv == L_SCON )
            {
            sr_val = sample_rate->arg.xpr->value.vals.val;
            if( sr_val < 0.0 )
                {
                p_error( GENERIC, "Sample rate cannot be negative" );
                }
            }
        }

    /* get the freq_msr_array */
    need( O_COMMA );
    sample_rate->next = freq_msr_array = need_lval_arg(&float_typ);

    /* get the video_bw rate */
    need( O_COMMA );
    freq_msr_array->next = video_bw = need_expr_arg(float_typ, CAST_NUMERIC );
    
    /* check for incorrect value if constant */
    if( video_bw->is_xpr )
        {
        lv = video_bw->arg.xpr->e_type;
        if( lv == L_FCON || lv == L_DCON || lv == L_ICON || lv == L_SCON )
            {
            sr_val = video_bw->arg.xpr->value.vals.val;
            if( sr_val < 0.0 )
                {
                p_error( GENERIC, "Video_bw cannot be negative" );
                }
            }
        }

    /* get the offset_freq_array */
    need( O_COMMA );
    video_bw->next = offset_freq_array = need_expr_arg(flt_array_typ, DEFAULT_TC);

    /* get window_on */
    need( O_COMMA );
    offset_freq_array->next = window_on = need_expr_arg(bool_typ, CAST_NUMERIC );

    /* get return_what */
    need( O_COMMA );
    window_on->next = return_what = need_expr_arg(integer_typ, CAST_NUMERIC );

    /* get the closing parenthesis */
    need(O_RPAREN);

    f_dim = (DIM_LIST *) calloc (1, sizeof (DIM_LIST));
    f_dim->hi=ANY_HI;
    f_dim->size=get_size(e1->typ.base_typ);
    f_dim->next=NULL;

    /* fill out the term */
    term->typ.base_typ = e1->typ.base_typ;
    term->typ.dim=f_dim;
    term->value.vals.func->args = signal_array;
    term->value.vals.func->proc_no = F_PHASE_NOISE;

    return;
}

/*-h- VOID p_sine_bin (BOOL func, E_TERM *term )
 *********************************************************************************
 *
 *    PURPOSE:      p_sine_bin parses the argument list for the dsp_sine_bin_f 
 *		    and dsp_sine_bin_d bif.  The first four arguments are required.
 *                  The last two are optional.
 *
 *      BOOL        func        - YES is function call, NO if procedure call.
 *      E_TERM      *term       - expression to fill up with the call
 * 
 *    SYNTAX :
 *               mandatory    mandatory   mandatory    mandatory     optional   optional
 *    sine_bin ( <sample_rate>, <samples>, <amplitude>, <bin_number>, [phase][, sinx_corr]] )
 *
 *    RETURNS : float array or double array depending on the type of sample_rate
 *
 *********************************************************************************
 */
EXPORT VOID p_sine_bin (BOOL func, E_TERM *term )
{
    ARG_LIST    *sample_rate;
    ARG_LIST    *sample_type;
    ARG_LIST    *samples;
    ARG_LIST    *amp_type;
    ARG_LIST    *amplitude;
    ARG_LIST    *bin_type;
    ARG_LIST    *bin_number;
    ARG_LIST    *phase_type;
    ARG_LIST    *phase;
    ARG_LIST    *sinx_corr;

    boolean  sampleRateDbl;

    if (! func)
        {
        p_error_str (NOT_A_PROCEDURE, "p_sine_bin");
        }

    /* get the sample rate */
    sample_rate = need_expr_arg(real_typ, DEFAULT_TC);
    sampleRateDbl = ( sample_rate->arg.xpr->typ.base_typ == ST_DOUBLE );

    /* get the number of samples */
    need (O_COMMA); 
    samples = need_expr_arg (int_typ, DEFAULT_TC);
    sample_type = fill_expr_arg(fill_int_expr(ST_WORD, samples->arg.xpr->typ.base_typ)); //figure out actual type

    /* get the amplitude */
    need (O_COMMA); 
    amplitude = need_expr_arg (real_typ, DEFAULT_TC);
    amp_type = fill_expr_arg(fill_int_expr(ST_WORD, amplitude->arg.xpr->typ.base_typ)); //figure out actual type

    /* get the bin number */
    need (O_COMMA); 
    bin_number = need_expr_arg (int_typ, DEFAULT_TC);
    bin_type = fill_expr_arg(fill_int_expr(ST_WORD, bin_number->arg.xpr->typ.base_typ)); //figure out actual type

    /* get the optional phase */
    if  (found(O_COMMA) )
        {
        phase = need_expr_arg(real_typ, DEFAULT_TC);
	phase_type = fill_expr_arg(fill_int_expr(ST_WORD, phase->arg.xpr->typ.base_typ)); //figure out actual type
	/* get the optional sinx correction boolean */
	if  (found(O_COMMA) )
	    {
	    sinx_corr = need_expr_arg(bool_typ, DEFAULT_TC);
	    }
	    else  /* send true as default */
	    {
	    sinx_corr = fill_expr_arg (fill_bool_expr( FALSE ));
	    }
        }
    else  /* send zero as default */
        {
        phase = fill_expr_arg (fill_flt_expr( ST_FLOAT , 0.0 ));
	phase_type = fill_expr_arg(fill_int_expr(ST_WORD, ST_FLOAT )); //figure out actual type
	sinx_corr = fill_expr_arg (fill_bool_expr( FALSE ));
        }

    /*get the closing paren*/ 
    need (O_RPAREN);

    /* Set the links in the linked list */
    sample_rate->next = samples;
    samples->next     = sample_type; 
    sample_type->next = amplitude;
    amplitude->next   = amp_type;
    amp_type->next    = bin_number;
    bin_number->next  = bin_type;
    bin_type->next    = phase;
    phase->next       = phase_type;
    phase_type->next  = sinx_corr;
    sinx_corr->next   = NULL;

  	/*fill up the term*/
    if ( sampleRateDbl )
    {
	term->typ = std_dbl_array_typ;
	term->value.vals.func->args = sample_rate; 
	term->value.vals.func->proc_no = F_DSP_SINE_BIN_D;
    }
    else
    {
	term->typ = std_flt_array_typ;
	term->value.vals.func->args = sample_rate; 
	term->value.vals.func->proc_no = F_DSP_SINE_BIN_F;
    }

    return;
}

/*-h- VOID p_sine_frequency (BOOL func, E_TERM *term )
 *********************************************************************************
 *
 *    PURPOSE:      p_sine_frequency parses the argument list for the dsp_sine_frequency_f
 *		    and dsp_sine_frequency_d bif.  The first four arguments are required.
 *                  The last two are optional.
 *
 *      BOOL        func        - YES is function call, NO if procedure call.
 *      E_TERM      *term       - expression to fill up with the call
 * 
 *    SYNTAX :
 *                       mandatory    mandatory   mandatory    mandatory     optional   optional
 *    sine_frequency ( <sample_rate>, <samples>, <amplitude>, <frequency>, [phase][, sinx_corr]] )
 *
 *    RETURNS : float array or double array depending on the type of sample_rate
 *
 *********************************************************************************
 */
EXPORT VOID p_sine_frequency (BOOL func, E_TERM *term )
{
    ARG_LIST    *sample_rate;
    ARG_LIST    *sample_type;
    ARG_LIST    *samples;
    ARG_LIST    *amp_type;
    ARG_LIST    *amplitude;
    ARG_LIST    *freq_type;
    ARG_LIST    *frequency;
    ARG_LIST    *phase_type;
    ARG_LIST    *phase;
    ARG_LIST    *sinx_corr;

    boolean  sampleRateDbl;

    if (! func)
        {
        p_error_str (NOT_A_PROCEDURE, "p_sine_frequency");
        }


    /* get the sample rate */
    sample_rate = need_expr_arg(real_typ, DEFAULT_TC);
    sampleRateDbl = ( sample_rate->arg.xpr->typ.base_typ == ST_DOUBLE );

    /* get the number of samples */
    need (O_COMMA); 
    samples = need_expr_arg (int_typ, DEFAULT_TC);
    sample_type = fill_expr_arg(fill_int_expr(ST_WORD, samples->arg.xpr->typ.base_typ)); //figure out actual type

    /* get the amplitude */
    need (O_COMMA); 
    amplitude = need_expr_arg (real_typ, DEFAULT_TC);
    amp_type = fill_expr_arg(fill_int_expr(ST_WORD, amplitude->arg.xpr->typ.base_typ)); //figure out actual type

    /* get the frequency */
    need (O_COMMA); 
    frequency = need_expr_arg (real_typ, DEFAULT_TC);

    freq_type = fill_expr_arg(fill_int_expr(ST_WORD, frequency->arg.xpr->typ.base_typ)); //figure out actual type

    /* get the optional phase */
    if  (found(O_COMMA) )
        {
        phase = need_expr_arg(real_typ, DEFAULT_TC);
	phase_type = fill_expr_arg(fill_int_expr(ST_WORD, phase->arg.xpr->typ.base_typ)); //figure out actual type
	/* get the optional sinx correction boolean */
	if  (found(O_COMMA) )
	    {
	    sinx_corr = need_expr_arg(bool_typ, DEFAULT_TC);
	    }
	    else  /* send true as default */
	    {
	    sinx_corr = fill_expr_arg (fill_bool_expr( FALSE ));
	    }
        }
    else  /* send zero as default */
        {
        phase = fill_expr_arg (fill_flt_expr( ST_FLOAT , 0.0 ));
	phase_type = fill_expr_arg(fill_int_expr(ST_WORD, ST_FLOAT )); //figure out actual type
	sinx_corr = fill_expr_arg (fill_bool_expr( FALSE ));
        }

    /*get the closing paren*/ 
    need (O_RPAREN);

    /* Set the links in the linked list */
    sample_rate->next = samples;
    samples->next     = sample_type; 
    sample_type->next = amplitude;
    amplitude->next   = amp_type;
    amp_type->next    = frequency;
    frequency->next   = freq_type;
    freq_type->next   = phase;
    phase->next       = phase_type;
    phase_type->next  = sinx_corr;
    sinx_corr->next   = NULL;

  	/*fill up the term*/
    if ( sampleRateDbl )
    {
	term->typ = std_dbl_array_typ;
	term->value.vals.func->args = sample_rate; 
	term->value.vals.func->proc_no = F_DSP_SINE_FREQ_D;
    }
    else
    {
	term->typ = std_flt_array_typ;
	term->value.vals.func->args = sample_rate; 
	term->value.vals.func->proc_no = F_DSP_SINE_FREQ_F;
    }

    return;
}

/*-h- VOID p_float_to_lword (BOOL func, E_TERM *term )
 *********************************************************************************
 *
 *    PURPOSE:      p_float_to_lword parses the argument list for the 
 *                  float_to_lword bif.  The first four arguments are required.
 *                  The last one is optional.
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the call
 * 
 *    SYNTAX :
 *                   mandatory  mandatory    mandatory      optional    optional
 *    float_to_lword ( <farray>, <data_bits>, <full_scale>, [ <format>, [ min_val ]] )
 *
 *
 *********************************************************************************
 */
EXPORT VOID p_float_to_lword (BOOL func, E_TERM *term )
{
    ARG_LIST    *farray;
    ARG_LIST    *data_bits;
    ARG_LIST    *full_scale;
    ARG_LIST    *format = NULL;
    ARG_LIST    *min_val;

    if (! func)
	{
        p_error_str (NOT_A_PROCEDURE, "p_float_to_lword" );
	}

    /* get the sample rate */
    farray = need_expr_arg(std_flt_array_typ, DEFAULT_TC);

    /* get the number of data bits */
    need (O_COMMA); 
    data_bits = need_expr_arg (lword_typ, DEFAULT_TC);

    /* get full scale */
    need (O_COMMA); 
	full_scale = need_expr_arg (float_typ, DEFAULT_TC);
    /* get the optional code format */
    if  (found(O_COMMA) )
	{
		if ( found_id( "twos_comp" ) )
		{
			format = fill_expr_arg (fill_int_expr( ST_WORD, 0 ));
		}
		else if ( found_id( "ones_comp" ) )
		{
			format = fill_expr_arg (fill_int_expr( ST_WORD, 1 ));
		}
		else if ( found_id( "sign_mag" ) )
		{
			format = fill_expr_arg (fill_int_expr( ST_WORD, 2 ));
		}
		else if ( found_id( "unipolar" ) )
		{
			format = fill_expr_arg (fill_int_expr( ST_WORD, 3 ));
		}
		else
		{
            p_error(MISSING_TOK, cur_lex_txt (get_tok ()), "'ones_comp', 'twos_comp' or 'sign_mag'");
		}
	}
    else  /* send zero as default */
	{
        format = fill_expr_arg (fill_int_expr( ST_WORD, 0 ));
	}

    /* get the optional phase */
    if  (found(O_COMMA) )
	{
        min_val = need_expr_arg(float_typ, DEFAULT_TC);
	}
    else  /* send zero as default */
	{
        min_val = fill_expr_arg (fill_flt_expr( ST_FLOAT , 1.01e6 ));
	}

    /*get the closing paren*/ 
    need (O_RPAREN);

    /* Set the links in the linked list */
    farray->next     = data_bits;
    data_bits->next  = full_scale; 
    full_scale->next = format;
    format->next     = min_val;
    min_val->next    = NULL;

  	/*fill up the term*/
    term->typ = std_lwd_array_typ;
    term->value.vals.func->args = farray; 
    term->value.vals.func->proc_no = F_FLOAT_TO_LWORD;

    return;
}

/*-h- VOID p_double_to_lword (BOOL func, E_TERM *term )
 *********************************************************************************
 *
 *    PURPOSE:      p_double_to_lword parses the argument list for the 
 *                  double_to_lword bif.  The first four arguments are required.
 *                  The last one is optional.
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the call
 * 
 *    SYNTAX :
 *                   mandatory  mandatory    mandatory      optional    optional
 *    double_to_lword ( <farray>, <data_bits>, <full_scale>, [ <format>, [ min_val ]] )
 *
 *
 *********************************************************************************
 */
EXPORT VOID p_double_to_lword (BOOL func, E_TERM *term )
{
    ARG_LIST    *farray;
    ARG_LIST    *data_bits;
    ARG_LIST    *full_scale;
    ARG_LIST    *format = NULL;
    ARG_LIST    *min_val;

    if (! func)
	{
        p_error_str (NOT_A_PROCEDURE, "p_double_to_lword" );
	}

    /* get the sample rate */
    farray = need_expr_arg(std_dbl_array_typ, DEFAULT_TC);

    /* get the number of data bits */
    need (O_COMMA); 
    data_bits = need_expr_arg (lword_typ, DEFAULT_TC);

    /* get full scale */
    need (O_COMMA); 
	full_scale = need_expr_arg (double_typ, DEFAULT_TC);
    /* get the optional code format */
    if  (found(O_COMMA) )
	{
		if ( found_id( "twos_comp" ) )
		{
			format = fill_expr_arg (fill_int_expr( ST_WORD, 0 ));
		}
		else if ( found_id( "ones_comp" ) )
		{
			format = fill_expr_arg (fill_int_expr( ST_WORD, 1 ));
		}
		else if ( found_id( "sign_mag" ) )
		{
			format = fill_expr_arg (fill_int_expr( ST_WORD, 2 ));
		}
		else if ( found_id( "unipolar" ) )
		{
			format = fill_expr_arg (fill_int_expr( ST_WORD, 3 ));
		}
		else
		{
            p_error(MISSING_TOK, cur_lex_txt (get_tok ()), "'ones_comp', 'twos_comp' or 'sign_mag'");
		}
	}
    else  /* send zero as default */
	{
        format = fill_expr_arg (fill_int_expr( ST_WORD, 0 ));
	}

    /* get the optional phase */
    if  (found(O_COMMA) )
	{
        min_val = need_expr_arg(double_typ, DEFAULT_TC);
	}
    else  /* send zero as default */
	{
        min_val = fill_expr_arg (fill_flt_expr( ST_DOUBLE , 1.01e6 ));
	}

    /*get the closing paren*/ 
    need (O_RPAREN);

    /* Set the links in the linked list */
    farray->next     = data_bits;
    data_bits->next  = full_scale; 
    full_scale->next = format;
    format->next     = min_val;
    min_val->next    = NULL;

  	/*fill up the term*/
    term->typ = std_lwd_array_typ;
    term->value.vals.func->args = farray; 
    term->value.vals.func->proc_no = F_DOUBLE_TO_LWORD;

    return;
}

/*-h- VOID p_get_test_pins (BOOL func, VOID *arg2)
 *******************************************************************************
 *
 *    PURPOSE:      p_get_test_pins parses the argument list for the
 *                  get_test_pins BIF.
 *
 *    SYNTAX :                              mandatory           mandatory
 *    <int_var> = get_test_pins ( <struct or array of structs>, <pin list> )
 *
 *    ARGUMENTS:    BOOL        func        - YES is function call,
 *                                            NO if procedure call.
 *                  VOID        *arg2       - expression (ETERM) if function
 *                                          - statememt (STMT) if procedure
 *
 *    RETURNS:      None.
 *
 *******************************************************************************
 */
EXPORT VOID p_get_test_pins (BOOL func, VOID *arg2)
    {
    /* get struct arg */
    ARG_LIST *pStruct = getf_lval_arg (struct_anydim_typ, SCALAR);
    assert (pStruct != NULL);
    assert (pStruct->is_xpr == FALSE);
    need (O_COMMA);

    /* get pin list arg */
    ARG_LIST *pPins = getf_lval_arg (pin_list_typ, SCALAR);
    assert (pPins != NULL);
    assert (pPins->is_xpr == FALSE);
    need (O_RPAREN);

    /* create struct number argument */
    ARG_LIST *pStrNum = fill_expr_arg(
        fill_int_expr(ST_INTEGER, pStruct->arg.lval->sym->gsym->get_struct_num()));

    /* assemble the arg list */
    ARG_LIST *pArgList;
    tsc_link_al (pArgList, 3, pStrNum, pStruct, pPins);
    assert (pArgList != NULL);

    /* fill up the expression */
    if (func)
        {
        ((E_TERM *)arg2)->typ.base_typ = ST_INTEGER;
        ((E_TERM *)arg2)->value.vals.func->args = pArgList;
        ((E_TERM *)arg2)->value.vals.func->proc_no = F_GET_TEST_PINS;
        }
    else
        {
        ((STMT *)arg2)->s_type = PROC_CALL;
        ((STMT *)arg2)->typ.proc.typ.base_typ = ST_INTEGER;
        ((STMT *)arg2)->typ.proc.args = pArgList;
        ((STMT *)arg2)->typ.proc.proc_no = F_GET_TEST_PINS;
        }
    }


/*-h- VOID p_get_hw_baseline (BOOL func, E_TERM *term)
 *******************************************************************************
 *
 *    PURPOSE:      p_get_hw_baseline parses the argument list for the
 *                  get_current_tm_baseline BIF.
 *
 *    SYNTAX :                        
 *    <word_var> = get_hw_baseline ( <tm_name>, <bank>, <iu_name>, <chan> )
 *    <word_var> = get_hw_baseline ("digital")  // This syntax requires tm_name
 *                                              // be "digital"
 *
 *    ARGUMENTS:    BOOL        func       - YES is function call,
 *                                            NO if procedure call.
 *                  E_TERM     *term       - expression to fill up with the call
 *
 *    RETURNS:      None.
 *
 *******************************************************************************
 */
EXPORT VOID p_get_hw_baseline (BOOL func, E_TERM *term)
{
    ARG_LIST    *tm_name;
    ARG_LIST    *bank;
    ARG_LIST    *iu_name;
    ARG_LIST    *chan;

    if (!func) 
    {
        p_error_str (NOT_A_PROCEDURE, "get_hdw_baseline");     
    }  
    
    /* get the tm's name */
    tm_name = need_expr_arg(string_typ , DEFAULT_TC);

    if(strcmp(tm_name->arg.xpr->value.vals.str.sptr, "digital") != 0)
    {
        need(O_COMMA);
        bank    = need_expr_arg(int_typ, DEFAULT_TC);
        bank->arg.xpr->typ.base_typ = ST_WORD;
        need(O_COMMA);
        iu_name = need_expr_arg(string_typ , DEFAULT_TC);
        need(O_COMMA);
        chan    = need_expr_arg(int_typ, DEFAULT_TC);
        chan->arg.xpr->typ.base_typ = ST_WORD;
    }
    else
    {
        /* these are not used by the bif 
         * this makes use of the existing bif
         */
        bank    = fill_expr_arg (fill_int_expr( ST_WORD, 0 ));
        iu_name = fill_expr_arg (fill_str_expr(""));
        chan    = fill_expr_arg (fill_int_expr( ST_WORD, 0 )); 
    }

    /*get the closing paren*/ 
    need (O_RPAREN);
    tm_name->next = bank;
    bank->next = iu_name;
    iu_name->next = chan;
    /* fill up the expression */ 
    term->typ.base_typ              = ST_WORD; 
    term->value.vals.func->args     = tm_name; 
    term->value.vals.func->proc_no  = F_GET_TM_BASELINE;
}


/*-h-   VOID p_find_object(BOOL func, E_TERM *term)
 * 
 *      BOOL    func   -  YES if function call, NO if procedure call
 *      E_TERM  *term  -  Output expression containing the call info 
 *                        used by the backend
 * 
 *      Parses the find_object BIF call.  
 */ 

VOID p_find_object(BOOL func, E_TERM *term)
{ 
    ARG_LIST *string_arg;
    ARG_LIST *object_type_arg;

    // Error if not a function
    if (!func) 
        p_error_str(NOT_A_PROCEDURE, "find_object");        

    // Get string arg
    string_arg = get_expr_arg(string_typ);
    need(O_RPAREN);

    // Only allow find_object on the lefthand side of an assignment stmt.
    // Otherwise, users can write confusing code, such as:
    //   "if find_object("bin_name") = find_object("search_name") then . . ."
    // If you expect that "bin_name" belongs to a bin object and that
    // "search_name" belongs to a search object, you might thing that the
    // if-condition is always FALSE.  However, if both find_object calls can't 
    // find the desired objects, they will both return 0, so the if-condition 
    // is TRUE.
    if (cur_stmt->s_type != O_GETS)
        {
        p_error_str(GENERIC, 
                    "'find_object' can only be used in stmts of the form: <object_var> = find_object(<name>)");
        }

    // Get object_type arg.  For 'obj = find_object("abc")', this is done by 
    // looking at the object_type of obj.
    VALS vals;
    vals.val = cur_stmt->typ.gets_val.l_value.typ.object_type;
    object_type_arg = get_const_arg(ST_INTEGER, &vals);

    // Hook args together starting with the last arg
    object_type_arg->next = string_arg;
    string_arg->next = NULL;

    // Fill up expression.  term->typ.object_type is set to EV_NOTHING, 
    // which gives a clean error msg for: int_var = find_object("string").  
    // The problem here is that a properly used find_object stmt, such as
    // "<object_var> = find_object(<name>)" gets its object_type from
    // <object_var>.  When variable on the right is not an object, there
    // is no way for find_object to figure out its object_type.  
    // EV_NOTHING tells the err msg to use "object expression" rather
    // than "<object_type> object expression".
    term->typ                      = object_typ; 
    term->typ.object_type          = EV_NOTHING;
    term->value.vals.func->args    = object_type_arg; 
    term->value.vals.func->proc_no = F_FIND_OBJECT;

    // Tell parser to not do an object_type check.  Since the righthand 
    // side of a find_object assignment statement determines the object_type,
    // there is never a conflict!
    cur_stmt->flags = STMT_NO_CHECK_OBJ;
}


// BOBG: Make this an in_line_bif later!!:

/*-h-   VOID p_valid_object(BOOL func, E_TERM *term)
 * 
 *      BOOL    func   -  YES if function call, NO if procedure call
 *      E_TERM  *term  -  Output expression containing the call info 
 *                        used by the backend
 * 
 *      Parses the valid_object BIF call.  
 */ 
VOID p_valid_object(BOOL func, E_TERM *term)
{ 
    ARG_LIST *object_arg;

    // Error if not a function
    if (!func) 
        p_error_str(NOT_A_PROCEDURE, "valid_object");        

    // Parse args
    object_arg = get_expr_arg(object_typ, NO_CHECK);
    need(O_RPAREN);

    // Fill up expression 
    term->typ                      = bool_typ; 
    term->value.vals.func->args    = object_arg; 
    term->value.vals.func->proc_no = F_VALID_OBJECT;
}


/*-h- VOID dsp_meas_frequency (BOOL func, E_TERM *term)
 *********************************************************************************
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the call
 *             
 *
 *********************************************************************************
 */
VOID dsp_meas_frequency (BOOL func, E_TERM *term)
{

    ARG_LIST *t_arr       = NULL ;
    ARG_LIST *samp_freq   = NULL ;
    ARG_LIST *freq_offset = NULL ;
    ARG_LIST *mag_arr     = NULL ;
    ARG_LIST *ph_arr      = NULL ;
    ARG_LIST *flag        = NULL ;
    BOOL      is_phase    = FALSE;

    /* make sure this is a function not a procedure */
    if(!func)
    {
      p_error_str(NOT_A_PROCEDURE, "dsp_meas_freq");  
    }
    /* get input array */
    t_arr       = need_expr_arg(real_array_typ, DEFAULT_TC);
    /* get sampling frequency */
    need (O_COMMA);
    samp_freq   = need_expr_arg(real_typ, DEFAULT_TC);
    samp_freq->arg.xpr = cast_expression(double_typ, samp_freq->arg.xpr, CAST_NUMERIC);
    /* get frequency offset */
    need (O_COMMA);
    freq_offset = need_expr_arg(real_typ, DEFAULT_TC);
    freq_offset->arg.xpr = cast_expression(double_typ, freq_offset->arg.xpr, CAST_NUMERIC);
    /* get output magnitude array */
    need (O_COMMA);
    mag_arr     = need_expr_arg(real_array_typ, DEFAULT_TC);
    if(t_arr->arg.xpr->typ.base_typ != mag_arr->arg.xpr->typ.base_typ)
        p_error_str(GENERIC,"input array and output array must be the same type");
    /* get optional output phase array */
    if(found(O_COMMA))
    {
        ph_arr   = need_expr_arg(real_array_typ, DEFAULT_TC);
        if(t_arr->arg.xpr->typ.base_typ != ph_arr->arg.xpr->typ.base_typ)
            p_error_str(GENERIC,"input array and optional output array must be the same type");
        is_phase = TRUE;
    }
    flag = fill_expr_arg(fill_bool_expr(is_phase));
    need(O_RPAREN);
    t_arr->next = samp_freq;
    samp_freq->next = freq_offset;
    freq_offset->next = mag_arr;
    if(is_phase)
    {
        mag_arr->next = ph_arr;
        ph_arr->next = flag;
    }
    else
        mag_arr->next = flag;
    flag->next = NULL;
    term->typ = dbl_array_typ;
    term->value.vals.func->args = t_arr;
    if(t_arr->arg.xpr->typ.base_typ == ST_FLOAT)
        term->value.vals.func->proc_no = F_MEAS_FREQ_F;
    else
        term->value.vals.func->proc_no = F_MEAS_FREQ_D;

}

    

/*-h- VOID dsp_chan_imbalance (BOOL func, E_TERM *term)
 *********************************************************************************
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      E_TERM      *term       - expression to fill up with the call
 *             
 *
 *********************************************************************************
 */
VOID dsp_chan_imbalance (BOOL func, E_TERM *term)
{

    ARG_LIST *t_arr       = NULL ;
    ARG_LIST *samp_freq   = NULL ;
    ARG_LIST *mag_arr     = NULL ;
    ARG_LIST *res_typ     = NULL ;
    ARG_LIST *use_window  = NULL ;

    /* make sure this is a function not a procedure */
    if(!func)
    {
      p_error_str(NOT_A_PROCEDURE, "dsp_chan_imbal");  
    }
    /* get the input array */
    t_arr       = need_expr_arg(typ_nby_2, DEFAULT_TC);
    /* get sampling frequency */
    need (O_COMMA);
    samp_freq   = need_expr_arg(real_typ, DEFAULT_TC);
    samp_freq->arg.xpr = cast_expression(double_typ, samp_freq->arg.xpr, CAST_NUMERIC);
    /* get output magnitude array */
    need (O_COMMA);
    mag_arr     = need_expr_arg(typ_nby_2, DEFAULT_TC);
    if(t_arr->arg.xpr->typ.base_typ != mag_arr->arg.xpr->typ.base_typ)
        p_error_str(GENERIC,"input array and output array must be the same type");
 
    if(found(O_COMMA))
    {
        res_typ   = need_expr_arg(bool_typ, DEFAULT_TC);
        if(found(O_COMMA))
            use_window = need_expr_arg(bool_typ, DEFAULT_TC);
        else
            use_window = fill_expr_arg(fill_bool_expr(TRUE));
    }
    else
    {
        res_typ    = fill_expr_arg(fill_bool_expr(TRUE));
        use_window = fill_expr_arg(fill_bool_expr(TRUE));
    }
    need(O_RPAREN);
    t_arr->next      = samp_freq;
    samp_freq->next  = mag_arr;
    mag_arr->next    = res_typ;
    res_typ->next    = use_window;
    use_window->next = NULL;
    term->value.vals.func->args = t_arr;
    if(t_arr->arg.xpr->typ.base_typ == ST_FLOAT)
    {   
        term->value.vals.func->proc_no = F_CHAN_IMBAL_F;
        term->typ = flt_array_typ;
    }
    else
    {
        term->value.vals.func->proc_no = F_CHAN_IMBAL_D;
        term->typ = dbl_array_typ;
    }
}


/* -h- VOID p_calc_wave_ac_params (BOOL func, STMT *s)
 * -h- VOID p_calc_eq_wave_ac_params (BOOL func, STMT *s)
 * -h- VOID p_char_wave_ac_params (BOOL func, STMT *s)
 * -h- VOID p_char_eq_wave_ac_params (BOOL func, STMT *s)
 *********************************************************************************
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      STMT        *s          - expression to fill up with the call
 *
 *
 *********************************************************************************
 */
VOID p_calc_wave_ac_params (BOOL func, STMT *s)
{
    ProcFlg flg = FLG_NOT_EITHER;
    /* make sure this is a procedure not a function */
    if(func)
    {
      p_error_str(NOT_A_FUNCTION, "calc_wave_ac_params");
    }
    ParseCalcWaveAcProc( s, flg);
}

VOID p_char_wave_ac_params (BOOL func, STMT *s)
{
    ProcFlg flg = FLG_DO_CHAR;
    /* make sure this is a procedure not a function */
    if(func)
    {
      p_error_str(NOT_A_FUNCTION, "char_wave_ac_params");
    }
    ParseCalcWaveAcProc( s, flg);
}

VOID p_calc_eq_wave_ac_params (BOOL func, STMT *s)
{
    ProcFlg flg = FLG_USE_EQ;
    /* make sure this is a procedure not a function */
    if(func)
    {
      p_error_str(NOT_A_FUNCTION, "calc_wave_ac_params_with_eq");
    }
    ParseCalcWaveAcProc( s, flg);
}

VOID p_char_eq_wave_ac_params (BOOL func, STMT *s)
{
    ProcFlg flg = FLG_DO_BOTH;
    /* make sure this is a procedure not a function */
    if(func)
    {
      p_error_str(NOT_A_FUNCTION, "char_wave_ac_params_with_eq");
    }
    ParseCalcWaveAcProc( s, flg);
}

/*-h- VOID ParseCalcWaveAcProc (STMT *s, ProcFlg flg)
 *********************************************************************************
 *
 *      STMT        *s          - expression to fill up with the call
 *      
 *      ProcFlg     flg         - flag that determine is equalizer applied and/or
 *                                characterization/debug data returned.
 *
 *********************************************************************************
 */
VOID ParseCalcWaveAcProc( STMT *s, ProcFlg flg)
{

    ARG_LIST *in_arr          = NULL;
    ARG_LIST *eq_arr          = NULL;
    ARG_LIST *samples         = NULL;
    ARG_LIST *num_ports       = NULL;
    ARG_LIST *bits_per_wave   = NULL;
    ARG_LIST *dut_bit_rate    = NULL;
    ARG_LIST *num_harmonics   = NULL;
    ARG_LIST *lvl_thresh      = NULL;
    ARG_LIST *preemphasis     = NULL;
    ARG_LIST *out_res         = NULL;
    ARG_LIST *loc_dim1        = NULL;
    ARG_LIST *loc_dim2        = NULL;
    ARG_LIST *use_multisite   = NULL;
    ARG_LIST *do_char         = NULL;
    ARG_LIST *use_eq          = NULL;
    ARG_LIST *pArgList        = NULL;
    LVAL     *lval_out_res_ptr;
    LVAL     *lval_in_arr_ptr;
    DIM_LIST *in_arr_dim;
    DIM_LIST *out_res_dim;
    INT       i, num_in_arr_dims, num_out_res_dims;
    LCOUNT    in_arry_ct;
    TDEF      def_typ = {0, NULL, NULL};

    if (flg==FLG_DO_CHAR || flg==FLG_DO_BOTH) 
	do_char = fill_expr_arg(fill_bool_expr(TRUE));
    else 
	do_char = fill_expr_arg(fill_bool_expr(FALSE));

    /* get input array */
    in_arr       = getf_lval_arg ( all_num_array_typ, ANY_ARRAY );

    if (flg==FLG_USE_EQ || flg==FLG_DO_BOTH) 
    { 
	use_eq = fill_expr_arg(fill_bool_expr(TRUE));
       	/* get eq array of coefficients */
       	need (O_COMMA);
	//must be array of float or double type
	//depending on what in_arr is
	//simple_typ is macro, see symbol_defs.h, that strips multisite and array of modifiers
	def_typ.base_typ = simple_type(in_arr->arg.lval->typ.base_typ);
       	if (def_typ.base_typ == ST_FLOAT)
	    eq_arr = need_expr_arg(std_flt_array_typ,DEFAULT_TC);
       	else
	    eq_arr = need_expr_arg(std_dbl_array_typ,DEFAULT_TC);
	if(is_multisite_type(eq_arr->arg.lval->typ.base_typ) )
            p_error( GENERIC,"2nd argument: eq_coeff array parameter cannot be a multisite type");
    }
    else 
	use_eq = fill_expr_arg(fill_bool_expr(FALSE));

    /* get num samples per waveform */
    need (O_COMMA);
    samples = need_expr_arg(integer_typ, DEFAULT_TC);

    /* get number of channels, for gtoml, this could be 1 to 64 */
    need (O_COMMA);
    num_ports = need_expr_arg(integer_typ, DEFAULT_TC);
    /* get num bits per waveform */
    need (O_COMMA);
    bits_per_wave = need_expr_arg(integer_typ, DEFAULT_TC);
    /* get dut bit rate */
    need (O_COMMA);
    dut_bit_rate = need_expr_arg(real_typ, DEFAULT_TC);
    dut_bit_rate ->arg.xpr = cast_expression(double_typ, dut_bit_rate->arg.xpr, CAST_NUMERIC);

    /* Check for the optional num_harmonics argument. If the argument is an integer,
     * its the num_harmonics, otherwise set num_harmonics to 15 and the argument is the
     * level threshold
     */  
    need (O_COMMA);
    num_harmonics = need_expr_arg(num_typ, DEFAULT_TC);
    if (num_harmonics->arg.lval->typ.base_typ == ST_INTEGER)  /* num_harmonics specified */
        {
        /* get level threshold */
        need (O_COMMA);
        lvl_thresh = need_expr_arg(real_typ, DEFAULT_TC);
        lvl_thresh -> arg.xpr = cast_expression(float_typ, lvl_thresh->arg.xpr, CAST_NUMERIC);
        }
    else if ((num_harmonics->arg.lval->typ.base_typ & ST_REAL) == 0)  /* Bad arg type */
        {
        p_error( GENERIC,"Either an integer num_harmonics or a real level_threshold required here");
        }
    else  /* num_harmonics not specified use 15 */
        {
        lvl_thresh = num_harmonics;  
        lvl_thresh -> arg.xpr = cast_expression(float_typ, lvl_thresh->arg.xpr, CAST_NUMERIC);
        
        num_harmonics = fill_expr_arg(fill_int_expr(ST_INTEGER, 15));
        }
    
    /* check for preemphasis */
    need(O_COMMA);
    preemphasis = need_expr_arg(bool_typ, CAST_NUMERIC);
    /* output results array */
    need(O_COMMA);
    out_res       = need_lval_arg(&std_dbl_array_typ);   //must be double

    need(O_RPAREN);

    // determine dimensional parameters, up to 3 for in_arr and out_res
        lval_in_arr_ptr = in_arr->arg.lval;
        in_arr_dim      = lval_in_arr_ptr->typ.dim;
        for(num_in_arr_dims = 0; in_arr_dim; in_arr_dim = in_arr_dim->next)
        {
            in_arry_ct = in_arr_dim->hi; 
            num_in_arr_dims++; 
        }
/* *********************************************************************************************   
** Should Evaluate number of samples vs. element ct of in_arr at run-time, not at compile.
            if(samples->arg.xpr->value.vals.val > in_arry_ct)
                p_error  (GENERIC, "Samples parameter execeeds size of input array");

********************************************************************************************* */   
        lval_out_res_ptr = out_res->arg.lval;
        out_res_dim      = lval_out_res_ptr->typ.dim;
        for(num_out_res_dims = 0; out_res_dim; out_res_dim = out_res_dim->next)
            num_out_res_dims++; 

    // now do error checking and fill dimensional parameters passed to tc_stack via ARG_LIST
        // first off, based on number of dims, we're working anything from a single dimensional to 3 dimensional array
        if (num_in_arr_dims > 3 || num_out_res_dims > 3)
            p_error (GENERIC, "input and results array can have up to 3 dimensions, (including multisite), max."); 

        // secondly, both in_arr and out_res can either be multisite or not
        if ( is_multisite_type(out_res->arg.lval->typ.base_typ) ^ is_multisite_type(in_arr->arg.lval->typ.base_typ) )
            p_error (GENERIC, "Arg 1 and Arg 6: If one arg is multisite, the other arg must be multisite ");

        // thirdly, in_arr and out_res should have equivalent number of dimensions:
        if (num_in_arr_dims != num_out_res_dims)
            p_error (GENERIC, "input array and output results array must have equivalent dimensions."); 

    // at this point in_arr and out_res are equivalent in dimensions and multisite/not multisite var type

        // check that dim1 and dim2 parameters for in_arr and out_res are equivalent, if num_dims > 1
        if (num_in_arr_dims > 1)
        {
            // reset dim list ptrs
            in_arr_dim      = lval_in_arr_ptr->typ.dim;
            out_res_dim     = lval_out_res_ptr->typ.dim;
            for (i=0;i<(num_in_arr_dims-1); i++, in_arr_dim = in_arr_dim->next, out_res_dim = out_res_dim->next) 
            {
                if (out_res_dim->hi != in_arr_dim->hi)
                    i==1 ? p_error(GENERIC, "dim 1: for input and results arrays not equivalent"):
                           p_error(GENERIC, "dim 2: for input and results arrays not equivalent"); 
            }
            loc_dim1 = fill_expr_arg(fill_int_expr(ST_INTEGER,lval_in_arr_ptr->typ.dim->hi)); //1st dimension
            //could be multisite and multichannel, or just multisite, or just multichannel
        }
        else
            loc_dim1 = fill_expr_arg(fill_int_expr(ST_INTEGER,1)); //1st dimension determined in bif

        if (num_in_arr_dims == 3) //3 dimensional array, may or may not be multisite
            loc_dim2 = fill_expr_arg(fill_int_expr(ST_INTEGER,lval_in_arr_ptr->typ.dim->next->hi)); //2nd dimension
    
        if (num_in_arr_dims <= 2) //loc_dim2 is set to 1, actual number of sample set elements determined in bif
            loc_dim2 = fill_expr_arg(fill_int_expr(ST_INTEGER,1)); //not sure if multi-site yet....

        if (is_multisite_type(in_arr->arg.xpr->typ.base_typ))
            use_multisite = fill_expr_arg(fill_bool_expr(TRUE));
        else 
            use_multisite = fill_expr_arg(fill_bool_expr(FALSE));


    /* assemble the arg list */
    if (flg==FLG_USE_EQ || flg==FLG_DO_BOTH) 
    {
    tsc_link_al (pArgList, 15, in_arr, samples, num_ports, bits_per_wave, dut_bit_rate, num_harmonics, lvl_thresh, preemphasis,
                 out_res,use_multisite,loc_dim1,loc_dim2, do_char, use_eq, eq_arr); //use_eq must be true
    }
    else
    {
    tsc_link_al (pArgList, 14, in_arr, samples, num_ports, bits_per_wave, dut_bit_rate, num_harmonics, lvl_thresh, preemphasis,
                 out_res,use_multisite,loc_dim1,loc_dim2, do_char, use_eq);  //use_eq must be false
    }
    assert (pArgList != NULL);

    /*fill up the statement definition*/
    s->s_type = PROC_CALL;
    s->typ.proc.typ.base_typ = 0;
    s->typ.proc.args = pArgList;
    s->typ.proc.proc_no = ((in_arr->arg.lval->typ.base_typ & (ST_FLOAT | ST_DOUBLE)) == ST_FLOAT) ? F_GTOML_WAVE_F : F_GTOML_WAVE_D;
}

/*-h- VOID p_calc_rand_jit (BOOL func, STMT *s)
 *-h- VOID p_char_rand_jit (BOOL func, STMT *s)
 *********************************************************************************
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      STMT        *s          - expression to fill up with the call
 *
 *
 *********************************************************************************
 */
VOID p_calc_rand_jit (BOOL func, STMT *s)
{
    ProcFlg flg = FLG_NOT_EITHER;
    /* make sure this is a procedure not a function */
    if(func)
    {
      p_error_str(NOT_A_FUNCTION, "calc_random_jitter");
    }
    ParseCalcRandJitProc( s, flg);
}

VOID p_char_rand_jit (BOOL func, STMT *s)
{
    ProcFlg flg = FLG_DO_CHAR;
    /* make sure this is a procedure not a function */
    if(func)
    {
      p_error_str(NOT_A_FUNCTION, "char_random_jitter");
    }
    ParseCalcRandJitProc( s, flg);
}

/*-h- VOID ParseCalcRandJitProc (STMT *s, ProcFlg flg)
 *********************************************************************************
 *
 *      STMT        *s          - expression to fill up with the call
 *      
 *      ProcFlg     flg         - flag that determine is equalizer applied and/or
 *                                characterization/debug data returned.
 *
 *********************************************************************************
 */
VOID ParseCalcRandJitProc (STMT *s, ProcFlg flg)
{
    ARG_LIST *in_arr          = NULL ;
    ARG_LIST *samples         = NULL ;
    ARG_LIST *num_ports       = NULL ;
    ARG_LIST *bits_per_wave   = NULL ;
    ARG_LIST *dut_bit_rate    = NULL ;
    ARG_LIST *harmonic_cutoff = NULL ;
    ARG_LIST *lvl_thresh      = NULL ;
    ARG_LIST *out_res         = NULL ;
    ARG_LIST *loc_dim1        = NULL;
    ARG_LIST *loc_dim2        = NULL;
    ARG_LIST *use_multisite   = NULL;
    ARG_LIST *do_char         = NULL;
    ARG_LIST *pArgList        = NULL;
    LVAL     *lval_out_res_ptr;
    LVAL     *lval_in_arr_ptr;
    DIM_LIST *in_arr_dim;
    DIM_LIST *out_res_dim;
    INT       i, num_in_arr_dims, num_out_res_dims;
    LCOUNT    in_arry_ct;

    if (flg == FLG_DO_CHAR) 
	do_char = fill_expr_arg(fill_bool_expr(TRUE));
    else 
	do_char = fill_expr_arg(fill_bool_expr(FALSE));

    /* get input array */
    in_arr       = getf_lval_arg ( all_num_array_typ, ANY_ARRAY );
        lval_in_arr_ptr = in_arr->arg.lval;
        in_arr_dim      = lval_in_arr_ptr->typ.dim;
        for(num_in_arr_dims = 0; in_arr_dim; in_arr_dim = in_arr_dim->next)
        {
            in_arry_ct = in_arr_dim->hi;
            num_in_arr_dims++; 
        }

    /* get num samples per waveform */
    need (O_COMMA);
    samples = need_expr_arg(integer_typ, DEFAULT_TC);
    /* get number of channels, for gtoml, this could be 1 to 64 */
    need (O_COMMA);
    num_ports = need_expr_arg(integer_typ, DEFAULT_TC);
    /* get num bits per waveform */
    need (O_COMMA);
    bits_per_wave = need_expr_arg(integer_typ, DEFAULT_TC);
    /* get dut bit rate */
    need (O_COMMA);
    dut_bit_rate = need_expr_arg(real_typ, DEFAULT_TC);
    dut_bit_rate ->arg.xpr = cast_expression(double_typ, dut_bit_rate->arg.xpr, CAST_NUMERIC);
    /* get low pass frequency bin cutoff value */
    need (O_COMMA);
    harmonic_cutoff = need_expr_arg(integer_typ, DEFAULT_TC);
    /* get level threshold */
    need (O_COMMA);
    lvl_thresh = need_expr_arg(real_typ, DEFAULT_TC);
    lvl_thresh -> arg.xpr = cast_expression(float_typ, lvl_thresh->arg.xpr, CAST_NUMERIC);
    /* output result */
    need(O_COMMA);
    out_res = (num_in_arr_dims == 1)? need_lval_arg(&double_typ, SCALAR):   //must be double
        need_lval_arg(&std_dbl_array_typ);   //must be double array

    need(O_RPAREN);
    
/* *********************************************************************************************   
** Should Evaluate number of samples vs. element ct of in_arr at run-time, not at compile.
    if(samples->arg.xpr->value.vals.val > in_arry_ct)
        p_error  (GENERIC, "Samples parameter execeeds size of input array");
********************************************************************************************* */   

    if (num_in_arr_dims > 1) {
    // determine dimensional parameters, up to 3 for in_arr and out_res

        lval_out_res_ptr = out_res->arg.lval;
        out_res_dim      = lval_out_res_ptr->typ.dim;
        for(num_out_res_dims = 0; out_res_dim; out_res_dim = out_res_dim->next)
            num_out_res_dims++; 

    // now do error checking and fill dimensional parameters passed to tc_stack via ARG_LIST
        // first off, based on number of dims, we're working anything from a single dimensional to 3 dimensional array
        if (num_in_arr_dims > 3)
            p_error (GENERIC, "input array exceeds 3 dimensions and/or results array exceeds 2 dimensions."); 

        // secondly, both in_arr and out_res can either be multisite or not
        if ( is_multisite_type(out_res->arg.lval->typ.base_typ) ^ is_multisite_type(in_arr->arg.lval->typ.base_typ) )
            p_error (GENERIC, "Arg 1 and Arg 5: If one arg is multisite, the other arg must be multisite ");

        // thirdly, in_arr and out_res should have equivalent number of dimensions if > 1, i.e. multisite:
        if ((num_in_arr_dims-1) != num_out_res_dims)
            p_error (GENERIC, "input array and output results array must have equivalent dimensions."); 

    // at this point in_arr and out_res are equivalent in dimensions and multisite/not multisite var type

        // check that dim1 and dim2 parameters for in_arr and out_res are equivalent, if num_dims > 1
        if (num_in_arr_dims > 1)
        {
            // reset dim list ptrs
            in_arr_dim      = lval_in_arr_ptr->typ.dim;
            out_res_dim     = lval_out_res_ptr->typ.dim;
            for (i=0;i<(num_in_arr_dims-1); i++, in_arr_dim = in_arr_dim->next, out_res_dim = out_res_dim->next) 
            {
                if (out_res_dim->hi != in_arr_dim->hi)
                    i==1 ? p_error(GENERIC, "dim 1: for input and results arrays not equivalent"):
                           p_error(GENERIC, "dim 2: for input and results arrays not equivalent"); 
            }
            loc_dim1 = fill_expr_arg(fill_int_expr(ST_INTEGER,lval_in_arr_ptr->typ.dim->hi)); //1st dimension
        }
        else
            loc_dim1 = fill_expr_arg(fill_int_expr(ST_INTEGER,1)); //1st dimension determined in bif

        if (num_in_arr_dims == 3) //3 dimensional array, may or may not be multisite
            loc_dim2 = fill_expr_arg(fill_int_expr(ST_INTEGER,lval_in_arr_ptr->typ.dim->next->hi)); //2nd dimension
    
        if (num_in_arr_dims <= 2) //loc_dim2 is set to 1, actual number of sample set elements determined in bif
            loc_dim2 = fill_expr_arg(fill_int_expr(ST_INTEGER,1)); //not sure if multi-site yet....

        if (is_multisite_type(in_arr->arg.xpr->typ.base_typ))
            use_multisite = fill_expr_arg(fill_bool_expr(TRUE));
        else 
            use_multisite = fill_expr_arg(fill_bool_expr(FALSE));
    }
    else
    {
        loc_dim1 = fill_expr_arg(fill_int_expr(ST_INTEGER,1)); //1st dimension determined in bif
        loc_dim2 = fill_expr_arg(fill_int_expr(ST_INTEGER,1)); 
        use_multisite = fill_expr_arg(fill_bool_expr(FALSE));  //not multisite
    }

    /* assemble the arg list */
    tsc_link_al (pArgList, 12, in_arr, samples, num_ports, bits_per_wave, dut_bit_rate, harmonic_cutoff, 
	    lvl_thresh, use_multisite, loc_dim1, loc_dim2, out_res, do_char);  // are returning characterization and/or debug data?
    assert (pArgList != NULL);


    /*fill up the statement definition*/
    s->s_type = PROC_CALL;
    s->typ.proc.typ.base_typ = 0;
    s->typ.proc.args = pArgList;
    s->typ.proc.proc_no = ((in_arr->arg.xpr->typ.base_typ & (ST_FLOAT|ST_DOUBLE)) == ST_FLOAT) ? F_GTOML_RAND_JIT_F : F_GTOML_RAND_JIT_D;
}

/*-h- VOID p_calc_eye_ddj (BOOL func, STMT *s)
 *-h- VOID p_calc_eq_eye_ddj (BOOL func, STMT *s)
 *-h- VOID p_char_eye_ddj (BOOL func, STMT *s)
 *-h- VOID p_char_eq_eye_ddj (BOOL func, STMT *s)
 *********************************************************************************
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      STMT        *s          - expression to fill up with the call
 *
 *
 *********************************************************************************
 */
VOID p_calc_eye_ddj (BOOL func, STMT *s)
{
    ProcFlg flg = FLG_NOT_EITHER;
    /* make sure this is a procedure not a function */
    if(func)
    {
      p_error_str(NOT_A_FUNCTION, "calc_eye_ddj");
    }
    ParseCalcEyeDdjProc( s, flg);
}

VOID p_calc_eq_eye_ddj (BOOL func, STMT *s)
{
    ProcFlg flg = FLG_USE_EQ;
    /* make sure this is a procedure not a function */
    if(func)
    {
      p_error_str(NOT_A_FUNCTION, "calc_eye_ddj_with_eq");
    }
    ParseCalcEyeDdjProc( s, flg);
}

VOID p_char_eye_ddj (BOOL func, STMT *s)
{
    ProcFlg flg = FLG_DO_CHAR;
    /* make sure this is a procedure not a function */
    if(func)
    {
      p_error_str(NOT_A_FUNCTION, "char_eye_ddj");
    }
    ParseCalcEyeDdjProc( s, flg);
}

VOID p_char_eq_eye_ddj (BOOL func, STMT *s)
{
    ProcFlg flg = FLG_DO_BOTH;
    /* make sure this is a procedure not a function */
    if(func)
    {
      p_error_str(NOT_A_FUNCTION, "char_eye_ddj_with_eq");
    }
    ParseCalcEyeDdjProc( s, flg);
}

/*-h- VOID ParseCalcEyeDdjProc (STMT *s, ProcFlg flg)
 *********************************************************************************
 *
 *      STMT        *s          - expression to fill up with the call
 *      
 *      ProcFlg     flg         - flag that determine is equalizer applied and/or
 *                                characterization/debug data returned.
 *
 *********************************************************************************
 */
VOID ParseCalcEyeDdjProc(STMT *s, ProcFlg flg)
{
    ARG_LIST *in_arr           = NULL;
    ARG_LIST *num_ports        = NULL;
    ARG_LIST *eq_arr           = NULL;
    ARG_LIST *dut_bit_rate     = NULL;
    ARG_LIST *highest_harmonic = NULL; //spr118118: added integer parameter to define highest waveform harmonic
    ARG_LIST *bits_per_wave    = NULL;
    ARG_LIST *samples_per_bit  = NULL;
    ARG_LIST *edges_per_wave   = NULL;
    ARG_LIST *data_out         = NULL;
    ARG_LIST *ddj_pts          = NULL;
    ARG_LIST *out_res          = NULL;
    ARG_LIST *loc_dim1         = NULL;
    ARG_LIST *loc_dim2         = NULL;
    ARG_LIST *use_multisite    = NULL;
    ARG_LIST *do_char          = NULL;
    ARG_LIST *use_eq           = NULL;
    ARG_LIST *pArgList         = NULL;
    LVAL     *lval_ptr;
    LVAL     *lval_out_res_ptr;
    LVAL     *lval_in_arr_ptr;
    LVAL     *lval_data_out_ptr;
    LVAL     *lval_ddj_pts_ptr;
    DIM_LIST *edges_per_wave_dim;
    DIM_LIST *in_arr_dim;
    DIM_LIST *out_res_dim;
    DIM_LIST *ddj_pts_dim;
    DIM_LIST *data_out_dim;
    INT       i, num_in_arr_dims, num_out_res_dims;
    INT       num_data_out_dims, num_ddj_pts_dims;
    INT       num_edges_per_wave_dims;
    LCOUNT    in_arr_ct, ddj_pts_ct, data_out_ct;
    TDEF      def_typ = {0, NULL, NULL};

    if (flg == FLG_DO_CHAR || flg == FLG_DO_BOTH) 
	do_char = fill_expr_arg(fill_bool_expr(TRUE));
    else
	do_char = fill_expr_arg(fill_bool_expr(FALSE));

    /* get input array */
    in_arr       = getf_lval_arg ( all_num_array_typ, ANY_ARRAY );

    //check for use of equalizer
    if (flg == FLG_USE_EQ || flg == FLG_DO_BOTH)
    {
	use_eq = fill_expr_arg(fill_bool_expr(TRUE));
        need (O_COMMA);
       	//must be array of float or double type
	//depending on what in_arr is
	//simple_typ is macro, see symbol_defs.h, that strips multisite and array of modifiers
	def_typ.base_typ = simple_type(in_arr->arg.lval->typ.base_typ);
       	if (def_typ.base_typ == ST_FLOAT)
	    eq_arr = need_expr_arg(std_flt_array_typ,DEFAULT_TC);
       	else
	    eq_arr = need_expr_arg(std_dbl_array_typ,DEFAULT_TC);
	if(is_multisite_type(eq_arr->arg.lval->typ.base_typ) )
            p_error( GENERIC,"2nd argument: eq_coeff array parameter cannot be a multisite type");
    }
    else
	use_eq = fill_expr_arg(fill_bool_expr(FALSE));

    /* get number of channels, for gtoml, this could be 1 to 64 */
    need (O_COMMA);
    num_ports = need_expr_arg(integer_typ, DEFAULT_TC);

    // determine dimensional parameters, up to 3 for in_arr
        lval_in_arr_ptr = in_arr->arg.lval;
        in_arr_dim      = lval_in_arr_ptr->typ.dim;
        for(num_in_arr_dims = 0; in_arr_dim; in_arr_dim = in_arr_dim->next)
        {
            in_arr_ct = in_arr_dim->hi;
            num_in_arr_dims++; 
        }

    /* get dut bit rate */
    need (O_COMMA);
    dut_bit_rate = need_expr_arg(real_typ, DEFAULT_TC);
    dut_bit_rate ->arg.xpr = cast_expression(double_typ, dut_bit_rate->arg.xpr, CAST_NUMERIC);
    /* get num bits per waveform */
    need (O_COMMA);
    bits_per_wave = need_expr_arg(integer_typ, DEFAULT_TC);
    /* get num samples per bit */
    need (O_COMMA);
    samples_per_bit = need_expr_arg(integer_typ, DEFAULT_TC);
    /* get highest waveform harmonic */
    need (O_COMMA);
    highest_harmonic = need_expr_arg(integer_typ, DEFAULT_TC); // could be edges_per_wave
    /* a little convoluted here, highest_harmonic is optional, if not entered, then last integer parameter
       was really edges_per_wave and the parameter data type currently being evaluated should be an array of
       float or double.  if highest_harmonic is not entered, it's forced to be 9. spr118118
    */
    /* get num edges per waveform */
    need (O_COMMA);
    edges_per_wave = need_expr_arg(all_num_array_typ, SCALAR); // could be data_out if highest_harmonic not entered
        lval_ptr = edges_per_wave->arg.lval;
        edges_per_wave_dim      = lval_ptr->typ.dim;
	for(num_edges_per_wave_dims=0; edges_per_wave_dim; edges_per_wave_dim=edges_per_wave_dim->next) {num_edges_per_wave_dims++;}
    // or, more to point, could a real array instead of an integer
    if ( (edges_per_wave->arg.lval->typ.base_typ & ST_INTEGER) == ST_INTEGER && num_edges_per_wave_dims == 0)  /* highest_harmonic was specified */
        {
        /* data_out array for eye test*/
        need(O_COMMA);
        data_out       = need_lval_arg(&all_num_array_typ, ANY_ARRAY);   //can be either float or double
        }
    else  /* highest_harmonic not specified use 9, also, edges_per_waveform is really data_out, so we have some swapping to do */
        {
        data_out = edges_per_wave;  
        edges_per_wave = highest_harmonic;
        
        highest_harmonic = fill_expr_arg(fill_int_expr(ST_INTEGER, 9));
        }
    edges_per_wave ->arg.xpr = cast_expression(integer_typ, edges_per_wave->arg.xpr, CAST_NUMERIC);
    // determine dimensional parameters, up to 3 for data_out
        lval_data_out_ptr = data_out->arg.lval;
        data_out_dim      = lval_data_out_ptr->typ.dim;
        for(num_data_out_dims = 0; data_out_dim; data_out_dim = data_out_dim->next)
        {
            data_out_ct = data_out_dim->hi;
            num_data_out_dims++; 
        }

    /* ddj_pts array */
    need(O_COMMA);
    ddj_pts       = need_lval_arg(&all_num_array_typ, ANY_ARRAY);   //can be either float or double
    // determine dimensional parameters, up to 3 for ddj_pts
        lval_ddj_pts_ptr = ddj_pts->arg.lval;
        ddj_pts_dim      = lval_ddj_pts_ptr->typ.dim;
        for(num_ddj_pts_dims = 0; ddj_pts_dim; ddj_pts_dim = ddj_pts_dim->next)
        {
            ddj_pts_ct = ddj_pts_dim->hi;
            num_ddj_pts_dims++; 
        }

    /* output results array */
    need(O_COMMA);
    out_res       = need_lval_arg(&std_dbl_array_typ);   //must be double
    // determine dimensional parameters, up to 3 for out_res
        lval_out_res_ptr = out_res->arg.lval;
        out_res_dim      = lval_out_res_ptr->typ.dim;
        for(num_out_res_dims = 0; out_res_dim; out_res_dim = out_res_dim->next)
            num_out_res_dims++; 

    need(O_RPAREN);

    // establish sufficient number of samples in in_arry, ddj_pts and data_out
/* *********************************************************************************************   
** Should Evaluate number of samples vs. element ct of in_arry, ddj_pts and data_out at run-time, not at compile.
    if ( ( (samples_per_bit->arg.xpr->value.vals.val) * (bits_per_wave->arg.xpr->value.vals.val) ) > in_arr_ct)
        p_error (GENERIC, "input array size must be >= to bits_per_waveform*samples_per_bit");

    if ( ( (samples_per_bit->arg.xpr->value.vals.val) * (bits_per_wave->arg.xpr->value.vals.val) ) > data_out_ct)
        p_error (GENERIC, "eye test output array size must be >= to bits_per_waveform*samples_per_bit");

    if (edges_per_wave->arg.xpr->value.vals.val > ddj_pts_ct)
        p_error (GENERIC, "ddj pts output array size must be >= to edges_per_wave");
********************************************************************************************* */   

    //input array, data out, and ddj_pts must all be same array type
    //a=b=c...
    if(in_arr->arg.xpr->typ.base_typ != data_out->arg.lval->typ.base_typ
       && data_out->arg.lval->typ.base_typ != ddj_pts->arg.lval->typ.base_typ)
    {
        p_error( GENERIC,"Parameters: sampleset,  eye_test_waveform and ddj_pts must be of the same type");
    }

    // now do error checking and fill dimensional parameters passed to tc_stack via ARG_LIST
        // first off, based on number of dims, we're working anything from a single dimensional to 3 dimensional array
        if (num_in_arr_dims > 3 || num_out_res_dims > 3 || num_ddj_pts_dims > 3 || num_data_out_dims > 3)
            p_error (GENERIC, "sampleset, ddj_pts, data_out and results arrays can have up to 3 dimensions, (including multisite), max."); 

        // secondly, both in_arr and out_res can either be multisite or not
        if ((is_multisite_type(out_res->arg.lval->typ.base_typ) ^ is_multisite_type(in_arr->arg.lval->typ.base_typ)) ||
            (is_multisite_type(out_res->arg.lval->typ.base_typ) ^ is_multisite_type(ddj_pts->arg.lval->typ.base_typ)) ||
            (is_multisite_type(out_res->arg.lval->typ.base_typ) ^ is_multisite_type(data_out->arg.lval->typ.base_typ)) )
            p_error (GENERIC, "sampleset, ddj_pts, data_out and results: If one arg is multisite, the other args must be multisite ");

        // thirdly, in_arr and out_res should have equivalent number of dimensions:
        if (num_in_arr_dims != num_out_res_dims || num_in_arr_dims != num_ddj_pts_dims || num_in_arr_dims != num_data_out_dims)
            p_error (GENERIC, "sampleset, ddj_pts, data_out arrays and output results array must have equivalent dimension(s)."); 

    // at this point in_arr, ddj_pts, data_out and out_res are equivalent in dimensions and multisite/not multisite var type

        // check that dim1 and dim2 parameters for in_arr, ddj_pts, data_out and out_res are equivalent, if num_dims > 1
        if (num_in_arr_dims > 1)
        {
            // reset dim list ptrs
            in_arr_dim      = lval_in_arr_ptr->typ.dim;
            out_res_dim     = lval_out_res_ptr->typ.dim;
            data_out_dim     = lval_data_out_ptr->typ.dim;
            ddj_pts_dim     = lval_ddj_pts_ptr->typ.dim;
            for (i=0;i<(num_in_arr_dims-1); i++,
                in_arr_dim = in_arr_dim->next, ddj_pts_dim = ddj_pts_dim->next, data_out_dim = data_out_dim->next,
                out_res_dim = out_res_dim->next) 
            {
                if (out_res_dim->hi != in_arr_dim->hi )
                    i==1 ? p_error(GENERIC, "dim 1: for sampleset and results arrays are not all equivalent"):
                           p_error(GENERIC, "dim 2: for sampleset and results arrays are not all equivalent");
                if ( in_arr_dim->hi != ddj_pts_dim->hi)
                    i==1 ? p_error(GENERIC, "dim 1: for sampleset and ddj_pts arrays are not all equivalent"):
                           p_error(GENERIC, "dim 2: for sampleset and ddj_pts arrays are not all equivalent");
                if ( in_arr_dim->hi != data_out_dim->hi)
                    i==1 ? p_error(GENERIC, "dim 1: for sampleset and data_out arrays are not all equivalent"):
                           p_error(GENERIC, "dim 2: for sampleset and data_out arrays are not all equivalent");
            }
            loc_dim1 = fill_expr_arg(fill_int_expr(ST_INTEGER,lval_in_arr_ptr->typ.dim->hi)); //1st dimension
        }
        else
            loc_dim1 = fill_expr_arg(fill_int_expr(ST_INTEGER,1)); //1st dimension determined in bif

        if (num_in_arr_dims == 3) //3 dimensional array, may or may not be multisite
            loc_dim2 = fill_expr_arg(fill_int_expr(ST_INTEGER,lval_in_arr_ptr->typ.dim->next->hi)); //2nd dimension
    
        if (num_in_arr_dims <= 2) //loc_dim2 is set to 1, actual number of sample set elements determined in bif
            loc_dim2 = fill_expr_arg(fill_int_expr(ST_INTEGER,1)); //not sure if multi-site yet....

        if (is_multisite_type(in_arr->arg.xpr->typ.base_typ))
            use_multisite = fill_expr_arg(fill_bool_expr(TRUE));
        else 
            use_multisite = fill_expr_arg(fill_bool_expr(FALSE));

    /* assemble the arg list */
    if (flg == FLG_USE_EQ || flg == FLG_DO_BOTH)
    {
       	tsc_link_al (pArgList, 16, in_arr, num_ports, dut_bit_rate, bits_per_wave, samples_per_bit, highest_harmonic, edges_per_wave, data_out, ddj_pts,
        out_res, use_multisite, loc_dim1, loc_dim2, do_char, use_eq, eq_arr);
    }
    else
    {
       	tsc_link_al (pArgList, 15, in_arr, num_ports, dut_bit_rate, bits_per_wave, samples_per_bit, highest_harmonic, edges_per_wave, data_out, ddj_pts,
        out_res, use_multisite, loc_dim1, loc_dim2, do_char, use_eq);  //not using equalizer, should be false, so not passing array
    }
 assert (pArgList != NULL);

    /*fill up the statement definition*/
    s->s_type = PROC_CALL;
    s->typ.proc.typ.base_typ = 0;
    s->typ.proc.args = pArgList;
    s->typ.proc.proc_no = ((in_arr->arg.xpr->typ.base_typ & (ST_FLOAT | ST_DOUBLE)) == ST_FLOAT) ? F_GTOML_EYE_DDJ_F : F_GTOML_EYE_DDJ_D;
}

/*-h- VOID p_calc_tj_ber (BOOL func, STMT *s)
 *-h- VOID p_char_tj_ber (BOOL func, STMT *s)
 *********************************************************************************
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      STMT        *s          - expression to fill up with the call
 *
 *
 *********************************************************************************
 */
VOID p_calc_tj_ber (BOOL func, STMT *s)
{
    ProcFlg flg = FLG_NOT_EITHER;
    /* make sure this is a procedure not a function */
    if(func)
    {
      p_error_str(NOT_A_FUNCTION, "calc_total_jitter");
    }
    ParseCalcTjBerProc( s, flg);
}

VOID ParseCalcTjBerProc(STMT *s, ProcFlg flg)
{
    ARG_LIST *num_ports       = NULL;
    ARG_LIST *bathtub_steps   = NULL;
    ARG_LIST *bits_per_wave   = NULL;
    ARG_LIST *num_edges       = NULL;
    ARG_LIST *bit_error_rate  = NULL;
    ARG_LIST *dut_bit_rate    = NULL;
    ARG_LIST *rand_jit_rms    = NULL;
    ARG_LIST *periodic_jitter = NULL;
    ARG_LIST *ddj_pts         = NULL;
    ARG_LIST *bathtub         = NULL;
    ARG_LIST *out_res         = NULL;
    ARG_LIST *loc_dim1        = NULL;
    ARG_LIST *loc_dim2        = NULL;
    ARG_LIST *use_multisite   = NULL;
    ARG_LIST *do_char         = NULL;
    ARG_LIST *pArgList        = NULL;
    LVAL     *lval_out_res_ptr = NULL;
    LVAL     *lval_bathtub_ptr = NULL;
    LVAL     *lval_ddj_pts_ptr =NULL;
    LVAL     *lval_rand_jit_rms_ptr =NULL;
    LVAL     *lval_per_jit_pp_ptr =NULL;
    DIM_LIST *bathtub_dim =NULL;
    DIM_LIST *out_res_dim =NULL;
    DIM_LIST *ddj_pts_dim =NULL;
    DIM_LIST *rand_jit_rms_dim =NULL;
    DIM_LIST *per_jit_pp_dim =NULL;
    INT       i, num_bathtub_dims=0, num_ddj_pts_dims=0, num_rand_jit_rms_dims=0, num_out_res_dims=0;
    INT       num_per_jit_pp_dims=0;
    LCOUNT    ddj_pts_ct, element_ct;
    BOOL      not_all_same_site_type, equivalent_dims;

    if (flg == FLG_DO_CHAR) 
	do_char = fill_expr_arg(fill_bool_expr(TRUE));
    else
	do_char = fill_expr_arg(fill_bool_expr(FALSE));

    /* get number of channels, for gtoml, this could be 1 to 64 */
    num_ports = need_expr_arg(integer_typ, DEFAULT_TC);
    /* get num bathtub steps */
    need (O_COMMA);
    bathtub_steps = need_expr_arg(integer_typ, DEFAULT_TC);
    /* get num bits per waveform */
    need (O_COMMA);
    bits_per_wave = need_expr_arg(integer_typ, DEFAULT_TC);
    /* get number of edges per waveform */
    need (O_COMMA);
    num_edges = need_expr_arg(integer_typ, DEFAULT_TC);
    /* get bit error rate */
    need (O_COMMA);
    bit_error_rate = need_expr_arg(real_typ, DEFAULT_TC);
    bit_error_rate ->arg.xpr = cast_expression(double_typ, bit_error_rate->arg.xpr, CAST_NUMERIC);
    /* get dut bit rate */
    need (O_COMMA);
    dut_bit_rate = need_expr_arg(real_typ, DEFAULT_TC);
    dut_bit_rate ->arg.xpr = cast_expression(double_typ, dut_bit_rate->arg.xpr, CAST_NUMERIC);
    /* ddj_pts array */
    need(O_COMMA);
    ddj_pts       = getf_lval_arg(all_num_array_typ, ANY_ARRAY);   //can be either float or double
    // determine dimensional parameters ddj_pts
        lval_ddj_pts_ptr = ddj_pts->arg.lval;
        ddj_pts_dim      = lval_ddj_pts_ptr->typ.dim;
        for(num_ddj_pts_dims = 0; ddj_pts_dim; ddj_pts_dim = ddj_pts_dim->next)
        {
            ddj_pts_ct = ddj_pts_dim->hi;
            num_ddj_pts_dims++; 
        }
/* *********************************************************************************************   
** Should Evaluate number of samples vs. element ct of ddj_pts at run-time, not at compile.
        edges_per_wave = bits_per_wave->arg.xpr->value.vals.val % 2 + bits_per_wave->arg.xpr->value.vals.val/2;
        if (ddj_pts_ct < edges_per_wave)
            p_error (GENERIC, "size of ddj_pts array must be greater than bits_per_wave/2");
********************************************************************************************* */   

    /* get rj rms */
    need (O_COMMA);
    if (num_ddj_pts_dims == 1)
    {
        rand_jit_rms = need_expr_arg(double_typ, DEFAULT_TC);
    }
    else 
    {
        rand_jit_rms = getf_lval_arg(std_dbl_array_typ, ANY_ARRAY);
        lval_rand_jit_rms_ptr = rand_jit_rms->arg.lval;
        rand_jit_rms_dim      = lval_rand_jit_rms_ptr->typ.dim;
        for(num_rand_jit_rms_dims = 0; rand_jit_rms_dim; rand_jit_rms_dim = rand_jit_rms_dim->next)
            num_rand_jit_rms_dims++; 

    }
    /*  can have either periodic jitter or bathtub array as next paramter.
	both can be multisite, multiport, but pj is scalar, whereas bathtub is an array.
	so first check for multisite, then multiport, and then whether it's scalar or not. */
//mark here now....    
    need(O_COMMA);
    periodic_jitter = need_expr_arg(all_num_array_typ, SCALAR);
    lval_per_jit_pp_ptr = periodic_jitter->arg.lval;
    per_jit_pp_dim      = lval_per_jit_pp_ptr->typ.dim;
	    for(num_per_jit_pp_dims = 0; per_jit_pp_dim; per_jit_pp_dim = per_jit_pp_dim->next)
	    {
		element_ct = per_jit_pp_dim->hi;
		num_per_jit_pp_dims++; 
	    }

    /* bathtub array */
                need(O_COMMA);
		bathtub       = need_lval_arg(&all_num_array_typ, ANY_ARRAY);   //can be either float or double



    /* output results array */
    if (found(O_COMMA))
    {
	out_res       = need_lval_arg(&std_dbl_array_typ);   //must be double
	flg = FLG_DO_CHAR;
	do_char = fill_expr_arg(fill_bool_expr(TRUE));
    }
    else  //not using periodic jitter component, flg = FLG_NOT_EITHER
    {
	flg = FLG_NOT_EITHER;
	do_char = fill_expr_arg(fill_bool_expr(FALSE));
	out_res = bathtub;
	bathtub = periodic_jitter;
	// now, out_res must be a double array type.
	//if ( (out_res->arg.lval->typ.base_typ & (ST_DOUBLE | ST_ARRAY_OF)) == (ST_DOUBLE | ST_ARRAY_OF) )
	if ( (out_res->arg.lval->typ.base_typ & ST_DOUBLE ) == ST_DOUBLE )
	{
	   if ( (out_res->arg.lval->typ.base_typ | ST_MULTISITE) & (ST_MULTISITE | ST_ARRAY_OF) != (ST_MULTISITE | ST_ARRAY_OF) ) 
	        p_error(GENERIC, "output results must be a double array type");

	}
	else
	    p_error(GENERIC, "output results must be a double array type");
	// now, bathtub must be an array type.
	if ( (bathtub->arg.lval->typ.base_typ | ST_MULTISITE) & (ST_ARRAY_OF | ST_MULTISITE)  != (ST_ARRAY_OF | ST_MULTISITE) )
	    p_error(GENERIC, "bathtub must be a double array type");
    }

    need(O_RPAREN);

    //ddj_pts and bathtub must be same array type
    if(ddj_pts->arg.xpr->typ.base_typ != bathtub->arg.lval->typ.base_typ)
    {
        p_error( GENERIC,"Parameter 5th and 7th must be of the same type");
    }

    if (num_ddj_pts_dims > 1) 
    {
    // determine dimensional parameters, up to 3 for bathtub and out_res
        lval_bathtub_ptr = bathtub->arg.lval;
        bathtub_dim      = lval_bathtub_ptr->typ.dim;
        for(num_bathtub_dims = 0; bathtub_dim; bathtub_dim = bathtub_dim->next)
            num_bathtub_dims++; 

        lval_out_res_ptr = out_res->arg.lval;
        out_res_dim      = lval_out_res_ptr->typ.dim;
        for(num_out_res_dims = 0; out_res_dim; out_res_dim = out_res_dim->next)
            num_out_res_dims++; 

    // now do error checking and fill dimensional parameters passed to tc_stack via ARG_LIST
        // first off, based on number of dims, we're working anything from a single dimensional to 3 dimensional array
        equivalent_dims = num_bathtub_dims <= 3 || num_out_res_dims <= 3 || num_ddj_pts_dims <= 3 || num_rand_jit_rms_dims <= 2;
	if (flg==FLG_DO_CHAR) equivalent_dims = equivalent_dims || num_per_jit_pp_dims <= 2;
	if (!equivalent_dims)
	{
            flg==FLG_DO_CHAR ? 
		p_error (GENERIC, "ddj_pts, bathtub, rand_jit_rms, periodic_jitter and results array can have up to 3 dimensions, (2 for rand_jit_rms and periodic_jitter), max."): 
		p_error (GENERIC, "ddj_pts, bathtub, rand_jit_rms and results array can have up to 3 dimensions, (2 for rand_jit_rms), max."); 
	}

        // secondly, bathtub, ddj_pts and out_res can either be multisite or not
	not_all_same_site_type = (is_multisite_type(out_res->arg.lval->typ.base_typ) ^ is_multisite_type(bathtub->arg.lval->typ.base_typ)) ||
            (is_multisite_type(out_res->arg.lval->typ.base_typ) ^ is_multisite_type(ddj_pts->arg.lval->typ.base_typ)) || 
            (is_multisite_type(out_res->arg.lval->typ.base_typ) ^ is_multisite_type(rand_jit_rms->arg.lval->typ.base_typ));
	if (flg==FLG_DO_CHAR) not_all_same_site_type = not_all_same_site_type || 
	    (is_multisite_type(rand_jit_rms->arg.lval->typ.base_typ) ^ is_multisite_type(periodic_jitter->arg.lval->typ.base_typ));
	if (not_all_same_site_type)
	{
	    flg==FLG_DO_CHAR ?
            p_error (GENERIC, "results, rj_rms, periodic_jitter, bathtub, and ddj_pts: If one var is multisite, the other vars must be multisite "):
            p_error (GENERIC, "results, rj_rms, bathtub, and ddj_pts: If one var is multisite, the other vars must be multisite ");
	}

        // thirdly, bathtub and out_res should have equivalent number of dimensions:
        if (num_bathtub_dims != num_out_res_dims || num_bathtub_dims != num_ddj_pts_dims || (num_bathtub_dims-1) != num_rand_jit_rms_dims)
            p_error (GENERIC, "results, rj_rms, bathtub, and ddj_pts: must have equivalent dimensions."); 

    // at this point bathtub and out_res are equivalent in dimensions and multisite/not multisite var type

        // check that dim1 and dim2 parameters for bathtub and out_res are equivalent, if num_dims > 1
        if (num_bathtub_dims > 1)
        {
            // reset dim list ptrs
            bathtub_dim     = lval_bathtub_ptr->typ.dim;
            out_res_dim     = lval_out_res_ptr->typ.dim;
            ddj_pts_dim     = lval_ddj_pts_ptr->typ.dim;
            rand_jit_rms_dim= lval_rand_jit_rms_ptr->typ.dim;
	    if (flg==FLG_DO_CHAR) per_jit_pp_dim = lval_per_jit_pp_ptr->typ.dim;

            for (i=0;i<(num_bathtub_dims-1); i++, rand_jit_rms_dim = rand_jit_rms_dim->next, bathtub_dim = bathtub_dim->next,
		    out_res_dim = out_res_dim->next, ddj_pts_dim = ddj_pts_dim->next) 
            {
		if(flg==FLG_DO_CHAR) 
		{
		    if (per_jit_pp_dim->hi != out_res_dim->hi)
			i==1 ? p_error(GENERIC, "dim 1: for periodic_jitter and results arrays not equivalent"):
			       p_error(GENERIC, "dim 2: for periodic_jitter and results arrays not equivalent"); 
		    per_jit_pp_dim = per_jit_pp_dim -> next;
		}
		if (rand_jit_rms_dim->hi != out_res_dim->hi)
                    i==1 ? p_error(GENERIC, "dim 1: for rand_jit_rms and results arrays not equivalent"):
                           p_error(GENERIC, "dim 2: for rand_jit_rms and results arrays not equivalent"); 
                if (out_res_dim->hi != bathtub_dim->hi)
                    i==1 ? p_error(GENERIC, "dim 1: for bathtub and results arrays not equivalent"):
                           p_error(GENERIC, "dim 2: for bathtub and results arrays not equivalent"); 

                if ( bathtub_dim->hi != ddj_pts_dim->hi)
                    i==1 ? p_error(GENERIC, "dim 1: for bathtub and ddj_pts arrays are not all equivalent"):
                           p_error(GENERIC, "dim 2: for bathtub and ddj_pts arrays are not all equivalent");
            }
            loc_dim1 = fill_expr_arg(fill_int_expr(ST_INTEGER,lval_bathtub_ptr->typ.dim->hi)); //1st dimension
        }
        else
            loc_dim1 = fill_expr_arg(fill_int_expr(ST_INTEGER,1)); //1st dimension determined in bif

        if (num_bathtub_dims == 3) //3 dimensional array, may or may not be multisite
            loc_dim2 = fill_expr_arg(fill_int_expr(ST_INTEGER,lval_bathtub_ptr->typ.dim->next->hi)); //2nd dimension
    
        if (num_bathtub_dims <= 2) //loc_dim2 is set to 1, actual number of sample set elements determined in bif
            loc_dim2 = fill_expr_arg(fill_int_expr(ST_INTEGER,1)); //not sure if multi-site yet....

        if (is_multisite_type(bathtub->arg.xpr->typ.base_typ))
            use_multisite = fill_expr_arg(fill_bool_expr(TRUE));
        else 
            use_multisite = fill_expr_arg(fill_bool_expr(FALSE));
    }
    else
    {
        use_multisite = fill_expr_arg(fill_bool_expr(FALSE));
        loc_dim1 = fill_expr_arg(fill_int_expr(ST_INTEGER,1)); 
        loc_dim2 = fill_expr_arg(fill_int_expr(ST_INTEGER,1)); 
    }

    /* assemble the arg list */
    if (flg==FLG_DO_CHAR)
    {
	tsc_link_al (pArgList, 15, num_ports, bathtub_steps, bits_per_wave, num_edges, bit_error_rate, dut_bit_rate, ddj_pts, bathtub,
                 out_res, use_multisite, loc_dim1, loc_dim2, rand_jit_rms, do_char, periodic_jitter);
    }
    else
    {
	tsc_link_al (pArgList, 14, num_ports, bathtub_steps, bits_per_wave, num_edges, bit_error_rate, dut_bit_rate, ddj_pts, bathtub,
                 out_res, use_multisite, loc_dim1, loc_dim2, rand_jit_rms, do_char);
    }
    assert (pArgList != NULL);


    /*fill up the statement definition*/
    s->s_type = PROC_CALL;
    s->typ.proc.typ.base_typ = 0;
    s->typ.proc.args = pArgList;
    s->typ.proc.proc_no = ((ddj_pts->arg.xpr->typ.base_typ & (ST_FLOAT | ST_DOUBLE)) == ST_FLOAT) ? F_GTOML_TJ_BER_F : F_GTOML_TJ_BER_D;
}

/*-h- VOID p_calc_jit_spectrm (BOOL func, STMT *s)
 *-h- VOID p_char_jit_spectrm (BOOL func, STMT *s)
 *********************************************************************************
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *                                call.
 *      STMT        *s          - expression to fill up with the call
 *
 *
 *********************************************************************************
 */
VOID p_calc_jit_spectrm (BOOL func, STMT *s)
{
    ProcFlg flg = FLG_NOT_EITHER;
    /* make sure this is a procedure not a function */
    if(func)
    {
      p_error_str(NOT_A_FUNCTION, "calc_jitter_spectrum");
    }
    ParseCalcJitSpectrmProc(s, flg);
}

VOID p_char_jit_spectrm (BOOL func, STMT *s)
{
    ProcFlg flg = FLG_DO_CHAR;
    /* make sure this is a procedure not a function */
    if(func)
    {
      p_error_str(NOT_A_FUNCTION, "char_jitter_spectrum");
    }
    ParseCalcJitSpectrmProc(s, flg);
}

/*-h- VOID ParseCalcJitSpectrmProc (STMT *s, ProcFlg flg)
 *********************************************************************************
 *
 *      STMT        *s          - expression to fill up with the call
 *      
 *      ProcFlg     flg         - flag that determine is equalizer applied and/or
 *                                characterization/debug data returned.
 *
 *********************************************************************************
 */
VOID ParseCalcJitSpectrmProc (STMT *s, ProcFlg flg)
{
    ARG_LIST *in_arr          = NULL;
    ARG_LIST *samples         = NULL;
    ARG_LIST *num_ports       = NULL;
    ARG_LIST *bits_per_wave   = NULL;
    ARG_LIST *dut_bit_rate    = NULL;
    ARG_LIST *meas_lvl_max    = NULL;
    ARG_LIST *noise_freq_min  = NULL;
    ARG_LIST *noise_freq_hp   = NULL;
    ARG_LIST *noise_freq_max  = NULL;
    ARG_LIST *freq_bin_size   = NULL;
    ARG_LIST *out_res         = NULL;
    ARG_LIST *loc_dim1        = NULL;
    ARG_LIST *loc_dim2        = NULL;
    ARG_LIST *use_multisite   = NULL;
    ARG_LIST *do_char         = NULL;
    ARG_LIST *num_tones       = NULL;
    ARG_LIST *jitter_tones    = NULL;
    ARG_LIST *tone_jitter_pp  = NULL;
    ARG_LIST *freq_spectrum   = NULL;
    ARG_LIST *pArgList        = NULL;
    LVAL     *lval_out_res_ptr;
    LVAL     *lval_in_arr_ptr;
    LVAL     *lval_frq_spctrm_ptr=NULL;
    LVAL     *lval_jit_tones_ptr=NULL;
    LVAL     *lval_tone_jit_pp_ptr=NULL;
    DIM_LIST *in_arr_dim=NULL;
    DIM_LIST *out_res_dim=NULL;
    DIM_LIST *frq_spctrm_dim=NULL;
    DIM_LIST *jit_tones_dim=NULL;
    DIM_LIST *tone_jit_pp_dim=NULL;
    INT       i, num_in_arr_dims, num_out_res_dims;
    INT       num_frq_spctrm_dims=0;
    INT       num_jit_tones_dims=0;
    INT       num_tone_jit_pp_dims=0;
    LCOUNT    in_arr_ct=0, frq_spctrm_ct=0;

    if (flg == FLG_DO_CHAR)
	do_char = fill_expr_arg(fill_bool_expr(TRUE));
    else
	do_char = fill_expr_arg(fill_bool_expr(FALSE));

    /* get input array */
    in_arr       = getf_lval_arg(all_num_array_typ, ANY_ARRAY);   //can be either float or double

    /* get num samples per waveform */
    need (O_COMMA);
    samples = need_expr_arg(integer_typ, DEFAULT_TC);
    /* get number of channels, for gtoml, this could be 1 to 64 */
    need (O_COMMA);
    num_ports = need_expr_arg(integer_typ, DEFAULT_TC);
    /* get num bits per waveform */
    need (O_COMMA);
    bits_per_wave = need_expr_arg(integer_typ, DEFAULT_TC);
    /* get dut bit rate */
    need (O_COMMA);
    dut_bit_rate = need_expr_arg(real_typ, DEFAULT_TC);
    dut_bit_rate ->arg.xpr = cast_expression(double_typ, dut_bit_rate->arg.xpr, CAST_NUMERIC);
    /* get meas lvl max */
    need (O_COMMA);
    meas_lvl_max = need_expr_arg(real_typ, DEFAULT_TC);
    meas_lvl_max ->arg.xpr = cast_expression(float_typ, meas_lvl_max->arg.xpr, CAST_NUMERIC);
    /* get noise freq min */
    need (O_COMMA);
    noise_freq_min = need_expr_arg(real_typ, DEFAULT_TC);
    noise_freq_min ->arg.xpr = cast_expression(float_typ, noise_freq_min->arg.xpr, CAST_NUMERIC);
    /* get noise freq hp corner */
    need (O_COMMA);
    noise_freq_hp = need_expr_arg(real_typ, DEFAULT_TC);
    noise_freq_hp ->arg.xpr = cast_expression(float_typ, noise_freq_hp->arg.xpr, CAST_NUMERIC);
    /* get noise freq max */
    need (O_COMMA);
    noise_freq_max = need_expr_arg(real_typ, DEFAULT_TC);
    noise_freq_max ->arg.xpr = cast_expression(float_typ, noise_freq_max->arg.xpr, CAST_NUMERIC);
    /* get freq bin size */
    need (O_COMMA);
    freq_bin_size = need_expr_arg(real_typ, DEFAULT_TC);
    freq_bin_size ->arg.xpr = cast_expression(double_typ, freq_bin_size->arg.xpr, CAST_NUMERIC);
    /* output results array */
    need(O_COMMA);
    out_res       = need_lval_arg(&std_dbl_array_typ);   //must be double

    /* get num tones of pj */
    need (O_COMMA);
    num_tones = need_expr_arg(integer_typ, DEFAULT_TC);

    /*  jitter tones array */
    need(O_COMMA);
    jitter_tones = need_lval_arg(&all_num_array_typ,ANY_ARRAY);  
    lval_jit_tones_ptr = jitter_tones->arg.lval;
    jit_tones_dim = lval_jit_tones_ptr->typ.dim;
    for (num_jit_tones_dims = 0; jit_tones_dim; jit_tones_dim = jit_tones_dim->next) num_jit_tones_dims++;

    /* jitter magnitude, pk-pk, at tones listed in jitter tones array */
    need(O_COMMA);
    tone_jitter_pp = need_lval_arg(&all_num_array_typ,ANY_ARRAY);   
    lval_tone_jit_pp_ptr = jitter_tones->arg.lval;
    tone_jit_pp_dim = lval_tone_jit_pp_ptr->typ.dim;
    for (num_tone_jit_pp_dims = 0; tone_jit_pp_dim; tone_jit_pp_dim = tone_jit_pp_dim->next) num_tone_jit_pp_dims++;

    if(in_arr->arg.xpr->typ.base_typ != jitter_tones->arg.lval->typ.base_typ
	    && jitter_tones->arg.lval->typ.base_typ != tone_jitter_pp->arg.lval->typ.base_typ)
	p_error(GENERIC,"arrays for jitter tones, jitter magnitudes and frequency spectrum must all be same type of array as input");

    if (flg == FLG_DO_CHAR)
    {
	/* get frequency spectrum array */
       	need(O_COMMA);
       	freq_spectrum = need_lval_arg(&all_num_array_typ, ANY_ARRAY);   //can be either float or double

        lval_frq_spctrm_ptr = freq_spectrum->arg.lval;
	frq_spctrm_dim = lval_frq_spctrm_ptr->typ.dim;
	for (num_frq_spctrm_dims = 0; frq_spctrm_dim; frq_spctrm_dim = frq_spctrm_dim->next)
	{
	    frq_spctrm_ct = frq_spctrm_dim->hi;
	    num_frq_spctrm_dims++;
	}

    }
    need(O_RPAREN);

    // determine dimensional parameters, up to 3 for in_arr and out_res
        lval_in_arr_ptr = in_arr->arg.lval;
        in_arr_dim      = lval_in_arr_ptr->typ.dim;
        for(num_in_arr_dims = 0; in_arr_dim; in_arr_dim = in_arr_dim->next)
        {
            in_arr_ct = in_arr_dim->hi; 
            num_in_arr_dims++; 

        }

/* *********************************************************************************************   
** Should Evaluate number of samples vs. element ct of in_arr at run-time, not at compile.
            if (samples->arg.xpr->value.vals.val > in_arr_ct)
                p_error (GENERIC, "input data array size must be >= to number of samples parameter");
********************************************************************************************* */   

        lval_out_res_ptr = out_res->arg.lval;
        out_res_dim      = lval_out_res_ptr->typ.dim;
        for(num_out_res_dims = 0; out_res_dim; out_res_dim = out_res_dim->next)
            num_out_res_dims++; 

    // now do error checking and fill dimensional parameters passed to tc_stack via ARG_LIST
        // first off, based on number of dims, we're working anything from a single dimensional to 3 dimensional array
        if (num_in_arr_dims > 3 || num_out_res_dims > 3)
            p_error (GENERIC, "input and results array can have up to 3 dimensions, (including multisite), max."); 

        // secondly, both in_arr and out_res can either be multisite or not
        if ( is_multisite_type(out_res->arg.lval->typ.base_typ) ^ is_multisite_type(in_arr->arg.lval->typ.base_typ) )
            p_error (GENERIC, "Arg 1 and Arg 6: If one arg is multisite, the other arg must be multisite ");

        // thirdly, in_arr and out_res should have equivalent number of dimensions:
        if (num_in_arr_dims != num_out_res_dims)
            p_error (GENERIC, "input array and output results array must have equivalent dimensions."); 

	if (num_jit_tones_dims > 3 )
	    p_error (GENERIC, " array for jitter tones can have up to 3 dimensions, (including multisite), max.");
	if (num_tone_jit_pp_dims > 3 )
	    p_error (GENERIC, " array of jitter magnitudes can have up to 3 dimensions, (including multisite), max.");

	if ( is_multisite_type(jitter_tones->arg.lval->typ.base_typ) ^ is_multisite_type(in_arr->arg.lval->typ.base_typ) )
	    p_error (GENERIC, "input and jitter tones arrays: If one is multisite, the other must be multisite ");
	if ( is_multisite_type(tone_jitter_pp->arg.lval->typ.base_typ) ^ is_multisite_type(in_arr->arg.lval->typ.base_typ) )
	    p_error (GENERIC, "input and jitter magnitude arrays: If one is multisite, the other must be multisite ");

	if (num_in_arr_dims != num_jit_tones_dims)
	    p_error (GENERIC, "input array and output jitter tones array must have equivalent dimensions."); 
	if (num_in_arr_dims != num_tone_jit_pp_dims)
	    p_error (GENERIC, "input array and output jitter magnitudes array must have equivalent dimensions."); 

        if (flg == FLG_DO_CHAR)
	{
	    if (num_frq_spctrm_dims > 3 )
	       	p_error (GENERIC, " freq spectrum array can have up to 3 dimensions, (including multisite), max.");
	    if ( is_multisite_type(freq_spectrum->arg.lval->typ.base_typ) ^ is_multisite_type(in_arr->arg.lval->typ.base_typ) )
	       	p_error (GENERIC, "input and freq spectrum arrays: If one is multisite, the other must be multisite ");
	    if (num_in_arr_dims != num_frq_spctrm_dims)
	       	p_error (GENERIC, "input array and output freq spectrum array must have equivalent dimensions."); 
	}

    // at this point in_arr and out_res are equivalent in dimensions and multisite/not multisite var type

        // check that dim1 and dim2 parameters for in_arr and out_res are equivalent, if num_dims > 1
        if (num_in_arr_dims > 1)
        {
            // reset dim list ptrs
            in_arr_dim      = lval_in_arr_ptr->typ.dim;
            out_res_dim     = lval_out_res_ptr->typ.dim;
	    jit_tones_dim   = lval_jit_tones_ptr->typ.dim;
	    tone_jit_pp_dim = lval_tone_jit_pp_ptr->typ.dim;
            for (i=0;i<(num_in_arr_dims-1); i++, in_arr_dim = in_arr_dim->next, out_res_dim = out_res_dim->next,
		    jit_tones_dim = jit_tones_dim->next, tone_jit_pp_dim = tone_jit_pp_dim->next ) 
            {
                if (out_res_dim->hi != in_arr_dim->hi)
                    i==1 ? p_error(GENERIC, "dim 1: for input and results arrays not equivalent"):
                           p_error(GENERIC, "dim 2: for input and results arrays not equivalent"); 
		if (flg == FLG_DO_CHAR && jit_tones_dim->hi != in_arr_dim->hi)
		    i==1 ? p_error(GENERIC, "dim 1: for input and jitter tones arrays not equivalent"):
			p_error(GENERIC, "dim 2: for input and jitter tones arrays not equivalent"); 
		if (flg == FLG_DO_CHAR && tone_jit_pp_dim->hi != in_arr_dim->hi)
		    i==1 ? p_error(GENERIC, "dim 1: for input and jitter magnitudes arrays not equivalent"):
			p_error(GENERIC, "dim 2: for input and jitter magnitudes arrays not equivalent"); 
            }

	    if (flg == FLG_DO_CHAR)
	    {
                in_arr_dim      = lval_in_arr_ptr->typ.dim;
	       	frq_spctrm_dim  = lval_frq_spctrm_ptr->typ.dim;
                for (i=0;i<(num_in_arr_dims-1); i++, in_arr_dim = in_arr_dim->next, frq_spctrm_dim = frq_spctrm_dim->next)
		{
		    if (flg == FLG_DO_CHAR && frq_spctrm_dim->hi != in_arr_dim->hi)
			i==1 ? p_error(GENERIC, "dim 1: for input and freq spectrum arrays not equivalent"):
			    p_error(GENERIC, "dim 2: for input and freq spectrum arrays not equivalent"); 
		}
	    }

            loc_dim1 = fill_expr_arg(fill_int_expr(ST_INTEGER,lval_in_arr_ptr->typ.dim->hi)); //1st dimension
        }
        else
            loc_dim1 = fill_expr_arg(fill_int_expr(ST_INTEGER,1)); //1st dimension determined in bif

        if (num_in_arr_dims == 3) //3 dimensional array, may or may not be multisite
            loc_dim2 = fill_expr_arg(fill_int_expr(ST_INTEGER,lval_in_arr_ptr->typ.dim->next->hi)); //2nd dimension
    
        if (num_in_arr_dims <= 2) //loc_dim2 is set to 1, actual number of sample set elements determined in bif
            loc_dim2 = fill_expr_arg(fill_int_expr(ST_INTEGER,1)); //not sure if multi-site yet....

        if (is_multisite_type(in_arr->arg.xpr->typ.base_typ))
            use_multisite = fill_expr_arg(fill_bool_expr(TRUE));
        else 
            use_multisite = fill_expr_arg(fill_bool_expr(FALSE));

    /* assemble the arg list */
    if (flg == FLG_DO_CHAR)
    {
    tsc_link_al (pArgList, 19, in_arr, samples, num_ports, bits_per_wave, dut_bit_rate, meas_lvl_max, noise_freq_min,
	    noise_freq_hp, noise_freq_max, freq_bin_size, out_res, use_multisite, loc_dim1, loc_dim2,
	    do_char, num_tones, jitter_tones, tone_jitter_pp, freq_spectrum);
    }
    else
    {
    tsc_link_al (pArgList, 18, in_arr, samples, num_ports, bits_per_wave, dut_bit_rate, meas_lvl_max, noise_freq_min,
	    noise_freq_hp, noise_freq_max, freq_bin_size, out_res, use_multisite, loc_dim1, loc_dim2, do_char, num_tones, jitter_tones, tone_jitter_pp);
    }
    assert (pArgList != NULL);


    /*fill up the statement definition*/
    s->s_type = PROC_CALL;
    s->typ.proc.typ.base_typ = 0;
    s->typ.proc.args = pArgList;
    s->typ.proc.proc_no = ((in_arr->arg.xpr->typ.base_typ & (ST_FLOAT | ST_DOUBLE)) == ST_FLOAT) ? F_GTOML_JIT_SPECTRM_F : F_GTOML_JIT_SPECTRM_D;
}

/*-h- VOID p_calc_subrate_jit (TERM *t, STMT *s)
 *********************************************************************************
 *
 *      BOOL        func        - YES is function call, NO if procedure
 *      
 *      STMT        *s          - expression to fill up with the call
 *
 *********************************************************************************
 */
VOID p_calc_subrate_jit (BOOL func, STMT *s)
{
    ARG_LIST *in_arr          = NULL;
    ARG_LIST *samples         = NULL;
    ARG_LIST *num_ports       = NULL;
    ARG_LIST *dut_bit_rate    = NULL;
    ARG_LIST *if_harmonic     = NULL;
    ARG_LIST *meas_lvl_max    = NULL;
    ARG_LIST *out_res         = NULL;
    ARG_LIST *loc_dim1        = NULL;
    ARG_LIST *loc_dim2        = NULL;
    ARG_LIST *use_multisite   = NULL;
    ARG_LIST *freq_spectrum   = NULL;
    ARG_LIST *pArgList        = NULL;
    LVAL     *lval_out_res_ptr;
    LVAL     *lval_in_arr_ptr;
    LVAL     *lval_frq_spctrm_ptr=NULL;
    DIM_LIST *in_arr_dim=NULL;
    DIM_LIST *out_res_dim=NULL;
    DIM_LIST *frq_spctrm_dim=NULL;
    INT       i, num_in_arr_dims, num_out_res_dims;
    INT       num_frq_spctrm_dims=0;
    LCOUNT    in_arr_ct=0, frq_spctrm_ct=0;

    /* make sure this is a procedure not a function */
    if(func)
    {
      p_error_str(NOT_A_FUNCTION, "calc_subrate_jitter");
    }

    /* get input array */
    in_arr       = getf_lval_arg(all_num_array_typ, ANY_ARRAY);   //can be either float or double

    /* get num samples per waveform */
    need (O_COMMA);
    samples = need_expr_arg(integer_typ, DEFAULT_TC);
    /* get number of channels, for gtoml, this could be 1 to 64 */
    need (O_COMMA);
    num_ports = need_expr_arg(integer_typ, DEFAULT_TC);
    /* get dut bit rate */
    need (O_COMMA);
    dut_bit_rate = need_expr_arg(real_typ, DEFAULT_TC);
    dut_bit_rate ->arg.xpr = cast_expression(double_typ, dut_bit_rate->arg.xpr, CAST_NUMERIC);
    /* get if_harmonic */
    need (O_COMMA);
    if_harmonic = need_expr_arg(integer_typ, DEFAULT_TC);
    /* get meas lvl max */
    need (O_COMMA);
    meas_lvl_max = need_expr_arg(real_typ, DEFAULT_TC);
    meas_lvl_max ->arg.xpr = cast_expression(float_typ, meas_lvl_max->arg.xpr, CAST_NUMERIC);
    /* get frequency spectrum array */
    need(O_COMMA);
    freq_spectrum = need_lval_arg(&all_num_array_typ, ANY_ARRAY);   //can be either float or double
    /* output results array */
    need(O_COMMA);
    out_res       = need_lval_arg(&all_num_array_typ, ANY_ARRAY);   //can be either float or double
    need(O_RPAREN);

    // determine dimensional parameters, up to 3 for in_arr, freq_spectrum and out_res
    lval_in_arr_ptr = in_arr->arg.lval;
    in_arr_dim      = lval_in_arr_ptr->typ.dim;
    for(num_in_arr_dims = 0; in_arr_dim; in_arr_dim = in_arr_dim->next)
    {
	in_arr_ct = in_arr_dim->hi; 
	num_in_arr_dims++;

    }

    lval_frq_spctrm_ptr = freq_spectrum->arg.lval;
    frq_spctrm_dim = lval_frq_spctrm_ptr->typ.dim;
    for (num_frq_spctrm_dims = 0; frq_spctrm_dim; frq_spctrm_dim = frq_spctrm_dim->next)
    {
	frq_spctrm_ct = frq_spctrm_dim->hi;
	num_frq_spctrm_dims++;
    }

    lval_out_res_ptr = out_res->arg.lval;
    out_res_dim      = lval_out_res_ptr->typ.dim;
    for(num_out_res_dims = 0; out_res_dim; out_res_dim = out_res_dim->next)
	num_out_res_dims++; 


    // now do error checking and fill dimensional parameters passed to tc_stack via ARG_LIST
        // first off, based on number of dims, we're working anything from a single dimensional to 3 dimensional array
        if (num_in_arr_dims > 3 || num_out_res_dims > 3 || num_frq_spctrm_dims >3)
            p_error (GENERIC, "input, freq_spectrum and results array can have up to 3 dimensions, (including multisite), max."); 

        // secondly, both in_arr and out_res can either be multisite or not
        if ( is_multisite_type(out_res->arg.lval->typ.base_typ) ^ is_multisite_type(in_arr->arg.lval->typ.base_typ) )
            p_error (GENERIC, "input dataset and output results arrays: If one arg is multisite, the other arg must be multisite ");

        // thirdly, both in_arr and freq_spectrum can either be multisite or not
        if ( is_multisite_type(out_res->arg.lval->typ.base_typ) ^ is_multisite_type(in_arr->arg.lval->typ.base_typ) )
            p_error (GENERIC, "input dataset and freq_spectrum arrays: If one arg is multisite, the other arg must be multisite ");

        // fourthly, in_arr and out_res should have equivalent number of dimensions:
        if (num_in_arr_dims != num_out_res_dims)
            p_error (GENERIC, "input array and output results array must have equivalent dimensions."); 

	// fifthly, in_arr and freq_spectrum should have equivalent number of dimensions
	if(in_arr->arg.xpr->typ.base_typ != freq_spectrum->arg.lval->typ.base_typ)
	    p_error(GENERIC,"arrays for input dataset and frequency spectrum must be same variable type");

    // at this point in_arr and out_res are equivalent in dimensions and multisite/not multisite var type

        // check that dim1 and dim2 parameters for in_arr and out_res are equivalent, if num_dims > 1
        if (num_in_arr_dims > 1)
        {
            // reset dim list ptrs
            in_arr_dim      = lval_in_arr_ptr->typ.dim;
	    frq_spctrm_dim  = lval_frq_spctrm_ptr->typ.dim;
            out_res_dim     = lval_out_res_ptr->typ.dim;
            for (i=0;i<(num_in_arr_dims-1); i++, in_arr_dim = in_arr_dim->next, out_res_dim = out_res_dim->next, frq_spctrm_dim = frq_spctrm_dim->next) 
            {
                if (out_res_dim->hi != in_arr_dim->hi)
                    i==1 ? p_error(GENERIC, "dim 1: for input and results arrays not equivalent"):
                           p_error(GENERIC, "dim 2: for input and results arrays not equivalent"); 

                if (frq_spctrm_dim->hi != in_arr_dim->hi)
                    i==1 ? p_error(GENERIC, "dim 1: for input and freq_spectrum arrays not equivalent"):
                           p_error(GENERIC, "dim 2: for input and freq_spectrum arrays not equivalent"); 
            }


            loc_dim1 = fill_expr_arg(fill_int_expr(ST_INTEGER,lval_in_arr_ptr->typ.dim->hi)); //1st dimension
        }
        else
            loc_dim1 = fill_expr_arg(fill_int_expr(ST_INTEGER,1)); //1st dimension determined in bif

        if (num_in_arr_dims == 3) //3 dimensional array, may or may not be multisite
            loc_dim2 = fill_expr_arg(fill_int_expr(ST_INTEGER,lval_in_arr_ptr->typ.dim->next->hi)); //2nd dimension
    
        if (num_in_arr_dims <= 2) //loc_dim2 is set to 1, actual number of sample set elements determined in bif
            loc_dim2 = fill_expr_arg(fill_int_expr(ST_INTEGER,1)); //not sure if multi-site yet....

        if (is_multisite_type(in_arr->arg.xpr->typ.base_typ))
            use_multisite = fill_expr_arg(fill_bool_expr(TRUE));
        else 
            use_multisite = fill_expr_arg(fill_bool_expr(FALSE));

    /* assemble the arg list */
    tsc_link_al (pArgList, 11, in_arr, samples, num_ports, dut_bit_rate, if_harmonic, meas_lvl_max, freq_spectrum, out_res,
	    use_multisite, loc_dim1, loc_dim2);
    assert (pArgList != NULL);


    /*fill up the statement definition*/
    s->s_type = PROC_CALL;
    s->typ.proc.typ.base_typ = 0;
    s->typ.proc.args = pArgList;
    s->typ.proc.proc_no = ((in_arr->arg.xpr->typ.base_typ & (ST_FLOAT | ST_DOUBLE)) == ST_FLOAT) ? F_GTOML_SUBRATE_JIT_F : F_GTOML_SUBRATE_JIT_D;
}


/*-h- VOID p_log_write_text (BOOL func, STMT *s)
 *********************************************************************************
 *
 *      STMT        *s          - statement to fill up with the call
 *
 *********************************************************************************
 */

VOID p_log_write_text (BOOL func, STMT *s)
    {
    ARG_LIST        *data_name;
    ARG_LIST        *data_value;
    ARG_LIST        *data_col;
    ARG_LIST        *data_row;
    ARG_LIST        *data_site;
    
    /* make sure this is a procedure not a function */
    if(func)
        p_error_str(NOT_A_FUNCTION, "log_write_text");
  
    /* Get the first arg, name of the data item */
    data_name = need_expr_arg (string_typ , DEFAULT_TC);
    
    need (O_COMMA);
    data_col = need_expr_arg (integer_typ , DEFAULT_TC);

    need (O_COMMA);
    data_row = need_expr_arg (integer_typ , DEFAULT_TC);

    need (O_COMMA);
    data_value = need_expr_arg (string_typ , DEFAULT_TC);

    if (found(O_COMMA))
        {
        data_site = need_expr_arg(integer_typ, DEFAULT_TC);
        }
    else   // Set the site to 0 to indicate no site specified
        {
        data_site = fill_expr_arg(fill_int_expr(ST_INTEGER,0));
	}

    need(O_RPAREN);

    data_site->next = data_name;
    data_name->next = data_value;
    data_value->next = data_col;
    data_col->next = data_row;
    data_row->next = NULL;
        
    /*fill up the statement definition*/ 
    s->s_type = PROC_CALL; 
    s->typ.proc.typ.base_typ = 0; 
    s->typ.proc.args = data_site; 
    s->typ.proc.proc_no =  F_LOG_WRITE_TEXT;

    return;
  
    }


/*-h- VOID p_log_write_real (BOOL func, STMT *s)
 *********************************************************************************
 *
 *      STMT        *s          - statement to fill up with the call
 *
 *********************************************************************************
 */

VOID p_log_write_real (BOOL func, STMT *s)
    {
    ARG_LIST        *data_name;
    ARG_LIST        *data_value;
    ARG_LIST        *data_col;
    ARG_LIST        *data_row;
    ARG_LIST        *data_site;
    
    /* make sure this is a procedure not a function */
    if(func)
        p_error_str(NOT_A_FUNCTION, "log_write_real");
  
    /* Get the first arg, name of the data item */
    data_name = need_expr_arg (string_typ , DEFAULT_TC);
    
    need (O_COMMA);
    data_col = need_expr_arg (integer_typ , DEFAULT_TC);

    need (O_COMMA);
    data_row = need_expr_arg (integer_typ , DEFAULT_TC);

    need (O_COMMA);
    data_value = need_expr_arg (double_typ , DEFAULT_TC);

    if (found(O_COMMA))
        {
        data_site = need_expr_arg(integer_typ, DEFAULT_TC);
        }
    else   // Set the site to 0 to indicate no site specified
        {
        data_site = fill_expr_arg(fill_int_expr(ST_INTEGER,0));
	}

    need(O_RPAREN);

    data_site->next = data_name;
    data_name->next = data_value;
    data_value->next = data_col;
    data_col->next = data_row;
    data_row->next = NULL;
        
    /*fill up the statement definition*/ 
    s->s_type = PROC_CALL; 
    s->typ.proc.typ.base_typ = 0; 
    s->typ.proc.args = data_site; 
    s->typ.proc.proc_no =  F_LOG_WRITE_REAL;

    return;
  
    }

/*-h- VOID p_log_write_integer (BOOL func, STMT *s)
 *********************************************************************************
 *
 *      STMT        *s          - statement to fill up with the call
 *
 *********************************************************************************
 */

VOID p_log_write_integer (BOOL func, STMT *s)
    {
    ARG_LIST        *data_name;
    ARG_LIST        *data_value;
    ARG_LIST        *data_col;
    ARG_LIST        *data_row;
    ARG_LIST        *data_site;
    
    /* make sure this is a procedure not a function */
    if(func)
        p_error_str(NOT_A_FUNCTION, "log_write_integer");
  
    /* Get the first arg, name of the data item */
    data_name = need_expr_arg (string_typ , DEFAULT_TC);
    
    need (O_COMMA);
    data_col = need_expr_arg (integer_typ , DEFAULT_TC);

    need (O_COMMA);
    data_row = need_expr_arg (integer_typ , DEFAULT_TC);

    need (O_COMMA);
    data_value = need_expr_arg (integer_typ , DEFAULT_TC);

    if (found(O_COMMA))
        {
        data_site = need_expr_arg(integer_typ, DEFAULT_TC);
        }
    else   // Set the site to 0 to indicate no site specified
        {
        data_site = fill_expr_arg(fill_int_expr(ST_INTEGER,0));
	}

    need(O_RPAREN);

    data_site->next = data_name;
    data_name->next = data_value;
    data_value->next = data_col;
    data_col->next = data_row;
    data_row->next = NULL;
        
    /*fill up the statement definition*/ 
    s->s_type = PROC_CALL; 
    s->typ.proc.typ.base_typ = 0; 
    s->typ.proc.args = data_site; 
    s->typ.proc.proc_no =  F_LOG_WRITE_INTEGER;

    return;
  
    }

/*-h- VOID p_log_read_integer (BOOL func, STMT *s)
 *********************************************************************************
 *
 *      STMT        *s          - statement to fill up with the call
 *
 *********************************************************************************
 */

VOID p_log_read_integer (BOOL func, E_TERM *term)
    {
    ARG_LIST        *data_name;
    ARG_LIST        *data_col;
    ARG_LIST        *data_row;
    ARG_LIST        *data_site;
    
    /* make sure this is a procedure not a function */
    if(!func)
        p_error_str(NOT_A_PROCEDURE, "log_read_integer");
  
    /* Get the first arg, name of the data item */
    data_name = need_expr_arg (string_typ , DEFAULT_TC);
    
    need (O_COMMA);
    data_col = need_expr_arg (integer_typ , DEFAULT_TC);

    need (O_COMMA);
    data_row = need_expr_arg (integer_typ , DEFAULT_TC);

    if (found(O_COMMA))
        {
        data_site = need_expr_arg(integer_typ, DEFAULT_TC);
        }
    else   // Set the site to 0 to indicate no site specified
        {
        data_site = fill_expr_arg(fill_int_expr(ST_INTEGER,0));
	}

    need(O_RPAREN);

    data_site->next = data_name;
    data_name->next = data_col;
    data_col->next = data_row;
    data_row->next = NULL;
        
  /*fill up the expression with the results*/
    term->typ.base_typ = ST_INTEGER; 
    term->value.vals.func->args = data_site; 
    term->value.vals.func->proc_no = F_LOG_READ_INTEGER;
 
    return;
  
    }

/*-h- VOID p_log_read_real (BOOL func, STMT *s)
 *********************************************************************************
 *
 *      STMT        *s          - statement to fill up with the call
 *
 *********************************************************************************
 */

VOID p_log_read_real (BOOL func, E_TERM *term)
    {
    ARG_LIST        *data_name;
    ARG_LIST        *data_col;
    ARG_LIST        *data_row;
    ARG_LIST        *data_site;
    
    /* make sure this is a procedure not a function */
    if(!func)
        p_error_str(NOT_A_PROCEDURE, "log_read_real");
  
    /* Get the first arg, name of the data item */
    data_name = need_expr_arg (string_typ , DEFAULT_TC);
    
    need (O_COMMA);
    data_col = need_expr_arg (integer_typ , DEFAULT_TC);

    need (O_COMMA);
    data_row = need_expr_arg (integer_typ , DEFAULT_TC);

    if (found(O_COMMA))
        {
        data_site = need_expr_arg(integer_typ, DEFAULT_TC);
        }
    else   // Set the site to 0 to indicate no site specified
        {
        data_site = fill_expr_arg(fill_int_expr(ST_INTEGER,0));
	}

    need(O_RPAREN);

    data_site->next = data_name;
    data_name->next = data_col;
    data_col->next = data_row;
    data_row->next = data_site;
    data_site->next = NULL;
        
  /*fill up the expression with the results*/
    term->typ.base_typ = ST_DOUBLE; 
    term->value.vals.func->args = data_name; 
    term->value.vals.func->proc_no = F_LOG_READ_REAL;
 
    return;
  
    }

/*-h- VOID p_log_read_text (BOOL func, STMT *s)
 *********************************************************************************
 *
 *      STMT        *s          - statement to fill up with the call
 *
 *********************************************************************************
 */

VOID p_log_read_text (BOOL func, E_TERM *term)
    {
    ARG_LIST        *data_name;
    ARG_LIST        *data_col;
    ARG_LIST        *data_row;
    ARG_LIST        *data_site;
    
    /* make sure this is a procedure not a function */
    if(!func)
        p_error_str(NOT_A_PROCEDURE, "log_read_text");
  
    /* Get the first arg, name of the data item */
    data_name = need_expr_arg (string_typ , DEFAULT_TC);
    
    need (O_COMMA);
    data_col = need_expr_arg (integer_typ , DEFAULT_TC);

    need (O_COMMA);
    data_row = need_expr_arg (integer_typ , DEFAULT_TC);

    if (found(O_COMMA))
        {
        data_site = need_expr_arg(integer_typ, DEFAULT_TC);
        }
    else   // Set the site to 0 to indicate no site specified
        {
        data_site = fill_expr_arg(fill_int_expr(ST_INTEGER,0));
	}

    need(O_RPAREN);

    data_site->next = data_name;
    data_name->next = data_col;
    data_col->next = data_row;
    data_row->next = NULL;
        
  /*fill up the expression with the results*/
    term->typ.base_typ = ST_STRING; 
    term->value.vals.func->args = data_site; 
    term->value.vals.func->proc_no = F_LOG_READ_TEXT;
 
    return;
  
    }

/*-h- VOID p_log_find_column (BOOL func, STMT *s)
 *********************************************************************************
 *
 *      STMT        *s          - statement to fill up with the call
 *
 *********************************************************************************
 */

VOID p_log_find_column (BOOL func, E_TERM *term)
    {
    ARG_LIST        *data_name;
    ARG_LIST        *data_col;
    
    /* make sure this is a procedure not a function */
    if(!func)
        p_error_str(NOT_A_PROCEDURE, "log_read_integer");
  
    /* Get the first arg, name of the data item */
    data_name = need_expr_arg (string_typ , DEFAULT_TC);
    
    need (O_COMMA);
    data_col = need_expr_arg (string_typ , DEFAULT_TC);

    need(O_RPAREN);

    data_name->next = data_col;
    data_col->next = NULL;
        
  /*fill up the expression with the results*/
    term->typ.base_typ = ST_INTEGER; 
    term->value.vals.func->args = data_name; 
    term->value.vals.func->proc_no = F_LOG_FIND_COLUMN;
 
    return;
  
    }

/*-h- VOID p_log_find_row (BOOL func, STMT *s)
 *********************************************************************************
 *
 *      STMT        *s          - statement to fill up with the call
 *
 *********************************************************************************
 */

VOID p_log_find_row (BOOL func, E_TERM *term)
    {
    ARG_LIST        *data_name;
    ARG_LIST        *data_col;
    ARG_LIST        *data_row;
    ARG_LIST        *data_site;
    ARG_LIST        *data_add_row;
    
    /* make sure this is a procedure not a function */
    if(!func)
        p_error_str(NOT_A_PROCEDURE, "log_read_integer");
  
    /* Get the first arg, name of the data item */
    data_name = need_expr_arg (string_typ , DEFAULT_TC);
    
    need (O_COMMA);
    data_col = need_expr_arg (integer_typ , DEFAULT_TC);

    need (O_COMMA);
    data_row = need_expr_arg (string_typ , DEFAULT_TC);

    if (found(O_COMMA))
        {
        data_site = need_expr_arg(int_bool_typ, DEFAULT_TC);
        if (data_site->arg.xpr->typ.base_typ == ST_INTEGER)
            {
            if (found(O_COMMA))
                data_add_row = need_expr_arg(bool_typ, DEFAULT_TC);
            else
                data_add_row = fill_expr_arg(fill_bool_expr(TRUE)); 
            }
        else
            {
            data_add_row = data_site;
            data_site = fill_expr_arg(fill_int_expr(ST_INTEGER,0));
            }
        
        }
    else   // Set the site to 0 to indicate no site specified
        {
        data_site = fill_expr_arg(fill_int_expr(ST_INTEGER,0));
        data_add_row = fill_expr_arg(fill_bool_expr(TRUE));
	}

    need(O_RPAREN);

    data_name->next = data_col;
    data_col->next = data_row;
    data_row->next = data_site;
    data_site->next = data_add_row;
    data_add_row->next = NULL;
        
  /*fill up the expression with the results*/
    term->typ.base_typ = ST_INTEGER; 
    term->value.vals.func->args = data_name; 
    term->value.vals.func->proc_no = F_LOG_FIND_ROW;
 
    return;
  
    }

// up_sample(small_ary,big_ary,which)
VOID p_up_sample (BOOL func, STMT *term)
{
    DIM_LIST    *d_ptr;
    ARG_LIST        *small_ary; 
    ARG_LIST        *big_ary; 
    ARG_LIST        *method;
    LEX_VAL         t; 
    TDEF        typ = {0, NULL, NULL};

  /*make sure this a procedure and not a function*/ 
    if (func) 
        p_error_str (NOT_A_FUNCTION, "up_sample");        

  /*get the array argument*/
    small_ary = need_expr_arg (real_dim1_anysize, DEFAULT_TC); 

  /*second argument must be an array of the same type as the first*/    
    need (O_COMMA);
    typ.base_typ = small_ary->arg.xpr->typ.base_typ; 
    d_ptr = &dim1_anysize;
    typ.dim = d_ptr;
    small_ary->next = big_ary= need_expr_arg (typ, DEFAULT_TC);
    need (O_COMMA);

  /*get the third argument- data_rate*/
    big_ary->next=method= need_expr_arg (integer_typ, DEFAULT_TC);


  /*get the closing paren*/ 
    need (O_RPAREN);

  /*fill up the expression with the results*/
    term->s_type=PROC_CALL;
    term->typ.proc.typ.base_typ = 0; 
    term->typ.proc.typ.dim = NULL; 
    term->typ.proc.args = small_ary; 
    term->typ.proc.proc_no=
         (typ.base_typ & ST_FLOAT) ? F_UP_SAMPLE_F : F_UP_SAMPLE_D;

}
// utp_averaged(small_ary,big_ary)
VOID p_utp_averaged (BOOL func, STMT *term)
{
    DIM_LIST        *d_ptr;
    ARG_LIST        *small_ary; 
    ARG_LIST        *big_ary; 
    TDEF        typ = {0, NULL, NULL};

  /*make sure this a procedure and not a function*/ 
    if (func) 
        p_error_str (NOT_A_FUNCTION, "utp_average");        

  /*get the array argument*/
    big_ary = need_expr_arg (real_dim1_anysize, DEFAULT_TC); 

  /*second argument must be an array of the same type as the first*/    
    need (O_COMMA);
    typ.base_typ = big_ary->arg.xpr->typ.base_typ; 
    d_ptr = &dim1_anysize;
    typ.dim = d_ptr;
    big_ary->next = small_ary= need_expr_arg (typ, DEFAULT_TC);

  /*get the closing paren*/ 
    need (O_RPAREN);

  /*fill up the expression with the results*/
    term->s_type=PROC_CALL;
    term->typ.proc.typ.base_typ = 0; 
    term->typ.proc.typ.dim = NULL; 
    term->typ.proc.args = big_ary; 
    term->typ.proc.proc_no=
       (typ.base_typ & ST_FLOAT) ? F_UTP_AVERAGE_F : F_UTP_AVERAGE_D;

}
// decimate(small_ary,big_ary)
VOID p_decimate (BOOL func, STMT  *term)
{ 
    DIM_LIST    *d_ptr;
    ARG_LIST    *big_ary; 
    ARG_LIST    *small_ary; 
    TDEF        typ = {0, NULL, NULL};
 
  /*make sure this a procedure and not a function*/ 
    if (func) 
        p_error_str (NOT_A_FUNCTION, "decimate");

  /*get the first argument*/
    big_ary = need_expr_arg (real_dim1_anysize, DEFAULT_TC);
 
  /*second argument must be an array of the same type as the first*/    
    need (O_COMMA);
    typ.base_typ = big_ary->arg.xpr->typ.base_typ; 
    d_ptr = &dim1_anysize;
    typ.dim = d_ptr;
    big_ary->next = small_ary=need_expr_arg (typ, DEFAULT_TC);
    
  /*get the closing paren*/ 
    need (O_RPAREN);

  /*fill up the term*/
    term->s_type=PROC_CALL;
    term->typ.proc.typ.base_typ = 0; 
    term->typ.proc.typ.dim = NULL; 
    term->typ.proc.args = big_ary; 
    term->typ.proc.proc_no=
        (typ.base_typ == ST_FLOAT) ? F_DECIMATE_F : F_DECIMATE_D;
}


/*-h- VOID p_create_dig_rf_packets (BOOL is_func, VOID *arg2)
 *********************************************************************************
 *
 *    Parses : Create_digrf3g_iq_packets (<word[] iq>, <word width>, <word header>,
 *                            <lword packet[]>, <word packet_spacing> [<word> num_packets]
 *
 *      BOOL         is_func    - YES if a function call / NO if proc call
 *
 *      VOID        *arg2       - either expression to fill up with the call or
 *                                statement to parse depending on is_func
 *      
 *********************************************************************************
 */
VOID p_create_dig_rf_packets (BOOL is_func, VOID *arg2)
    {
    ARG_LIST        *iq;
    ARG_LIST        *width;
    ARG_LIST        *header;
    ARG_LIST        *packet;
    ARG_LIST        *packet_spacing;
    ARG_LIST        *num_pkts;
    ARG_LIST        *multisite_flag;

    int payload[] = {8, 32, 64, 96, 128, 256, 512};
    int iq_dim_val, pkt_dim_val, word_width_val, header_val;
    int packet_spacing_val, payload_val, packet_count_val, packet_size_val;
    int total_num_bits, req_array_size;
    
    DIM_LIST *iq_dim;
    DIM_LIST *pkt_dim;
    INT       i, num_iq_dims, num_pkt_dims;
    LCOUNT    iq_ct, pkt_ct;
    BOOL      is_ms_iq = FALSE;
    BOOL      is_ms_pkt = FALSE;
    E_TERM      *term;
    STMT        *s;

    /* make the choice between E_TERM and STMT * for arg2 */
    term = (is_func? (CAST_OK E_TERM *)arg2:    NULL);

    /* Called from parse_proc(STMBOL*,STMT*). -- ALIGNMENT project */
    s    = (is_func? NULL:              (CAST_OK STMT *)arg2);
    
    /* get the first argument */
    iq = need_expr_arg(wd_array_typ, SCALAR + ANY_ARRAY);

    // WORD width argument
    need (O_COMMA);
    width = need_expr_arg (word_typ , DEFAULT_TC);

    // WORD header argument
    need (O_COMMA);
    header = need_expr_arg (word_typ , DEFAULT_TC);

    need (O_COMMA); 
    packet = need_lval_arg (&std_lwd_array_typ);

    if (found (O_COMMA))
        {
        packet_spacing = need_expr_arg (wd_lword_typ , DEFAULT_TC);
        if (packet_spacing->arg.xpr->e_type == L_ICON)  // Force consts to be lwords
            packet_spacing->arg.xpr->typ.base_typ = ST_LWORD;
        }
    else
        packet_spacing = fill_expr_arg(fill_int_expr(ST_INTEGER,1));

    need(O_RPAREN);

    /* Check on the dimensions of input and result arrays.  
     *      - Both must have the same multisite state
     *      - Result array dim >= input array dim
     *      - input array dim >= iq_size
     */
    iq_dim = iq->arg.lval->typ.dim;
    for(num_iq_dims = 0; iq_dim; iq_dim = iq_dim->next)
        {
        iq_ct = iq_dim->hi;
        num_iq_dims++; 
        }

    if (num_iq_dims > 1)
        is_ms_iq = is_multisite_type(iq->arg.xpr->typ.base_typ);

    pkt_dim = packet->arg.lval->typ.dim;
    for(num_pkt_dims = 0; pkt_dim; pkt_dim = pkt_dim->next)
        {
        pkt_ct = pkt_dim->hi;
        num_pkt_dims++; 
        }

    if (num_pkt_dims > 1)
        is_ms_pkt = is_multisite_type(packet->arg.xpr->typ.base_typ);


    if ((is_ms_iq != is_ms_pkt) || (num_iq_dims != num_pkt_dims))
            p_error (GENERIC, "input and output arrays must have equivalent multisite state and dimensions."); 

    iq_dim = iq->arg.lval->typ.dim;
    pkt_dim = packet->arg.lval->typ.dim;

    if (is_ms_iq)
        {
        multisite_flag = fill_expr_arg(fill_int_expr(ST_INTEGER,1));
        iq_dim_val = iq_dim->next->hi;
        pkt_dim_val = pkt_dim->next->hi;
        }
    else
        {
        multisite_flag = fill_expr_arg(fill_int_expr(ST_INTEGER,0));
        iq_dim_val = iq_dim->hi;
        pkt_dim_val = pkt_dim->hi;
        }

    // Send a flag over about pushing the num packets
    num_pkts = fill_expr_arg(fill_int_expr(ST_INTEGER, is_func ? 1 : 0));

    /* See if we can check on the output array size.  We actual numbers for
     *   word_width, iq_array_size, packet_spacing, header and packet_array_size 
     */
    if ((is_const(width->arg.xpr->e_type)) && (is_const(header->arg.xpr->e_type)) &&
        (is_const(packet_spacing->arg.xpr->e_type)) && (iq_dim_val > 0) && (pkt_dim_val > 0))
        {
        header_val = header->arg.xpr->value.vals.val;
        header_val = (header_val >> 5) & 0x07;
        if ((header_val <= 6) && (header_val >= 0))
            {
            word_width_val = width->arg.xpr->value.vals.val;
            packet_spacing_val = packet_spacing->arg.xpr->value.vals.val;

            payload_val = payload[header_val];
            packet_count_val = (iq_dim_val * word_width_val)/ payload_val;
            packet_size_val = payload_val + 16 + 8 + packet_spacing_val;
            total_num_bits = packet_count_val * packet_size_val;
            req_array_size = ((total_num_bits/32) + ((total_num_bits % 32) ? 1 : 0));
            if (((is_ms_iq) && (pkt_dim_val != req_array_size)) || (pkt_dim_val < req_array_size))
                {
                p_error (DIGRF3G_BAD_OUTPUT_DIM, is_ms_iq ? "" : "at least ", req_array_size);
                }
            }
        }
    
    packet->next = num_pkts;
    num_pkts->next = header;
    header->next = width;
    width->next = packet_spacing;
    packet_spacing->next = multisite_flag;
    multisite_flag->next = iq;
    iq->next =NULL;
        
    /* We do different things in function than procedure calls */
    if (is_func) /*fill up the expression*/ 
        {
        term->typ.base_typ = ST_LWORD; 
        term->value.vals.func->args = packet; 
        term->value.vals.func->proc_no = F_DIGRF_SEND_SUPPORT; 
        }
    else
        {
        /*fill up the statement*/
        s->s_type=PROC_CALL;
        s->typ.proc.typ.base_typ = 0; 
        s->typ.proc.typ.dim = NULL; 
        s->typ.proc.args = packet;
        s->typ.proc.proc_no = F_DIGRF_SEND_SUPPORT;
        }
    
    return;
    }


/*-h- VOID p_debug_dig_rf_packets (BOOL func, STMT *term)
 *********************************************************************************
 *
 *    Parses :  ltx_internal_use_only_digrf_iq (<word[] iq>, <word iq_size>,
 *                            <word width>, <word header>,
 *                            <word num_bits>, <word packet[]>, <word Packet_size>
 *
 *      STMT        *s          - expression to fill up with the call
 *      
 *      ProcFlg     flg         - flag that determine is equalizer applied and/or
 *                                characterization/debug data returned.
 *
 *********************************************************************************
 */
VOID p_debug_dig_rf_packets (BOOL func, STMT *s)
    {
    ARG_LIST        *iq;
    ARG_LIST        *iq_size;
    ARG_LIST        *width;
    ARG_LIST        *header;
    ARG_LIST        *num_bits;
    ARG_LIST        *packet;
    ARG_LIST        *packet_size;
    
    /* make sure this is a procedure not a function */
    if(func)
        p_error_str(NOT_A_FUNCTION, "ltx_internal_use_only_digrf_iq");
  
    /* get the first argument */
    iq = need_lval_arg(&wd_array_typ, SCALAR + ANY_ARRAY);

    need (O_COMMA);
    iq_size = need_lval_arg (&word_typ);

    need (O_COMMA);
    width = need_expr_arg (word_typ , DEFAULT_TC);

    need (O_COMMA); 
    packet = need_expr_arg (lwd_array_typ, SCALAR + ANY_ARRAY);

    need (O_COMMA);
    packet_size = need_expr_arg (word_typ , DEFAULT_TC);

    need(O_RPAREN);

    packet_size->next = packet;
    packet->next = width;
    width->next = iq_size;
    iq_size->next = iq;
    iq->next = NULL;
        
    /*fill up the statement*/
    s->s_type=PROC_CALL;
    s->typ.proc.typ.base_typ = 0; 
    s->typ.proc.typ.dim = NULL; 
    s->typ.proc.args = packet_size;
    s->typ.proc.proc_no = F_DIGRF_DBG_SEND_SUPPORT;
 
    return;
  
}

/*-h- VOID p_awt_read (BOOL func, STMT *s)
 *********************************************************************************
 *
 *      BOOL        func        - function or procedure
 *      STMT        *s          - statement to fill up with the call
 *
 *      Parses awt_read_wave
 *
 *      awt_read_wave (<string: wave_name>, <multisite real_typ: sample_rate>,
 *                     <lword: size>, <multisite numeric_typ array: data>)
 *
 *
 *********************************************************************************
 */

VOID p_awt_read (BOOL func, STMT *s)
    {
    ARG_LIST        *wave_name;
    ARG_LIST        *sample_rate;
    ARG_LIST        *sample_rate_type;
    ARG_LIST        *size = NULL;
    ARG_LIST        *data;
    ARG_LIST        *data_type;
    
    int              numDims;
    BOOL             is_ms, is_array;
    
    /* make sure this is a procedure not a function */
    if(func)
        p_error_str(NOT_A_FUNCTION, "awt_read_wave");

    /* Get the first arg, name of the data item */
    wave_name = need_expr_arg (string_typ, DEFAULT_TC);
    
    need (O_COMMA);
    sample_rate = getf_lval_arg (real_array_typ, SCALAR + ANY_ARRAY);

    // Check for a literal constant and change to float
    if (sample_rate->arg.xpr->typ.base_typ == ST_REAL)
        sample_rate->arg.xpr->typ.base_typ = ST_FLOAT;

    sample_rate_type = fill_expr_arg(fill_int_expr(ST_LWORD, sample_rate->arg.xpr->typ.base_typ));
    
    is_array = sample_rate->arg.xpr->typ.dim != NULL;
    is_ms = is_multisite_type(sample_rate->arg.xpr->typ.base_typ);
    numDims = is_array ?  num_dims(sample_rate->arg.xpr->typ) : 0;

    // make sure it's either a scalar or multisite scalar
    if ((numDims > 1) || ((numDims == 1) && !is_ms))
        p_error(GENERIC, "Sample rate can only be a scalar or multisite scalar"); 

    need (O_COMMA);
    size = getf_lval_arg (unsigned_typ , DEFAULT_TC);
    
    need (O_COMMA);
    data = getf_lval_arg ( real_uns_int_array_typ, ANY_ARRAY );
    data_type = fill_expr_arg(fill_int_expr(ST_LWORD, data->arg.xpr->typ.base_typ));

    is_array = data->arg.xpr->typ.dim != NULL;
    is_ms = is_multisite_type(data->arg.xpr->typ.base_typ);
    numDims = is_array ?  num_dims(data->arg.xpr->typ) : 0;

    // Make sure it is either 1D array or multisite 1D array
    if (!is_array || (numDims > 2) || ((numDims == 2) && !is_ms))
        p_error(GENERIC, "Data can only be a 1D array or multisite 1D array"); 
    
    need(O_RPAREN);

    data->next = data_type;
    data_type->next = wave_name;
    wave_name->next = sample_rate;
    sample_rate->next = sample_rate_type;
    sample_rate_type->next = size;
        
    /*fill up the statement*/
    s->s_type=PROC_CALL;
    s->typ.proc.typ.base_typ = 0; 
    s->typ.proc.typ.dim = NULL; 
    s->typ.proc.args = data;
    s->typ.proc.proc_no = F_AWT_READ_WAVE;
    
    return;
  
    }


/*-h- VOID p_awt_write (BOOL func, STMT *s)
 *********************************************************************************
 *
 *      BOOL        func        - function or procedure
 *      STMT        *s          - statement to fill up with the call
 *
 *      Parses awt_write_wave
 *
 *      awt_write_wave (<string: wave_name>, <multisite real_typ: sample_rate>,
 *                      <multisite numeric_typ array: data>)
 *
 *********************************************************************************
 */

VOID p_awt_write (BOOL func, STMT *s)
    {
    ARG_LIST        *wave_name;
    ARG_LIST        *sample_rate;
    ARG_LIST        *sample_rate_type;
    ARG_LIST        *size = NULL;
    ARG_LIST        *data;
    ARG_LIST        *data_type;

    int              numDims;
    BOOL             is_ms, is_array;
    
    
    /* make sure this is a procedure not a function */
    if(func)
        p_error_str(NOT_A_FUNCTION, "awt_write_wave");

    /* Get the first arg, name of the data item */
    wave_name = need_expr_arg (string_typ, DEFAULT_TC);
    
    need (O_COMMA);
    sample_rate = need_expr_arg (real_array_typ, SCALAR + ANY_ARRAY);

    // Check for a literal constant and change to float
    if (sample_rate->arg.xpr->typ.base_typ == ST_REAL)
        sample_rate->arg.xpr->typ.base_typ = ST_FLOAT;

    sample_rate_type = fill_expr_arg(fill_int_expr(ST_LWORD, sample_rate->arg.xpr->typ.base_typ));

    is_array = sample_rate->arg.xpr->typ.dim != NULL;
    is_ms = is_multisite_type(sample_rate->arg.xpr->typ.base_typ);
    numDims = is_array ?  num_dims(sample_rate->arg.xpr->typ) : 0;

    // make sure it's either a scalar or multisite scalar
    if ((numDims > 1) || ((numDims == 1) && !is_ms))
        p_error(GENERIC, "Sample rate can only be a scalar or multisite scalar"); 

    need (O_COMMA);
    data = need_expr_arg (real_uns_int_array_typ, DEFAULT_TC);
    data_type = fill_expr_arg(fill_int_expr(ST_LWORD, data->arg.xpr->typ.base_typ));
    is_array = data->arg.xpr->typ.dim != NULL;
    is_ms = is_multisite_type(data->arg.xpr->typ.base_typ);
    numDims = is_array ?  num_dims(data->arg.xpr->typ) : 0;

    // Make sure it is either 1D array or multisite 1D array
    if (!is_array || (numDims > 2) || ((numDims == 2) && !is_ms))
        p_error(GENERIC, "Data can only be a 1D array or multisite 1D array"); 
    
    need(O_RPAREN);

    data->next = data_type;
    data_type->next = wave_name;
    wave_name->next = sample_rate;
    sample_rate->next = sample_rate_type;
        
    /*fill up the statement*/
    s->s_type=PROC_CALL;
    s->typ.proc.typ.base_typ = 0; 
    s->typ.proc.typ.dim = NULL; 
    s->typ.proc.args = data;
    s->typ.proc.proc_no = F_AWT_WRITE_WAVE;
    
    return;
  
    }

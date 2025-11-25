/* IO_BLOCKS.CXX 
 *
 *          Copyright 1988 - 1991, LTX Corporation
 */

/*******************************************************************************
 *  REVISION HISTORY   : most recent first
 *
 *  96-04-14    Ken     SPR 8658 - Changed idx from INT to LWORD in INPUT
 *                          BLOCK constructor
 *  96-02-22    Ken     Added for support for longjmp to parse_jmp environment
 *                       since reduce_expr will go there on errors.  
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732.  
 *  95-11-28    jfs     Changed calls to PSYM_CONST::int_val() to pass sts and handle
 *                         error returns for SPR 6766.
 *  02-15-95    Ken     Moved INPUT_BLOCK initializer here from input_block.hxx
 *  02-14-95    Ken     Fully initialized the block array in input blocks
 *  09-02-94    Ken     Fixed Sun Alignment problems
 *  19-May-94   alb     fixed gnu warnings (search on gnu)
 *  03-01-94    alski   Changed new_lcalloc to calloc.
 *  02-18-94    Leo     removed include of string.h (this was the only file in
 *                      ltx2 that included it.)
 *  02-04-94    Ken     ifdef'd  SPG_IMPLEMENTED  SPG blocks
 *  08-16-93    alb     parse_dsp_inputs: added type checking for arguments
 *  07-20-93    Ken     Added ssd capability
 *  05-21-93    alb     parse_dsp_inputs: added more error exits, was
 *                      sending NULL pointer to callees
 *  05-13-93    JHP     Added MBLK_ENTRY::obj_size() and MBLK_ENTRY::write_obj()
 *  04-28-93    Ken     Added copy constructor, read_image()  
 *  04-13-93    Ken     Changed calculation of obj_size to use iblk_tot_size
 *  03-19-93    JHP     Changed all of the block entry tables to the generic 
 *                      BLK_ENTRY_TBL from IBLK and OBLK.  Moved the IBLK and 
 *                      OBLK methods that were identical to BLK methods.  Added 
 *                      methods obj_size() and write_obj() that are input and 
 *                      output block specific.  Modified BLK_USE::print() to 
 *                      print whether or not the block is new.
 *  12-11-92    Ken     Fixed problem with DOUBLE arguments
 *  03-08-92    JHP     Added IBLK_ENTRY::txt(), OBLK_ENTRY::txt(),   
 *                      IBLK_ENTRY::print(), OBLK_ENTRY::print(), 
 *                      IBLK_ENTRY_TBL::dump(), OBLK_ENTRY_TBL::dump(), 
 *                      BLK_USE::print()
 *  03-02-92    Ken     Added vms8m measure control block table
 *  01-24-92    Ken     Added spgr & spgs oblk_entry tables
 *  09-12-91    Ken     Changes in the i/o block storage
 *  09-08-91    EYM     Added INPUT_BLOCK::object_file_entry()
 *  08-15-91    Ken     Added switch control to debug printing
 *  06-30-91    EYM     Added constructor and destructor to FCT_INFO class
 *  06-27-91    Ken     Bumped the IBLK_ENTRY tables by 1, added FCT_INFO::print
 *  06-13-91    Ken     Changed cpm_vect.hxx to cpm_vector.hxx
 *  06-11-91    Ken     Added input_block.print, and global input block tables
 *  05-08-91    Ken     Created file from pat_dsp.cxx reorganization
 *******************************************************************************
 */

#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/statement.h"
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include <math.h>              
#include <stdlib.h>

#include "include/ltx2_error.h"
#include "include/dp_pattern.h"

#include "include/pat_data.hxx"
#include "include/cpm_vector.hxx"
#include "include/psym_tbl.hxx"
#include "include/pat_expr.hxx"
#include "include/pat_util.hxx"
#include "include/dsp_func.hxx"
#include "include/psym_dsp.hxx"
#include "include/pat_buff.hxx"
#include "include/io_blocks.hxx"
#include "include/io_blk_entry.hxx"
#include "include/panic.h" 
#include "include/gen_lib.h" 
#include "include/heap.h" 
#include "include/subs.h"
#include "include/indent_strm.hxx"
#include "include/object_file.hxx"
#include "include/align.hxx" 

IMPORT (main)        BOOL            debug_sq;
IMPORT (main)        BOOL            cmf_test;

extern "C" {
IMPORT(dsp_functions)  E_TERM *dsp_reduce(E_TERM *expr, INPUT_PARAMETERS *input_parms);
}

// Input & output block tables  

BLK_ENTRY_TBL  vms20i((64 * 1024), 50, 50, SKIP_INDEX_0);   // Table of IBLK_ENTRY's ... Index into table is input block #
BLK_ENTRY_TBL  vms8i((64 * 1024), 50, 50, SKIP_INDEX_0);    // Table of IBLK_ENTRY's ... Index into table is input block #
BLK_ENTRY_TBL  vms8m((64 * 1024), 50, 50, SKIP_INDEX_0);    // Table of MBLK_ENTRY's ... Index into table is input block #

BLK_ENTRY_TBL vms20o((64 * 1024), 50, 50, SKIP_INDEX_0);    // Table of OBLK_ENTRY's ... Index into table is output block #
BLK_ENTRY_TBL vms8o((64 * 1024), 50, 50, SKIP_INDEX_0);     // Table of OBLK_ENTRY's ... Index into table is output block #
BLK_ENTRY_TBL spgso((64 * 1024), 50, 50, SKIP_INDEX_0);     // Table of OBLK_ENTRY's ... Index into table is output block #
BLK_ENTRY_TBL spgro((64 * 1024), 50, 50, SKIP_INDEX_0);     // Table of OBLK_ENTRY's ... Index into table is output block #

BLK_ENTRY_TBL ssdo((64 * 1024), 50, 50, SKIP_INDEX_0);      // Table of OBLK_ENTRY's ... Index into table is output block #


/*-h-   LWORD   dsp_convert_double( d,left_digits )
 *
 *  DOUBLE d;
 *  LWORD   left_digits;
 *
 *  Accepts the given floating point number and converts it to a signed fixed point
 *  with left_digits bits left of the decimal point.
 *
 *  Revision History:
 *      03/13/89    JTM     Added a routine to convert DSP parameters into
 *                          fixed point fractions and percents
 */

LWORD dsp_convert_double( DOUBLE d, LWORD left_digits)
    {      
    LWORD left_dot;
    LWORD sign;
    LWORD right_dot; 
    DOUBLE frac;  
    LWORD mask;
    

    if (d <= 0.0)  
        {
        sign = 0x800000;
        d = fabs(d);
        }
    else
        sign = 0;  
          
    // gnu: added (DOUBLE) and (LWORD) casts
    if (d >= (DOUBLE)(1<<left_digits))
        left_dot = (1<<left_digits)-1;
    else
        left_dot = (LWORD)d;  

    left_dot <<= (23-left_digits);

    frac = modf(d,&d);

    right_dot = 0;
    mask = 1<<(22-left_digits);

    while (frac && mask)
        {          
        frac *= 2.0;  
        frac = modf(frac,&d);
        if (d)
            right_dot |= mask;
        mask >>= 1;
        }              

    if (sign)
        return( (~( left_dot | right_dot )) + 1 );
    else      
         return( left_dot | right_dot );

    }
/*-h-   INPUT_BLOCK *make_inputs( FCT_INFO *finfo, STS &sts)//, isym, output_dim, ino, dsp_no )
 *
 *  FCT_INFO *finfo;
 *  SYMBOL      *isym;
 *  LWORD       output_dim;                                 
 *  WORD        *ino;                                               
 *  LWORD       dsp_no;
 *
 *  This routine is called after the inputs to a function have been recognized to
 *  create an input parameter block to the given function
 *  
 *  Revision History:                                     
 *      04/24/89    JTM     Modified to take a word ino instead of an LCOUNT
 *                          changed symbol value structure
 *      03/13/89    JTM     Added a routine to create an input block for the given
 *                          DSP function.
 */
INPUT_BLOCK *make_inputs(FCT_INFO *finfo, LWORD output_dim, STS &sts)
    {
    INPUT_BLOCK *blk;
    LWORD i,j,k;                                        
    IOT_TYPE *iot;
    E_TERM  *term;     
    DSP_DATA_TYPE type;                               
    INPUT_PARAMETERS *inp;
    TRANSFORMATIONS *trans;
    OUTPUT_PARAMETERS *out;
    LWORD index;
    LWORD output_size,size;
    E_TERM *aligned_term;

    blk = new INPUT_BLOCK;
    index = 0;        
    output_size = 0;

    blk->fct_ptr(finfo->pointer_to_code);     // I can't get the constructor called
    blk->iblk_size(0);
    blk->out_offset(0);
    blk->set_block_val(0,0);

    //Set up for a longjump in case we get an expression error.

    if ( (setjmp(parse_jmp)) )  /* parse errors return here */
        {       
        sts.error (STS_ERROR, error_text);
        return(NULL);
        }
    
    for (i = 0, iot = finfo->order_list; i< finfo->number_of_iots; i++,iot++)
        {            
        if (index >= MAX_INPUT_BLOCK_SIZE)
            {
            panic("Out of room in DSP function descriptor block");
            return(NULL);
            }
        switch (iot->iot_descriptor)
            {                                                                    
            case DSP_INPUT:
                inp = &(finfo->input_parms[iot->index]);
                term = inp->value;
                type = inp->base_typ.dsp_type;
                break;
            case DSP_TRANSFORM:
                trans = &(finfo->transforms[iot->index]);
                term = dsp_reduce( trans->expr, finfo->input_parms);
                break;
            case DSP_OUTPUT:       
                blk->out_offset(index);
                if ((index + DSP_OUTPUT_DESCRIPTOR_SIZE) >= MAX_INPUT_BLOCK_SIZE)                      
                    {
                    panic("Out of room in DSP function descriptor block");
                    return(NULL);
                    }
                out = finfo->output_parms;
                for (j = 0;j<finfo->number_of_outputs;j++,out++)
                    {
                    size = 1;
                    for (k=0;k<out->number_of_dimensions;k++)
                        {
                        aligned_term = (E_TERM*)alignGetLong((VOID *)&out->dimensions[k]);
                        term = dsp_reduce(aligned_term, finfo->input_parms);
                        if (!is_const(term->e_type))
                            panic("irreducible in expression\n");
                        size *= term->value.vals.val;
                        }
                    output_size += size;
                    }
                blk->set_output_desc ((output_size * output_dim), 0, 0, index);
                index += DSP_OUTPUT_DESCRIPTOR_SIZE;
                continue;

            default:
                panic("Illegal DSP IOT type\n");
                continue;
            }                                

        if (!is_const(term->e_type))
            panic("irreducible in expression\n");
        switch (type)
            {
            case DSP_TYPE_WORD:
                blk->set_block_val(term->value.vals.val ,index++);
                break;
            case DSP_TYPE_FRACTION:
                blk->set_block_val(dsp_convert_double(term->value.vals.dn,4), index++);
                break;
            case DSP_TYPE_PERCENT:
                blk->set_block_val(dsp_convert_double(term->value.vals.dn,9), index++);
                break;
            }
        }      
    blk->iblk_size(index);
    return(blk);
    }

/*-h-   E_TERM    *psym_to_e_term( PSYM_CONST *con_val , STS &sts)
 *
 *  PSYM_CONST      con_val;     Value returned from pat_get_expr
 *  STS             &sts;        Status returned
 *
 *  Converts a PSYM_CONST to an E_TERM of the equivalent type. It is 
 *  known that the PSYM is a constant.
 */

E_TERM    *psym_to_e_term( PSYM_CONST *con_val , STS &sts)
    {
    E_TERM  *expr;       
    LCOUNT   ival;
    DOUBLE   rval;
    
    if (con_val->psym_type() != CONST_PTYPE)
        {
        sts.error(BAD_CONST, "Must be a constant or literal value");
        return (0);
        }

    expr           = (E_TERM *) calloc(1, sizeof(E_TERM)); 
    expr->typ.dim  = NULL;

    switch (con_val->type())
        {
        case INT_TYPE:
            expr->e_type = L_ICON; 
            expr->typ.base_typ = ST_INTEGER; 
            ival = con_val->int_val(sts);
            if (!sts.ok()) return (0);
            expr->value.vals.val = ival;
            break;
           
        case REAL_TYPE:
            expr->e_type = L_FCON; 
            expr->typ.base_typ = ST_DOUBLE; 
            rval = con_val->real_val(sts);
            if (!sts.ok()) return (0);
            expr->value.vals.dn = rval; 
            break;
           
/* ---------- Leave these out for now ------------------------
        case SET_TYPE:
            expr->e_type = X_SETCON; 
            expr->typ.base_typ = ST_SET; 
            expr->value.vals.val = con_val->set_val(sts); 
            if (!sts.ok()) return 0;
            break;
           
        case LIST_TYPE:
            expr->e_type = X_LISTCON; 
            expr->typ.base_typ = ST_LIST; 
            expr->value.vals.val = con_val->list_val(sts); 
            if (!sts.ok()) return 0;
            break;
-------------------------------------------------------------
*/
        default:
            {
            sts.error(BAD_CONST, "Unrecognized constant or literal value");
            return (0);
            }
        }
    return (expr);   
    }
/*-h-   VOID    parse_dsp_inputs( FCT_INFO *finfo, STS &sts)
 *
 *  FCT_INFO       *finfo;
 *  STS             &sts
 *
 *  Parses the dsp input parameters and builds the expression tree
 *  pointers for each parameter into the finfo input parameter list.
 *  This is used to store the expressions temporarily until the
 *  trees can be extracted using dsp_reduce.
 *
 */

VOID parse_dsp_inputs( FCT_INFO *finfo, STS &sts)
    {
    LWORD i;   
    INPUT_PARAMETERS    *inp;
    E_TERM  *expr;       
    COUNT pos;
    PSYM_CONST  *con_term; 
    BOOL type_ok = YES;
    LWORD arg_type;
    LWORD param_type;
 
    
    for (i=0,inp=finfo->input_parms;i<finfo->number_of_inputs;i++,inp++)
        {       
        param_type = inp->base_typ.base_typ;
// BOBG: Comment out so code will compile
        //if (param_type == ST_LABEL_CONST)
            //param_type = ST_LWORD;
        con_term = pat_get_expr(sts);
        if (!sts.ok())
            return;
        expr = psym_to_e_term(con_term, sts); 
        if (!sts.ok())
            return; 
        arg_type = expr->typ.base_typ; 

        if (arg_type  != param_type)
            { 
            type_ok = NO;
            if (arg_type == ST_DOUBLE)
                {
                if (param_type & ST_REAL)
                    type_ok = YES;
                else if (param_type & ST_INT)
                    {
                    sts.error (STS_ERROR, 
               "Float or double seen where integer, word, or lword expected");
                    return;
                    }
                }  // arg_type == ST_DOUBLE
            else if (arg_type == ST_INTEGER)
                {
                if (param_type & ST_INT)
                    type_ok = YES;
                else if (param_type & ST_REAL)
                    {
                    sts.error (STS_ERROR,
                "Integer, word, or lword seen where float or double expected");
                    return;
                    }
                }  // arg_type == ST_REAL
            }  // arg_type != param_type

        if (! type_ok)
            {
            sts.error (STS_ERROR, 
              "Invalid type for dsp function parameter number %0d",  i + 1);
            return;
            } 

        pos = next_pos();
        inp->value = expr;
        if (i+1 < finfo->number_of_inputs)
            {
            if (!pat_need (O_COMMA, sts))
                return;
            }
        }
    }

/*-h- VOID FCT_INFO::print(STRM &strm, STS &sts)
 *                                           
 *      STRM        &strm       - stream to dump to 
 *      STS         &sts        - status class for errors
 *  
 *      Prints the info about a dsp56000 function
 */

VOID FCT_INFO::print (STRM &strm, STS &)
    {                           
    strm.printf("\tFunction: %s, Symbol %s, # Inputs %d, # Outputs %d, % Transforms %d, Code Adr %04X\n",
                        name, symbol_name, number_of_inputs,
                        number_of_outputs, number_of_transformations,
                        pointer_to_code);

    }


/*-h- CONSTRUCTOR FCT_INFO::FCT_INFO()
 *
 * Constructor for FCT_INFO class
 * 
 */
CONSTRUCTOR FCT_INFO::FCT_INFO()
    {
    *name = '\0';          
    *symbol_name = '\0'; 
    *help_string = '\0';
    number_of_iots = 0;          
    number_of_inputs = 0;
    sizeof_inputs = 0;           
    number_of_outputs = 0;
    number_of_transformations = 0;
    sizeof_transformations = 0;  
    number_of_transformation_terms = 0;  
    number_of_transformation_procs = 0;
    number_of_transformation_args = 0;
    pointer_to_code = 0;         
    order_list = NULL;
    input_parms = NULL;    
    output_parms = NULL;
    transforms = NULL;
    expressions = NULL;      
    procs = NULL;
    arguments = NULL;      
    }

/*-h- DESTRUCTOR FCT_INFO::~FCT_INFO()
 *
 * Destructor for FCT_INFO class
 * 
 */
DESTRUCTOR FCT_INFO::~FCT_INFO()
    {
    delete order_list; // all the structures pointed to 
                          // by the folowing pointers got deleted
    order_list = NULL;  
    input_parms = NULL;    
    output_parms = NULL;
    transforms = NULL;
    expressions = NULL;
    procs = NULL;     
    arguments = NULL;      
    }

/*-h- VOID INPUT_BLOCK::read_image (STRM &strm, STS &sts)
 *                                           
 *      STRM        &strm       - stream to read from
 *      STS         &sts        - status class for errors
 *      
 *      Reads in the contents of the input block structure
 */
VOID INPUT_BLOCK::read_image(STRM &strm, STS &sts)
    {                           
    strm.read_data ((IBLK_OBJ_ENTRY *)this, sizeof(IBLK_OBJ_ENTRY), sts, YES);
    strm.read_data (block, size * sizeof(LWORD), sts, YES);
    }

/*-h- VOID INPUT_BLOCK::print(STRM &strm)
 *                                           
 *      STRM            &strm       - stream to dump to 
 *      
 *      Print the contents of the input block structure
 */
VOID INPUT_BLOCK::print(STRM &strm)
    {                           
    LWORD       cntr;
    LWORD       o_off;
    LWORD       val;

    strm.printf ("\nINPUT BLOCK LISTING:\n");
    strm.printf ("\tInput Block Size         :   %4d\n", size + 3);
    strm.printf ("\tOutput Block Desc Offset :   %4d\n", off_to_out);
    strm.printf ("\tFunction Address         :   %4d  [0X%04X]\n", fct_adr, fct_adr);
    for (o_off = off_to_out, cntr = 0; cntr < o_off; cntr++)
        {
        strm.printf ("\tArgument                 :   %4d  [0X%04X]\n", block[cntr], block[cntr]);
        }
    strm.printf ("\tOUTPUT DESCRIPTOR\n");
    cntr = o_off;
    val = block[cntr++];
    strm.printf ("\t   Size of Output Record :   %4d  [0X%04X]\n", val, val);
    val = block[cntr++];
    strm.printf ("\t   Current Output Offset :   %4d  [0X%04X]\n", val, val);
    val = block[cntr++];
    if (!cmf_test)
       strm.printf ("\t   Offset of Output      :   %4d  [0X%04X]  (Output block #)\n", val, val);
    for (o_off = size; cntr < o_off; cntr++)
        {
        val = block[cntr];
        strm.printf ("\tArgument                 :   %d  [0X%04X]\n", val, val);
        }
    strm.printf ("\n");
    }


/*-h-   CONSTRUCTOR INPUT_BLOCK::INPUT_BLOCK (const INPUT_BLOCK &dsp, DECL *decl = NULL)
 * 
 *      Copy constructor for INPUT_BLOCK. 
 */ 
 
CONSTRUCTOR INPUT_BLOCK::INPUT_BLOCK (const INPUT_BLOCK &ib)
    { 
    LWORD idx;
    size = ib.size;
    off_to_out = ib.off_to_out;
    fct_adr = ib.fct_adr;
 
    for (idx = 0; idx < size; idx++)
        block[idx] = ib.block[idx];
    for (idx = size; idx < MAX_INPUT_BLOCK_SIZE; block[idx++] = 0)
        ;
    }
/*-h-   CONSTRUCTOR INPUT_BLOCK::INPUT_BLOCK ()
 * 
 *      Constructor for INPUT_BLOCK. 
 */ 
 
CONSTRUCTOR INPUT_BLOCK::INPUT_BLOCK ()
    { 
    size = 0;
    off_to_out = 0;
    fct_adr = 0;
    for (INT idx = 0; idx < MAX_INPUT_BLOCK_SIZE; idx++)
        block[idx] = 0;
    }
/*-h- VOID OUTPUT_BLOCK::print(STRM &strm)
 *                                           
 *      STRM            &strm       - stream to dump to 
 *      
 *      Print the contents of the output block structure
 */
VOID OUTPUT_BLOCK::print(STRM &strm)
    {                           
    strm.printf ("\nOUTPUT BLOCK LISTING:\n");
    strm.printf ("\tOutput Block Size        :   %4d\n", size);
    if (!cmf_test)
        strm.printf ("\tXADDR (offset)           :   %4d\n", xaddress);
    }


/*-h- LCOUNT INPUT_BLOCK::object_file_entry(STRM &obj, STS &sts)
 *
 *  STRM & obj    - file to write into
 *  STS  & sts    - returned status
 *  
 *  Writes IBLK_OBJ_ENTRY and block[] portions of INPUT_BLOCK class 
 *  into stream file 'obj'.
 *  Returns the number of bytes written
 */
LCOUNT INPUT_BLOCK::object_file_entry(STRM &obj, STS & sts )
    {
    obj.write(this, sizeof(IBLK_OBJ_ENTRY), sts);
    if(!sts.ok())
        return(0);
        
    obj.write(block, ( size * sizeof(WORD) - sizeof(IBLK_OBJ_ENTRY)) , sts);
    if(!sts.ok())
        return(0);
     
    return(size * sizeof(WORD));
    } 
 
/*-h-   BOOL INPUT_BLOCK::operator== (const INPUT_BLOCK &ib) 
 * 
 *      INPUT_BLOCK     &ib     - input block to compare this to 
 * 
 *      returns YES if the input blocks are the same, NO otherwise.  Every 
 *      entry of IBLK_OBJ_ENTRY and the data in the block must match
 */

BOOL INPUT_BLOCK::operator== (const INPUT_BLOCK &ib) 
{ 
    INT     i;

    if ((size != ib.size) || (off_to_out != ib.off_to_out)  
        || (fct_adr != ib.fct_adr)) 
        return (NO); 
 
    for (i = 0; i < (int)ib.size; i++) 
        if (block[i] != ib.block[i])
            return (NO); 
 
    return (YES); 
}
        

/*-h-   TEXT *BLK_ENTRY::txt() 
 * 
 *      Returns  a one line textual description of the block entry 
 */ 
 
TEXT *BLK_ENTRY::txt() 
{ 
    PRIVATE TEXT    buff[200];
 
    sprintf (buff, "%s (new_flag = %s)", symbol->decl_txt(), 
             new_flag ? "YES" : "NO"); 
    return (buff); 
} 
 
/*-h-   VOID BLK_ENTRY::print (STRM &strm) 
 * 
 *      STRM        &strm       - strm to print to
 * 
 *      prints the blk entr to the specified strm 
 */ 
 
VOID BLK_ENTRY::print (STRM &strm) 
    {
    STS sts(STS_DIE);
    symbol->print (strm, sts);  
    strm.printf ("    new_flag = %s\n", new_flag ? "YES" : "NO"); 
    }
 
/*-h-   VOID BLK_ENTRY_TBL::dump (STRM &strm) 
 * 
 *      STRM        &strm       - strm to dump to 
 * 
 *      dumps the input block table to the specified strm 
 */ 
 
VOID BLK_ENTRY_TBL::dump (STRM &strm) 
{ 
    INDENT_STRM iout (&strm);
    INT         i; 
    BLK_ENTRY   *iblk; 
 
    for (i = 0; i <= max_alloc(); i++) 
        { 
        iblk = operator[] (i); 
        if (iblk) 
            { 
            iout.printf ("Input block %d:\n", i); 
            iout.push_indent();
            iblk->print (iout); 
            iout.pop_indent();
            }
        } 
 
} 
 
/*-h-   INT IBLK_ENTRY::obj_size () 
 * 
 *      Returns the size (in bytes) of the entry in the object file.  This 
 *      includes all of the data written by IBLK_ENTRY::write_obj().  If this  
 *      input block is only a macro (ie, there is no real input block here) 
 *      0 is returned.
 */ 
 
INT IBLK_ENTRY::obj_size() 
{ 
    INPUT_BLOCK *iblk; 
 
    iblk = ((PSYM_DSP *) (symbol->val))->input_block(); 
    if (!iblk) 
        return (0);

    return (sizeof (USE_OBJ_ENTRY) + iblk->iblk_tot_size());
} 

/*-h-   VOID IBLK_ENTRY::write_obj (BLK_USE *blk, STRM &strm, STS &sts) 
 * 
 *      BLK_USE     *blk        - block information to write out ahead of the 
 *                                input block (block # and use count) 
 *      STRM        &strm       - strm to write to 
 *      STS         &sts        - returned status 
 * 
 *      writes the USE_OBJ_ENTRY (from blk) followed by the input block.  If 
 *      There is no actual input block (ie, function is just a macro) it does 
 *      nothing.
 */ 
 
VOID IBLK_ENTRY::write_obj (BLK_USE *blk, STRM &strm, STS &sts) 
{ 
    INPUT_BLOCK *iblk; 
 
    iblk = ((PSYM_DSP *) (symbol->val))->input_block();
    if (!iblk) 
        return; 
 
    blk->write_use_obj_entry (strm, sts);  
    if (!sts.ok()) return; 

    iblk->write (strm, sts);
    if (!sts.ok()) return; 
 
} 

/*-h-   INT MBLK_ENTRY::obj_size ()
 * 
 *      Returns the size of this measure block entry in the object file
 *      in bytes.  Since all measure blocks are the same size, this
 *      always returns the same value
 */

INT MBLK_ENTRY::obj_size()
{
    return (sizeof (VMS8_MBLOCK_ENTRY) + sizeof (USE_OBJ_ENTRY));
}

/*-h-   VOID MBLK_ENTRY::write_obj (BLK_USE *blk, STRM &strm, STS &sts)
 *
 *      BLK_USE     *blk        - block information to write out ahead of the
 *                                measure block (block number and use count)
 *      STRM        &strm       - strm to write to
 *      STS         &sts        - returned status
 *
 *      Writes the USE_OBJ_ENTRY (from blk) followed by the measure
 *      block.  If there is no measure block, returns a bad status
 */

VOID MBLK_ENTRY::write_obj (BLK_USE *blk, STRM &strm, STS &sts)
{
    VMS8_MBLOCK     *mblk;

  /*get the measure block*/
    mblk = ((PSYM_DSP *)(symbol->val))->meas_block();
    if (!mblk)
        {
        sts.error (STS_ERROR, 
                   "MBLK_ENTRY::write_obj: symbol '%s' has no measure block",
                   symbol->decl_txt());
        return;
        }

  /*write the use information*/
    blk->write_use_obj_entry (strm, sts);
    if (!sts.ok()) return;

  /*write the measure block*/
    mblk->write (strm, sts);
    if (!sts.ok()) return;
}

/*-h-   INT OBLK_ENTRY::obj_size () 
 * 
 *      Returns the size (in bytes) of the entry in the object file.  This 
 *      is the sizeof OBLK_OBJ_ENTRY 
 */ 
 
INT OBLK_ENTRY::obj_size() 
{ 
    return (sizeof (OBLK_OBJ_ENTRY));
} 

#ifdef SPG_IMPLEMENTED
/*-h-   LCOUNT SPG_BLK_ENTRY::obj_size () 
 * 
 *      Returns the size (in bytes) of the entry in the object file.  This 
 *      is the sizeof OBLK_OBJ_ENTRY 
 */ 
 
INT SPG_BLK_ENTRY::obj_size() 
{ 
    return (sizeof (OBLK_OBJ_ENTRY));
} 

/*-h-   VOID SPG_BLK_ENTRY::write_obj (BLK_USE *blk, STRM &strm, STS &sts) 
 * 
 *      BLK_USE     *blk        - block information to write out ahead of the 
 *                                output block (block # and use count) 
 *      STRM        &strm       - strm to write to 
 *      STS         &sts        - returned status 
 * 
 *      writes OBLK_OBJ_ENTRY (block number and sizeof block).   
 */ 
 
VOID SPG_BLK_ENTRY::write_obj (BLK_USE *blk, STRM &strm, STS &sts) 
{ 
    PSYM_SPG_BLK    *psym_spg = (PSYM_SPG_BLK *) (symbol->val);
    OBLK_OBJ_ENTRY  o_obj_entry; 
 
    o_obj_entry.oblk_number = blk->block(); 
    o_obj_entry.size = psym_spg->dim_size(); 
 
    strm.write (&o_obj_entry, sizeof (OBLK_OBJ_ENTRY), sts); 
    if (!sts.ok()) return;
} 
#endif
    
/*-h-   VOID BLK_USE::print (STRM &strm, STS &sts) 
 * 
 *      STRM            &strm           - strm to print to 
 *      STS             &sts            - returned status 
 * 
 *      prints blk_use information to the specified strm 
 */ 
 
VOID BLK_USE::print (STRM &strm, STS &) 
{ 
    strm.printf ("block %3d used %3d times [%s]\n", block_no, use,  
                  new_blk ? "new" : "old"); 
}

/*-h-   LCOUNT SSD_BLK_ENTRY::obj_size () 
 * 
 *      Returns the size (in bytes) of the entry in the object file.  This 
 *      is the sizeof OBLK_OBJ_ENTRY 
 */ 
 
INT SSD_BLK_ENTRY::obj_size() 
{ 
    return (sizeof (OBLK_OBJ_ENTRY));
} 

/*-h-   VOID SSD_BLK_ENTRY::write_obj (BLK_USE *blk, STRM &strm, STS &sts) 
 * 
 *      BLK_USE     *blk        - block information to write out ahead of the 
 *                                output block (block # and use count) 
 *      STRM        &strm       - strm to write to 
 *      STS         &sts        - returned status 
 * 
 *      writes OBLK_OBJ_ENTRY (block number and sizeof block).   
 */ 
 
VOID SSD_BLK_ENTRY::write_obj (BLK_USE *blk, STRM &strm, STS &sts) 
{ 
    PSYM_SSD_BLK    *psym_ssd = (PSYM_SSD_BLK *) (symbol->val);
    OBLK_OBJ_ENTRY  o_obj_entry; 
 
    o_obj_entry.oblk_number = blk->block(); 
    o_obj_entry.size = psym_ssd->dim_size(); 
 
    strm.write (&o_obj_entry, sizeof (OBLK_OBJ_ENTRY), sts); 
    if (!sts.ok()) return;
} 


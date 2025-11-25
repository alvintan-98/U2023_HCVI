#ifdef CLASS_DOC 
 
NAME  FCT_INFO
    
 
BASE CLASS 

    none

SYNOPSIS 
    
    FCT_INFO();
     ~FCT_INFO();
    VOID        print (STRM &strm = strm_stdout, STS &);

DATA TYPES 

    DSP_DATA_TYPE           - Enumeration
    DSPFILE_HDR             - Structure
    USE_DSP_DATA            - Structure
    DSP_OUTPUT_DESCRIPTOR   - Structure
    INPUT_PARAMETERS        - Structure
    OUTPUT_PARAMETERS       - Structure
    TRANSFORMATIONS         - Structure
    IOT_TYPE                - Structure
    DSP_HASH_ENTRY          - Structure


DESCRIPTION

    This file describes the building blocks found in the dsp_functions file
    that is included to define the library of dsp functions available in the 
    pattern.  The structures defined here are found throughout that file.
   
    The class FCT_INFO is the fundamental description of a DSP function within
    the VMS DSP56K processor.  It describes the function, the number and type
    of input and output values, the data transformations that should occur.  It
    also provides a help message on how to use the function.


METHODS 

    FCT_INFO();

        Create a nulled FCT_INFO instance.

     ~FCT_INFO();

        Delete a FCT_INFO.

    VOID print (STRM &strm = strm_stdout, STS &);

        Print a textual description of the function to stream strm.


EXAMPLES 

SEE ALSO 

KEYWORDS 
 
NOTES 

REVISION HISTORY 

    04-12-02    phud    Removed ALIGN_WORD macros from OUTPUT_PARAMETERS
                        and INPUT_PARAMETERS structure defs.
    08-16-94    Ken     Fixed Sun alignment problem
    07-29-94    Ken     Fixed ALIGN_WORD on text entities..
    02-11-92    Ken     Updated & corrected the documentation
    06-30-91    EYM     Added constructor , destructor  to FCT_INFO class             
    06-27-91    Ken     Changed FCT_INFO to class and added print method
    06-11-91    Ken     Removed input_block class & added structs for io_blocks
    15-May-91   EYM     Added PSYM_DSP symbol of type DSP_PTYPE for dsp codes macros
    30-Apr-91   Ken     Added label_index set & retrieve methods to PSYM_LABEL
    26-Apr-91   JHP     Fixed constructor for PSYM_CONST, removed C++ warnings
    07-Apr-91   EYM     Added operators  operator= 
    28-Mar-91   EYM     Added PSYM_CONST() constructor                              
    25-Jan-91   JHP     Created

    Copyright 1990-1991, LTX Corporation, Westwood, MA

#endif // CLASS_DOC

#ifndef IOBLOCKSHXX 
#define IOBLOCKSHXX

#ifndef 
#define 
#endif

#ifndef TYPECAST 
#define TYPECAST 
#endif

#include <util/ltx_trans_path.h>
#include "include/ltx2.h"
#include "include/f_strm.hxx"
#include "include/input_block.hxx"
#include "include/output_block.hxx"

typedef struct proc     PROC; 
typedef struct e_term   E_TERM;
//struct ARG_LIST; 
struct STMT;

#define DSP_VERSION_NUMBER 2
#define DSP_SIGNATURE 0xfeedface                                 

#define VMS8_PIN    0x8000
#define VMS20_PIN   0x4000
#define CPM_PIN     0x2000
#define SPGR_PIN    0x1000
#define SPGS_PIN    0x0800
#define PIN_MASK    0xF800

/*
    Each file contains the following file header with the version number and DSP
    signature embedded for identification
    If the number of errors is non-zero information may be missing from the
    DSP 56000 file.
*/
       
typedef enum { DSP_TYPE_WORD= 1, DSP_TYPE_FRACTION, DSP_TYPE_PERCENT } DSP_DATA_TYPE;


typedef struct dsp_type_def
    {          
    BASE_TYP        base_typ   ;/* ST_xxx are now 32 bit (LWORDS) */
    DSP_DATA_TYPE   dsp_type   ;
    } DSP_TYPE;              



struct DSPFILE_HDR
    {
    LWORD   version_number               ;
    LWORD   signature                    ;
    LWORD   number_of_measure_functions  ;
    LWORD   number_of_errors             ;
    LWORD   sizeof_dsp_load_image        ;  /* The load image file size (contained immediately after the header */
    TEXT    *dsp_load_image              ;        /* The actual load image file (word aligned ) */
    };                                                    



struct USE_DSP_DATA
    {
    TEXT            *name;                 /* module pathname */
    COUNT           name_pos ;   /* Position of name in line */
    DSPFILE_HDR    *header   ;   /* DSP function file header */
    LWORD           status   ;   /* status of the Apollo file system call */
    };


typedef struct 
    {          
    LWORD   size_of_answer_array;   /* in words */
    LWORD   current_answer_array_offset;    /* in words from beginning of OUTPUT_BLOCK */
    LWORD   start_address_of_answer_array;  /* In compiler this is an offset into the DSP_OUTPUT descriptor file */
    } DSP_OUTPUT_DESCRIPTOR;

#define DSP_OUTPUT_DESCRIPTOR_SIZE (sizeof(DSP_OUTPUT_DESCRIPTOR)/sizeof(LWORD))




struct INPUT_PARAMETERS
    {
    TEXT name[32]       ;
    DSP_TYPE   base_typ ;
    E_TERM  *value      ;
    BOOL    omit        ;
    } ;


/*
    Each output parameter consists of the following information 
*/             


typedef struct output_parms
    {                   
    DSP_TYPE base_typ         ;
    WORD number_of_dimensions ;
    E_TERM *dimensions[10]    ;
    } OUTPUT_PARAMETERS;


/*
    Each transformation consists of the following information :
    NOTE: The transformation expression pointers are converted to indicies into the
        expression array.

*/
    

typedef struct transform 
    {
    DSP_TYPE   base_typ ;
    E_TERM *expr        ;
    } TRANSFORMATIONS;     

             
typedef enum { DSP_INPUT, DSP_TRANSFORM, DSP_OUTPUT } IOT_DESCRIPTOR;

typedef struct iotlist
    {                 
    IOT_DESCRIPTOR     iot_descriptor ;
    LWORD   index                     ;      /* index into the appropriate section (input, transform, output) */
    } IOT_TYPE;

    
class FCT_INFO
    {
public:
    DSPFILE_HDR  *header_pointer;       /* Pointer to the header block */
    LWORD   sizeof_record;              /* Size including all subsequent information =
                                            sizeof(FUNCTION_INFO) + 
                                            number_of_iots * sizeof (IOT_TYPE) +
                                            number_of_inputs * sizeof(INPUT_PARAMETERS) +
                                            number_of_outputs * sizeof(OUTPUT_PARAMETERS) +
                                            number_of_transformations * sizeof(TRANSFORMATIONS) +
                                            number_of_transformation_terms * sizeof(E_TERM)
                                        */
    TEXT    name[32];             
    TEXT    symbol_name[32];            /* Symbol name in the DSP load file */
    TEXT    help_string[512];       
    LWORD   number_of_iots;             /* Size is derived from size of other sections */
    LWORD   number_of_inputs;
    LWORD   sizeof_inputs;              /* Number of 24 bit DSP words */
    LWORD   number_of_outputs;
    LWORD   number_of_transformations;
    LWORD   sizeof_transformations;     /* Number of 24 bit DSP words */
    LWORD   number_of_transformation_terms;  
    LWORD   number_of_transformation_procs;
    LWORD   number_of_transformation_args;
    LWORD   pointer_to_code;            /* 16 bit absolute addess of function ind DSP56000 memory */
    IOT_TYPE            *order_list;
    INPUT_PARAMETERS    *input_parms;     /* Can fill these pointers in from the information in the header */
    OUTPUT_PARAMETERS   *output_parms;
    TRANSFORMATIONS     *transforms;
    E_TERM              *expressions;      
    PROC                *procs;
    ARG_LIST            *arguments;       /* arguments to BIF's */
    FCT_INFO();
     ~FCT_INFO();
    VOID        print (STRM &strm, STS &);
    VOID        print (STRM &strm = strm_stdout) { STS sts(STS_DIE); print(strm, sts); }
    };

typedef struct dsp_hash_entry
    {
    struct  dsp_hash_entry *next;
    FCT_INFO   *finfo;
    STMT  *use_dsp_stmt;
    } DSP_HASH_ENTRY;

//############################################################################
//#
//#         P R O T O T Y P E S   F O R   I O _ B L O C K S . C X X 
//#
//############################################################################
LWORD dsp_convert_double( DOUBLE d, LWORD left_digits);
INPUT_BLOCK *make_inputs(FCT_INFO *finfo, LWORD output_dim, STS &sts);
//E_TERM    *psym_to_e_term( PSYM_CONST *con_val , STS &sts);
VOID parse_dsp_inputs( FCT_INFO *finfo, STS &sts);
VOID print_input_block(INPUT_BLOCK *ib, STRM &strm, STS &sts);

#endif  // IOBLOCKSHXX

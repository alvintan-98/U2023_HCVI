#ifdef CLASS_DOC 
 
NAME  INPUT_BLOCK
    
 
BASE CLASS 
    struct IBLK_OBJ_ENTRY

SYNOPSIS 

INPUT_BLOCK     LWORD       oblk_size() 
                LWORD       iblk_tot_size()
                LWORD       iblk_size() 
                VOID        iblk_size (LWORD sz) 
                LWORD       out_offset() 
                VOID        out_offset (LWORD offset) 
                LWORD       fct_ptr()
                VOID        fct_ptr (LWORD addr)
                VOID        set_output_desc (LWORD ans_size, LWORD ans_off, LWORD ans_start, LWORD index)
                VOID        output_start (LWORD val)
                LWORD       output_start ()
                VOID        set_block_val (LWORD val, LWORD index)
                LWORD       get_block_val (LWORD index)
                LCOUNT      object_file_entry(STRM & obj, STS &sts);
                LWORD       *get_block ()
                VOID        print(STRM &strm);
                VOID        write (STRM &strm, STS &sts) 
                VOID        read_image(STRM &strm, STS &sts)

DATA TYPES 

DESCRIPTION

    Input blocks are the parameter passing method to DSP56K function calls.
    They are defined ONLY as the result of a 'define dp vmsxx function...'
    instruction within a pattern.  

    There is a single application wide table of input blocks from which all
    input blocks are allocated.  There is one such table for each type of 
    VMS.  This table is declared in io_blocks.cxx.   The entries in this 
    table are of the class IBLK_ENTRY [see io_blk_entry.hxx] which contains
    a ptr to the symbol which represents the DSP function and its arguments.
    The symbol [class PSYM_DSP] contains the ptr to the input block class.

    When an input block is referenced by symbol name in a pattern, then the 
    use count for that input block in incremented. [see pat_info.hxx]

    The input block consists of a header structure followed by the input block
    itself.  The following describes the structure of a typical input block.


                    [ Size of block portion         ]
                    [ Offset to output descriptor   ]
                    [ Address of the DSP function   ]
   Start of Block ->[ Arguments to function         ]
                            ...
   Descriptor Blk ->[ Answer size                   ]
                    [ Offset to current ans block   ]
                    [ Start adr of 1st ans block    ]

METHODS 

    LWORD       oblk_size() 

        Returns the 'answer size' portion of the output descriptor block which
        is found at start_of_block[offset_to_output].

    LWORD       iblk_tot_size()

        Returns the total size [ I N   B Y T E S ] of the instance of the class
        including the header and the block of data.

    LWORD       iblk_size() 

        Returns the size of the input block.  NOTE: this is the size in LWORDS
        of the block portion of the class, not the size of the instance of
        the class. The total size is the size of the block + size of IBLK_OBJ_ENTRY.

    VOID        iblk_size (LWORD sz) 

        Sets the size of the block portion of the class.

    LWORD       out_offset() 

        Returns the offset to the output descriptor within the block.

    VOID        out_offset (LWORD offset) 

        Sets the offset to the output descriptor within the block.

    LWORD       fct_ptr()

        Returns the address of the DSP function within the DSP memory.

    VOID        fct_ptr (LWORD addr)

        Sets the address of the DSP function.

    VOID        set_output_desc (LWORD ans_size, LWORD ans_off, LWORD ans_start, LWORD index)

        Fills in an output descriptor at location 'index' within the block.

    VOID        output_start (LWORD val)
    LWORD       output_start ()

        Fills in or returns the output [answer] location within the output descriptor block.

    VOID        set_block_val (LWORD val, LWORD index)

        Fills in an arbitrary location with the block portion of the input block.

    LWORD       get_block_val (LWORD index)

        Returns the value in an arbitrary location within the block portion of 
        the input block.

    LCOUNT      object_file_entry(STRM & obj, STS &sts);

        Writes out the input block object to stream obj

    LWORD       *get_block ()

        Returns an LWORD ptr to the start of the block portion of the input block.

    VOID        print(STRM &strm);

        Print a textual description of the input block to stream strm.

    VOID write (STRM &strm, STS &sts) 
 
        Writes the input block to the specified strm.  This includes the 
        IBLK_OBJ_ENTRY and the input block itself. 

    VOID read_image(STRM &strm, STS &sts)

        Reads the data from stream and fills in the input block.

EXAMPLES 

SEE ALSO 

KEYWORDS 
 
NOTES 

REVISION HISTORY 
       
    02-15-95    Ken     Moved INPUT_BLOCK constructor to io_blocks.cxx
    02-14-95    Ken     Fully initialized the block array
    05-13-93    JHP     Added pin to DP_IBLK_ENTRY
    04-13-93    Ken     Added iblk_tot_size() 
    03-19-93    JHP     Moved MAX_INPUT_BLOCK_SIZE into the portion of the 
                        file available to C routines so the TC could use it
    12-11-92    Ken     Modified the constructor
    03-09-92    JHP     Added write()
    02-11-92    Ken     Updated & corrected the documentation
    11-Sep-91   Ken     Added method to return output block size
    09-08-91    EYM     Made it possible this file to be included
                        into C and C++ code.
                        Created IBLK_OBJ_ENTRY structure and included it into INPUT_BLOCK.
                        Added object_file_entry() and get_block().

    Copyright 1990-1991, LTX Corporation, Westwood, MA

#endif /* CLASS_DOC */

#ifndef INPUTBLKHXX 
#define INPUTBLKHXX

typedef struct iblk_obj_entry
    {
    LWORD       size;               /* The size of the block in LWORDS not     */
                                    /* include this header structure           */
    LWORD       off_to_out;         /* Offset in block to output descriptors.  */
    LWORD       fct_adr;            /* Address in DSP56K-land of the function. */
    } IBLK_OBJ_ENTRY;
                      
#define MAX_INPUT_BLOCK_SIZE 64

/* 
 *  The input block description sent to the DP from the TC when loading. 
 *  The block will be sized according to iblk.size 
 */ 

typedef struct dp_iblk_entry 
    { 
    COUNT           pin;                /* pin to load block on */
    LWORD           addr;               /* address at which to load the block */ 
    IBLK_OBJ_ENTRY  iblk;               /* descriptor of the input block      */ 
    LWORD           block[MAX_INPUT_BLOCK_SIZE]; 
    } DP_IBLK_ENTRY;

/* return the full size of the entry in bytes */
#define DP_IBLK_ENTRY_SIZE(e) ((sizeof (DP_IBLK_ENTRY) - (sizeof (LWORD) * MAX_INPUT_BLOCK_SIZE)) \
                              + (sizeof (LWORD) * (e)->iblk.size))

#if defined (_LTX_CXX) && !defined (_TC_PMGR)

#include <util/ltx_trans_path.h>
//#include "include/lbl_term.hxx"
//#include "include/pat_info.hxx"
//#include "include/psym_dsp.hxx"

// 
//  Input Block Class 
//
//      This class contains information dsp56000 function calls.  The parameters
//      to these calls, include the locations to store answers are passed via these
//      input blocks.
// 
class INPUT_BLOCK : public IBLK_OBJ_ENTRY
    { 
    LWORD       block[MAX_INPUT_BLOCK_SIZE];    // Array containing parameters & output
                                                //   descriptions.
public: 
    INPUT_BLOCK ();
    INPUT_BLOCK (const INPUT_BLOCK &);

    LWORD       oblk_size() 
                    { return (block[off_to_out]); } 
    LWORD       iblk_tot_size()
                    { return (sizeof (IBLK_OBJ_ENTRY) + (size * sizeof(LWORD))); }
    LWORD       iblk_size() 
                    { return (size); } 
    VOID        iblk_size (LWORD sz) 
                    { size = sz; }
    LWORD       out_offset() 
                    { return (off_to_out); } 
    VOID        out_offset (LWORD offset) 
                    { off_to_out = offset; }
    LWORD       fct_ptr()
                    { return (fct_adr);}
    VOID        fct_ptr (LWORD addr)
                    { fct_adr = addr; }

    VOID        set_output_desc (LWORD ans_size, LWORD ans_off, LWORD ans_start, LWORD index)
                    {
                    block[index] = ans_size;
                    block[index+1] = ans_off;
                    block[index+2] = ans_start;
                    }
    VOID        output_start (LWORD val)
                    { block[off_to_out + 2] = val;}

    LWORD        output_start ()
                    { return(block[off_to_out + 2]);}

    VOID        set_block_val (LWORD val, LWORD index)
                    { block[index] = val;}

    LWORD       get_block_val (LWORD index)
                    { return (block[index]);}
    LCOUNT      object_file_entry(STRM & obj, STS &sts);
    LWORD       *get_block ()
                    { return (block);}

    VOID        print(STRM &strm);
    VOID        write (STRM &strm, STS &sts) 
                    {  
                    strm.write ((IBLK_OBJ_ENTRY *)this,  
                           (sizeof (IBLK_OBJ_ENTRY) + (size * sizeof (LWORD))), sts);
                    }
    VOID        write (STRM &strm) { STS sts(STS_DIE); write(strm, sts); }    
    VOID        read_image(STRM &strm, STS &sts);
    BOOL        operator== (const INPUT_BLOCK &ib);
    };            

#endif /* _LTX_CXX */
#endif /* INPUTBLKHXX */


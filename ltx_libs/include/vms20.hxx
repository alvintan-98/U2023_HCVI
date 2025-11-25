#ifdef CLASS_DOC 
 
NAME
    VMS20.HXX  - control pattern vms20 section
 
BASE CLASS 

     VMS20_UCODE_ENTRY structure

SYNOPSIS 

    VMS20_UCODE()
    VMS20_UCODE (const VMS20_UCODE &uc) 
    VOID        print (INT dev = 0, STRM &strm = strm_stdout, STS &);
    BOOL        get_ucode_instructions (WORD *conflict, BOOL pattern, STS &sts);
    VOID        get_ucode (COUNT dev_no, STS &sts);
    WORD        input_adr()
    PSYM_DSP    *symbol_ref()
    VOID        use (COUNT dev_no, STS &sts)
    VOID        read (STRM &strm, STS &sts) 
    VOID        write (STRM &strm, STS &sts)
    VOID        patch_dsp() 

DATA TYPES 

    VMS20_UCODE_ENTRY     - the microcode structure for the VMS20 

DESCRIPTION

METHODS 

    VMS20_UCODE()

        Creates a nulled instance of the class.

    VMS20_UCODE (const VMS20_UCODE &uc) 

        Copy constructor for the class.

    VOID        print (INT dev = 0, STRM &strm = strm_stdout, STS &);

        Prints a textual description of the VMS20 ucode for a vector to strm.

    BOOL        get_ucode_instructions (WORD *conflict, BOOL pattern, STS &sts);

        Compiles the microcode portion of a VMS20 instruction.  This is used
        in several instructions.  In the 'define dp vms20 function.. ', the 
        'execute dp vms20 ...' runtime instruction, and the VMS20 field
        of a cpm vector.  It parses only the microcode, not the references to 
        DSP functions.

    VOID        get_ucode (COUNT dev_no, STS &sts);

        This is the outer layer of the VMS20 vector compilation in that it will
        compile both the microcode and any DSP function references.  It calls the
        get_ucode_instructions method to perform part of this.

    WORD    get_cpm_data_word()

        Returns the value of the cpm_data_word unconditionally.


    WORD        input_adr()

        Returns the value of the cpm_data_word if the cpy_sel opcode is CPY_DSP_CMD
        else it returns 0.  If the cpy_sel opcode is CPY_DSPCMD the cpm_data_word
        contains the input block number during compilation, and the actual address
        during loading.

    VOID        input_adr(WORD adr)

        Sets the value of the cpm_data_word to adr.

    PSYM_DSP    *symbol_ref()

        Returns a ptr to the dsp type symbol referenced in the ucode if any.


    VOID    use (COUNT dev_no, STS &sts)

        Implements the use function by sequencing through the input/output
        blocks and incr the use counts for those referenced.

    VOID read (STRM &strm, STS &sts)  
 
        Reads the VMS20_UCODE_ENTRY structure from the specified strm 

    VOID write (STRM &strm, STS &sts)

        Writes the VMS20_UCODE_ENTRY structure to the specified strm

    VOID patch_dsp() 
 
        patches the dsp input block reference in the microcode to the correct 
        input block number.  Can only be called when the prog_info->vms20_input 
        table is complete. 


NOTES 

REVISION HISTORY 

    96-09-17    tomb    Resolve compilation messages reported by insight of
                        insure++ 3.0 (SPR 9280).
    05-14-96    Ken     Added #define DP_OP_SRCCONT  23
    10-24-94    Ken     Added   WORD  get_cpm_data_word() to get an unconditional 
                            copy of the cpm_data_word.
    08-23-94    Leo     Added a new conflict flag is_not_new. It will be
                        set to 0 which means that the psym_dsp is new on
                        creation. The flag will get checked when the
                        VMS20_UCODE gets used. . . and the blocks will get
                        their new flag set correctly. it will get reset to 1
                        after all the parsing is finished, after change_decl
                        call in pat_stmt.cxx via a call to reset_new().
    09-01-94    Ken     Fixed ALIGN_WORD in structs
    03-30-94    alski   Added ALIGN_WORD to structs.
    06-09-93    Ken     Removed use_info from get_ucode call
    05-13-93    JHP     Added incr_vms20_ucode structure
    04-28-93    Ken     Added input_adr() method
    03-08-92    JHP     Added read(), write() and patch_dsp()
    03-06-92    Ken     Deleted dsp_input_adr from VMS20_UCODE_ENTRY
    03-02-92    Ken     Added symbol_ref and use methods
    02-11-92    Ken     Updated & corrected the documentation
    01-19-92    JHP     Added include/patrn_defs.h
    11-05-91    EYM     Included dsp_input_adr into VMS20_UCODE_ENTRY; deleted copy dsp_input_adr
                        from copy constructor
    10-11-91    JHP     Added copy constructor to VMS20_UCODE
    09-08-91    EYM     Made it possible this file to be included
                        into C and C++ code.
                        Created VMS20_UCODE_ENTRY structure and included it into VMS20_UCODE.
    08-15-91   Ken     Added routine to return the VMS8 input block addr
    06-11-91   Ken     Changed VMS20_UCODE to a class with constructor
    05-22-91   Ken     Created

    Copyright 1990-1991, LTX Corporation, Westwood, MA

#endif /* CLASS_DOC */

#ifndef VMS20HXX 
#define VMS20HXX     

#include <util/ltx_trans_path.h>
#include "include/patrn_defs.h"

/* Definition of conflict types for parsing vms20 microcode */

#define TYPE1_CONFLICT  0x01
#define SDATA_CONFLICT  0x02
#define SYN_CONFLICT    0x04
#define is_not_new      0x400

/*
 ********************************************************************************
 *******************************      Opcodes    ********************************
 ********************************************************************************
 ********* Make sure these codes match those in patrn_defs.h!!! *************
 */
#define DP_OP_SYNSTA    1
#define DP_OP_SYNLDA    2
#define DP_OP_SYNFFL    3
#define DP_OP_SYNFFP    4
#define DP_OP_SYNMSK    5
#define DP_OP_SYNSDS    6
#define DP_OP_SYNSDC    7
#define DP_OP_SHIFT     8
#define DP_OP_SDATA0    9
#define DP_OP_SDATA1   10
#define DP_OP_JTRSTA   11
#define DP_OP_JTRLDA   12
#define DP_OP_JTRINC   13
#define DP_OP_SYNST    14
#define DP_OP_SYNSP    15
#define DP_OP_DIGSTA   16
#define DP_OP_DIGCNT   17
#define DP_OP_DSPCMD   18
#define DP_OP_DIGDIV   19
#define DP_OP_DIGST    20
#define DP_OP_DIGSP    21
#define DP_OP_DIGMEAS  22
#define DP_OP_SRCCONT  23



typedef struct vms20_ucode_entry
    {
    WORD cpm_data_word:16 ALIGN_WORD;   /* data field, used by cpy_sel opcodes */

    WORD cpy_sel:3 ALIGN_WORD; /* opcodes that use data field, see    */
                             /* definition below                    */
    WORD mea_tgen_en:1;      /* meassp   0x1000                     */
    WORD mea_tgen_start:1;   /* measst   0x0800 (also turns on meassp) */
    WORD src_tgen_en:1;      /* srcsp    0x0400                        */
    WORD src_tgen_start:1;   /* srcst    0x0200 (also turns on srcsp)  */
    WORD start_meas:1;       /* meas     0x0100 */
    WORD cpm_serial_clk:1;   /* srcshft  0x0080 */
    WORD cpm_serial_data:1;  /* srcsd1   0x0040 */
    WORD cpm_serial_sel:1;   /* srcsds   0x0020 */
    WORD src_fifo_out:1;     /* srcffp   0x0010 */
    WORD src_fifo_ld:1;      /* srcffl   0x0008 */
    WORD src_tgen_clk:1;     /* jitinc   0x0004 */
    WORD src_tgen_adr:1;     /* jitlda   0x0002 */
    WORD src_adr_load:1;     /* srclda   0x0001 */
    } VMS20_UCODE_ENTRY;



/*
 *  structure used to incremental changes to vms20 ucode.  Note that this structure
 *  is not used when performing an incremental load in the editor
 *  (PAT_BUFF::incr_load_dsp_mcode in object_file.cxx) (to save a copy),
 *  so changes to this structure will not be reflected there.
 */
                      


typedef struct incr_vms20_ucode
    {
    WORD                addr ALIGN_WORD;       /* address of ucode */
    VMS20_UCODE_ENTRY   ucode ALIGN_WORD;      /* ucode values */
    } INCR_VMS20_UCODE; 



#if defined (_LTX_CXX) && !defined (_TC_PMGR)

class PSYM_DSP; 

#include "include/pat_data.hxx" 
#include "include/pat_info.hxx" 
#include "include/kset.hxx"
#include "include/symbol.h"

               

// 
//  VMS20 ucode structure 
//
//      All of the 1 bit fields correspond directly to ucode.  The comment 
//      indicates the ucode which can be looked up in the VMS20 manual for 
//      more information.  None of the 1 bit fields uses the data word 
//      (cpm_data_word). 
// 
//      the cpy_sel field is used to specify ucode that uses the data word. 
//      Each possibility is defined below.  The data word contains data except 
//      when the cpy_sel value is CPY_DSPCMD.  CPY_DSPCMD indicates that the data  
//      should contain the address of a DSP function.  In this case, the compiler  
//      stores the index into the input block table.  The index is replaced with  
//      the actual address when loading the ucode 
// 
//      The comments should be fleshed out to include more than the opcode name
//
class VMS20_UCODE : public VMS20_UCODE_ENTRY
    {
public:
    PSYM_DSP    *sym_ptr;

    VMS20_UCODE (const VMS20_UCODE &uc); 
    VMS20_UCODE()
        {
        WORD   *w_ptr;

        w_ptr = (WORD *)this;

        *w_ptr++ = 0;              // Clear word 0
        *w_ptr++ = 0;              // Clear word 1
        cpy_sel  = 0;
        sym_ptr  = (PSYM_DSP *)NULL;
        }

    VOID    use (COUNT dev_no, STS &sts);
    VOID    print (INT dev, STRM &strm, STS &);
    BOOL    get_ucode_instructions (WORD *conflict, BOOL pattern, STS &sts);
    VOID    get_ucode (COUNT dev_no, STS &sts);
    WORD    get_cpm_data_word()
            { return (cpm_data_word); }
    WORD    input_adr()
            { return ((cpy_sel == CPY_DSPCMD) ? cpm_data_word : 0); }
    VOID    input_adr(WORD adr)
            { cpm_data_word = adr; }
    PSYM_DSP    *symbol_ref()
            { return (sym_ptr); }
    VOID    patch_dsp();
    VOID    read (STRM &strm, STS &sts)  
                { strm.read ((VMS20_UCODE_ENTRY *)this, sizeof (VMS20_UCODE_ENTRY), sts, YES); }
    VOID    write (STRM &strm, STS &sts)
                { strm.write ((VMS20_UCODE_ENTRY *)this, sizeof (VMS20_UCODE_ENTRY), sts); }

    }; 
#endif /* _LTX_CXX */

#endif


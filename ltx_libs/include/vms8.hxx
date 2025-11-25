#ifdef CLASS_DOC 
 
NAME
    VMS8.HXX  - control pattern vector (cpm_vect.hxx)  
 
BASE CLASS 

     VMS8_MSR_ENTRY, VMS8_UCODE_ENTRY structures

SYNOPSIS 

    VMS8_UCODE()
    VMS8_UCODE (const VMS8_UCODE &uc) 
    VOID        print (INT dev = 0, STRM &strm = strm_stdout, STS &);
    BOOL        get_ucode_instructions (WORD *conflict, BOOL pattern, STS &sts);
    VOID        get_ucode (COUNT dev_no, STS &sts);
    WORD        input_adr()
    PSYM_DSP    *symbol_ref()
    VOID        read (STRM &strm, STS &sts)
    VOID        write (STRM &strm, STS &sts)
    INT         write_size()
    VOID        patch_dsp()


DATA TYPES 
    VMS8_UCODE_ENTRY      - the microcode structure for the VMS8 

DESCRIPTION

METHODS 

    VMS8_UCODE()

        Creates a nulled instance of the class.

    VMS8_UCODE (const VMS8_UCODE &uc) 

        Copy constructor for the class.

    VOID        print (INT dev = 0, STRM &strm = strm_stdout, STS &);

        Prints a textual description of the VMS8 ucode for a vector to strm.

    BOOL        get_ucode_instructions (WORD *conflict, BOOL pattern, STS &sts);

        Compiles the microcode portion of a VMS8 instruction.  This is used
        in two locations.  In the 'define dp vms8 function.. ' and the VMS8 field
        of a cpm vector.  It parses only the microcode, not the references to 
        DSP functions.

    VOID        get_ucode (COUNT dev_no, STS &sts);

        This is the outer layer of the VMS8 vector compilation in that it will
        compile both the microcode and any DSP function references.  It calls the
        get_ucode_instructions method to perform part of this.

    WORD        input_adr()

        Returns the value of the dsp_input_adr field of the microcode which contains
        the input block number during compilation, and the actual address during
        loading.

    VOID        input_adr(WORD vi_adr)

        Sets the value of the dsp_input_adr field of the microcode.

    PSYM_DSP    *symbol_ref()

        Returns a ptr to the dsp type symbol referenced in the ucode if any.

    VOID    use (COUNT dev_no, STS &sts)

        Implements the use function by sequencing through the measure/input/output
        blocks and incr the use counts for those referenced.

    VOID read (STRM &strm, STS &sts)

        Reads the VMS8_UCODE_ENTRY structure from the specified strm

    VOID write (STRM &strm, STS &sts)

        Writes the VMS8_UCODE_ENTRY structure to the specified strm

    INT write_size ()

        Returns the size of the structure written in write() (bytes)

    VOID patch_dsp()

        Patches the dsp measure block reference in the microcode to the
        correct measure block number.  Can only be called when the
        prog_info->vms8_measure table is complete

NOTES 

REVISION HISTORY 

    08-23-94    Leo     Added a new conflict flag is_not_new. It will be
                        set to 0 which means that the psym_dsp is new on
                        creation. The flag will get checked when the
                        VMS8_UCODE gets used. . . and the blocks will get
                        their new flag set correctly. it will get reset to 1
                        after all the parsing is finished, after change_decl
                        call in pat_stmt.cxx via a call to reset_new().
    03-30-94    alski   Added ALIGN_WORD to structs.
    03-09-94    Leo     Added VMS8_MBLOCK::operator==. [SPR 5105]
    08-19-93    RTP     Changed initial values of measure control block
    05-23-93    JHP     Added write_size() and DP_MBLK_ENTRY
    04-28-93    Ken     Added input_adr(WORD) method
    12-11-92    Ken     Removed user_mc_adr.  There is only one meas_ctrl_blk
                        and whether it is user set is encoded by setting the MSB
    03-08-92    JHP     added read(), write() and patch_dsp()
    03-02-92    Ken     Added symbol_ref and use methods
    02-11-92    Ken     Updated & corrected the documentation
    01-24-92    Ken     Fixed problem in #defines
    10-29-91    JHP     Added copy constructor for VMS8_UCODE
    09-08-91    EYM     Made it possible this file to be included
                        into C and C++ code.
                        Created VMS8_UCODE_ENTRY & VMS8_MSR_ENTRY
                        structure and included it into VMS8_UCODE.
    08-15-91    Ken     Added routine to return the VMS8 input block addr
    06-11-91    Ken     Changed VMS8_UCODE to a class with constructor
    05-22-91    Ken     Created from cpm_vect.hxx

    Copyright 1990-1991, LTX Corporation, Westwood, MA

#endif /* CLASS_DOC */

#ifndef VMS8HXX 
#define VMS8HXX
 
/* Definition of conflict types for parsing vms20 microcode */

#define phase_flg    0x001
#define freq_flg     0x002
#define chroma_flg   0x004
#define luma_flg     0x008
#define burst_flg    0x010
#define tgen_flg     0x020
#define loop_flg     0x040
#define ctrl_flg     0x080
#define mc_flg       0x100
#define meas_flg     0x200
#define is_not_new   0x400  
    


typedef struct vms8_ucode_entry
    {  
    LWORD   freq ALIGN_WORD;    /* chroma frequency (24 bits)  */
    COUNT   phase ALIGN_WORD;   /* chroma phase (12 bits)       */
    COUNT   chroma ALIGN_WORD;  /* chroma amplitude (12 bits)   */
    COUNT   luma ALIGN_WORD;    /* luma amplitude (12 bits)     */
    WORD    meas_ctrl_blk;      /* index into measure control block table  */

    } VMS8_UCODE_ENTRY;





typedef struct vms8_mblock_entry
    {  
    WORD     burst_ctrl ALIGN_WORD;
    WORD     tgen_count ALIGN_WORD;       
    WORD     loop_ctrl ALIGN_WORD;
    WORD     vms8_input_adr ALIGN_WORD;
    WORD     control ALIGN_WORD;
    } VMS8_MBLOCK_ENTRY;



/*
 *  The measure block description sent to the DP from the TC when loading,
 */



typedef struct dp_mblk_entry
    {
    COUNT              pin ALIGN_WORD;  /* pin to load block on */
    LWORD              addr ALIGN_WORD; /* address at which to load the block */
    VMS8_MBLOCK_ENTRY  mblk ALIGN_WORD; /* measure block itself */
    } DP_MBLK_ENTRY;



#if defined (_LTX_CXX) && !defined (_TC_PMGR)

#include <util/ltx_trans_path.h>
#include "include/sts.hxx"
#include "include/strm.hxx"
#include "include/f_strm.hxx"

class PSYM_DSP; 

// 
//  VMS8 measure control structure 
// 
//      The measure control blocks are stored in a measure control table that 
//      is shared between all patterns and all VMS8s in a program.  There is 
//      a measure control block associated with each vector.  When the vector 
//      is loaded, the TC determines the physical address of the measure control 
//      block from its index and patches the vector accordingly. 
//
class VMS8_MBLOCK : public VMS8_MBLOCK_ENTRY
    { 
public:

    VMS8_MBLOCK()
        {
        burst_ctrl     = 4;
        tgen_count     = 20;       
        loop_ctrl      = 2;
        control        = 0x80af;    /* set msb to indicate initial value */
        vms8_input_adr = 0;
        }
    VMS8_MBLOCK (const VMS8_MBLOCK &uc) 
        { 
        *(VMS8_MBLOCK_ENTRY *)this = *(VMS8_MBLOCK_ENTRY *)&uc; 
        } 

    VOID    print (STRM &strm = strm_stdout);
    WORD    input_adr()
            { return (vms8_input_adr); }
    VOID    input_adr(WORD vi_adr)
            { vms8_input_adr = vi_adr; }
    VOID    write (STRM &strm, STS &sts)
                { strm.write ((VMS8_MBLOCK_ENTRY *)this, sizeof (VMS8_MBLOCK_ENTRY), sts); }
    INT     write_size()
                { return (sizeof (VMS8_MBLOCK_ENTRY)); }
    VOID    read_image (STRM &strm, STS &sts)
                { strm.read_data ((VMS8_MBLOCK_ENTRY *)this, sizeof (VMS8_MBLOCK_ENTRY), sts, YES); }
    BOOL    operator== (const VMS8_MBLOCK &mb);
    };  
 

// 
//  VMS8 microcode structure 
// 
//      The VMS8 microcode consists of opcodes that control a video signal. 
//      Each vector contains values for various parts of the signal. 
//      It consists of the chroma frequeny, phase and amplitude; and 
//      the luma amplitude.  
//
class VMS8_UCODE : public VMS8_UCODE_ENTRY
    { 
public:
    PSYM_DSP    *sym_ptr;

    VMS8_UCODE()
        {
        freq = 0;
        phase = 0;
        chroma = 0;
        luma = 0;
        meas_ctrl_blk = 0;
        sym_ptr = 0;
        }
    VMS8_UCODE (const VMS8_UCODE &uc); 

    VOID    use (COUNT dev_no, STS &sts);
    VOID    print (INT dev, STRM &strm, STS &);
    VOID    get_ucode (COUNT dev_no, STS &sts);
    BOOL    get_ucode_instructions (VMS8_MBLOCK **mb, WORD *conflict, BOOL PATTERN, STS &sts);
    WORD    meas_word()
            { return (meas_ctrl_blk); }
    WORD    meas_adr()
            { return (meas_ctrl_blk & 0x7FFF); }
    WORD    meas_adr(WORD mcb)
            { 
            meas_ctrl_blk = mcb;
            return (meas_ctrl_blk & 0x7FFF);
            }
    PSYM_DSP    *symbol_ref()
            { return (sym_ptr); }
    VOID    read (STRM &strm, STS &sts)
                {
                strm.read ((VMS8_UCODE_ENTRY *)this, sizeof (VMS8_UCODE_ENTRY), sts, YES);
                }
    VOID    write (STRM &strm, STS &sts)
                { strm.write ((VMS8_UCODE_ENTRY *)this, sizeof (VMS8_UCODE_ENTRY), sts); }
    VOID    patch_dsp();
    };  
 

#ifndef PI
#define PI 3.14159265                       /* Needed for vms8 compilation */
#endif

#endif /* _LTX_CXX */

#endif


#ifdef CLASS_DOC 
 
NAME
    BLK_ENTRY, IBLK_ENTRY, OBLK_ENTRY, SPG_BLK_ENTRY, BLK_ENTRY_TBL, BLK_USE, BLK_USE_LL
 
BASE CLASS 

    LL_ENTRY, USE_OBJ_ENTRY

SYNOPSIS 

    BLK_ENTRY
                      BLK_ENTRY (PSYM *sym, BOOL new_f)
                      BLK_ENTRY ()
                VOID              is_new(BOOL new_f)
                BOOL              is_new()
                PSYM              *sym()
                VOID              sym(PSYM *s)
                TEXT              *txt()
                VOID              print (STRM &strm)
                PSYM_DSP          *psym_dsp()    
                virtual INT       obj_size() 
                virtual VOID      write_obj (BLK_USE *, STRM &, STS &sts)

    BLK_USE
                BLK_USE (WORD bno, WORD new_use)
                BLK_USE ()
                VOID    is_new(BOOL new_b)
                BOOL    is_new()
                WORD    inc_use()
                WORD    dec_use()
                VOID    zero_use()
                WORD    use_cnt()
                WORD    block()
                VOID    block (WORD bno)
                WORD    *use_obj_ent()
                VOID    write_use_obj_entry (STRM &strm, STS &sts) 
                VOID    read_use_obj_entry (STRM &strm, STS &sts) 

DATA TYPES 


DESCRIPTION

    BLK_ENTRY is the class on which the application wide input and output  
    block allocation tables are based.  They contain little more than a pointer  
    to the symbol which was defined to represent the input and output blocks  
    in the 'define dp vmsxx function...' instruction.
    
    The derivations IBLK_ENTRY, OBLK_ENTRY, MBLK_ENTRY, and SPG_BLK_ENTRY are 
    used to provide type specific implementations of obj_size() and 
    write_obj() for input blocks, output blocks, measure blocks and 
    spg blocks respectively.

    When an input block is defined, a new entry [IBLK_ENTRY] is allocated from
    the tables [declared in io_blocks.cxx].  The index into the table represents
    the input block number from then on.  The addr of the symbol [see psym_dsp.hxx]
    is put into the table entry.  The member new_flag is to be used for incrmental
    loading and has no purpose outside that function.

    When an output block is declared, either explicitly, or implicitly by using the
    '... into <name>[n]' clause in the vmsxx define function instructions, an 
    OBLK_ENTRY  is allocated from the appropriate OBLK_ENTRY_TBL.  The index into
    the table of the created entry becomes the output block number.  The members
    of the OBLK_ENTRY class are the same as, and perform the same function as 
    the corresponding members in the IBLK_ENTRY class.

    The BLK_USE class is the basis for an array of linked lists used to keep track
    of all block classes [vms20, VMS8 & SPG] used in a particular pattern.  Note 
    that the I/OBLK_ENTRYs are application wide, while the BLK_USE classes are 
    pattern specific.  When a particular type of block is referenced in the pattern,
    the block number is determined from the PSYM_DSP class symbol.  The use
    count for that block is then incremented.  

    Each pattern in its pat_info table [see pat_info.hxx] has an array of BLK_USE_LL
    entries per block type.  For any reference to a block, the type of pin [VMS20,
    VMS8, or SPG] is used to determine which array of BLK_USE_LL to use. The arrays
    are dimensioned to the max number of that type of pin in a pattern.  For example,
    the array for VMS20 input blocks is declared as:

            BLK_USE_LL       iblks20[MAX_VMS20+1];

    The pin number where the block was referenced is used as an index into the 
    array and yields a linked list of BLK_USE class object, or a BLK_USE_LL.
    Each BLK_USE in the linked list contains two pieces of information.  The
    block number is used to determine the correct BLK_USE entry for the block
    referenced, and the use count is incremented.  If there is no entry for that
    particular block, a new one is created with the appropriate block number and
    a use count of 1.


METHODS 

    BLK_ENTRY Methods:

              IBLK_ENTRY (PSYM *sym, BOOL new_f)
    
            Creates a new IBLK_ENTRY with supplied values.
    
    
              IBLK_ENTRY ()
    
            Creates a new empty [nulled] IBLK_ENTRY.
    
    
        VOID              is_new(BOOL new_f)
    
            Sets the value of the new_flag member.
    
    
        BOOL              is_new()
    
            Returns the value of the new_flag member.
    
    
        PSYM              *sym()
    
            Returns the value of the symbol member.
    
    
        VOID              sym(PSYM *s)
    
            Sets the value of the symbol member.
    
        TEXT              txt() 
     
            Returns a one line textual description of the block 
     
        VOID              print (STRM &strm) 
     
            Prints a description of the block to the specified strm
    
        PSYM_DSP        *psym_dsp()    
    
            Returns the PSYM_DSP that corresponds the symbol in this block. Valid 
            only for input blocks and output blocks (not spg blocks)
    
        virtual INT     obj_size() 
     
            Returns the size of the structure (in bytes) written to the object 
            file by write_obj().  Must be implemented by derivations
    
        virtual VOID    write_obj (BLK_USE *, STRM &, STS &sts)
     
            writes all of the necessary block information for this block.  This 
            varies for input blocks, output blocks, and spg blocks.        
    

    BLK_USE Methods:

        BLK_USE (WORD bno, WORD new_use)
    
            Creates a new BLK_USE with supplied values.
    
        BLK_USE ()
    
            Creates a new BLK_USE with nulled values.
    
        WORD    inc_use()
    
            Increments and then returns the value of the 'use' member
    
    
        WORD    dec_use()
    
            If use is non-zero, it is decremented and its value returned, 
            otherwise a zero is returned.
    
    
        VOID    zero_use()
    
            Sets the use value to zero.
    
    
        WORD    use_cnt()
    
            Returns the use value unmodified.
    
    
        WORD    block()
    
            Returns the block number.
    
    
        VOID    block (WORD bno)
    
            Sets the block number.
    
        WORD *use_obj_ent()
    
            Returns a ptr to the USE_OBJ_ENTRY structure.
    
        VOID write_use_obj_entry (STRM &strm, STS &sts) 
     
            Writes the USE_OBJ_ENTRY portion of BLK_USE to the specified strm. 
            This consists of the block number and the use count.

        VOID read_use_obj_entry (STRM &strm, STS &sts) 
     
            Reads the USE_OBJ_ENTRY portion of BLK_USE from the specified strm. 
            This consists of the block number and the use count.

        VOID loaded()

            Marks this block as loaded.
 
        BOOL is_new() 

            Returns YES if block has been changed since last loaded, NO otherwise. 
            Used by incremental loading.

EXAMPLES 

SEE ALSO 

KEYWORDS 
 
REVISION HISTORY 

    08-22-94    Leo     Changed is_new to also accept one boolean parameter to
                        set the new_blk flag in BLK_USE
    08-19-94    Leo     Changed the default for new_f in each constructor from NO
                        to YES. That makes more sense since whenever the constructor
                        is called, the block is in fact new. 
    02-18-94    alski   ifdefd out the virtual members in SPG_BLK_ENTRY with
                        SPG_IMPLEMENTED since the Sun compiler requires that
                        the functions exist at link time (and currently they
                        are controlled by the ifdef in the .cxx file).
    02-11-94    alski   Removed quote chars that cause problems on Sun.
    07-20-93    Ken     Added ssd capability
    05-13-93    JHP     Added MBLK_ENTRY
    04-20-93    Ken     Added read_use_obj_entry()
    03-19-93    JHP     Changed IBLK_ENTRY and OBLK_ENTRY to inherity from a 
                        common ancestor (BLK_ENTRY).  Added SPG_BLK_ENTRY. 
                        Moved the new flag from blks to blk_use because an 
                        existing block (not new) can be added to a channel 
                        that had not previously used it.  Thus the new flag 
                        has to be kept on a per pattern/channel basis.
    03-09-92    JHP     Added txt(), print(), and write_use_obj_entry();
    03-02-92    Ken     Added extern for vms8 measure block table
    02-11-92    Ken     Updated & corrected the documentation
    01-24-92    Ken     Added support for spg block labels
    10-20-91    EYM     Added use_obj_ent() to BLK_USE
    09-08-91    EYM     Made it possible this file to be included
                        into C and C++ code.
                        Created USE_OBJ_ENTRY structure and included it into BLK_USE.
    11-Sep-91   Ken     Changed array of BLK_ENTRY_TBLs to single
    15-Aug-91   Ken     Added sub_use and dec_use
    13-Jun-91   Ken     Created from psym_dsp.hxx

    Copyright 1990 - 1991, LTX Corporation, Westwood, MA

#endif /* CLASS_DOC */

#ifndef IOBLKENTRYHXX 
#define IOBLKENTRYHXX

typedef struct use_obj_entry
    {
    WORD        block_no;
    WORD        use;
    } USE_OBJ_ENTRY;
               
#if defined (_LTX_CXX) && !defined (_TC_PMGR)

#include <util/ltx_trans_path.h>
#include "include/tbl.hxx"
#include "include/ll.hxx"

class  PSYM;
class  PSYM_DSP;
class  BLK_USE; 

class  BLK_ENTRY
    {
protected:
    PSYM    *symbol;
    BOOL     new_flag;

public:
    BLK_ENTRY (PSYM *sym = NULL, BOOL new_f = YES)
        {  symbol = sym; new_flag = new_f; }

    VOID    is_new(BOOL new_f)
        { new_flag = new_f;}

    BOOL    is_new()
        { return (new_flag);}

    PSYM    *sym()
        {return (symbol);}

    VOID  sym(PSYM *s)
        { symbol = s;}

    TEXT  *txt();
 
    VOID  print (STRM &strm);
 
    PSYM_DSP    *psym_dsp()    
                    { return ((PSYM_DSP *)(symbol->val)); }

    virtual INT obj_size() 
        { return (0); }
    virtual VOID write_obj (BLK_USE *, STRM &, STS &sts)
        { sts.error (STS_ERROR, "BLK_ENTRY::write_obj: shouldn't be here"); }
    };

DEFINE_TBL_X (BLK_ENTRY, 
    VOID    dump (STRM &strm); 
    );

class  IBLK_ENTRY : public BLK_ENTRY  
    {
public:
    IBLK_ENTRY (PSYM *sym = NULL, BOOL new_f = YES)
        : BLK_ENTRY (sym, new_f)        
        {} 
    
    INT         obj_size(); 
    VOID        write_obj (BLK_USE *blk, STRM &strm, STS &sts);
    };

class  OBLK_ENTRY : public BLK_ENTRY  
    {
public:
    OBLK_ENTRY (PSYM *sym = NULL, BOOL new_f = YES)
        : BLK_ENTRY (sym, new_f)        
        {} 

    INT     obj_size();
    };

class MBLK_ENTRY : public BLK_ENTRY
    {
public:
    MBLK_ENTRY (PSYM *sym = NULL, BOOL new_f = YES)
        : BLK_ENTRY (sym, new_f)
        {}

    INT         obj_size();  
    VOID        write_obj (BLK_USE *blk, STRM &strm, STS &sts);
    };

class  SPG_BLK_ENTRY : public BLK_ENTRY  
    {
public:
    SPG_BLK_ENTRY (PSYM *sym = NULL, BOOL new_f = YES)
        : BLK_ENTRY (sym, new_f)        
        {} 

#ifdef SPG_IMPLEMENTED
    INT     obj_size();
    VOID    write_obj (BLK_USE *blk, STRM &strm, STS &sts);
#endif // SPG_IMPLEMENTED
	
    };

class  SSD_BLK_ENTRY : public BLK_ENTRY  
    {
public:
    SSD_BLK_ENTRY (PSYM *sym = NULL, BOOL new_f = YES)
        : BLK_ENTRY (sym, new_f)        
        {} 

    INT     obj_size();
    VOID    write_obj (BLK_USE *blk, STRM &strm, STS &sts);
    };

extern    BLK_ENTRY_TBL  vms20i;  // vms20 input blocks
extern    BLK_ENTRY_TBL  vms8i;   // vms8 input blocks
extern    BLK_ENTRY_TBL  vms8m;   // vms8 input blocks
  
extern    BLK_ENTRY_TBL vms20o;   // vms20 output blocks
extern    BLK_ENTRY_TBL vms8o;    // vms8 output blocks
 
extern    BLK_ENTRY_TBL spgso;    // spg send output blocks
extern    BLK_ENTRY_TBL spgro;    // spg recv output blocks

extern    BLK_ENTRY_TBL ssdo;     // ssd recv output blocks
/*
extern    IBLK_ENTRY_TBL  vms20i;  // vms20 input blocks
extern    IBLK_ENTRY_TBL  vms8i;   // vms8 input blocks
extern    IBLK_ENTRY_TBL  vms8m;   // vms8 input blocks
  
extern    OBLK_ENTRY_TBL vms20o;   // vms20 output blocks
extern    OBLK_ENTRY_TBL vms8o;    // vms8 output blocks

extern    OBLK_ENTRY_TBL spgso;    // spg send output blocks
extern    OBLK_ENTRY_TBL spgro;    // spg recv output blocks
*/ 

class  BLK_USE : public LL_ENTRY   , public USE_OBJ_ENTRY
    {
    BOOL    new_blk;
public:
    BLK_USE (WORD bno, WORD new_use)
        { block_no = bno; use = new_use; new_blk = YES;}
        
    BLK_USE ()
        { block_no = 0; use = 0; new_blk = YES;}
        
    WORD    inc_use()
        { return (use++); }

    WORD    dec_use()
        { 
        if (use)
            --use;
        return (use);
        }

    VOID    zero_use()
        { use = 0; }

    WORD    use_cnt()
        { return (use);}

    WORD    block()
        {return (block_no);}

    VOID    block (WORD bno)
        { block_no = bno;}

    WORD *use_obj_ent()
        {return(&block_no);}
 
    VOID loaded()
        { new_blk = NO; }

    BOOL is_new() 
        { return (new_blk); } 

    VOID is_new(BOOL new_b)
        { new_blk = new_b; }
    
    VOID write_use_obj_entry (STRM &strm, STS &sts) 
        { strm.write ((USE_OBJ_ENTRY *)this, sizeof (USE_OBJ_ENTRY), sts); }

    VOID read_use_obj_entry (STRM &strm, STS &sts) 
        { strm.read_data ((USE_OBJ_ENTRY *)this, sizeof (USE_OBJ_ENTRY), sts); }

    VOID    print (STRM &strm, STS &sts);
    };

DEFINE_LL(BLK_USE);
          
#endif /* _LTX_CXX */
#endif 

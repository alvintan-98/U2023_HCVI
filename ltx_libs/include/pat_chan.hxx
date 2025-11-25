#ifdef CLASS_DOC 
 
NAME
    PAT_CHAN  - The define channel statement class (pat_chan.hxx)  
 
BASE CLASS 
    PAT_DATA

SYNOPSIS 

    PAT_CHAN    PAT_CHAN()
                 ~PAT_CHAN()
                PAT_STYPE   stype()  
                VOID        print (STRM & strm = strm_stdout) 
                VOID        parse (PAT_STYPE clev, VOID *&use_info, STS &sts)
                VOID        use (VOID *&use_info, STS &sts)
                BOOL        operator== (PAT_DATA &pdata)
                BOOL        check_eq_mod() 
                VOID        get_ssd_drv_fmt(STS &sts)
                
    PPF_CODE    PPF_CODE(BOOL side)
                PPF_CODE (const PPF_CODE &ppf)
                 ~PPF_CODE()
                VOID        pat_set_no_drive_fct()
                VOID        pat_get_drive_fct(STS &sts)
                VOID        pat_get_compare_fct()
                VOID        print (STRM & strm = strm_stdout)
                BOOL        operator== (const PPF_CODE & ppf_code)

DATA TYPES 
    WORD_LIST       - list of words
    TEXTP_LIST      - list of characters
    PAT_STYPE       - pattern statement type
    PPF_CODE        - hardware function class
    

DESCRIPTION
    PAT_CHAN contains all of the data that is related to the
    'define dp chan' statement type.  It inherits from PAT_DATA class

    PAT_CHAN includes pointers to PPF_CODE class objects
    representing the functions for side 'A' and side 'B'
    of  channels .

METHODS 
 PAT_CHAN

        PAT_CHAN()

        Constructor for the PAT_CHAN class

         ~PAT_CHAN()

        Destructor for the PAT_CHAN class

    PAT_STYPE stype()  

         returns DEF_CHAN_STMT statement type

    VOID print (STRM & strm, STS &);

        prints out the information collected while parsing
        define dp chan statement into the strm.

    VOID parse (PAT_STYPE clev, VOID *&use_info, STS &sts);

        parses the define dp chan statement

    VOID use (VOID *&use_info, STS &sts);
    
        use method for PAT_CHAN class; see PAT_DATA class
        
    BOOL operator== (PAT_DATA &pdata);
    
        compares this PAT_CHAN structure with PAT_DATA::pdata;
        see PAT_DATA::operator==() for details

    BOOL check_eq_mod() 
 
        Returns YES which indicates that PAT_CHAN implements the == operator 
        for use when modifying a pattern statement.

 PPF_CODE                              
    PPF_CODE(BOOL side);

        Constructor for PPF_CODE class

    PPF_CODE (const PPF_CODE &ppf) 
 
        Makes a copy of the specified PPF

     ~PPF_CODE();

        Destructor for PPF_CODE class

    VOID pat_get_drive_fct(STS &sts); 
      
        parses the tristate and load part of the 'define dp chan...'

    VOID pat_get_compare_fct();   
    
       parses the cmp part of the 'define dp chan...'    
                                           
    VOID pat_set_no_drive_fct();
    
       nulls out the function definition of the pin 
       
    VOID print (STRM & strm = strm_stdout)  ;

       prints out the information collected while parsing
       define dp chan functions
   

    BOOL operator== (const PPF_CODE & ppf_code);

        Compartes two PPF_CODE structures

REVISION HISTORY 
 
    07-20-93    Ken     Added ssd capability
    09-Mar-92   JHP     Added copy constructor
    17-Oct-91   JHP     added use_err()
    23-Sep-91   JHP     Added check_eq_mod()
    01-Jul-91   EYM     Added operator==(const PAT_DATA &pdata)
                            to PPF_CODE & PAT_CHAN.
    06-Jun-91   EYM     Created

    Copyright 1990-1991, LTX Corporation, Westwood, MA

#endif // CLASS_DOC

#ifndef PAT_CHANHXX 
#define PAT_CHANHXX
 
#include <util/ltx_trans_path.h>
#include "include/pat_data.hxx" 
#include "include/pin_tbl.hxx" 

// hardware finction class

class PPF_CODE
    { 
public:        
    BYTE        drv_cmp;        /* True if driver, false for comaprator    */
    BYTE        defined;        /* Bitmap of defined options (runtime vers)*/
    union {
        /* checked pat_chan.cxx; it seems no endian issue */
        struct {
            BYTE    tristate;   /* Value of tristate argument              */
            BYTE    load;       /* Value of load argument                  */
            BYTE    static_fmt; /* Value of the static state argument      */
            }drv;
        struct {   
            BYTE    mode;       /* edge, window, or interval mode          */
            BYTE    no_fail;    /* Value of the no_fail field              */
            }cmp;
        LWORD        arg;        /* used to clear or compare total args     */
        }args;

        PPF_CODE(BOOL side);
        PPF_CODE (const PPF_CODE &ppf) 
                        { drv_cmp = ppf.drv_cmp; defined = ppf.defined; args = ppf.args; }
         ~PPF_CODE();
    VOID            pat_get_drive_fct(STS &sts); 
    VOID            pat_get_compare_fct(); 
    VOID            pat_set_no_drive_fct();
    VOID            print (STRM & strm = strm_stdout);
    BOOL            operator== (const PPF_CODE & ppf_code);
   };    
    

class PAT_CHAN : public PAT_DATA 
    { 
public:                             
    WORD_LIST       chans;      // channels that are defined in this statement 
    TEXTP_LIST      labels;     // label(s) for the channels 
    TEXTP_LIST      sets;       // set(s) that should include this pin(s)
    WORD            cflags;     // Flags for Xtal, Muxed, & SSDP types
    PPF_CODE        *ppf_a;
    PPF_CODE        *ppf_b;
    SSD_FMT_TYPE    ssd_fmt;    // ssd format declared in define.
    TEXT            fch_1, fch_2;
    BYTE            db_ans;     // flag for dual

        PAT_CHAN();
         ~PAT_CHAN();
    PAT_STYPE       stype()  { return (DEF_CHAN_STMT); };
    VOID        print (STRM & strm, STS &)  ;
    VOID        parse (PAT_STYPE clev, VOID *&use_info, STS &sts);
    VOID        use (VOID *&use_info, STS &sts);
    VOID        use_err (PAT_STMT *stmt, STS &sts);
    BOOL        operator== (PAT_DATA &pdata);
    BOOL        check_eq_mod() 
                    { return (YES); }
    VOID        pat_get_drive_fct(STS &sts); 
    BOOL    ssd_pin()
            { return ((cflags & SSD_BITS) != 0); }
    VOID        get_ssd_drv_fmt(STS &sts);
    };               

extern TEXT get_not_hex_chr(STS &sts);

#endif // PAT_CHANHXX

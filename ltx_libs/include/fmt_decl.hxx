#ifdef CLASS_DOC 
 
NAME            (fmt_decl.hxx)                          
    FMT_DECL    - information for each format character 
    FMT_CH_DATA                                         
    FMT_VAL                                             
 
BASE CLASS 
    DECL

SYNOPSIS 
    FMT_DECL                                                                                 
                    FMT_DECL (TEXT ch)                                           
                TEXT            *name();                                                     
                TEXT            *decl_txt();                                                 
                FMT_CH_DATA     ch_data                                                      
                FMT_VAL         fmt_val                                                      
                DECL            *find_decl (PAT_INFO *pc_info)                               
                     ~FMT_DECL ()                   
                TEXT            *ascii ()                              
                                                                                             
    FMT_CH_DATA                                                                              
                FMT_CH_DATA()                                                    
                ~FMT_CH_DATA()                                                    
                BOOL operator==(const FMT_CH_DATA & fdata)                                   
                                                                                             
    FMT_VAL                                                                                  
                FMT_VAL()                                                        
                 ~FMT_VAL()                                                       
                VOID        pat_get_drive_fmt(WORD &drv, WORD side, STS &sts)                
                VOID        pat_get_compare_fmt(WORD &cmp, WORD side, STS &sts)              
                BOOL        operator==(const FMT_VAL & fval)                                 
                                                                                             
DATA TYPES                                                                                   
                                                                                             
    PAT_INFO        - global pattern or module information; see pat_info.hxx for detailes.   
                                                                                             
DESCRIPTION                                                                                  

    FMT_DECL contains all the information for each character defined in a 
    define format statement.  It is stored in a table indexed by the format 
    character (see FMT_TBL). 

    FMT_CH_DATA contains all of the information necessary to parse the                            
    format character when it is used in a vector.  This                                           
    includes the number of data bits expressed by the                                             
    format, whether or not it is a hex format, the size of                                        
    the hex format etc.                                                                           
                                                                                                  
    FMT_VAL the hardware value of the format.  This is the actual                                 
    values to load into the WCM for this format.                                                  
                                                                                                  
METHODS                                                                                           
    FMT_DECL                                                                                      
        FMT_DECL (TEXT ch)                                                            
                                                                                                  
            Initializes an empty format description for ch.  Must be filled in by                 
            define format statement.                                                              
                                                                                                  
             ~FMT_DECL ()                                                              
                                                                                                  
            Deletes FMT_DECL object                                                               
                                                                                                  
        TEXT *name()                                                                              
                                                                                                  
            Returns the name of the format declaration (the format character)                     
                                                                                                  
        TEXT *decl_txt()                                                                          
                                                                                                  
            Returns a short (one line) description of the declaration                             
                                                                                                  
        DECL *find_decl (PAT_INFO *pc_info)                                                       
                                                                                                  
            Returns a format with the same name as this one from the pattern                      
            specified by pc_info

        TEXT *ascii ()

            Copies into a private buffer, a shortened version of the original
            define dp_format syntax that defined the format character.  Certain
            keywords such as "to," "with," and "format" are omitted.  The
            resulting string is designed to fit on one line.  The address
            of the buffer is returned.
                                                                                                  
    FMT_CH_DATA                                                                                   
        FMT_CH_DATA()                                                                 
                                                                                                  
            Initializes to zero caracter data of a format description .                           
                                                                                                  
        ~FMT_CH_DATA()                                                                 
                                                                                                  
            Does nothing                                                                          
                                                                                                  
        BOOL operator==(const FMT_CH_DATA & fdata)                                                
                                                                                                  
            Compares two FMT_CH_DATA structures                                                   
                                                                                                  
    FMT_VAL                                                                                       
        FMT_VAL()                                                                     
                                                                                                  
            Initializes to zero the value of a format                                             
                                                                                                  
         ~FMT_VAL()                                                                    
                                                                                                  
            Does nithing                                                                          
                                                                                                  
        VOID pat_get_drive_fmt(WORD &drv, WORD side, STS &sts)                                    
                                                                                                  
            Parses the driver format definition of the 'define dp format...' statement            
                                                                                                  
        VOID pat_get_compare_fmt(WORD &cmp, WORD side, STS &sts)                                  
                                                                                                  
            Parses the comparator format definition of the 'define dp format...' statement        
                                                                                                  
        BOOL        operator==(const FMT_VAL & fval)                                              
                                                                                                  
            Compares two FMT_VAL structures                                                       
                                                                                                  
SEE ALSO                                                                                          
    lman decl                                                                                     
    lman use_set                                                                                  
    lman pat_info                                                                                 
                                                                                                  
KEYWORDS                                                                                          
    fmt_decl        - format character declaration                                                

REVISION HISTORY 
 
    07-20-93    Ken     Added find_import_decl prototype
    12-18-92    alb     Added ascii()
    08-21-91    Ken     Removed references to wcm characters [now based on values]
    02-Jul-91   EYM     Added operator==() to FMT_CH_DATA & FMT_VAL classes         
    30-Jun-91   JHP     Added find_decl() method                                    
    26-Jun-91   EYM     Added print() methods to FMT_VAL and FMT_CH_DATA classes    
    14-Jun-91   EYM     Added pat_get_drive_fmt() & pat_get_compare_fmt();          
    04-Jun-91   JHP     Added name() and decl_txt() methods                         
                        Changed constructor to force a format character to be       
                         specified                                                  
    16-Jan-91   JHP     Created                                                     

    Copyright 1990-1991, LTX Corporation, Westwood, MA

#endif // CLASS_DOC

#ifndef FMT_DECLHXX 
#define FMT_DECLHXX
 
#include <util/ltx_trans_path.h>
#include "include/decl.hxx" 
 
class PAT_INFO;  
                 
// per format character data (data value, size etc)
class FMT_CH_DATA  
    { 
public: 
    TEXT    fmt_ch;     // format character (0 is no format)
    WORD    flags;      // flag values for this format (see below) 
    WORD    data;       // data value for this format (00, 01, 10, 11) 
    WORD    hex_data;   // number of pins of hex data expected - 0 if not hex
     
    FMT_CH_DATA()
                    {
                    fmt_ch = 0;  
                    flags = 0; 
                    data = 0; 
                    hex_data = 0;  
                    }
    VOID    print (STRM &strm, STS &);
    VOID    print (STRM &strm = strm_stdout) { STS sts(STS_DIE); print(strm, sts); }
    ~FMT_CH_DATA(){}
    BOOL operator==(const FMT_CH_DATA & fdata);
    }; 
 
// Flag values for FMT_CH_DATA 
const WORD  DATA_2BIT   = 0x0001;       // 2 bit data value (default is 1 bit) 
const WORD  HEX_DATA    = 0x0002;       // hex data expected
const WORD  HEX_DATA2   = 0x0004;       // 2 pieces of hex data expected
 
// format definition (basically hardware representation)
class FMT_VAL 
    { 
public:
    WORD        fmt_a;      // hardware representation of format (a side)
    WORD        fmt_b;      // hardware representation of format (b side)
    WORD        flags;      // pattern source, shd enable etc (see def below) 
 
    FMT_VAL() 
                    {
                    fmt_a = 0; 
                    fmt_b = 0; 
                    flags = 0; 
                    }
    VOID        print (STRM &strm, STS &);
    VOID        print (STRM &strm = strm_stdout) { STS sts(STS_DIE); print(strm, sts); }
     ~FMT_VAL(){}
    VOID        pat_get_drive_fmt(WORD &drv, WORD side, STS &sts);
    VOID        pat_get_compare_fmt(WORD &cmp, WORD side, STS &sts);
    BOOL        operator==(const FMT_VAL & fval);
    };

// 
// Flag values for FMT_VAL 
//
#define A_PAT_SOURCE_MASK   0x10            // Pattern source for format on A side of pin n 
#define A_SHD_ENABLE_MASK   0x20            // SHD enable for A side of pin n 
#define B_PAT_SOURCE_MASK   0x01            // Pattern source for format on B side of pin n 
#define B_SHD_ENABLE_MASK   0x02            // SHD enable for B side of pin n 
// teach, learn, tloop values are needed too 

class FMT_DECL : public DECL 
    { 
public: 
    FMT_CH_DATA     ch_data;        // character data (data value, size etc) 
    FMT_VAL         fmt_val;        // format value (hardware representation) 
                                                     
    TEXT            *name();                         
    TEXT            *decl_txt();                     
    DECL            *find_decl (PAT_INFO *pc_info);
    TEXT            *ascii ();  
                                                     
        FMT_DECL (TEXT ch)               
                        { ch_data.fmt_ch = ch; }     
         ~FMT_DECL (){}                   
    DECL            *find_import_decl (PMOD_BUFF *mbuff);
    }; 
 
#endif // FMT_DECL

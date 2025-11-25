#ifdef CLASS_DOC 
 
NAME    - pattern object file structures (object_file.hxx)

    PAT_OFF_REC
    MOD_HDR_REC
    PAT_HDR_REC

BASE CLASS 

SYNOPSIS 

DATA TYPES 

DESCRIPTION
    
        This file describes structures and formats used in pattern
        module object files. 
        Pattern compiler run on a module 'module_name' with option '-obj'
        creates an object file 'module_name.po' .
=========================================================================  

        An object file includes the following zones:

                |--------------------|   
                | Pattern Module     |
                |   Header           |
                |--------------------|      
                | Pattern 1          |
                |--------------------|   
                |        ...         |
                |--------------------|      
                | Pattern i          |
                |--------------------|   
                |        ...         |
                |--------------------|   
                | Pattern N          |
                |--------------------|   
        
        Offsets for each zone in the file are included in the pattern
        module header record.
        Each zone consists of one or more records of different types.
        Each record consists of a record header and a body.
        The record header structure (REC_HEADER) is the same for every record:
        it includes type of the record (T) ,and length (L) of the body in bytes.

                |--------------------|   
                |         T          |  WORD 
                |--------------------|   
                |         L          |  LWORD 
                |--------------------|   

        Structures for record bodies are described with the corresponding zones.


METHODS 

EXAMPLES 

SEE ALSO  

KEYWORDS 

REVISION HISTORY 

    02-18-95  Ken   Bumped the compatibility count because the change below increased
                    the size (was 7 is now 8)
    11-30-94  Leo   Added the link member of the SRC_STAMP class. path will 
                    now get set to the original file name used in the file,
                    without following the links. This is so that 
                    check_timestamps_strictly in pmod_buff.cxx can check
                    whether the link is now pointing to a different file than
                    it did when the original .po file was created. Related to
                    that changes in the constructor of SRC_STAMP_CXX, added
                    ulink() function and dsp_link() function. [SPR 6090]. See 
                    object_file.cxx, pmod_buff.*xx, pat_dsp.cxx for more info.
   
    09-02-94  Ken   Fixed Sun Alignment problems
    07-22-94  Ken   Fixed ALIGN_WORD on text entities..
	03-30-94  alski Added ALIGN_WORD to the structs.
	02-14-94  alski Added some love from Cupid and removed some quote chars
                    that cause problems on the Sun.
    01-27-94  judd  Cant inline SRC_STAMP_CXX::dump on HP compiler. 
    10-25-93  Ken   Added num_expr_elem to the EXPR_TBL_HDR struct.
    10-25-93  alb   spr 4478: Added program_path() method to  MOD_HDR_REC class
    07-26-93  jhp   Updated OBJECT_FILE_VERSION (for kens changes)
    07-20-93  Ken   Added ssd record type descriptions
    07-15-93  jhp   added the compat_version member to the module header to
                    check for incompatible object module versions.
    04-08-93  alb   Added dsp_lib_src member and related inlines to MOD_HDR_REC,  
                    changed SRC_STAMP_CXX constructor so modif_date is not set if
                    pathname is "not defined"
    04-01-93  jhp   Changed label and expression tables to contain both the 
                    number of entries and the size of the table.  This is 
                    necessary to support empty elements in the tables
    03-19-93  alb   added date argument to MOD_HDR_REC::dump to suppress
                    dumping of dates into autotest dumps
    03-19-93  jhp   Added max_index to WCM_HEAD
    02-25-93  alb   defined NO_DATA_WRITTEN, changed LWORD members of
                     PAT_HDR_REC to LCOUNT
    12-11-92  Ken   Changed docs to reflect changes in object order
    11-11-92  alb   added mod_time() and upath() inlines
    03-08-92  JHP   Added support for reading object files
    01-24-92  Ken   Added spg output block records
    12-16-91  JHP   Changed f_strm to strm
    11-22-91  Ken   Added support for SHD and moved STMT_OBJ_ENTRY
    24-Aug-91 EYM   Created

    Copyright 1990-1993, LTX Corporation, Westwood, MA

#endif /* CLASS_DOC */

#ifndef OBJECT_FILE_HXX
#define OBJECT_FILE_HXX 
                                    
#define NO_DATA_WRITTEN -1  /* offset value for data item not appearing in 
                               object file */

#include <util/ltx_trans_path.h>
#include "include/obj_record_type.h"
#if defined (_LTX_CXX) && !defined (_TC_PMGR)
#   include <time.h>
#   include <string.h>
#   include <sys/types.h>
#   include <sys/stat.h>
#   include "include/symbol.h" 
#   include "include/dp_pattern.h" 
#   include "include/sts.hxx" 
#   include "include/strm.hxx" 
#   include "include/list.hxx"
#   include "include/cpm_ucode_def.hxx" 
#   include "include/dpm_ucode_def.hxx" 
#   include "include/vms20.hxx" 
#   include "include/vms8.hxx" 
#   include "include/spg.hxx"
#   include "include/version.h"
#   include "include/filename.hxx"
#endif

#define NO_PATH "not defined"



typedef struct
    {
    WORD   rec_type ALIGN_WORD;  /* type of record */
    LWORD  length ALIGN_WORD;    /* length of record in bytes */
    } REC_HEADER;



#ifdef CLASS_DOC                                    

                ==========================================
                Pattern Module Header record format (zone)
                ==========================================

         Pattern Module Header record includes header constants (HDR_CONST)
         followed by dates of source files modification and offsets of records for
         patterns of the module.

                |--------------------|
                |   REC_HEADER       |
                |--------------------|
                | Header constants   |
                |--------------------|
                | Source Date Stamp  |  
                |--------------------|
                | Pattern Offsets    |
                |--------------------|                  

         Notice: the length of the Module Header record includes
                 lengthes of Source Date Stamp and Pattern Offsets records.
                                  
        There is a list of header constants :

                |--------------------|
                | Object file mark   |  LWORD
                |--------------------|
                | System release stmp|  WORD
                |--------------------|
                | System version stmp|  WORD
                |--------------------|
                | Number Of Stmt     |  LWORD 
                |  in module         |
                |--------------------|
                | Number Of Patterns |  LWORD  
                |  in module         |
                |--------------------|

#endif /* CLASS_DOC */

#define OBJECT_FILE_MARK        0x0B1ECF17
#define OBJECT_FILE_VERSION     8



typedef struct
    {
    LWORD       object_file_mark ALIGN_WORD;
    WORD        compat_version ALIGN_WORD;
    WORD        release ALIGN_WORD;
    WORD        version ALIGN_WORD;
    LWORD       num_mod_stmt ALIGN_WORD;
    LWORD       num_patterns ALIGN_WORD;
    } HDR_CONST;



#ifdef CLASS_DOC 
        
                ===============================
                Source Date Stamp record format
                ===============================
        
        Consists of source stamps of the module, of program with which 
        the module was compiled, of the Dsp library, and of modules used by this module.
    
                |--------------------|   
                |    REC_HEADER      |
                |--------------------|      
                | Module src stamp   |  
                |--------------------|   
                | Program src stamp  |  
                |--------------------|   
                | Dsp lib src stamp  |
                |--------------------|
                | Number of used     |  LWORD
                |    modules  M      |
                |--------------------|      
                | Used mdl 1 stamp   |
                |--------------------|      
                |       ...          |
                |--------------------|      
                | Used mdl M stamp   |
                |--------------------|      


        Each source stamp (SRC_STAMP) consists of 1024 bytes for the source pathname
        and 4 bytes for a date of last modification.

                |--------------------|      
                |     pathname       |  1024 bytes
                |--------------------|      
                |   Date of modif    |  LWORD  
                |--------------------|      

#endif /* CLASS_DOC */

/*                                 */
/* source stamp structure          */
/*                                 */


typedef struct 
    {    
    TEXT    link[1024] ALIGN_BYTE;
    TEXT    path[1024] ALIGN_BYTE;
    LCOUNT  modif_date ALIGN_WORD;
    } SRC_STAMP;



#ifdef CLASS_DOC 
               

        Pattern Offsets is a sequence of pattern offset records.
        Each offset record includes offset in the object file
        of the pattern header records for corresponding patterns.
        Pattern 1 represents the module itself.

                |---------------------|
                | Pattern offset 1    |  
                |---------------------|
                |        ...          |
                |---------------------|
                | Pattern offset i    |  
                |---------------------|
                |        ...          |
                |---------------------|
                | Pattern offset N    |  
                |---------------------|
                           

                ============================        
                Pattern Offset record format
                ============================

        Consists of a record header (REC_HEADER) and pattern offset structure (PAT_OFF),
        followed by a patterns name:

                |---------------------|
                |   REC_HEADER        |
                |---------------------|
                |      PAT_OFF        |
                |---------------------|
                |   Pattern name      | MAX_TC_NAME_LEN + 1
                |---------------------|
                                   
        Pattern offset structure (PAT_OFF) includes pattern number and offset in the object file
        of the pattern header:

                |---------------------|
                | Pattern number      | WORD
                |---------------------|
                | Pattern Header      |
                |  Offset             | LWORD
                |---------------------|


#endif /* CLASS_DOC */

/*                                 */
/* pattern offset record structure */
/*                                 */


typedef struct 
    {    
    WORD    pat_number ALIGN_WORD;
    LWORD   pat_hdr_offs ALIGN_WORD;
    } PAT_OFF;





typedef struct 
    {    
    REC_HEADER  header ALIGN_WORD;
    PAT_OFF     pat_offset ALIGN_WORD;
    TEXT        pat_name[MAX_TC_NAME_LEN+1] ALIGN_BYTE;
    } PAT_OFF_REC;




#ifdef CLASS_DOC 

                    ============
                    Pattern zone
                    ============

        Patterns zone consists of records for each pattern in the module.
        Information for a pattern is written in the object file 
        in the following sequence:

                |--------------------|      
                | Pattern Header     |
                |--------------------|      
                | DSP file name      |
                |--------------------|
                | Channels list      |
                |--------------------|      
                | UCODE_DATA list    |
                |--------------------|  
                | WCM table          |
                |--------------------|      
                | ACM table          |
                |--------------------|      
                | cpm data a side    |
                |--------------------|      
                | cpm data b side    |
                |--------------------|      
                | ssd drive data     |
                |--------------------|      
                | ssd compare data   |
                |--------------------|      
                | ssd record data    |
                |--------------------|      
                | dpm data a side    |
                |--------------------|      
                | dpm data b side    |
                |--------------------|      
                |  label table       |
                |--------------------|
                | expression table   |
                |--------------------|      
                | cpm microcode      | 
                |--------------------| 
                | dpm microcode      | 
                |--------------------|
                | SSD Record Block   |
                |      Table         |
                |--------------------|      
                | VMS20 output block |
                |    table           |
                |--------------------|      
                | VMS20 input block  |
                |    table           |
                |--------------------|      
                | VMS20 microcode    |
                |--------------------|      
                | VMS8 output block  |
                |    table           |
                |--------------------|      
                | VMS8 input block   |
                |    table           |
                |--------------------|      
                | VMS8 measure block |
                |--------------------|      
                | VMS8 microcode     |
                |--------------------|      
                | SPGS microcode     |
                |--------------------|      
                | SPGS output block  |
                |    table           |
                |--------------------|      
                | SPGR microcode     |
                |--------------------|      
                | SPGR output block  |
                |    table           |
                |--------------------|      
                | Symbol Table Rec   | 
                |--------------------| 
                | Format Table Rec   | 
                |--------------------| 
                | Stmt Text Records  | 
                |--------------------|

                ============================
                Pattern Header record format
                ============================

                |--------------------|
                |    REC_HEADER      |
                |--------------------|      
                | TC load length     |
                |--------------------|      
                |    PM_HEADER       |
                |--------------------|
                | DSP file name offs |
                |--------------------|
                | Channels list offs |
                |--------------------|      
                | UCODE list offs    |
                |--------------------|      
                | WCM table offs     |
                |--------------------|      
                | ACM table offs     |
                |--------------------|      
                | cpm data a  offs   |
                |--------------------|      
                | cpm data b offs    |
                |--------------------|      
                | ssd drive offs     |
                |--------------------|      
                | ssd compare offs   |
                |--------------------|      
                | ssd record offs    |
                |--------------------|      
                | cpm microcode offs |
                |--------------------|      
                | dpm data a offs    |
                |--------------------|      
                | dpm data b offs    |
                |--------------------|      
                | dpm microcode offs |
                |--------------------|
                | label table offs   |
                |--------------------|      
                | expr table offs    |
                |--------------------|      
                | VMS20 output block |
                |    table offs      |
                |--------------------|      
                | VMS20 input block  |
                |    table offs      |
                |--------------------|      
                | VMS20 mcode offs   |
                |--------------------|      
                | VMS8 output block  |
                |    table offs      |
                |--------------------|      
                | VMS8 input block   |
                |    table offs      |
                |--------------------|      
                | VMS8 msr blk offs  |
                |--------------------|
                | VMS8 mcode offs    |
                |--------------------|      
                | SPGS mcode offs    |
                |--------------------|      
                | SPGS output block  |
                |    table offs      |
                |--------------------|      
                | SPGR mcode offs    |
                |--------------------|      
                | SPGS output block  |
                |    table offs      |
                |--------------------|      
                | Symbol table offs  | 
                |--------------------| 
                | Format Table offs  | 
                |--------------------| 
                | Stmt Text Offs     | 
                |--------------------| 

                
        Most of the header entries are offsets of records for various pattern data.
        Descriptions of those records follow.
        PM_HEAER structure with pattern global information is declared
        in dp_pattern.h file.
        Notice: Pattern 1 (module itself) is represented only by the pattern header 
                and the symbol table, format table and stmt text.  No other  
                information is written into the object file.

#endif /* CLASS_DOC */

/*                                     */
/* pattern header record structure     */
/*                                     */



typedef struct pat_hdr_rec
    {    
    LCOUNT    tc_load_length ALIGN_WORD;                /* length of pattern information to load into TC in bytes */
    PM_HEADER tc_globals ALIGN_WORD;
    LCOUNT    dsp_file_name_offs ALIGN_WORD;            /* offset in the file of used dsp func file */
    LCOUNT    channels_list_offs ALIGN_WORD;            /* offset in the file of channels list */
    LCOUNT    ucode_list_offs ALIGN_WORD;               /* offset in the file of ucodes list */
    LCOUNT    wcm_table_offs ALIGN_WORD;                /* offset in the file of wcm table */
    LCOUNT    acm_table_offs ALIGN_WORD;                /* offset in the file of acm table */
    LCOUNT    cpm_data_a_offs ALIGN_WORD;               /* offset in the file of cpm vector data side A */
    LCOUNT    cpm_data_b_offs ALIGN_WORD;               /* offset in the file of cpm vector data side B */
    LCOUNT    ssd_drv_offs ALIGN_WORD;                  /* offset in the file of cpm vector ssd drv data */
    LCOUNT    ssd_cmp_offs ALIGN_WORD;                  /* offset in the file of cpm vector ssd cmp data */
    LCOUNT    ssd_rec_offs ALIGN_WORD;                  /* offset in the file of cpm vector ssd rec data */
    LCOUNT    cpm_microcode_offs ALIGN_WORD;            /* offset in the file of cpm microcode */
    LCOUNT    dpm_data_a_offs ALIGN_WORD;               /* offset in the file of dpm vector data side A */
    LCOUNT    dpm_data_b_offs ALIGN_WORD;               /* offset in the file of dpm vector data side B */
    LCOUNT    dpm_microcode_offs ALIGN_WORD;            /* offset in the file of dpm vector microcode */
    LCOUNT    label_table_offs ALIGN_WORD;              /* offset in the file of label table */
    LCOUNT    expr_table_offs ALIGN_WORD;               /* offset in the file of expression table */
    LCOUNT    ssd_rec_block_table_offs ALIGN_WORD;      /* offset in the file of SSD Record blocks */
    LCOUNT    vms20_output_block_table_offs ALIGN_WORD; /* offset in the file of VMS20 output blocks */
    LCOUNT    vms20_input_block_table_offs ALIGN_WORD;  /* offset in the file of VMS20 input blocks */
    LCOUNT    vms20_mcode_offs ALIGN_WORD;              /* offset in the file of VMS20 microcode */
    LCOUNT    vms8_output_block_table_offs ALIGN_WORD;  /* offset in the file of VMS8 output blocks */
    LCOUNT    vms8_input_block_table_offs ALIGN_WORD;   /* offset in the file of VMS8 input blocks */
    LCOUNT    vms8_msr_blk_offs ALIGN_WORD;             /* offset in the file of VMS8 measure blocks*/
    LCOUNT    vms8_mcode_offs ALIGN_WORD;               /* offset in the file of VMS8 microcode */
    LCOUNT    spgs_mcode_offs ALIGN_WORD;               /* offset in the file of SPGS microcode */
    LCOUNT    spgs_output_block_table_offs ALIGN_WORD;  /* offset in the file of VMS20 output blocks */
    LCOUNT    spgr_mcode_offs ALIGN_WORD;               /* offset in the file of SPGR microcode */
    LCOUNT    spgr_output_block_table_offs ALIGN_WORD;  /* offset in the file of VMS20 output blocks */
    LCOUNT    sym_tab_offs ALIGN_WORD;                  /* offset of the symbol table record */
    LCOUNT    fmt_tab_offs ALIGN_WORD;                  /* offset of the format table record */
    LCOUNT    txt_offs ALIGN_WORD;                      /* offset of the text record */
    } PAT_HDR_REC;




#ifdef CLASS_DOC 

                ===========================
                DSP file name record format
                ===========================            
                
        The length of the used dsp functions file name string is equal 
        L - 1 (1 byte for '\0').

                |--------------------|  
                |    REC_HEADER      |
                |--------------------|  
                |   DSP file name    |
                |--------------------|  


                ===========================    
                Channels list record format
                ===========================            

        This record includes one word with number of pins declared 
        in the pattern header followed by number of each pin.
        The length of the record is thus:  L = num_pins * sizeof(WORD) + sizeof(WORD)
        
                |--------------------|  
                |    REC_HEADER      |
                |--------------------|  
                | Number of pins     |  WORD
                |--------------------|  
                | Pin number         |  WORD
                |--------------------|  
                |       ...          |
                |--------------------|  
                | Pin number         |
                |--------------------|  


                ========================    
                UCODE list record format
                ========================       
        
        This record consists of 1 word for a number of microcode fields
        declared in the pattern header followed by ucode entries for each
        field. The ucode entry has the structure of UCODE_ENTRY declared
        in hdr_data.hxx.
        The size of the record is :

        num_mcode * sizeof(UCODE_ENTRY) + sizeof(WORD)

                |--------------------|  
                |    REC_HEADER      |
                |--------------------|  
                | Number of mcode    |
                |   fields N         |   WORD
                |--------------------|  
                |  UCODE_ENTRY 1     |   Ucode type + dev_num
                |--------------------|  
                |      ...           |
                |--------------------|  
                |  UCODE_ENTRY N     |
                |--------------------|  
        
        typedef struct
            {
            UCODE_TYP   ucode;   // microcode type 
            WORD        dev_num; // the number of the device to use.  For example,
                                 // there are up to eight VMS 8s in a system 
            } UCODE_ENTRY;                                         


                =======================
                WCM table record format
                =======================

        The WCM table record consists of a header (WCM_HEAD), followed by 
        each WCM entry.  There is one entry for the A side and one entry for 
        the B side of each channel.  All of the entries for the A side are followed 
        by all of the entries for the B side. 
 
                |--------------------|  
                |    REC_HEADER      |
                |--------------------|  
                |    WCM_HEAD        |
                |--------------------|  
                |    Entry   1       |  
                |--------------------|  
                |      ...           |
                |--------------------|  
                |    Entry   N       |
                |--------------------|  
       

        The WCM_HEAD includes the length in bytes of hadware value for 
        WCM entry, and the number of WCM entries in the record.  Note that these 
        values describe the actual WCA and not the entries that follow in the 
        object file.  Thus the length in bytes (num) is the length for both the A and 
        B sides combined.  Each following record in the object file contains 
        only the A OR B sides so it has only 1/2 off the specified length.  The 
        number of entries (num_entries) refers to the number of entries in the 
        WCA.  Since each wcm that is shd will require two WCA locations, each 
        shd entry is counted twice.  Since there are two records in the object 
        file (one for A and one for B) for each WCM, the actual number of records
        in the object file is (num_entries - num_shd_entries) * 2.

                |--------------------|  
                | Hardware length    |  WORD
                |--------------------|  
                | Number of entries  |  WORD
                |--------------------|  
                | Num of shd entries |  WORD
                |--------------------|  
                | Maximum Index      |  WORD 
                |--------------------|


        Each WCM entry consists of the header for that entry (WCM_OBJ_ENTRY)
        and the hardware value.
        The size of each entry is thus:
        
            sizeof(WCM_OBJ_ENTRY) + WCM_HEAD.num

                |--------------------|  
                |    WCM_OBJ_ENTRY   | 
                |--------------------|  
                | hardware values    | 
                |--------------------|  


        WCM_OBJ_ENTRY and WCM_HEAD structures are declared in wcm.hxx file as:

        typedef struct 
            {
            WORD        wcm_index;  /* index of this entry into WCM table          */
            WORD        wca;        /* real address in hardware (filled in by tc)  */
            LWORD       use_cnt;    /* number of all users                         */
            LWORD       shd_use_cnt;/* number of shd users only                    */
            } WCM_OBJ_ENTRY;

        typedef struct wcm_head
            {
            WORD        num;              /* number of bytes in each entry's hardware value    */
            WORD        num_entries;      /* number of entires in the WCM table                */
            WORD        num_shd_entries;  /* number of shd type entires in the WCM table       */
            WORD        max_index;        /* maximum wcm index in the table */
            } WCM_HEAD;


                =======================
                ACM table record format
                =======================

        The ACM table record consists of a header (WCM_HEAD), followed by 
        each ACM entry.

                |--------------------|  
                |    REC_HEADER      |
                |--------------------|  
                |    ACM_HEAD        |
                |--------------------|  
                |    Entry   1       |  
                |--------------------|  
                |      ...           |
                |--------------------|  
                |    Entry   N       |
                |--------------------|  
       

        The ACM_HEAD includes the number of formatter boards (comes from pins 
        declared in pattern header) and the number of ACM entries in the record.
        The number of ACM entries is equal to the number of entries in WCM table.

                |--------------------|  
                | Number of boards   |  LWORD
                |--------------------|  
                | Number of entries  |  LWORD
                |--------------------|  


        Each ACM entry consists of the index in WCM table in which this ACM entry
        included, and the hardware values where each word represents ACM bits
        for every formatter board declared through the pattern header pins.
        The size of each entry is thus:
        
            sizeof(WORD) + ACM_HEAD.num_boards * sizeof(WORD)

                |--------------------|  
                |    WCM index       | WORD
                |--------------------|  
                | hardware values    | 
                |--------------------|  


#endif /* CLASS_DOC */



typedef struct 
    {
    LWORD       num_boards ALIGN_WORD;       /* number of formatter boards  */
    LWORD       num_entries ALIGN_WORD;      /* number of entires in the table      */
    LWORD       num_shd_entries ALIGN_WORD;  /* number of entires in the table      */
    } ACM_HEAD;



#ifdef CLASS_DOC 

                                             

                =============================
                CPM data A side record format
                =============================

        The CPM data A side record consists of a header (DATA_HEAD), followed by 
        data for each cpm vector.

                |--------------------|  
                |    REC_HEADER      |
                |--------------------|  
                |  DATA_HEAD         |
                |--------------------|
                |  Data A vect 1     |  
                |--------------------|  
                |     ....           |
                |--------------------|  
                |  Data A vect N     |
                |--------------------|  


        DATA_HEAD includes the number of cpm vectors in the pattern
        and the size in words of data side A portion in the vector 

                |--------------------|  
                | Num of cpm vect  N |  LWORD
                |--------------------|  
                | Size of Data A     |  LWORD
                |--------------------|               

        The size of each entry for data is this:

        DATA_HEAD.data_size * sizeof(WORD)
        
#endif /* CLASS_DOC */



typedef struct
    {
    LWORD   num_vect ALIGN_WORD;  /* number of vectors in the pattern */
    LWORD  data_size ALIGN_WORD; /* size of data for side A or B     */
    } DATA_HEAD;     



#ifdef CLASS_DOC 

                =============================
                CPM data B side record format
                =============================
                =============================
                DPM data A side record format
                =============================
                =============================
                DPM data B side record format
                =============================
                 
        All these records have the same format as CPM data A side record,
        with corresponding data size of A or B side and number of CPM or DPM vectors.
                                                                   

        Note: For incremental data vectors there is an addition LWORD addr before the
              data for each vector.


                =============================
                CPM ssd data record format
                =============================

        The CPM ssd data record consists of a header (DATA_HEAD), followed by 
        data for each cpm vector.

                |--------------------|  
                |    REC_HEADER      |
                |--------------------|  
                |  DATA_HEAD         |
                |--------------------|
                |  Data A vect 1     |  
                |--------------------|  
                |     ....           |
                |--------------------|  
                |  Data A vect N     |
                |--------------------|  


        DATA_HEAD includes the number of cpm vectors in the pattern
        and the size in words of data for the each ssd type in the vector 

                |--------------------|  
                | Num of cpm vect  N |  LWORD
                |--------------------|  
                | Size of Data       |  LWORD
                |--------------------|               


        This is the same format for all three types of ssd records. 
            DRIVE      COMPARE       RECORD


                =============================
                CPM microcode record format
                =============================

        The CPM microcode record consists of number of cpm vectors in the pattern,
        followed by cpm microcode entries (CPM_UCODE_ENTRY) for each vector.
        CPM_UCODE_ENTRY structure is declared in cpm_ucode_def.hxx file                                                                    

                |--------------------|  
                |    REC_HEADER      |
                |--------------------|  
                | Number of vectors N|
                |--------------------|  
                |  CPM_UCODE_ENTRY 1 | 5 words
                |--------------------|  
                |     ....           |
                |--------------------|  
                |  CPM_UCODE_ENTRY N | 5 words
                |--------------------|  

            typedef struct cpm_ucode_entry
                {
                /* Word 0: */
                WORD    igdat:16;           /* First field in the Control microcode  */
 
                /*Word 1: */
                WORD    loop_start:1;       /* Loop start field  */
                WORD    mode:1;             /* Mode field  */
                WORD    flag:1;             /* flag field  */
                WORD    smpg:1;             /* Serial Match page number  */
                WORD    load_intr:1;        /* Load interrupt field     */
                WORD    sdp:2;              /* SDP, SDPE, SHD instructions coded  */

                    /* Load Counters */
                WORD    load_ctr1:1     ;    /* Load counter 1 active high  */
                WORD    load_ctr1_active_low:1; /* Load counter 1 active low  */
                WORD    load_ctr2_active_low:1; /* Load counter 2 active low  */
                WORD    load_ctr3_active_low:1; /* Load counter 3 active low  */
                WORD    load_ctr4_active_low:1; /* Load counter 4 active low  */
            
                    /* Decrement counters  */
                WORD    decr_ctr1_active_low:1; /* Decrement counter 1 active low  */
                WORD    decr_ctr2:1;            /* Decrement counter 2  */
                WORD    decr_ctr3:1;            /* Decrement counter 3  */
                WORD    decr_ctr4:1;            /* Decrement counter 4 active low  */
            
                /*WORD 2: */
                WORD    expr:1;                 /* Spare field - used by compiler to  */
                                                    /* indicate that igdat is an expression  */
                                                    /* table index, rather than a constant */
                WORD    sap:1;
                WORD    wcm:1;
                WORD    pe_dpa:1;
                WORD    laa:1;
                WORD    label_ref:1;            /* Spare Field - Used by compiler to */
                                                    /*    indicate that the igdat field is */
                                                    /*    a label reference rather than an */
                                                    /*    expression table index or constant */
                WORD    ldal:1;                 /* Load lower word of dpm address */
                WORD    ldau:1;                 /* Load upper word of dpm address */
                WORD    sel_cond:1;
                WORD    burst:1;    
            
                WORD    igins_seq:6;            /* Opcode encoding for the sequencer goes here (jmps, jsr, etc.)  */
            
                /*WORD 3: */
                WORD    :10;                    /* Ten spare bits  */
                WORD    tss:2;                  /* Value for the tss instruction  */
                WORD    :1;                     /* Spare field  */
            
                WORD    shift:3;                /* Shift coded  */
            
                /*WORD 4: */
                WORD wca_cpa;                       /* index into WCM table  */
                } CPM_UCODE_ENTRY;


                =============================
                DPM microcode record format
                =============================

        The DPM microcode record consists of number of dpm vectors in the pattern,
        followed by dpm microcode entries (DPM_UCODE_ENTRY) for each vector.
        DPM_UCODE_ENTRY structure is declared in dpm_ucode_def.hxx file

                |--------------------|  
                |    REC_HEADER      |
                |--------------------|  
                | Number of vectors N|
                |--------------------|  
                |  DPM_UCODE_ENTRY 1 | 4 words
                |--------------------|  
                |     ....           |
                |--------------------|  
                |  DPM_UCODE_ENTRY N | 4 words
                |--------------------|  
                                                                          
            typedef struct dpm_ucode_entry
                {
                WORD    label_ref:1;        // Signifies label reference in expr_offset
                                                // not an expression.
                WORD    reg_file:3;      
                WORD    timeset:2;          /* Timing set */
                WORD    dpa_shd:1;
                WORD    burst:1;
                WORD    burst_count:8;
                LWORD       wca; 
                WORD        expr_offset;        // Offset in expression table for burst count
                } DPM_UCODE_ENTRY;


                ==============================
                Label Table record format
                ==============================

        The labels table record consists of a LBL_TBL_HDR which contains 
        the number of labels in the table and the maximum label index, 
        followed by entry for each label (LBL_OBJ_ENTRY).
        LBL_OBJ_ENTRY structure is declared in psym.hxx file.
        The size of the record is thus:
  
        sizeof(LBL_OBJ_ENTRY) * num_labels  +  sizeof(LBL_TBL_HDR)

                |--------------------|  
                |    REC_HEADER      |
                |--------------------|  
                |    LBL_TBL_HDR     |  
                |--------------------|  
                |  LBL_OBJ_ENTRY 1   |  
                |--------------------|  
                |      ...           |
                |--------------------|  
                |  LBL_OBJ_ENTRY N   |
                |--------------------|  
       
            typedef struct lbl_obj_entry
                {
                LAB_TYPE    lab_type;           /* type of label (see enum above) */
                WORD        label_index;        /* index that identifies the label in label */
                                                /* expressions                              */
                LCOUNT      label_addr;         /* relative offset of label from pattern start. */
                                                /* filled in when pattern is loaded.  TC will   */
                                                /* determine absolute address of this value     */
                WORD        pat_num;            /* pattern number of this label                 */
                } LBL_OBJ_ENTRY;

#endif /* CLASS_DOC */



typedef struct lbl_tbl_hdr
    {
    LWORD   num_labels ALIGN_WORD;
    LWORD   max_lbl_index ALIGN_WORD; 
    } LBL_TBL_HDR; 



#ifdef CLASS_DOC 

                ==============================
                Expressions table record format
                ==============================

        The expressions table record consists of an expression table header 
        followed by an entry for each expression.  The header includes the 
        number of expressions currently in the table followed by the maximum 
        expression index used. 
        
                |--------------------|  
                |    REC_HEADER      |
                |--------------------|  
                |   EXPR_TBL_HDR     |   
                |--------------------|
                | Expression 1       |  
                |--------------------|  
                |      ...           |
                |--------------------|  
                | Expression N       |
                |--------------------| 

        Expression entry consists of expression header (EXPR_HEADER) followed
        by expression elements EXPR_OBJ_ENTRY.

                |--------------------|  
                |   EXPR_HEADER      |  
                |--------------------|
                | EXPR_OBJ_ENTRY 1   |  6 words 
                |--------------------|
                |      ...           |
                |--------------------|
                | EXPR_OBJ_ENTRY E   |
                |--------------------|                   

        EXPR_HEADER includes number of elements in the expression and
        index of the expression in the pattern expression table.

                |--------------------|  
                | Number of elements |
                |        E           |  WORD
                |--------------------|
                |    Table index     |  LWORD
                |--------------------|
        
        EXPR_OBJ_ENTRY structure is declared in e_ref.hxx file
        The size of each expression is thus:

        sizeof(WORD) + sizeof(EXPR_HEADER) + sizeof(EXPR_OBJ_ENTRY) * EXPR_HEADER.num_elem


            typedef struct expr_obj_entry
                {
                WORD label_ref;       /* Label reference */
                WORD cpm_or_dpm;      /* 1= CPM/0 = DPM label reference */
                WORD push_flag;       /* 1 = push value, 0 = perform op without a push */
                WORD opcode;
                LWORD value;          /* 24 bit value or 8 bit pattern # and 16 bit label # */
                } EXPR_OBJ_ENTRY;

#endif /* CLASS_DOC */



typedef struct expr_tbl_hdr
    {
    LWORD   num_expr ALIGN_WORD;
    LWORD   max_expr_index ALIGN_WORD; 
    LCOUNT  num_expr_elem ALIGN_WORD;          /* The total # of expression elements */
    } EXPR_TBL_HDR;





typedef struct expr_header
    {
    WORD  num_elem ALIGN_WORD;
    LWORD tbl_index ALIGN_WORD;
    } EXPR_HEADER;



#ifdef CLASS_DOC 
                ======================================
                SSD Record block table record format
                ======================================
        
        The SSD block table consists of a REC_HEADER, followed by the number of
        record blocks defined by this pattern and then the list of record
        blocks.  The format of the record block is OBLK_OBJ_ENTRY just like
        VMS output blocksmand contains the block number and the declared
        size.
                |--------------------|  
                |    REC_HEADER      |
                |--------------------|  
                | Number N           | LWORD (other fields are
                |  of record blocks  |        present if N is not 0)
                |--------------------|  
                | OBLK_OBJ_ENTRY  1  | 
                |--------------------|  
                |      ...           |
                |--------------------|  
                | OBLK_OBJ_ENTRY  N  | 
                |--------------------|  

                                       
        The OBLK_OBJ_ENTRY includes the output block number and the size of the block.

                |--------------------|  
                | Output blk number  | LWORD
                |--------------------|  
                |     size           | LWORD
                |--------------------|  

                                                                          

                ======================================
                VMS20 output block table record format
                ======================================
        
        VMS20 output block table record consists of number of VMS20 channels declared in
        a pattern header followed by output block tables for each VMS20 channel.
        The array of declared VMS20 channels (vms20_pins[]) is a part of 
        PAT_HDR_REC.PM_HEADER.tc_globals.
 
                |--------------------|  
                |    REC_HEADER      |
                |--------------------|  
                |  Number of tbls    |  WORD
                |--------------------|  
                | VMS20 i oblk tbl   |
                |--------------------|  
                |       ...          |
                |--------------------|  
                | VMS20 N oblk tbl   |
                |--------------------|  


        VMS20 output block table for the specific channel  includes the number of output blocks 
        followed by entries (OBLK_OBJ_ENTRY) for each block.

                |--------------------|  
                | Number N           | LWORD (other fields of VM20 out tbl are
                |  of output blocks  |        present if N is not 0)
                |--------------------|  
                | OBLK_OBJ_ENTRY  1  | 
                |--------------------|  
                |      ...           |
                |--------------------|  
                | OBLK_OBJ_ENTRY  N  | 
                |--------------------|  

                                       
        The OBLK_OBJ_ENTRY includes the output block number and the size of the block.

                |--------------------|  
                | Output blk number  | LWORD
                |--------------------|  
                |     size           | LWORD
                |--------------------|  

#endif /* CLASS_DOC */



typedef struct oblk_obj_entry
    {
    LWORD    oblk_number ALIGN_WORD;
    LWORD    size ALIGN_WORD;
    } OBLK_OBJ_ENTRY;



#ifdef CLASS_DOC 

                =====================================
                VMS20 input block table record format             
                =====================================

        VMS20 input block table record consists of number of VMS20 channels declared in
        a pattern header followed by intput block tables for each VMS20 channel.
        The array of declared VMS20 channels (vms20_pins[]) is a part of 
        PAT_HDR_REC.PM_HEADER.tc_globals.
 
                |--------------------|  
                |    REC_HEADER      |
                |--------------------|  
                |  Number of tbls    | WORD
                |--------------------|  
                | VMS20 i iblk tbl   |
                |--------------------|  
                |       ...          |
                |--------------------|  
                | VMS20 N iblk tbl   |
                |--------------------|  


        VMS20 intput block table for the specific channel  includes the number of input blocks 
        followed by entries for each block. Only those input blocks listed in the table which
        were referenced in vectors (have USE_OBJ_ENTRY.use greater then 0).


                |--------------------|  
                | Number N           | LWORD 
                |  of input blocks   |       
                |--------------------|  
                |    Entry   1       | 
                |--------------------|  
                |      ...           |
                |--------------------|  
                |    Entry   N       | 
                |--------------------|  

        Each input block table entry consists of USE_OBJ_ENTRY structure, IBLK_OBJ_ENTRY
        structure and block data.

                |--------------------|  
                |    USE_OBJ_ENTRY   | 
                |--------------------|  
                |   IBLK_OBJ_ENTRY   | 
                |--------------------|  
                |   block data       | LWORD block[]
                |--------------------|  

        IBLK_OBJ_ENTRY declared in input_block.hxx file as:

              typedef struct iblk_obj_entry
                  {
                  LWORD       size;               // The size of the block
                  LWORD       off_to_out;         // Offset in block to output descriptors.
                  LWORD       fct_adr;            // Address in DSP56K-land of the function.
                  } IBLK_OBJ_ENTRY;                        

        USE_OBJ_ENTRY declared in io_blk_entry.hxx file as:

            typedef struct use_obj_entry
                {
                WORD        block_no;
                WORD        use;
                } USE_OBJ_ENTRY;


        The size of each input block table entry is thus:
        
        IBLK_OBJ_ENTRY.size * sizeof(LWORD) + sizeof(IBLK_OBJ_ENTRY) + sizeof(USE_OBJ_ENTRY)


                ==============================
                VMS20 microcode record format
                ==============================

        VMS20 microcode record consists of a header (MCODE_HDR)
        followed by VMS20 channels list by microcode for each 
        of VMS20 channels defined in the header.

                |--------------------|  
                |     REC_HEADER     |
                |--------------------|  
                |    MCODE_HDR       |
                |--------------------|  
                | VMS20 chan  i      |  WORD
                |--------------------|  
                |       ...          |
                |--------------------|  
                | VMS20 chan  M      |  WORD
                |--------------------|  
                | VMS20  i mcode     |
                |--------------------|  
                |       ...          |
                |--------------------|  
                | VMS20  M mcode     |
                |--------------------|  

        MCODE_HDR structure has the following format:

                |--------------------|  
                | Number N  cpm vect |  LWORD
                |--------------------|  
                | Number channels    |  WORD
                |--------------------|      

        The microcode for a specific VMS20 i channel consists of sequence of 
        microcodes (VMS20_UCODE_ENTRY) for that channel from every of N cpm vectors.
        VMS20_UCODE_ENTRY declared in vms20.hxx file.
        The size of microcode for each VMS20 defined is thus:
        
        sizeof(VMS20_UCODE_ENTRY) * MCODE_HDR.num_cpm_vect ;

                |--------------------|  
                | VMS20_UCODE_ENTRY 1| 2 words
                |--------------------|  
                |     ...            |
                |--------------------|  
                | VMS20_UCODE_ENTRY N| 2 words
                |--------------------|  

            typedef struct vms20_ucode_entry
                {
                WORD cpm_data_word:16;      /* data field, used by cpy_sel opcodes */
                WORD cpy_sel:3;             /* opcodes that use data field, see    */
                                                /* definition below                    */
                WORD mea_tgen_en:1;         /* meassp   0x1000                     */
                WORD mea_tgen_start:1;      /* measst   0x0800 (also turns on meassp) */
                WORD src_tgen_en:1;         /* srcsp    0x0400                        */
                WORD src_tgen_start:1;      /* srcst    0x0200 (also turns on srcsp)  */
                WORD start_meas:1;          /* meas     0x0100                        */
                WORD cpm_serial_clk:1;      /* srcshft  0x0080                        */
                WORD cpm_serial_data:1;     /* srcsd1   0x0040                        */
                WORD cpm_serial_sel:1;      /* srcsds   0x0020                        */
                WORD src_fifo_out:1;        /* srcffp   0x0010                        */
                WORD src_fifo_ld:1;         /* srcffl   0x0008                        */
                WORD src_tgen_clk:1;        /* jitinc   0x0004                        */
                WORD src_tgen_adr:1;        /* jitlda   0x0002                        */
                WORD src_adr_load:1;        /* srclda   0x0001                        */
                } VMS20_UCODE_ENTRY;

#endif /* CLASS_DOC */



typedef struct
    {
    LWORD    num_cpm_vect ALIGN_WORD;
    WORD     num_chans ALIGN_WORD;
    } MCODE_HDR;






typedef struct
    {
    LWORD             mblock_num ALIGN_WORD;
    VMS8_MBLOCK_ENTRY ucode ALIGN_WORD;
    } MBLK_OBJ_ENTRY;



#ifdef CLASS_DOC 

                ======================================
                VMS8 output block table record format
                ======================================

        VMS8 output block table record has exactly the same formats as VMS20 
        output block table record.

                =====================================
                VMS8 input block table record format             
                =====================================

        VMS8 input block table record has exactly the same formats as VMS20 
        input block table record.


                ================================
                VMS8 measure block record format
                ================================

        
        VMS8 measure block table record consists of number of VMS8 channels declared in
        a pattern header followed by measure block tables for each VMS8 channel.
        The array of declared VMS8 channels (vms8_pins[]) is a part of 
        PAT_HDR_REC.PM_HEADER.tc_globals.
 
                |--------------------|  
                |    REC_HEADER      |
                |--------------------|  
                |  Number of tbls    |  WORD
                |--------------------|  
                | VMS8 i mblk tbl    |
                |--------------------|  
                |       ...          |
                |--------------------|  
                | VMS8 N mblk tbl    |
                |--------------------|  


        VMS8 measure block table for the specific channel  includes the number of measure
        blocks followed by entries (MBLK_OBJ_ENTRY) for each block.

                |--------------------|  
                | Number N           | LWORD (other fields of VM8 out tbl are
                |  of measure blocks |        present if N is not 0)
                |--------------------|  
                | MBLK_OBJ_ENTRY  1  | 
                |--------------------|  
                |      ...           |
                |--------------------|  
                | MBLK_OBJ_ENTRY  N  | 
                |--------------------|  

                                       
        Each measure block table entry consists of USE_OBJ_ENTRY structure and 
        The VMS8_MBLOCK_ENTRY. 

                |--------------------|  
                |    USE_OBJ_ENTRY   | 
                |--------------------|  
                | VMS8_MBLOCK_ENTRY  | 
                |--------------------|  

        typedef struct vms8_mblock_entry
            {  
            WORD     burst_ctrl;
            WORD     tgen_count;       
            WORD     loop_ctrl;
            WORD     vms8_input_adr;
            WORD     control;
            } VMS8_MBLOCK_ENTRY;
    

                ==============================
                VMS8 microcode record format
                ==============================

        VMS8 microcode record consists of a header (MCODE_HDR)
        and of microcode for each of VMS8 channels defined in the header.
        This record has the same format as VMS20 microcode record, except
        for VMS8_UCODE_ENTRY which differs from VMS20_UCODE_ENTRY.
        VMS8_UCODE_ENTRY declared in vms8.hxx as :

            typedef struct vms8_ucode_entry
                {  
                LWORD   freq;           /* chroma frequency (24 bits) */
                COUNT   phase;          /* chroma phase (12 bits)     */
                COUNT   chroma;         /* chroma amplitude (12 bits) */
                COUNT   luma;           /* luma amplitude (12 bits)   */
                WORD    meas_ctrl_blk;  /* index into measure control block table  */
                } VMS8_UCODE_ENTRY;

        The size of microcode for each VMS8 defined is thus:
        
        sizeof(VMS8_UCODE_ENTRY) * MCODE_HDR.num_cpm_vect ;


                ======================================
                SPGS and SPGR microcode records format
                ======================================

        SPGR and SPGS microcode records consist of a header (MCODE_HDR)
        and of microcode for each of SPG channels defined in the header.
        These records has the same format as VMS20 microcode record, except
        for SPG_UCODE_ENTRY  structure which differs
        from VMS20_UCODE_ENTRY.
        SPG_UCODE_ENTRY is declared in spg.hxx as :

            typedef struct spg_ucode_entry
                {
                WORD  code;
                } SPG_UCODE_ENTRY;

        The size of microcode for each SPG defined is thus:
        
        sizeof(SPG_UCODE_ENTRY) * MCODE_HDR.num_cpm_vect ;
                            

                ======================================
                SPG output block table record format
                ======================================

        SPG output block table records have exactly the same formats as VMS20 
        output block table record.

                  ==================
                  Symbol Tables zone
                  ==================

        Symbol table zone includes records for module global and patterns
        symbol and format tables. Number of patterns in the module
        can be obtained from Pattern Module Header record.
        Pattern number 1 represents the module itself.

                |--------------------|  
                | Module sym table   |
                |--------------------|  
                | Module fmt table   |
                |--------------------|  
                | Pattern i sym table|
                |--------------------|  
                | Pattern i fmt table|
                |--------------------|  
                |       ...          |
                |--------------------|  
                | Pattern n sym table|
                |--------------------|  
                | Pattern n fmt table|
                |--------------------|  


                ===========================
                Symbol Tables record format
                ===========================
                
        Symbol table record consists of the patterns number, number of symbols              
        followed by entries for each symbol.

                |--------------------|  
                |     REC_HEADER     |
                |--------------------|  
                |  Pattern number    |   LWORD
                |--------------------|  
                |  Number symbols N  |  LWORD
                |--------------------|  
                |  Symbol entry 1    |
                |--------------------|  
                |       ...          |
                |--------------------|  
                |  Symbol entry N    |
                |--------------------|  
        
        Symbol entry includes SYM_OBJ_ENTRY structure and a symbol name string.
        
                |--------------------|  
                |     SYM_OBJ_ENTRY  |
                |--------------------|  
                |  Symbol name       |  
                |--------------------|  

        SYM_OBJ_ENTRY structure has format :
                                        
                |--------------------|  
                | Symbol number      |  LWORD
                |--------------------|  
                | Sym name length    |  WORD
                |--------------------|  
                |       Flags        |  WORD
                |--------------------|
                |    Symbol type     |  LWORD
                |--------------------|
                |    Use count       |  LWORD
                |--------------------|
                |    Use bit         |  LWORD
                |--------------------|
                |  table index       |  WORD
                |--------------------|

#endif /* CLASS_DOC */



typedef struct sym_obj_entry
    {
    LCOUNT  sym_num ALIGN_WORD;       /* unique number of this symbol in the pattern */
    WORD    name_len ALIGN_WORD;      /* length in bytes of the symbol name string */
    WORD    flags ALIGN_WORD;         /* flags that describe the contents of index */
    LWORD   sym_type ALIGN_WORD;      /* type of symbol PSYM_TYPE         */
    LWORD   use_count ALIGN_WORD;     /* number of stmt using the symbol  */
    INT     use_bit ALIGN_WORD;       /* bit used to identify decl in vector */
                                      /* use sets, 0 if set method not used  */
    WORD    index ALIGN_WORD;         /* for VMS input blocks: input block number, for spg blocks: 
                                         spg block number */
    } SYM_OBJ_ENTRY;



#define VMS8_MBLK       0x0001      /* index field contains a vms8 measure block number */ 
#define VMS20_IBLK      0x0002      /* index field contains a vms20 input block number */ 
#define SPGS_LABEL      0x0004      /* index field contains an SPG send label number */
#define SPGR_LABEL      0x0008      /* index field contains an SPG receive label number */
#define SSD_LABEL       0x0010      /* index field contains an SSD record label number */

#ifdef CLASS_DOC 
          
                ===========================
                Format Tables record format
                ===========================
                
        Format table record consists of the number of formats              
        followed by entries for each format.

                |--------------------|  
                |     REC_HEADER     |
                |--------------------|  
                |  Number formats N  |  LWORD
                |--------------------|  
                |  Format entry 1    |
                |--------------------|  
                |       ...          |
                |--------------------|  
                |  Format entry N    |
                |--------------------|  
        
        Format entry includes SYM_OBJ_ENTRY structure (see symbol table record format)
        and FMT_OBJ_ENTRY structure.
        
                |--------------------|  
                |     SYM_OBJ_ENTRY  |
                |--------------------|  
                |     FMT_OBJ_ENTRY  |  
                |--------------------|  

        FMT_OBJ_ENTRY structure includes two bytes of the formats name, and
        three words of hardware representation of the format:
                                        
                |--------------------|  
                | Format name        |  WORD
                |--------------------|  
                | Format a side      |  WORD
                |--------------------|  
                | Format b side      |  WORD
                |--------------------|
                |       Flags        |  WORD
                |--------------------|



#endif /* CLASS_DOC */



typedef struct fmt_obj_entry
    {
    WORD name ALIGN_WORD;              /* two bytes of format name  */
    WORD fmt_a ALIGN_WORD;             /* hardware representation of format (a side) */
    WORD fmt_b ALIGN_WORD;             /* hardware representation of format (b side) */
    WORD fmt_flags ALIGN_WORD;         /* pattern source, shd enable etc (see def below) */
    } FMT_OBJ_ENTRY;



#ifdef CLASS_DOC 

                 ================
                 Module Text zone
                 ================

        Module Text zone includes records for module environmental page 
        statements (Pattern 1) and patterns statements information. The total number of patterns
        and statements in the module can be obtained from Pattern Module Header record.

                |--------------------|  
                | Pattern 1 stmts    |
                |--------------------|  
                | Pattern i stmts    |
                |--------------------|  
                |       ...          |
                |--------------------|  
                | Pattern n stmts    |
                |--------------------|  


                ================================
                Pattern Statements record format
                ================================
                
        Statements record for a pattern consists of TEXT_HEADER structure 
        followed by entries for each statement.
       

                |--------------------|  
                |     REC_HEADER     |
                |--------------------|  
                |    TEXT_HEADER     |  
                |--------------------|  
                |  Stmt 1 entry      |
                |--------------------|  
                |       ...          |
                |--------------------|  
                |  Stmt N entry      |
                |--------------------|  

        TEXT_HEADER structure includes the pattern number, number of statements
        in the pattern and sizes of varying data portions for CPM and DPM vectors
        of the pattern.
        
                |--------------------|  
                |  Pattern number    |   LWORD
                |--------------------|  
                |  Number stmts N    |   LWORD
                |--------------------|  
                |  CPM data size     |   WORD
                |--------------------|  
                |  DPM data size     |   WORD
                |--------------------|  


        The statement entry always includes STMT_OBJ_ENTRY structure.
        If STMT_OBJ_ENTRY.flags field has appropriate bits set, the structure 
        is followed by the optional list of active declarations made by this statement,
        by list of declarations made by this statement, by the list of
        declarations used by this statement, by the set of declarations 
        used by this statement, by a word defining the label index of a vector, e.t.c
        
                |--------------------|  
                |    STMT_OBJ_ENTRY  |
                |--------------------|  
                |   Active List      |  
                |--------------------|  
                |   Declare List     |  
                |--------------------|  
                |    Use List        |  
                |--------------------|  
                |     Use Set        |  
                |--------------------|  
                |  Label index       |  WORD
                |--------------------|  

                                
        Each of the three lists (active, made and used decls) consists of number of declarations,
        followed by DECL.sym_num for eah declaration.


                |--------------------|  
                | Number of decls  N |  LWORD
                |--------------------|  
                | Decl number  i     |  LWORD
                |--------------------|  
                |       ...          |  
                |--------------------|  
                | Decl number  N     |  LWORD
                |--------------------|  
                                                       

        The Use Set item consists of number of words in the set followed by words 
        themselves:
        
                |--------------------|  
                | Number of words  N |  INT
                |--------------------|  
                |    Word 1          |  WORD
                |--------------------|  
                |       ...          |  
                |--------------------|  
                |    Word  N         |  WORD
                |--------------------|  
        


#endif /* CLASS_DOC */                  



typedef struct text_header                                   
    {
    LWORD pat_num ALIGN_WORD;
    LWORD num_stmts ALIGN_WORD;
    WORD  c_d_size ALIGN_WORD;
    WORD  d_d_size ALIGN_WORD;
    } TEXT_HEADER;



#ifdef CLASS_DOC 

#endif /* CLASS_DOC */

/* make the rest of the file usable only for C++ */

#if defined (_LTX_CXX) && !defined (_TC_PMGR)

// 
//  REC_HEADER_CXX provides some simple methods for the REC_HEADER structure. 
//
class REC_HEADER_CXX : public REC_HEADER 
    { 
public: 
    REC_HEADER_CXX (WORD typ = 0, LWORD rec_len = 0) 
                    { rec_type = typ; length = rec_len; }
    VOID        read (STRM &strm, STS &sts) 
                    { strm.read (this, sizeof (REC_HEADER), sts, YES); } 
    VOID        read_check (WORD expected_typ, STRM &strm, STS &sts) 
                    {  
                    read (strm, sts); 
                    if (sts.ok()) 
                        if (rec_type != expected_typ) 
                            sts.error (STS_ERROR, "Expected object record %d, found %d", 
                                       expected_typ, rec_type); 
                    } 
    VOID        goto_rec (LWORD offset, WORD expected_typ, F_STRM &strm, STS &sts) 
                    { 
                    strm.seek (offset, sts); 
                    if (sts.ok()) 
                        read_check (expected_typ, strm, sts); 
                    }
    VOID        write (STRM &strm, STS &sts) 
                    { strm.write (this, sizeof (REC_HEADER), sts); } 
    };

// 
//  SRC_STAMP_CXX provides some simple methods for the SRC_STAMP structure 
//
class SRC_STAMP_CXX : public SRC_STAMP
    { 
public: 
    SRC_STAMP_CXX() 
                    { path[0] = EOS; modif_date = 0; } 
    SRC_STAMP_CXX (TEXT *pathname);

    VOID        read (STRM &strm, STS &sts) 
                    { strm.read (this, sizeof (SRC_STAMP), sts, YES); } 
    VOID        write (STRM &strm, STS &sts) 
                    { strm.write (this, sizeof (SRC_STAMP), sts); } 
    VOID        dump (STRM &strm); // Can't inline for HP compiler 
                    // {  
                    // TEXT    tm[100];
                    // if (modif_date == 0)
                    //     strm.printf ("\n");
                    // else
                    //     {
                    //     strcpy (tm, ctime (&modif_date)); 
                    //     tm[24] = EOS; 
                    //     strm.printf ("%s - %s\n", tm, path);
                    //     }
                    //   }
    VOID        check_timestamp (STS &sts);
    LWORD       mod_time ()
                    { return modif_date; }

    TEXT       *upath ()
                    { return path; }
    TEXT       *ulink ()
                    { return link; }
    BOOL        undefined()
                    { return ! *path || strcmp (path, NO_PATH) == 0; }
    }; 

// 
//  HDR_CONST_CXX provides some simple methods for the HDR_CONST structure 
//
class HDR_CONST_CXX : public HDR_CONST 
    { 
public: 
    HDR_CONST_CXX() 
                    { 
                    object_file_mark = OBJECT_FILE_MARK; 
                    compat_version = OBJECT_FILE_VERSION;
                    release = RELEASE_NO; 
                    version = VERSION_NO; 
                    num_mod_stmt = 0; 
                    num_patterns = 0; 
                    } 
    VOID        read (STRM &strm, STS &sts) 
                    { strm.read (this, sizeof (HDR_CONST), sts, YES); } 
    VOID        write (STRM &strm, STS &sts) 
                    { strm.write (this, sizeof (HDR_CONST), sts); } 
    };
                                        
// 
//  PAT_OFF_REC_CXX provides some simple methods for the PAT_OFF_REC structure 
// 
class PAT_OFF_REC_CXX : public PAT_OFF_REC 
    { 
public: 
    PAT_OFF_REC_CXX() 
                    {  
                    pat_offset.pat_number = 0;  
                    pat_offset.pat_hdr_offs = 0;  
                    pat_name[0] = EOS;
                    } 
    PAT_OFF_REC_CXX (INT pat_no, LWORD offset, TEXT *name)
                    { 
                    header.rec_type = PAT_OFFSET_TYPE_REC; 
                    pat_offset.pat_number = pat_no; 
                    pat_offset.pat_hdr_offs = offset; 
                    strcpy (pat_name, name); 
                    header.length = sizeof (PAT_OFF) + strlen (pat_name) + 1; 
                    }
    VOID        read (STRM &strm, STS &sts);
    VOID        write (STRM &strm, STS &sts); 
    }; 

DEFINE_LIST (PAT_OFF_REC_CXX, PAT_OFF_LIST, NULL);
DEFINE_LIST (SRC_STAMP_CXX, SRC_STAMP_LIST, NULL);
 
//
//  module header record structure   
//
class MOD_HDR_REC : public REC_HEADER_CXX, public HDR_CONST_CXX
    {            
    SRC_STAMP_CXX   mod_src;            // timestamp of module source code 
    SRC_STAMP_CXX   program_src;        // timestamp of program source code 
    SRC_STAMP_CXX   dsp_lib_src;        // timestamp of dsp library
public:         
    SRC_STAMP_LIST  used_mod_src;       // list of each used module's timestamp
    PAT_OFF_LIST    pat_offsets;        // offsets of each pattern in the object file    

        MOD_HDR_REC() 
                        { rec_type = MOD_HDR_TYPE_REC; }
    VOID            read (STRM &strm, STS &sts);
    VOID            write (STRM &strm, STS &sts);
    VOID            check_timestamps (STS &sts);
    VOID            dump (STRM &strm, BOOL dates = YES);
    VOID            set_mod_src (TEXT *pname) 
                        { mod_src = pname; } 
    VOID            set_program_src (TEXT *pname) 
                        { program_src = pname; } 
    VOID            set_dsp_lib_src (TEXT *pname)
                        { dsp_lib_src = pname; }
    LWORD           pat_rec_len();
    LWORD           stamp_len() 
                        { 
                        return (3 * sizeof (SRC_STAMP)  // module, program, dsp stamps
                              + sizeof (LWORD)          // number of used modules 
                              + used_mod_src.len() * sizeof (SRC_STAMP)); 
                        }
    VOID            calc_rec_len() 
                        { 
                        length = sizeof (HDR_CONST)  
                               + sizeof (REC_HEADER)    // record header before stamps
                               + stamp_len();           // src time/date stamps
                               + pat_rec_len();         // length of the pat offset recs
                        } 
    LWORD           mod_time ()
                        {
                        return mod_src.mod_time();
                        } 

    LWORD          dsp_mod_time ()
                        {
                        return dsp_lib_src.mod_time();
                        }

    TEXT           *dsp_path ()
                        {
                        return dsp_lib_src.upath();
                        }
    TEXT           *dsp_link ()
                        {
                        return dsp_lib_src.ulink();
                        }

    TEXT           *path ()
                        {
                        return mod_src.upath();
                        } 

    TEXT           *program_path ()
                        {
                        return  program_src.upath();
                        }

    BOOL           dsp_undefined()
                        {
                        return dsp_lib_src.undefined();
                        }
    };

// 
// Pattern header record 
// 
 
class PAT_HDR_REC_CXX : public REC_HEADER_CXX, public PAT_HDR_REC 
    { 
public: 
    VOID    read (STRM &strm, STS &sts) 
                { 
                REC_HEADER_CXX::read_check (PAT_HDR_TYPE_REC, strm, sts); 
                if (sts.ok()) 
                    strm.read ((PAT_HDR_REC *)this, sizeof (PAT_HDR_REC), sts, YES); 
                } 
    VOID    write (STRM &strm, STS &sts)
                {  
                REC_HEADER_CXX::write (strm, sts);  
                if (sts.ok()) 
                    strm.write ((PAT_HDR_REC *)this, sizeof (PAT_HDR_REC), sts); 
                } 
    VOID    dump (STRM &strm); 
    };


// 
//  Symbol table entry (one per symbol) 
// 
class SYM_OBJ_ENTRY_CXX : public SYM_OBJ_ENTRY 
    { 
    TEXT    name[MAX_TC_NAME_LEN + 1];     // symbol name
public:
    SYM_OBJ_ENTRY_CXX (LCOUNT num = 0, TEXT *sym_name = NULL, WORD sflags = 0,
                                   LWORD typ = 0, LWORD ucount = 0, INT ubit = 0);
    VOID        read (STRM &strm, STS &sts) 
                    {  
                    strm.read ((SYM_OBJ_ENTRY *)this, sizeof (SYM_OBJ_ENTRY), sts, YES);  
                    if (sts.ok())
                        strm.read (name, name_len, sts, YES); 
                    }
    VOID        write (STRM &strm, STS &sts) 
                    {  
                    strm.write ((SYM_OBJ_ENTRY *)this, sizeof (SYM_OBJ_ENTRY), sts);  
                    if (sts.ok())
                        strm.write (name, name_len, sts);
                    }
    VOID        dump (STRM &strm);
    TEXT        *sym_name() 
                    { return (name); }
    };

 
DEFINE_LIST (SYM_OBJ_ENTRY_CXX, SYM_OBJ_LIST, NULL);

// 
//  Symbol Table Record 
// 
class SYM_TBL_REC : public REC_HEADER_CXX 
    { 
    LWORD       pat_num;            // pattern number of symbol table 
    LWORD       num_symbols;        // number of symbols in the table 
public: 
    SYM_TBL_REC (LWORD pnum = 0, LWORD num_syms = 0) 
                    { pat_num = pnum; num_symbols = num_syms; }
    VOID        read (STRM &strm, STS &sts) 
                    {  
                    REC_HEADER_CXX::read (strm, sts); 
                    if (sts.ok())
                        strm.read (pat_num, sts, YES); 
                    if (sts.ok()) 
                        strm.read (num_symbols, sts, YES); 
                    } 
    VOID        write (STRM &strm, STS &sts) 
                    { 
                    REC_HEADER_CXX::write (strm, sts); 
                    if (sts.ok())
                        strm.write (pat_num, sts); 
                    if (sts.ok())
                        strm.write (num_symbols, sts); 
                    }    
    VOID        read_sym_list (SYM_OBJ_LIST &list, STRM &strm, STS &sts);
    VOID        dump (STRM &strm) 
                    { 
                    strm.printf ("Pattern Number            = %d\n", pat_num); 
                    strm.printf ("Number of symbols         = %d\n", num_symbols);
                    }
    LWORD       num_syms() 
                    { return (num_symbols); }
    }; 
                    
// 
//  format table entry 
// 
class FMT_OBJ_ENTRY_CXX : public SYM_OBJ_ENTRY, public FMT_OBJ_ENTRY 
    { 
public: 
    FMT_OBJ_ENTRY_CXX() 
                    { }
    VOID        read (STRM &strm, STS &sts) 
                    {  
                    strm.read ((SYM_OBJ_ENTRY *)this, sizeof (SYM_OBJ_ENTRY), sts, YES);  
                    if (sts.ok())
                        strm.read ((FMT_OBJ_ENTRY *)this, sizeof (FMT_OBJ_ENTRY), sts, YES);
                    }
    VOID        write (STRM &strm, STS &sts) 
                    {  
                    strm.write ((SYM_OBJ_ENTRY *)this, sizeof (SYM_OBJ_ENTRY), sts);  
                    if (sts.ok())
                        strm.write ((FMT_OBJ_ENTRY *)this, sizeof (FMT_OBJ_ENTRY), sts);
                    }
    VOID        dump (STRM &strm);
    };
    

DEFINE_LIST (FMT_OBJ_ENTRY_CXX, FMT_OBJ_LIST, NULL);

// 
//  format table record 
// 
class FMT_TBL_REC : public REC_HEADER_CXX 
    { 
    LWORD   num_formats;        // number of formats in the table 
public: 
    FMT_TBL_REC (LWORD num_fmts = 0) 
                    { num_formats = num_fmts; } 
    VOID        read (STRM &strm, STS &sts) 
                    { 
                    REC_HEADER_CXX::read (strm, sts); 
                    if (sts.ok()) 
                        strm.read (num_formats, sts, YES); 
                    } 
    VOID        write (STRM &strm, STS &sts) 
                    { 
                    REC_HEADER_CXX::write (strm, sts); 
                    if (sts.ok()) 
                        strm.write (num_formats, sts); 
                    } 
    VOID        dump (STRM &strm) 
                    { strm.printf ("num_formats             = %d\n", num_formats); }
    VOID        read_fmt_list (FMT_OBJ_LIST &list, STRM &strm, STS &sts);
    LWORD       num_fmts() 
                    { return (num_formats); }
    };

// 
//  Text header record (stmts)
//
 
class TEXT_HEADER_CXX : public REC_HEADER_CXX, public TEXT_HEADER 
    { 
public: 
    TEXT_HEADER_CXX() 
                    {} 
    VOID        read (STRM &strm, STS &sts) 
                    {  
                    REC_HEADER_CXX::read (strm, sts); 
                    if (sts.ok()) 
                        strm.read ((TEXT_HEADER *)this, sizeof (TEXT_HEADER), sts, YES); 
                    } 
    VOID        write (STRM &strm, STS &sts) 
                    { 
                    REC_HEADER_CXX::write (strm, sts); 
                    if (sts.ok()) 
                        strm.write ((TEXT_HEADER *)this, sizeof (TEXT_HEADER), sts); 
                    } 
    VOID        dump (STRM &strm)
                    { 
                    strm.printf ("pattern number        = %d\n", pat_num);
                    strm.printf ("number of statements  = %d\n", num_stmts); 
                    strm.printf ("CPM data size         = %d\n", c_d_size); 
                    strm.printf ("DPM data size         = %d\n", d_d_size); 
                    } 
    }; 
 



/*                                     */
/* PAT_HDRP_LIST (list of PAT_HDR_REC *)   */
/*                                     */
class PAT_HDRP_ELEM : public LIST_ELEM 
    { public : 
    VOID    print (VOID *, STRM &) 
                { } 
    WORD    rtn_flags() 
                { return (LIST_ELEM_PRINT); } 
    }; 
extern PAT_HDRP_ELEM pat_hdrp_elem; 
DEFINE_LIST (PAT_HDR_REC *, PAT_HDRP_LIST, NULL /* &pat_hdrp_elem */);
                            
//structure to keep pointers to data for statements of a pattern
//in a record written from the object file 


typedef struct obj_stmts_data
    {                       
    CPM_UCODE_ENTRY   *cpm_mcode;
    DPM_UCODE_ENTRY   *dpm_mcode;
    WORD              *cpm_data_a ALIGN_WORD;
    WORD              *cpm_data_b ALIGN_WORD;
    WORD              *dpm_data_a ALIGN_WORD;
    WORD              *dpm_data_b ALIGN_WORD;
    VMS20_UCODE_ENTRY *vms20_mcode;
    VMS8_UCODE_ENTRY  *vms8_mcode;
    SPG_UCODE_ENTRY   *spgs_mcode;
    SPG_UCODE_ENTRY   *spgr_mcode;
    } OBJ_STMTS_DATA;



//structure to keep pointers to a pattern tables information
//in a record written from the object file 


typedef struct obj_tbls
    {                       
    WORD *vms20_iblk_tbl ALIGN_WORD;
    WORD *vms8_iblk_tbl ALIGN_WORD;
    LWORD *label_tbl ALIGN_WORD;
    LWORD *expr_tbl ALIGN_WORD;
    } OBJ_TBLS;


                            

extern BYTE *make_rec_hdr(OBJ_REC_TYPE type, LWORD len, BYTE *ptr );
extern BYTE *copy_lword(VOID *dest, LWORD *src);
extern BYTE *make_source_stamp(SRC_STAMP *ptr, TEXT *name) ;
extern COUNT write_rec_hdr(OBJ_REC_TYPE type, LCOUNT len, STRM &obj, STS &sts) ;
extern VOID write_dsp_name(TEXT *dsp_file_name, STRM &obj, STS &sts);
extern VOID dump_source_stamps(BYTE *src_rec,STRM &strm, STS &) ;
extern VOID dump_pat_offsets(BYTE *pat_offsets, LCOUNT num_patterns, STRM &strm, STS &sts);
extern VOID check_obj_file(HDR_CONST *hdr_const,TEXT *pathname , STRM &strm, STS &sts);
extern VOID dump_offsets(PAT_HDR_REC *pat_header, STRM &strm);
extern VOID dump_tc_globals(PM_HEADER & pm_header, STRM &strm);
extern BYTE *check_record_header (STRM &obj, OBJ_REC_TYPE rec_type, STS & sts);
extern VOID dump_dsp_mcode(OBJ_REC_TYPE rec_type, F_STRM &obj,  STRM &strm, STS & sts);
extern VOID dump_dsp_file_name(F_STRM &obj, STRM &strm,  STS & sts);
extern VOID dump_chan_list(F_STRM &obj, STRM &strm,  STS & sts);
extern VOID dump_ucode_list(F_STRM &obj, STRM &strm,  STS & sts);
extern VOID dump_wcm_table(F_STRM &obj,  STRM &strm, STS & sts);
extern VOID dump_acm_table(F_STRM &obj,  STRM &strm, STS & sts);
extern VOID dump_ssd_d_data(F_STRM &obj,  STRM &strm, STS & sts);
extern VOID dump_ssd_c_data(F_STRM &obj,  STRM &strm, STS & sts);
extern VOID dump_ssd_r_data(F_STRM &obj,  STRM &strm, STS & sts);
extern VOID dump_cpm_data(BOOL side,F_STRM &obj,  STRM &strm, STS & sts);
extern VOID dump_dpm_data(BOOL side,F_STRM &obj,  STRM &strm, STS & sts);
extern VOID dump_cpm_mcode(F_STRM &obj,  STRM &strm, STS & sts);
extern VOID dump_dpm_mcode(F_STRM &obj,  STRM &strm, STS & sts);
extern VOID dump_label_table(F_STRM &obj,  STRM &strm, STS & sts);
extern VOID dump_expr_table(F_STRM &obj,  STRM &strm, STS & sts);
extern VOID dump_oblk_tbl(BOOL vms20_8, F_STRM &obj, STRM &strm, STS & sts);
extern VOID dump_iblk_tbl(BOOL vms20_8, F_STRM &obj, STRM &strm, STS & sts);
extern VOID dump_pattern_data(F_STRM &obj, STRM &strm, STS & sts);
extern VOID dump_sym_tbls(LCOUNT num_patterns, F_STRM &obj, STRM & strm, STS &sts);
extern VOID dump_sym_tbl(LWORD *pat_sym, STRM & strm, STS &sts);
extern VOID dump_fmt_tbl(LWORD *pat_fmt, STRM & strm, STS &sts);
extern VOID dump_fmt_entry(FMT_OBJ_ENTRY *fmt_entry, STRM &strm);
extern VOID *dump_sym_entry(SYM_OBJ_ENTRY *sym_entry, BOOL sym_fmt, STRM &strm, STS &sts);
extern VOID dump_pat_stmts(LWORD *pat_text, STRM &strm);
extern STMT_OBJ_ENTRY *dump_stmt_info(STMT_OBJ_ENTRY *stmt_obj_entry, STRM &strm);
extern VOID dump_mod_stmts(LCOUNT num_patterns, F_STRM &obj, STRM & strm, STS &sts);
extern STMT_OBJ_ENTRY *next_stmt_obj_entry(STMT_OBJ_ENTRY *stmt_obj_entry);
extern SRC_STAMP *check_stamp(SRC_STAMP *stamp,STS &sts);
extern VOID check_po_sources(BYTE *src_rec,STS &sts);
//extern VOID make_pat_offset_list(PAT_OFFP_LIST & pat_offs_list, BYTE *pat_offsets, LCOUNT num_patterns, STS &sts);
extern VOID dump_patterns(LCOUNT num_patterns, F_STRM &obj, STRM & strm,STS &sts);
extern const char *obj_rec_txt (WORD obj_rec_type);
#endif /* C++ */

#endif /* OBJECT_FILE_HXX */

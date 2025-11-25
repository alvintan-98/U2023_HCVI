// mv_pattern.hxx

/*  Revision History
 *  03-02-93    alb     - Created
 */ 

#include <util/ltx_trans_path.h>
#include <sys/types.h>
#include <sys/stat.h>
#include "include/obj_record_type.h"

#define DEBUGGER_EXTENSION ".po"

typedef struct
    {
    WORD   rec_type;  /* type of record */
    LWORD  length;    /* length of record in bytes */
    } REC_HEADER;


typedef struct
    {           
    LWORD       object_file_mark;
    WORD        release;
    WORD        version;
    LWORD       num_mod_stmt;
    LWORD       num_patterns;
    } HDR_CONST;

typedef struct 
    {    
    TEXT    path[1024];
    LCOUNT  modif_date;
    } SRC_STAMP;


 class SRC_STAMP_CXX : public SRC_STAMP
    { 
public: 
    SRC_STAMP_CXX() 
                    { path[0] = EOS; modif_date = 0; } 
    SRC_STAMP_CXX (TEXT *pathname) 
                    {
                    struct stat  src_stat;

                    strcpy (path, pathname); 
                    ltx_stat(path, &src_stat);            
                    modif_date = src_stat.st_mtime;   
                    }
    VOID        read (STRM &strm, STS &sts = sts_die) 
                    { strm.read (this, sizeof (SRC_STAMP), sts, YES); } 
    VOID        write (STRM &strm, STS &sts = sts_die) 
                    { strm.write (this, sizeof (SRC_STAMP), sts); } 
    VOID        dump (STRM &strm) 
                    {  
                    TEXT    tm[100]; 
                    char tb[32];
                    strcpy (tm, ctime_r (&modif_date, tb)); 
                    tm[24] = EOS; 
                    strm.printf ("%s - %s\n", tm, path);
                    }
    VOID        check_timestamp (STS &sts = sts_die);
    LWORD       mod_time ()
                    { return modif_date; }

    TEXT       *upath ()
                    { return path; }
    }; 

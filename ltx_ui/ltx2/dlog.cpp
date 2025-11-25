/* 
 * Dlog.c - Dlog related routines.  The routines that actually 
 *          parse the dlog calls can be found in iostmt.c 
 *
 *          Copyright 1988 - 1991, LTX Corporation
 */    
/* 
 *    REVISION HISTORY        most recent first
 *
 *    96-09-24    tomb    Resolve compilation messages reported by insight of
 *                        insure++ 3.0 (SPR 9306).
 *    96-02-05  dpt       Fixed SUN compiler warnings - SPR 7732.
 *    11-Mar-94 alski     Changed the send_* functions to take a STRM class
 *                        object rather than a DLOG_DATA_RTN. Removed the extra
 *                        args that used to be passed to DLOG_DATA_RTN in
 *                        send_* functions. They should not be needed anymore.
 *    01-Mar-94 alski     Changed new_lcalloc to calloc.
#include <util/ltx_trans_path.h>
 *    27-Jan-94 judd      Removed superfluous #include <apollo/base.h>
 *    16-Oct-92 sherryl   Added name_dlog_key to return the name of the given dlog key
 *    11-06-91  Wendy :   ANSI task force
 *    10-31-91   EYM      Included include/streq.h
 *    08-30-91   JHP  :   Changd definition of send_dlog_keys and send_dlog_frecs 
 *                        to use DLOG_DATA_RTN.  Removed the #ifdef FINISHED
 *    08-16-91   Sherryl  added is_dlog_key routine
 *    04-22-91   JHP  :   Removed C++ warnings
 *    11-08-90   EYM  :   Converted into C++
 *    11-Dec-90  EYM  :   Changed <ltx2_std.h> to "include/ltx2_std.h"
 *    07-sep-88  Dick :   changed dlog.h to dlog_file.h, added base.ins.c
 *
 *    18-aug-88  NDG  :   add routine clear_dlog_old_variables
 *
 *    18-aug-88  NDG  :   add routine clear_dlog_variables
 */
 
#include "include/ltx_std.h" 
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

#include "include/strm.hxx"
#include "include/dlog.h"
#include "include/ltx2_error.h"
#include "include/util.h"
#include "include/fiofct.h"
#include "include/ltx2_dlog.h"
#include "include/dlog_file.h"
#include "include/streq.h"
#include "include/heap.h"
#include "include/strlib.h"
#include "include/dlog.ph" 

 VOID            dump_dlog_keys (FILE *file);
 VOID            dump_dlog_format_recs (FILE *file);

/********************************************************************************/


/* Dlog format record variables */ 
PRIVATE DL_FREC *old_frecs = NULL;  /* old list of dlog format records */ 
PRIVATE DL_FREC *frecs = NULL;      /* all dlog format records */
PRIVATE LWORD   old_frec_size = 0;  /* size of old dlog format records */
PRIVATE LWORD   frec_size = 0;      /* current size of dlog format record table */ 
PRIVATE LWORD   frec_offset = 0;    /* current format record offset */
 
/* Dlog Key variables */ 
PRIVATE DL_KEY  *old_keys = NULL;   /* old dlog keys */ 
PRIVATE DL_KEY  *keys = NULL;       /* all dlog keys */ 
PRIVATE INT     old_keynum = 0;     /* maximum number of old keys */
PRIVATE INT     keynum = 0;         /* current key number */


/*********/   
/*-h-   VOID clear_dlog_old_variables() 
 * 
 *      Clears all old global variables, and lists     
 * 
 */ 
VOID clear_dlog_old_variables() 
{  



/*  Dlog format record variables */ 
    old_frecs = (DL_FREC *)NULL;  /* old list of dlog format records */ 
    old_frec_size = 0;  /* size of old dlog format records */
 
/* Dlog Key variables */ 
    old_keys = (DL_KEY *)NULL;   /* old dlog keys */ 
    old_keynum = 0;     /* maximum number of old keys */

} 

/*-h-   VOID clear_dlog_variables() 
 * 
 *      Clears all global variables, and lists     
 * 
 */ 
VOID clear_dlog_variables() 
{  



/*  Dlog format record variables */ 
    old_frecs = (DL_FREC *)NULL;  /* old list of dlog format records */ 
    frecs = (DL_FREC *)NULL;      /* all dlog format records */
    old_frec_size = 0;  /* size of old dlog format records */
    frec_size = 0;      /* current size of dlog format record table */ 
    frec_offset = 0;    /* current format record offset */
 
/* Dlog Key variables */ 
    old_keys = (DL_KEY *)NULL;   /* old dlog keys */ 
    keys = (DL_KEY *)NULL;       /* all dlog keys */ 
    old_keynum = 0;     /* maximum number of old keys */
    keynum = 0;         /* current key number */


} 
/*********/

/*-h-   LWORD add_dl_frec (frec) 
 * 
 *      DL_FREC     *frec       - data log format record
 * 
 *      Add_dl_frec adds the format record onto the list of dlog 
 *      format records.  It fills in and returns the offset of the  
 *      format record
 */ 
 
LWORD add_dl_frec (DL_FREC *frec)

{ 


  /*allocate an offset for this record*/ 
    frec->offset = ++frec_offset;

  /*add the record into the list*/ 
    frec->next = frecs; 
    frecs = frec; 

  /*keep track of the total size*/
    frec_size += frec->len + sizeof (DL_FREC_OFFSET) + sizeof (DL_FREC_LEN) 
                 + sizeof (DL_RECTYP);

    return (frec->offset);
}

/*-h-   INT add_dlog_key (key_name) 
 * 
 *      TEXT        *key_name        - keyname to add 
 * 
 *      Add_dlog_key looks up the the specified key in the key 
 *      table.  If it does not exist, it is added to the table. 
 *      The number of the key is returned. 
 */ 
 
INT add_dlog_key (TEXT *key_name)

{ 
 
    DL_KEY  *key;    

  /*lookup the key in the table*/ 
    for (key = keys; key; key = key->next)  
        if (streq (key->name, key_name)) 
            break; 
 
  /*if the key doesn't exist, add it into the table*/ 
    if (!key) 
        { 
        key = (DL_KEY *) calloc (1, sizeof (DL_KEY)); 
        key->num = ++keynum; 
        strcpy (key->name, key_name); 
        key->next = keys; 
        keys = key; 
        }

  /*return the key number*/
    return (key->num); 
} 
    
/*-h-   INT is_dlog_key (key_name) 
 * 
 *      TEXT        *key_name        - keyname to is 
 * 
 *      is_dlog_key looks up the the specified key in the key 
 *      table.  
 *      The number of the key is returned.   If the key does not
 *      0 is returned,    
 */ 
 
INT is_dlog_key (TEXT *key_name)

{ 
 
    DL_KEY  *key;    

  /*lookup the key in the table*/ 
    for (key = keys; key; key = key->next)  
        if (streq (key->name, key_name)) 
            break; 
 
  /*if the key exists, return its number*/
    if (key) 
        return ( key->num ); 
   else
  /*if the key doesn't exist, return 0*/
        return ( 0 ); 
} 
    
/*-h-   TEXT *name_dlog_key (key_num) 
 * 
 *      WORD        key_num        - key to return name for
 * 
 *      name_dlog_key looks up the the specified key name in the key 
 *      table and returns the associated name.
 *      If the key does not NULL is returned,    
 */ 
 
TEXT *name_dlog_key (WORD key_num)

{ 
 
    DL_KEY  *key;    

  /*lookup the key in the table*/ 
    for (key = keys; key; key = key->next)  
        if ( key_num == key->num )
            break; 
 
  /*if the key exists, return its name*/
    if (key) 
        return ( key->name ); 
   else
  /*if the key doesn't exist, return  NULL*/
        return ( NULL ); 
} 
    
/*-h-   VOID dump_dlog_keys (file) 
 * 
 *      FILE        *file       - unix file to print to
 *
 *      Dump_dlog_keys dumps out the current set of dlog keys 
 *      to the specified file. 
 */ 
 
VOID dump_dlog_keys (FILE *file)

{ 

    DL_KEY *key; 
 
    for (key = keys; key; key = key->next) 
        { 
        if (key == old_keys) 
            fprintf (file, "old key:  "); 
        else
            fprintf (file, "          "); 
        fprintf (file, "%-34s %3d\n", key->name, key->num); 
        } 
} 
 
/*-h-   VOID dump_dlog_format_recs (file)
 * 
 *      FILE        *file       - unix file to print to 
 * 
 *      Dump_dlog_format_recs dumps out all of the dlog statement
 *      format records to the specified file.  The format records 
 *      are dumped as hex bytes 
 */ 
 
VOID dump_dlog_format_recs (FILE *file)

{ 

    DL_FREC     *frec;
    INT         i;
    BYTE        *bp;

    fprintf (file, "Dlog format record size = %d\n\n", (int)frec_size); 
 
    for (frec = frecs; frec; frec = frec->next) 
{ 
        fprintf (file, "%6d %4d  ", (int)frec->offset, frec->len); 
        for (bp = frec->frec, i = frec->len; i; i--, bp++)
            fprintf (file, " %02X", *bp); 
        fprintf (file, "\n"); 
        } 
 
} 
 
/*-h-   VOID send_dlog_frecs (strm) 
 * 
 *      STRM        &strm       - the stream to write data out onto
 *
 *      Send_dlog_frecs sends the format records to the  
 *      desired place using sfun.  
 */ 
 
VOID send_dlog_frecs (STRM &strm)

{ 
    DL_FREC         *frec;
    DL_FORMAT_REC_H rec;
    DL_RECTYP       rectyp;
    STS sts(STS_DIE);
    rectyp = DLOG_FORMAT_REC;
    for (frec = frecs; frec; frec = frec->next) 
        { 
        strm.write_data (&rectyp, sizeof (DL_RECTYP), sts);
        rec.offset = frec->offset; 
        rec.len = frec->len;
        strm.write_data (&rec, sizeof (DL_FORMAT_REC_H), sts);
        strm.write_data (frec->frec, frec->len, sts);
        } 
 
} 
    
/*-h-   LWORD sizeof_dlog_frecs () 
 * 
 *      Sizeof_dlog_frecs returns the total size of the dlog 
 *      format records 
 */ 
 
LWORD sizeof_dlog_frecs () 
{ 

    return (frec_size);
}

/*-f-   LWORD sizeof_new_dlog_frecs () 
 * 
 *      Sizeof_dlog_frecs returns the total size of the new dlog 
 *      format records 
 */ 
 
LWORD sizeof_new_dlog_frecs () 
{ 

    return (frec_size - old_frec_size);
}

/*-h-   VOID send_new_dlog_frecs (STRM &strm, STS &sts) 
 * 
 *      STRM        &strm       - the stream to write data out onto
 *      LWORD       arg1, arg2  - extra arguments to pass to sfun
 *
 *      Send_new_dlog_frecs sends any format records that have been 
 *      generated since the last time it was called. 
 */ 
 
VOID send_new_dlog_frecs (STRM &strm, STS &sts)

{    
    DL_FREC         *frec;
    DL_FORMAT_REC_H rec;
    DL_RECTYP       rectyp;

    rectyp = DLOG_FORMAT_REC;
    for (frec = frecs; frec && (frec != old_frecs); frec = frec->next) 
        { 
        strm.write_data (&rectyp, sizeof (DL_RECTYP), sts);
        if (!sts.ok())
            return;
        rec.offset = frec->offset; 
        rec.len = frec->len;
        strm.write_data (&rec, sizeof (DL_FORMAT_REC_H), sts);
        if (!sts.ok())
            return;
        strm.write_data (frec->frec, frec->len, sts);
        if (!sts.ok())
            return;
        } 
 
    old_frecs = frecs;
    old_frec_size = frec_size;
 
} 
    
/*-h-   VOID send_dlog_keys (STRM &strm) 
 * 
 *      STRM        &strm       - the stream to write data out onto
 *
 *      Send_dlog_keys  sends the dlog keys to the desired place  
 *      using sfun.
 */ 
 
VOID send_dlog_keys (STRM &strm)

{ 
    DL_KEY      *key; 
    DL_KEY_REC  rec;
    DL_RECTYP   rectyp;
    STS sts(STS_DIE);
    rectyp = DLOG_KEY_REC;
    for (key = keys; key; key = key->next) 
        { 
        strm.write_data (&rectyp, sizeof (DL_RECTYP), sts); 
        rec.num = key->num; 
        str_trunc_copy (rec.name, key->name, DL_MAX_KEY_LEN);
        strm.write_data (&rec, sizeof (DL_KEY_REC), sts);
        }

}

/*-h-   LWORD sizeof_dlog_keys () 
 * 
 *      Sizeof_dlog_keys returns the size of the dlog key table 
 */ 
 
LWORD sizeof_dlog_keys () 
{ 
 
    return (keynum * (sizeof (DL_RECTYP) + sizeof (DL_KEY_REC))); 
}

/*-f-   LWORD sizeof_new_dlog_keys () 
 * 
 *      Sizeof_dlog_new_keys returns the size of the new dlog key table 
 */ 
 
LWORD sizeof_new_dlog_keys () 
{ 

    return ((keynum - old_keynum) * (sizeof (DL_RECTYP) + sizeof (DL_KEY_REC))); 
}

/*-h-   VOID send_new_dlog_keys (STRM &strm, STS &sts) 
 * 
 *      STRM        &strm       - the stream to write data out onto
 *
 *      Send_new_dlog_keys sends the dlog keys that have been added
 *      since the last time it was called. 
 */ 
 
VOID send_new_dlog_keys (STRM &strm, STS &sts)

{ 
    DL_KEY      *key; 
    DL_KEY_REC  rec;
    DL_RECTYP   rectyp;

    rectyp = DLOG_KEY_REC;
    memset(&rec, 0, sizeof(DL_KEY_REC));
    for (key = keys; key && (key != old_keys); key = key->next) 
        { 
        strm.write_data (&rectyp, sizeof (DL_RECTYP), sts); 
        if (!sts.ok())
            return;
        rec.num = key->num; 
        str_trunc_copy (rec.name, key->name, DL_MAX_KEY_LEN);
        strm.write_data (&rec, sizeof (DL_KEY_REC), sts);
        if (!sts.ok())
            return;
        }
 
    old_keys = keys;
    old_keynum = keynum;  
}


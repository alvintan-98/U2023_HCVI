/* 
**  drvr.ph - header file for ap sequencer code compiler driver
**
** Revision History:
**
**  10-17-94    bkd     Created.
*/

#ifndef DRVR_H
#define DRVR_H

#define SQ_WR_ADDR   0x844000
#define START_ADDR   0x800000
#define HASHSIZE     500
#define bcase        break; case

#define chkptr(a, b)    if ((a) == NULL) fprintf(stderr, "Memory allocation error in %s()!\n", (b));

typedef struct lab_entry  {
    TEXT    *name;
    INT     pc;
    INT     mode;
    struct  lab_entry *next;
} LAB_ENTRY;

struct stat  {
    WORD         mode;
    WORD         code; 
    LAB_ENTRY   *addr;
    struct stat *next;
};

struct cmd_entry  {
    TEXT    *name;
    INT     defval;
};

#endif /* DRVR_H */


/*
 *  RecoverSTDF.cpp  --  STDF recovery program
 *
 *  Revision History:
 *  ~~~~~~~~~~~~~~~~~
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <ctype.h>
#include <sys/file.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/time.h>
#include <mtplib/bswap.h>
#include <sys/types.h>
#include <time.h>

#include "slDefs.h"
#include "util/ltx_trans_path.h"

#define MAX_CNT  2

const char *ProgName = "strecover";
const char *ProgVer = "2.2";
int         FieldWidth = 11;
int         call_cnt = 0;
int         hw_total_count[ev_MaxSite+1];
int         sw_total_count[ev_MaxSite+1];
float       percent = -1;
int         old_STDF_file_flag = 0;
int         fsr_read = 0;
UCHAR       current_cpu_type = 1; // default to Sun 
bool        content_loaded = false;
int         largest_SN = -1;
int         starting_SN = -1;
int         LastWaferSN = -1;
off_t       LastFileOffset = 0;
off_t       LastWaferOffset = 0;
off_t       ATRFileOffset = 0;
bool        NoSumBySite = false;
bool        ResetToLastWafer = false;
bool        WaferActive = false;
ULONG       WaferDieCount = 0;
char *      OutFile = NULL;
char *      InFile = NULL;
char *      LotDescription = NULL;
int         UserIndexTime = -1;
ULONG       MIR_StartTime = 0;
ULONG       NumPIR = 0;
ULONG       NumPRR = 0;


/* LTX record types - add new LTX records here and handle them below */
typedef enum { NONE, PSR, FSR } LTX_REC;
int g_argc;
char** g_argv;

UCHAR   NextUChar(FileDesc *filep);
USHORT  NextUShort(FileDesc *filep);
ULONG   NextULong(FileDesc *filep);
UCHAR   NextNibble(FileDesc *filep);
char*   ScanAsciiString(FileDesc *filep, UCHAR size);
RecordType *LookupRecord(UCHAR typ, UCHAR sub);
void    ReadBlock(FileDesc *filep, UCHAR *bufp, USHORT len);
void    SaveFieldCount(FieldCount * cfp, const char * field, USHORT cnt, USHORT idx);
USHORT  GetFieldCount(FieldCount * cfp, const char * field);
bool    ReadAsciiRec(FileDesc *filep);
bool    ReadRec(FileDesc *filep, bool* skip = NULL);
void    ReadFAR(FileDesc *filep);
void    ReadFile(char *name);
bool    CheckRecordList(char *rec_name, char *rec_list);

// void DumpUsage();

LTX_REC scan_for_LTX_record_type(FileDesc* filep);
LTX_REC read_LTX_record_type(FileDesc* filep, int fld_cnt, int* bytes_read);

void    ScanToNextRecord(FileDesc *filep, int rlen, int *bytes_read = NULL);
void    PSR_error(FileDesc *filep, int rlen, int *bytes_read);
void    FSR_error(FileDesc *filep, int rlen, int *bytes_read);
int     next_vn(FileDesc *filep, int* cnt, int dump=0);

/* Error Handling */

void    Error(const char *fmt, ...)
    {
    va_list args;

    va_start(args, fmt);

    fprintf(stderr, "--- %s Error:  ", ProgName);
    vfprintf(stderr, fmt, args);
    putc('\n', stderr);

    va_end(args);

    exit(1);
    }

void DumpUsage()
{
    fprintf(stderr, "Usage:  %s <options> files... (Use %s -h for details)\n\n", ProgName, ProgName);
}


/* Read data block functions */



UCHAR    NextNibble(FileDesc *filep)
    {
    UCHAR rval;
    static UCHAR val = 0;

    if ((call_cnt % 2) == 0)
        {
        rval = ((val = NextUChar(filep)) & 0xF);
        call_cnt++;
        }
    else
        {
        rval = val >> 4;
        call_cnt = 0;
        val = 0;
        }

    return rval;
    }

UCHAR   NextUChar(FileDesc *filep)
    {
    /* Don't attempt to read what's not there */
    if (filep->len == 0)
      return(0);

    if (!filep->len--)
      Error("Read past end of buffer (try -dump)");

    filep->foff++;
    return *filep->nextp++;
    }


USHORT  NextUShort(FileDesc *filep)
    {
    UCHAR       c1 = NextUChar(filep);
    UCHAR       c2 = NextUChar(filep);
   
    /* Linux generated STDF data (little endian) */
    if(current_cpu_type == 2)
      return (SWAPS(((USHORT)c1 << 8) | (USHORT)c2));

    /* Sun generated STDF data (big endian) */
    return (((USHORT)c1 << 8) | (USHORT)c2);
    }


ULONG   NextULong(FileDesc *filep)
    {
    UCHAR       c1 = NextUChar(filep);
    UCHAR       c2 = NextUChar(filep);
    UCHAR       c3 = NextUChar(filep);
    UCHAR       c4 = NextUChar(filep);

    USHORT      s1 = (((USHORT)c1 << 8) | (USHORT)c2);
    USHORT      s2 = (((USHORT)c3 << 8) | (USHORT)c4);

    /* Linux generated STDF data (little endian) */
    if(current_cpu_type == 2)
     return (SWAPL(((ULONG)s1 << 16) | (ULONG)s2));

    /* Sun generated STDF data (big endian) */
    return(((ULONG)s1 << 16) | (ULONG)s2);
    }

QLONG   NextQLong(FileDesc *filep)
    {
    union /* no endian issue */
        {
        QLONG   qval;
        UCHAR   cval[8];
        } x;

    /* 8-byte double */

    x.cval[0] = NextUChar(filep);
    x.cval[1] = NextUChar(filep);
    x.cval[2] = NextUChar(filep);
    x.cval[3] = NextUChar(filep);
    x.cval[4] = NextUChar(filep);
    x.cval[5] = NextUChar(filep);
    x.cval[6] = NextUChar(filep);
    x.cval[7] = NextUChar(filep);

#if defined(LINUX) || defined (LINUX_TARGET)

    /* Sun generated STDF data on linux (convert to little endian) */
    if(current_cpu_type == 1) {
      QLONG val;
      AP_ISWAPD(val);
      return(val);
    }

    /* Linux generated STDF data on linux (using little endian) */
    return(x.qval);

#else // SUN MACHINE

    /* Linux generated STDF data on Sun (convert to big endian) */
    if(current_cpu_type == 2) {
      QLONG val;
      AP_ISWAPD(val);
      return(val);
    }

    /* Sun generated STDF data on Sun (using big endian) */
    return(x.qval);

#endif
    }

float   NextFloat(FileDesc *filep)
    {
    union /* no endian issue */
        {
        float   fval;
        UCHAR   cval[4];
        } x;

    x.cval[0] = NextUChar(filep);
    x.cval[1] = NextUChar(filep);
    x.cval[2] = NextUChar(filep);
    x.cval[3] = NextUChar(filep);

#if defined(LINUX) || defined (LINUX_TARGET)

    /* Sun generated STDF data on linux (convert to little endian) */
    if(current_cpu_type == 1)
      return(SWAPF(x.fval));      

    /* Linux generated STDF data on linux (using little endian) */
    return(x.fval);

#else // SUN MACHINE

    /* Linux generated STDF data on Sun (convert to big endian) */
    if(current_cpu_type == 2)
      return(SWAPF(x.fval));      

    /* Sun generated STDF data on Sun (using big endian) */
    return(x.fval);

#endif
    }


USHORT    ScanString(FileDesc *filep, UCHAR size, std::ostream &)
    {
    if (size+2 < FieldWidth)
        printf("%*s", FieldWidth-size-2, "");

    printf("\"");

    while (size--)
        {
        char    ch = NextUChar(filep);

        if (isascii(ch) && isprint(ch))
            putchar(ch);
        else
            printf("\\x%02x", ch & 0xff);
        }

    printf("\"\n");
    return 0;
    }

char*    ScanAsciiString(FileDesc *filep, UCHAR size)
    {
    static char array[1024];
    int i = 0;

    while (size--)
        {
        char    ch = NextUChar(filep);
        array[i] = ch;
        i++;
        if (ch == '\0')
            return (&array[0]);
        }
    array[i] = '\0';
    return (&array[0]);
    }

// For reading binary fields (e.g., STDF data type D*n) into char arrays.  Same as
// ScanAsciiString() except it doesn't stop when it encounters a '\0' byte and it
// doesn't terminate the array with a '\0'.
char*    ScanAsciiField(FileDesc *filep, UCHAR size)
    {

    static char array[1024];
    int i = 0;

    while (size--)
    {
        char    ch = NextUChar(filep);
        array[i] = ch;
        i++;
    }
    return (&array[0]);
    }

USHORT    ScanBinary(FileDesc *filep, UCHAR size, std::ostream &)
    {
    if (size == 1)
        ScanUChar(filep, size);
    else
        {
        printf("[ ");

        while (size--)
            printf("0x%02x ", NextUChar(filep));

        printf("]\n");
        }
    return 0;
    }

USHORT    ScanBef(FileDesc *filep, UCHAR, std::ostream &)
    {
    USHORT  byt_cnt;
    USHORT  bit_cnt = NextUShort(filep);

    byt_cnt = ((bit_cnt % 8) ? ((bit_cnt/8)+1) : (bit_cnt/8));

    printf("[ ");
    while (byt_cnt--)
        printf("0x%02x ", NextUChar(filep));

    printf("]\n");
    return 0;
    }

USHORT    ScanChar(FileDesc *filep, UCHAR, std::ostream &)
    {
    char        val = NextUChar(filep);
    printf("%*d (0x%02x)\n", FieldWidth, val, val & 0xff);
    return 0;
    }

USHORT    ScanShort(FileDesc *filep, UCHAR, std::ostream &)
    {
    short       val = NextUShort(filep);

    printf("%*d (0x%04x)\n", FieldWidth, val, val & 0xffff);
    return 0;
    }

USHORT    ScanLong(FileDesc *filep, UCHAR, std::ostream &)
    {
    signed int        val = NextULong(filep);

    printf("%*ld (0x%08lx)\n", FieldWidth, val, val);
    return 0;
    }

USHORT    ScanUChar(FileDesc *filep, UCHAR, std::ostream &)
    {
    UCHAR       val = NextUChar(filep);

    printf("%*u (0x%02x)\n", FieldWidth, val, val);
    return val;
    }

USHORT    ScanNibble(FileDesc *filep, UCHAR, std::ostream &)
    {
    UCHAR rval;
    static UCHAR val = 0;

    if ((call_cnt % 2) == 0)
        {
        rval = ((val = NextUChar(filep)) & 0xF);
        call_cnt++;
        }
    else
        {
        rval = val >> 4;
        call_cnt = 0;
        val = 0;
        }

    printf("%*u (0x%02x)\n", FieldWidth, rval, rval);
    return rval;
    }

USHORT    ScanUShort(FileDesc *filep, UCHAR, std::ostream &)
    {
    USHORT      val = NextUShort(filep);

    printf("%*u (0x%04x)\n", FieldWidth, val, val);
    return val;
    }

USHORT    ScanULong(FileDesc *filep, UCHAR, std::ostream &)
    {
    ULONG       val = NextULong(filep);

    printf("%*lu (0x%08lx)\n", FieldWidth, val, val);
    return 0;
    }

USHORT    ScanQLong(FileDesc *filep, UCHAR, std::ostream &)
    {
    QLONG       val = NextQLong(filep);

    printf("%*llu (0x%16llx)\n", FieldWidth, val, val);
    return 0;
    }

USHORT    ScanFloat(FileDesc *filep, UCHAR, std::ostream &)
    {
    union /* no endian issue */
        {
        float   fval;
        UCHAR   cval[4];
        } x;

    x.cval[0] = NextUChar(filep);
    x.cval[1] = NextUChar(filep);
    x.cval[2] = NextUChar(filep);
    x.cval[3] = NextUChar(filep);

#if defined(LINUX) || defined (LINUX_TARGET)     

      printf("%*g\n", FieldWidth, (current_cpu_type == 1) ? SWAPF(x.fval) : x.fval);

#else // SUN MACHINE (Big Endian)

      printf("%*g\n", FieldWidth, (current_cpu_type == 2) ? SWAPF(x.fval) : x.fval);

#endif

    return 0;
    }

USHORT    ScanDouble(FileDesc *filep, UCHAR, std::ostream &)
    {
    union /* no endian issue */
        {
        double  dval;
        UCHAR   cval[8];
        } x;

    x.cval[0] = NextUChar(filep);
    x.cval[1] = NextUChar(filep);
    x.cval[2] = NextUChar(filep);
    x.cval[3] = NextUChar(filep);
    x.cval[4] = NextUChar(filep);
    x.cval[5] = NextUChar(filep);
    x.cval[6] = NextUChar(filep);
    x.cval[7] = NextUChar(filep);

#if defined(LINUX) || defined (LINUX_TARGET)     

      printf("%*g\n", FieldWidth, (current_cpu_type == 1) ? SWAPD(x.dval) : x.dval);

#else // SUN MACHINE (Big Endian)

      printf("%*g\n", FieldWidth, (current_cpu_type == 2) ? SWAPD(x.dval) : x.dval);

#endif

    return 0;
    }


RecordType      *LookupRecord(UCHAR typ, UCHAR sub)
    {
    RecordType  *recp;

    for (recp = Ver4RecTable;  recp->name;  recp++)
        if (typ == recp->rec_typ && sub == recp->rec_sub)
            return recp;

    return NULL;
    }



#define BITSPERLINE     4
#define LOMASK          ((1LL << BITSPERLINE) - 1LL)



void    ReadBlock(FileDesc *filep, UCHAR *bufp, USHORT len)
    {
    int cnt = read(filep->fd, bufp, len);

    if (cnt == -1)
        Error("Can't read %u bytes at offset 0x%012llx in file %s",
              len, filep->foff, filep->name);

    filep->nextp = bufp;
    filep->len = cnt;
    }


void SaveFieldCount(FieldCount * cfp, const char * field, USHORT cnt, USHORT idx)
    {
    strcpy(cfp[idx].name, field);
    cfp[idx].cnt =  cnt;
    }


USHORT GetFieldCount(FieldCount * cfp, const char * field)
    {
    USHORT ii;

    for (ii = 0; ii < MAX_CNT; ii++)
        if (strcmp(cfp[ii].name, field) == 0)
           return cfp[ii].cnt;
    return(0);
    }

LTX_REC scan_for_LTX_record_type(FileDesc* filep)
{
  int vn, typ, sub;
  UCHAR* ptr;

  ptr = filep->nextp; 
  vn = (int)*ptr;
  if(vn == 1)
    {
      ptr = filep->nextp + 1;
      typ = (int)*ptr;
      if(typ == 15)
        {
          ptr = filep->nextp + 2;
          vn = (int)*ptr;
          if(vn == 1)
            {
              ptr = filep->nextp + 3;
              sub = (int)*ptr;          
              if(sub == 21)
                return(PSR);
              else if(sub == 22)
                return(FSR);
            }
        }
    }

  return(NONE);
}

LTX_REC read_LTX_record_type(FileDesc* filep, int fld_cnt, int* bytes_read)
{
  int v1, v2;

  /* If we have data in the GDR, check if it's an LTX record type */
  if(fld_cnt > 2)
    {      
      v1 = NextUChar(filep);                
      *bytes_read = *bytes_read + 1;
      if(v1 == 1)
        {
          v1 = NextUChar(filep);
          *bytes_read = *bytes_read + 1;
          if(v1 == 15) 
            {
              /* We have an LTX record type! Determine which one... */
              v2 = NextUChar(filep);
              *bytes_read = *bytes_read + 1;
              if(v2 == 1)
                {
                  v2 = NextUChar(filep);
                  *bytes_read = *bytes_read + 1;
                  if(v2 == 21)
                    return(PSR);
                  else if (v2 == 22)
                    return(FSR);
                }
            }
        } 
    }

  /* No LTX records found */
  return(NONE);
}

int next_vn(FileDesc *filep, int* cnt, int dump)
{
  int vn = NextUChar(filep);  
  *cnt = *cnt - 1;

  /* Grab the next valid Data Type Code (vn) and return it     */
  /* while keeping track of the total number of codes checked  */

  while(!vn)
    {
      if(dump)
          printf("%12llx: %-18s %-3s  \n", filep->foff, "PAD_BYTE","B*0");
      vn = NextUChar(filep);  
      *cnt = *cnt - 1;
    }

  return(vn);
}

void fill_LTX_PSR_record(FileDesc *filep, PSR_record_t *pPSR, int fld_cnt, int rlen, int* bytes_read)
{
  int vn, ssize, j, len;
  int cnt = fld_cnt - 2; /* We already scanned LTX_TYP and LTX_SUB */

  pPSR->fld_cnt = fld_cnt;
  pPSR->ltx_typ = 15;
  pPSR->ltx_sub = 21;
  
  /* TEST_NUM  U*4   3 */
  vn = next_vn(filep, &cnt);
  if(vn != 3)
    {
      PSR_error(filep, rlen, bytes_read);
      return;
    }
  pPSR->test_num = NextULong(filep); 
  *bytes_read = *bytes_read + 4;

  /* HEAD_NUM  U*1   1 */
  vn = next_vn(filep, &cnt);
  if(vn != 1)
    {
      PSR_error(filep, rlen, bytes_read);
      return;
    }
  pPSR->head_num = NextUChar(filep); 
  *bytes_read = *bytes_read + 1;

  /* SITE_NUM  U*1   1 */
  vn = next_vn(filep, &cnt);
  if(vn != 1)
    {
      PSR_error(filep, rlen, bytes_read);
      return;
    }
  pPSR->site_num = NextUChar(filep); 
  *bytes_read = *bytes_read + 1;

  /* TEST_FLG  B*n   11 */
  vn = next_vn(filep, &cnt);
  if(vn != 11)
    {
      PSR_error(filep, rlen, bytes_read);
      return;
    }
  len = NextUChar(filep);
  for(j=0 ; j < len ; j++)
    {
      pPSR->test_flg[j] = NextUChar(filep);
      *bytes_read = *bytes_read + 1;
    }

  /* PIN_CNT  U*2  2*/
  vn = next_vn(filep, &cnt);
  if(vn != 2)
    {
      PSR_error(filep, rlen, bytes_read);
      return;
    }
  pPSR->pin_cnt = NextUShort(filep);
  *bytes_read = *bytes_read + 2;

  /* DATA_CNT U*2  2*/
  vn = next_vn(filep, &cnt);
  if(vn != 2)
    {
      PSR_error(filep, rlen, bytes_read);
      return;
    }    
  pPSR->datA_cnt = NextUShort(filep);  
  *bytes_read = *bytes_read + 2;

  /* DATB_CNT U*2  2 */
  vn = next_vn(filep, &cnt);
  if(vn != 2)
    {
      PSR_error(filep, rlen, bytes_read);
      return;
    }
  pPSR->datB_cnt = NextUShort(filep);  
  *bytes_read = *bytes_read + 2;

  /* DATA_A   C*n  10 (optional)*/
  if(pPSR->datA_cnt)
    {
      pPSR->data_a = new char[(pPSR->datA_cnt * MAX_CN_LEN) + 1];
      strcpy(pPSR->data_a, "");
      for(j = 0 ; j < pPSR->datA_cnt ; j++)
        { 
          vn = next_vn(filep, &cnt);
          if(vn != 10)
            {
              PSR_error(filep, rlen, bytes_read);
              return;
            }
          ssize = NextUChar(filep);
          strcat(pPSR->data_a, ScanAsciiString(filep, ssize));
          *bytes_read = *bytes_read + 1 + ssize;
        }
    }

  /* DATA_B   C*n  10 (optional)*/
  if(pPSR->datB_cnt)
    {
      pPSR->data_b = new char[(pPSR->datB_cnt * MAX_CN_LEN) + 1];
      strcpy(pPSR->data_b, "");
      for(j = 0 ; j < pPSR->datB_cnt ; j++)
        { 
          vn = next_vn(filep, &cnt);
          if(vn != 10)
            {
              PSR_error(filep, rlen, bytes_read);
              return;
            }
          ssize = NextUChar(filep);
          strcat(pPSR->data_b, ScanAsciiString(filep, ssize));
          *bytes_read = *bytes_read + 1 + ssize;
        }
    }

  /* PROG_TXT C*n  10 (optional)*/
  if(cnt)
    {
      vn = next_vn(filep, &cnt);
      if(vn != 10)
        {
          PSR_error(filep, rlen, bytes_read);
          return;
        }
      ssize = NextUChar(filep);
      strcpy(pPSR->prog_txt, ScanAsciiString(filep, ssize));
      *bytes_read = *bytes_read + 1 + ssize;
    }

  /* RSLT_TXT C*n  10 (optional)*/
  if(cnt)
    {
      vn = next_vn(filep, &cnt);
      if(vn != 10)
        {
          PSR_error(filep, rlen, bytes_read);
          return;
        }
      ssize = NextUChar(filep);
      strcpy(pPSR->rslt_txt, ScanAsciiString(filep, ssize));
      *bytes_read = *bytes_read + 1 + ssize;
    }
}

void fill_LTX_FSR_record(FileDesc *filep, FSR_record_t *pFSR, int fld_cnt, int rlen, int* bytes_read)
{
  int vn, j, len;
  int cnt = fld_cnt - 2; /* We already scanned LTX_TYP and LTX_SUB */

  fsr_read = 1;
  
  pFSR->fld_cnt = fld_cnt;
  pFSR->ltx_typ = 15;
  pFSR->ltx_sub = 22;

  /* TEST_NUM  U*4   3 */
  vn = next_vn(filep, &cnt);
  if(vn != 3)
    {
      FSR_error(filep, rlen, bytes_read);
      return;
    }
  pFSR->test_num = NextULong(filep); 
  *bytes_read = *bytes_read + 4;

  /* HEAD_NUM  U*1   1 */
  vn = next_vn(filep, &cnt);
  if(vn != 1)
    {
      FSR_error(filep, rlen, bytes_read);
      return;
    }
  pFSR->head_num = NextUChar(filep); 
  *bytes_read = *bytes_read + 1;

  /* SITE_NUM  U*1   1 */
  vn = next_vn(filep, &cnt);
  if(vn != 1)
    {
      FSR_error(filep, rlen, bytes_read);
      return;
    }
  pFSR->site_num = NextUChar(filep); 
  *bytes_read = *bytes_read + 1;

  /* TEST_FLG  B*n   11 */
  vn = next_vn(filep, &cnt);
  if(vn != 11)
    {
      FSR_error(filep, rlen, bytes_read);
      return;
    }
  len = NextUChar(filep);
  for(j=0 ; j < len ; j++)
    {
      pFSR->test_flg[j] = NextUChar(filep);
      *bytes_read = *bytes_read + 1;
    }

  /* SEG_NUM  U*2  2*/
  vn = next_vn(filep, &cnt);
  if(vn != 2)
    {
      FSR_error(filep, rlen, bytes_read);
      return;
    }
  pFSR->seg_num = NextUShort(filep);
  *bytes_read = *bytes_read + 2;

  /* CYCL_CNT  U*4   3 */
  vn = next_vn(filep, &cnt);
  if(vn != 3)
    {
      FSR_error(filep, rlen, bytes_read);
      return;
    }
  pFSR->cycl_cnt = NextULong(filep); 
  *bytes_read = *bytes_read + 4;

  /* INHB_CNT  U*4   3 */
  vn = next_vn(filep, &cnt);
  if(vn != 3)
    {
      FSR_error(filep, rlen, bytes_read);
      return;
    }
  pFSR->inhb_cnt = NextULong(filep); 
  *bytes_read = *bytes_read + 4; 

  /* PIN_OFF  U*2  2*/
  vn = next_vn(filep, &cnt);
  if(vn != 2)
    {
      FSR_error(filep, rlen, bytes_read);
      return;
    }
  pFSR->pin_off = NextUShort(filep);
  *bytes_read = *bytes_read + 2;

  /* PIN_CNT  U*2  2*/
  vn = next_vn(filep, &cnt);
  if(vn != 2)
    {
      FSR_error(filep, rlen, bytes_read);
      return;
    }
  pFSR->pin_cnt = NextUShort(filep);
  *bytes_read = *bytes_read + 2;

  /* NUM_FAIL  U*2  2*/
  vn = next_vn(filep, &cnt);
  if(vn != 2)
    {
      FSR_error(filep, rlen, bytes_read);
      return;
    }
  pFSR->num_fail = NextUShort(filep);
  *bytes_read = *bytes_read + 2;

  /* Initialize remaining fields */
  strcpy(pFSR->seg_name, "");
  strcpy(pFSR->cpm_addr, "");
  strcpy(pFSR->dpm_addr, "");
  strcpy(pFSR->cpm_evoa, "");
  strcpy(pFSR->dpm_evoa, "");
  strcpy(pFSR->prog_txt, "");
  strcpy(pFSR->rslt_txt, "");

  /* SEG_NAME   C*n  10  */
  vn = next_vn(filep, &cnt);
  if(vn != 10)
    {
      FSR_error(filep, rlen, bytes_read);
      return;
    }
  len = NextUChar(filep);
  for(j=0 ; j < len ; j++)
    {
      pFSR->seg_name[j] = NextUChar(filep);
      *bytes_read = *bytes_read + 1;
    }
  pFSR->seg_name[j] = '\0';
  
  /* CPM_ADDR   C*n  10  (optional) */
  if(cnt)
    {
      vn = next_vn(filep, &cnt);
      if(vn != 10)
        {
          FSR_error(filep, rlen, bytes_read);
          return;
        }
      len = NextUChar(filep);
      for(j=0 ; j < len ; j++)
        {
          pFSR->cpm_addr[j] = NextUChar(filep);
          *bytes_read = *bytes_read + 1;
        }
      pFSR->cpm_addr[j] = '\0';
    }

  /* DPM_ADDR   C*n  10  (optional) */
  if(cnt)
    {
      vn = next_vn(filep, &cnt);
      if(vn != 10)
        {
          FSR_error(filep, rlen, bytes_read);
          return;
        }
      len = NextUChar(filep);
      for(j=0 ; j < len ; j++)
        {
          pFSR->dpm_addr[j] = NextUChar(filep);
          *bytes_read = *bytes_read + 1;
        }
      pFSR->dpm_addr[j] = '\0';
    }

  /* CPM_EVOA   C*n  10  (optional) */
  if(cnt)
    {
      vn = next_vn(filep, &cnt);
      if(vn != 10)
        {
          FSR_error(filep, rlen, bytes_read);
          return;
        }
      len = NextUChar(filep);
      for(j=0 ; j < len ; j++)
        {
          pFSR->cpm_evoa[j] = NextUChar(filep);
          *bytes_read = *bytes_read + 1;
        }
      pFSR->cpm_evoa[j] = '\0';
    }

  /* DPM_EVOA   C*n  10  (optional) */
  if(cnt)
    {
      vn = next_vn(filep, &cnt);
      if(vn != 10)
        {
          FSR_error(filep, rlen, bytes_read);
          return;
        }
      len = NextUChar(filep);
      for(j=0 ; j < len ; j++)
        {
          pFSR->dpm_evoa[j] = NextUChar(filep);
          *bytes_read = *bytes_read + 1;
        }
      pFSR->dpm_evoa[j] = '\0';
    }
  
  /* PROG_TXT   C*n  10  (optional) */
  if(cnt)
    {
      vn = next_vn(filep, &cnt);
      if(vn != 10)
        {
          FSR_error(filep, rlen, bytes_read);
          return;
        }
      len = NextUChar(filep);
      for(j=0 ; j < len ; j++)
        {
          pFSR->prog_txt[j] = NextUChar(filep);
          *bytes_read = *bytes_read + 1;
        }
      pFSR->prog_txt[j] = '\0';
    }

  /* RSLT_TXT   C*n  10  (optional) */
  if(cnt)
    {
      vn = next_vn(filep, &cnt);
      if(vn != 10)
        {
          FSR_error(filep, rlen, bytes_read);
          return;
        }
      len = NextUChar(filep);
      for(j=0 ; j < len ; j++)
        {
          pFSR->rslt_txt[j] = NextUChar(filep);
          *bytes_read = *bytes_read + 1;
        }
      pFSR->rslt_txt[j] = '\0';
    }

}

void ScanToNextRecord(FileDesc *filep, int rlen, int *bytes_read)
{
  int bytes_left;

  if(bytes_read != NULL)
    bytes_left = rlen - *bytes_read;
  else
    bytes_left = rlen;

  /* Move past this record data to the next record */   
  for (int i = 0; i < bytes_left ; i++)
    NextUChar(filep);  
}

void PSR_error(FileDesc *filep, int rlen, int *bytes_read)
{
  /* An error occured...Move past this record data to the next record */   
  ScanToNextRecord(filep, rlen, bytes_read);
}

void FSR_error(FileDesc *filep, int rlen, int *bytes_read)
{
  /* An error occured...Move past this record data to the next record */   
  ScanToNextRecord(filep, rlen, bytes_read);
}


/* Checks to see if the record name appears in the record list provided */
bool    CheckRecordList(const char *rec_name, char* rec_list)
{
  if(rec_name && rec_list && strstr(rec_list, rec_name))
    return(true);

  return(false);
}

// ***************************************************************************** 

enum STDFRecType {
    S_NOP,
    S_FAR,
    S_ATR,
    S_MIR,
    S_MRR,
    S_PCR,
    S_HBR,
    S_SBR,
    S_PMR,
    S_PGR,
    S_RDR,
    S_SDR,
    S_WIR,
    S_WRR,
    S_WCR,
    S_PIR,
    S_PRR,
    S_TSR,
    S_PTR,
    S_MPR,
    S_FTR,
    S_BPS,
    S_EPS,
    S_DTR,
    S_PSR,
    S_FSR
};

// ***************************************************************************** 

class STDFNode {
    public:
	STDFNode();
	~STDFNode();
	STDFNode &operator = (const STDFNode &ot);

	STDFRecType GetType() const	{ return Type; }
	int GetSite() const		{ return Site; }
	STDFNode *GetNext()		{ return Next; }
	bool LastNode() const		{ return (Next == NULL) ? true : false; }
        FAR_record_t *get_FAR() 	{ return SetRecord(S_FAR) ? (FAR_record_t *)Rec : NULL; }
        ATR_record_t *get_ATR()  	{ return SetRecord(S_ATR) ? (ATR_record_t *)Rec : NULL; }
        MIR_record_t *get_MIR()  	{ return SetRecord(S_MIR) ? (MIR_record_t *)Rec : NULL; }
        MRR_record_t *get_MRR()  	{ return SetRecord(S_MRR) ? (MRR_record_t *)Rec : NULL; }
        PCR_record_t *get_PCR()  	{ return SetRecord(S_PCR) ? (PCR_record_t *)Rec : NULL; }
        HBR_record_t *get_HBR()  	{ return SetRecord(S_HBR) ? (HBR_record_t *)Rec : NULL; }
        SBR_record_t *get_SBR()  	{ return SetRecord(S_SBR) ? (SBR_record_t *)Rec : NULL; }
        PMR_record_t *get_PMR()  	{ return SetRecord(S_PMR) ? (PMR_record_t *)Rec : NULL; }
        PGR_record_t *get_PGR()  	{ return SetRecord(S_PGR) ? (PGR_record_t *)Rec : NULL; }
        RDR_record_t *get_RDR()  	{ return SetRecord(S_RDR) ? (RDR_record_t *)Rec : NULL; }
        SDR_record_t *get_SDR()  	{ return SetRecord(S_SDR) ? (SDR_record_t *)Rec : NULL; }
        WIR_record_t *get_WIR() 	{ return SetRecord(S_WIR) ? (WIR_record_t *)Rec : NULL; }
        WRR_record_t *get_WRR() 	{ return SetRecord(S_WRR) ? (WRR_record_t *)Rec : NULL; }
        WCR_record_t *get_WCR() 	{ return SetRecord(S_WCR) ? (WCR_record_t *)Rec : NULL; }
        PIR_record_t *get_PIR() 	{ return SetRecord(S_PIR) ? (PIR_record_t *)Rec : NULL; }
        PRR_record_t *get_PRR() 	{ return SetRecord(S_PRR) ? (PRR_record_t *)Rec : NULL; }
        TSR_record_t *get_TSR() 	{ return SetRecord(S_TSR) ? (TSR_record_t *)Rec : NULL; }
        PTR_record_t *get_PTR() 	{ return SetRecord(S_PTR) ? (PTR_record_t *)Rec : NULL; }
        MPR_record_t *get_MPR() 	{ return SetRecord(S_MPR) ? (MPR_record_t *)Rec : NULL; }
        FTR_record_t *get_FTR() 	{ return SetRecord(S_FTR) ? (FTR_record_t *)Rec : NULL; }
        BPS_record_t *get_BPS() 	{ return SetRecord(S_BPS) ? (BPS_record_t *)Rec : NULL; }
        EPS_record_t *get_EPS() 	{ return SetRecord(S_EPS) ? (EPS_record_t *)Rec : NULL; }
        DTR_record_t *get_DTR() 	{ return SetRecord(S_DTR) ? (DTR_record_t *)Rec : NULL; }
        PSR_record_t *get_PSR() 	{ return SetRecord(S_PSR) ? (PSR_record_t *)Rec : NULL; }
        FSR_record_t *get_FSR() 	{ return SetRecord(S_FSR) ? (FSR_record_t *)Rec : NULL; }

	void AddNode(STDFNode *node);
	void SetSite(int site)		{ Site = site; }
	void AllocStat(int size);
	void SetStat(int ii, n1_integer val);
	n1_integer GetStat(int ii) const	{ return ((ii >= 0) && (ii < NumStat)) ? RetStat[ii] : 0; }
	int GetNumStat() const		{ return NumStat; }
	void AllocRslt(int size);
	void SetRslt(int ii, r4_float val);
	r4_float GetRslt(int ii) const	{ return ((ii >= 0) && (ii < NumRslt)) ? RetRslt[ii] : 0.0; }
	int GetNumRslt() const		{ return NumRslt; }
	bool Valid() const		{ return (Rec == NULL) ? false : true; }
    private:
	STDFNode *Next;
	int Site;
	STDFRecType Type;
  	void *Rec;
	int NumStat;
	n1_integer *RetStat;
	int NumRslt;
	r4_float *RetRslt;

	bool SetRecord(STDFRecType type, bool do_create = true);
	STDFNode(const STDFNode &);
	void Zap();
};

STDFNode::
STDFNode() : Next(NULL), Site(-1), Type(S_NOP), Rec(NULL), NumStat(0), RetStat(NULL), NumRslt(0), RetRslt(NULL)
{
}

STDFNode::
~STDFNode()
{
    Zap();
}

void STDFNode::
Zap()
{
    switch(Type) {
    case S_FAR:
	delete ((FAR_record_t *)Rec);
	break;
    case S_ATR:
	delete ((ATR_record_t *)Rec);
	break;
    case S_MIR:
	delete ((MIR_record_t *)Rec);
	break;
    case S_MRR:
	delete ((MRR_record_t *)Rec);
	break;
    case S_PCR:
	delete ((PCR_record_t *)Rec);
	break;
    case S_HBR:
	delete ((HBR_record_t *)Rec);
	break;
    case S_SBR:
	delete ((SBR_record_t *)Rec);
	break;
    case S_PMR:
	delete ((PMR_record_t *)Rec);
	break;
    case S_PGR:
	delete ((PGR_record_t *)Rec);
	break;
    case S_RDR:
	delete ((RDR_record_t *)Rec);
	break;
    case S_SDR:
	delete ((SDR_record_t *)Rec);
	break;
    case S_WIR:
	delete ((WIR_record_t *)Rec);
	break;
    case S_WRR:
	delete ((WRR_record_t *)Rec);
	break;
    case S_WCR:
	delete ((WCR_record_t *)Rec);
	break;
    case S_PIR:
	delete ((PIR_record_t *)Rec);
	break;
    case S_PRR:
	delete ((PRR_record_t *)Rec);
	break;
    case S_TSR:
	delete ((TSR_record_t *)Rec);
	break;
    case S_PTR:
	delete ((PTR_record_t *)Rec);
	break;
    case S_MPR:
	delete ((MPR_record_t *)Rec);
	break;
    case S_FTR:
	delete ((FTR_record_t *)Rec);
	break;
    case S_BPS:
	delete ((BPS_record_t *)Rec);
	break;
    case S_EPS:
	delete ((EPS_record_t *)Rec);
	break;
    case S_DTR:
	delete ((DTR_record_t *)Rec);
	break;
    case S_PSR:
	delete ((PSR_record_t *)Rec);
	break;
    case S_FSR:
	delete ((FSR_record_t *)Rec);
	break;
    case S_NOP:
    default:
	break;
    }
    Rec = NULL;
    Type = S_NOP;
    if (RetStat != NULL) {
	delete[] RetStat;
	RetStat = NULL;
    }
    if (RetRslt != NULL) {
	delete[] RetRslt;
	RetRslt = NULL;
    }
}

STDFNode &STDFNode::
operator = (const STDFNode &ot)
{
    //spr:161388 - Klocwork (CL.SELF-ASSIGN)
    if(this == &ot)
    	return *this;
    Zap();
    if (SetRecord(ot.Type)) {
    	switch(ot.Type) {
	    case S_FAR:
		memcpy(Rec, ot.Rec, sizeof(FAR_record_t));
		break;
	    case S_ATR:
		memcpy(Rec, ot.Rec, sizeof(ATR_record_t));
		break;
	    case S_MIR:
		memcpy(Rec, ot.Rec, sizeof(MIR_record_t));
		break;
	    case S_MRR:
		memcpy(Rec, ot.Rec, sizeof(MRR_record_t));
		break;
	    case S_PCR:
		memcpy(Rec, ot.Rec, sizeof(PCR_record_t));
		break;
	    case S_HBR:
		memcpy(Rec, ot.Rec, sizeof(HBR_record_t));
		break;
	    case S_SBR:
		memcpy(Rec, ot.Rec, sizeof(SBR_record_t));
		break;
	    case S_PMR:
		memcpy(Rec, ot.Rec, sizeof(PMR_record_t));
		break;
	    case S_PGR:
		memcpy(Rec, ot.Rec, sizeof(PGR_record_t));
		break;
	    case S_RDR:
		memcpy(Rec, ot.Rec, sizeof(RDR_record_t));
		break;
	    case S_SDR:
		memcpy(Rec, ot.Rec, sizeof(SDR_record_t));
		break;
	    case S_WIR:
		memcpy(Rec, ot.Rec, sizeof(WIR_record_t));
		break;
	    case S_WRR:
		memcpy(Rec, ot.Rec, sizeof(WRR_record_t));
		break;
	    case S_WCR:
		memcpy(Rec, ot.Rec, sizeof(WCR_record_t));
		break;
	    case S_PIR:
		memcpy(Rec, ot.Rec, sizeof(PIR_record_t));
		break;
	    case S_PRR:
		memcpy(Rec, ot.Rec, sizeof(PRR_record_t));
		break;
	    case S_TSR:
		memcpy(Rec, ot.Rec, sizeof(TSR_record_t));
		break;
	    case S_PTR:
		memcpy(Rec, ot.Rec, sizeof(PTR_record_t));
		break;
	    case S_MPR:
		memcpy(Rec, ot.Rec, sizeof(MPR_record_t));
		break;
	    case S_FTR:
		memcpy(Rec, ot.Rec, sizeof(FTR_record_t));
		break;
	    case S_BPS:
		memcpy(Rec, ot.Rec, sizeof(BPS_record_t));
		break;
	    case S_EPS:
		memcpy(Rec, ot.Rec, sizeof(EPS_record_t));
		break;
	    case S_DTR:
		memcpy(Rec, ot.Rec, sizeof(DTR_record_t));
		break;
	    case S_PSR:
		memcpy(Rec, ot.Rec, sizeof(PSR_record_t));
		break;
	    case S_FSR:
		memcpy(Rec, ot.Rec, sizeof(FSR_record_t));
		break;
	    case S_NOP:
	    default:
		break;
	}
	
	if ((ot.NumStat > 0) && (ot.RetStat != NULL)) {
	    AllocStat(ot.NumStat);
	    for (int ii = 0; ii < NumStat; ii++)
		RetStat[ii] = ot.RetStat[ii];
	}
	if ((ot.NumRslt > 0) && (ot.RetRslt != NULL)) {
	    AllocRslt(ot.NumRslt);
	    for (int ii = 0; ii < NumRslt; ii++)
		RetRslt[ii] = ot.RetRslt[ii];
	}
	Site = ot.Site;
    }
    return *this;
}

void STDFNode::
AddNode(STDFNode *node)
{
    if (Next != NULL)
	node -> AddNode(Next);
    Next = node;
}

bool STDFNode::
SetRecord(STDFRecType type, bool do_create)
{
    if (Type == type)
	return true;
    else if ((Type != S_NOP) || (do_create == false))
	return false;

    switch(type) {
    case S_FAR:
	Rec = new FAR_record_t;
	memset(Rec, char(0), sizeof(FAR_record_t));
	break;
    case S_ATR:
	Rec = new ATR_record_t;
	memset(Rec, char(0), sizeof(ATR_record_t));
	break;
    case S_MIR:
	Rec = new MIR_record_t;
	memset(Rec, char(0), sizeof(MIR_record_t));
	break;
    case S_MRR:
	Rec = new MRR_record_t;
	memset(Rec, char(0), sizeof(MRR_record_t));
	break;
    case S_PCR:
	Rec = new PCR_record_t;
	memset(Rec, char(0), sizeof(PCR_record_t));
	break;
    case S_HBR:
	Rec = new HBR_record_t;
	memset(Rec, char(0), sizeof(HBR_record_t));
	break;
    case S_SBR:
	Rec = new SBR_record_t;
	memset(Rec, char(0), sizeof(SBR_record_t));
	break;
    case S_PMR:
	Rec = new PMR_record_t;
	memset(Rec, char(0), sizeof(PMR_record_t));
	break;
    case S_PGR:
	Rec = new PGR_record_t;
	memset(Rec, char(0), sizeof(PGR_record_t));
	break;
    case S_RDR:
	Rec = new RDR_record_t;
	memset(Rec, char(0), sizeof(RDR_record_t));
	break;
    case S_SDR:
	Rec = new SDR_record_t;
	memset(Rec, char(0), sizeof(SDR_record_t));
	break;
    case S_WIR:
	Rec = new WIR_record_t;
	memset(Rec, char(0), sizeof(WIR_record_t));
	break;
    case S_WRR:
	Rec = new WRR_record_t;
	memset(Rec, char(0), sizeof(WRR_record_t));
	break;
    case S_WCR:
	Rec = new WCR_record_t;
	memset(Rec, char(0), sizeof(WCR_record_t));
	break;
    case S_PIR:
	Rec = new PIR_record_t;
	memset(Rec, char(0), sizeof(PIR_record_t));
	break;
    case S_PRR:
	Rec = new PRR_record_t;
	memset(Rec, char(0), sizeof(PRR_record_t));
	break;
    case S_TSR:
	Rec = new TSR_record_t;
	memset(Rec, char(0), sizeof(TSR_record_t));
	break;
    case S_PTR:
	Rec = new PTR_record_t;
	memset(Rec, char(0), sizeof(PTR_record_t));
	break;
    case S_MPR:
	Rec = new MPR_record_t;
	memset(Rec, char(0), sizeof(MPR_record_t));
	break;
    case S_FTR:
	Rec = new FTR_record_t;
	memset(Rec, char(0), sizeof(FTR_record_t));
	break;
    case S_BPS:
	Rec = new BPS_record_t;
	memset(Rec, char(0), sizeof(BPS_record_t));
	break;
    case S_EPS:
	Rec = new EPS_record_t;
	memset(Rec, char(0), sizeof(EPS_record_t));
	break;
    case S_DTR:
	Rec = new DTR_record_t;
	memset(Rec, char(0), sizeof(DTR_record_t));
	break;
    case S_PSR:
	Rec = new PSR_record_t;
	memset(Rec, char(0), sizeof(PSR_record_t));
	break;
    case S_FSR:
	Rec = new FSR_record_t;
	memset(Rec, char(0), sizeof(FSR_record_t));
	break;
    case S_NOP:
    default:
	return false;
    }
    Type = type;
    return true;
}

void STDFNode::
AllocStat(int size)
{
    if (RetStat != NULL) {
	delete[] RetStat;
	RetStat = NULL;
	NumStat = 0;
    }
    if (size > 0) {
	RetStat = new n1_integer[size];
	memset(RetStat, char(0), size * sizeof(n1_integer));
	NumStat = size;
    }
}

void STDFNode::
SetStat(int ii, n1_integer val)
{
    if ((ii >= 0) && (ii < NumStat))
	RetStat[ii] = val;
}

void STDFNode::
AllocRslt(int size)
{
    if (RetRslt != NULL) {
	delete[] RetRslt;
	RetRslt = NULL;
	NumRslt = 0;
    }
    if (size > 0) {
	RetRslt = new r4_float[size];
	memset(RetRslt, char(0), size * sizeof(r4_float));
	NumRslt = size;
    }
}

void STDFNode::
SetRslt(int ii, r4_float val)
{
    if ((ii >= 0) && (ii < NumRslt))
	RetRslt[ii] = val;
}

static STDFNode LastWIR;
static STDFNode LastWRR;

// ***************************************************************************** 

static STDFNode *Head = NULL;

static STDFNode *AllocNode()
{
    STDFNode *ret = new STDFNode();
    if (Head == NULL)
	Head = ret;
    else {
	STDFNode *node = Head;
	while (node -> GetNext() != NULL)
	    node = node -> GetNext();
	node -> AddNode(ret);
    }
    return ret;
}

static void ClearList()
{
    if (Head != NULL) {
  	STDFNode *node = Head;
	while (node -> GetNext() != NULL) {
	    STDFNode *temp = node;
	    node = node -> GetNext();
	    delete temp;
	}
	Head = NULL;
    }
}

// ***************************************************************************** 

class TSR_list {
    public:
	TSR_list() : Arr(NULL), Junk(), NumIndexes(0), ExecTime(0) 	{ memset(&Junk, char(0), sizeof(Junk)); }
	~TSR_list();
	TSR_list &operator = (const TSR_list &);

	TSR_record_t &GetTSR(int test_num, const char *name, int site, char ttype);
	int NumTSR(int site = 0) const;
	STDFNode *GetArray()			{ return Arr; }
	void IncIndexes()			{ NumIndexes++; }
	ULONG GetNumIndexes() const		{ return NumIndexes; }
	void AddExecTime(ULONG nms)		{ ExecTime += nms; }
	ULONG GetExecTime() const		{ return ExecTime; }
    private:
	STDFNode *Arr;
	TSR_record_t Junk;
	ULONG NumIndexes;
	ULONG ExecTime;

	void Zap();
	TSR_list(const TSR_list &);
};

TSR_list::
~TSR_list()
{
    Zap();
}

void TSR_list::
Zap()
{
    if (Arr != NULL) {
    	STDFNode *node = Arr;
    	while (node != NULL) {
	    STDFNode *temp = node;
	    node = node -> GetNext();
	    delete temp;
	}
	Arr = NULL;
    }
    NumIndexes = 0;
    ExecTime = 0;
}

TSR_list &TSR_list::
operator = (const TSR_list &ot)
{
    Zap();
    STDFNode *node = (STDFNode *)ot.Arr;
    STDFNode *prev_node = NULL;
    while(node != NULL) {
	STDFNode *new_node = new STDFNode();
	*(new_node) = *(node);
	if (Arr == NULL)
	    Arr = new_node;
	else
	    prev_node -> AddNode(new_node);
	prev_node = new_node;
	node = node -> GetNext();
    }
    NumIndexes = ot.NumIndexes;
    ExecTime = ot.ExecTime;
    return *this;
}

TSR_record_t &TSR_list::
GetTSR(int test_num, const char *name, int site, char ttype)
{
    if ((name != NULL) && strlen(name)) {
    	STDFNode *node = Arr;
    	while(node != NULL) {
	    if (node -> GetSite() == site) {
	    	TSR_record_t *rec = node -> get_TSR();
	    	if ((rec -> test_num == test_num) && (strcmp(name, rec -> test_nam) == 0))
		    return *rec;
	    }
	    node = node -> GetNext();
	}
	STDFNode *new_node = new STDFNode();
	TSR_record_t *rec = new_node -> get_TSR();
				/* initialize the parameters */
	new_node -> SetSite(site);
	strcpy(rec -> test_nam, name);
        rec -> rec_typ = 10;
        rec -> rec_sub = 30;
        rec -> head_num = 1;
        rec -> site_num = site;
        rec -> test_num = test_num;
	rec -> alrm_cnt = NOPARTCNT;
	rec -> test_typ = ttype;
	if (ttype == 'F')
	    rec -> opt_flag = TSR_RESERVED_BIT_7 + TSR_RESERVED_BIT_6 + TST_SQRS_INVALID + TST_SUMS_INVALID + 
				TSR_RESERVED_BIT_3 + TEST_TIM_INVALID + TEST_MAX_INVALID + TEST_MIN_INVALID;
	else if ((ttype == 'P') || (ttype == 'M'))
	    rec -> opt_flag = TSR_RESERVED_BIT_7 + TSR_RESERVED_BIT_6 + TSR_RESERVED_BIT_3 + TEST_TIM_INVALID;
        rec -> rec_len = 40 + strlen(rec -> test_nam) + 1 + strlen(rec -> seq_name) + 1 + strlen(rec -> test_lbl) + 1;
				/* install new node in list */
	if (Arr == NULL)
	    Arr = new_node;
	else {
	    node = Arr;
	    while (node -> GetNext() != NULL)
	    	node = node -> GetNext();
	    node -> AddNode(new_node);
	}
	return *rec;
    }
    return Junk;
}

int TSR_list::
NumTSR(int site) const
{
    int ret = 0;
    STDFNode *node = Arr;
    while(node != NULL) {
	if ((site == 0) || (site == node -> GetSite()))
	    ret++;
	node = node -> GetNext();
    }
    return ret;
}

TSR_list TSRList;
TSR_list LastWaferTSRList;

// ***************************************************************************** 

class HBR_list {
    public:
	HBR_list() : Arr(NULL), Junk() 		{ memset(&Junk, char(0), sizeof(Junk)); }
	~HBR_list();

	HBR_list &operator = (const HBR_list &);
	HBR_record_t &GetHBR(int hw_bin, int site, bool stat);
	int NumHBR(int site = 0) const;
	STDFNode *GetArray()		{ return Arr; }
 	void StuffHBR(int hw_bin, HBR_record_t &HBR);	/* combine all sites */
    private:
	STDFNode *Arr;
	HBR_record_t Junk;

	void Zap();
	HBR_list(const HBR_list &);
};

HBR_list::
~HBR_list()
{
    Zap();
}

void HBR_list::
Zap()
{
    if (Arr != NULL) {
    	STDFNode *node = Arr;
    	while (node != NULL) {
	    STDFNode *temp = node;
	    node = node -> GetNext();
	    delete temp;
	}
	Arr = NULL;
    }
}

HBR_list &HBR_list::
operator = (const HBR_list &ot)
{
    Zap();
    STDFNode *node = (STDFNode *)ot.Arr;
    STDFNode *prev_node = NULL;
    while(node != NULL) {
	STDFNode *new_node = new STDFNode();
	*(new_node) = *(node);
	if (Arr == NULL)
	    Arr = new_node;
	else
	    prev_node -> AddNode(new_node);
	prev_node = new_node;
	node = node -> GetNext();
    }
    return *this;
}

HBR_record_t &HBR_list::
GetHBR(int hw_bin, int site, bool stat)
{
    if (hw_bin >= 0) {
    	STDFNode *node = Arr;
    	while(node != NULL) {
	    if (node -> GetSite() == site) {
	    	HBR_record_t *rec = node -> get_HBR();
	    	if (rec -> hbin_num == hw_bin)
		    return *rec;
	    }
	    node = node -> GetNext();
	}
	STDFNode *new_node = new STDFNode();
	HBR_record_t *rec = new_node -> get_HBR();
				/* initialize the parameters */
	new_node -> SetSite(site);
        rec -> rec_typ = 1;
        rec -> rec_sub = 40;
        rec -> head_num = 1;
        rec -> site_num = site;
        rec -> hbin_num = hw_bin;
	rec -> hbin_pf = (stat) ? 'P' : 'F';
	rec -> hbin_cnt = 0;
        rec -> rec_len = 9 + strlen(rec -> hbin_nam) + 1;
				/* install new node in list */
	if (Arr == NULL)
	    Arr = new_node;
	else {
	    node = Arr;
	    while (node -> GetNext() != NULL)
	    	node = node -> GetNext();
	    node -> AddNode(new_node);
	}
	return *rec;
    }
    return Junk;
}

int HBR_list::
NumHBR(int site) const
{
    int ret = 0;
    STDFNode *node = Arr;
    while(node != NULL) {
	if ((site == 0) || (site == node -> GetSite()))
	    ret++;
	node = node -> GetNext();
    }
    return ret;
}

void HBR_list::
StuffHBR(int hw_bin, HBR_record_t &HBR)
{
    HBR.rec_typ = 1;
    HBR.rec_sub = 40;
    HBR.head_num = 255;
    HBR.site_num = 0;
    HBR.hbin_num = hw_bin;
    HBR.hbin_pf = 'F';
    HBR.hbin_cnt = 0;
    strcpy(HBR.hbin_nam, "");
    HBR.rec_len = 9 + strlen(HBR.hbin_nam) + 1;

    STDFNode *node = Arr;
    while(node != NULL) {
	HBR_record_t *rec = node -> get_HBR();
	if (rec -> hbin_num == hw_bin) {
	    HBR.hbin_cnt += rec -> hbin_cnt;
	    HBR.hbin_pf = rec -> hbin_pf;
	}
	node = node -> GetNext();
    }
}

HBR_list HBRList;
HBR_list LastWaferHBRList;

// ***************************************************************************** 

class SBR_list {
    public:
	SBR_list() : Arr(NULL), Junk() 		{ memset(&Junk, char(0), sizeof(Junk)); }
	~SBR_list();

	SBR_list &operator = (const SBR_list &);
	SBR_record_t &GetSBR(int sw_bin, int site, bool stat);
	int NumSBR(int site = 0) const;
	STDFNode *GetArray()		{ return Arr; }
 	void StuffSBR(int hw_bin, SBR_record_t &SBR);	/* combine all sites */
	bool StuffPCR(int site, PCR_record_t &PCR);
    private:
	STDFNode *Arr;
	SBR_record_t Junk;

	void Zap();
	SBR_list(const SBR_list &);
};

SBR_list::
~SBR_list()
{
    Zap();
}

void SBR_list::
Zap()
{
    if (Arr != NULL) {
    	STDFNode *node = Arr;
    	while (node != NULL) {
	    STDFNode *temp = node;
	    node = node -> GetNext();
	    delete temp;
	}
	Arr = NULL;
    }
}

SBR_list &SBR_list::
operator = (const SBR_list &ot)
{
    Zap();
    STDFNode *node = (STDFNode *)ot.Arr;
    STDFNode *prev_node = NULL;
    while(node != NULL) {
	STDFNode *new_node = new STDFNode();
	*(new_node) = *(node);
	if (Arr == NULL)
	    Arr = new_node;
	else
	    prev_node -> AddNode(new_node);
	prev_node = new_node;
	node = node -> GetNext();
    }
    return *this;
}

SBR_record_t &SBR_list::
GetSBR(int sw_bin, int site, bool stat)
{
    if (sw_bin >= 0) {
    	STDFNode *node = Arr;
    	while(node != NULL) {
	    if (node -> GetSite() == site) {
	    	SBR_record_t *rec = node -> get_SBR();
	    	if (rec -> sbin_num == sw_bin)
		    return *rec;
	    }
	    node = node -> GetNext();
	}
	STDFNode *new_node = new STDFNode();
	SBR_record_t *rec = new_node -> get_SBR();
				/* initialize the parameters */
	new_node -> SetSite(site);
        rec -> rec_typ = 1;
        rec -> rec_sub = 50;
        rec -> head_num = 1;
        rec -> site_num = site;
        rec -> sbin_num = sw_bin;
	rec -> sbin_pf = (stat) ? 'P' : 'F';
	rec -> sbin_cnt = 0;
        rec -> rec_len = 9 + strlen(rec -> sbin_nam) + 1;
				/* install new node in list */
	if (Arr == NULL)
	    Arr = new_node;
	else {
	    node = Arr;
	    while (node -> GetNext() != NULL)
	    	node = node -> GetNext();
	    node -> AddNode(new_node);
	}
	return *rec;
    }
    return Junk;
}

int SBR_list::
NumSBR(int site) const
{
    int ret = 0;
    STDFNode *node = Arr;
    while(node != NULL) {
	if ((site == 0) || (site == node -> GetSite()))
	    ret++;
	node = node -> GetNext();
    }
    return ret;
}

void SBR_list::
StuffSBR(int hw_bin, SBR_record_t &SBR)
{
    SBR.rec_typ = 1;
    SBR.rec_sub = 50;
    SBR.head_num = 255;
    SBR.site_num = 0;
    SBR.sbin_num = hw_bin;
    SBR.sbin_pf = 'F';
    SBR.sbin_cnt = 0;
    strcpy(SBR.sbin_nam, "");
    SBR.rec_len = 9 + strlen(SBR.sbin_nam) + 1;

    STDFNode *node = Arr;
    while(node != NULL) {
	SBR_record_t *rec = node -> get_SBR();
	if (rec -> sbin_num == hw_bin) {
	    SBR.sbin_cnt += rec -> sbin_cnt;
	    SBR.sbin_pf = rec -> sbin_pf;
	}
	node = node -> GetNext();
    }
}

bool SBR_list::
StuffPCR(int site, PCR_record_t &PCR)
{
    PCR.rec_typ = 1;
    PCR.rec_sub = 30;
    PCR.head_num = (site == 0) ? 255 : 1;
    PCR.site_num = site;
    PCR.rec_len = 22;
    PCR.rtst_cnt = NOPARTCNT;           // these fields not used
    PCR.abrt_cnt = NOPARTCNT;
    PCR.func_cnt = NOPARTCNT;
    STDFNode *node = Arr;
    int num_exec = 0;
    int num_pass = 0;
    int num_recs = 0;
    while(node != NULL) {
	if ((site == 0) || (node -> GetSite() == site)) {
	    SBR_record_t *SBR = node -> get_SBR();
	    int cnt = SBR -> sbin_cnt;
	    if (cnt > 0) {
		num_exec += cnt;
		if (SBR -> sbin_pf == 'P')
		    num_pass += cnt;
	    }
	    num_recs++;
	}
	node = node -> GetNext();
    }
    PCR.part_cnt = num_exec;
    PCR.good_cnt = num_pass;
    return (num_recs > 0) ? true : false;
}

SBR_list SBRList;
SBR_list LastWaferSBRList;

// ***************************************************************************** 

static bool ProcessList()
{
    if (Head != NULL) {
	int SNMax = -1;
				// look for the sites and largest SN
	int SiteFlags[ev_MaxSite + 1];
	memset(SiteFlags, char(0), sizeof(SiteFlags));
  	int nsites_found = 0;
	STDFNode *node = Head;
	while (node != NULL) {
	    if ((node -> GetType() == S_PIR) && (node -> GetSite() > 0)) {
		SiteFlags[node -> GetSite()] |= 1;
	    }
	    else if ((node -> GetType() == S_PRR) && (node -> GetSite() > 0)) {
		SiteFlags[node -> GetSite()] |= 2;
		if ((SiteFlags[node -> GetSite()] & 3) == 3) {
		    nsites_found++;
		    PRR_record_t *rec = node -> get_PRR();
		    int sn = atoi(rec -> part_id);
		    if (sn > SNMax)
			SNMax = sn;
		    if ((starting_SN < 0) && (sn > 0))
			starting_SN = sn;
		}
	    }
	    node = node -> GetNext();
	}
	if (nsites_found > 0)
	    TSRList.IncIndexes();
				/* process each site */
	for (int site = 1; site <= ev_MaxSite; site++) {
	    if ((SiteFlags[site] & 3) != 3)
		continue;
	    node = Head;
	    while (node != NULL) {
	    	if (node -> GetSite() == site) {
		    switch(node -> GetType()) {
		    case S_FAR: {
			}
			break;
		    case S_ATR: {
			}
			break;
		    case S_MIR: {
			}
			break;
		    case S_MRR: {
			}
			break;
		    case S_PCR: {
			}
			break;
		    case S_HBR: {
			}
			break;
		    case S_SBR: {
			}
			break;
		    case S_PMR: {
			}
			break;
		    case S_PGR: {
			}
			break;
		    case S_RDR: {
			}
			break;
		    case S_SDR: {
			}
			break;
		    case S_WIR: {
			}
			break;
		    case S_WRR: {
			}
			break;
		    case S_WCR: {
			}
			break;
		    case S_PIR: {
			}
			break;
		    case S_PRR: {
					/* process HBR and SBR information */
			    PRR_record_t *PRR = node -> get_PRR();
			    bool stat = (PRR -> part_flg & 0x8) ? false : true;
			    TSRList.AddExecTime(PRR -> test_t);
			    HBR_record_t &HBR = HBRList.GetHBR(PRR -> hard_bin, site, stat);
			    HBR.hbin_cnt++;
			    SBR_record_t &SBR = SBRList.GetSBR(PRR -> soft_bin, site, stat);
			    SBR.sbin_cnt++;
			}
			break;
		    case S_TSR: {
			}
			break;
		    case S_PTR: {
			    PTR_record_t *PTR = node -> get_PTR();
			    TSR_record_t &TSR = TSRList.GetTSR(PTR -> test_num, PTR -> test_txt, site, 'P');
			    if (TSR.rec_sub > 0) {
				bool stat = (PTR -> test_flg & 0x80) ? false : true;
				if (TSR.exec_cnt == 0) {
				    TSR.test_min = PTR -> result;
				    TSR.test_max = PTR -> result;
				}
				else {
				    if (PTR -> result > TSR.test_max)
					TSR.test_max = PTR -> result;
				    if (PTR -> result < TSR.test_min)
					TSR.test_min = PTR -> result;
				}
				TSR.exec_cnt++;
				if (PTR -> test_flg & 0x80)
				    TSR.fail_cnt++;
				TSR.tst_sums += PTR -> result;
				TSR.tst_sqrs += (PTR -> result * PTR -> result);
			    }
			}
			break;
		    case S_MPR: {
			    MPR_record_t *MPR = node -> get_MPR();
			    TSR_record_t &TSR = TSRList.GetTSR(MPR -> test_num, MPR -> test_txt, site, 'M');
			    if (TSR.rec_sub > 0) {
				int num_vals = node -> GetNumRslt();
				for (int ii = 0; ii < num_vals; ii++) {
								/* process min, max values */
				    r4_float val = node -> GetRslt(ii);
				    if (TSR.exec_cnt == 0) {
				    	TSR.test_min = val;
				    	TSR.test_max = val;
				    }
				    else {
				    	if (val > TSR.test_max)
					    TSR.test_max = val;
				    	if (val < TSR.test_min)
					    TSR.test_min = val;
				    }
				    n1_integer stat_flag = node -> GetStat(ii >> 1);
				    int stat_val = (ii & 1) ? (stat_flag >> 4) & 0xF : stat_flag & 0xF;
				    TSR.exec_cnt++;
				    if ((stat_val >= 5) && (stat_val <= 8))
				    	TSR.fail_cnt++;
				    TSR.tst_sums += val;
				    TSR.tst_sqrs += (val * val);
				}
			    }
			}
			break;
		    case S_FTR: {
			    FTR_record_t *FTR = node -> get_FTR();
			    TSR_record_t &TSR = TSRList.GetTSR(FTR -> test_num, FTR -> test_txt, site, 'F');
			    if (TSR.rec_sub > 0) {
				TSR.exec_cnt++;
				if (FTR -> test_flg & 0x80)
				    TSR.fail_cnt++;
			    }
			}
			break;
		    case S_BPS: {
			}
			break;
		    case S_EPS: {
			}
			break;
		    case S_DTR: {
			}
			break;
		    case S_PSR: {
			}
			break;
		    case S_FSR: {
			}
			break;
		    case S_NOP:
		    default:
			break;
		    }
	   	}
	       	node = node -> GetNext();
	    }
	}
	if (SNMax > largest_SN)
	    largest_SN = SNMax;
	content_loaded = false;
	return (nsites_found > 0) ? true : false;
    }
    return false;
}

// ***************************************************************************** 

static void SetLastWafer(off_t offset)
{
    if (content_loaded) {
        ProcessList();
        ClearList();
    }
    LastWaferTSRList = TSRList;
    LastWaferHBRList = HBRList;
    LastWaferSBRList = SBRList;
    LastWaferOffset = offset;
    LastWaferSN = largest_SN;
}

static void RestoreLastWafer()
{
    if (LastWaferOffset > 0) {
    	TSRList = LastWaferTSRList;
    	HBRList = LastWaferHBRList;
    	SBRList = LastWaferSBRList;
    	LastFileOffset = LastWaferOffset;
    	largest_SN = LastWaferSN;
	WaferDieCount = 0;
    }
}

// ***************************************************************************** 

ULONG write_string(int fd, char *str)
{
    if (str != NULL) {
	int len = strlen(str);
	if (len > 0) {
	    char len_char = (len <= 255) ? len : 255;
	    ULONG ret = write(fd, &len_char, 1);
	    ret += write(fd, str, len_char);
	    return ret;
	}
    }
    char len_char = 0;
    write(fd, &len_char, 1);
    return 1;
}

static char swap_Buffer[4096];

char *SS(void *sh)
{
#if defined(LINUX) || defined (LINUX_TARGET)
    if (current_cpu_type == 1) {
	char *sc = (char *)sh;
	swap_Buffer[0] = sc[1];
	swap_Buffer[1] = sc[0];
	return swap_Buffer;
    }
#else
    if (current_cpu_type == 2) {
	char *sc = (char *)sh;
	swap_Buffer[0] = sc[1];
	swap_Buffer[1] = sc[0];
	return swap_Buffer;
    }
#endif
    return (char *)sh;
}

char *SL(void *sh)
{
#if defined(LINUX) || defined (LINUX_TARGET)
    if (current_cpu_type == 1) {
	char *sc = (char *)sh;
	swap_Buffer[0] = sc[3];
	swap_Buffer[1] = sc[2];
	swap_Buffer[2] = sc[1];
	swap_Buffer[3] = sc[0];
	return swap_Buffer;
    }
#else
    if (current_cpu_type == 2) {
	char *sc = (char *)sh;
	swap_Buffer[0] = sc[3];
	swap_Buffer[1] = sc[2];
	swap_Buffer[2] = sc[1];
	swap_Buffer[3] = sc[0];
	return swap_Buffer;
    }
#endif
    return (char *)sh;
}

ULONG write_TSR_rec(int fd, TSR_record_t &TSR)
{
    ULONG ret = write(fd, SS(&TSR.rec_len), sizeof(TSR.rec_len));
    ret += write(fd, &(TSR.rec_typ), sizeof(TSR.rec_typ));
    ret += write(fd, &(TSR.rec_sub), sizeof(TSR.rec_sub));
    ret += write(fd, &(TSR.head_num), sizeof(TSR.head_num));
    ret += write(fd, &(TSR.site_num), sizeof(TSR.site_num));
    ret += write(fd, &(TSR.test_typ), sizeof(TSR.test_typ));
    ret += write(fd, SL(&TSR.test_num), sizeof(TSR.test_num));
    ret += write(fd, SL(&TSR.exec_cnt), sizeof(TSR.exec_cnt));
    ret += write(fd, SL(&TSR.fail_cnt), sizeof(TSR.fail_cnt));
    ret += write(fd, SL(&TSR.alrm_cnt), sizeof(TSR.alrm_cnt));
    ret += write_string(fd, TSR.test_nam);
    ret += write_string(fd, TSR.seq_name);
    ret += write_string(fd, TSR.test_lbl);
    ret += write(fd, &(TSR.opt_flag), sizeof(TSR.opt_flag));
    ret += write(fd, SL(&TSR.test_tim), sizeof(TSR.test_tim));
    ret += write(fd, SL(&TSR.test_min), sizeof(TSR.test_min));
    ret += write(fd, SL(&TSR.test_max), sizeof(TSR.test_max));
    ret += write(fd, SL(&TSR.tst_sums), sizeof(TSR.tst_sums));
    ret += write(fd, SL(&TSR.tst_sqrs), sizeof(TSR.tst_sqrs));
    return ret;
}

ULONG write_HBR_rec(int fd, HBR_record_t &HBR)
{
    ULONG ret = write(fd, SS(&HBR.rec_len), sizeof(HBR.rec_len));
    ret += write(fd, &(HBR.rec_typ), sizeof(HBR.rec_typ));
    ret += write(fd, &(HBR.rec_sub), sizeof(HBR.rec_sub));
    ret += write(fd, &(HBR.head_num), sizeof(HBR.head_num));
    ret += write(fd, &(HBR.site_num), sizeof(HBR.site_num));
    ret += write(fd, &(HBR.hbin_num), sizeof(HBR.hbin_num));
    ret += write(fd, SL(&HBR.hbin_cnt), sizeof(HBR.hbin_cnt));
    ret += write(fd, &(HBR.hbin_pf), sizeof(HBR.hbin_pf));
    ret += write_string(fd, HBR.hbin_nam);
    return ret;
}

ULONG write_SBR_rec(int fd, SBR_record_t &SBR)
{
    ULONG ret = write(fd, SS(&SBR.rec_len), sizeof(SBR.rec_len));
    ret += write(fd, &(SBR.rec_typ), sizeof(SBR.rec_typ));
    ret += write(fd, &(SBR.rec_sub), sizeof(SBR.rec_sub));
    ret += write(fd, &(SBR.head_num), sizeof(SBR.head_num));
    ret += write(fd, &(SBR.site_num), sizeof(SBR.site_num));
    ret += write(fd, &(SBR.sbin_num), sizeof(SBR.sbin_num));
    ret += write(fd, SL(&SBR.sbin_cnt), sizeof(SBR.sbin_cnt));
    ret += write(fd, &(SBR.sbin_pf), sizeof(SBR.sbin_pf));
    ret += write_string(fd, SBR.sbin_nam);
    return ret;
}

ULONG write_PCR_rec(int fd, PCR_record_t &PCR)
{
    ULONG ret = write(fd, SS(&PCR.rec_len), sizeof(PCR.rec_len));
    ret += write(fd, &(PCR.rec_typ), sizeof(PCR.rec_typ));
    ret += write(fd, &(PCR.rec_sub), sizeof(PCR.rec_sub));
    ret += write(fd, &(PCR.head_num), sizeof(PCR.head_num));
    ret += write(fd, &(PCR.site_num), sizeof(PCR.site_num));
    ret += write(fd, SL(&PCR.part_cnt), sizeof(PCR.part_cnt));
    ret += write(fd, SL(&PCR.rtst_cnt), sizeof(PCR.rtst_cnt));
    ret += write(fd, SL(&PCR.abrt_cnt), sizeof(PCR.abrt_cnt));
    ret += write(fd, SL(&PCR.good_cnt), sizeof(PCR.good_cnt));
    ret += write(fd, SL(&PCR.func_cnt), sizeof(PCR.func_cnt));
    return ret;
}

ULONG write_MRR_rec(int fd, MRR_record_t &MRR)
{
    ULONG ret = write(fd, SS(&MRR.rec_len), sizeof(MRR.rec_len));
    ret += write(fd, &(MRR.rec_typ), sizeof(MRR.rec_typ));
    ret += write(fd, &(MRR.rec_sub), sizeof(MRR.rec_sub));
    ret += write(fd, SL(&MRR.finish_t), sizeof(MRR.finish_t));
    ret += write(fd, &(MRR.disp_cod), sizeof(MRR.disp_cod));
    ret += write_string(fd, MRR.usr_desc);
    ret += write_string(fd, MRR.exc_desc);
    return ret;
}

ULONG write_WRR_rec(int fd, WRR_record_t &WRR)
{
    ULONG ret = write(fd, SS(&WRR.rec_len), sizeof(WRR.rec_len));
    ret += write(fd, &(WRR.rec_typ), sizeof(WRR.rec_typ));
    ret += write(fd, &(WRR.rec_sub), sizeof(WRR.rec_sub));
    ret += write(fd, &(WRR.head_num), sizeof(WRR.head_num));
    ret += write(fd, &(WRR.site_grp), sizeof(WRR.site_grp));
    ret += write(fd, SL(&WRR.finish_t), sizeof(WRR.finish_t));
    ret += write(fd, SL(&WRR.part_cnt), sizeof(WRR.part_cnt));
    ret += write(fd, SL(&WRR.rtst_cnt), sizeof(WRR.rtst_cnt));
    ret += write(fd, SL(&WRR.abrt_cnt), sizeof(WRR.abrt_cnt));
    ret += write(fd, SL(&WRR.good_cnt), sizeof(WRR.good_cnt));
    ret += write(fd, SL(&WRR.func_cnt), sizeof(WRR.func_cnt));
    ret += write_string(fd, WRR.wafer_id);
    ret += write_string(fd, WRR.fabwf_id);
    ret += write_string(fd, WRR.frame_id);
    ret += write_string(fd, WRR.mask_id);
    ret += write_string(fd, WRR.usr_desc);
    ret += write_string(fd, WRR.exc_desc);
    return ret;
}

// ***************************************************************************** 

u4_integer convert_time_gmt_to_local(u4_integer gmt)
{
  signed int newtime = gmt; // time in GMT Epoch-Secs
  
  if(getenv("LTX_STDF_GMT_TIME") == NULL) // Don't convert if this is set
    {   
      tm t;
      signed int offset = timezone;
      time_t mytime = time((time_t *)0); // localtime_r in GMT Epoch-secs
      tm* tmp = localtime_r(&mytime, &t); // localtime_r in tm structure (current timezone)
      
      // Take daylight saving time into account and get offset
      // Since the altzone variable is not found on all platforms, we need to calculate 
      // it's value here by flipping the daylight savings time flag and noting the 
      // time difference in the current time.
      time_t now1, now2;
      struct tm local;
      
      if (tmp->tm_isdst == 1) {  //it's daylight savings and it's used so calcuate offset
	  now1 = time(NULL);
	  local = *(localtime_r(&now1, &t));
      
	  /* Force opposite daylight savings time rules and recalculate time */
	  local.tm_isdst = !local.tm_isdst;
	  now2 = mktime(&local);
	  offset = timezone + (now1-now2); /* Apply daylight savings time difference */
      }
      newtime -= offset; // time is now in current timezone Epoch-secs
    }
 
  return(newtime);
}

u4_integer GetTime(bool use_local = true)
{
    u4_integer ret = 0;
    struct timeval value;
    if (gettimeofday(&value, NULL) == 0)
	ret = (u4_integer) value.tv_sec;
    if (use_local)
	return convert_time_gmt_to_local(ret);
    return ret;
}

// ***************************************************************************** 

ULONG GenATR(int fd)
{
    ATR_record_t ATR;
    memset(&ATR, char(0), sizeof(ATR));
    ATR.rec_typ = 0; 
    ATR.rec_sub = 20;
    ATR.mod_tim = GetTime();
    char buff[8192];
    sprintf(buff, "%s %s", ProgName, (InFile != NULL) ? InFile : "");
    strncpy(ATR.cmd_line, buff, 255);
    ATR.rec_len = 4 + strlen(ATR.cmd_line) + 1;
    ULONG ret = write(fd, SS(&ATR.rec_len), sizeof(ATR.rec_len));
    ret += write(fd, &(ATR.rec_typ), sizeof(ATR.rec_typ));
    ret += write(fd, &(ATR.rec_sub), sizeof(ATR.rec_sub));
    ret += write(fd, SL(&ATR.mod_tim), sizeof(ATR.mod_tim));
    ret += write_string(fd, ATR.cmd_line);
    return ret;
}

// ***************************************************************************** 

ULONG GenSummary(int fd)
{
    ULONG ret = 0;
					/* write TSR records by site, sorted by ascending test number */
    int site = 0;
    for (site = 1; site <= ev_MaxSite; site++) {
	int nTSR = TSRList.NumTSR(site);
  	if (nTSR > 0) {
					/* collect the list of nodes for this site */
	    STDFNode **list = new STDFNode *[nTSR];
	    STDFNode *node = TSRList.GetArray();
	    int cnt = 0;
	    while(node != NULL) {
		if (node -> GetSite() == site)
		    list[cnt++] = node;
		node = node -> GetNext();
	    }
					/* sort the list ascending test number */
	    int ii = 0;
	    for (ii = 0; ii < nTSR; ii++) {
		for (int zz = ii + 1; zz < nTSR; zz++) {
		    if (ii != zz) {
			TSR_record_t *TSR1 = list[ii] -> get_TSR();
			TSR_record_t *TSR2 = list[zz] -> get_TSR();
			if (TSR1 -> test_num > TSR2 -> test_num) {
			    STDFNode *temp = list[ii];
			    list[ii] = list[zz];
			    list[zz] = temp;
			}
		    }
		}
	    }
					/* write the list out to the file */
	    for (ii = 0; ii < nTSR; ii++) {
		TSR_record_t *TSR = list[ii] -> get_TSR();
		ret += write_TSR_rec(fd, *TSR);
	    }
	    delete[] list;
	}
    }

    if (NoSumBySite) {
	int *list = new int[HBRList.NumHBR()];
	int lsize = 0;
	STDFNode *node = HBRList.GetArray();
	while(node != NULL) {
	    HBR_record_t *HBR = node -> get_HBR();
	    bool found = false;
	    for (int ii = 0; ii < lsize; ii++) {
		if (HBR -> hbin_num == list[ii]) {
		    found = true;
		    break;
		}
	    }
	    if (found == false)
		list[lsize++] = HBR -> hbin_num;
	    node = node -> GetNext();
	}
	HBR_record_t HBR;
	for (int ii = 0; ii < lsize; ii++) {
	    HBRList.StuffHBR(list[ii], HBR);
	    ret += write_HBR_rec(fd, HBR);
	}
	delete[] list;
    }
    else {
				/* write HBR records by site */
    	for (site = 1; site <= ev_MaxSite; site++) {
	    STDFNode *node = HBRList.GetArray();
	    while(node != NULL) {
	    	if (node -> GetSite() == site) {
		    HBR_record_t *HBR = node -> get_HBR();
		    ret += write_HBR_rec(fd, *HBR);
	    	}
	    	node = node -> GetNext();
	    }
    	}
    }

    if (NoSumBySite) {
	int *list = new int[SBRList.NumSBR()];
	int lsize = 0;
	STDFNode *node = SBRList.GetArray();
	while(node != NULL) {
	    SBR_record_t *SBR = node -> get_SBR();
	    bool found = false;
	    for (int ii = 0; ii < lsize; ii++) {
		if (SBR -> sbin_num == list[ii]) {
		    found = true;
		    break;
		}
	    }
	    if (found == false)
		list[lsize++] = SBR -> sbin_num;
	    node = node -> GetNext();
	}
	SBR_record_t SBR;
	for (int ii = 0; ii < lsize; ii++) {
	    SBRList.StuffSBR(list[ii], SBR);
	    ret += write_SBR_rec(fd, SBR);
	}
	delete[] list;
    }
    else {
				/* write SBR records by site */
    	for (site = 1; site <= ev_MaxSite; site++) {
	    STDFNode *node = SBRList.GetArray();
	    while(node != NULL) {
	    	if (node -> GetSite() == site) {
		    SBR_record_t *SBR = node -> get_SBR();
		    ret += write_SBR_rec(fd, *SBR);
	    	}
	    	node = node -> GetNext();
	    }
	}
    }

    PCR_record_t PCR;
    if (NoSumBySite == false) {
				/* write PCR records by site */
    	for (site = 1; site <= ev_MaxSite; site++) {
	    if (SBRList.StuffPCR(site, PCR))
	    	ret += write_PCR_rec(fd, PCR);
	}
    }
				/* write master PCR record */
    if (SBRList.StuffPCR(0, PCR))
	ret += write_PCR_rec(fd, PCR);
				/* write MRR record */
    MRR_record_t MRR;
    MRR.rec_typ = 1;
    MRR.rec_sub = 20;
    MRR.disp_cod = ' ';
    if (LotDescription != NULL) {
	if (strlen(LotDescription) > sizeof(MRR.usr_desc)) {
	    strncpy(MRR.usr_desc, LotDescription, sizeof(MRR.usr_desc) - 1);
	    MRR.usr_desc[sizeof(MRR.usr_desc) - 1] = '\0';
	}
	else
    	    strcpy(MRR.usr_desc, LotDescription);
    }
    else
    	strcpy(MRR.usr_desc, "");
    strcpy(MRR.exc_desc, "");
    if (UserIndexTime >= 0)
	MRR.finish_t = MIR_StartTime + ((TSRList.GetExecTime() + (TSRList.GetNumIndexes() * UserIndexTime))  / 1000);
    else
    	MRR.finish_t = GetTime();			/* have to use present time */
    MRR.rec_len = 5 + strlen(MRR.usr_desc) + 1 + strlen(MRR.exc_desc) + 1;

    ret += write_MRR_rec(fd, MRR);

    return ret;
}

ULONG GenWaferResults(int fd)
{
    ULONG ret = 0;
    WRR_record_t WRR;
    memset(&WRR, char(0), sizeof(WRR_record_t));
    WRR.rec_typ = 2;
    WRR.rec_sub = 20;
    WRR.head_num = 1;
    WRR.site_grp = 1;
    WRR.part_cnt = 0;
    WRR.rtst_cnt = NOPARTCNT;           // these fields not used
    WRR.abrt_cnt = NOPARTCNT;
    WRR.func_cnt = NOPARTCNT;
    strcpy(WRR.fabwf_id, "");
    strcpy(WRR.frame_id, "");
    strcpy(WRR.mask_id,  "");
    strcpy(WRR.usr_desc,  "");
    if (LastWRR.Valid()) {
	WRR_record_t *rec = LastWRR.get_WRR();
	strcpy(WRR.exc_desc, rec -> exc_desc);
    }
    else
    	strcpy(WRR.usr_desc, "");
    if (LastWIR.Valid()) {
	WIR_record_t *rec = LastWIR.get_WIR();
	strcpy(WRR.wafer_id, rec -> wafer_id);
    }
    else
    	strcpy(WRR.wafer_id, "");
    WRR.finish_t = GetTime();
    PCR_record_t LWPCR;
    LastWaferSBRList.StuffPCR(0, LWPCR);
    PCR_record_t PCR;
    SBRList.StuffPCR(0, PCR);
    WRR.part_cnt = PCR.part_cnt - LWPCR.part_cnt;
    WRR.good_cnt = PCR.good_cnt - LWPCR.good_cnt;
    
    WRR.rec_len = 26 + strlen(WRR.wafer_id) + 1 + strlen(WRR.fabwf_id) + 1 + strlen(WRR.frame_id) + 1
                       + strlen(WRR.mask_id) + 1 + strlen(WRR.usr_desc) + 1 + strlen(WRR.exc_desc) + 1;
    ret += write_WRR_rec(fd, WRR);
    return ret;
}

// ***************************************************************************** 

bool ReadAsciiRec(FileDesc *filep)
{
    UCHAR       buf [0xFFFF];
    bool        IsOk, FailsOnly = false;
    USHORT      ccnt = 0;
    FieldCount  cfields[2] = { "", 0, "", 0 };
    int i, j;

    ReadBlock(filep, buf, 4);

    if ((IsOk = (filep->len == 4)))
        {
        USHORT          rlen = NextUShort(filep);
        UCHAR           typ = NextUChar(filep);
        UCHAR           sub = NextUChar(filep);
        RecordType      *recp = LookupRecord(typ, sub);

//      DEBUG:  Prints record Headers
//      if (recp) printf("STDF %s record\n", recp->name);

        ReadBlock(filep, buf, rlen);

        bool    error = 0;
        USHORT  len = 1, cnt = 0;
        int ssize = 0;

        FieldType   *fieldp = recp->fieldp;
        UCHAR   size = fieldp->datap->size;
        if (fieldp->flag == 2) /* Its an array */
                    len = GetFieldCount(cfields, fieldp->cfield);
        if (fieldp->flag == 1) /* Its a count */
                     SaveFieldCount(cfields, fieldp->name, cnt, ccnt++);

        /* Fill FAR Record */
        if (strcmp(recp->name, "FAR") == 0)
          {
	    STDFNode *node = AllocNode();
            FAR_record_t* FAR = node->get_FAR();
            FAR->cpu_type = NextUChar(filep);
            FAR->stdf_ver = NextUChar(filep);
	    ATRFileOffset = filep -> foff;
          }

        /* Fill ATR Record */
        else if (strcmp(recp->name, "ATR") == 0)
          {
	    STDFNode *node = AllocNode();
            ATR_record_t* ATR = node->get_ATR();
            ATR->mod_tim = NextULong(filep);
            ssize = NextUChar(filep);
            strncpy(ATR->cmd_line, ScanAsciiString(filep, ssize), ssize+1);
          }

        /* fill MIR Record */
        else if (strcmp(recp->name, "MIR") == 0)
          {
	    STDFNode *node = AllocNode();
            MIR_record_t* MIR = node->get_MIR();
            MIR->setup_t = NextULong(filep);
            MIR->start_t = NextULong(filep);
            MIR->stat_num = NextUChar(filep);
            MIR->mode_cod = NextUChar(filep);
            MIR->rtst_cod = NextUChar(filep);
            MIR->prot_cod = NextUChar(filep);
            MIR->burn_tim = NextUShort(filep);
            MIR->cmod_cod = NextUChar(filep);

            /* the first character of a string array contains the size in the STDF spec */
            ssize = NextUChar(filep);
            strncpy(MIR->lot_id, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(MIR->part_typ, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(MIR->node_nam, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(MIR->tstr_typ, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(MIR->job_nam, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(MIR->job_rev, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(MIR->sblot_id, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(MIR->oper_nam, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(MIR->exec_typ, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(MIR->exec_ver, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(MIR->test_cod, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(MIR->tst_temp, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(MIR->user_txt, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(MIR->aux_file, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(MIR->pkg_typ, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(MIR->famly_id, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(MIR->date_cod, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(MIR->facil_id, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(MIR->floor_id, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(MIR->proc_id, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(MIR->oper_frq, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(MIR->spec_nam, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(MIR->spec_ver, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(MIR->flow_id, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(MIR->setup_id, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(MIR->dsgn_rev, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(MIR->eng_id, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(MIR->rom_cod, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(MIR->serl_num, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(MIR->supr_nam, ScanAsciiString(filep, ssize), ssize+1);

	    MIR_StartTime = MIR->start_t;
          }

        /* Fill MRR Record */
        else if (strcmp(recp->name, "MRR") == 0)
          {
	    STDFNode *node = AllocNode();
            MRR_record_t* MRR = node->get_MRR();
            MRR->finish_t = NextULong(filep);
            MRR->disp_cod = NextUChar(filep);
            ssize = NextUChar(filep);
            strncpy(MRR->usr_desc, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(MRR->exc_desc, ScanAsciiString(filep, ssize), ssize+1);
          }

        /* Fill PCR Record */
        else if (strcmp(recp->name, "PCR") == 0)
          {
	    STDFNode *node = AllocNode();
            PCR_record_t* PCR = node->get_PCR();
            PCR->head_num = NextUChar(filep);
            PCR->site_num = NextUChar(filep);
	    node -> SetSite(PCR->site_num);
	    content_loaded = true;
            PCR->part_cnt = NextULong(filep);
            PCR->rtst_cnt = NextULong(filep);
            PCR->abrt_cnt = NextULong(filep);
            PCR->good_cnt = NextULong(filep);
            PCR->func_cnt = NextULong(filep);
          }

        /* Fill HBR Record */
        else if (strcmp(recp->name, "HBR") == 0)
          {
	    STDFNode *node = AllocNode();
            HBR_record_t* HBR = node->get_HBR();
            HBR->head_num = NextUChar(filep);
            HBR->site_num = NextUChar(filep);
	    node -> SetSite(HBR->site_num);
	    content_loaded = true;
            HBR->hbin_num = NextUShort(filep);
            HBR->hbin_cnt = NextULong(filep);
            HBR->hbin_pf = NextUChar(filep);
            ssize = NextUChar(filep);
            strncpy(HBR->hbin_nam, ScanAsciiString(filep, ssize), ssize+1);

            if ((HBR->head_num == 255) && (hw_total_count[0]))
              {
                percent = ((((float)(HBR->hbin_cnt))/((float)hw_total_count[0]))*(100.0));
              }
            else if (hw_total_count[HBR->site_num])
              {
                percent = ((((float)(HBR->hbin_cnt))/((float)hw_total_count[(HBR->site_num)]))*100.0);
              }                           

            percent = -1;
          }

        /* Fill SBR Record */
        else if (strcmp(recp->name, "SBR") == 0)
          {
	    STDFNode *node = AllocNode();
            SBR_record_t* SBR = node->get_SBR();
            SBR->head_num = NextUChar(filep);
            SBR->site_num = NextUChar(filep);
	    node -> SetSite(SBR->site_num);
	    content_loaded = true;
            SBR->sbin_num = NextUShort(filep);
            SBR->sbin_cnt = NextULong(filep);
            SBR->sbin_pf = NextUChar(filep);
            ssize = NextUChar(filep);
            strncpy(SBR->sbin_nam, ScanAsciiString(filep, ssize), ssize+1);

            if ((SBR->head_num == 255) && (sw_total_count[0]))
              {
                percent = ((((float)SBR->sbin_cnt)/((float)sw_total_count[0]))*100.0);
              }
            else if (sw_total_count[SBR->site_num] != 0)
              {
                percent = ((((float)SBR->sbin_cnt)/((float)sw_total_count[SBR->site_num]))*100.0);
              }

            percent = -1;
          }

        /* Fill PMR Record */
        else if (strcmp(recp->name, "PMR") == 0)
          {
	    STDFNode *node = AllocNode();
            PMR_record_t* PMR = node->get_PMR();
            PMR->pmr_indx = NextUShort(filep);
            PMR->chan_typ = NextUShort(filep);
            ssize = NextUChar(filep);
            strncpy(PMR->chan_nam, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(PMR->phy_nam, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(PMR->log_nam, ScanAsciiString(filep, ssize), ssize+1);
            PMR->head_num = NextUChar(filep);
            PMR->site_num = NextUChar(filep);
	    node -> SetSite(PMR->site_num);
	    content_loaded = true;
//            fmtr->PMR_add_pin(PMR->pmr_indx, PMR->phy_nam);
          }

        /* Fill PGR Record */
        else if (strcmp(recp->name, "PGR") == 0)
          {
	    STDFNode *node = AllocNode();
//            fmtr->PGR_clear_pins();
            PGR_record_t* PGR = node->get_PGR();
            PGR->grp_indx = NextUShort(filep);
            ssize = NextUChar(filep);
            strncpy(PGR->grp_nam, ScanAsciiString(filep, ssize), ssize+1);
            PGR->indx_cnt = NextUShort(filep);
            for(i = 0; i < PGR->indx_cnt ; i++)
              {
                PGR->pmr_indx = NextUShort(filep);
//                fmtr->PGR_add_pin(PGR->pmr_indx);
              }

          }

        /* fill RDR Record */
        else if (strcmp(recp->name, "RDR") == 0)
          {
	    STDFNode *node = AllocNode();
            RDR_record_t* RDR = node->get_RDR();
            RDR->num_bins = NextUShort(filep);
             for(i = 0; i < RDR->num_bins ; i++)
              {
                 RDR->rtst_bin = NextUShort(filep);
              }
          }

        /* Fill SDR Record */
        else if (strcmp(recp->name, "SDR") == 0)
          {
	    STDFNode *node = AllocNode();
            SDR_record_t* SDR = node->get_SDR();
            SDR->head_num = NextUChar(filep);
            SDR->site_grp = NextUChar(filep);
            SDR->site_cnt = NextUChar(filep);
            for(i = 0; i<SDR->site_cnt ; i++)
              SDR->site_num[i] = NextUChar(filep);
            ssize = NextUChar(filep);
            strncpy(SDR->hand_typ, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(SDR->hand_id, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(SDR->card_typ, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(SDR->card_id, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(SDR->load_typ, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(SDR->load_id, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(SDR->dib_typ, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(SDR->dib_id, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(SDR->cabl_typ, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(SDR->cabl_id, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(SDR->cont_typ, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(SDR->cont_id, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(SDR->lasr_typ, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(SDR->lasr_id, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(SDR->extr_typ, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(SDR->extr_id, ScanAsciiString(filep, ssize), ssize+1);
          }

        /* Fill WIR Record */
        else if (strcmp(recp->name, "WIR") == 0)
          {
	    STDFNode *node = AllocNode();
            WIR_record_t* WIR = node->get_WIR();
            WIR->head_num = NextUChar(filep);
            WIR->site_grp = NextUChar(filep);
            WIR->start_t = NextULong(filep);
            ssize = NextUChar(filep);
            strncpy(WIR->wafer_id, ScanAsciiString(filep, ssize), ssize+1);
            WaferActive = true;
	    LastWIR = *(node);
          }

        /* Fill WRR Record */
        else if (strcmp(recp->name, "WRR") == 0)
        {
	    STDFNode *node = AllocNode();
          WRR_record_t* WRR = node->get_WRR();
          WRR->head_num = NextUChar(filep);
          WRR->site_grp = NextUChar(filep);
          WRR->finish_t = NextULong(filep);
          WRR->part_cnt = NextULong(filep);
          WRR->rtst_cnt = NextULong(filep);
          WRR->abrt_cnt = NextULong(filep);
          WRR->good_cnt = NextULong(filep);
          WRR->func_cnt = NextULong(filep);
          ssize = NextUChar(filep);
          strncpy(WRR->wafer_id, ScanAsciiString(filep, ssize), ssize+1);
          ssize = NextUChar(filep);
          strncpy(WRR->fabwf_id, ScanAsciiString(filep, ssize), ssize+1);
          ssize = NextUChar(filep);
          strncpy(WRR->frame_id, ScanAsciiString(filep, ssize), ssize+1);
          ssize = NextUChar(filep);
          strncpy(WRR->mask_id, ScanAsciiString(filep, ssize), ssize+1);
          ssize = NextUChar(filep);
          strncpy(WRR->usr_desc, ScanAsciiString(filep, ssize), ssize+1);
          ssize = NextUChar(filep);
          strncpy(WRR->exc_desc, ScanAsciiString(filep, ssize), ssize+1);
          LastFileOffset = filep -> foff;
	  SetLastWafer(filep -> foff);
          WaferDieCount = 0;
          LastWRR = *(node);
        }

        /* Fill WCR Record */
        else if (strcmp(recp->name, "WCR") == 0)
          {
	    STDFNode *node = AllocNode();
            WCR_record_t* WCR = node->get_WCR();
            WCR->wafr_siz = NextULong(filep);
            WCR->die_ht = NextULong(filep);
            WCR->die_wid = NextULong(filep);
            WCR->wf_units = NextUChar(filep);
            WCR->wf_flat = NextUChar(filep);
            WCR->center_x = NextUShort(filep);
            WCR->center_y = NextUShort(filep);
            WCR->pos_x = NextUChar(filep);
            WCR->pos_y = NextUChar(filep);
          }

        /* Fill PIR Record */
        else if (strcmp(recp->name, "PIR") == 0)
          {
	    if (content_loaded) {
	    	ProcessList();
	    	ClearList();
	    }
	    STDFNode *node = AllocNode();
            PIR_record_t* PIR = node->get_PIR();
            PIR->head_num = NextUChar(filep);
            PIR->site_num = NextUChar(filep);
	    node -> SetSite(PIR->site_num);
          }

        /* Fill PRR Record */
        else if (strcmp(recp->name, "PRR") == 0)
          {
	    STDFNode *node = AllocNode();
            PRR_record_t* PRR = node->get_PRR();
            PRR->head_num = NextUChar(filep);
            PRR->site_num = NextUChar(filep);
	    node -> SetSite(PRR->site_num);
            PRR->part_flg = NextUChar(filep);
            PRR->num_test = NextUShort(filep);
            PRR->hard_bin = NextUShort(filep);
            PRR->soft_bin = NextUShort(filep);
            PRR->x_coord = NextUShort(filep);
            PRR->y_coord = NextUShort(filep);
            PRR->test_t = NextULong(filep);
            ssize = NextUChar(filep);
            strncpy(PRR->part_id, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(PRR->part_txt, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(PRR->part_fix, ScanAsciiString(filep, ssize), ssize+1);

            /* Routines for percent processing */
            if ((PRR->hard_bin) <= 32767) {
                hw_total_count[0]++;
                if (PRR->site_num != 0)
                  hw_total_count[PRR->site_num]++;
            }
            if ((PRR->soft_bin) <= 32767) {
                sw_total_count[0]++;
                if (PRR->site_num != 0)
                  sw_total_count[PRR->site_num]++;
            }
	    LastFileOffset = filep -> foff;
	    content_loaded = true;
            WaferDieCount++;
          }

        /* Fill TSR Record */
        else if (strcmp(recp->name, "TSR") == 0)
          {
	    STDFNode *node = AllocNode();
            TSR_record_t* TSR = node->get_TSR();
            TSR->head_num = NextUChar(filep);
            TSR->site_num = NextUChar(filep);
	    node -> SetSite(TSR->site_num);
	    content_loaded = true;
            TSR->test_typ = NextUChar(filep);
            TSR->test_num = NextULong(filep);
            TSR->exec_cnt = NextULong(filep);
            TSR->fail_cnt = NextULong(filep);
            TSR->alrm_cnt = NextULong(filep);
            ssize = NextUChar(filep);
            strncpy(TSR->test_nam, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(TSR->seq_name, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(TSR->test_lbl, ScanAsciiString(filep, ssize), ssize+1);
            TSR->opt_flag = NextUChar(filep);
            TSR->test_tim = NextULong(filep);
            TSR->test_min = NextULong(filep);
            TSR->test_max = NextULong(filep);
            TSR->tst_sums = NextULong(filep);
            TSR->tst_sqrs = NextULong(filep);
          }

        /* Fill PTR Record */
        else if (strcmp(recp->name, "PTR") == 0)
          {
	    STDFNode *node = AllocNode();
            PTR_record_t* PTR = node->get_PTR();
            PTR->test_num = NextULong(filep);
            PTR->head_num = NextUChar(filep);
            PTR->site_num = NextUChar(filep);
	    node -> SetSite(PTR->site_num);
	    content_loaded = true;
            PTR->test_flg = NextUChar(filep);
            PTR->parm_flg = NextUChar(filep);
            PTR->result = NextFloat(filep);
            ssize = NextUChar(filep);
            strncpy(PTR->test_txt, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(PTR->alarm_id, ScanAsciiString(filep, ssize), ssize+1);
            PTR->opt_flag = NextUChar(filep);
            PTR->res_scal = NextUChar(filep);
            PTR->llm_scal = NextUChar(filep);
            PTR->hlm_scal = NextUChar(filep);
            PTR->lo_limit = NextFloat(filep);
            PTR->hi_limit = NextFloat(filep);
            ssize = NextUChar(filep);
            strncpy(PTR->units, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(PTR->c_resfmt, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(PTR->c_llmfmt, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(PTR->c_hlmfmt, ScanAsciiString(filep, ssize), ssize+1);
            PTR->lo_spec = NextFloat(filep);
            PTR->hi_spec = NextFloat(filep);
          }

        /* Fill MPR Record */
        else if (strcmp(recp->name, "MPR") == 0)
          {
	    STDFNode *node = AllocNode();
            MPR_record_t* MPR = node->get_MPR();
            MPR->test_num = NextULong(filep);
            MPR->head_num = NextUChar(filep);
            MPR->site_num = NextUChar(filep);
	    node -> SetSite(MPR->site_num);
	    content_loaded = true;
            MPR->test_flg = NextUChar(filep);
            MPR->parm_flg = NextUChar(filep);
            MPR->rtn_icnt = NextUShort(filep);
            MPR->rslt_cnt = NextUShort(filep);
            j = MPR->rtn_icnt;
            if ((MPR->rtn_icnt % 2) != 0)
              j++;
	    node -> AllocStat(j/2);
            for(i = 0; i<j/2 ; i++)
              {
                MPR->rtn_stat = NextUChar(filep);
		node -> SetStat(i, MPR->rtn_stat);
              }
	    node -> AllocRslt(MPR->rslt_cnt);
            for(i = 0; i<MPR->rslt_cnt ; i++)
              {
                MPR->rtn_rslt = NextFloat(filep);
		node -> SetRslt(i, MPR->rtn_rslt);
              }
            ssize = NextUChar(filep);
            strncpy(MPR->test_txt, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(MPR->alarm_id, ScanAsciiString(filep, ssize), ssize+1);
            MPR->opt_flag = NextUChar(filep);
            MPR->res_scal = NextUChar(filep);
            MPR->llm_scal = NextUChar(filep);
            MPR->hlm_scal = NextUChar(filep);
            MPR->lo_limit = NextFloat(filep);
            MPR->hi_limit = NextFloat(filep);
            MPR->start_in = NextFloat(filep);
            MPR->incr_in = NextFloat(filep);
            for(i = 0; i<MPR->rtn_icnt ; i++)
              {
                MPR->rtn_indx = NextUShort(filep);
					/* don't need to preserve pin index information, just read it. */
              }
            ssize = NextUChar(filep);
            strncpy(MPR->units, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(MPR->units_in, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(MPR->c_resfmt, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(MPR->c_llmfmt, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(MPR->c_hlmfmt, ScanAsciiString(filep, ssize), ssize+1);
            MPR->lo_spec = NextFloat(filep);
            MPR->hi_spec = NextFloat(filep);
          }

        /* Fill FTR Record */
        else if (strcmp(recp->name, "FTR") == 0)
          {
            /* Initialize for nibble data */
            call_cnt = 0;

	    STDFNode *node = AllocNode();
            FTR_record_t* FTR = node->get_FTR();
            FTR->test_num = NextULong(filep);
            FTR->head_num = NextUChar(filep);
            FTR->site_num = NextUChar(filep);
	    node -> SetSite(FTR->site_num);
	    content_loaded = true;
            FTR->test_flg = NextUChar(filep);
            FTR->opt_flag = NextUChar(filep);
            FTR->cycl_cnt = NextULong(filep);
            FTR->rel_vadr = NextULong(filep);
            FTR->rept_cnt = NextULong(filep);
            FTR->num_fail = NextULong(filep);
            FTR->xfail_ad = NextULong(filep);
            FTR->yfail_ad = NextULong(filep);
            FTR->vect_off = NextUShort(filep);
            FTR->rtn_icnt = NextUShort(filep);
            FTR->pgm_icnt = NextUShort(filep);

            memset (FTR->rtn_indx, 0, sizeof(FTR->rtn_indx));
            memset (FTR->rtn_indx, 0, sizeof(FTR->rtn_stat));
            memset (FTR->rtn_indx, 0, sizeof(FTR->pgm_indx));
            memset (FTR->rtn_indx, 0, sizeof(FTR->pgm_stat));

            if(FTR->rtn_icnt)
              {
                for(i = 0; i<FTR->rtn_icnt ; i++)
                  FTR->rtn_indx[i] = NextUShort(filep);

                for(i = 0; i<FTR->rtn_icnt ; i++)
                  FTR->rtn_stat[i] = NextNibble(filep);

              }
            if(FTR->pgm_icnt)
              {
                for(i = 0; i<FTR->pgm_icnt ; i++)
                  FTR->pgm_indx[i] = NextUShort(filep);
                for(i = 0; i<FTR->pgm_icnt; i++)
                  FTR->pgm_stat[i] = NextNibble(filep);
              }

            memset (FTR->fail_pin, 0, sizeof(FTR->fail_pin));
            ssize = NextUShort(filep);
            // for STDF data type D*n (used for fail_pin and spin_map bitfields), the size
            // is in BITS, not bytes, so we need to convert...
            int bytecount = (ssize % 8 == 0) ? ssize / 8 : (ssize / 8) + 1;
            if (bytecount)
                memcpy(FTR->fail_pin, ScanAsciiField(filep, bytecount), bytecount);
            ssize = NextUChar(filep);
            strncpy(FTR->vect_nam, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(FTR->time_set, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(FTR->op_code, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(FTR->test_txt, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(FTR->alarm_id, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(FTR->prog_txt, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(FTR->rslt_txt, ScanAsciiString(filep, ssize), ssize+1);
            FTR->patg_num = NextUChar(filep);

            memset (FTR->spin_map, 0, sizeof(FTR->spin_map));
            ssize = NextUShort(filep);
            bytecount = (ssize % 8 == 0) ? ssize / 8 : (ssize / 8) + 1;
            if (bytecount)
                memcpy(FTR->spin_map, ScanAsciiField(filep, bytecount), bytecount);

            /* Update FSR data if any */
            if(fsr_read)
              {
//                fmtr->update_FSR_data();
                fsr_read = 0;
              }

          }

        /* Fill BPS Record */
        else if (strcmp(recp->name, "BPS") == 0)
          {
	    STDFNode *node = AllocNode();
            BPS_record_t* BPS = node->get_BPS();
            ssize = NextUChar(filep);
            strncpy(BPS->seq_name, ScanAsciiString(filep, ssize), ssize+1);
          }

        /* Fill EPS Record */
        else if (strcmp(recp->name, "EPS") == 0)
          {
	    STDFNode *node = AllocNode();
            EPS_record_t* EPS = node->get_EPS();
            // EPS already full
          }

        /* Fill GDR Record */
        else if (strcmp(recp->name, "GDR") == 0)
          {
	    STDFNode *node = AllocNode();
            LTX_REC type;
            int bytes_read;

            unsigned short fld_cnt = NextUShort(filep);
            bytes_read = 2;

            /* Handle LTX record types here, since they're all GDR's */
            /* We don't do anything with non-LTX GDR's at this time, */
            /* though we support dumps with the -d switch.           */
            type = read_LTX_record_type(filep, fld_cnt, &bytes_read);
            switch(type)
              {
              case PSR: {
		    PSR_record_t *sPSR = node->get_PSR();
                    fill_LTX_PSR_record(filep, sPSR, fld_cnt, rlen, &bytes_read);
		    node -> SetSite(sPSR -> site_num);
		}
                break;                    
              case FSR: {
		    FSR_record_t *sFSR = node->get_FSR();
                    fill_LTX_FSR_record(filep, sFSR, fld_cnt, rlen, &bytes_read);
		    node -> SetSite(sFSR -> site_num);
		}
                break; 
              case NONE:
                break;
              }              
          }

        /* Fill DTR Record */
        else if (strcmp(recp->name, "DTR") == 0)
          {
	    STDFNode *node = AllocNode();
            DTR_record_t* DTR = node->get_DTR();
            ssize = NextUChar(filep);
            strncpy(DTR->text_dat, ScanAsciiString(filep, ssize), ssize+1);
          }

        }
    return IsOk;

}

void ReadFAR(FileDesc *filep)
   {
    UCHAR       buf [0xFFFF];
    bool        IsOk;

    ReadBlock(filep, buf, 6);

    if ((IsOk = (filep->len == 6)))
        {
        USHORT len = NextUShort(filep);
        UCHAR  typ = NextUChar(filep);
        UCHAR  sub = NextUChar(filep);

        UCHAR cpu_type = NextUChar(filep);
        current_cpu_type = cpu_type;

        /* stlist supports Sun and Linux (IBM PC) generated stdf files */
        if((current_cpu_type != 1) && (current_cpu_type != 2))
          {
            close(filep->fd);
            Error("STDF file was created on unknown CPU type! \n          - Expected 1 (Sun) or 2 (IPC PC). Actual: %i\n", \
                  (int)current_cpu_type);
          }

        UCHAR stdf_ver = NextUChar(filep);

        if (stdf_ver < 4)
          old_STDF_file_flag = 1;

        if (typ == 0 && sub == 10 && stdf_ver == 4)
            {
            filep->foff = 0LL;
            lseek(filep->fd, 0LL, SEEK_SET);
            }
        else
            {
            close(filep->fd);
            Error("Not a valid STDFV4 file");
            }
        }
    else
        {
        close(filep->fd);
        Error("Incomplete STDF header record");
        }
   }

void RenameFile(const char *fname)
{
    if ((fname == NULL) || (strlen(fname) < 1))
	return;
    struct stat st;
    for (int ii = 1; ii < 100; ii++) {
	char buff[4096];
	sprintf(buff, "%s.bak.%02d", fname, ii);
	if (stat(buff, &st) < 0) {
	    if (rename(fname, buff) == 0)
		fprintf(stderr, "... renaming %s to %s\n", fname, buff);
	    return;
	}
    }
}

void WriteFile(const char *fname, FileDesc *fdesc, ULONG offset)
{
    if ((fname != NULL) && (fdesc != NULL)) {
	int fd = -1;
	off_t foff = 0;
	RenameFile(fname);
        if ((fd = creat64(fname, 0x1A4)) < 0)		/* octal 644 */
	    Error("Can't open output file %s\n", fname);
	
 	lseek(fdesc -> fd, 0LL, 0);
					// copy the file up to the specified offset
	char buff[1024];
	off_t bytes_left = offset;
	if (ATRFileOffset > 0) {	// need to add audit record
	    int nb = 0;
	    off_t bytes_to_ATR = ATRFileOffset;
	    while(bytes_to_ATR > 1024) {
		nb += read(fdesc -> fd, buff, 1024);
		foff += write(fd, buff, 1024);
		bytes_to_ATR -= 1024;
	    }
	    nb += read(fdesc -> fd, buff, bytes_to_ATR);
	    foff += write(fd, buff, bytes_to_ATR);
	    bytes_left -= nb;
	    foff += GenATR(fd);
	}
	while (bytes_left >= 1024) {
	    int nb = read(fdesc -> fd, buff, 1024);
	    foff += write(fd, buff, 1024);
	    bytes_left -= 1024;
	}
	if (bytes_left > 0) {
	    read(fdesc -> fd, buff, bytes_left);
	    foff += write(fd, buff, bytes_left);
	}
	if (WaferActive && (WaferDieCount > 0)) {
	    foff += GenWaferResults(fd);
	}
        foff += GenSummary(fd);
	close(fd);
        fprintf(stdout, "Created STDFV4 datalog file %s for serial numbers %d through %d\n", 
			fname, starting_SN, largest_SN);
    }
}

void ReadFile(char *name)
{
    FileDesc    fdesc = {NULL, 0, 0LL, NULL, 0};
    bool        skip_record = false;

    if ((fdesc.fd = open64(name, O_RDONLY, 0)) < 0)
        Error("Can't open %s\n", name);

    InFile = name;
    fdesc.name = name;                  /* Save for messages */
    fdesc.foff = 0LL;                    /* Start at beginning of file */

    ReadFAR(&fdesc);                    /* Check STDF version */

    while (ReadAsciiRec(&fdesc));		/* parse the records */
    if (content_loaded) {
    	ProcessList();
    	ClearList();
    }

    if (ResetToLastWafer)
	RestoreLastWafer();

    WriteFile(OutFile, &fdesc, LastFileOffset);

    close(fdesc.fd);
}



/* Parsing routines */

void InitTokens(int argc, char **argv)
{
  g_argc = argc;
  g_argv = argv;  
}

int NumArgs()
{
  return(g_argc);
}

char* CurToken()
{
  return(*g_argv);
}

void NextToken()
{
  g_argc--;
  g_argv++;
}

void DumpHelp()
{
  fprintf(stderr, "Introduction:\n");
  fprintf(stderr, "  The %s program is used to recover an STDF file that was not properly closed.\n", ProgName);
  fprintf(stderr, "  The program will process the data found in the STDF file and generate the records\n");
  fprintf(stderr, "  needed for the summary. If an incomplete program execution is found for a specific\n");
  fprintf(stderr, "  site that set of records will be discarded. A program execution is determined as\n");
  fprintf(stderr, "  complete by finding both a start or test record (PIR) and end of test record (PRR)\n");
  fprintf(stderr, "  for a specific serial number (along with all records between that match the site).\n");
  fprintf(stderr, "  The serial number of the last full program execution found will be output.\n\n");
  fprintf(stderr, "  If the input file name terminates with \"_open\" which is the how a datalog output\n");
  fprintf(stderr, "  file is named before it is closed, the program will use that name with the \"_open\"\n");
  fprintf(stderr, "  removed unless the user specifies an output name using the -output flag. If the input\n");
  fprintf(stderr, "  file name does not terminate with \"_open\" then a user specified output file name\n");
  fprintf(stderr, "  is required.\n\n");
  fprintf(stderr, "  When using wafer map, the program can optionally remove all die back to the previously\n");
  fprintf(stderr, "  complete wafer (-lastwafer flag). The default behavior is to sense if wafer mapping was\n");
  fprintf(stderr, "  used and insert a wafer results record (WRR) representing any die tested since the\n");
  fprintf(stderr, "  previous end of wafer record before adding the summary records.\n\n");
  fprintf(stderr, "  The program will also redo a properly closed STDFV4 binary file. This is provided\n");
  fprintf(stderr, "  so a file generated with summary per site disabled can be updated to have summary\n");
  fprintf(stderr, "  by site information.\n\n");
  fprintf(stderr, "  The program will insert an audit trail record (ATR) directly after the file\n");
  fprintf(stderr, "  attribute record (FAR) indicating the recovery time, the strecover program,\n");
  fprintf(stderr, "  and the name of the input file.\n\n");
  fprintf(stderr, "  Known exceptions (potential missing data after recovery) at this time are:\n");
  fprintf(stderr, "      1) Software bin names will be missing from software bin records (SBR).\n");
  fprintf(stderr, "      2) The user description field will be empty in the master results record (MRR).\n");
  fprintf(stderr, "         unless specified by the user by the -discription flag.\n");
  fprintf(stderr, "      3) The display code field will be empty in the master results record (MRR).\n");
  fprintf(stderr, "      4) The exec discription field will be empty in the master results record (MRR).\n");
  fprintf(stderr, "      5) The master results record (MRR) finish time field by default will represent\n");
  fprintf(stderr, "         the time of the recovery unless the -indextime is specified at which the\n");
  fprintf(stderr, "         finish time will be computed from the master information record (MIR) start\n");
  fprintf(stderr, "         time plus the sum of all end of test record (PRR) test times plus the number\n");
  fprintf(stderr, "         number of computed indexes multiplied by the supplied index time.\n\n");
  fprintf(stderr, "Usage:\n    %s <options> datalog_file\n\n", ProgName);
  fprintf(stderr, "Available options:\n");
  fprintf(stderr, "    -h[elp]         View this help message\n");
  fprintf(stderr, "    -o[utput]       \"<output file name>\"\n");
  fprintf(stderr, "    -n[osumbysite]  Same as disabling Summary by Site\n");
  fprintf(stderr, "    -l[astwafer]    Terminate datalog on previous completed wafer.\n");
  fprintf(stderr, "    -i[ndextime]    integer number of milliseconds\n");
  fprintf(stderr, "    -d[escription]  \"lot description in quotes\"\n\n");
}

/* Parsing Routines */

bool ParseFlags()
{
  /* Help message option */
  if ((strcmp(CurToken(), "-h")==0) || (strcmp(CurToken(), "-help")==0)) {
      DumpHelp();
      exit(0);
  }

  /* Dump only the specified records */
  else if (strncmp(CurToken(), "-o", 2)==0) {
      NextToken();
      if (NumArgs() > 0) {
          OutFile = CurToken();                    
      }
      else
        Error("-o(utput) used without <output file>!");
  }
  else if (strncmp(CurToken(), "-n", 2)==0) {
      NoSumBySite = true;
  }
  else if (strncmp(CurToken(), "-l", 2)==0) {
      ResetToLastWafer = true;
  }
  else if (strncmp(CurToken(), "-d", 2)==0) {
      NextToken();
      if (NumArgs() > 0) {
          LotDescription = CurToken();                    
      }
      else
        Error("-d(escritpion) used without <lot description>!");
  }
  else if (strncmp(CurToken(), "-i", 2)==0) {
      NextToken();
      if ((NumArgs() > 0) && isdigit(CurToken()[0])) {
          UserIndexTime = atoi(CurToken());
      }
      else
        Error("-i(ndextime) used without proper integer representing ms!");
  }

  /* Dump all but the specified records */
  else
      return false; /* Token not recognized */

  return true; /* Valid token found! */
}

static char OutBuffStr[8192];

bool ValidOutput()
{
  if (OutFile == NULL) {
      char *infile = CurToken();
      if (infile != NULL) {
          int len = strlen(infile);
          if ((len > 5) && (infile[len-5] == '_') && (infile[len-4] == 'o') && (infile[len-3] == 'p') && 
			(infile[len-2] == 'e') && (infile[len-1] == 'n')) {
	      strncpy(OutBuffStr, infile, len - 5);
              OutBuffStr[len-5] = '\0';
              OutFile = OutBuffStr;
              return true;
	  }
      }
      return false;
  }
  return true;
}


int main(int argc, char **argv)
{
  /* Initialize global token data*/
  InitTokens(argc, argv);

  /* Grab the name of the program (stlist) */
  if (NumArgs() > 0)
    {
//      ProgName = CurToken();
      NextToken();
    }
  
  /* Parse and handle all optional flags */
  while((NumArgs() > 0) && ParseFlags())
    {
      NextToken();
    }
  
  /* Time to process the files... */
  if (NumArgs() > 0) {
      if (ValidOutput()) {
          ReadFile(CurToken());
      }
      else
	  Error("no output file specified and input is not a .std_open file!");
      return 0;
  }
  
  /* No arguments were passed in or a usage error occured */
  DumpUsage();  

  return(0);
}


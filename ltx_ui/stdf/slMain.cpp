/*
 *  slMain.c  --  STDF file lister
 *
 *  Revision History:
 *  ~~~~~~~~~~~~~~~~~
 *
 *  03-05-28    bji    Added support for "-summary" and for LTX GDR records
 *  00-08-30    bji    Updated to version 2.0 including support for flags and the
 *                     new ascii output default for the STDF Improvements Project
 *  99-10-18    lembo  LTXun07084 - Modified to support MPR & FTR records
 *                      correctly.
 *  96-07-15    lembo  SPR 9025 - Modified to work with STDF V3 files with
 *                      no FAR record as the first record.
 *  96-03-06    lembo  SPR 6231 - Modified to work with STDF version 3 and 4
 *  96-03-05    lembo  SPR 6231 - Modified Scan routines to return a short.
 *                     Need for STDF V4 for returning array lengths.
 *  96-02-13    dpt    SPR 7730 - Fixed all Solaris 2.4 compiler warnings
 *  95-12-11    nonny  spr7730 fixed compiler warnings
 *  95-06-22    nonny   Added #include <stdarg.h> and <fcntl.h>- needed for
 *                      Apollo 6.9 and Sun gcc compilers
 *  18-Jun-91   JCC     Created
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <ctype.h>
#include <sys/file.h>
#include <fcntl.h>
#include <unistd.h>
#include <mtplib/bswap.h>
#include <sys/types.h>

#include <vector>
#include <bitset>
#include <boost/ptr_container/ptr_map.hpp>
#include <boost/optional.hpp>
#include <iostream>
#include <sstream>
#include <iomanip>

#include <STDFv4Reader.h>

#include "slDefs.h"

#define MAX_CNT  20

extern FieldType STR4fields[];

using namespace std;

namespace {
    // check bit6 = 0 & bit7 = 1
    inline bool testFailed(b1_bit_encoded test_flg) { return ((test_flg & 0xc0) == 0x80); }
}

const char *ProgName = "stlist";
const char *ProgVer = "2.4";
int         FieldWidth = 11;
int         call_cnt = 0;
int         hw_total_count[ev_MaxSite+1];
int         sw_total_count[ev_MaxSite+1];
float       percent = -1;
int         old_STDF_file_flag = 0;
int         fsr_read = 0;
UCHAR       current_cpu_type = 1; // default to Sun 

namespace
{
    // global record buffer
    char recBuf[32768];
}

static ascii_STDF_formatter *fmtr = new ascii_STDF_formatter(ProgName, ProgVer);

/* Array and Max Type / SubType variables for Record Type. */
static const int STDF_MAX_TYPE = 60;  /* 50 is GDR and DTR */
static const int STDF_MAX_STYPE = 100; /* 90 is PSR */
static unsigned char RecordTypeArray[STDF_MAX_TYPE][STDF_MAX_STYPE] = {{0}};

/* LTX record types - add new LTX records here and handle them below */
typedef enum { NONE, PSR, FSR } LTX_REC;

typedef enum { DUMP_ASCII, EVX_ASCII } OUTPUT_TYPE;

OUTPUT_TYPE output = EVX_ASCII;
char* records = NULL;
char* filtered = NULL;
char* filter_fails = NULL;

int g_argc;
char** g_argv;

UCHAR   NextUChar(FileDesc *filep);
USHORT  NextUShort(FileDesc *filep);
ULONG   NextULong(FileDesc *filep);
QLONG   NextQLong(FileDesc *filep);
UCHAR   NextNibble(FileDesc *filep);
char*   ScanAsciiString(FileDesc *filep, UCHAR size);
USHORT 	ScanGDRString(FileDesc *filep, UCHAR size);
RecordType *LookupRecord(UCHAR typ, UCHAR sub);
void    HexDump(FileDesc *filep, const char *name);
void    ReadBlock(FileDesc *filep, UCHAR *bufp, USHORT len);
void    SaveFieldCount(FieldCount * cfp, const char * field, USHORT cnt, USHORT idx);
USHORT  GetFieldCount(FieldCount * cfp, const char * field);
BOOL    InitRecordTypeArray();
BOOL    CheckValidRecordType(UCHAR l_typ, UCHAR l_sub);
BOOL    CheckValidAsciiRecord(FileDesc *filep, UCHAR *buf, int buf_size);
BOOL    ReadAsciiRec(FileDesc *filep, BOOL* skip = NULL);
BOOL    ReadRec(FileDesc *filep, BOOL* skip = NULL);
void    ReadFAR(FileDesc *filep);
void    ReadFile(char *name);
BOOL    CheckRecordList(const char *rec_name, char *rec_list);

void DumpUsage();

LTX_REC scan_for_LTX_record_type(FileDesc* filep);
LTX_REC read_LTX_record_type(FileDesc* filep, int fld_cnt, int* bytes_read);

void    dump_GDR_record(FileDesc *filep);
void    fill_LTX_PSR_record(FileDesc *filep, int fld_cnt, int rlen, int* bytes_read);
void    fill_LTX_FSR_record(FileDesc *filep, int fld_cnt, int rlen, int* bytes_read);
void    fill_LTX_generic_record(FileDesc *filep, int fld_cnt, int rlen, int* bytes_read);
void    dump_LTX_PSR_record(FileDesc *filep, int fld_cnt);
void    dump_LTX_FSR_record(FileDesc *filep, int fld_cnt);
void    ScanToNextRecord(FileDesc *filep, int rlen, int *bytes_read = NULL);
void    PSR_error(FileDesc *filep, int rlen, int *bytes_read);
void    FSR_error(FileDesc *filep, int rlen, int *bytes_read);
int     next_vn(FileDesc *filep, int* cnt, int dump=0);
void dump_STR_record(FileDesc * filep);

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
       fprintf(stderr, "Usage:  %s <options> files... (Use stlist -h for details)\n\n", \
               ProgName);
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


USHORT    ScanString(FileDesc *filep, UCHAR size, std::ostream & strm)
    {
    int numBytes;
    if (size+2 < FieldWidth)
    {
        numBytes = snprintf(recBuf, sizeof(recBuf), "%*s", FieldWidth-size-2, "");
        strm.write(recBuf, numBytes);
    }

    strm << "\"";

    while (size--)
    {
        char    ch = NextUChar(filep);

        if (isascii(ch) && isprint(ch))
            strm << ch;
        else
        {
            int intCh = ch;
            numBytes = snprintf(recBuf, sizeof(recBuf), "\\x%02x", intCh & 0xff);
            strm.write(recBuf, numBytes);
        }
    }

    strm << "\"\n";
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


USHORT    ScanGDRString(FileDesc *filep, UCHAR size)
    {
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

// For reading binary fields (e.g., STDF data type D*n) into char arrays.  Same as
// ScanAsciiString() except it doesn't stop when it encounters a '\0' byte and it
// doesn't terminate the array with a '\0'.
char*    ScanAsciiField(FileDesc *filep, unsigned size)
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

USHORT    ScanBinary(FileDesc *filep, UCHAR size, std::ostream & strm)
    {
    if (size == 1)
        ScanUChar(filep, size, strm);
    else
        {
        strm << "[ ";

        while (size--)
        {
            unsigned nextUCharUInt = NextUChar(filep);
            int numBytes = snprintf(recBuf, sizeof(recBuf), "0x%02x ", nextUCharUInt);
            strm.write(recBuf, numBytes);
        }

        strm << "]\n";
        }
    return 0;
    }

USHORT    ScanBef(FileDesc *filep, UCHAR, std::ostream & strm)
    {
    USHORT  byt_cnt;
    USHORT  bit_cnt = NextUShort(filep);

    byt_cnt = ((bit_cnt % 8) ? ((bit_cnt/8)+1) : (bit_cnt/8));

    strm << "[ ";
    while (byt_cnt--)
    {
        unsigned nextUCharUInt = NextUChar(filep);
        int numBytes = snprintf(recBuf, sizeof(recBuf), "0x%02x ", nextUCharUInt);
        strm.write(recBuf, numBytes);
    }

    strm << "]\n";
    return 0;
    }

USHORT    ScanChar(FileDesc *filep, UCHAR, std::ostream & strm)
    {
    unsigned char uval = NextUChar(filep);
    char ival = 0;
    std::memcpy(&ival, &uval, sizeof(ival));

    int numBytes = snprintf(recBuf, sizeof(recBuf), "%*d (0x%02x)\n", FieldWidth, ival, uval);
    strm.write(recBuf, numBytes);
    return 0;
    }

USHORT    ScanShort(FileDesc *filep, UCHAR, std::ostream & strm)
    {
    unsigned short uval = NextUShort(filep);
    short ival = 0;
    std::memcpy(&ival, &uval, sizeof(ival));

    int numBytes = snprintf(recBuf, sizeof(recBuf), "%*d (0x%04x)\n", FieldWidth, ival, uval);
    strm.write(recBuf, numBytes);
    return 0;
    }

USHORT    ScanLong(FileDesc *filep, UCHAR, std::ostream & strm)
    {
    // We need a bit-by-bit copy from unsigned to signed here
    // so we keep the sign bits, etc.
    unsigned uval = NextULong(filep);
    int ival = 0;
    std::memcpy(&ival, &uval, sizeof(ival));

    int numBytes = snprintf(recBuf, sizeof(recBuf), "%*d (0x%08x)\n", FieldWidth, ival, uval);
    strm.write(recBuf, numBytes);
    return 0;
    }

USHORT    ScanUChar(FileDesc *filep, UCHAR, std::ostream & strm)
    {
    UCHAR       val = NextUChar(filep);
    unsigned uintVal = val;

    int numBytes = snprintf(recBuf, sizeof(recBuf), "%*u (0x%02x)\n", FieldWidth, uintVal, uintVal);
    strm.write(recBuf, numBytes);
    return val;
    }

USHORT    ScanNibble(FileDesc *filep, UCHAR, std::ostream & strm)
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

    unsigned rvalUint = rval;
    int numBytes = snprintf(recBuf, sizeof(recBuf), "%*u (0x%02x)\n", FieldWidth, rvalUint, rvalUint);
    strm.write(recBuf, numBytes);
    return rval;
    }

USHORT    ScanUShort(FileDesc *filep, UCHAR, std::ostream & strm)
    {
    unsigned      val = NextUShort(filep);

    int numBytes = snprintf(recBuf, sizeof(recBuf), "%*u (0x%04x)\n", FieldWidth, val, val);
    strm.write(recBuf, numBytes);
    return val;
    }

USHORT    ScanULong(FileDesc *filep, UCHAR, std::ostream & strm)
    {
    ULONG       val = NextULong(filep);

    int numBytes = snprintf(recBuf, sizeof(recBuf), "%*u (0x%08x)\n", FieldWidth, val, val);
    strm.write(recBuf, numBytes);
    return 0;
    }

USHORT    ScanQLong(FileDesc *filep, UCHAR, std::ostream & strm)
    {
    QLONG       val = NextQLong(filep);

    int numBytes = snprintf(recBuf, sizeof(recBuf), "%*llu (0x%16llx)\n", FieldWidth, val, val);
    strm.write(recBuf, numBytes);
    return 0;
    }

USHORT    ScanFloat(FileDesc *filep, UCHAR, std::ostream & strm)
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

      int numBytes = snprintf(recBuf, sizeof(recBuf), "%*g\n", FieldWidth, (current_cpu_type == 1) ? SWAPF(x.fval) : x.fval);
      strm.write(recBuf, numBytes);

#else // SUN MACHINE (Big Endian)

      int numBytes = snprintf(recBuf, sizeof(recBuf), "%*g\n", FieldWidth, (current_cpu_type == 2) ? SWAPF(x.fval) : x.fval);
      strm.write(recBuf, numBytes);

#endif

    return 0;
    }

USHORT    ScanDouble(FileDesc *filep, UCHAR, std::ostream & strm)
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

      int numBytes = snprintf(recBuf, sizeof(recBuf), "%*g\n", FieldWidth, (current_cpu_type == 1) ? SWAPD(x.dval) : x.dval);
      strm.write(recBuf, numBytes);

#else // SUN MACHINE (Big Endian)

      int numBytes = snprintf(recBuf, sizeof(recBuf), "%*g\n", FieldWidth, (current_cpu_type == 2) ? SWAPD(x.dval) : x.dval);
      strm.write(recBuf, numBytes);

#endif

    return 0;
    }


RecordType      *LookupRecord(UCHAR typ, UCHAR sub)
    {
    RecordType  *recp;

    for (recp = LookUpTable;  recp->name;  recp++)
        if (typ == recp->rec_typ && sub == recp->rec_sub)
            return recp;

    return NULL;
    }

STDF_REC_TYPE  NameToType(const char* record_name)
{
  RecordType  *recp;
  
  for (recp = LookUpTable;  recp->name;  recp++)
    if (strcmp(recp->name, record_name) == 0)
      return(recp->typ);

  return(MAX_STDF_REC);
}


#define BITSPERLINE     4
#define LOMASK          ((1LL << BITSPERLINE) - 1LL)

void    HexDump(FileDesc *filep, const char *name)
    {
    printf("%s", name);

    if (filep->len)
        {
        if (filep->foff & LOMASK)
            printf("\n%12llx:%*s", filep->foff & ~LOMASK, 3*(int)(filep->foff & LOMASK), "");

        while (filep->len)
            {
            if (!(filep->foff & LOMASK))
                printf("\n%12llx:", filep->foff);

            printf(" %02x", NextUChar(filep));
            }
        }

    putchar('\n');
    }


void    ReadBlock(FileDesc *filep, UCHAR *bufp, USHORT len)
    {
    // Keep foff in sync. Can get out of sync due to
    // optimized records not being looked at
    filep->foff = lseek(filep->fd, 0, SEEK_CUR);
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

void dump_GDR_record(FileDesc *filep)
{
  const char*   data    = "GEN_DATA";
  int     fld_cnt = 0;
  int     vn;
  int     ssize;
  LTX_REC type;  

  /* Get the field count from current GDR record */
  fld_cnt = NextUShort(filep);


  /* Check for LTX GDR Record Types, handle these special so that */
  /* we can print out actual field names.                         */
  type = scan_for_LTX_record_type(filep);
  switch(type)
    {
    case PSR:
      dump_LTX_PSR_record(filep, fld_cnt);
      return;                    
    case FSR:
      dump_LTX_FSR_record(filep, fld_cnt);
      return; 
    case NONE:
      break;
    }       
  
  /* Check the type of the data and dump results */
  for(int g=0 ; g < fld_cnt ; g++)
    {
      vn = NextUChar(filep);
      switch(vn)
        {
        case 0:
          printf("%12llx: %-18s %-3s  \n", filep->foff, data, "B*0");
          break;
        case 1:
          printf("%12llx: %-18s %-3s ", filep->foff, data,"U*1");
          ScanUChar(filep, 1);
          break;
        case 2:
          printf("%12llx: %-18s %-3s  ", filep->foff, data,"U*2");
          ScanUShort(filep, 2);
          break;
        case 3:
          printf("%12llx: %-18s %-3s ", filep->foff, data,"U*4");
          ScanULong(filep, 4);
          break;
        case 4:
          printf("%12llx: %-18s %-3s  ", filep->foff, data,"I*1"); 
          ScanChar(filep, 1);
          break;
        case 5:
          printf("%12llx: %-18s %-3s  ", filep->foff, data,"I*2");
          ScanShort(filep, 2);
          break;
        case 6:
          printf("%12llx: %-18s %-3s  ", filep->foff, data,"I*4");
          ScanLong(filep, 4);
          break;
        case 7:
          printf("%12llx: %-18s %-3s  ", filep->foff, data,"R*4"); 
          ScanFloat(filep, 4);
          break;
        case 8:
          printf("%12llx: %-18s %-3s  ", filep->foff, data,"R*8");
          ScanDouble(filep, 8);
          break;
        case 10:
          printf("%12llx: %-18s %-3s     ", filep->foff, data,"C*n");
          ssize = NextUChar(filep);
          ScanString(filep, ssize);
          break;
        case 11:
          printf("%12llx: %-18s %-3s     ", filep->foff, data,"B*n");
          ssize = NextUChar(filep);
          ScanBinary(filep, ssize);
          break;
        case 12:
          printf("%12llx: %-18s %-3s     ", filep->foff, data,"D*n");
          ScanBef(filep, 0);
          break;
        case 13:
          printf("%12llx: %-18s %-3s  ", filep->foff, data,"N*1");
          ScanNibble(filep, 1);
          break;
        }
    }    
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
  off_t current_foff = filep->foff;
  int current_bytes = *bytes_read;
  USHORT current_len = filep->len;
  UCHAR *current_nextp = filep->nextp;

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
      // If we're here then we read some of the buffer and we need to restore back 
      // so the generic reader can handle it.
      *bytes_read = current_bytes;
      filep->foff = current_foff;
      filep->len = current_len;
      filep->nextp = current_nextp;  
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

void fill_LTX_PSR_record(FileDesc *filep, int fld_cnt, int rlen, int* bytes_read)
{
  int vn, ssize, j, len;
  int cnt = fld_cnt - 2; /* We already scanned LTX_TYP and LTX_SUB */

  PSR_record_t* pPSR = fmtr->get_PSR();
  fmtr->clear_PSR_record();
  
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

void fill_LTX_FSR_record(FileDesc *filep, int fld_cnt, int rlen, int* bytes_read)
{
  int vn, j, len;
  int cnt = fld_cnt - 2; /* We already scanned LTX_TYP and LTX_SUB */

  FSR_record_t* pFSR = fmtr->add_FSR_record();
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

void fill_LTX_generic_record(FileDesc *filep, int fld_cnt, int rlen, int*)
{
  UCHAR*  ptr;
  const char*   data    = "GEN_DATA";
  int     vn;
  int     ssize;

  printf("\n");

  /* Check for LTX GDR Record Types, handle these special so that */
  /* we can print out actual field names.                         */
  /* Check the type of the data and dump results */
  for(int g=0; g < fld_cnt; g++)
    {
      vn = NextUChar(filep);

      switch(vn)
        {
        case 0:
          printf("  %-9s %-5s\n", data, "B*0");
          break;
        case 1:
	    printf("  %-9s %-5s  ", data, "U*1");
          ScanUChar(filep, 1);
          break;
        case 2:
          printf("  %-9s %-5s  ", data, "U*2");
          ScanUShort(filep, 2);
          break;
        case 3:
          printf("  %-9s %-5s  ", data, "U*4");
          ScanULong(filep, 4);
          break;
        case 4:
          printf("  %-9s %-5s  ", data, "I*1"); 
          ScanChar(filep, 1);
          break;
        case 5:
          printf("  %-9s %-5s  ", data, "I*2");
          ScanShort(filep, 2);
          break;
        case 6:
          printf("  %-9s %-5s  ", data, "I*4");
          ScanLong(filep, 4);
          break;
        case 7:
          printf("  %-9s %-5s  ", data, "R*4"); 
          ScanFloat(filep, 4);
          break;
        case 8:
          printf("  %-9s %-5s  ", data, "R*8");
          ScanDouble(filep, 8);
          break;
        case 10:
          printf("  %-9s %-5s  ", data, "C*n");
          ssize = NextUChar(filep);
          ScanGDRString(filep, ssize);
          break;
        case 11:
          printf("  %-9s %-5s  ", data, "B*n");
          ssize = NextUChar(filep);
	  ScanBinary(filep, ssize);
          break;
        case 12:
          printf("  %-9s %-5s  ", data, "D*n");
          ScanBef(filep, 0);
          break;
        case 13:
          printf("  %-9s %-5s  ", data, "N*1");
	  ScanNibble(filep, 1);
	  break;
        }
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
  fmtr->clear_PSR_record();
}

void FSR_error(FileDesc *filep, int rlen, int *bytes_read)
{
  /* An error occured...Move past this record data to the next record */   
  ScanToNextRecord(filep, rlen, bytes_read);
  fmtr->clear_last_FSR_record();
}

void dump_error(const char* rec, int exp, int act)
{
  printf(" -- ERROR : %s record is not in the expected format!\n", rec);
  printf("            Expected data type: %i Actual: %i\n\n", exp, act);
}

void dump_LTX_PSR_record(FileDesc *filep, int fld_cnt)
{
  int vn, cnt, ssize, j; 
  int data_cnt = 0;
  int datb_cnt = 0;

  cnt = fld_cnt;

  printf("    ----- LTX PSR record data --\n");

  vn = next_vn(filep, &cnt, 1);
  if(vn != 1)
    {
      dump_error("PSR", 1, vn);
      return;
    }
  printf("%12llx: %-18s %-3s ", filep->foff, "LTX_TYP","U*1");
  ScanUChar(filep, 1);

  vn = next_vn(filep, &cnt, 1);
  if(vn != 1)
    {
      dump_error("PSR", 1, vn);
      return;
    }
  printf("%12llx: %-18s %-3s ", filep->foff, "LTX_SUB","U*1");
  ScanUChar(filep, 1);

  vn = next_vn(filep, &cnt, 1);
  if(vn != 3)
    {
      dump_error("PSR", 1, vn);
      return;
    }
  printf("%12llx: %-18s %-3s ", filep->foff, "TEST_NUM","U*4");
  ScanULong(filep, 4);

  vn = next_vn(filep, &cnt, 1);
  if(vn != 1)
    {
      dump_error("PSR", 1, vn);
      return;
    }
  printf("%12llx: %-18s %-3s ", filep->foff, "HEAD_NUM","U*1");
  ScanUChar(filep, 1);

  vn = next_vn(filep, &cnt, 1);
  if(vn != 1)
    {
      dump_error("PSR", 1, vn);
      return;
    }
  printf("%12llx: %-18s %-3s ", filep->foff, "SITE_NUM","U*1");
  ScanUChar(filep, 1);

  vn = next_vn(filep, &cnt, 1);
  if(vn != 11)
    {
      dump_error("PSR", 11, vn);
      return;
    }
  printf("%12llx: %-18s %-3s     ", filep->foff, "TEST_FLG","B*n");
  ssize = NextUChar(filep);
  ScanBinary(filep, ssize);

  vn = next_vn(filep, &cnt, 1);
  if(vn != 2)
    {
      dump_error("PSR", 2, vn);
      return;
    }
  printf("%12llx: %-18s %-3s  ", filep->foff, "PIN_CNT","U*2");
  ScanUShort(filep, 2);

  vn = next_vn(filep, &cnt, 1);
  if(vn != 2)
    {
      dump_error("PSR", 2, vn);
      return;
    }
  printf("%12llx: %-18s %-3s  ", filep->foff, "DATA_CNT","U*2");
  data_cnt = NextUShort(filep);
  printf("%*u (0x%04x)\n", FieldWidth, data_cnt, data_cnt);

  vn = next_vn(filep, &cnt, 1);
  if(vn != 2)
    {
      dump_error("PSR", 2, vn);
      return;
    }
  printf("%12llx: %-18s %-3s  ", filep->foff, "DATB_CNT","U*2");
  datb_cnt = NextUShort(filep);
  printf("%*u (0x%04x)\n", FieldWidth, datb_cnt, datb_cnt);

  for(j=0 ; j < data_cnt ; j++)
    {
      vn = next_vn(filep, &cnt, 1);
      if(vn != 10)
        {
          dump_error("PSR", 10, vn);
          return;
        }
      printf("%12llx: %-18s %-3s     ", filep->foff, "DATA_A","C*n");
      ssize = NextUChar(filep);
      ScanString(filep, ssize);
    }
  
    for(j=0 ; j < datb_cnt ; j++)
    {
      vn = next_vn(filep, &cnt, 1);
      if(vn != 10)
        {
          dump_error("PSR", 10, vn);
          return;
        }
      printf("%12llx: %-18s %-3s     ", filep->foff, "DATA_B","C*n");
      ssize = NextUChar(filep);
      ScanString(filep, ssize);
    }

    if(cnt)
      {
        vn = next_vn(filep, &cnt, 1);
        if(vn != 10)
          {
            dump_error("PSR", 10, vn);
            return;
          }
        printf("%12llx: %-18s %-3s     ", filep->foff, "PROG_TXT","C*n");
        ssize = NextUChar(filep);
        ScanString(filep, ssize);        
      }

    if(cnt)
      {
        vn = next_vn(filep, &cnt, 1);
        if(vn != 10)
          {
            dump_error("PSR", 10, vn);
            return;
          }
        printf("%12llx: %-18s %-3s     ", filep->foff, "RSLT_TXT","C*n");
        ssize = NextUChar(filep);
        ScanString(filep, ssize);        
      }

}

void dump_LTX_FSR_record(FileDesc *filep, int fld_cnt)
{
  int vn, cnt, ssize;

  cnt = fld_cnt;

  printf("    ----- LTX FSR record data --\n");

  vn = next_vn(filep, &cnt, 1);
  if(vn != 1)
    {
      dump_error("FSR", 1, vn);
      return;
    }
  printf("%12llx: %-18s %-3s ", filep->foff, "LTX_TYP","U*1");
  ScanUChar(filep, 1);

  vn = next_vn(filep, &cnt, 1);
  if(vn != 1)
    {
      dump_error("FSR", 1, vn);
      return;
    }
  printf("%12llx: %-18s %-3s ", filep->foff, "LTX_SUB","U*1");
  ScanUChar(filep, 1);

  vn = next_vn(filep, &cnt, 1);
  if(vn != 3)
    {
      dump_error("FSR", 1, vn);
      return;
    }
  printf("%12llx: %-18s %-3s ", filep->foff, "TEST_NUM","U*4");
  ScanULong(filep, 4);

  vn = next_vn(filep, &cnt, 1);
  if(vn != 1)
    {
      dump_error("FSR", 1, vn);
      return;
    }
  printf("%12llx: %-18s %-3s ", filep->foff, "HEAD_NUM","U*1");
  ScanUChar(filep, 1);

  vn = next_vn(filep, &cnt, 1);
  if(vn != 1)
    {
      dump_error("FSR", 1, vn);
      return;
    }
  printf("%12llx: %-18s %-3s ", filep->foff, "SITE_NUM","U*1");
  ScanUChar(filep, 1);

  vn = next_vn(filep, &cnt, 1);
  if(vn != 11)
    {
      dump_error("FSR", 11, vn);
      return;
    }
  printf("%12llx: %-18s %-3s     ", filep->foff, "TEST_FLG","B*n");
  ssize = NextUChar(filep);
  ScanBinary(filep, ssize);

  vn = next_vn(filep, &cnt, 1);
  if(vn != 2)
    {
      dump_error("FSR", 2, vn);
      return;
    }
  printf("%12llx: %-18s %-3s  ", filep->foff, "SEG_NUM","U*2");
  ScanShort(filep, 2);

  vn = next_vn(filep, &cnt, 1);
  if(vn != 3)
    {
      dump_error("FSR", 1, vn);
      return;
    }
  printf("%12llx: %-18s %-3s ", filep->foff, "CYCL_CNT","U*4");
  ScanULong(filep, 4);

  vn = next_vn(filep, &cnt, 1);
  if(vn != 3)
    {
      dump_error("FSR", 1, vn);
      return;
    }
  printf("%12llx: %-18s %-3s ", filep->foff, "INHB_CNT","U*4");
  ScanULong(filep, 4);

  vn = next_vn(filep, &cnt, 1);
  if(vn != 2)
    {
      dump_error("FSR", 2, vn);
      return;
    }
  printf("%12llx: %-18s %-3s  ", filep->foff, "PIN_OFF","U*2");
  ScanShort(filep, 2);

  vn = next_vn(filep, &cnt, 1);
  if(vn != 2)
    {
      dump_error("FSR", 2, vn);
      return;
    }
  printf("%12llx: %-18s %-3s  ", filep->foff, "PIN_CNT","U*2");
  ScanShort(filep, 2);

  vn = next_vn(filep, &cnt, 1);
  if(vn != 2)
    {
      dump_error("FSR", 2, vn);
      return;
    }
  printf("%12llx: %-18s %-3s  ", filep->foff, "NUM_FAIL","U*2");
  ScanShort(filep, 2);

  vn = next_vn(filep, &cnt, 1);
  if(vn != 10)
    {
      dump_error("PSR", 10, vn);
      return;
    }
  printf("%12llx: %-18s %-3s     ", filep->foff, "SEG_NAME","C*n");
  ssize = NextUChar(filep);
  ScanString(filep, ssize);

  if(cnt)
    {
      vn = next_vn(filep, &cnt, 1);
      if(vn != 10)
        {
          dump_error("PSR", 10, vn);
          return;
        }
      printf("%12llx: %-18s %-3s     ", filep->foff, "CPM_ADDR","C*n");
      ssize = NextUChar(filep);
      ScanString(filep, ssize);      
    }

  if(cnt)
    {
      vn = next_vn(filep, &cnt, 1);
      if(vn != 10)
        {
          dump_error("PSR", 10, vn);
          return;
        }
      printf("%12llx: %-18s %-3s     ", filep->foff, "DPM_ADDR","C*n");
      ssize = NextUChar(filep);
      ScanString(filep, ssize);      
    }

  if(cnt)
    {
      vn = next_vn(filep, &cnt, 1);
      if(vn != 10)
        {
          dump_error("PSR", 10, vn);
          return;
        }
      printf("%12llx: %-18s %-3s     ", filep->foff, "CPM_EVOA","C*n");
      ssize = NextUChar(filep);
      ScanString(filep, ssize);      
    }

  if(cnt)
    {
      vn = next_vn(filep, &cnt, 1);
      if(vn != 10)
        {
          dump_error("PSR", 10, vn);
          return;
        }
      printf("%12llx: %-18s %-3s     ", filep->foff, "DPM_EVOA","C*n");
      ssize = NextUChar(filep);
      ScanString(filep, ssize);      
    }

  if(cnt)
    {
      vn = next_vn(filep, &cnt, 1);
      if(vn != 10)
        {
          dump_error("PSR", 10, vn);
          return;
        }
      printf("%12llx: %-18s %-3s     ", filep->foff, "PROG_TXT","C*n");
      ssize = NextUChar(filep);
      ScanString(filep, ssize);      
    }

  if(cnt)
    {
      vn = next_vn(filep, &cnt, 1);
      if(vn != 10)
        {
          dump_error("PSR", 10, vn);
          return;
        }
      printf("%12llx: %-18s %-3s     ", filep->foff, "RSLT_TXT","C*n");
      ssize = NextUChar(filep);
      ScanString(filep, ssize);      
    }
  
}

/* Checks to see if the record name appears in the record list provided */
BOOL    CheckRecordList(const char *rec_name, char* rec_list)
{
  if(rec_name && rec_list && strstr(rec_list, rec_name))
    return(TRUE);

  return(FALSE);
}

/* Initialize RecordTypeArray */
BOOL    InitRecordTypeArray()
{
    BOOL isValid = TRUE;
    for (int ii=0; ii<STDF_MAX_TYPE; ii++)
	for (int jj=0; jj<STDF_MAX_STYPE; jj++)
	    RecordTypeArray[ii][jj] = 0;

    RecordTypeArray[0][10] = 1; /* FAR */
    RecordTypeArray[0][20] = 1; /* ATR */
    RecordTypeArray[0][30] = 1; /* VUR */
    RecordTypeArray[1][10] = 1; /* MIR */
    RecordTypeArray[1][20] = 1; /* MRR */
    RecordTypeArray[1][30] = 1; /* PCR */
    RecordTypeArray[1][40] = 1; /* HDR */
    RecordTypeArray[1][50] = 1; /* SBR */
    RecordTypeArray[1][60] = 1; /* PMR */
    RecordTypeArray[1][62] = 1; /* PGR */
    RecordTypeArray[1][63] = 1; /* PLR */
    RecordTypeArray[1][70] = 1; /* RDR */    
    RecordTypeArray[1][80] = 1; /* SDR */    
    RecordTypeArray[1][90] = 1; /* PSR */    
    RecordTypeArray[2][10] = 1; /* WIR */    
    RecordTypeArray[2][20] = 1; /* WRR */    
    RecordTypeArray[2][30] = 1; /* WCR */    
    RecordTypeArray[5][10] = 1; /* PIR */    
    RecordTypeArray[5][20] = 1; /* PRR */    
    RecordTypeArray[10][30] = 1; /* TSR */    
    RecordTypeArray[15][10] = 1; /* PTR */    
    RecordTypeArray[15][15] = 1; /* MPR */    
    RecordTypeArray[15][20] = 1; /* FTR */    
    RecordTypeArray[15][30] = 1; /* STR */    
    RecordTypeArray[20][10] = 1; /* BPS */    
    RecordTypeArray[20][20] = 1; /* EPS */    
    RecordTypeArray[50][10] = 1; /* GDR */    
    RecordTypeArray[50][30] = 1; /* DTR */    

    return isValid;
}

/* Checks to see if the record has valid len, type, sub type */
BOOL    CheckValidRecordType(UCHAR l_typ, UCHAR l_sub)
{
    static BOOL record_array_valid = FALSE;    
    if (record_array_valid == FALSE) {
	record_array_valid = InitRecordTypeArray();
    }
    BOOL isValid = FALSE;
    if ((l_typ >= STDF_MAX_TYPE) || (l_sub >= STDF_MAX_STYPE))
	return isValid;
    
    isValid = (BOOL)RecordTypeArray[l_typ][l_sub];
    return isValid;
}

/* Checks to see if the record has valid len, type, sub type */
BOOL    CheckValidAsciiRecord(FileDesc *filep, UCHAR *buf, int buf_size)
{
    /* Record Headers are 4bytes. */
    const int hdrSize = 4;
    BOOL isValid = FALSE;

    if (buf_size != hdrSize) return isValid;
    if ((isValid = (filep->len == 0))) return isValid; /* EOF */
       
    isValid = CheckValidRecordType(buf[2],buf[3]);
    if (isValid == FALSE) return isValid;

    /* check if the next record is valid.  seek back to this record when done. */
    off_t current_foff = filep->foff;
    UCHAR c1 = buf[0];
    UCHAR c2 = buf[1];
    USHORT rec_len = 0;
    /* Linux generated STDF data (little endian) */
    if(current_cpu_type == 2)
	rec_len = (SWAPS(((USHORT)c1 << 8) | (USHORT)c2));
    else
    /* Sun generated STDF data (big endian) */
	rec_len = (((USHORT)c1 << 8) | (USHORT)c2);

    UCHAR nextBuff[hdrSize];
    off_t currentPos = lseek(filep->fd, 0, SEEK_CUR);
    lseek (filep->fd, currentPos+rec_len, SEEK_SET);
    int cnt = read (filep->fd, nextBuff, hdrSize);
    if (cnt == 0) { /* EOF */
	isValid = TRUE;
    }
    else {	
	isValid = CheckValidRecordType(nextBuff[2],nextBuff[3]);
    }

    /* seek back to original location. */
    lseek (filep->fd, currentPos, SEEK_SET);
    return isValid;
}

// Class to hold copies of the first PTR/FTR/MPR records from the file
template<class T, class UNIQUE = void>
class FirstRecordMap
{
public:
    typedef unsigned int _u4;
    typedef boost::ptr_map<_u4,T> map_type;
    typedef boost::optional<T*> opt_type;

    opt_type first(_u4 num)
    {
        typename map_type::iterator lb = _first_rec.lower_bound(num);

        if(lb != _first_rec.end() && !(_first_rec.key_comp()(num, lb->first)))
            return opt_type(lb->second);

        return opt_type();
    }

    void setFirst(const T & ot)
    {
        _u4 num = ot.test_num;
        _first_rec.insert(num, new T(ot));
    }

    static FirstRecordMap & instance()
    {
        static FirstRecordMap * _instance = new FirstRecordMap();
        return *_instance;
    }

    void reset()
    {
        _first_rec.clear();
    }

private:

    FirstRecordMap() : _first_rec()
    {
    }

    map_type _first_rec;
};

typedef FirstRecordMap<PTR_record_t> PTR_FRO;
typedef FirstRecordMap<FTR_record_t> FTR_FRO;
typedef FirstRecordMap<MPR_record_t> MPR_FRO;

typedef PTR_FRO::opt_type PTR_OPT_T;
typedef FTR_FRO::opt_type FTR_OPT_T;
typedef MPR_FRO::opt_type MPR_OPT_T;

typedef std::vector<unsigned short> JXU2_VEC_T;
struct JXU2_STRUCT
{
    unsigned int test_num;
    JXU2_VEC_T vec;
};

typedef FirstRecordMap<JXU2_STRUCT, MPR_record_t> MPR_JXU2_FRO;
typedef MPR_JXU2_FRO::opt_type MPR_JXU2_OPT_T;

template<size_t N>
void OptimizeStringHelper(char (&output)[N], const char * input, FileDesc *filep, bool optimize)
{
    int ssize = NextUChar(filep);
    strncpy(output, ScanAsciiString(filep, ssize), ssize+1);

    if (input && (optimize || ssize == 0))
        strncpy(output,input,N);
}

static std::string FormatScan(int reg, int bit)
{
    std::string ret;
    if (reg > 0) {
        std::stringstream strm;
        strm << reg << ":" << bit;
        ret = strm.str().c_str();
    }
    return ret;
}

static std::string FormatIndex(int index)
{
    std::stringstream strm;
    strm << "[" << index << "]";
    return strm.str().c_str();
}

bool FormatRecord(int cpu_type, const std::stringstream &record_data, std::stringstream &output, unsigned int &flags)
{
    bool status = false;
    std::stringstream _strm;
    LTXC::STDFv4::Writer _wr(_strm);
    LTXC::STDFv4::FAR_struct far;
    far.CPU_TYPE = cpu_type;
    far.STDF_VER = 4;
    _wr.Write(far);
    _wr.FlushStream();
    LTXC::STDFv4::Reader _rd;
    _rd.OpenStream(_strm);
    const std::string &st = record_data.str();
    int len = st.size();
    if (len > 0)
        _strm.write(st.c_str(), len);
    _strm.flush();
    LTXC::STDFv4::Reader::record_ptr_type rec_ptr = _rd.NextRecord();
    switch(rec_ptr -> Type()) {
    case LTXC::STDFv4::Record::VUR: {
            LTXC::STDFv4::VUR_struct &vur = rec_ptr->Get<LTXC::STDFv4::VUR_struct>();
            for (int ii = 0; ii < vur.UPD_CNT; ii++)
                output << "Using " << vur.UPD_NAM[ii] << std::endl;
            status = true;
        }
        break;
    case LTXC::STDFv4::Record::PSR: {
            // The PSR does not have an ASCII display
            status = true;
        }
        break;
    case LTXC::STDFv4::Record::STR: {
            LTXC::STDFv4::STR_struct &str = rec_ptr->Get<LTXC::STDFv4::STR_struct>();
            if ((flags & 1) == 0) {
                output << "  Test_No.  P/F  Site  Count       Pin Name              Exp  Pat Index  ScanVec:Bit     Test_Description" << std::endl;
                output << "  --------  ---  ----  ----------  --------------------  ---  ---------  --------------  --------------------------------------------------" << std::endl;
                flags |= 1;
            }
            bool pass = (str.TEST_FLG & 0x80) ? false : true;
            int site = str.SITE_NUM;
            if (pass) {
                output << "  " << std::setw(8) << std::right << str.TEST_NUM << "   P   ";
                output << std::setw(4) << std::right << site << "  ";
                output << std::setw(10) << std::right << str.CYC_CNT << "  ";
                output << std::setw(20) << std::right << " " << "  ";
                output << " " << " " << "   ";
                output << std::setw(9) << std::right << " " << "  ";
                output << std::setw(14) << std::left << FormatScan(-1, -1) << "  ";
                output << std::left << str.TEST_TXT << std::endl;
            }
            else {
                int nrecs = str.PMR_CNT;
                for (int ii = 0; ii < nrecs; ii++) {
                    if (ii == 0)
                        output << "  " << std::setw(8) << std::right << str.TEST_NUM << "   F   ";
                    else
                        output << "  " << std::setw(8) << std::right << FormatIndex(ii) << "   F   ";
                    output << std::setw(4) << std::right << site << "  ";
                    if (ii < str.CYCO_CNT)
                        output << std::setw(10) << std::right << str.CYC_OFST[ii] << "  ";
                    else
                        output << std::setw(10) << std::right << " " << "  ";
                    std::string pin_name = fmtr->PMR_get_pin(str.PMR_INDX[ii]);
                    if (!pin_name.empty())
                        output << std::setw(20) << std::right << pin_name << "  ";
                    else
                        output << std::setw(20) << std::right << " " << "  ";
                    if (ii < str.EXP_CNT)
                        output << " " << str.EXP_DATA[ii] << "   ";
                    else
                        output << " " << " " << "   ";
                    if (ii < str.PAT_CNT)
                        output << std::setw(9) << std::right << str.PAT_NUM[ii] << "  ";
                    else
                        output << std::setw(9) << std::right << " " << "  ";
                    if ((ii < str.CHN_CNT) && (ii < str.BPOS_CNT))
                        output << std::setw(14) << std::left << FormatScan(str.CHN_NUM[ii], str.BIT_POS[ii]) << "  ";
                    else
                        output << std::setw(14) << std::left << FormatScan(-1, -1) << "  ";
                    if (ii == 0)
                        output << std::left << str.TEST_TXT;
                    output << std::endl;
                }
            }
            status = true;
        }
        break;
    default:
        break;
    }
    return status;
}

#define CHECK_BIT(var,pos) ((var) & (1<<(pos)))
#define OPT_FIELD(rec, name,func) rec->name = (remLen == 0 && hasFirst) ? (*first)->name : func(filep);
#define OPT_FIELD_SETBOOL(rec, name, func, test) test = (remLen == 0 && hasFirst); rec->name = test ? (*first)->name : func(filep);
#define OPT_FIELD_OFLAG(rec, name, func, isopt) { bool useFirst = hasFirst && (isopt || remLen == 0); rec->name = func(filep); if (useFirst) rec->name = (*first)->name; }
#define OPT_STRING(rec,name) OptimizeStringHelper(rec->name,(remLen == 0 && hasFirst) ? (*first)->name : NULL, filep, (remLen == 0 && hasFirst));

BOOL    ReadAsciiRec(FileDesc *filep, BOOL* skip)
    {
    static unsigned int format_flags = 0;
    UCHAR       sbuf [4];
    UCHAR       buf [0xFFFF];
    BOOL        IsOk, FailsOnly = FALSE;
    USHORT      ccnt = 0;
    FieldCount  cfields[MAX_CNT] = { "", 0, "", 0 };
    int i, j;

    int read_sz = 4;
    ReadBlock(filep, buf, read_sz);
    BOOL valid_rec = CheckValidAsciiRecord(filep, buf, read_sz);
    if (valid_rec == FALSE) {
	fprintf(stderr,"stdf file is corrupted in this record or the next record.\n");
	fprintf(stderr, "Offset into stdf file = 0x%012llX ", filep->foff);
	for (int ii=0; ii<4; ii++) {
	    fprintf(stderr, "0x%02X ", buf[ii]);
	}	
	fprintf(stderr, "\n");
	return FALSE;  // Done reding records.
    }

    if ((IsOk = (filep->len == 4)))
        {
        for (int zz = 0; zz < 4; zz++)		// copy this information for formatters that are in USTDF
          sbuf[zz] = buf[zz];
        USHORT          rlen = NextUShort(filep);
        UCHAR           typ = NextUChar(filep);
        UCHAR           sub = NextUChar(filep);
        RecordType      *recp = LookupRecord(typ, sub);

//      DEBUG:  Prints record Headers
//      if (recp) printf("STDF %s record\n", recp->name);

        /* Check the list of records (if provided) and skip any non-requested records */
        if((records && recp && skip && !CheckRecordList(recp->name, records)) ||
           ((filtered && recp && skip && CheckRecordList(recp->name, filtered))))
          {
            STDF_REC_TYPE record_type = NameToType(recp->name);

            if(record_type != MAX_STDF_REC)
              {
                fmtr->set_enabled(record_type, FALSE);
                *skip = TRUE;
              }
          }

        /* Check the list of fails only records to see if this record applies */
        if(filter_fails && recp && skip && CheckRecordList(recp->name, filter_fails))
          {
            FailsOnly = TRUE;
          }
            
        ReadBlock(filep, buf, rlen);

        BOOL    error = 0;
        USHORT  len = 1, cnt = 0;
        int ssize = 0;

        FieldType   *fieldp = recp->fieldp;
        UCHAR   size = fieldp->datap ? fieldp->datap->size : 0;
        if (fieldp->flag == 2) /* Its an array */
                    len = GetFieldCount(cfields, fieldp->cfield);
        if (fieldp->flag == 1) /* Its a count */
                     SaveFieldCount(cfields, fieldp->name, cnt, ccnt++);

        /* Fill FAR Record */
        if (strcmp(recp->name, "FAR") == 0)
          {
            FAR_record_t* FAR = fmtr->get_FAR();
            FAR->cpu_type = NextUChar(filep);
            FAR->stdf_ver = NextUChar(filep);
            if (fmtr->get_enabled(FAR_REC))
              fmtr->write_FAR_record(cout);
          }

        /* Fill ATR Record */
        else if (strcmp(recp->name, "ATR") == 0)
          {
            ATR_record_t* ATR = fmtr->get_ATR();
            ATR->mod_tim = NextULong(filep);
            ssize = NextUChar(filep);
            strncpy(ATR->cmd_line, ScanAsciiString(filep, ssize), ssize+1);
          }

        /* fill MIR Record */
        else if (strcmp(recp->name, "MIR") == 0)
          {
            MIR_record_t* MIR = fmtr->get_MIR();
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
            if (fmtr->get_enabled(MIR_REC))
              fmtr->write_MIR_record(cout);
          }

        /* Fill MRR Record */
        else if (strcmp(recp->name, "MRR") == 0)
          {
            MRR_record_t* MRR = fmtr->get_MRR();
            MRR->finish_t = NextULong(filep);
            MRR->disp_cod = NextUChar(filep);
            ssize = NextUChar(filep);
            strncpy(MRR->usr_desc, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(MRR->exc_desc, ScanAsciiString(filep, ssize), ssize+1);
            if (fmtr->get_enabled(MRR_REC))
              fmtr->write_MRR_record(cout);
          }

        /* Fill PCR Record */
        else if (strcmp(recp->name, "PCR") == 0)
          {
            PCR_record_t* PCR = fmtr->get_PCR();
            PCR->head_num = NextUChar(filep);
            PCR->site_num = NextUChar(filep);
            PCR->part_cnt = NextULong(filep);
            PCR->rtst_cnt = NextULong(filep);
            PCR->abrt_cnt = NextULong(filep);
            PCR->good_cnt = NextULong(filep);
            PCR->func_cnt = NextULong(filep);
            if (fmtr->get_enabled(PCR_REC))
              fmtr->write_PCR_record(cout);
          }

        /* Fill HBR Record */
        else if (strcmp(recp->name, "HBR") == 0)
          {
            HBR_record_t* HBR = fmtr->get_HBR();
            HBR->head_num = NextUChar(filep);
            HBR->site_num = NextUChar(filep);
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

            if (fmtr->get_enabled(HBR_REC) && 
                ((!FailsOnly) || (FailsOnly && ((HBR->hbin_pf == 'F') && (HBR->hbin_cnt > 0)))))
              fmtr->write_HBR_record(cout, percent);
            percent = -1;
          }

        /* Fill SBR Record */
        else if (strcmp(recp->name, "SBR") == 0)
          {
            SBR_record_t* SBR = fmtr->get_SBR();
            SBR->head_num = NextUChar(filep);
            SBR->site_num = NextUChar(filep);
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

            if (fmtr->get_enabled(SBR_REC)  && 
                ((!FailsOnly) || (FailsOnly && ((SBR->sbin_pf == 'F') && (SBR->sbin_cnt > 0)))))
              fmtr->write_SBR_record(cout, percent);
            percent = -1;
          }

        /* Fill PMR Record */
        else if (strcmp(recp->name, "PMR") == 0)
          {
            PMR_record_t* PMR = fmtr->get_PMR();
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
            fmtr->PMR_add_pin(PMR->pmr_indx, PMR->phy_nam);
            if (fmtr->get_enabled(PMR_REC))
              fmtr->write_PMR_record(cout);
          }

        /* Fill PGR Record */
        else if (strcmp(recp->name, "PGR") == 0)
          {
            fmtr->PGR_clear_pins();
            PGR_record_t* PGR = fmtr->get_PGR();
            PGR->grp_indx = NextUShort(filep);
            ssize = NextUChar(filep);
            strncpy(PGR->grp_nam, ScanAsciiString(filep, ssize), ssize+1);
            PGR->indx_cnt = NextUShort(filep);
            for(i = 0; i < PGR->indx_cnt ; i++)
              {
                PGR->pmr_indx = NextUShort(filep);
                fmtr->PGR_add_pin(PGR->pmr_indx);
              }

            if (fmtr->get_enabled(PGR_REC))
                fmtr->write_PGR_record(cout);
          }

        /* fill RDR Record */
        else if (strcmp(recp->name, "RDR") == 0)
          {
            RDR_record_t* RDR = fmtr->get_RDR();
            RDR->num_bins = NextUShort(filep);
             for(i = 0; i < RDR->num_bins ; i++)
              {
                 RDR->rtst_bin = NextUShort(filep);
              }
             if (fmtr->get_enabled(RDR_REC))
                 fmtr->write_RDR_record(cout);
          }

        /* Fill SDR Record */
        else if (strcmp(recp->name, "SDR") == 0)
          {
            SDR_record_t* SDR = fmtr->get_SDR();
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
            if (fmtr->get_enabled(SDR_REC))
                fmtr->write_SDR_record(cout);
          }

        /* Fill WIR Record */
        else if (strcmp(recp->name, "WIR") == 0)
          {
            WIR_record_t* WIR = fmtr->get_WIR();
            WIR->head_num = NextUChar(filep);
            WIR->site_grp = NextUChar(filep);
            WIR->start_t = NextULong(filep);
            ssize = NextUChar(filep);
            strncpy(WIR->wafer_id, ScanAsciiString(filep, ssize), ssize+1);
            if (fmtr->get_enabled(WIR_REC))
                fmtr->write_WIR_record(cout);
          }

        /* Fill WRR Record */
        else if (strcmp(recp->name, "WRR") == 0)
          {
          WRR_record_t* WRR = fmtr->get_WRR();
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
          if (fmtr->get_enabled(WRR_REC))
              fmtr->write_WRR_record(cout);
          }

        /* Fill WCR Record */
        else if (strcmp(recp->name, "WCR") == 0)
          {
            WCR_record_t* WCR = fmtr->get_WCR();
            WCR->wafr_siz = NextFloat(filep);
            WCR->die_ht = NextFloat(filep);
            WCR->die_wid = NextFloat(filep);
            WCR->wf_units = NextUChar(filep);
            WCR->wf_flat = NextUChar(filep);
            WCR->center_x = NextUShort(filep);
            WCR->center_y = NextUShort(filep);
            WCR->pos_x = NextUChar(filep);
            WCR->pos_y = NextUChar(filep);
            if (fmtr->get_enabled(WCR_REC))
                fmtr->write_WCR_record(cout);
          }

        /* Fill PIR Record */
        else if (strcmp(recp->name, "PIR") == 0)
          {
            PIR_record_t* PIR = fmtr->get_PIR();
            PIR->head_num = NextUChar(filep);
            PIR->site_num = NextUChar(filep);
            if (fmtr->get_enabled(PIR_REC))
                fmtr->write_PIR_record(cout);
          }

        /* Fill PRR Record */
        else if (strcmp(recp->name, "PRR") == 0)
          {
            PRR_record_t* PRR = fmtr->get_PRR();
            PRR->head_num = NextUChar(filep);
            PRR->site_num = NextUChar(filep);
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
            if ((PRR->hard_bin) <= 32767)
              {
                hw_total_count[0]++;
                if (PRR->site_num != 0)
                  hw_total_count[PRR->site_num]++;
              }
            if ((PRR->soft_bin) <= 32767)
              {
                sw_total_count[0]++;
                if (PRR->site_num != 0)
                  sw_total_count[PRR->site_num]++;
              }

            if (fmtr->get_enabled(PRR_REC))
                fmtr->write_PRR_record(cout);

          }

        /* Fill TSR Record */
        else if (strcmp(recp->name, "TSR") == 0)
          {
            TSR_record_t* TSR = fmtr->get_TSR();
            TSR->head_num = NextUChar(filep);
            TSR->site_num = NextUChar(filep);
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
            if (fmtr->get_enabled(TSR_REC) && ((!FailsOnly) || (FailsOnly && (TSR->fail_cnt > 0))))
                fmtr->write_TSR_record(cout);
          }

        /* Fill PTR Record */
        else if (strcmp(recp->name, "PTR") == 0)
          {
            PTR_record_t* PTR = fmtr->get_PTR();
            PTR->test_num = NextULong(filep);
            PTR->head_num = NextUChar(filep);
            PTR->site_num = NextUChar(filep);
            PTR->test_flg = NextUChar(filep);
            PTR->parm_flg = NextUChar(filep);
            PTR->result = NextFloat(filep);
            ssize = NextUChar(filep);
            strncpy(PTR->test_txt, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(PTR->alarm_id, ScanAsciiString(filep, ssize), ssize+1);


            PTR_OPT_T first = PTR_FRO::instance().first(PTR->test_num);
            bool hasFirst = static_cast<bool>(first);
            unsigned short & remLen = filep->len;


            OPT_FIELD(PTR,opt_flag,NextUChar);

            std::bitset<8> optFlag(PTR->opt_flag);

            OPT_FIELD_OFLAG(PTR,res_scal,NextUChar,optFlag.test(0));
            OPT_FIELD_OFLAG(PTR,llm_scal,NextUChar,optFlag.test(4));
            OPT_FIELD_OFLAG(PTR,hlm_scal,NextUChar,optFlag.test(5));
            OPT_FIELD_OFLAG(PTR,lo_limit,NextFloat,optFlag.test(4));
            OPT_FIELD_OFLAG(PTR,hi_limit,NextFloat,optFlag.test(5));

            OPT_STRING(PTR,units);
            OPT_STRING(PTR,c_resfmt);
            OPT_STRING(PTR,c_llmfmt);
            OPT_STRING(PTR,c_hlmfmt);

            OPT_FIELD_OFLAG(PTR,lo_spec,NextFloat,optFlag.test(2));
            OPT_FIELD_OFLAG(PTR,hi_spec,NextFloat,optFlag.test(3));

            if (!hasFirst) PTR_FRO::instance().setFirst(*PTR);

            if (fmtr->get_enabled(PTR_REC) && ((!FailsOnly) || (FailsOnly && testFailed(PTR->test_flg))))
                fmtr->write_PTR_record(cout);
          }

        /* Fill MPR Record */
        else if (strcmp(recp->name, "MPR") == 0)
          {
            MPR_record_t* MPR = fmtr->get_MPR();
            MPR->test_num = NextULong(filep);
            MPR->head_num = NextUChar(filep);
            MPR->site_num = NextUChar(filep);
            MPR->test_flg = NextUChar(filep);
            MPR->parm_flg = NextUChar(filep);
            MPR->rtn_icnt = NextUShort(filep);
            MPR->rslt_cnt = NextUShort(filep);
            j = MPR->rtn_icnt;
            if ((MPR->rtn_icnt % 2) != 0)
              j++;
            for(i = 0; i<j/2 ; i++)
              {
                MPR->rtn_stat = NextUChar(filep);
                fmtr->MPR_add_stat(i, MPR->rtn_stat);
              }
            for(i = 0; i<MPR->rslt_cnt ; i++)
              {
                MPR->rtn_rslt = NextFloat(filep);
                fmtr->MPR_add_rslt(i, MPR->rtn_rslt);
              }
            ssize = NextUChar(filep);
            strncpy(MPR->test_txt, ScanAsciiString(filep, ssize), ssize+1);
            ssize = NextUChar(filep);
            strncpy(MPR->alarm_id, ScanAsciiString(filep, ssize), ssize+1);


            MPR_OPT_T first = MPR_FRO::instance().first(MPR->test_num);
            MPR_JXU2_OPT_T first_jxu2 = MPR_JXU2_FRO::instance().first(MPR->test_num);

            bool hasFirst = static_cast<bool>(first), hasFirstJXU2 = static_cast<bool>(first_jxu2);
            unsigned short & remLen = filep->len;

            OPT_FIELD(MPR,opt_flag,NextUChar);

            std::bitset<8> optFlag(MPR->opt_flag);

            OPT_FIELD_OFLAG(MPR,res_scal,NextUChar,optFlag.test(0));
            OPT_FIELD_OFLAG(MPR,llm_scal,NextUChar,optFlag.test(4) || optFlag.test(6));
            OPT_FIELD_OFLAG(MPR,hlm_scal,NextUChar,optFlag.test(5) || optFlag.test(7));
            OPT_FIELD_OFLAG(MPR,lo_limit,NextFloat,optFlag.test(4) || optFlag.test(6));
            OPT_FIELD_OFLAG(MPR,hi_limit,NextFloat,optFlag.test(5) || optFlag.test(7));
            OPT_FIELD_OFLAG(MPR,start_in,NextFloat,optFlag.test(1));
            OPT_FIELD_OFLAG(MPR,incr_in, NextFloat,optFlag.test(1));


            JXU2_STRUCT rtn_index;
            rtn_index.test_num = MPR->test_num;

            if (remLen == 0 && hasFirstJXU2)
            {
                JXU2_VEC_T & vec = (*first_jxu2)->vec;

                JXU2_VEC_T::iterator it = vec.begin(), end = vec.end();
                for(i = 0; it != end; ++it, ++i)
                {
                    fmtr->MPR_add_indx(i, *it);
                }
            }
            else
            {
                for(i = 0; i<MPR->rtn_icnt ; i++)
                  {
                    MPR->rtn_indx = NextUShort(filep);
                    fmtr->MPR_add_indx(i, MPR->rtn_indx);
                    rtn_index.vec.push_back(MPR->rtn_indx);
                  }
            }

            OPT_STRING(MPR,units);
            OPT_STRING(MPR,units_in);
            OPT_STRING(MPR,c_resfmt);
            OPT_STRING(MPR,c_llmfmt);
            OPT_STRING(MPR,c_hlmfmt);

            OPT_FIELD_OFLAG(MPR,lo_spec,NextFloat,optFlag.test(2));
            OPT_FIELD_OFLAG(MPR,hi_spec,NextFloat,optFlag.test(3));

            if (!hasFirst) MPR_FRO::instance().setFirst(*MPR);
            if (!hasFirstJXU2) MPR_JXU2_FRO::instance().setFirst(rtn_index);

            if (fmtr->get_enabled(MPR_REC) && ((!FailsOnly) || (FailsOnly && testFailed(MPR->test_flg))))
                fmtr->write_MPR_record(cout);
            fmtr->MPR_clear_results();
          }

        /* Fill FTR Record */
        else if (strcmp(recp->name, "FTR") == 0)
          {
            /* Initialize for nibble data */
            call_cnt = 0;

            FTR_record_t* FTR = fmtr->get_FTR();
            FTR->test_num = NextULong(filep);
            FTR->head_num = NextUChar(filep);
            FTR->site_num = NextUChar(filep);
            FTR->test_flg = NextUChar(filep);



            FTR_OPT_T first = FTR_FRO::instance().first(FTR->test_num);

            bool hasFirst = static_cast<bool>(first);
            unsigned short & remLen = filep->len;

            // Behavior for SPR147967:
            // If OPT_FLAG is missing, assume FRO was used for this record
            // If a field OPT_FLAG expects is missing, assume FRO
            // Otherwise, disable FRO

            bool useFRO = false;
            if (remLen == 0) useFRO = true;

            OPT_FIELD(FTR,opt_flag,NextUChar);

            std::bitset<8> optFlag(FTR->opt_flag);

            if (remLen == 0 && !optFlag.test(0)) useFRO = true;
            OPT_FIELD_OFLAG(FTR,cycl_cnt,NextULong,optFlag.test(0));
            if (remLen == 0 && !optFlag.test(1)) useFRO = true;
            OPT_FIELD_OFLAG(FTR,rel_vadr,NextULong,optFlag.test(1));
            if (remLen == 0 && !optFlag.test(2)) useFRO = true;
            OPT_FIELD_OFLAG(FTR,rept_cnt,NextULong,optFlag.test(2));
            if (remLen == 0 && !optFlag.test(3)) useFRO = true;
            OPT_FIELD_OFLAG(FTR,num_fail,NextULong,optFlag.test(3));
            if (remLen == 0 && !optFlag.test(4)) useFRO = true;
            OPT_FIELD_OFLAG(FTR,xfail_ad,NextULong,optFlag.test(4));
            if (remLen == 0 && !optFlag.test(4)) useFRO = true;
            OPT_FIELD_OFLAG(FTR,yfail_ad,NextULong,optFlag.test(4));
            if (remLen == 0 && !optFlag.test(5)) useFRO = true;
            OPT_FIELD_OFLAG(FTR,vect_off,NextUShort,optFlag.test(5));

            hasFirst = useFRO;

            bool opt_rtn_icnt = false;
            bool opt_pgm_icnt = false;

            OPT_FIELD_SETBOOL(FTR,rtn_icnt,NextUShort,opt_rtn_icnt);
            OPT_FIELD_SETBOOL(FTR,pgm_icnt,NextUShort,opt_pgm_icnt);

            opt_rtn_icnt |= (FTR->rtn_icnt == 0);
            opt_pgm_icnt |= (FTR->pgm_icnt == 0);

            if (opt_rtn_icnt && hasFirst)
            {
                memcpy(FTR->rtn_indx,(*first)->rtn_indx, sizeof(FTR->rtn_indx));
                memcpy(FTR->rtn_stat,(*first)->rtn_stat, sizeof(FTR->rtn_stat));
            }
            else
            {
                memset (FTR->rtn_indx, 0, sizeof(FTR->rtn_indx));
                memset (FTR->rtn_stat, 0, sizeof(FTR->rtn_stat));

                if(FTR->rtn_icnt)
                  {
                    for(i = 0; i<FTR->rtn_icnt ; i++)
                      FTR->rtn_indx[i] = NextUShort(filep);
    
                    call_cnt = 0;
                    for(i = 0; i<FTR->rtn_icnt ; i++)
                      FTR->rtn_stat[i] = NextNibble(filep);
                  }
            }

            if (opt_pgm_icnt && hasFirst)
            {
                memcpy(FTR->pgm_indx,(*first)->pgm_indx, sizeof(FTR->pgm_indx));
                memcpy(FTR->pgm_stat,(*first)->pgm_stat, sizeof(FTR->pgm_stat));
            }
            else
            {
                memset (FTR->pgm_indx, 0, sizeof(FTR->pgm_indx));
                memset (FTR->pgm_stat, 0, sizeof(FTR->pgm_stat));
                if(FTR->pgm_icnt)
                  {
                    for(i = 0; i<FTR->pgm_icnt ; i++)
                      FTR->pgm_indx[i] = NextUShort(filep);

                    call_cnt = 0;
                    for(i = 0; i<FTR->pgm_icnt; i++)
                      FTR->pgm_stat[i] = NextNibble(filep);
                  }
            }

            ssize = NextUShort(filep);
            if (ssize == 0 && hasFirst)
                memcpy(FTR->fail_pin,(*first)->fail_pin,sizeof(FTR->fail_pin));
            else
            {
                memset (FTR->fail_pin, 0, sizeof(FTR->fail_pin));
                // for STDF data type D*n (used for fail_pin and spin_map bitfields), the size
                // is in BITS, not bytes, so we need to convert...
                int bytecount = (ssize % 8 == 0) ? ssize / 8 : (ssize / 8) + 1;
                if (bytecount)
                    memcpy(FTR->fail_pin, ScanAsciiField(filep, bytecount), bytecount);
            }

            OPT_STRING(FTR,vect_nam);
            OPT_STRING(FTR,time_set);
            OPT_STRING(FTR,op_code);
            OPT_STRING(FTR,test_txt);
            OPT_STRING(FTR,alarm_id);
            OPT_STRING(FTR,prog_txt);
            OPT_STRING(FTR,rslt_txt);


            bool opt_patg_num = false;
            OPT_FIELD_SETBOOL(FTR,patg_num,NextUChar,opt_patg_num);
            if (!opt_patg_num && hasFirst && FTR->patg_num == 255)
                FTR->patg_num = (*first)->patg_num;



            ssize = NextUShort(filep);
            if (ssize == 0 && hasFirst)
                memcpy(FTR->spin_map,(*first)->spin_map,sizeof(FTR->spin_map));
            else
            {
                memset (FTR->spin_map, 0, sizeof(FTR->spin_map));
                // for STDF data type D*n (used for fail_pin and spin_map bitfields), the size
                // is in BITS, not bytes, so we need to convert...
                int bytecount = (ssize % 8 == 0) ? ssize / 8 : (ssize / 8) + 1;
                if (bytecount)
                    memcpy(FTR->spin_map, ScanAsciiField(filep, bytecount), bytecount);
            }


            if (!hasFirst) FTR_FRO::instance().setFirst(*FTR);

            /* Update FSR data if any */
            if(fsr_read)
              {
                fmtr->update_FSR_data();
                fsr_read = 0;
              }

            /* Write the FTR */
           if (fmtr->get_enabled(FTR_REC) && ((!FailsOnly) || (FailsOnly && (FTR->num_fail > 0))))
                fmtr->write_FTR_record(cout);

           /* Always clear the PSR and FSR records after writing FTR */
           fmtr->clear_FSR_records();
           fmtr->clear_PSR_record();
           format_flags = 0;
          }

        /* Fill BPS Record */
        else if (strcmp(recp->name, "BPS") == 0)
          {
            BPS_record_t* BPS = fmtr->get_BPS();
            ssize = NextUChar(filep);
            strncpy(BPS->seq_name, ScanAsciiString(filep, ssize), ssize+1);
          }

        /* Fill EPS Record */
        else if (strcmp(recp->name, "EPS") == 0)
          {
            EPS_record_t* EPS = fmtr->get_EPS();
            // EPS already full
          }

        /* Fill GDR Record */
        else if (strcmp(recp->name, "GDR") == 0)
          {
            LTX_REC type;
            int bytes_read;

            GDR_record_t* GDR = fmtr->get_GDR();
            GDR->fld_cnt = NextUShort(filep);
            bytes_read = 2;

            /* Handle LTX record types here, since they're all GDR's */
            /* We don't do anything with non-LTX GDR's at this time, */
            /* though we support dumps with the -d switch.           */
            type = read_LTX_record_type(filep, GDR->fld_cnt, &bytes_read);
            switch(type)
              {
              case PSR:
                fill_LTX_PSR_record(filep, (GDR->fld_cnt), rlen, &bytes_read);
                break;                    
              case FSR:
                fill_LTX_FSR_record(filep, (GDR->fld_cnt), rlen, &bytes_read);
                break; 
              case NONE:
		  fill_LTX_generic_record(filep, (GDR->fld_cnt), rlen, &bytes_read);
                break;
              }              
          }

        /* Fill DTR Record */
        else if (strcmp(recp->name, "DTR") == 0)
          {
            DTR_record_t* DTR = fmtr->get_DTR();
            ssize = NextUChar(filep);
            strncpy(DTR->text_dat, ScanAsciiString(filep, ssize), ssize+1);
            if (fmtr->get_enabled(DTR_REC))
                fmtr->write_DTR_record(cout);
          }
        else if (strcmp(recp->name, "VUR") == 0)
          {
            std::stringstream strm;
            strm.write((char *)sbuf, 4);		// write header
            strm.write((char *)buf, rlen);		// write rest of packet
            strm.flush();
            std::stringstream formatted;
            if (FormatRecord(current_cpu_type, strm, formatted, format_flags))
                std::cout << formatted.str();
          }
        else if (strcmp(recp->name, "PSR") == 0)
          {
            std::stringstream strm;
            strm.write((char *)sbuf, 4);		// write header
            strm.write((char *)buf, rlen);		// write rest of packet
            while(buf[0] & 1) {				// CONT_FLG is on, need to read the next records until it is zero
                ReadBlock(filep, sbuf, 4);
                BOOL valid_rec = CheckValidAsciiRecord(filep, sbuf, read_sz);
                if (valid_rec == FALSE) {
            	    fprintf(stderr,"stdf file is corrupted in this record or the next record.\n");
            	    fprintf(stderr, "Offset into stdf file = 0x%012llX ", filep->foff);
            	    for (int ii=0; ii<4; ii++) {
            	        fprintf(stderr, "0x%02X ", sbuf[ii]);
            	    }	
            	    fprintf(stderr, "\n");
            	    return FALSE;  // Done reding records.
                }
                rlen = NextUShort(filep);
                typ = NextUChar(filep);
                sub = NextUChar(filep);
                ReadBlock(filep, buf, rlen);
                strm.write((char *)sbuf, 4);		// write header
                strm.write((char *)buf, rlen);		// write rest of packet
            }
            strm.flush();
            std::stringstream formatted;
            if (FormatRecord(current_cpu_type, strm, formatted, format_flags))
                std::cout << formatted.str();
          }
        else if (strcmp(recp->name, "STR") == 0)
          {
            std::stringstream strm;
            strm.write((char *)sbuf, 4);		// write header
            strm.write((char *)buf, rlen);		// write rest of packet
            while(buf[0] & 1) {				// CONT_FLG is on, need to read the next records until it is zero
                ReadBlock(filep, sbuf, 4);
                BOOL valid_rec = CheckValidAsciiRecord(filep, sbuf, read_sz);
                if (valid_rec == FALSE) {
            	    fprintf(stderr,"stdf file is corrupted in this record or the next record.\n");
            	    fprintf(stderr, "Offset into stdf file = 0x%012llX ", filep->foff);
            	    for (int ii=0; ii<4; ii++) {
            	        fprintf(stderr, "0x%02X ", sbuf[ii]);
            	    }	
            	    fprintf(stderr, "\n");
            	    return FALSE;  // Done reding records.
                }
                rlen = NextUShort(filep);
                typ = NextUChar(filep);
                sub = NextUChar(filep);
                ReadBlock(filep, buf, rlen);
                strm.write((char *)sbuf, 4);		// write header
                strm.write((char *)buf, rlen);		// write rest of packet
            }
            strm.flush();
            std::stringstream formatted;
            if (FormatRecord(current_cpu_type, strm, formatted, format_flags))
                std::cout << formatted.str();
          }
        }
    return IsOk;

    }

BOOL    ReadRec(FileDesc *filep, BOOL *skip)
    {
    UCHAR       buf [0xFFFF];
    BOOL        IsOk, FailsOnly = FALSE;
    USHORT      ccnt = 0, ii;
    FieldCount  cfields[MAX_CNT] = { "", 0, "", 0 };

    if(skip)
      *skip = FALSE;

    ReadBlock(filep, buf, 4);

    if ((IsOk = (filep->len == 4)))
        {
        USHORT          rlen = NextUShort(filep);
        UCHAR           typ = NextUChar(filep);
        UCHAR           sub = NextUChar(filep);
        RecordType      *recp = LookupRecord(typ, sub);

        /* Check the list of records (if provided) and skip any non-requested records */
        if((records && recp && skip && !CheckRecordList(recp->name, records)) ||
           ((filtered && recp && skip && CheckRecordList(recp->name, filtered))))
          {
            ReadBlock(filep, buf, rlen);
            *skip = TRUE;
            return(1);
          }

        printf("%12llx: ---- ", filep->foff - 4);

        if (recp)
            printf("STDF %s record\n", recp->name);
        else
            printf("Unknown record (typ %d sub %d)\n", typ, sub);

        ReadBlock(filep, buf, rlen);

        if (!(IsOk = (filep->len == rlen)))
            printf("Incomplete record contents: %u of %u\n", filep->len, rlen);

        /* Handle GDR Records dump here */
        if (filep->len && recp && !strcmp(recp->name, "GDR"))
            dump_GDR_record(filep);
        else if (filep->len && recp && !strcmp(recp->name, "STR"))
            dump_STR_record(filep);
        else if (recp && recp->fieldp)
            {
            FieldType   *fieldp;

            for (fieldp = recp->fieldp;  fieldp->name && filep->len;  fieldp++)
                {
                call_cnt = 0;
                BOOL    error = 0;
                USHORT  len = 1, cnt = 0;

                if (fieldp->flag == 2) /* Its an array */
                    len = GetFieldCount(cfields, fieldp->cfield);

                for (ii=0; ii < len; ii++)
                    {
                    UCHAR   size = fieldp->datap->size;
                    if (fieldp->flag == 2)
                        printf("%12llx: %-10s [%5d] %-3s ", filep->foff, fieldp->name, ii, fieldp->datap->name);
                    else
                        printf("%12llx: %-18s %-3s ", filep->foff, fieldp->name, fieldp->datap->name);

                    if (!size) /* Variable length fields */
                        {
                        if (strcmp(fieldp->datap->name, "D*n"))
                            size = NextUChar(filep);
                        }

                    if (filep->len >= size)
                        cnt = (*fieldp->datap->funp)(filep, size, std::cout);
                    else
                       {
                       HexDump(filep, "Incomplete field");
                       error = 1;
                       break;
                       }
                    }

                if (error)
                    break;

                if (fieldp->flag == 1) /* Its a count */
                     SaveFieldCount(cfields, fieldp->name, cnt, ccnt++);

                }
            }
                            
        if (filep->len)
            HexDump(filep, "Unexpected data");
        }
    else
        if (filep->len)
            HexDump(filep, "Incomplete record header");

    return IsOk;
    }


void ReadFAR(FileDesc *filep)
   {
    UCHAR       buf [0xFFFF];
    BOOL        IsOk;

    ReadBlock(filep, buf, 6);

    if ((IsOk = (filep->len == 6)))
        {
        USHORT len = NextUShort(filep);
        UCHAR  typ = NextUChar(filep);
        UCHAR  sub = NextUChar(filep);

        if (typ == 0 && sub == 10)
            {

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
            if (stdf_ver == 3)
               LookUpTable = Ver3RecTable;
            else if (stdf_ver == 4)
               LookUpTable = Ver4RecTable;
            else
               {
               close(filep->fd);
               Error("Unrecognized STDF version %d", stdf_ver);
               }
            filep->foff = 0L;
            lseek(filep->fd, 0L, SEEK_SET);
            }
        else if (typ == 1 && sub == 10)
            {
            /* MIR - must be Version 3 file */
            LookUpTable = Ver3RecTable;
            filep->foff = 0L;
            lseek(filep->fd, 0L, SEEK_SET);
            }
        else
            {
            fprintf(stderr, "--- %s Error:  FAR or MIR record is missing, assuming little endian STDFv4\n", ProgName);
            LookUpTable = Ver4RecTable;
            current_cpu_type = 2;
            filep->foff = 0L;
            lseek(filep->fd, 0L, SEEK_SET);
            }
        }
    else
        {
        close(filep->fd);
        Error("Incomplete STDF header record");
        }
   }


void    ReadFile(char *name)
    {
    FileDesc    fdesc = {NULL, 0, 0L, NULL, 0};
    BOOL        skip_record = FALSE;

    PTR_FRO::instance().reset();
    FTR_FRO::instance().reset();
    MPR_FRO::instance().reset();

    if ((fdesc.fd = open(name, O_RDONLY, 0)) < 0)
        Error("Can't open %s\n", name);

    fdesc.name = name;                  /* Save for messages */
    fdesc.foff = 0L;                    /* Start at beginning of file */

    ReadFAR(&fdesc);                    /* Check STDF version */

    if ((output == DUMP_ASCII) || (old_STDF_file_flag == 1))
      {
        if((old_STDF_file_flag == 1) && (output == EVX_ASCII))
          fprintf(stderr, "The stlist default ascii output supports STDFv4 and above.\nThis file's STDF version is prior to STDFv4: using dump output.\n\n");

        while (ReadRec(&fdesc, &skip_record)) /* Read records until no more for dump */
          {                    
            if(!skip_record)
              putchar('\n');
          }
      }
    else
      {
        while (ReadAsciiRec(&fdesc, &skip_record))  /* Read all records for enVision_AsciiDL */
          {} //  putchar('\n');
      }

    /* Trailing bytes read for ascii dump */
    if (output == DUMP_ASCII)
      {
        printf("\nTotal bytes read: %llu (0x%012llx)\n", fdesc.foff, fdesc.foff);
      }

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
  fprintf(stderr, "  The %s program can be used to generate an ascii listing\n", ProgName);
  fprintf(stderr, "  of binary STDF files. All input files must be in\n");
  fprintf(stderr, "  binary STDF format.\n\n  By default, all output is produced in the standard\n");
  fprintf(stderr, "  enVision ascii datalog format, with no filtering applied.\n\n");
  fprintf(stderr, "Usage:\n    %s <options> files...\n\n", ProgName);
  fprintf(stderr, "Available options:\n");
  fprintf(stderr, "    -h[elp]         View this help message\n");
  fprintf(stderr, "    -d[ump]         Generate an ascii dump style output (all records and fields)\n");
  fprintf(stderr, "    -m[ulticolumn]  Output multisite test results in columns instead of rows\n");
  fprintf(stderr, "    -s[ummary]      Output only summary type records and headers\n\n");
  fprintf(stderr, "    -r[ec] \"<record list>\"     Include only the specified record(s) in the\n");
  fprintf(stderr, "                               comma separated <record list>.\n");
  fprintf(stderr, "    -f[ilter] \"<record list>\"  Filter out all records in the comma\n");
  fprintf(stderr, "                               separated <record_list>.\n");
  fprintf(stderr, "    -ff[ails] \"<record list>\"  Filter out all passing records in the comma\n");
  fprintf(stderr, "                               separated <record_list>. (Applies to non-dump\n"); 
  fprintf(stderr, "                               output only!)\n\n");
  fprintf(stderr, "                              (Use quotes when specifying multiple record types.)\n");
  fprintf(stderr, "Examples:\n");
  fprintf(stderr, "    1. Extract an ascii summary from a binary STDF file:\n");
  fprintf(stderr, "           stlist -s myBinaryFile.std\n");
  fprintf(stderr, "    2. Dump the contents of all MIR and TSR records to the screen:\n");
  fprintf(stderr, "           stlist -d -r \"MIR,TSR\" myBinaryFile.std\n");
  fprintf(stderr, "    3. Filter out all summary record data from the default output:\n");
  fprintf(stderr, "           stlist -f \"TSR,SBR,HBR\" myBinaryFile.std\n");
  fprintf(stderr, "    4. Generate a failing TSR summary with data from 2 STDF files:\n");
  fprintf(stderr, "           stlist -r \"TSR\" -ff \"TSR\" myBinaryFile1.std myBinaryFile2.std\n\n");
}

/* Parsing Routines */

BOOL ParseFlags()
{
  /* Help message option */
  if ((strcmp(CurToken(), "-h")==0) || (strcmp(CurToken(), "-help")==0))
    {
      DumpHelp();
      exit(0);
    }

  /* Ascii Dump Option */
  else if ((strcmp(CurToken(), "-d")==0) || (strcmp(CurToken(), "-dump")==0))
    {
      if(fmtr->get_multicolumn_flag())
        Error("-d(ump) and (-m)ulticolumn are incompatible flags.");

      output = DUMP_ASCII;
    }

  /* Dump only the specified records */
  else if ((strcmp(CurToken(), "-r")==0) || (strcmp(CurToken(), "-rec")==0) || 
           (strcmp(CurToken(), "-record")==0) || (strcmp(CurToken(), "-records")==0))
    {          
      if(records)
        Error("-(s)ummary may not be used with -(r)ecords.");
      else if(fmtr->get_multicolumn_flag())
        Error("-r(ecords) and (-m)ulticolumn are incompatible flags.");

      NextToken();
      if(NumArgs() > 0)
        {
          records = CurToken();                    
        }
      else
        Error("-r(ecord) used without <record_list>!");
    }

  /* Dump all but the specified records */
  else if ((strcmp(CurToken(), "-f")==0) || (strcmp(CurToken(), "-filter")==0))
    {
      NextToken();
      if(NumArgs() > 0)
        {
          filtered = CurToken();                    
        }
      else
        Error("-f(ilter) used without <record_list>!");
    }

  /* Dump all but the specified records */
  else if ((strcmp(CurToken(), "-ff")==0) || (strcmp(CurToken(), "-filter_fails")==0) ||
           (strcmp(CurToken(), "-ffails")==0))
    {
      NextToken();
      if(NumArgs() > 0)
        {
          filter_fails = CurToken();                    
        }
      else
        Error("-f(ilter_fails) used without <record_list>!");
    }

  /* Multicolumn Ascii Option */
  else if ((strcmp(CurToken(), "-m")==0) || (strcmp(CurToken(), "-multicolumn")==0))
    {
      if(output == DUMP_ASCII)
        Error("-d(ump) and (-m)ulticolumn are incompatible flags.");
      else if(records)
        Error("-r(ecords) and (-m)ulticolumn are incompatible flags.");
      
      fmtr->set_multicolumn_flag(TRUE);
    }

  /* Summary Ascii Option */
  else if ((strcmp(CurToken(), "-s")==0) || (strcmp(CurToken(), "-summary")==0))
    {
      if(records)
        Error("-(s)ummary may not be used with -(r)ecords.");

      /* Include summary records only */
      records = (char *) "FAR,MIR,PCR,MRR,TSR,HBR,SBR";
    }

  else
    return(0); /* Token not recognized */

  return(1); /* Valid token found! */
}


int main(int argc, char **argv)
{
  /* Initialize global token data*/
  InitTokens(argc, argv);

  /* Grab the name of the program (stlist) */
  if (NumArgs() > 0)
    {
      ProgName = CurToken();
      NextToken();
    }
  
  /* Dump Headers */
  fprintf(stderr,"\n-----------------------------------------------------\n");
  if (!getenv("LTXC_STLIST_UT"))
    fprintf(stderr, "STDF File Lister (%s %s)\nCopyright 1991, LTX Corporation, Westwood, MA.\n", ProgName, ProgVer);
  fprintf(stderr,"-----------------------------------------------------\n\n");

  /* Parse and handle all optional flags */
  while((NumArgs() > 0) && ParseFlags())
    {
      NextToken();
    }
  
  /* Time to process the files... */
  if(NumArgs() > 0)
    {
      while (NumArgs() > 0)
        {
          ReadFile(CurToken());
          NextToken();
        }
      return(0);
    }
  
  /* No arguments were passed in or a usage error occured */
  DumpUsage();  

  return(0);
}

namespace
{
    bool dump_STR_record_helper(FileDesc * filep, ostream & strm, bool bIgnoreFmuFlgBits)
    {   
        if (filep->len < 1) return false;
        // CONT_FLG
        int numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[0].name, STR4fields[0].datap->name);
        strm.write(recBuf, numBytes);
        ScanBinary(filep, 1, strm);

        if (filep->len < sizeof(ULONG)) return false;
        // TEST_NUM
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[1].name, STR4fields[1].datap->name);
        strm.write(recBuf, numBytes);
        ScanULong(filep, 4, strm);

        if (filep->len < sizeof(UCHAR)) return false;
        // HEAD_NUM
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[2].name, STR4fields[2].datap->name);
        strm.write(recBuf, numBytes);
        ScanUChar(filep, 1, strm);

        if (filep->len < sizeof(UCHAR)) return false;
        // SITE_NUM
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[3].name, STR4fields[3].datap->name);
        strm.write(recBuf, numBytes);
        ScanUChar(filep, 1, strm);

        if (filep->len < sizeof(USHORT)) return false;
        // PSR_REF
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[4].name, STR4fields[4].datap->name);
        strm.write(recBuf, numBytes);
        ScanUShort(filep, 2, strm);

        if (filep->len < 1) return false;
        // TEST_FLG
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[5].name, STR4fields[5].datap->name);
        strm.write(recBuf, numBytes);
        ScanBinary(filep, 1, strm);

        if (filep->len < sizeof(UCHAR)) return false;
        // LOG_TYP
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[6].name, STR4fields[6].datap->name);
        strm.write(recBuf, numBytes);
        UCHAR sizeLogTyp = NextUChar(filep);
        if (filep->len < sizeLogTyp) return false;
        ScanString(filep, sizeLogTyp, strm);

        if (filep->len < sizeof(UCHAR)) return false;
        // TEST_TXT
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[7].name, STR4fields[7].datap->name);
        strm.write(recBuf, numBytes);
        UCHAR sizeTestTxt = NextUChar(filep);
        if (filep->len < sizeTestTxt) return false;
        ScanString(filep, sizeTestTxt, strm);

        if (filep->len < sizeof(UCHAR)) return false;
        // ALARM_ID
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[8].name, STR4fields[8].datap->name);
        strm.write(recBuf, numBytes);
        UCHAR sizeAlarmId = NextUChar(filep);
        if (filep->len < sizeAlarmId) return false;
        ScanString(filep, sizeAlarmId, strm);

        if (filep->len < sizeof(UCHAR)) return false;
        // PROG_TXT
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[9].name, STR4fields[9].datap->name);
        strm.write(recBuf, numBytes);
        UCHAR sizeProgTxt = NextUChar(filep);
        if (filep->len < sizeProgTxt) return false;
        ScanString(filep, sizeProgTxt, strm);

        if (filep->len < sizeof(UCHAR)) return false;
        // RSLT_TXT
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[10].name, STR4fields[10].datap->name);
        strm.write(recBuf, numBytes);
        UCHAR sizeRsltTxt = NextUChar(filep);
        if (filep->len < sizeRsltTxt) return false;
        ScanString(filep, sizeRsltTxt, strm);

        if (filep->len < sizeof(UCHAR)) return false;
        // Z_VAL
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[11].name, STR4fields[11].datap->name);
        strm.write(recBuf, numBytes);
        ScanUChar(filep, 1, strm);

        if (filep->len < sizeof(UCHAR)) return false;
        // FMU_FLG
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[12].name, STR4fields[12].datap->name);
        strm.write(recBuf, numBytes);
        bitset<8> fmuFlg(ScanUChar(filep, 1, strm));
        
        if (filep->len == 0) return false;
        // MASK_MAP
        if (fmuFlg[0] != 0 || bIgnoreFmuFlgBits)
        {
            numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[13].name, STR4fields[13].datap->name);
            strm.write(recBuf, numBytes);
            ScanBef(filep, 0, strm);
        }
        
        if (filep->len == 0) return false;
        // FAL_MAP
        if (fmuFlg[2] != 0 || bIgnoreFmuFlgBits)
        {
            numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[14].name, STR4fields[14].datap->name);
            strm.write(recBuf, numBytes);
            ScanBef(filep, 0, strm);
        }

        if (filep->len < sizeof(QLONG)) return false;
        // CYC_CNT
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[15].name, STR4fields[15].datap->name);
        strm.write(recBuf, numBytes);
        QLONG cycCnt = NextQLong(filep);
        numBytes = snprintf(recBuf, sizeof(recBuf), "%*llu (0x%16llx)\n", FieldWidth, cycCnt, cycCnt);
        strm.write(recBuf, numBytes);

        if (filep->len < sizeof(ULONG)) return false;
        // TOTF_CNT
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[16].name, STR4fields[16].datap->name);
        strm.write(recBuf, numBytes);
        ULONG totfCnt = NextULong(filep);
        numBytes = snprintf(recBuf, sizeof(recBuf), "%*u (0x%08x)\n", FieldWidth, totfCnt, totfCnt);
        strm.write(recBuf, numBytes);

        if (filep->len < sizeof(ULONG)) return false;
        // TOTL_CNT
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[17].name, STR4fields[17].datap->name);
        strm.write(recBuf, numBytes);
        ULONG totlCnt = NextULong(filep);
        numBytes = snprintf(recBuf, sizeof(recBuf), "%*u (0x%08x)\n", FieldWidth, totlCnt, totlCnt);
        strm.write(recBuf, numBytes);

        if (filep->len < sizeof(QLONG)) return false;
        // CYC_BASE
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[18].name, STR4fields[18].datap->name);
        strm.write(recBuf, numBytes);
        ScanQLong(filep, 8, strm);

        if (filep->len < sizeof(ULONG)) return false;
        // BIT_BASE
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[19].name, STR4fields[19].datap->name);
        strm.write(recBuf, numBytes);
        ScanULong(filep, 4, strm);

        if (filep->len < sizeof(USHORT)) return false;
        // COND_CNT
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[20].name, STR4fields[20].datap->name);
        strm.write(recBuf, numBytes);
        USHORT condCnt = ScanUShort(filep, 2, strm);

        if (filep->len < sizeof(USHORT)) return false;
        // LIM_CNT
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[21].name, STR4fields[21].datap->name);
        strm.write(recBuf, numBytes);
        USHORT limCnt = ScanUShort(filep, 2, strm);

        if (filep->len < sizeof(UCHAR)) return false;
        // CYC_SIZE
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[22].name, STR4fields[22].datap->name);
        strm.write(recBuf, numBytes);
        ScanUChar(filep, 1, strm);

        if (filep->len < sizeof(UCHAR)) return false;
        // PMR_SIZE
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[23].name, STR4fields[23].datap->name);
        strm.write(recBuf, numBytes);
        ScanUChar(filep, 1, strm);

        if (filep->len < sizeof(UCHAR)) return false;
        // CHN_SIZE
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[24].name, STR4fields[24].datap->name);
        strm.write(recBuf, numBytes);
        ScanUChar(filep, 1, strm);

        if (filep->len < sizeof(UCHAR)) return false;
        // PAT_SIZE
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[25].name, STR4fields[25].datap->name);
        strm.write(recBuf, numBytes);
        ScanUChar(filep, 1, strm);

        if (filep->len < sizeof(UCHAR)) return false;
        // BIT_SIZE
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[26].name, STR4fields[26].datap->name);
        strm.write(recBuf, numBytes);
        ScanUChar(filep, 1, strm);

        if (filep->len < sizeof(UCHAR)) return false;
        // U1_SIZE
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[27].name, STR4fields[27].datap->name);
        strm.write(recBuf, numBytes);
        ScanUChar(filep, 1, strm);

        if (filep->len < sizeof(UCHAR)) return false;
        // U2_SIZE
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[28].name, STR4fields[28].datap->name);
        strm.write(recBuf, numBytes);
        ScanUChar(filep, 1, strm);

        if (filep->len < sizeof(UCHAR)) return false;
        // U3_SIZE
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[29].name, STR4fields[29].datap->name);
        strm.write(recBuf, numBytes);
        ScanUChar(filep, 1, strm);

        if (filep->len < sizeof(UCHAR)) return false;
        // UTX_SIZE
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[30].name, STR4fields[30].datap->name);
        strm.write(recBuf, numBytes);
        UCHAR utxSize = ScanUChar(filep, 1, strm);
        
        if (filep->len < sizeof(USHORT)) return false;
        // CAP_BGN
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[31].name, STR4fields[31].datap->name);
        strm.write(recBuf, numBytes);
        ScanUShort(filep, 2, strm);

        if (filep->len < sizeof(USHORT) * limCnt) return false;
        // LIM_INDX
        for (int idx = 0; idx < limCnt; ++idx)
        {
            numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-10s [%5d] %-3s ", filep->foff, STR4fields[32].name, idx, STR4fields[32].datap->name);
            strm.write(recBuf, numBytes);
            ScanUShort(filep, 2, strm);
        }

        if (filep->len < sizeof(ULONG) * limCnt) return false;
        // LIM_SPEC
        for (int idx = 0; idx < limCnt; ++idx)
        {
            numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-10s [%5d] %-3s ", filep->foff, STR4fields[33].name, idx, STR4fields[33].datap->name);
            strm.write(recBuf, numBytes); 
            ScanULong(filep, 4, strm);
        }

        // COND_LST
        for (int idx = 0; idx < condCnt; ++idx)
        {
            if (filep->len < sizeof(UCHAR)) return false;
            numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-10s [%5d] %-3s ", filep->foff, STR4fields[34].name, idx, STR4fields[34].datap->name);
            strm.write(recBuf, numBytes);
            UCHAR sizeCondLstElement = NextUChar(filep);
            if (filep->len < sizeCondLstElement) return false;
            ScanString(filep, sizeCondLstElement, strm);
        }

        if (filep->len < sizeof(USHORT)) return false;
        // CYCO_CNT
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[35].name, STR4fields[35].datap->name);
        strm.write(recBuf, numBytes);
        USHORT cycoCnt = ScanUShort(filep, 2, strm);

        if (filep->len < sizeof(QLONG) * cycoCnt) return false;
        // CYC_OFST
        for (int idx = 0; idx < cycoCnt; ++idx)
        {
            numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-10s [%5d] %-3s ", filep->foff, STR4fields[36].name, idx, STR4fields[36].datap->name);
            strm.write(recBuf, numBytes); 
            ScanQLong(filep, 8, strm);
        }
        
        if (filep->len < sizeof(USHORT)) return false;
        // PMR_CNT
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[37].name, STR4fields[37].datap->name);
        strm.write(recBuf, numBytes);
        USHORT pmrCnt = ScanUShort(filep, 2, strm);

        if (filep->len < sizeof(USHORT) * pmrCnt) return false;
        // PMR_INDX
        for (int idx = 0; idx < pmrCnt; ++idx)
        {
            numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-10s [%5d] %-3s ", filep->foff, STR4fields[38].name, idx, STR4fields[38].datap->name);
            strm.write(recBuf, numBytes); 
            ScanUShort(filep, 2, strm);
        }

        if (filep->len < sizeof(USHORT)) return false;
        // CHN_CNT
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[39].name, STR4fields[39].datap->name);
        strm.write(recBuf, numBytes);
        USHORT chnCnt = ScanUShort(filep, 2, strm);

        if (filep->len < sizeof(ULONG) * chnCnt) return false;
        // CHN_NUM
        for (int idx = 0; idx < chnCnt; ++idx)
        {
            numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-10s [%5d] %-3s ", filep->foff, STR4fields[40].name, idx, STR4fields[40].datap->name);
            strm.write(recBuf, numBytes); 
            ScanULong(filep, 4, strm);
        }

        if (filep->len < sizeof(USHORT)) return false;
        // EXP_CNT
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[41].name, STR4fields[41].datap->name);
        strm.write(recBuf, numBytes);
        USHORT expCnt = ScanUShort(filep, 2, strm);

        if (filep->len < sizeof(UCHAR) * expCnt) return false;
        // EXP_DATA
        for (int idx = 0; idx < expCnt; ++idx)
        {
            numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-10s [%5d] %-3s ", filep->foff, STR4fields[42].name, idx, STR4fields[42].datap->name);
            strm.write(recBuf, numBytes); 
            ScanUChar(filep, 1, strm);
        }

        if (filep->len < sizeof(USHORT)) return false;
        // CAP_CNT
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[43].name, STR4fields[43].datap->name);
        strm.write(recBuf, numBytes);
        USHORT capCnt = ScanUShort(filep, 2, strm);

        if (filep->len < sizeof(UCHAR) * capCnt) return false;
        // CAP_DATA
        for (int idx = 0; idx < capCnt; ++idx)
        {
            numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-10s [%5d] %-3s ", filep->foff, STR4fields[44].name, idx, STR4fields[44].datap->name);
            strm.write(recBuf, numBytes); 
            ScanUChar(filep, 1, strm);
        }

        if (filep->len < sizeof(USHORT)) return false;
        // NEW_CNT
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[45].name, STR4fields[45].datap->name);
        strm.write(recBuf, numBytes);
        USHORT newCnt = ScanUShort(filep, 2, strm);

        if (filep->len < sizeof(UCHAR) * newCnt) return false;
        // NEW_DATA
        for (int idx = 0; idx < newCnt; ++idx)
        {
            numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-10s [%5d] %-3s ", filep->foff, STR4fields[46].name, idx, STR4fields[46].datap->name);
            strm.write(recBuf, numBytes);
            ScanUChar(filep, 1, strm);
        }

        if (filep->len < sizeof(USHORT)) return false;
        // PAT_CNT
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[47].name, STR4fields[47].datap->name);
        strm.write(recBuf, numBytes);
        USHORT patCnt = ScanUShort(filep, 2, strm);

        if (filep->len < sizeof(USHORT) * patCnt) return false;
        // PAT_NUM;
        for (int idx = 0; idx < patCnt; ++idx)
        {
            numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-10s [%5d] %-3s ", filep->foff, STR4fields[48].name, idx, STR4fields[48].datap->name);
            strm.write(recBuf, numBytes);
            ScanUShort(filep, 2, strm);
        }

        if (filep->len < sizeof(USHORT)) return false;
        // BPOS_CNT
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[49].name, STR4fields[49].datap->name);
        strm.write(recBuf, numBytes);
        USHORT bposCnt = ScanUShort(filep, 2, strm);

        if (filep->len < sizeof(ULONG) * bposCnt) return false;
        // BIT_POS
        for (int idx = 0; idx < bposCnt; ++idx)
        {
            numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-10s [%5d] %-3s ", filep->foff, STR4fields[50].name, idx, STR4fields[50].datap->name);
            strm.write(recBuf, numBytes);
            ScanULong(filep, 4, strm);
        }

        if (filep->len < sizeof(USHORT)) return false;
        // USR1_CNT
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[51].name, STR4fields[51].datap->name);
        strm.write(recBuf, numBytes);
        USHORT usr1Cnt = ScanUShort(filep, 2, strm);

        if (filep->len < sizeof(ULONG) * usr1Cnt) return false;
        // USR1
        for (int idx = 0; idx < usr1Cnt; ++idx)
        {
            numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-10s [%5d] %-3s ", filep->foff, STR4fields[52].name, idx, STR4fields[52].datap->name);
            strm.write(recBuf, numBytes);
            ScanULong(filep, 4, strm);
        }

        if (filep->len < sizeof(USHORT)) return false;
        // USR2_CNT
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[53].name, STR4fields[53].datap->name);
        strm.write(recBuf, numBytes);
        USHORT usr2Cnt = ScanUShort(filep, 2, strm);

        if (filep->len < sizeof(USHORT) * usr2Cnt) return false;
        // USR2
        for (int idx = 0; idx < usr2Cnt; ++idx)
        {
            numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-10s [%5d] %-3s ", filep->foff, STR4fields[54].name, idx, STR4fields[54].datap->name);
            strm.write(recBuf, numBytes);
            ScanUShort(filep, 2, strm);
        }

        if (filep->len < sizeof(USHORT)) return false;
        // USR3_CNT
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[55].name, STR4fields[55].datap->name);
        strm.write(recBuf, numBytes);
        USHORT usr3Cnt = ScanUShort(filep, 2, strm);

        if (filep->len < sizeof(UCHAR) * usr3Cnt) return false;
        // USR3
        for (int idx = 0; idx < usr3Cnt; ++idx)
        {
            numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-10s [%5d] %-3s ", filep->foff, STR4fields[56].name, idx, STR4fields[56].datap->name);
            strm.write(recBuf, numBytes);
            ScanUChar(filep, 1, strm);
        }

        if (filep->len < sizeof(USHORT)) return false;
        // TXT_CNT
        numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-18s %-3s ", filep->foff, STR4fields[57].name, STR4fields[57].datap->name);
        strm.write(recBuf, numBytes);
        USHORT txtCnt = ScanUShort(filep, 2, strm);

        // USER_TXT
        if (filep->len < utxSize * txtCnt) return false;
        for (int idx = 0; idx < txtCnt; ++idx)
        {
            numBytes = snprintf(recBuf, sizeof(recBuf), "%12lx: %-10s [%5d] %-3s ", filep->foff, STR4fields[58].name, idx, STR4fields[58].datap->name);
            strm.write(recBuf, numBytes);
            ScanString(filep, utxSize, strm);
        }

        // success if there are no more bytes to read
        return filep->len == 0;
    }
}


void dump_STR_record(FileDesc * filep)
{
    stringstream ss;
    ss.str("");
    off_t savedFoff = filep->foff;
    UCHAR * savedNextp = filep->nextp;
    USHORT savedLen = filep->len;
    static bool bCorruptStdFile = false;
    // first try the correct way
    if (!bCorruptStdFile && dump_STR_record_helper(filep, ss, false))
    {
        cout << ss.str();
    }
    // if it fails, try ignoring FMU_FLG bits
    else
    {
        filep->foff = savedFoff;
        filep->nextp = savedNextp;
        filep->len = savedLen;
        ss.str("");
        if (dump_STR_record_helper(filep, ss, true))
        {
            bCorruptStdFile = true;
            cout << ss.str();
        }
        else
        {
            cerr << "Error parsing STR record" << std::endl;
        }
    }
}

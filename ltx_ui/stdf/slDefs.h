/*
 *  slDefs.h  --  STDF file lister common definitions
 *
 *  Revision History:
 *  ~~~~~~~~~~~~~~~~~
 *
 *  02-05-17    phu     Alignment proj: Disabled ALIGN_WORD/ALIGN_BYTE
 *                      macros in struct defs.
 *  99-10-18    lembo   LTXun07084 - Modified to support Nibble data.
 *  96-03-06    lembo   SPR 6231 - Modified to work with STDF version 3 and 4.
 *  96-03-05    lembo   SPR 6231 - Modified Scan routines to return a short.
 *                      Need for STDF V4 for returning array lengths.
 *  96-03-05    lembo   SPR 6231 - Added flag and cfield to FieldType. This
 *                      is used to describe STDF V4 fields.
 *  95-09-19    nonny   SPR 7131 - Removed ConvertTest() and Error()
 *  95-09-07    nonny   SPR 7131 - Added ConvertTest and Error()
 *  95-06-22    nonny   Made changes for apollo 6.9 and Sun gcc compilers:
 *                      Removed va_list, va_start, va_end, and va_arg - 
 *                      available in stdarg.h.  Add ALIGN_WORD and ALIGN_BYTE to
 *                      structs for correct struct alignment on Suns
 *  20-Jun-91   JCC     Created
 */

#include <STDFV4_formatter_classes.hxx>
#include <iostream>

/*	These make life easier
*/
typedef unsigned char	UCHAR;
typedef unsigned short	USHORT;
typedef unsigned int	ULONG;
typedef int		BOOL; 
typedef unsigned long long QLONG;


/*	Describes the current file
*/
typedef struct
    {
    const char	*name /*ALIGN_WORD*/;			/* File name */
    int		fd /*ALIGN_WORD*/;			/* File descriptor (handle) */
    off_t	foff /*ALIGN_WORD*/;			/* Equivalent file offset - lseek/etc use off_t for this type */
    UCHAR	*nextp /*ALIGN_WORD*/;			/* Pointer into memory buffer */
    USHORT	len /*ALIGN_WORD*/;			/* Bytes remaining in buffer */
    } FileDesc;


/*	Type of each different kind of field's contents
*/
typedef struct
    {
    const char	*name /*ALIGN_W0RD*/;			/* Data type name */
    const char	*longname /*ALIGN_W0RD*/;		/* Expanded type name */
    USHORT	(*funp)(FileDesc *filep, UCHAR size, std::ostream & strm) /*ALIGN_W0RD*/;	/* Handler function */
    UCHAR	size /*ALIGN_BYTE*/;			/* Sizeof(object) or zero for variable size */
    } DataType;


/*	Describes the fields in an STDF V3 or V4 record
*/
typedef struct
    {
    const char	  *name /*ALIGN_W0RD*/;			/* Field name */
    DataType  *datap /*ALIGN_W0RD*/; 		/* Field type */
    UCHAR      flag /*ALIGN_BYTE*/;         /* Is field reg=0|count=1|array=2 */ 
    const char      *cfield /*ALIGN_W0RD*/;       /* if count, for what field */
    } FieldType;


/*	Describes the record name and count
*/
typedef struct
    {
    char    name[10] /*ALIGN_W0RD*/; /* Field name */
    USHORT  cnt /*ALIGN_W0RD*/;      /* Field data */
    } FieldCount;


/*	Describes the different record types
*/
typedef struct
    {
    const char	*name /*ALIGN_W0RD*/;			/* Record name */
    UCHAR	rec_typ /*ALIGN_BYTE*/;		/* STDF record group */
    UCHAR	rec_sub /*ALIGN_BYTE*/;		/* STDF record type within group */
    FieldType	*fieldp /*ALIGN_W0RD*/;		/* Pointer to array of FieldType */
    USHORT	reqnum /*ALIGN_W0RD*/;			/* Number of required leading fields */
    STDF_REC_TYPE typ;
    } RecordType;


extern	USHORT	ScanString(FileDesc *filep, UCHAR size, std::ostream & strm = std::cout);
extern	USHORT	ScanBinary(FileDesc *filep, UCHAR size, std::ostream & strm = std::cout);
extern	USHORT	ScanChar(FileDesc *filep, UCHAR size, std::ostream & strm = std::cout);
extern	USHORT	ScanShort(FileDesc *filep, UCHAR size, std::ostream & strm = std::cout);
extern	USHORT	ScanLong(FileDesc *filep, UCHAR size, std::ostream & strm = std::cout);
extern	USHORT	ScanUChar(FileDesc *filep, UCHAR size, std::ostream & strm = std::cout);
extern  USHORT  ScanNibble(FileDesc *filep, UCHAR size, std::ostream & strm = std::cout);
extern	USHORT	ScanUShort(FileDesc *filep, UCHAR size, std::ostream & strm = std::cout);
extern	USHORT	ScanULong(FileDesc *filep, UCHAR size, std::ostream & strm = std::cout);
extern	USHORT	ScanQLong(FileDesc *filep, UCHAR size, std::ostream & strm = std::cout);
extern	USHORT	ScanFloat(FileDesc *filep, UCHAR size, std::ostream & strm = std::cout);
extern	USHORT	ScanDouble(FileDesc *filep, UCHAR size, std::ostream & strm = std::cout);
extern	USHORT	ScanBef(FileDesc *filep, UCHAR size, std::ostream & strm = std::cout);

extern	RecordType *LookUpTable;
extern	RecordType	Ver3RecTable [];
extern	RecordType	Ver4RecTable [];

extern  BOOL ConvertTest;

extern  void    Error(const char *fmt, ...);

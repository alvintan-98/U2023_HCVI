#ifndef PAT_FILE_STRUCTS_H
#define PAT_FILE_STRUCTS_H

#define SKIP_AFTER_LINE 10
#define SKIP_AFTER_WORD 8
#define VECTOR_BLOCK_SIZE 1024 /*  See section 8.0 of enVision Pattern File Spec, */
#define SIGNALS_PER_RANK    32 /*  See Hardware Register Manual for DPDAT & CPDAT  */

/**** SunOS CC 2.0 compiler wanted the struct types defined as :
 *		typedef struct name_of_some_kind { } typename; 
 *	instead of :
 *		typedef struct {} typename;
 *	It looks like an anonymous object overload in the compiler.
 *	This file caused WacoTimingRelation.cxx to not compile.
 **** mms Wed Jul 31 21:56:31 PDT 1991 */

typedef enum SECTION_TYPE {
	FILE_HDR_SECTION,
	NAME_POOL_SECTION,
	SIGNAL_NAME_SECTION,
	FILE_NAME_SECTION,
	VECTOR_LABEL_SECTION,
	REFERENCE_SECTION,
	BLOCK_DATA_SECTION,
	SIGNAL_DATA_SECTION,
	APG_MICRO_INSTR_SECTION,
	CPM_MICRO_INSTR_SECTION,
	CPM_MICRO_DATA_SECTION,
	DPM_MICRO_INSTR_SECTION,
	WAVEFORM_PTR_SECTION,
	WAVEFORM_VECTOR_HEADER,
	WAVEFORM_VECTOR_SECTION,
	WAVEFORM_REF_HEADER,
	WAVEFORM_REF_SECTION,
	WAVEFORM_STATIC_SECTION,
	WAVEFORM_EXTERNAL_SECTION,
	STATIC_SECTION,
	COMMENTS_SECTION,
	VECTOR_COMMENT_SECTION
}         SECTION_TYPE;

typedef enum COMMENT_TYPE
{
	GLOBAL_COMMENT,
	ATTACHED_COMMENT,
	FLOATING_COMMENT,
	SYMBOLIC_COMMENT
}         COMMENT_TYPE;

typedef signed int REV;

typedef struct PE_REV
{
	short     X;
	short     Y;
}         PE_REV;

typedef enum LABEL_TYPE
{
	CPM_ADDR,
	DPM_ADDR,
	WCM_ADDR,
	TSSM_ADDR,
	APG_LABEL
}         LABEL_TYPE;

typedef struct	LABEL_DEF_RECORD
{
	signed int      NamePtr;
	LABEL_TYPE Type;
	signed int      Address;
	signed int      Count;
}         LABEL_DEF_RECORD;

typedef struct LABEL_REF_RECORD
{
	signed int      RefLoc;
	signed int      NamePtr;
	signed int      Address;
}         LABEL_REF_RECORD;

typedef struct BLOCK_DATA_RECORD
{
	signed int      StartAddr;
	short     NumVecsInBlk;
	signed int      NextBlk;
	char     *CodeLength;
}         BLOCK_DATA_RECORD;

typedef struct WAVEFORM_DATA_RECORD
{
	signed int      StartAddr;
	signed int      NumVecsInBlk;
	signed int      NextBlk;
}         WAVEFORM_DATA_RECORD;

typedef struct WAVEFORM_DATA_HEADER
{
	signed int      TotalNumVecs;	/* number of waveform vectors (including "holes") */
	signed int      NumVecsUsed;	/* number of waveform vectors (excluding "holes") */
}         WAVEFORM_DATA_HEADER;

typedef struct WAVEFORM_NAME_HEADER
{
	signed int      TotalNumVecs;	/* number of waveform references (including "holes") */
	signed int      NumVecsUsed;	/* number of waveform references (excluding "holes") */
	signed int      TotalNumNames;	/* number of waveform names (including "holes") */
	signed int      NumNamesUsed;	/* number of waveform names (excluding "holes") */
	signed int      NameOffset;/* offset within Name Pool of first waveform name */
}         WAVEFORM_NAME_HEADER;

typedef struct COMMENT_OFFSET_RECORD
{
	signed int      AttachedOffset;
	signed int      FloatingOffset;
	signed int      SymbolicOffset;
}         COMMENT_OFFSET_RECORD;

typedef struct VECTOR_COMMENT_RECORD
{
	signed int      Addr;
	char      Type;
	signed int      Offset;
}         VECTOR_COMMENT_RECORD;

typedef enum MEMORY_TYPE		     /* added to make FILE_HDR compile */
{
	DPM = 0,
	CPM = 1,
	APG = 2
}         MEMORY_TYPE;

/*
 * The following defines the file header structure
 */
typedef struct FILE_HDR
{
	signed int      SubpatName;
	REV       FileRev;
	PE_REV    PatternRev;
	MEMORY_TYPE Type;
	signed int      NameSize;
	signed int      Names;
	signed int      SigNames;
	signed int      SubpatNames;
	signed int      Labels;
	signed int      References;
	signed int      NumCycles;
	signed int      DataBlockSize;
	signed int      DataBlock;
	signed int      WaveformPtrs;
	signed int      WaveformData;
	signed int      WaveformStatic;
/*  signed int WaveformExternal; REMOVED ETI16 */
	signed int      Future;    /* this replaced WaveformExternal in ETI16 */
	signed int      Static;
	signed int      Comments;
	signed int      VectorComments;
}         FILE_HDR;

typedef struct WAVEFORM_REF_DATA
{
	short   VectorRef;	/* waveform vector data reference */
	short   VCFRef;		/* VCF name index from WAVEFORM_NAME_HEADER.NameOffset in
						 * name pool */
}         WAVEFORM_REF_DATA;

typedef struct SUB_PAT_NAMES
{
	char*	PatName;
	signed int	PatRevNo;
}	SUB_PAT_NAMES;
#endif

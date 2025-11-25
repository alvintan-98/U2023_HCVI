/******************************************************************************/
/*                                                                            */
/*    defs.h                                                                  */
/*                                                                            */
/*    Copyright (c) Tektronix Inc, 1989, All Rights Reserved                  */
/*    Copyright (c) 1991 Credence Systems Corp.                               */
/*                                                                            */
/*    Initial Version 08-10-89                                                */
/*                                                                            */
/******************************************************************************/
#pragma once

#define	VERSION_NUMBER	1

/*	COMPATIBILITY is defined iff compiling for limited backward	      */
/*  compatibility with preliminary versions of ADIF			      */
#define COMPATIBILITY


/******************************************************************************/
/*									      */
/*			NUMBER REPRESENTATIONS -			      */
/*									      */
/*		AS APPROPRIATE FOR CLIENT PROGRAM			      */
/*									      */
/******************************************************************************/

/******************************************************************************/
/*									      */
/*		Number representations for other than CURVE data	      */
/*									      */
/******************************************************************************/


typedef int 	Integer;	/* std internal representation for integer */
typedef double	Float;	/* std internal representation for real */

typedef Float  CurveNumber;	/* std internal representation for CURVE data */
								/* MUST be one of either Integer or Float */
#define	INTEGERTYPE	1
#define	FLOATTYPE	0
#define CurveNumberType	FLOATTYPE
								/* must be compatible with CurveNumber */

/*	The following constants are defined as part of the ANSI C standard    */

#if !defined(__STDC__) && !defined(vms)
#  define INT_MAX		2147483647	/* largest value of type int */
#  define INT_MIN	   -2147483647	/* smallest value of type int */

#  define LONG_MAX	2147483647L	/* largest value of type int  */
#  define LONG_MIN   -2147483647L	/* least value of type int  */

#  define FLT_MAX_10_EXP	38		/* largest (int)x s.t. 10**x <= FLT_MAX */
#  define FLT_MIN_10_EXP -37		/* least (int)x s.t. 10**x >= FLT_MAX */
#  define FLT_MAX 	1.7e+38 	    /* max value */

#  define DBL_MAX_10_EXP	308		/* largest (int)x s.t. 10**x <= DBL_MAX */
#  define DBL_MIN_10_EXP -307		/* least (int)x s.t. 10**x >= DBL_MAX */
#  define DBL_MAX 	1.7976931348623158e+308 /* max value */
#endif

#ifndef MAXDOUBLE
#  define MAXDOUBLE FLT_MAX
#endif

/*	The following must be consistent with types Integer and Float	      */

#define MaxInt	INT_MAX		/* 2^31 - 1 for the Motorola 68020 */
#define	MinInt	INT_MIN		/* -2^31 for the Motorola 68020 */

/*
 * largest power of 10 <= max Float value
 */

#ifdef vms
#  define ExpMax	37             /* VaxC defines FLT_MAX_10_EXP with as +37 */
                                   /* in float.h which causes the compiler to */
                                   /* complain because it doesn't handle      */
                                   /* uniary +                                */
#else
#  define ExpMax	FLT_MAX_10_EXP
#endif

#define	ExpMin	FLT_MIN_10_EXP	/* largest power of 10 <= max Float value */

/******************************************************************************/
/*									      */
/*		Number representation for CURVE data		 	      */
/*									      */
/******************************************************************************/

/******************************************************************************/
/*									      */
/*				TOKEN VALUES				      */
/*									      */
/******************************************************************************/


/******************************************************************************/
/*									      */
/*		Predefined Identifiers, Token values			      */
/*									      */
/******************************************************************************/

#define	ADIF		1
#define	AMPLITUDE	2
#define AREA		129
#define	BODE		3
#define	BY		4
#define CAREA		130
#define	CHECKTYPE	5
#define CMEAN		126
#define	COMPLEX		6
#define CRMS		128
#define	CURVE		7
#define DATA		8
#define DATAWIDTH	132
#define	DATE		9
#define	DAT		100
#define	DELTA		10
#define	DEPENDENT	11
#define	DESIGN		12
#define	DEVIATION	13
#define DIMENSION	14
#define	ENCODE		17
#define	ENVELOPE	18
#define	FALL		19
#define FHIGH		121
#define FLOW		122
#define FMID 		123
#define	EOAA		22
#define	FORMAT		23
#define	FOVERSHOOT	24
#define FPRESHOOT	125
#define	FREQUENCY	26
#define	FUNCTION	27
#define	FUNDERSHOOT	28
#define	FUN		101
#define HCROSS		112
#define	HIGH		107
#define	HIRANGE		29
#define	HISTORY		30
#define HPCT		115
#define	ID		31
#define IDENTIFY	32
#define	INDEPENDENT	33
#define	INDEX		34
#define	IND		102
#define	IMAGINARY	35
#define	LABEL		36
#define LCROSS		114
#define	LOCATION	38
#define	LOWER		39
#define	LOWRANGE	40
#define	LOW		103
#define LPCT		117
#define	MAGNITUDE	41
#define	MAXIMUM		42
#define MCROSS		113
#define	KMEAN		43
#define	MEASUREMENTS	44
#define MEA		133
#define	METHOD		46
#define	MINIMUM		47
#define MPCT		116
#define	NAME		48
#define NDUTYFACTOR	111
#define	NOTE		49
#define	NOVALUE		50	
#define	NUMBER		51
#define NWIDTH		109
#ifdef VXWORKS
#undef OFFSET
#endif
#define	OFFSET		52
#define ORDER		53
#define	OVERRANGE	54
#define	PCTTAPER	55
#define PDUTYFACTOR	110
#define PEAKTOPEAK	131
#define	PERIOD		56
#define	KPHASE		57
#define	KPOLAR		58
#define	PROJECT		59
#define	PULSE		61
#define PWIDTH		108
#define	KREAL		64
#define	REMARK		65
#define	RESOLUTION	66
#define RHIGH		118
#define	RISE		67
#define RLOW		119
#define RMID		120
#define RMS		127
#define	ROVERSHOOT	69
#define RPRESHOOT	124
#define	RUNDERSHOOT	71
#define	SCALE		72
#define	SEQUENCE	73
#define	SERIES		74
#define	SINE		75
#define	SIZE		76
#define	SMITH		77
#define	START		78
#define	STATISTICS	79
#define	STA		105
#define	STD		80
#define	STOP		81
#define	SUMCHECK	82
#define	SYMMETRY	83
#define	TAPER		84
#define	TECHNICIAN	85
#define	TEST		86
#define	THRESHOLD	87
#define	TIME		88
#define	TYPE		89
#define	TRACE		90
#define	UPPER		91
#define	UNDERRANGE	92
#define	UNITS		93
#define	UUT		94
#define	VALUES		95
#define	VARIANCE	96
#define	KVERSION		97
#define	VIEW		98


/******************************************************************************/
/*									      */
/*			Other Token values				      */
/*									      */
/******************************************************************************/

#define LPAREN		2000
#define RPAREN		2001
#define COMMA		2002
#define EQUALS		2003
#define COLON		2009
#define	INTEGER		2004
#define STRING		2005
#define	FLOATING_PT	2006
#define HEX_BITNUM	2007
#define BLOCK_DATA	2008
#define ERROR_TOKEN	3000

#define	END_OF_INPUT	-1


/******************************************************************************/
/*									      */
/*				Enumerated Sets				      */
/*									      */
/******************************************************************************/

/***************************** ORDER Block BY keyword *************************/
#define	TUP	1000			/* default value */
#define	DIM	1001

/******************************************************************************/

/************************** ENCODE Block FORMAT keyword ***********************/
#define INT8	1003			/* default value */
#define	INT16	1004
#define	INT32	1005
#define	INT64	1006
#define SINT16	1007
#define SINT32	1008
#define SINT64	1009
#define IFP32	1010
#define IFP64	1011
#define SFP32	1012
#define SFP64	1013
#define SHB32	1014
#define SHB64	1015
#define HFP32	1016
#define HFP64	1017
/******************************************************************************/

/*********************** DIMENSION Block TYPE keyword *************************/
#define	IMPLICIT	1018
#define IMP		1019
#define EXPLICIT	1020
#define KEXP		1021
/******************************************************************************/

/*********************** CURVE Block CHECKTYPE keyword ************************/
#ifdef COMPATIBILITY
#define	SUM8	1022
#endif
#define CRC16	1024			/*default value */
#define CCITT	1025
#define SUM16	1026
/******************************************************************************/

/*************************** SINE Block UNITS keyword *************************/
#define DEG	1027			/* default value */
#define GRA	1028
#define KRAD	1029
/******************************************************************************/


/*************************	Default values	*******************************/
#define	BY_default		TUP
#define FORMAT_default		INT8
#define CHECKTYPE_default	CRC16
#define UNITS_default		DEG
/******************************************************************************/

#ifdef VXWORKS
#undef ERROR
#endif
#ifdef WIN32
#undef ERROR
#endif
#define ERROR		-1	/* used to indicate an error in a field */
#define	FLOAT		0
#define	INT		1
#define	NOT_DEFINED	2	/* used to indicate an undefined numeric tag */

#define NO_LABEL	-2	/* used to indicate a missing optional label */
#define NO_VALUE	-2	/* used to indicate no value in a +NR1 field */


/*************************** Error levels *************************************/
/*#define	WARNING	1*/
/*#define	SEVERE	2*/
/*#define	FATAL	3*/
/******************************************************************************/


/*********** Constant used by the logarithm/exponential dsp functions *********/
#define LOG_OF_ZERO	(-60.0)

/******************************************************************************/
/*									      */
/*	Internal representations of data				      */
/*									      */
/******************************************************************************/

#define	HASH_TABLE_SIZE	239	/* must be a prime number */
#define MAX_DIMENSIONS	64

typedef union number {
	Integer	integer;
	Float	real;
	}	Number;

typedef struct numeric {
	Number	value;
	int  	tag;		/* either FLOAT, INT, NOT_DEFINED  or ERROR */
	}	Num, *Numeric;

typedef Integer	NR1;
typedef int		Encoded;	/* hash value of names and labels */
typedef char	*Units;		/* string value for units */
typedef int		Enumerated_Set;

typedef struct date {
	Integer	year;
	Integer	month;
	Integer	day;
	}	Date, *Date_ptr;

typedef struct time {
	Integer	hours;
	Integer	minutes;
	Float	seconds;
	}	Time, *Time_ptr;

typedef struct label_entry {
	char		*name;
	unsigned int	isAdif		: 1;
	unsigned int	isDimension	: 1;
	unsigned int	isTrace		: 1;
	unsigned int	isView		: 1;
	unsigned int	isData		: 1;
	unsigned int	isPulse		: 1;
	unsigned int	isSine		: 1;
	unsigned int	isStatistics	: 1;
	unsigned int	isMeasurement	: 1;
	} LabelEntry, *LabelTable;

typedef struct dim_entry {
	int 			size;	/* actual number of values for explicit dim */
	Enumerated_Set	format;	/* for reading & writing as binary values */
	Encoded			id;		/* hash encoding of dimension id */
	} ExplicitDimensionEntry, *ExplicitDimensionTable;

typedef struct std_data {
	char		*note;		/* String-255	*/
	int  		version;	/* positive	*/
	}	Std, *Std_ptr;

typedef struct note_data_value {
	char			*note;
	struct note_data_value	*next;
	}	NoteValue, *NoteValue_ptr;

typedef struct remark_data {
	NoteValue_ptr		noteList;
	}	Remark, *Remark_ptr;

typedef struct string32_data {
	char			*string32;
	struct string32_data	*next;
	}	String32, *String32_ptr;

typedef struct identify_data {
	char			*note;		/* String-255	*/
	char			*name;		/* String-32	*/
	String32_ptr	technicianList;
	char			*project;	/* String-32	*/
	Date_ptr		date0,date1;
	Time_ptr		time0,time1;
	char			*uut_name;	/* String-32    */
	String32_ptr	uut_idList;
	String32_ptr	uut_designList;
	char			*test_name;	/* String-32    */
	char			*test_series;	/* String-32	*/
	String32_ptr	test_numberList;
	String32_ptr	historyList;
	}	Identify, *Identify_ptr;

typedef struct encode_data {
	char			*note;		/* String-255	*/
	Enumerated_Set	format;		/* default INT8	*/
	Numeric			novalue;
	Numeric			overrange;
	Numeric			underrange;
	Numeric			hirange;
	Numeric			lowrange;
	Numeric			resolution;	/* positive	*/
	Numeric			datawidth;	/* positive	*/
	}	Encode, *Encode_ptr;

typedef struct dimension_data {
	Encoded			label;		/* dimension label	*/
	char			*note;		/* String-255	*/
	char			*name;		/* String-32	*/
	Enumerated_Set	type;
	Numeric			scale;		/* default 1.0	*/
	Numeric			offset;		/* default 0.0	*/
	int 			size;		/* positvie	*/
	Units			units;
	Encode_ptr		encode;
	struct dimension_data	*next;
	}	Dimension, *Dimension_ptr;

typedef	struct independent_data {
	Encoded		label;
	int 		start;		/* positive	*/
	int 		stop;		/* positive	*/
	struct independent_data	*next;
	}	Independent, *Independent_ptr;

typedef	struct dependent_data {
	Encoded			label;
	struct dependent_data	*next;
	}	Dependent, *Dependent_ptr;

typedef struct trace_data {
	Encoded			label;		/* trace label	*/
	char			*note;		/* String-255	*/
	char			*name;		/* String-32	*/
	char			*symmetry;	/* String-8	*/
	int  				numDimensions;
	Independent_ptr	independentList;
	Dependent_ptr	dependentList;
	struct trace_data	*next;
	}	Trace, *Trace_ptr;

typedef struct view_data {
	Encoded			label;		/* view label	*/
	char			*note;		/* String-255	*/
	char			*name;		/* String-32	*/
	int  			viewType;	/* one of:	*/
	union {
		struct {			/* ENVELOP	*/
			Encoded	upper;
			Encoded	lower;
			Encoded	function;
			} envelope;
		struct {			/* COMPLEX	*/
			Encoded	real;
			Encoded	imaginary;
			} complex;
		struct {			/* POLAR	*/
			Encoded	magnitude;
			Encoded	phase;
			} polar;
		struct {			/* BODE		*/
			Encoded	magnitude;
			Encoded	phase;
			} bode;
		struct {			/* SMITH	*/
			Encoded	frequency;
			Encoded	real;
			Encoded	imaginary;
			} smith;
		} viewData;
	struct view_data	*next;
	}	View, *View_ptr;

typedef struct order_data {
	char			*note;		/* String-255	*/
	Enumerated_Set		by;		/* default TUP	*/
	}	Order, *Order_ptr;

typedef struct delta_dimension {
	Encoded			label;		/* dimension label */
	Numeric			scale;
	Numeric			offset;
	int 			size;		/* positive	*/
	struct delta_dimension	*next;
	}	DeltaDimension, *DeltaDimension_ptr;

typedef struct delta_data {
	DeltaDimension_ptr	dimensionList;
	Date_ptr		date0,date1;
	Time_ptr		time0,time1;
	char			*note;		/* String-255	*/
	}	Delta, *Delta_ptr;

typedef struct curve_data {
	char			*name;		/* String-32	*/
	NR1 			sumcheck;
	Enumerated_Set		checktype;	/* default SUM16 */
/******************************************************************************/
/*	values are the responsibility of the client through the interface     */
/*  of the function calls (defined in functs.c):			      */
/*	void		allocateForDimension(dimension,requestedSize)	      */
/*	CurveNumber     *new_CurveValues(requestedSize, actualSize)	      */
/*	void		putValue(dimension,index,v)			      */
/*	curveNumber	getValue(dimension,index)			      */
/******************************************************************************/
	int 			count;		/* number of values */
	Enumerated_Set	order;		/* TUP or DIM */
	int 			dimensionSize;
	int  				numExplicitDimensions;
	char			*note;		/* String-255	*/
	Enumerated_Set	format;		/* from relevant ENCODE block */
	}	Curve, *Curve_ptr;

typedef struct pulse_data {
	Encoded			label;		/* pulse label	*/
	char			*name;		/* String-32	*/
	Encoded			traceLabel;
	char			*method;	/* String-8	*/
	Numeric			high;
	Numeric			low;
	Numeric			amplitude;
	Numeric			pWidth;		/* positive	*/
	Numeric			nWidth;		/* positive	*/
	Numeric			pDutyFactor;	/* positive	*/
	Numeric			nDutyFactor;	/* positive	*/
	Numeric			period;		/* positive	*/
	Numeric			rise;		/* positive	*/
	Numeric			fall;		/* positive	*/
	Numeric			hCross;
	Numeric			mCross;
	Numeric			lCross;
	Numeric			hPct;		/* positive */
	Numeric			mPct;		/* positive */
	Numeric			lPct;		/* positive */
	Numeric			rHigh;
	Numeric			rMid;
	Numeric			rLow;
	Numeric			fHigh;
	Numeric			fMid;
	Numeric			fLow;
	Numeric			rOvershoot;
	Numeric			rUndershoot;
	Numeric			rPreshoot;	
	Numeric			fOvershoot;
	Numeric			fUndershoot;
	Numeric			fPreshoot;	
	char			*eoaa;		/* String-8	*/
	char			*note;		/* String-255	*/
	struct pulse_data	*next;
	}	Pulse, *Pulse_ptr;

typedef struct values_data {
	NR1 			order;		/* positive	*/
	Numeric			amplitude;	/* non-negative */
	Numeric			frequency;	/* positive	*/
	Numeric			phase;
	struct values_data	*next;
	}	Values, *Values_ptr;

typedef struct sine_data {
	Encoded			label;		/* sine label	*/
	char			*name;		/* String-32	*/
	Encoded			traceLabel;
	char			*taper;		/* String-8	*/
	Numeric			pcttaper;
	Numeric			threshold;
	Enumerated_Set		units;
	Values_ptr		valuesList;
	char			*note;		/* String-255	*/
	struct sine_data	*next;
	}	Sine, *Sine_ptr;

typedef struct statistics_data {
	Encoded			label;		/* statistics label	*/
	char			*name;		/* String-32	*/
	Encoded			traceLabel;
	Numeric			maximum;
	Numeric			minimum;
	Numeric			mean;
	Numeric			cMean;
	Numeric			deviation;	/* positive	*/
	Numeric			variance;
	Numeric			rms;
	Numeric			cRms;
	Numeric			area;
	Numeric			cArea;
	Numeric			peakToPeak;
	char			*note;		/* String-32	*/
	struct statistics_data	*next;
	}	Statistics, *Statistics_ptr;

typedef struct location_data {
	Encoded			label;
	int  			index;
	struct location_data	*next;
	}	Location, *Location_ptr;

typedef struct measurements_data {
	Encoded			label;		/* measurements label	*/
	char			*name;		/* String-32	*/
	Units			units;
	char			*type;		/* String-8	*/
	Encoded			traceLabel;
	Location_ptr	locationList;
	int 			valuesSize;	/* size of following array */
	Numeric			*values;	/* pointer to an array	*/
	char			*note;
	struct measurements_data *next;
	}	Measurements, *Measurements_ptr;

typedef struct data_data {
	Encoded			label;		/* data label	*/
	char			*note;		/* String-255	*/
	Delta_ptr		delta;
	Curve_ptr		curve;
	Pulse_ptr		pulseList;
	Sine_ptr		sineList;
	Statistics_ptr		statisticsList;
	Measurements_ptr	measurementsList;
	struct data_data	*next;
	}	Data, *Data_ptr;

typedef struct adif_data {
	Encoded			label;		/* data set label	*/
	LabelEntry		hashTable[HASH_TABLE_SIZE];
	ExplicitDimensionEntry	expDimTable[MAX_DIMENSIONS];
	int  				sizeExpDimTable;
	Std_ptr			std;
	Remark_ptr		remark;
	Identify_ptr	identify;
	Encode_ptr		encode;
	Dimension_ptr	dimensionList;
	Trace_ptr		traceList;
	View_ptr		viewList;
	Order_ptr		order;
	Data_ptr		dataList;
	struct adif_data	*next;
	}	Adif, *Adif_ptr;

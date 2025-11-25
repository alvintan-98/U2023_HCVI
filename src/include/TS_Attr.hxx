#ifndef TS_ATTR_HXX
#define TS_ATTR_HXX
/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

        Module: TS_Attr.hxx

        Created: Don Organ - February 22, 1992

        Bugs:

        Limitations & Side effects:

        Coding and Maintenance Information:
		This is a wrapper class for Tester Specific attributes. It
	handles MCM_Attr (Micromaster), EFM_Attr (Deltamaster), 
	and D100_Attr (Delta Series). It should be considered as the base 
        class for MCM_Attr, EFM_Attr, and D100_Attr (although 
	there are implementation reasons why it can't be implemented as such).

 ***************************************************************************/

#include <tr_typedefs.h>

typedef unsigned int ATTR_VAL[1];
/* Don't want to bring in all of "tester_attributes.h" since
	it has tester dependencies. Doing this as a part of
	the StagedBuild project.  (DVO 9/9/93) */

#include <primitives.h>
#include <mtplib/mtp_endian.hxx>
#include <byteswap.h>
//#include <stage_dependencies.h>

#if PHASE_EV_COM || PHASE_EXEC_LIB | PHASE_EV_LIB | PHASE_TM | PHASE_EXEC_TOOLS | PHASE_EV_TOOLS | PHASE_BUILD_PREP | PHASE_ART

#include <PrimitiveArrays.hxx>
#include <Pgid.hxx>

#endif

/**************************************/
/*                                    */
/* Stuff added from WFDescription.hxx */
/*                                    */
typedef unsigned32 TransMajorId;
typedef int16 TransMinorId;
/*                                    */
/**************************************/

typedef int AttrFieldIndex;
typedef int AttrValueIndex;
typedef int AttrUnaryIndex;
typedef int AttrBinaryIndex;

#define	EVA_VALUE_NOT_VALID	AttrValueIndex(-1)
#define	EVA_FIELD_NOT_VALID	AttrFieldIndex(-1)
#define	EVA_UNARY_NOT_VALID	AttrUnaryIndex(-1)
#define	EVA_BINARY_NOT_VALID	AttrBinaryIndex(-1)

#define EVA_MAX_NUM_ATTRS	3			/* AttrNorm, AttrX2 & AttrMSD */

/***************************************************************************
			ev_AttrSection
 **************************************************************************/
/* Indicates the section of the attribute by functionality */

enum ev_AttrSection {
	AttrNoSection 		= 0x0,
	AttrLevel 		= 0x1,
	AttrDrvFormat 		= 0x2,
	AttrCmpFormat 		= 0x4,
	AttrPatSelect 		= 0x8,
	AttrDrvMap 		= 0x10,
	AttrCmpMap 		= 0x20,
	AttrDrvLoSpeed		= 0x40,
	AttrCmpLoSpeed		= 0x80,
	AttrCalSection		= 0x100,

	AttrWcmSection		= (AttrDrvFormat | AttrCmpFormat | AttrPatSelect),
	AttrMapSection		= (AttrDrvMap | AttrCmpMap),
	AttrLSSection		= (AttrDrvLoSpeed | AttrCmpLoSpeed),
	AttrWFSection		= (AttrWcmSection | AttrMapSection),
	AttrAliasSection	= (AttrWFSection | AttrLevel),
	AttrAIOSection		= (AttrLSSection | AttrCalSection)
};

/***************************************************************************
			ev_AttrSyncType
 **************************************************************************/
// Note : These enums are numbered, as they are used as index into static array
//        in Vx500/Vx4_WFCompiler.cxx for static TG assignment table.
// May17,04 When increasing elements in enum please update corresponding bit-fields as well.

enum ev_AttrSyncType {
	AttrNonSync       = 0,
	AttrSingleSync    = 1,
	AttrDualSync      = 2,
	AttrAlternateSync = 3
};

/***************************************************************************
			ev_AttrSyncMode
 **************************************************************************/

// May17,04 When increasing elements in enum please update corresponding bit-fields as well.
enum ev_AttrSyncMode {
	AttrSyncGated,			/* Gated at T0 */
	AttrSyncFreeRun,		/* Asynchronous, stops at end of pattern */
	AttrSyncContinuous		/* FreeRun that continues until reset */
};

enum ev_SourceSyncMode {
    EVs_NonSS           = 0x0000000,
    EVs_SS_SDR_Mode1    = 0x0000001,    /* Source Sync SDR mode */
    EVs_SS_DDR_Mode2    = 0x0000002,    /* Source Sync DDR mode2 using user mux mode */
    EVs_SS_DDR_Mode3    = 0x0000004,    /* Source Sync DDR mode3 adjacent tester channel not used by the user */
    EVs_SS_DDR_Mode4    = 0x0000008,    /* Source Sync DDR mode4 adjacent tester channel pure input */
    EVs_SS_ADJ_Mode3    = 0x0000010,    /* The adjacent pin to Source Sync DDR Mode 3 pin */
    EVs_SS_ADJ_Mode4    = 0x0000020,    /* The adjacent pin to Source Sync DDR Mode 4 pin */

    EVs_SS_VALID        = ( EVs_SS_SDR_Mode1 | EVs_SS_DDR_Mode2 | EVs_SS_DDR_Mode3 | EVs_SS_DDR_Mode4 ),
    EVs_SS_DDR          = ( EVs_SS_DDR_Mode2 | EVs_SS_DDR_Mode3 | EVs_SS_DDR_Mode4 ),
    EVs_SS_DDR_M3M4     = ( EVs_SS_DDR_Mode3 | EVs_SS_DDR_Mode4 ),
    EVs_SS_ADJ_M3M4     = ( EVs_SS_ADJ_Mode3 | EVs_SS_ADJ_Mode4 ),
    EVs_SS_DDR_ADJ_M3M4 = ( EVs_SS_DDR_Mode3 | EVs_SS_DDR_Mode4 | EVs_SS_ADJ_Mode3 | EVs_SS_ADJ_Mode4 )
};
	

#if PHASE_EXEC_LIB | PHASE_EV_LIB | PHASE_EV_COM || PHASE_TM | PHASE_EXEC_TOOLS | PHASE_EV_TOOLS | PHASE_BUILD_PREP | PHASE_ART

/* ***************************************************************************** */
/* *****************************************************************************
   ************** WARNING! REST OF FILE DOES NOT APPEAR ON TPA *****************
   ***************************************************************************** */
/* ***************************************************************************** */
/***************************************************************************
			ev_AttrDestination
 **************************************************************************/
/* Indicates where, in the tester, an attribute is effected. This is used
 *	to segregate the attribute by resources by WACO.
 */

enum ev_AttrDestination {
	AttrFirst = 1100,
	AttrDataControl,
	AttrDR_Enable,
	AttrDR_Format,
	AttrDR_Timing,
	AttrDR_Control,
	AttrCP_Enable,
	AttrCP_Format,
	AttrCP_Timing,
	AttrCP_Control,
	AttrPeriod,
	AttrCalibration,
	AttrLoSpeed,			/* Left for compatibility */
 	AttrPseudo,			/* Something not used by WACO */
	AttrLast
};

const char* ev_DestinationName(ev_AttrDestination);
/* ***************************************************************************** */
/* The EVW_AttrTranslation struct is used by the EVW_WFCell sections to get
   translation information in and out of the TS_Attr. Each tester specific
   attribute needs to support this functionality. */
	struct _PData_{
	    int cinvert;		/* compare invert */
	    int source;			/* pattern source */
	    int direction;		/* pin direction */
	} ;
	struct _Ena_{
	    int enable;			/* enable state */
	} ;
	struct _Fmt_{
	    unsigned32 words[4];
	    TransMinorId TSMinor;
	    TransMinorId TIMinor;
	    short NumTSMinor; 
	    short NumTIMinor; 
	} ;
	struct _Time_{
	    int dummy;			/* ???. Don't know what to do here */
	} ;
	struct _Ctrl_{
	    int ena;			/* master enable */
	    int mux;			/* mux mode selection */
	    int load;			/* load state */
	    int wf_mode;		/* sync mode or not */
	} ;
	struct _Cal_{
	    int cal_pref;		/* calibration preference .. data, I/O, mux */
	} ;

struct EVW_AttrTranslation {
    ev_AttrDestination type;
    int cell_data_value;
    union {
	_PData_ PData;
	_Ena_ Ena;
	_Fmt_ Fmt;
	_Time_ Time;
	_Ctrl_ Ctrl;
	_Cal_ Cal;
    };
};

/*******************************************************************************
		TS_Attr()
 *******************************************************************************/
class MCM_Attr;
class EV_WFDescriptor;
class EV_TranslationEntry;

class TS_Attr {
public:
	struct _s_{			/* The Sun C++ compiler allocates bit-fields from the
							highest bits first. */
			BITFIELD1(
				unsigned int	pad_1		: 32
			)
// May17,04 When changing bit fields. Please make sure there are enough fields for all the elements in the enum.			
			BITFIELD3(
				unsigned int	pad_2		: 29,
				unsigned int	V_attr_type	: 1,    /* Must be 3rd bit of second word - for alignment. */
				unsigned int	attr_type	: 2	/* Must be 1st field in second word - needs to align
									with same field in DNT_Attr, Vx500_Attr, Vx4_Attr and Vx6_Attr */
			)
			BITFIELD1(
				unsigned int	spare_1         :32
			)
			BITFIELD1(
				unsigned int	spare_2         :32
			)
		} ;
	// must be declared before use in Sun C++ 2.1
	 void SetType(ev_AttrType type) { s.attr_type = type & 0x3; s.V_attr_type = 1; }

	TS_Attr()			{ word[0] = 0; word[1] = 0; word[2] = 0; word[3] = 0;  };
	TS_Attr(ev_AttrType type)		{ word[0] = 0; word[1] = 0; word[2] = 0; word[3] = 0; SetType(type); }
	TS_Attr(const TS_Attr&other)	{ word[0] = other.word[0]; word[1] = other.word[1]; word[2] = other.word[2]; word[3] = other.word[3]; };
	TS_Attr(unsigned32 data[4])	{ word[0] = data[0]; word[1] = data[1]; word[2] = data[2]; word[3] = data[3]; };

	TS_Attr&	operator=(const TS_Attr&);
	TS_Attr		operator&(const TS_Attr&);
	TS_Attr		operator|(const TS_Attr&);
	TS_Attr&	operator&=(const TS_Attr&);
	TS_Attr&	operator|=(const TS_Attr&);
	boolean		operator==(const TS_Attr&) const;
	boolean		operator!=(const TS_Attr&) const;
	
	ev_AttrType	AttrType()		const	{ return (ev_AttrType)s.attr_type; };
	boolean		VAttrType()		const	{ return boolean(s.V_attr_type); };
	static const char *	GetTypeName(ev_AttrType);

	const char*	id()			const;
	boolean		Complete(ev_AttrSection);
	char		DriveCalSign ();
	void		DriveCalSign (char);
	boolean		DriveWaveformActive ();
	unsigned32	Word(int index)		const	{ 
		EV_ASSERT0(index >= 0 && index <= 3, "Invalid Index");
		return  (index >=0 && index <= 3 ? word[index] : 0xFFFFFFFF );
	}


	void		DebugDump(FILE *fout = stderr, int indent = 0);

	/* These are used to edit and display contents of Attr */

	void		Substitute(AttrFieldIndex, AttrValueIndex);
	AttrValueIndex	GetValue(AttrFieldIndex);
	

	/* Interface to AttrTable functions */

	AttrFieldIndex	MaxFieldIndex(void);
	const char*	FieldName(AttrFieldIndex);
	const char*	ValueName(AttrFieldIndex,AttrValueIndex);
	AttrValueIndex	FindValueName(AttrFieldIndex, const char*);
	char*		GetLoSpeedAIO();
	ev_AttrDestination	AttrDestination(AttrFieldIndex);

	/* Translation Table interface */

	TransMajorId		DriveMajor() const;
	TransMajorId		CompareMajor() const;

	const char *		DriveTableName();
	const char *		CompareTableName();

	void			ArtTest();

private:
	union {
		unsigned32	word[4];
		_s_ s;
	};


	TS_Attr(unsigned32 word0, unsigned32 word1, unsigned32 word2, unsigned32 word3)
					{ word[0] = word0, word[1] = word1; word[2] = word2, word[3] = word3; };
}; /* class TS_Attr */

extern TS_Attr		EV_TS_Attr_NULL;


/*******************************************************************************
		TS_AttrArray()
 *******************************************************************************/
#define WORDS_PER_ATTR           (sizeof(TS_Attr) / sizeof(int32))
#endif		/* #if PHASE_EXEC_LIB | PHASE_EV_LIB | PHASE_TM | PHASE_EXEC_TOOLS | PHASE_EV_TOOLS | PHASE_BUILD_PREP */

#endif		/* ifndef TS_ATTR_HXX */

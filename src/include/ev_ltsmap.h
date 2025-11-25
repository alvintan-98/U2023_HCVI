#if !defined(EV_LTSMAP_H)
#define EV_LTSMAP_H
/* *****************************************************************************
    Copyright (C) LTX 1991.  All rights reserved.      

    File: ev_ltsmap.h

    Created:  Mark Deome,  Date 10-14-91

    Purpose: Class structure to support Virtual timeset to physical
		timeset mapping.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:

   ***************************************************************************** */

enum evZ_lts_map_t {
  EVz_DRIVE_LTSM,
  EVz_COMPARE_LTSM,
  EVz_PERIOD_LTSM
};

#if !defined(TESTER_CONFIG_H)
#include <tester_config.h>
#endif

/* ***************************************************************************** */
#if defined(TPA)

#if !defined(REG_HANDLER_HXX)
#endif

#include <byteswap.h>

/* ***************************************************************************** */
/* ev_FastMarkerCache class.
	This class is used to cache the marker write values during StoredState
	generation or hardware search generation. It contains a two deminsional
	data structure, markers by tester pins used. Each dimension is dynamically
	allocated and care is taken to only use what memory is needed. This is done
	to protect the HEAP memory in the TPA process as implemented today on the
	68040 based TPA. If this is moved to a virtual memory system, this can be
	relaxed. */

	struct _bits_{
		/* The bit fields are matched to the byte fields below. Be sure to
		   update both together. The bits are used to input the data. The
		   bytes are used to get it back out in the form needed for the
		   Marker Load state machine located in the TGENX. */
		/* First byte */
	    BITFIELD12(
		unsigned int sp1	: 1,
		unsigned int Used	: 1,		/* Is this struct used */
		unsigned int T2E	: 3,		/* T2 event */
		unsigned int T1E	: 3,		/* T1 event */
		    /* Second byte */
		unsigned int sp2	: 4,
		unsigned int OW		: 2,		/* open window bits */
		unsigned int SCM	: 1,		/* sync clock mode bit */
		unsigned int EP		: 1,		/* extended period bit */
		    /* Third byte */
		unsigned int sp3	: 3,
		unsigned int T4E	: 5,		/* T4 event */
		    /* Forth byte */
		unsigned int sp4	: 3,
		unsigned int T3E	: 5		/* T3 event */
	    )
	} ;
	struct _bytes_ {
	    // This isn't exactly a bitfield but the bytes need to be reordered
	    // in the same manner (anything less than 32bit will be filled into
	    // 32bit sections low bit first on LITTLE_ENDIAN)
	    BITFIELD4(
		unsigned char T12Events,	/* Byte 21 in array */
		unsigned char Control,		/* Byte 3 in array */
		unsigned char T4Event,		/* Byte 24 in array */
		unsigned char T3Event		/* Byte 23 in array */
	    )
	} ;

struct ev_NTMarkerCache {
    union {
	_bits_ bits;
	_bytes_ bytes;
    };
    unsigned short Markers[EVc_MAX_TG_MARKERS];	/* Marker value for T1 - T4 */
};

class ev_FastMarkerCache {
    public:
	ev_FastMarkerCache ();
	~ev_FastMarkerCache ();

	void Reset ();					/* Reset to initial constructed value */

	int GetNumLts () const;				/* Number of LTS used */


	int32 Execute ();				/* Generate reload pattern, return pattern ID */
	int32 Execute (int32 Pid);			/* Overlay new information onto reload pattern, return pid */
	void DebugDump () const;			/* Dump the contents of the Cache */
	static boolean ValidLts (int lts);
    private:
	int NumTSUsed;				/* Number of LTS used during recording. */
	int NumPins;				/* Max Number of tester pins. */
	int ActiveLTS;				/* Which LTS is presently active */
	ev_NTMarkerCache *Arr[TOTAL_TIMING_SETS];
	static int FindNumPins ();

	ev_FastMarkerCache (const ev_FastMarkerCache &);		/* Not supported */
	ev_FastMarkerCache &operator = (const ev_FastMarkerCache &);	/* Not supported */
};
inline boolean ev_FastMarkerCache::ValidLts (int lts)	{ return boolean ((lts >= 0) && (lts < TOTAL_TIMING_SETS)); };

extern ev_FastMarkerCache *ev_FMGlobal;		/* Global instance of this class */

boolean ev_FastMarkerLoad (int32 FlowNodeId);	/* Perform a fast marker load of the timing, return TRUE if it executes */
void ev_SetupFastMarkerLoad ();			/* Generates Faster marker load control pattern in CPM memory */

		/* StoredState support */
void ev_ReleaseFastMarkerLoad (int32 FlowNodeId);	/* StoredState interface, used to release pattern resources */
void ev_EnableFastMarkerLoad ();			/* Enable global caching of Fast Marker information */
void ev_UpdateFastMarkerLoad (int32 FlowNodeId);	/* StoredState interface, used to update pattern */
							/* StoredState register interface */
void ev_FastMarkerWriteSS (reg_names reg, int32 t_pin, int32 data, evRegWritePtr WritePtr = NULL);

/* ***************************************************************************** */

#define EVr_ZID_REALLOC_STEP	10		/* amount of steps for reallocation of Zid */
/* ***************************************************************************** */
/* one of these per Zipper ID */

class EV_LtsMap {
    private:
	char **map;						// 2d array of mapping values
	int32 max_pin;						// maximum amount of pins in array
    public:
	EV_LtsMap(int MaxPin);
	~EV_LtsMap();

        int32 GetTimeSet(int Pin, int VLts)		{ return (int32)((signed char)(map[Pin])[VLts]); }
};

/* ***************************************************************************** */
/* one of these per drive, compare, and period */

class EV_LtsMapHolder {
    private:
	EV_LtsMap *ActiveZid;					// active map table
	EV_LtsMap **zid;					// array of map tables
	int max_zid;						// max valid zid
 	int max_indexes;					// allocation count
    public:
	EV_LtsMapHolder();
	~EV_LtsMapHolder();
};

/* ***************************************************************************** */
/* one of these per user context */

class EV_LtsMapGlobal {
    private:
	int32 cxt_id;
	EV_LtsMapHolder *drive_holder;
	EV_LtsMapHolder *compare_holder;
	EV_LtsMapHolder *period_holder;
    public:
	EV_LtsMapGlobal(int32 CxtNum);
	~EV_LtsMapGlobal();
	int32 GetCxtNum()		{ return cxt_id; }
};

/* ***************************************************************************** */
/* one of these per TPA */

class EV_LtsMapGlobalHolder {
    private:
	EV_LtsMapGlobal **maps;
	int NumMaps;
	int NumAllocated;
	EV_LtsMapHolder *ActiveDriveLts;
	EV_LtsMapHolder *ActiveCompareLts;
	EV_LtsMapHolder *ActivePeriodLts;
    public:
	EV_LtsMapGlobalHolder();
	~EV_LtsMapGlobalHolder();
        void DeleteCxt(int32 CxtId);			// Delete a cxt from lookup
	void SetActive(int32 CxtId);			// Activate a cxt

	void SetActiveDriveLts(EV_LtsMapHolder *lts)	{ ActiveDriveLts = lts; }
	void SetActiveCompareLts(EV_LtsMapHolder *lts)	{ ActiveCompareLts = lts; }
	void SetActivePeriodLts(EV_LtsMapHolder *lts)	{ ActivePeriodLts = lts; }
	EV_LtsMapHolder *GetActiveDriveLts()		{ return ActiveDriveLts; }
	EV_LtsMapHolder *GetActiveCompareLts()		{ return ActiveCompareLts; }
	EV_LtsMapHolder *GetActivePeriodLts()		{ return ActivePeriodLts; }
};

extern EV_LtsMapGlobalHolder ev_ltsmap;

#endif /* TPA */

#endif /* ifndef EV_LTSMAP_H */

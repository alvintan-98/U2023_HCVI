#ifndef __EVE_PWTSUPPORT_HXX_
#define __EVE_PWTSUPPORT_HXX_

#include <etic/BaseEtic.hxx>
#include <etic/EVe_Utilities.hxx>
#include <Multisite.hxx>
#include <pattern_load.h>
#include <Pgid.hxx>

/* ***************************************************************************** */

const char *EVe_GetEdgeString (const EVe_EdgeId &eid);
const char *EVe_GetEventString (EV_PWTMarkerEvent);

/* ***************************************************************************** */
/* Waveform Cell info structure */

#define EVe_WFCHandleMask	0x3FFFFFFF
#define EVe_WFCActiveMask	0xC0000000

struct EVe_WFCellHandle {
    unsigned32 Info;

#if !TPA
    void SetActive ();			/* Mark as used by calling service */
    void UnsetActive ();		/* Mark as un-used by calling service */

    unsigned32 GetWFCellId () const;
    boolean IsActive () const;
#endif
};

/* ***************************************************************************** */
/* The following structs keep all the information on the marker setups. This info
   is tester specific so over time, we may need to build it into a superset. This
   is a primitive that should not get too big. */

struct EV_PWTTimesetStruct {
    EV_PWTMarkerEvent Events[EVc_MAX_TG_MARKERS];
    tr_float_t Markers[EVc_MAX_TG_MARKERS];

#if !TPA
    void Init ();			/* resets all events to NoAction, all timing to TR_NO_FLOAT */
    void DebugDump (FILE *fp, int indent = 0) const;
#endif
};
#define EV_PWTMarkerSize	(sizeof (EV_PWTTimesetStruct) / sizeof (int32))

struct EV_PWTUsageStruct {
    EVe_WFCellHandle CellHandle;
    EVe_EdgeId EdgeIds[EVc_MAX_TG_MARKERS];

#if !TPA
    void Init ();			/* resets all Cells to NullCellId and all edges to NoEdges */
    const char *GetCellName () const;		/* Get the name of the cell, Table.Cell */
    const char *GetTableName () const;		/* Get the WFTable name */
    const char *GetCellAliases () const;	/* Get the Alias set for cell, 0/1, L/H, etc. */
    void DebugDump (FILE *fp, int indent = 0) const;
#endif
};

struct EV_PWTTimingStruct {
    EV_PWTTimesetStruct Timesets[TOTAL_TIMING_SETS];	/* Hardware timing information */
    EV_PWTUsageStruct Usage[TOTAL_TIMING_SETS];		/* User usage information */

#if !TPA
    void SetFilterFlags ();
    void ResetFilterFlags ();
    void DebugDump (FILE *fp, int indent = 0) const;
#endif
};

#define EV_PWTTimingSize	(sizeof (EV_PWTTimingStruct) / sizeof (int32))

/* ***************************************************************************** */
/* Class to store information and exeute services */

enum EV_PWTTimesetFilter {
    EVe_NoFilter,
    EVe_FilterBySequence,	/* Turn all used timeset flags back on */
    EVe_FilterByThread,		/* Filter enabled flags down by Thread usage */
    EVe_FilterByPattern		/* Filter enabled flags down by pattern usage */
};

class EV_PWTTimingPinArray {
    public:
	enum PWTTimingStat {
	    Initial = 0x0,
	    PgidDefined = 0x1,
 	    HardwareRead = 0x2,
	    BackupCreated = 0x4,
	    SetupError = 0x8	
	};
	EV_PWTTimingPinArray ();
	EV_PWTTimingPinArray (const EV_PWTTimingPinArray &);
	~EV_PWTTimingPinArray ();

	EV_PWTTimingPinArray &operator = (const EV_PWTTimingPinArray &);
	void ReadHardware ();			/* Just read from the hardware */
	void ReadUsage ();			/* Just read the usage */
	void CreateBackup ();			/* Will transfer stored contents into backup for restore */

	void WriteHardware (int pin_index);	/* Write setup back to hardware on specified pin index */
	EV_PWTTimingStruct *GetTiming (int pin_index) const;

			/* Filter services */

	int GetFilterBySetup (int pin_index, char *flags, int nflags) const;		
						/* Will stuff the flags variable with 0 or 1 representing 
						   the filtered timeset usage */
    private:
	PWTTimingStat Stat;
	EV_Pgid Pgid;
	VIntArray Storage;			/* User variables */
	VIntArray Backup;			/* Initial values to support restore */
};

/* ***************************************************************************** */

#define EVe_PWT_MAX_BUFF_SIZE	(TOTAL_TIMING_SETS * 2)

struct EVe_PWTCommBlock {
    int WPtr;
    int RPtr;
    EV_PWTTimesetStruct Data[EVe_PWT_MAX_BUFF_SIZE];
};

class EVe_PWTSupport : public EVe_BaseEtic {
    public:
	enum PWTStatus {
	    NoErrors,
	    SetupError = 0x1
	};

#if !TPA
	EVe_PWTSupport (	const EV_Pgid &pgid,
				EV_PWTTimingStruct *info,
				int num_pins,
				boolean do_read,
				int start = 0,
				int end = TOTAL_TIMING_SETS - 1 );
#endif /* !TPA */

	virtual void TriggerAfterHook() const;

	int GetStatus () const;

    private:
				/* User container variables */
	EV_Pgid Pgid;
	EV_PWTTimingStruct *Info;
	int NumPins;
	int StartTS;
	int EndTS;
	boolean DoRead;
				/* Internal variables, don't make these too big! */
	PWTStatus Stat;
	volatile int LastWrite;
	volatile boolean Abort;
				/* Communication variables */
	volatile EVe_PWTCommBlock Buff;		/* for sending and getting results from TPA */

	ETIC_DECLARATIONS(EVe_PWTSupport);

#if defined(TPA)
	void ExecuteRead ();
	void ExecuteWrite ();
#endif

};

#if !TPA

void ev_pwt_read_timing (const EV_Pgid &pgid, EV_PWTTimingStruct *data, int ndata, int start_ts, int stop_ts);
void ev_pwt_write_timing (const EV_Pgid &pgid, EV_PWTTimingStruct *data, int ndata, int start_ts, int stop_ts);


#endif /* !TPA */

#endif /* __EVE_PWTSUPPORT_HXX_ */

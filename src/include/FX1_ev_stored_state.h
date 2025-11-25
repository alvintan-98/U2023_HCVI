#ifndef FX1_EV_STORED_STATE_H
#define FX1_EV_STORED_STATE_H

#ifndef EV_STORED_STATE_H
#include <ev_stored_state.h>
#endif

/* ***************************************************************************** */

class ev_FX1_ForceCreateNewTimingSSPattern {
    static boolean ForceCreateNewTimingSSPattern;	/* Global static variable identifying whether to Create new Timing SS pattern or use existing one (for multi-site) */
    boolean CachedForceStatus;
public:
    ev_FX1_ForceCreateNewTimingSSPattern (boolean lForce = TRUE);
    ~ev_FX1_ForceCreateNewTimingSSPattern ();

    static boolean GetForceCreateNewTimingSSPattern ();
};

/* ***************************************************************************** */

const int NUM_BITS_PER_VARIABLE = sizeof (unsigned32) * 8;
const int NUM_CH_PATGEN_ENABLES = TOTAL_WAVEFORM_SETS / NUM_BITS_PER_VARIABLE;
const int NUM_CT_PATGEN_ENABLES = NUM_CH_PATGEN_ENABLES;

class ev_FX1_DPM_SS : public ev_Digital_SS {
    public:
	ev_FX1_DPM_SS ();

	/* Derived methods from ev_Digital_SS */
	virtual ~ev_FX1_DPM_SS ();
	virtual boolean Write (reg_names reg, int32 t_pin, unsigned32 data);
	virtual void Open ();
	virtual boolean Close ();
	virtual void Execute ();
	virtual void Dump (FILE *fp = stderr);

	/* Local methods of the class */
	void	Verify ();	/* Verify what's been written into Cache */
	void    LoadHW (ev_AddrDataFlags *ptr, int array_size, int /* num_entries */, ev_DPM_SS_Load hw_load_mode); 
	int     CalcDPMSize (ev_AddrDataFlags *parse_array, int array_size);
	boolean ValidCache (boolean create = FALSE);	/* Check Cache for NULL - new Cache if NULL and create == TRUE */

	static boolean GenerateSoftwareTGStoredState (int NumWS, int NumTCh);

    private:
	/* Private members */
	int		DPM_Pid;		/* DPM Pattern Id, allocated to store the current StoredState object */
	int		DPMLoadAddr;		/* DPM memory address for allocated DPM_Pid */
	unsigned32 *	SoftwareSS;		/* In case of DPM memory not available, pointer to virtual memory to manage current StoredState object */
	int         	NumSoftwareSSPairs;	/* Number of pairs allocated in virtual memory */
	unsigned32  	CHPatGenTSEnables [NUM_CH_PATGEN_ENABLES];	/* Array to store Enable bits for CH PATGEN StoredState save/restore using PEBIBBMD */
	unsigned32  	CTPatGenTSEnables [NUM_CT_PATGEN_ENABLES];	/* Array to store Enable bits for CT PATGEN StoredState save/restore using PEBIBBMD */

	/* Static member */
	static ev_DigSS_Cache *Cache;
	static VIntArray HwTimingSSPatId;	/* Global array to store the PatId allocated for HW Timing SS */
	static int32 LastHwTimingSSPatAddress;	/* Global variable to store the PatternAddress last used by HW Timing SS */

	/* Static methods */
	static int GetHwTimingSSPatId (int flow_node_id);
	static void SetHwTimingSSPatId (int flow_node_id, int dpm_pid);
	static int ClearHwTimingSSPatId (int dpm_pid);
	static int GetHwTimingSSPatAddress ();
	static void SetHwTimingSSPatAddress (int32 dpm_pattern_addr);

	/* Private methods */
	int CalcSoftwareUsage (ev_AddrDataFlags *ptr, int array_size);
	void SetCHPatGenTSEnable (int ts);
	boolean IsCHPatGenTSEnable (int ts) const;
	ev_FX1_DPM_SS (const ev_DPM_SS &);		/* Copy constructor, Not implemented */
	ev_FX1_DPM_SS &operator= (const ev_DPM_SS &);	/* Assignement operator, Not implemented */
};

/* ***************************************************************************** */

#endif

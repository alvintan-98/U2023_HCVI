#ifndef EV_TM_DPS_HXX
#define EV_TM_DPS_HXX

#include "evPin.hxx"

#include <ev_ActionPacket.hxx>
#include <global_opcodes.h>
#include <dev/VirtArray.h>
#include <Pgid.hxx>

// Help, this is a hack until Cadence files can be directly included by enVision code.
// #include <include/dps_status.h>
#include <tr_typedefs.h>

// Help, this is a hack until Cadence files can be directly included by enVision code.
// The DPS_STATUS struct is located in /vobs/ltx_libs/include/dps_status.h
struct DPS_STATUS
{
	unsigned8   chan_no;    	/* 1-12                           */
	unsigned8   gate;       	/* 0 = off, 1 = on                */
	unsigned8   force_mode; 	/* 0 = voltage, 1 = current       */
	unsigned8   meas_mode;  	/* 0 = voltage, 1 = current       */
	float       force_val;  	/* Value being forced, force_mode */
	                        	/*    determines units [I or V]   */
	float       v_range;    	/* Range of voltage force/meas    */
	float       i_range;    	/* Range of current force/meas    */
	float       max_lim;    	/* compare to limits max val      */
	float       min_lim;    	/* compare to limits min val      */
	float       max_clmp;   	/* High vclamp                    */
	float       min_clmp;   	/* Low vclamp                     */
	float       i_clmp;     	/* Current Clamp                  */
	float       cap;        	/* Cap Load range                 */
	float       meas_val;   	/* Measured Value                 */
	unsigned8   meas_unit;  	/* Units of measure 0 = V 1 = I   */
	unsigned8   filler;     	/* Unused byte for word alignment */
	unsigned16  hs_ls_lf;   	/* HS, LS, LF relay info          */
	unsigned16  hf;         	/* HF relay info                  */
	unsigned16  ripple_mux; 	/* Ripple Mux info                */
	float       ripple_gain;	/* Ripple Mux gain factor         */
};

#define EVd_MAX_RATIO_PARAMS	16
#define EV_NUM_DPS_CRATES	2
#define EV_NUM_DPS_TMS		EV_NUM_DPS_CRATES
#define EV_FIRST_CRATE_INDEX    0
#define EV_SECOND_CRATE_INDEX   1
#define EV_FIRST_CRATE_OFFSET   (1 << EV_FIRST_CRATE_INDEX)
#define EV_SECOND_CRATE_OFFSET  (1 << EV_SECOND_CRATE_INDEX)
#define EV_DPS_CLAMP_UPDATE	0x1
#define EV_DPS_RANGE_UPDATE	0x2


enum ev_DpsSetType {
	ev_NOSETTYPE,
	ev_SSETTYPE,
	ev_CSETTYPE
};

union ev_DpsChannelData {
    unsigned short *ShortPtr;
    unsigned short Short;
    float *FloatPtr;
    float Float;
    unsigned int *LongPtr;
    unsigned int Long;
};

struct ev_DpsChannel {
    int IsPointer;
    ev_DpsChannelData Data;
    ev_DpsChannelData Actual;

    ev_DpsChannel () { IsPointer = -1; }
    void SetActual (unsigned short NewActual) { Actual.Short = NewActual; }
    void SetActual (unsigned int NewActual)  { Actual.Long  = NewActual; }
    void SetActual (float NewActual)          { Actual.Float = NewActual; }
};

enum ev_DpsIV {
    NEITHER,
    CURRENT,
    VOLTAGE
};

struct ev_DpsState {
    unsigned short Flags;
    unsigned short Channel;
    float ForceVVal;
    float ForceIVal;
    float IClampVal;
    float IRange;
    ev_DpsIV ForceType; 
    ev_DpsIV MeasType;
    int Connected;

    void ClearFlags () { Flags = 0; }
    void SetFlags (unsigned short newFlags) { Flags |= newFlags; }
    void InitChannel (unsigned short channel) { Channel = channel; }
    void SetForce (ev_DpsIV Type, float Val, float Range = TR_NO_FLOAT);
    void SetMeas  (ev_DpsIV Type, float Range = TR_NO_FLOAT);
    void SetIClamp (float Clamp);
    void SetConnected (int connected);
    void Restore (ev_DpsState &state);
    void Print ();

  private:
    /* The following Set functions should only be used to restore a cache.
       This is only done to clean up the Restore code.  I anticipated
       having to do some other wierd things while setting the values, but
       so far I have not had to.
    */
    void SetForceVVal     (float val)   { ForceVVal     = val; }
    void SetForceIVal     (float val)   { ForceIVal     = val; }
    void SetIClampVal     (float val)   { IClampVal     = val; }
    void SetIRange        (float val)   { IRange        = val; }
    void SetForceType     (ev_DpsIV iv) { ForceType     = iv; }
    void SetMeasType      (ev_DpsIV iv) { MeasType      = iv; }
};

class ev_DPS_TM {
    public:
	ev_DPS_TM ();
	ev_DPS_TM (const EV_Pgid &);
	~ev_DPS_TM ();
	boolean Send (int force_to_tm = 0);			// Send the action packet to all DPSs in the composite
	boolean SyncToTM ();					// wait for TM to finish
	static int ValidDps(evTestCh dps)
		{ return (((dps >= FirstDps) && (dps <= LastDps)) ? 1 : 0 ); }
	static unsigned short GetChannel (unsigned short Dps)
		{ return ((unsigned short) (Dps - FirstDps + 1)); }

	static void ActivateHead (int head);			// head can be (enVision) 0 or 1 mapping to (DPS) testheads 1 or 2
	static void ConnectCpmu ();				// connect DPS1
	static void DisconnectCpmu ();				// disconnect DPS1

	static void InitDpsLocations(ev_TM_Id *tm_info);
	static void SetClampValues(int Dps, float Clamp);
	static int  GetClampValuesSize() { return (EV_DIM (ClampValues)); }
	static void RestoreCache (unsigned short *states, int sizeofstates); // sizeofstates is size of states in shorts
	static void SetConnected (int Dps, int Val);

	static const int FirstDps;
	static const int LastDps;
	static const int NumDps;

    private:
	ev_ActionPacket AP;					// DPS's brand of Action Packet interface
	VIntArray Storage;					// Results storage as needed for status page read
	VIntArray Addresses;					// Indexed by ps number, contains TM addresses

	ev_DpsChannel DpsChannel;
	ev_DpsChannel IRangeVal;
	ev_DpsChannel GateVal;
	ev_DpsChannel VRangeVal;
	ev_DpsChannel VClampVal_Min;
	ev_DpsChannel VClampVal_Max;
        ev_DpsChannel IClampVal_Max;

	unsigned int NeedsUpdate;
	int  ReadyData (int num_dps, ev_ActionPacket *NewAP = NULL);
	int  AddChannelToAP (ev_ActionPacket &NewAP, unsigned short BaseDps, unsigned short ThisDps, float IRange, int NumConnected);
	int  AddCurrentApForChannel (ev_ActionPacket &NewAP, unsigned short ThisDps, int NumRequired);
	int  DpsConnections ();
	int  AddConnect (ev_ActionPacket &NewAP, unsigned short ThisDps, int needset = 1);
	int  AddDisconnect (ev_ActionPacket &NewAP, unsigned short ThisDps, int needset = 1);
	void CheckRange (unsigned short BaseDps, float IRange, int NumConnected);

	unsigned short GetCurrentPs () const;
	boolean SendGate (int dps, int num_dps);

	static int GetCrateIndex  (unsigned short Dps) { return ((Dps <= 4) ? EV_FIRST_CRATE_INDEX : EV_SECOND_CRATE_INDEX); }
	static int GetCrateOffset (unsigned short Dps) { return ((Dps <= 4) ? EV_FIRST_CRATE_OFFSET : EV_SECOND_CRATE_OFFSET); }

        static float ClampValues[DPS12 - DPS1 + 1];		// Store Clamp Values for each DPS
        static ev_DpsState CacheValues[DPS12 - DPS1 + 1];	// Store Cache Values for each DPS
        static int Connected[DPS12 - DPS1 + 1];			// Store which DPSs are connected

        // Only one TM per crate is supported now, if multiple TMs are needed per crate ev_ActionPacket::Send() must be updated
        static ev_TM_Id TMInfo[DPS12 - DPS1 + 1];		// Keep track of the Crate and slot numbers for each DPS
	static ev_TM_Id AllTMInfo[EV_NUM_DPS_CRATES];		// Single entry for each unique crate number, slot number with DPSs
	static int NumCrates;					// Number of unique Crates/TMs
};

/**************************************************************/
/************************ ALARM SYSTEM DEFINES ****************/
/**************************************************************/

/*    Permanent Alarm ID's      */

#define DPS_MR_ALARM_ID            0x00
#define DPS_MRC_ALARM_ID           0x01
#define DPS_FR_ALARM_ID            0x02
#define DPS_FV_ALARM_ID            0x03
#define DPS_CLMP_ALARM_ID          0x04
#define DPS_VHI_ALARM_ID           0x05
#define DPS_VLO_ALARM_ID           0x06
#define DPS_LIM_ALARM_ID           0x07

#define DPS_PERM_ALARM_MASK        0xFF
#define DPS_NO_PERM_ALARMS         8
#define DPS_PERM_STS_OFFSET        0x30   

/*    Temporary Alarm Data ID's      */

#define DPS_MV_ALARM_ID            0x00
#define DPS_DUP_C_ALARM_ID         0x01
#define DPS_CMP_ALARM_ID           0x02
#define DPS_CB_ALARM_ID            0x03

#define DPS_NO_TEMP_ALARMS         4
#define DPS_TEMP_ALARM_MASK        0x0F
#define DPS_TEMP_STS_OFFSET        0x20   


/* Measure Options */

#define  DPS_M_NULL                   0x001
#define  DPS_M_DIFF                   0x002
#define  DPS_M_INTO                   0x004
#define  DPS_M_LMT                    0x008
#define  DPS_M_LCL_LMT                0x010
#define  DPS_SNGL_CHAN                0x020
#define  DPS_M_LCL                    0x040
#define  DPS_M_AVERAGE                0x080
#define  DPS_M_EVENT                  0x100
#define  DPS_M_RAW                    0x200

#define  DPS_M_OPCODE_MASK            0x1E0


/* Mask/Unmask alarm options */

#define DPS_MV_ALARM_MSK              0x001
#define DPS_FR_ALARM_MSK              0x002
#define DPS_FV_ALARM_MSK              0x004
#define DPS_CLMP_ALARM_MSK            0x008
#define DPS_LIM_ALARM_MSK             0x010
#define DPS_MR_ALARM_MSK              0x020
#define DPS_DUP_C_ALARM_MSK           0x040
#define DPS_CMP_ALARM_MSK             0x080

#define DPS_ALARM_MSK                 0x0FF

/*   FUNCTION OFFSETS   */
#define  DPS_EOP                      1
#define  DPS_FV                      64
#define  DPS_FV_A                    65
#define  DPS_FV_MX                   66
#define  DPS_MS_I                    67
#define  DPS_MS_I_MX                 68
#define  DPS_MS_I_LM                 69
#define  DPS_MS_I_MX_LM              70
/*
#define                              71
#define                              72
#define                              73
#define                              74
*/
#define  DPS_CLIST                   75
#define  DPS_C_CLIST                 76
#define  DPS_D_CLIST                 77
#define  DPS_CSET                    78
#define  DPS_SSET                    79
#define  DPS_EVENT_WT                80
#define  DPS_FI                      81
#define  DPS_FI_MX                   82
#define  DPS_MS_V                    83
#define  DPS_MS_V_MX                 84
#define  DPS_MS_V_LM                 85
#define  DPS_MS_V_MX_LM              86
#define  DPS_PREP_FAST_S             87
#define  DPS_PREP_FAST_M             88
#define  DPS_CLAMPS                  89
#define  DPS_FI_A                    90
/*
#define                              91
#define                              92
#define                              93
*/
#define  DPS_MK_LST_MS               94
#define  DPS_SET_DEBUG               95
#define  DPS_MK_HP_MS                96
#define  DPS_MS_AVG_RAW              97  /* No function yet */
#define  DPS_XEQ_ON_EVENT            98
#define  DPS_LOOP                    99
#define  DPS_CAP                    100
#define  DPS_RIP                    101
#define  DPS_RIP_WG                 102
#define  DPS_HD_CON                 103
#define  DPS_MT_CON                 104
#define  DPS_CL_CON                 105
#define  DPS_DISCON                 106
/*
#define                             107
*/
#define  DPS_PK_BANK                108
#define  DPS_GATE                   109
#define  DPS_ST_LADR                110
#define  DPS_ST_WADR                111
#define  DPS_ST_FADR                112
#define  DPS_RD_LADR                113
#define  DPS_RD_WADR                114
#define  DPS_RD_FADR                115
#define  DPS_ST_ST                  116
#define  DPS_LD_ST                  117
#define  DPS_CH_STAT                118
#define  DPS_RD_STATUS              119
#define  DPS_BANK_SEL               120
#define  DPS_NOM_CAL                121
#define  DPS_LOAD_CAL               122
#define  DPS_SET_C_LIST             123
#define  DPS_SET_V_LIST             124
#define  DPS_SET_LCL                125
#define  DPS_RD_LCL                 126
                                  
#define  DPS_MM_VBL_SNG             127
#define  DPS_MS_VBL_SNG             128
#define  DPS_MM_LCL_SNG             129
#define  DPS_MS_LCL_SNG             130
#define  DPS_MM_VBL_AVG             131
#define  DPS_MS_VBL_AVG             132
#define  DPS_MM_LCL_AVG             133
#define  DPS_MS_LCL_AVG             134
/*
#define                             135
#define                             136
#define                             137
#define                             138
#define                             139
#define                             140
#define                             141
#define                             142
*/
                                   
#define  DPS_E_MM_VBL_SNG           143
#define  DPS_E_MS_VBL_SNG           144
#define  DPS_E_MM_LCL_SNG           145
#define  DPS_E_MS_LCL_SNG           146
#define  DPS_E_MM_VBL_AVG           147
#define  DPS_E_MS_VBL_AVG           148
#define  DPS_E_MM_LCL_AVG           149
#define  DPS_E_MS_LCL_AVG           150
/*
#define                             151
#define                             152
#define                             153
#define                             154
#define                             155
#define                             156
#define                             157
#define                             158
*/
                                   
#define  DPS_RCV_MEAS               159
/*
#define                             160
*/
                                      
#define  DPS_CLR_EVENTS             161
#define  DPS_ENB_EVENT              162
#define  DPS_DIS_EVENT              163
#define  DPS_SEND_EVENT             164
                                      
#define  DPS_RD_ALARMS              165                    
#define  DPS_MSK_ALARMS             166                    
#define  DPS_UNMSK_ALARMS           167                    
#define  DPS_UPGRD_ALARMS           168                    
#define  DPS_DNGRD_ALARMS           169
#define  DPS_IGNORE_ALARMS          170  

#define  DPS_FCT_LST_SIZE           170
                               
                               
/* Argument Definitions   */

#define     DPS_RISE_TIME       0
#define     DPS_SETTLING_TIME   1
#define     DPS_OVERSHOOT       2
           
/* Connection Definitions  */

#define     DPS_HD_LF_HEAD         0x00  
#define     DPS_HD_LF_CRATE        0x01  
#define     DPS_HD_LS_HEAD         0x00  
#define     DPS_HD_LS_CRATE        0x02  
#define     DPS_HD_HS_REMOTE       0x00  
#define     DPS_HD_HS_LOCAL        0x04  

#define     DPS_MT_LF_HEAD         0x01  
#define     DPS_MT_LF_CRATE        0x00  
#define     DPS_MT_LS_HEAD         0x02  
#define     DPS_MT_LS_CRATE        0x00  
#define     DPS_MT_HS_REMOTE       0x00  
#define     DPS_MT_HS_LOCAL        0x04  

#define     DPS_D_CAL_LF_HEAD      0x01  
#define     DPS_D_CAL_LF_CRATE     0x00  
#define     DPS_D_CAL_LS_HEAD      0x02  
#define     DPS_D_CAL_LS_CRATE     0x00  
#define     DPS_D_CAL_HS_REMOTE    0x40  
#define     DPS_D_CAL_HS_LOCAL     0x00  

#define     DPS_RPL_GND            0x00
#define     DPS_RPL_HEAD           0x02
#define     DPS_RPL_MAT            0x04
#define     DPS_RPL_NEG            0x01

#endif 	// EV_TM_DPS_HXX

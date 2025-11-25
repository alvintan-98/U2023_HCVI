#ifndef DPRO_INTERFACE_HXX
#define DPRO_INTERFACE_HXX
/* ***************************************************************************** 
   *	DPRO_Interface.hxx
   *	Definitions for DPRO services as seen by the Exec library.
   ***************************************************************************** */

#include <evx_include/tester_resource.h>
#include <BaseSharedObject.hxx>
#include <Pgid.hxx>
#include <EV_Attr.hxx>
#include <ArrayId.hxx>
#include <PatternLabels.hxx>
#include <expr.hxx>
#include <STSupport.hxx>
#include <PinGroupExpr.hxx>
#include <Multi_Double.hxx>
#include <tms/TMSTransport.hxx>
#include <tms/DPRO_FunctionPackets.hxx>
#include <tms/dsp_supp_data_types.h>
#include <tms/dpro_compiler.h>
#include <array_typedefs.hxx>
#include <sm_chrptr.hxx>
#include <PrimitiveArrays.hxx>
#include <mtplib/mtp_endian.hxx>
#include <byteswap.h>

#define EV_PINS_PER_DPRO		128
#define EV_MAX_DPRO		(MAX_TESTER_PINS_ARRAYSIZE / EV_PINS_PER_DPRO)
#define EV_MODULE_PREFIX	"DPROSetup"

/* define some constants here, used by dpro_bifs.c, should be consistent with
 * whatever the current system is using
 */
#define MAX_PINS_DVMMUXMODE         9         /* maximum number of pins in DVM/Mux Mode */
#define MAX_CAP_NAME_LEN           32         /* maximum capture or histogram name length */
#define MAX_CAP_WORD_SIZE          18         /* for vx125/vx250 and vx500, may be different for vx4 */
#define MAX_CAPTURE_SAMPLE         131072     /* 128K */
#define MAX_HISTOGRAM_SAMPLE       0xFFFFFFF  /* 268435455 */

/* ***************************************************************************** */

#define EVd_DPL_SITES_PER_SET		4
#define EVd_DPL_SETS_PER_CHAN		2
#define EVd_DPL_CHAN_PER_BOARD		2
#define EVd_DPL_NUM_DPCHAN		(EVd_DPL_CHAN_PER_BOARD * EVd_DPL_SETS_PER_CHAN * EVd_DPL_SITES_PER_SET)

union evd_dpro_data_t {
    int Word;
    struct {
	BITFIELD5(
	    unsigned int Pgid		: 16,
	    unsigned int Site		: 5,
	    unsigned int Serial		: 1,
	    unsigned int Inited		: 1,
	    unsigned int Loc		: 9
	)
    } fields;

    void SetFields (int pgid, int site, int loc, boolean is_serial);
    void Zap ();
    const char *Id () const;
};

class evd_dpro_lite_manager : public BaseSharedObject {
    public:
	evd_dpro_lite_manager ();
	evd_dpro_lite_manager (const evd_dpro_lite_manager &);
	~evd_dpro_lite_manager ();

	evd_dpro_lite_manager &operator = (const evd_dpro_lite_manager &);

	void SetMode (EVP_ExecutionMode mode);
	void Zap ();					/* reset and ready to start again */

		/* Allocation services will return channel number if successful or -1 if not. */
	int AllocSerial (int dpro, int pgid, int site, int loc, int suggested = -1);
	int AllocParallel (int dpro, int pgid, int site, int loc, int suggested = -1);

		/* GetChannel will return -1 if setup is not found */
	int GetChannel (int dpro, int pgid, int site) const;

		/* Will return TRUE if any channels have been allocated. */
	boolean HasData (int dpro) const;

	void DebugDump (FILE *fp, int indent) const;
    private:
	EVP_ExecutionMode ExecMode;
	int NumChans;
	evd_dpro_data_t Data[EV_MAX_DPRO][EVd_DPL_CHAN_PER_BOARD][EVd_DPL_SETS_PER_CHAN][EVd_DPL_SITES_PER_SET];

	void CopyConfig (const evd_dpro_lite_manager &);
	static boolean ValidDpro (int dpro);
	evd_dpro_data_t &GetData (int dpro, int chan, int set, int site);
	const evd_dpro_data_t &GetData (int dpro, int chan, int set, int site) const;
	evd_dpro_data_t &GetData (int dpro, int dpchan);
};
inline boolean evd_dpro_lite_manager::ValidDpro (int dpro) 	{ return ((dpro >= 0) && (dpro < EV_MAX_DPRO)) ? TRUE : FALSE; }

/* ***************************************************************************** */

class ev_DPROConfig : public BaseSharedObject
{
    public:
	ev_DPROConfig ();
	~ev_DPROConfig ();

	void Zap ();			/* reset and ready to start again */
	void SetThreadId (int tid);

	static boolean ValidDpro (int dpro);
	static boolean ValidGroup( const EV_Pgid &pgid, 
				   const char *TestName, 
				   const char *SetupName, 
				   ev_DPRO_MeasureMode measureMode = DPRO_Standard );

    private:
	EVP_ExecutionMode ExecMode;
	int ThreadId;
	IntArray Pins;
	evs_digital_capture_cache2DArray Setups;
	evd_dpro_lite_managerPtr Manager;			/* Pointer to DPRO manager class */

	IntArray CpmLocs;			/* Array of unique CPM locations being used by setups */
	Int2dArray LocSets;			/* Array of sets of CpmLoc numbers, used to identify paired sets */
	IntArray Locs;				/* Pin order of first instance of unique CPM loc sets */

	void SubmitLoc (int pin_order, int cpm_loc);
	void ResolveLocs ();

	ev_DPROConfig (const ev_DPROConfig &);	/* Hide these ... they are not coded up */
	ev_DPROConfig &operator = (const ev_DPROConfig &);
};
inline boolean ev_DPROConfig::ValidDpro (int dpro) 	{ return ((dpro >= 0) && (dpro < EV_MAX_DPRO)) ? TRUE : FALSE; }

/* ***************************************************************************** */

class ev_DPROIntf : public BaseSharedObject {
    public:
	enum ev_DPROExprSupport {
	    NullFloat,
	    NullInt,
	    NullFloatArray,
	    NullIntArray,
	    RetFloat,
	    RetInt,
	    RetFloatArray,
	    RetIntArray,
	    ExprPool
	};

	ev_DPROIntf ();
	~ev_DPROIntf ();

	void SetConfig (int dpro_num, int avaliable = 1);
	int IsConfigured (int dpro_num) const;
	int CurrBitMask( void ) { return BitMask; }

	unsigned int GetSocketInfo (int dpro_num) const;
	int LookupSocketInfo (unsigned int info) const;		/* If not found, will return -1 */
	void SetSocketInfo (int dpro_num, unsigned int info);

		/* ETIC support services */
	void SetLoadedSites (const ev_SiteInfo &);
	void SetActiveSites (const ev_SiteInfo &);
	void NewContext (void);
	void SetContext (void);
	void DeleteContext (void);
	boolean CompileModule( char *module_name );
	void ClearPattern (int start, int num_vecs, int Pid = 0);	/* Clear CPMEXT */
	void LoadPattern (const evs_digital_capture_cache &, int);
	boolean ReloadCalc (const char *Data, char *modName );
	boolean ExecCalc (const EV_Pgid &pgid, const char *CalcName);

	void ReloadSetup (int LoadHandle);
	void ReloadSetup (int LoadHandle, int *pids, int num_pats);

	boolean SetVariable (const EV_Pgid &pins, const char *VarName, int Data);
	boolean SetVariable (const EV_Pgid &pins, const char *VarName, double Data);
	boolean SetVariable (const EV_Pgid &pins, const char *VarName, ev_ArrayId &Data);

	boolean SetMultiValuedVariable (const EV_Pgid &pins, const char *VarName, Expr &value);

	Expr &GetVariable (const EV_Pgid &pins, const char *VarName);

	boolean ExportDPROVar( const EV_Pgid &pin, const char *varName, int varType,
			       LWORD BitMap, int *varLen, int *nrSites, char **data_buffer );

	boolean ImportDPROVar( const EV_Pgid &pin, const char *varName, int varType,
			       LWORD BitMap, int multivalue, int varEls, char *data_buffer);

	Expr &GetNoValueExpr ();


	Expr *AllocExpr (int Loc);
	void SetResultIndex (int loc);
	Expr *GetResultExpr ();
	void ReadyArray (int Loc);			/* Make a new array id and stuff it in */

	void ResetError ();				/* Zap the pending error flag */
	void SubmitError (int level, int code, const char *str);	/* submit an asynchonous error */

	void EndOfTest ();

	void NotifyDirtyCalc ();

	static int ValidDPRONum (int dpro_num);
	static int MaxNumDPROs ();

    private:
	int Configured[EV_MAX_DPRO];
	unsigned int SocketInfo[EV_MAX_DPRO];
	ExprShallowArray DPROExpr;				/* Array of expressions for collecting results */
	ev_DPROConfigArray TestConfigs;			/* Array of classes showing channel configurations */
	int BitMask;					/* Bit mask of valid DPROs */
	int ResultLoc;					/* index into DPROExpr for GetVariable results */
	int ActiveFNCol;				/* Active module */
	int ActiveThread;				/* Active setup */
	int LastActiveSites;				/* Caching on the active sites */
	int PendingErrorLevel;				/* Ident for a pending error */
	int PendingErrorCode;				/* Ident for a pending error */
	sm_chrptr ErrorString;				/* Storage of an error string */
	boolean LoadCalcPending;			/* Identifies that TM Calcs are dirty */

	boolean CheckSetVarError (boolean status);
	ev_DPROIntf (const ev_DPROIntf &);		/* just to hide it from everyone */
	ev_DPROIntf &operator = (const ev_DPROIntf &);	/* just to hide it from everyone */
	int internal_GetInstanceMap(const EV_Pgid &pgid);/* Function to get the instance map */
	/* SetVariable services */
	boolean internal_SetVariable (int fncol, int instance_mask, int site, const char *full_name, int Data );
	boolean internal_SetVariable (int fncol, int instance_mask, int site, const char *full_name, float Data );
	boolean internal_SetVariable (int fncol, int instance_mask, int site, const char *full_name, double Data );
	boolean internal_SetVariable (int fncol, int instance_mask, int site, const char *full_name, 
				      int NumData, const ev_ArrayInt *Data );
	boolean internal_SetVariable (int fncol, int instance_mask, int site, const char *full_name, 
				      int NumData, const ev_ArrayFloat *Data );
	char *internal_GetFullVarName(const char* VarName);	/* returns full variable name '<module>:<var_name>' */
};
inline int ev_DPROIntf::ValidDPRONum (int num)	{ return ((num >= 0) && (num < EV_MAX_DPRO)); }
/* functions related to caching SetVariable setups */
void    CacheSetup( evt_TMSFunctionPacket &pkt );  	/* cache single function packet related to SetVariable */
void    ClearCachedSetups();		    		/* delete the cached setups list */ 
boolean SendCachedSetups( int destination=1 );          /* send cached setups to the DPRO */


/* ***************************************************************************** */
/* The following method will return a pointer (reference) to the global DPRO
   interface class as defined above. The class is instansiated in shared memory
   and stored in the TestProg_TRIL global structure. 
*/

ev_DPROIntf &ev_GetDPROInfo ();

/* ***************************************************************************** */
/* Microflow support */

	//  The following were defined for DPRO Lite use

boolean EVe_DSPCapture (        evc_Pgid &pins,
                                const char *capture_name,
                                int samples,
                                evc_ArrayId &strobe_locations,
                                int end_location,
                                const char *calculation_file);
 
boolean EVe_DSPCapture (        evc_Pgid &pins,
                                int number_bits,
                                const char *capture_name,
                                int samples, 
                                evc_ArrayId &strobe_locations,
                                int end_location,
                                evS_DigOrientation orientation,
                                const char *calculation_file);
 
boolean EVe_DSPHistogram (        evc_Pgid &pins,
                                const char *histogram_name,
                                int samples,
                                evc_ArrayId &strobe_locations,
                                evc_ArrayId &bank_swlocations,
                                int end_location,
                                const char *calculation_file);
 
boolean EVe_DSPHistogram (        evc_Pgid &pins,
                                int number_bits,
                                const char *histogram_name,
                                int samples, 
                                evc_ArrayId &strobe_locations,
                                evc_ArrayId &bank_swlocations,
                                int end_location,
                                evS_DigOrientation orientation,
                                const char *calculation_file);
 
boolean EVe_DSPCalculation (    evc_Pgid &pins,
                                const char *calculation_file);

boolean EVe_ExecuteCalc (    	evc_Pgid &pins,
                                const char *calculation_name);

Expr &ExecSetVariable (		EVO_PinGroupExpr &pins, 
				const char *var_name, 
				Expr &value);

Expr &ExecGetVariable (		EVO_PinGroupExpr &pins, 
				const char *var_name);

ev_DSP_Rcv_status ev_DSP_Rcv_initialize ( int pgid = ev_DSP_Rcv_ALL_PGIDS );// setup initial structures

ev_DSP_Rcv_status ev_DSP_Rcv_set_capture ( int          pgid,		// any type of capture or histogram
                                           const char  *captureName,
                                           unsigned int samples,
                                           const char  *calcName,
				           boolean      histogram = FALSE,   // default non-histogram
				           unsigned int word_size = 8,	     // default parallel
                                           evS_DigOrientation orientation = evS_MSBFirst );
//make it available to be called from cadence directly in the new process model
ev_DSP_Rcv_status ev_DSP_Rcv_do_set_capture(int pgid, const char *captureName, int sampleSize,
                                            const char *calcName, boolean histogram, int wordSize,
                                            evS_DigOrientation orientation, boolean cadence_setup);

ev_DSP_Rcv_status ev_DSP_Rcv_load_module ( int pgid,			// load and compile modules
                                const char *dproModuleFile );

ev_DSP_Rcv_status ev_DSP_Rcv_execute_calc ( int pgid,			// execute the specified calc
                                const char *calculation_name);

ev_DSP_Rcv_status ev_DSP_Rcv_select_capture ( int pgid,			// select the specified capture
                                const char *capture_name,
				ev_DPRO_MeasureMode measureMode = DPRO_Standard );

ev_DSP_Rcv_status ev_DSP_Rcv_prepare ( int thrd_id );		  	 // prepare all selected captures for thread

typedef struct
    {
    int		         pgid;
    unsigned int         samples;
    unsigned int         wordSize;
    evS_DigOrientation   orientation;
    boolean              isHistogram;
    char	         captureName[ 33 ];
    char                 moduleName[ 33 ];
    char                 calcName[ 33 * 2 ];
    unsigned int         numCaptures;
    unsigned int         numEndCaps;
    unsigned int         numBnkSws;
    unsigned int         numCalcs;
    char 		*captureStr;
    char 		*endCaptStr;
    char 		*bnkSwtchStr;
    char 		*calcStr;
    ev_DPRO_MeasureMode measureMode;
    } ev_PinGroupCaptureData;


typedef struct
{
    signed int  varType;		// O_CAPTURE or O_VAR
    signed int  varKind;		// DV_FLOAT_VAR, DV_INTEG_VAR or DV_DOUBLE_VAR if O_VAR
    signed int  varSize;		// 0 if scalar else array size
    char  *varName;
}  DproVars;


typedef struct shadow_cpm_struct *PtrShadowCPMLoc;

typedef struct shadow_cpm_struct
    {
    PtrShadowCPMLoc pNext;
    int pgid;
    ev_DSP_Rcv_location *cpmloc;
    char captureName[33];
    } ShadowCPMLoc;


	// status display support functions
const char * ev_DSP_Rcv_compiler_msg ( void );

	// status support functions to convert error number to text string
const char * ev_DSP_Rcv_status_msg ( ev_DSP_Rcv_status status );

ev_DSP_Rcv_status ev_DSP_Rcv_get_pin_groups ( signed int *numVals, char ***pinGroupNames );
ev_DSP_Rcv_status ev_DSP_Rcv_get_modules ( char *pinGrpName, signed int *numVals, char ***modNames );
ev_DSP_Rcv_status ev_DSP_Rcv_get_variables ( char *pinGrpName, char *modName, signed int *numVals, DproVars **varNames );
ev_DSP_Rcv_status ev_DSP_Rcv_get_data ( char *pinGroupName, char *modName, char *varName, 
		    short siteNum, signed int startIndex, signed int endIndex, void **pData, LCOUNT *numDataPts, WORD *dataType );

    // routines to add capture locations
ev_DSP_Rcv_status ev_DSP_Rcv_add_capture_location ( int pgid, ev_DSP_Rcv_location *location );

    // routine to add bank switch locations
ev_DSP_Rcv_status ev_DSP_Rcv_add_bnk_sw_location ( int pgid, const char *capture_name, ev_DSP_Rcv_location *location );

    // routines to add end capture locations
ev_DSP_Rcv_status ev_DSP_Rcv_add_end_location ( int pgid, const char *capture_name, ev_DSP_Rcv_location *location );

	// synchronization routines
ev_DSP_Rcv_status ev_DSP_Rcv_wait_capture ( int pgid, const char *capture_name, float timeout = TR_NO_FLOAT );
ev_DSP_Rcv_status ev_DSP_Rcv_wait_calc    ( int pgid, const char *calc_name,    float timeout = TR_NO_FLOAT );

Expr &ExecSetDproVariable (	EVO_PinGroupExpr &pins, 
				const char       *var_name, 
				Expr             &value);

Expr &ExecGetDproVariable (	EVO_PinGroupExpr &pins, 
				const char       *var_name);

	// define methods to set DSP Receive parameters 
ev_DSP_Rcv_status ev_DSP_Rcv_set_calc        ( int pgid, const char *capture_name, const char *calculation );
ev_DSP_Rcv_status ev_DSP_Rcv_set_orientation ( int pgid, const char *capture_name, evS_DigOrientation orientation );
ev_DSP_Rcv_status ev_DSP_Rcv_set_samples     ( int pgid, const char *capture_name, unsigned int samples );
ev_DSP_Rcv_status ev_DSP_Rcv_set_word_size   ( int pgid, const char *capture_name, unsigned int word_size );

	// define methods to return DSP Receive parameters 
ev_DSP_Rcv_status ev_DSP_Rcv_get_calc        ( int pgid, const char *capture_name, char **calculation );
ev_DSP_Rcv_status ev_DSP_Rcv_get_orientation ( int pgid, const char *capture_name, evS_DigOrientation *orientation );
ev_DSP_Rcv_status ev_DSP_Rcv_get_samples     ( int pgid, const char *capture_name, unsigned int *samples );
ev_DSP_Rcv_status ev_DSP_Rcv_get_word_size   ( int pgid, const char *capture_name, unsigned int *word_size );
ev_DSP_Rcv_status ev_DSP_Rcv_list_captures   ( signed int *num_captures, ev_PinGroupCaptureData **pinGroupCaptures, 
	                                           signed int action, int pgid = ev_DSP_Rcv_ALL_PGIDS );

	// define methods to set specific types of data
ev_DSP_Rcv_status ev_DSP_Rcv_set_variable(  int             pgid, 
                                            const char      *var_name, 
					    ev_multi_int32  *data, 
					    unsigned int    elements = 1, 
					    int             site = ev_DSP_Rcv_ALL_ACTIVE_SITES ); 

ev_DSP_Rcv_status ev_DSP_Rcv_set_variable(  int             pgid, 
                                            const char      *var_name, 
					    ev_multi_float  *data, 
					    unsigned int    elements = 1, 
					    int             site = ev_DSP_Rcv_ALL_ACTIVE_SITES ); 

ev_DSP_Rcv_status ev_DSP_Rcv_set_variable(  int             pgid, 
                                            const char      *var_name, 
					    ev_multi_double *data, 
					    unsigned int     elements = 1, 
					    int              site = ev_DSP_Rcv_ALL_ACTIVE_SITES ); 

	// define methods to get specific types of data back
ev_DSP_Rcv_status ev_DSP_Rcv_read_variable(  int            pgid, 
                                            const char      *var_name, 
					    ev_multi_int32  *data, 
					    unsigned int    elements = 1, 
					    int             site = ev_DSP_Rcv_ALL_ACTIVE_SITES ); 

ev_DSP_Rcv_status ev_DSP_Rcv_read_variable( int             pgid, 
                                            const char      *var_name, 
					    ev_multi_float  *data, 
					    unsigned int    elements = 1, 
					    int             site = ev_DSP_Rcv_ALL_ACTIVE_SITES ); 

ev_DSP_Rcv_status ev_DSP_Rcv_read_variable( int             pgid, 
                                            const char      *var_name, 
					    ev_multi_double *data, 
					    unsigned int     elements = 1, 
					    int              site = ev_DSP_Rcv_ALL_ACTIVE_SITES ); 

//this function retrieves the information(pattern:label+offset) related with a
//given vector location(physical) in a given thread. Ideally 'thread' should be
//an enVision EVO_Thread object, but since it is not acceptable in dpro TM, we
//took it's address and stores it as a LWORD, when we have to do it the other
//way around, we have to cast it to an EVO_Thread object, it's kind of dangerous
char *ev_DSP_Rcv_get_pat_loc_info (LWORD thread, int loc);


//this function is added for VX4 DPRO, where the 'native' programming model is used, it is similar to
//the select call in 3GL+ model, except there's no capture name specified
ev_DSP_Rcv_status ev_DSP_Rcv_connect_pin_group ( int pgid );

//disconnect a pin group
ev_DSP_Rcv_status ev_DSP_Rcv_disconnect_pin_group(int pgid);
/* ***************************************************************************** */

#endif 			/* #ifndef DPRO_INTERFACE_HXX */

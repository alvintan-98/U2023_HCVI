#if !defined(SHMEM_STRUCT_H)
#define SHMEM_STRUCT_H


/******************************************************************************************************


	Copyright (C) Trillium A Division of LTX 1988. All rights reserved.

	shmem_struct.h - Describes the run-time shared memory data structure
		which lives on the TC.

	Created: Don Organ, November 30, 1988

	History:
		DVO 3/3/89 Added tr_entry_cnt, hwp_to_hw, hwp_to_ss,
				hwp_to_verilog, hwp_to_develop, test_head,
				and tr_brkpt_flags to the shmem_struct.
				Removed the Bit definitions for the
				tr_trace_flags.
		2-23-90 .MED. Removed simulator data from structure as it
				hasn't been used since Ivy's new simulator
				was introduced. Also removed include of sim.h.
		3-7-90  .MED. Added dynamic configuration storage for TC.
		3-9-90  .MED. Added user's config record in TC.
		4-2-90  .MED. Added dynamic config variables, test_result, and program_result.
		4-18-90 .MED. Added key identifiers to insure config structures are initialized.
		5-10-90 .MED. Renamed some of the dynamic and static config elements and added a few new ones.
	       10-14-93  vas  Added run-time config check override variable
	        9-13-95  vas  Added simulated tester type variable
	       11/10/95 -mpb- Add vars for cal status popup.

 ******************************************************************************************************/

#include <statement_id.h>
#include <limits.h>
#include <tr_typedefs.h>
#include <ev_UserMode.hxx>

#include <string>

enum  ev_GHOST_change_t {
  EVg_FIRST_PASS,
  EVg_SIM_ONLINE,
  EVg_GHOST_ONLINE,
  EVg_CONFIG_CHANGE,
  EVg_TPA_UP_TO_DATE,
  EVg_STD_CAL1_UTD,			/* standard calibration head one */
  EVg_STD_CAL2_UTD,			/* standard calibration head two */
  EVg_BUILDID_MATCH,  /* for checking the patch lib if build id matches */
  EVg_SPARE3_CHANGE,
  EVg_SPARE4_CHANGE,
  EVg_CHANGE_MAX
};

enum  param_checking_t {
  PARAM_FORCE_ON,
  PARAM_FORCE_OFF,
  PARAM_NORMAL,
  PARAM_EXTENSIVE,
  PARAM_TEST_ON
};

enum  evX_execute_modes {
  EVx_STAND_ALONE,
  EVx_USING_SIM,			/* connected to simulator */
  EVx_USING_HW				/* connected to hardware */
};

typedef enum {
  EVs_RUN_MODE,
  EVs_SOFT_RESET,
  EVs_HARD_RESET,
  EVs_RESET_TEST_MODE,			/* used by RTLS for ART tests */
  EVs_CADENCE_FAULT,
  EVs_CADENCE_STOP,
  EVs_CADENCE_HALT,
  EVs_RUNTIME_ERROR,
  EVs_TERM_CLAMP_FAULT,
  EVs_DPRO_INT_FIFO_OVRFL,
  EVs_DPRO_EXT_FIFO_OVRFL,
  EVs_GLOBAL_FAIL_FAULT,
  EVs_PATGEN_DISCREPANCY_FAULT,
  EVs_ECPS_HIGH_TEMPERATURE_FAULT
} evS_reset_modes;

typedef enum {                        /* used by envif and ObjectProcessor to */
    EVx_LOAD_OK,                      /* determine what to do if load fails */
    EVx_LOAD_ABORT,
    EVx_LOAD_STOP,
	EVx_LOAD_RUNNING,
} evx_load_modes;

enum evx_exec_modes // uses to determine what execution state is at by error
{                   // handler process
   EVx_EXEC_RUN,
   EVx_EXEC_BREAKPOINT,
   EVx_EXEC_IDLE
};

enum  evC_config_states {				/* This enumeration is intended to serve as a dirty-flag.
						When any values (beyond the first) is set, it says
						to treat the configuration as if the corresponding
						source has changed. */
  EVc_NO_CHANGE,
  EVc_CT_CHANGE,                        /* user-initiated change via the config tool */
  EVc_CM_CHANGE,                        /* user-initiated change via the configuration manager
						(DVO 8/31/93 - not yet fully implemented - the CM
						is not yet hooked up). */
  EVc_PH_CHANGE                         /* physical config change */
};


/*
 * This key instructs the tester_start RTLS to create a new physical
 * configuration and pass it to CM
 *
 * diana, 3/14/2005 - I moved this here from Shmptr.hxx because it has no
 * relationship to the shmptr class or shared memory management. The comment above is
 * the original comment. This file seemed like a good place for it because it is
 * being assigned to an entry in the shmem_struct change_keys variable in two
 * places. Note, however, that it is never used to compare, so while it is not clear
 * just what it is being used for, I have my doubts about the accuracy of that comment.
 *
 */
#define EVc_CONFIG_KEY 0x13830256


#if defined(__cplusplus)
const char* Name(evC_config_states);	/* Update this (in 4gl/init/shmem_struct.cxx) if the enumeration changes. */
#endif

/* evu_UserMode enum was moved to ev_UserMode.hxx as per LTXtr04387 .MED. */
#if defined(__cplusplus)
const char* Name(evu_UserMode);		/* Implemented in 4gl/init/shmem_struct.cxx */
#endif


enum  EV_TestMode {		/* This MUST match up exactly with the corresponding fields
						in EV_TEST_MODE defined by ev_cm. (Ivy 8/12/93) */
        EV_FirstTestMode = 0,
        EV_TestModeHW = 1,
        EV_TestModeReleaseHW = 2,
        EV_LastMode = 3
};

#define TOTAL_MSG_INT 8               /* this value = 256 / sizeof(int)*8 */
#define EV_TIME_BUF   30              /* start time buffer size */

class TransCounter64 {
    private:
	int64 count;

    private:
	/* If you get an error because any of these are private, you are casting
	   this counter which you should not do.  These are to protect you */
	operator int64();
	operator int32();
	operator int16();
	operator unsigned64();
	operator unsigned32();
	operator unsigned16();

	TransCounter64 &operator=(int64);
	TransCounter64 &operator=(int32);
	TransCounter64 &operator=(int16);
	TransCounter64 &operator=(unsigned64);
	TransCounter64 &operator=(unsigned32);
	TransCounter64 &operator=(unsigned16);

    public:
	// This doesn't init for performance reasons
	TransCounter64() { };

	// Copy/initialization constructors
	TransCounter64( const TransCounter64 &other ) : count(other.count) { };
	TransCounter64( int64 val ) : count(val) { };

	// Assignment operator
	TransCounter64 &operator=( const TransCounter64 &other ) { count = other.count; return *this; };

	bool IsZero() const { return count == 0; }
	void Reset() { count = 0; }
	void Increment() { count++; }

	bool IsValid() const { return count >= 0; }
	void Invalidate()    { count = -1; }
        bool IsInitialized() const { return count == -2; }
        void Initialize()    { count = -2; }

	// Provide a way to get the int64 for printing purposes
	// DO NOT use this to sidestep the class type
	int64 GetInt64() const { return count; }

	TransCounter64 &operator++() { ++count; return *this; }
	TransCounter64 operator++(int) { TransCounter64 ret(*this); count++; return ret; }

    	bool operator==(const TransCounter64 &other) const { return count == other.count; }
    	bool operator!=(const TransCounter64 &other) const { return count != other.count; }

    	bool operator<(const TransCounter64 &other)  const { return count <  other.count; }
    	bool operator<=(const TransCounter64 &other) const { return count <= other.count; }

    	bool operator>(const TransCounter64 &other)  const { return count >  other.count; }
    	bool operator>=(const TransCounter64 &other) const { return count >= other.count; }
};

/******************************************************************************************************
			Shmem Struct
 ******************************************************************************************************/
#include <Shmptr.hxx>

 /* This is the primary structure in shared memory. It is shared among all processes in a test
    context (environment). Since this structure must reside in shared memory, it can not contains
    ordinary pointers. (Use the 4GL shmptr is necessary, allocated here is dummy_shmptr). */
//To remove ev_cm
//struct EV_CM_RESPONSE;
struct  shmem_struct {
    int basekey;		       /* The starting shared memory key for this test program
				          environment. This number is allocated by the
				          configuration manager. Consider it as a run-time
				          constant. */
    char sccs_string[80];	       /* Holds the SCCS revision string - used to detect revision
				          problems. */
    char build_string[80];		/* Holds a string that identifies the build - so tools can
						verify they are on the correct build when they begin.
						(The intent seems the same as sccs_string[] above.) */

    boolean defeat_brkpt_pause;	       /* Tells the TR_DEBUG primitive to ignore requests to halt.
				          Useful, when all switches are set - allows user to
				          observer all messages without suspending program
				          execution. */


    boolean hwp_to_hw;		       /* Tells the hardware primtive what to connect with. */
    boolean hwp_to_ss;
    boolean hwp_to_verilog;
    boolean hwp_to_develop;
    boolean hwp_to_reg_sim;

    boolean cx_tester;                  /* CX type tester flag */

    int32 test_process_id;		/* tcid and test program index together */
    int tcid;
    unsigned32 test_head;              /* test head either a 1 or 2 as assigned by config manager */


    int tpa_map[MAX_POSSIBLE_TPA];              /* Maps logical TPAs into physical TPAs. The index is the
                                          logical tpa number, the contents is the corresponing
                                          physical tpa number. -1 Indicates it is not user. */
    int tpa_group_id;                  /* The process group id of all TPAs simulators (each is a
                                          separate Unix process, but they share a common Unix
                                          process group id number) */
//    int led_process_id;                   /* unix process ID of LED. */
    int tpa_process_id[MAX_POSSIBLE_TPA];       /* The Unix process ID of each TPA simulator. If 0, the
                                          simulator is not present. (Test for validity of the pid
                                          by using kill(2) passing 0 as the signal.) */
    evC_config_states user_config_key[MAX_POSSIBLE_TPA];         /* array of configuration state keys */


    int s_tpa; /* tpa bitmap usage */

    boolean change_keys[EVg_CHANGE_MAX];	/* flags to show changes to the Ghost process */

    param_checking_t parameter_checking;   /* indicates RTLS parameter checking mode */
    // added volatile to avoid optimization problems  6/02 BB
    volatile evS_reset_modes reset_flag;        /* RTLS pull this flag to monitor the reset command */
      evx_exec_modes run_mode_flag; // uses by error handler to determine the
                                    // running state of the program
    evx_load_modes  load_mode_flag;
    boolean load_executed;             /* Did the load complete execution?  2004-08-25 jhj (spr 91255) */
    int next_group;		       /* Should be assigned to only by the pin_group software */

    int Gghost_pid_index;              /* Global Ev_exec process id index                        */
    shmptr FourGL;/* Main entry point into the 4GL data structures. */
    int test_prog_index;		/* index to current device test */
    long OperatorToolWinID;		/* The XWindow ID of the Operator tool */

    volatile boolean abort_pattern_operation;   // abort the current pattern operation

    int struct_size;		       /* Size of this struct - intended primarily to detect
				          revision problems. */

    /* Used by the Expr class */
    TransCounter64 ExprTransactionCount;

	/* Used by the MasterCellList class */
	int MclTransactionCount;

    /* Used by PinGroupData class */
    unsigned32 PinGroupDataTransactionCount;

    int msgque_key_map[TOTAL_MSG_INT];  /* message queue bitmap, 256 bits to flag 0-255 keys used */
                             /* reference rtm.cxx for its usage */

    /* following are ot variables */
    char tshost[NAME_MAX];

    char user[NAME_MAX];
    EV_TestMode mode;			/* this is really EV_TESTMODE from CM */
    unsigned int usage;
    int tpa_hw_sem_key;
    int tpa_sim_sem_key;               /* key for simulate tpa_server semaphore */
    int tcif_sem_key;                  /* key for tcif semaphore. */
    int sim_tcid;
    int tester_tcid;                   /* tcid for tester */
    char grouptype[NAME_MAX];
    char phname[NAME_MAX];
    char dsp[NAME_MAX];
    int err_level;
    int simtpa_semid;
    int tcif_semid;
    char start_time[EV_TIME_BUF];

    /* end of ot variables */

    int CF_next_handle;				/* Used by CycleFormat object. */

    evX_execute_modes execute_mode;		/* stand_alone, connected to sim, connected to hw */

    char PidFileName[32];              /* Name of the file that hold the pid's for this session */

// SPR 155608
#define MAX_TESTER_NAME 1025     /* max length of tester name  */

    int  exec_out_state;    /* ghost output process status */
    signed int conn_wid;          /* ConnectTool wid for license requests */
    int  license;           /* license bitmap info */
    int central_port;       /* Central process port number */
    char central_buf[PATH_MAX];  /* multipurpose buffer for communication */
    char cache_buf[40];  /* name of the file that hold the cache file name */
    char tester_name[MAX_TESTER_NAME];  /* tester name for enVision++ (ie user_sim) */
    char envif_filename[PATH_MAX];      /* filename of program loaded in envif  */
    shmptr wnid_array;  /* process id for window_notify registration */
    int maxid;                /* id number to allocate to the next process */

    volatile int diag_loop_status;	/* used by breakTool to control test bay looping */

      shmptr my_null_chrptr;

    boolean new_expr_name_syntax;	/* FALSE=old way (ala Beta.2.2). True=Object.field1.fields */
    boolean use_expr_table;		/* FALSE=No (old way). True=use ev_ExprTable and related classes (implies new_expr_name_syntax) */
    boolean formatted_jam_saves;	/* How Expr saves Jammed values to Ascii IO. FALSE=No (old way). True=use GetValue(NATRUAL_FORMAT) */

    evu_UserMode UserMode;		/* Defines User's privilege level. */
#if defined(__cplusplus)
    void		Init(int tcid);	/* Since there is no constructor, Init puts default values in all fields. */
    void               KillEnvif(const char* file, int line);
#endif
#if !defined(TPA)
#if defined(__cplusplus)		/* Implemented in 4gl/init/shmem_struct.cxx */
    void		InitializeUserMode();
    evu_UserMode	GetUserMode() const;
    /* To remove ev_cm
       void		InitCMFields(struct EV_CM_RESPONSE *cm_ptr);
       Load data from the Configuration Manager (ev_cm) */
    void		InitSWTestFields(unsigned tpa_mask); /* Load the fields as the should be for an ART test (basically - simulates the InitCMFields call). */
    void		DebugDump(FILE *fout=stderr,unsigned int indent=0, const char* section=NULL) const;
#endif /* __cplusplus */
#endif /* !TPA */

    boolean config_ck_override;  /* override run-time configuration checks */
    int obj_man_reset;           /* used in object mgr process and its reset tool */
    int sim_tester_type; /* simulated tester type (0 if not in simulation mode */

    /* Vars used by timing calibration status popup */
    evS_reset_modes timecal_reset_flag;  /* Reset flag for timing calibration flow */
    int timecal_status;                  /* Percentage of timing calibration flow done. */
    int envif_pid;		/* pid of envif */

#if !defined(PHASE_TPA)
      static int Lghost_pid_index; // used to be in shmptr class
      // Local ghost process id index for the current one.
      // diana, 9/2002: with the removal of the shmptr caching, shmptr no longer
      // uses this itself, but it initializes it and other objects get the pid
      // from here, so it is simpler to leave it here for now and deal with it
      // when we get to OStore.
      static void BumpghostPid ();
      // Use to align ghost pid when loading Test Program cache files.
      static int get_Lghost_pid_index() { return Lghost_pid_index; }
      // Return Lghost_pid_index.
#endif

    /* Used for SECSGEM */
    boolean is_paused;
    boolean DutPowerDuringProgramLoad; // This flag is set when the DUT power is switched OFF during Program Load
    pthread_t utl_exec_thread_id; // 126655 add service to monitor exec thread id

    int smc_pid;
    int GetSmcPid() const { return  smc_pid; }
    void SetSmcPid(const int &pid) { smc_pid = pid; }

    bool isUDSProgram;
    bool IsUDSProgram() const     { return isUDSProgram; }
    void IsUDSProgram(bool isUDS) { isUDSProgram = isUDS; }

    int instanceIndex; // Which instance are we?
    int instanceCount; // How many instances are there total?
    bool instanceExecution; // Are we running an multi-instanced execution from miuserver?
    bool instanceLoadParallel; // load instances in parallel

    // Legacy MIMA API, don't use
    bool InMIMAMode() const       { return (instanceCount > 0) ? true : false; }
    bool IsMIMAHost() const       { return (InMIMAMode() && (instanceIndex < 0)) ? true : false; }
    int GetIMAModuleNum() const   { return (InMIMAMode()) ? ((instanceIndex < 0) ? 0 : instanceIndex) : 0; }
    int GetNumberOfIMAModules() const   { return instanceCount;  }

    // Instancing API
    // "isInstanced" - Returns true for a test program that is loaded in Instancing mode. Returns false in all other cases.
    bool isInstanced() const { return (instanceCount > 0); }

    // "isInstancedExecution" - Returns true when executing a multi-Instance test program (i.e. connected at the Top-MIU level)
    //                        - Returns false when executing a single-Instance (i.e. connected at the Instance level)
    bool isInstancedExecution() const  { return instanceExecution; }
    int getInstanceIndex() const  { return instanceIndex; }
    int getInstanceCount() const  { return instanceCount; }

    // Add flag for process to start envif serverloop during envif initialization.
    volatile bool processStopEnvifLoop;

    bool skipOnLoadFlow; // Do not execute the onload flow as part of program load
};

/******************************************************************************************************
				StatementId Flags
 ******************************************************************************************************/

typedef struct ev_StatementIdElement {
    unsigned32 DebugFlags;       /* Trillium's INTERNAL debug flags (not for
                                                   customer usage). Each word is considered 32
                                                   separate bit switches for this modules. */
    unsigned32 TraceFlags;     /* Trillium's INTERNAL trace flags (not for
                                                   customer usage). Presently used as a boolean. */
    unsigned32 BreakFlags;
    unsigned32 EntryCount;       /* Maintains the number of times this modules has been invoked. */

#if defined(__cplusplus)	/* Implemented in 4gl/init/shmem_struct.cxx */
    void		Init();
    void		DebugDump(FILE *fout=stderr,unsigned int indent=0, const char*section=NULL) const;
#endif
} ev_StatementIdElement;

#define MAX_STATEMENT_ID 1000
typedef struct ev_StatementIdData {
    struct ev_StatementIdElement data[MAX_STATEMENT_ID+1];
#if defined(__cplusplus)	/* Implemented in 4gl/init/shmem_struct.cxx */
    void		Init();
    void		DebugDump(FILE *fout=stderr,unsigned int indent=0, const char*section=NULL) const;
#endif
} ev_StatementIdData;


/******************************************************************************************************
			Extern definitions.
 ******************************************************************************************************/

extern shmem_struct *tr_sp;	       /* The run-time pointer to the shared memory area */
extern ev_StatementIdData *ev_sid_ptr; /* Pointer to ev_StatmentIdData. (Used by TR_DEBUGs, etc.) */
extern ev_StatementIdData *ev_dpr_sid_ptr; /* Pointer to DPR based ev_StatmentIdData. (Used by TR_DEBUGs, etc.) */


#endif				       /* SHMEM_STRUCT_H */






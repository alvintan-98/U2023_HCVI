#ifndef TPA_STAGE3_H
#define TPA_STAGE3_H

/**************************************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: tpa.h - Common include file for TPA routines.

	Created: Don Organ June 27, 1989

	History:
		1-24-90 .MED. Added two defines for Catch memory mapping.
		4-16-90 .MED. Added run-time config variables to tpa cxt.
		6-24-93  vas  Modified ifdefs in external definitions section for MM/D50/D100
	       10/31/93 -mpb- Added extern defs of ev_open_tpa and ev_close_tpa outside of #if TS.
	        5-16-94  vas  Revised tpa_result_struct result array sizes to accomodate a maximum
		                size pin group
                5-24-94  vas  Revised TPA Dual Port Ram structure macros for multiple TPAs
		6-02-94  vas  Corrected error in macro EV_SET_RESULT_ATTR
		6-30-95  vas  Deleted 'tester_struct_area' from tpa_dpr_struct
		7-31-97  MWS  Remove `#ifdef S_TPA #else' code.
                              Remove unneeded S_TPA #defines.
               03-01-00  jhj  LTXun07690: Removed hard coded keys.
	       04-25-01  jcp  LTXun14737: Added hw decompression flags

 **************************************************************************************************/


/**************************************************************************************************
		Requesite #include files.
 **************************************************************************************************/


#include <tester_struct.h>

#if defined(__cplusplus)
#endif /* __cplusplus */

#include <FailInfoDatabase.hxx>
#include <CCTSupport.hxx>

#include <tpa.h>
#include <tc_driver_comm.hxx>

struct tpa_result_struct {
  int32 pins[MAX_TESTER_PINS_ARRAYSIZE+1];		/* pin number of result - the last entry is used for sum where applicable */
  int32 attr[MAX_TESTER_PINS_ARRAYSIZE+1];		/* attributes of result (PASS or FAIL)  - the last entry is used for sum where applicable */
  union {
    int32 integer;			        /* integer result */
    tr_float_t floating;		        /* floating point value */
  } value[MAX_TESTER_PINS_ARRAYSIZE+1];		        /* test result values */
  int32 result_size;			        /* amount of elements used */
  int32 pattern_count[EVr_NUM_TEST_COUNT_REGS]; /* test cycle counters A and B */
  int32 pattern_pid[EVr_MAX_PATTERN_TYPE];      /* end address pattern id */
  int32 pattern_offs[EVr_MAX_PATTERN_TYPE];     /* end address offset from id */
  int32 fail_word;			        /* generic fail id word */
  statement_id data_rtls_id;	                /* id of the RTLS whose data is stored */
  statement_id last_rtls_id;	                /* id of the RTLS that is last executed */
};

struct tpa_station_struct {
    char ProgName[96];				/* Name of program */
    int NameLength;				/* length of ProgName */
    boolean Master;				/* Master program of program share */
    boolean Slave;				/* Slave program of program share */
    boolean Loaded;				/* Is there a program loaded here? */
    boolean Shared;				/* Is share being used? */
    boolean Executed;				/* has been executed */
    boolean Changed;				/* Change flag */
    char pad[4];				/* extra space */
};

struct tpa_station_source_t {
    signed int TimeStamp;
    char SourceFile[508];
};

struct tpa_dpr_struct {
    int32 tr_strobe_array[LAST_ID];
    int magic1;

    fifo_ptr tpa_to_tc_fifo;		/* points to the respective fifo */
    fifo_ptr tc_to_tpa_fifo;		/* points to the respective fifo */
    fifo_ptr tpa_error_fifo;		/* points to the respective fifo */
    fifo_ptr tpa_inter_fifo;		/* points to the respective fifo */
    

    ev_StatementIdData StatementIdArea;
    shmem_struct shmem_struct_area;    /* This area is used only in the real TPAs - it is wasted in
				          the simulate mode! */
    struct tpa_result_struct returns;
    struct ev_pattern_exec_comm_struct ExecComm;
    struct metrics_comm_struct MetricsComm;
    tc_driver_comm 	tc_comm;

    struct tpa_station_struct StationData[2];	/* data about program loaded in each head */

    dvma_data *SunDVMA;		/* The Sun DVMA memory */

    TPA_ChangeFlag TPA_Dirty; /* Dirty system to keep Ev_exec informed of the state of TPA software */

    unsigned32 TpaToTc;       /* TPA sends message flag to TC */
    int TpaPatPid;
    unsigned32 TpaPatChan;

    boolean TpaPauseComplete;   /* TPA sets flag when done with tpa_pause_flag. */

    unsigned32 TcToTpa;       /* TC sends message flag to TPA */

    // obsolete
    //struct tester_interrupt_rec TesterInterruptData;  /* Data read from tester when a tester interrupt occurs */

    struct tpa_station_source_t StationSource[2];	/* persistant name and path of loaded program */


    boolean InBreakPoint;		/* set if the tpa_server is in break point mode */

    unsigned32 TPA_RunTimeErrorFlags;
    unsigned32 TPA_RunTimeErrorData;
    boolean      HVAttenuatorFlag[1024]; // Flag to set the state of attenuator, its a per channel.

    int32 CachedCmpDiffMode [MAX_TESTER_PINS_ARRAYSIZE];	/* Cache to maintain the Compare Differential state per tester channel */
    void SetCachedCmpDiffMode (int32 tch, int32 value);
    void ResetCachedCmpDiffMode ();

    int32 CachedTermMode [MAX_TESTER_PINS_ARRAYSIZE];	/* Cache to maintain the termination mode(HD/HS) per tester channel */
    int32 GetCachedTermMode (int32 tch) const;
    void SetCachedTermMode (int32 tch, int32 value);
    void ResetCachedTermMode ();

    int magic2;			       	/* Keep this as the last element in this structure */
					/* the following must be after magic because is does not */
					/* exits in the real tpa . */

#if defined(ENVISION_TC)
    /* For simulation, the fifo's are within the same shared memory as tpa_dpr */
    tr_alignment_t align6;
    char tpa_to_tc_fifo_data[TPA_TO_TC_FIFO_SIZE];
    char tc_to_tpa_fifo_data[BREAK_PT_FIFO_SIZE];
    char tpa_error_fifo_data[TPA_ERROR_FIFO_SIZE];
    char tpa_inter_fifo_data[TPA_ERROR_FIFO_SIZE];
    ev_boot_io_struct ev_boot_io_area;		
    dvma_data SimSunDVMA[MAX_TPA];
    signed int SimTPA_Sync[100];	 /* arbitray number of elements to support the evTPA_Sync flag in simulated mode  */
#endif
}; /* tpa_dpr_struct */


/* hardware Decompression Errors that can be reported
   from the TPA to the TC. 
   The enum is used in hwp.cxx for the 
   decompression engine.
   */
enum TPA_HW_DECOMPRESSION_FLAG_BITS {
    EV_DPM_DECOMP_NO_ERROR		= 0x0000000,
    EV_DPM_CRC8_CH0_ERROR    		= 0x0000001,
    EV_DPM_CRC32_CH0_ERROR		= 0x0000002,
    EV_DPM_CRC8_CH1_ERROR    		= 0x0000004,
    EV_DPM_CRC32_CH1_ERROR		= 0x0000008,
    EV_DPM_CRC8_CH2_ERROR    		= 0x0000010,
    EV_DPM_CRC32_CH2_ERROR		= 0x0000020,
    EV_DPM_CRC8_CH3_ERROR    		= 0x0000040,
    EV_DPM_CRC32_CH3_ERROR		= 0x0000080,
    EV_DPM_DECOMP_IN_PROGRESS  		= 0x0000100,
    EV_DPM_DECOMP_DONE			= 0x0000200,
    EV_SCAN_DECOMP_IN_PRGRESS           = 0x0000001,
    EV_SCAN_CRC8_CH0_ERROR    		= 0x0000000,
    EV_SCAN_CRC32_CH0_ERROR		= 0x0000000,
    EV_SCAN_CRC8_CH1_ERROR    		= 0x0000000,
    EV_SCAN_CRC32_CH1_ERROR		= 0x0000000,
    EV_SCAN_CRC8_CH2_ERROR    		= 0x0000000,
    EV_SCAN_CRC32_CH2_ERROR		= 0x0000000,
    EV_SCAN_CRC8_CH3_ERROR    		= 0x0000000,
    EV_SCAN_CRC32_CH3_ERROR		= 0x0000000,
    EV_SCAN_CRC8_CH4_ERROR    		= 0x0000000,
    EV_SCAN_CRC32_CH4_ERROR		= 0x0000000,
    EV_SCAN_CRC8_CH5_ERROR    		= 0x0000000,
    EV_SCAN_CRC32_CH5_ERROR		= 0x0000000,
    EV_SCAN_CRC8_CH6_ERROR    		= 0x0000000,
    EV_SCAN_CRC32_CH6_ERROR		= 0x0000000,
    EV_SCAN_CRC8_CH7_ERROR    		= 0x0000000,
    EV_SCAN_CRC32_CH7_ERROR		= 0x0000000,
    EV_SCAN_CRC8_ERROR                  = 0x8000000,
    EV_SCAN_CRC32_ERROR                 = 0x4000000,
    EV_SCAN_ERROR                       = ( EV_SCAN_CRC8_ERROR  | EV_SCAN_CRC32_ERROR),
    EV_HFM_DPM_ALIAS_TABLE_ERROR	= 0x1000000,
    EV_HFM_CPM_ALIAS_TABLE_ERROR	= 0x2000000
};

enum TPA_HW_DECOMP_STATUS_FLAG_BITS {
    EV_DCMPSTS4_BIT			= 0x0,
    EV_DCMPSTS_NO_CHAN			= 0x80000000,
    EV_DCMPSTS16_BIT			= 0x40000000,
    EV_DCMPSTSAB_BIT			= 0x20000000,
    EV_DCMPSTSAC_BIT			= 0x10000000,
    EV_SCAN_CRC_BIT                     = 0x08000000,
    EV_SCAN_CH0_CRC_BITS                = 0x00000003
};

#endif /* TPA_STAGE3_H */

#ifndef _CSCDTS_H
#define _CSCDTS_H
/* ****************************************************************** */
/*                                                                    */
/*  This file contains defintions for the DTS-2070 and DTS-2075.      */
/*                                                                    */
/*   05/27/98    CLJ     Removed XVT Stuff and simplified defines for */
/*                       Operating System dependent code.             */
/*   08/19/94    GJL     Changed error codes, added new calls         */
/*   05/27/93    AED     Add talk_488 with protocol                   */
/*   10/20/92    RGL     Add min, max and percentage for start/stop   */
/*   09/24/92    RGL     Clear up prototypes.                         */
/*   08/31/92    RGL     Change read_ind_measurements parameters      */
/*                                                                    */
/*  WAVECREST, a technologies company      Edina, Minnesota           */
/*                                                                    */
/*  This software is provided to WAVECREST customers on an "as is"    */
/*  basis.                                                            */
/*                                                                    */
/*                                                                    */
/* ****************************************************************** */

#ifdef __cplusplus
extern "C" {
#endif

//
// DLL Import/Export control. Three cases
//   1. Inside ELC (export)
//   2. Outside ELC (import)
//   3. i960 (empty macro
//
//

//OVIFLAG
#define DTSAPI

#ifndef DTSAPI
#if !defined(_insideDTS_)
#define DTSAPI _declspec(dllimport)
#else
#define DTSAPI _declspec(dllexport)
#endif
#endif

/**** Uncomment for SunOS, Solaris or Hewlett Packard systems ****/
//OVIFLAG
#define  MSBfirst 1

/**** Uncomment for DOS, Windows 3.x, 95 and NT systems ****/
/* #define MSBfirst 0
*/

#if MSBfirst == 0
/**** Uncomment for Windows95 and NT systems ****/
#define WINDOWS 32
/**** Uncomment for Windows 3.x systems ****/
/* #define WINDOWS 16
*/
/**** Uncomment for DOS systems ****/
/* #define WINDOWS 0
*/
#endif

#if MSBfirst == 1                 /* Sun and HP systems                     */
//OVIFLAG #include <ugpib.h>                   /* Set INCLUDE path or add path here  */
#endif
#if MSBfirst == 0
#if WINDOWS == 16                 /* Windows 3.x                            */
#endif
#if WINDOWS == 32                 /* Windows 95 and NT                      */
#endif
#if WINDOWS == 0                  /* DOS                                    */
#endif
#endif

#ifdef DTS_GLOBAL                 /* Defined in DTS2075.cpp - Don't define
                                     in any other module.                   */
DTSAPI int dts_device_no[32];            /* arbitrary dev num assigned by NI-488   */
DTSAPI char poll_status[32];             /* Last return from ibrsp()               */
DTSAPI char esr[32];                     /* Last read of the event status reg.     */
DTSAPI int gpib_board = 0;               /* gpib board number                      */
DTSAPI int gpib_device = 5;              /* Used as index into dts_device_no[],
                                     poll_status[] and esr[]                */
#else
extern DTSAPI int dts_device_no[32];     /* arbitrary dev nums assigned by NI-488  */
extern DTSAPI char poll_status[32];      /* Last return from ibrsp()               */
extern DTSAPI char esr[32];              /* Last read of the event status reg.     */
extern DTSAPI int gpib_board;            /* gpib board number                      */
extern DTSAPI int gpib_device;           /* Used as index into dts_device_no[],
                                     poll_status[] and esr[]                */
#endif

/*
 ** Enumerate OFF and ON
 */
#define ON      (unsigned char) 1
#define OFF     (unsigned char) 0


/*
** Status byte bit definitions
*/
#define TRG_BIT     (1)
#define LCL_BIT     (2)
#define MSG_BIT     (4)
#define SDS_BIT     (8)
#define MAV_BIT     (0x10)
#define ESB_BIT     (0x20)
#define RQS_MSS_BIT (0x40)

/*
** Event byte bit definitions
*/
#define OPC_BIT     (1)
#define RQC_BIT     (2)
#define QYE_BIT     (4)
#define DDE_BIT     (8)
#define EXE_BIT     (0x10)
#define CME_BIT     (0x20)
#define URQ_BIT     (0x40)
#define PON_BIT     (0x80)

/*
** Function types
*/
#define FUNC_TPDPP   (1)
#define FUNC_TPDMM   (2)
#define FUNC_TPDPM   (3)
#define FUNC_TPDMP   (4)
#define FUNC_TTP     (5)
#define FUNC_TTM     (6)
#define FUNC_PWP     (7)
#define FUNC_PWM     (8)
#define FUNC_PER     (9)
#define FUNC_FREQ    (10)

/*
** Max length of string returned from the DTS-2070
*/
#define MAX_CHAR_FROM_DTS       130

#define MODULO(v1,v2)((v1)-((v2)*((v1)/(v2))))

/*
** Status returns (error codes) from interface routines
*/
typedef int DTS_STATUS;

#ifndef DTS_OK
#define DTS_OK                  ((DTS_STATUS)0)  /* successful */
#define DTS_ERR_NOT_FOUND       ((DTS_STATUS)-1)  /* Could not find DTS (may be explicitly assuming unit 5)  */
#define DTS_ERR_BAD_POLL_STATUS ((DTS_STATUS)-2)  /* Poll status indicates problem  */
#define DTS_ERR_COMMAND_ERROR   ((DTS_STATUS)-3)  /* DTS indicates a command error  */
#define DTS_ERR_TIMEOUT         ((DTS_STATUS)-5)  /* DTS did not respond  */
#define DTS_ERR_POLL_TIMEOUT    ((DTS_STATUS)-7)  /* DTS did not respond  */
#define DTS_ERR_WRITE_FAIL      ((DTS_STATUS)-8)  /* Failure found from ibwrt command */
#define DTS_ERR_READ_FAIL       ((DTS_STATUS)-9)  /* Failure found from ibrd command */
#define DTS_ERR_BAD_SCAN        ((DTS_STATUS)-10) /* Bad conversion of received data */
#define DTS_ERR_BAD_DATA        ((DTS_STATUS)-11) /* Bad data supplied as command argument */
#define DTS_ERR_CLEAR_FAIL      ((DTS_STATUS)-12) /* ibclr clear attempt failed */
#define DTS_ERR_OPER_FAIL       ((DTS_STATUS)-13) /* DTS operation failed */
#define DTS_ERR_PULSE_FAIL      ((DTS_STATUS)-14) /* DTS pulse find failed */
#define DTS_ERR_EXECUTION_ERROR ((DTS_STATUS)-15) /* Command execution failed in current context */
#define DTS_ERR_BAD_STROBE      ((DTS_STATUS)-16) /* Failure during strobe */
#define DTS_ERR_BURST_FAIL      ((DTS_STATUS)-17) /* Failure of time measurement */
#define DTS_ERR_INTERRUPTED     ((DTS_STATUS)-18) /* Failure due to FP entry */

//Credence added
#define DTS_ERR_PG_START     	((DTS_STATUS)-19) /* PG start returned error */
#define DTS_ERR_PG_STOP     	((DTS_STATUS)-19) /* PG stop returned error  */
#endif

#define IBSTA_ERROR    0x8000
#define IBSTA_TIMEO    0x4000

#define SHORT_TIME     5
#define LONG_TIME      100
#define PULSE_TIME     35
#define INT_CAL_TIME   345

#define MAX_VOLTAGE    1.1
#define MIN_VOLTAGE    -1.1

/* Define unit factors */
#define MEGAhertz   1.0e6
#define KILOhertz   1.0e3
#define NANOsecond  1.0e-9
#define PICOsecond (double)1.0e-12
#define MILLIsecond 1.0e-3
#define MICROsecond 1.0e-6


DTSAPI int  dts2070_init_488 ( const char * );
DTSAPI void dts2070_close_488 ( void );
DTSAPI int  dts2070_talk_488 ( const char * );
DTSAPI int  dts2070_request_and_obtain_asc ( const char *, char * );
DTSAPI int  dts2070_poll_the_dts ( char * );
DTSAPI int  dts2070_command_488 ( const char * );
DTSAPI int  dts2070_get_esr ( char * );
DTSAPI int  dts2070_acquire_all ( int, double *, double *, double *, double * );
DTSAPI int  dts2070_get_ch1_max ( double * );
DTSAPI int  dts2070_get_ch1_min ( double * );
DTSAPI int  dts2070_get_ch2_max ( double * );
DTSAPI int  dts2070_get_ch2_min ( double * );
DTSAPI int  dts2070_request_obtain_double ( char *, double * );
DTSAPI int  dts2070_poll_while_mask_true ( long, char );
DTSAPI int  dts2070_poll_until_mask_true ( long, int );
DTSAPI int  dts2070_set_dts_parameter ( const char *, const char * );
DTSAPI int  dts2070_set_sample_size ( long );
DTSAPI int  dts2070_activate_pulse_finder ( void );
DTSAPI int  dts2070_set_start_voltage ( double );
DTSAPI int  dts2070_set_stop_voltage ( double );
DTSAPI int  dts2070_set_filter_maximum ( double );
DTSAPI int  dts2070_set_filter_minimum ( double );
DTSAPI int  dts2070_set_burst_timeout ( long );
DTSAPI int  dts2070_turn_filter_off ( void );
DTSAPI int  dts2070_turn_filter_on ( void );
DTSAPI int  dts2070_acquire_meas ( int, double *, double * );
DTSAPI int  dts2070_meas_data ( unsigned char* data , int *size, void (*start_pg)()) ;

#ifdef __cplusplus
}
#endif
//OVIFLAG anything below this was added by Ovi in Diamond 4/07


#include "CSCBasicTypes.h"
#include "CSCKalosRT.h"


struct dtsMeasurements {
	double average;
	double jitter;
	double minimum;
	double maximum;
};

enum CSCDtsErrMsg { DtsTrace, DtsInfo, DtsWarning, DtsError } ;
enum DtsMode { PWP, TPDPP, TPDPM, TPDMP, TPDMM, PWN, PER, PREV_MEAS } ;

#if DOUBLE_DATA
#define WORD_SIZE	8
#else
#define WORD_SIZE	4
#endif

#define DTS_ATTEN_RESISTOR 470
#define DTS_ATTENUATION (50 / (110.0 + DTS_ATTEN_RESISTOR))
// #define DTS_UTIL_THRESHOLD (3.3 / 4.0)
// Existing Vernier levels 12/8/08
#define U32 csc::UINT32
#define DTS_VIH 3.8
#define DTS_VIL -1.0
#define DTS_THRESHOLD (DTS_ATTENUATION * (DTS_VIH+DTS_VIL)/ 2)
// New standard deskew thresholds
#define V_SWING 3.0 /* vih-vil */
#define VOL_OUTWAY -800e-3
#define VOH_OUTWAY (V_SWING - VOL_OUTWAY)
#define DTS_DESKEW_THRESHOLD (DTS_ATTENUATION * V_SWING / 2)

namespace CSC {
	namespace Diag {
		class CSCDts {
		private:
				CSCKalosRT* pRT ;
				DTS_STATUS dtsSetPWMode(int chan);
				DTS_STATUS dtsSetTPDPPMode();
				DTS_STATUS dtsSetTPDPMMode();
				DTS_STATUS dtsSetTPDMPMode();
				DTS_STATUS dtsSetTPDMMMode();
				DTS_STATUS dtsSetPERMode();
				DTS_STATUS dtsTalk(const char* cmd);
				void Emsg(CSCDtsErrMsg msg1, const char* msg2, ... );
                bool m_timeFilt;
                double m_pfLow[2], m_pfHigh[2];
		public:
				CSCDts(CSCKalosRT* p_rt);
				CSCDts();  //mk
				~CSCDts();
				bool isSimulation();
				void dtsInit(const char* args);
				void dtsClose();
				DTS_STATUS dtsMeasurePW(dtsMeasurements& data);
				DTS_STATUS dtsMeasureTPDPP(dtsMeasurements& data);
				DTS_STATUS dtsMeasureTPDPM(dtsMeasurements& data);
				DTS_STATUS dtsMeasureTPDMP(dtsMeasurements& data);
				DTS_STATUS dtsMeasureTPDMM(dtsMeasurements& data);
                DTS_STATUS dtsMeasurePrevious(dtsMeasurements& data);
                static double UtilThreshold(void);
				DTS_STATUS dtsSetTriggerLevels(double start, double stop);
                DTS_STATUS dtsSetTimeFilter (double min, double max);
                DTS_STATUS dtsClearTimeFilter (void);
				DTS_STATUS dtsSetSampleCount(int count);
				DTS_STATUS dtsSetTimeout(int seconds);
				DTS_STATUS dtsActivatePulseFinder(DtsMode mode);
                double dtsMidVoltage(int chan);
				DTS_STATUS dts_setMode(DtsMode mode, double start, double stop, int chan = 0);
				void dts_find_pulse();
			        DTS_STATUS dts_setup(DtsMode mode, U32 sampleCount, double trigLo, double trigHi);
				int dts_start_measure_stop( DtsMode mode, struct dtsMeasurements& Mes, U32 delay);
                static const char *errorText (DTS_STATUS stat);
		};
	}
}

typedef enum { DRVSIDE, EXPSIDE } CdCalDir ;

#endif

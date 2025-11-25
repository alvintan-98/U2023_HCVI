//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVe_Utilities.hxx
// Created: Feb 17, 1995
// Description:
// History:
//    05-12-99  vas  PMU/PPMU relay sequencing support for Test Methods (SPR LTXun02409).
//    04-10-01  jw   Added VX4 PPMU current range values and bits (SPR LTXun16348).
//

#ifndef EVE_UTILITIES_HXX
#define EVE_UTILITIES_HXX

#include <primitives.h>
#include <tr_typedefs.h>
#include <Pgid.hxx>
#include <stdarg.h>

#define FORCE_MODE 0
#define MEASURE_MODE 1

// Define this to be the buffer size you want + 1
#define EVe_TMS_MAX_BUFF_SIZE    257 

class EVe_TMSCommBlock {
	private:
		volatile int   WOff;
		volatile int   ROff;
		volatile char  Data[ EVe_TMS_MAX_BUFF_SIZE ];
	public:
		EVe_TMSCommBlock();
		~EVe_TMSCommBlock();

		int Send(void *data, int len) volatile;
		int Receive(void *data, int len) volatile;
		int WaitTillReceived(void) volatile const;
};

#if defined(TPA)
#include <ev_TM_dps.hxx>
#include <ev_TM_cbit.hxx>
#include <ev_TM_cps.hxx>
#include <include/pps.h>
#endif

boolean EVe_VerifyPinGroup(const EV_Pgid&);
			// This makes sure that the given pin group is actually
			// loaded to the hardware. Note that this should be
			// called on any pin group before the etic is actually
			// instantiated. 

class SOCK_IPC;


//  runtime error checking

void	EVe_ClearRunTimeErrorFlags();

void    EVe_EnableRunTimeErrorCheck ();











#if !defined(TPA)
void oops (char *buff);
void EVe_CheckResolveNeeded();

#else
#endif

#if defined(TPA)

#include <ArrayId.hxx>
#include <Multi_Float.hxx>

struct PinInfo
{
    unsigned16 Channel;
    unsigned16 Site;
    int32 Index;
    void SetInfo (unsigned16 channel, unsigned16 site);
    void SetInfo (unsigned16 channel, unsigned16 site, int32 index);
};

struct PinStruct
{
    ev_ArrayInt *PinData;
    int NumPinData;
    ev_multi_float *LoLimData;
    ev_multi_float *HiLimData;
};

void EV_ARRAY_WRITE (reg_names reg, PinStruct pin_array, int32 val);
void EV_ARRAY_WRITE_F (reg_names reg, PinStruct pin_array, ev_multi_float *val);
int32 EV_ARRAY_READ (reg_names reg, PinStruct pin_array);


int ev_PpmuMakeMeasurement(EV_Pgid &pin_group, int Average);
int ev_PpmuMakeMeasurement(evTestCh &channel, int Average);
int ev_PpmuMakeMeasurement(unsigned short *InhibitMask, int NumBoards, int Average);

void ev_PpmuPreConnect(const EV_Pgid& pin_def, ev_RTLS_on_off state);
void ev_PpmuPostConnect(const EV_Pgid& pin_def, ev_RTLS_on_off state);
void ev_PpmuPreConnectArray(PinStruct pin_array, ev_RTLS_on_off state);
void ev_PpmuPostConnectArray(PinStruct pin_array, ev_RTLS_on_off state);
boolean ev_ConnectPEC_PMU(evTestCh test_pin, int& connected_board);
boolean within_ppmu_current_spec(int mode, tr_float_t minI, tr_float_t maxI, int channel = 0);
boolean within_ppmu_voltage_spec(int mode, tr_float_t minV, tr_float_t maxV, int channel = 0);
boolean within_ppmu_voltage_clamp_spec(int mode, tr_float_t minVClmap, tr_float_t maxVClamp, int channel = 0);

boolean ev_IsDVM (); /* TRUE if in DVM (X2) mode, FALSE if not */

void CheckBusyBit (reg_names reg_name, const EV_Pgid& pin_def); 
void CheckBusyBit (reg_names reg_name, PinStruct pin_array) ;
void ev_PpmuPreConnect(evTestCh *test_pins, int num_chans, ev_RTLS_on_off state);
void ev_PpmuPostConnect(evTestCh *test_pins, int num_chans, ev_RTLS_on_off state);

#endif /* TPA */


#if !TPA


class evc_PecResourceGroups {
	public:
		evc_PecResourceGroups();

		evc_PecResourceGroups& operator= (const evc_PecResourceGroups& other);

		evc_PecResourceGroups( const evc_PecResourceGroups& other );
		void setF_Load(evc_Pgid &pins);
		void setF_PPMU(evc_Pgid &pins);
		void setF_CPMU(evc_Pgid &pins);
		void setM_PPMU(evc_Pgid &pins);
		void setM_CPMU(evc_Pgid &pins);
		
	private:
		EV_Pgid forceLoad;
		EV_Pgid forcePPMU;
		EV_Pgid forceCPMU;
		EV_Pgid measurePPMU;
		EV_Pgid measureCPMU;

};

// declare the prototypes





reg_names get_ppmu_clamp_register(boolean high);
boolean within_ppmu_I_spec(int mode, tr_float_t minI, tr_float_t maxI, int channel =0);
boolean within_ppmu_V_spec(int mode, tr_float_t minV, tr_float_t maxV, int channel =0);
boolean within_ppmu_V_clamp_spec(int mode, tr_float_t minV, tr_float_t maxV, int channel =0);
void get_FVMI_pins(evc_PecResourceGroups &groups, evc_Pgid &pgid, tr_float_t  fV , tr_float_t  maxI, tr_float_t minI = TR_NO_FLOAT  );
void get_FIMV_pins(evc_PecResourceGroups &groups, evc_Pgid &pgid, tr_float_t  fI , tr_float_t  maxV, tr_float_t minV = TR_NO_FLOAT, tr_float_t minVClamp = TR_NO_FLOAT, tr_float_t maxVClamp = TR_NO_FLOAT);

tr_float_t GetMinDVHDVLseparation (const EV_Pgid& pin_def);
tr_float_t GetMinTCHTCLClampseparation (const EV_Pgid &pin_def);

boolean ev_StuffPinNameFromChannel(char *buff, int buff_len, int &sitenum, int32 channel);

class evc_TesterResourceGroups {
	public:
		evc_TesterResourceGroups();

		evc_TesterResourceGroups& operator= (const evc_TesterResourceGroups& other);

		evc_TesterResourceGroups( const evc_TesterResourceGroups& other );

		evc_Pgid GetMemberPins();
		void AddMemberPin(int pin);

		evc_Pgid GetNonMemberPins();
		void AddNonMemberPin(int pin);

		void clear();

	private:
		EV_Pgid memberPins;
		EV_Pgid nonmemberPins;

};

evc_Pgid get_tester_resource_pins(evc_TesterResourceGroups &groups, const EV_Pgid &pgid, ...);  
                                  // variable arguments expects one or more ev_TesterResourceType arguments
                                  // Note: the last ev_TesterResourceType must be ev_MaxResourceType to 
                                  //       terminate the list of types

#endif

typedef enum {
    EVx_ECPS_ExecutionOK,
    EVx_ECPS_PowerUpOK,
    EVx_ECPS_PatternBurstOK,
    EVx_ECPS_PauseLoopOK,
    EVx_ECPS_AbortExecution,
    EVx_ECPS_HardwareFault
} evx_ecps_check;                     

typedef enum {
    EVx_ECPS_Temperature
} evx_power_query_mode;

int32 CheckECPSTemperatureStatus (evx_ecps_check check_type);

#endif

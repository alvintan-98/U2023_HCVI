/*
 * Copyright (c) 2004 LTX Corporation
 * All Rights Reserved
 */

#include <Fx.h>
#include <FXConst.h>
#include <EVm_PatternLoad.h>
#include <EVm_PatternExec.h>
#include <EVm_Clocks.h>
#include <EVm_Levels.h>
#include <EVm_Control.h>
#include <EVm_WriteReg.h>
#include <EVm_ChanMap.h>
#include <EVm_FailProc.h>
#include <VirtualSlotTable.h>
#include <EVm_InstrumentShadow.h>
#include <EVm_PatternLoadDebug.h>
#include <EVm_ChanMapImp.h>
#include <EVm_SystemReset.h>
#include <EVm_SyncBus.h>
#include <IDriver.h>
// This functions check to see if board is in the slot
// TBD: must be populated to use actual hw logic.

BOOL LtxFx::IsThis (UINT slot)
{
   return true;
}

BOOL LtxFx::IsPECFX (UINT slot)
{
   return true;
}

BOOL LtxFx::IsTMBDFX (UINT slot)
{
   return true;
}

BOOL LtxFx::IsFACFX ( void )
{
   return true;
}

BOOL LtxFx::IsLtxFx ( void )
{
   return true;
}


#ifdef WIN32
#include <IMasterList.h>
#include <EvPinResource.h>

void EVHWP_API MsdHWPStartup();

int LtxFx::Init( void )
{
	MsdHWPStartup();

	EvResource * map = (EvResource *)IMasterList::GetPinMapping(EV_INSTRUMENT);

	if (!map)
	{
		map = new EvResource;
		map->MapOneToOne ();
		IMasterList::SetPinMapping (EV_INSTRUMENT, map);
	}

	msd_init_inst_shadow();    
    msd_patterns_clear();
	return 0;
}

#else

int LtxFx::Init( void )
{
    // Make the shadow forget the settings:
    msd_init_inst_shadow();    
    msd_patterns_clear();
    return 0;
}

#endif  // WIN32

int LtxFx::InitShadow( void )
{
	// Connect and initialize fx1 instrument shadow
	MSD_STATUS sts = msd_init_inst_shadow();
	return (sts == MSD_OK)? 1 : 0;
}

int LtxFx::ConnectShadow( void )
{
	// Connect instrument shadow, no initialization
	MSD_STATUS sts = msd_connect_inst_shadow();
	return (sts == MSD_OK)? 1 : 0;
}

void LtxFx::CloseShadow( void )
{
	// Close fx1 instrument shadow before disconnecting or removing
	// shared memory segments
    msd_patterns_clear();
	msd_close_inst_shadow();
}

////////////////////////////////////////////////////////////////////
// Pin mapping, multi-site support
//
////////////////////////////////////////////////////////////////////




MSD_STATUS LtxFx::SetEnabledSites ( ev_SiteInfo sites)
{
	return EVm_SetEnabledSites(sites);
}
	
MSD_STATUS LtxFx::SetLoadedSites ( const ev_SiteInfo sites)
{
	return EVm_SetLoadedSites(sites);
}


MSD_STATUS LtxFx::MapDUTPin (const int pin, const ev_SiteNumber site, const int chan)
{
	return EVm_MapDUTPin(pin, site, chan);
}




//////////////////////////////////////////////////////////
// Pgid conversion support
//
//////////////////////////////////////////////////////////

EV_Pgid LtxFx::ChannelToPgid(const int chan)
{
	return EVm_ChannelToPgid(chan);
}


///////////////////////////////////////////////////////////////////
// Register I/O
//
///////////////////////////////////////////////////////////////////




void LtxFx::WriteInt32Register(reg_names reg_name, const EV_Pgid& pin_def, int32 value)
 {
   return  ::msd_write_int(reg_name, pin_def, value);
 };




void LtxFx::WriteInt32Register(reg_names reg_name, int32 value)
{
   return  ::msd_write_int(reg_name,value);
};





////////////////////////////////////////////////////////////////////
// Clocks programming 
////////////////////////////////////////////////////////////////////
MSD_STATUS LtxFx::InitClocks ()
{
	return (MSD_STATUS)EVm_InitClocks();
}






















////////////////////////////////////////////////////////////////////
// Sync Bus Clock programming 
// Not finalized (11/19/2004)
////////////////////////////////////////////////////////////////////



//////////////////////////////////////////////////////////////////
// Timing Set Programming
//////////////////////////////////////////////////////////////////











/////////////////////////////////////////////////////////
// Drive off marker mode
//
/////////////////////////////////////////////////////////


/////////////////////////////////////////////////////////
// Voltage specification
//
/////////////////////////////////////////////////////////
MSD_STATUS LtxFx::SetLevels( const EV_Pgid& pgid, MSD_LEVEL_TYPE ltype, float levelVal )
{
  	return EVm_SetLevels( pgid, ltype, levelVal );
}


///////////////////////////////////////////////////////////////
// Digital Pin Connections
//
///////////////////////////////////////////////////////////////
MSD_STATUS LtxFx::DisconnectRelays( void )
 {
	return EVm_DisconnectRelays();
 };

 MSD_STATUS LtxFx::SetPinRelay( const EV_Pgid& pgid, FX1_RELAY ctype, BOOL close, int index )
 {
 	return EVm_SetPinRelay( pgid,ctype,close,index);
 };


///////////////////////////////////////////////////////////
// Pin driver and load control
//
///////////////////////////////////////////////////////////
MSD_STATUS LtxFx::SetPinState( const EV_Pgid& pgid, MSD_PIN_STATE state, BOOL static_mode)
{
 	return EVm_SetPinState( pgid, state, static_mode);
};


MSD_STATUS LtxFx::ReadPinComparators( const EV_Pgid& pgid, BOOL highComp, ev_multi_int32 *bool_results )
{
 	return EVm_ReadPinComparators( pgid, highComp, bool_results);
};




/////////////////////////////////////////////////////////////
// PPMU
//
//////////////////////////////////////////////////////////////




MSD_STATUS LtxFx::PPMUSetVMeasureI (const EV_Pgid& pins, const FX1_PPMU_I_RANGE range, const float voltage)
{
	return EVm_PPMUSetVMeasureI (pins, range,  voltage);
}



















// PPMU Read backs









// PPMU Get backs











MSD_STATUS LtxFx::PatternDump(const char * patternName, const char * fileName, const int flags	)
{
	 return EVm_PatternDump(patternName, fileName, flags);
}




MSD_STATUS LtxFx::CPMDebugBurstEnable(const char* startLabel, const bool extTriggerEnable)
{
	return EVm_CPMDebugBurstEnable(startLabel, extTriggerEnable);
}

MSD_STATUS LtxFx::ForceIdle(void)
{
	return EVm_ForceIdle();
}













////////////////////////////////////////////////////////////////////
// Fail processing
//
////////////////////////////////////////////////////////////////////

MSD_STATUS LtxFx:: FirstFail(const MSD_FIRST_FAIL_MODE failMode)
{
	return EVm_FirstFail(failMode);
}













////
////STISTATUS StiDdp::GetPinDelays(const char * chanMap, const char * tsetName, const DDP_TIMING_EDGE   edgeType,
////		double *startTime, double *endTime)
////{
////	return DdpGetPinDelays(chanMap, tsetName, edgeType, startTime, endTime);
////}
////
////STISTATUS StiDdp::ClockSelect(const char * ChanMap, const DDP_CLOCK_SET clock_source)
////{
////	return DdpClockSelect(ChanMap, clock_source);
////}


////STISTATUS StiDdp::GetFormat(const char * ChanMap, DDP_FORMAT * format)
////{
////	return DdpGetFormat(ChanMap, format);
////}
////
////// Voltage Spec
////
////STISTATUS StiDdp::SetRef(const char * ChanMap, const DDP_REF reference, 	const double value,
////														const BOOL	 calFlag)
////{
////	return DdpSetRef(ChanMap, reference, value, calFlag);
////}
////
////
////STISTATUS StiDdp::GetRef(const char * ChanMap, const DDP_REF reference, 	double * value,
////														const BOOL	 calFlag)
////{
////	return DdpGetRef(ChanMap, reference, value, calFlag);
////}
////STISTATUS StiDdp::GetShadowRef(const char * ChanMap, const DDP_REF reference, 	double * value,
////														const BOOL	 calFlag)
////{
////	return DdpGetShadowRef(ChanMap, reference, value, calFlag);
////}
////
////STISTATUS StiDdp::SetMultiplex (const char * ChanMap, BOOL value)
////{
////	return DdpSetMultiplex (ChanMap,value);
////}
////
////STISTATUS StiDdp::GetMultiplex (const char * ChanMap, BOOL * value, BOOL * isEven)
////{
////	return DdpGetMultiplex (ChanMap, value, isEven);
////}
////
////STISTATUS StiDdp::GetClock (const char * ChanMap, DDP_CLOCK_SET * value)
////{
////	return DdpGetClock (ChanMap, value);
////}
////
////STISTATUS StiDdp::SetClock (const char * ChanMap, const DDP_CLOCK_SET value)
////{
////	return DdpSetClock (ChanMap, value);
////}
////
////// KeepAlive mode Programming
////STISTATUS StiDdp::KeepAliveStatus ( const char * channelMap,  BOOL * status)
////{
////	return DdpKeepAliveStatus (channelMap, status);
////}
////
////STISTATUS StiDdp::KeepAlive(const char * ChanMap, const DDP_PIN_DATA kaData)
////{
////	return DdpKeepAlive(ChanMap, kaData);
////}
////
////STISTATUS StiDdp::KeepAliveTset(const char * TsetName)
////{
////	return DdpKeepAliveTset(TsetName);
////}
////
////STISTATUS StiDdp::KeepAliveEnable(const char * ChanMap)
////{
////	return DdpKeepAliveEnable(ChanMap);
////}
////
////STISTATUS StiDdp::KeepAliveDisable(const char * ChanMap)
////{
////	return DdpKeepAliveDisable(ChanMap);
////}
////
////// Pin Relay Control
////
////STISTATUS StiDdp::ClearRelays(void)
////{
////	return DdpClearRelays();
////}
////
////STISTATUS StiDdp::PinRelayState(const char * ChanMap, const DDP_PIN_STATE pinState)
////{
////	return DdpPinRelayState(ChanMap, pinState);
////}
////
////STISTATUS StiDdp::OnePinRelayState(const char * ChanMap, const int PinNumber,
////												const DDP_PIN_STATE PinState)
////{
////	return DdpOnePinRelayState(ChanMap, PinNumber, PinState);
////}
////
////STISTATUS StiDdp::PinRelay(const char * ChanMap, const DDP_PIN_RELAY relaySelect,
////												const DDP_RELAY_STATE  relayState)
////{
////	return DdpPinRelay(ChanMap, relaySelect, relayState);
////}
////
////STISTATUS StiDdp::OnePinRelay(const char * chanMap, const int pinNumber,
////			const DDP_PIN_RELAY relaySelect, const DDP_RELAY_STATE  relayState)
////{
////	return DdpOnePinRelay(chanMap, pinNumber, relaySelect, relayState);
////}
////
////// Pin Control
////STISTATUS StiDdp::GetUserPinControl(const char *chanMap, const DDP_PIN_VALUE pinValue, int * value)
////{
////	return DdpGetUserPinControl(chanMap, pinValue, value);
////}
////
////
////STISTATUS StiDdp::SetUserPinControl(const char *chanMap, const DDP_PIN_VALUE pinValue)
////{
////	return DdpSetUserPinControl(chanMap, pinValue);
////}
////
////STISTATUS StiDdp::ClearUserPinControl(const char *chanMap)
////{
////	return DdpClearUserPinControl(chanMap);
////}
////
////STISTATUS StiDdp::SetPatternPinControl(const char *chanMap, const DDP_PIN_VALUE pinValue)
////{
////	return DdpSetPatternPinControl(chanMap, pinValue);
////}
////
////STISTATUS StiDdp::SetCompPowerDown(const char *chanMap, const DDP_PIN_VALUE val)
////{
////	return DdpSetCompPowerDown(chanMap, val);
////}
////
////STISTATUS StiDdp::SetDrvPowerDown(const char *chanMap, const DDP_PIN_VALUE val)
////{
////	return DdpSetDrvPowerDown(chanMap, val);
////}
////

////// PMU Support
////
////STISTATUS StiDdp::PMUSetMeasureI(const char * chanMap, const DDP_PMU_I_RANGE range,
////    						const double voltage, const BOOL calFlag)
////{
////	return DdpPMUSetMeasureI(chanMap, range, voltage, calFlag);
////}
////
////STISTATUS StiDdp::PMUSetMeasureV( const char * chanMap, const DDP_PMU_I_RANGE range,
////		const double current, const BOOL calFlag, const double clamp_lo, const double clamp_hi)
////{
////	return DdpPMUSetMeasureV(chanMap, range, current, calFlag, clamp_lo, clamp_hi);
////}
////
////STISTATUS StiDdp::PMUMeasure(const char * chanMap, double results[], const BOOL calFlag, BOOL CM_CalFlag)
////{
////	return DdpPMUMeasure(chanMap, results, calFlag, CM_CalFlag);
////}
////
////
////// TMU Usage
////
////STISTATUS StiDdp::TMUArmChannel(char * armChannel, DDP_TMU_SLOPE slope, DDP_TMU_COMP comp, const BOOL busConnect)
////{
////	return DdpTMUArmChannel(armChannel, slope, comp, busConnect);
////}
////
////STISTATUS StiDdp::TMULastError ( USHORT *error_code )
////{
////	return DdpTMULastError ( error_code );
////}
////
////STISTATUS StiDdp::TMURising(DDP_TMU_ARM_SRC armSrc, char * measChannel, double expectValue,
////												const BOOL calFlag)
////{
////	return DdpTMURising(armSrc, measChannel, expectValue, calFlag);
////}
////
////STISTATUS StiDdp::TMUFalling(DDP_TMU_ARM_SRC armSrc, char * measChannel, double expectValue,
////														const BOOL	calFlag)
////{
////	return DdpTMUFalling(armSrc, measChannel, expectValue, calFlag);
////}
////	
////STISTATUS StiDdp::TMUFrequency(DDP_TMU_ARM_SRC armSrc, char * measChannel, DDP_TMU_SLOPE slope,
////		double gateTime, DDP_TMU_COMP comp, double expectFreq, const BOOL calFlag, const BOOL busConnect)
////{
////	return DdpTMUFrequency(armSrc, measChannel, slope, gateTime, comp, expectFreq, calFlag, busConnect);
////}
////
////STISTATUS StiDdp::TMUPulse(DDP_TMU_ARM_SRC armSrc, char * measChannel, DDP_TMU_SLOPE slopeStart,
////						DDP_TMU_SLOPE slopeStop, DDP_TMU_COMP compStart, DDP_TMU_COMP compStop,
////						double holdOffTime, double expectTime, const BOOL calFlag)
////{
////	return DdpTMUPulse(armSrc, measChannel, slopeStart, slopeStop, compStart, compStop,
////						holdOffTime, expectTime, calFlag);
////}
////
////STISTATUS StiDdp::TMUDelay(DDP_TMU_ARM_SRC armSrc, char * measChannel1, DDP_TMU_SLOPE slope1,
////						char * measChannel2, DDP_TMU_SLOPE slope2,	DDP_TMU_COMP compStart,
////						DDP_TMU_COMP compStop, double holdOffTime, double expectTime,
////						const BOOL calFlag, const BOOL busStart, const BOOL busStop)
////{
////	return DdpTMUDelay(armSrc, measChannel1, slope1, measChannel2, slope2,	compStart,
////						compStop, holdOffTime, expectTime, calFlag, busStart, busStop);
////}
////
////STISTATUS StiDdp::TMUArm(void)
////{
////	return DdpTMUArm();
////}
////
////STISTATUS StiDdp::TMUMeasure(double *result, double timeout, const BOOL calFlag)
////{
////	return DdpTMUMeasure(result, timeout, calFlag);
////}
////
////STISTATUS StiDdp::TMUMeasureM(double result[], double timeout, const BOOL calFlag)
////{
////	return DdpTMUMeasureM(result, timeout, calFlag);
////}
////
////STISTATUS StiDdp::TMUResetTMU(void)
////{
////	return DdpTMUResetTMU();
////}


//////////// PatternLoad Debug

 MSD_STATUS LtxFx::msd_patterns_clear()
 {
  return  ::msd_patterns_clear();
 };


 MSD_STATUS LtxFx::msd_pattern_list_dump()
 {
  return   ::msd_pattern_list_dump();
 };

 MSD_STATUS LtxFx::msd_timing_set_list_dump()
 {
  return   ::msd_timing_set_list_dump();
 };

 MSD_STATUS LtxFx::msd_pattern_labels_dump(const char* patternName)
 {
  return   ::msd_pattern_labels_dump( patternName);
 };



 MSD_STATUS LtxFx::msd_pattern_dpm_dump(const char* patternName)
 {
  return   ::msd_pattern_dpm_dump( patternName);
 };

 MSD_STATUS LtxFx::msd_pattern_cpm_dump(const char* patternName)
 {
  return   ::msd_pattern_cpm_dump( patternName);
 };

 MSD_STATUS LtxFx::msd_dpm_dump(const EV_Pgid& pgid, unsigned int startAddr, unsigned int numVectors)
 {
  return   ::msd_dpm_dump( pgid, startAddr, numVectors);
 };

 MSD_STATUS LtxFx::msd_cpm_dump(const EV_Pgid& pgid, unsigned int startAddr, unsigned int numVectors)
 {
  return   ::msd_cpm_dump( pgid, startAddr, numVectors);
 };

 MSD_STATUS LtxFx::msd_dpm_sim_dump(const EV_Pgid& pgid, unsigned int startAddr, unsigned int numVectors)
 {
  return   ::msd_dpm_sim_dump( pgid, startAddr, numVectors);
 };

 MSD_STATUS LtxFx::msd_cpm_sim_dump(const EV_Pgid& pgid, unsigned int startAddr, unsigned int numVectors)
 {
  return   ::msd_cpm_sim_dump( pgid, startAddr, numVectors);
 };




 //MSD_STATUS LtxFx::msd_read_dpm_vector_data(const EV_Pgid& pgid, unsigned int startAddr, unsigned int numVectors, unsigned int* result)
 //{
 // return   ::msd_read_dpm_vector_data(pgid, startAddr, numVectors, result);
 //};

///////////// ReadReg


/////////////// WriteReg







 

// Temporary
#ifdef WIN32
EVHWP_API SetHwpTraceFunc(FXTRACEFUNC func);
FXTRACEFUNC FxTraceFunc;
FXTRACEFUNC FxTraceErrorFunc;

void LtxFx::SetTraceFunc(FXTRACEFUNC func)
{
	FxTraceFunc=func;
	SetHwpTraceFunc(func);
}

void LtxFx::SetTraceErrorFunc(FXTRACEFUNC func)
{
	FxTraceErrorFunc=func;
}

 EVHWP_API  SetSimulationFlag(BOOL sim);


void LtxFx::SetSimulation(BOOL mode)
{
	SetSimulationFlag(mode);
}

#else
void LtxFx::SetTraceFunc(FXTRACEFUNC func)
{

}

void LtxFx::SetTraceErrorFunc(FXTRACEFUNC func)
{

}

void LtxFx::SetSimulation(BOOL mode)
{
//	SetSimulationFlag(mode);
}

#endif


LtxFx::LtxFx()
{
}

#define PECFX_CHANNELS_PER_SLOT 16

 int LtxFx::GetSlotForPin(EV_Pgid pgid, int site)
 {
	return this->GetPhysicalSlot(int(pgid.GetTCNum(site)/PECFX_CHANNELS_PER_SLOT)&Num_MSD_Slot_Mask);
 }

 EV_Pgid LtxFx::GetPinsForSlot(int slot)
 {
	 EV_Pgid result;
	 EV_Pgid chan;
	 result = MSDCreateTmpPgid(); 
	 int virtSlot=this->GetVirtualSlot(slot);
	 TESTHEAD_SLOT_TYPE InstType = StiIDriver::GetBoardType(slot);
	 if (virtSlot>=0)
	 {
		 for (int i=0;i<PECFX_CHANNELS_PER_SLOT;i++) 
		 {
			 chan = ChannelToPgid(virtSlot*PECFX_CHANNELS_PER_SLOT+i);
				result+=chan;

			 if ( InstType == TH_SLOT_PECHD) {
			   chan = ChannelToPgid( (virtSlot*PECFX_CHANNELS_PER_SLOT)+i+512);
			     result+=chan;
			 }	  
		 } 
	   }
	 return result;
 }

 int LtxFx::GetVirtualSlot (int slot)
 {
	 // Supports PECFX, PECHV, PECHS (16 TCH), PECHD (16 TCH)
	 return msd_GetPecVirtualSlot(slot);
 }

 int LtxFx::GetPhysicalSlot(int virtSlot)
 {
	 // Supports PECFX, PECHV, PECHS (16 TCH), PECHD (16 TCH)
	 return msd_GetPecPhysicalSlot(virtSlot);
 }

 void LtxFx::SetVirtualSlot(int slot, int virtSlot)
 {	
     
 }
 
void LtxFx::EnableRiderBus(int slot)
 {	
     EVm_EnableRefclkRiderBus(slot);
 }
 
void LtxFx::DisableRiderBus(int slot)
 {	
     EVm_DisableRefclkRiderBus(slot);     
 } 

void LtxFx::SystemReset(ev_RTLS_sys_resources type)
{
	msd_system_reset(type);
}

void LtxFx::ApplyLevelsCal(struct EVk_levels_cal_t* calTable)
{
	msd_apply_levels_cal(calTable);
}

void LtxFx::SaveLevelsCal(struct EVk_levels_cal_t* calTable)
{
	msd_save_levels_cal(calTable);
}

void LtxFx::LoadLevelsCal(struct EVk_levels_cal_t* calTable)
{
	msd_load_levels_cal(calTable);
}

void LtxFx::InitLevelsCal(struct EVk_levels_cal_t* calTable)
{
	msd_init_levels_cal(calTable);
}

void LtxFx::UseDefaultLevelsCal()
{
	msd_reset_default_levels_cal();
}

void LtxFx::UseActualLevelsCal()
{
	msd_use_levels_cal();
}

//syncbus




MSD_STATUS LtxFx::DisablePatternGlobalFlagOnSync ()
{
    return EVm_DisablePatternGlobalFlagOnSync();
}

// Register Send








// Capture















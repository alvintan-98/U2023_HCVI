#ifndef FX_H
#define FX_H

#include "EVm_Include.h"
#include "FxBase.h"


#define NO_REGISTER_NAMES_INCLUDES
#include "FX1_register_names.h"
#undef NO_REGISTER_NAMES_INCLUDES
////
#include "Multisite.hxx"
#include "Pgid.hxx"
#include "Multi_Boolean.hxx"
#include "Multi_Float.hxx"
#include "Multi_Double.hxx"
#include "Multi_Int32.hxx"

#include <mtplib/system_reset_flags.h> //for SystemReset()
#include <std_cal.h> //for levels cal

#ifndef  TR_NO_FLOAT
#define  TR_NO_FLOAT        8.589934592e9 //From ltx_mtp/mtplib/evx_typedefs.hxx
#endif

//FIXME !!!!
#define MAX_OEM_SLOT 256

class MSD_ETIC_API LtxFx:public LtxFxBase
{
    public:

	LtxFx(); 
	virtual ~LtxFx() {}

	BOOL IsLtxFx ();
	BOOL IsThis (UINT slot);
	BOOL IsPECFX (UINT slot);
	BOOL IsTMBDFX (UINT slot);
	BOOL IsFACFX ( void );
	virtual int Init( void );

	// Pin mapping, multi-site support
	MSD_STATUS SetEnabledSites ( ev_SiteInfo sites);


	MSD_STATUS SetSiteLoaded ( const ev_SiteNumber siteNum);
	MSD_STATUS SetLoadedSites ( const ev_SiteInfo sites);

	MSD_STATUS MapDUTPin (const int pin, const ev_SiteNumber site, const int chan);

	// Pgid conversion support
	EV_Pgid ChannelToPgid(const int chan);


	// Register I/O for debug purposes


	void WriteInt32Register (reg_names regName, int32 value);
	void WriteInt32Register (reg_names regName, const EV_Pgid& pins, int32 value);


	// Clocks programming 
        MSD_STATUS InitClocks ();
	
        // Not finalized (11/19/2004)

	// Timing Set Programming





	// Drive off marker mode
	
	// Voltage specification
	MSD_STATUS SetLevels( const EV_Pgid& pgid, MSD_LEVEL_TYPE ltype, float levelVal );

	// Digital Pin Connections
	MSD_STATUS DisconnectRelays( void );
	MSD_STATUS SetPinRelay( const EV_Pgid& pgid, FX1_RELAY ctype, BOOL close, int index );

	// Pin driver and load control
	MSD_STATUS SetPinState( const EV_Pgid& pgid, MSD_PIN_STATE state, BOOL static_mode = FALSE );
	MSD_STATUS ReadPinComparators( const EV_Pgid& pgid, BOOL highComp, ev_multi_int32 *bool_results );

	// PPMU 
	MSD_STATUS PPMUSetVMeasureI (const EV_Pgid& pins, const FX1_PPMU_I_RANGE range, const float voltage);


	



		



		




	// Pattern Management
    MSD_STATUS PatternDump(const char* patternName, const char* fileName, const int flags);

	MSD_STATUS ForceIdle();






	// Fail processing
	MSD_STATUS FirstFail(const MSD_FIRST_FAIL_MODE failMode);


	////STISTATUS BurstReadCode( unsigned short *result );
	////unsigned short BurstReadCode(void);
	////   STISTATUS FirstFail (const DDP_FIRST_FAIL_MODE failMode);

 /////////// Pattern Debug functions
 MSD_STATUS msd_patterns_clear();
 MSD_STATUS msd_pattern_list_dump();
 MSD_STATUS msd_timing_set_list_dump();
 MSD_STATUS msd_pattern_labels_dump(const char* patternName);
 MSD_STATUS msd_pattern_dpm_dump(const char* patternName);
 MSD_STATUS msd_pattern_cpm_dump(const char* patternName);
 MSD_STATUS msd_dpm_dump(const EV_Pgid& pgid, unsigned int startAddr, unsigned int numVectors);
 MSD_STATUS msd_cpm_dump(const EV_Pgid& pgid, unsigned int startAddr, unsigned int numVectors);
 MSD_STATUS msd_dpm_sim_dump(const EV_Pgid& pgid, unsigned int startAddr, unsigned int numVectors);
 MSD_STATUS msd_cpm_sim_dump(const EV_Pgid& pgid, unsigned int startAddr, unsigned int numVectors);
 MSD_STATUS msd_read_dpm_vector_data(const EV_Pgid& pgid, unsigned int startAddr, unsigned int numVectors, unsigned int* result);
	MSD_STATUS CPMDebugBurstEnable(const char* startLabel = (const char*)0, const bool extTriggerEnable = false);

/////////////// WriteReg
 
 virtual void SetTraceFunc(FXTRACEFUNC func);
 virtual void SetTraceErrorFunc(FXTRACEFUNC func);
 virtual void SetSimulation(BOOL mode);

 virtual void SetVirtualSlot(int slot, int virtSlot);
 virtual void EnableRiderBus(int slot);
 virtual void DisableRiderBus(int slot);
 
 
 virtual void SystemReset(ev_RTLS_sys_resources type);
 
 virtual void ApplyLevelsCal(struct EVk_levels_cal_t*);
 virtual void SaveLevelsCal(struct EVk_levels_cal_t*);
 virtual void LoadLevelsCal(struct EVk_levels_cal_t*);
 virtual void InitLevelsCal(struct EVk_levels_cal_t* calTable);
 virtual void UseDefaultLevelsCal();
 virtual void UseActualLevelsCal();

 EV_Pgid GetPinsForSlot(int slot);
 int GetSlotForPin(EV_Pgid pgid, int site = 1);


    // Waveform Memories

 MSD_STATUS RegSendWaveformIterator (char * wavename,unsigned short &mode,EV_Pgid &pgid1,EV_Pgid &pgid2,unsigned int &vectors,unsigned short &width,unsigned int &address,bool reset);


 MSD_STATUS CaptureWaveformIterator (char * wavename,unsigned short &mode,EV_Pgid &pgid1,EV_Pgid &pgid2,unsigned int &vectors,unsigned short &width,unsigned int &address,bool reset);


 //syncbus

 MSD_STATUS DisablePatternGlobalFlagOnSync ();




 // Pin mapping debug functions

	virtual int InitShadow( void ); 	// Connect and initialize fx1 instrument shadow
	virtual int ConnectShadow( void );// Connect instrument shadow, no initialization

	// Close fx1 instrument shadow before disconnecting or removing
	// shared memory segments
	virtual void CloseShadow( void );  

private:
 int GetVirtualSlot (int slot);
 int GetPhysicalSlot(int virtSlot);

};
 
#endif  //FX_H

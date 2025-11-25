#ifndef MSDPINCONTROL_H
#define MSDPINCONTROL_H

#include "evx_typedefs.hxx"
#include "EVm_Include.h"
#include "mtp_boolean.h"

enum  MSD_PinRelay		// PERLY and PECAL
{
    MSD_PERLY,
    MSD_PECAL,
    
    num_MSD_Relays
};

enum MSD_CONTROL_MODE		//  FAFMTMD   (PEPINFUN)
{
    MSD_PATTERN,
    MSD_CONFIG,

    MSD_MAX_CONTROL_MODE
};

enum MSD_PPMU_FORCE_MODE
{
	MSD_PPMU_FORCE_V,
	MSD_PPMU_FORCE_I,
	MSD_PPMU_FORCE_N,

	num_MSD_MAX_PPMU_FORCE_MODE
};

enum MSD_PPMU_MEASURE_MODE
{
	MSD_PPMU_MEASURE_V,
	MSD_PPMU_MEASURE_I,
	MSD_PPMU_GONOGO,

	num_MSD_MAX_PPMU_MEASURE_MODE
};

typedef struct 
{
	MSD_PPMU_FORCE_MODE   forceMode;		// ppmu force mode
	MSD_PPMU_MEASURE_MODE measureMode;	   // ppmu measure mode
	float fv;				// force voltage
	float fi;				// force current
	float vclh;				// clamp Voltage High
	float vcll;				// clamp Voltage Low
	float gmax;				// Go-NoGo max threshhold
	float gmin;				// Go-NoGo min threshhold
	FX1_PPMU_I_RANGE range;	// Current range
	bool  clamps;			// true - clamps enabled, false - diabled
    
} MSD_PPMUState;

// ------------------ from /vobs/src/include/VX6/VX6TimeCalDefs.hxx -------------------------------------

//NOTE: register names in parens are (TGENZ/PECVX) registers respectively.
//
//Consts to setup TGENX low-speed output conditions (/FAFMTMD register)
//
const unsigned32 FORCE_PASS        = 0x00300000;  //Consts to force TGENX strobe states
const unsigned32 MASK_CT4WIN       = 0x00280000;
const unsigned32 MASK_CT2WIN       = 0x00240000;
const unsigned32 MASK_FLOAT        = 0x00220000;
const unsigned32 MASK_ACTIVE       = 0x00210000;

const unsigned32 SET_DRIVE_HI      = 0x00000300;  //Consts to setup TGENX output
const unsigned32 SET_DRIVE_LO      = 0x00000200;
const unsigned32 SET_IO_ON         = 0x00000C00;
const unsigned32 SET_IO_OFF        = 0x00000800;

const unsigned32 FORCE_DRIVE_HI    = 0x0000000C;  //Consts to override TGENX formatter outputs
const unsigned32 FORCE_DRIVE_LO    = 0x00000008;
const unsigned32 FORCE_IO_ON       = 0x00000003;
const unsigned32 FORCE_IO_OFF      = 0x00000002;
const unsigned32 FORCE_ON_HI       = 0x20 | (FORCE_IO_ON | FORCE_DRIVE_HI);
const unsigned32 FORCE_ON_LO       = 0x20 | (FORCE_IO_ON | FORCE_DRIVE_LO);
const unsigned32 FORCE_OFF_HI      = 0x20 | (FORCE_IO_OFF | FORCE_DRIVE_HI);
const unsigned32 FORCE_OFF_LO      = 0x20 | (FORCE_IO_OFF | FORCE_DRIVE_LO);

const unsigned32 FAFMTMD_HOLD_BIT   = 0x00400000;
const unsigned32 FAFMTMD_HOLD_WRITE = 0x00800000;
const unsigned32 FORCE_HOLD        = FAFMTMD_HOLD_WRITE | FAFMTMD_HOLD_BIT;
const unsigned32 FORCE_CLEAR       = 0x20 | FAFMTMD_HOLD_WRITE;

const unsigned32 CMPHI_BIT         = 0x00008000;	// comparator high - CVH
const unsigned32 CMPLO_BIT         = 0x00004000;	// comparator low  - CVL

//	PMUCR register values

const unsigned32 LEVEL_SEL_WR      = 0x00020000;
const unsigned32 LEVEL_IN_MASK     = 0x00010000;
const unsigned32 SET_LEVEL_IN1     = LEVEL_SEL_WR | LEVEL_IN_MASK;	// Vin1 selected for VF
const unsigned32 SET_LEVEL_IN0     = LEVEL_SEL_WR ;			// Vin0 selected FI

const unsigned32 FORCE_MODE_WR     = 0x00008000;
const unsigned32 FORCE_CUR_MASK    = 0x00004000;
const unsigned32 SET_FORCE_CURR    = FORCE_MODE_WR | FORCE_CUR_MASK;	// Force current
const unsigned32 SET_FORCE_VOLT    = FORCE_MODE_WR;			// Force voltage
const unsigned32 MEAS_MODE_WR      = 0x00002000;
const unsigned32 MEAS_VOLT_MASK    = 0x00001000;
const unsigned32 SET_MEAS_VOLT     = MEAS_MODE_WR | MEAS_VOLT_MASK;	// Measure voltage
const unsigned32 SET_MEAS_CURR     = MEAS_MODE_WR;			// Measure current

const unsigned32 RNG_SEL_WR        = 0x00000800;
const unsigned32 RNG_SEL_MASK      = 0x00000700;
const unsigned32 SET_CURR_NOTUSED  = RNG_SEL_WR | 0x00000600;	// Force I or Measure I Not Used
const unsigned32 SET_CURR_25MA     = RNG_SEL_WR | 0x00000500;	// Force I or Measure I Range  25 mA
const unsigned32 SET_CURR_2MA      = RNG_SEL_WR | 0x00000400;	// Force I or Measure I Range   2 mA
const unsigned32 SET_CURR_200UA    = RNG_SEL_WR | 0x00000300;	// Force I or Measure I Range 200 uA
const unsigned32 SET_CURR_20UA     = RNG_SEL_WR | 0x00000200;	// Force I or Measure I Range  20 uA
const unsigned32 SET_CURR_2UA      = RNG_SEL_WR | 0x00000000;	// Force I or Measure I Range   2 uA

const unsigned32 VCLMP_SEL_WR      = 0x00000080;
const unsigned32 VCLAMP_MASK       = 0x00000040;
const unsigned32 ENA_VCLAMPS       = VCLMP_SEL_WR | VCLAMP_MASK;	// Enables force voltage clamps
const unsigned32 DIS_VCLAMPS       = VCLMP_SEL_WR;			// Disables force voltage clamps
const unsigned32 DRVR_WR           = 0x00000020;
const unsigned32 DRVR_ENA_MASK     = 0x00000010;
const unsigned32 SET_DRVR_ENA      = DRVR_WR | DRVR_ENA_MASK;	// Enable the driver
const unsigned32 SET_DRVR_TRI      = DRVR_WR;			// Tri-state the driver

const unsigned32 MEAS_WR           = 0x00000008;
const unsigned32 MEAS_ENA_MASK     = 0x00000004;
const unsigned32 SET_MEAS_ENA      = MEAS_WR | MEAS_ENA_MASK;	// Enable the measure
const unsigned32 SET_MEAS_TRI      = MEAS_WR;			// Tri-state the measure
const unsigned32 GONOGO_WR         = 0x00000002;
const unsigned32 GONOGO_ENA_MASK   = 0x00000001;
const unsigned32 SET_GONOGO        = GONOGO_WR | GONOGO_ENA_MASK;	// Enable the Go NoGos
const unsigned32 CLR_GONOGO        = GONOGO_WR;			// Disable the Go NoGos

const unsigned32 PPMU_CLRALL	   = LEVEL_IN_MASK | FORCE_MODE_WR | MEAS_MODE_WR | RNG_SEL_WR;
//	PMUGNG register values
const unsigned32 GONOGO_HIGH       = 0xFFFF0000;	// 1 = Vmeas < PPMU_THMAX
const unsigned32 GONOGO_LOW        = 0x0000FFFF;	// 1 = Vmeas > PPMU_THMIN
const unsigned32 GONOGO_CHAN_MASK  = 0x00010001;	// to select chan n then "<< n" for n = 0 to 15

//  PPBUF : PPMU Convert and Debug Register
const unsigned32 PPMU_SB		   = 0x00000001;	// 1 = convert and seq busy
const unsigned32 PPMU_SB_EN_MASK   = 0x00000002;
const unsigned32 PPMU_CT		   = 0x00000004;	// 1 = continue sequence
const unsigned32 PPMU_CT_EN_MASK   = 0x00000008;
const unsigned32 PPMU_DB		   = 0x00000010;	// 1 = debug mode
const unsigned32 PPMU_DB_EN_MASK   = 0x00000020;
const unsigned32 PPMU_ADC_INVALID  = 0x00000400;	// ADC not valid

//  PPAV : PPMU Average Register
const unsigned32 PPMU_AVCN_EN	   = 0x80000000;    // average count enable
const unsigned32 PPMU_AVCN_MASK	   = 0x38000000;	// average count mask
const unsigned32 PPMU_AVDL_EN      = 0x02000000;	// average delay enable
const unsigned32 PPMU_AVDL_MASK    = 0x00ffffff;	// average delay mask

//  PEPME : PPMU Data Register
const unsigned32 PPMU_CONVERT      = 0x20000000;	// 1 - start convert, chan status
const unsigned32 PPMU_CONVERT_EN   = 0x40000000;	// start convert enable mask
const unsigned32 PPMU_CONVERT_STAT = 0x80000000;	// " global convert status, 1 still on any channel

//	PERLY register values
const unsigned32 RLY_PE_ON         = 0x00000003;
const unsigned32 RLY_PE_OFF        = 0x00000002;
const unsigned32 RLY_MEAS_ON       = 0x0000000C;
const unsigned32 RLY_MEAS_OFF      = 0x00000008;
const unsigned32 RLY_PPMU_ON       = 0x000000C0;
const unsigned32 RLY_PPMU_OFF      = 0x00000080;
const unsigned32 RLY_BUS_ON        = 0x00000030;
const unsigned32 RLY_BUS_OFF       = 0x00000020;

const unsigned32 RLY_PE_MASK       = 0x00000001;
const unsigned32 RLY_MEAS_MASK     = 0x00000004;
const unsigned32 RLY_PPMU_MASK     = 0x00000040;
const unsigned32 RLY_BUS_MASK      = 0x00000010;
const unsigned32 RLY_HV_PE_MASK    = 0x00010000; 
const unsigned32 RLY_FXHV_BUS_MASK = 0x00020000;
const unsigned32 RLY_ATTN_ON_MASK  = 0x00040000;
const unsigned32 RLY_ATTN_BP_MASK  = 0x00080000;
const unsigned32 RLY_DUT_HV_MASK   = 0x00100000;
const unsigned32 RLY_READ_ONLY     = 0x00000000;
const unsigned32 CAL_CALHI_ON_MASK = 0x00000010;
const unsigned32 CAL_CALLO_OFF_MASK= 0x00000040;
const unsigned32 CAL_ABUS1_MASK    = 0x00000001;
const unsigned32 CAL_ABUS3_MASK    = 0x00000004;
const unsigned32 CAL_C25MA_MASK    = 0x00010000;
const unsigned32 CAL_C2MA_MASK     = 0x00004000;
const unsigned32 CAL_C200UA_MASK   = 0x00001000;
const unsigned32 CAL_C20UA_MASK    = 0x00000400;
const unsigned32 CAL_C2UA_MASK     = 0x00000100;

const unsigned32 RLY_HV_DUT_ON     = 0x0000C000;     // DUT Relay(DCL) on PECHV card
const unsigned32 RLY_HV_DUT_OFF    = 0x00008000;     // DUT Relay(DCL) on PECHV card
const unsigned32 RLY_FXHV_PPMU_ON  = RLY_HV_DUT_ON | RLY_PE_ON | RLY_PPMU_ON;
const unsigned32 RLY_FXHV_BUS_ON   = RLY_HV_DUT_ON |RLY_BUS_ON;
const unsigned32 RLY_FXHV_MEAS_ON  = RLY_HV_DUT_ON | RLY_BUS_ON;
const unsigned32 RLY_FXHV_MEAS_OFF = RLY_BUS_OFF | RLY_MEAS_OFF;
const unsigned32 RLY_NULL          = 0x00000002;
const unsigned32 RLY_ATTN_ENMSK    = 0x00003000;     // Enable Attenuator Mask
const unsigned32 RLY_ATTN_DISMSK   = 0x00002000;     // Disable Attenuator Mask
const unsigned32 RLY_ATTN_ENABLE   = 0x00000C00;     // Enable Attenuator
const unsigned32 RLY_ATTN_DISABLE  = 0x00000800;     // Disable Attenuator
const unsigned32 RLY_HV_PE_ON      = 0x00000300;     // PE Relay(DCL) on PECHV card
const unsigned32 RLY_HV_PE_OFF     = 0x00000200;     // PE Relay(DCL) on PECHV card

const unsigned32 SET_DUT_PATH        = RLY_PE_ON | RLY_MEAS_OFF;
const unsigned32 SET_FXHV_DUT_PATH   = RLY_PE_ON | RLY_HV_DUT_ON;;
const unsigned32 SET_PPMU_PATH       = RLY_PE_OFF | RLY_MEAS_ON  | RLY_PPMU_ON  | RLY_BUS_OFF;
const unsigned32 SET_FXHV_PPMU_PATH  = RLY_HV_DUT_ON | RLY_PPMU_ON | RLY_BUS_OFF;
const unsigned32 SET_ENABLE_BUS      = RLY_PE_OFF | RLY_MEAS_ON  | RLY_PPMU_OFF | RLY_BUS_ON;
const unsigned32 SET_FXHV_ENABLE_BUS = RLY_BUS_ON | RLY_HV_DUT_ON; 

const unsigned32 DISABLE_RELAYS      = RLY_PE_OFF | RLY_MEAS_OFF | RLY_PPMU_OFF | RLY_BUS_OFF;
const unsigned32 DISABLE_FXHV_RELAYS = RLY_PE_OFF | RLY_BUS_OFF;

//	PECAL register values
const unsigned32 CAL_C25MA_ON      = 0x00030000;
const unsigned32 CAL_C25MA_OFF     = 0x00020000;

const unsigned32 CAL_C2MA_ON       = 0x0000C000;
const unsigned32 CAL_C2MA_OFF      = 0x00008000;
const unsigned32 CAL_C200UA_ON     = 0x00003000;
const unsigned32 CAL_C200UA_OFF    = 0x00002000;
const unsigned32 CAL_C20UA_ON      = 0x00000C00;
const unsigned32 CAL_C20UA_OFF     = 0x00000800;
const unsigned32 CAL_C2UA_ON       = 0x00000300;
const unsigned32 CAL_C2UA_OFF      = 0x00000200;

const unsigned32 CAL_CALLO_ON      = 0x000000C0;
const unsigned32 CAL_CALLO_OFF     = 0x00000080;
const unsigned32 CAL_CALHI_ON      = 0x00000030;
const unsigned32 CAL_CALHI_OFF     = 0x00000020;
const unsigned32 CAL_ABUS3_ON      = 0x0000000C;
const unsigned32 CAL_ABUS3_OFF     = 0x00000008;
const unsigned32 CAL_ABUS1_ON      = 0x00000003;
const unsigned32 CAL_ABUS1_OFF     = 0x00000002;
const unsigned32 CAL_NULL          = 0x00000000;

const unsigned32 DISABLE_ABUSX     = CAL_ABUS1_OFF | CAL_ABUS3_OFF;
const unsigned32 DISABLE_CAL_BUS   = CAL_CALHI_OFF | CAL_CALLO_OFF;
const unsigned32 DISABLE_CURRENTS  = CAL_C25MA_OFF | CAL_C2MA_OFF | CAL_C200UA_OFF | CAL_C20UA_OFF | CAL_C2UA_OFF;
const unsigned32 DISABLE_ALL_CAL   = DISABLE_ABUSX | DISABLE_CAL_BUS | DISABLE_CURRENTS;

const unsigned32 SET_ABUS1_PATH    = CAL_ABUS1_ON | CAL_ABUS3_OFF | DISABLE_CAL_BUS | DISABLE_CURRENTS ;
const unsigned32 SET_ABUS3_PATH    = CAL_ABUS3_ON | CAL_ABUS1_OFF | DISABLE_CAL_BUS | DISABLE_CURRENTS;
const unsigned32 SET_CALHI_PATH    = CAL_CALHI_ON | CAL_CALLO_OFF | DISABLE_ABUSX   | DISABLE_CURRENTS;
const unsigned32 SET_CALLO_PATH    = CAL_CALLO_ON | CAL_CALHI_OFF | DISABLE_ABUSX   | DISABLE_CURRENTS;

//
//Consts to setup Vterm conditions (/DCLCR register)
//
const unsigned32 SET_LDCAL_DIS     = 0x00000002;	// disables cal load, normal operation
const unsigned32 SET_LDCAL_ENA     = 0x00000003;	// enables cal load
const unsigned32 SET_LOAD_ENA      = 0x00000008;	// enables load, normal operation
const unsigned32 SET_LOAD_DIS      = 0x0000000C;	// disables load
const unsigned32 SET_SLEW_100      = 0x00000040;	// 100% Driver Slew Rate.
const unsigned32 SET_SLEW_75       = 0x00000050;	//  75% Driver Slew Rate, normal operationa.
const unsigned32 SET_SLEW_50       = 0x00000060;	//  50% Driver Slew Rate.
const unsigned32 SET_SLEW_25       = 0x00000070;	//  25% Driver Slew Rate.
const unsigned32 SET_DRVR_HIZ      = 0x00000100;	// Driver output is hiz, normal operation. 
const unsigned32 SET_DRVR_VTT      = 0x00000180;	// Driver output is set to termination level.
const unsigned32 SET_LLEAK_OFF     = 0x00000400;	// Disable low leakage mode, normal operation.
const unsigned32 SET_LLEAK_ON      = 0x00000600;	// Enable low leakage mode (driver, load and clamps).

//	PMDG register values
const unsigned32 PMDG_CLR_LOG      = 0x00002000;	// clear oout logging
const unsigned32 PMDG_SET_FLMY     = 0x00002800;	// set for FLMY logging
const unsigned32 PMDG_SET_TRIG     = 0x00060000;	// set Trigger Log Start with Freq trigger
const unsigned32 PMDG_CLR_TRIG     = 0x00040000;	// clear Trigger Log Start with Freq trigger
const unsigned32 PMDG_SET_FOM      = 0x00000030;	// set Fail Only Mode
const unsigned32 PMDG_CLR_FOM      = 0x00000020;	// clear Fail Only Mode
const unsigned32 PMDG_SET_NWRAP    = 0x00180000;	// set No Wrap Mode (first block)
const unsigned32 PMDG_SET_WRAP     = 0x00100000;	// clear No Wrap Mode (last block)

//	CPATM1 register values
const unsigned32 CPM1_TRIG_OFF     = 0x00008000;	// disable trigger
const unsigned32 CPM1_TRIG_ADDR    = 0x00009000;	// trigger on address
const unsigned32 CPM1_TRIG_COUNT   = 0x0000A000;	// trigger on count
const unsigned32 CPM1_TRIG_ADCNT   = 0x0000B000;	// trigger on address and count
const unsigned32 CPM1_TRIG_DELAY   = 0x0000C000;	// trigger on address and count

struct MsdPinControlDataCxt {
    boolean		 SetILoad;
};

struct MsdPinControlDataInd {

    boolean  relayStates[ FX1_MAX_RELAY ];	

    unsigned32  	 RelayMask[ num_MSD_Relays ];

    MSD_CONTROL_MODE  CtrlMode;		// pattern control or configuration 
    MSD_PIN_STATE     DrvrMode;		// is the driver set to one, zero or hiz (off)
    boolean      SetVterm;		// is the Vterm on or off
    boolean		 SetStatic;
    boolean		 SetHold;

    unsigned32	PPMUCntrlReg;

    MSD_PPMUState PPMUState;
};

class EVm_MsdPinControl		// shadow area for the per pin control states to program
{
    public :

	EVm_MsdPinControl( MsdPinControlDataCxt* dataCxt, MsdPinControlDataInd* dataInd) :
        m_dataCxt(dataCxt), m_dataInd(dataInd) { Init(); }
	void Init( void );

 	void  SetPinRelayState( FX1_RELAY relay, boolean state );
 	void  SetPinRelayMasks(  unsigned32 mask1, unsigned32 mask2 ) { 
		    m_dataInd->RelayMask[ MSD_PERLY ] = mask1; m_dataInd->RelayMask[ MSD_PECAL ] = mask2; }
	boolean GetPinRelayMask( MSD_PinRelay relay ) const  { return m_dataInd->RelayMask[ relay ]; }	

 	void  SetPinCtrlMode( MSD_CONTROL_MODE ctrl ) { m_dataInd->CtrlMode = ctrl; }
	MSD_CONTROL_MODE GetPinCtrlMode() const       { return m_dataInd->CtrlMode; }	

 	void  SetPinDrvrMode( MSD_PIN_STATE state ) { m_dataInd->DrvrMode = state; }
	MSD_PIN_STATE GetPinDrvrMode() const        { return m_dataInd->DrvrMode; }	

 	void  SetPinStaticMode( boolean state ) { m_dataInd->SetStatic = state; }
	boolean GetPinStaticMode() const        { return m_dataInd->SetStatic; }	

 	void  SetPinHoldMode( boolean state ) { m_dataInd->SetHold = state; }
	boolean GetPinHoldMode() const        { return m_dataInd->SetHold; }	

 	void  SetPinVtermMode( boolean state ) { m_dataInd->SetVterm = state; }
	boolean GetPinVtermMode() const        { return m_dataInd->SetVterm; }	

	void  SetPinILoadMode( boolean state ) { m_dataCxt->SetILoad = state; }
	boolean GetPinILoadMode() const        { return m_dataCxt->SetILoad; }	

	void SetPPMUForceMode (MSD_PPMU_FORCE_MODE force_mode)	{ m_dataInd->PPMUState.forceMode = force_mode; }
	MSD_PPMU_FORCE_MODE GetPPMUForceMode () const		{ return m_dataInd->PPMUState.forceMode; }

	void SetPPMUMeasureMode (MSD_PPMU_MEASURE_MODE measure_mode)	{ m_dataInd->PPMUState.measureMode = measure_mode; }
	MSD_PPMU_MEASURE_MODE GetPPMUMeasureMode () const		{ return m_dataInd->PPMUState.measureMode; }

	void SetPPMUFv ( float val) { m_dataInd->PPMUState.fv = val; }
	float GetPPMUFv () const    { return m_dataInd->PPMUState.fv; }

	void SetPPMUFi ( float val) { m_dataInd->PPMUState.fi = val; }
	float GetPPMUFi () const    { return m_dataInd->PPMUState.fi; }

	void SetPPMUVclh ( float val ) { m_dataInd->PPMUState.vclh = val; }
	float GetPPMUVclh () const    { return m_dataInd->PPMUState.vclh; }

	void SetPPMUVcll ( float val ) { m_dataInd->PPMUState.vcll = val; }
	float GetPPMUVcll () const    { return m_dataInd->PPMUState.vcll; }

	void SetPPMUClamps (bool state) { m_dataInd->PPMUState.clamps = state; }
	bool GetPPMUClamps () const   { return m_dataInd->PPMUState.clamps; }

	void SetPPMUGmax ( float val) { m_dataInd->PPMUState.gmax = val; }
	float GetPPMUGmax () const    { return m_dataInd->PPMUState.gmax; }

	void SetPPMUGmin ( float val) { m_dataInd->PPMUState.gmin = val; }
	float GetPPMUGmin () const    { return m_dataInd->PPMUState.gmin; }

	void SetPPMUIRange ( FX1_PPMU_I_RANGE range ) { m_dataInd->PPMUState.range = range; }
	FX1_PPMU_I_RANGE GetPPMUIRange () const { return m_dataInd->PPMUState.range; }

#if 0
	void DebugDump( int );
#endif
    private :
        MsdPinControlDataCxt* m_dataCxt;
        MsdPinControlDataInd* m_dataInd;
};



#endif //MSDPINCONTROL_H

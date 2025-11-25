#pragma once
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CDPIN96Nvm.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
// 
// Date:	
// Author:  Emil Goranov 
//
// Description: This file describes calibration data for DPIN96 board
//             
//
// 04/09/04 EG: Added Pipeline Cal stuff
//

#ifndef __DPIN96NVM_H__
#define __DPIN96NVM_H__

#include <string.h>

#include "DPIN96CalDefs.h"    // Version_name_t, DateTime_str_t, NUM_CH_D96, N_DPIN96_OMNI
#include "system/include/services/CPateRegDef.h"
#include "CDPIN96NvmStructs.h"
#include "Dpin96AcCalNvmContainer.h"

#ifndef TGS_PER_CHAN
#define TGS_PER_CHAN 8
#endif
class CSCDPIN96CardImp;
class CRCCalc;

//-------------------------------------------------------------------
// increment (change) SW_VERSION in order to force a replacement of the old cal files
// Whenever you change SW_VERSION, be sure to also update
// DPIN96_NVM_FILE_VERSION .
//-------------------------------------------------------------------
const unsigned SW_VERSION          = 23;
// Version 19, 2006-JAN-24   Re-state FI/MI cal errors as offset and gain 
//                            (2 quantities instead of 1).
// Version 20, 2006-JAN-31   Add MI Comparator Cal support.
// Version 21, 2006-MAR-22   Add PerChnlPathResistance.
// Version 22, 2006-JUN-05   Add Force, Sense, & SV switch resistance, monitor
//                           output gain/ofs, and gain/ofs DAC segment cal.
// Version 23, 2006-SEP-07   Create version-independent DC cal data format
// 


// Calset_Version related defs
// Move the experimental cal data, so it doesn't clobber the regular
// Dpin96 cal data.     BJW, 2006-01-18
const unsigned MAX_NUM_CALSETS  = 10;
enum TLoadFromStatus { LOAD_FROM_FILE, LOAD_FROM_EEPROM, LOAD_DEFAULTS };
enum TEEPROMSaveStatus { SAVE_NEW, REPLACE_OLD, NO_SPACE };

// ---------- declaration related to class CExecCtrl (in diags/CalCommmon.h)
const unsigned MAX_CMD_LINE_LENGHT = 500;
const unsigned MAX_ARGS = 100;
const unsigned SIGNATURE[4] = {
    314159265,
    358979323,
    846264338,
    327950288
};


const int AC_CAL_COMMON_NODE_LEGACY=0 ;
const int AC_CAL_ONE_TIME_FACTORY=1 ;
#define N_OMNI_CHNL      48   /* Number of channels on one omni asic    */
#define N_OMNI_UTCHNL     2   /* Number of utility channels per omni    */   

enum TExecState { EXEC_STATE_RUNNING, EXEC_STATE_COMPLETED,
                  EXEC_STATE_INTERRUPTED, EXEC_STATE_RESUMED,
                  EXEC_STATE_UNKNOWN };

typedef struct TArgs {
    int     argc; 
	// Original code
    // char  * argv[MAX_ARGS]; 
	//
	// New code
	// CWLEE: I have not found anyone uses these fields yet, let try this to prevent data size 
	// change between 32-bit and 64-bit environments.
    unsigned int argv[MAX_ARGS]; 
    char    buf[MAX_CMD_LINE_LENGHT];
    } TArgs;

typedef struct TExecContext {
    TArgs           args;
    unsigned        execPoint;
    unsigned        execResumePoint;
    unsigned        completedPoints;
    TExecState      execState;
} TExecContext;

typedef unsigned int OneTimingEdgeTypeAcCalValues[NUM_CH_D96][NUM_TIMING_EDGES];

typedef unsigned int crc_t;

struct OneTimingEdgeTypeAcCalValuesWithName {
    OneTimingEdgeTypeAcCalValuesWithName ( ) { 
	edgeName[ 0 ] = '\0';
	bzero ( &calValues[0][0], sizeof (calValues) ); 
    } 
    char              edgeName[10];
    OneTimingEdgeTypeAcCalValues calValues;
} ;

struct PerChannelTdrStruct {
    bool   m_perChannelTdrSet;
    float  m_achannelTdr[NUM_CH_D96];

    PerChannelTdrStruct ( ) {
	init ( );
    }

    void init ( ) {
	m_perChannelTdrSet = false;
	bzero ( &m_achannelTdr[0], sizeof(m_achannelTdr) );
    }	
};

struct InterSlotCalStruct {
    bool   m_interSlotCalSet;
    float  m_interSlotCal;

    InterSlotCalStruct ( ) {
	init ( );
    }

    void init ( ) {
	m_interSlotCalSet = false;
	m_interSlotCal    = 0;
    }	
};

struct TimingCalTypeFlagStruct {
    unsigned int m_slotCalFlag[4];
    TimingCalTypeFlagStruct ( ){
	for ( unsigned int i = 0; i < 4; i++ )
	    {
		m_slotCalFlag[i] = SIGNATURE[i];
	    }
    }
};

struct  BaseCalStruct {
    unsigned int  m_version;
    unsigned int  m_timeDate;
    char          m_systemID[20];
    csc::UINT32   UNUSED; // this is unused and cannot be removed from here. Otherwise the size will change in the eeprom.
    csc::UINT32   m_slot;
    float         m_calTemp[4];
    bool          m_validTemp[4];
    bool          m_validTime;
    bool          m_validCRC;
    bool          m_validSlot;
    bool          m_validCRCSlot;
    bool          m_defaultData;
    unsigned int m_signature[4];
    BaseCalStruct ( )
    {
	baseInit ( );
	for ( unsigned int i = 0; i < 4; i++ )
	    {
		m_signature[i] = SIGNATURE[i];
	    }
    }
    void baseInit ( );
    unsigned int getVersion ( );
    void setVersion ( unsigned int version );
    void setTimeValid ( time_t timeDate );
    void setTimeValid ( bool timeValid );
    bool isTimeValid ( );
    time_t getTimeDate ( );
    void setTimeDate ( time_t caltime );
    void setTimeDate ( );
    char* getSystemID ( );
    void  setSystemID ( char* systemID );
    void setCRCValid ( unsigned int crc, unsigned int m_crc );
    void setCRCValid ( bool validCRC );
    bool isCRCValid ( );
    void setSlotValid ( csc::UINT32 slot );
    bool isSlotValid( );
    void setCRCSlotValid( );
    void setCRCSlotValid( bool validCRCSlot );
    bool isCRCSlotValid( );
    bool* isTempValid ( );
    void setTempValid ( float* calTemp );
    float* getTemp ( );
    void  setTemp ( float* calTemp );
    csc::UINT32 getCalSlot ( );
    void setCalSlot ( csc::UINT32 slot );
    bool isDefaultData ( );
    void setDefaultData ( bool defaultData );
    const unsigned int* getSignature ( );
};

struct Slot2SlotCalStruct : public BaseCalStruct {
    bool   m_slot2SlotCalSet;
    float  m_slot2SlotCalVal;
    float  m_slot2SlotCalIncident[NUM_CH_D96];
    bool   m_validIncident[NUM_CH_D96];
     Slot2SlotCalStruct ( )
    {
	init ( );
    }
    void   init ( );
    void   setSlot2SlotFlag ( bool s2sCalSet );
    bool   isSlot2SlotFlagSet ( );
    void   setSlot2SlotCalValue ( float s2sCalVal );
    float  getSlot2SlotCalValue ( );
    void   setSlotCalIncident( float* s2sIncident );
    float* getSlotCalIncident( );
    bool*  isIncidentValid ( );
    void   getIncidentValid ( );
    unsigned int   getS2SCRC ( );
    void  setS2SCRC ( unsigned int crc );
    unsigned int m_s2sCrc;
};

struct VernierCalStruct  : public BaseCalStruct {
    DelayStruct m_Delays[(NUM_CH_D96+4)*TGS_PER_CHAN];
    bool m_valid[(NUM_CH_D96+4)*TGS_PER_CHAN];
    csc::UINT32 m_ch;
    VernierCalStruct ( )
    {
	init ( );
    }
    void init ( );


    void setVernDelayData ( VernierCalStruct& vernCalStruct );
    csc::UINT32 getVernCalCh ( );
    void setVernCalCh ( csc::UINT32 ch );


    void setVernCalValid ( VernierCalStruct& vernCalStruct );
    crc_t  getVernCRC ( );
    void setVernCRC ( crc_t crc );
    crc_t m_vernCrc;
};

struct TempBaselineCalStruct : public BaseCalStruct {   
    float m_venusTemp[NUM_CH_D96/2];
    float m_tIncident[NUM_CH_D96];
    TempBaselineCalStruct ( )
    {
	init ( );
    }
    void init ( );
    float* getVenusTemp ( );
    void setVenusTemp ( float* venusTemp);
    float* getIncident ( );
    void setIncident ( float* tIncident );
    unsigned int   getTempBLCRC ( );
    void setTempBLCRC ( unsigned int crc );
    unsigned int m_tempBLCrc;
};

struct DeskewDriveHStruct : public BaseCalStruct {
    OneTimingEdgeTypeAcCalValuesWithName m_dh;
    float m_ch0_delta;
    DeskewDriveHStruct ( )
    {
	init ( );
    }
    void init ( );
    OneTimingEdgeTypeAcCalValuesWithName& getDrvH ( );
    void setDrvH ( OneTimingEdgeTypeAcCalValuesWithName& drvh );
    float getChnl0Delta ( );
    void setChnl0Delta ( float ch0_delta );
};

struct DeskewDriveLStruct {
    OneTimingEdgeTypeAcCalValuesWithName m_dl;
    OneTimingEdgeTypeAcCalValuesWithName& getDrvL ( );
    void setDrvL ( OneTimingEdgeTypeAcCalValuesWithName& drvl );
};

struct DeskewDriveZStruct {
    OneTimingEdgeTypeAcCalValuesWithName m_dz;
    OneTimingEdgeTypeAcCalValuesWithName& getDrvZ ( );
    void setDrvZ ( OneTimingEdgeTypeAcCalValuesWithName& drvz );
    crc_t getDrvCRC ( );
    void  setDrvCRC ( crc_t crc );
    crc_t m_drvCrc;
};

struct DeskewDriveStruct {
    DeskewDriveHStruct drvhs;
    DeskewDriveLStruct drvls;
    DeskewDriveZStruct drvzs;
};   
    
struct DeskewCompareTimesStruct {
    OneTimingEdgeTypeAcCalValuesWithName m_eh, m_el, m_nel;
    OneTimingEdgeTypeAcCalValuesWithName& getExpH ( );
    void setExpH ( OneTimingEdgeTypeAcCalValuesWithName& eh );
    OneTimingEdgeTypeAcCalValuesWithName& getExpL ( );
    void setExpL ( OneTimingEdgeTypeAcCalValuesWithName& el );
    OneTimingEdgeTypeAcCalValuesWithName& getNExpL ( );
    void setNExpL ( OneTimingEdgeTypeAcCalValuesWithName& nel );
};

struct DeskewCompareModesStruct {
    DeskewCompareTimesStruct m_t;
    DeskewCompareTimesStruct m_z;
    DeskewCompareTimesStruct m_t2;
    DeskewCompareTimesStruct m_z2;
    DeskewCompareTimesStruct& getDeskewCompTimeT ( );


    DeskewCompareTimesStruct& getDeskewCompTimeZ ( );


    DeskewCompareTimesStruct& getDeskewCompTimeT2 ( );


    DeskewCompareTimesStruct& getDeskewCompTimeZ2 ( );


};

struct DeskewCompareHStruct : public BaseCalStruct {
    bool m_final;
    unsigned int m_prelim;
    DeskewCompareModesStruct cm0;
    DeskewCompareHStruct ( )
    {
	void init ( );
    }


    bool getFinal ( );
    void setFinal ( bool final );
    time_t getPrelimTime ( );
    void setPrelimTime ( time_t prelim );
};

struct DeskewCompareLStruct {
    DeskewCompareModesStruct cm1;
};

struct DeskewNCompareLStruct {
    DeskewCompareModesStruct cm2;
};

struct DeskewCompareOWStruct {
    OneTimingEdgeTypeAcCalValuesWithName m_ow;
    OneTimingEdgeTypeAcCalValuesWithName& getOW ( );
    void setOW ( OneTimingEdgeTypeAcCalValuesWithName& ow );
    crc_t getExpCRC ( );
    void  setExpCRC ( crc_t crc );
    crc_t m_expCrc;
};

struct DeskewCompareStruct {
    DeskewCompareHStruct ehs;
    DeskewCompareLStruct els;
    DeskewNCompareLStruct nels;
    DeskewCompareOWStruct ows;
};

struct VernierTempFactorsStruct : public BaseCalStruct {
    float m_searchFactors[100];
    unsigned char m_averageGateDelayPs[100];
    VernierTempFactorsStruct ( )
    {
	init ( );
    }
    void init ( );


    crc_t m_vernTempFactorsCrc;
};


extern const char *IRNames[];
extern const char *ExecStateNames[];
extern const char *CalItemName[];
/*
typedef struct {
    int             ver;
    unsigned        instance; 
    unsigned        start_addr;
    unsigned        size; 
} TCalsetVerTbl;
*/
//class CSCDPIN96CardImp;

//extern T_CLK10_CLK2P5 F_CLK10_CLK2P5_Chan[2*N_OMNI_CHNL];
//extern T_CLK10_CLK2P5 F_CLK10_CLK2P5_Util[2*N_OMNI_UTCHNL];
//extern T_CLK10_CLK2P5 F_CLK10_CLK2P5_Default;

// After adding a new member to CSCDPIN96NvmImage structure:
// 1. add the corespondent enum constant (last tag number + 1, but not 0xFFFFFFFF) 
//    to CSCSDPIN96Nvm::ENvmDataTag before et_USED_ITEMS
// 2. increment et_USED_ITEMS
// 3. add NvmDataKeyMacros(x) with the new member name to the CSCSDPIN96Nvm::initNvmDataKeys().
// 4. make the appropriate updates to CSCDPIN96Nvm::dump
// 
// After removing a member from CSCDPIN96NvmImage structure:
// 1. do not remove the corespondent enum constant from CSCSDPIN96Nvm::ENvmDataTag.
// 2. decrement et_USED_ITEMS.
// 3. remove NvmDataKeyMacros(x) with the removed member name from the CSCSDPIN96Nvm::initNvmDataKeys().
// 
//
struct CSCDPIN96NvmImage
{
    Version_name_t  Version_str;    // assumed to be the first one, so DON'T move it
    DateTime_str_t  DateTime_str;
    int             __SIGNATURE__;
    unsigned int    __NVM_VERSION__;
    csc::UINT32     NumCh;
    bool            AdcCalibrated;
    bool            VrefCalibrated;
    bool            ResCalibrated;
    bool            LevelsCalibrated;

    bool            RefLevelCalibrated;
    bool            CmpLevelsCalibrated;
    bool            DrvLevelsCalibrated;
    bool            LevelFV16Calibrated;

    // Reserve room for future expansion.
    bool            more_calibrated_flags[16];

    TCorValDouble   AdcGainCor;
    TCorValDouble   AdcOffsetCor;
    TCorValDouble   VrefGainCor;
    TCorValDouble   VrefOffsetCor;

	// If the data structure of previous line is modified, we need to double check the current line will
	// save the data at the proper location.
    double  __attribute__((packed)) CP1; // used for vref & adc
    double  __attribute__((packed)) CP2; // used for vref & adc
    double  __attribute__((packed)) TP0; // used for vref & adc
    double  __attribute__((packed)) TP1; // used for vref & adc
    double  __attribute__((packed)) TP2; // used for vref & adc

    double  __attribute__((packed)) CalRes[pate::NUM_IR];
    TCorValUint16   LevelGainCor    [NUM_CH_D96][pate::NUM_LEVEL];
    TCorValUint16   LevelOffsetCor  [NUM_CH_D96][pate::NUM_LEVEL];
    
    TCorValUint16   LevelFV16GainCor    [NUM_CH_D96];
    TCorValUint16   LevelFV16OffsetCor  [NUM_CH_D96];
   // Ppmu
    TCorValDouble   PpmuMVGainCor   [NUM_CH_D96];
    TCorValDouble   PpmuMVOffsetCor [NUM_CH_D96];
    bool            PpmuMVCalibrated;

    TCorValUint16   PpmuFIGainCor   [NUM_CH_D96][pate::NUM_IR];
    TCorValUint16   PpmuFIOffsetCor [NUM_CH_D96][pate::NUM_IR];
    bool            PpmuFICalibrated;

    TCorValDouble   PpmuMIGainCor   [NUM_CH_D96][pate::NUM_IR];
    TCorValDouble   PpmuMIOffsetCor [NUM_CH_D96][pate::NUM_IR];

    TCorValDouble   PpmuMIGainVohCor   [NUM_CH_D96][pate::NUM_IR];
    TCorValDouble   PpmuMIGainVolCor   [NUM_CH_D96][pate::NUM_IR];
    TCorValDouble   PpmuMIOffsetVohCor [NUM_CH_D96][pate::NUM_IR];
    TCorValDouble   PpmuMIOffsetVolCor [NUM_CH_D96][pate::NUM_IR];

    TCorValDouble   PpmuMICmrr      [NUM_CH_D96];
    bool            PpmuMICalibrated;
    bool            PpmuMICompCalibrated;

    bool            PpmuMICmrrCalibrated;


   // PipelineCal
    T_CLK10_CLK2P5  F_CLK10_CLK2P5_Chan[2*N_OMNI_CHNL];
    TCorValUint16   Omni_Summary[2*N_OMNI_CHNL];
    T_CLK10_CLK2P5  F_CLK10_CLK2P5_Util[2*N_OMNI_UTCHNL];
    bool            PipelineCalibrated;
    // summary storage
   TCalSummaryUINT16   LevelSummary[pate::NUM_LEVEL];
    TCalSummaryUINT16   LevelSummaryAll;
    TCalSummaryUINT16   LevelFV16SummaryAll;

    TNewCalSummaryUINT16   FI_Summary[pate::NUM_IR];
    TCalSummaryUINT16   FI_SummaryAll;

    TNewCalSummaryFloat   MI_Summary[pate::NUM_IR];
    // Summary data for MI via PMU comparators
    TNewCalSummaryFloat   MI_Comp_Summary[pate::NUM_IR];

    TCalSummaryDouble   MI_SummaryAll;
    // Summary data for MI via PMU comparators
    TCalSummaryDouble   MI_Comp_SummaryAll;
    TNewVerSummaryFloat   IRange_Summary[pate::NUM_IR];

    TCalSummaryDouble   ADC_SummaryAll;
    TCalSummaryDouble   DAC_SummaryAll;
    TCalSummaryUINT16   Omni_SummaryAll;
    TCalSummaryDouble   MV_SummaryAll;

    // Reserve space for this, even though we don't use it yet.
    // B. White, 2006-FEB-09
    double __attribute__((packed)) dut_gnd[NUM_CH_D96];

    // Reserve space for this, even though we don't use it yet.  Measuring the
    // channel resistance from the Venus device out to the DUT pin requires a
    // load board, so this will be implemented in the future.
    // B. White, 2006-MAR-22
    float   PerChnlPathResistance[NUM_CH_D96];
    bool    PerChnlPathResistanceSet;

    // error per cal_item per channel storage
   TErrorsPerCh ErrorsPerCh[NUM_CAL_ITEMS][NUM_CH_D96];
    
    TExecContext    ExecContext;

    // Reserve space for switch resistance, even though we don't use it yet.
    // B. White, 2006-JUN-05
    float ext_force_resistance[NUM_CH_D96];
    float ext_sense_resistance[NUM_CH_D96];
    float sv_resistance[NUM_CH_D96];

    // Reserve space for Monitor output cal, even though we don't use it yet.
    // There's a single monitor op-amp shared by each pair of channels.
    // B. White, 2006-JUN-05
    TCorValDouble   MonitorGainCor   [NUM_CH_D96/2];
    TCorValDouble   MonitorOffsetCor [NUM_CH_D96/2];
    bool            MonitorCalibrated;
    
    // Reserve space for Gain and Offset DAC segment cal, even though we don't
    // do this calibration yet.  There's one gain DAC and one offset DAC
    // shared by each pair of channels (one per Venus chip), and four line
    // segments for each DAC to be calibrated.
    // B. White, 2006-JUN-05
    TCorVal4Segment GainDacGainCor     [NUM_CH_D96/2];
    TCorVal4Segment GainDacOffsetCor   [NUM_CH_D96/2];
    TCorVal4Segment OffsetDacGainCor   [NUM_CH_D96/2];
    TCorVal4Segment OffsetDacOffsetCor [NUM_CH_D96/2];
    bool            GainOfsDacCalibrated;
    
    bool                 AcCalCalibrated;
    unsigned int         AcCalRevLevel;
    unsigned int  			AcCal_Date;
    double __attribute__((packed)) AcCal_TimeScale;
    unsigned int         AcCal_VenusType;
    OneTimingEdgeTypeAcCalValuesWithName AcCal_DHIZ;
    OneTimingEdgeTypeAcCalValuesWithName AcCal_DH;
    OneTimingEdgeTypeAcCalValuesWithName AcCal_DL;
    OneTimingEdgeTypeAcCalValuesWithName AcCal_DHL;
    OneTimingEdgeTypeAcCalValuesWithName AcCal_CH;
    OneTimingEdgeTypeAcCalValuesWithName AcCal_CL;
    OneTimingEdgeTypeAcCalValuesWithName AcCal_StrbZ;
    OneTimingEdgeTypeAcCalValuesWithName AcCal_StrbHZ;
    OneTimingEdgeTypeAcCalValuesWithName AcCal_StrbLZ;
    OneTimingEdgeTypeAcCalValuesWithName AcCal_StrbV;
    OneTimingEdgeTypeAcCalValuesWithName AcCal_StrbHV;
    OneTimingEdgeTypeAcCalValuesWithName AcCal_StrbLV;
    OneTimingEdgeTypeAcCalValuesWithName AcCal_OPENW;

    PerChannelTdrStruct   PerChannelTdr;
    InterSlotCalStruct    InterSlotCal;
    TimingCalTypeFlagStruct TimingCalTypeFlag;
    Slot2SlotCalStruct    Slot2SlotCal;
    VernierCalStruct      VernierCal;
    TempBaselineCalStruct TempBaselineCal;
    DeskewDriveHStruct    DeskewDrvH;
    DeskewDriveLStruct    DeskewDrvL;
    DeskewDriveZStruct    DeskewDrvZ;
    DeskewCompareHStruct  DeskewExpH;
    DeskewCompareLStruct  DeskewExpL;
    DeskewNCompareLStruct DeskewNExpL;
    DeskewCompareOWStruct DeskewOW;
    VernierTempFactorsStruct VernierTempFactors;
    char                  Extra_Item[2];
    //bool            PathResistance;

    int __DO_NOT_USE__;

    //char New_Item[4];
};

#define DPIN96_NVM_FILE_VERSION "Version 1.6"
// Whenever you change DPIN96_NVM_FILE_VERSION, be sure to also
// update SW_VERSION.
// Version 1.1, 2006-JAN-24   Re-state FI/MI cal errors as offset and gain 
//                            (2 quantities instead of 1).
// Version 1.2, 2006-JAN-31   Add MI Comparator Cal support.
// Version 1.3, 2006-MAR-22   Add PerChnlPathResistance.
// Version 1.4, 2006-JUN-05   Add Force, Sense, & SV switch resistance, monitor
//                            output gain/ofs, and gain/ofs DAC segment cal.
// Version 1.5, 2006-SEP-07   Create version-independent DC cal data format

// class CSCSDPIN96Nvm on purpose isn't a singleton, in order to allow its parent(s)
// to create and use multiple calibration sets (solely on his responsibility)
// , public TimingCalTypeFlagStruct, public Slot2SlotCalStruct, public VernierCalStruct,
			  // public TempBaselineCalStruct, public DeskewDriveHStruct, public DeskewDriveLStruct, public DeskewDriveZStruct,
			  // public DeskewCompareHStruct, public DeskewCompareLStruct, public DeskewNCompareLStruct, public DeskewCompareOWStruct,
			  // public VernierTempFactorsStruct
    class CSCSDPIN96Nvm : public CSCDPIN96NvmImage
{
public:

    CSCSDPIN96Nvm (CSCDPIN96CardImp* dpin, const char * version=DPIN96_NVM_FILE_VERSION );
    ~CSCSDPIN96Nvm (){}


    void setDefaults ();
    void setDefaultsVenus1 ();
    void setDefaultsVenus2 ();

    void setLimits ();
    void setLimitsVenus1 ();
    void setLimitsVenus2 ();


    bool mirror();
    bool getMirror();
private:
    void setAcCalType(int ac_cal_type );
    void  identifyCalToRedo(unsigned int tag, unsigned int sizeInEprom, unsigned int sizeOfCurrentVersionCalItem);


    bool verifyValidBacup( unsigned int address);
    unsigned int m_uiSizeReadFromEeprom ; //what last write committed to eeprom, if smaller than m_TagCalDataSize
					//previous SW "truncated" this version's size...
    static int m_reported_slots;
//     bool factory_timing
//         (OneTimingEdgeTypeAcCalValuesWithName &legacy,
//          OneTimingEdgeTypeAcCalValuesWithName &factory);


    bool blankValues(OneTimingEdgeTypeAcCalValues &value);


public:
    bool isVernierDelaysDataValid(); //bad cal, 'virgin' board
    bool removeCalFile (); // Remove the cal files that gets generated from the eeprom ie:/opt/ltx_nic/calfiles/CalSetDPIN96_M0_S15_SN1131111.dat.
    bool loadFromFile (); // disable throwing any exceptions for this function
    bool saveToFile ();   // disable throwing any exceptions for this function
    bool saveToExternalFile(const char* extfilename);
		bool RestoreEEPROMFromExternalFile (const char* extfilename); 
		void storeDefaults();
    std::string dump ();
    // PipelineCal
    void setPipelineChanCor (const csc::UINT16 ch, const T_CLK10_CLK2P5& value);
    void setPipelineUtilCor (const csc::UINT16 ch, const T_CLK10_CLK2P5& value);
    T_CLK10_CLK2P5& getPipelineChanCor (const csc::UINT16 ch, T_CLK10_CLK2P5& value);
    T_CLK10_CLK2P5& getPipelineUtilCor (const csc::UINT16 ch, T_CLK10_CLK2P5& value);
    static int fromPipeCalHwValue (const T_CLK10_CLK2P5& value);
    static int toPipeCalHwValue (int taps);
    // Adc related functions
    void    setAdcCor (const double gain, const double offset);
    double  getAdcGainCor();
    double  getAdcOffsetCor();
    // Vref related functions
    void    setVrefCor (const double gain, const double offset);
    double  getVrefGainCor ();
    double  getVrefOffsetCor ();
    // CalRes related functions
    void    setCalRes (const double *values);
    double  getCalRes (const pate::IRangeSelect ir);
    // Level related functions
    void    setLevelGainCor (const csc::UINT16 grpID, const pate::Level_Type lvl, const csc::UINT16 value);
    void    setLevelOffsetCor (const csc::UINT16 grpID, const pate::Level_Type lvl, const csc::UINT16 value);
    csc::UINT16 getLevelGainCor (const csc::UINT16 ch, const pate::Level_Type lvl);
    csc::UINT16 getLevelOffsetCor (const csc::UINT16 ch, const pate::Level_Type lvl);


    void    setLevelFV16GainCor (const csc::UINT16 grpID, const csc::UINT16 value);
    void    setLevelFV16OffsetCor (const csc::UINT16 grpID, const csc::UINT16 value);
    csc::UINT16 getLevelFV16GainCor (const csc::UINT16 ch);
    csc::UINT16 getLevelFV16OffsetCor (const csc::UINT16 ch);


    void    setGainDacGainCor(const csc::UINT32 ch, const csc::UINT32 segment, float value);
    void    setGainDacOffsetCor(const csc::UINT32 ch, const csc::UINT32 segment, float value);
    void    setOffsetDacGainCor(const csc::UINT32 ch, const csc::UINT32 segment, float value);
    void    setOffsetDacOffsetCor(const csc::UINT32 ch, const csc::UINT32 segment, float value);


    void    initGainOffsetDac(void);

    float   getGainDacValue(const csc::UINT16 ch, float expect_val);

    float   getOffsetDacValue(const csc::UINT16 ch, float expect_val);

    // common functions
    bool    getAdcCalibrated ();
    bool    getVrefCalibrated ();
    bool    getResCalibrated ();


    bool    getRefLevelCalibrated ();
    bool    getCmpLevelsCalibrated ();
    bool    getDrvLevelsCalibrated ();
    bool    getDrvLevelFV16Calibrated ();


    bool    isDefaultValues ();

    void    setAdcCalibrated (const bool calibrated);
    void    setVrefCalibrated (const bool calibrated);
    void    setResCalibrated (const bool calibrated);


    void    setLevelFV16Calibrated (const bool calibrated);
    void    setRefLevelCalibrated (const bool calibrated);
    void    setCmpLevelsCalibrated (const bool calibrated);
    void    setDrvLevelsCalibrated (const bool calibrated);

    void    setPipelineCalibrated (const bool calibrated);


    void    setVersionName (const char * version);
    void    setDateTimeNow ();
    // special (calibration related) functions
    

    void    setVrefCP1 (const double value);
    void    setVrefCP2 (const double value);
    void    setVrefTP0 (const double value);
    void    setVrefTP1 (const double value);
    void    setVrefTP2 (const double value);


    void    setPpmuMVCalibrated (const bool calibrated);
    void    setPpmuMVGainCor (const csc::UINT16 grpID, const double value);
    void    setPpmuMVOffsetCor (const csc::UINT16 grpID, const double value);
    double  getPpmuMVGainCor (const csc::UINT16 ch);
    double  getPpmuMVOffsetCor (const csc::UINT16 ch);


    void    setPpmuFICalibrated (const bool calibrated);
    void    setPpmuFIGainCor (const csc::UINT16 grpID, const csc::UINT16 ir, const csc::UINT16 value);
    void    setPpmuFIOffsetCor (const csc::UINT16 grpID, const csc::UINT16 ir, const csc::UINT16 value);
    csc::UINT16  getPpmuFIGainCor (const csc::UINT16 ch, const csc::UINT16 ir);
    csc::UINT16  getPpmuFIOffsetCor (const csc::UINT16 ch, const csc::UINT16 ir);


    void    setPpmuMICalibrated (const bool calibrated);
    void    setPpmuMICompCalibrated (const bool calibrated);


    void    setPpmuMICmrrCalibrated (const bool calibrated);
    void    setPpmuMIGainCor (const csc::UINT16 grpID, const csc::UINT16 ir, const double value);
    void    setPpmuMIOffsetCor (const csc::UINT16 grpID, const csc::UINT16 ir, const double value);
    void    setPpmuMIGainCompCor (const csc::UINT16 grpID, const csc::UINT16 ir, const double vohValue, const double volValue);
    void    setPpmuMIOffsetCompCor (const csc::UINT16 grpID, const csc::UINT16 ir, const double vohValue, const double volValue);

    void    setPpmuMICmrrCor (const csc::UINT16 grpID, double value);


    double  getPpmuMIGainCor (const csc::UINT16 ch, const csc::UINT16 ir);
    bool    getPpmuMIGainCompCor (const csc::UINT16 ch, const csc::UINT16 ir,
          double& vohValue, double& volValue);
    bool    getPpmuMIOffsetCompCor (const csc::UINT16 ch, const csc::UINT16 ir,
          double& vohValue, double& volValue);

    double  getPpmuMIOffsetCor (const csc::UINT16 ch, const csc::UINT16 ir);

    bool    get_limits( TCalItem cal_item, TLimits& limits);
    bool    get_enhanced_limits( TCalItem cal_item,
				 TLimits& offset_limits,
				 TLimits& gain_limits,
				 TLimits& FI_limits,
				 TLimits& MI_limits,
				 TLimits& CMI_limits);

    bool    get_errors( TCalItem cal_item, TLimits& errors);
    bool    get_enhanced_errors( TCalItem cal_item,
       TLimits& offset_errors, TLimits& reading_errors);
    bool    set_enhanced_errors( TCalItem cal_item,
       TLimits offset_errors, TLimits reading_errors);
    
    bool    update_run_pass(csc::UINT16 ch, TCalItem cal_item, TTestMode test_mode, 
                            TGainOffset gain_offset, bool pass);


    void set_lvl_statistic (int lvl, double _min, double _avg, double _max);
    void set_lvl_FV16_statistic(double _min, double _avg, double _max);

    std::string getUnitsString(unsigned int cal_item);
    double getUnitsScale(unsigned int cal_item);

    void set_FI_statistic(int ir,
       double offset_min, double offset_avg, double offset_max,
       double errors_min, double errors_avg, double errors_max);
    void set_MI_statistic(int ir,
       double offset_min, double offset_avg, double offset_max,
       double errors_min, double errors_avg, double errors_max);
    void set_Comp_MI_statistic(int ir,
       double offset_min, double offset_avg, double offset_max,
       double errors_min, double errors_avg, double errors_max);

    void set_ADC_statistic (double _min, double _avg, double _max);
    void set_DAC_statistic (double _min, double _avg, double _max);


    void set_MV_statistic (double _min, double _avg, double _max);

    
    std::string disp_cor_val_lvl_statistic ();
    std::string disp_cor_val_FI_statistic ();
    std::string disp_cor_val_MI_statistic ();
    std::string disp_cor_val_MI_Comp_statistic();
    std::string disp_cor_val_misc_statistic ();
    std::string disp_cor_val_statistic ();
    
    std::string disp_errors_lvl_statistic ();
    std::string disp_errors_FI_statistic ();
    std::string disp_errors_MI_statistic ();
    std::string disp_errors_MI_Comp_statistic ();
    std::string disp_errors_misc_statistic ();
    std::string disp_errors_statistic ();

    std::string disp_overal_diag_statistic ();
    std::string disp_overal_cal_statistic ();
    std::string disp_overal_ver_statistic ();
    std::string disp_overal_statistic ();
    
    bool get_errorsPerCh(int ch, TCalItem cal_item, TLimits& errors);
    bool set_errorsPerCh(int ch, TCalItem cal_item, double _min, double _max);
    
    bool set_enhanced_errorsPerCh(int ch, TCalItem cal_item,
       TLimits offset_errors, TLimits reading_errors);
    bool get_enhanced_errorsPerCh(int ch, TCalItem cal_item,
       TLimits& offset_errors, TLimits& gain_errors);
    
    std::string disp_limits();
    std::string disp_errorsPerCh(int  ch);
    std::string disp_errorsPerCal(TCalItem cal_item);
// calset_version funcs
    int set_eeprom();


    TExecContext * getExecContext() { return &ExecContext; }


    void Create (const char * version);

   //-------------------------------------------------------------------
   //
   // 
   //
   // [in]  
   // [in]  
   //
   // return void  
   //-------------------------------------------------------------------
   //
    void setAcCalTgEdgeNames ( );

   //-------------------------------------------------------------------
   //
   // setAcCalibratedState : sets the state of the calibration data.
   //                        It can set it to true or false.
   //                        True means the data is a valid calibration
   //                        data.
   //
   //
   // [in]  bool calibratedState
   // 
   //
   // return void  
   //-------------------------------------------------------------------
   //
    void setAcCalibratedState ( bool  calibratedState );

   //-------------------------------------------------------------------
   //
   // getAcCalibratedState : get the state of the calibration data.
   //                        if true the data is a valid calibration data
   // 
   // [in]  bool& calibratedState
   //
   // return void  
   //-------------------------------------------------------------------
   //
  void getAcCalibratedState ( bool& calibratedState );
    
   //-------------------------------------------------------------------
   //
   // setAcCalRevLevel : sets the ac calibration level
   //
   // [in]  unsigned int& majorNumber
   // [in]  unsigned int& minorNumber
   //
   // return void  
   //-------------------------------------------------------------------
   //
  void setAcCalRevLevel ( unsigned int majorNumber,
			  unsigned int minorNumber );

   //-------------------------------------------------------------------
   //
   // getAcCalRevLevel : return the ac calibration level
   //
   // [in]  unsigned int& majorNumber
   // [in]  unsigned int& minorNumber
   //
   // return void  
   //-------------------------------------------------------------------
   //
  void getAcCalRevLevel ( unsigned int& majorNumber,
			  unsigned int& minorNumber );

   //-------------------------------------------------------------------
   //
   // setAcCalibrationDate : set the ac calibration date
   //
   // [in]  const time_t& date
   //
   // return void  
   //-------------------------------------------------------------------
   //
  void setAcCalibrationDate ( const time_t& date );

   //-------------------------------------------------------------------
   //
   // getAcCalibrationDate : set the ac calibration date
   //
   // [in]  const time_t& date
   //
   // return void  
   //-------------------------------------------------------------------
   //
  void getAcCalibrationDate ( time_t& date );

   //-------------------------------------------------------------------
   //
   // setAcCalVenusType : sets the venus type associated with the 
   //                     calibration data
   //
   // [in]  unsigned int venusType
   //
   // return void  
   //-------------------------------------------------------------------
   //
  void setAcCalVenusType ( unsigned int venusType );

   //-------------------------------------------------------------------
   //
   // getAcCalVenusType : gets the venus type associated with the 
   //                     calibration data
   //
   // [in]  unsigned int& venusType
   //
   // return void  
   //-------------------------------------------------------------------
   //
  void getAcCalVenusType ( unsigned int& venusType );

   //-------------------------------------------------------------------
   //
   // setAcCalTimeScale : sets the ac calibration data time scale.
   //                     the calibration data is saved as unsigned 
   //                     integer. The actual calibration data is a
   //                     double number that is in seconds.
   //                     The unsigned int value is derived by dividing
   //                     the time in seconds by the timeScale factor.
   //                     For example if the time scale is 1*10-12 ie 
   //                     (1 peco second) and if the calibration value is
   //                     25*10-12 then the value that will be stored 
   //                     will be (25*10-12)/(1*10-12) = 25
   //
   // [in]  double timeScale
   //
   // return void  
   //-------------------------------------------------------------------
   //
  void setAcCalTimeScale ( double timeScale );

   //-------------------------------------------------------------------
   //
   // getAcCalTimeScale : gets the ac calibration data time scale.
   //                     see the note for setAcCalTimeScale.
   //
   // [in]  double& timeScale
   //
   // return void  
   //-------------------------------------------------------------------
   //
  void getAcCalTimeScale ( double& timeScale );

    
   //-------------------------------------------------------------------
   //
   // clearAcCaldata : clears all the calibration data. It sets all the 
   //                     values to 0.
   //
   // return void  
   //-------------------------------------------------------------------
   //
  void clearAcCaldata ( );

   //-------------------------------------------------------------------
   //
   // saveAcCalibrationData : saves the calibration data to EEPROM
   //
   //
   // return void  
   //-------------------------------------------------------------------
   //
  void saveAcCalibrationData ( );

   //-------------------------------------------------------------------
   //
   // setPathResistance : saves the path resistance of a chnl to EEPROM
   //
   //
   // return void  
   //-------------------------------------------------------------------
   //
  void setPerChnlPathResistance ( unsigned int chnl,
				  float       resistance );


   //-------------------------------------------------------------------
   //
   // getPathResistance : gets the path resistance of a chnl 
   //
   //
   // return void  
   //-------------------------------------------------------------------
   //
  float getPerChnlPathResistance ( unsigned int chnl );
  void  getPerChnlPathResistance ( std::vector<float>& resistance );
    
  void setPerChnlPathResistanceValidState ( bool validState );

  bool isPerChnlPathResistanceValid ( );
    

  void  getPerChnlTdr ( std::vector<float>& tdr );


   //-------------------------------------------------------------------
   //
   // setInterslotCal : saves the interslot cal
   //
   //
   // return void  
   //-------------------------------------------------------------------
   //
  void setInterSlotCal ( float cal );

   //-------------------------------------------------------------------
   //
   // getInterslotCal : gets the interslot cal
   //
   //
   // return void  
   //-------------------------------------------------------------------
   //
  float getInterSlotCal (  );

  void setInterSlotCalValidState ( bool validState );

  bool isInterSlotCalValid ( );

  VernierCalStruct& getVernPicoNanoCalData ( VernierCalStruct& vernCalStruct );
  
  VernierCalStruct& initVernPicoNanoCalData ( VernierCalStruct& vernCalStruct );

  void setVernPicoNanoCalData ( VernierCalStruct& vernCalStruct );

  Slot2SlotCalStruct& getSlot2SlotCalData ( Slot2SlotCalStruct& s2sCalStruct );

  Slot2SlotCalStruct& initSlot2SlotCalData ( Slot2SlotCalStruct& s2sCalStruct );

  void setSlot2SlotCalData ( Slot2SlotCalStruct& s2sCalStruct );

  TempBaselineCalStruct& getTempBaselineCalData ( TempBaselineCalStruct& tempBaselineStruct );

  TempBaselineCalStruct& initTempBaselineCalData ( TempBaselineCalStruct& tempBaselineStruct );

  void setTempBaselineCalData ( TempBaselineCalStruct& tempBaselineStruct );
  
  DeskewDriveStruct& getDeskewDriveHCalData ( DeskewDriveStruct& deskewDrvStruct );


  void setDeskewDriveHCalData ( DeskewDriveStruct& deskewDrvStruct );

  DeskewDriveStruct& getDeskewDriveLCalData ( DeskewDriveStruct& deskewDrvStruct );


  void setDeskewDriveLCalData ( DeskewDriveStruct& deskewDrvStruct );

  DeskewDriveStruct& getDeskewDriveZCalData ( DeskewDriveStruct& deskewDrvStruct );


  void setDeskewDriveZCalData ( DeskewDriveStruct& deskewDrvStruct );

  DeskewDriveStruct& getDeskewDriveCalData ( DeskewDriveStruct& deskewDrvStruct );


  void setDeskewDriveCalData ( DeskewDriveStruct& deskewDrvStruct );

  DeskewCompareStruct& getDeskewExpectHCalData ( DeskewCompareStruct& deskewExpStruct );


  void setDeskewExpectHCalData ( DeskewCompareStruct& deskewExpStruct );

  DeskewCompareStruct& getDeskewExpectLCalData ( DeskewCompareStruct& deskewExpStruct );


  void setDeskewExpectLCalData ( DeskewCompareStruct& deskewExpStruct );

  DeskewCompareStruct& getDeskewNExpectLCalData ( DeskewCompareStruct& deskewExpStruct );


  void setDeskewNExpectLCalData ( DeskewCompareStruct& deskewNExpLStruct );

  DeskewCompareStruct& getDeskewOpenWinCalData ( DeskewCompareStruct& deskewExpStruct );


  void setDeskewOpenWinCalData ( DeskewCompareStruct& deskewExpStruct );

  DeskewCompareStruct& getDeskewExpectCalData ( DeskewCompareStruct& deskewExpStruct );


  void setDeskewExpectCalData ( DeskewCompareStruct& deskewExpStruct );
 
  
  void setOldDrvH ( OneTimingEdgeTypeAcCalValuesWithName& dh );

  
  void setOldDrvL ( OneTimingEdgeTypeAcCalValuesWithName& dl );

  
  void setOldDrvHZ ( OneTimingEdgeTypeAcCalValuesWithName& dhz );


  void setOldExpH ( OneTimingEdgeTypeAcCalValuesWithName& exph );

  
  void setOldExpL ( OneTimingEdgeTypeAcCalValuesWithName& expl );

  
  void setOldOW ( OneTimingEdgeTypeAcCalValuesWithName& ow );


  bool isAcCalTypeLegacyCommonNode ( );

  bool isAcCalTypeOneTimeFactory ( );

  void setAcCalTypeOneTimeFactory ( );

  void setAcCalTypeLegacyCommonNode ( );

  void calcAvgDelTincident(double &avgDelTincident0, double &avgDelTincident1);

public:
    enum ENvmDataTag{
		et_Version_str=1,
		et_DateTime_str=2,
		et___SIGNATURE__=3,
		et___NVM_VERSION__=4,
		et_NumCh=5,
		et_AdcCalibrated=6,
		et_VrefCalibrated=7,
		et_ResCalibrated=8,
		et_LevelsCalibrated=9,
		et_RefLevelCalibrated=10,
		et_CmpLevelsCalibrated=11,
		et_DrvLevelsCalibrated=12,
		et_LevelFV16Calibrated=13,
		et_more_calibrated_flags=14,
		et_AdcGainCor=15,
		et_AdcOffsetCor=16,
		et_VrefGainCor=17,
		et_VrefOffsetCor=18,
		et_CP1=19,
		et_CP2=20,
		et_TP0=21,
		et_TP1=22,
		et_TP2=23,
		et_CalRes=24,
		et_LevelGainCor=25,
		et_LevelOffsetCor=26,
		et_LevelFV16GainCor=27,
		et_LevelFV16OffsetCor=28,
		et_PpmuMVGainCor=29,
		et_PpmuMVOffsetCor=30,
		et_PpmuMVCalibrated=31,
		et_PpmuFIGainCor=32,
		et_PpmuFIOffsetCor=33,
		et_PpmuFICalibrated=34,
		et_PpmuMIGainCor=35,
		et_PpmuMIOffsetCor=36,
		et_PpmuMIGainVohCor=37,
		et_PpmuMIGainVolCor=38,
		et_PpmuMIOffsetVohCor=39,
		et_PpmuMIOffsetVolCor=40,
		et_PpmuMICmrr=41,
		et_PpmuMICalibrated=42,
		et_PpmuMICompCalibrated=43,
		et_PpmuMICmrrCalibrated=44,
		et_F_CLK10_CLK2P5_Chan=45,
		et_Omni_Summary=46,
		et_F_CLK10_CLK2P5_Util=47,
		et_PipelineCalibrated=48,
		et_LevelSummary=49,
		et_LevelSummaryAll=50,
		et_LevelFV16SummaryAll=51,
		et_FI_Summary=52,
		et_FI_SummaryAll=53,
		et_MI_Summary=54,
		et_MI_Comp_Summary=55,
		et_MI_SummaryAll=56,
		et_MI_Comp_SummaryAll=57,
		et_ADC_SummaryAll=58,
		et_DAC_SummaryAll=59,
		et_Omni_SummaryAll=60,
		et_MV_SummaryAll=61,
		et_dut_gnd=62,
		et_PerChnlPathResistance=63,
		et_ErrorsPerCh=64,
		et_ExecContext=65,
		et_ext_force_resistance=66,
		et_ext_sense_resistance=67,
		et_sv_resistance=68,
		et_MonitorGainCor=69,
		et_MonitorOffsetCor=70,
		et_MonitorCalibrated=71,
		et_GainDacGainCor=72,
		et_GainDacOffsetCor=73,
		et_OffsetDacGainCor=74,
		et_OffsetDacOffsetCor=75,
		et_GainOfsDacCalibrated=76,
		et___DO_NOT_USE__=77,

		// the following enums that start with et_AcCal_
		// have to be kept in sync with the enums in
		// $DMD/sys/syscal/TgEdgeNameToEnumMap.h
		// that is how syscal communicates with CDPIN96Nvm
		et_AcCalCalibrated = 78,
		et_AcCal_Date      = 79,
		et_AcCal_TimeScale = 80,
		et_AcCal_VenusType = 81,
		et_AcCal_DHIZ      = 82,
		et_AcCal_DH        = 83,
		et_AcCal_DL        = 84,
		et_AcCal_DHL       = 85,
		et_AcCal_CH        = 86,
		et_AcCal_CL        = 87,
		et_AcCal_StrbZ     = 88,
		et_AcCal_StrbHZ    = 89,
		et_AcCal_StrbLZ    = 90,
		et_AcCal_StrbV     = 91,
		et_AcCal_StrbHV    = 92,
		et_AcCal_StrbLV    = 93,
		et_AcCal_OPENW     = 94,
		et_AcCalRevLevel   = 95,
		et_PerChnlPathResistanceSet  = 96,
		et_IRange_Summary  = 97,
		et_PerChannelTdr  = 98,
		et_InterSlotCal   = 99,
		et_TimingCalTypeFlag      = 100,
		et_Slot2SlotCal   = 101,
		et_VernierCal     = 102,
		et_TempBaselineCal = 103,
		et_DeskewDrvH    = 104,
		et_DeskewDrvL    = 105,
		et_DeskewDrvZ    = 106,
		et_DeskewExpH    = 107,
		et_DeskewExpL    = 108,
		et_DeskewNExpL   = 109,
		et_DeskewOW      = 110,
		et_VernierTempFactors = 111,
		et_Extra_Item = 112,
		//		et_New_Item      = 113,
		// add et_New_Item after et_Extra_Item
		// et_USED_ITEMS = CSCDPIN96NvmImage data member count
		//et_USED_ITEMS HAS TO BE THE SAME NUMBER AS et_New_Item
		et_USED_ITEMS    = 112,
		et_AcCal_NA // this has to come after et_USED_ITEMS
    };

   //-------------------------------------------------------------------
   //
   // 
   //
   // [in]  
   // [in]  
   //
   // return void  
   //-------------------------------------------------------------------
   //
  void setAcCalibrationData ( const std::string&                              edgeTypeName,
			      const std::vector< std::vector<unsigned int> >& calValues);

   //-------------------------------------------------------------------
   //
   // setAcCalRegValue : sets the calibration value of one edge.
   //
   // [in]  unsigned int  chnl
   //                     The channel number whose calibration is being set
   //
   // [in]  ENvmDataTag   edgeType
   //                      the timing edge type that is being set. it has
   //                      to be one of the following
   //
   //                       et_AcCal_DHIZ   et_AcCal_DH      et_AcCal_DL
   //                       et_AcCal_DHL    et_AcCal_CH      et_AcCal_CL 
   //                       et_AcCal_StrbZ  et_AcCal_StrbHZ  et_AcCal_StrbLZ  
   //                       et_AcCal_StrbV  et_AcCal_StrbHV  et_AcCal_StrbLV  
   //                       et_AcCal_OPENW   
   //
   // [in]  unsigned int  timingEdgeNumber 
   //                     each timing edge type has for edges associated 
   //                     with it. This argument specifies which edge is being
   //                     being set. the valid values ar 0, 1, 2, 3
   //                     
   // [in]  unsigned int  acCalValue. 
   //                      The calibration value is the value
   //                      that will be loaded in the cal registers in the omni.
   //                     
   //
   // return void  
   //-------------------------------------------------------------------
   //
  void setAcCalRegValue ( unsigned int  chnl,
			  ENvmDataTag   edgeType,
			  unsigned int  timingEdgeNumber,
			  unsigned int  acCalRegValue);


   //-------------------------------------------------------------------
   //
   // 
   //
   // [in]  
   // [in]  
   //
   // return void  
   //-------------------------------------------------------------------
   //
  void getAcCalibrationData ( Dpin96AcCalNvmContainer& );
			      
  void getAcCalibrationData ( const std::string& edgeType,
                  std::vector< std::vector<unsigned int> >& calValues);
  void getAcCalibrationData
      (OneTimingEdgeTypeAcCalValuesWithName &OneVal, AllTgEdgeTypesCalValues &AllVal);

  void calculateAcCalData 
      (OneTimingEdgeTypeAcCalValuesWithName &src1, OneTimingEdgeTypeAcCalValuesWithName &src2,
          OneTimingEdgeTypeAcCalValuesWithName &dest, AllTgEdgeTypesCalValues &AllVal);

  void copyAcCalData
      (OneTimingEdgeTypeAcCalValuesWithName &src, OneTimingEdgeTypeAcCalValuesWithName &dest,
          AllTgEdgeTypesCalValues &AllVal, double fudge = 0);



   //-------------------------------------------------------------------
   //
  void getAllAcTgEdgeTypes ( std::vector<int>& allTgEdgeTypes );


   //-------------------------------------------------------------------
   //

	std::string getCalDescription();

 private:
    struct Key{
        unsigned int tag;
        unsigned int size;
        void* addr;
    };

    Key m_NvmDataKeys[et_USED_ITEMS];

    bool loadFromEeprom(int ep_addr, Key *ky, unsigned int sz);
    bool saveToEeprom(int ep_addr);

    void createFileName ();

    void unmap (csc::UINT16 grpID);

    void initNvmDataKeys();

    bool SaveToRawMem(char *pRawCalData, unsigned int uiRawCalDataSize, Key *ky, unsigned int ky_sz);

    bool saveToFileMirror( Key *ky, unsigned int ky_sz);

    bool loadFromFileMirror(Key *ky, unsigned int  ky_sz);

    bool LoadFromRawMem
        (char *pTagCalData, unsigned int uiTagCalDataSize, Key *ky, unsigned int ky_sz, bool checkBackup);

    crc_t CalcCRC(unsigned int num, char *stream);

    void copyTgEdgeName ( OneTimingEdgeTypeAcCalValuesWithName& edgeAcCal,
			  ENvmDataTag                           edgeType );

    bool validAcEdgeType ( ENvmDataTag edgeType );

    bool validAcEdgeType ( const std::string& edgeType );

    OneTimingEdgeTypeAcCalValues& getRefernaceToOneEdgeAcCalData ( ENvmDataTag        edgeType );

    OneTimingEdgeTypeAcCalValues& getRefernaceToOneEdgeAcCalData ( const std::string& edgeType );

    void updateTimeScale ( double                        newTimeScale, 
			   double                        oldTimeScale, 
			   OneTimingEdgeTypeAcCalValues& calValues );

 private:
    CSCDPIN96CardImp * m_dpin;

    csc::UINT32        UNUSED;// this is unused and cannot be removed from here. Otherwise the size will change in the eeprom.
    csc::UINT32        m_slot;
    csc::UINT32        m_size;

    csc::UINT32        m_TagCalDataSize;

    std::string         calFileModSlot;
    std::string         calFileSNExt;
    std::string         m_fileName;
    std::string         m_fileNameMirror;

    unsigned            m_EE_size, m_EE_free_space; // units are [WORD]

    unsigned            i, beg, end, step;  // used in unmap() & related to it funcs

    static T_CLK10_CLK2P5 F_CLK10_CLK2P5_Default;

    bool g_NVM_USE_EEPROM;  // switch the storing cal data in file or EEPROM


};

#endif  // __DPIN96NVM_H__

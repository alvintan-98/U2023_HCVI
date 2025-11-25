#pragma once

/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "dev/DcvTaskBase.h"

// These header files include various API's useful for diagnostics.
#include "dev/DcvApiDiagSupport.h"
#include "dev/DcvApiGenericDlog.h"
#include <stdarg.h>
#include "dev/DcvApiMeter.h"
#include <stdexcept>

#include "vi/support/pmvi/idriver/vis72_vi_diags.h"

#include "PHX_VIS72.h"

enum VIS72_DCVTASK_SELECTION_MODE
{
    SELECT_PARALLEL = 0,
    SELECT_SERIAL = 1,
    SELECT_PER_CALSEGMENT = 2,
    SELECT_PER_PVM = 3,
    SELECT_PER_PCL = 4,
    SELECT_PER_BOARD = 5,
    SELECT_EVEN_ODD = 6,
    SELECT_PER_PVM_PER_BOARD = 7,
    SELECT_GANG_2 = 8,
    SELECT_GANG_4 = 9,
    SELECT_GANG_8 = 10,
    SELECT_GANG_16 = 11,
    SELECT_GANG_PCL4 = 12,
    SELECT_PER_SEGBUS = 13,
    SELECT_PARALLEL_PER_BOARD = 14,
    SELECT_PER_SEGBUS_PER_BOARD = 15,
    SELECT_FIRST_PVM_MODULE_CHANNELS_PER_BOARD = 16,
    SELECT_INVALID = 99
};

enum VIS72_MEASUREMENT_TYPE
{
    DMM_MV = 0,
    DPS_MI = 1,
    CLAMP_MI = 2,
    CLAMP_MV = 3,
    PVM_MV = 4
};
enum VIS72_DCVMETER
{
    DCVMETER_NONE = 0,
    DCVMETER_34401A1 = 1,
    DCVMETER_3458A = 2
};

enum VIS72_MEAS_MODE_TEMP
{
    MEAS_MODE_PVM       = 1,
    MEAS_MODE_DPS_MV    = 2,
    MEAS_MODE_DPS_MI    = 4,
    MEAS_MODE_PCL_MI    = 8
};

enum VIS72_RESSELECT
{
    VIS72_RES_IDEAL = 0,
    VIS72_RES_CAL   = 1,
    VIS72_RES_MEAS  = 2
};

enum VIS72_RESINDEX
{
    VIS72_RES_500k_OHM = 0,
    VIS72_RES_100k_OHM = 1,
    VIS72_RES_10k_OHM = 2,
    VIS72_RES_1k_OHM = 3,
    VIS72_RES_100_OHM = 4,
    VIS72_RES_1_OHM = 5,
    VIS72_RES_0_OHM_5 = 6
};

enum VIS72_CALSEGMENT_MODE
{
    MODE_MV = 0,
    MODE_MI = 1
};

const double RELAY_RELEASE_TIME = 50e-6;
const double RELAY_CLOSE_TIME = 300e-6;

//prototypes
class VIS72_TRANSIENT_RANGES
{

public:
    double MI_RANGE;
    double CURRENT_LOW;
    double FV_RANGE;
    double TEST_VOLTAGE;
    std::string name;
    VIS72_TRANSIENT_RANGES( double MI_RANGE, double CURRENT_LOW, double FV_RANGE, double TEST_VOLTAGE, std::string name )
        : MI_RANGE( MI_RANGE ),
          CURRENT_LOW( CURRENT_LOW ),
          FV_RANGE( FV_RANGE ),
          TEST_VOLTAGE( TEST_VOLTAGE ),
          name( name ){}
};

class VIS72_RESISTORS_IRANGES
{
public:
    double resistorValueIdeal;  //Ideal resistorvalue in Ohm
    double resistorValueReal; //real value
    double currentLow;   //current range in mA
    double currentHigh;
    double VOLTAGE_LOW;
    double VOLTAGE_HIGH;
    int MI_AVERAGING;   //dps current measurement
    
    VIS72_RESISTORS_IRANGES( double resistorValueIdeal, double resistorValueReal, double currentLow, double currentHigh, double VOLTAGE_LOW, double VOLTAGE_HIGH, int MI_AVERAGING )
        : resistorValueIdeal( resistorValueIdeal ),
          resistorValueReal( resistorValueReal ),
          currentLow( currentLow ),
          currentHigh( currentHigh ),
          MI_AVERAGING( MI_AVERAGING ),
          VOLTAGE_LOW( VOLTAGE_LOW ),
          VOLTAGE_HIGH( VOLTAGE_HIGH ){}
};

class VIS72_RANGES
{

public:
    double VOLTAGE_LOW;
    double VOLTAGE_HIGH;
    double CURRENT_LOW;
    double CURRENT_HIGH;
    int PVM_AVERAGING;
    int DPS_AVERAGING;
    VIS72_RANGES( double VOLTAGE_LOW, double VOLTAGE_HIGH, double CURRENT_LOW, double CURRENT_HIGH, int PVM_AVERAGING, int DPS_AVERAGING )
        : VOLTAGE_LOW( VOLTAGE_LOW ),
          VOLTAGE_HIGH( VOLTAGE_HIGH ),
          CURRENT_LOW( CURRENT_LOW ),
          CURRENT_HIGH( CURRENT_HIGH ),
          PVM_AVERAGING( PVM_AVERAGING ),
          DPS_AVERAGING( DPS_AVERAGING ){}
};

class VIS72_FI_RANGES
{

public:
    double VOLTAGE;
    double CURRENT;
    double MINIMUM_CURRENT;
    int MI_AVERAGING;
    double DPS_COMPL_VOLTAGE;
    double DPS_COMPL_CURRENT;
    VIS72_FI_RANGES( double VOLTAGE, double CURRENT, double MINIMUM_CURRENT, int MI_AVERAGING, double DPS_COMPL_VOLTAGE, double DPS_COMPL_CURRENT )
        : VOLTAGE( VOLTAGE ),
          CURRENT( CURRENT ),
          MINIMUM_CURRENT( MINIMUM_CURRENT ),
          MI_AVERAGING( MI_AVERAGING ),
          DPS_COMPL_VOLTAGE( DPS_COMPL_VOLTAGE ),
          DPS_COMPL_CURRENT( DPS_COMPL_CURRENT ){}
};

class vis72_taskbase : public LTXC::DCVAPI::DcvTaskBase
{
public:
    vis72_taskbase();
    virtual ~vis72_taskbase();

    // implementation of DcvTaskBase functions
    virtual void InitParams(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML& Pins);
    LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskCleanup(const utl_IPinML& Pins);
    virtual void UpdateCharParams(const utl_IPinML& Pins);

    // task implementation
    /**
     * RunTask is the function that is mandatory to implement by the vis72 diagnostic tasks.
     * This function is the new 'meat' of your diagnostic task.
     */
    virtual LTXC::DCVAPI::DiagStatus RunTask() = 0;

    // support functions
    void DCVSelectMode(VIS72_DCVTASK_SELECTION_MODE mode);
    bool DCVSelectFirstPins(UTL::PinML& pins);
    bool DCVSelectNextPins(UTL::PinML& pins);
    bool logMultiPinsResult(
                                const UTL::PinML&                           mypins,
                                int                                         testIdNumber,
                                const UTL::FloatM1D&                        measureResults,
                                double                                      expected,
                                double                                      accuracyLimit,
                                LTXC::DCVAPI::DLOG::DLOG_SCALE_ENUM         displayScaling,
                                LTXC::DCVAPI::DLOG::DLOG_UNIT_ENUM          baseUnit,
                                const char*                                 comment,
                                int                                         numDigits = -1,
                                LTXC::DCVAPI::DLOG::STDF_RATIO_ENUM         stdfRatio = LTXC::DCVAPI::DLOG::STDF_RATIO_LINEAR
                                ) const;

    bool logMultiPinsResult(
                                const UTL::PinML&                           mypins,
                                int                                         testIdNumber,
                                const UTL::FloatM1D&                        measureResults,
                                double                                      expected,
                                double                                      accuracyLimit,
                                LTXC::DCVAPI::DLOG::DLOG_SCALE_ENUM         displayScaling,
                                LTXC::DCVAPI::DLOG::DLOG_UNIT_ENUM          baseUnit,
                                std::ostringstream&                         comment,
                                int                                         numDigits = -1,
                                LTXC::DCVAPI::DLOG::STDF_RATIO_ENUM         stdfRatio = LTXC::DCVAPI::DLOG::STDF_RATIO_LINEAR
                                ) const;

    unsigned int getTHCtlForSlot(int slot);
    
    void Init_DMM();
    void Term_DMM();

    double calculateAccuracyLimitDps( double FVvalue );
    double calculateAccuracyLimitADCDps( const VIS72_RANGES &ranges, double vForce);
    double calculateAccuracyLimitsMIDps( double currentRangeA, double iMeasure, double vForce, int gangAmount = 1 );
    double calculateAccuracyLimitMIPcl( VIS72_FI_RANGES &ranges, double current, double vDut, int gang );
    double calculateAccuracyLimitFIPcl( VIS72_FI_RANGES &ranges, double current, double vDut, int gang );
    double calculateAccuracyLimitPvm( VIS72_DCVMETER dcvMeter, VIS72_RANGES &ranges, double vForce);
    static void getDPSRangesandAveraging( std::vector<VIS72_RANGES> &ranges );
    static void getPCLRangesandAveraging( std::vector<VIS72_FI_RANGES> &ranges );
    static void getDPSMVRangesandAveraging( std::vector<VIS72_RANGES> &ranges );
    static void getPVMRangesandAveraging( std::vector<VIS72_RANGES> &ranges );
    static void getIRangesandAveraging( std::vector<VIS72_RESISTORS_IRANGES> &ranges );

    static int calculateTestIdDmm( VIS72_DCVMETER actualdcvMeter, int testIdDefault, int stepSize, int step, bool currentMeasurement = false, bool Alternative = false);
    static int calculateTestIdPvm( const int testIdDefault, const int stepSize, const int step, const bool currentMeasurement = false, const bool Alternative = false );
    static int calculateTestIdDps( const int testIdDefault, const int stepSize, const int step, const bool currentMeasurement = false, const bool Alternative = false );
    static int calculateTestIdPCL( const int testIdDefault, const int stepSize, const int step, const bool Alternative = false );
    static int calculateDefaultTestIdOffset( VIS72_DCVMETER dcvMeterForCalibrating, int diagType );
    static int calculateGangTestNumbers(   const VIS72_DCVMETER dmmDuringCal, const VIS72_DCVMETER dmmDuringMeas, const int stepSize, 
                                                const int step, VIS72_MEASUREMENT_TYPE measurementType, int gang );
    static void dumpRegisters( const PinML &pins );

    void connectBoardCalRelays( const UTL::PinML& oldPins, const UTL::PinML& mypins, VIS72_DCVTASK_SELECTION_MODE mode, VIS72_CALSEGMENT_MODE segmentmode = MODE_MV );
    void cleanUpBoardCalRelays( const UTL::PinML& lastUsedPins, VIS72_DCVTASK_SELECTION_MODE mode );
    void connectCalResistor( const UTL::PinML& mypins, VIS72_RESINDEX res );
    void connectForceDMMtoSenseCalbus( PinML pins );
    void connectBypass( const UTL::PinML&  pins, bool connect );
    void connectCbit( const UTL::PinML&  pins, bool connect );
    UTL::PinML GetSlavePins(UTL::PinML inputPins, int gang, bool gangPCL=false);
    void dump(UTL::PinML mypins, std::string str, unsigned int address, bool hex);
    bool double_equals(double a, double b, double epsilon = 0.001);
    // inline functions
    /**
     * returns a reference to a copy of utl_IPinML passed by Execute
     */
    inline utl_IPinML & DCVTaskPins() { return m_TaskPins; }
    /**
     * @return current mode for the channel selection
     */
    inline VIS72_DCVTASK_SELECTION_MODE getDCVSelectMode() { return m_SelectionMode; }

    // idriver diag interface functions
    inline VIS72_VI_DIAGS& VI_DIAGS()           { return VIS72_VI_DIAGS::GetInstance(); }

    // DMM integration
    VIS72_DCVMETER getDMMAvailable();
    inline LTXC::DCVAPI::DcvMeter& DMM()        { return *m_DcvMeter; }
    inline bool DMMValid()                      { return (NULL != m_DcvMeter); }

    IntS GetSlotNumber(UTL::PinM mypin);
    IntS GetPinMLIndex(UTL::PinM mypin);

    void MeasureResistors();
    void GetResistorValues(const UTL::PinML& pins, const VIS72_RESINDEX resistor, const VIS72_RESSELECT select, UTL::FloatM1D& values);
    VIS72_DCVMETER GetDmmUsedCal(const UTL::PinML& pins);
    void WriteDefaultCalToHardware();

    void SetCalibrationRelay(const UTL::PinML& pins,const VIS72::VI::VIS72_CALIBRATION_RELAYS& relays, const bool& relclose);
    void SetBoardRelay(const UTL::PinML& pins,const VIS72::VI::VIS72_BOARD_RELAYS& relays, const bool& relclose);

    void GetMeasuredResValuesByCalSeg(int slot, int calseg, LTXC::Cosmos::ArrayOfDouble& resvalues);
    
    std::string retrieveSerialNumber( );
    
    void FullInitialize();
private:
    utl_IPinML m_TaskPins;

    //map containing resistor values
    // key:
    // slotnr offset = 1000
    // segment offset = 100
    // resindex offset = 0
    std::map<int,double> m_ResistorMeasValues;

    VIS72_DCVTASK_SELECTION_MODE m_SelectionMode;
    std::vector<UTL::PinML> m_SelectionPins;
    std::vector<UTL::PinML>::iterator m_iter_SelectionPins;

    LTXC::DCVAPI::DcvMeter *    m_DcvMeter;
    bool        m_DcvMeter_Available;
    bool        m_34401A1_Available;

    void        retrieveTaskLimits();
    
//    const int REG_NAME_MAX_CHAR=30;
    struct DUMP_REGISTER
    {
        unsigned int regAddr;
        char regName[30];
        bool AD5560reg;
//        char regName[REG_NAME_MAX_CHAR];
    };

    double DPS_FV_CONST;
    double DPS_FV_VAR;

    double PVM_MV_LOW_CONST_3458A;
    double PVM_MV_LOW_VAR_3458A;
    double PVM_MV_LOW_CONST_34401A;
    double PVM_MV_LOW_VAR_34401A;
    double PVM_MV_HIGH_CONST_3458A;
    double PVM_MV_HIGH_VAR_3458A;
    double PVM_MV_HIGH_CONST_34401A;
    double PVM_MV_HIGH_VAR_34401A;

    double DPS_MV_LOW_CONST;
    double DPS_MV_LOW_VAR;
    double DPS_MV_HIGH_CONST;
    double DPS_MV_HIGH_VAR;

    double DPS_MI_5uA_CONST;
    double DPS_MI_5uA_VARMV;
    double DPS_MI_5uA_VARCM;

    double DPS_MI_25uA_CONST;
    double DPS_MI_25uA_VARMV;
    double DPS_MI_25uA_VARCM;

    double DPS_MI_250uA_CONST;
    double DPS_MI_250uA_VARMV;
    double DPS_MI_250uA_VARCM;

    double DPS_MI_2m5A_CONST; 
    double DPS_MI_2m5A_VARMV;
    double DPS_MI_2m5A_VARCM;

    double DPS_MI_25mA_CONST;
    double DPS_MI_25mA_VARMV;
    double DPS_MI_25mA_VARCM;

    double DPS_MI_500mA_CONST;
    double DPS_MI_500mA_VARMV;
    double DPS_MI_500mA_VARCM;

    double DPS_MI_1A_CONST;
    double DPS_MI_1A_VARMV;
    double DPS_MI_1A_VARCM; 
    
    double PCL_SI_MIN_1A_CONST;  
    double PCL_SI_MIN_1A_VAR;  
    double PCL_SI_MIN_1A_VARCM; 

    double PCL_SI_MIN_200mA_CONST; 
    double PCL_SI_MIN_200mA_VAR;  
    double PCL_SI_MIN_200mA_VARCM; 

    double PCL_SI_PLUS_200mA_CONST; 
    double PCL_SI_PLUS_200mA_VAR;  
    double PCL_SI_PLUS_200mA_VARCM; 

    double PCL_MI_1A_CONST;   
    double PCL_MI_1A_VAR;  
    double PCL_MI_1A_VARCM; 

    double PCL_MI_200mA_CONST; 
    double PCL_MI_200mA_VAR;  
    double PCL_MI_200mA_VARCM; 
    
};

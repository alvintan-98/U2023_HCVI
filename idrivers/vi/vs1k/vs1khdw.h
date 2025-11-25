#pragma once
////////////////////////////////////////////////////////////////////////////////
// LTX-Credence 2012, Henry Benson
// VS1K driver hardware interface
////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////
#include "Sba/Sba.h"
#include "vs1kcommon.h"
#include "../apps/VI.h"

// Macros for use in driver and checker.  Class definition is below.

// Bulk supply programmed values
#define    VS1K_BULK_DEFAULT_V  1100
#define    VS1K_BULK_DEFAULT_I  200e-3

// Bulk supply full scale values    
#define    VS1K_BULK_FULL_SCALE_DAC  4095.0
#define    VS1K_BULK_FULL_SCALE_V  1400.0
#define    VS1K_BULK_FULL_SCALE_I  214.0e-3
#define    VS1K_CAL_ISINK_FULL_SCALE  40.0e-3
#define    VS1K_BULK_FULL_SCALE_ENERGY  100.0
#define    VS1K_BULK_DAC_TIMEOUT  1080e-9


// Channel DAC currents
#define    VS1K_CHDAC_DEFAULT_ISINK  0.6e-3
#define    VS1K_CHDAC_MEASUREI_ISINK  5.0e-3
#define    VS1K_CHDAC_TIMEOUT  5.0e-6

// Temperature sensor alarm limits, in degrees C
// Use the same limit for min and max, since we need to go below the low
// threshold to clear any alarm
#define    VS1K_TEMPERATURE_LIMIT_MAX  70.0
#define    VS1K_TEMPERATURE_LIMIT_MIN  VS1K_TEMPERATURE_LIMIT_MAX 

// Overrange constants, taken from Chris
#define    OVERRANGE_FV        (1.10)     //  10%
#define    OVERRANGE_MV        (1.05)     //   5%
#define    OVERRANGE_MI_20MA   (2.5/((18000.+1820.+182.+20.)*20e-6*5.))  // 1.2486265
#define    OVERRANGE_MI_2MA    (2.5/((1820.+182.+20.)*200e-6*5.))        // 1.2363996
#define    OVERRANGE_MI_200UA  (2.5/((182.+20.)*2e-3*5.))                // 1.2376238
#define    OVERRANGE_MI_20UA   (2.5/((20.)*20e-3*5.))                    // 1.25
#define    OVERRANGE_ISINK     (25./24.9)  // 0.4%

#define    ZERO_VOLTS_FV_DAC_CODE  0x8000
#define    ZERO_CURRENT_ISINK_DAC_CODE  0x7FFF
#define    CHANNEL_DAC_ISINK_RANGE  40.0e-3

// Relay settling time
#define    RELAY_SETTLE_TIME  2e-3

// Sample periods for measurements (in ns)
#define    VS1K_MV_SAMPLE_PERIOD  4980
#define    VS1K_MV_SAMPLE_DELAY (VS1K_MV_SAMPLE_PERIOD * 1.0e-9)
#define    VS1K_MV_SAMPLE_PERIOD_BITS  0x0A6
#define    VS1K_MI_SAMPLE_PERIOD  49980
#define    VS1K_MI_SAMPLE_DELAY (VS1K_MI_SAMPLE_PERIOD * 1.0e-9)
#define    VS1K_MI_SAMPLE_PERIOD_BITS  0x682

// Debug bits, see VS1K_HARDWARE::Debug()
// FROG These are now used by VIDIAG.Debug(), and should be turned into a VI
// enum instead of VS1K macros.  VIDIAG.Debug should then take the enum as the
// argument type.
// FROG also some of these are from the Cadence driver and are no longer used
#define    VS1K_DEBUG_VERBOSE  0x1                // Displays info at key points
#define    VS1K_DEBUG_REGISTERS  0x2              // Displays register reads/writes
#define    VS1K_DEBUG_METER_INTERNAL  0x4         // Allows internal meter connections
#define    VS1K_DEBUG_INTERNAL_TESTBED  0x8       // Running on internal testbed instead of real tester
#define    VS1K_DEBUG_SOURCE_OVERRANGE  0x10      // Allow out of range voltages, for testing
#define    VS1K_DEBUG_CAL_BYPASS_FV  0x20         // Bypass force voltage cal factors
#define    VS1K_DEBUG_CAL_BYPASS_FI  0x40         // Bypass force current cal factors
#define    VS1K_DEBUG_CAL_BYPASS_MV  0x80         // Bypass measure voltage cal factors
#define    VS1K_DEBUG_CAL_BYPASS_MI  0x100        // Bypass measure current cal factors
#define    VS1K_DEBUG_INTERCONNECT_CHECK  0x200   // Bypass measure current cal factors


//Guard status
#define    VS1K_GUARD_DRIVEN  1
#define    VS1K_GUARD_GROUNDED  2
#define    VS1K_GUARD_OPEN  3


//Register definitions

// Standardized Registers
#define    SYS0_BOARD_ID      	 0x000
#define    SYS1_FWREV_EE      	 0x001
#define    SYS4_BURST_CNT_H   	 0x004
#define    SYS5_BURST_CNT_L   	 0x005
#define    DEBUG_REG          	 0x007

// Bulk Power control registers
#define    BULK_POWER_ON     	 0x008
#define    BULK_CTRL_STS     	 0x009
#define    BULK_DAC_CTRL     	 0x00A

// Channel Control
#define    CH_MEAS_START     	 0x00B
#define    CH_MEAS_STOP      	 0x00C
#define    CH_DAC_DATA       	 0x00D
#define    CH_DAC_SELECT     	 0x00E
#define    CH_TEMP_I2C_BUSIF 	 0x00F
#define    CH_ICLMP_DIS      	 0x090
#define    CH_ICLMP_GAIN     	 0x091
#define    CH_MV_FILTER      	 0x100
#define    CH_REL_GUARDS     	 0x101
#define    CAL_BUS_REL_CTRL  	 0x102
#define    CH_LOW_DROOP      	 0x103
#define    CH_ENERGY_CSR     	 0x104
#define    CH_REL_FORCE_HI   	 0x105
#define    CH_REL_ALT_F      	 0x106
#define    CH_REL_CAL_HI_LO  	 0x107
#define    CH_REL_MEAS_HI_LO 	 0x108
#define    CH_REL_MEAS_FORCE 	 0x109
#define    CH_REL_MEAS_SHORT 	 0x10A
#define    MEASMEM_RD_CNT_RST	 0x10B
#define    CH_TEMP_FAULT_STS 	 0x10C
#define    CH_MV_OVER_UNDER  	 0x10D
#define    CH_MI_OVER_UNDER  	 0x10E
#define    ADDRESS_INTEGRITY 	 0x10F

// Per channel registers
#define    CHN_VMEAS_DATA    	 0x000  
#define    CHN_IMEAS_DATA    	 0x001  
#define    CHN_FV_RNG        	 0x002
#define    CHN_FV_GBW        	 0x003
#define    CHN_MV_RNG        	 0x004
#define    CHN_MV_INPUT_MUX  	 0x005
#define    CHN_MI_RNG        	 0x006
#define    CHN_MV_N_SMPL     	 0x100
#define    CHN_MI_N_SMPL     	 0x101
#define    CHN_MV_S_RATE 	 0x102
#define    CHN_MI_S_RATE    	 0x103
#define    CHN_RD_MV_REM_SMPL   0x104
#define    CHN_RD_MI_REM_SMPL   0x105
#define    CHN_MV_ACCM_H        0x106
#define    CHN_MV_ACCM_L        0x107
#define    CHN_MI_ACCM_H        0x108
#define    CHN_MI_ACCM_L        0x109


// Bits for debug register, 0x007
#define    TEMP_FAULT_DETECT        0x0004
#define    INTERLOCK_FAULT_DETECT   0x0002
#define    ENERGY_FAULT_DETECT      0x0001

// Bits for bulk power on, 0x008
#define    BULK_POWER_ON_ENABLE     0x0001

// Bits for bulk status, 0x009
#define    BOARD_TEMP_FAULT         0x8000
#define    BULK_OK                  0x0800
#define    CTRL_SAFETY              0x0400
#define    BULK_DAC_BUSY            0x0200
#define    CH_DAC_BUSY              0x0100
#define    DUT_SITE_ON              0x0080
#define    BULK_INTERLOCK           0x0040
#define    INTERLOCK_CBL2           0x0020
#define    INTERLOCK_CBL1           0x0010
#define    BULK_TEMP_FAULT_SET      0x0002
#define    BULK_SW_RESET            0x0001
#define    CSR_CABLE_INTERLOCKS     (INTERLOCK_CBL1 | INTERLOCK_CBL2)

// Bits for bulk DAC control, 0x00A 
// We only use the the addresses that program the input register, update DAC
// and output register all in one shot.
enum BULK_DAC_SELECT {
    BULK_DAC_VPROG =     0x8000,
    BULK_DAC_IPROG =     0x9000,
    BULK_DAC_CAL_ISINK = 0xA000,
    BULK_DAC_ENERGY =    0xB000
};

// Bits for channel DAC, 0x00E
#define    CH_DAC_PROG_FV           0x0000
#define    CH_DAC_PROG_ISINK        0x0008
#define    CH_DAC_READ              0x0020

// Bits for CH_ICLMP_DIS, 0x090
// Note: bit definitions are backwards from the original: a 1 will 
// enable, not disable.
#define    ICLMP_ENABLE            0x0001
#define    ICLMP_DISABLE           0x0000

// Bits for CH_ICLMP_GAIN, 0x091
#define    ICLMP_GAIN               0x0001

// CH_REL_GUARDS, 0x101
#define    GUARD2FORCE   0x0100  
#define    GUARD2GND     0x0001

// Bits for Cal Bus Control, 0x102 (CAL_BUS_REL_CTRL)
#define    CAL_SYSCALBUS_HI     0x0100  // REL_CAL_FS_HI, K7
#define    CAL_SYSCALBUS_LO     0x0080  // REL_CAL_FS_LO, K9
#define    CAL_DIV100_OUT       0x0040  // REL_DIV_100, K8
#define    CAL_HI_FS_OUT        0x0020  // REL_CAL_FS, K6
#define    CAL_HI_DIV100_IN     0x0010  // REL_DIV_1, K5
#define    CAL_HI_ISINK_EN      0x0008  // Cal ISink: 0 = 400uA range, 1 = 40mA range
// unused             0x0004
#define    CAL_HI_TO_ISINK      0x0002  // K2
#define    CAL_LO_TO_GND        0x0001  // K1
#define    CAL_OPEN             0x0000

// Bits for CH_LOW_DROOP, 0x103
#define    LOW_DROOP            0x0001

// Bits for CH_ENERGY_CSR, 0x104
#define    OVR_THRESH           0x0001
#define    NO_ENERGY            0x0100
#define    NO_ENERGY_CLEAR_ALL  0xFF00

// Bits for CH_REL_FORCE_HI, 0x105
#define    REL_FORCE_HI           0x0001  // Kx005

// Bits for CH_REL_ALT_F, 0x106
#define    REL_ALT_HF           0x0001  // Kx006

// Bits for Cal Relays for channels, 0x107 (CH_REL_CAL_HI_LO)
#define    REL_CAL_HI           0x0100  // Kx003
#define    REL_CAL_LO           0x0001  // Kx001
#define    REL_CAL_OPEN         0x0000

// Bits for CH_REL_MEAS_HI_LO, 0x108
#define    REL_MEAS_HI           0x0100  // Kx007
#define    REL_MEAS_LO           0x0001  // Kx008
#define    REL_MEAS_OPEN         0x0000

// Bits for CH_REL_MEAS_FORCE, 0x109
#define    REL_MEAS_FORCE_P           0x0001  // Kx004

// Bits for CH_REL_MEAS_SHORT, 0x10A
#define    REL_MEAS_SHORT           0x0001  // Kx002

// Bits for CH_MV_OVER_UNDER, 0x10D
#define    MV_OVER                  0x0100
#define    MV_UNDER                 0x0001

// Bits for CH_MI_OVER_UNDER, 0x10E
#define    MI_OVER                  0x0100
#define    MI_UNDER                 0x0001

// CHN_FV_RNG, 0x0N2
#define    VS1K_NUM_FV_RANGES  2
#define    FV_RNG_100V              0x0
#define    FV_RNG_1000V             0x1

// CHN_FV_GBW, 0x0N3
#define    FV_GBW_200HZ             0x3
#define    FV_GBW_400HZ             0x2
#define    FV_GBW_800HZ             0x1
#define    FV_GBW_1600HZ            0x0

// CHN_VM_RNG, 0x0N4
#define    VS1K_NUM_MV_RANGES  4
#define    VM_RNG_1000V  0x0
#define    VM_RNG_500V   0x1 
#define    VM_RNG_200V   0x2
#define    VM_RNG_100V   0x3

// CHN_MV_INPUT_MUX, 0x0N5
#define    VM_MUX_P_GND           0x0
#define    VM_MUX_P_DIRECT_2A     0x1
#define    VM_MUX_P_DIRECT_2      0x2
#define    VM_MUX_P_DIRECT        0x3
#define    VM_MUX_P_INTEGR_OUT    0x4
#define    VM_MUX_P_HI_FORCE_100  0x5
#define    VM_MUX_P_SENSE_M       0x6
#define    VM_MUX_P_SENSE_P       0x7
#define    VM_MUX_P_MASK          0x7 // mask off P bits

#define    VM_MUX_M_GND              0x0
#define    VM_MUX_M_4V               (0x1 << 3)
#define    VM_MUX_M_ENERGY_RESERVE   (0x2 << 3)
#define    VM_MUX_M_3V3              (0x3 << 3)
#define    VM_MUX_M_SENSE_P          (0x6 << 3)
#define    VM_MUX_M_SENSE_M          (0x7 << 3)
#define    VM_MUX_M_MASK             (0x7 << 3) // mask off M bits


// CHN_MI_RNG, 0x0N6
#define    VS1K_NUM_MI_RANGES  4
#define    MI_RNG_20MA   0x8
#define    MI_RNG_2MA    0x4
#define    MI_RNG_200UA  0x2
#define    MI_RNG_20UA   0x1


// Driver class:
class VS1K_HARDWARE
{
    public:

      VS1K_HARDWARE ();
      bool CheckBulk(const UINT slot);
      bool CheckBulkInterlock(const UINT slot);
      bool CheckCableInterlocks(const UINT slot);
      bool CheckTemperature(const UINT slot);
      void Connect(const UINT *slot_ary, const UINT *chan_ary, int count, UTL::VI_CONNECT_MODE mode);
      void Connect(const UINT slot, const UINT chanmask, UTL::VI_CONNECT_MODE mode);
      void Connect1(const UINT slot, const UINT chan, UTL::VI_CONNECT_MODE mode);
      void ConnectChanCalbus(const UINT slot, const UINT channel, bool connecthi, bool connectlo);
      void ConnectSysCalbus(const UINT slot, bool connecthi, bool connectlo);
      void ConnectMS(const UINT slot, const UINT chan, UTL::VI_CONNECT_MS_MODE mode);
      void ConnectVM(const UINT slot, const UINT channel, UTL::VI_MEASURE_TYPE meas_type);
      void ConnectVMInternal(const UINT slot, const UINT channel, UINT pbits, UINT mbits);
      void Debug(UINT modes, bool onoff);
      void Disconnect(const UINT slot, const UINT chanmask, UTL::VI_CONNECT_MODE connectmode, UTL::VI_GUARD_MODE guardmode);
      void Disconnect1(const UINT slot, const UINT chan, UTL::VI_CONNECT_MODE connectmode, UTL::VI_GUARD_MODE guardmode);
      void DisconnectChanCalbus(const UINT slot, const UINT channel);
      void DisconnectSysCalbus(const UINT slot);
      void DisconnectMS(const UINT slot, const UINT chan);
      bool DummyMeasure(const UINT* slot_ary, const UINT* chan_ary, int count, UTL::VI_MEASURE_TYPE meas_type);
      void ForceV (const UINT slot, const UINT channel, double vforce, double vrange);
      double GetActualBandwidth(double bandwidth);
      double GetActualFVRange(double vrange);
      double GetActualMVRange(double vrange);
      double GetActualMIRange(double irange);
      bool Initialize(const UINT slot);
      bool InitTemperatureSensors(const UINT slot, double tmin, double tmax);
      void MeasureBulk(const UINT slot, double& vprog, double& iprog, double& vmon, double& imon, double& ref);
      void PowerBulk(const UINT slot, bool onoff);
      bool PowerUpBulk(const UINT slot);
      UINT ReadChannelDACRaw(const UINT slot, const UINT chan, bool iSink);
      double ReadEnergyLevel(const UINT slot, const UINT channel);
      UINT ReadTemperatureAlarms(const UINT slot);
      UINT ReadMeasureCurrentAlarms(const UINT slot);
      UINT ReadMeasureVoltageAlarms(const UINT slot);
      double ReadMeasureAverage(const UINT slot, const UINT channel, UTL::VI_MEASURE_TYPE meas_type, int samples, double range);
      void ReadMeasureSamples(const UINT slot, const UINT channel, UTL::VI_MEASURE_TYPE meas_type, int num_samples, double range, double *dest);
      UINT ReadReg(const UINT slot, const UINT chan, UINT addr);
      UINT ReadRemainingSamples(const UINT slot, const UINT channel, UTL::VI_MEASURE_TYPE meas_type);
      double ReadTemperature(const UINT slot, const UINT channel);
      void ResetSlot(const UINT slot, bool program_isink, bool isink_on);
      bool SetAlarmTemperature(const UINT slot, const UINT channel, double low, double high);
      void SetBandwidth(const UINT slot, const UINT channel, double bandwidth);
      bool SetBulk(const UINT slot, double voltage, double ilimit);
      bool SetCalISink(const UINT slot, double isink, double range);
      void SetCompensation(const UINT slot, const UINT channel, UTL::VI_COMPENSATION_TYPE comp_type);
      void ClearOutOfEnergy(const UINT slot, const UINT channel);
      void ConnectRelMeasShort(const UINT slot, const UINT channel, bool connect);
      UINT ReadEnergyAlarms(const UINT slot);
      bool SetEnergyThreshold(const UINT slot, double threshold);
      void SetMeasureFilter(const UINT* slot_ary, const UINT* chan_ary, int count, UTL::VI_FILTER_TYPE filter);
      void SetMeasureFilter(const UINT slot, const UINT chan, UTL::VI_FILTER_TYPE filter);
      void SetMeasureI(const UINT* slot_ary, const UINT* chan_ary, int count, double range, int samples);
      void SetMeasureI(const UINT slot, const UINT channel, double range, int samples);
      void SetMeasureV(const UINT* slot_ary, const UINT* chan_ary, int count, double range, int samples);
      void SetMeasureV(const UINT slot, const UINT channel, double range, int samples);
      void SetMeasureVDelay(const UINT slot, const UINT channel, UINT delay);
      void StartMeasure(const UINT* slot_ary, const UINT* chan_ary, const UINT* sample_ary, int count, UTL::VI_MEASURE_TYPE meas_type);
      void StartMeasure1(const UINT slot, const UINT channel, const UINT samples, UTL::VI_MEASURE_TYPE meas_type);
      bool TimeoutWait(const UINT slot, const UINT chan, UINT reg, UINT bitmask, UINT expect, double timeout );
      bool WaitForEnergy(const UINT slot, const UINT channel, double timeout);
      bool WaitForMeasureDone(const UINT* slot_ary, const UINT* chan_ary, int count, UTL::VI_MEASURE_TYPE meas_type, double timeout);
      bool WaitForMeasureDone(const UINT slot, const UINT chanmask, UTL::VI_MEASURE_TYPE meas_type, double timeout);
      bool WaitForMeasureDone1(const UINT slot, const UINT chan, UTL::VI_MEASURE_TYPE meas_type, double timeout);
      bool WriteBulkDAC (const UINT slot, BULK_DAC_SELECT select, double value);
      bool WriteChannelDACRaw(const UINT slot, const UINT chan, bool iSink, UINT dacdata);
      bool WriteChannelDAC(const UINT slot, const UINT chan, bool iSink, double value, double vrange);
      void WriteReg(const UINT slot, const UINT chan, UINT addr, UINT data);


};

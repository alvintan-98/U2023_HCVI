/********************************************
 *  Copyright (C) LTX Corporation 2007
 *               ALL RIGHTS RESERVED
 *
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/
#ifndef RFNH_IO_H
#define RFNH_IO_H
#include <string>
#include "nh_log.h"
#include <UnisonDiag.h>

#define RFNH_FPGA_CLK_WAIT_VALUE 32768
#define UNDEFINED_NH_REG 0xffff
#define NH_CPIN_REG_ADDR(page,funct) (((page&0x1f)<<8) + ((funct&0xfc)))

typedef enum
  {
    NH_STS_OK,
    NH_STS_ERROR,
  }NH_IO_STATUS;

//******************
//FPGA Register map
//****************************/
typedef enum {         
  //DMA Control
  FPGA_ATE_DMA_SADDR        = 0x200,
  FPGA_ATE_DMA_LEN          = 0x204,

  FPGA_DMA_CTRL             = 0x104, //For old version FPGA
  FPGA_AWG_DMA_CTRL         = 0x104,     
  FPGA_DIG_DMA_CTRL         = 0x108,

  AWG_DMA_HYDRANT_REG       = 0x208,
  DIG_DMA_HYDRANT_REG       = 0x20C,

  AWG_WAVEFORM_SADDR        = 0x300,
  AWG_WAVEFORM_LEN          = 0x304,
  AWG_WAVEFORM_LOOP_CNT     = 0x308, 

  DIG_WAVEFORM_SADDR        = 0x400,
  DIG_WAVEFORM_LEN          = 0x404,
  DIG_WAVEFORM_AVERAGES     = 0x408,
  
  //Status
  FPGA_VERSION              = 0x500,
  FPGA_TEST                 = 0x504,
  FPGA_STATUS               = 0x508,
  FPGA_DIAG                 = 0x50C,
  FPGA_SOFT_RESET           = 0x510,
  FPGA_STATUS_FAN           = 0x514,
  FPGA_STATUS_PEX           = 0x518,
  FPGA_STATUS_AD9558        = 0x51C,
  FPGA_STATUS_MAX           = 0x520,
  FPGA_TEMP                 = 0x524,
  FPGA_LCRF_CTRL            = 0x52C,

  //AWG Registers
  FPGA_AWG_CNTL             = 0x600,

  FPGA_DAC0_CLOCK_DELAY     = 0x604,
  FPGA_DAC0_DATA_DELAY      = 0x608,
  FPGA_DAC1_CLOCK_DELAY     = 0x60C,
  FPGA_DAC1_DATA_DELAY      = 0x610,

  FPGA_DAC0_I_GAIN          = 0x614,
  FPGA_DAC0_Q_GAIN          = 0x618,
  FPGA_DAC1_I_GAIN          = 0x61C,
  FPGA_DAC2_I_GAIN          = 0x620,

  FPGA_DAC0_I_STOPCODE      = 0x660,
  FPGA_DAC0_Q_STOPCODE      = 0x664,
  FPGA_DAC1_I_STOPCODE      = 0x668,
  FPGA_DAC1_Q_STOPCODE      = 0x66C,
  
  FPGA_DAC_MDS_PULSE_WIDTH  = 0x624,
  FPGA_DAC_MDS_PULSE_PERIOD = 0x628,
  FPGA_DAC_SYN              = 0x62C, 

  FPGA_AWG_TRIG_SEL         = 0x630,
  FPGA_AWG_TRIG_CPU_ENABLE  = 0x634,
  FPGA_AWG_DUT_TRIG_POLARITY = 0x638,

  //AWG SPI Interface
  FPGA_DAC0_SPI_DIN         = 0x700,
  FPGA_DAC0_SPI_DOUT        = 0x704,
  FPGA_DAC1_SPI_DIN         = 0x708,
  FPGA_DAC1_SPI_DOUT        = 0x70C,

  //AWG DDS SPI Interface
  FPGA_DAC0_DDS_DIN         = 0x710,
  FPGA_DAC0_DDS_DOUT        = 0x714,

  //AWG ADC SPI Interface  
  FPGA_DAC_ADC_SPI_DIN      = 0x718,
  FPGA_DAC_ADC_SPI_DOUT0    = 0x71C,
  FPGA_DAC_ADC_SPI_DOUT1    = 0x720,

  //AWG MARKER Interface
  FPGA_AWG_MARKER1_1        = 0x63c,
  FPGA_AWG_MARKER1_2        = 0x640,
  FPGA_AWG_MARKER1_3        = 0x644,
  FPGA_AWG_MARKER1_4        = 0x648,
  FPGA_AWG_MARKER2_1        = 0x64c,
  FPGA_AWG_MARKER2_2        = 0x650,
  FPGA_AWG_MARKER2_3        = 0x654,
  FPGA_AWG_MARKER2_4        = 0x658,
  FPGA_AWG_MARKER_CNTL      = 0x65c,
  
  //DIG Registers
  FPGA_ADC_SYNC             = 0x800,
  FPGA_ADC_DDS_DIN_HI       = 0x804,
  FPGA_ADC_DDS_DIN_LO       = 0x808,
  FPGA_ADC_MODE_SEL         = 0x80C,
  FPGA_ADC_RATE_SEL         = 0x810,

  FPGA_ADC_SAT_CNT_I0       = 0x814,
  FPGA_ADC_SAT_CNT_Q0       = 0x818,
  FPGA_ADC_SAT_CNT_I1       = 0x81C,
  FPGA_ADC_SAT_CNT_Q1       = 0x820,
  FPGA_ADC_SAT_CNT_I2       = 0x824,
  FPGA_ADC_SAT_CNT_Q2       = 0x828,
  FPGA_ADC_SAT_CNT_I3       = 0x82C,
  FPGA_ADC_SAT_CNT_Q3       = 0x830,
  FPGA_ADC_SAT_CNT_I4       = 0x834,
  FPGA_ADC_SAT_CNT_Q4       = 0x838,
  FPGA_ADC_SAT_CNT_I5       = 0x83C,
  FPGA_ADC_SAT_CNT_Q5       = 0x840,
  FPGA_ADC_SAT_CNT_I6       = 0x844,
  FPGA_ADC_SAT_CNT_Q6       = 0x848,
  FPGA_ADC_SAT_CNT_I7       = 0x84C,
  FPGA_ADC_SAT_CNT_Q7       = 0x850,

  FPGA_ADC_TRIG_OFFSET_NEG  = 0x854,
  FPGA_ADC_TRIG_OFFSET_POS  = 0x858,

// These are obsolete in FPGA v3 //
// replacement functionality starts at 0x898
  FPGA_ADC_RSSI_THRESHOLD_0 = 0x85C,
  FPGA_ADC_RSSI_THRESHOLD_1 = 0x860,
  FPGA_ADC_RSSI_THRESHOLD_2 = 0x864,
  FPGA_ADC_RSSI_THRESHOLD_3 = 0x868,

  FPGA_ADC_RSSI_CYCLE_0     = 0x86C,
  FPGA_ADC_RSSI_CYCLE_1     = 0x870,
  FPGA_ADC_RSSI_CYCLE_2     = 0x874,
  FPGA_ADC_RSSI_CYCLE_3     = 0x878,
//////////////////////////////////////
  FPGA_ADC_TRIG_SEL         = 0x87C, //  -------------------      xx=0 use ch 0 trigger
                                     // |CH3 |CH2 |CH1 |CH0 |       =1 use ch 1 trigger
                                     // |xxyy|xxyy|xxyy|xxyy|       =2 use ch 2 trigger
                                     //  -------------------        =3 use ch 3 trigger
                                     //
                                     //                           yy=0 CPU trigger
                                     //                              1 DUT trigger
                                     //                              2 RSSI trigger
  FPGA_ADC_TRIG_CPU_ENABLE  = 0x880, //Turn on bit to enable cpu trigger on that channel
  FPGA_ADC_DUT_TRIG_POLARITY= 0x884, // 0=falling, 1=rising
  FPGA_ADC_TRIG_DLY_0       = 0x888,
  FPGA_ADC_TRIG_DLY_1       = 0x88C,
  FPGA_ADC_TRIG_DLY_2       = 0x890,
  FPGA_ADC_TRIG_DLY_3       = 0x894,

  FPGA_ADC_RSSI_EDGE        = 0x898,    //4 bit register for chan 3-0, 0=falling, 1=rising

  //RSSI Chan 0 Envelope Trigger registers
  FPGA_ADC_RSSI_WIN1_LEN_0   = 0x89C,
  FPGA_ADC_RSSI_THRESHOLD1_0 = 0x8A0,
  FPGA_ADC_RSSI_WIN2_LEN_0   = 0x8A4,
  FPGA_ADC_RSSI_THRESHOLD2_0 = 0x8A8,
  
  FPGA_ADC_TRIG_DLY_RESET    = 0x8AC, //Bit 0 = reset. Turn on then off

  //RSSI Chan 1 Envelope Trigger registers
  FPGA_ADC_RSSI_WIN1_LEN_1   = 0x8B0,
  FPGA_ADC_RSSI_THRESHOLD1_1 = 0x8B4,
  FPGA_ADC_RSSI_WIN2_LEN_1   = 0x8B8,
  FPGA_ADC_RSSI_THRESHOLD2_1 = 0x8BC,
  
  //RSSI Chan 2 Envelope Trigger registers
  FPGA_ADC_RSSI_WIN1_LEN_2   = 0x8C0,
  FPGA_ADC_RSSI_THRESHOLD1_2 = 0x8C4,
  FPGA_ADC_RSSI_WIN2_LEN_2   = 0x8C8,
  FPGA_ADC_RSSI_THRESHOLD2_2 = 0x8CC,
  
  //RSSI Chan 3 Envelope Trigger registers
  FPGA_ADC_RSSI_WIN1_LEN_3   = 0x8D0,
  FPGA_ADC_RSSI_THRESHOLD1_3 = 0x8D4,
  FPGA_ADC_RSSI_WIN2_LEN_3   = 0x8D8,
  FPGA_ADC_RSSI_THRESHOLD2_3 = 0x8DC,

  //Set DIG lo/hi precision mode
  FPGA_ADC_PRECISION         = 0x8e0,
  FPGA_ADC_FIFO_RESET        = 0x8e4,

  //SRC CPLD INTERFACE
  FPGA_SRC_CLK_WAIT_REG     = 0x900,
  FPGA_SRC_DIN              = 0x904,
  FPGA_SRC_DOUT             = 0x908,
  
  //MEAS CPLD INTERFACE
  FPGA_MEAS_CLK_WAIT_REG    = 0xA00,
  FPGA_MEAS_DIN             = 0xA04, 
  FPGA_MEAS_DOUT            = 0xA08,
  
  //SYNTH CPLD INTERFACE
  FPGA_SYNTH_CLK_WAIT_REG   = 0xB00,
  FPGA_SYNTH_DIN            = 0xB04, 
  FPGA_SYNTH_DOUT           = 0xB08,
  
  //DIG CPLD INTERFACE
  FPGA_DIG_CLK_WAIT_REG     = 0xC00,
  FPGA_DIG_DIN              = 0xC04,
  FPGA_DIG_DOUT             = 0xC08,

  //CPE CPLD INTERFACE
  FPGA_CPE_DIN              = 0xD04,
  FPGA_CPE_DOUT             = 0xD08,
  FPGA_CPE_CTRL             = 0xD10,
  FPGA_CPE_CLK_EN           = 0xD18,
  FPGA_CPE_CPLD_ON          = 0xD1C
}FPGA_REGISTER;

//ENUM for FPGA_DMA_CTL register
typedef enum {
  DMA_ENGINE_RESET            =0x1,
  AWG_DMA_RESET               =0x1,
  DIG_DMA_RESET               =0x1000,

  WRITE_AWG_MEM               =0x4,  //(C1 MEM)
  WRITE_DIG_MEM               =0x2,  //(C0 MEM)
  READ_AWG_MEM                =0x10, //(C1 MEM
  READ_DIG_MEM                =0x8, 

  START_AWG_SINGLE            =0x20,
  START_AWG_CONT_LOOP         =0x40,
  DIG_SAMPLE_TRANSPARENT      =0x80,
  DIG_DMA_IQ_DEMODULATION     =0x100,
  DIG_DMA_SAMPLE_ACCUMULATION =0x200,
  DIG_DMA_IQ_DEMODE_AND_ACCUM =0x400,
  START_AWG_LOOP_N            =0x800 //Cycle count is in AWG_WAVEFORM_LOOP_CNT register
}FPGA_DMA_CTL;
  
//ENUM for FPGA_STATUS Register
typedef enum
  {
    DIG_ATE_DMA_DONE        = 0x80,
    AWG_ATE_DMA_DONE        = 0x100,

    DIG_DOWN_FIFO_EMPTY     = 0x200,
    DIG_DOWN_FIFO_FULL      = 0x800000,
    DIG_UP_FIFO_EMPTY       = 0x400,

    AWG_DOWN_FIFO_EMPTY     = 0x800,
    AWG_DOWN_FIFO_FULL      = 0x1000000,
    AWG_UP_FIFO_EMPTY       = 0x1000,

    DIG_WAVEFORM_COMPLETE   = 0x10000,
    AWG_WAVEFORM_COMPLETE   = 0x8000,

    DIG_OVER_RANGE_CH1      = 0x2000,
    DIG_OVER_RANGE_CH2      = 0x4000,
    DIG_OVER_RANGE_CH3      = 0x200000,
    DIG_OVER_RANGE_CH4      = 0x400000
  }FPGA_STATUS_BITS;

typedef enum {
  AWG_MEM,
  DIG_MEM
}DMA_MEM_SELECT;
      
typedef enum {
NH_UNIT_INFO,
NH_BASEBOARD_INFO,
AWG_MODULE_INFO,
LED_MODULE_INFO,
CLOCK_MODULE_INFO,
SRC_MODULE_INFO,
DIG_MODULE_INFO,
RECV_MODULE_INFO,
SYNTH_MODULE_INFO,
COMM_MODULE_INFO,
CPE_MODULE1_INFO,
CPE_MODULE2_INFO,
CPE_MODULE3_INFO,
CPE_MODULE4_INFO,
}MODULE_INFO;

typedef enum {
NH_BASEBOARD_TEMP,
SRC_MODULE_TEMP,
SYNTH_MODULE_TEMP,
COMM_MODULE_TEMP,
}NH_MODULE_TEMPERATURE;

typedef struct{
  unsigned CPIxRegAddr;
  unsigned CPInRegAddr;
  std::string regName;
}IORegisterMap;

int GetNHBrickSlot(unsigned brick);

inline unsigned PORT_TO_CHAN(unsigned portNum){return portNum < 5 ? portNum : portNum < 9 ? portNum - 4 : 0;}
inline unsigned PORT_TO_BRICK(unsigned portNum){return portNum < 5 ? 1 : portNum < 9 ? 2 : 0; }
inline unsigned SLOT_TO_BRICK(unsigned slot){ return slot == GetNHBrickSlot(1) ? 1 : slot == GetNHBrickSlot(2) ? 2 : 0;}
inline bool IS_VALID_BRICK(unsigned brick){return brick == 1 ? true : brick == 2 ? true : false;}

void WriteFPGARegister(unsigned int slot,const unsigned  address, const unsigned  value);


void WriteFPGARegister(unsigned int slot, FPGA_REGISTER addr,  const unsigned  value, bool delay=false);

NH_IO_STATUS writeDMA(unsigned slot, DMA_MEM_SELECT mem, unsigned FPGAaddr, unsigned numWds, unsigned *data);
void WriteNHRegister(unsigned slot, unsigned addr, unsigned value,bool delay=false);

unsigned ReadFPGARegister(unsigned int slot, const unsigned  address, const unsigned  sim_value);
unsigned ReadFPGARegister(unsigned int slot, FPGA_REGISTER reg, const unsigned  sim_value);
unsigned ReadNHRegister(unsigned slot, unsigned addr, unsigned sim_data);

NH_IO_STATUS readDMA(unsigned slot, DMA_MEM_SELECT mem, unsigned FPGAaddr, unsigned numWds, unsigned *data);
void ReadNighthawkTemperature(unsigned slot, double& INLET, double& OUTLET, double& u10Temp, double& u13Temp);
std::string ReadNighthawkCpinVer(unsigned slot);
unsigned ReadNighthawkCalStorageSize(unsigned slot);
std::string ReadNighthawkBoardInfo(unsigned slot, std::string& partNum, std::string& serial, std::string& rev, unsigned module=NH_UNIT_INFO);
std::string WriteNighthawkBoardInfo(unsigned slot, std::string& partNum, std::string& serial, std::string& rev, unsigned module);
unsigned ReadNighthawkPwrMonStat(unsigned slot,  double* results);
bool ReadNighthawkCalfactorsFromFlash(unsigned slot, std::string filename );
bool WriteNighthawkCalfactorsToFlash(unsigned slot, std::string filename );
bool ClearNighthawkCalfactorsFromFlash(unsigned slot );


void SetNHBrickSlot(unsigned brick, unsigned slot);
int GetNHBrickSlot(unsigned brick);
void SetFPGAMode(unsigned slot);
bool fileExist(const std::string &fileName);


void nanoWait(unsigned nsec);
void usecWait(unsigned usec);
void msecWait(unsigned msec);
void NHIODelay(bool enb);
void NHIODelayTime(unsigned time);
unsigned GetBrickNum(unsigned slot);


#endif

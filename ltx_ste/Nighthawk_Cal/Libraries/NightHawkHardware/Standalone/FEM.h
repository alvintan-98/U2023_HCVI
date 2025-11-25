
#ifndef _MSR_SIMPLE_H_
#define _MSR_SIMPLE_H_

//#include "Unison.h"
//#include "peekPoke.h"
//#include "ppCmds.h"
//#include "AWG.h"
//#include "InterfaceSwitcher.h"

#include "NightHawkControl.h"

 

#define MSR_CLK_WAIT_VAL_ADDR 0xA00
#define MSR_DIN_ADDR 0xA04
#define MSR_DOUT_ADDR 0xA08

 


//  -- NIGHTHAWK Measure Register Map
#define    MSR_SRC_DSA           1
#define     MSR_RX_DSA            2
#define     MSR_IF_DSA            3

#define     MSR_DSA_REG           0x05
#define     MSR_DSA_REG_FNL       0x06
#define     MSR_DSA_DATREG_FNL    0x05

#define     MSR_SRC_DSA_1_WE      0x100
#define    MSR_DSA_1_WE          0x400
#define     MSR_IF_DSA_1_WE       0x200
#define    MSR_SRC_DSA_2_WE      0x800
#define     MSR_DSA_2_WE          0x2000
#define    MSR_IF_DSA_2_WE       0x1000

#define     MSR_IF_DSA_1_WE_FNL   0x1
#define     MSR_SRC_DSA_1_WE_FNL   0x2
#define    MSR_DSA_1_WE_FNL      0x4
#define    MSR_IF_DSA_2_WE_FNL   0x8
#define    MSR_SRC_DSA_2_WE_FNL   0x10
#define     MSR_DSA_2_WE_FNL      0x20
#define     MSR_IF_DSA_3_WE_FNL   0x40
#define     MSR_SRC_DSA_3_WE_FNL   0x80
#define    MSR_DSA_3_WE_FNL      0x100
#define     MSR_IF_DSA_4_WE_FNL   0x200
#define     MSR_SRC_DSA_4_WE_FNL   0x400
#define    MSR_DSA_4_WE_FNL      0x800

//#define     MSR_FE_SOURCE         1
//#define     MSR_FE_MEASURE        MSR_FE_SOURCE + 1
//#define     MSR_FE_LPBK            MSR_FE_MEASURE + 1
//#define     MSR_FE_ISOLATION       MSR_FE_LPBK + 1

#define     MSR_FE_PATH_REG        0x10

#define    MSR_FE_P1_WE           0x80
#define     MSR_SW_LPBK_1_BIT      0x40
#define     MSR_SW_TR_1_BIT        0x20
#define     MSR_SW_RX_1_BIT        0x10

#define     MSR_FE_P2_WE           0x8
#define     MSR_SW_LPBK_2_BIT      0x4
#define     MSR_SW_TR_2_BIT        0x2
#define    MSR_SW_RX_2_BIT        0x1

#define     MSR_LNA_PATH_REG       0x12

#define     MSR_LNA1_1_WE          0xFFFF8000
#define     MSR_LNA1_1_BIT1        0x1000
#define     MSR_LNA1_1_BIT2        0x2000

#define    MSR_LNA1_2_WE          0x80  //-- bit 7
#define    MSR_LNA1_2_BIT1        0x10  //-- bit 4
#define     MSR_LNA1_2_BIT2        0x20  //-- bit 5

#define     MSR_FLTR_PATH_REG      0x15

#define     MSR_FLTR_1_1WE         0x2000
#define     MSR_FLTR_1_BIT1        0x1000
#define     MSR_FLTR_1_BIT2        0x800
#define     MSR_FLTR_1_2WE         0x80
#define     MSR_FLTR_1_BIT3        0x20
#define    MSR_FLTR_1_BIT4        0x10

#define     MSR_FLTR_2_1WE         0x400
#define     MSR_FLTR_2_BIT1        0x200
#define     MSR_FLTR_2_BIT2        0x100
#define     MSR_FLTR_2_2WE         0x8
#define     MSR_FLTR_2_BIT3        0x2
#define     MSR_FLTR_2_BIT4        0x1

#define     MSR_LNA2_1_WE          0x800
#define    MSR_LNA2_1_BIT1        0x100
#define     MSR_LNA2_1_BIT2        0x200

#define    MSR_LNA2_2_WE          0x8
#define    MSR_LNA2_2_BIT1        0x2
#define    MSR_LNA2_2_BIT2        0x1

#define     MSR_PATH_1_REG_FNL     0x11
#define     MSR_PATH_2_REG_FNL     0x12
#define     MSR_PATH_3_REG_FNL     0x13
#define     MSR_PATH_4_REG_FNL     0x14

#define     MSR_FE_WE_FNL          0x2A

#define     MSR_SW_LPBK_BIT_FNL    0x1
#define     MSR_SW_TR_BIT_FNL      0x10
#define     MSR_SW_RX_BIT_FNL      0x4

#define    MSR_LNA1_WE_FNL        0x80
#define    MSR_LNA1_BIT1_FNL      0x40
#define    MSR_LNA2_WE_FNL        0x2000
#define    MSR_LNA2_BIT1_FNL      0x1000

#define     MSR_FLTR_WE_FNL        0xA00
#define    MSR_FLTR_BIT1_FNL      0x100
#define    MSR_FLTR_BIT2_FNL      0x400

#define    MSR_LNA_BYPASS         1
#define    MSR_LNA_ON             0
#define    MSR_LNA_ISOLATION      2

#define    MSR_FLTR_1p6GHz        1
#define    MSR_FLTR_3p1GHz        2
#define    MSR_FLTR_BYPASS        0
#define    MSR_NUM_FILTERS        3

#define    MSR_IF_FLTR_WE_FNL     0x8000
#define    MSR_IF_FLTR_BIT_FNL    0x4000
#define    MSR_IF_FLTR_65MHz      1
#define    MSR_IF_FLTR_200MHz     2

#define     MSR_LNA_POWER_REG      0x08
#define    MSR_LNA_ENABLE         1
#define     MSR_LNA_DISABLE        0
#define     MSR_LNA1_PWR_WE        0x2
#define     MSR_LNA1_PWR_BIT       0x1
#define     MSR_LNA_IF_PWR_WE      0x80
#define     MSR_LNA_IF_PWR_BIT     0x40

#define     MSR_LNA_POWER_REG_FNL   0x10
#define     MSR_LNA_PWR_WE_FNL      0xA80
#define     MSR_RF_LNA_PWR_BIT_FNL  0x400
#define     MSR_IF_LNA_PWR_BIT_FNL  0x100
#define     MSR_LGDET_PWR_BIT_FNL   0x40


enum NhPort {NH_P1 = 0x11, NH_P2 = 0x12 , NH_P3 = 0x13, NH_P4 = 0x14};
enum MsrFilter {MSR_FILTER_1P6, MSR_FILTER_3P1, MSR_FILTER_BYPASS};
enum MsrDsa {MSR_DSA_SRC, MSR_DSA_RX, MSR_DSA_IF};
enum MsrFeMode {MSR_FE_SOURCE=0x3B, MSR_FE_MEASURE=0x2F, MSR_FE_LPBK=0x3A, MSR_FE_ISOLATION=0x2A};
enum MsrPath {BYPASS, PATH_ON, ISOLATION};
enum MsrIfFilter {MSR_IF_FILTER_65MHz, MSR_IF_FILTER_200MHz};
enum MsrAdcConnection {MSR_RMS1=0x0, MSR_RMS2, MSR_RMS3, MSR_RMS4, MSR_TEMP1, MSR_TEMP2, MSR_TEMP3, MSR_7V_1=0x07, MSR_7V_2=0x27, MSR_7V_3=0x47, MSR_7V_4=0x67, MSR_5V_1=0x17, MSR_5V_2=0x37, MSR_5V_3=0x57, MSR_5V_4=0x77};
enum MsrTempSensor {MSR_TSENSE1 = 0x4, MSR_TSENSE2=0x5, MSR_TSENSE3=0x6};


class NhMsr  //: public NhAwg
{
public:
    NhMsr();
    ~NhMsr();

    void Initialize();
    void EnableControl(bool lnaenable);

    void SetFeMode(NhPort port, MsrFeMode mode);

    void SetDsa(NhPort port, MsrDsa dsa, float value);
    void SetPath(NhPort port, MsrPath path1, MsrFilter filter_path, MsrPath path2, MsrIfFilter if_filter);
    double ReadPowerDetector(NhPort port, unsigned averages);
    double  ReadAdcVoltage(MsrAdcConnection connection, unsigned averages);
    double ReadTemperature(MsrTempSensor sensor);

    NhPort IndexToPort(unsigned portnumber);
    NhPort ZeroBasedIndexToPort(unsigned portnumber);
    unsigned PortToNum(NhPort port){return(port&0x0F);};

    unsigned long ReadMsr(unsigned addr );
    void WriteMsr(unsigned addr, unsigned data);



};
extern NhMsr NHMSR;


#endif

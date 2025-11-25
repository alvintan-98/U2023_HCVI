//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCDCCalCommon.h $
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
// Description: This file describe stuff common for variete DPIN128 DC calibration procedures
//             
//
// 01/02/04 EG: Created
//

//##ModelId=4064B945009F
#ifndef __DCSCDCALCOMMON_H__
#define __DCSCDCALCOMMON_H__

#include <string>
#include "DPIN96CardImp.h"


// ======= The following macros were created for easier work with channels selection in SMC (Andranik) =============
#define BEGIN_FOR_EACH_DPIN96_CHAN   { int __idChnl = 0, __cnt = -1, __nChannels = m_DCInterface->GetNumberOfSelectedChannels(); \
      if(__nChannels > 0) __idChnl = m_DCInterface->GetFirstSelectedChannelID();         \
      while(__idChnl >= 0   &&   __idChnl < 96) { __cnt++; 

#define END_FOR_EACH_DPIN96_CHAN  if(__nChannels > 0) __idChnl = m_DCInterface->GetNextSelectedChannelID(__idChnl); \
       else __idChnl++; } }

#define BEGIN_FOR_EACH_DPIN96_GRP_CHAN  { int __idChnl = 0, __cnt = -1, __nChannels = m_DCInterface->GetNumberOfSelectedChannels(); \
      if(__nChannels > 0) __idChnl = m_DCInterface->GetFirstSelectedChannelID();         \
      while(__idChnl >= 0   &&   __idChnl < end_ch  &&  __idChnl < 96) {           \
      if(__idChnl >= base_ch)  {  __cnt++;

#define END_FOR_EACH_DPIN96_GRP_CHAN  } if(__nChannels > 0) __idChnl = m_DCInterface->GetNextSelectedChannelID(__idChnl); \
       else __idChnl++; } }

#define CURRENT_DPIN96_CHAN  __idChnl
#define NMB_OF_PROCESSED_CHANNELS  __cnt
#define NMB_OF_SELECTED_DPIN96_CHNLS  (__nChannels > 0  ?  __nChannels  :  96)

#define GET_NMB_OF_SELECTED_DPIN96_GRP_CHNLS(X)  { X = 0; int n = m_DCInterface->GetFirstSelectedChannelID();           \
                                                   if(n < 0)  X = end_ch - base_ch; else                                \
                                                   while(n >= 0   &&  n < end_ch  &&  n < 96) { if(n >= base_ch) X++;   \
                                                                n = m_DCInterface->GetNextSelectedChannelID(n);  } }

// =================================================================================================================
                                
#define FOR_EACH_CH     for(ch=0;   \
      static_cast<unsigned int>(ch) < static_cast<unsigned int>(num_ch);   \
      ch++)
#define FOR_EACH_GRP_CH for(ch=base_ch;  \
      static_cast<unsigned int>(ch) < static_cast<unsigned int>(end_ch);   \
      ch++)
#define FOR_EACH_NEXT_GRP_CH for(ch=n_base_ch;  \
      static_cast<unsigned int>(ch) < static_cast<unsigned int>(n_end_ch);   \
      ch++)

#define FOR_EACH_SEL_CH     for(ch= \
      selChnls ? m_DCInterface->GetFirstSelectedChannelID() : 0 ; \
      selChnls ? (ch != -1) : static_cast<unsigned int>(ch) < static_cast<unsigned int>(num_ch); \
      selChnls ? (ch = m_DCInterface->GetNextSelectedChannelID(ch)) : ch++ )  

#define FOR_EACH_GRP_SEL_CH     ch= selChnls ? m_DCInterface->GetFirstSelectedChannelID():base_ch; \
      while( ch< base_ch && ch != -1) \
      { \
      	ch = m_DCInterface->GetNextSelectedChannelID(ch); \
      } \
      for( ; \
        ch >= 0  &&  static_cast<unsigned int>(ch) < static_cast<unsigned int>(end_ch);   \
      selChnls ? (ch = m_DCInterface->GetNextSelectedChannelID(ch)) : ch++ )

#define FOR_EACH_NEXT_GRP_SEL_CH     ch= selChnls ? m_DCInterface->GetFirstSelectedChannelID():n_base_ch; \
      while( ch< n_base_ch && ch != -1) \
      { \
      	ch = m_DCInterface->GetNextSelectedChannelID(ch); \
      } \
      for( ; \
        ch >= 0  &&  static_cast<unsigned int>(ch) < static_cast<unsigned int>(n_end_ch);   \
      selChnls ? (ch = m_DCInterface->GetNextSelectedChannelID(ch)) : ch++ )


#define GAIN_COR_MIN    0.875
#define GAIN_COR_MAX    1.125
                                                 
#define BS_dV           (0.6)       /* delta Voltage [V] for Binary Search */
#define BS_LSB          (150e-6)    /* LSB [V] for Binary Serach */

#define REAL_TIME_EXT_DMM           { EXT_DMM_CNT++;usleep(TIME_EXT_DMM*1e6);}
#define REAL_TIME_ADC               { ADC_CNT++;}
#define REAL_TIME_RES               { RES_CNT++;}

#define setIRange(ch, range)   setPPmuIHighLimit(ch, IR_range[range], IR_range[range])

/*-----------------------------------------------------------------------*/

extern int test_chart2();
extern int  NUM_ADC_SAMPLES;


/*-----------------------------------------------------------------------*/
//##ModelId=409051560074
template <class T>
class TAdcMeasVolt   // Functor
{
public:
   //##ModelId=4090515801AE
    double operator() (const T * dpin, const unsigned NUM_MEAS=NUM_ADC_SAMPLES) const;
   //##ModelId=4090515801B9
    double getMin() { return _min; }
   //##ModelId=4090515801C2
    double getMax() { return _max; }
private:
    double _min, _max;
};

class CSCDCCalCommon  {
public:
   static csc::UINT16 getNumCh(void);

};

// The following macroses create 'fake' public member functions for any class which have 
// a pointer (dpin) to the 'board under calibration' (this is true for all calibration classes)
// They have to be used only in a class context (and exactly this is the case for all cal routines)
//##ModelId=4011B7EB03BE


#define adcToMon(connect)       dpin->setADCRelays(connect, monitor_to_adcin)
#define adcToVref(connect)      dpin->setADCRelays(connect, dac_to_adcin)
#define adcToCalBusLow(connect) dpin->setADCRelays(connect, cal_fl_to_adcin)
#define adcToCalBusHigh(connect) dpin->setADCRelays(connect, cal_fh_to_adcin)
#define adcToCalBusSLow(connect) dpin->setADCRelays(connect, cal_sl_to_adcin)
#define adcToCalBusSHigh(connect) dpin->setADCRelays(connect, cal_sh_to_adcin)
#define adcDisconnect()         dpin->setADCRelays(false, 0xFFFFFF)
#define adcMeasVolt()           dpin->cd_adcMeasVolt(NUM_ADC_SAMPLES)
#define adcMeasVolt_ch()        (dpin->cd_adcMeasVolt(NUM_ADC_SAMPLES)-DUT_GND[ch]-0.006)
#define adcMeasVoltSamples(x)   dpin->cd_adcMeasVolt((x))

enum TBSWhatNext {LOOK_UP, LOOK_DOWN, DONE };
//##ModelId=4011B7EB0328
enum DMM_DIGITS { DMM_4DIGITS=4, DMM_5DIGITS=5, DMM_6DIGITS=6 };

//##ModelId=4011B7EB03E6
typedef struct TDCLvlParam {
//    TP1  CP1     TP0     CP2  TP2
//     |____|_______|_______|____|
//     0%  20%     50%     80%  100%
   double CP1, CP2, TP0, TP1, TP2; // CPx/TPx- Cal/Test Points
} TDCLvlParam;

//##ModelId=4011B7EC0026
enum TEvenOddCh { EVEN=0, ODD=1};
//##ModelId=4011B7EC0044
enum TFIV   { PPMU_FV=0, PPMU_FI };  // ppmu force mode
//##ModelId=4011B7EC006C
enum TMIV   { PPMU_MV=0, PPMU_MI };  // ppmu measure mode
#define PPMU_MODE_IDX(x,y)   (((x/*FI=1/FV=0*/)<<1)+(y/*MI=1/MV=0*/))
//##ModelId=4011B7EC0094
enum TPPMU_MODE { FVMV=0, FVMI=1, FIMV=2, FIMI=3 };

//##ModelId=4064B12F0049
enum TVerify {PRE_CAL, POST_CAL};

//##ModelId=4011B7EB0378
typedef struct SLevels {pate::Level_Type level; const char *name;} SLevels;
//##ModelId=4011B7EB0396
typedef struct SPpmuModes {TPPMU_MODE mode; const char *name;} SPpmuModes;
//##ModelId=4011B7EB0350
typedef struct SIrs {pate::IRangeSelect ir; const char *name;} SIrs;

extern double GND_OFS;   // GND_OFFSET = -5 mV
extern int NUM_ADC_SAMPLES;

// VREF & ADC DC CAL settings
// CPx stand for CalibrationPoint; TPx stand for TestPoint
extern const double VREF_AND_ADC_CP1;    // -0.5 [V]
extern const double VREF_AND_ADC_CP2;    // +5.5 [V]
extern const double VREF_AND_ADC_TP0;    // +2.5 [V]
extern const double VREF_AND_ADC_TP1;    // -1.5 [V]
extern const double VREF_AND_ADC_TP2;    // +6.5 [V]
extern const double VREF_AND_ADC_MAX_OFFSET; // 50 [mV]

extern double VR_min[pate::NUM_VR];
extern double VR_mid[pate::NUM_VR];
extern double VR_range[pate::NUM_VR];
extern double VR_res[pate::NUM_VR];
extern double IR_range[pate::NUM_IR];
extern double R_sense[pate::NUM_IR];

extern SLevels Levels[];
extern SPpmuModes PpmuModes[];
extern SIrs  Irs[];
extern TDCLvlParam DCLvlParam[pate::NUM_LEVEL][pate::NUM_VR];

extern double * DUT_GND;    // store DUT_GND voltage per pin with respect to ADC_GND

extern void TIME_DELAY_us (const unsigned t);
extern void REAL_TIME_SET_VOLT();
extern void REAL_TIME_SET_ADC();
extern int  NUM_ADC_SAMPLES;





//---------------------------------------------------------------------------

#define setExecuted(x)      (parent()->get_par()->set("setExecuted", #x))
#define setPreviewOnly(x)   (parent()->get_par()->set("previewOnly", #x))
#define enablePretest(x)    (parent()->get_par()->set("enablePretest", #x))
#define enableCal(x)        (parent()->get_par()->set("enableCal", #x))
#define enableVerify(x)     (parent()->get_par()->set("enableVerify", #x))

#define executed()          (parent()->get_par()->get_bool("setExecuted"))
#define previewOnly()       (false)   // BJW, 2005-AUG-30
#define pretestEnabled()    (parent()->get_par()->get_bool("enablePretest"))
#define calEnabled()        (parent()->get_par()->get_bool("enableCal"))
#define verifyEnabled()     (parent()->get_par()->get_bool("enableVerify"))

#define setPassed(x)        (parent()->get_util()->_setPassed(x))
#define passed()            (parent()->get_util()->_passed())
#define check_cor_value(volt_type, ch, val) \
        parent()->get_util()->_check_cor_value(volt_type, ch, val)
#define chart(title, y_data, x_data, size, step, f_disp) \
        parent()->get_util()->_chart(title, y_data, x_data, size, step, f_disp)
#define chart2(title, y_data, x_data, size, ymin, ymax, xpoints) \
        parent()->get_util()->_chart2(title, y_data, x_data, size, ymin, ymax, xpoints)
#define hist(title, y_data, size) \
        parent()->get_util()->_hist(title, y_data, size)
#define average(data, size)    parent()->get_util()->_average(data, size)
#define stdev  (data, size)    parent()->get_util()->_stdev  (data, size)

//***************************************************************************

#endif  //__DCSCDCALCOMMON_H__     

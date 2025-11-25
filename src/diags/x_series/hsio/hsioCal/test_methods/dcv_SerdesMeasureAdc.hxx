///////////////////////////////////////////////////////////////////////////////////////////////
// dcv_SerdesMeasureAdc.hxx
// Nat Greco
// December 9, 2009
// 
// Purpose:
// Code to take measurements using the ADC for use in checker, verify, and calibration methods
///////////////////////////////////////////////////////////////////////////////////////////////
#ifndef DCV_SERDESMEASUREADC_HXX
#define DCV_SERDESMEASUREADC_HXX

#include <Pgid.hxx> //include for pgid definition

static int32 FIFO_NOT_EMPTY = 0x800;
static int32 ANY_BUSY = 0x80000000;
static int32 ADC_MUX_BUSY = 0x8;


// int hsioInstToSlot(int inst); //takes board instance(1,2,3...8) and returns digital slot number
// int hsioSlotToInst(int slot); //takes digital slot number and returns board instance(1,2,3,...8)

//HSIO ADC relay connections
enum AdcRelayPos{ //register values for relays(BADCMUXHI) -- 20us needed for settling
   POS_REF_DAC0   = 0x1,       //REF_DAC0
   POS_REF_DAC1   = 0x2,       //REF_DAC1
   POS_PMU_MON    = 0x4,       //PMU_MON
   POS_CAL_HF     = 0x8,       //CAL_HF
   POS_CAL_HS     = 0x10,      //CAL_HS
   POS_SD0_2T     = 0x20,      //SD0_2T
   POS_SD1_2T     = 0x40,      //SD1_2T
   POS_VREF2V5    = 0x100,     //VREF2V5
   POS_VREF2V5LVL = 0x200,     //VREF2V5LVL
   POS_VREF2V5INT = 0x400,     //VREF2V5INT
   POS_VREF3V0    = 0x800,     //VREF3V0
   POS_PPMU0_TJ   = 0x1000,    //PPMU0_TJ
   POS_PPMU1_TJ   = 0x2000,    //PPMU1_TJ
   POS_PPMU2_TJ   = 0x4000,    //PPMU2_TJ
   POS_PPMU3_TJ   = 0x8000,    //PPMU3_TJ
   POS_LODI0_TEMP = 0x10000,   //LODI0_TEMP
   POS_LODI1_TEMP = 0x20000,   //LODI1_TEMP
   POS_LODI2_TEMP = 0x40000,   //LODI2_TEMP
   POS_LODI3_TEMP = 0x80000,   //LODI3_TEMP
   POS_LODI4_TEMP = 0x100000,  //LODI4_TEMP
   POS_LODI5_TEMP = 0x200000,  //LODI5_TEMP
   POS_LODI6_TEMP = 0x400000,  //LODI6_TEMP
   POS_LODI7_TEMP = 0x800000,  //LODI7_TEMP
   NEG_VM_N3V3    = 0x1000000, //VM_N3V3
   NEG_VM_P1V8    = 0x2000000, //VM_P1V8
   NEG_VM_P3V3    = 0x4000000, //VM_P3V3
   NEG_VM_P4V8    = 0x8000000, //VM_P4V8
   POS_DISCONNECT_ALL = 0x0,
   POS_NC = -1                 //no change
};

enum AdcRelayNeg{ //register values for relays(BADCMUXLO) -- 20us needed for settling
   NEG_CAL_LS   = 0x1, //CAL_LS
   NEG_INSTR_DZ = 0x2, //INSTR_DZ
   NEG_CAL_HS   = 0x4, //NEG_CAL_HS
   NEG_PE_GND   = 0x8, //GND
   NEG_DISCONNECT_ALL = 0x0,
   NEG_NC       = -1   //no change
};


void   dcv_MeasureADC(EV_Pgid test_pins, double* adc_meas, int num_avgs, float userDelay); //not optimized for parallel measurements yet.
void   dcv_ConnectADC(EV_Pgid test_pins, AdcRelayPos p_conn, AdcRelayNeg n_conn);
void   dcv_DisconnectADC(EV_Pgid test_pins, AdcRelayPos p_conn, AdcRelayNeg n_conn);



#endif //dcv_SerdesMeasureAdc.hxx

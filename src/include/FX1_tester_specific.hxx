#ifndef FX1_TESTER_SPECIFIC_HXX
#define FX1_TESTER_SPECIFIC_HXX

#include "primitives.h"
#include <FX1_reg_ranges.hxx>
#include "include/RegHandler.hxx"
#include "include/tr_typedefs.h"
#include "include/c_varieties.h"
#include "include/register_names.h"
#include "include/tr_error_codes.h"

/*/vobs/src/include/etic/EVe_Utilities.hxx*/

#define EV_PEPMEM_MAX_INDEX 18
#define EV_PEPPMUFI_MAX_INDEX 14
#define EV_PE_MAX_INDEX 5

#if defined(TPA) || defined(TPA_SIM) || defined(PHASE_EXEC_LIB)

//  PERLY register
#define EVr_DUT_RELAY_ON    0x3
#define EVr_DUT_RELAY_OFF   0x2               /* DCL relay */
#define EVr_DUT_RELAY_MASK  0x1

#define EVr_FXHV_DUT_RELAY_ON    0xC000
#define EVr_FXHV_DUT_RELAY_OFF   0x8000      /* HV DCL relay */
#define EVr_FXHV_DUT_RELAY_MASK  0x100000

#define EVr_PE_RELAY_ON     0x300
#define EVr_PE_RELAY_OFF    0x200               /* PE  relay */
#define EVr_PE_RELAY_MSK    0x10000             /* PE  relay */

#define EVr_ATTN_ENABLE     0xC00            /* Attenuator Enable */
#define EVr_ATTN_DISABLE    0x800            /* Attenuator Disable */ 
#define EVr_ATTN_ENABLE_MSK 0x40000            /* Attenuator Enable Mask*/

#define EVr_ATTN_MSK_ON     0x3000           /* Attenuator By-pass */    
#define EVr_ATTN_MSK_OFF    0x2000 
#define EVr_ATTN_BP_MSK     0x80000

#define EVr_MEAS_RELAY_ON   0xc   
#define EVr_MEAS_RELAY_OFF  0x8            /* Measure relay */
#define EVr_MEAS_RELAY_MASK 0x4

#define EVr_CAL_RELAY_ON    0x30             /* BUS relay */
#define EVr_CAL_RELAY_OFF   0x20
#define EVr_CAL_RELAY_MASK  0x10

#define EVr_HVCAL_RELAY_MSK   0x20000             /* BUS relay */
#define EVr_HVPE_RELAY_MSK    0x10000             /* PE HV relay */

#define EVr_PPMU_RELAY_ON   0xC0
#define EVr_PPMU_RELAY_OFF  0x80             /* PPMU relay */
#define EVr_PPMU_RELAY_MASK 0x40

// PECAL register
#define EVr_PMU_RELAY_MASK  0x1  
#define EVr_PMU_RELAY_ON    0x3             /* Connect Analog1 relay */
#define EVr_PMU_RELAY_OFF   0x2

#define EVr_ABUS3_RELAY_MASK 0x4
#define EVr_ABUS3_RELAY_ON   0xC
#define EVr_ABUS3_RELAY_OFF  0x8

#define EVr_ABUS1_RELAY_MASK 0x1

#define EVr_CALBUS_HI_RELAY_MASK 0x10
#define EVr_CALBUS_HI_RELAY_ON   0x30
#define EVr_CALBUS_HI_RELAY_OFF  0x20

// PPMUCR register
#define EVr_PPMU_IMEAS_MODE   0x200C
#define EVr_PPMU_VMEAS_MODE   0x300C
#define EVe_PPMU_I_RANGE_MASK   0x700
#define EVr_PPMU_2UA_RANGE    0x800        /*PPMU current range bits form PPMUCR register*/
#define EVr_PPMU_20UA_RANGE   0xA00
#define EVr_PPMU_200UA_RANGE  0xB00  
#define EVr_PPMU_2MA_RANGE    0xC00
#define EVr_PPMU_25MA_RANGE   0xD00

#define EVr_PPMU_VFORCE_BIT  0x4000  /* Force voltage bit position */
#define EVr_PPMU_IFORCE_MODE 0x2C030  /* Force current */
#define EVr_PPMU_VFORCE_MODE 0x38030  /* Force voltage */
#define EVr_PPMU_ENABLE     0x30     /* PPMU Force Enable */  
#define EVr_PPMU_DISABLE    0x20     /* PPMU HiZ enable */
#define EVr_PPMU_MASK       0x10    
#define EVr_PPMU_CLAMP_HI 0xFFF8
#define EVr_PPMU_CLAMP_HI_VAL 7.0
#define EVr_PPMU_CLAMP_LO     0x0
#define EVr_PPMU_CLAMP_LO_VAL -2.0
#define EVr_PPMU_MEAS_ENABLE  0xC
#define EVr_PPMU_MEAS_DISABLE  0x8 /* Meas Tri-state / HiZ enable */
#define EVr_PPMU_GO_NO_GO_ENABLE 0x3
#define EVr_PPMU_GO_NO_GO_DISABLE 0x2

#define EVr_PPMU_V_CLAMP_DIFF     0.1    /*PEPPCH must be at least 100mV above PEPPCL.*/
#define EVr_PPMU_V_CLAMP_DIFF_HV  2.5    /*PEPPCH must be at least 2.5mV above PEPPCL.*/
#define EVr_PPMU_V_CLAMP_DIFF_HS  0.5    /*PEPPCH must be at least 500mV above PEPPCL.*/

#define EVr_DRIVE_SEPARATIION      0.05
#define EVr_DRIVE_SEPARATIION_HS   0.050
#define EVr_DRIVE_SEPARATIION_HV   1.0

#define EV_VI_R5uA      5.0e-6
#define EV_VI_R50uA     50.0e-6
#define EV_VI_R500uA    500.0e-6
#define EV_VI_R5mA      5.0e-3
#define EV_VI_R50mA     50.0e-3
#define EV_VI_R100mA    100.0e-3

#define EV_VI_MAX_RANGE_INDEX 6


#define EVr_HSIO_PPMU_IR6_RANGE      0x0040
#define EVr_HSIO_PPMU_IR7_RANGE      0x0080
#define EVr_HSIO_PPMU_IRANGE_MASK    0x00FF
#define EVr_HSIO_PPMU_VRANGE_MASK    0x0018
#define EVr_HSIO_PPMU_VR1_RANGE      0x0010

#define EV_HSIO_PPMU_VR1_H     6.5      // fix fix fix ??? wait FW update RDBU
#define EV_HSIO_PPMU_VR1_L    -1.5
#define EV_HSIO_PPMU_VR1_M     2.5
#define EV_HSIO_MAX_MEASURE_SAMPLE  1024

const float ev_VI_IRangeVals[] =
{
    EV_VI_R5uA,
    EV_VI_R50uA,
    EV_VI_R500uA,
    EV_VI_R5mA,
    EV_VI_R50mA,
    EV_VI_R100mA,
};

#define EV_VI_R2V   2.0
#define EV_VI_R4V   4.0
#define EV_VI_R8V   8.0
#define EV_VI_R16V  16.0
#define EV_VI_R44V  44.0

#define EV_VI_MAX_VRANGE_INDEX 6

const float ev_VI_VRangeVals[] =
{
    EV_VI_R2V,
    EV_VI_R4V,
    EV_VI_R8V,
    EV_VI_R16V,
    EV_VI_R44V
};


// PECHV specific values
#define EVr_PECHV_PPMU_CLAMP_HI_VAL 24.0
#define EVr_PECHV_PPMU_CLAMP_LO_VAL -2.0
#define EVr_TERMINTAION_CLAMP_DISABLE 0xC000000
#define EVr_TERMINTAION_CLAMP_ENABLE 0x8000000
#define EVr_TRANSMISSION_CLAMP_DIFF_FX1 1.25   /*PETCH must be at least 1.25V above PETCL.*/
#define EVr_TRANSMISSION_CLAMP_DIFF_HV  2.5    /*PETCH must be at least 2.5mV above PETCL.*/
#define EVr_TRANSMISSION_CLAMP_DIFF_HS  0.5    /*PETCH must be at least 500mV above PETCL.*/

// PECHS specific values
#define EVr_PECHS_PPMU_CLAMP_HI_VAL 14.0
#define EVr_PECHS_PPMU_CLAMP_LO_VAL -2.5
#endif


#if defined(TPA)

const float ev_FIRangeVals[] =   // Array of ppmu force current range values for JPEC as defined by rdbu
{
  EV_PE_R2uA_H,
  EV_PE_R20uA_H,
  EV_PE_R200uA_H,
  EV_PE_R2mA_H,
  EV_PE_R25mA_H
};

const int ev_FIRangeBits[] =   
{                             
    EVr_PPMU_2UA_RANGE,
    EVr_PPMU_20UA_RANGE,
    EVr_PPMU_200UA_RANGE,
    EVr_PPMU_2MA_RANGE,
    EVr_PPMU_25MA_RANGE
};


const float ev_IRangeVals[] =   // Array of actual ppmu current range values as defined by rdbu
{
    EV_PE_R2uA_H,
    EV_PE_R20uA_H,
    EV_PE_R200uA_H, 
    EV_PE_R2mA_H,
    EV_PE_R25mA_H
};

const int ev_IRangeBits[] =    //  PPMUCR (bits 8-11) for FX1, and map to the 
{                              // actual current range values in the ev_IRangeVals array
  EVr_PPMU_2UA_RANGE,
  EVr_PPMU_20UA_RANGE,
  EVr_PPMU_200UA_RANGE,
  EVr_PPMU_2MA_RANGE,  
  EVr_PPMU_25MA_RANGE
};
const int ev_MaxIRangeIndex = EV_DIM (ev_IRangeVals) - 1; // Find the number of current ranges (EV_DIM in primitives.h)
const int ev_MaxFIRangeIndex = EV_DIM (ev_FIRangeVals) - 1; // Find the number of current ranges (EV_DIM in primitives.h)

// PECHV values
const float ev_PECHV_FIRangeVals[] =   // Array of ppmu force current range values for PECHV  as defined by rdbu
{
    EV_PE_R20uA_HV_H,
    EV_PE_R200uA_HV_H,
    EV_PE_R2mA_HV_H,
    EV_PE_R25mA_HV_H
};

const int ev_PECHV_FIRangeBits[] =   
{                             
    EVr_PPMU_20UA_RANGE,
    EVr_PPMU_200UA_RANGE,
    EVr_PPMU_2MA_RANGE,
    EVr_PPMU_25MA_RANGE
};


const float ev_PECHV_IRangeVals[] =   // Array of actual ppmu current range values as defined by rdbu
{
    EV_PE_R20uA_HV_H,
    EV_PE_R200uA_HV_H, 
    EV_PE_R2mA_HV_H,
    EV_PE_R25mA_HV_H
};

const int ev_PECHV_IRangeBits[] =    //  PPMUCR (bits 8-11) for PECHV, and map to the 
{                                    // actual current range values in the ev_IRangeVals array
  EVr_PPMU_20UA_RANGE,
  EVr_PPMU_200UA_RANGE,
  EVr_PPMU_2MA_RANGE,  
  EVr_PPMU_25MA_RANGE
};

const int ev_PECHV_MaxIRangeIndex = EV_DIM (ev_PECHV_IRangeVals) - 1; // Find the number of current ranges (EV_DIM in primitives.h)
const int ev_PECHV_MaxFIRangeIndex = EV_DIM (ev_PECHV_FIRangeVals) - 1; // Find the number of current ranges (EV_DIM in primitives.h)

// PECHS values
const float ev_PECHS_FIRangeVals[] =   // Array of ppmu force current range values for PECHS  as defined by rdbu
{
    EV_PE_R2uA_HS_H,
    EV_PE_R20uA_HS_H,
    EV_PE_R200uA_HS_H,
    EV_PE_R2mA_HS_H,
    EV_PE_R32mA_HS_H
};

const int ev_PECHS_FIRangeBits[] =   
{                             
    EVr_PPMU_2UA_RANGE,
    EVr_PPMU_20UA_RANGE,
    EVr_PPMU_200UA_RANGE,
    EVr_PPMU_2MA_RANGE,
    EVr_PPMU_25MA_RANGE
};

const float ev_PECHS_IRangeVals[] =   // Array of actual ppmu current range values as defined by rdbu
{
    EV_PE_R2uA_HS_H,
    EV_PE_R20uA_HS_H,
    EV_PE_R200uA_HS_H, 
    EV_PE_R2mA_HS_H,
    EV_PE_R32mA_HS_H
};

const int ev_PECHS_IRangeBits[] =    //  PPMUCR (bits 8-11) for PECHS, and map to the 
{                                    // actual current range values in the ev_IRangeVals array
    EVr_PPMU_2UA_RANGE,
    EVr_PPMU_20UA_RANGE,
    EVr_PPMU_200UA_RANGE,
    EVr_PPMU_2MA_RANGE,  
    EVr_PPMU_25MA_RANGE
};

const int ev_PECHS_MaxIRangeIndex = EV_DIM (ev_PECHS_IRangeVals) - 1; // Find the number of current ranges (EV_DIM in primitives.h)
const int ev_PECHS_MaxFIRangeIndex = EV_DIM (ev_PECHS_FIRangeVals) - 1; // Find the number of current ranges (EV_DIM in primitives.h)


// HSIO specific
const float ev_HSIO_IRangeVals[] =   // Array of actual HSIO ppmu current range values as defined by rdbu
{
    EV_BP_IR6_H,         // actual value  5 mA
    EV_BP_IR7_H          // actual value 20 mA
};

const int ev_HSIO_IRangeBits[] =    //  
{                                   // actual current range values in the ev_IRangeVals array
    EVr_HSIO_PPMU_IR6_RANGE,
    EVr_HSIO_PPMU_IR7_RANGE
};

const float evHSIO_IRangeVals[] =
{
    EV_HSIO_PPMU_VR1_H              // fix fix fix ??? wait FW to udpte RDBU
};

const int ev_HSIO_VRangeBits[] =
{
    EVr_HSIO_PPMU_VR1_RANGE
};

const int ev_HSIO_MaxIRangeIndex = EV_DIM (ev_HSIO_IRangeVals) - 1;
#endif
#endif

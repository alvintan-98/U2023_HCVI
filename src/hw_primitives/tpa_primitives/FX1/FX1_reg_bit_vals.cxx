
/***********************************************************************************

    Filename: FX1_tr_reg_bit_vals.cxx     
 
    Created:  Rajshri  RTTS structure definitions

    Purpose:  To define the Trillium hardware register values that are uniquely
              defined by the hardware engineers to correspond to certain voltage,
              current, or other ranges.

    Coding and Maintenance Information:

    History:

***********************************************************************************/

#include <standard_cal.h>


// Add code here
 
/* ***************************************************************************** */
/* VX4 lookup tables */
/* ***************************************************************************** */

evR_lookup_t evR_pmu_i_ranges = {
/*           max value     -      bit set       - force index -       measure index      */ 
    {   BAD_FLOAT_NUMBER  , 0x0000            ,  0            , 0     }
};

evR_lookup_t evR_dps5A8R_ranges = {
/*           max value    - bit set - force index -       measure index      */ 
    {   BAD_FLOAT_NUMBER  , 0x0000            ,  0            , 0     }
};

evR_lookup_t evR_adc_ranges = {
/*       max value         -       bit set      - force index - measure index */ 
    {   BAD_FLOAT_NUMBER  , 0x0000            ,  0            , 0     }
};

evR_lookup_t evR_pmu_v_ranges = {
/*          max value     -      bit set       - force index -      meas index      */ 
    {   BAD_FLOAT_NUMBER  , 0x0000            ,  0            , 0     }
};

evR_lookup_t evR_ppmu_i_ranges = {
/*       max value            bit set           force index             meas index      */ 
    {   BAD_FLOAT_NUMBER  , 0x0000            ,  0            , 0     }
};

evR_lookup_t evR_ppmu_v_ranges = {
/*       max value            bit set           force index             meas index      */ 
    {   BAD_FLOAT_NUMBER  , 0x0000            ,  0            , 0     }
}; 




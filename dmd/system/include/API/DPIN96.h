#ifndef __DPIN96_H__
#define __DPIN96_H__

// Voltage range constant values                       
const double DPIN96_VRANGE_4V  =  4.0;              //  voltage range 4.0v
const double DPIN96_VRANGE_8V  =  8.0;              // voltage range 8.0v
const double DPIN96_VRANGE_16V = 16.0;              // voltage range 16.0v
   
// Voltage min/max constant values 
const double DPIN96_VRANGE_4V_MIN  = -0.5;          // minimum value of 4.0 v range
const double DPIN96_VRANGE_4V_MAX  = 3.5;           // maximum value of 4.0 v range 
const double DPIN96_VRANGE_8V_MIN  = -1.0;          // minimum value of 8.0 v range
const double DPIN96_VRANGE_8V_PPMU_MAX = 7.0;       // maximum value of Pin PMU voltage
const double DPIN96_VRANGE_8V_DRCMP_MAX = 6.0;      // maximum value of 8.0 v range supported on PE driver/comparator on DPIN96.
const double DPIN96_VRANGE_16V_MIN = -2.0;          // minimum value of 16.0 v range
const double DPIN96_VRANGE_16V_MAX = 12.0;          // maximum value of 16.0 v range supported on DPIN96 only.

// Current range constant values
const double DPIN96_IRANGE_2UA     =   2.0e-6;       // 2uA
const double DPIN96_IRANGE_8UA     =   8.0e-6;       //  8uA
const double DPIN96_IRANGE_32UA    =  32.0e-6;       //  32uA
const double DPIN96_IRANGE_128UA   = 128.0e-6;       //  128uA
const double DPIN96_IRANGE_512UA   = 512.0e-6;       //  512uA
const double DPIN96_IRANGE_2MA     =   2.0e-3;       //  2mA
const double DPIN96_IRANGE_8MA     =   8.0e-3;       //  8mA
const double DPIN96_IRANGE_32MA    =  32.0e-3;       //  32mA

// Current min/max constant values
const double DPIN96_IRANGE_2UA_MIN     =   -2.0e-6;  // 2uA range
const double DPIN96_IRANGE_2UA_MAX     =    2.0e-6;  // 2uA
const double DPIN96_IRANGE_8UA_MIN     =   -8.0e-6;  //  8uA
const double DPIN96_IRANGE_8UA_MAX     =    8.0e-6;  //  8uA
const double DPIN96_IRANGE_32UA_MIN    =  -32.0e-6;  //  32uA
const double DPIN96_IRANGE_32UA_MAX    =   32.0e-6;  //  32uA
const double DPIN96_IRANGE_128UA_MIN   = -128.0e-6;  //  128uA
const double DPIN96_IRANGE_128UA_MAX   =  128.0e-6;  //  128uA
const double DPIN96_IRANGE_512UA_MIN   = -512.0e-6;  //  512uA
const double DPIN96_IRANGE_512UA_MAX   =  512.0e-6;  //  512uA
const double DPIN96_IRANGE_2MA_MIN     =   -2.0e-3;  //  2mA
const double DPIN96_IRANGE_2MA_MAX     =    2.0e-3;  //  2mA
const double DPIN96_IRANGE_8MA_MIN     =   -8.0e-3;  //  8mA
const double DPIN96_IRANGE_8MA_MAX     =    8.0e-3;  //  8mA
const double DPIN96_IRANGE_32MA_MIN    =  -32.0e-3;  //  32mA
const double DPIN96_IRANGE_32MA_MAX    =   32.0e-3;  //  32mA

// The data tolerance for double value
const double DPIN96_DATA_TOLERANCE   = 1.0e-9;

#endif //  __DPIN96_H__



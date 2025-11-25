#pragma once
#ifndef PPMU_DMD_DPIN96_DRIVER_H
#define PPMU_DMD_DPIN96_DRIVER_H
///////////////////////////////////////////////////////
// PPMU driver for DPIN96 on Diamond
///////////////////////////////////////////////////////
#include "UTLDriver.h"
// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.

#define DPIN96_PPMU_MIN_INIT   0.000000
#define DPIN96_PPMU_MAX_INIT   0.000050

// DPIN96 PPMU CONSTANTS
//
// Restructured the dpin96_ppmu.cpp to use DPIN96_PPMU_XXX style constants to ensure that voltage range values,
// min constraints, and max constraints are being set in a consistent manner (using cache / constraint
// based values instead of Venus based values. There is no need to define new constants for current ranges
// (excluding DPIN_PPMU_IRANGE_DFLT), since IRANGES and cache ranges are the same and all three types of values
// (range value, min constraint, and max constraint are already defined in DMD includes.
//
// Note: The module now consistently uses the getActualVrange() overloaded functions to translate between cache based
// ranges and Venus ranges or constraints and the appropriate ranges to use in DPIN96 service layer interfaces (e.g.,
// instrument->XXX).



#define DPIN96_PPMU_VRANGE_8V          DPIN96_VRANGE_8V_PPMU_MAX  // Spec (cache) oriented range value
#define DPIN96_PPMU_VRANGE_8V_MIN      DPIN96_VRANGE_8V_MIN
#define DPIN96_PPMU_VRANGE_8V_MAX      DPIN96_VRANGE_8V_PPMU_MAX
#define DPIN96_PPMU_VRANGE_12V         DPIN96_VRANGE_16V_MAX      // Defacto cache oriented range value = 12.0V
#define DPIN96_PPMU_VRANGE_12V_MIN     DPIN96_VRANGE_16V_MIN      // Defacto product Spec = -2.0V (Spec says -1V but users depend on -2.0V.)
#define DPIN96_PPMU_VRANGE_12V_MAX     DPIN96_VRANGE_16V_MAX      // Defacto Product Spec = 12V (Spec says 11V but users depend on 12V.)
#define DPIN96_PPMU_VRANGE_DFLT	       DPIN96_PPMU_VRANGE_8V      // Spec (cache) oriented range value
#define DPIN96_PPMU_IRANGE_DFLT        DPIN96_IRANGE_128UA        // Spec (cache) and Venus oriented range value

#define DPIN96_PPMU_VCLAMP             DPIN96_PPMU_VRANGE_12V     // Spec (cache) oriented range value
#define DPIN96_PPMU_VCLAMP_MIN         DPIN96_PPMU_VRANGE_12V_MIN
#define DPIN96_PPMU_VCLAMP_MAX         DPIN96_PPMU_VRANGE_12V_MAX
#define DPIN96_PPMU_VCLAMP_DIFF_MIN    DPIN96_PPMU_MAX_INIT

#define DPIN96_PPMU_ICLAMP             DPIN96_IRANGE_32MA     // Spec (cache) oriented range value
#define DPIN96_PPMU_ICLAMP_MIN         DPIN96_IRANGE_32MA_MIN
#define DPIN96_PPMU_ICLAMP_MAX         DPIN96_IRANGE_32MA_MAX
#define DPIN96_PPMU_ICLAMP_DIFF_MIN    0.0

class CSCInstrumentType;
class PPMU_DPIN96_DRIVER : public UTL_DRIVER
{
public:
	PPMU_DPIN96_DRIVER();

	void Initialize(UTL_DRIVER_MODE mode);
	void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
	void ProcessEvent(UTL_DRIVER_EVENT event);

	static int GetHardwareType32();
	static int GetHardwareType64();
    static CSCInstrumentType * GetInstrumentPtr();
    static void ClearInstrumentPtr() 
    {
        m_instrument = 0; 
    }

private:
	static int hwTypeDD1096_32;
	static int hwTypeDD1096_64;
    static CSCInstrumentType * m_instrument;
};
#endif

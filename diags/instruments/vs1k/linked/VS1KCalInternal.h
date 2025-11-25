////////////////////////////////////////////////////////////////////////////////
// LTX-Credence 2012, Henry Benson
// VS1K cal interface
////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "../../vi/apps/VI.h"
#include "vs1khdw.h"

#ifndef VS1K_NUM_CHANNELS
#define VS1K_NUM_CHANNELS 8
#endif

////////////////////////////////////////////////////////////////////////////////
// Driver class:
class VS1K_CAL
{
  private:

    bool CalibrateFV(UINT, double[VS1K_NUM_CHANNELS][VS1K_NUM_FV_RANGES], 
                     double[VS1K_NUM_CHANNELS][VS1K_NUM_FV_RANGES]);
    bool CalibrateMV(UINT, double[VS1K_NUM_CHANNELS][VS1K_NUM_MV_RANGES], 
                     double[VS1K_NUM_CHANNELS][VS1K_NUM_MV_RANGES], 
                     double[VS1K_NUM_CHANNELS][VS1K_NUM_MV_RANGES], 
                     double[VS1K_NUM_CHANNELS][VS1K_NUM_MV_RANGES]);
    bool CalibrateMI(UINT, double[VS1K_NUM_CHANNELS][VS1K_NUM_MI_RANGES], 
                     double[VS1K_NUM_CHANNELS][VS1K_NUM_MI_RANGES]);
    
    bool CalVerifyFV(UINT, USHORT);
    bool CalVerifyMV(UINT, USHORT);
    bool CalVerifyMI(UINT, USHORT);

    // Utility functions
    UTL::PinM _GetFirstPinForSlot( UINT slot);
    UTL::PinML _GetPinsForSlot( UINT slot);

 public:
    VS1K_CAL();
    bool CalibrateSlot(UINT);
    bool VerifySlot(UINT);
    
};


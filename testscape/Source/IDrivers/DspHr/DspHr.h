//---------------------------------------------------------------------------------------------------------------------
// DspHr.h
//---------------------------------------------------------------------------------------------------------------------
//
// 2003-03-20 jvf   SPR LTXun26231 - add FPGARev call
//---------------------------------------------------------------------------------------------------------------------

#ifndef DspHR_H
#define DspHR_H



//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------
#include "GDspHr.h"
#include "../GIDrivers.h"
#include "../IDriver.h"

#include "GOemTester.h"
#include "Source/IDrivers/Inventory/InventoryEntry.h"
#include "DspHrBoard.h"



//---------------------------------------------------------------------------------------------------------------------
// DspHR Class
//---------------------------------------------------------------------------------------------------------------------
class StiTestHeadBoard;
class StiMessageList;

class IDRIVERS_API DspHR : public StiIDriver
{
  public:

  // BoardInit
  STISTATUS         BoardInit           (UINT slot);
  
  // generic calls
  STISTATUS         FPGARev             (UINT slot, UINT FPGA, char *name, int *rev);
  const char*       GetTraceModule      (void) {return "Dsp Driver API";}
  const char*       GetTraceId          (void) {return "Dsp Driver";}
  static BOOL       IsDspHR             (UINT slot);
  BOOL              IsThis              (UINT slot);
};


#endif

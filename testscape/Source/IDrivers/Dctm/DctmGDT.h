//---------------------------------------------------------------------------------------------------------------------
// DctmGDT.h
//---------------------------------------------------------------------------------------------------------------------
//
// 2007-06-22 jvf   SPR 113322 - created
//---------------------------------------------------------------------------------------------------------------------
#ifndef DCTMGDT_H
#define DCTMGDT_H


//---------------------------------------------------------------------------------------------------------------------
// INCLUDES
//---------------------------------------------------------------------------------------------------------------------
#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "assert.h"
#include "time.h"
#include "vector"
#include "set"
#include "string"
#include "GDTInstrument.h"

#include "GDctm.h"
#include "CXPropertySet.h"


//---------------------------------------------------------------------------------------------------------------------
// DEFINITIONS
//---------------------------------------------------------------------------------------------------------------------
enum DCTM_PATH_COLORS
{
  COLOR_BLACK  = 0,
  COLOR_YELLOW = 2,
  COLOR_RED    = 3,
  COLOR_GREEN  = 4,
  COLOR_BLUE   = 5,
  COLOR_BROWN  = 1
};


//---------------------------------------------------------------------------------------------------------------------
// CLASS DctmGDT
//---------------------------------------------------------------------------------------------------------------------
class DctmGDT : public EVD_GDTInstrument
{
  public :

    DctmGDT()
      {}
    ~DctmGDT()
      {}

    int IsPinIdValid        (int resource)                     
      { return 1; }

    int Initialize          (void);
    int InitializeDC        (void);
    int InitializeAC        (void);

    int ApplyProperties     (const EVD_GDTPinIdArray &pins);
    int ApplyDCProperties   (int pin_index, short slot, short chan);
    int ApplyACProperties   (int pin_index, short slot, short chan);

    int GetProperties       (const EVD_GDTPinIdArray &pins);
    int GetDCProperties     (int pin_index, short slot, short chan);
    int GetACProperties     (int pin_index, short slot, short chan);

    int PropertyCheck       (const EVD_GDTPinIdArray&);

    int DoOperation         (int, const EVD_GDTPinIdArray &pins);

  private:

    struct DCTM_PATH_RELAYS
    {
      short node1;
      short node2;
      short relay[6];
    };

    void RelaysSetup        (DCTM_STAGE stage);
    void RelaysUpdate       (int slot, int chan, int pin_index, DCTM_STAGE stage);
	  void SetProperty_Float  (int pinIndex, const char* propName, double value, STI_UNITS units);
    float GetProperty_Float (int pinIndex, const char* propName, STI_UNITS units);

    bool DctmDCRelayRelay[DCTM_DC_RELAY_NUM][DCTM_DC_RELAY_NUM];
    bool DctmACRelayRelay[DCTM_AC_RELAY_NUM][DCTM_AC_RELAY_NUM];

    DCTM_PATH_RELAYS DctmDCPathRelays[1000];
    short DctmDCPaths;
    DCTM_PATH_RELAYS DctmACPathRelays[1000];
    short DctmACPaths;
    int PropertyID;
    int TagID;
};


//---------------------------------------------------------------------------------------------------------------------
// PROTOTYPES
//---------------------------------------------------------------------------------------------------------------------
C_DRIVER_API IDRIVERS_API EVD_GDTInstrument* dctm_gdt_instance(void);

#endif


#pragma once

#include "dev/UTLLevelsDriverSupport.h"
#include "dev/UTLDigitalSupport.h"
#include "CSCBasicTypes.h"

class CSCInstrumentType;
///////////////////////////////////////////////////////
// Digital physical driver for DPIN96 on Diamond.
// It has to respond to all corresponding hardware types.
///////////////////////////////////////////////////////

// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.

// Pin type interpreter property. VI_PIN_TYPE_INTERPRETER is generic base
// class. The name is confuse.
class DPIN96_PIN_TYPE_INTERPRETER : public VI_PIN_TYPE_INTERPRETER
{
public:
  DPIN96_PIN_TYPE_INTERPRETER(UTL_DRIVER *parent_driver, int hw_type) :
    VI_PIN_TYPE_INTERPRETER(parent_driver, hw_type, DIGITAL_PR_PT_INTR, true)
  {}
  virtual void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
};

class DPIN96_DRIVER : public UTL_DRIVER
{
public:
  DPIN96_DRIVER();

  void Initialize(UTL_DRIVER_MODE driver_mode);
  void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
  void ProcessEvent(UTL_DRIVER_EVENT event);
  static int Get_DD1096_32_HWType() { return hwTypeDD1096_32; }
  static int Get_DD1096_64_HWType() { return hwTypeDD1096_64; }
  static void ClearInstrumentPtr() 
  {
    m_instrument = 0;
  }
  static CSCInstrumentType *GetInstrumentPtr();

  // Return the driver instance.
  static DPIN96_DRIVER* GetInstance() {return Instance;} 	

  // Return the type driver instance.
  UTL_DRIVER* GetTypeDriverInstance() const {return TypeDriverInstance;} 	

private:
  static CSCInstrumentType *m_instrument;
  static int hwTypeDD1096_32;
  static int hwTypeDD1096_64;
  int maxChannels;
  static DPIN96_DRIVER* Instance;
  UTL_DRIVER* TypeDriverInstance;


  void InitializeConnect();
  void InitializeLevels();
  void InitializePinModes();
  void InitializePinStates();
  void InitializeCapture();
  void InitializeDefaults();
  void InitializePeriod();
  void InitializeMarkers();
  void InitializeDiagS2S();
  void InitializeDSP();
};

class DPIN96_DRVMODE_PROPERTY_ENUM_PM1D : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_DRV_MODE>
{
        public:
                DPIN96_DRVMODE_PROPERTY_ENUM_PM1D(UTL_PROPERTY_DESCRIPTION propDesc, int maxChannels, DIGITAL_DRV_MODE drvMode)
                        : UTL_PROPERTY_ENUM_PM1D<DIGITAL_DRV_MODE>(DIGITAL_PR_DRVMODE,
                                                                   propDesc,
                                                                   maxChannels,
                                                                   drvMode)
                {
                }

                virtual void HardwareWrite(csc::SignalID sigId, DIGITAL_DRV_MODE drvMode) = 0;
};

class DPIN96_LOADMODE_PROPERTY_ENUM_PM1D : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE>
{
public:
        DPIN96_LOADMODE_PROPERTY_ENUM_PM1D(UTL_PROPERTY_DESCRIPTION propDesc, int maxChannels, DIGITAL_LOAD_MODE loadMode)
            : UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE>(DIGITAL_PR_LOADMODE,
                                                      propDesc,
                                                      maxChannels,
                                                      loadMode)
        {
        }

        virtual void HardwareWrite(csc::SignalID sigId, DIGITAL_LOAD_MODE loadMode) = 0;
};



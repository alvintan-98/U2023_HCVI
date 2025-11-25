#pragma once
/*************************************************************************\
* (c) Copyright 2018-2018 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// hsi2x.h
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SYNOPSIS:
// The physical SERDES (HSI2x) instrument driver 
//
// IMPLEMENTATION:
// HSI2x_IDRIVER in managed by the UTL driver managers and used by the generic SERDES driver.
// Base class overides below, all implementation in hsi2x_driver.cpp.
//
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------
#include "UnisonDriver.h"
//#include "primitives.h"
//#include "EV_String.hxx"
#include "support_lib/helios_sv3/helios.h"
//#include "hsi2x_properties.h"

namespace LTXC {
  class HSI2x_DRIVER : public HELIOS_DRIVER
  {
  public:

    HSI2x_DRIVER();
    virtual ~HSI2x_DRIVER();

    void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
    // create and register resource and properties
    void Initialize(UTL_DRIVER_MODE mode);
    void ProcessEvent(UTL_DRIVER_EVENT event);
    void PreInitialize();
    // Return the driver instance.
    static HSI2x_DRIVER* getInstance();

    // Cache indexers for individual properties to use.
#if 0
    static const UTL_PROPERTY_PINBASE_INDEXER &GetInstIndexer(); // per-Instrument (1per instrument)
    static const UTL_PROPERTY_PINBASE_INDEXER &GetLaneIndexer(); // per-Lane  (32per instrument)
    static const UTL_PROPERTY_PINBASE_INDEXER &GetTxRxIndexer(); // per-Tx/Rx (64per instrument)
    static const UTL_PROPERTY_PINBASE_INDEXER &GetTxRxInstIndexer(); // per-AllTx/AllRx (2per instrument)
#endif

  private:
    
    // register apps properties
    void InitializeConnect();
    void InitializePinModes();
    void InitializeLevels();
    void SetDUTSafeMode(bool val);

    // Disallow copies of any kind.
    HSI2x_DRIVER(const HSI2x_DRIVER&);
    HSI2x_DRIVER &operator=(const HSI2x_DRIVER&);
  };

}

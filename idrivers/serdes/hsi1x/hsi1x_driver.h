#pragma once
/*************************************************************************\
* (c) Copyright 2017-2017 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// hsi1x.h
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SYNOPSIS:
// The physical SERDES (HSI1x) instrument driver 
//
// IMPLEMENTATION:
// HSI1x_IDRIVER in managed by the UTL driver managers and used by the generic SERDES driver.
// Base class overides below, all implementation in hsi1x_driver.cpp.
//
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------
#include "support_lib/helios_sv3/helios.h"

namespace LTXC {

  class HSI1x_DRIVER : public HELIOS_DRIVER
  {
  public:

    HSI1x_DRIVER();
    virtual ~HSI1x_DRIVER();

    void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
    // create and register resource and properties
    void Initialize(UTL_DRIVER_MODE mode);
    void ProcessEvent(UTL_DRIVER_EVENT event);

    // Return the driver instance.
    static HSI1x_DRIVER* getInstance();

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
    
    // Disallow copies of any kind.
    HSI1x_DRIVER(const HSI1x_DRIVER&);
    HSI1x_DRIVER &operator=(const HSI1x_DRIVER&);
  };

}

#pragma once
/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

#include <map>
#include <UnisonDriver.h>

// lc-comp/core/testerbus
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"

// @cond INTERNAL
namespace UTL {

  // Translate PinSRec or PimML to TesterBus Resource
  class UTLTesterBusTranslator {
  public:
    // Returns instance to use by DSP instrument
    static UTLTesterBusTranslator * instance();

    void buildTesterBusResourceMap();
    const LTXC::Core::ResourceId & getTesterBusResource(utl_PinSRec const &pin);
    bool hasTesterBusResource(utl_PinSRec const &pin); // true if a valid tester bus resource exists for the pin
    void getTesterBusResource(utl_IPinML const &pins, int hwType, LTXC::Core::Resource &rsrc);
    void getTesterBusResource(utl_IPinML const &pins, LTXC::Core::Resource &rsrc);
    void setFilteredPins(utl_IPinML const &pins);
    void unfilterPins(bool unsetAll);
    const LTXC::Core::ResourceId & getTesterBusResource(utl_IPinML const &pins);
 
  private:
    // Static instance of the TesterBus Translator
    static UTLTesterBusTranslator * _instance;

    UTLTesterBusTranslator() {};
    ~UTLTesterBusTranslator();

    // map<PinSRec Resource ID, TesterBus ResourceItem>
    typedef std::map< int, const LTXC::Core::ResourceItem * > PinSRecToTesterBusResourceItem;
    PinSRecToTesterBusResourceItem _pinSRecToTesterBusResourceItem;

    // map<Pgid, TesterBus ResourceGroup>
    typedef std::map< int, const LTXC::Core::ResourceId * > PinMLToTesterBusResourceGroup;
    PinMLToTesterBusResourceGroup _pinMLToTesterBusResourceGroup;

    typedef std::vector<utl_IPinML> FilteredPinsList;
    FilteredPinsList _filteredPins;
  };

}; // namespace
// @endcond


#pragma once
/*************************************************************************\
* (c) Copyright 2021-2023, Cohu Inc.                    *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                   *
*   All Rights Reserved.                          *
\*************************************************************************/
#include "UnisonDriver.h"
#include <boost/optional.hpp>

class FPVI_GDT_Instrument : public UTL_VI_GDT_Instrument
{
public:
  enum {
    InvalidLevel = 100000, // used for level value initialization
  };

  FPVI_GDT_Instrument(UTL_PROPERTY_MANAGER const &viPropMgr, int hwType) :
    UTL_VI_GDT_Instrument(hwType), viPropMgr(viPropMgr) {}

  virtual ~FPVI_GDT_Instrument() {}
  virtual int Initialize() override;
  virtual void InitializeSpecific() override; // duplication of UTL_VI_GDT_Instrument::InitializeSpecific() but avoid RegisterPanel

protected:
  virtual void GetProperties(PinML const &pins) override; // Updates the GDT properties from the hardware.
  virtual void ApplyProperties(PinM const &pin) override; // Updates the hardware from the GDT properties.
  virtual void DoOperation(PinML const &pins, int operation) override; // Executes a GDT operation.

  // Waveform
  void updateSyncRefSourceProperties(PinM const &pin, const int pinNo, const SITE siteNo);
  void updateWaveformProperties(PinM const &pin, const int pinNo, const SITE siteNo);
  void applySyncRefSourceProperties(PinM const &pin);
  void applyWaveformProperties(PinM const &pin);

private:
  const bool propertyExistsAndHasNewValue(const int propertyId, PinM const &pin);

  UTL_PROPERTY_MANAGER const &viPropMgr;
  StringS selectedWfName;
};

enum PreparedWfInfoIndex {
  LoopCounts = 0,
  SampleRate = 1,
  Range = 2,
  SyncRef = 3,
  MinLevel = 4,
  MaxLevel = 5,
};

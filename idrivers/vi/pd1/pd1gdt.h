#pragma once
/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* PD1 VI GDT                                                            *
\*************************************************************************/

#include "UnisonDriver.h"

// Define the GDT class here to be used up by this physical driver
class PD1_GDT_Instrument : public UTL_GDT_INSTRUMENT
{
public:
  PD1_GDT_Instrument(UTL_PROPERTY_MANAGER const &viPropMgr, int hwType);

  ~PD1_GDT_Instrument() {
  }

  // Initializes the GDT properties.
  int Initialize();
  // Loads the enumerations and the panel XMLs
  virtual void InitializeSpecific();

protected:
  // Updates the GDT properties from the hardware.
  void GetProperties(PinML const &pins);
  // Checks for interrelated GDT properties upon user interaction.
  void CheckProperties(PinM const &pin);
  // Updates the hardware from the GDT properties.
  void ApplyProperties(PinM const &pin);
  // Executes a GDT operation.
  void DoOperation(PinML const &pins, int operation);

private:
  UTL_PROPERTY_MANAGER const &viPropMgr;
};

#pragma once
/*************************************************************************\
* (c) Copyright 2017-2017, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// This class is a generic skeleton Caldata class for HSIO.  It exists to
// provide the "isValid" method.  The actual instrument cal data are available
// through the HsioBoardCalData class.

#include "instrument_generic/caldata/CalDataCharacterizer.h"

namespace LTXC {

  const unsigned int HSIO_CAL_EXP_DAYS_LIMIT = 180;

  class HsioInstrCal : public Core::InstrCal
  {
  public:
    // singleton.
    static HsioInstrCal &reference(const Core::InstrumentInfo&, int calMode = Core::InstrCal::PREVIOUS_CALMODE);

    virtual bool isValid() const;
    double getCalDataRevision() const;

  private:

    bool isValidCheck(Core::CalData *calData, std::string& branch, int channel, std::string& fullName, int subChannel = 0) const;
    bool isValidXferCal(Core::CalData *calData) const;
    bool isValidLapisLvds(Core::CalData *calData) const;
    bool isValidPlutoDAC(Core::CalData *calData) const;
    bool isValidLevel(Core::CalData *calData) const;
    bool isValidPpmuMI(Core::CalData *calData) const;
    bool isValidPpmuFI(Core::CalData *calData) const;
    bool isValidPpmuIClamp(Core::CalData *calData) const;
    bool isValidPpmuMV(Core::CalData *calData) const;
    bool isValidPpmuFV(Core::CalData *calData) const;
    bool isValidPpmuVClamp(Core::CalData *calData) const;

    HsioInstrCal(const Core::InstrumentInfo&);
    ~HsioInstrCal();

    // Disallow copies of any kind.
    HsioInstrCal(const HsioInstrCal&);
    HsioInstrCal &operator=(const HsioInstrCal&);

    int m_slot;
  };

}

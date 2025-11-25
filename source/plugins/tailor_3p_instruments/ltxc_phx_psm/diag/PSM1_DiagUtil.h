#pragma once

/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "dev/DcvTaskBase.h"
#include "testerbus/xdb/RegTypes.h"      // XDB
#include "testerbus/manager/TesterBusIf.h"

class Psm1DiagUtil
{
public:
    Psm1DiagUtil();
    ~Psm1DiagUtil() {};

    // Find the PSM1 for each crate.  The key of the map is crate number (e.g. 0
    // or 1), and the second is the testerBus slot number where the PSM1 is
    // located in that crate.
    static std::map<int, int> & psm1CageMap();

    // Look up the testerbus Instrument object for the requested slot.
    static LTXC::Core::Instrument *getInstrumentForSlot(int slot);
    // return the PSM1 slot number associated to a given slot (GX1, HDVI, or DPIN96)
    static int GetPsm1Slot(int slot);

    static void GetPinMLFromIPinMLForPsm1Pin(
        const utl_IPinML & ipins,
        const LTXC::Core::Resource & psm1SelectedRsrc,
        PinML & pins);

    static bool CheckFingerBoard(
        const utl_IPinML& iPins,
        std::string const & fbName,
        std::string const & altFbName,
        std::string const & partNum);

private:

};

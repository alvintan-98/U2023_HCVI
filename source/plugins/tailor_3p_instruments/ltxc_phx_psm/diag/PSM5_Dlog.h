/*************************************************************************\
 * (c) Copyright 2021, Cohu, Inc.                                          *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: PSM5_Dlog.h
//
// Purpose: Parser for the DDIF POGO ring pinout from .csv file and make
//          the data available at run-time for dataloging.
//
// History:
//          08/09/2021 Anthony Thongkham  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#pragma once

#include <map>
#include <set>
#include <string>
#include "DCVDatalog.h"             // for DCV_DATALOG_DLL
#include "DcvTypedefs.h"            // for DCV::DLOG_SCALE_ENUM, etc.

// The positions or columns of the DDIF POGO ring pinout data from the spreadsheet
enum {
    instNamePos           = 0,
    slotPos               = 1,
    chanPos               = 2,
    dmdxPinNumPos         = 3,
    pogoRingSlotPos       = 4,
    pogoRingPinPos        = 5,
    pairedDmdxPinNumPos   = 6,
    pairedPogoRingSlotPos = 7,
    pairedPogoRingPinPos  = 8,
    numOfPos              = 9,
};

// The DDIF POGO ring pinout data
typedef struct {
    std::string dmdxPinNum;
    int pogoRingSlot;
    int pogoRingPin;
    std::string pairedDmdxPinNum;
    int pairedPogoRingSlot;
    int pairedPogoRingPin;
} DdifPogoRingPinout;

// pair<slot, chan>
typedef std::pair<int, int> MapKey;
typedef std::map<MapKey, DdifPogoRingPinout> DataMap;

class PSM5_Dlog {
public:
    static PSM5_Dlog &Reference(); // Get Singleton reference.

    // Set up this object with the skip psm5 flag and loadboard flag so that DLog() can use this information
    // Must be called once in ::Execute() or ::runtest() before calling DLog().
    void setup(bool skipPsm5Flag, bool loadboardFlag);

    // Reimplement the DLog function to concatenate the pinout data into the dlog message if not skipping PSM5
    bool DLog(
        int                   testINumber,
        int                   slot,
        int                   channel,
        double                value,
        double                expected,
        double                loLimit,
        double                hiLimit,
        DCV::DLOG_SCALE_ENUM  displayScaling,
        DCV::DLOG_UNIT_ENUM   baseUnit,
        const char           *comment,
        int                   numDigits = DCV::DlogDefaultPrecision,
        DCV::STDF_RATIO_ENUM  stdfRatio = DCV::STDF_RATIO_LINEAR
    );

    // Dump the pinout data based on the instrument name, slot set, and the range of channels (begin to end)
    void dump(const std::string & instName, const std::set<int> & slotSet, int beginChan, int endChan);

private:
    PSM5_Dlog(); // Singleton existence.
    ~PSM5_Dlog();

    // Remove all specified characters from the const input string
    std::string removeChars(std::string const &input, const char *chars);

    // Parse the given .csv file, and put the data into a map (dataMap).
    //    Example: parse("/path/DDIF_POGO_ring_pinout.csv");
    void parse(const std::string & filename);

    // Look for the pinout data based on the slot and chan keys
    bool get(int slot, int chan, std::string & dlogStr);

    DataMap dataMap;
    bool skipPsm5Check;
    bool isLoadboard;

    // Do not allow copies.
    PSM5_Dlog(const PSM5_Dlog&) = delete;
    PSM5_Dlog &operator=(const PSM5_Dlog&) = delete;
};


/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include <string>
#include <iostream>
#include <bits/stdc++.h> // log
#include "thor_driver/Thor/thor.h"
#include "thordlog.h"
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter

using namespace LTXC;
using namespace DCV;  //for DLOG

TMResultM ThorDlog::AccumulateResults(TMResultM &testResult, const TMResultM newResult)
{
    if (ThorRF::getInstance()->getOperationMode() == AppMode) {
        DLOG.AccumulateResults(testResult, newResult);
    } else {
        if (newResult[SITE_1] == TM_RESULT::TM_FAIL) {
            testResult[SITE_1] = TM_RESULT::TM_FAIL; // accumulate the fail result
        } else {
            // if pass and the first time, set the result to the new result (pass)
            if (testResult[SITE_1] == TM_RESULT::TM_NOTEST)
                testResult[SITE_1] = newResult[SITE_1];
        }
    }
    return testResult;
}

TMResultM ThorDlog::Value(
    const int    testID,
    const PinML& pins,
    const FloatM& testValue,
    const FloatM& lowLimit,
    const FloatM& highLimit,
    const StringS& units,
    const StringS& comment,
    const StringS& failBin)
{
    using namespace std;
    // Map key is channel name (as it appears in the dlog comment).  Second is
    // the integer channel number.  Channel numbers follow the same order
    // shown for enum THOR_PORT in thor.h.  Any order would be okay, as long
    // as it is consistent in all thor dlogs.
    typedef map<string, int> str2IntMap;
    static str2IntMap channelNameMap = {
        {"HPRF1",       HPRF1},
        {"HPRF2",       HPRF2},
        {"HPRF3",       HPRF3},
        {"HPRF4",       HPRF4},
        {"RX1",         RX1},
        {"RX2",         RX2},
        {"RX3",         RX3},
        {"RX4",         RX4},
        {"RX5",         RX5},
        {"RX6",         RX6},
        {"RX7",         RX7},
        {"RX8",         RX8},
        {"RX9",         RX9},
        {"RX10",        RX10},
        {"RX11",        RX11},
        {"RX12",        RX12},
        {"RX13",        RX13},
        {"RX14",        RX14},
        {"RX15",        RX15},
        {"RX16",        RX16},
        {"TRX1",        TRX1},
        {"TRX2",        TRX2},
        {"TRX3",        TRX3},
        {"TRX4",        TRX4},
    };

    TMResultM result(TM_NOTEST);
    if (ThorRF::getInstance()->getOperationMode() == AppMode) {
        // called from application program
        result = DLOG.Value(
            pins,
            testValue,
            lowLimit,
            highLimit,
            units,
            comment,
            failBin);
    } else {
        // called from DCV SMC+

        // construct the dlog comment
        std::string pinStr;
        int chan = 0;
        string chanName("");
        if (pins != UTL_VOID) {
            std::stringstream pinStrStream;
            pinStrStream << pins;
            pinStr = pinStrStream.str();
            size_t pos(0);
            std::string const delimiter(" = ");
            if ((pos = pinStr.find(delimiter)) != std::string::npos) {
                pinStr.erase(0, pos + delimiter.length());
            }
        }
        // A useful channel # cannot be obtained from the PinML -- it refers
        // to the RF32 pin, not the Thor pin.  For datalogging purposes, when
        // 2 or more pins are specified, log the channel number of the first
        // pin.  Use first token in the comment string as the channel name,
        // then convert to integer channel number.
        string cmt = string(static_cast<const char *>(comment));
        if (cmt.substr(0,8) == "HPRF1-RX") {
            // Special case for "HPRF1-RXn" path in checker:  use the token
            // after the hypen as the channel name.
            size_t start = 6;
            string rxport = cmt.substr(start);
            size_t pos = rxport.find_first_of(" \t");
            rxport = rxport.substr(0, pos);
            chanName = rxport;  // e.g. "RX1"
        }
        else {
            // Valid delimiters are space, hyphen, tab
            size_t pos = cmt.find_first_of(" -\t");
            if (pos != string::npos) {
                chanName = cmt.substr(0, pos);  // e.g. "TRX1 Freq 1000000" becomes TRX1
            }
        }
        chan = channelNameMap[chanName] + 1;

        std::stringstream dlogMsg;
        dlogMsg << comment;
        if (!pinStr.empty())
            dlogMsg << ", " << pinStr;

        // calculate the expectMeas from the low/high limits
        double loLimit(TR_NO_FLOAT);
        double hiLimit(TR_NO_FLOAT);
        double expectMeas(TR_NO_FLOAT);
        if (lowLimit != UTL_VOID)
            loLimit = lowLimit[SITE_1];
        if (highLimit != UTL_VOID)
            hiLimit = highLimit[SITE_1];
        if (loLimit != TR_NO_FLOAT && hiLimit != TR_NO_FLOAT)
            expectMeas = (loLimit + fabs(hiLimit - loLimit) / 2.0);

        // Get slot from the XSeries loadboard (slot 240) to get DCV datalog summary
        LTXC::Core::Resource thorRsrcs("THOR_RF");
        LTXC::Core::SlotRsrcIter slotItr(thorRsrcs);
        int const slot(slotItr.getSlotId());
        bool dlogStatus = true;

        DLOG_UNIT_ENUM dLogUnits  = DLOG_UNIT_DB;
        if (units == "dBm")
           dLogUnits = DLOG_UNIT_DBM;
        else  if (units == "dBc")    
           dLogUnits = DLOG_UNIT_DBC;

        if (SYS.TesterSimulated())
            dlogStatus = DCV::GenericDlog::DLog(
                testID,  //dlogId
                slot,    //slot
                chan,    //channel
                (expectMeas != TR_NO_FLOAT) ? expectMeas : (loLimit != TR_NO_FLOAT) ? loLimit : hiLimit, //value
                expectMeas,  //expected
                loLimit, //loLimit
                hiLimit, //hiLimit
                DCV::DLOG_SCALE_NONE, //displayScaling
                dLogUnits,  //Units
                dlogMsg.str().c_str(), //comment
                DCV::DlogDefaultPrecision,  //numDigits
                DCV::STDF_RATIO_LINEAR);
        else
            dlogStatus = DCV::GenericDlog::DLog(
                testID,  //dlogId
                slot,    //slot
                chan,    //channel
                testValue[SITE_1], //value
                expectMeas,  //expected
                loLimit, //loLimit
                hiLimit, //hiLimit
                DCV::DLOG_SCALE_NONE, //displayScaling
                dLogUnits,  //Units
                dlogMsg.str().c_str(), //comment
                DCV::DlogDefaultPrecision,  //numDigits
                DCV::STDF_RATIO_LINEAR);
        if (!dlogStatus)
            result[SITE_1] = TM_RESULT::TM_FAIL;
        else
            result[SITE_1] = TM_RESULT::TM_PASS;
    }
    return result;
}

void ThorDlog::Text(const StringS& str)
{
    std::stringstream dlogMsg;
    dlogMsg << str;
    GenericDlog::DLogTestMessage(1, dlogMsg.str().c_str());
}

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
// Module: PSM5_Dlog.cpp
//
// Purpose: Parser for the DDIF POGO ring pinout from .csv file and make
//          the data available at run-time for dataloging.
//
// History:
//          08/09/2021 Anthony Thongkham  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "PSM5_Dlog.h"
#include <math.h>
#include <iostream>
#include <fstream>
#include <set>
#include <map>
#include <boost/algorithm/string.hpp>
#include <boost/tokenizer.hpp>
#include <boost/lexical_cast.hpp>
#include "cosmlib/exception/Exceptions.h"
#include "UnisonDiag.h"
#include "genericDlog.h"
#include "UnisonPlugin.h"
#include "boost/filesystem.hpp"

using namespace std;
using namespace LTXC;

//#define SHOW_DEBUG

PSM5_Dlog::PSM5_Dlog()
{
    skipPsm5Check = false;
    isLoadboard = true;
    std::vector<std::string> diagTaskPaths = Plugin::GetDiagnosticTaskPaths("psm");
    std::string const filePath = (diagTaskPaths[0] + "/DDIF_POGO_ring_pinout.csv");
    parse(filePath.c_str());
}

//--------------------------------------------------------------------------------
PSM5_Dlog::~PSM5_Dlog() 
{
}

//--------------------------------------------------------------------------------
// Static method for access to manager.
PSM5_Dlog &PSM5_Dlog::Reference() 
{
    static PSM5_Dlog *self(new PSM5_Dlog); // Compiler assure thread-safe one-time creation.
    return *self;
}

bool PSM5_Dlog::get(int slot, int chan, std::string & dlogStr)
{
    bool found(false);
    MapKey mapKey(slot >= 32 ? (slot-32) : slot, chan);
    DataMap::iterator dataItr(dataMap.find(mapKey));
    if (dataItr != dataMap.end()) {
        found = true;
        const DdifPogoRingPinout &ddifPogoRingPinout(dataItr->second);
        std::stringstream dlogSs;
        if (isLoadboard) {
            dlogSs << " RingSlot" << ddifPogoRingPinout.pogoRingSlot
                << ".P" << ddifPogoRingPinout.pogoRingPin
                << ". DMDx Pin " << ddifPogoRingPinout.dmdxPinNum
                << ". Mate: RingSlot" << ddifPogoRingPinout.pairedPogoRingSlot
                << ".P" << ddifPogoRingPinout.pairedPogoRingPin
                << ". DMDx Pin " << ddifPogoRingPinout.pairedDmdxPinNum;
        } else {
            dlogSs << " DMDx Pin " << ddifPogoRingPinout.dmdxPinNum;
        }
        dlogStr = dlogSs.str();
    }

    return found;
}

void PSM5_Dlog::dump(const std::string & instName, const std::set<int> & slotSet, int beginChan, int endChan)
{
    for (std::set<int>::const_iterator slotItr(slotSet.cbegin()); slotItr != slotSet.cend(); ++slotItr) {
        const int slot(*slotItr);
        const int slotKey(slot >= 32 ? (slot-32) : slot);
        for (int chan(beginChan); chan <= endChan; ++chan) {
            MapKey mapKey(slotKey, chan);
            DataMap::iterator dataItr(dataMap.find(mapKey));
            std::cout << instName << " " << slot << " " << chan;
            if (dataItr != dataMap.end()) {
                const DdifPogoRingPinout &ddifPogoRingPinout(dataItr->second);
                std::cout << " RingSlot" << ddifPogoRingPinout.pogoRingSlot
                    << ".P" << ddifPogoRingPinout.pogoRingPin
                    << ". DMDx Pin " << ddifPogoRingPinout.dmdxPinNum
                    << ". Mate: RingSlot" << ddifPogoRingPinout.pairedPogoRingSlot
                    << ".P" << ddifPogoRingPinout.pairedPogoRingPin
                    << ". DMDx Pin " << ddifPogoRingPinout.pairedDmdxPinNum;
            }
            std::cout << std::endl;
        }
    };
}

// Remove all specified characters from the const input string, and return the
// result as a new string object.
std::string PSM5_Dlog::removeChars(std::string const &input, const char *chars)
{
    std::string result = input;
    // Remove unwanted chars from the buffer, one char at a time.
    for (unsigned i=0; i<strlen(chars); ++i) {
        result.erase(std::remove(result.begin(), result.end(), chars[i]), result.end());
    }

    return result;
}

void PSM5_Dlog::parse(const std::string & filename)
{
    std::ifstream istm;
    std::string buff;
    istm.open(filename, std::ifstream::in);
    bool isok = istm.is_open() || !(istm.peek() == std::ifstream::traits_type::eof());
    if (isok) {
        while (!(istm.peek() == std::ifstream::traits_type::eof())) {
            istm >> buff;
            // This seems redundant, but without it, the code below attempt to
            // read a non-existent input line, then crash.
            if (istm.peek() == std::ifstream::traits_type::eof())
                break;
            while (buff.substr(0,1) == "#")
                istm >> buff;   // skip comments
            // Remove spaces, quotes, backslash
            buff = removeChars(buff," \"\\");
#ifdef SHOW_DEBUG
            std::cout << "buff=" << buff << std::endl;
#endif

            typedef boost::tokenizer<boost::char_separator<char>> dataTokenizer;
            boost::char_separator<char> sep(" ,\t\f\v");
            dataTokenizer  tokenInput{buff, sep};
            dataTokenizer::iterator tok = tokenInput.begin();
            int idx(0);
            std::string instName;
            int slot(0);
            int chan(0);
            DdifPogoRingPinout ddifPogoRingPinout;
            for ( ; tok != tokenInput.end(); ++tok, ++idx) {
                std::string currToken = *tok;
#ifdef SHOW_DEBUG
                std::cout << "currToken=" << currToken << std::endl;
#endif
                switch (idx) {
                case instNamePos:
                    instName = currToken;
                    break;
                case slotPos:
                    if (std::isdigit(currToken[0])) {
                        slot = std::stoi(currToken);
                    } else {
                        std::stringstream error;
                        error << "Parse Error: expecting a slot to be a number but a string " << currToken;
                        DCV::GenericDlog::DLogFailMessage(0, 0, 0, error.str().c_str(), "");
                    }
                    break;
                case chanPos:
                    if (std::isdigit(currToken[0])) {
                        chan = std::stoi(currToken);
                    } else {
                        std::stringstream error;
                        error << "Parse Error: expecting a channel to be a number but a string " << currToken;
                        DCV::GenericDlog::DLogFailMessage(0, 0, 0, error.str().c_str(), "");
                    }
                    break;
                case dmdxPinNumPos:
                    ddifPogoRingPinout.dmdxPinNum = currToken;
                    break;
                case pogoRingSlotPos:
                    if (std::isdigit(currToken[0])) {
                        ddifPogoRingPinout.pogoRingSlot = std::stoi(currToken);
                    } else {
                        std::stringstream error;
                        error << "Parse Error: expecting a pogo ring slot to be a number but a string " << currToken;
                        DCV::GenericDlog::DLogFailMessage(0, 0, 0, error.str().c_str(), "");
                    }
                    break;
                case pogoRingPinPos:
                    if (std::isdigit(currToken[0])) {
                        ddifPogoRingPinout.pogoRingPin = std::stoi(currToken);
                    } else {
                        std::stringstream error;
                        error << "Parse Error: expecting a pogo ring pin to be a number but a string " << currToken;
                        DCV::GenericDlog::DLogFailMessage(0, 0, 0, error.str().c_str(), "");
                    }
                    break;
                case pairedDmdxPinNumPos:
                    ddifPogoRingPinout.pairedDmdxPinNum = currToken;
                    break;
                case pairedPogoRingSlotPos:
                    if (std::isdigit(currToken[0])) {
                        ddifPogoRingPinout.pairedPogoRingSlot = std::stoi(currToken);
                    } else {
                        std::stringstream error;
                        error << "Parse Error: expecting a paired pogo ring slot to be a number but a string " << currToken;
                        DCV::GenericDlog::DLogFailMessage(0, 0, 0, error.str().c_str(), "");
                    }
                    break;
                case pairedPogoRingPinPos:
                    if (std::isdigit(currToken[0])) {
                        ddifPogoRingPinout.pairedPogoRingPin = std::stoi(currToken);
                    } else {
                        std::stringstream error;
                        error << "Parse Error: expecting a paired pogo ring pin to be a number but a string " << currToken;
                        DCV::GenericDlog::DLogFailMessage(0, 0, 0, error.str().c_str(), "");
                    }
                    break;
                default:
                    {
                        std::stringstream error;
                        error << "Parse Error: the expected position index is between " << instNamePos
                            << " and " << pairedPogoRingPinPos << " but " << idx << ". Token is " << currToken;
                        DCV::GenericDlog::DLogFailMessage(0, 0, 0, error.str().c_str(), "");
                    }
                    break;
                }
            }

            // If idx = 0, it is an empty row and skip checking for error
            if (idx != 0 && idx != numOfPos) {
                std::stringstream error;
                error << "Parse Error: the expected number of positions is " << numOfPos << " but " << idx;
                DCV::GenericDlog::DLogFailMessage(0, 0, 0, error.str().c_str(), "");
            }

#ifdef SHOW_DEBUG
            std::cout << "instName="       << instName
                << ", slot="               << slot
                << ", chan="               << chan
                << ", dmdxPinNum="         << ddifPogoRingPinout.dmdxPinNum
                << ", pogoRingSlot="       << ddifPogoRingPinout.pogoRingSlot
                << ", pogoRingPin="        << ddifPogoRingPinout.pogoRingPin
                << ", pairedDmdxPinNum="   << ddifPogoRingPinout.pairedDmdxPinNum
                << ", pairedPogoRingSlot=" << ddifPogoRingPinout.pairedPogoRingSlot
                << ", pairedPogoRingPin="  << ddifPogoRingPinout.pairedPogoRingPin
                << std::endl;
#endif
            MapKey mapKey(slot, chan);
            DataMap::iterator dataItr(dataMap.find(mapKey));
            if (dataItr == dataMap.end()) {
                std::pair<DataMap::iterator, bool> pr;
                pr = dataMap.insert(DataMap::value_type(mapKey, ddifPogoRingPinout));
                dataItr = pr.first;
            }
        }  // while !eof
    }
    istm.close();
}

void PSM5_Dlog::setup(bool skipPsm5Flag, bool loadboardFlag)
{
    skipPsm5Check = skipPsm5Flag;
    isLoadboard = loadboardFlag;
}

bool PSM5_Dlog::DLog(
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
    int                   numDigits,
    DCV::STDF_RATIO_ENUM  stdfRatio
)
{
    std::stringstream dlogMsg;
    dlogMsg << comment;
    if (!skipPsm5Check) {
        std::string dlogStr;
        if (get(slot, channel, dlogStr)) {
            dlogMsg << dlogStr;
        } else {
            std::stringstream error;
            error << "Error: cannot find the ring pinout data from the given keys (slot " << slot << " channel " << channel << ")";
            DCV::GenericDlog::DLogFailMessage(0, 0, 0, error.str().c_str(), "");
        }
    }
    return DCV::GenericDlog::DLog(
            /* testID   */ testINumber,
            /* slot     */ slot,
            /* chan     */ channel,
            /* value    */ value,
            /* expected */ expected,
            /* loLim    */ loLimit,
            /* hiLim    */ hiLimit,
            /* scaling  */ displayScaling,
            /* units    */ baseUnit,
            /* comment  */ dlogMsg.str().c_str(),
            /* numDigits*/ numDigits,
            /* stdfRatio*/ stdfRatio);
}


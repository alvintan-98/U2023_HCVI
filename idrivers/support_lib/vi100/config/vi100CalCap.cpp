/*************************************************************************\
 * (c) Copyright 2010-2011 LTX-Credence Inc, unpublished work.             *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *
 *   reproduction is prohibited unless authorized in writing by an officer *
 *   of LTX-Credence.  All Rights Reserved.                                *
 \*************************************************************************/
#include "cap/worker/driver/CapDriverCapability.h"
#include <iomanip>

#include <testerbus/capconnect/ResourceCap.h>
#include <testerbus/resource/SlotRsrcIter.h>
#include "testerbus/manager/InstrumentTable.h"
#include <cosmlib/exception/Exceptions.h>

#include <stdlib.h>
#include <iostream>
#include <string>
#include <map>

#include "vi100CalData.h"

using namespace LTXC;
using namespace LTXC::PHX_VI100;
//using namespace UTL;
using namespace std;

namespace
{
////////////////////////////////////////////////////////////////////////////////
//
class CapService: public Cosmos::CapDriver
{

    ~CapService();  // Only deleted by base-class definition.
    CapService();

    ////////////////////////////////////////////////////////////////////////////
    // The CAP interfaces:
    void execCmd(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);

public:
    // All access is thru registered cap interface which is managed by our Factory which is only object with access.
    class Factory: public Cosmos::CapFactory
    {
    public:
        Factory();  // Only supported as singleton, exception otherwise.
        ~Factory();

        const Cosmos::CapImpl::DriverDesc &getDescription() const;
        CapService *driverTokenHandler(Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);

        void doInit(Cosmos::CapContext&);
        void doReset(Cosmos::CapContext&);

    private:
        // Disallow any copies.
        Factory(const Factory&);
        Factory &operator=(const Factory&);
    };

private:
    // Disallow copies of any kind.
    CapService(const CapService&);
    CapService &operator=(const CapService&);
};

////////////////////////////////////////////////////////////////////////////////
//
const Cosmos::Token _capArea("Hw.VI100.CAL");

Cosmos::CapImpl::DriverDesc _capDescription("Provides access to VI100 calibration tables.");
Cosmos::CapImpl::CallbackToken tExecCmd("execCmd", "");
CapService::Factory _capFactory;  // Instantiate (register) the UtlPin     factory.

////////////////////////////////////////////////////////////////////////////////
//
CapService::Factory::Factory() :
    CapFactory(_capArea.str())
{
    if (this != &_capFactory)
    COSMOS_THROW(Cosmos::RuntimeError, "CapFactory only supports singleton existence.", "Multiple existence requested");

    // Register our callbacks.
    add(new Cosmos::CapDriverSCallback<CapService, CapService::Factory>(tExecCmd, this, &CapService::execCmd, 0));
}

////////////////////////////////////////////////////////////////////////////////
//
CapService::Factory::~Factory()
{
    // Intentionally left blank
}

////////////////////////////////////////////////////////////////////////////////
//
void CapService::Factory::doInit(Cosmos::CapContext&)
{
    // Intentionally left blank
}

////////////////////////////////////////////////////////////////////////////////
//
void CapService::Factory::doReset(Cosmos::CapContext&)
{
    // Intentionally left blank
}

////////////////////////////////////////////////////////////////////////////////
//
const Cosmos::CapImpl::DriverDesc &CapService::Factory::getDescription() const
{
    return _capDescription;
}

////////////////////////////////////////////////////////////////////////////////
//
CapService *CapService::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*)
{
    CapService *dvr(static_cast<CapService*>(cxt.getDriver(this)));
    if (!dvr) cxt.setDriver(this, dvr = new CapService());
    return dvr;
}

////////////////////////////////////////////////////////////////////////////////
//
CapService::CapService() :
    CapDriver(_capFactory)
{
    // Intentionally left blank
}

////////////////////////////////////////////////////////////////////////////////
//
CapService::~CapService()
{
    // Intentionally left blank
}


////////////////////////////////////////////////////////////////////////////////
//
using namespace std;

typedef map<string, string> Pairs;

#ifdef UNUSED_CODE
void displayPairs(Pairs pairs)
{
    for (Pairs::iterator it = pairs.begin(); it != pairs.end(); ++it)
    {
        string key = it->first;
        string value = it->second;
        if (value.empty())
        {
            printf("%8s\n", key.c_str());
        }
        else
        {
            printf("%8s = %8s\n", key.c_str(), value.c_str());
        }
    }
}
#endif // UNUSED_CODE
//-----------------------------------------------------------------------------
void parseSpaces(string::iterator& it, string::iterator& end)
{
    if (it != end)
    {
        if (isspace(*it))
        {
            parseSpaces(++it, end);
        }
    }
}

//-----------------------------------------------------------------------------
void parseDelim(string::iterator& it, string::iterator& end)
{
    if (it != end)
    {
        char ch = *it;
        if (isspace(ch) or ch == ';')
        {
            ++it;
        }
    }
}
//-----------------------------------------------------------------------------
string parseValue(string::iterator& it, string::iterator& end)
{
    string str;

    if (it != end and not (isalnum(*it) or *it == '-' or *it == '_' or *it == '.' or *it == ','))

    {
        printf("Parsing error: unexpected character \"%c\" detected, when value is expected\n", *it);
        throw(0);
    }

    while (it != end and (isalnum(*it) or *it == '-' or *it == '.'))
    {
        str += *it++;
    }

    parseSpaces(it, end);

    if (*it == ',')
    {
        str += ',';
        parseSpaces(++it, end);
        str += parseValue(it, end);
    }

    return str;
}

//-----------------------------------------------------------------------------
string parseKey(string::iterator& it, string::iterator& end)
{
    string str;
    if (it != end and not (isalpha(*it) or *it == '-'))
    {
        printf("Parsing error: unexpected character \"%c\" detected, when key is expected\n", *it);
        throw(0);
    }
    while (it != end and (isalnum(*it) or *it == '-'))
    {
        str += *it++;
    }
    return str;
}
//-----------------------------------------------------------------------------
void parsePair(Pairs& pairs, string::iterator& it, string::iterator& end)
{
    string key;
    string value;
    if (it != end)
    {
        key = parseKey(it, end);
    }
    if (!key.empty())
    {
        parseSpaces(it, end);
        if (it != end)
        {
            if (*it == '=')
            {
                parseSpaces(++it, end);
                value = parseValue(it, end);
            }
        }
        pairs[key] = value.c_str();
    }
}
//-----------------------------------------------------------------------------
void parsePairs(Pairs& pairs, string::iterator& it, string::iterator& end)
{
    while (it != end)
    {
        parseSpaces(it, end);
        parsePair(pairs, it, end);
        parseDelim(it, end);
        parsePairs(pairs, it, end);
    }
}
//-----------------------------------------------------------------------------
Pairs parsePairs(string str)
{
    Pairs pairs;
    string::iterator begin = str.begin();
    string::iterator end = str.end();

    try
    {
        parsePairs(pairs, begin, end);
    }
    catch (int)
    {
        pairs.clear();
    }

    return pairs;
}


////////////////////////////////////////////////////////////////////////////////
//
void usage()
{
    printf("Usage:\n");
    printf("    help               - displays this help\n");
    printf("    all                - displays cal table for all VI100 slots\n");
    printf("    slot=a             - displays cal table for slot a\n");
    printf("    branch=b           - displays cal table for branch b\n");
    printf("    slot=a branch=b    - displays cal table for slot a and branch b\n");
    printf("\n");
    printf("        Where valid branch b are : dac[.fv, .fi, .fiCmrr]\n");
    printf("                                   adc[.mi, .miCmrr, .mv, .diffmv, .diffmvCmrr]\n");
    printf("            e.g., dac, dac.fv\n");
    printf("                  adc, adc.mi\n");
    printf("\n");
}

void CapService::execCmd(const Cosmos::Token& tkn, const std::string &val, Cosmos::CapContext&, bool)
{
    int slot = 0;
    string type;

    bool help = true;
    Pairs pairs = parsePairs(val);

    for (Pairs::iterator it = pairs.begin(); it != pairs.end(); ++it)
    {
        string key = it->first;
        string value = it->second;

        if (key.compare("help") == 0) help = true;
        else if (key.compare("all") == 0) { help = false; slot = 0, type = string(); }
        else if (key.compare("slot") == 0) { help = false; slot = atoi(value.data()); }
        else if (key.compare("branch") == 0) { help = false; type = value; }
        else if (key.compare("-capport") == 0) continue; // ignore the -capport key
        else
        {
            cout << "Unrecognized key " << "\"" << key << "\"." << endl;
        }
    }
    if (help)
    {
        usage();
        return;
    }

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    const Core::Resource rsrcVI100_16("VI100_16");
    const Core::Resource rsrcVI100_32("VI100_32");
    for(int hwType = 0; hwType < 2; hwType++) {
        Core::Resource rsrc;
        if(hwType == 0)
            rsrc += rsrcVI100_16;
        else
            rsrc += rsrcVI100_32;
        if(rsrc.empty())
            continue;
        for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr)
        {
            int const resSlot(sItr.getSlotId());
            if ((slot == 0) || (slot == resSlot))
            {
                Core::HWContext::ResourcePusher pushit(hwc, *sItr);
                Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(resSlot));
                VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));
                if (type.empty())                                        { calData.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
                else if (type.compare("dac") == 0)                       { calData.dac.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
                else if (type.compare("dac.fv") == 0)                    { calData.dac.fv.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
                else if (type.compare("dac.fi") == 0)                    { calData.dac.fi.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
                else if (type.compare("dac.fiCmrrL") == 0)               { calData.dac.fiCmrrL.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
                else if (type.compare("dac.fiCmrrH") == 0)               { calData.dac.fiCmrrH.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
                else if (type.compare("adc") == 0)                       { calData.adc.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
                else if (type.compare("adc.mi") == 0)                    { calData.adc.mi.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
                else if (type.compare("adc.miCmrrL") == 0)               { calData.adc.miCmrrL.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
                else if (type.compare("adc.miCmrrH") == 0)               { calData.adc.miCmrrH.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
                else if (type.compare("adc.mv") == 0)                    { calData.adc.mv.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
                else if (type.compare("adc.diffmv") == 0)                { calData.adc.diffmv.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
                else if (type.compare("adc.diffmvCmrrL") == 0)           { calData.adc.diffmvCmrrL.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
                else if (type.compare("adc.diffmvCmrrH") == 0)           { calData.adc.diffmvCmrrH.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
                else if (type.compare("dac.vClampH") == 0)               { calData.dac.vClampH.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
                else if (type.compare("dac.vClampL") == 0)               { calData.dac.vClampL.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
                else if (type.compare("dac.iClampSrc") == 0)             { calData.dac.iClampSrc.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
                else if (type.compare("dac.iClampSnk") == 0)             { calData.dac.iClampSnk.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
                else if (type.compare("dac.iClampCmrrL") == 0)           { calData.dac.iClampCmrrL.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
                else if (type.compare("dac.iClampCmrrH") == 0)           { calData.dac.iClampCmrrH.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
                else if (type.compare("rail") == 0)                      { calData.rail.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
                else if (type.compare("rail.railPos") == 0)              { calData.rail.railPos.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
                else if (type.compare("rail.railNeg") == 0)              { calData.rail.railNeg.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
                else
                {
                    cout << "Unrecognized branch=" << type << "." << endl;
                }
            }
        }
    }
}
////////////////////////////////////////////////////////////////////////////////
// namespace
}

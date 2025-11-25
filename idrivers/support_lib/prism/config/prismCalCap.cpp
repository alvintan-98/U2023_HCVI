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

#include "prismBoardCalData.h"

using namespace LTXC;
using namespace LTXC::PHX_PRISM;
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
const Cosmos::Token _capArea("Hw.PRISM.CAL");

Cosmos::CapImpl::DriverDesc _capDescription("Provides access to PRISM calibration tables.");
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
    printf("    all                - displays cal table for all PRISM slots\n");
    printf("    slot=a             - displays cal table for slot a\n");
    printf("    branch=b           - displays cal table for branch b\n");
    printf("    slot=a branch=b    - displays cal table for slot a and branch b\n");
    printf("\n");
    printf("        Where valid branch b are : digitizer[.dc[.adc, .vcm[.hizdiff, .hizsep, .hizsen, .termdiff, .termsep, .termsen]]]\n");
    printf("                                   source[.dc[.vos, .asf, .vcm[.data]]]\n");
    printf("            e.g., digitizer, digitizer.dc, digitizer.dc.adc, digitizer.dc.adc.hizdiff\n");
    printf("                  source, source.dc, source.dc.vos, source.dc.vos.data\n");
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
    Core::Resource rsrc("PRISM_DSP");
    for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr)
    {
        int const resSlot(sItr.getSlotId());
        if ((slot == 0) || (slot == resSlot))
        {
            Core::HWContext::ResourcePusher pushit(hwc, *sItr);
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(resSlot));
            PRISMBoardCalData &calData(PRISMBoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));
            if (type.empty())                                        { calData.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
            else if (type.compare("digitizer") == 0)                 { calData.digitizer.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
            else if (type.compare("digitizer.dc") == 0)              { calData.digitizer.dc.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
            else if (type.compare("digitizer.dc.adc") == 0)          { calData.digitizer.dc.adc.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
            else if (type.compare("digitizer.dc.adc.hizdiff") == 0)  { calData.digitizer.dc.adc.hizdiff.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
            else if (type.compare("digitizer.dc.adc.hizsep") == 0)   { calData.digitizer.dc.adc.hizsep.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
            else if (type.compare("digitizer.dc.adc.hizsen") == 0)   { calData.digitizer.dc.adc.hizsen.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
            else if (type.compare("digitizer.dc.adc.termdiff") == 0) { calData.digitizer.dc.adc.termdiff.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
            else if (type.compare("digitizer.dc.adc.termsep") == 0)  { calData.digitizer.dc.adc.termsep.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
            else if (type.compare("digitizer.dc.adc.termsen") == 0)  { calData.digitizer.dc.adc.termsen.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
            else if (type.compare("digitizer.dc.vcm") == 0)          { calData.digitizer.dc.vcm.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
            else if (type.compare("digitizer.dc.vcm.hizdiff") == 0)  { calData.digitizer.dc.vcm.hizdiff.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
            else if (type.compare("digitizer.dc.vcm.hizsep") == 0)   { calData.digitizer.dc.vcm.hizsep.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
            else if (type.compare("digitizer.dc.vcm.hizsen") == 0)   { calData.digitizer.dc.vcm.hizsen.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
            else if (type.compare("digitizer.dc.vcm.termdiff") == 0) { calData.digitizer.dc.vcm.termdiff.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
            else if (type.compare("digitizer.dc.vcm.termsep") == 0)  { calData.digitizer.dc.vcm.termsep.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
            else if (type.compare("digitizer.dc.vcm.termsen") == 0)  { calData.digitizer.dc.vcm.termsen.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
            else if (type.compare("source") == 0)                    { calData.source.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
            else if (type.compare("source.dc") == 0)                 { calData.source.dc.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
            else if (type.compare("source.dc.vos") == 0)             { calData.source.dc.vos.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
            else if (type.compare("source.dc.vos.data") == 0)        { calData.source.dc.vos.data.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
            else if (type.compare("source.dc.asf") == 0)             { calData.source.dc.asf.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
            else if (type.compare("source.dc.asf.data") == 0)        { calData.source.dc.asf.data.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
            else if (type.compare("source.dc.vcm") == 0)             { calData.source.dc.vcm.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
            else if (type.compare("source.dc.vcm.data") == 0)        { calData.source.dc.vcm.data.displayHwCal(std::cout, true /*checkFlags*/, hwc); }
            else
            {
                cout << "Unrecognized branch=" << type << "." << endl;
            }
        }
    }
}
////////////////////////////////////////////////////////////////////////////////
// namespace
}

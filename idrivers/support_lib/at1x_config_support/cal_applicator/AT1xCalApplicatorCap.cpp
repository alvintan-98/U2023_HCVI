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

#include <stdlib.h>
#include <iostream>
#include <string>
#include <map>

#include "AT1xCalApplicatorMrg.h"


using namespace LTXC;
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
const Cosmos::Token _capArea("AT1x.CAL");

Cosmos::CapImpl::DriverDesc _capDescription("Provides access AT1x calibration tables.");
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
}

////////////////////////////////////////////////////////////////////////////////
//
void CapService::Factory::doInit(Cosmos::CapContext&)
{
}

////////////////////////////////////////////////////////////////////////////////
//
void CapService::Factory::doReset(Cosmos::CapContext&)
{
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
}

////////////////////////////////////////////////////////////////////////////////
//
CapService::~CapService()
{
}


////////////////////////////////////////////////////////////////////////////////
//
using namespace std;

typedef map<string, string> Pairs;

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
    printf("    help        - displays this help\n");
    printf("    all         - displays cal table for all slots, pins\n");
    printf("    slot=a      - displays cal table for slot a\n");
    printf("    slot=a ch=b - displays cal table for slot a, channel b\n");
    printf("\n");
}

void CapService::execCmd(const Cosmos::Token& tkn, const std::string &val, Cosmos::CapContext&, bool)
{
    int slot = 0;
    int channel = 0;
    bool dumpAll = false;
    int calType(AT1x::AT1xCalApplicator::timingCal | AT1x::AT1xCalApplicator::dcCal);  // default both timingCal and dcCal

    Pairs pairs = parsePairs(val);

    if (pairs.size() == 0)
    {
        usage();
        return;
    }
    else
    {
        for (Pairs::iterator it = pairs.begin(); it != pairs.end(); ++it)
        {
            string key = it->first;
            string value = it->second;

            if (key.compare("help") == 0) usage();
            else if (key.compare("all") == 0) dumpAll = true;
            else if (key.compare("slot") == 0) slot = atoi(value.data());
            else if (key.compare("ch") == 0) channel = atoi(value.data());
            else if (key.compare("type") == 0)
            {
                if (value.compare("timing") == 0) calType = AT1x::AT1xCalApplicator::timingCal;
                else if (value.compare("dc") == 0) calType = AT1x::AT1xCalApplicator::dcCal;
                else if (value.compare("all") == 0) calType = AT1x::AT1xCalApplicator::timingCal | AT1x::AT1xCalApplicator::dcCal;
                else
                {
                    cout << "Unrecognized type value" << "\"" << value << "\"." << endl;
                    return;
                }
            }
            else
            {
                cout << "Unrecognized key " << "\"" << key << "\"." << endl;
                return;
            }
        }
    }

    AT1xCalApplicatorMrg* instance = AT1xCalApplicatorMrg::getInstance();
    if (dumpAll) instance->dump(calType);
    else if (slot > 0 && channel > 0) instance->dump(slot, channel, calType);
    else instance->dump(slot, calType);
}
////////////////////////////////////////////////////////////////////////////////
// namespace
}

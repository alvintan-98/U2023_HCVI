/*************************************************************************\
* (c) Copyright 2020-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, have no license to use or exploit this               *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "cap/worker/driver/CapDriverCapability.h"
#include <iomanip>

#include <testerbus/capconnect/ResourceCap.h>
#include <cosmlib/exception/Exceptions.h>

#include <stdlib.h>
#include <iostream>
#include <string>
#include <map>

#include "PD3xCalDumper.h"
#include "PD3xCalDumperMrg.h"

using namespace LTXC;
using namespace LTXC::PHX_PD3x;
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
    const Cosmos::Token _capArea("PD3x.CAL");

    Cosmos::CapImpl::DriverDesc _capDescription("Provides access PD3x calibration tables.");
    Cosmos::CapImpl::CallbackToken tExecCmd("execCmd", "");
    CapService::Factory _capFactory;  // Instantiate (register) the UtlPin     factory.

    ////////////////////////////////////////////////////////////////////////////////
    //
    CapService::Factory::Factory() : CapFactory(_capArea.str())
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
        if (!dvr)
            cxt.setDriver(this, dvr = new CapService());
        return dvr;
    }

    ////////////////////////////////////////////////////////////////////////////////
    //
    CapService::CapService() : CapDriver(_capFactory)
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

    // void displayPairs(Pairs pairs)
    // {
    //     for (Pairs::iterator it = pairs.begin(); it != pairs.end(); ++it) {
    //         string key = it->first;
    //         string value = it->second;
    //         if (value.empty())
    //             printf("%8s\n", key.c_str());
    //         else
    //             printf("%8s = %8s\n", key.c_str(), value.c_str());
    //     }
    // }

    //-----------------------------------------------------------------------------
    void parseSpaces(string::iterator& it, string::iterator& end)
    {
        if (it != end) {
            if (isspace(*it))
                parseSpaces(++it, end);
        }
    }

    //-----------------------------------------------------------------------------
    void parseDelim(string::iterator& it, string::iterator& end)
    {
        if (it != end) {
            char ch = *it;
            if (isspace(ch) or ch == ';')
                ++it;
        }
    }

    //-----------------------------------------------------------------------------
    string parseValue(string::iterator& it, string::iterator& end)
    {
        string str;

        if (it != end and not (isalnum(*it) or *it == '-' or *it == '_' or *it == '.' or *it == ',')) {
            printf("Parsing error: unexpected character \"%c\" detected, when value is expected\n", *it);
            throw(0);
        }

        while (it != end and (isalnum(*it) or *it == '-' or *it == '.'))
            str += *it++;

        parseSpaces(it, end);

        if (*it == ',') {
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
        if (it != end and not (isalpha(*it) or *it == '-')) {
            printf("Parsing error: unexpected character \"%c\" detected, when key is expected\n", *it);
            throw(0);
        }
        while (it != end and (isalnum(*it) or *it == '-'))
            str += *it++;
        return str;
    }

    //-----------------------------------------------------------------------------
    void parsePair(Pairs& pairs, string::iterator& it, string::iterator& end)
    {
        string key;
        string value;
        if (it != end)
            key = parseKey(it, end);
        if (!key.empty()) {
            parseSpaces(it, end);
            if (it != end) {
                if (*it == '=') {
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
        while (it != end) {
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

        try {
            parsePairs(pairs, begin, end);
        }
        catch (int) {
            pairs.clear();
        }
        return pairs;
    }

    ////////////////////////////////////////////////////////////////////////////////
    //
    void usage()
    {
        printf("Usage:\n");
        printf("    help         - displays this help\n");
        printf("    all  - displays cal table for all slots and pins\n");
        printf("    slot=a - displays cal table for slot a\n");
        printf("    r=a - displays cal table for rail a (r0 or r1)\n");
        printf("        (r is a string parameter)\n");
        printf("    Dac  - displays cal table for all channel Dacs\n");
        printf("    slot=a r=b - displays cal table for slot a and rail b (r1 or r0)\n");
        printf("    slot=a ch=b - displays cal table for slot a and channel b\n");
        printf("    Dac slot=a - displays cal table for Channel Dac at a specified slot a\n");
        printf("    slot=a r=b ch=c - displays cal table for slot a, rail b (r1 or r0), and channel c\n");
        printf("    Dac slot=a ch=b - displays cal table for Channel Dac at a specified slot a and channel b\n");
        printf("\n");
    }

    void CapService::execCmd(const Cosmos::Token& tkn, const std::string &val, Cosmos::CapContext&, bool)
    {
        int slot(-1);
        int channel(0);
        std::string rail = "";
        bool dumpAll(false);
        bool dumpDac(false);

        Pairs pairs = parsePairs(val);

        if (pairs.size() == 0) {
            usage();
            return;
        } else {
            for (Pairs::iterator it = pairs.begin(); it != pairs.end(); ++it) {
                string key = it->first;
                string value = it->second;

                if (key.compare("help") == 0)
                    usage();
                else if (key.compare("all") == 0)
                    dumpAll = true;
                else if (key.compare("slot") == 0)
                    slot = atoi(value.data());
                else if (key.compare("r") == 0)
                    rail = value.data();
                else if (key.compare("ch") == 0)
                    channel = atoi(value.data());
                else if (key.compare("Dac") == 0)
                    dumpDac = true;
                else {
                    cout << "Unrecognized key " << "\"" << key << "\"." << endl;
                    usage();
                    return;
                }
            }
        }

        PD3xCalDumperMrg* instance = PD3xCalDumperMrg::getInstance();
        if (dumpAll)
            instance->dump();
        
        //3 parameters set
        else if (slot >= 0 && channel > 0 && (rail.compare(PHX_PD3x::rail_0)==0 || rail.compare(PHX_PD3x::rail_1)==0))
            instance->dump(slot, rail, channel);
        else if (slot >= 0 && channel > 0 && dumpDac)
            instance->dumpChannelDac(slot, channel);
            
        //2 parameters set
        else if (slot >= 0 && (rail.compare(PHX_PD3x::rail_0)==0 || rail.compare(PHX_PD3x::rail_1)==0))
            instance->dump(slot, rail);
        else if (slot >= 0 && channel > 0)
            instance->dump(slot, channel);
        else if (slot > 0 && dumpDac)
            instance->dumpChannelDac(slot, -1);
        else if (channel > 0 && (rail.compare(PHX_PD3x::rail_0)==0 || rail.compare(PHX_PD3x::rail_1)==0))
            usage();
            
        //1 parameter set
        else if ((rail.compare(PHX_PD3x::rail_0)==0 || rail.compare(PHX_PD3x::rail_1)==0))
            instance->dump(rail);
        else if (slot >= 0)
            instance->dump(slot);
        else if (dumpDac)
            instance->dumpChannelDac(-1);
        else
            ;//No op
    }
}; // namespace

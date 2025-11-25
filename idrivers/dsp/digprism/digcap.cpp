/*************************************************************************\
 * (c) Copyright 2018-2019 LTX-Credence Inc, unpublished work.             *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *
 *   reproduction is prohibited unless authorized in writing by an officer *
 *   of LTX-Credence.  All Rights Reserved.                                *
 \*************************************************************************/
#include "cap/worker/driver/CapDriverCapability.h"
#include <iomanip>

#include <testerbus/capconnect/ResourceCap.h>
#include <cosmlib/exception/Exceptions.h>
#include <ShmemMutex.h>

#include <iostream>
#include <string>
#include <map>

#include "digprism.h"
#include "support_lib/prism/idriver/prismSupport.h"

using namespace LTXC;
using namespace UTL;
using namespace std;

namespace
{
    // ---------------------------------------------------------------------------

    class CapService: public Cosmos::CapDriver {
    private:
        CapService();
        ~CapService();  // Only deleted by base-class definition.

        ////////////////////////////////////////////////////////////////////////////
        // The CAP interfaces:
        void execCmd(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);

    public:
        // All access is thru registered cap interface which is managed by our Factory which is only object with access.
        class Factory: public Cosmos::CapFactory {
        public:
            Factory();  // Only supported as singleton, exception otherwise.
            ~Factory();

            const Cosmos::CapImpl::DriverDesc &getDescription() const;
            CapService *driverTokenHandler(Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);

            void doInit(Cosmos::CapContext&);
            void doReset(Cosmos::CapContext&);

        private:
            // Disallow any copies.
            Factory(const Factory&) = delete;
            Factory &operator=(const Factory&) = delete;
        };

    private:
        // Disallow copies of any kind.
        CapService(const CapService&) = delete;
        CapService &operator=(const CapService&) = delete;
    };

    // ---------------------------------------------------------------------------

    const Cosmos::Token _capArea("Hw.PRISM.DIG");
    Cosmos::CapImpl::DriverDesc _capDescription("Provides access PRISM.DIG build in dumper.");
    Cosmos::CapImpl::CallbackToken tExecCmd("execCmd", "");
    CapService::Factory _capFactory;  // Instantiate (register)

    // ---------------------------------------------------------------------------

    CapService::Factory::Factory() :
        CapFactory(_capArea.str())
    {
        if (this != &_capFactory)
            COSMOS_THROW(Cosmos::RuntimeError, "CapFactory only supports singleton existence.", "Multiple existence requested");

        // Register our callbacks.
        add(new Cosmos::CapDriverSCallback<CapService, CapService::Factory>(tExecCmd, this, &CapService::execCmd, 0));
    }

    // ---------------------------------------------------------------------------

    CapService::Factory::~Factory()
    {
        // Intentionally left blank
    }

    // ---------------------------------------------------------------------------

    void CapService::Factory::doInit(Cosmos::CapContext&)
    {
        // Intentionally left blank
    }

    // ---------------------------------------------------------------------------

    void CapService::Factory::doReset(Cosmos::CapContext&)
    {
        // Intentionally left blank
    }

    // ---------------------------------------------------------------------------

    const Cosmos::CapImpl::DriverDesc &CapService::Factory::getDescription() const
    {
        return _capDescription;
    }

    // ---------------------------------------------------------------------------

    CapService *CapService::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*)
    {
        CapService *dvr(static_cast<CapService*>(cxt.getDriver(this)));
        if (!dvr) cxt.setDriver(this, dvr = new CapService());
        return dvr;
    }

    // ---------------------------------------------------------------------------

    CapService::CapService() :
        CapDriver(_capFactory)
    {
        // Intentionally left blank
    }

    // ---------------------------------------------------------------------------

    CapService::~CapService()
    {
        // Intentionally left blank
    }

    // ---------------------------------------------------------------------------

    using namespace std;
    typedef map<string, string> Pairs;

    // ---------------------------------------------------------------------------

    void parseSpaces(string::iterator& it, string::iterator& end)
    {
        if (it != end) {
            if (isspace(*it)) {
                parseSpaces(++it, end);
            }
        }
    }

    // ---------------------------------------------------------------------------

    void parseDelim(string::iterator& it, string::iterator& end)
    {
        if (it != end) {
            char ch = *it;
            if (isspace(ch) or ch == ';') {
                ++it;
            }
        }
    }

    // ---------------------------------------------------------------------------

    string parseValue(string::iterator& it, string::iterator& end)
    {
        string str;

        if (it != end and not (isalnum(*it) or *it == '-' or *it == '_' or *it == '.' or *it == ',')) {
            printf("Parsing error: unexpected character \"%c\" detected, when value is expected\n", *it);
            throw(0);
        }

        while (it != end and (isalnum(*it) or *it == '-' or *it == '.')) {
            str += *it++;
        }

        parseSpaces(it, end);

        if (*it == ',') {
            str += ',';
            parseSpaces(++it, end);
            str += parseValue(it, end);
        }

        return str;
    }

    // ---------------------------------------------------------------------------

    string parseKey(string::iterator& it, string::iterator& end)
    {
        string str;
        if (it != end and not (isalpha(*it) or *it == '-')) {
            printf("Parsing error: unexpected character \"%c\" detected, when key is expected\n", *it);
            throw(0);
        }
        while (it != end and (isalnum(*it) or *it == '-')) {
            str += *it++;
        }
        return str;
    }

    // ---------------------------------------------------------------------------

    void parsePair(Pairs& pairs, string::iterator& it, string::iterator& end)
    {
        string key;
        string value;
        if (it != end) {
            key = parseKey(it, end);
        }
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

    // ---------------------------------------------------------------------------

    void parsePairs(Pairs& pairs, string::iterator& it, string::iterator& end)
    {
        while (it != end) {
            parseSpaces(it, end);
            parsePair(pairs, it, end);
            parseDelim(it, end);
            parsePairs(pairs, it, end);
        }
    }

    // ---------------------------------------------------------------------------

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

    // ---------------------------------------------------------------------------

    void usage()
    {
        printf("Usage:\n");
        printf("    help                     - displays this help\n");
        printf("    setup                    - displays DIG channel setup\n");
        printf("    property=id              - displays DIG property id details\n");
        printf("    digDebugFlags=hex_value  - set the DIG debug flags based on supplied hex_value\n");
        printf("                               hex_value=0x1: Do not apply AC Calibration\n");
        printf("                               hex_value=0x2: Show debug for waveform data readback\n");
        printf("    digCoefficients=value    - set the DIG AC cal factors based on supplied comma separated values\n");
        printf("                               value=[channel,range,c0,c1,c2,...,c511 | dump]\n");
        printf("                               where channel is 1 through 8, range is 1 through 4 (1=1x, 2=2x, 3=5x, 4=10x), and c0..c511 are floating-point coefficients\n");
        printf("                               value=dump prints out all coefficients for all channels\n");
        printf("    hotSwitchDetect=value    - value=1: enables warning messages for both AWG/DIG in cases where MEMs switches are used while DACs are programmed to non-zero\n");
        printf("                               value=0: disables these warning messages (default state)\n");
        printf("                               note: this utility cannot be used in conjunction with data sequencer\n");
        printf("\n");
    }

    // ---------------------------------------------------------------------------

    void chSetupDump()
    {
        DigCapDriver::DumpChannelSetup();
    }

    // ---------------------------------------------------------------------------

    void propDump(std::string propId)
    {
        DigCapDriver::DumpProperty(propId);
    }

    // ---------------------------------------------------------------------------

    void setupDigDebugFlags(std::string value)
    {
        DigCapDriver::SetupDigDebugFlags(value);
    }

    // ---------------------------------------------------------------------------

    void setupDigCoefficients(std::string value)
    {
        if (value == "dump")
            DigCapDriver::DumpDigCoefficients();
        else
            DigCapDriver::SetupDigCoefficients(value);
    }

    // ---------------------------------------------------------------------------

    void setupHotSwitchDetection(std::string value)
    {
        if (value == "1")
            PHX_PRISM::PrismSupport::EnableHotSwitchDetection();
        else
            PHX_PRISM::PrismSupport::DisableHotSwitchDetection();
    }

    // ---------------------------------------------------------------------------

    void CapService::execCmd(const Cosmos::Token& tkn, const std::string &val, Cosmos::CapContext&, bool)
    {
        SharedMemory::lock shm;

        bool help = true;
        Pairs pairs = parsePairs(val);

        for (Pairs::iterator it = pairs.begin(); it != pairs.end(); ++it) {
            string key = it->first;
            string value = it->second;

            if (key.compare("help") == 0) help = true;
            else if (key.compare("setup") == 0) { help = false; chSetupDump(); }
            else if (key.compare("property") == 0) { help = false; propDump(value); }
            else if (key.compare("digDebugFlags") == 0) { help = false; setupDigDebugFlags(value); }
            else if (key.compare("digCoefficients") == 0) { help = false; setupDigCoefficients(value); }
            else if (key.compare("hotSwitchDetect") == 0) { help = false; setupHotSwitchDetection(value); }
            else if (key.compare("-capport") == 0) continue; // ignore the -capport key
            else
            {
                cout << "Unrecognized key " << "\"" << key << "\"." << endl;
            }
        }
        if (help) {
            usage();
            return;
        }
    }
} // namespace

/*************************************************************************\
 * (c) Copyright 2018-2019 LTX-Credence Inc, unpublished work.             *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *
 *   reproduction is prohibited unless authorized in writing by an officer *
 *   of LTX-Credence.  All Rights Reserved.                                *
 \*************************************************************************/

#include <iomanip>
#include <iostream>
#include <map>
#include <string>
#include "awgprism.h"
#include "core/testerbus/capconnect/ResourceCap.h"
#include "cosmos/cap/worker/driver/CapDriverCapability.h"
#include "cosmos/cosmlib/exception/Exceptions.h"
#include "ShmemMutex.h"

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

    const Cosmos::Token _capArea("Hw.PRISM.AWG");
    Cosmos::CapImpl::DriverDesc _capDescription("Provides access PRISM.AWG build in dumper.");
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
        printf("    setup                    - displays AWG channel setup\n");
        printf("    property=id              - displays AWG property id details\n");
        printf("    awgDebugFlags=hex_value  - set the AWG debug flags based on supplied hex_value\n");
        printf("                               hex_value=0x1: Do not apply AC calibration\n");
        printf("                               hex_value=0x2: Show debug for amplitude before/after AC calibration\n");
        printf("    awgCoefficients=value    - set the AWG 3rd order polynomial coefficients based on supplied comma separated values\n");
        printf("                               value=[channel, range, c0, c1, c2, c3 | dump]\n");
        printf("                               where channel is 1 through 8, range is 1 through 4 (1=20dB, 2=6dB, 3=Bypass, 4=Disconnect), and c0/c1/c2/c3 are the floating-point coefficients\n");
        printf("                               value=dump prints out all coefficients for all channels\n");
        printf("                               ex: prismcap awgCoefficients=2, 3, 0.1, 0.2, 0.3, 0.4\n");
        printf("                               ex: prismcap awgCoefficients=dump\n");
        printf("    startTO=dec_value        - set the AWG Start timeout in uS based on dec_value\n");
        printf("    tagDelay=dec_value       - set the AWG GetTag(dec_value) tag delay to use in uS\n");
        printf("\n");
    }

    // ---------------------------------------------------------------------------

    void chSetupDump()
    {
        AwgCapDriver::DumpChannelSetup();
    }

    // ---------------------------------------------------------------------------

    void propDump(std::string propId)
    {
        AwgCapDriver::DumpProperty(propId);
    }

    // ---------------------------------------------------------------------------

    void setupAwgDebugFlags(std::string value)
    {
        AwgCapDriver::SetupAwgDebugFlags(value);
    }

    // ---------------------------------------------------------------------------

    void setupAwgCoefficients(std::string value)
    {
        if (value == "dump")
            AwgCapDriver::DumpAwgCoefficients();
        else
            AwgCapDriver::SetupAwgCoefficients(value);
    }

    // ---------------------------------------------------------------------------

    void setupAwgStartTimeout(std::string value)
    {
        AwgCapDriver::SetupAwgStartTimeout(value);
    }

    // ---------------------------------------------------------------------------

    void setupAwgTagDelay(std::string value)
    {
        AwgCapDriver::SetupAwgTagDelay(value);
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
            else if (key.compare("awgDebugFlags") == 0) { help = false; setupAwgDebugFlags(value); }
            else if (key.compare("awgCoefficients") == 0) { help = false; setupAwgCoefficients(value); }
            else if (key.compare("startTO") == 0) { help = false; setupAwgStartTimeout(value); }
            else if (key.compare("tagDelay") == 0) { help = false; setupAwgTagDelay(value); }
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

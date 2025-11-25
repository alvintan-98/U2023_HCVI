/*************************************************************************\
 * (c) Copyright 2010-2020 LTX-Credence Inc, unpublished work.             *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *
 *   reproduction is prohibited unless authorized in writing by an officer *
 *   of LTX-Credence.  All Rights Reserved.                                *
 \*************************************************************************/
#include "cap/worker/driver/CapDriverCapability.h"
#include <iomanip>

#include <testerbus/capconnect/ResourceCap.h>
#include <ShmemMutex.h>
#include "reddragon.h"

#include <iostream>
#include <string>
#include <map>
#include <stdlib.h>

using namespace LTXC;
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
const Cosmos::Token _capArea("Hw.RedDragon.Debug");

Cosmos::CapImpl::DriverDesc _capDescription("Provides access RF RedDragon hardware in dumper.");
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
    if (!dvr)
        cxt.setDriver(this, dvr = new CapService());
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
    std::cout << "Usage:" << std::endl
              << "    help        - displays this help" << std::endl
              << "    flags=arg   - sets RedDragon Debug flags. Argument is a combination of hexadecimal values assigned as" << std::endl
              << "             0  -  DEBUG OFF         " << std::endl
              << "             1  -  DEBUG TRACE       " << std::endl
              << "             2  -  DEBUG HARDWARE    " << std::endl
              << "             4  -  DEBUG INFO        " << std::endl
              << "             8  -  DEBUG REGISTERS   " << std::endl
              << "            10  -  DEBUG GENERATORS  " << std::endl
              << "            20  -  DEBUG AUTOCAL     " << std::endl
              << "            40  -  DEBUG FILE        " << std::endl
              << "            80  -  DEBUG DUMP        " << std::endl
              << "           100  -  DEBUG MODULE      " << std::endl
              << "    setup=all - displays all setups defined" << std::endl
              << "    waveform=all - displays all DSP waveform/seqences defined" << std::endl
              << std::endl
              << std::endl
              << "Example:" << std::endl
              << "  flags=9 - Enables DEBUG TRACE and DEBUG REGISTERS." << std::endl
              << "  setup=all - Dump all setups defined in UTL_RF_SETUP_MANAGER." << std::endl
              << std::endl;
}

void debugFlags(const string& value)
{
    int new_flags = stoi(value, nullptr, 16);
    std::cout << "File: " << __FILE__ ", Line: " << __LINE__ << ", modifying REDDRAGONDebug Flags:"
              << std::hex << std::setw(4) << std::setfill('0')
              << "  old value = 0x" << REDDRAGON::REDDRAGONDebug
              << ", new value = 0x" << new_flags
              << std::dec << std::endl;

    REDDRAGON::REDDRAGONDebug = (RF_DEBUG) new_flags;
    REDDRAGON::REDDRAGONDebugActive = (REDDRAGON::REDDRAGONDebug != RF_DEBUG_OFF);
}

void debugSetup(const string& value)
{
    std::cout << "File: " << __FILE__ ", Line: " << __LINE__ << ", debugSetup(value=" << value << ") called" << std::endl;
    if (REDDRAGON::REDDRAGONSM != NULL) {
        REDDRAGON::REDDRAGONSM->Dump();
    }
    else {
        std::cout << "Error: REDDRAGON::REDDRAGONSM not valid" << std::endl;
    }
}

void debugWaveform(const string& value)
{
    std::cout << "File: " << __FILE__ ", Line: " << __LINE__ << ", debugWaveform(value=" << value << ") called" << std::endl;
    // setup manager object pointer
    UTL_WAVEFORM_MANAGER* wm = UTL_WAVEFORM_MANAGER::GetDSPInstance();
    if (wm != NULL) {
	std::cout << "All waveforms: Count=" << wm->GetWaveformCount() << std::endl;
	UTL_CONST_WAVEFORM_MAP_ITERATOR i_mwave;
	UTL_WAVEFORM* waveform = wm->GetFirstWaveform(i_mwave);
	while (waveform) {
	    std::cout << "    Waveform: " << waveform->GetName()
		      << ", Type: " << waveform->GetType()
		      << ", Pins: " << waveform->GetPins()
		      << ", SelectedPins: " << waveform->GetSelectedPins()
		      << std::endl;
	    waveform = wm->GetNextWaveform(i_mwave);
	}
	std::cout << std::endl;

	std::cout << "Selected waveforms: Count=" << wm->GetSelectedWaveformCount() << std::endl;
	UTL_CONST_WAVEFORM_ITERATOR i_wave;
	waveform = wm->GetFirstSelectedWaveform(i_wave);
	while (waveform) {
	    std::cout << "    Waveform: " << waveform->GetName()
		      << ", Type: " << waveform->GetType()
		      << ", Pins: " << waveform->GetPins()
		      << ", SelectedPins: " << waveform->GetSelectedPins()
		      << std::endl;
	    waveform = wm->GetNextSelectedWaveform(i_wave);
	}
	std::cout << std::endl;

	std::cout << "All sequences: Count=" << wm->GetSequenceCount() << std::endl;
	UTL_CONST_SEQUENCE_MAP_ITERATOR i_mseq;
	UTL_SEQUENCE* sequence = wm->GetFirstSequence(i_mseq);
	while (sequence) {
	    std::cout << "    Sequence: " << sequence->GetName()
		      << ", Wavelets count: " << sequence->GetWaveletCount()
		      << ", Pins: " << sequence->GetPins()
		      << ", SelectedPins: " << sequence->GetSelectedPins()
		      << std::endl;
	    sequence = wm->GetNextSequence(i_mseq);
	}
	std::cout << std::endl;

	std::cout << "Selected sequences: Count=" << wm->GetSelectedSequenceCount() << std::endl;
	UTL_CONST_SEQUENCE_ITERATOR i_seq;
	sequence = wm->GetFirstSelectedSequence(i_seq);
	while (sequence) {
	    std::cout << "    Sequence: " << sequence->GetName()
		      << ", Wavelets count: " << sequence->GetWaveletCount()
		      << ", Pins: " << sequence->GetPins()
		      << ", SelectedPins: " << sequence->GetSelectedPins()
		      << std::endl;
	    sequence = wm->GetNextSelectedSequence(i_seq);
	}
	std::cout << std::endl;
    }
    else {
        std::cout << "Error: UTL_WAVEFORM_MANAGER::GetDSPInstance() not valid" << std::endl;
    }
}

void CapService::execCmd(const Cosmos::Token& tkn, const std::string &val, Cosmos::CapContext&, bool)
{
    SharedMemory::lock shm;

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

            if (key.compare("help") == 0)
                usage();
            else if (key.compare("flags") == 0)
                debugFlags(value);
            else if (key.compare("setup") == 0)
                debugSetup(value);
            else if (key.compare("waveform") == 0)
                debugWaveform(value);
            else if (key.compare("-capport") == 0)
                continue;
            else
            {
                usage();
                return;
            }
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
// namespace
}

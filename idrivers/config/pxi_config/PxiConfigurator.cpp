/*************************************************************************\
* (c) Copyright 2009-2013 Ltx-Credence Inc, unpublished work.             *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Credence.  All use, disclosure, and/or       *
 *   reproduction is prohibited unless authorized in writing by an officer *
 *   of Ltx-Credence.  All Rights Reserved.                                *
 \*************************************************************************/
#include <iomanip>
#include <boost/lexical_cast.hpp>
#include <boost/algorithm/string/trim.hpp>
#include <boost/regex.hpp>
#include <ctype.h>
#include <tuple>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <config/infrastructures/PxiInfrastruc/InstrumentFactory.h>
#include <config/rack_hp34401/DMMGlobals.h>
#include <cosmlib/autolog/AutoLog.h>
#include <cosmlib/exception/Exceptions.h>
#include <cosmlib/silo/Silo.h>
#include <cosmlib/string_util/OStreamFlags.h>
#include <instrument_generic/generic/InstrumentBusSM.h>
#include <testerbus/manager/InstrumentTable.h>
#include <testerbus/manager/TesterBusIf.h>
#include <support_lib/scpi/std_socket.h>

#include "config/infrastructures/PxiInfrastruc/BusSM.h"
#include "PxiConfigurator.h"

using namespace LTXC;
using namespace PxiRack;
using namespace std;
using namespace SCPI;

using PxiRack::PxiConfigurator;

namespace
{
int debug = 0;

#define dout  if ( debug ) std::cout
#define derr  if ( debug ) std::cout<<__FILE__ << ":" << __LINE__ <<": "<< __FUNCTION__ << ": error: "
#define dinfo if ( debug ) std::cout<<__FILE__ << ":" << __LINE__ <<": "<< __FUNCTION__ << ": info: "
#define dwarn if ( debug ) std::cout<<__FILE__ << ":" << __LINE__ <<": "<< __FUNCTION__ << ": warning: "
#define dname if ( debug ) std::cout<<__FILE__ << ":" << __LINE__ <<": "<< __FUNCTION__ << ": warning: "<<endl;
}

namespace
{

    // const Core::InstrumentInfo &_nullIInfo(Core::InstrumentInfo::getNullInfo());

    ///////////////////////////////////////////////////////////////////////////////
    // refer to table in http://ca-wiki.ltx.com/twiki/bin/view/Drivers/PhoenixSlotNumbering for slots allocation
    const Cosmos::BitMask pxiSlotMask("128-160");  // Bucket #4

    ///////////////////////////////////////////////////////////////////////////////
    // Pxi translator
    class PxiTranslator: public Core::TesterBus::UserSystemTranslator
    {
    public:
        PxiTranslator() :
                pxiSlotOffset(0)
        {
        }
        ~PxiTranslator()
        {
        }

        // slot starting at 32 * 4:
        virtual int user2systemSlot(int usrSlotNo) const  //
        {
            return usrSlotNo + pxiSlotOffset;
        }
        virtual int system2userSlot(int sysSlotNo, bool = false) const  //
        {
            return sysSlotNo - pxiSlotOffset;
        }
        virtual int systemSlot2physicalCageSlot(int sysSlotNo, int &cage) const  //
        {

            if (pxiSlotMask[sysSlotNo])
                cage = (sysSlotNo - pxiSlotMask.first()) / 32;
            return sysSlotNo;
        }
        virtual int physicalCageSlot2systemSlot(int, int slotp) const  //
        {
            return slotp;
        }
        int getMaxPhysicalCages() const
        {
            return 0;
        }
        int getMaxPhysicalSlots() const
        {
            return 0;
        }
        int getMaxPhysicalSlotsPerCage() const
        {
            return 0;
        }
        int getMaxLogicalSlotsPerCage() const
        {
            return 0;
        }

    private:
        int const pxiSlotOffset;  // -1 due to UTL 1 based, TB 0 based

        // Disallow copies of any kind.
        PxiTranslator(PxiTranslator const &);
        PxiTranslator &operator=(PxiTranslator const &);
    };

    ///////////////////////////////////////////////////////////////////////////////
    //
    PxiTranslator translator;

    const std::string _nullStr;
    Cosmos::PooledString pxiName("PXI");  // Must be before the singleton constructor below
    PxiConfigurator singletonSelf;

    ///////////////////////////////////////////////////////////////////////////////
    //

    class PxiDefaultInstrument: public Core::Instrument
    {
    public:
        PxiDefaultInstrument(Core::InstrumentId const &);

        int getResourceSpaceSize() const;
        void getThreadableRsrcTable(ThreadableRsrcTable &threadRsrcs);

        bool checkAndClearStatus(Core::TesterBus::ErrorStatus &);

        static void identifyUnisonIDrivers();
        const std::string &getInstallDir() const;
        std::string const &getFactoryName() const;

        void hwProbe(Core::HWContext &);
        void createSpecialGroups();
        void instantiateDrivers();

        void initialize(Core::HWContext &);
        void fullReset(Core::HWContext &);
        void fastReset(Core::HWContext &);

    private:
        BusSM bus;

        ~PxiDefaultInstrument();  // Only deletable from baseclass methods

        // Disallow copies of any kind
        PxiDefaultInstrument(PxiDefaultInstrument const &);
        PxiDefaultInstrument &operator=(PxiDefaultInstrument const &);
    };

    PxiRack::InstrumentFactory<PxiDefaultInstrument> instrFac("PxiInstrument");

    PxiDefaultInstrument::PxiDefaultInstrument(const Core::InstrumentId &id) :
            Instrument(id), bus(_instrInfo)
    {
        registerCore(bus, bus.idEeprom(), bus.instrHistory(), bus.calDataStore());
    }

    PxiDefaultInstrument::~PxiDefaultInstrument()
    {
    }

    bool PxiDefaultInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
    {
        return false;
    }

    const std::string &PxiDefaultInstrument::getInstallDir() const
    {
        return instrFac.findInstallDir();
    }

    const std::string &PxiDefaultInstrument::getFactoryName() const
    {
        return instrFac.name();
    }

    int PxiDefaultInstrument::getResourceSpaceSize() const
    {
        return 1;
    }

    void PxiDefaultInstrument::getThreadableRsrcTable(ThreadableRsrcTable &threadRsrcs)
    {
    }

    void PxiDefaultInstrument::hwProbe(Core::HWContext &hwc)
    {
        Cosmos::BitMask rsrcMsk;  // Establish our resource / bus assignment.

        int jdx(getBaseRsrc());
        for (int idx(1); --idx >= 0; ++jdx)
            rsrcMsk += jdx;

        bus.initBus(rsrcMsk);
        registerRsrcList(rsrcMsk);
        _state = Instanciated;

    }

    void PxiDefaultInstrument::initialize(Core::HWContext &)
    {
    }

    void PxiDefaultInstrument::fullReset(Core::HWContext &)
    {
    }

    void PxiDefaultInstrument::fastReset(Core::HWContext &)
    {
    }

//----------------------------------------------------------------------------------
    void PxiDefaultInstrument::instantiateDrivers()
    {
    }

    void PxiDefaultInstrument::identifyUnisonIDrivers()
    {
    }

//----------------------------------------------------------------------------------
// Create the special Resoruce Groups for the instrument.
    void PxiDefaultInstrument::createSpecialGroups()
    {
    }

} //namespace

///////////////////////////////////////////////////////////////////////////////
//
PxiConfigurator::PxiConfigurator() :
        Core::TesterBus::InstrConfigurator(pxiName, pxiName), simMode(true), plugins(getName())
{

    if (this != &singletonSelf)
    {
        COSMOS_THROW(Cosmos::RuntimeError, "PxiConfigurator multiple copies not allowed", "");
    }

    knownInstruments =
    {
        //     name,                vendor, variation, part
        {   "PXI_M9037A", make_tuple("KS", "00", "118-8429")}, // Embedded Controller
        {   "PXI_M9336A", make_tuple("KS", "00", "118-8431")}, // AWG
        {   "PXI_X40872", make_tuple("PI", "00", "118-8427")}, // RF MUX
        {   "PXI_M9300A", make_tuple("KS", "00", "118-8428")}  // Ref clock
    };

    if (getenv("PXI_DEBUG"))
    {
        debug = 1;
    }

    if (!getenv("PXI_DISABLE_AUTOPROBE"))
    {
        knownRacks =
        {
            {   make_tuple("10.10.10.2", 5025)},
            {   make_tuple("10.10.10.2", 5026)},
            {   make_tuple("10.10.10.4", 5025)},
            {   make_tuple("10.10.10.4", 5026)},
        };
    }

    ///////////////////////////////////////////////////////////////////////////////
    //debug
#if  0
    knownRacks =
    {
        {   make_tuple("127.0.0.1", 5025)},
        {   make_tuple("127.0.0.1", 5026)},

    };
#endif

    simMode = !probeServers();
}

PxiConfigurator::~PxiConfigurator()
{
}

///////////////////////////////////////////////////////////////////////////////
//
std::tuple<int, std::string, int, int> PxiConfigurator::parseUrl(const string& url)
{
    boost::regex ex("(SCPI)://([^/ :]+):(\\d*)/(SLOT)?(\\d+).*", boost::regex::perl | boost::regex::icase);
    boost::cmatch what;

    if (regex_match(url.c_str(), what, ex))
    {
        string host = string(what[2].first, what[2].second);
        string port = string(what[3].first, what[3].second);
        string slot = string(what[5].first, what[5].second);

        return make_tuple(true, host, stoi(port), stoi(slot));
    }

    return make_tuple(false, "", 0, 0);
}

///////////////////////////////////////////////////////////////////////////////
//
int PxiConfigurator::probeInstrumentId(int slotNo, LTXC::Core::InstrumentId& instrumentId)
{
    bool success = false;
    string host;
    int port;
    int slot;
    static int firstPort = 5030;  // first M9336A port;
    string name =  instrumentId.getName();
    std::tie(success, host, port, slot) = parseUrl(instrumentId.comment());

    Core::InstrumentId::Updater updater(instrumentId);
    if (success and name == "PXI_M9336A")
    {
        port  = firstPort ++;
        string comment = string("SCPI://") + host + ":" + to_string(port) + "/SLOT" + to_string(slot);
        updater.setComment(comment);
    }

    if (success)
    {
        try
        {
            STD_SOCKET socket(host, port);
            success = true;
        }
        catch (const LTXC::Cosmos::BaseException& e)
        {
            success = false;
           // std::cout << e.what() << std::endl;
        }
    }

    if (!success)
    {
        updater.setComment("");  //drop comment
    }

    return true;
}

///////////////////////////////////////////////////////////////////////////////
//
void PxiConfigurator::scan(LTXC::Core::InstrumentIDMap& detectedInstruments)
{
    string vendor;
    string name;
    string variation;
    string part;
    string comment;

    for (auto rackItr = knownRacks.begin(); rackItr != knownRacks.end(); ++rackItr)
    {
        string host = get<0>(*rackItr);
        int port = get<1>(*rackItr);

        string text;
        try
        {

            STD_SOCKET socket(host, port);
            socket.WriteString("SYSTEM:PXIE:INFO?");
            text = socket.ReadString();
        }
        catch (const LTXC::Cosmos::BaseException& e)
        {
            text = "";
        }

        boost::cmatch what;
        boost::regex ex("(.*?),.*?SLOT(\\d+).*?;(.*$)", boost::regex::perl | boost::regex::icase);
        bool match = regex_match(text.c_str(), what, ex);

        int maxBoards = 32;
        while (match and maxBoards--)
        {
            name = string("PXI_") + what[1];

            auto it = knownInstruments.find(name);
            if (it != knownInstruments.end())
            {
                tie(vendor, variation, part) = it->second;
                int usrSlotNo = stoi(what[2]) + 128;
                int sysSlotNo = translator.user2systemSlot(usrSlotNo);
                comment = string("SCPI://") + host + ":" + to_string(port) + "/SLOT" + what[2];

                Core::InstrumentId instrumentId(vendor, name, variation, part);
                Core::InstrumentId::Updater updater(instrumentId);

                updater.setComment(comment);
                detectedInstruments.insert(std::make_pair(sysSlotNo, instrumentId));
            }
            else if (name != "PXI_40-872-104" and 
                     name != "PXI_40-878-242" and
                     name != "PXI_PCI Device")
            {
                int usrSlotNo = stoi(what[2]) + 128;
                int sysSlotNo = translator.user2systemSlot(usrSlotNo);

                Core::InstrumentId instrumentId("KS", name, "", "");
                Core::InstrumentId::Updater updater(instrumentId);
                updater.setVarId    ("0");
                updater.setRevId    ("0");
                updater.setPartNum  ("0");
                updater.setSerialNum("0");
                updater.setSwDriver("PxiInstrument");
                detectedInstruments.insert(std::make_pair(sysSlotNo, instrumentId));
            }

            text = string(what[3]);
            match = regex_match(text.c_str(), what, ex);
        }
    }
}

///////////////////////////////////////////////////////////////////////////////
//
bool PxiConfigurator::probeServers()
{
    for (auto it = knownRacks.begin(); it != knownRacks.end(); ++it)
    {
        string host = get<0>(*it);
        int port = get<1>(*it);

        try
        {
            STD_SOCKET socket(host, port);
            return true;
        }
        catch (const LTXC::Cosmos::BaseException& e)
        {
        }
    }
    return false;
}

///////////////////////////////////////////////////////////////////////////////
//
const Core::TesterBus::UserSystemTranslator &PxiConfigurator::getUserSystemTranslator() const
{

    return translator;
}

///////////////////////////////////////////////////////////////////////////////
//
const std::string &PxiConfigurator::getSystemId() const
{

    Core::Instrument *inst(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(managedSlots.first()));
    if (inst) return inst->getId().serialNum();
    return _nullStr;
}

///////////////////////////////////////////////////////////////////////////////
// debug
void PxiConfigurator::dump(LTXC::Core::InstrumentId const &instrId) const  //
{
    dout
    << "  instrId:" << endl
    << "    getName()              = " << instrId.getName() << endl
    << "    getFullName()          = " << instrId.getFullName() << endl
    << "    getFullVRev()          = " << instrId.getFullVRev() << endl
    << "    getSystemDriverName()  = " << instrId.getSystemDriverName() << endl
    << "    parentName()           = " << instrId.parentName() << endl
    << "    partName()             = " << instrId.partName() << endl
    << "    variationId()          = " << instrId.variationId() << endl
    << "    revisionId()           = " << instrId.revisionId() << endl
    << "    partNum()              = " << instrId.partNum() << endl
    << "    serialNum()            = " << instrId.serialNum() << endl
    << "    comment()              = " << instrId.comment() << endl
    << "    swDriver()             = " << instrId.swDriver() << endl
    << endl;
}

///////////////////////////////////////////////////////////////////////////////
//
bool PxiConfigurator::probe(bool simMode, const Core::TesterBusIf::InstrumentIDMap &simRef)
{
    string host;
    int slot(0);

    if (!managedSlots.empty())	// Already processed, do not re-do.
        return true;

    // When running in simulation, build an instrument table that looks exactly
    // like the given simRef table (the unison_config entries).
    // When running on hardware, create an instrument table based on what is found
    // by probing.

    LTXC::Core::InstrumentIDMap instrumentIds;

    if (simMode)
    {
        for (Core::TesterBusIf::InstrumentIDMap::const_iterator it = simRef.begin(); it != simRef.end(); ++it)
        {
            int slotNo = it->first;
            auto instrId = it->second;
            auto name = instrId.getName();
            Core::InstrumentId::Updater updater(instrId);

            if (pxiSlotMask[slotNo])
            {
                auto itr = knownInstruments.find(name);
                if (itr != knownInstruments.end())
                {
                    if (get < 2 > (itr->second) == instrId.partNum())
                    {

                        updater.setParent(get < 0 > (itr->second));
                        updater.initNames();
                        instrumentIds.insert(std::make_pair(slotNo, instrId));  // store user specified instId
                    }
                }
            }
        }
    }

    // fill with auto-probed instruments even if it's not listed in unison_config
    if (!simMode) scan(instrumentIds);

    if (Cosmos::AutoLog::isEnabled(Cosmos::AutoLog::TesterBus))
    {
        Cosmos::AutoLog log;  // AutoLog must be temp object since it CS-Locks/Unlocks.
        log << ((simMode) ? "##PxiConfigurator-SimMode" : "**PxiConfigurator") << ": NumInstr = " << instrumentIds.size() << std::endl;
    }

    for (auto it = instrumentIds.begin(); it != instrumentIds.end(); ++it)
    {
        int sysSlotNo = it->first;
        auto instrumentId = it->second;
        const string& name = instrumentId.getName();
        const string& comment = instrumentId.comment();

        dump(instrumentId);
        int result = probeInstrumentId(slot, instrumentId);

        if (result)
        {
            int slot = (pxiSlotMask - Core::TesterBus::InstrumentTable::getInstrumentTable().getAllSlots()).first();

            if (slot < 0)
            {
                std::stringstream s;
                s << "S" << sysSlotNo << " = " << it->second.getName();
                COSMOS_THROW(Cosmos::RuntimeError, "PxiConfigurator::probe Out of available slots", s.str());
            }

            Core::Instrument *instrument = createInstrument(instrumentId);

            if (instrument)
            {
                int bucketNo;
                translator.systemSlot2physicalCageSlot(sysSlotNo, bucketNo);
                int usrSlotNo = translator.system2userSlot(sysSlotNo);
                instrument->registerIndexName(string("PXI") + to_string(bucketNo) + "_Slot" + to_string(usrSlotNo));
                Core::TesterBus::InstrumentTable::getInstrumentTable().add(sysSlotNo, instrument);
                managedSlots += sysSlotNo;
                std::cout << "  Created Instrument: " << *instrument << std::endl;
            }
        }
        else
        {
            std::stringstream s;
            s << "          Instrument: Slot" << slot << ":" << name << " @" << comment << " is not responding";
            std::cout << s.str() << std::endl;
        }
    }

    errorString.clear();
    ostringstream ostr;
    for (Core::TesterBusIf::InstrumentIDMap::const_iterator simRefIt = simRef.begin(); simRefIt != simRef.end(); ++simRefIt)
    {
        int slotNo = simRefIt->first;
        auto instrId = simRefIt->second;
        if (instrId.getName() == "PXI_M9336A" or instrId.getName() == "PXI_X40872")
        {
            auto it = instrumentIds.find(slotNo);
            if (it==instrumentIds.end() or  it->second.getName()!=instrId.getName())
            {
                ostr<<"Required board not found. Slot "<<slotNo<<" : "<< instrId.getName() << endl<<"   ";
            }
        }
    }

    errorString = ostr.str();
    return true;
}

///////////////////////////////////////////////////////////////////////////////
//
void PxiConfigurator::config(Core::InstrumentConfig::ConfigMode cmode)
{

    Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());
    for (Cosmos::BitMask::iterator sItr(managedSlots.begin()); !sItr.atEnd(); ++sItr)
    {
        Core::Instrument *instr(iTbl.getInstrument(*sItr));
        if (instr)
        {
            instr->getBus().busConfig(cmode);
        }
        else
        {
            COSMOS_THROW(Cosmos::RuntimeError, "PxiConfigurator::config Managed Instr not available", "");
        }
    }
}

///////////////////////////////////////////////////////////////////////////////
//
void PxiConfigurator::init()
{

    Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());
    for (Cosmos::BitMask::iterator sItr(managedSlots.begin()); !sItr.atEnd(); ++sItr)
    {
        Core::Instrument *instr(iTbl.getInstrument(*sItr));
        if (instr)
        {
            instr->getBus().busInit();
        }
    }
}

///////////////////////////////////////////////////////////////////////////////
//
void PxiConfigurator::identifyInstrumentDrivers()
{

    // Load all instrumentDrivers for everything assure everything is identified.
    // Once the lists are emtpy (first pass) this part is a no-op.
    plugins.loadAll();

    for (Cosmos::Silo::Map::const_iterator itr(InstrFactoryItf::getSilo().begin()), etr(InstrFactoryItf::getSilo().end()); itr != etr; ++itr)
    {
        InstrFactoryItf *factory(dynamic_cast<InstrFactoryItf*>(itr->second));
        if (factory)
        {
            factory->identifyUnisonIDrivers();
        }
    }
}

///////////////////////////////////////////////////////////////////////////////
//
Core::Instrument *PxiConfigurator::createInstrument(LTXC::Core::InstrumentId const &instrId)
{

    Cosmos::PooledString drvName(instrId.getSystemDriverName().c_str());

    //  Try to create the instrument instance
    //  First, see if we have an instrument factory for this instrument name
    InstrFactoryItf *factory(dynamic_cast<InstrFactoryItf*>(InstrFactoryItf::getSilo().find(drvName)));

    if (!factory || factory->pluginPath().empty())
    {  // Try loading plugin if factory not already available.
        bool err(true);
        try
        {
            // Loaded instrument plugin, try finding instrument instance again
            if (plugins.find(drvName, true)) factory = dynamic_cast<InstrFactoryItf*>(InstrFactoryItf::getSilo().find(drvName));
            err = false;
        }
        catch (Cosmos::BaseException &e)
        {
            std::cout << "***PxiConfig: Exception detected loading factory " << drvName << "\n   " << e.getErrorData().getDetail() << std::endl;
        }
        catch (std::exception &e)
        {
            std::cout << "***PxiConfig: Std::Exception detected loading factory " << drvName << "\n   " << e.what() << std::endl;
        }
        catch (...)
        {
            std::cout << "***PxiConfig: Unknown-Exception detected loading factory " << drvName << std::endl;
        }
        Cosmos::BaseException::clearException();
        if (err) return 0;
    }

    // Finally return the created instrument.
    Core::Instrument *instr(0);

    if (factory)
    {
        try
        {
            instr = factory->create(instrId);
        }
        catch (Cosmos::BaseException &e)
        {
            std::cout << "***PxiConfig: Exception detected creating instrument " << drvName << "\n   " << e.getErrorData().getDetail() << std::endl;
        }
        catch (std::exception &e)
        {
            std::cout << "***PxiConfig: Std::Exception detected creating instrument " << drvName << "\n   " << e.what() << std::endl;
        }
        catch (...)
        {
            std::cout << "***PxiConfig: Unknown-Exception detected creating instrument " << drvName << std::endl;
        }
        Cosmos::BaseException::clearException();
    }
    else std::cout << "**Error: Could not load instrument plugin, unknown instrument name : \"" << drvName << "\"" << std::endl;
    return instr;
}

///////////////////////////////////////////////////////////////////////////////
//
void PxiConfigurator::displayConfig(std::ostream &str, Core::ConfigDisplay::Flags flgs, const std::string &offsIn)
{

    if (Cosmos::OStreamFlags::isXml(str))
    {
        str << offsIn << "<Configurator>";
        if ((int) flgs & Core::ConfigDisplay::Id)
        {
            str << name() << "<Mode PXI=";
            str << ((inSimMode()) ? "Sim>" : "Real>");
            str << "</Mode>" << std::endl << offsIn;
        }
        else if ((int) flgs & Core::ConfigDisplay::Name) str << name() << std::endl << offsIn;
        str << "</Configurator>" << std::endl;
        return;
    }
    std::string offs(offsIn);
    if ((int) flgs & Core::ConfigDisplay::Id)
    {
        str << offs << name();
        str << " PXI";
        str << "  " << ((inSimMode()) ? "Sim" : "Real");
        str << std::endl;
        offs += "  ";
    }
    else if ((int) flgs & Core::ConfigDisplay::Name)
    {
        str << offs << name() << std::endl;
        offs += "  ";
    }

    if ( ((int) flgs & Core::ConfigDisplay::Errors) and  !errorString.empty())
    {
        str << offs << errorString << std::endl;
            offs += "  ";
    }

    if ((int) flgs & Core::ConfigDisplay::Extra)
    {
        str << offs << "Managed instrument slots:" << managedSlots << std::endl;
    }
}

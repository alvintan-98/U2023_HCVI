/*************************************************************************\    
* (c) Copyright 2010-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    

#include "Pgid.hxx"
#include "rtm.hxx"

#include "cap/worker/driver/CapDriverCapability.h"
#include <iomanip>

#include "utl_PinML.h"
#include "testerbus/capconnect/ResourceCap.h" // Access to TesterBus resource for area return.

using namespace LTXC;

//-------------------------------------------------------------------------------------------
namespace {
    //-----------------------------------------------------------------------
    // Utl.Pgid driver, supports the various UTL Pin access.
    class UtlPgidCap : public Cosmos::CapDriver {

        int myData;    // Who I am.

        ~UtlPgidCap(); // Only deleted by base-class definition.
        UtlPgidCap();

        // The CAP interfaces:
        void setName(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
        void getName(const Cosmos::Token&,       std::string&, Cosmos::CapContext&);

        void doDisplay (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
        void getDisplay(const Cosmos::Token&,       std::string&, Cosmos::CapContext&);

        // Test operations:
        void isValid(const Cosmos::Token&, bool&, Cosmos::CapContext&);
                                
        // GetArea access to the TesterBus::Resource
        const Cosmos::CapRoute::Node *getTbusRsrc(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);

        // Get/Set value interfaces:
        void setPgid(const Cosmos::Token&,         int , Cosmos::CapContext&, bool);
        void getPgid(const Cosmos::Token&,         int&, Cosmos::CapContext&);
        void getType(const Cosmos::Token&, std::string&, Cosmos::CapContext&);

        // List interfaces to see what is available, by resourceId name.
        void listElements(const Cosmos::Token&, Cosmos::ArrayOfString&, int, int, Cosmos::CapContext&);

    public:
        //----------------------------------------------------
        // All access is thru registered cap interface which is
        //  managed by our Factory which is only object with access.
        class Factory : public Cosmos::CapFactory {
        public:
            Factory(); // Only supported as singleton, exception otherwise.
            ~Factory();

            const Cosmos::CapImpl::DriverDesc &getDescription() const;
            UtlPgidCap *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);

            void doInit(Cosmos::CapContext&);
            void doReset(Cosmos::CapContext&);

        private: // Disallow any copies.
            Factory(const Factory&);
            Factory &operator=(const Factory&);
        };

    private: // Disallow copies of any kind.
        UtlPgidCap(const UtlPgidCap&);
        UtlPgidCap &operator=(const UtlPgidCap&);
    };

    //------------------------------------------------------------------------------
    const Cosmos::Token _utlPgidCapPath("UTL.Pgid");

    Cosmos::CapImpl::DriverDesc _utlPinDescription("UTL::Pin: Provides access to the Unison Pin subsystem.");

    Cosmos::TokenCodeSet pTypeCodes;    // CodeSet for Pin types
    const Cosmos::TokenCode _ptPin    ("Pin",      1, pTypeCodes);
    const Cosmos::TokenCode _ptPinGrp ("PinGroup", 2, pTypeCodes);
    const Cosmos::TokenCode _ptHwRes  ("HwRes",    3, pTypeCodes);
    const Cosmos::TokenCode _ptUnknown("Unknown",  4, pTypeCodes);

    Cosmos::CapImpl::CallbackToken tName ("Name",     "Name/Expression of this Pgid");
    Cosmos::CapImpl::CallbackToken tValid("Valid",    "Is valid Pgid");
    Cosmos::CapImpl::CallbackToken tType ("Type",     "Type of Pgid", pTypeCodes);
    Cosmos::CapImpl::CallbackToken tPgid ("Pgid",     "Pgid of pin");
    Cosmos::CapImpl::CallbackToken tElems("Elements", "List of elements this Pgid is made of");
    Cosmos::CapImpl::CallbackToken tDisp ("Display",  "Display info for Pgid");
    Cosmos::CapImpl::CallbackToken tRsrc ("Resource", "Associated TesterBus::Resource");

    UtlPgidCap::Factory  _utlPinFactory; // Instanciate (register) the UtlPin     factory.
}

//--------------------------------------------------------------------------------------------          
//--------------------------------------------------------------------------------------------          
UtlPgidCap::Factory::Factory(): CapFactory(_utlPgidCapPath.str())
{
    if (this != &_utlPinFactory)
        COSMOS_THROW(Cosmos::RuntimeError, "Utl::CapFactory(Pin) only supports singleton existence.", "Multiple existence requested");

    // Register our callbacks.
    add(new Cosmos::CapDriverSCallback   <UtlPgidCap, UtlPgidCap::Factory>( tName, this,   &UtlPgidCap::setName,     &UtlPgidCap::getName));
    add(new Cosmos::CapDriverBCallback   <UtlPgidCap, UtlPgidCap::Factory>(tValid, this,                     0,     &UtlPgidCap::isValid));
    add(new Cosmos::CapDriverSCallback   <UtlPgidCap, UtlPgidCap::Factory>( tType, this,                     0,     &UtlPgidCap::getType));
    add(new Cosmos::CapDriverICallback   <UtlPgidCap, UtlPgidCap::Factory>( tPgid, this,   &UtlPgidCap::setPgid,     &UtlPgidCap::getPgid));
    add(new Cosmos::CapDriverSCallback   <UtlPgidCap, UtlPgidCap::Factory>(tElems, this,                     0,                       0, 0, &UtlPgidCap::listElements));
    add(new Cosmos::CapDriverSCallback   <UtlPgidCap, UtlPgidCap::Factory>( tDisp, this, &UtlPgidCap::doDisplay,  &UtlPgidCap::getDisplay));
    add(new Cosmos::CapDriverAreaCallback<UtlPgidCap, UtlPgidCap::Factory>( tRsrc, this,                     0, &UtlPgidCap::getTbusRsrc));
}

UtlPgidCap::Factory::~Factory()
{
}

void UtlPgidCap::Factory::doInit(Cosmos::CapContext&)
{
}

void UtlPgidCap::Factory::doReset(Cosmos::CapContext&) 
{
}

const Cosmos::CapImpl::DriverDesc &UtlPgidCap::Factory::getDescription() const 
{
    return _utlPinDescription;
}

UtlPgidCap *UtlPgidCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
    UtlPgidCap *dvr(static_cast<UtlPgidCap*>(cxt.getDriver(this)));
    if (!dvr) cxt.setDriver(this, dvr = new UtlPgidCap());
    return dvr;
}

//--------------------------------------------------------------------------------------------          
UtlPgidCap::UtlPgidCap():
    CapDriver(_utlPinFactory),
    myData(-1)
{
}

UtlPgidCap::~UtlPgidCap()
{
}

void UtlPgidCap::setName(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
    SharedMemory::lock shm;
    myData = EV_Pgid::NameToPin(val.c_str());
}

void UtlPgidCap::getName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
    SharedMemory::lock shm;
    EV_Pgid tempPgid(myData);
    val = tempPgid.GetName();
}

void UtlPgidCap::doDisplay (const Cosmos::Token &tkn, const std::string&, Cosmos::CapContext &cxt, bool)
{
    SharedMemory::lock shm;
    EV_Pgid tempPgid(myData);
    std::string str;
    getDisplay(tkn, str, cxt);
    std::cout << str << std::endl;
}

void UtlPgidCap::getDisplay(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
    SharedMemory::lock shm;
    EV_Pgid tempPgid(myData);
    std::stringstream sstr;
    sstr << "Pgid " << myData << ", " << (tempPgid.Valid() ? (tempPgid.IsPin() ? "Pin": "Group") : "Invalid") << std::endl;
    const UTL::PinML pgidPinML = UTL_GetPinMLFromPgid(myData);
    const utl_IPinML pgidIPins = UTL_GetInternalPinML(pgidPinML);
    sstr << "PinML: " << pgidPinML << std::endl;

    for (utl_IPinMLIter pi(pgidIPins.Begin()); !pi.End(); ++pi) {
        const utl_PinSRec &psr(*pi);
        const LTXC::Core::ResourceItem &ri(psr.GetTesterBusResourceItem());
        sstr << "    Res: "    << std::setw(6) << psr.GetResource()
             << ", PTID: "     << std::setw(4) << psr.GetPinTypeID()
             << ", Site: "     << std::setw(4) << psr.GetSite()
             << ", Pgid: "     << std::setw(5) << psr.GetPgid()
             << ", Instance: " << std::setw(5) << psr.GetInstance()
             << ", Index: "    << std::setw(4) << psr.GetPinIndex()
             << ", Slot: "     << std::setw(3) << psr.GetBoardSlot()
             << ", Channel: "  << std::setw(6) << psr.GetBoardChannel()
             << ", HWType: "   << std::setw(3) << psr.GetHardwareType()
             << ", RsrcItem: " << ri
             << std::endl;
    }
    val = sstr.str();
}

void UtlPgidCap::isValid (const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
    SharedMemory::lock shm;
    EV_Pgid tempPgid(myData);
    val = tempPgid.Valid();
}
                                
const Cosmos::CapRoute::Node *UtlPgidCap::getTbusRsrc(const Cosmos::Token &, Cosmos::CapContext &rhs, Cosmos::CapContext &cxt) 
{
    return 0;
    //    return Core::TesterBus::ResourceCap::Factory::stuff(rhs, internalAccess().GetInternalTesterBusResourceId());
}

void UtlPgidCap::setPgid(const Cosmos::Token&, int val, Cosmos::CapContext&, bool)
{
    myData = val;
}

void UtlPgidCap::getPgid(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
    val = myData;
}

void UtlPgidCap::getType(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
    SharedMemory::lock shm;
    EV_Pgid tempPgid(myData);
    if (tempPgid.IsPin())
        val = "Pin";
    else if (tempPgid.IsGroup())
        val = "PinGroup";
    else
        val = "Unknown";
}

void UtlPgidCap::listElements(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
    SharedMemory::lock shm;
    EV_Pgid tempPgid(myData);
    if (tempPgid.IsPin()) {
        int numLoadedSites = UTL::LoadedSites.GetNumSites();
        arr.resize(numLoadedSites);
        int ii = 0;
        for (UTL::SiteIter siteIter = UTL::LoadedSites.Begin(); !siteIter.End(); ++siteIter) {
            arr[ii++] = tempPgid.GetTCStr(*siteIter);
        }
    }
    else if (tempPgid.Valid()) {
        int numPins = tempPgid.NumPins();
        arr.resize(numPins);
        for (int ii = 0; ii < numPins; ++ii) {
            EV_Pgid pinPgid = tempPgid.GetPgid(ii);
            arr[ii] = pinPgid.GetName();
        }
    }
    else {
        arr.resize(0);
    }
}

//-----------------------------------------------------------------------------

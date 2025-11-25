//----------------------------------------------------------------------------------------------------
// derived from rf_lb_main.cpp
//  With Thor/mmWave/HMM, the prior concept of a common RFCal loadboard is not possible.
//  This loadboard factory is registered by the associated system / loadboard object constructors.
//  Common RF AutoCal loadboard support moved to rfAutoCal_CommonLbrds.h/cpp
//----------------------------------------------------------------------------------------------------
#include "rf_lb_main.h" // First include to assure can compile standalone.
#include "dev/UnisonErrors.h"
#include "cosmlib/exception/Exceptions.h"
#include "cosmlib/silo/Silo.h"
#include "testerbus/instrument/InstrumentId.h"
#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoardHandler.h"

using namespace LTXC;
using RFS::LB_MAIN;

//----------------------------------------------------------------------------------------------------
// RFS::LoadboardFactoryItf = Cosmos::Silo with the RF_AutoCal loadboard factories.
//----------------------------------------------------------------------------------------------------
RFS::LoadboardFactoryItf::LoadboardFactoryItf(const Cosmos::PooledString& lbName, const Cosmos::PooledString& lbPartNum, 
                                              UTL::RF_AUTOCAL_TYPE lbType) :
    SiloFactoryInterface(lbPartNum, getSilo()), _strName(lbName), _strPartNumber(lbPartNum), _lbType(lbType)
{ /* Intentionally left blank */ 
}

RFS::LoadboardFactoryItf::~LoadboardFactoryItf()
{ /* Intentionally left blank */ 
}

Cosmos::Silo &RFS::LoadboardFactoryItf::getSilo()
{
    static Cosmos::PooledString siloName("AutocalLoadboardFactory");
    return Cosmos::Silo::Manager::getSilo(siloName);
}

RFS::LoadboardFactoryItf *RFS::LoadboardFactoryItf::topFactory()
{
    LoadboardFactoryItf *topFac(0);
    const Cosmos::Silo &silo(getSilo());
    for(auto itr(silo.begin()); itr != silo.end(); ++itr) {
        LoadboardFactoryItf *fac(static_cast<LoadboardFactoryItf*>(itr->second));
        if (!topFac) topFac = fac;
        else if ((fac) && (fac->priority() > topFac->priority())) 
            topFac = fac;
    }
    return topFac;
}

//----------------------------------------------------------------------------------------------------
namespace { // Null loadboard to statisfy random access without proper startup.
    // Also maintains last detected LoadboardId.

    class LbrdHelper : public LB_MAIN {

        const std::string  _emptyString;
        Core::InstrumentId _lbrdId;

        // Helper implements noop versions.
        class Noop_DIO : public RFS::LB_DIO {
            void _forceCompileErrorIfNotDefined() {}
        public:
            Noop_DIO() {}
            ~Noop_DIO() {}
            void Close() {} // Implement close, Forced by baseclass.
        };
        Noop_DIO _dio;

        class Noop_FACTORS : public RFS::LB_FACTORS {
            void _forceCompileErrorIfNotDefined() {}
        public:
            Noop_FACTORS() {} 
            ~Noop_FACTORS() {}
            bool Init(const std::string&, const std::vector<UTL::RF_AUTOCAL_CONNECT_MODE>&, 
                      const std::vector< std::pair<int,int> >&, int, int) { return false; } // Forced class definiton.
        };
        Noop_FACTORS _factors;

        class Noop_ENR : public RFS::LB_ENR {
            void _forceCompileErrorIfNotDefined() {}
        public:
            Noop_ENR() {}
            ~Noop_ENR() {}
            bool Load(const std::string&) { return false; } // Forced class definition.
        };
        Noop_ENR _enrs;

        class Noop_ENRSPARAMS : public RFS::LB_ENRSPARAMETERS {        
            void _forceCompileErrorIfNotDefined() {}
        public:
            Noop_ENRSPARAMS() {} 
            ~Noop_ENRSPARAMS() {}
            bool Init(const std::string&) { return false; } // Forced class definition
        };
        Noop_ENRSPARAMS _eNRSParams;

        class Noop_INFO : public RFS::LB_INFO { // Contains Loadboard Info read from Flash
            void _forceCompileErrorIfNotDefined() {}
        public:
            Noop_INFO() {}
            ~Noop_INFO() {}
            bool Close() { return false; }
        };
        Noop_INFO _info;

        class Noop_METER : public RFS::LB_METER {
            void _forceCompileErrorIfNotDefined() {}
        public:
            Noop_METER() {}
            ~Noop_METER() {}
            void Close() {} // Forced class definition.
        };
        Noop_METER _meter;

        class Noop_SOURCE : public RFS::LB_SOURCE {
            void _forceCompileErrorIfNotDefined() {}
        public:
            Noop_SOURCE() {}
            ~Noop_SOURCE() {}
            bool Close(bool) { return false; }
        };
        Noop_SOURCE _source;

        class Noop_SWITCHES : public RFS::LB_SWITCHES {
            void _forceCompileErrorIfNotDefined() {}
        public:
            Noop_SWITCHES() {}
            ~Noop_SWITCHES() {}
            void EndConnections() {} // Forced class definition
        };
        Noop_SWITCHES _switches;

        void _forceCompileErrorIfNotDefined() {}      
        void _close() {}
        LbrdHelper(): LB_MAIN() {}
        ~LbrdHelper() {}

    public:
        static LbrdHelper &get() {
            static LbrdHelper *self(new LbrdHelper); // Compiler assures one time threadsafe instantiation.
            return *self;
        }
        RFS::LB_DIO            &DIO()        { return _dio; }
        RFS::LB_FACTORS        &Factors()    { return _factors; }
        RFS::LB_ENR            &Enrs()       { return _enrs; }
        RFS::LB_ENRSPARAMETERS &ENRSParams() { return _eNRSParams; }
        RFS::LB_INFO           &Info()       { return _info; }
        RFS::LB_METER          &Meter()      { return _meter; }
        RFS::LB_SOURCE         &Source()     { return _source; }
        RFS::LB_SWITCHES       &Switches()   { return _switches; }
        UTL::RF_AUTOCAL_TYPE    Type()       { return UTL::RF_AUTOCAL_NONE; }
        int                     MeterID(int) { return -1; }

        const std::string      &emptyString() const { return _emptyString; }
        const Core::InstrumentId    &lbrdId() const { return _lbrdId; }
        void detectLoadboard() {
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
            Core::Resource lbrdHandlers("LoadBoardHandler");
            Core::HWContext::ResourcePusher pusher(hwc, lbrdHandlers);
            { // Get a separate LoadBoard to update ID. If loadboard changed, it is no longer valid
                CommonSys::LoadBoard &loadBoard = static_cast<CommonSys::LoadBoard &>(lbrdHandlers.getFirstResourceItem().getInstrument());
                CommonSys::LoadBoardHandler &lbh = static_cast<CommonSys::LoadBoardHandler &>(loadBoard.getHwInterface().getHandler());
                lbh.initialize(hwc); // Reads the eeprom
            }
            // Get loadboard after possible changes
            CommonSys::LoadBoard &loadBoard = static_cast<CommonSys::LoadBoard &>(lbrdHandlers.getFirstResourceItem().getInstrument());
            _lbrdId = loadBoard.getId(); // Save the id.
        }
    };
    RFS::LB_MAIN *_currLbrd(0); // Currently open loadboard.
}

//----------------------------------------------------------------------------------------------------
UTL::RF_AUTOCAL_STATUS LB_MAIN::Open()
{
    if (_currLbrd) // close if already open
        Close();

    LbrdHelper &hlpr(LbrdHelper::get());
    hlpr.detectLoadboard(); // Re-read loadboard ID.
    std::string partNum(hlpr.lbrdId().partNum());  // use 9 digit full partnumber/Variation
    partNum += "-";
    partNum += hlpr.lbrdId().variationId();
    
    if((hlpr.lbrdId().getName() == "DRAGONRF_HMMCAL_LB") && (hlpr.lbrdId().variationId() != "10")) //Only allow revision -10 for HMM, send error if using -00 LB
    {
        UTL_ReportError(UTL_ERR_RESOURCE_UNAVAILABLE, "LB_MAIN::Open(): Correct HMM Autocal not present, only revision -10 is allowed");
    }

    // First look for explicit partNum/Variation
    LoadboardFactoryItf *factory(dynamic_cast<LoadboardFactoryItf*>
                                 (LoadboardFactoryItf::getSilo().find (Cosmos::PooledString(partNum.c_str()))));
    if (!factory) {
        std::string groupNum(partNum);
        groupNum.back() = 'X'; // Turn last digit of variation to don't care.
        factory = dynamic_cast<LoadboardFactoryItf*>(LoadboardFactoryItf::getSilo().find(Cosmos::PooledString(groupNum.c_str())));
    }
    if (!factory) // If not specific Factory, try testhead / instrument setup topFactory.
        factory = LoadboardFactoryItf::topFactory();

    if (factory) {
        try {
            std::cout << "RF Calibration Fixture: P/N " << partNum<< " S/N " << hlpr.lbrdId().serialNum()<< " found." << std::endl;
            _currLbrd = factory->create(partNum); // this will instantiate the correct class based on the part number
            return UTL::RF_AUTOCAL_OK;
        }
        catch (Cosmos::BaseException &e) { 
            std::cout<<"***OpenAutoCalLoadboard: Exception detected creating loadboard "<<partNum
                     <<"\n   "<<e.getErrorData().getDetail()<<std::endl;
        }
        catch (std::exception &e) { 
            std::cout<<"***OpenAutoCalLoadboard: Std::Exception detected creating loadboard "<<partNum
                     <<"\n   "<<e.what()<<std::endl;
        }
        catch (...) { 
            std::cout<<"***OpenAutoCalLoadboard: Unknown-Exception detected creating loadboard "<<partNum
                     <<std::endl;
        }
        Cosmos::BaseException::clearException();
    }
    return UTL::RF_AUTOCAL_COULD_NOT_OPEN;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// LB_MAIN::Open()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UTL::RF_AUTOCAL_TYPE LB_MAIN::Probe()
{
    if (_currLbrd) 
        return _currLbrd->Type();

    LbrdHelper &hlpr(LbrdHelper::get());
    hlpr.detectLoadboard(); // Re-read loadboard ID.
    std::string partNum(hlpr.lbrdId().partNum());  // use 9 digit full partnumber/Variation
    partNum += "-";
    partNum += hlpr.lbrdId().variationId();

    // First look for explicit partNum/Variation
    LoadboardFactoryItf *factory(dynamic_cast<LoadboardFactoryItf*>
                                 (LoadboardFactoryItf::getSilo().find (Cosmos::PooledString(partNum.c_str()))));
    if (!factory) {
        partNum.back() = 'X'; // Turn last digit of variation to don't care.
        factory = dynamic_cast<LoadboardFactoryItf*>(LoadboardFactoryItf::getSilo().find(Cosmos::PooledString(partNum.c_str())));
    }
    if (!factory) // If not specific Factory, try testhead / instrument setup topFactory.
        factory = LoadboardFactoryItf::topFactory();
    if (factory) 
        return factory->probe(partNum);

    return UTL::RF_AUTOCAL_NONE;
}

UTL::RF_AUTOCAL_STATUS LB_MAIN::Close()
{
    LB_MAIN *lb(_currLbrd);
    _currLbrd = 0;
    if (lb) {
        lb->_close();
        delete lb;
        std::cout << "RF Calibration Fixture: Closed." << std::endl;
    }
    return UTL::RF_AUTOCAL_OK;
}

bool LB_MAIN::Valid(const bool log) 
{
    if (log && !_currLbrd)
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "RF LB: Fixture not open", 
                        UTL::NO_SITES, UTL::UTL_VOID, __FILE__, __LINE__);

    return _currLbrd != 0;
}

const std::string &LB_MAIN::SerialNumber()
{
    return LbrdHelper::get().lbrdId().serialNum();
}

//----------------------------------------------------------------------------------------------------
LB_MAIN::LB_MAIN()
{
}

LB_MAIN::~LB_MAIN()
{
}

LB_MAIN& LB_MAIN::LB()
{
    if (!_currLbrd) return LbrdHelper::get();
    return *_currLbrd;
}

RFS::LB_DIO& LB_MAIN::DIO() 
{
    return LbrdHelper::get().DIO();
}

RFS::LB_FACTORS& LB_MAIN::Factors() 
{
    return LbrdHelper::get().Factors();
}

RFS::LB_ENR& LB_MAIN::Enrs() 
{
    return LbrdHelper::get().Enrs();
}

RFS::LB_ENRSPARAMETERS& LB_MAIN::ENRSParams() 
{
    return LbrdHelper::get().ENRSParams();
}

RFS::LB_INFO& LB_MAIN::Info() 
{
    return LbrdHelper::get().Info();
}

RFS::LB_METER& LB_MAIN::Meter() 
{
    return LbrdHelper::get().Meter();
}

RFS::LB_SOURCE& LB_MAIN::Source() 
{
    return LbrdHelper::get().Source();
}

RFS::LB_SWITCHES& LB_MAIN::Switches() 
{
    return LbrdHelper::get().Switches();
}

UTL::RF_AUTOCAL_TYPE LB_MAIN::Type() 
{
    return LbrdHelper::get().Type();
}

int LB_MAIN::MeterID(int) 
{
    return LbrdHelper::get().MeterID(1);
}

//---------------------------------------------------------------------------------------------
bool LB_MAIN::hasDIO()
{
    return &this->DIO() != &LbrdHelper::get().DIO();
}

bool LB_MAIN::hasFactors()
{
    return &this->Factors() != &LbrdHelper::get().Factors();
}

bool LB_MAIN::hasEnrs()
{
    return &this->Enrs() != &LbrdHelper::get().Enrs();
}

bool LB_MAIN::hasENRSParams()
{
    return &this->ENRSParams() != &LbrdHelper::get().ENRSParams();
}

bool LB_MAIN::hasInfo()
{
    return &this->Info() != &LbrdHelper::get().Info();
}

bool LB_MAIN::hasMeter()
{
    return &this->Meter() != &LbrdHelper::get().Meter();
}

bool LB_MAIN::hasSource()
{
    return &this->Source() != &LbrdHelper::get().Source();
}

bool LB_MAIN::hasSwitches()
{
    return &this->Switches() != &LbrdHelper::get().Switches();
}


//---------------------------------------------------------------------------------------------
const std::string &RFS::LB_ENR::GetSN() const 
{
    return LbrdHelper::get().emptyString();
}

const std::string &RFS::LB_INFO::Get(const std::string&) 
{
    return LbrdHelper::get().emptyString();
}

//---------------------------------------------------------------------------------------------

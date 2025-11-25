#pragma once

// Conversion to TesterBus support.  
//  hssinterface is registered by the 
//    /vobs/idrivers/config/xseries_configXseries/Configurator
//
//  Without a valid configurator, the hssinterface provides a null (no HW interface).

namespace LTXC { namespace Core { class RegisterBus; class InstrumentId; } }

class hsshugebox {
public:
    virtual ~hsshugebox() {}

	virtual void poke ( unsigned int addr, unsigned int  data ) =0;
	virtual void peek ( unsigned int addr, unsigned int &data ) =0;
    virtual LTXC::Core::RegisterBus *rawBus() { return 0; } // Actual interface to HW.
    virtual const char* name() const =0;
};

class hssbigbox {
public:
    virtual ~hssbigbox() {}

    virtual const char* name() const =0;
	virtual void poke      ( unsigned int addr, unsigned short  data ) =0;
	virtual void peek      ( unsigned int addr, unsigned short &data ) =0;
    virtual LTXC::Core::RegisterBus *rawBus() { return 0; } // Actual interface to HW (with dmaRead support).
};

class hssinterface {
 public:
    virtual const char* name() const =0;
    virtual bool        hwIsAvailable() const =0;
    virtual bool        configDmaBuffer() =0;
    virtual bool        enableHugeBox() =0;

	virtual const LTXC::Core::InstrumentId &getInterfaceId() const =0;

    // These interfaces are handled by testerBus for sim-trace logging support.
    //  python regTalk & bringup tools will have consistent support capability.
    virtual hsshugebox &getHugeBox() =0;
    virtual hssbigbox  &getBigBox() =0;
    virtual LTXC::Core::RegisterBus *getEdtBus(const std::string& whichBus) { return 0;}
    static hssinterface &get(); // Returns registered or null interface. 

    // /vobs/idriver/config/xseries_config/XseriesConfigurator
    //  registers the real hw interface
    static bool registerInterface(hssinterface&); 
};

namespace LTXC {
    namespace HssInterface { // Interface module to the /dev/edt0 device driver.
        // for usage in the /vobs/idriver/config/xseries_config/XseriesConfigurator.
        hssinterface &edtHwDriver(); // access to the edt driver. 
        // Bus's this returns are raw interfaces and do not have testerBus sim-trace logging.
    }
}


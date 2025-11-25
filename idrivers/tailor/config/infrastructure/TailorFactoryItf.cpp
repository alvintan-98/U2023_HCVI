/*************************************************************************\    
* (c) Copyright 2014-2015 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "cosmlib/silo/Silo.h"
#include "TailorInstrument.h"

using namespace LTXC;
using Tailor::TailorFactoryItf;

//-----------------------------------------------------------------------------
namespace {
    // Tailor Factory:
    //   Two Factories with same name.
    //   1. == Phoenix::TailorInstrument factory. The base instrument.
    //   2. == Tailor::TailorInstrModule factory. The module to add.

    // In realMode, the Phoenix::Configurator only see's the Phoenix::TailorInstrument ID.
    //   Phoenix::TailorInstrument is instantiated with I2c0-ID (TailorInstr) by PhxConfig
    //
    // In simMode, 
    //   Phoenix::TailorInstrument must be instantiated with the specializedID.
    //   This is accomplished by registering the specializedId name for both the 
    //      Phoenix Instrument Factory and the TailorInstrModule factory.
    //      Here the TailorInstrument is created with 

    class TailorFactoryItem : public Cosmos::SiloFactoryInterface {
        TailorFactoryItf *_fac;
    public:
        TailorFactoryItem(const Cosmos::PooledString &name, TailorFactoryItf *ref):
            Cosmos::SiloFactoryInterface(name, getSilo()), _fac(ref) {}
        ~TailorFactoryItem() {}

        static Cosmos::Silo &getSilo() {
            static Cosmos::Silo *silo(&Cosmos::Silo::Manager::getSilo(Cosmos::PooledString("TailorInstrFactory")));
            return *silo;
        }

        static CommonSys::PluginFinder &getPlugins() { // Tailor plugins are a subclass of PHX.
            static CommonSys::PluginFinder *plugins(new CommonSys::PluginFinder(Cosmos::PooledString("PHX")));
            return *plugins;
        }

        TailorFactoryItf *getFac() const { return _fac; }

    private: //< Disallowed copies of any type.
        TailorFactoryItem(const TailorFactoryItem&);
        TailorFactoryItem &operator=(const TailorFactoryItem&);
    };

    class DualTailorFactory : public Phoenix::InstrumentFactory<Tailor::TailorInstrument> {
        TailorFactoryItem _tFacItem;
    public:
        DualTailorFactory(const char *name, TailorFactoryItf *fac):
            Phoenix::InstrumentFactory<Tailor::TailorInstrument>(name, Phoenix::InstrumentPciFabric::TuxedoIfc),
            _tFacItem(getName(), fac) {
        }
        ~DualTailorFactory() { 
        }

        void identifyUnisonIDrivers() {
            if (_tFacItem.getFac())
                _tFacItem.getFac()->identifyUnisonIDrivers();

            identifyUnisonIDrivers(); // Also have our base board identify its provided drivers.
        }

        // Plugin path must be from TailorModSilo.  Phoenix::TailorInstr is part of system lib.
        Cosmos::PooledString pluginPath() { return _tFacItem.pluginPath(); }

    private: //< Disallowed copies of any type.
        DualTailorFactory(const DualTailorFactory&);
        DualTailorFactory &operator=(const DualTailorFactory&);
    };

    class MappedTailorFactory : public Phoenix::InstrFactoryItf {
        TailorFactoryItem _tFacItem;
        Phoenix::InstrFactoryItf *_baseFac; // Base Phoenix instrument our name is mapped to.
    public:
        MappedTailorFactory(const char *name, Cosmos::PooledString base, TailorFactoryItf *fac):
            InstrFactoryItf(Cosmos::PooledString(name)),
            _tFacItem(getName(), fac),
            _baseFac(dynamic_cast<Phoenix::InstrFactoryItf*>(getSilo().find(base))) {

            if (!_baseFac || _baseFac->pluginPath().empty()) { // Try loading plugin if factory not already available.
                bool err(true);
                try { // Also re-dlopen if plugin path not set (which indicates a dll dependency load), so not unloaded.
                    // Loaded instrument plugin, try finding instrument instance again
                    if (TailorFactoryItem::getPlugins().find(base, true)) // Phx/Tailor accumulate in same plugin space.
                        _baseFac = dynamic_cast<Phoenix::InstrFactoryItf*>(getSilo().find(base));
                    err = false;
                }
                catch (Cosmos::BaseException &e) { 
                    std::cout<<"***TailorConfig: Exception detected loading PhoenixInstrFactory "
                             <<name<<" parent= "<<base<<std::endl
                             <<"   "<<e.getErrorData().getDetail()<<std::endl;
                }
                catch (std::exception &e) { 
                    std::cout<<"***TailorConfig: Std::Exception detected loading PhoenixInstrFactory "
                             <<name<<" parent= "<<base<<std::endl
                             <<"   "<<e.what()<<std::endl;
                }
                catch (...) { 
                    std::cout<<"***TailorConfig: Unknown-Exception detected loading PhoenixInstrFactory "
                             <<name<<" parent= "<<base<<std::endl;
                }
                Cosmos::BaseException::clearException();
            }
        }
        ~MappedTailorFactory() { 
        }
        // Plugin path must be from TailorModSilo.  
        Cosmos::PooledString pluginPath() { return _tFacItem.pluginPath(); }

        void identifyUnisonIDrivers() { // Identify both the Tailor and base instr drivers.
            if (_tFacItem.getFac()) 
                _tFacItem.getFac()->identifyUnisonIDrivers();
            if (_baseFac)
                _baseFac->identifyUnisonIDrivers();
        }

        Core::Instrument *create(const Core::InstrumentId &id, Phoenix::InstrumentPciFabric &pci) {
            if (_baseFac) return _baseFac->create(id, pci);
            return 0;
        }

    private: //< Disallowed copies of any type.
        MappedTailorFactory(const MappedTailorFactory&);
        MappedTailorFactory &operator=(const MappedTailorFactory&);
    };
}

//-----------------------------------------------------------------------------
TailorFactoryItf::TailorFactoryItf(const char *name, enum TailorFactoryItf::ModuleType m):
    _instrFac(new DualTailorFactory(name, this)), _modType(m)
{
}

TailorFactoryItf::TailorFactoryItf(const char *name, const std::string &facName):
    _instrFac(new MappedTailorFactory(name, Cosmos::PooledString(facName.c_str()), this)), 
    _modType(TopHat_V1)
{
}

TailorFactoryItf::~TailorFactoryItf()
{
    delete _instrFac;
}

const std::string &TailorFactoryItf::name()
{
    return _instrFac->name();
}

const std::string &TailorFactoryItf::findInstallDir()
{
    return _instrFac->findInstallDir();
}

//------------------------------------------------------------------------------
// static helper method.
TailorFactoryItf *TailorFactoryItf::findFactory(const Core::InstrumentId &modId)
{
	std::string idName(modId.getSystemDriverName());
	Cosmos::PooledString facName(idName.c_str());
	if (idName != modId.getFullName()) 
		idName += ", Id="+modId.getFullName();

    Cosmos::Silo &silo(TailorFactoryItem::getSilo());

    TailorFactoryItem 
		*item(dynamic_cast<TailorFactoryItem*>(silo.find(facName)));

	if (!item || item->pluginPath().empty()) { // Try loading plugin if factory not already available.
		bool err(true);
		try { // Also re-dlopen if plugin path not set (which indicates a dll dependency load), so not unloaded.
			// Loaded instrument plugin, try finding instrument instance again
            if (TailorFactoryItem::getPlugins().find(facName, true))
				item = dynamic_cast<TailorFactoryItem*>(silo.find(facName));
			err = false;
		}
		catch (Cosmos::BaseException &e) { 
			std::cout<<"***TailorConfig: Exception detected loading factory "
					 <<idName<<std::endl<<"   "<<e.getErrorData().getDetail()<<std::endl;
		}
		catch (std::exception &e) { 
			std::cout<<"***TailorConfig: Std::Exception detected loading factory "
					 <<idName<<std::endl<<"   "<<e.what()<<std::endl;
		}
		catch (...) { 
			std::cout<<"***TailorConfig: Unknown-Exception detected loading factory "
					 <<idName<<std::endl;
		}
		Cosmos::BaseException::clearException();

		if (err)
			return 0;
    }
    if (item) return item->getFac();
    return 0;
}

Tailor::TailorInstrModule *TailorFactoryItf::createModule(const Core::InstrumentId &id, 
                                                          Tailor::TailorHwInterface &hwItf) 
{
    // Valid IdEeprom detected, find the factory.
    Tailor::TailorFactoryItf *factory(Tailor::TailorFactoryItf::findFactory(id));

    std::string idName(id.getSystemDriverName());
    if (idName != id.getFullName()) 
        idName += ", Id="+id.getFullName();

    // Finally return the created TailorInstrModule.
    Tailor::TailorInstrModule *tailorMod(0);
    if (factory) {
        try {
            tailorMod = factory->create(id, hwItf);
        }
        catch (Cosmos::BaseException &e) { 
            std::cout<<"***"<<hwItf.parentInstrInfo().getIndexName()
                     <<"-TailorConfig: Exception detected creating instrument "
                     <<idName<<std::endl<<"   "<<e.getErrorData().getDetail()<<std::endl;
        }
        catch (std::exception &e) { 
            std::cout<<"***"<<hwItf.parentInstrInfo().getIndexName()
                     <<"-TailorConfig: Std::Exception detected creating instrument "
                     <<idName<<std::endl<<"   "<<e.what()<<std::endl;
        }
        catch (...) { 
            std::cout<<"***"<<hwItf.parentInstrInfo().getIndexName()
                     <<"-TailorConfig: Unknown-Exception detected creating instrument "
                     <<idName<<std::endl;
        }
        Cosmos::BaseException::clearException();
    }
    else
        std::cout <<"***"<<hwItf.parentInstrInfo().getIndexName()
                  <<"-TailorConfig: Could not load instrument plugin, unknown instrument name : "
                  <<idName<< std::endl;
    
    return tailorMod;
}

//-----------------------------------------------------------------------------

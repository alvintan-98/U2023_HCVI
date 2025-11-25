#pragma once
/*************************************************************************\    
* (c) Copyright 2014-2015 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Tailor::UcstInstrument derived from a TailorInstrModule:
 *    This is a Tailor::TopHat instrument.
 *
 *    The modules is responsible to get the Ucst FPGA loaded.
 *     and register the IDriver driver.
*/

#include "config/infrastructures/PhxInfrastruc/databus/SpiCpiRegBus.h"
#include "tailor/config/infrastructure/TailorInstrModule.h"
#include "tailor/config/infrastructure/TailorSpi.h"

namespace LTXC {
  namespace Tailor {

    //-------------------------------------------------------------------
    class UcstInstrument : public Tailor::TailorInstrModule {
      class UCSTBaseFpga : public Core::JTagFpga {
	Core::Fpga::LoadAssist *_loadPort;
      public: 
	//------------------------------------------------------------------
	UCSTBaseFpga(const Core::InstrumentInfo&, const std::string &name, Core::Fpga::LoadAssist *ld=0);
	virtual ~UCSTBaseFpga();
	
	virtual Core::Fpga::LoadAssist *getLoadAssist() const { return _loadPort; }
      private: // Disallow copies of any kind.
	UCSTBaseFpga(const UCSTBaseFpga&);
	UCSTBaseFpga &operator=(const UCSTBaseFpga&);
      };

      class UCSTBaseLoadPort : public Core::Fpga::LoadAssist {
	const UcstInstrument &_inst;
	public:
	  UCSTBaseLoadPort(const UcstInstrument&);
	  void triggerLoad(Core::HWContext&);

	private:
	  UCSTBaseLoadPort(const UCSTBaseLoadPort&);
	  UCSTBaseLoadPort &operator=(const UCSTBaseLoadPort&);
      };

      class UcstJTagPort : public Core::JTagPort { // Multiplexed JTAG port for channel FPGA's
      public:
        UcstJTagPort(Core::JTagPort &port, int muxId, Core::RegisterBus &bus);
        virtual ~UcstJTagPort();
        virtual int init(Core::HWContext &hwc);
        virtual void write(Core::HWContext &hwc, unsigned int data, bool fastFlg=false);
        virtual unsigned int read(Core::HWContext &hwc, int numBits) const;

      private:
        Core::RegisterBus &_regBus;
        Core::JTagPort &_basePort;
        int _muxId;

        // Disallow copies of any kind
        UcstJTagPort(const UcstJTagPort&)=delete;
        UcstJTagPort &operator=(const UcstJTagPort&)=delete;
      };

      class UcstChannel : public Core::InstrumentModule { // Encapsulate the details of each channel block
      public:
        UcstChannel(const Core::InstrumentId&, UcstInstrument&, int chanNum);
        virtual ~UcstChannel();

        void finalizeConstruction(); // Bus registration

        bool isAlive(Core::HWContext&, std::ostream *str=0) const;

        virtual void configFinalize(Core::HWContext&, ConfigMode cmode);
        // Fully initialize / reset module.
        virtual void selfReset(Core::HWContext&);

	void validatePorts(Core::HWContext &) const;

      private:
        UcstInstrument &_parent;
        Tailor::TailorHwInterface &_hwItf;
        int _chanNum;
        UcstJTagPort _chanJTagPort;
        Core::JTagFpga _chFpgaA;
        Core::JTagFpga _chFpgaB;
        Cosmos::Mutex _serialMutex;
        TailorSpi _spiBusA;
        TailorSpi _spiBusB;
        Phoenix::SpiCpiRegBus _spiRegBusA;
        Phoenix::SpiCpiRegBus _spiRegBusB;
        Core::RegisterBus& _busA;
        Core::RegisterBus& _busB;

        //< Disallowed copies of any type.
        UcstChannel(const UcstChannel&);
        UcstChannel &operator=(const UcstChannel&);
      };

    public:
      UcstInstrument(const Core::InstrumentId&, Tailor::TailorHwInterface&);
      virtual ~UcstInstrument();
            
      void finalizeConstruction();

      // Our required methods to implement.
      static void identifyUnisonIDrivers();

      void instantiateDrivers();
      const std::string &getInstallDir() const;
      const std::string &getFactoryName() const;
      bool isAlive(Core::HWContext&, std::ostream *str=0) const;

      int getResourceSpaceSize() const { return 12; } // Ucst-channel HV_MODE register needs 12 resources.

      // createSpecialGroups, create special ResourceGroups for the instrument
      virtual void createSpecialGroups();

      virtual void configFinalize(Core::HWContext&, ConfigMode cmode);
      virtual void configInitialize(Core::HWContext&, ConfigMode cmode);

      // Fully initialize / reset module.
      virtual void selfReset(Core::HWContext&);

      void validateChanPorts(Core::HWContext&) const;

    private:
      // The I2C and SPI serial busses are both on the same segment so
      // the SW will deal with them using a common data-flow interlock mechanism
      // so the interfaces are only used 1 at a time.
      Cosmos::Mutex _serialMutex;

      UCSTBaseLoadPort _UCSTFpgaLoadPort;
      UCSTBaseFpga _baseFpga;
      UcstChannel _chan0;
      UcstChannel _chan1;
      UcstChannel _chan2;
      UcstChannel _chan3;
      UcstChannel _chan4;
      UcstChannel _chan5;
      UcstChannel _chan6;
      UcstChannel _chan7;

      //< Disallowed copies of any type.
      UcstInstrument(const UcstInstrument&) = delete;
      UcstInstrument &operator=(const UcstInstrument&) = delete;
    };

    //-------------------------------------------------------------------
  }
}

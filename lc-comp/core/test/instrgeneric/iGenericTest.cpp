#include "cosmlib/unit_test/UnitTest.h"
#include "cap/area/CapArea.h"
#include "cap/worker/capconnect/BusyMonitor.h"
#include "cosmlib/exception/Exceptions.h"
#include "cosmlib/file/FileUtil.h"
#include "testerbus/itacap/ItaDriver.h"
#include "testerbus/itacap/ItaDriverCapability.h"
#include "testerbus/itacap/ItaFactory.h"
#include "testerbus/itacap/ItaFactoryCapability.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/silo/Silo.h"
#include "cosmlib/thread_support/ThreadTagger.h"
#include "cosmlib/time/CpuTickTime.h"

#include "instrument_generic/fpga/JTagEepFpga.h"
#include "instrument_generic/generic/IdEeprom.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "instrument_generic/i2c/I2cEepromT1.h"
#include "instrument_generic/jtag/JTagMaster.h"
#include "instrument_generic/pci/Plx8664.h"
#include "instrument_generic/pci/Plx8112.h"
#include "instrument_generic/spi/SpiFlashX25.h"
#include "instrument_generic/usb/USB_TI73x0.h"

#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/NestedRsrcIter.h"
#include "testerbus/resource/ResourceMemory.h"
#include "testerbus/resource/SitelessHwResource.h"

#include "cosmlib/string_util/OStreamFlags.h"

#include <sstream>
#include <fstream>
#include <iomanip>

using namespace LTXC;

//----------------------------------------------------------------------------------
class IGTest : public Cosmos::UnitTest {
public:
	IGTest(int argc, char *argv[]);
	~IGTest() {};
	void Run();

private:
	bool processInput(int argc, char *argv[]);
	void printHelp();

	void runCapTests(Cosmos::CapArea::Pointer);
	void runSitelessRsrcTests();

	void runNestedRsrcIterTests();

	int displayAll;
	bool doCheck;
	bool capServer;
};

namespace {
	Cosmos::Mutex _theMutex; 
	const std::string _nullStr;

	class DmyRegBus : public Core::RegisterBus {
		const Core::InstrumentInfo &_iInfo;
		const std::string _name;
		const Core::ResourceId *_rsrcId;

		std::string getName(bool fullPath) const { 
			if (!fullPath) return _name;
			return _iInfo.getPathName() + "." + _name; }
		const Core::ResourceId &getRsrcId() const { return *_rsrcId; }
		int getBaseRsrc() const { 
			if (!_rsrcId->getMask().empty()) 
				return _rsrcId->getMask().first();
			return 0; 
		}
		void setResource(const Core::Resource&, Core::Register&) {}
		void write(unsigned int hwaddr, unsigned int) {}
		unsigned int read(unsigned int hwaddr) { return 0; }
		Core::HwStatus::TagPtr getTag(unsigned int ud) { return new Core::BasicDelayTag(ud); }
	public:
		DmyRegBus(const Core::InstrumentInfo &i, const std::string &n): 
			_iInfo(i), _name(n), 
			_rsrcId(&Core::ResourceManager::Reference().getNullResourceGroup()) {
		}
		~DmyRegBus() {
		}
		void assignRsrcId(const Core::ResourceId &id) { _rsrcId = &id; }
	private: // Disallow copies of any kind.
		DmyRegBus(const DmyRegBus&);
		DmyRegBus &operator=(const DmyRegBus&);
	};

	class DmyJPort : public Core::JTagPort {
	public:
		DmyJPort(Core::JTagMaster &jM, int i, const std::string &n):
			JTagPort(jM,i,n) { registerPort(); }
		~DmyJPort() { } 
		int init(Core::HWContext&)                        { return 20; }
		void write(Core::HWContext&, unsigned int, bool)  {}
		unsigned int read(Core::HWContext&, int) const    { return 0; }
	private: // Disallow copies of any kind.
		DmyJPort(const DmyJPort&);
		DmyJPort &operator=(const DmyJPort&);
	};

	class DmyBusModule : public Core::InstrumentBusSM {
		DmyRegBus _segBus0, _segBus1, _segBus2;
		Core::I2C_Bus &_i2cBus;
		Core::SPI_Bus &_spiPort; // Spi ports are per-device.
		Cosmos::Mutex _serMutex;
		Core::JTagMaster _jMasterA, _jMasterB;
		DmyJPort _jPortA0, _jPortA1, _jPortB0, _jPortB1;
		Core::SPI_FlashX25      _calFlash;
		Core::IdEeprom          _instrId;
		Core::InstrumentHistory _instrHist;
		Core::JTagFpga          _ourFpga;
		Core::EventLink         _eventLink;
		Cosmos::BitMask _seg1Msk, _seg2Msk;
	public:
		DmyBusModule(Core::InstrumentInfo &iInfo):
			InstrumentBusSM(iInfo, "DmyBusModule"),
			_segBus0(iInfo, "Seg0"), 
			_segBus1(iInfo, "Seg1"),
			_segBus2(iInfo, "Seg2"),
			_i2cBus(Core::I2C_Bus::getNullBus()),
			_spiPort(Core::SPI_Bus::getNullBus()),
			_serMutex(__FILE__),
			_jMasterA(iInfo, "MasterA", _serMutex),
			_jMasterB(iInfo, "MasterB", _serMutex),
			_jPortA0(_jMasterA, 0, "JTagA0"), 
			_jPortA1(_jMasterA, 1, "JTagA1"), 
			_jPortB0(_jMasterB, 0, "JTagB0"), 
			_jPortB1(_jMasterB, 1, "JTagB1"), 
			_calFlash(iInfo, "CalFlash", _spiPort, 0x800000),
			_instrId  (new Core::I2C_EepromT1(iInfo,   "IId", _i2cBus, 0, 8192, 32)),
			_instrHist(new Core::I2C_EepromT1(iInfo, "IHist", _i2cBus, 1, 8192, 32)),
			_ourFpga(iInfo, "BusIF"),
			_eventLink(iInfo)
		{
			// Register all our buses.  Assure tables are filled in proper order.
			_regBuses.push_back(&_segBus0);
			_regBuses.push_back(&_segBus1);
			_regBuses.push_back(&_segBus2);
			_i2cBuses.push_back(&_i2cBus);
			_jtagPorts.push_back(&_jPortA0);
			_jtagPorts.push_back(&_jPortA1);
			_jtagPorts.push_back(&_jPortB0);
			_jtagPorts.push_back(&_jPortB1);
			registerFpga(_ourFpga); // Register our Fpga to our module.
		}
		~DmyBusModule() {}

		bool isAlive(Core::HWContext&, std::ostream *str) const { 
			bool alive(true);
			if (str) *str << getStateString(alive);
			return alive; }

		Core::IdEeprom          &idEeprom()     { return _instrId;   }
		Core::InstrumentHistory &instrHistory() { return _instrHist; }
		Core::Eeprom            &calDataStore() { return _calFlash;  }
		Core::EventLink         &getEventLink() { return _eventLink; }

		Core::RegisterBus &getAssignedRegBus(int id) {
			if (_seg2Msk.empty()) return _segBus1; // Seg1 is default if Seg2 is empty.
			if (_seg1Msk.empty()) return _segBus2; // Seg2 is default if Seg1 is empty.
			return (_seg2Msk[id]) ? _segBus2 : _segBus1; }

		bool checkAndClearStatus(Core::TesterBus::ErrorStatus&) { return false; }
		void busInit () {}

		void initBus(int segId, const Cosmos::BitMask &seg) { 
			if (segId == 1) _seg1Msk = seg;
			if (segId == 2) _seg2Msk = seg;
		}
		void assignBusMod(int id, InstrumentModule &mod) {
			mod.setRsrcList(id==1?_seg1Msk:_seg2Msk);
			if (id == 1) _segBus1.assignRsrcId(mod.getRsrcId());
			else         _segBus2.assignRsrcId(mod.getRsrcId());
		}
		void finalizeConstruction(Core::JTagDevice *jdev) {
			if (jdev) _ourFpga.setJTagDevice(*jdev); // Update our jtag device info.
			_jMasterA.configure(); // Then configure JTag (without HW access).
			_jMasterB.configure(); // Then configure JTag (without HW access).
		}
		void validateJTag(Core::HWContext &cxt) {
			_jMasterA.validatePorts(cxt); // Then configure JTag (without HW access).
			_jMasterB.validatePorts(cxt); // Then configure JTag (without HW access).
		}
		void displayExtra(Core::HWContext &cxt, std::ostream &str, 
						  Core::ConfigDisplay::Flags flgs, const std::string &offs) const {
			if (flgs & Core::ConfigDisplay::Extra) {
				_jMasterA.displayConfig(cxt, str, flgs, offs);
				_jMasterB.displayConfig(cxt, str, flgs, offs);
			}
		}

		static const Core::JTagDevice::DevControl &getJTagDevControl() {
			return Core::JTagDevice::getControl("EP2AGX"); } // Default BusFpga is a Altera Arria2GX

	private: // Disallow copies of any kind.
		//-----------------------------------------------------------------------------
		void print(std::ostream &str) const
		{
			if(Cosmos::OStreamFlags::isXml(str))
				str <<std::hex<<"<BusSM>"
					<< "<Rsrc>0x"<<getBaseRsrc()<<"</Rsrc>"
					<<std::dec<<"</BusSM>";
			else
				str <<std::hex<<std::setfill('0') 
					<<"BusSM:: " << getName() << " Bus ID 0x" << std::setw(5)<<getSlotId()
					<<"/0x"<< std::setw(4)<<getBaseRsrc()
					<<std::dec<<std::setfill(' ') 
					;
		}
		DmyBusModule(const DmyBusModule&);
		DmyBusModule &operator=(const DmyBusModule&);
	};

	Cosmos::CapImpl::DriverDesc _dmyFacDesc("DummyItaFactory description");
	Cosmos::CapImpl::CallbackToken tStrD("StrD","String    Driver value");
	Cosmos::CapImpl::CallbackToken tIntD("IntD","Integer   Driver value");
	Cosmos::CapImpl::CallbackToken tPerD("PerD","PerRsrc Driver value");
	Cosmos::CapImpl::CallbackToken tDblD("DblD","Double/LL Driver value");
	Cosmos::CapImpl::CallbackToken tIntF("IntF","Integer   Factory value");
	Cosmos::CapImpl::CallbackToken tDblF("DblF","Double/LL Factory value");
	Cosmos::CapImpl::CallbackToken tPerF("PerF","PerRsrc Factory value");
	Cosmos::CapImpl::CallbackToken tDspD("DispD","Display rsrcMem contents");
	Cosmos::CapImpl::CallbackToken tDspF("DispF","Display rsrcMem contents");
	Cosmos::CapImpl::CallbackToken tDoPr("DoPrint","Enable printing of data access");
	bool doPrint(false);

	class DmyItaFactory : public Core::ItaFactory {

		class MyDriver : public Core::ItaDriver {
			std::string _sval;
			double      _dval;
			int         _ival;
			Core::ResourceMemory<int> _pRsrc;

		public:
			MyDriver(DmyItaFactory &p): ItaDriver(p), _dval(-5), _ival(33) {}
			~MyDriver() {}

			void setStr (const Cosmos::Token&, const std::string &val, Core::ItaContext&, bool) { _sval = val; }
			void getStr (const Cosmos::Token&, std::string &val, Core::ItaContext&) { val = _sval; }
			void getStrs(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Core::ItaContext&) {
				arr.resize(2);
				arr[0] = _sval;
				arr[1] = getName();
			}

			void setI(const Cosmos::Token&, int val, Core::ItaContext&, bool) { 
				if (doPrint) std::cout<<"       "<<getParent().getName()<<".setI = "<<std::hex<<val<<std::dec<<std::endl;
				_ival = val; }
			void getI(const Cosmos::Token&, int &val, Core::ItaContext&)      { 
				val = _ival; 
				if (doPrint) std::cout<<"       "<<getParent().getName()<<".getI = "<<std::hex<<val<<std::dec<<std::endl;
			}

			void setD (const Cosmos::Token&, double val, Core::ItaContext&, bool) { 
				if (doPrint) std::cout<<"       "<<getParent().getName()<<".setD = "<<Cosmos::RealValue(val)<<std::endl; 
				_dval = val; }
			void getD (const Cosmos::Token&, double &val, Core::ItaContext&) { 
				val = _dval;
				if (doPrint) std::cout<<"       "<<getParent().getName()<<".getD = "<<Cosmos::RealValue(val)<<std::endl; 
			}

			void setP(const Cosmos::Token&, int val, Core::ItaContext &cxt, bool) { 
				if (doPrint) std::cout<<"    "<<getName()<<".setP("<<cxt.getResource().getName()
									  <<") = "<<std::hex<<val<<std::dec<<std::endl;
				_pRsrc.assign(cxt.getResource(), val); }
			void getP(const Cosmos::Token&, int &val, Core::ItaContext &cxt) {
				Core::ResourceMemory<int>::iterator itr(_pRsrc.find(cxt.getResource())); 
				val = itr.atEnd() ? 0 : itr.data();
				if (doPrint) std::cout<<"    "<<getName()<<".getP("<<cxt.getResource().getName()
									  <<") = "<<std::hex<<val<<std::dec
									  <<(itr.atEnd()?" **AtEnd**":"")<<std::endl;
			}
			void disp(const Cosmos::Token&, std::string &val, Core::ItaContext &cxt) {
				std::stringstream sstr;
				_pRsrc.print(sstr);
				val = sstr.str();
			}

			void setDs(const Cosmos::Token&, const std::string &val, Core::ItaContext&, bool) { 
				_dval = strtod(val.c_str(), 0); }
			void getDs(const Cosmos::Token&, std::string &val, Core::ItaContext&) {
				std::stringstream sstr;
				sstr<<_dval;
				val = sstr.str();
			}

		private:
			MyDriver(const MyDriver&);
			MyDriver &operator=(const MyDriver&);
		};

		Cosmos::Mutex _gblMu;
		int    _glbI;
		double _glbD;
		Core::ResourceMemory<int> _gblRsrc;

		const Cosmos::CapImpl::DriverDesc &getDescription() const { return _dmyFacDesc; }
		void updateDependencies() {
			std::cout<<"  UpdateDependencies : ItaFac="<<getName()<<std::endl;
		}
		void doInit(Core::ItaContext &cxt) {
			std::cout<<"  DoInit : ItaFac="<<getName()
					 <<", Rsrc="<<cxt.getResource()<<std::endl;
		}
		void doReset(Core::ItaContext &cxt) {
			Cosmos::Mutex::Lock lock(_gblMu);
			_gblRsrc.clear();
			std::cout<<"  DoReset: ItaFac="<<getName()
					 <<", Rsrc="<<cxt.getResource()<<std::endl;
		}
		~DmyItaFactory() {} // Only deletable by baseclass destroy method.

		void enPrnt(const Cosmos::Token&, bool val, Core::ItaContext&, bool) {
		    doPrint = val;
		}

		void setI(const Cosmos::Token&, int val, Core::ItaContext&, bool) {
			if (doPrint) std::cout<<"       "<<getName()<<".setI = "<<std::hex<<val<<std::dec<<std::endl;
			_glbI = val;
		}
		void getI(const Cosmos::Token&, int &val, Core::ItaContext&) {
			val = _glbI;
			if (doPrint) std::cout<<"       "<<getName()<<".getI = "<<std::hex<<val<<std::dec<<std::endl;
		}

		void setP(const Cosmos::Token&, int val, Core::ItaContext &cxt, bool) { 
			Cosmos::Mutex::Lock lock(_gblMu);
			if (doPrint) std::cout<<"    "<<getName()<<".setP("<<cxt.getResource().getName()
								  <<") = "<<std::hex<<val<<std::dec<<std::endl;
			_gblRsrc.assign(cxt.getResource(), val); 
		}
		void getP(const Cosmos::Token&, int &val, Core::ItaContext &cxt) {
			Cosmos::Mutex::Lock lock(_gblMu);
			Core::ResourceMemory<int>::iterator itr(_gblRsrc.find(cxt.getResource())); 
			val = itr.atEnd() ? 0 : itr.data(); 
			if (doPrint) std::cout<<"    "<<getName()<<".getP("<<cxt.getResource().getName()
								  <<") = "<<std::hex<<val<<std::dec
								  <<(itr.atEnd()?" **AtEnd**":"")<<std::endl;
		}
		void disp(const Cosmos::Token&, std::string &val, Core::ItaContext &cxt) {
			std::stringstream sstr;
			_gblRsrc.print(sstr);
			val = sstr.str();
		}

		void setD(const Cosmos::Token&, double val, Core::ItaContext&, bool) {
			if (doPrint) std::cout<<"       "<<getName()<<".setD = "<<Cosmos::RealValue(val)<<std::endl; 
			_glbD = val;
		}
		void getD(const Cosmos::Token&, double &val, Core::ItaContext&) {
			val = _glbD;
			if (doPrint) std::cout<<"       "<<getName()<<".getD = "<<Cosmos::RealValue(val)<<std::endl; 
		}

		void setDs(const Cosmos::Token&, const std::string &val, Core::ItaContext&, bool) {
			_glbD = strtod(val.c_str(),0);
		}
		void getDs(const Cosmos::Token&, std::string &val, Core::ItaContext&) {
			std::stringstream sstr;
			sstr<<_glbD;
			val = sstr.str();
		}
	public:
		DmyItaFactory(Core::InstrumentTypeInfo &tInfo):
			ItaFactory("Levels.Pmupp", tInfo), 
			_gblMu((__FILE__+getName()).c_str()), _glbI(0), _glbD(0) {
			std::cout<<"   ItaFactory created:"<<getName()<<std::endl;
			add(new Core::ItaDriverSCallback<MyDriver,DmyItaFactory>(tDspD,this,0,&MyDriver::disp));
			add(new Core::ItaDriverSCallback<MyDriver,DmyItaFactory>(tStrD,this,&MyDriver::setStr,&MyDriver::getStr,0,&MyDriver::getStrs));
			add(new Core::ItaDriverICallback<MyDriver,DmyItaFactory>(tPerD,this,&MyDriver::setP  ,&MyDriver::getP));
			add(new Core::ItaDriverICallback<MyDriver,DmyItaFactory>(tIntD,this,&MyDriver::setI  ,&MyDriver::getI));
			Core::ItaDriverAnyCallback<MyDriver,DmyItaFactory> *anyDCb;
			add(anyDCb = new Core::ItaDriverAnyCallback<MyDriver,DmyItaFactory>(tDblD,this));
			anyDCb->addD(&MyDriver::setD, &MyDriver::getD);
			anyDCb->addS(&MyDriver::setDs,&MyDriver::getDs);

			add(new Core::ItaFactoryBCallback<DmyItaFactory>(tDoPr,this,&DmyItaFactory::enPrnt,0));
			add(new Core::ItaFactorySCallback<DmyItaFactory>(tDspF,this,0,&DmyItaFactory::disp));
			add(new Core::ItaFactoryICallback<DmyItaFactory>(tIntF,this,&DmyItaFactory::setI,&DmyItaFactory::getI));
			add(new Core::ItaFactoryICallback<DmyItaFactory>(tPerF,this,&DmyItaFactory::setP,&DmyItaFactory::getP));
			Core::ItaFactoryAnyCallback<DmyItaFactory> *anyFCb;
			add(anyFCb = new Core::ItaFactoryAnyCallback<DmyItaFactory>(tDblF,this));
			anyFCb->addD(&DmyItaFactory::setD, &DmyItaFactory::getD);
			anyFCb->addS(&DmyItaFactory::setDs,&DmyItaFactory::getDs);
		}

		MyDriver *driverTokenHandler(Core::ItaContext &cxt, Core::TesterBus::ItaCallBack*) {
			MyDriver *dvr(static_cast<MyDriver*>(cxt.getDriver(this)));
			if (!dvr) cxt.setDriver(this, dvr = new MyDriver(*this));
			return dvr;
		}
		DmyItaFactory *factoryTokenHandler(Core::ItaContext&, Core::TesterBus::ItaCallBack*) {
			return this;
		}

	private:
		DmyItaFactory(const DmyItaFactory&);
		DmyItaFactory &operator=(const DmyItaFactory&);
	};

	class EvsModule : public Core::InstrumentModule {
		Core::JTagFpga _myFpga;
	public:
		EvsModule(Core::InstrumentInfo &iInfo):
			InstrumentModule(iInfo, "EVS"), _myFpga(iInfo, getName()) { 
			registerFpga(_myFpga);
		}
		~EvsModule() {}

		void setJTagDev(Core::JTagDevice *jdev) { if (jdev) _myFpga.setJTagDevice(*jdev); }

		static const Core::JTagDevice::DevControl &getJTagDevControl() {
			return Core::JTagDevice::getControl("XC5V"); } // EVS is a Virtex 5 part.

	private:
		EvsModule(const EvsModule&); // Disallow.
		EvsModule &operator=(const EvsModule&); // Disallow.
	};

	class ThcModule : public Core::InstrumentModule {
		Core::JTagEepFpga _myFpga;
	public:
		ThcModule(Core::InstrumentInfo &iInfo):
			InstrumentModule(iInfo, "THC"), _myFpga(iInfo, getName()) { 
			registerFpga(_myFpga);
		}
		~ThcModule() {}

		void setJTagDev(Core::JTagDevice *jdev) { if (jdev) _myFpga.setJTagDevice(*jdev); }
		void setJTagEep(Core::JTagDevice *jdev) { if (jdev) _myFpga.setJTagEeprom(*jdev); }

		static const Core::JTagDevice::DevControl &getJTagDevControl() {
			return Core::JTagDevice::getControl("XC3S"); } // THC is a Spartan 3AN part.
		static const Core::JTagDevice::DevControl &getJTagEepControl() {
			return Core::JTagDevice::getControl("XC5V"); }  //** pick correct type.

	private:
		ThcModule(const ThcModule&); // Disallow.
		ThcModule &operator=(const ThcModule&); // Disallow.
	};

	class DmyPciDevice : public Core::PciDevice {
		enum { BarSize=65536 };
		unsigned char *_barBuf;
        unsigned int _pciId;
	public:
		DmyPciDevice(const Core::InstrumentInfo &iInfo, const std::string &name, int id=0):
			PciDevice(iInfo, name), _barBuf(0), _pciId(id) {}
		~DmyPciDevice() {
			if (_barBuf) delete [] _barBuf;
		}
		void *getBar(unsigned int) {
			if (!_barBuf) _barBuf = new unsigned char[BarSize];
			return _barBuf;
		}
		int getBarSize(unsigned int) { return BarSize; }
		ConfigSpace &getConfigSpace() { return getNullConfig(); }
		int devIoctl(int, unsigned int, void*) { return 0; }
        unsigned int  getBus() const { return (_pciId >> 16) & 0xffff; }
		unsigned int getSlot() const { return (_pciId >> 8 ) & 0x00ff; }
		unsigned int getFunc() const { return (_pciId      ) & 0x00ff; }

	private:
		DmyPciDevice(const DmyPciDevice&);
		DmyPciDevice &operator=(const DmyPciDevice&);
	};

	class DmyThctl : public Core::Instrument {
		DmyBusModule _myBus;
		//Phoenix::CPInModule _myBus;
		EvsModule _evsMod;
		ThcModule _thcMod;
		Core::Plx8664 _imaSwitch; // Cpu entry / IMA
		Core::Plx8664 _upSwitch; // Slots 10-19 + THCtl
		Core::Plx8664 _loSwitch; // Slots  0-9
		Core::Plx8112 _spiBridge; // 8112 used for THCtl CPIn spi programming.
	public:
		DmyThctl(Core::InstrumentId &brdId): 
			Instrument(brdId), 
			_myBus(_instrInfo),
			_evsMod(_instrInfo),
			_thcMod(_instrInfo),
			_imaSwitch(new DmyPciDevice(_instrInfo, "IMA")),
			_upSwitch (new DmyPciDevice(_instrInfo, "Upper")),
			_loSwitch (new DmyPciDevice(_instrInfo, "Lower")),
			_spiBridge(new DmyPciDevice(_instrInfo, "SPIBr"))
		{
			registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
			registerModule(_evsMod);
			registerModule(_thcMod);

            std::set<std::string> ival({"Iabc"});
            std::set<std::string> cval({"C1","C2","C3"});
            std::set<std::string> xval({"X1"});
            addAttributes(Core::AttributeMap({{"IName",ival},{"Cname",cval},{"Xname",xval}}));

			//Fill in the JTag device chain objects of the PCB.
			Core::JTagPort &jtagA0(_myBus.getJTagPort("JTagA0"));
			new Core::JTagDevice(jtagA0, _imaSwitch.getName(), 2, _imaSwitch.getJTagDevControl());
			new Core::JTagDevice(jtagA0, _upSwitch.getName(),  3, _upSwitch.getJTagDevControl());
			new Core::JTagDevice(jtagA0, _loSwitch.getName(),  4, _loSwitch.getJTagDevControl());
			new Core::JTagDevice(jtagA0, _spiBridge.getName(), 5, _spiBridge.getJTagDevControl());

			Core::JTagPort &jtagB0(_myBus.getJTagPort("JTagB0"));
			_evsMod.setJTagDev(new Core::JTagDevice(jtagB0, _evsMod.getName(), 1, _evsMod.getJTagDevControl()));
			_thcMod.setJTagDev(new Core::JTagDevice(jtagB0, _thcMod.getName(), 2, _thcMod.getJTagDevControl()));
			_thcMod.setJTagEep(new Core::JTagDevice(jtagB0, "ThcEep",          3, _thcMod.getJTagEepControl()));

			// After all completion of all sections/segments finalize the Construction.
			_myBus.finalizeConstruction // Includes definition of the CPIn JTag device.
				(new Core::JTagDevice(jtagA0, "CPIn", 1, _myBus.getJTagDevControl()));
		}
	private:
		~DmyThctl() {}
		const std::string &getInstallDir() const { return _nullStr; }
		const std::string &getFactoryName() const;
		int getResourceSpaceSize() const { return 32; }
		void getThreadableRsrcTable(ThreadableRsrcTable &threadRsrcs) {}
		bool checkAndClearStatus(Core::TesterBus::ErrorStatus&) { return false; }

		void initialize(Core::HWContext&) {}
		void fullReset (Core::HWContext&) {};
		void fastReset (Core::HWContext&) {};

		void instantiateDrivers() {
			if (!getInstrTypeInfo().factoriesInstantiated())
				new DmyItaFactory(accessInstrInfo().accessTypeInfo());
		}

		void hwProbe (Core::HWContext &cxt) {
			_myBus.validateJTag(cxt); // First validate JTag, this may determine Hw module existence.
			Cosmos::BitMask seg1Msk;
			Cosmos::BitMask seg2Msk;
			for(int i(0); i < 21; ++i) seg2Msk += getBaseRsrc()+i;
			_myBus.initBus(0, Cosmos::BitMask::emptyMask()); // Update seg0 rsrc masks.
			_myBus.initBus(1, seg1Msk); // Update seg1 rsrc masks.
			_myBus.initBus(2, seg2Msk); // Update seg2 rsrc masks.
			registerRsrcList(seg1Msk + seg2Msk); // Report total to our parent.
			_state = Instanciated;
		}

		void createSpecialGroups() {
			_myBus.assignBusMod(1,_evsMod);
			_myBus.assignBusMod(2,_thcMod);
		}

		// Disallow copies of any kind.
		DmyThctl(const DmyThctl&);
		DmyThctl &operator=(const DmyThctl&);
	};

	//-----------------------------------------------------------------------
	class NamedModule : public Core::InstrumentModule {
	public:
		NamedModule(Core::InstrumentInfo &iInfo, const std::string &name): 
			InstrumentModule(iInfo, name) {}
		~NamedModule() {}
	private:
		NamedModule(const NamedModule&); // Disallow.
		NamedModule &operator=(const NamedModule&); // Disallow.
	};

	//-----------------------------------------------------------------------
	// A 96 channel dual segment instrument. (48 rsrcs per each segment).
	class DmyAInstr : public Core::Instrument {
		DmyBusModule _myBus;
		NamedModule _loOmni;
		NamedModule _hiOmni;
		Core::USB_PciHost _usb; // A basic USB host device, no devices.
	public:
		DmyAInstr(Core::InstrumentId &brdId):
			Instrument(brdId), _myBus(_instrInfo), 
			_loOmni(_instrInfo,"OmniA"), _hiOmni(_instrInfo,"OmniB"),
            _usb("USB",4,new DmyPciDevice(_instrInfo, "USB"), "XDev1,XDev2,YDev,ZDev")
		{
			registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
			registerModule(_loOmni);
			registerModule(_hiOmni);

            std::set<std::string> ival({"Ixyz"});
            std::set<std::string> cval({"C2","C3"});
            std::set<std::string> xval({"X1"});
            addAttributes(Core::AttributeMap({{"IName",ival},{"Cname",cval},{"Xname",xval}}));

            _myBus.registerUsbPort(_usb.getPortByIndex(0));
            _myBus.registerUsbPort(_usb.getPortByIndex(1));
            _myBus.registerUsbPort(_usb.getPortByIndex(2));
            _myBus.registerUsbPort(_usb.getPortByIndex(3));

			// After all completion of all sections/segments finalize the Construction.
			_myBus.finalizeConstruction // Includes definition of the CPIn JTag device.
				(new Core::JTagDevice(_myBus.getJTagPort("JTagA0"), "CPIn", 
									  1, _myBus.getJTagDevControl()));
		}
	private:
		~DmyAInstr() {}
		const std::string &getInstallDir() const { return _nullStr; }
		const std::string &getFactoryName() const;
		int getResourceSpaceSize() const { return 96; }

		void getThreadableRsrcTable(ThreadableRsrcTable &threadRsrcs) {}
		bool checkAndClearStatus(Core::TesterBus::ErrorStatus&) { return false; }

		void initialize(Core::HWContext&) {}
		void fullReset (Core::HWContext&) {};
		void fastReset (Core::HWContext&) {};

		void instantiateDrivers() {
			if (!getInstrTypeInfo().factoriesInstantiated())
				new DmyItaFactory(accessInstrInfo().accessTypeInfo());
		}

		void hwProbe (Core::HWContext &cxt) {
			_myBus.validateJTag(cxt); // First validate JTag, this may determine Hw module existence.
			Cosmos::BitMask seg1Msk;
			Cosmos::BitMask seg2Msk;
			for(int i( 0); i < 48; ++i) seg1Msk += getBaseRsrc()+i;
			for(int i(48); i < 96; ++i) seg2Msk += getBaseRsrc()+i;
			_myBus.initBus(0, Cosmos::BitMask::emptyMask()); // Update seg0 rsrc masks.
			_myBus.initBus(1, seg1Msk); // Update seg1 rsrc masks.
			_myBus.initBus(2, seg2Msk); // Update seg2 rsrc masks.
			registerRsrcList(seg1Msk + seg2Msk); // Report total to our parent.
			_state = Instanciated;
		}

		void createSpecialGroups() {
			_myBus.assignBusMod(1,_loOmni);
			_myBus.assignBusMod(2,_hiOmni);
		}

		void displayExtra(Core::HWContext &cxt, std::ostream &str, 
						  Core::ConfigDisplay::Flags flgs, const std::string &offs) const {
            if (flgs & Core::ConfigDisplay::Config)
                _usb.displayConfig(str, (flgs & Core::ConfigDisplay::ExtraRaw), offs);
        }

		// Disallow copies of any kind.
		DmyAInstr(const DmyAInstr&);
		DmyAInstr &operator=(const DmyAInstr&);
	};

	//-----------------------------------------------------------------------
	//-----------------------------------------------------------------------
	// A 12 channel single segment instrument. (12 rsrcs on Seg2, Seg1 is global)
	class DmyBInstr : public Core::Instrument {
		DmyBusModule _myBus;
		NamedModule _dpsMod;
		Core::TI_USBHost _usb; // A basic USB host device, no devices.
		Core::TI_USBHost::CfgEeprom _ueep; // CfgEeprom for USB device setup.
		Core::USB_Device _uAdc; // Adc USB type device.
		Core::USB_Device _uDac; // Dac USB type device.
	public:
		DmyBInstr(Core::InstrumentId &brdId):
			Instrument(brdId), _myBus(_instrInfo), _dpsMod(_instrInfo,"DPS"),
            _usb("USB",2,new DmyPciDevice(_instrInfo, "USB"), "AdcPort,DacPort"),
            _ueep(_instrInfo, 2048, _usb),
            _uAdc("UsbADC",_usb.getPortByIndex(0)),
            _uDac("UsbDAC",_usb.getPortByIndex(1))
		{
			registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
			registerModule(_dpsMod);

            std::set<std::string> ival({"Ijkl"});
            std::set<std::string> cval({"C1","C3"});
            std::set<std::string> xval({"X1"});
            addAttributes(Core::AttributeMap({{"IName",ival},{"Cname",cval},{"Xname",xval}}));

            _myBus.registerUsbPort(_usb.getPortByIndex(0));
            _myBus.registerUsbPort(_usb.getPortByIndex(1));

            registerEeprom(*new Core::EepromSection(_ueep, "UsbConfig",   0, 256));
            registerEeprom(*new Core::EepromSection(_ueep, "UsbSpare",  256, _ueep.getSize()));

			// After all completion of all sections/segments finalize the Construction.
			_myBus.finalizeConstruction // Includes definition of the CPIn JTag device.
				(new Core::JTagDevice(_myBus.getJTagPort("JTagA0"), "CPIn", 
									  1, _myBus.getJTagDevControl()));
		}
	private:
		~DmyBInstr() {}
		const std::string &getInstallDir() const { return _nullStr; }
		const std::string &getFactoryName() const;
		int getResourceSpaceSize() const { return 12; }

		void getThreadableRsrcTable(ThreadableRsrcTable &threadRsrcs) {}
		bool checkAndClearStatus(Core::TesterBus::ErrorStatus&) { return false; }
		void initialize(Core::HWContext&) {}
		void fullReset (Core::HWContext&) {};
		void fastReset (Core::HWContext&) {};
		void instantiateDrivers() {
			if (!getInstrTypeInfo().factoriesInstantiated())
				new DmyItaFactory(accessInstrInfo().accessTypeInfo());
		}

		void hwProbe (Core::HWContext &cxt) {
			_myBus.validateJTag(cxt); // First validate JTag, this may determine Hw module existence.
			Cosmos::BitMask seg1Msk;
			Cosmos::BitMask seg2Msk;
			for(int i(0); i < 12; ++i) seg2Msk += getBaseRsrc()+i;
			_myBus.initBus(0, Cosmos::BitMask::emptyMask()); // Update segBus0.
			_myBus.initBus(1, seg1Msk); // Update segBus1.
			_myBus.initBus(2, seg2Msk); // Update segBus2.
			registerRsrcList(seg1Msk + seg2Msk); // Report total to our parent.
			_state = Instanciated;
		}
		void createSpecialGroups() {
			_myBus.assignBusMod(1,_dpsMod);
		}

		void displayExtra(Core::HWContext &cxt, std::ostream &str, 
						  Core::ConfigDisplay::Flags flgs, const std::string &offs) const {
            if (flgs & Core::ConfigDisplay::Config)
                _usb.displayConfig(str, (flgs & Core::ConfigDisplay::ExtraRaw), offs);
        }

		// Disallow copies of any kind.
		DmyBInstr(const DmyBInstr&);
		DmyBInstr &operator=(const DmyBInstr&);
	};

	//-----------------------------------------------------------------------
	//-----------------------------------------------------------------------
	// A 32 channel dual segment instrument. (16 rsrcs per each segment).
	class DmyCInstr : public Core::Instrument {
		DmyBusModule _myBus;
		NamedModule _loOvi;
		NamedModule _hiOvi;
	public:
		DmyCInstr(Core::InstrumentId &brdId): 
			Instrument(brdId), _myBus(_instrInfo), 
			_loOvi(_instrInfo,"OviA"), _hiOvi(_instrInfo,"OviB")
		{
			registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
			registerModule(_loOvi);
			registerModule(_hiOvi);

            std::set<std::string> ival({"Irst"});
            std::set<std::string> cval({"C1","C2"});
            std::set<std::string> xval({"X1"});
            addAttributes(Core::AttributeMap({{"IName",ival},{"Cname",cval},{"Xname",xval}}));

			// After all completion of all sections/segments finalize the Construction.
			_myBus.finalizeConstruction // Includes definition of the CPIn JTag device.
				(new Core::JTagDevice(_myBus.getJTagPort("JTagA0"), "CPIn", 
									  1, _myBus.getJTagDevControl()));
		}
	private:
		~DmyCInstr() {}
		const std::string &getInstallDir() const { return _nullStr; }
		const std::string &getFactoryName() const;
		int getResourceSpaceSize() const { return 32; }

		void getThreadableRsrcTable(ThreadableRsrcTable &threadRsrcs) {}
		bool checkAndClearStatus(Core::TesterBus::ErrorStatus&) { return false; }

		void initialize(Core::HWContext&) {}
		void fullReset (Core::HWContext&) {};
		void fastReset (Core::HWContext&) {};

		void instantiateDrivers() {
			if (!getInstrTypeInfo().factoriesInstantiated())
				new DmyItaFactory(accessInstrInfo().accessTypeInfo());
		}

		void hwProbe (Core::HWContext &cxt) {
			_myBus.validateJTag(cxt); // First validate JTag, this may determine Hw module existence.
			Cosmos::BitMask seg1Msk;
			Cosmos::BitMask seg2Msk;
			for(int i( 0); i < 16; ++i) seg1Msk += getBaseRsrc()+i;
			for(int i(16); i < 32; ++i) seg2Msk += getBaseRsrc()+i;
			_myBus.initBus(0, Cosmos::BitMask::emptyMask()); // Update segBus0.
			_myBus.initBus(1, seg1Msk); // Update segBus1.
			_myBus.initBus(2, seg2Msk); // Update segBus2.
			registerRsrcList(seg1Msk + seg2Msk); // Report total to our parent.
			_state = Instanciated;
		}

		void createSpecialGroups() {
			_myBus.assignBusMod(1,_loOvi);
			_myBus.assignBusMod(2,_hiOvi);
		}

		// Disallow copies of any kind.
		DmyCInstr(const DmyCInstr&);
		DmyCInstr &operator=(const DmyCInstr&);
	};

	Core::InstrumentId tId("LTXC","DThctl","A.1");
	Core::InstrumentId aId("LTXC","DmyA","A.1");
	Core::InstrumentId bId("LTXC","DmyB","A.1");
	Core::InstrumentId cId("LTXC","DmyC","A.1");
	const std::string &DmyThctl::getFactoryName() const  { return tId.getFullName(); }
	const std::string &DmyAInstr::getFactoryName() const { return aId.getFullName(); }
	const std::string &DmyBInstr::getFactoryName() const { return bId.getFullName(); }
	const std::string &DmyCInstr::getFactoryName() const { return cId.getFullName(); }

	//-----------------------------------------------------------------------
    class BootTPMon : public Cosmos::BusyMonitor {
    public:
		BootTPMon(const char *name) : BusyMonitor(name) {
			startup(); // Trigger startup after all initialized.
		}
		~BootTPMon() {
		}

		void reportStatus(const std::string&, bool, Cosmos::CapArea::Pointer) {
		}

    private:
    };

}

//----------------------------------------------------------------------------------
IGTest::IGTest(int argc, char *argv[]):
	displayAll(0), doCheck(true), capServer(false)
{
	bool error = false;
	try {
		error = processInput(argc, argv);
	}
	catch (Cosmos::BaseException &err) {
		std::cout << "Err caught in processing Input args" << std::endl;
		std::cout << err.what() << std::endl;
		error = 1;
	}
	Cosmos::BaseException::clearException();
	if (error) {
		printHelp();
		UT_FAIL("invalid argument");
	}
}

bool IGTest::processInput(int argc, char *argv[])
{
	doCheck = true;
	bool error = false;
	for (int i = 1; ((i < argc) && (!error)); i++) {
		char c, *cptr = argv[i];
		if (((c = *cptr++) != '-') && (c != '?')) {
			error = true;
			continue;
		}
		std::string token;
		while (((c = *cptr++) != 0) && (c != '='))
			token += tolower(c);	// Force input tokens to lowercase.

		if (token == "pause") {
			std::cout << "Pausing, waiting for return::";
			std::string tmpIn;
			std::cin >> tmpIn;
			std::cout << std::endl;
		}
		else if (token == "displayall") displayAll = 1;
		else if (token == "nocheck")    doCheck    = false;
		else if (token == "capserver")  capServer  = true;
		else error = 1;
	}
	return (error);
}

void IGTest::printHelp() {
	std::cout << std::endl
			  << " instrGenericTest [options]: "           << std::endl
			  << "  -pause      :: Pause with CIN for attaching debugger."       << std::endl
			  << "  -capserver  :: Run test and then pause in a CapServer mode." << std::endl
			  << "  -noCheck    :: Do not run data access tests."                << std::endl
			  << "  -displayall :: Display all test info."                       << std::endl
			  << std::endl;
}

namespace {
    bool printAttSet(const Core::Resource &rsrc, const std::string &tok,
                     Core::Resource::AttributeGroupingMode gmode, 
                     Core::Resource::AttributeList &aSet) {

        const Core::Resource::AttributeList &alist = rsrc.getAttribute(tok, &aSet, gmode);
        std::cout<<" Attrib:"<<tok<<" == ";
        if (alist.empty()) {
            std::cout<<"Empty :: "<<rsrc.getName()<<std::endl; 
            return false;
        }
        const char *sep = " ";
        for(Core::Resource::AttributeList::const_iterator itr(alist.begin()), 
                etr(alist.end()); itr != etr; ++itr, sep=", ") {
            std::cout<<sep<<*itr;
        }
        std::cout<<" :: "<<rsrc.getName()<<std::endl;
        return true;
    }
}

void IGTest::Run()
{
	BootTPMon bootMon1("Mon1");

	BootTPMon bootMon2("Mon2");

	if (doCheck) {
		{ 
			BootTPMon bootMonX("MonArea1");
			Cosmos::Silo::Manager::display(std::cout);
		}

		std::cout<<" Step1: BusDetect"<<std::endl;
		Core::TesterBusIf().busDetect();
		
		// If restarting clear out prior info.
		Core::ResourceManager::Reference().clear();
		Core::TesterBus::InstrumentTable::getInstrumentTable().clear();

		Core::InstrumentConfig::ConfigMode cfgMode = 
			Core::InstrumentConfig::Update; // Full mode will do bootstrap / fpga loading
		//Core::InstrumentConfig::Full; // Full mode will do bootstrap / fpga loading

		Core::TesterBusIf().probeBus();
		std::cout<<" Step2: Instantiate instruments"<<std::endl;
		Core::TesterBus::InstrumentTable &iTbl = Core::TesterBus::InstrumentTable::getInstrumentTable();
		Core::InstrumentInfo iInfo;
		iTbl.add(21, new DmyThctl (tId));
		iTbl.add(30, new DmyAInstr(aId));
		iTbl.add(31, new DmyAInstr(aId));
		iTbl.add(33, new DmyBInstr(bId));
		iTbl.add(37, new DmyCInstr(cId));
		iTbl.add(39, new DmyBInstr(bId));
		iTbl.add(41, new DmyAInstr(aId));

		std::cout<<" Step3: InstrumentTable config"<<std::endl;
		Core::TesterBusIf().configBus(cfgMode);
		Core::TesterBusIf().initBus();

		std::cout<<" Step4: Probe instruments"<<std::endl;
		Core::HWContext context;
		const Cosmos::BitMask &allSlots(iTbl.getAllSlots());
		for(Cosmos::BitMask::iterator slot(allSlots.begin()); !slot.atEnd(); ++slot) {
			Core::Instrument *instr(iTbl.getInstrument(*slot));
			std::cout<<"   Probing: "<<*instr<<std::endl;
            std::stringstream indexName;
            indexName <<"Slot"<<*slot;
            instr->registerIndexName(indexName.str());
			instr->probeConfig(context);
		}
		std::cout<<" Step5: Configure ResourceManager"<<std::endl;
		Core::ResourceManager::Reference().initialize();

		std::cout<<" Step6: Configure instruments"<<std::endl;
		Core::Resource allRsrcs("AllSystemResources");
		for(Core::InstrTypeRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
			Core::HWContext::ResourcePusher push(context, *rItr);
			Core::Instrument &instr(rItr.getInstrument());
			std::cout<<"   Config:  "<<instr<<std::endl;
			instr.hwConfig(context, cfgMode);
		}

		std::cout<<" Step7: Register drivers"<<std::endl;
		iTbl.registerDrivers();

		std::cout<<" Step8: Initialize the system"<<std::endl;
		Cosmos::CapArea::rootArea("")->setS("Config.Reset", "SystemInitialize");

		{ 
			std::cout<< std::endl
					 <<"Testing system Reset:  AllResources: "<<std::endl;
			Cosmos::CapArea::Pointer sysReset(Cosmos::CapArea::rootArea(""));
			sysReset->setS("HWContext.Resource","AllSystemResources");
			sysReset->setS("Config.Reset", "FullReset");
		}

		{ 
			std::cout<< std::endl
					 <<"Testing system Reset:  DmyA: "<<std::endl;
			Cosmos::CapArea::Pointer dmyARst(Cosmos::CapArea::rootArea(""));
			dmyARst->setS("HWContext.Resource","DmyA");
			dmyARst->setS("Config.Reset", "FullReset");
		}

		{
			const Core::ResourceId &allPins(Core::ResourceManager::Reference().getAllSystemResourceGroup());
			Core::Resource allRsrc(allPins);
			int typeCnt(0); for(Core::InstrTypeRsrcIter rItr(allRsrc); !rItr.atEnd(); ++rItr) typeCnt++;
			int itemCnt(0); for(Core::InstrItemRsrcIter rItr(allRsrc); !rItr.atEnd(); ++rItr) itemCnt++;
			int slotCnt(0); for(Core::SlotRsrcIter      rItr(allRsrc); !rItr.atEnd(); ++rItr) slotCnt++;
			int segCnt(0);  for(Core::SegmentRsrcIter   rItr(allRsrc); !rItr.atEnd(); ++rItr) segCnt++;
			int siteCnt(0); for(Core::SiteRsrcIter      rItr(allRsrc); !rItr.atEnd(); ++rItr) siteCnt++;
			int rsrcCnt(0); for(Core::RsrcItemIter      rItr(allRsrc); !rItr.atEnd(); ++rItr) rsrcCnt++;
			std::cout<< std::endl
					 <<" allIter counts: type="<<typeCnt<<", item="<<itemCnt
					 <<", slot="<<typeCnt<<", seg="<<itemCnt
					 <<", site="<<typeCnt<<", rsrc="<<itemCnt<<std::endl;
		}

		BootTPMon bootMon3("Mon3");
		bool stat = 1;
		UT_CONFIRM(stat);
		std::cout<< std::endl
				 <<"Display======================================================"<<std::endl;

		Core::ResourceManager::Reference().displayConfig(std::cout, Core::ConfigDisplay::Extra);
		Core::TesterBusIf().displayConfig(std::cout, Core::ConfigDisplay::Extra);
		Core::TesterBus::InstrumentTable::getInstrumentTable().displayConfig(std::cout, Core::ConfigDisplay::Extra);
		std::cout<<" SlotMask="<<Core::TesterBus::InstrumentTable::getInstrumentTable().getAllSlots()<<std::endl;

		std::cout<<std::endl<<std::endl
				 <<"Iters======================================================"<<std::endl;
		std::cout<<" Iter by Type:"<<std::endl;
		for(Core::InstrTypeRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
			const Core::InstrumentTypeInfo &tInfo(rItr.getInstrTypeInfo());
			std::cout<<"  IType:  "<<tInfo.getTypeName()<<std::endl;
			std::cout<<"   Rsrc="<<tInfo.getInstrRsrcId()<<std::endl;
		}

		std::cout<<std::endl<<" Iter by Item:"<<std::endl;
		for(Core::InstrItemRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
			const Core::InstrumentInfo &iInfo(rItr.getInstrInfo());
			std::cout<<"  Item:  "<<iInfo<<std::endl;
			std::cout<<"   Rsrc="<<iInfo.getRsrcId()<<std::endl;
		}

		std::cout<<std::endl<<" Iter by Slot:"<<std::endl;
		for(Core::SlotRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
			const Core::InstrumentInfo &iInfo(rItr.getInstrInfo());
			std::cout<<"  Slot: "<<rItr.getSlotId()<<" "<<iInfo<<std::endl;
		}

		{
			BootTPMon bootMon4("Mon4");
		std::cout<<std::endl<<" Iter by SegBus:"<<std::endl;
		for(Core::SegmentRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
			std::cout<<"  SegBus: "<<rItr.getRegisterBus().getName()<<" "<<*rItr<<std::endl;
		}
		}

		std::cout<<std::endl<<"******* Instrument displayConfig:"<<std::endl;
		for(Core::SlotRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
			Core::HWContext::ResourcePusher push(context, *rItr);
			const Core::Instrument &inst(rItr.getInstrument());
			std::cout<<std::endl<<"  Slot: "<<rItr.getSlotId()<<" "<<inst<<std::endl;
			inst.displayConfig(context, std::cout, (Core::ConfigDisplay::Flags)0xffff, "  ");
		}
	}
	{
		Cosmos::CapArea::Pointer myArea(Cosmos::CapArea::rootArea(""));
		std::cout<<std::endl;
		std::cout<<" Cap      created: area = "<<myArea->getAreaName().c_str()<<std::endl;
		std::cout<<" Help out:"<<myArea->help("*")<<std::endl;

		runCapTests(myArea);

		runSitelessRsrcTests();
		runNestedRsrcIterTests();
	}
	{
        std::cout<<std::endl;
		Core::Resource allRsrcs("AllSystemResources");
        Core::Resource::AttributeList aSet;
        printAttSet(allRsrcs, "IName", Core::Resource::GroupNone, aSet);
        printAttSet(allRsrcs, "IName", Core::Resource::Or,        aSet);
        printAttSet(allRsrcs, "IName", Core::Resource::And,       aSet);

        printAttSet(allRsrcs, "Cname", Core::Resource::GroupNone, aSet);
        printAttSet(allRsrcs, "Cname", Core::Resource::Or,        aSet);
        printAttSet(allRsrcs, "Cname", Core::Resource::And,       aSet);

        printAttSet(allRsrcs, "Xname", Core::Resource::GroupNone, aSet);
        printAttSet(allRsrcs, "Xname", Core::Resource::Or,        aSet);
        printAttSet(allRsrcs, "Xname", Core::Resource::And,       aSet);

		Core::Resource bOnly("DmyB[0]");
		Core::Resource grp2("DmyC[0]");
		grp2 += bOnly;
        printAttSet(bOnly, "IName", Core::Resource::GroupNone, aSet);
        printAttSet(grp2,  "IName", Core::Resource::Or,        aSet);
        printAttSet(grp2,  "IName", Core::Resource::And,       aSet);

        printAttSet(bOnly, "Cname", Core::Resource::GroupNone, aSet);
        printAttSet(grp2, "Cname", Core::Resource::Or,        aSet);
        printAttSet(grp2, "Cname", Core::Resource::And,       aSet);

        printAttSet(bOnly, "Xname", Core::Resource::GroupNone, aSet);
        printAttSet(grp2, "Xname", Core::Resource::Or,        aSet);
        printAttSet(grp2, "Xname", Core::Resource::And,       aSet);
	}

	if (capServer) {
		std::cout<<"** Pausing CapService Mode: hit return to exit"<<std::endl;
		std::string tmpIn;
		std::cin>>tmpIn;
		std::cout<<"** Exiting CapService Mode."<<std::endl;
	}
}

namespace {
	void printException(const Cosmos::BaseException &e) {
		std::cout<<" **** exception: ";
		const std::string &str(e.getErrorData().getDetail());
		for(unsigned int i(0); i<str.size(); ++i) 
			if (str[i] == '\n') std::cout<<' ';
			else                std::cout<<str[i];
		std::cout<<std::endl;
	}

	void printValues(Cosmos::CapArea::Pointer cap, const char *rsrc, const char *name) {
		double      dvalD;
		int         ivalD;
		int         periD;
		std::string svalD;
		std::string dsvD;
		double      dvalF;
		int         ivalF;
		int         periF;
		std::string dsvF;
		std::string rname;

		cap->setS("HWContext.Resource", rsrc);

		cap->getS("HWContext.Resource",rname);
		cap->getD("DblD",dvalD);
		cap->getI("IntD",ivalD);
		cap->getI("PerD",periD);
		cap->getS("StrD",svalD);
		cap->getS("DblD",dsvD);

		cap->getD("DblF",dvalF);
		cap->getI("IntF",ivalF);
		cap->getI("PerF",periF);
		cap->getS("DblF",dsvF);

		std::cout<<"  "<<rname<<", "<<name<<std::endl;
		std::cout<<"    DblD="<<dvalD<<", IntD="<<ivalD<<", PerD="<<periD<<", DblsD="<<dsvD<<", StrD="<<svalD<<std::endl;
		std::cout<<"    DblF="<<dvalF<<", IntF="<<ivalF<<", PerF="<<periF<<", DblsF="<<dsvF<<std::endl;
	}

	void printS(Cosmos::CapArea::Pointer cap, const Cosmos::Token &tok, const char *rsrc=0, const char *rmod=0) {
		if (rsrc != 0) cap->setS("HWContext.Resource",rsrc); 

		std::string rname;
		cap->getS("HWContext.Resource",rname);
		std::cout<<"   Rsrc:"<<rname;
		if (rmod != 0) std::cout<<" RdMd:"<<rmod;

		if (rmod != 0) cap->setS("CapArea.ReadMode",rmod); 
		try {
			std::string val;
			cap->getS(tok, val);
			std::cout<<" "<<tok.str()<<" = "<<val<<std::endl;
		}
		catch(Cosmos::BaseException &e) {
			printException(e);
		}
		Cosmos::BaseException::clearException();
	}

	void printI(Cosmos::CapArea::Pointer cap, const Cosmos::Token &tok, const char *rsrc=0, const char *rmod=0) {
		if (rsrc != 0) cap->setS("HWContext.Resource",rsrc); 

		std::string rname;
		cap->getS("HWContext.Resource",rname);
		std::cout<<"   Rsrc:"<<rname;
		if (rmod != 0) std::cout<<" RdMd:"<<rmod;

		if (rmod != 0) cap->setS("CapArea.ReadMode",rmod); 
		try {
			int val;
			cap->getI(tok, val);
			std::cout<<" "<<tok.str()<<" = "<<std::hex<<val<<std::dec<<std::endl;
		}
		catch(Cosmos::BaseException &e) {
			printException(e);
		}
		Cosmos::BaseException::clearException();
	}

	void printD(Cosmos::CapArea::Pointer cap, const Cosmos::Token &tok, const char *rsrc=0, const char *rmod=0) {
		if (rsrc != 0) cap->setS("HWContext.Resource",rsrc); 

		std::string rname;
		cap->getS("HWContext.Resource",rname);
		std::cout<<"   Rsrc:"<<rname;
		if (rmod != 0) std::cout<<" RdMd:"<<rmod;

		if (rmod != 0) cap->setS("CapArea.ReadMode",rmod); 
		try {
			double val;
			cap->getD(tok, val);
			std::cout<<" "<<tok.str()<<" = "<<Cosmos::RealValue(val)<<std::endl;
		}
		catch(Cosmos::BaseException &e) {
			printException(e);
		}
		Cosmos::BaseException::clearException();
	}
}

void IGTest::runCapTests(Cosmos::CapArea::Pointer lclRoot)
{
	Cosmos::CapArea::Pointer pmupp(lclRoot->getArea("ITA.Levels.Pmupp"));

	printValues(pmupp, "AllSystemResources", "default values");

	pmupp->setD("DblD",191.991);
	pmupp->setI("IntD",2131344);
	pmupp->setI("PerD",819381);
	pmupp->setS("StrD","Paris Munich Berlin");
	pmupp->setI("IntF",0x6);
	pmupp->setD("DblF",1.5);
	pmupp->setI("PerF",-1293028);
	printValues(pmupp, "AllSystemResources", "first pass, default ReadMode");

	pmupp->setS("HWContext.Resource", "DmyA");
	pmupp->setD("DblD",444.444);
	pmupp->setI("IntD",222222);
	pmupp->setI("PerD",129394);
	pmupp->setS("StrD","Seattle Berlin Paris Bombay Munich");
	pmupp->setI("IntF",0xa);
	pmupp->setD("DblF",6.7);
	pmupp->setI("PerF",-3920430);

	pmupp->setS("HWContext.Resource", "DmyC");
	pmupp->setD("DblD",777.777);
	pmupp->setI("IntD",888888);
	pmupp->setI("PerD",589608);
	pmupp->setS("StrD","Seattle Sacramento Munich");
	pmupp->setI("IntF",0x3);
	pmupp->setD("DblF",4.3);
	pmupp->setI("PerF",-9870430);

	printValues(pmupp, "DmyA",  "values");
	printValues(pmupp, "DmyB",  "values");
	printValues(pmupp, "DmyC",  "values");
	printValues(pmupp, "DThctl","values");

	printS(pmupp, "StrD");
	printS(pmupp, "StrD", "AllSystemResources", "OR");
	printS(pmupp, "StrD");
	printS(pmupp, "StrD", 0, "ANY");
	printS(pmupp, "StrD", 0, "OR");
	printS(pmupp, "StrD", 0, "ADD");
	printS(pmupp, "StrD", 0, "AND");
	printS(pmupp, "StrD", 0, "Min");
	printS(pmupp, "StrD", 0, "Max");
	printS(pmupp, "StrD", 0, "bitand");
	printS(pmupp, "StrD", 0, "bitor");
	printS(pmupp, "StrD");

	doPrint = false;
	printI(pmupp, "IntF", "AllSystemResources");
	printI(pmupp, "IntF", "AllSystemResources", "Any");
	printI(pmupp, "IntF", "AllSystemResources", "add");
	printI(pmupp, "IntF", "AllSystemResources", "min");
	printI(pmupp, "IntF", "AllSystemResources", "max");
	printI(pmupp, "IntF", "AllSystemResources", "and");
	printI(pmupp, "IntF", "AllSystemResources", "or");
	printI(pmupp, "IntF", "AllSystemResources", "Bitand");
	printI(pmupp, "IntF", "AllSystemResources", "Bitor");
	printI(pmupp, "IntF", "AllSystemResources");

	printD(pmupp, "DblF", "AllSystemResources");
	printD(pmupp, "DblF", "AllSystemResources", "Any");
	printD(pmupp, "DblF", "AllSystemResources", "add");
	printD(pmupp, "DblF", "AllSystemResources", "min");
	printD(pmupp, "DblF", "AllSystemResources", "max");
	printD(pmupp, "DblF", "AllSystemResources", "and");
	printD(pmupp, "DblF", "AllSystemResources", "or");
	printD(pmupp, "DblF", "AllSystemResources", "Bitand");
	printD(pmupp, "DblF", "AllSystemResources", "Bitor");
	printD(pmupp, "DblF", "AllSystemResources");
	doPrint = false;
}

void IGTest::runSitelessRsrcTests() 
{
	Core::Resource dmyARsrc("DmyA[0]");
	Core::Instrument &myInstr(dmyARsrc.getInstrument());
	Core::ResourceManager &rmgr(Core::ResourceManager::Reference());
	Core::SitelessHwResource hwRsrc;
	hwRsrc |= rmgr.getResourceId(myInstr.getBaseRsrc()+ 0); // HW rsrcItem 0 for instrument.
	hwRsrc |= rmgr.getResourceId(myInstr.getBaseRsrc()+ 5); // HW rsrcItem 5 for instrument.
	hwRsrc |= rmgr.getResourceId(myInstr.getBaseRsrc()+ 8); // HW rsrcItem 8 for instrument.

	Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
	reg.setResource(hwRsrc);  // Select rsrcs 0+5+8 for instrument.
	reg.write(0x194, 0x12345); // Write data to function#, rsrcs 0+5+8.

	std::cout<<" "<<hwRsrc<<std::endl;
}

void IGTest::runNestedRsrcIterTests() 
{
	Core::NestedRsrcIter::RsrcIdNest idNest(4); // Pre allocate with 4 levels.
	std::cout<<" Nest size:"<<idNest.size()<<std::endl;

	Core::Resource allRsrcs("AllSystemResources");
	for(Core::SlotRsrcIter itr(allRsrcs); !itr.atEnd(); ++itr)
		idNest[0].insert(&itr.getRsrcId());

	Cosmos::BitMask mod6Grps[6];
	Cosmos::BitMask evnGrp;
	Cosmos::BitMask oddGrp;
	for(Core::SegmentRsrcIter itr(allRsrcs); !itr.atEnd(); ++itr) {
		idNest[1].insert(&itr.getRsrcId());
		for(Core::RsrcItemIter rtr(*itr); !rtr.atEnd(); ++rtr) {	
			int rnum(rtr.getIterId());
			if (rnum < 256) continue;
			if (rnum & 1) oddGrp += rnum;
			else          evnGrp += rnum;
			mod6Grps[rnum%6] += rnum;
		}
	}
	Core::ResourceManager &rmgr(Core::ResourceManager::Reference());
	idNest[2].insert(&rmgr.createResourceGroup("Mod6_0", mod6Grps[0]));
	idNest[2].insert(&rmgr.createResourceGroup("Mod6_1", mod6Grps[1]));
	idNest[2].insert(&rmgr.createResourceGroup("Mod6_2", mod6Grps[2]));
	idNest[2].insert(&rmgr.createResourceGroup("Mod6_3", mod6Grps[3]));
	idNest[2].insert(&rmgr.createResourceGroup("Mod6_4", mod6Grps[4]));
	idNest[2].insert(&rmgr.createResourceGroup("Mod6_5", mod6Grps[5]));

	idNest[3].insert(&rmgr.createResourceGroup("Odds", oddGrp));
	idNest[3].insert(&rmgr.createResourceGroup("Evns", evnGrp));

	for(int i(0); i < idNest.size(); ++i) {
		std::cout<<" NestedIterator["<<i<<"]="<<std::endl;
		for(Core::NestedRsrcIter::RsrcIdSet::const_iterator itr(idNest[i].begin()), 
				etr(idNest[i].end()); itr != etr; ++itr)
			std::cout<<"  "<<*(*itr)<<std::endl;
	}

	std::cout<<" Starting NestIteration:"<<std::endl;
	for(Core::NestedRsrcIter itr(allRsrcs, idNest); !itr.atEnd(); ++itr) {
		const Core::Resource &rsrc(*itr);
		std::cout<<" NestItr["<<itr.getIterId()<<"]: Index="<<itr.currIndex()
				 <<", Rsrc="<<rsrc
				 <<std::endl;
	}
}

int main(int argc, char*argv[])
{
	IGTest test(argc, argv);
	test.DoRun();
}

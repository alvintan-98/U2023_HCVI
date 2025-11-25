/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "RF32Instrument.h" // 1st include to assure can compile standalone.
#include "RF32_BRICKGlobals.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/InfrastrucSupport/caldata/RFGenericCalData.h"
#include "config/xseries_initMgr/UTLXInit.h"

#include "support_lib/rf_config/RFConfigManager.h"

#define INSTALL_REGTABLE 1
#include "registers/RF32Brick.h"

using namespace LTXC;
using Xseries::RF32_BRICKInstrument;

namespace {
	Xseries::InstrumentFactory<RF32_BRICKInstrument> RF32_BRICKInstrumentFac("LTXC_RF32_BRICK");

    XDB::RegisterTable &Rf32BrickBig() {
        // TODO:  The namespace should be Xseries_RF32_Brick, not PHX_RF32_Brick!
        // Need to change the RF32Brick.h header file to match.
        static XDB::RegisterTable *instance = new XDB::RegisterTable("RF32Brick_Big", LTXC::PHX_RF32_BRICK::BIG::installRegTable, true);
        return *instance;
    }

    struct ModuleIds {
        Xseries::RF_ModuleSupportBoard::ModuleIdTable tbl; 

        ModuleIds() {
            using Xseries::RF_BrickModule;
            tbl[0].i2cName="SMxB"; tbl[0].modState= RF_BrickModule::NameSimId::Required; tbl[0].modName="SrcMuxB"; 
            tbl[1].i2cName="QP1";  tbl[1].modState= RF_BrickModule::NameSimId::Required; tbl[1].modName="QuadPort1";
            tbl[2].i2cName="QP2";  tbl[2].modState= RF_BrickModule::NameSimId::Required; tbl[2].modName="QuadPort2";
            tbl[3].i2cName="LMx";  tbl[3].modState= RF_BrickModule::NameSimId::Required; tbl[3].modName="LOMux";
            tbl[4].i2cName="QP3";  tbl[4].modState= RF_BrickModule::NameSimId::Required; tbl[4].modName="QuadPort3";
            tbl[5].i2cName="QP4";  tbl[5].modState= RF_BrickModule::NameSimId::Required; tbl[5].modName="QuadPort4";
            tbl[6].i2cName="SMxA"; tbl[6].modState= RF_BrickModule::NameSimId::Required; tbl[6].modName="SrcMuxA";
            tbl[7].i2cName="Spr7"; tbl[7].modState= RF_BrickModule::NameSimId::NotExpected; // No Mod7 name so it is non-existent in config Display

            tbl[0].simId= Core::InstrumentId("LTXC","RF32_MUX_MODULE", "02","974-1258","00000000","BA");
            tbl[1].simId= Core::InstrumentId("LTXC","RF32_PORT_MODULE","01","974-1257","00000001","DB");
            tbl[2].simId= Core::InstrumentId("LTXC","RF32_PORT_MODULE","01","974-1257","00000002","DB");
            tbl[3].simId= Core::InstrumentId("LTXC","RF32_MUX_MODULE", "02","974-1258","00000003","BA");
            tbl[4].simId= Core::InstrumentId("LTXC","RF32_PORT_MODULE","01","974-1257","00000004","DB");
            tbl[5].simId= Core::InstrumentId("LTXC","RF32_PORT_MODULE","01","974-1257","00000005","DB");
            tbl[6].simId= Core::InstrumentId("LTXC","RF32_MUX_MODULE", "02","974-1258","00000006","BA");
        }
    };
    ModuleIds modIds;
	const unsigned MSB_EEPROM_SWITCH_COUNT_START = 512;
    const unsigned MSB_EEPROM_SWITCH_COUNT_END = 576;
}

RF32_BRICKInstrument::RF32_BRICKInstrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus*) :
	Instrument(id),
    // This is a big bus-only instrument.  Ignore the passed-in huge bus arg, if any.
	_myBus(_instrInfo, bigBus, 0),
	_board(_instrInfo, _myBus.getBigBus(), modIds.tbl, &_myBus),
	_msbHelper(_board)
{
	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_board);

	// Update / Install XDB register table(s).
	_myBus.updateRegTbl(Rf32BrickBig());

	// After all registration finalize the Construction.
	_myBus.finalizeConstruction();
	_board.finalizeConstruction();
	setState(_board.getBrickModule(7), InstrumentConfig::NonExistent);

    // EEPROM section for storing switch count data
    // Each switch count is stored as an unsigned int (4 bytes)
    // There are 16 switches, so the total size of this section is 16 * 4 bytes = 64 bytes
    // This section starts at SWITCH_COUNT_START memory address of EEPROM, ends at SWITCH_COUNT_END
	registerEeprom(*new Core::EepromSection(*_myBus.findEeprom("Id"), "relayCount", MSB_EEPROM_SWITCH_COUNT_START, MSB_EEPROM_SWITCH_COUNT_END));

}

RF32_BRICKInstrument::~RF32_BRICKInstrument()
{
}

const std::string &RF32_BRICKInstrument::getInstallDir() const
{
	return RF32_BRICKInstrumentFac.findInstallDir();
}

const std::string &RF32_BRICKInstrument::getFactoryName() const
{
	return RF32_BRICKInstrumentFac.name();
}

void RF32_BRICKInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool RF32_BRICKInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _board.checkAndClearStatus(estat);
	return err;
}

void RF32_BRICKInstrument::initialize(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// XSeries BigBus instruments must initialize individually (serially).
	Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void RF32_BRICKInstrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// XSeries BigBus instruments must reset individually (serially).
	Instrument::resetSerial(hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void RF32_BRICKInstrument::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

//-----------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void RF32_BRICKInstrument::instantiateDrivers()
{
	UTL_XInit();
}

void RF32_BRICKInstrument::identifyUnisonIDrivers()
{
}

//---------------------------------------------------------------------------
int RF32_BRICKInstrument::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	return MAX_RESOURCES_PER_BOARD_RF32;
}

void RF32_BRICKInstrument::powerOnReset(Core::HWContext &hwc)
{
    _msbHelper.enableDataBusClock(hwc, 1);
    Instrument::powerOnReset(hwc);
}

void RF32_BRICKInstrument::hwProbe(Core::HWContext &hwc)
{
    if (getSlotId() >= 230) // Manufacturing PAX system testBrick.  Not applicable to DMDx.
        for(int i(0); i<7; ++i) // Set Port1 & SrcMuxA to reconfigurable, and others not expected.
            _board.getBrickModule(i).setState(i==1||i==6
                                              ? Xseries::RF_BrickModule::NameSimId::Reconfigurable 
                                              : Xseries::RF_BrickModule::NameSimId::NotExpected);
    _board.hwProbe(hwc);

	Cosmos::BitMask xMsk; // The RF32_BRICK is on the XSeries register bus.
	for (int idx(MAX_RESOURCES_PER_BOARD_RF32), jdx(getBaseRsrc()); --idx >= 0; ++jdx)
		xMsk += jdx;
	_myBus.initBus(xMsk);

	registerRsrcList(xMsk);
	_state = Instanciated;
}

//----------------------------------------------------------------------------
//------------------------------------------------------------------------------------------
// The RF32 BrickConfiguration helper.  This owns the setup of how the RF32 instrument
//  connects to the Generators and Dig's in the system.
//  This is customized per brick type to handle it's paticulars.
//  For RF32, this is:  
//  . parseConfig: Use default rfmsb connection parsing.
//  . addDependencies: Assign all Lo and Generators to Brick inputs.
//  . finalizeConfig:  Verify RF configuration is correct.
namespace {
	const Cosmos::PooledString psGEN("GEN");

	class RF32ConfigHelper : public RFSystem::RfBrickConfigHelper {
		~RF32ConfigHelper() {} // Helpers are never deleted.
	public:
		RF32ConfigHelper(const Core::InstrumentInfo &iInfo): RfBrickConfigHelper(iInfo) {}
		RF32ConfigHelper(const RF32ConfigHelper&) = delete;  // No copies.
		RF32ConfigHelper &operator=(const RF32ConfigHelper&) = delete; // No assignment.

		void addDependencies() {
			const Core::ResourceItem &myRItm(getSlotRsrcItem(getInstrInfo()));
			RFSystem::HwConfigTable &rfTbl(RFSystem::HwConfigTable::get());

			if (rfTbl.getBrickDigList(myRItm).empty()) 
				return; // Non-configured brick. Do not link to generators.
			
			addSystemLoDependency(); // Connect System LO to our brick;
			
			int myId(getConfigTypeId());
			bool matchedPair(false);  // Bricks 1/2 match or Bricks 3/4.
			Core::Resource adjSlot("Slot"+std::to_string(getInstrInfo().getSlotId()+(myId&1?1:-1)));
			if (adjSlot.any()) {
				const std::string &adjName(adjSlot.getInstrInfo().getName());
				matchedPair = (adjName == getInstrInfo().getName());
			}

			// Connect our GEN to our brick; 
			bool fndGen(false);
			const RFSystem::HwConfigTable::HelperList gList(rfTbl.getRegisteredHelpers(psGEN));
			for(RFSystem::HwConfigTable::HelperList::const_iterator itr(gList.begin()),
					etr(gList.end()); itr != etr; ++itr)
				if ((((myId-1)/2) == (((*itr)->getConfigTypeId()-1)/4)) && // Brick1/2 = Gen1-4, Brick 3/4 = Gen5-8.
					(matchedPair || ((myId&1) == ((*itr)->getConfigTypeId()&1)))) { // matchedPair or odd/even match.
					RFSystem::PooledStringList plist;
					plist.push_back(Cosmos::PooledString(("GEN"+std::to_string((*itr)->getConfigTypeId())).c_str()));
					plist.push_back(Cosmos::PooledString(("BRICK"+std::to_string(getConfigTypeId())).c_str()));
					registerConn(new RFSystem::RfConnectionSequence(getSlotRsrcItem((*itr)->getInstrInfo()), myRItm, plist));
					fndGen = true;
				}
			if (!fndGen) 
				std::cerr<<"**Error RfConfig:"<<getInstrInfo()
						 <<" Cannot find Generator"
						 <<std::endl;
		}
        bool validateConfig(std::ostream &ostr) { // Runs once after finalize.
            bool cfgErr(false);
			const Core::ResourceItem &myRItm(getSlotRsrcItem(getInstrInfo()));
			RFSystem::HwConfigTable &rfTbl(RFSystem::HwConfigTable::get());
            const RFSystem::RfConnectionList &rfGens(rfTbl.getBrickGenList(myRItm));
            for(unsigned int i(0); i < rfGens.size(); ++i) {
                InstrHelper *genHelper(rfTbl.getHelper(rfGens[i]->getSrc()));
                if (!genHelper) { // Should never happen but crash protect.
                    cfgErr = true;
                    ostr<<getConfigType()<<getConfigTypeId()<<" "<<getInstrInfo().getId().partName()
                        <<" GenRsrc:"<<rfGens[i]->getSrc()<<" is an undefined RF Generator"<<std::endl;
                    continue;
                }
                if ((genHelper->getInstrInfo().getId().partName() != "RFE_GEN_SGMA_12G_ATN") && 
                    (genHelper->getInstrInfo().getId().partName() != "RFE_GEN_SGMA_6G")) {
                    cfgErr = true;
                    ostr<<getConfigType()<<getConfigTypeId()<<" "<<getInstrInfo().getId().partName()
                        <<" "<<genHelper->getConfigType()<<genHelper->getConfigTypeId()
                        <<" detected unsupported type: "<<genHelper->getInstrInfo().getId().partName()
                        <<std::endl;
                    continue;
                }
            }
            const RFSystem::RfConnectionList &rfDigs(rfTbl.getBrickDigList(myRItm));
            for(unsigned int i(0); i < rfDigs.size(); ++i) {
                InstrHelper *digHelper(rfTbl.getHelper(rfDigs[i]->getDest()));
                if (!digHelper) { // Should never happen but crash protect.
                    cfgErr = true;
                    ostr<<getConfigType()<<getConfigTypeId()<<" "<<getInstrInfo().getId().partName()
                        <<" DigRsrc:"<<rfDigs[i]->getDest()<<" is an undefined RF Digitzer"<<std::endl;
                    continue;
                }
            }
            return cfgErr; 
        }
	};
}

// Create the special Resource Groups for the instrument.
void RF32_BRICKInstrument::createSpecialGroups()
{
    Core::ResourceManager &rMngr(Core::ResourceManager::Reference());
	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	//     Then do the groups.
    int slot(getSlotId());
	bool even(slot&1); // Brick 20 or 228 is odd, Brick 21 or 229 is even.
    std::string baseName("Slot"+std::to_string(slot)+".RF_");
	Cosmos::BitMask tMsk, fullMsk;
	std::string portName;
	for(int idx(0); idx < MAX_CHANNELS_PER_RF32_BRICK; ++idx) {
		tMsk = 0; 
        tMsk += idx + getBaseRsrc();
        portName = baseName+std::to_string(even ? ((idx+1) *2) : ((idx*2)+1) );
		rMngr.createResourceGroup(portName, tMsk);
        fullMsk |= tMsk;
	}
    baseName.pop_back();
    rMngr.growResourceGroup(baseName, fullMsk);
    rMngr.growResourceGroup("RF32",   fullMsk);
    rMngr.growResourceGroup("RF_CONTROL_PORT",  fullMsk);

    std::string slotRName(getIndexName());
    Core::Resource cRsrc(slotRName); 
    if (cRsrc.any()) slotRName += "_BRICK"; // Create a unique name, do not overwrite
    tMsk = 0; tMsk += getSlotId(); // Rem Brick id is the Slot# not the ports.
    rMngr.createResourceGroup(slotRName, tMsk);
    rMngr.growResourceGroup("RF_CONTROL_BRICK", tMsk);
    fullMsk += tMsk;
    rMngr.growResourceGroup("RF_CONTROLABLE",   fullMsk); // Both Brick and port items.

    // Create our rfConfigHelper.  It self registers upon instantiation.
	//  The RFSystem::HwConfigTable::RfBrickConfigHelper owns brick ID assignment.
	RF32ConfigHelper *cfgHelper(new RF32ConfigHelper(getInstrInfo()));
    rMngr.createResourceGroup(_board.getName() + std::to_string(cfgHelper->getConfigTypeId()), fullMsk);
    rMngr.createResourceGroup("RF_BRICK"+std::to_string(cfgHelper->getConfigTypeId()), fullMsk);
}

void RF32_BRICKInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
}

//-----------------------------------------------------------------------
// Initalize the RF32_BRICK (may occur multiple times after power-on).
void RF32_BRICKInstrument::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);
	if (_state >= Configured) {
		// Make sure the cal data object gets constructed before cal expired
		// checking occurs.
		try { // catch the exception in case of bad calData reference and output the error message
			RFGenericCalData &caldata(RFGenericCalData::reference(getInstrInfo(),
				"RF32Calibration", Core::InstrCal::READONLY_CAL));
		}
		catch (Cosmos::BaseException &exc) {
			std::cout<<std::endl
				<<"**** Warning: Failed to reference calData."<<std::endl
				<<" Instrument="<<getInstrInfo().getName()
				<<" Slot="<<getInstrInfo().getSlotId()
				<<", error:"<<exc.getErrorData().getDetail()
				<<std::endl;
		}
		Cosmos::BaseException::clearException();
	}
}

//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
RF32_BRICKInstrument::MSBConfigHelper::MSBConfigHelper(RF_ModuleSupportBoard &par):
	ConfigHelper(&par) 
{
}

RF32_BRICKInstrument::MSBConfigHelper::~MSBConfigHelper()
{
}

void RF32_BRICKInstrument::MSBConfigHelper::checkPower(Core::HWContext &hwc) 
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(getRegBus());
	using namespace LTXC::PHX_RF32_BRICK::BIG;
    unsigned int sw3(reg.read(MSB::SWITCH3)); // turn on 10V to the MSB board, noop if already on.
    reg.write(MSB::SWITCH3, MSB::SWITCH3_RF32MSB_POWER_10V_WE | MSB::SWITCH3_RF32MSB_POWER_10V);
    if (!(sw3 & MSB::SWITCH3_RF32MSB_POWER_10V)) reg.waitForTag(reg.getTag(500).get()); // 500us delay for poweron.
}

unsigned int RF32_BRICKInstrument::MSBConfigHelper::readFpgaRev(Core::HWContext &hwc)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(getRegBus());
	using namespace LTXC::PHX_RF32_BRICK::BIG::MSB;
	unsigned int designRev = (reg.read(EEPROM_REV) & EEPROM_REV_FPGA_REV) >> EEPROM_REV_FPGA_REV_OFFSET;
	return designRev;
}

void RF32_BRICKInstrument::MSBConfigHelper::addTestRegisters(Core::TestSupport::RegisterSet &rset)
{
	const Core::InstrumentTypeInfo &tInfo(parent().getInstrTypeInfo());
	const XDB::RegisterTable &rTbl(getRegBus().getRegisterTable());

 	using namespace Core::TestSupport;
 	ModuleRegRsrcIter *mItr(new ModuleRegRsrcIter(tInfo,ModuleRegRsrcIter::ByModule,parent().getName()));
 	using namespace LTXC::PHX_RF32_BRICK::BIG;
 	rset.insert(RegisterObj(tInfo, "MSB", 0x0000ffff, RegisterObj::DiagOnly, 
 							rTbl.getReg(MSB::TEST), 0, mItr));
 	rset.insert(RegisterObj(tInfo, "MSB", 0x0000ffff, RegisterObj::DiagOnly, 
 							rTbl.getReg(MSB::TEST_REG2),
							&rTbl.getReg(MSB::TEST_REG3), mItr));
 	rset.insert(RegisterObj(tInfo, "MSB", 0x0000ffff, RegisterObj::DiagOnly, 
 							rTbl.getReg(MSB::TEST_REG4),
							&rTbl.getReg(MSB::TEST_REG5), mItr));
 
	if (parent().getBrickModule(0).doesExist())
		rset.insert(RegisterObj(tInfo, "PD0", 0x0000ffff, RegisterObj::DiagOnly, 
								rTbl.getReg(RFM::TEST_0), 0, mItr));

	if (parent().getBrickModule(1).doesExist())
		rset.insert(RegisterObj(tInfo, "PD1", 0x0000ffff, RegisterObj::DiagOnly, 
								rTbl.getReg(RFM::TEST_1), 0, mItr));

	if (parent().getBrickModule(2).doesExist())
		rset.insert(RegisterObj(tInfo, "PD2", 0x0000ffff, RegisterObj::DiagOnly, 
								rTbl.getReg(RFM::TEST_2), 0, mItr));

	if (parent().getBrickModule(3).doesExist())
		rset.insert(RegisterObj(tInfo, "PD3", 0x0000ffff, RegisterObj::DiagOnly, 
								rTbl.getReg(RFM::TEST_3), 0, mItr));

	if (parent().getBrickModule(4).doesExist())
		rset.insert(RegisterObj(tInfo, "PD4", 0x0000ffff, RegisterObj::DiagOnly, 
								rTbl.getReg(RFM::TEST_4), 0, mItr));

	if (parent().getBrickModule(5).doesExist())
		rset.insert(RegisterObj(tInfo, "PD5", 0x0000ffff, RegisterObj::DiagOnly, 
								rTbl.getReg(RFM::TEST_5), 0, mItr));

	if (parent().getBrickModule(6).doesExist())
		rset.insert(RegisterObj(tInfo, "PD6", 0x0000ffff, RegisterObj::DiagOnly, 
								rTbl.getReg(RFM::TEST_6), 0, mItr));

	if (parent().getBrickModule(7).doesExist())
		rset.insert(RegisterObj(tInfo, "PD7", 0x0000ffff, RegisterObj::DiagOnly, 
								rTbl.getReg(RFM::TEST_7), 0, mItr));
}

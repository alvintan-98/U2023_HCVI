/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "RAVENInstrument.h" // 1st include to assure can compile standalone.
#include "RAVENGlobals.h"
#include "config/infrastructures/InfrastrucSupport/caldata/RFGenericCalData.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "config/xseries_initMgr/UTLXInit.h"

#include "support_lib/rf_config/RFConfigManager.h"

#define INSTALL_REGTABLE 1
#include "registers/RAVENBrick.h"

using namespace LTXC;
using Xseries::RAVENInstrument;

namespace {
	Xseries::InstrumentFactory<RAVENInstrument> RAVENInstrumentFac("LTXC_RAVEN");

    XDB::RegisterTable& RavenBigBus() {
        static XDB::RegisterTable* instance = new XDB::RegisterTable("RavenBig", LTXC::RAVEN_BRICK::BIG::installRegTable, true);  
        return *instance;
    }

    struct ModuleIds {
        Xseries::RF_ModuleSupportBoard::ModuleIdTable tbl; 

        ModuleIds() {
            using Xseries::RF_BrickModule;
            tbl[0].i2cName="Spr0";  tbl[0].modState= RF_BrickModule::NameSimId::NotExpected;  // No Mod0 name so it is non-existent in config Display
            tbl[1].i2cName="P1";    tbl[1].modState= RF_BrickModule::NameSimId::Required;  tbl[1].modName="Port1";
            tbl[2].i2cName="P2";    tbl[2].modState= RF_BrickModule::NameSimId::Required;  tbl[2].modName="Port2";
            tbl[3].i2cName="LM";    tbl[3].modState= RF_BrickModule::NameSimId::Required;  tbl[3].modName="LOMux";
            tbl[4].i2cName="P3";    tbl[4].modState= RF_BrickModule::NameSimId::Required;  tbl[4].modName="Port3";
            tbl[5].i2cName="P4";    tbl[5].modState= RF_BrickModule::NameSimId::Required;  tbl[5].modName="Port4";
            tbl[6].i2cName="SM";    tbl[6].modState= RF_BrickModule::NameSimId::Required;  tbl[6].modName="SrcMux";
            tbl[7].i2cName="Spr7";  tbl[7].modState= RF_BrickModule::NameSimId::NotExpected;  // No Mod7 name so it is non-existent in config Display

            tbl[1].simId= Core::InstrumentId("LTXC","RAVEN_PORT_MODULE","00","974-1773","00000000","BA");
            tbl[2].simId= Core::InstrumentId("LTXC","RAVEN_PORT_MODULE","00","974-1773","00000001","BA");
            tbl[3].simId= Core::InstrumentId("LTXC","RF32_MUX_MODULE",  "02","974-1258","00000002","AA");
            tbl[4].simId= Core::InstrumentId("LTXC","RAVEN_PORT_MODULE","00","974-1773","00000003","BA");
            tbl[5].simId= Core::InstrumentId("LTXC","RAVEN_PORT_MODULE","00","974-1773","00000004","BA");
            tbl[6].simId= Core::InstrumentId("LTXC","RAVEN_MUX_MODULE", "00","974-1774","00000005","BA");
        }
    };
    ModuleIds modIds;
}

RAVENInstrument::RAVENInstrument(const Core::InstrumentId& id, Core::RegisterBus& bigBus, Core::RegisterBus*) :
    Instrument(id),
    _myBus(_instrInfo, bigBus, 0),
	_board(_instrInfo, _myBus.getBigBus(), modIds.tbl, &_myBus),
	_msbHelper(_board)
{
	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_board);

	// Update / Install XDB register table(s).
	_myBus.updateRegTbl(RavenBigBus());

	// After all registration finalize the Construction.
	_myBus.finalizeConstruction();
	_board.finalizeConstruction();
}

RAVENInstrument::~RAVENInstrument()
{
}

const std::string& RAVENInstrument::getInstallDir() const
{
	return RAVENInstrumentFac.findInstallDir();
}

const std::string& RAVENInstrument::getFactoryName() const
{
	return RAVENInstrumentFac.name();
}

void RAVENInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable& tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

bool RAVENInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus& estat)
{
	return _myBus.checkAndClearStatus(estat) | _board.checkAndClearStatus(estat);
}

void RAVENInstrument::initialize(Core::HWContext& hwc)
{
	if (isConfigured())
		Instrument::initSerial(hwc);
}

void RAVENInstrument::fullReset(Core::HWContext& hwc)
{
	if (isConfigured())
		Instrument::resetSerial(hwc);
}

void RAVENInstrument::fastReset(Core::HWContext& hwc)
{
}

void RAVENInstrument::instantiateDrivers()
{
	UTL_XInit();
}

void RAVENInstrument::identifyUnisonIDrivers()
{
}

int RAVENInstrument::getResourceSpaceSize() const
{
	return MAX_RESOURCES_PER_BOARD_RAVEN;
}

void RAVENInstrument::hwProbe(Core::HWContext& hwc)
{
    if (getSlotId() >= 230) // Manufacturing PAX system testBrick.  Not applicable to DMDx.
        for(int i(0); i<7; ++i) // Set Port1 & SrcMux to reconfigurable, and others not expected.
            _board.getBrickModule(i).setState(i==1||i==6
                                              ? Xseries::RF_BrickModule::NameSimId::Reconfigurable 
                                              : Xseries::RF_BrickModule::NameSimId::NotExpected);
    _board.hwProbe(hwc);

	Cosmos::BitMask xMsk;
	for (int idx(MAX_RESOURCES_PER_BOARD_RAVEN), jdx(getBaseRsrc()); --idx >= 0; ++jdx)
		xMsk += jdx;
	_myBus.initBus(xMsk);

	registerRsrcList(xMsk);
	_state = Instanciated;
}

//------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------
// The Raven BrickConfiguration helper.  This owns the setup of how the Raven instrument
//  connects to the Generators and Dig's in the system.
//  This is customized per brick type to handle it's paticulars.
//  For Raven, this is:  
//  . parseConfig: Use default rfmsb connection parsing.
//  . addDependencies: Assign all Lo and Generators to Brick inputs.
//  . finalizeConfig:  Verify RF configuration is correct.
namespace {
	const Cosmos::PooledString psGEN("GEN");

	class RavenConfigHelper : public RFSystem::RfBrickConfigHelper {
		~RavenConfigHelper() {} // Helpers are never deleted.
	public:
		RavenConfigHelper(const Core::InstrumentInfo &iInfo): RfBrickConfigHelper(iInfo) {}
		RavenConfigHelper(const RavenConfigHelper&) = delete;  // No copies.
		RavenConfigHelper &operator=(const RavenConfigHelper&) = delete; // No assignment.

		void addDependencies() {
			const Core::ResourceItem &myRItm(getSlotRsrcItem(getInstrInfo()));
			RFSystem::HwConfigTable &rfTbl(RFSystem::HwConfigTable::get());

			if (rfTbl.getBrickDigList(myRItm).empty()) 
				return; // Non-configured brick. Do not link to generators.
			
			addSystemLoDependency(); // Connect System LO to our brick;

			// Connect our GEN to our brick; 
			bool fndGen(false);
			const RFSystem::HwConfigTable::HelperList gList(rfTbl.getRegisteredHelpers(psGEN));
			for(RFSystem::HwConfigTable::HelperList::const_iterator itr(gList.begin()),
					etr(gList.end()); itr != etr; ++itr) 
				if (((((*itr)->getConfigTypeId()-1)&2) == 0) &&
					((((*itr)->getConfigTypeId()-1)/4) == ((getConfigTypeId()-1)/2)) && // Match Brick1/2 = Gen1/2, Brick 3/4 = Gen5/6.
					(((*itr)->getConfigTypeId()&1) == (getConfigTypeId()&1))) { // Match odd/even brick to odd/even Gen.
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
            return false;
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
                if (genHelper->getInstrInfo().getId().partName() != "RFE_GEN_SGMA_20G_ATN_MOD") {
                    cfgErr = true;
                    ostr<<getConfigType()<<getConfigTypeId()<<" "<<getInstrInfo().getId().partName()
                        <<" "<<genHelper->getConfigType()<<genHelper->getConfigTypeId()
                        <<" detected unsupported type: "<<genHelper->getInstrInfo().getId().partName()
                        <<std::endl;
                    continue;
                }
            }
            Cosmos::BitMask digList;
            const RFSystem::RfConnectionList &rfDigs(rfTbl.getBrickDigList(myRItm));
            for(unsigned int i(0); i < rfDigs.size(); ++i) {
                InstrHelper *digHelper(rfTbl.getHelper(rfDigs[i]->getDest()));
                if (!digHelper) { // Should never happen but crash protect.
                    cfgErr = true;
                    ostr<<getConfigType()<<getConfigTypeId()<<" "<<getInstrInfo().getId().partName()
                        <<" DigRsrc:"<<rfDigs[i]->getDest()<<" is an undefined RF Digitzer"<<std::endl;
                    continue;
                }
                if (!digList[digHelper->getInstrInfo().getSlotId()] &&
                    digHelper->getInstrInfo().getId().partName().find("DIGHSB") != std::string::npos) {
                    cfgErr = true;
                    ostr<<getConfigType()<<getConfigTypeId()<<" "<<getInstrInfo().getId().partName()
                        <<" detected unsupported Digitizer type: "<<digHelper->getInstrInfo().getId().partName()
                        <<std::endl;
                }
                digList += digHelper->getInstrInfo().getSlotId(); // Assure only print 1 error per digitizer slot.
            }
            return cfgErr; 
        }
	};
}

void RAVENInstrument::createSpecialGroups()
{
    Core::ResourceManager &rMngr(Core::ResourceManager::Reference());

	int slot(getSlotId());
	bool even(slot&1); // Brick 20 or 228 is odd, Brick 21 or 229 is even.
    std::string baseName("Slot"+std::to_string(slot)+".RF_");
	Cosmos::BitMask tMsk, fullMsk;
	std::string portName;
	for (int idx(0); idx < MAX_CHANNELS_PER_RAVEN_BRICK; ++idx) {
		tMsk = 0; 
        tMsk += idx + getBaseRsrc();
        portName = baseName+std::to_string(even ? ((idx+1) *2) : ((idx*2)+1) );
		rMngr.createResourceGroup(portName, tMsk);
        fullMsk |= tMsk;
	}
    baseName.pop_back();
    rMngr.growResourceGroup(baseName, fullMsk);
    rMngr.growResourceGroup(UTL_HWTYPE_RAVEN,   fullMsk);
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
	RavenConfigHelper *cfgHelper(new RavenConfigHelper(getInstrInfo()));
    rMngr.createResourceGroup(_board.getName() + std::to_string(cfgHelper->getConfigTypeId()), fullMsk);
    rMngr.createResourceGroup("RF_BRICK"+std::to_string(cfgHelper->getConfigTypeId()), fullMsk);
}

//-----------------------------------------------------------------------
void RAVENInstrument::configFinalize(Core::HWContext& hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc))
		_state = ConfigError;
	else
		Instrument::configFinalize(hwc, cmode);
}

// Initalize the RAVEN_BRICK (may occur multiple times after power-on).
void RAVENInstrument::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);
	if (_state >= Configured) {
		// Make sure the cal data object gets constructed before cal expired
		// checking occurs.
		try { // catch the exception in case of bad calData reference and output the error message
			RFGenericCalData &caldata(RFGenericCalData::reference(getInstrInfo(),
				"RAVENCalibration", Core::InstrCal::READONLY_CAL));
			if(0) caldata.isValid(); // Hack to get around unused-variable warning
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
RAVENInstrument::MSBHelper::MSBHelper(RF_ModuleSupportBoard &par):
	ConfigHelper(&par) 
{
}

RAVENInstrument::MSBHelper::~MSBHelper()
{
}

void RAVENInstrument::MSBHelper::checkPower(Core::HWContext &hwc) 
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(getRegBus());
	using namespace LTXC::RAVEN_BRICK::BIG::MSB;
    unsigned int sw3(reg.read(SWITCH3)); // turn on 10V to the MSB board, noop if already on.
    reg.write(SWITCH3, SWITCH3_RF32MSB_POWER_10V_WE | SWITCH3_RF32MSB_POWER_10V);
    if (!(sw3 & SWITCH3_RF32MSB_POWER_10V)) reg.waitForTag(reg.getTag(500).get()); // 500us delay for poweron.
}

unsigned int RAVENInstrument::MSBHelper::readFpgaRev(Core::HWContext &hwc)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(getRegBus());
	using namespace LTXC::RAVEN_BRICK::BIG::MSB;
	unsigned int designRev = (reg.read(EEPROM_REV) & EEPROM_REV_FPGA_REV) >> EEPROM_REV_FPGA_REV_OFFSET;
	return designRev;
}

void RAVENInstrument::MSBHelper::addTestRegisters(Core::TestSupport::RegisterSet &rset)
{
	const Core::InstrumentTypeInfo &tInfo(parent().getInstrTypeInfo());
	const XDB::RegisterTable &rTbl(getRegBus().getRegisterTable());

 	using namespace Core::TestSupport;
 	ModuleRegRsrcIter *mItr(new ModuleRegRsrcIter(tInfo,ModuleRegRsrcIter::ByModule,parent().getName()));
 	using namespace LTXC::RAVEN_BRICK::BIG;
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
								rTbl.getReg(RF::TEST_0), 0, mItr));

	if (parent().getBrickModule(1).doesExist())
		rset.insert(RegisterObj(tInfo, "PD1", 0x0000ffff, RegisterObj::DiagOnly, 
								rTbl.getReg(RF::TEST_1), 0, mItr));

	if (parent().getBrickModule(2).doesExist())
		rset.insert(RegisterObj(tInfo, "PD2", 0x0000ffff, RegisterObj::DiagOnly, 
								rTbl.getReg(RF::TEST_2), 0, mItr));

	if (parent().getBrickModule(3).doesExist())
		rset.insert(RegisterObj(tInfo, "PD3", 0x0000ffff, RegisterObj::DiagOnly, 
								rTbl.getReg(RF::TEST_3), 0, mItr));

	if (parent().getBrickModule(4).doesExist())
		rset.insert(RegisterObj(tInfo, "PD4", 0x0000ffff, RegisterObj::DiagOnly, 
								rTbl.getReg(RF::TEST_4), 0, mItr));

	if (parent().getBrickModule(5).doesExist())
		rset.insert(RegisterObj(tInfo, "PD5", 0x0000ffff, RegisterObj::DiagOnly, 
								rTbl.getReg(RF::TEST_5), 0, mItr));

	if (parent().getBrickModule(6).doesExist())
		rset.insert(RegisterObj(tInfo, "PD6", 0x0000ffff, RegisterObj::DiagOnly, 
								rTbl.getReg(RF::TEST_6), 0, mItr));

	if (parent().getBrickModule(7).doesExist())
		rset.insert(RegisterObj(tInfo, "PD7", 0x0000ffff, RegisterObj::DiagOnly, 
								rTbl.getReg(RF::TEST_7), 0, mItr));
}

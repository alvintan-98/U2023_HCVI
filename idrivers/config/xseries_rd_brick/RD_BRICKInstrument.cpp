/*************************************************************************\
* (c) Copyright 2011-2021, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "RD_BRICKInstrument.h" // 1st include to assure can compile standalone.
#include "RD_BRICKGlobals.h"

#include "config/infrastructures/InfrastrucSupport/caldata/RFGenericCalData.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "config/xseries_initMgr/UTLXInit.h"

#include "support_lib/rf_config/RFConfigManager.h"

#define INSTALL_REGTABLE 1
#include "registers/REDDRAGON_BRICK.h"

using namespace LTXC;
using Xseries::RDBASE_BRICKInstrument;
using Xseries::RD8Instrument;
using Xseries::RD6Instrument;

namespace {
	Xseries::InstrumentFactory<RD8Instrument> RD8_BRICKInstrumentFac("LTXC_RED_DRAGON");
	Xseries::InstrumentFactory<RD6Instrument> RD6_BRICKInstrumentFac("LTXC_RED_DRAGON_6G");

    XDB::RegisterTable &RedDragonBig() {
      static XDB::RegisterTable *instance = new XDB::RegisterTable("RDBrick_Big", LTXC::REDDRAGON_BRICK::BIG::installRegTable, true);
        return *instance;
    }

    struct ModuleIds {
        Xseries::RF_ModuleSupportBoard::ModuleIdTable tbl; 
        ModuleIds() {
            using Xseries::RF_BrickModule;
            tbl[0].i2cName="SMxB";  tbl[0].modState= RF_BrickModule::NameSimId::RequiredDist; tbl[0].modName="SrcMuxB"; 
            tbl[1].i2cName="QP1";   tbl[1].modState= RF_BrickModule::NameSimId::RequiredPort; tbl[1].modName="QuadPort1";
            tbl[2].i2cName="QP2";   tbl[2].modState= RF_BrickModule::NameSimId::RequiredPort; tbl[2].modName="QuadPort2";
            tbl[3].i2cName="LMx";   tbl[3].modState= RF_BrickModule::NameSimId::RequiredDist; tbl[3].modName="LOMux";
            tbl[4].i2cName="QP3";   tbl[4].modState= RF_BrickModule::NameSimId::RequiredPort; tbl[4].modName="QuadPort3";
            tbl[5].i2cName="QP4";   tbl[5].modState= RF_BrickModule::NameSimId::RequiredPort; tbl[5].modName="QuadPort4";
            tbl[6].i2cName="SMxA";  tbl[6].modState= RF_BrickModule::NameSimId::RequiredDist; tbl[6].modName="SrcMuxA";
            tbl[7].i2cName="Spr7";  tbl[7].modState= RF_BrickModule::NameSimId::NotExpected;   // No Mod7 name so it is non-existent in config Display

            tbl[0].simId= Core::InstrumentId("LTXC","RD_MUX_MODULE", "02","974-1779","00000000","BA");
            tbl[1].simId= Core::InstrumentId("LTXC","RD_PORT_MODULE","01","974-1764","00000001","DB");
            tbl[2].simId= Core::InstrumentId("LTXC","RD_PORT_MODULE","01","974-1764","00000002","DB");
            tbl[3].simId= Core::InstrumentId("LTXC","RD_MUX_MODULE", "02","974-1779","00000003","BA");
            tbl[4].simId= Core::InstrumentId("LTXC","RD_PORT_MODULE","01","974-1764","00000004","DB");
            tbl[5].simId= Core::InstrumentId("LTXC","RD_PORT_MODULE","01","974-1764","00000005","DB");
            tbl[6].simId= Core::InstrumentId("LTXC","RD_MUX_MODULE", "02","974-1779","00000006","BA");
        }
    };
    ModuleIds modIds;
}

RDBASE_BRICKInstrument::RDBASE_BRICKInstrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus*) :
	Instrument(id),
    // This is a big bus-only instrument.  Ignore the passed-in huge bus arg, if any.
	_myBus(_instrInfo, bigBus, 0),
	_board(_instrInfo, bigBus, modIds.tbl, &_myBus),
	_msbHelper(_board)
{
	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_board);

	// Update / Install XDB register table(s).
	_myBus.updateRegTbl(RedDragonBig());

	// After all registration finalize the Construction.
	_myBus.finalizeConstruction();
	_board.finalizeConstruction();
	setState(_board.getBrickModule(7), InstrumentConfig::NonExistent);
}

RDBASE_BRICKInstrument::~RDBASE_BRICKInstrument()
{
}

/////////////////////////
//REDDRAGON 8GHz Specific
RD8Instrument::RD8Instrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus*) :
    RDBASE_BRICKInstrument(id, bigBus, 0)
{
}

RD8Instrument::~RD8Instrument()
{
}

std::string const &RD8Instrument::getInstallDir() const
{
	return RD8_BRICKInstrumentFac.findInstallDir();
}

std::string const &RD8Instrument::getFactoryName() const
{
	return RD8_BRICKInstrumentFac.name();
}

/////////////////////////
//REDDRAGON 6GHz Specific
RD6Instrument::RD6Instrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus*) :
    RDBASE_BRICKInstrument(id, bigBus, 0)
{
}

RD6Instrument::~RD6Instrument()
{
}

std::string const &RD6Instrument::getInstallDir() const
{
	return RD6_BRICKInstrumentFac.findInstallDir();
}

std::string const &RD6Instrument::getFactoryName() const
{
	return RD6_BRICKInstrumentFac.name();
}


void RDBASE_BRICKInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool RDBASE_BRICKInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _board.checkAndClearStatus(estat);
	return err;
}

void RDBASE_BRICKInstrument::initialize(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// XSeries BigBus instruments must initialize individually (serially).
	Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void RDBASE_BRICKInstrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// XSeries BigBus instruments must reset individually (serially).
	Instrument::resetSerial(hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void RDBASE_BRICKInstrument::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

//---------------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void RDBASE_BRICKInstrument::instantiateDrivers()
{
	UTL_XInit();
}

void RDBASE_BRICKInstrument::identifyUnisonIDrivers()
{
}

//---------------------------------------------------------------------------
int RDBASE_BRICKInstrument::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	return MAX_RESOURCES_PER_BOARD_RD;
}

void RDBASE_BRICKInstrument::powerOnReset(Core::HWContext &hwc)
{
    _msbHelper.enableDataBusClock(hwc, 1);
    Instrument::powerOnReset(hwc);
}

void RDBASE_BRICKInstrument::hwProbe(Core::HWContext &hwc)
{
    _msbHelper.enableDataBusClock(hwc, 1);

    if (getSlotId() >= 230) // Manufacturing PAX system testBrick.  Not applicable to DMDx.
        for(int i(0); i<7; ++i) // Set Port1 & SrcMuxA to reconfigurable, and others not expected.
            _board.getBrickModule(i).setState(i==1||i==6
                                              ? Xseries::RF_BrickModule::NameSimId::Reconfigurable 
                                              : Xseries::RF_BrickModule::NameSimId::NotExpected);
    _board.hwProbe(hwc);

	Cosmos::BitMask xMsk; // The RD_BRICK is on the XSeries register bus.
	for (int idx(MAX_RESOURCES_PER_BOARD_RD), jdx(getBaseRsrc()); --idx >= 0; ++jdx)
		xMsk += jdx;
	_myBus.initBus(xMsk);

	registerRsrcList(xMsk);
	_state = Instanciated;
}

//------------------------------------------------------------------------------------------
// The RedDragon BrickConfiguration helper.  This owns the setup of how the RedDragon instrument
//  connects to the Generators and Dig's in the system.
//  This is customized per brick type to handle it's paticulars.
//  For RedDragon, this is:  
//  . parseConfig: Use default rfmsb connection parsing.
//  . addDependencies: Assign all Lo and Generators to Brick inputs.
//  . finalizeConfig:  Verify RF configuration is correct.
namespace {
	const Cosmos::PooledString psGEN("GEN");

	class RedDrConfigHelper : public RFSystem::RfBrickConfigHelper {
		~RedDrConfigHelper() {} // Helpers are never deleted.
	public:
		RedDrConfigHelper(const Core::InstrumentInfo &iInfo): RfBrickConfigHelper(iInfo) {}
		RedDrConfigHelper(const RedDrConfigHelper&) = delete;  // No copies.
		RedDrConfigHelper &operator=(const RedDrConfigHelper&) = delete; // No assignment.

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
                if (genHelper->getInstrInfo().getId().partName() != "RFE_GEN_SGMA_12G_ATN_MOD" && 
                    genHelper->getInstrInfo().getId().partName() != "RFE_GEN_SGMA_6G") {
                    cfgErr = true;
                    ostr<<getConfigType()<<getConfigTypeId()<<" "<<getInstrInfo().getId().partName()
                        <<" "<<genHelper->getConfigType()<<genHelper->getConfigTypeId()
                        <<" detected unsupported type: "<<genHelper->getInstrInfo().getId().partName()
                        <<std::endl;
                    continue;
                }
            }
            Cosmos::BitMask digList;
            static const Core::InstrumentTypeInfo *digTypeInfo(0); // Look across RD_Bricks for matching Digitizer.
            const RFSystem::RfConnectionList &rfDigs(rfTbl.getBrickDigList(myRItm));
            for(unsigned int i(0); i < rfDigs.size(); ++i) {
                InstrHelper *digHelper(rfTbl.getHelper(rfDigs[i]->getDest()));
                if (!digHelper) { // Should never happen but crash protect.
                    cfgErr = true;
                    ostr<<getConfigType()<<getConfigTypeId()<<" "<<getInstrInfo().getId().partName()
                        <<" DigRsrc:"<<rfDigs[i]->getDest()<<" is an undefined RF Digitzer"<<std::endl;
                    continue;
                }
                if (!digTypeInfo) 
                    digTypeInfo = &digHelper->getInstrInfo().getTypeInfo();

                if (!digList[digHelper->getInstrInfo().getSlotId()]) { // Assure only print 1 error per digitizer slot.
                    if ( digHelper->getInstrInfo().getId().partName().find("DIGHSB") != std::string::npos) {
                        cfgErr = true;
                        ostr<<getConfigType()<<getConfigTypeId()<<" "<<getInstrInfo().getId().partName()
                            <<" detected unsupported Digitizer type: "<<digHelper->getInstrInfo().getId().partName()
                            <<std::endl;
                    }
                    else if (digTypeInfo != &digHelper->getInstrInfo().getTypeInfo()) {
                        cfgErr = true;
                        ostr<<getInstrInfo().getId().partName()<<" mixed Digitzer types not supported: "
                            <<digHelper->getInstrInfo().getTypeInfo().getTypeName()
                            <<", "<<digTypeInfo->getTypeName()
                            <<std::endl;
                    }
                }
                digList += digHelper->getInstrInfo().getSlotId(); // Mark slot as processed.
            }

            // Verify all RedDragon bricks are controlled by the same SBC Controller.
            //  The IDriver will not operate properly if this is not true.
            static Xseries::RF_ModuleSupportBoard::SBC_Control *sbcCtrl(0);
            Core::InstrumentModule *mod(getInstrInfo().getInstr().findModule("RED_DRAGON"));
            Xseries::RF_ModuleSupportBoard *msb(dynamic_cast<Xseries::RF_ModuleSupportBoard*>(mod));
            if (!msb) {
                cfgErr = true;
                ostr<<getConfigType()<<getConfigTypeId()<<" "<<getInstrInfo().getId().partName()
                    <<" MSB module not detected."
                    <<std::endl;
            }
            else if (!sbcCtrl)
                sbcCtrl= &msb->getConfigHelper().getSbcControl();
            else if (sbcCtrl != &msb->getConfigHelper().getSbcControl()) {
                cfgErr = true;
                ostr<<getConfigType()<<getConfigTypeId()<<" "<<getInstrInfo().getId().partName()
                    <<" mixed DataBusClock controller not supported."
                    <<"\n  BaseController="<<sbcCtrl->getInstrInfo()
                    <<",  Controller2="<<msb->getConfigHelper().getSbcControl().getInstrInfo()
                    <<std::endl;
            }
            return cfgErr; 
        }
	};
}

// Create the special Resource Groups for the instrument.
void RDBASE_BRICKInstrument::createSpecialGroups()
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
	for (int idx(0); idx < MAX_CHANNELS_PER_RD_BRICK; ++idx) {
		tMsk = 0; tMsk += idx + getBaseRsrc();
        portName = baseName+std::to_string(even ? ((idx+1) *2) : ((idx*2)+1) );
		rMngr.createResourceGroup(portName, tMsk);
        fullMsk |= tMsk;
	}
    baseName.pop_back();
    rMngr.growResourceGroup(baseName, fullMsk);
    rMngr.growResourceGroup("RED_DRAGON",   fullMsk);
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
	RedDrConfigHelper *cfgHelper(new RedDrConfigHelper(getInstrInfo()));
    rMngr.createResourceGroup(_board.getName() + std::to_string(cfgHelper->getConfigTypeId()), fullMsk);
    rMngr.createResourceGroup("RF_BRICK"+std::to_string(cfgHelper->getConfigTypeId()), fullMsk);
}

void RDBASE_BRICKInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
}

//-----------------------------------------------------------------------
// Initalize the RD_BRICK (may occur multiple times after power-on).
void RDBASE_BRICKInstrument::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);
	if (_state >= Configured) {
		// Make sure the cal data object gets constructed before cal expired
		// checking occurs.
		try { // catch the exception in case of bad calData reference and output the error message
			RFGenericCalData &caldata(RFGenericCalData::reference(getInstrInfo(),
				"RED_DRAGONCalibration", Core::InstrCal::READONLY_CAL));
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
RDBASE_BRICKInstrument::MSBHelper::MSBHelper(RF_ModuleSupportBoardV2 &par):
	ConfigHelper(&par) 
{
}

RDBASE_BRICKInstrument::MSBHelper::~MSBHelper()
{
}

void RDBASE_BRICKInstrument::MSBHelper::checkPower(Core::HWContext &hwc) 
{
    // No MSB FPGA-power control. It is always on when the main supplies are on.
}

unsigned int RDBASE_BRICKInstrument::MSBHelper::readFpgaRev(Core::HWContext &hwc)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(getRegBus());
	using namespace REDDRAGON_BRICK::BIG::MSB;
	unsigned int designRev = (reg.read(EEPROM_REV) & EEPROM_REV_FPGA_REV) >> EEPROM_REV_FPGA_REV_OFFSET;
	return designRev;
}

void RDBASE_BRICKInstrument::MSBHelper::addTestRegisters(Core::TestSupport::RegisterSet &rset)
{
	const Core::InstrumentTypeInfo &tInfo(parent().getInstrTypeInfo());
	const XDB::RegisterTable &rTbl(getRegBus().getRegisterTable());

 	using namespace Core::TestSupport;
 	ModuleRegRsrcIter *mItr(new ModuleRegRsrcIter(tInfo,ModuleRegRsrcIter::ByModule,parent().getName()));
 	using namespace REDDRAGON_BRICK::BIG;
 	rset.insert(RegisterObj(tInfo, "MSB", 0x0000ffff, RegisterObj::DiagOnly, 
 							rTbl.getReg(MSB::TEST), 0, mItr));
 	rset.insert(RegisterObj(tInfo, "MSB", 0x0000ffff, RegisterObj::DiagOnly, 
 							rTbl.getReg(MSB::TEST_REG2), 0, mItr));
 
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

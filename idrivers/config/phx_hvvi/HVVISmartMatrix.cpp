/*************************************************************************\    
* (c) Copyright 2013 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "HVVISmartMatrix.h" // 1st include to assure can compile standalone.
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"

#include <boost/lexical_cast.hpp>

#include "registers/HVVI.h"

using namespace LTXC;
using Phoenix::HVVISmartMatrix;

//--------------------------------------------------------------------------
namespace
{
}

//--------------------------------------------------------------------------
HVVISmartMatrix::HVVISmartMatrix(Core::InstrumentInfo &iInfo, Core::SPI_Bus &spi, Core::JTagPort &jtag,
								 Core::RegisterBus &rbus, const XDB::RegisterTable &spiRegs):
	InstrumentModule(iInfo, "Matrix"),
    _myFpga(iInfo, getName()),
    _rawBus(spi, rbus, "MatrixBus", 5, true, spiRegs),
	_mtxBus(_rawBus.registerToBusManager())
{ 
	registerFpga(_myFpga);

    _myFpga.setJTagDevice(*new Core::JTagDevice(jtag, getName(), 3, Core::JTagDevice::getControl("XC6S")));

	using namespace PHX_HVVI::SEG1::CPIX;
	_iMtxErr     = rbus.registerStatusItem
		(new Core::HwRegisterStatus(rbus, GPIO, GPIO_GPIO1_RDAT, 0, true, 
                                    "MtxERR",   Core::HwStatus::Error));
	_iMtxBusyDly = rbus.registerStatusItem
		(new Core::HwRegisterStatus(rbus, GPIO, GPIO_GPIO2_RDAT | GPIO_GPIO3_RDAT, 0, true, 
                                    "MtxBusyDly",  Core::HwStatus::Busy));
}

HVVISmartMatrix::~HVVISmartMatrix()
{
}

void HVVISmartMatrix::finalizeConstruction()
{
	getInstrInfo().getInstr().getBus().registerRegBus(_mtxBus); // Make available to all.
}

void HVVISmartMatrix::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
	_rawBus.addTestRegisters(rset, getName()); // All we have is the FPGA_DIAG register provided by the IP module.
}

void HVVISmartMatrix::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
	_rawBus.addTestHydrants(hset, getName()); // All we have is the SPIIP_LFSR hydrant provided by the IP module.
}

void HVVISmartMatrix::initBus(const Cosmos::BitMask &mtxMask)
{
	Cosmos::BitMask mtxHw("0-23"); // HVVI SmartMatrix uses 24 HW resources.
	if (mtxMask.any())
		mtxHw.shift(mtxMask.first());
	_rawBus.setupBusInfo(mtxMask, mtxHw);
}

void HVVISmartMatrix::createMatrixHwResources()
{
	setRsrcList(_rawBus.getBaseMask()); // Build a RsrcId for our module.
	_rawBus.assignRsrcId(getRsrcId()); // Then assign it back to the Bus.

	Cosmos::BitMask hwHF("0-7");
	Cosmos::BitMask hwHS("8-15");
	Cosmos::BitMask hwLS("16-23");
	Cosmos::BitMask hwChan1("0,8..23");
	Cosmos::BitMask hwChan2("1,9..23");
	Cosmos::BitMask hwChan3("2,10..23");
	Cosmos::BitMask hwChan4("3,11..23");
	Cosmos::BitMask hwChan5("4,12..23");
	Cosmos::BitMask hwChan6("5,13..23");
	Cosmos::BitMask hwChan7("6,14..23");
	Cosmos::BitMask hwChan8("7,15..23");
	hwHF.shift(_mtxBus.getBaseRsrc());
	hwHS.shift(_mtxBus.getBaseRsrc());
	hwLS.shift(_mtxBus.getBaseRsrc());
	hwChan1.shift(_mtxBus.getBaseRsrc());
	hwChan2.shift(_mtxBus.getBaseRsrc());
	hwChan3.shift(_mtxBus.getBaseRsrc());
	hwChan4.shift(_mtxBus.getBaseRsrc());
	hwChan5.shift(_mtxBus.getBaseRsrc());
	hwChan6.shift(_mtxBus.getBaseRsrc());
	hwChan7.shift(_mtxBus.getBaseRsrc());
	hwChan8.shift(_mtxBus.getBaseRsrc());

	Core::ResourceManager &rmgr(Core::ResourceManager::Reference());
    rmgr.growResourceGroup("HVVI_MtxHw",  _mtxBus.getBaseMask());
    rmgr.growResourceGroup("HVVI_MtxHw_Sense", (hwHS|hwLS));
    rmgr.growResourceGroup("HVVI_MtxHw_HF", hwHF);
    rmgr.growResourceGroup("HVVI_MtxHw_HS", hwHS);
    rmgr.growResourceGroup("HVVI_MtxHw_LS", hwLS);
    rmgr.growResourceGroup("HVVI_MtxHw_C1", hwChan1);
    rmgr.growResourceGroup("HVVI_MtxHw_C2", hwChan2);
    rmgr.growResourceGroup("HVVI_MtxHw_C3", hwChan3);
    rmgr.growResourceGroup("HVVI_MtxHw_C4", hwChan4);
    rmgr.growResourceGroup("HVVI_MtxHw_C5", hwChan5);
    rmgr.growResourceGroup("HVVI_MtxHw_C6", hwChan6);
    rmgr.growResourceGroup("HVVI_MtxHw_C7", hwChan7);
    rmgr.growResourceGroup("HVVI_MtxHw_C8", hwChan8);

	// For System debug support add individual NODE resources for use with PeekPoke tool
	Cosmos::BitMask tMsk;
    for (int idx(0); idx < 24; ++idx) {
        tMsk = 0; tMsk += idx + getBaseRsrc();

        const char* suff[] = { "_HF", "_HS", "_LS" };
		int chanId = (idx & 7);
		int suffId = (idx / 8);
	   
        std::string chnName = "Slot";
        chnName += boost::lexical_cast<std::string>(getSlotId());
        chnName += ".MtxHw_C";
        chnName += boost::lexical_cast<std::string>(chanId +1);
        chnName += suff[suffId];
        rmgr.createResourceGroup(chnName, tMsk); // First name is the User AdapterBoard channel ID.
    }
}

bool HVVISmartMatrix::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	if (!_iMtxErr->isSet()) return false; // Exit if no errs to process

	Core::HWContext hwc;
	Core::Register &reg(hwc.getRegister());
	if (reg.isSimMode()) return false;

	using namespace PHX_HVVI::SPIBUS::SMTX; // Set to SmartMatrix register space.
	reg.setRegisterBus(_mtxBus);

	unsigned int mtxStat(reg.read(STATUS)); // Read the raw status.

	// Process Mtx error status.
	std::stringstream detail;
	detail<<"MTXERR(0x"<<std::hex<<mtxStat<<std::dec<<"):";
	if (mtxStat & (STATUS_F_ERR | STATUS_F_OVF)) {
		if (mtxStat & STATUS_F_ERR) detail<<" ERR";
		if (mtxStat & STATUS_F_OVF) detail<<" OVF";
		// clear latched status.
		reg.write(STATUS, STATUS_F_ERR | STATUS_F_OVF);
	}
 	estat.insertError(getSlotId(), 0x40000010, detail.str());
	return true;
}

//--------------------------------------------------------------------------
bool HVVISmartMatrix::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Instanciated) {
		Core::Register &reg(hwc.getRegister());
		using namespace PHX_HVVI::SPIBUS::SMTX; // Set to SmartMatrix register space.
		reg.setRegisterBus(_mtxBus);
		reg.write(FPGA_DIAG, 0x3b82);  // Try to talk to SDU fpga regs.
		unsigned int hwr1 = reg.read(FPGA_REV);
		unsigned int dbg1 = reg.read(FPGA_DIAG);
		reg.write(FPGA_DIAG, 0x74cd);
		unsigned int hwr2 = reg.read(FPGA_REV);
		unsigned int dbg2 = reg.read(FPGA_DIAG);
		alive = ((hwr1 == hwr2) &&
				 (dbg1 == 0x3b82) &&
				 (dbg2 == 0x74cd));
		alive |= hwc.isSimMode();
        if (!alive && (str != 0))
            *str<<std::hex<<"("
                <<hwr1<<","<<dbg1<<","
                <<hwr2<<","<<dbg2<<") "<<std::dec;
	}
	if (str) *str << getStateString(alive);
	return alive;
}

void HVVISmartMatrix::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do no redo other than first time.

	if (isAlive(hwc)) {
		_state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
		using namespace PHX_HVVI::SPIBUS::SMTX; // Set to SmartMatrix register space.
		Core::Register &reg(hwc.getRegister());
		reg.setRegisterBus(_mtxBus);
		unsigned int designRev(reg.read(FPGA_REV));
		unsigned int   pureRev(designRev & (FPGA_REV_MAJOR | FPGA_REV_MINOR));
		setFpgaDesignRev(_myFpga, designRev, pureRev);

        _rawBus.configFinalize(hwc);
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;
}

//--------------------------------------------------------------------------
void HVVISmartMatrix::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);
}

namespace {
    // SMUX Dma-DSEL table, 2 values per 32-bit entry.
    //   Dly0= 200us, Dly1= 400us, Dly2= 500us. Must be in ascending order.
    //              RELAY  Port-Bb  Aa      Dd  Cc  Alt-Bb  Aa          Xx
    const int dselTbl[] = { 0x00100010, 0x00100010, 0x00100010, 0x00000000, // Node  0 - Chan1_HF
                            0x00100010, 0x00100010, 0x00100010, 0x00000000, // Node  1 - Chan2_HF
                            0x00100010, 0x00100010, 0x00100010, 0x00000000, // Node  2 - Chan3_HF
                            0x00100010, 0x00100010, 0x00100010, 0x00000000, // Node  3 - Chan4_HF
                            0x00100010, 0x00100010, 0x00100010, 0x00000000, // Node  4 - Chan5_HF
                            0x00100010, 0x00100010, 0x00100010, 0x00000000, // Node  5 - Chan6_HF
                            0x00100010, 0x00100010, 0x00100010, 0x00000000, // Node  6 - Chan7_HF
                            0x00100010, 0x00100010, 0x00100010, 0x00000000, // Node  7 - Chan8_HF

                            0x00200020, 0x00200020, 0x00200020, 0x00000000, // Node  8 - Chan1_HS
                            0x00200020, 0x00200020, 0x00200020, 0x00000000, // Node  9 - Chan2_HS
                            0x00200020, 0x00200020, 0x00200020, 0x00000000, // Node 10 - Chan3_HS
                            0x00200020, 0x00200020, 0x00200020, 0x00000000, // Node 11 - Chan4_HS
                            0x00200020, 0x00200020, 0x00200020, 0x00000000, // Node 12 - Chan5_HS
                            0x00200020, 0x00200020, 0x00200020, 0x00000000, // Node 13 - Chan6_HS
                            0x00200020, 0x00200020, 0x00200020, 0x00000000, // Node 14 - Chan7_HS
                            0x00200020, 0x00200020, 0x00200020, 0x00000000, // Node 15 - Chan8_HS

                            0x00200020, 0x00200020, 0x00200020, 0x00000000, // Node 16 - Chan1_LS
                            0x00200020, 0x00200020, 0x00200020, 0x00000000, // Node 17 - Chan2_LS
                            0x00200020, 0x00200020, 0x00200020, 0x00000000, // Node 18 - Chan3_LS
                            0x00200020, 0x00200020, 0x00200020, 0x00000000, // Node 19 - Chan4_LS
                            0x00200020, 0x00200020, 0x00200020, 0x00000000, // Node 20 - Chan5_LS
                            0x00200020, 0x00200020, 0x00200020, 0x00000000, // Node 21 - Chan6_LS
                            0x00200020, 0x00200020, 0x00200020, 0x00000000, // Node 22 - Chan7_LS
                            0x00200020, 0x00200020, 0x00200020, 0x00000000  // Node 23 - Chan8_LS
    };
    const Cosmos::ConstArrayOfInt dselArr(dselTbl, sizeof(dselTbl)/sizeof(int), false);
}

void HVVISmartMatrix::selfReset(Core::HWContext &hwc)
{
    Core::Register &reg(hwc.getRegister());
    {
        using namespace PHX_HVVI::SEG1::CPIX; // Point to Seg1 bus and assure GPIO settings are correct.
        reg.setRegisterBus(getInstrInfo().getInstr().getRegisterBusByIndex(1)); // Get Seg1 bus.
        reg.write(GPIO, GPIO_GPIO1_WE | GPIO_GPIO2_WE | GPIO_GPIO3_WE); // Force GPIO1-3 (err/dly/busy) to RD mode.
    }
    {
		using namespace PHX_HVVI::SPIBUS::SMTX; // Set to SmartMatrix register space.
        reg.setRegisterBus(_mtxBus);
        reg.write(DVAL_P, (DVAL_P_FIFO_RESET_WE | DVAL_P_FIFO_RESET | DVAL_P_PTR_WE));
        reg.write(DVAL,  200); // Val 0 = photoMos switch   open delay =  200us
                               // Val 0 = reed relay(1Amp)  open delay =  200us  
        reg.write(DVAL,  400); // Val 1 = reed relay(1Amp) close delay =  400us  
        reg.write(DVAL,  500); // Val 1 = photoMos switch  close delay =  500us

        reg.write(DSEL_P, (DSEL_P_ID_WE)); // Load the hard-wired table.
        try { // catch the exception in case of any issue in dmaWrite
            reg.dmaWrite(DSEL, dselArr);
        }
        catch (Cosmos::BaseException &exc) {
            std::cout<<std::endl
            <<"**** Warning: Failed doing dmaWrite in config."<<std::endl
            <<" Instrument="<<getInstrInfo().getName()
            <<" Slot="<<getInstrInfo().getSlotId()
            <<", error:"<<exc.getErrorData().getDetail()
            <<std::endl;
        }
        Cosmos::BaseException::clearException();
    }
}

//--------------------------------------------------------------------------

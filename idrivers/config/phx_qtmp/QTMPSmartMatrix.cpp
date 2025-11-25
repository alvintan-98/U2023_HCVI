/*************************************************************************\    
* (c) Copyright 2013 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "QTMPSmartMatrix.h" // 1st include to assure can compile standalone.
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"

#include <boost/lexical_cast.hpp>

#include "registers/QTMP.h"

using namespace LTXC;
using Phoenix::QTMPSmartMatrix;

//--------------------------------------------------------------------------
namespace {
}

//--------------------------------------------------------------------------
QTMPSmartMatrix::QTMPSmartMatrix(Core::InstrumentInfo &iInfo, Core::SPI_Bus& spi, Core::JTagPort& jtag, 
								 Core::RegisterBus &rbus, const XDB::RegisterTable &spiRegs):
	InstrumentModule(iInfo, "Matrix"),
    _myFpga(iInfo, getName()),
    _rawBus(spi, rbus, "MatrixBus", 5, true, spiRegs),
	_mtxBus(_rawBus.registerToBusManager())
{ 
	registerFpga(_myFpga);

    _myFpga.setJTagDevice(*new Core::JTagDevice(jtag, getName(), 2, Core::JTagDevice::getControl("XC6S")));

    using namespace PHX_QTMP::SEG1::CPIX;
	_iMtxErr     = rbus.registerStatusItem
		(new Core::HwRegisterStatus(rbus, GPIO, GPIO_GPIO1_RDAT, 0, true, 
									"MtxERR",   Core::HwStatus::Error));
	_iMtxBusyDly = rbus.registerStatusItem
		(new Core::HwRegisterStatus(rbus, GPIO, GPIO_GPIO2_RDAT | GPIO_GPIO3_RDAT, 0, true, 
									"MtxBusyDly",  Core::HwStatus::Busy));
}

QTMPSmartMatrix::~QTMPSmartMatrix()
{
}

void QTMPSmartMatrix::finalizeConstruction()
{
	getInstrInfo().getInstr().getBus().registerRegBus(_mtxBus); // Make available to all.
}

void QTMPSmartMatrix::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
	_rawBus.addTestRegisters(rset, getName()); // All we have is the FPGA_DIAG register provided by the IP module.
}

void QTMPSmartMatrix::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
	_rawBus.addTestHydrants(hset, getName()); // All we have is the SPIBUS_LFSR hydrant provided by the IP module.
}

void QTMPSmartMatrix::initBus(const Cosmos::BitMask &mtxMask)
{
	Cosmos::BitMask mtxHw("0-11"); // QTMP SmartMatrix uses 12 HW resources.
	if (mtxMask.any())
		mtxHw.shift(mtxMask.first());
	_rawBus.setupBusInfo(mtxMask, mtxHw);
}

void QTMPSmartMatrix::createMatrixHwResources()
{
	setRsrcList(_rawBus.getBaseMask()); // Build a RsrcId for our module.
	_rawBus.assignRsrcId(getRsrcId()); // Then assign it back to the Bus.

	Cosmos::BitMask hwStr("0-3");
	Cosmos::BitMask hwStp("4-7");
	Cosmos::BitMask hwTrg("8-11");
	Cosmos::BitMask hwChan1("0,4..11");
	Cosmos::BitMask hwChan2("1,5..11");
	Cosmos::BitMask hwChan3("2,6..11");
	Cosmos::BitMask hwChan4("3,7..11");
	hwStr.shift(_mtxBus.getBaseRsrc());
	hwStp.shift(_mtxBus.getBaseRsrc());
	hwTrg.shift(_mtxBus.getBaseRsrc());
	hwChan1.shift(_mtxBus.getBaseRsrc());
	hwChan2.shift(_mtxBus.getBaseRsrc());
	hwChan3.shift(_mtxBus.getBaseRsrc());
	hwChan4.shift(_mtxBus.getBaseRsrc());

	Core::ResourceManager &rmgr(Core::ResourceManager::Reference());
    rmgr.growResourceGroup("QTMP_MtxHw",  _mtxBus.getBaseMask());
    rmgr.growResourceGroup("QTMP_MtxHw_Start", hwStr);
    rmgr.growResourceGroup("QTMP_MtxHw_Stop",  hwStp);
    rmgr.growResourceGroup("QTMP_MtxHw_Trig",  hwTrg);
    rmgr.growResourceGroup("QTMP_MtxHw_C1",  hwChan1);
    rmgr.growResourceGroup("QTMP_MtxHw_C2",  hwChan2);
    rmgr.growResourceGroup("QTMP_MtxHw_C3",  hwChan3);
    rmgr.growResourceGroup("QTMP_MtxHw_C4",  hwChan4);

	// For System debug support add individual NODE resources for use with PeekPoke tool
	Cosmos::BitMask tMsk;
    for (int idx(0); idx < 12; ++idx) {
        tMsk = 0; tMsk += idx + getBaseRsrc();

        const char* suff[] = { "_A", "_B", "_TRIG"};
		int chanId = (idx & 3);
		int suffId = (idx /  4) % 3;
	   
        std::string chnName = "Slot";
        chnName += boost::lexical_cast<std::string>(getSlotId());
        chnName += ".MtxHw_C";
        chnName += boost::lexical_cast<std::string>(chanId +1);
        chnName += suff[suffId];
        rmgr.createResourceGroup(chnName, tMsk); // First name is the User AdapterBoard channel ID.
    }
}

bool QTMPSmartMatrix::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	if (!_iMtxErr->isSet()) return false; // Exit if no errs to process

	Core::HWContext hwc;
	Core::Register &reg(hwc.getRegister());
	if (reg.isSimMode()) return false;

	using namespace PHX_QTMP::SPIBUS::SMTX; // Set to SmartMatrix register space.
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
bool QTMPSmartMatrix::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Instanciated) {
		Core::Register &reg(hwc.getRegister());
		using namespace PHX_QTMP::SPIBUS::SMTX; // Set to SmartMatrix register space.
		reg.setRegisterBus(_mtxBus);
		reg.write(FPGA_DIAG, 0x3ab8);  // Try to talk to SDU fpga regs.
		unsigned int hwr1 = reg.read(FPGA_REV);
		unsigned int dbg1 = reg.read(FPGA_DIAG);
		reg.write(FPGA_DIAG, 0x743c);
		unsigned int hwr2 = reg.read(FPGA_REV);
		unsigned int dbg2 = reg.read(FPGA_DIAG);
		alive = ((hwr1 == hwr2) &&
				 (dbg1 == 0x3ab8) &&
				 (dbg2 == 0x743c));
		alive |= hwc.isSimMode();
        if (!alive && (str != 0))
            *str<<std::hex<<"("
                <<hwr1<<","<<dbg1<<","
                <<hwr2<<","<<dbg2<<") "<<std::dec;
	}
	if (str) *str << getStateString(alive);
	return alive;
}

void QTMPSmartMatrix::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do no redo other than first time.

	if (isAlive(hwc)) {
		_state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
		Core::Register &reg(hwc.getRegister());
		using namespace PHX_QTMP::SPIBUS::SMTX; // Set to SmartMatrix register space.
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
void QTMPSmartMatrix::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);
}

namespace {
    // SMUX Dma-DSEL table, 2 values per 32-bit entry.
    //   Dly0= 50us, Dly1= 300us. Must be in ascending order.
    //              RELAY  Port-Bb  Aa      Dd  Cc  Alt-Bb  Aa          Xx
    const int dselTbl[] = { 0x00100010, 0x00100010, 0x00100010, 0x00000010, // Node  0 - Chan1_A
                            0x00100010, 0x00100010, 0x00100010, 0x00000010, // Node  1 - Chan2_A
                            0x00100010, 0x00100010, 0x00100010, 0x00000010, // Node  2 - Chan3_A
                            0x00100010, 0x00100010, 0x00100010, 0x00000010, // Node  3 - Chan4_A
                            0x00100010, 0x00100010, 0x00100010, 0x00000010, // Node  4 - Chan1_B
                            0x00100010, 0x00100010, 0x00100010, 0x00000010, // Node  5 - Chan2_B
                            0x00100010, 0x00100010, 0x00100010, 0x00000010, // Node  6 - Chan3_B
                            0x00100010, 0x00100010, 0x00100010, 0x00000010, // Node  7 - Chan4_B
                            0x00100010, 0x00100010, 0x00100010, 0x00000010, // Node  8 - Chan1_TRIG
                            0x00100010, 0x00100010, 0x00100010, 0x00000010, // Node  9 - Chan2_TRIG
                            0x00100010, 0x00100010, 0x00100010, 0x00000010, // Node 10 - Chan3_TRIG
                            0x00100010, 0x00100010, 0x00100010, 0x00000010  // Node 11 - Chan4_TRIG
    };
    const Cosmos::ConstArrayOfInt dselArr(dselTbl, sizeof(dselTbl)/sizeof(int), false);
}

void QTMPSmartMatrix::selfReset(Core::HWContext &hwc)
{
    Core::Register &reg(hwc.getRegister());
    {
        using namespace PHX_QTMP::SEG1::CPIX; // Point to Seg1 bus and assure GPIO settings are correct.
        reg.setRegisterBus(getInstrInfo().getInstr().getRegisterBusByIndex(1)); // Get Seg1 bus.
        reg.write(GPIO, GPIO_GPIO1_WE | GPIO_GPIO2_WE | GPIO_GPIO3_WE); // Force GPIO1-3 (err/dly/busy) to RD mode.
    }
    {
		using namespace PHX_QTMP::SPIBUS::SMTX; // Set to SmartMatrix register space.
        reg.setRegisterBus(_mtxBus); // *** REM DVAL delays must be ascending in order.
        reg.write(DVAL_P, (DVAL_P_FIFO_RESET_WE | DVAL_P_FIFO_RESET | DVAL_P_PTR_WE));
        reg.write(DVAL,   50); // Val 0 = reed relay       open delay =  50us  
        reg.write(DVAL,  300); // Val 1 = reed relay      close delay = 300us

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

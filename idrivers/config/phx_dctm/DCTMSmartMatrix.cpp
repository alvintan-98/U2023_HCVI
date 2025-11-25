/*************************************************************************\    
* (c) Copyright 2013 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "DCTMSmartMatrix.h" // 1st include to assure can compile standalone.
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"

#include <boost/lexical_cast.hpp>

#include "registers/DCTM.h"

using namespace LTXC;
using Phoenix::DCTMSmartMatrix;

//--------------------------------------------------------------------------
namespace {

}

//--------------------------------------------------------------------------
DCTMSmartMatrix::DCTMSmartMatrix(Core::InstrumentInfo &iInfo, Core::SPI_Bus &spi, Core::JTagPort &jtag, 
								 Core::RegisterBus &rbus, const XDB::RegisterTable &mtxRegs):
	InstrumentModule(iInfo, "Matrix"),
    _myFpga(iInfo, getName()),
    _rawBus(spi, rbus, "MatrixBus", 5, true, mtxRegs),
	_mtxBus(_rawBus.registerToBusManager())
{ 
	registerFpga(_myFpga);

    _myFpga.setJTagDevice(*new Core::JTagDevice(jtag, getName(), 1, Core::JTagDevice::getControl("XC6S")));

    using namespace PHX_DCTM::SEG1::CPIX;
	_iMtxErr     = rbus.registerStatusItem
		(new Core::HwRegisterStatus(rbus, GPIO, GPIO_GPIO1_RDAT, 0, true, 
									"MtxERR",   Core::HwStatus::Error));
	_iMtxBusyDly = rbus.registerStatusItem
		(new Core::HwRegisterStatus(rbus, GPIO, GPIO_GPIO2_RDAT | GPIO_GPIO3_RDAT, 0, true, 
									"MtxBusyDly",  Core::HwStatus::Busy));
}

DCTMSmartMatrix::~DCTMSmartMatrix()
{
}

void DCTMSmartMatrix::finalizeConstruction()
{
	getInstrInfo().getInstr().getBus().registerRegBus(_mtxBus); // Make available to all.
}

void DCTMSmartMatrix::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
	_rawBus.addTestRegisters(rset, getName()); // All we have is the FPGA_DIAG register provided by the IP module.
}

void DCTMSmartMatrix::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
	_rawBus.addTestHydrants(hset, getName()); // All we have is the SPIBUS_LFSR hydrant provided by the IP module.
}

void DCTMSmartMatrix::initBus(const Cosmos::BitMask &mtxMask)
{
	Cosmos::BitMask mtxHw("0-43"); // DCTM SmartMatrix requires 44 HW resources.
	if (mtxMask.any())
		mtxHw.shift(mtxMask.first());
	_rawBus.setupBusInfo(mtxMask, mtxHw);
}

void DCTMSmartMatrix::createMatrixHwResources()
{
	setRsrcList(_rawBus.getBaseMask()); // Build a RsrcId for our module.
	_rawBus.assignRsrcId(getRsrcId()); // Then assign it back to the Bus.

	Cosmos::BitMask hwAcM("0-7");
	Cosmos::BitMask hwAcF("8-15");
	Cosmos::BitMask hwDcM("16-23");
	Cosmos::BitMask hwDcF("24-31");
	Cosmos::BitMask hwDcS("32-39");
	Cosmos::BitMask hwDz ("40-43");
	Cosmos::BitMask hwChan1("0,4..43");
	Cosmos::BitMask hwChan2("1,5..43");
	Cosmos::BitMask hwChan3("2,6..43");
	Cosmos::BitMask hwChan4("3,7..43");
	hwAcF.shift(_mtxBus.getBaseRsrc());
	hwDcF.shift(_mtxBus.getBaseRsrc());
	hwDcS.shift(_mtxBus.getBaseRsrc());
	hwAcM.shift(_mtxBus.getBaseRsrc());
	hwDcM.shift(_mtxBus.getBaseRsrc());
	hwDz.shift (_mtxBus.getBaseRsrc());
	hwChan1.shift(_mtxBus.getBaseRsrc());
	hwChan2.shift(_mtxBus.getBaseRsrc());
	hwChan3.shift(_mtxBus.getBaseRsrc());
	hwChan4.shift(_mtxBus.getBaseRsrc());

	Core::ResourceManager &rmgr(Core::ResourceManager::Reference());
    rmgr.growResourceGroup("DCTM_MtxHw",  _mtxBus.getBaseMask());
    rmgr.growResourceGroup("DCTM_MtxHw_AcM", hwAcM);
    rmgr.growResourceGroup("DCTM_MtxHw_AcF", hwAcF);
    rmgr.growResourceGroup("DCTM_MtxHw_DcM", hwDcM);
    rmgr.growResourceGroup("DCTM_MtxHw_DcF", hwDcF);
    rmgr.growResourceGroup("DCTM_MtxHw_DcS", hwDcS);
    rmgr.growResourceGroup("DCTM_MtxHw_Dz",  hwDz );
    rmgr.growResourceGroup("DCTM_MtxHw_C1",  hwChan1);
    rmgr.growResourceGroup("DCTM_MtxHw_C2",  hwChan2);
    rmgr.growResourceGroup("DCTM_MtxHw_C3",  hwChan3);
    rmgr.growResourceGroup("DCTM_MtxHw_C4",  hwChan4);

	// For System debug support add individual NODE resources for use with PeekPoke tool
	Cosmos::BitMask tMsk;
    for (int idx(0); idx < 44; ++idx) {
        tMsk = 0; tMsk += idx + getBaseRsrc();

        const char* suff[] = { "_ACMH", "_ACML", "_ACHF", "_ACLF", 
							   "_DCMH", "_DCML", "_DCHF", "_DCLF", "_DCHS", "_DCLS", 
							   "_DZ" };
		int chanId = (idx & 3);
		int suffId = (idx /  4);
	   
        std::string chnName = "Slot";
        chnName += boost::lexical_cast<std::string>(getSlotId());
        chnName += ".MtxHw_C";
        chnName += boost::lexical_cast<std::string>(chanId +1);
        chnName += suff[suffId];
        rmgr.createResourceGroup(chnName, tMsk);
    }
}

bool DCTMSmartMatrix::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	if (!_iMtxErr->isSet()) return false; // Exit if no errs to process

	Core::HWContext hwc;
	Core::Register &reg(hwc.getRegister());
	if (reg.isSimMode()) return false;

	using namespace PHX_DCTM::SPIBUS::SMTX; // Set to SmartMatrix register space.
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
bool DCTMSmartMatrix::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Instanciated) {
		using namespace PHX_DCTM::SPIBUS::SMTX;
		Core::Register &reg(hwc.getRegister());
		//using namespace xxx xxx xx; // Set to MTX register space.
		reg.setRegisterBus(_mtxBus);
		reg.write(FPGA_DIAG, 0x3ab8);  // Try to talk to SDU fpga regs.
		unsigned int hwr1 = reg.read(FPGA_REV);
		unsigned int dbg1 = reg.read(FPGA_DIAG);
		reg.write(FPGA_DIAG, 0x43cd);
		unsigned int hwr2 = reg.read(FPGA_REV);
		unsigned int dbg2 = reg.read(FPGA_DIAG);
		alive = ((hwr1 == hwr2) &&
				 (dbg1 == 0x3ab8) &&
				 (dbg2 == 0x43cd));
		alive |= hwc.isSimMode();
        if (!alive && (str != 0))
            *str<<std::hex<<"("
                <<hwr1<<","<<dbg1<<","
                <<hwr2<<","<<dbg2<<") "<<std::dec;
	}
	if (str) *str << getStateString(alive);
	return alive;
}

void DCTMSmartMatrix::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do no redo other than first time.

	if (isAlive(hwc)) {
		_state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
		using namespace PHX_DCTM::SPIBUS::SMTX;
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
void DCTMSmartMatrix::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);
}

namespace {
    // SMUX Dma-DSEL table, 2 values per 32-bit entry.
    //   Dly0= 50us, Dly1= 200us, Dly2= 300us, Dly3= 500us. Must be in ascending order.
    //              RELAY  Port-Bb  Aa      Dd  Cc  Alt-Bb  Aa          Xx
    const int dselTbl[] = { 0x00200020, 0x00200020, 0x00200020, 0x00000020, // Node  0 - Chan1_AC-MH
                            0x00200020, 0x00200020, 0x00200020, 0x00000020, // Node  1 - Chan2_AC-MH
                            0x00200020, 0x00200020, 0x00200020, 0x00000020, // Node  2 - Chan3_AC-MH
                            0x00200020, 0x00200020, 0x00200020, 0x00000020, // Node  3 - Chan4_AC-MH
                            0x00200020, 0x00200020, 0x00200020, 0x00000020, // Node  4 - Chan1_AC-ML
                            0x00200020, 0x00200020, 0x00200020, 0x00000020, // Node  5 - Chan2_AC-ML
                            0x00200020, 0x00200020, 0x00200020, 0x00000020, // Node  6 - Chan3_AC-ML
                            0x00200020, 0x00200020, 0x00200020, 0x00000020, // Node  7 - Chan4_AC-ML

                            0x00200020, 0x00200020, 0x00000020, 0x00000000, // Node  8 - Chan1_AC-HF
                            0x00200020, 0x00200020, 0x00000020, 0x00000000, // Node  9 - Chan2_AC-HF
                            0x00200020, 0x00200020, 0x00000020, 0x00000000, // Node 10 - Chan3_AC-HF
                            0x00200020, 0x00200020, 0x00000020, 0x00000000, // Node 11 - Chan4_AC-HF
                            0x00200020, 0x00200020, 0x00000020, 0x00000000, // Node 12 - Chan1_AC-LF
                            0x00200020, 0x00200020, 0x00000020, 0x00000000, // Node 13 - Chan2_AC-LF
                            0x00200020, 0x00200020, 0x00000020, 0x00000000, // Node 14 - Chan3_AC-LF
                            0x00200020, 0x00200020, 0x00000020, 0x00000000, // Node 15 - Chan4_AC-LF
                            
                            0x00310031, 0x00310031, 0x00000031, 0x00000000, // Node 16 - Chan1_DC-MH
                            0x00310031, 0x00310031, 0x00000031, 0x00000000, // Node 17 - Chan2_DC-MH
                            0x00310031, 0x00310031, 0x00000031, 0x00000000, // Node 18 - Chan3_DC-MH
                            0x00310031, 0x00310031, 0x00000031, 0x00000000, // Node 19 - Chan4_DC-MH
                            0x00310031, 0x00310031, 0x00000031, 0x00000000, // Node 20 - Chan1_DC-ML
                            0x00310031, 0x00310031, 0x00000031, 0x00000000, // Node 21 - Chan2_DC-ML
                            0x00310031, 0x00310031, 0x00000031, 0x00000000, // Node 22 - Chan3_DC-ML
                            0x00310031, 0x00310031, 0x00000031, 0x00000000, // Node 23 - Chan4_DC-ML

                            0x00200020, 0x00200020, 0x00000020, 0x00000000, // Node 24 - Chan1_DC-HF
                            0x00200020, 0x00200020, 0x00000020, 0x00000000, // Node 25 - Chan2_DC-HF
                            0x00200020, 0x00200020, 0x00000020, 0x00000000, // Node 26 - Chan3_DC-HF
                            0x00200020, 0x00200020, 0x00000020, 0x00000000, // Node 27 - Chan4_DC-HF
                            0x00200020, 0x00200020, 0x00000020, 0x00000000, // Node 28 - Chan1_DC-LF
                            0x00200020, 0x00200020, 0x00000020, 0x00000000, // Node 29 - Chan2_DC-LF
                            0x00200020, 0x00200020, 0x00000020, 0x00000000, // Node 30 - Chan3_DC-LF
                            0x00200020, 0x00200020, 0x00000020, 0x00000000, // Node 31 - Chan4_DC-LF

                            0x00310031, 0x00310031, 0x00000031, 0x00000000, // Node 32 - Chan1_DC-HS
                            0x00310031, 0x00310031, 0x00000031, 0x00000000, // Node 33 - Chan2_DC-HS
                            0x00310031, 0x00310031, 0x00000031, 0x00000000, // Node 34 - Chan3_DC-HS
                            0x00310031, 0x00310031, 0x00000031, 0x00000000, // Node 35 - Chan4_DC-HS
                            0x00310031, 0x00310031, 0x00000031, 0x00000000, // Node 36 - Chan1_DC-LS
                            0x00310031, 0x00310031, 0x00000031, 0x00000000, // Node 37 - Chan2_DC-LS
                            0x00310031, 0x00310031, 0x00000031, 0x00000000, // Node 38 - Chan3_DC-LS
                            0x00310031, 0x00310031, 0x00000031, 0x00000000, // Node 39 - Chan4_DC-LS

                            0x00310031, 0x00310031, 0x00000000, 0x00000000, // Node 40 - Chan1_DZ
                            0x00310031, 0x00310031, 0x00000000, 0x00000000, // Node 41 - Chan2_DZ
                            0x00310031, 0x00310031, 0x00000000, 0x00000000, // Node 42 - Chan3_DZ
                            0x00310031, 0x00310031, 0x00000000, 0x00000000  // Node 43 - Chan4_DZ
    };
    Cosmos::ConstArrayOfInt dselArr(dselTbl, sizeof(dselTbl)/sizeof(int), false);
}

void DCTMSmartMatrix::selfReset(Core::HWContext &hwc)
{
    Core::Register &reg(hwc.getRegister());
    {
        using namespace PHX_DCTM::SEG1::CPIX; // Point to Seg1 bus and assure GPIO settings are correct.
        reg.setRegisterBus(getInstrInfo().getInstr().getRegisterBusByIndex(1)); // Get Seg1 bus.
        reg.write(GPIO, GPIO_GPIO1_WE | GPIO_GPIO2_WE | GPIO_GPIO3_WE); // Force GPIO1-3 (err/dly/busy) to RD mode.
    }
    {
		using namespace PHX_DCTM::SPIBUS::SMTX; // Set to SmartMatrix register space.
        reg.setRegisterBus(_mtxBus);
        reg.write(DVAL_P, (DVAL_P_FIFO_RESET_WE | DVAL_P_FIFO_RESET | DVAL_P_PTR_WE));
        reg.write(DVAL,   50); // Val 0 = reed relay       open delay =  50us
        reg.write(DVAL,  200); // Val 1 = photoMos switch  open delay = 200us
        reg.write(DVAL,  300); // Val 2 = reed relay      close delay = 300us
        reg.write(DVAL,  500); // Val 3 = photoMos switch close delay = 500us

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

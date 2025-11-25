/*************************************************************************\
* (c) Copyright 2020-2022, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "PciFabricDmdxPcie3.h" // Assure can compile standalone.
#include "config/infrastructures/PhxInfrastruc/databus/CPInModule.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/TesterBusIf.h"
#include <fstream>

using namespace LTXC;
using Phoenix::PciFabricDmdxPcie3;

namespace {
    // Null reference for all to use when needed.
    const Core::InstrumentInfo &_nullIInfo(Core::InstrumentInfo::getNullInfo());
    //-------------------------------------------------------------
    // THCTL physical layout structure for the PEX88096 ports.
    enum {
        IMA_ToCPU_Port= 0,
        IMA_ToLoSlots_Port= 0,
        IMA_ToUpSlots_Port= 4,
        IMA_ToMidSlots_Port= 8,
        UP_ToThctlCPI_Port= 20, // Upper 88096 Port# where THCtl-CPIn is wired
        UP_ToIMA_Port= 0,      // Upper Plx8664 Port# where upstream IMA switch is wired
        LO_ToIMA_Port= 0,      // Lower Plx8664 Port# where upstream IMA switch is wired
        NumImaSimDevices= 29,
        NumSwitchPorts = 96,
        NumSlotSwitchPorts = 8,
        NumInternalSwitchPorts = 3,
        NumImaSlots = 20,  // Allow slots 20-29 for virtual slots.
        ThctlImaSlot = 30
    };
    typedef enum {
        GPIO_CCLK = 0x1,
        GPIO_DOUT = 0x2,
        GPIO_DIN = 0x4,
        GPIO_ACC = 0x10,
        GPIO_CS = 0x8,
        GPIO_NCONFIG = 0x20,
    } GpioSpiCtrls;

    // Table of switch[port#] == instrument slot#
    const Cosmos::BitMask _imaSlotMask("0-19");
    // -1=NA, -2=CPU, -3=THCTL-CPI
	int _loSlots[8] = { 
            -1, -1, 19, 18, 17, 16, 15, 14}; // Lower Switch
	int _upSlots[8] = { 
            13, 12, 11, 10, -1, -3, 0, 1}; // Upper Switch
	int _midSlots[8] = { 
            2, 3, 4, 5, 6, 7, 8, 9}; // Middle Switch

    unsigned int _findIndex(int *tbl, int slot) {
        for(int port(0); port < NumSlotSwitchPorts; ++port)
            if (tbl[port] == slot) return port;
        return NumSlotSwitchPorts;
    }

    enum { 
        PlxCfgEepSize  = 1048576,
        PlxCfgStart = 0,
        PlxCfgSize  = (PlxCfgEepSize-2048),
        PlxIdStart  = PlxCfgSize,
        PlxIdSize   = 256,
        PlxSpareStrt= (PlxIdStart+PlxIdSize),
        PlxSpareSize= (PlxCfgEepSize-PlxSpareStrt)
    };

    // JTag interface control, 15MHz max, 23 bit instruction, no userCode.
    const std::string _typeName("PEX88096");
    const Core::JTagDevice::DevControl _jtag88096(_typeName, 5, 10, 0x7fbfff, 0x7fbfff, 0x3, 0x1);

    const unsigned int GPIO_00_15_OCTL     = 0x180000;
    const unsigned int GPIO_16_31_OCTL     = 0x180004;
    const unsigned int GPIO_00_31_INEN     = 0x180040;
    const unsigned int GPIO_00_31_INP      = 0x180048;
    const unsigned int GPIO_00_31_OUT      = 0x180058;
    const unsigned int DEV_STAT  = 0x0070;
    const unsigned int PORT_LINK_CAP       = 0x0074;
    const unsigned int PORT_LINK_STAT      = 0x0078;
    const unsigned int PORT_RCV_ERROR_CNT  = 0xbf4;
    const unsigned int PEX88096_CFG_OFFSET = 0x800000;
    const unsigned int PbamOffsetPcie = (0x1C << 16);
    const unsigned int PbamSpiRdData = 0x78; // SPI read data register offset in PBAM
    const unsigned int PbamSpiWrData = 0x80; // SPI write data register offset in PBAM
    const unsigned int PbamSpiCsr = 0x84; // SPI CSR register offset in PBAM
    const unsigned int PbamSpiMode = 0x7c; // SPI mode register offset in PBAM
    const unsigned int PbamSpiCsrLE = (0x1 << 24); // SPI Little Endian mode bit in CSR register
    const unsigned int PbamSpiCsrEn = (0x1 << 16); // SPI enable bit in CSR register
    const unsigned int PbamSpiCsrWr = (0x1 << 12); // SPI write bit in CSR register
    const unsigned int PbamSpiCsrCs = (0x1 << 11); // SPI chip select bit in CSR register

    Phoenix::PciFabricDmdxPcie3 *priorIma = NULL;
    std::string stripSpace(const Cosmos::BitMask &bm) {
        std::stringstream bstr;
        bstr<<bm;
        std::string istr(bstr.str());
        std::string ostr;
        for(unsigned int i(0); i < istr.size(); ++i) {
            char c(istr[i]);
            if (!isspace(c)) ostr += c;
        }
        return ostr;
    }
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
Core::PEX88096::PEX88096(Core::PciDevice *pci):
    PlxSwitch(pci)
{
}

Core::PEX88096::~PEX88096()
{
}

const std::string &Core::PEX88096::typeName() const
{
	return _typeName;
}

const Core::JTagDevice::DevControl &Core::PEX88096::getJTagDevControl()
{
	return _jtag88096;
}

//-----------------------------------------------------------------------------
/*
int Core::PEX88096::findConnectedPort(Phoenix::ClaimablePciDevice &pci)
{
	if (!hasDevice()) return -1; // No device, has no connections.

	PortMap::iterator itr(_portMap.find(pci.getSBus()));
	if (itr != _portMap.end()) return itr->second; // Found port.

	if ((pci.getPBus() == getPci().getBus()) &
		(pci.getBarSize(0) == 0) &&	// See if part of our internal topology.
		(pci.getSBus() != 0))
		_portMap[pci.getSBus()] = pci.getSlot(); // Yes, capture system assigned bus#

	return -1;
}
*/
//-----------------------------------------------------------------------------
void Core::PEX88096::setGPIOCtl(Core::HWContext &hwc, Cosmos::ulong64 mask, bool outMode)
{
    Register &reg(hwc.getRegister());
    reg.setRegisterBus(getRegisterBus());
    unsigned int tmpMask(mask & 0xffffffff);
    unsigned long long ctlMask(0x3ll); // Control register mask, each control takes two bits to define
    unsigned long long ctlVal(reg.read(GPIO_16_31_OCTL)); // Get the current setting
    ctlVal <<= 32;
    ctlVal |= reg.read(GPIO_00_15_OCTL);
    for (int portBit(0); portBit < 32; portBit++) {
        if (tmpMask & 0x1) { // We are modifying this control line
            ctlVal &= ~ctlMask; // Clear bits for this GPIO control
            if (outMode)
                ctlVal |= ctlMask; // We want it as output, set to push pull output
        }
        ctlMask <<= 2;
        tmpMask >>= 1;
    }
    reg.write(GPIO_00_15_OCTL, ctlVal & 0xffffffff); // Write the values back to HW
    reg.write(GPIO_16_31_OCTL, (ctlVal >> 32) & 0xffffffff);
}
      
void Core::PEX88096::writeGPIO(Core::HWContext &hwc, Cosmos::ulong64 mask, Cosmos::ulong64 data) 
{
    data &= mask; // Set the bits we care about
    Register &reg(hwc.getRegister());
    reg.setRegisterBus(getRegisterBus());
    unsigned int tmpMask(mask & 0xffffffff);
    if (mask & 0xffffffff) {
        unsigned int gpioOut(reg.read(GPIO_00_31_OUT) & ~tmpMask); // Get existing GPIO value, preserving bits we're not modifying
        gpioOut |= data; // Add in the bits we care about
        reg.write(GPIO_00_31_OUT, gpioOut);
    }
}

Cosmos::ulong64 Core::PEX88096::readGPIO(Core::HWContext &hwc, Cosmos::ulong64 mask) 
{
    Register &reg(hwc.getRegister());
    reg.setRegisterBus(getRegisterBus());
    reg.write(GPIO_00_31_INEN, mask & 0xffffffff); // Make sure the bits we want to read have their  input enabled
    Cosmos::ulong64 whole(0);
    if (mask & 0xffffffffLL)
        whole |= (reg.read(GPIO_00_31_INP) & 0xffffffff);
    return whole & mask;
}

Core::PciDevice::ErrorMask Core::PEX88096::hasError(std::string *msg, PlxSwitch::PortDataTable *eStat, bool clr) const 
{
    if (!&getPci() || _portConfig.empty()) return (PciDevice::ErrorMask)0;

	PortDataTable lclErr;
	if (eStat) eStat->clear();
	else eStat = &lclErr;		// Assure is always valid.
	int accumErr(0);
	PciDevice::BarSpace &bar(getPci().getBarSpace());
	for(PortDataTable::const_iterator itr(_portConfig.begin()); itr != _portConfig.end(); ++itr) {
		unsigned int rval(bar.rd8(PEX88096_CFG_OFFSET + (itr->first * 0x1000) + DEV_STAT+2));
		if (rval) {
			if (clr) bar.wr8(PEX88096_CFG_OFFSET + (itr->first * 0x1000) + DEV_STAT+2,0x0f);
			if (rval & PciDevice::PCIE_FatalErr) rval |= TesterBus::ErrorStatus::FatalErr;
			else if ((rval & PciDevice::PCIE_NonFatalErr) ||
					 (rval & PciDevice::PCIE_NonSupported)) rval |= TesterBus::ErrorStatus::WarnErr;
			else if (rval & PciDevice::PCIE_CorrectableErr) {
			  if (PciDevice::softErrIsWarning())
			    rval |= TesterBus::ErrorStatus::WarnErr;
			  else
			    rval &= ~PciDevice::PCIE_CorrectableErr; // SPR 166299. Don't report correctable errors
			}
			(*eStat)[itr->first] = rval;
			accumErr |= rval;
		}
	}
	PciDevice::ErrorMask eMsk((PciDevice::ErrorMask)accumErr);
	if (accumErr && msg) {
		Cosmos::BitMask  cErr; // Correctable,
		Cosmos::BitMask nfErr; // Non-Fatal,
		Cosmos::BitMask  fErr; // Fatal
		Cosmos::BitMask nsErr; // NonSupported msg type
		for(PortDataTable::const_iterator itr(eStat->begin()); itr != eStat->end(); ++itr) {
			if (itr->second & PciDevice::PCIE_CorrectableErr) cErr += itr->first;
			if (itr->second & PciDevice::PCIE_NonFatalErr)   nfErr += itr->first;
			if (itr->second & PciDevice::PCIE_FatalErr)       fErr += itr->first;
			if (itr->second & PciDevice::PCIE_NonSupported)  nsErr += itr->first;
		}
		std::stringstream detail;
		if (fErr.any())  detail<<" "<<stripSpace(fErr) <<"=Fatal;";
		if (nfErr.any()) detail<<" "<<stripSpace(nfErr)<<"=NonFatal;";
		if (cErr.any())  detail<<" "<<stripSpace(cErr) <<"=Correctable;";
		if (nsErr.any()) detail<<" "<<stripSpace(nsErr)<<"=NonSupport;";
		*msg = detail.str();
	}
	return eMsk;
}
void Core::PEX88096::getActivePorts(PlxSwitch::PortDataTable &act, PlxSwitch::PortSpeeds &pSpd) const
{
	act.clear();
    pSpd.clear();
	if (_portConfig.empty()) return;
	PciDevice::BarSpace &bar(getPci().getBarSpace());
	for(PortDataTable::const_iterator itr(_portConfig.begin()); itr != _portConfig.end(); ++itr) {
		unsigned int rval(bar.rd32(PEX88096_CFG_OFFSET + (itr->first * 0x1000) + PORT_LINK_STAT));
		int width = (rval >> 20) & 0x3f;
		if (width) {
			act[itr->first] = width;
            pSpd[(rval >> 16) & 0xf] += itr->first;
		}
	}
}

//-----------------------------------------------------------------------------
void Core::PEX88096::_determineConfig() // A potential enhancment would be to start with the total number of lanes then subtract each ports actual width until it reaches 0
{
    _portConfig.clear();
    bool simMode(Core::TesterBusIf().isSimMode());
    unsigned int width(0);
    if (getPci().getBarSize(0) == 0)
        return;
    PciDevice::BarSpace *bar = &getPci().getBarSpace();
    for(int i(0); i<NumSwitchPorts; ++i) {
        //Stop uninitialize memory read in simulation mode (purify/valgrind)
        if (simMode)
            bar->wr32((PEX88096_CFG_OFFSET + (i * 0x1000) + PORT_LINK_CAP),0);
        width = (bar->rd32(PEX88096_CFG_OFFSET + (i * 0x1000) + PORT_LINK_CAP) >> 4) & 0x3f;
        if (width && (width != 0x3f))
            _portConfig[i]=width;
    }
}

int Core::PEX88096::getCfgSpaceOffset(PciDevice &pci) const
{
    if (hasDevice()) {
        if (pci.getPciId() == getPci().getPciId()) {
            return PEX88096_CFG_OFFSET;
        }
        if ((pci.getBus()  == getPci().getSBus()) &&
            (pci.getBarSize(0) == 0) &&	// See if part of our internal topology.
            (pci.getSBus() != 0))
            return PEX88096_CFG_OFFSET + pci.getSlot() * 0x1000; // Plx switch defaults to 4K CfgSpace per port.
    }
    return -1;
}

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
PciFabricDmdxPcie3::PciFabricDmdxPcie3():Phoenix::PciFabric(_imaSlotMask),
                                         _imaSwitch(NULL), _loSwitch(NULL),
                                         _midSwitch(NULL), _upSwitch(NULL),
                                         _cpiCodeSpi(_imaSwitch, _mutex),
                                         _plxCfgSpi(_imaSwitch, _mutex),
                                         _cpiLoadPort(_imaSwitch, _cpiCodeSpi),
                                         _imaCfgEep(_nullIInfo, "PexSBR", _plxCfgSpi, PlxCfgEepSize)
{
    getThctlFabric().finalizeConstruction(*this, ThctlImaSlot);
    getThctlFabric().setLoadPort(_cpiLoadPort);
}

unsigned PciFabricDmdxPcie3::getThctlInstrSlot()
{
    return ThctlImaSlot;
}

const std::string &PciFabricDmdxPcie3::getThctlInstrName() 
{
    static const std::string iName("THCTL3");
    return iName;
}

//----------------------------------------------------------------------------------- 
namespace {
    int simFillFabric(struct _PHX_ENUM_PARMS *arr, int size, int index, int imaId) {
        using namespace Phoenix;
        if (!arr || (index+NumImaSimDevices >= size)) return index;
        struct _PHX_ENUM_PARMS *parms(&arr[index]);

        int bus = (imaId*NumImaSimDevices)+6+imaId;
        //** IMA Switch = 4 entries. **************************************
        ClaimablePciDevice::fillParms(parms, ClaimablePciDevice::Ima2Switch, bus*32, true);
        parms->sbus = bus+1;
        parms++;

        ClaimablePciDevice::fillParms(parms, ClaimablePciDevice::Slot2Switch, IMA_ToLoSlots_Port);
        parms->bus  = bus+1;
        parms->sbus = bus+2;
        parms++;

        ClaimablePciDevice::fillParms(parms, ClaimablePciDevice::Slot2Switch, IMA_ToMidSlots_Port);
        parms->bus  = bus+1;
        parms->sbus = bus+10;
        parms++;

        ClaimablePciDevice::fillParms(parms, ClaimablePciDevice::Slot2Switch, IMA_ToUpSlots_Port);
        parms->bus  = bus+1;
        parms->sbus = bus+20;
        parms++;

        //** Low Switch = 7 (1+6) entries. ****************************** (upstream on stations 0 and 1)
        ClaimablePciDevice::fillParms(parms, ClaimablePciDevice::Slot2Switch, (bus+2)*32, true);
        parms->sbus = bus+3;
        parms->pbus = bus+1;
        parms++;
        for(int port=0; port < 6; port++) {
            ClaimablePciDevice::fillParms(parms, ClaimablePciDevice::Slot2Switch, (port+2));
            parms->bus  = bus+3;
            parms->sbus = bus+9-port;
            parms->slot*=4; // Broadcom switch sets port number to first lane number of station
            parms++;
        }

        //** Middle Switch = 9 (1+8) entries. ******************************
        ClaimablePciDevice::fillParms(parms, ClaimablePciDevice::Slot2Switch, (bus+10)*32, true);
        parms->sbus = bus+11;
        parms->pbus = bus+1;
        parms++;
        for(int port=0; port < 8; ++port) {
            ClaimablePciDevice::fillParms(parms, ClaimablePciDevice::Slot2Switch, port);
            parms->bus  = bus+11;
            parms->sbus = bus+19-port;
            parms->slot*=4;
            parms++;
        }

        //** High Switch = 9 (1+8) entries. ******************************
        ClaimablePciDevice::fillParms(parms, ClaimablePciDevice::Slot2Switch, (bus+20)*32, true);
        parms->sbus = bus+21;
        parms->pbus = bus+1;
        parms++;
        for(int port=0; port < 8; ++port) {
            ClaimablePciDevice::fillParms(parms, ClaimablePciDevice::Slot2Switch, port);
            parms->bus  = bus+21;
            parms->sbus = bus+29-port;
            parms->slot*=4;
            parms++;
        }
        return index+= NumImaSimDevices;
    }

    int simFillCPI(struct _PHX_ENUM_PARMS *arr, int size, int index, int imaSlot, int imaId, const Core::InstrumentId *id) {
        using namespace Phoenix;
        bool isImaSlot(_imaSlotMask[imaSlot]);
        if (imaSlot == ThctlImaSlot) isImaSlot = true;
        if (!arr || !isImaSlot || (index >= size)) return index;

        struct _PHX_ENUM_PARMS *parms(&arr[index]);
        int devId(0);
        if (id) 
            if (!id->serialNum().empty()) // Pull CPI Id code out of SerialNumber in sim mode. 
                devId = strtol(id->serialNum().c_str(), 0, 0);

        ClaimablePciDevice::fillParms(parms, ClaimablePciDevice::CPInDevice, 0, true, devId);
        int bus = (imaId*NumImaSimDevices)+6+imaId;	// Compute starting bus#.
        if (_imaSlotMask[imaSlot]) {
            int idx(0);
            if ((idx = _findIndex(_upSlots, imaSlot)) < NumSlotSwitchPorts && idx >= 0)
                // Found on upslot. Downstream bus'es start at bus+17
                bus = bus+(29-idx);
            else if ((idx = _findIndex(_midSlots, imaSlot)) < NumSlotSwitchPorts && idx >= 0)
                // Found on midslot. Downstream bus'es start at bus+15
                bus = bus+(19-idx);
            else if ((idx = _findIndex(_loSlots, imaSlot)) < NumSlotSwitchPorts && idx >= 0)
                // Found on loslot. Downstream bus'es start at bus+22
                bus = bus+(11-idx);
        }
        else
            bus = bus+24; // THCTL CPIn
        parms->bus = bus;
        parms->instrClaimed = imaSlot;
        return index+1;
    }
}

//----------------------------------------------------------------------------------- 
void PciFabricDmdxPcie3::stuffSimSystemInfo(const Phoenix::CpiDevTree::SimIDTable &simTbl, const Cosmos::BitMask& imaMap)
{
    CpiDevTree &dTree(CpiDevTree::Reference());
    if (dTree.hasDriver()) return; // Cannot reload table if on HW.

    PHX_ENUM_LIST simPci {}; // Build sim list of Phx handled Pci devices.
    simPci.numInst = simTbl.size() + (NumImaSimDevices * imaMap.numBits()); // Num Entries includes fabric devices.
    simPci.instList = new PHX_ENUM_PARMS[simPci.numInst] {};

	unsigned int used(0), imaCnt(0); // Fill in the Kernel data.
    for(auto imaItr(imaMap.begin()); !imaItr.atEnd(); ++imaItr, ++imaCnt) {
        used = simFillFabric(simPci.instList, simPci.numInst, used, imaCnt);
        for(int islot(0); islot < IMA_BucketSlotSize; ++islot) {
            auto itr(simTbl.find(islot+(*imaItr * IMA_BucketSlotSize)));
            if (itr != simTbl.end())
                used = simFillCPI(simPci.instList, simPci.numInst, used, islot, imaCnt, itr->second);
        }
    }
    if (used > simPci.numInst) { // This is a SW build error if it occurs.
        delete [] simPci.instList;
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "PhxConfiguratorPcie3 simTable pointer over-run encountered.", "");
    }
    simPci.numInst = used; // Shrink to used size.
    dTree.stuffSimPciInfo(simPci, CpiDevTree::SysMap); // Stuff the map for simulation.
    delete [] simPci.instList; // Done with pci info.
}

//----------------------------------------------------------------------------------- 
//----------------------------------------------------------------------
// Claims the Hard-IP Switch and Bridge devices on the THCTL.
Phoenix::PciFabric::ClaimType PciFabricDmdxPcie3::claimFabric(ClaimablePciDevice &dev)
{
      if (dev.isClaimed()) return Claimed; // Already claimed, move to next.

      if (!_imaSwitch.hasDevice() && dev.getType() == ClaimablePciDevice::Ima2Switch) {
          // Claim this IMA switch as ours.
          _imaSwitch.updateDevice(*dev.claim());
          if (priorIma) { // On the newer GEN3 and GEN4 THCTL, the second IMA does not link off the first IMA
              priorIma -> _linkedIma = this; // Once we disacover the second one, then link to the prior one
              priorIma = NULL;
          }
          else
              priorIma = this;
          return Claimed;
      }

      int port(_imaSwitch.findConnectedPort(dev));
      if (port < 0) { // Not an Ima switch connection.
              // Not part of our fabric.
              if (dev.getType() == ClaimablePciDevice::Ima2Switch) return FreeImaSwitch;
              return NotClaimed;
	}
	if ((port == IMA_ToLoSlots_Port) && !_loSwitch.hasDevice() &&
		(dev.getType() == ClaimablePciDevice::Slot2Switch)) { // Lower switch.
		_loSwitch.updateDevice(*dev.claim());
		return Claimed;
	}
	if ((port == IMA_ToMidSlots_Port) && !_midSwitch.hasDevice() &&
		(dev.getType() == ClaimablePciDevice::Slot2Switch)) { // Lower switch.
		_midSwitch.updateDevice(*dev.claim());
		return Claimed;
	}
	if ((port == IMA_ToUpSlots_Port) && !_upSwitch.hasDevice() &&
		(dev.getType() == ClaimablePciDevice::Slot2Switch)) { // Upper switch.
		_upSwitch.updateDevice(*dev.claim());
		return Claimed;
	}
        // WE must be picking up another bridge device for slot expansion, pass it on.
        if (dev.getType() == ClaimablePciDevice::Ima2Switch) return FreeImaSwitch;
        return NotClaimed; // Not a usable fabric device.
}

//----------------------------------------------------------------------
// Verify the fabric 
bool PciFabricDmdxPcie3::validFabric()
{
    if (_fabricState == Phoenix::PciFabric::Init) {
        bool err(!_imaSwitch.hasDevice());
        if (err) _fabricState = ErrorInFabric;
        else     _fabricState = ValidFabric;
    }
    return _fabricState >= ValidFabric;
}

bool PciFabricDmdxPcie3::displayFabricError(std::ostream &ostr, bool finalState)
{
	if (finalState) {
		if (isValid()) return false; // No error if valid.
		ostr<<"** Phoenix::PciConfigurator Fabric error, "
			<<"IMA"<<imaId()
			<<" "<<_fStateName()
			<<std::endl;
		return true;
	}

	// No error if toplevel switch not present
	if (!_imaSwitch.hasDevice()) return false;
	std::stringstream detail;
	detail<<"IMA"<<imaId()<<" ";
	int err(false);
	if (!_upSwitch.hasDevice())  { detail<<"Upper"; err = true; }
	if (!_midSwitch.hasDevice())  { detail<<(err?"/":"")<<" Middle"; err = true; }
	if (!_loSwitch.hasDevice())  { detail<<(err?"/":"")<<" Lower"; err = true; }
	if (err) detail<<"-Switch";

	detail<<std::hex;
	ostr<<"** Phoenix::PciConfigurator Fabric error, "<<detail.str()<<std::endl;

	if (_imaSwitch.hasDevice()) ostr<<"Ima= "<<_imaSwitch.getPci()<<std::endl;
	if (_upSwitch.hasDevice())  ostr<<"Upp= "<<_upSwitch.getPci()<<std::endl;
	if (_midSwitch.hasDevice())  ostr<<"Mid= "<<_midSwitch.getPci()<<std::endl;
	if (_loSwitch.hasDevice())  ostr<<"Low= "<<_loSwitch.getPci()<<std::endl;
	return true;
}

//----------------------------------------------------------------------
// Claims the seperate Instrument devices based on SlotSwitch port referenced.
bool PciFabricDmdxPcie3::claimDevice(ClaimablePciDevice &dev)
{
	if (dev.isClaimed()) return true; // Device is claimed, nothing to do.

	// First let our switches see if they can claim the device.
	int slot(-1);
	int detected(false);
	int port(_loSwitch.findConnectedPort(dev));
	if (port >= 0) {
		detected = true;
		if (port/4 < 8) slot = _loSlots[port/4];
	}
	else {
		port = _upSwitch.findConnectedPort(dev);
                if (port >= 0) {
                    detected = true;
                    if ((port == UP_ToThctlCPI_Port) && 
                        (dev.getType() == ClaimablePciDevice::CPInDevice)) { // Thctl CPIn device.
                        if (getThctlFabric().claimDevice(dev, true)) return true;
                    }
                    if (port/4 < 8) slot = _upSlots[port/4];
                }
		else {
                    port = _midSwitch.findConnectedPort(dev);
                    if (port >= 0) {
                        detected = true;
			if (port/4 < 8) slot = _midSlots[port/4];
                    }
		}
	}
	if ((slot >= 0) && (slot < NumImaSlots) &&
            getSlotFabric(slot).claimDevice(dev, true)) {
            return true;
        }
	if (detected) { // We have a claim error if we got here.
		std::stringstream detail;
		detail<<"IMA"<<imaId()<<" device not claimed on "
			  <<((_loSwitch.findConnectedPort(dev)>=0)?"Lower":"Upper")
			  <<" Switch Port["<<port<<"]";
		if (slot >= 0) detail<<"/Slot["<<slot<<"]";
		detail<<" device: "<<dev;
		//COSMOS_THROW(Cosmos::RuntimeError,"Phoenix::PciConfigurator Fabric error",detail.str());
		std::cout<<"** Phoenix::PciConfigurator Fabric error, "<<detail.str()<<std::endl;
	}

	// Not a direct connection, let our linkedIma try if it can.
	if ((_linkedIma) && _linkedIma->claimDevice(dev))
		return true;

	// Finally let each of the detected slots try.
	for(int i(0); i<NumImaSlots; ++i)
		if (getSlotFabric(i).hasClaims() && 
			getSlotFabric(i).claimDevice(dev, false))
			return true;

	return false; // Device not claimed.
}

//-----------------------------------------------------------------------------
// Register the PciFabric to the THCTL instrument it is part of.
//  This properly establishes the parent Instrument for the PciFabric.
//  It sets up the SlotLoadPorts for the other IMA module instruments.
//  It also provides the system access for the Fabric contents:
//    . The PlxRegister Buss's
//    . The various eeproms.
//    . The Plx device JTag interface.
bool PciFabricDmdxPcie3::registerToParent(Core::Instrument *thctl)
{
    if (!thctl) {
        _fabricState = ErrorNoThctl;
        return true;
    }

    CPInModule *cpinMod(dynamic_cast<CPInModule*>(&thctl->getBus()));
    if (!cpinMod) {
        std::stringstream detail;
        detail<<"IMA"<<imaId()<<" THCtl-CPIn not found for registration";
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "Phoenix::PciConfigurator Fabric error", detail.str());
    }
    const Core::InstrumentInfo &iInfo(thctl->getInstrInfo());
    updateInstrInfo(iInfo);       // First update our parent.
    thctl->registerModule(*this); // Then register to our parent instrument.
    if (!_imaEvents) 			// The THCTL must establish the IMA fabric on registration.
        COSMOS_THROW(Cosmos::RuntimeError, 
                     "Phoenix::PciFabricDmdx Thctl registration error", "ImaEventFabric not found");

    _imaSwitch.getPci().updateInstrInfo(iInfo, "PlxIma");
    if (_loSwitch.hasDevice()) _loSwitch.getPci().updateInstrInfo(iInfo, "PlxLo");
    if (_midSwitch.hasDevice()) _midSwitch.getPci().updateInstrInfo(iInfo, "PlxMid");
    if (_upSwitch.hasDevice()) _upSwitch.getPci().updateInstrInfo(iInfo, "PlxUp");
    _imaCfgEep.updateInstrInfo(iInfo);

    // Then setup Slot SPI and LoadPort tables.
    _slotSpiPort = &cpinMod->allocateSpiPort(1); // Spi port1 is used for the SlotSpi interface.
    Core::RegisterBus &thcReg(thctl->getRegisterBusByName("Seg2")); // THC Fpga is on segBus2.
    for(auto sItr(_imaSlotMask.begin()); !sItr.atEnd(); ++sItr) {
        ThcSlotLoadPort *ldPort(new ThcSlotLoadPort(iInfo, *sItr, thcReg));
        ldPort -> setSpiShadow(*_slotSpiPort);
        setLoadPort(*sItr, ldPort);
    }

    // Create and register the registerBus's for the PLX devices.
    cpinMod->registerRegBus(_imaSwitch.getRegisterBus());

    //Fill in the JTag device chain objects of the PlxFabric. Enable if/when we figure out why the PEX88096 doesn't seem to work
//    Core::JTagPort &jtag(cpinMod->getJTagPort("JTag2_1"));
//    new Core::JTagDevice(jtag, "IMA",   2, Core::PEX88096::getJTagDevControl());

    // Create/register the eeprom sections the Instrument.
    thctl->registerEeprom(*new Core::EepromSection(_imaCfgEep, "PlxImaConfig", PlxCfgStart, PlxCfgSize));
    thctl->registerEeprom(*new Core::EepromSection(_imaCfgEep, "PlxImaId",     PlxIdStart,  PlxIdSize));   
    thctl->registerEeprom(*new Core::EepromSection(_imaCfgEep, "PlxIma-Spare", PlxSpareStrt,PlxSpareSize));

    _fabricState = ValidThctl;		// registration complete, the Thctl is valid.
    return false;
}

//-----------------------------------------------------------------------------
namespace {
    unsigned int _extractSwitchErr(Core::PEX88096::PortDataTable &portErrs, int port, 
                                   std::string &estr, Core::PEX88096 &sdev) {
        Core::PEX88096::PortDataTable::iterator itr(portErrs.find(port));
        if (itr == portErrs.end()) return 0;
        unsigned int err = itr->second;
        if (!err) return 0;
        itr->second = 0;		// Clear out err since we are handling it.
        sdev.getPci().getConfigSpace().createMsg(estr, (Core::PciDevice::ErrorMask)err, true);
        return err;
    }

    void readPEX88096RcvrErrs(Core::Register &reg, unsigned char *eCnt) {
        for (int port(0);port < NumSwitchPorts; port++) { // Configured for 4 lane ports per station (except upstream which is 8 lanes)
            if (port == IMA_ToCPU_Port + 1) { // Upstream x8 port only reports on its lower port.
                eCnt[port] = 0;
                continue;
            }
            int station(port/4);
            unsigned int stationAddr(PORT_RCV_ERROR_CNT+(station*0x10000)); // These are station level registers
            reg.write(stationAddr, (port%4)*4); // Select the port within the station
            eCnt[port] = reg.read(stationAddr) & 0xff;
            reg.write(stationAddr, 0x80000000 | (port%4)*4); // Clear the error counter
        }

    }
    void addRcvrErrMsg(std::ostream &msg, unsigned char *eCnt, int port) {
        unsigned int eval(eCnt[port]);
        if (eval == 0) return;
        msg<<",RcvrECnt="<<eval;
    }
}

bool PciFabricDmdxPcie3::checkAndClearStatus(Core::TesterBus::ErrorStatus &eStat)
{
    // Check all the PCI devices in the fabric for errors, including the slots.
    Core::PEX88096::PortDataTable switchErrs;
    std::string estr;
    bool err(false);
    int stat(0);
    unsigned char rcvrECnt[NumSwitchPorts];
    Core::HWContext hwc;
    Core::Register &reg(hwc.getRegister());
    { // Check the IMA switch.
        _imaSwitch.hasError(0,&switchErrs,true);
        if (switchErrs.empty()) memset(rcvrECnt,0,sizeof(rcvrECnt));
        else {
            reg.setRegisterBus(_imaSwitch.getRegisterBus());
            readPEX88096RcvrErrs(reg, rcvrECnt);
        }
        // Check the CPU upstream port.
        if ((stat = _extractSwitchErr(switchErrs, IMA_ToCPU_Port, estr, _imaSwitch)) != 0) {
            std::stringstream msg; msg<<"THCTL:IMA["<<IMA_ToCPU_Port<<"]:CPU-PciErrs="<<estr; 
            addRcvrErrMsg(msg,rcvrECnt,IMA_ToCPU_Port);
            eStat.insertError(getSlotId(), stat, msg.str()); estr =""; err = true; }

        // Grab any remaining unknown port errors.
        for(Core::PEX88096::PortDataTable::iterator itr(switchErrs.begin()), eitr(switchErrs.end()); itr != eitr; ++itr) 
            if (itr->second != 0) {
                _imaSwitch.getPci().getConfigSpace().createMsg(estr, (Core::PciDevice::ErrorMask)itr->second, true);
                std::stringstream msg; msg<<"THCTL:IMA["<<itr->first<<"]:UNKNOWN-PciErrs="<<estr; 
                addRcvrErrMsg(msg,rcvrECnt,itr->first);
                eStat.insertError(getSlotId(), itr->second, msg.str()); estr =""; err = true; 
            }
    }
    return err;
}

void PciFabricDmdxPcie3::displayConfig(std::ostream &str, Core::ConfigDisplay::Flags flgs, 
							  const std::string &offs) const
{
    int mFlgs = flgs;
    int claimedSlots(0), validSlots(0);
    for(auto sItr(_imaSlotMask.begin()); !sItr.atEnd(); ++sItr) {
        if (getSlotFabric(*sItr).hasClaims()) ++claimedSlots;
        if (getSlotFabric(*sItr).isValid()) ++validSlots;
    }

    if ((mFlgs & Core::ConfigDisplay::Config) ||
        (mFlgs & Core::ConfigDisplay::Extra)) {
        str<<offs<<getName()<<":IMA"<<imaId()<<" "<<_fStateName()
           <<", ValidSlots="<<validSlots;
        if (claimedSlots != validSlots) str<<", ClaimedSlots="<<claimedSlots;

        str <<", Kernel="<<getVRev()<<std::endl;
    }
    std::string noffs(offs); noffs+="  ";
    if (mFlgs & Core::ConfigDisplay::Extra) {
        bool doRaw (mFlgs & Core::ConfigDisplay::Raw);
        _imaSwitch.displayConfig(str, doRaw, noffs);
        getThctlFabric().displayConfig(str, doRaw, noffs);
        for(auto sItr(_imaSlotMask.begin()); !sItr.atEnd(); ++sItr)
            if (getSlotFabric(*sItr).hasClaims()) 
                getSlotFabric(*sItr).displayConfig(str, doRaw, noffs);
    }
    else if (mFlgs & Core::ConfigDisplay::Errors) {
        std::string estr;
        if (_imaSwitch.hasError(&estr, 0, false)) { str<<noffs<<_imaSwitch<<", Errs:"<<estr<<std::endl; estr=""; }
        if (getThctlFabric().hasError(&estr, false)) { str<<noffs<<getThctlFabric()<<", Errs:"<<estr<<std::endl; estr=""; }
        if (claimedSlots>0)
            for(auto sItr(_imaSlotMask.begin()); !sItr.atEnd(); ++sItr)
                if (getSlotFabric(*sItr).hasError(&estr)) { 
                    str<<noffs<<getSlotFabric(*sItr)<<", Errs:"<<estr<<std::endl; 
                    estr=""; 
                }
    }
}

//---------------------------------------------------------------------------
Phoenix::PciFabric::ConfigSpaceAccess PciFabricDmdxPcie3::locateConfigSpace(ClaimablePciDevice &dev)
{
    if (dev.isCPI()) 
        return ConfigSpaceAccess(dev.getInstrInfo().getInstr().getBus().findRegisterBus("CpiCfgBus"));
    else { // Switch ports are port level registers, since we are x4 on slot ports, offset is 0x4000
        if (dev.getBarSize(0) != 0) { // Switch Upstream port, handle offset here.
            if      (dev.getPciId() == _imaSwitch.getPci().getPciId()) 
                return ConfigSpaceAccess(&_imaSwitch.getRegisterBus(), PEX88096_CFG_OFFSET + (IMA_ToCPU_Port*0x4000),PEX88096_CFG_OFFSET + (IMA_ToCPU_Port*0x4000)+0xe00);
        }
        else {
            int cfgOffs(-1);
            if ((cfgOffs = _imaSwitch.getCfgSpaceOffset(dev)) >= 0)
                return ConfigSpaceAccess(&_imaSwitch.getRegisterBus(), cfgOffs, cfgOffs+0xe00);
            else if (dev.getPciId() == _upSwitch.getPci().getPciId()) 
                return ConfigSpaceAccess(&_imaSwitch.getRegisterBus(),  PEX88096_CFG_OFFSET + (226*0x4000),  PEX88096_CFG_OFFSET + (226*0x1000)+0xe00);
            else if (dev.getPciId() == _midSwitch.getPci().getPciId()) 
                return ConfigSpaceAccess(&_imaSwitch.getRegisterBus(),  PEX88096_CFG_OFFSET + (225*0x4000),  PEX88096_CFG_OFFSET + (225*0x1000)+0xe00);
            else if (dev.getPciId() == _loSwitch.getPci().getPciId()) 
                return ConfigSpaceAccess(&_imaSwitch.getRegisterBus(),  PEX88096_CFG_OFFSET + (224*0x4000),  PEX88096_CFG_OFFSET + (224*0x1000)+0xe00);
        }
    }
    return ConfigSpaceAccess();
}

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
PciFabricDmdxPcie3::GpioLoadPort::GpioLoadPort(Core::PEX88096 &plx, Core::SPI_Bus &spiBus):
  _p88096(plx), _spiBus(spiBus)
{
}

PciFabricDmdxPcie3::GpioLoadPort::~GpioLoadPort()
{
}

void PciFabricDmdxPcie3::GpioLoadPort::triggerLoad(Core::HWContext &hwc)
{
    if (!_p88096.hasDevice()) 
        return;				 // No PLX switch device, no bus / loadport to configure.

    _p88096.writeGPIO(hwc, GPIO_NCONFIG, GPIO_NCONFIG);  // Set Cfg (inactive)
    _p88096.setGPIOCtl(hwc, GPIO_NCONFIG, true); // Enable output drive on GPIO 5 (CPI config)
    _p88096.writeGPIO(hwc, GPIO_NCONFIG, 0x00ll);  // Set Cfg low (Active)
    Cosmos::MicroSecDelay::wait(20);      // 20us config pulse.
    _p88096.writeGPIO(hwc, GPIO_NCONFIG, GPIO_NCONFIG);  // Set Cfg (inactive)
    _p88096.setGPIOCtl(hwc, GPIO_NCONFIG, false); // Disable output
}

//-----------------------------------------------------------------------------
// This implementation is for the SPI controller in the PLX switch.
// There is no definition in the documents we have, byt reverse engineering,
// It appears that there are three registers, CSR, data in and data out
PciFabricDmdxPcie3::P88096_Spi::P88096_Spi(Core::PEX88096 &par, Cosmos::Mutex &mutex):
    SPI_Bus("PlxCodeSpi"), _p88096(par), _mutex(mutex)
{
}

PciFabricDmdxPcie3::P88096_Spi::~P88096_Spi()
{
}

bool PciFabricDmdxPcie3::P88096_Spi::hasError(Core::HWContext &hwc, std::string *str)
{
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_p88096.getRegisterBus());
    waitForSpi(reg);
    if (reg.read(PbamOffsetPcie + PbamSpiCsr) & PbamSpiCsrEn) {
        if (str)
            *str = "SPI["+name()+"] state machine busy";
        return true;
        }
    return false;
}

void PciFabricDmdxPcie3::P88096_Spi::init (Core::HWContext &hwc, int mhz, Core::SPI_Bus::SpiMode mode)
{
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_p88096.getRegisterBus());
    reg.write(PbamOffsetPcie + PbamSpiMode, 0); // Serial mode.
}

void PciFabricDmdxPcie3::P88096_Spi::disable(Core::HWContext &hwc)
{
}

void PciFabricDmdxPcie3::P88096_Spi::waitForSpi(Core::Register &reg)
{
    int timeo(3);
    unsigned int wip;
    do {
        wip = reg.read(PbamOffsetPcie + PbamSpiCsr) & PbamSpiCsrEn; // check if SPI controller busy
        if (wip) {
            Cosmos::MicroSecDelay::wait(1000);
            timeo--;
        }
    } while (timeo && wip);
}

void PciFabricDmdxPcie3::P88096_Spi::write(Core::HWContext &hwc, const unsigned char data[], int sz, bool maintainCs)
{
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_p88096.getRegisterBus());
    bool last(false);
    for(int idx(0); idx < sz; ) {
        int wz = sz - idx;
        union {
            unsigned int  whole;
            unsigned char byte[4];
        } wdata;
        wdata.whole = 0;
        if (wz > 4)
            wz  = 4;			// Limit to 4 bytes at a time.
        else
            last = true;                  // Deassert chip select at end of transaction
        for(int i(0); i < wz; ++i, ++idx) // Bytes shifted out starting with MSB
            wdata.byte[i] = data[idx];

        reg.write(PbamOffsetPcie + PbamSpiWrData, wdata.whole);
        reg.write(PbamOffsetPcie + PbamSpiCsr, PbamSpiCsrEn | PbamSpiCsrWr | PbamSpiCsrLE
                  | (!last ? 0 : (maintainCs ? 0 : PbamSpiCsrCs)) | (wz*8));
        waitForSpi(reg);
    }
}

void PciFabricDmdxPcie3::P88096_Spi::read (Core::HWContext &hwc, unsigned char data[], int sz, bool maintainCs) 
{
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_p88096.getRegisterBus());
    bool last(false);
    for(int idx(0); idx < sz; ) {
        int rz = sz - idx;
        union {
            unsigned int  whole;
            unsigned char byte[4];
        } rdata;
        if (rz > 4)
            rz  = 4;			// Limit to 4 bytes at a time.
        else
            last = true;                  // Deassert chip select at end of transaction
        rdata.whole = 0;
        reg.write(PbamOffsetPcie + PbamSpiCsr, PbamSpiCsrEn | PbamSpiCsrLE
                  | (!last ? 0 : (maintainCs ? 0 : PbamSpiCsrCs)) | (rz*8));
        waitForSpi(reg);
        rdata.whole = reg.read(PbamOffsetPcie + PbamSpiRdData);
        for(int i(0); i < rz; ++i, ++idx)
            data[idx] = rdata.byte[i];
    }
}

//-----------------------------------------------------------------------------
// SPI port based on switch GPIO pins to control the CPI code flash
PciFabricDmdxPcie3::P88096_GpioSpi::P88096_GpioSpi(Core::PEX88096 &par, Cosmos::Mutex &mutex):
    SPI_Bus("PlxCodeSpi"), _p88096(par), _mutex(mutex)
{
}

PciFabricDmdxPcie3::P88096_GpioSpi::~P88096_GpioSpi()
{
}

bool PciFabricDmdxPcie3::P88096_GpioSpi::hasError(Core::HWContext&, std::string*)
{
    return false;
}

void PciFabricDmdxPcie3::P88096_GpioSpi::init (Core::HWContext &hwc, int, Core::SPI_Bus::SpiMode)
{
    _p88096.writeGPIO(hwc, GPIO_ACC | GPIO_CCLK | GPIO_CS, GPIO_ACC | GPIO_CS);  // SPI control off, CS off.
    _p88096.setGPIOCtl(hwc, GPIO_DIN, false); // Disable drive for DIN.
    _p88096.setGPIOCtl(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, true); // Enable drive for MUX, DOUT, CLK, CS.
    _p88096.writeGPIO(hwc, GPIO_ACC | GPIO_CCLK | GPIO_CS, GPIO_CS); // Switch to GPIO Spi control, Clk 0, CS off.
}

void PciFabricDmdxPcie3::P88096_GpioSpi::disable(Core::HWContext &hwc)
{
    _p88096.writeGPIO(hwc, GPIO_ACC | GPIO_CCLK | GPIO_CS, GPIO_CS);  // Clock 0, CS Off.
    _p88096.writeGPIO(hwc, GPIO_ACC | GPIO_CCLK | GPIO_CS, GPIO_ACC  | GPIO_CS);  // SPI control off, CS off.
    _p88096.readGPIO(hwc, 0ll);
    _p88096.setGPIOCtl(hwc, GPIO_DIN | GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, false); // Disable all output drive.
    _p88096.readGPIO(hwc, 0ll);
}

void PciFabricDmdxPcie3::P88096_GpioSpi::write(Core::HWContext &hwc, const unsigned char data[], int size, bool maintainCs)
{
    _p88096.writeGPIO(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, 0x00ll);  // Clock 0, CS on (0), DOUT 0, Spi control on.
    for(int i(0); i < size; ++i) {
        for(int j(8), val(data[i]); --j >= 0; val <<= 1) {
            int dval(0);
            if (val & 0x80) // MSB first
                dval = GPIO_DOUT; // set DOUT bit
            _p88096.writeGPIO(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, dval | 0x00ll);  // Clock 0,  Write bit, CS on.
            _p88096.writeGPIO(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, dval | GPIO_CCLK);  // Clock 1,  Write bit, CS on.

        }
    }
    if (!maintainCs) 
        _p88096.writeGPIO(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, GPIO_CS);  // Clock 0, CS off.

}

void PciFabricDmdxPcie3::P88096_GpioSpi::read (Core::HWContext &hwc, unsigned char data[], int size, bool maintainCs) 
{
    _p88096.writeGPIO(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, GPIO_CCLK);  // Clock 1, CS on.
    for(int i(0); i < size; ++i) {
        unsigned char val(0);
        for(int j(8); --j >= 0; ) {
            _p88096.writeGPIO(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, GPIO_CCLK);  // Clock 1, CS on.
            _p88096.writeGPIO(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, 0x00ll);  // Clock 0,  CS on, Data outputs on falling edge.
            _p88096.writeGPIO(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, 0x00ll);  // Dummy delay for read.

            val <<= 1; // MSB first
            int rv(_p88096.readGPIO(hwc, GPIO_DIN));  // read data
            val |= ((rv & GPIO_DIN) != 0) ? 1 : 0;

        }
        data[i] = val;
    }
    if (!maintainCs) 
        _p88096.writeGPIO(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, GPIO_CS);  // Clock 0, disable Cs.
}

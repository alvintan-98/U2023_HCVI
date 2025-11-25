/*************************************************************************\    
* (c) Copyright 2002-2012 Ltx-Credence Inc, unpublished work.             *    
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "JTagLoader.h" // 1st include to assure can compile standalone.
#include "cap/worker/capconnect/BusyTracker.h"
#include "instrument_generic/generic/InstrumentModule.h"
#include "instrument_generic/jtag/JTagDevChain.h"
#include "instrument_generic/jtag/JTagMaster.h"
#include "instrument_generic/jtag/JTagSvfParser.h"
#include <iomanip>

using namespace LTXC;
using Core::JTagLoader;

namespace LTXC {
	namespace Core {
		std::ostream &operator<<(std::ostream &out, const Core::JTagDeviceList &devList) {
			for(Core::JTagDeviceList::const_iterator itr(devList.begin()), 
					itrEnd(devList.end()); itr != itrEnd; ++itr) {
				Core::JTagDeviceList::value_type dev(*itr);
				out << "  " << dev->master().getName()
					<< "::Port " << dev->port().name() << ":" << *dev << std::endl;
			}
			return out;
		}
	}
}

namespace {
	Cosmos::Mutex _tblLock;
	Cosmos::ManagedObjectMap<std::string, Core::JTagSvfParser> _imageTable;

	//---------------------------------------------------
	bool onOff(const std::string &str, Core::HWContext &hwc) {
		if (str == "ON" || str[0] == 'T' )  return true;
		if (str == "OFF" || str[0] == 'F'  ) return false;
		hwc.getCOut() << "JTagLoader:: Unknown token value" << str << std::endl;
		return false;
	}
}

//---------------------------------------------------
JTagLoader::JTagLoader(const std::string &imagePath): 
	FpgaLoader(imagePath)
{
}

JTagLoader::~JTagLoader()
{
}

//----------------------------------------------------
bool JTagLoader::validateFile()
{
	bool ok = false;
	try {
		// Drop in a FpgaParser so it is properly managed (for deletion).
		JTagSvfParser::Pointer parser(new JTagSvfParser(*_fpgaFile, _filePath));
		ok = parser->validate();
	}
	catch (Cosmos::BaseException &err) {
		HWContext::getCurrentThreadHWContext().getCOut()
			<< "JTagLoader:: Error detected validating Fpga file::" << _filePath << "\n"
			<< err.what() << std::endl;
	}
	catch (...) {
		HWContext::getCurrentThreadHWContext().getCOut()
			<< "JTagLoader:: Unknown error detected validating Fpga file::" << _filePath << std::endl;
	}
	Cosmos::BaseException::clearException();
	return (ok);
}

void JTagLoader::refreshImages(bool clearAll)
{
	Cosmos::Mutex::Lock lock(_tblLock); // Lock for table access.
	_imageTable.clear();
}

//----------------------------------------------------
bool JTagLoader::loadFpga(Core::HWContext &hwc, Core::Fpga *fpga, Fpga::revType cmdType)
{
	Cosmos::BitMask ldRsrcs;
	JTagDeviceList devList;
	typedef std::map<JTagDevBase *, JTagDevBase *> JDevMap;
	JDevMap chainToDevMap;
	JDevMap devToChainMap;
	JTagDevBase *progDev = fpga->getJTagProgDevice();
	if (!progDev) return false;
	if (!progDev -> isValid()) { // GEM25120. If JTag chain is not valid, don't try to load it
		InstrumentModule *parent = fpga -> getParentModule(); // Print out message and update module status
		hwc.getCOut() << "***JTagLoader::loadFpga - " << fpga -> getName() << ":Slot " << parent -> getSlotId() 
					  << ", JTag chain not valid, not loading." << std::endl;
		return false;
	}

	std::string loadName;
	loadName += fpga->getParentModule()->getIndexName();
	loadName += ":";
	loadName += progDev->master().getInstrInfo().getName();
	loadName += ".";
	loadName += progDev->getName();
	Cosmos::BusyTracker busyTrack(Cosmos::PooledString(loadName.c_str()), 3);

	if ((cmdType & Fpga::loadType) && !fpga->getNewImagePath(Fpga::blankType).empty()) { // We have a flash device
		hwc.getCOut() << "Checking if FLASH is blank." << std::endl;
		if (!loadFpga(hwc, fpga, Fpga::blankType)) { // Check if flash is blank
			hwc.getCOut() << "FPGA flash for " << fpga -> getName() << ", is not blank, Erasing.." << std::endl;
			busyTrack.reportProgress(1, Cosmos::PooledString("Clear Flash"), 0, 120); // Could take upto two minutes.
			loadFpga(hwc, fpga, Fpga::eraseType); // If not, then erase it
		}
	}

	_filePath = fpga->getNewImagePath(cmdType);
	devList.clear();

	JTagSvfParser::Pointer myParser;
	if (!_filePath.empty()) { // one JTagSvfParser used per unique file.
		Cosmos::Mutex::Lock lock(_tblLock); // Lock for table access.
		myParser = _imageTable.find(_filePath); // See if we have one with this path already
		if (!myParser.valid()) {
			myParser = new Core::JTagSvfParser(_filePath);
			_imageTable.insert(_filePath, myParser);
		}
	}
	if (!myParser.valid() || !myParser->validate())
		return false;

	ldRsrcs += fpga->getParentModule()->getBaseRsrc();
	const std::string &tokValue(myParser->getTokenValue("WholeChain"));
	if (cmdType & Fpga::loadType)
		hwc.getCOut() << "// Loading " << fpga -> getName();

	if (!tokValue.empty() && onOff(tokValue, hwc) && (progDev->master().getChain(progDev->port()).size() > 1)) {
		if (cmdType & Fpga::loadType)
			hwc.getCOut() << " wholeChain";
		JTagDevBase *devChain = new JTagDevChain(progDev->master().getChain(progDev->port()));
		chainToDevMap[devChain] = progDev;
		devToChainMap[progDev]  = devChain;
		progDev = devChain;
	}
	devList.push_back(progDev);
	JTagAccess jtagAccess(hwc, devList);
	if (cmdType & Fpga::loadType)
		hwc.getCOut() << ", Slot " << fpga -> getParentModule()->getSlotId() 
					  << ", Rsrcs " << ldRsrcs << " with:: " << _filePath << std::endl;
	busyTrack.reportProgress(2, Cosmos::PooledString("Program"), 0, 60); // Could take a minute.
	if (myParser -> load(&jtagAccess, cmdType & Fpga::loadType)) {
		_filePath = fpga->getNewImagePath(Fpga::loadType);
		_expDRev  = fpga->expectDesignRev();
		_expUCode = fpga->expectJTagUCode();
		updateImageInfo(*fpga, false);
		double initDly(fpga->getLoadDelay() * 1e-6);
		if (initDly < 5) initDly = 5;
		busyTrack.reportProgress(3, Cosmos::PooledString("Config Fpga"), 0, initDly); // Could be several seconds.
		if (fpga -> getLoadAssist() && (fpga -> getRevType() & cmdType))
			fpga -> getLoadAssist() -> triggerLoad(hwc);
		hwc.usDelay().wait(fpga ->getLoadDelay());
	}
	else {
		double initDly(fpga->getLoadDelay() * 1e-6);
		if (initDly < 5) initDly = 5;
		busyTrack.reportProgress(3, Cosmos::PooledString("Module Init"), 0, initDly); // Could be several seconds.
		return false;
	}
	return true;
}

//----------------------------------------------------
bool JTagLoader::loadFpga(Core::HWContext &hwc, Core::FpgaList &fpgaList, Core::FpgaList &withErrors)
{
	if (fpgaList.empty()) return true;

	// For now simply serialize the load sequence.  
	//  The JTagDevice.isCompatible( other device ) indicates if parallel loading is possible.
	bool anyPass(false); 
	for(FpgaList::const_iterator itr(fpgaList.begin()), itrEnd(fpgaList.end()); itr != itrEnd; ++itr)
		anyPass |= loadFpga(hwc, *itr);

	return anyPass;
}

//----------------------------------------------------

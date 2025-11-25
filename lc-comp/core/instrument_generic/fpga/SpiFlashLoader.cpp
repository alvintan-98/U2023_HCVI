/*************************************************************************\    
* (c) Copyright 2002-2012 Ltx-Credence Inc, unpublished work.             *    
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "SpiFlashLoader.h" // 1st include to assure can compile standalone.
#include "cap/worker/capconnect/BusyTracker.h"
#include "instrument_generic/generic/InstrumentModule.h"
#include "instrument_generic/srec/SRecParser.h"
#include "SpiFlashFpga.h"
#include <iomanip>

using namespace LTXC;
using Core::SpiFlashLoader;

namespace {
	Cosmos::Mutex _tblLock;
	Cosmos::ManagedObjectMap<std::string, Core::SRecParser> _imageTable;

	Core::SRecParser::Pointer getParser(const std::string &fpath, bool minv) { 
		Core::SRecParser::Pointer myParser;
		if (!fpath.empty()) {
			Cosmos::Mutex::Lock lock(_tblLock); // Lock for table access.
			myParser = _imageTable.find(fpath); // See if we have one with this path already
			if (!myParser.valid()) {
				myParser = new Core::SRecParser(fpath, minv);
				_imageTable.insert(fpath, myParser);
			}
			if (!myParser->validate()) myParser = 0;
		}
		return myParser;
	}

	std::string getPathName(const Core::Fpga &fpga) {
	        if (fpga.getParentModule()) {
	                Core::InstrumentModule *instMod(fpga.getParentModule());
			if (&instMod->getInstrInfo() == &Core::InstrumentInfo::getNullInfo())
			        return (instMod -> getIndexName() + "." + instMod -> getName()); // SPR146881. Must handle it differently when parent is null instrument
			return instMod->getInstrInfo().getPathName();
		}
		return fpga.instrInfo().getPathName();
	}
}

//---------------------------------------------------
SpiFlashLoader::SpiFlashLoader(bool mi): 
	FpgaLoader(".mcs"), _mirInv(mi)
{
}

SpiFlashLoader::~SpiFlashLoader()
{
}

//----------------------------------------------------
bool SpiFlashLoader::validateFile()
{
	bool ok = false;
	try {
		SRecParser::Pointer parser(new SRecParser(_filePath, _mirInv));
		ok = parser->validate();
	}
	catch (Cosmos::BaseException &err) {
		HWContext::getCurrentThreadHWContext().getCOut()
			<< "SpiFlashLoader:: Error detected validating Fpga file::" << _filePath << "\n"
			<< err.what() << std::endl;
	}
	catch (...) {
		HWContext::getCurrentThreadHWContext().getCOut()
			<< "SpiFlashLoader:: Unknown error detected validating Fpga file::" << _filePath << std::endl;
	}
	Cosmos::BaseException::clearException();
	return (ok);
}

void SpiFlashLoader::refreshImages(bool clearAll)
{
	Cosmos::Mutex::Lock lock(_tblLock); // Lock for table access.
	_imageTable.clear();
}

namespace {
	struct SpiLoadInfo {
		Core::SpiFlashFpga *fpga;
		Cosmos::MicroSecDelay timeout;
		const Cosmos::ConstArrayOfOctet *image;
		int offset;
		SpiLoadInfo(Core::SpiFlashFpga *f): fpga(f), image(0), offset(0) {}
	};
}

//----------------------------------------------------
bool SpiFlashLoader::loadFpga(Core::HWContext &hwc, Core::FpgaList &fpgaList, Core::FpgaList &withErrors)
{
	if (fpgaList.empty()) return true;

	// Convert to list of SpiFlashFpga's to our internal load info.
	std::vector<SpiLoadInfo> loadTable;

	FpgaList loadedList; // List of FPGA's that have loaded and verified.
	Fpga::LoadAssist::LoadAssistList assistList;
	unsigned int defaultTimeOut(0);
	for(unsigned int i(0); i < fpgaList.size(); ++i) {
	        if (fpgaList[i] -> getNewImagePath().empty()) // Don't try to load if no image path
		        continue;
		SpiFlashFpga *fpga(dynamic_cast<SpiFlashFpga*>(fpgaList[i]));
		if (fpga) {
			loadTable.push_back(SpiLoadInfo(fpga));

			// Set initial busy timeout
			if (!defaultTimeOut)
				defaultTimeOut = (unsigned int) (fpga->getProgFlash().getDelayTime(SpiFlash::PageProgTimeOut) * 1e6);

			SRecParser::Pointer parser(getParser(fpga->getNewImagePath(), _mirInv));
			if (parser.valid()) {
				loadTable.back().timeout = defaultTimeOut;
				loadTable.back().image   = &parser->getDataBuffer();
				loadTable.back().offset  = 0;

				Fpga::LoadAssist *loadAssistPtr(fpga -> getLoadAssist());
				if (loadAssistPtr) {
					loadAssistPtr -> reserveContext(hwc);
					assistList.push_back(loadAssistPtr);
				}
			}
			else loadTable.back().offset = -2; // Force done with error.
		}
		else
			COSMOS_THROW(Cosmos::RuntimeError, "SpiFlashLoader:loadFpga given incorrect Fpga type",
						 ("Fpga: "+fpgaList[i]->getName()));
	}

	// Build name for busy tracker to show
	std::string loadName;
	if (!loadTable.empty()) {
		loadName += loadTable[0].fpga->getParentModule()->getIndexName();
		loadName += ":";
		loadName += loadTable[0].fpga->instrInfo().getName();
		loadName += ".";
		loadName += loadTable[0].fpga->getName();
	}
	else loadName += "SpiFpgaLoader:";
	Cosmos::BusyTracker busyTrack(Cosmos::PooledString(loadName.c_str()), 3);

	unsigned int loadAddr(0);
	bool allDone(false);
	bool firstPass(true);
	Cosmos::PooledString clrFlash("Clear Flash");
	busyTrack.reportProgress(1, clrFlash, 0, 120); // Could take upto two minutes.
	int busyCount(0);
	while (!allDone) { // First clear image space.
		allDone = true; // Set to true initially, if any work still in progress, it will be cleared
		double pollDly = 0;
		for(unsigned int i(0); i < loadTable.size(); ++i) {
			SpiLoadInfo &loadIt(loadTable[i]);
			if (loadIt.offset < 0) // Error occurred or done, do not process further
				continue;
			SpiFlash &pdev(loadIt.fpga->getProgFlash());
			if (firstPass)
				hwc.getCOut() << "// Loading " << loadIt.fpga->getName() << ", " << getPathName(*loadIt.fpga)
							  << " with:: " << loadIt.fpga->getNewImagePath() << std::endl;
			if (!pdev.isBusy(hwc)) { // Wait until not busy
				if (loadIt.offset < loadIt.image->size()) { // Still more to clear.
					loadIt.offset = pdev.clearSector(hwc, loadAddr+loadIt.offset) -loadAddr; // Save for next pass.
					loadIt.timeout = (unsigned int) (pdev.getDelayTime(SpiFlash::SectorClrTimeOut) * 1e6); // Reset timeout for sector clear operation
					if (pollDly < pdev.getDelayTime(SpiFlash::SectorClrPollDly))
						pollDly = pdev.getDelayTime(SpiFlash::SectorClrPollDly);
					allDone = false; // More work in progress, not done
					busyTrack.reportProgress(1, clrFlash, ++busyCount); // Show progress count
				}
				else
					loadIt.offset = -1; // We are done.
			}
			else {
				allDone = false; // Somebody is still busy, continue to loop
				if (loadIt.timeout.isDone()) {
					hwc.getCOut() << "SpiFlashLoader::loadFpga : Flash clear sector timed out on " << loadIt.fpga->getName() 
								  << ", " << getPathName(*loadIt.fpga) << std::endl;
					loadIt.offset = -2; // Force it to be done with error
				}
			}
		}
		firstPass = false;
		if (pollDly > 10e-6) // Since sector erase takes a long time, might as well sleep and not hog the CPU
			Cosmos::MicroSecDelay::wait((unsigned int) (pollDly * 1e6));
	}

	for(unsigned int i(0); i < loadTable.size(); ++i) {
		SpiLoadInfo &loadIt(loadTable[i]);
		if (loadIt.offset > -2)
			loadIt.offset = 0; // Reset offset for load process if no previous error
		loadIt.timeout = defaultTimeOut; // Should no longer be busy
	}

	Cosmos::PooledString prgFlash("Program Flash");
	busyTrack.reportProgress(2, prgFlash, 0, 180);	// Could take up to three minutes.
	busyCount = 0;
	while (true) { // Then load the image.
		SpiFlash *next(0);
		for(unsigned int i(0); i < loadTable.size(); ++i) {
			SpiLoadInfo &loadIt(loadTable[i]);
			if (loadIt.offset < 0)
				continue;
			const Cosmos::ConstArrayOfOctet &loadImage(*loadIt.image);
			if (loadIt.offset < loadImage.size()) { // Still more to load.
				SpiFlash &pdev(loadIt.fpga->getProgFlash());
				if (!pdev.isBusy(hwc)) { // Write in page mode, for parallel loading across Fpgas.
					loadIt.offset += pdev.write(hwc, loadAddr+loadIt.offset, &(loadImage[loadIt.offset]), 
												loadImage.size()-loadIt.offset, false, true);
					loadIt.timeout = (unsigned int) (pdev.getDelayTime(SpiFlash::PageProgTimeOut) * 1e6); // Reset timeout for page prog.
					busyTrack.reportProgress(2, prgFlash, ++busyCount);	// Show progress count
				}
				if (loadIt.timeout.isDone()) {
					hwc.getCOut() << "SpiFlashLoader::loadFpga : Flash program page timed out on "
								  << loadIt.fpga->getName()<<", "<<getPathName(*loadIt.fpga) << std::endl;
					loadIt.offset = -1; // Force it to be done
				}
				else if (!next && loadIt.offset < loadImage.size())
					next = &pdev; // Save first busy for wait condition.
			}
		}
		if (next) next->isBusy(hwc, true); // Wait for next device.
		else break;				// Load is done.
	}

	Cosmos::PooledString vfyFlash("Verify Flash");
	busyTrack.reportProgress(3, vfyFlash, 0, 60);	// Could take up to one minute.
	busyCount = 0;
	bool loadStat = true; // Now verify the image matches what we programmed.
	for(unsigned int i(0); i < loadTable.size(); ++i) {
		SpiLoadInfo &loadIt(loadTable[i]);
		if (loadIt.offset > 0) {
			const Cosmos::ConstArrayOfOctet &loadImage(*loadIt.image);
			Cosmos::ArrayOfOctet compareImage(loadImage.size());
			for(int offset(0); offset < compareImage.size(); )
				offset += loadIt.fpga->getProgFlash().read(hwc, loadAddr+offset, &(compareImage[offset]), compareImage.size()-offset);
			int j(loadImage.size());
			busyTrack.reportProgress(3, vfyFlash, ++busyCount); // Show progress count.
			for(; --j >= 0; ) {
				if (loadImage[j] != compareImage[j]) {
					withErrors.push_back(loadIt.fpga);
					loadStat = false; // We had some failures.
					hwc.getCOut() << "SpiFlashLoader::loadFpga : Flash verify image failed "
								  << loadIt.fpga -> getName() << ", " << getPathName(*loadIt.fpga)
								  << " at byte " << loadImage.size() - j << ". Expected 0x" << std::hex << (unsigned int)loadImage[j]
								  << ", but read 0x" << (unsigned int)compareImage[j] << std::dec
								  << std::endl;
					break;
				}
			}
			if (j < 0) // If we counted down below 0, then the load was successful
				loadedList.push_back(loadIt.fpga);
		}
		else
			withErrors.push_back(loadIt.fpga);
	}
	return loadStat;
}

//-----------------------------------------------------------------------------

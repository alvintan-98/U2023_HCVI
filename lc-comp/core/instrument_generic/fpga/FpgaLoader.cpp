/*************************************************************************\    
* (c) Copyright 2002-2012 Ltx-Credence Inc, unpublished work.             *    
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "FpgaLoader.h" // 1st include to assure can build standalone
#include "instrument_generic/generic/InstrumentModule.h"
#include "cap/worker/capconnect/RootNavigator.h"
#include "cap/worker/server/CapServer.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/string_util/OStreamFlags.h"
#include <iomanip>
#include <typeinfo>
#include <memory>

using namespace LTXC;
using Core::FpgaLoader;

typedef std::unique_ptr<FpgaLoader> fpga_ptr_type;

namespace {
	std::string const UndefinedFpgaName("**Undefined**");

	//---------------------------------------------------
	int caselessFind(const std::string &s1, const std::string &s2, int startOffs, bool eflg) {
		int const e2 = s2.length();
		int const e1 = s1.length() - e2 + 1;
		for(int idx = startOffs; idx < e1; ++idx) {
			int jdx = idx, kdx = 0;
			for(; kdx < e2; ++jdx, ++kdx)
				if (toupper(s1[jdx]) != toupper(s2[kdx]))
					break;
			if (kdx == e2)
				return (eflg) ? jdx : idx; // Found match, return endIndex or startIndex.
		}
		return -1; // Not found.
	}
}

//---------------------------------------------------
FpgaLoader::FpgaLoadContext::FpgaLoadContext(FpgaLoader *refLoader, Core::FpgaList &toDoList):
	_refLoader(refLoader), _toDoList(toDoList)
{
}

FpgaLoader::FpgaLoader(const std::string &imagePath) :
	_filePath(imagePath), _fpgaFile(NULL), _expUCode(Fpga::DefaultRev), _expDRev(Fpga::DefaultRev)
{
}

FpgaLoader::~FpgaLoader()
{
	if (_fpgaFile) delete _fpgaFile;
}

//---------------------------------------------------
// scan string for name=value,  return value as rslt.  Indicate true if name found.
bool FpgaLoader::extractTokenVal(const std::string &str, const std::string &name, std::string &rslt)
{
	int begPos = caselessFind(str, "<" + name, 0, 1);
	rslt.clear();
	if (begPos < 0 || begPos >= static_cast<int>(str.length()))
		return false;

	int endPos = -1;
	if      (str[begPos] == '>')
		endPos = caselessFind(str, "</" + name + ">", begPos, 0);
	else if (str[begPos] == '=')
		endPos = caselessFind(str, "/>",              begPos, 0);
	else
		return false;

	if (endPos < 0) return false;
	++begPos;

	rslt = str.substr(begPos, endPos - begPos);
	return true;
}

//---------------------------------------------------
// Insert the image information to the FPGA object for persistence.
void FpgaLoader::setFpgaImagePath (Core::Fpga &fpga, const std::string &n) const { fpga._imagePath     = n; }
void FpgaLoader::setFpgaImageName (Core::Fpga &fpga, const std::string &n) const { fpga._imageName     = n; }
void FpgaLoader::setFpgaImageFeat (Core::Fpga &fpga, const std::string &n) const { fpga._imageFeatures = n; }
void FpgaLoader::setFpgaImageBldId(Core::Fpga &fpga, const std::string &n) const { fpga._imageBuildId  = n; }
void FpgaLoader::setFpgaExpJTagUCd(Core::Fpga &fpga, unsigned int d) const { fpga._expectJTagUCode = d; }
void FpgaLoader::setFpgaExpDesRev (Core::Fpga &fpga, unsigned int d) const { fpga._expectDesignRev = d; }

void FpgaLoader::updateImageInfo(Core::Fpga &fpga, bool refOnly) const
{
    setFpgaImagePath (fpga, _filePath);
    setFpgaImageName (fpga, _imgName);
    setFpgaImageFeat (fpga, _imgFeatures);
    setFpgaImageBldId(fpga, _imgBuildId);
    setFpgaExpJTagUCd(fpga, _expUCode);
    setFpgaExpDesRev (fpga, _expDRev);
	fpga._refOnly = refOnly;

	if (!(Cosmos::CapServer::getServerMode() & Cosmos::CapServer::SessLeader)) {
		// Assure session local leader is updated with info.
		Cosmos::CapArea::Pointer fCap(Cosmos::CapConnect::RootNavigator::accessSessionLeader(true));
		if (fCap.valid()) { // No session leader, nothing to do.
			try {
				fCap->setAreaName("InstrGeneric.Fpga");
				fCap->cacheI("Slot",   fpga.instrInfo().getSlotId());
				fCap->cacheS("Module", fpga.getParentModule()->getName());
				fCap->cacheS("Name",   fpga.getName());
				if (!_filePath.empty())    fCap->cacheS("ImagePath",     _filePath);
				if (!_imgName.empty())     fCap->cacheS("ImageName",     _imgName);
				if (!_imgBuildId.empty())  fCap->cacheS("BuildId",       _imgBuildId);
				if (!_imgFeatures.empty()) fCap->cacheS("ImageFeatures", _imgFeatures);
				fCap->cacheI("ExpUserCode",  _expUCode);
				fCap->cacheI("ExpDesignRev", _expDRev);
				fCap->setB("UpdateLoadImage", refOnly);
			}
			catch(const Cosmos::BaseException &exc) {
				static bool errLogged(false);
				if (!errLogged) {
					errLogged = true; // Only log error 1 time per process.
					HWContext::getCurrentThreadHWContext().getCOut()
						<<"**** Core::FpgaLoader Error detected trying to update Session leader. ****\n"
						<<"     FPGA= "<<fpga.instrInfo().getIndexName()<<":"<<fpga.instrInfo().getName()
						<<"."<<fpga.getParentModule()->getName()<<"."<<fpga.getName()
						<<"\n     "<<exc.getErrorData().getDetail()<<std::endl;
				}
			}
			catch(...) {
				HWContext::getCurrentThreadHWContext().getCOut()
					<<"**** Core::FpgaLoader Unknown Error detected trying to update Session leader. ****\n"
					<<"     FPGA= "<<fpga.instrInfo().getIndexName()<<":"<<fpga.instrInfo().getName()
					<<"."<<fpga.getParentModule()->getName()<<"."<<fpga.getName()<<std::endl;
			}
			Cosmos::BaseException::clearException();
		}
	}
}

//---------------------------------------------------
// Display our known information.
void FpgaLoader::displayConfig(std::ostream &str, Core::FpgaList &fpgaList, 
							   Core::ConfigDisplay::Flags flgs) const
{
	if (static_cast<int>(flgs) & ConfigDisplay::Fpgas) 
		for(FpgaList::const_iterator itr(fpgaList.begin()),
				itrEnd(fpgaList.end()); itr != itrEnd; ++itr) {
			const Fpga *fpga(*itr);
			str << fpga->instrInfo() << "::" 
				<< fpga->getParentModule()->getName() << "\\" 
				<< fpga->getName() 
				<< std::endl;
		}
}

//---------------------------------------------------
/**
 * check if Features are matching
 *
 * @param fpga fpga
 * @param fileName full Path fileName
 *
 * @return true if matching
 *
 * @warning none
 * @see none
 */
//----------------------------------------------------
bool FpgaLoader::isMatchingFeatures(const Core::Fpga &fpga, const std::string &fileName)
{
	if (fileName == _filePath) // file already matched and initialized, no need to rematch
		return true;

	std::ifstream fpgaFile(fileName.c_str());
	if(!fpgaFile) {
		HWContext::getCurrentThreadHWContext().getCOut()
			<< "FpgaLoader:: Error loading " << fpga.getName() 
			<< ", cannot open Fpga image file: " << fileName << std::endl;
		return false;
	}

	int state = 0, lineCount = 0;
	std::string fileComment;
	std::string fileFeatures("");
	for(char c = 0; fpgaFile.get(c); c = 0)
		if (c == '/' && state < 2) ++state;	// Start of comment line //
		else if (c == '#' && state < 1) state = 2; // Start of comment line #
		else if (c == '\n') {
			++lineCount;
			if (state == 2)
				if (extractTokenVal(fileComment, "Features", fileFeatures)) {
					const Fpga::FeatureList &features(fpga.getMatchingFeatures());
					for(Fpga::FeatureList::const_iterator featItr(features.begin()),
							featEnd(features.end()); featItr != featEnd; ++featItr)
						if (fileFeatures.find(*featItr) == std::string::npos)
							return false;
					return true;
				}
			if (state < 2 && lineCount > 10) {
				const Fpga::FeatureList &features(fpga.getMatchingFeatures());
				return features.empty() || (features.size() == 1 && 
											features.count("DEFAULT")); // no info comments, default fpga
			}
			fileComment.clear();
			state = 0;
		}
		else if (state == 2) fileComment += c;
		else state = 0;

	return false;
}

//---------------------------------------------------
/**
 * Check if fpga is already Loaded
 *
 * @param context hw context
 * @param fpgaList fpga list
 *
 * @return true if fpga is loaded else false
 *
 * @warning none
 * @see none
 */
//----------------------------------------------------
bool FpgaLoader::isLoaded(Core::HWContext &hwc, Core::FpgaList &fpgaList) const
{
	if ((_expUCode == Fpga::DefaultRev) && (_expDRev == Fpga::DefaultRev)) return false;
	if (Fpga::alwaysReload(_expUCode, _expDRev)) return false;
	for(FpgaList::const_iterator itr(fpgaList.begin()), etr(fpgaList.end()); itr != etr; ++itr)
		if (!(*itr)->isLoaded(hwc, _expUCode, _expDRev)) return false;
	return true;
}

//---------------------------------------------------
/**
 * get Fpga Load Name
 *
 * @param fpgaList fpga list
 *
 * @return Fpga Load Name
 *
 * @warning none
 * @see none
 */
//----------------------------------------------------
const std::string &FpgaLoader::getFpgaLoadName(Core::FpgaList &fpgaList) const
{
	FpgaList::const_iterator ref(fpgaList.begin());
	const Fpga *refFpga(*ref);
	JTagDevBase *rdev = refFpga->getJTagProgDevice();
	if (!rdev) return refFpga->getName();
	FpgaList::const_iterator itr(ref + 1);
	FpgaList::const_iterator itrEnd(fpgaList.end());
	while (itr != itrEnd) {
		JTagDevBase *idev((*itr)->getJTagProgDevice());
		if (!idev || rdev->getName() != idev->getName())
			break;
		++itr;
	}
	return (itr != itrEnd)
		? refFpga->getName() // Mixed device names, return generic FpgaName.
		: refFpga->getJTagProgDevice()->getName();
}

//---------------------------------------------------
/**
 * find Fpga Load Image
 *
 * @param fList File List
 * @param fpga fpga
 * @param fullPath full Path
 *
 * @return true if found else false
 *
 * @warning none
 * @see none
 */
//----------------------------------------------------
bool FpgaLoader::findLoadImage(Cosmos::DirectoryTree &dTree, Core::Fpga &fpga, 
							   std::string &fullPath, bool refOnly)
{
	const std::string dirL1(fpga.instrInfo().getTypeInfo().getFactoryName());
	const std::string dirL2("VRev" + fpga.instrInfo().getVRev());
	const std::string dirL3((fpga.getParentModule()) ? 
							fpga.getParentModule()->getId().getName()+
							"_VRev"+fpga.getParentModule()->getVRev(): "");

	Cosmos::DirectoryTree::GuideList guide;
	if (!dirL1.empty()) guide.push_back(dirL1);
	if (!dirL2.empty()) guide.push_back(Cosmos::DirectoryTree::GuideDir(dirL2, true));
	if (!dirL3.empty()) guide.push_back(dirL3);

	std::string fExt(_fileExt);
	if (refOnly) fExt = ".svf";
	Cosmos::FileUtil::PathName pName;
	bool status = dTree.findFile(fpga.getName(), fExt, guide, pName);
	fullPath = pName;
	// todo: get list of candidate files and search best fit features
	if (status)
		// do not perform isMatchingFeatures() if status is not true for speed
		if (!isMatchingFeatures(fpga, fullPath))
			status = false;
	if (!status && !fpga._altName.empty()) {
		status = dTree.findFile(fpga._altName, fExt, guide, pName);
		fullPath = pName;
		if (status)
			// do not perform isMatchingFeatures() if status is not true for speed
			if (!isMatchingFeatures(fpga, fullPath))
				status = false;
	}

	return status;
}

//---------------------------------------------------
/**
 * get Fpga Load Image
 *
 * @param fList File List
 * @param fpga fpga
 * @param displayErr toggle display error message
 *
 * @return true if got load image else false
 *
 * @warning none
 * @see none
 */
//----------------------------------------------------
bool FpgaLoader::getLoadImage(Cosmos::DirectoryTree &dTree, Core::Fpga &fpga, bool displayErr, bool refOnly)
{
	if (_fpgaFile) // Just return if we already have a buffer
		return true;

	std::string fullPath;
	if (!findLoadImage(dTree, fpga, fullPath, refOnly)) {
		if (displayErr)
			HWContext::getCurrentThreadHWContext().getCOut()
				<< "FpgaLoader:: Error loading " << fpga.getName() 
				<< ", cannot find Fpga file: " << fullPath << std::endl;
		return false;
	}
	return true;
	//	return initFpgaFile(fullPath, refOnly);
}

//---------------------------------------------------
/**
 * match Fpga Load Image
 *
 * @param fList File List
 * @param fpga fpga
 *
 * @return true if matches else false
 *
 * @warning none
 * @see none
 */
//----------------------------------------------------
bool FpgaLoader::matchesLoadImage(Cosmos::DirectoryTree &dTree, Core::Fpga &fpga)
{
	std::string fullPath;
	return !_filePath.empty() && findLoadImage(dTree, fpga, fullPath) && fullPath == _filePath;
}

//----------------------------------------------------
/**
 * buildUserTree
 *
 * @param str input string (base path)
 * @param int slot
 * @param FileList result value
 *
 * @return non-null DirectoryTree
 *
 * @warning none
 * @see none
 */
//----------------------------------------------------
Cosmos::DirectoryTree *FpgaLoader::buildUserTree(const std::string &basePath)
{
	std::string dir;
	Cosmos::EnvAccess::getStr(dir, "FPGA_DIR");
	if (!dir.empty() && (basePath != dir)) // Open user defined paths if defined and different than base.
		return new Cosmos::DirectoryTree(dir);
	return 0;
}

//---------------------------------------------------
/**
 * get Fpga Load Image
 *
 * @param context hw context
 * @param loadList fpga load list
 * @param
 *
 * @return none
 *
 * @warning none
 * @see none
 */
//----------------------------------------------------
void FpgaLoader::getLoadImage(Core::HWContext &hwc, Core::FpgaList &loadList, bool refOnly)
{
	Cosmos::FileUtil::PathName basePath(Cosmos::FileUtil::getArchPath() + "/fpga");
	Cosmos::DirectoryTree baseTree(basePath); // Always open baseList path.
	Cosmos::DirectoryTree *userTree(buildUserTree(basePath));

	// Iterate through loadList
	for(FpgaList::iterator itr(loadList.begin()), itrEnd(loadList.end()); itr != itrEnd; ++itr) {
		Fpga *refFpga(*itr);
		fpga_ptr_type refLoader(refFpga->getFpgaLoader());

		if (refOnly) { 
			//we are interested to read image revision number from <xtos_home>/fpga directory only. 
			if (refLoader.get()) {
				std::string facName("FpgaLoader"+refFpga->instrInfo().getTypeInfo().getFactoryName());
				//find myTree cache by string "FpgaLoadeCache" + factoryName 
				DTreeCache *cache(static_cast<DTreeCache*>(hwc.getNamedMemory(facName)));
				if (!cache)
					hwc.setNamedMemory(facName, cache = new DTreeCache());

				Cosmos::DirectoryTree *myTree(cache->getTree());
				if (!myTree) { //really search and fill svf file list from base directory - this is very expensive operation.
					myTree = new Cosmos::DirectoryTree(basePath);
					myTree->searchAndFillTree(".svf", refFpga->instrInfo().getTypeInfo().getFactoryName());
					cache->setTree(myTree);
				}
				refLoader->getLoadImage(*myTree, *refFpga, true, refOnly);
				refLoader->updateImageInfo(*refFpga, refOnly);
			}
		} 
		else {
			if (refLoader.get()) {
				const std::string &fname(refFpga->instrInfo().getTypeInfo().getFactoryName());
				if (userTree)
					userTree->searchAndFillTree(refLoader->_fileExt, fname);
				baseTree.searchAndFillTree(refLoader->_fileExt, fname);
			}

			bool found = false;
			if (refLoader.get()) {
				if (userTree) found = refLoader->getLoadImage(*userTree, *refFpga, refOnly);
				if (!found)   found = refLoader->getLoadImage(baseTree,  *refFpga, refOnly);
				refLoader->updateImageInfo(*refFpga, refOnly);
			}
		}
	}
	if (userTree)
		delete userTree;
}

//---------------------------------------------------
/**
 * load Fpga List
 *
 * @param context hw context
 * @param loadList fpga load list
 * @param forceLoad toggle force loading
 * @param showAlreadyLoaded toggle verbose mode on already loaded fpgas
 * @param notLoaded return not loaded fpgas
 * @param withErrors return not correctly loaded fpgas
 *
 * @return true if loaded else false
 *
 * @warning none
 * @see none
 */
//----------------------------------------------------
bool FpgaLoader::loadFpgaList(Core::HWContext &hwc, Core::FpgaList loadList, bool &forceLoad, 
							  bool showAlreadyLoaded, Core::FpgaList &notLoaded, Core::FpgaList &withErrors, 
							  Core::InstrumentConfig *baseInstr, Core::InstrumentConfig::ConfigMode cmode)
{
	bool success = false;
	if (!forceLoad) {
		for(FpgaList::iterator itr(loadList.begin()); itr != loadList.end();) {
			Fpga *fpga(*itr);
			if (fpga->getNewImagePath(Fpga::loadType).empty())
				itr = loadList.erase(itr); // Don't try if we dont have load file information for it
			else if (fpga -> getParentModule() -> _state != Core::InstrumentConfig::NeedsFpga &&
				 fpga->isLoaded(hwc) && !fpga->alwaysReload()) {
				_filePath = fpga->getNewImagePath(Fpga::loadType);
				_expDRev  = fpga->expectDesignRev();
				_expUCode = fpga->expectJTagUCode();

				if (showAlreadyLoaded)
					hwc.getCOut()
						<< "// Skipping already loaded FPGA: " << fpga -> getName() << " Rev: "
						<< (_expDRev & 0xFF0000) / 0x10000 << "."
						<< (_expDRev & 0xFF00) / 0x100 << "."
						<< (_expDRev & 0xFF)
						<< " (0x" << std::hex << std::setfill('0') << std::setw(6)
						<< fpga->getDesignRev() << ")" << std::dec
						<< " in " << fpga -> instrInfo().getPathName() << std::endl;

				updateImageInfo(*fpga, false); // Assure info is transfered to session server.
				
				itr = loadList.erase(itr);
			}
			else {
				_filePath.clear();

				if (fpga->_forceNext) { // Check if this FPGA requires remaining ones to be reloaded
					forceLoad = true;
					break; // Make sure the remainder of the FPGA's don't get skipped
				}
				itr++;
			}
		}
	}
	if (loadList.empty())
		return success;

	while (!loadList.empty()) { // Keep looping until we have processed all FPGA's in the original list
		FpgaList::iterator itr(loadList.begin());
		Fpga *refFpga(*itr); // Get first FPGA in the list
		itr = loadList.erase(itr); // and erase from list.
		FpgaList doList; // Accumulates list of FPGA's to do in this pass 
		fpga_ptr_type refLoader(refFpga->getFpgaLoader()); // Get the ref loader for the first FPGA
		if (refLoader.get()) { // No loader is default. Need to handle without error.
			doList.push_back(refFpga); // Always include reference
			for(; itr != loadList.end();) { // Check the rest of the FPGA's in the list. Only process if they have a compatible ref loader
				fpga_ptr_type chkLoader((*itr)->getFpgaLoader());
				if (refLoader->isLoaderCompatible(chkLoader.get())) {
					doList.push_back(*itr); // FPGA is compatible, add it to the list for this pass and remove from original list
			        itr = loadList.erase(itr);
				}
				else
					itr++;
			}
			if (!refLoader->loadFpga(hwc, doList, withErrors))
				for(int i(0); i<doList.size(); ++i)
					notLoaded.push_back(doList[i]);
		}
	}
	if (notLoaded.empty())
		success = true;
	return success;
}

//---------------------------------------------------
/**
 * get Fpga List to load excluding the ones already loaded
 *
 * @param context hw context
 * @param loadList fpga load list
 * @param showAlreadyLoaded toggle verbose mode on already loaded fpgas
 * @param slotId slot id
 *
 * @return Fpga list to load
 *
 * @warning none
 * @see none
 */
//----------------------------------------------------
Core::FpgaList FpgaLoader::getFpgaListToLoad(Core::HWContext &hwc, Core::FpgaList loadList, 
											 bool showAlreadyLoaded, bool refOnly)
{
	Cosmos::FileUtil::PathName basePath(Cosmos::FileUtil::getArchPath() + "/fpga");
	Cosmos::DirectoryTree baseTree(basePath); // Always open baseList path.
	Cosmos::DirectoryTree *userTree(buildUserTree(basePath));

	FpgaList newLoadList; // (loadList - fpgas_already_loaded)

	// Iterate through loadList, at minimum loading 1 Fpga from list on each pass.
	while (!loadList.empty()) {
		// Extract last fpga from loadList and use as the reference for this pass.
		Fpga *refFpga(loadList.back());
		loadList.pop_back();

		fpga_ptr_type refLoader(refFpga->getFpgaLoader());
		if (refLoader.get()) {
			const std::string &fname(refFpga->instrInfo().getTypeInfo().getFactoryName());
			if (userTree)
				userTree->searchAndFillTree(refLoader->_fileExt, fname);
			baseTree.searchAndFillTree(refLoader->_fileExt, fname);
		}

		bool found = false;
		if (refLoader.get()) {
			if (userTree) found = refLoader->getLoadImage(*userTree, *refFpga, false, refOnly);
			if (!found)   found = refLoader->getLoadImage(baseTree,  *refFpga, false, refOnly);
		}
		if (!found) newLoadList.push_back(refFpga);
		else {
			FpgaList toDoList;	// Extract Fpgas compatible to refFpga.
			toDoList.push_back(refFpga);
			for(FpgaList::iterator itr(loadList.end()), 
					itrBegin(loadList.begin()); itr-- != itrBegin; ) {
				Fpga *fpga(*itr);
				if (refFpga->isLoadCompatible(fpga)) {
					bool match((userTree) ? refLoader->matchesLoadImage(*userTree, *fpga) : false);
					if (!match) match = refLoader->matchesLoadImage(baseTree, *fpga);
					if (match) {
						toDoList.push_back(fpga);
						itr = loadList.erase(itr); // point to next in list
						itrBegin = loadList.begin();
					}
				}
			}
			if (refLoader->isLoaded(hwc, toDoList)) {
				if (showAlreadyLoaded) {
					hwc.getCOut() << getFpgaLoadName(toDoList) 
								  << " already loaded, skipping load of::" 
								  << refLoader->_filePath << std::endl;
				}
				for(FpgaList::iterator itr(toDoList.begin()), 
						itrEnd(toDoList.end()); itr != itrEnd; ++itr)
					refLoader->updateImageInfo(*(*itr));
			}
			else
				std::copy(toDoList.begin(), toDoList.end(), std::back_inserter(newLoadList));
		}
	} 
	if (userTree) delete userTree;

	return newLoadList;
}

//---------------------------------------------------
bool FpgaLoader::validateFile()
{
	HWContext::getCurrentThreadHWContext().getCOut()
		<< "FpgaLoader:: Generic loader cannot validate FpgaFile";
	return false;
}

bool FpgaLoader::loadFpga(Core::HWContext &hwc, Core::FpgaList&, Core::FpgaList&)
{
	hwc.getCOut() << "FpgaLoader:: Generic loader cannot load Fpga";
	return false;
}

bool FpgaLoader::isSameType(FpgaLoader const *rhs) const
{
	if (!rhs) return false;
	return !(typeid(*this) != typeid(*rhs));
}

//---------------------------------------------------
bool FpgaLoader::isLoaderCompatible(const FpgaLoader *rhs) const
{
	if (isSameType(rhs))
		return true;
	return false;
}

//---------------------------------------------------
void FpgaLoader::setFpgaParentState(const FpgaList &loadedList, const FpgaList &notLoaded, const FpgaList &errList)
{
	// Set the status for all loaded / notloaded / error'd FPGA's.
	//  Do errors first since they override notloaded/loaded.
	std::set<InstrumentModule*> errMods;
	for(unsigned int i(0); i < errList.size(); ++i) {
		Core::InstrumentModule *mCfg(errList[i]->getParentModule());
		if (errMods.insert(mCfg).second)
			mCfg ->_state = Core::InstrumentConfig::ConfigError;
	}
	//  Do notLoaded next.  Errs over-ride not loaded.
	for(unsigned int i(0); i < notLoaded.size(); ++i) {
		Core::InstrumentModule *mCfg(notLoaded[i]->getParentModule());
		if (errMods.insert(mCfg).second)
			mCfg ->_state = Core::InstrumentConfig::NeedsFpga;
	}
	//  Do loaded last.  Errs/noload over-ride loaded.
	for(unsigned int i(0); i < loadedList.size(); ++i) {
		Core::InstrumentModule *mCfg(loadedList[i]->getParentModule());
		if (!errMods.count(mCfg)) // If not in error list, set Configured state.
			mCfg ->_state = Core::InstrumentConfig::Configured;
	}
}

//----------------------------------------------------
namespace LTXC { namespace Core {
	std::ostream &operator<<(std::ostream &str, const Core::FpgaLoader &rhs) {
		if(Cosmos::OStreamFlags::isXml(str))
			str << "<FpgaImage>"
				<< "<Name>" << ((!rhs._imgName.empty()) ? rhs._imgName : UndefinedFpgaName) << "</Name>"
				<< "<Features>" << ((!rhs._imgFeatures.empty()) ? rhs._imgFeatures : "DEFAULT") << "</Features>"
				<< "<Design>0x" << std::hex << rhs._expDRev << "</Design>"
				<< "<UserCode>0x"    << rhs._expUCode << std::dec << "</UserCode>"
				<< "<BuildId>"  << rhs._imgBuildId  << "</BuildId>"
				<< "<Path>"     << rhs._filePath << "</Path>"
				<< "</FpgaImage>";
		else
			str << "Name: " << ((!rhs._imgName.empty()) ? rhs._imgName : UndefinedFpgaName)
				<< " Features {" << ((!rhs._imgFeatures.empty()) ? rhs._imgFeatures : "DEFAULT")
				<< "}, DesignRev: 0x" << std::hex << std::setfill('0') << std::setw(8) << rhs._expDRev
				<< ", UserCode: 0x" << std::setw(8) << rhs._expUCode << std::dec
				<< ", BuildId: " << std::setfill(' ') << rhs._imgBuildId
				<< ", FilePath: " << rhs._filePath;
		return str;
	}
}}

//------------------------------------------------------------------------------------------

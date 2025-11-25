/****************************************************************************\
* (c) Copyright 2017-2017, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/
// manageUserData.cpp
// This is User dataset/waveform/sequence manager for the Helios instrument.
// *****************************************************************************
#include "manageHwRuntime.h"
#include "builtInPats.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/string_util/EnvAccess.h"

// For SV3D registers.
#include "config/phx_hsi1x/SV3D_RegDefinition.h"
#include "support_lib/hsix/resource_converter/sv3dResourceConverter.h"
#include "algorithm"

using namespace LTXC;
using namespace UTL;
using Helios::DataManager;
using Helios::DataImage;
using Helios::HwStorage;
using Helios::UserData;
using Helios::UserSequence;
using Helios::UserWaveform;
using Helios::UserWaveformS1D;
using Helios::UserWaveformM1D;
using Helios::UserWaveformS2D;
using Helios::UserWaveformM2D;

namespace {
    enum {
        SV3_PatPageSize = 512,
        LastSV3_Enum
    };

    bool dbgPrintUsr(Cosmos::EnvAccess::getInt("HELIOS_DRIVER_DEBUG") & 0x0008);

    int calcGcd(int a, int b) {
        int tmp;
        while (b != 0) {
            tmp = b;
            b = a % b;
            a = tmp;
        }
        return a;
    }
}

//-------------------------------------------------------------------------------
DataManager::DataManager():_containsDigital(false)
{
}

DataManager::~DataManager() 
{
    deleteAllWaveforms();
    deleteAllSequences();
}

DataManager &DataManager::Reference() 
{
    static DataManager *self(new DataManager); // Compiler assure thread-safe one-time creation.
    return *self;
}

//--------------------------------------------------------------------------------
Helios::UserWaveform *DataManager::findWaveform(const StringS &wfmName) const
{
    std::string name(static_cast<const char*>(wfmName));
    Cosmos::Mutex::Lock lock(_mutex);
    WaveformMap::const_iterator itr(_userWaveforms.find(name));
    if (itr == _userWaveforms.end()) return 0;
    return itr->second;
}

bool DataManager::addWaveform(const StringS &wName, bool ds, HeliosMemType, 
                              const utl_IPinML &pins, const UTL::UnsignedS1D &data, bool digital)
{
    std::string name(static_cast<const char*>(wName));
    Cosmos::Mutex::Lock lock(_mutex);
    WaveformMap::iterator itr(_userWaveforms.find(name));
    if (itr != _userWaveforms.end()) return false; // Cannot change / update an existing entry.
    _userWaveforms[name] = new UserWaveformS1D(name, pins, ds, data, digital);
    if (digital) _containsDigital = true;
    return true;
}

bool DataManager::addWaveform(const StringS &wName, bool ds, HeliosMemType, 
                              const utl_IPinML &pins, const UTL::UnsignedM1D &data, bool digital)
{
    std::string name(static_cast<const char*>(wName));
    Cosmos::Mutex::Lock lock(_mutex);
    WaveformMap::iterator itr(_userWaveforms.find(name));
    if (itr != _userWaveforms.end()) return false; // Cannot change / update an existing entry.
    _userWaveforms[name] = new UserWaveformM1D(name, pins, ds, data, digital);
    if (digital) _containsDigital = true;
    return true;
}

bool DataManager::addWaveform(const StringS &wName, bool ds, HeliosMemType, 
                              const utl_IPinML &pins, const UTL::UnsignedS2D &data, bool digital)
{
    std::string name(static_cast<const char*>(wName));
    Cosmos::Mutex::Lock lock(_mutex);
    WaveformMap::iterator itr(_userWaveforms.find(name));
    if (itr != _userWaveforms.end()) return false; // Cannot change / update an existing entry.
    _userWaveforms[name] = new UserWaveformS2D(name, pins, ds, data, digital);
    if (digital) _containsDigital = true;
    return true;
}

bool DataManager::addWaveform(const StringS &wName, bool ds, HeliosMemType, 
                              const utl_IPinML &pins, const UTL::UnsignedM2D &data, bool digital)
{
    std::string name(static_cast<const char*>(wName));
    Cosmos::Mutex::Lock lock(_mutex);
    WaveformMap::iterator itr(_userWaveforms.find(name));
    if (itr != _userWaveforms.end()) return false; // Cannot change / update an existing entry.
    _userWaveforms[name] = new UserWaveformM2D(name, pins, ds, data, digital);
    if (digital) _containsDigital = true;
    return true;
}

bool DataManager::deleteWaveform(const StringS &wfmName, bool digitalWav)
{
    std::string name(static_cast<const char*>(wfmName));
    Cosmos::Mutex::Lock lock(_mutex);
    WaveformMap::iterator itr(_userWaveforms.find(name));
    if (itr == _userWaveforms.end()) return false;
    UserWaveform* userWave = itr->second;
    if (userWave != NULL) {
        if (userWave->isDigitalData() != digitalWav) return false;
        delete userWave;
        _userWaveforms.erase(itr); 
    }
    return true;
}

bool DataManager::deleteAllWaveforms() 
{
    if (_userWaveforms.empty()) return false;
    int numUserWaveforms = _userWaveforms.size();
    int numRemoved = 0;
    WaveformMap::iterator itr = _userWaveforms.begin();
    while (itr != _userWaveforms.end()) {
	UserWaveform* userWave = itr->second;
	if (userWave != NULL) {
            // only remove Serdes waveforms
            if (userWave->isDigitalData() == true) {
                itr++;
                continue;
            }
            if (_containsDigital == true) {
                // clear the slot usage for this waveform, if the manager only contains serdes patterns the slot
                // usage will be cleared by clearUserStorage below.
                std::map<int, std::vector<int>> slotUsage;
                userWave->getDataImage()->getSlotUsage(slotUsage);
                RuntimeManager::Reference().clearPatSlots(&slotUsage, true);
            }
	    delete userWave;
            _userWaveforms.erase(itr);
            itr = _userWaveforms.begin();
            numRemoved++;
        }
        else
            itr++;
    }
    if (numRemoved == numUserWaveforms) {
        // removed all waveforms clean up RuntimeManager
        _userWaveforms.clear();
        RuntimeManager::Reference().clearUserStorage();
    }

    return true;
}

//--------------------------------------------------------------------------------
Helios::UserSequence *DataManager::findSequence(const StringS &seqName) const
{
    std::string sName(static_cast<const char*>(seqName));
    Cosmos::Mutex::Lock lock(_mutex);
    SequenceMap::const_iterator itr(_userSequences.find(sName));
    if (itr == _userSequences.end()) return 0;
    return itr->second;
}

bool DataManager::addSequence(const StringS &seqName, const utl_IPinML &pins, bool digital)
{
    std::string name(static_cast<const char*>(seqName));
    Cosmos::Mutex::Lock lock(_mutex);
    SequenceMap::iterator itr(_userSequences.find(name));
    if (itr != _userSequences.end()) return false; // Cannot change / update an existing entry.
    _userSequences[name] = new UserSequence(name, pins, digital);
    return true;
}

bool DataManager::deleteSequence(const StringS &seqName)
{
    std::string name(static_cast<const char*>(seqName));
    Cosmos::Mutex::Lock lock(_mutex);
    SequenceMap::iterator itr(_userSequences.find(name));
    if (itr == _userSequences.end()) return false;
    UserSequence* userSeq = itr->second;
    if (userSeq->isDigitalData() == true) return false;

    RuntimeManager::Reference().deleteSequence(userSeq);  // Assure runtime removes all references.
    if (userSeq != NULL)
        delete userSeq;
    _userSequences.erase(itr);
    return true;
}

bool DataManager::deleteAllSequences() 
{
    if (_userSequences.empty()) return false;
    int numUserSeqs = _userSequences.size();
    int numRemoved = 0;
    SequenceMap::iterator itr = _userSequences.begin();
    while (itr != _userSequences.end()) {
	UserSequence* userSeq = itr->second;
	if (userSeq != NULL) {
            // only select Serdes Sequences
            if (userSeq->isDigitalData() == true) {
                itr++;
                continue;
            }
	    delete userSeq;
            _userSequences.erase(itr);
            itr = _userSequences.begin();
            numRemoved++;
        }
        else
            itr++;
    }

    if (numRemoved == numUserSeqs) {
        // removed all sequencesclean up RuntimeManager
        RuntimeManager::Reference().deleteSequence(0); // Assure runtime removes all references.
        _userSequences.clear();
    }

    return true;
}

//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
namespace {
    unsigned int getUDataUid() {
        static unsigned int _uidCount1(0);
        return ++_uidCount1;
    }
    unsigned int getByteAUid() {
        static unsigned int _uidCount2(0);
        return ++_uidCount2;
    }
}

UserData::UserData(const std::string &n, const utl_IPinML &p, bool digitalData):
    _uid(getUDataUid()), _name(n), _pins(p), _updateCnt(1), _digitalData(digitalData)
{
}

UserData::~UserData()
{
}

//--------------------------------------------------------------------------------
UserWaveform::UserWaveform(const std::string &n, const utl_IPinML &p, bool ds, UTL_SERDES_DATATYPE_ENUM dataType, bool digital):
    UserData(n,p, digital), _isDataset(ds), _dataType(dataType)
{
}

UserWaveform::~UserWaveform()
{
}

UTL_SERDES_DATASET *UserWaveform::getDataset(bool reportErr) const 
{
    UTL_SERDES_DATASET *wav(FindSerdesDataset(UTL_WAVEFORM_MANAGER::GetSERDESInstance(), getName().c_str(), reportErr));
    return wav;
}

UTL_WAVEFORM *UserWaveform::utlWaveform(bool reportErr) const 
{
    if (isDataset())
        return FindSerdesDataset(UTL_WAVEFORM_MANAGER::GetSERDESInstance(), getName().c_str(), reportErr);
    return FindSerdesWaveform(UTL_WAVEFORM_MANAGER::GetSERDESInstance(), getName().c_str(), reportErr);
}

void UserWaveform::buildImage(unsigned int symSize, const UTL::SerdesWaveletControlSettingsStruct &csets)
{
    if (_isDataset) {
        UTL_SERDES_DATASET *dset(getDataset());
        const char* builtIn(dset->GetBuiltInPattern());
        if ((builtIn != 0) && (builtIn[0] != 0)) 
            _image = new BuiltinPat(*this, builtIn, symSize, csets);
        else
            _image = new WaveImage(*this, symSize, csets);
    }
    else 
        _image = new WaveImage(*this, symSize, csets);
}



//--------------------------------------------------------------------------------
UserWaveformS1D::UserWaveformS1D(const std::string& n, const utl_IPinML& p, bool ds, const UTL::UnsignedS1D& d, bool digital):
    UserWaveform(n,p,ds, UTL_SERDES_S1D_DATA, digital),
    _userData(d)
{
}

UserWaveformS1D::~UserWaveformS1D()
{
}


//--------------------------------------------------------------------------------
UserWaveformM1D::UserWaveformM1D(const std::string& n, const utl_IPinML& p, bool ds, const UTL::UnsignedM1D& d, bool digital):
    UserWaveform(n,p,ds, UTL_SERDES_M1D_DATA, digital),
    _userData(d)
{
}

UserWaveformM1D::~UserWaveformM1D()
{
}


//--------------------------------------------------------------------------------
UserWaveformS2D::UserWaveformS2D(const std::string& n, const utl_IPinML& p, bool ds, const UTL::UnsignedS2D& d, bool digital):
    UserWaveform(n,p,ds, UTL_SERDES_S2D_DATA, digital),
    _userData(d)
{
}

UserWaveformS2D::~UserWaveformS2D()
{
}


//--------------------------------------------------------------------------------
UserWaveformM2D::UserWaveformM2D(const std::string& n, const utl_IPinML& p, bool ds, const UTL::UnsignedM2D& d, bool digital):
    UserWaveform(n,p,ds, UTL_SERDES_M2D_DATA, digital),
    _userData(d)
{
}

UserWaveformM2D::~UserWaveformM2D()
{
}


//--------------------------------------------------------------------------------
UserSequence::UserSequence(const std::string &n, const utl_IPinML &p, bool digital):
    UserData(n,p, digital), _isBuilding(true)
{

    _largestPgid = -1;
    utl_IPinMLIter pinItr;
    // Create resourceNum to pgid lookup. 
    for (SiteIter siter(LoadedSites.Begin()); !siter.End(); ++siter) {
        for ( pinItr = p.Begin(*siter); !pinItr.End(); pinItr++ ) {
            const utl_PinSRec& pinRec = (*pinItr);

            Core::SitelessHwResource sitelessRsc;
            sitelessRsc += SV3DResourceConverter(pinItr->GetTesterBusResourceItem()).getFirstResourceItem();
            int pgid = pinRec.GetPgid();
            _pgidToRsc[pgid] += sitelessRsc;

            const LTXC::Core::ResourceItem& sitelessRscItem = 	sitelessRsc.getFirstResourceItem();
            int rescNum = sitelessRscItem.getRsrcNum();
            if (pgid > _largestPgid)
                _largestPgid = pgid;
            _rescToPgid[rescNum] = pgid;
        }
    }
}

UserSequence::~UserSequence()
{
}

UTL_SERDES_SEQUENCE *UserSequence::getSequence(bool reportErr) const 
{
    UTL_SERDES_SEQUENCE *seq(FindSerdesSequence(UTL_WAVEFORM_MANAGER::GetSERDESInstance(), getName().c_str(), reportErr));
    return seq;
}

void UserSequence::endDefinition()
{
    if (!_isBuilding) {
        EV_String errorStr;
        errorStr.sprintf ("Sequence '%s' is not open for update.  Changes discarded.", getName().c_str());
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    }
    _isBuilding = false; // Initiate rebuild

    _waveTable.clear(); // First clear out any prior data.
    _image = 0;

    Helios::DataManager &dMgr(Helios::DataManager::Reference());
    UTL_SERDES_SEQUENCE *useq(getSequence());
    if (!useq) return; // Should not happen, but in Unit-test exceptions may return.

    HELIOS_DRIVER *dvr(HeliosDriverMrg::getInstance()->getHeliosDriver(getPins()));

    int numWaves(useq->GetWaveletCount());
    if (numWaves <= 0) {
        EV_String errorStr;
        errorStr.sprintf ("Empty %s sequence '%s' defined. Sequence discarded.",
                          dvr->GetDriverName(), getName().c_str());
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    }
    unsigned int symSize(useq->GetSymbolLength());
    for(int i(0); i < numWaves; ++i) {
        UTL_WAVELET *wlet(useq->GetWavelet(i));        
        UserWaveform *uwav(dMgr.findWaveform(wlet->GetWaveform()->GetName()));
        if (!uwav) {
            EV_String errorStr;
            errorStr.sprintf ("Waveform '%s' not found for sequence '%s' defined. %s Driver.",
                              wlet->GetWaveform()->GetName(), getName().c_str(),
                              dvr->GetDriverName());
            UTL_ReportError (UTL_ERR_INTERNAL, errorStr.getString(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return;
        }
        if (wlet->GetWaveform() != uwav->utlWaveform(false)) {
            EV_String errorStr;
            errorStr.sprintf ("Internal mismatch with waveform '%s' used in sequence '%s'. %s Driver.",
                              uwav->getName().c_str(), getName().c_str(),
                              dvr->GetDriverName());
            UTL_ReportError (UTL_ERR_INTERNAL, errorStr.getString(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return;
        }
        SerdesWaveletControlSettingsStruct &cset(uwav->isDataset()
                                                 ? static_cast<UTL_SERDES_DATASET_WAVELET*>(wlet)->GetSettings()
                                                 : static_cast<UTL_SERDES_WAVELET*>(wlet)->GetSettings());

        DataImagePtr dImage(uwav->getDataImage());
        if (!dImage.valid()) {
            uwav->buildImage(symSize, cset);
            dImage = uwav->getDataImage();
        }
        else if (dImage->getSymbolSize() != symSize) {
            EV_String errorStr;
            errorStr.sprintf ("Waveform '%s' for Sequence '%s', used with a different SymbolSize in another Sequence.\n  Request size %d, existing size %d.",
                              wlet->GetWaveform()->GetName(), getName().c_str(), symSize, dImage->getSymbolSize());
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return;
        }
        if (dImage->isContinuous() && (i != numWaves-1)) {
            EV_String errorStr;
            errorStr.sprintf ("Waveform '%s' is continuous. Found at index %d in Sequence '%s'.\n  Continuous is only allowed on last waveform in a sequence.",
                              wlet->GetWaveform()->GetName(), i, getName().c_str());
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return;
        }
        _waveTable.push_back(uwav);
    }

    if (_waveTable.size() == 1) // Sequence is 1 waveform, set to waveform image, no loadTable.
        _image = _waveTable[0]->getDataImage();
    else {
        bool lastWasSingle(false);
        uint64_t bitAccum(0), totalBits(0);
        ImageTable seqList, iTbl;
        DataImagePtr img;
        std::vector<std::string> imageDetailName; 
        std::vector<int> imageDetailLocation; 
        for(size_t i(0); i<_waveTable.size(); ++i) {
            UserWaveform *wav(_waveTable[i]);
            img = wav->getDataImage();
            imageDetailName.push_back(wav->getName());
            imageDetailLocation.push_back(seqList.size());

            uint64_t  numBits(img->getNumSymbols()*img->getSymbolSize()*img->getRequestRepeats());
            iTbl.push_back(img);
            bitAccum += numBits;
            totalBits += numBits;
	    lastWasSingle = false;
            if ((bitAccum % SV3_PatPageSize) == 0) { // Even multiple of SV3D pages, make a patternSegment.
                if (iTbl.size() > 1) {
                    seqList.push_back(new MergeImage(*this, iTbl, bitAccum, seqList.size()+1));
		    lastWasSingle = false;
                }
                else {
		    seqList.push_back(img);
		    lastWasSingle = true;
		}
                iTbl.clear();
                bitAccum = 0;
            }
        }

        if (!iTbl.empty()) { // Need to create last mergeImage
            seqList.push_back(new MergeImage(*this, iTbl, bitAccum, seqList.empty()?-1:0));
            if (iTbl.size() > 1)
                lastWasSingle = false;
            else
                lastWasSingle = true;
        }        

        if (!img->isContinuous()) {// Last element in sequence must be continuous. 
            imageDetailName.push_back("< ALL_ZERO RPT INF >");
            imageDetailLocation.push_back(seqList.size());
	    seqList.push_back(new BuiltinPat(*this, "ALL_ZERO"));
        }
        else if ((iTbl.size() > 1) || !lastWasSingle) {
            imageDetailName.push_back(imageDetailName[imageDetailName.size()-1]);
            imageDetailLocation.push_back(seqList.size());

            // Continuous last element needs it's own entry for continuous execution in HW.
            if ((img->getHwStorage() != 0) && (img->getHwStorage()->isBuiltin())) {
                iTbl.clear();                // Multi-element sequence ending with built-in must be expanded.
                iTbl.push_back(img);
                seqList.push_back(new MergeImage(*this, iTbl, (img->getNumSymbols()*img->getSymbolSize()*img->getRequestRepeats()), 0));
            }
            else { 
                seqList.push_back(img);
            }
        }

        if (seqList.size() > 12) {
            std::stringstream errorDetail;
            if (img->isContinuous()) {
                errorDetail << "Unable to load dataset/wavelet (s) for Sequence \"" << getName() << "\" on " << (dvr->GetDriverName());
                errorDetail << " instrument. The " << (dvr->GetDriverName()) << " instrument supports upto maximum of 12 memory locations.";
                errorDetail << " The sequence \"" << getName() << "\" requires " << (seqList.size()) << " memory locations.";
            }
            else {
                errorDetail << "Unable to load dataset/wavelet (s) for Sequence \"" << getName() << "\" on " << (dvr->GetDriverName());
                errorDetail << " instrument. The " << (dvr->GetDriverName()) << " instrument requires that the last entry of a multi dataset/wavelet";
                errorDetail << " sequence contain a RPT INF instruction. If the user does not terminate their sequence with a RPT INF instruction then the";
                errorDetail << " system will automatically add an ALL_ZERO pattern (with RPT INF) as the last entry. The combined sequence";
                errorDetail << " (of user data and ALL_ZERO pattern) requires " << (seqList.size()) << " memory locations. which exceeds the ";
                errorDetail << (dvr->GetDriverName()) << " limit of 12 memory locations.";
            }
            std::stringstream warningMsg;
            warningMsg << errorDetail.str();
            warningMsg << "\nDataset/Wavelet                  Allocated Memory location Id\n";
            warningMsg << "______________________________________________________________\n";
            for(unsigned int i(0); i < imageDetailName.size(); ++i) {
                warningMsg << std::setw(30) << std::left << imageDetailName[i] << "   ";
                if (imageDetailLocation[i]>=12)
                    warningMsg << std::setfill(' ') << std::setw(28) << "  ";
                else
                    warningMsg << std::setfill(' ') << std::setw(28) << std::right << imageDetailLocation[i];
                warningMsg << (imageDetailLocation[i]>=12 ? "   *** Error ***\n" : "\n");
            }
            UTL_ReportError (UTL_ERR_GENERIC_WARNING, warningMsg.str().c_str());

            std::stringstream errorMsg;
            errorMsg << errorDetail.str() << " See transcript for details.";
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorMsg.str().c_str());
            return;
        }

        _image = new SeqImage(*this, seqList, totalBits);
    }
}


// This method is used to add digital pattern data to a sequence. It is used by the HSI digital
// pattern system as an interface into the existing HSI2x pattern management classes
void UserSequence::addPatternData(const StringS& patName, 
                                  const utl_IPinML& pins,
                                  const UTL::UnsignedM2D& digPinData, 
                                  unsigned int loopCount,
                                  int subPatIndex, 
                                  bool firstInSeq,
                                  bool lastEntry,
                                  bool kap) 
{
    // 1 waveform per pattern, unless pattern contains loops, then 1 waveform per subPattern
    std::stringstream waveformNameStr;
    std::string waveformName;
    bool kapPat = kap;
    
    // The pattern name will be UTL_VOID when a KapPattern was cleared
    if (patName != UTL_VOID) {
    
        waveformNameStr << patName << "." << subPatIndex;
        waveformNameStr >> waveformName;
        StringS waveformNameS(waveformName.c_str());
        
        Helios::DataManager &dMgr(Helios::DataManager::Reference());
        
        UserWaveform *uwav = dMgr.findWaveform(waveformNameS);
        if (uwav == NULL) {
            dMgr.addWaveform(waveformNameS, false, DataManager::DRam, pins, digPinData, true); 
            uwav = dMgr.findWaveform(waveformNameS);
            if (uwav == NULL) throw;
        }
        
        if (firstInSeq) {
            _waveTable.clear(); // First clear out any prior data.
            _image = 0;
        }
        
        UTL::SerdesWaveletControlSettingsStruct cset;
        SetWaveletSettingsDefaults(cset);
        cset.WaveformName = waveformNameS;
        if (kap == false) 
            cset.Repeat = loopCount;
        else
            cset.Repeat = 0;
        
        
        
        DataImagePtr dImage(uwav->getDataImage());
        if (!dImage.valid()) {
            uwav->buildImage(32, cset);
            dImage = uwav->getDataImage(); 
        }

        _waveTable.push_back(uwav);
    } else if (kap == true)   {
        // removing a user kap pattern and replacing it with ALL_ZEROS
        if (_waveTable.size() > 1) {
            _waveTable.pop_back();
            kapPat = false;  // force the ALL_ZEROS pattern to be used as KAP
        }
    }
        
    if (lastEntry) {
        _isBuilding = false; // Initiate rebuild
        bool lastWasSingle(false);
        uint64_t bitAccum(0), totalBits(0);
        ImageTable seqList, iTbl;
        DataImagePtr img;
        std::vector<std::string> imageDetailName; 
        std::vector<int> imageDetailLocation; 
        for(size_t i(0); i<_waveTable.size(); ++i) {
            UserWaveform *wav(_waveTable[i]);
            img = wav->getDataImage();
            uint64_t  numBits(img->getNumSymbols()*img->getSymbolSize()*img->getRequestRepeats());
            totalBits += numBits;
            
            imageDetailName.push_back(wav->getName());
            imageDetailLocation.push_back(seqList.size()); 
            seqList.push_back(img);
        }
        
        if (kapPat == false) {
            // if not a user kap, the last pattern in the sequence is a ALL_ZERO repeat infinite
            imageDetailName.push_back("< ALL_ZERO RPT INF >");
            imageDetailLocation.push_back(seqList.size());
            seqList.push_back(new BuiltinPat(*this, "ALL_ZERO"));
        }
        
        if (seqList.size() > 12) {
            // error reported in HSI_PatternExec::Evaluate  should not get here
            return;
        }
        
        _image = new SeqImage(*this, seqList, totalBits);
    }
}



unsigned int UserSequence::getSymbolSize() const
{
    if (_image.valid()) 
        return _image->getSymbolSize();
    if (!_waveTable.empty() && (_waveTable[0]->getDataImage() != 0))
        return _waveTable[0]->getDataImage()->getSymbolSize();
    return 0;
}

unsigned int UserSequence::getBitSize() const
{
    if (_image.valid()) {
        unsigned long long numBits(_image->getSymbolSize());
        numBits *= _image->getNumSymbols();
        numBits *= _image->getRequestRepeats();
        if (numBits > 0xffffffff) return 0xffffffff;
        else return numBits;
    }
    return 0;
}

unsigned int UserSequence::calcSyncDuration() const {
    unsigned int sdur(getSymbolSize());
    unsigned int rep(1);

    Helios::DataImage *img(getDataImage());
    if (img) {
        sdur *= img->getNumSymbols();
        rep = img->isContinuous() ? 0 : img->getRequestRepeats();
    }
    unsigned int rdur(sdur);
    if (sdur < 2000) {
        if (!rep) rep = 4000 / sdur;
        rdur *= rep;
    }
    if (rdur > 5000) {
        if (rdur == sdur) return 5000; // Single sequence larger than 5k, use 5k as limit.

        rep = 5000 / sdur;
        rdur = rep * sdur; // Return a multiple of single sequence duration.
    }
    return rdur;
}

bool UserSequence::isLoaded(Core::HWContext &hwc) const
{
    if (_image.valid()) {
        Core::SitelessHwResource lanes(hwc.getResource());
        lanes &= SV3DResourceConverter(getPins().GetFilteredTesterBusResource());
        Core::HWContext::ResourcePusher pushit(hwc, lanes);
        return _image->isLoaded(hwc);
    }
    return false;
}

HwStorage *UserSequence::getHwStorage() const
{
    if (_image.valid()) 
        return _image->getHwStorage();
    return 0;
}

//--------------------------------------------------------------------------------
DataImage::DataImage():
    _symbolSize(0), _numSymbols(0), _refUid(0), _refUpCnt(0), _dirty(true)
{
}

DataImage::~DataImage()
{
}

const Helios::ImageTable &DataImage::nestedImages() const
{
    static ImageTable *emptyTbl(new ImageTable()); // Compiler assure 1-time thread safe allocation.
    return *emptyTbl; // Return ref to empty image Table.
}

void DataImage::setImageReference(const UserData &uDat, unsigned int symSize, unsigned int numSyms)  
{
    _refUid     = uDat.getUid();
    _refUpCnt   = uDat.getUpdateCnt();
    _symbolSize = symSize;
    _numSymbols = numSyms;
}

//--------------------------------------------------------------------------------
HwStorage::HwStorage(unsigned int ldRpts, const Cosmos::PooledString &n):
    _parName(n), _loadedRepeats(ldRpts), _lastHwUpdateCount(0)
{
}

HwStorage::~HwStorage()
{
}

Helios::UIntLaneMem *HwStorage::accessHwLaneIdMap()
{
    return &_hwLaneIdMap;
}

void HwStorage::initForStart(Core::HWContext &hwc, bool tx) const 
{
    Helios::RuntimeManager::Reference().waitForCommitDataRate(); // call this method before any SV3D register read/write
    if (tx)
        HelperMethods::writeUIntRMem(hwc, getHwLaneIdMap(), HELIOS::SV3D::TX_PAT_SELCT);
    else
        HelperMethods::writeUIntRMem(hwc, getHwLaneIdMap(), HELIOS::SV3D::BRT_PAT_SELCT);
}

//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
using Helios::BitImage;

BitImage::BitImage()
{
}

BitImage::~BitImage()
{
}

BitImage::BitImage(const BitImage &rhs):
    _arrPtr(rhs._arrPtr) // Reference rhs image.
{
}

BitImage &BitImage::operator=(const BitImage &rhs)
{
    _arrPtr = rhs._arrPtr; // Reference rhs image.
    return *this;
}

BitImage::BitImage(Cosmos::ArrayOfOctet &arr, unsigned int numBits):
    _arrPtr(new BitImage::ByteArray(arr, numBits)) // Take ownership of array data.
{
}

const BitImage &BitImage::nullImage() 
{
    static BitImage *nullImage(new BitImage);
    return *nullImage;
}

void BitImage::assign(Cosmos::ArrayOfOctet &arr, unsigned int numBits)
{
    _arrPtr = new Helios::BitImage::ByteArray(arr, numBits); // Take ownership of array data.
}

bool BitImage::operator==(const BitImage &rhs) const
{
    if (!_arrPtr.valid() || !rhs._arrPtr.valid()) return false;
    return _arrPtr->compare(rhs._arrPtr->data(), rhs._arrPtr->validBits());
}

bool BitImage::operator<(const BitImage &rhs) const
{
    if (!_arrPtr.valid())     return true;
    if (!rhs._arrPtr.valid()) return false;
    if (_arrPtr->getUid()    == rhs._arrPtr->getUid())    return false; // Same object, we are not <.
    if (_arrPtr->validBits() <  rhs._arrPtr->validBits()) return true;
    if (_arrPtr->validBits() != rhs._arrPtr->validBits()) return false;
    int chkSize((_arrPtr->validBits()+7) / 8);
    const Cosmos::ConstArrayOfOctet &data(_arrPtr->data());
    const Cosmos::ConstArrayOfOctet &rdat(rhs._arrPtr->data());
    if (data.size() < chkSize) return true;  // Should not happen, but crash protect.
    if (rdat.size() < chkSize) return false; // Should not happen, but crash protect.
    int diff(0);
    for(int i(0); diff==0 && i<chkSize; ++i) 
        diff = ((int)data[i]) - ((int)rdat[i]);
    return diff < 0;
}

bool BitImage::compare(const Cosmos::ConstArrayOfOctet &rhs, unsigned int numBits) const
{
    if (!_arrPtr.valid()) return false;
    return _arrPtr->compare(rhs, numBits);
}

bool BitImage::compareAndMergeIfSame(const BitImage &rhs, bool doMerge) const
{
    if (!_arrPtr.valid() || !rhs._arrPtr.valid()) return false;
    if (!_arrPtr->compare(rhs._arrPtr->data(), rhs._arrPtr->validBits())) return false;
    if (doMerge) _arrPtr = rhs._arrPtr; // We are same, merge to be same object.
    return true;
}

const Cosmos::ConstArrayOfOctet &BitImage::get() const
{
    static Cosmos::ConstArrayOfOctet *nullBits(new Cosmos::ConstArrayOfOctet);
    if (!_arrPtr.valid()) return *nullBits;
    return _arrPtr->data();
}

unsigned int BitImage::validBits() const
{
    if (!_arrPtr.valid()) return 0;
    return _arrPtr->validBits();
}

unsigned int BitImage::getUid() const
{
    if (!_arrPtr.valid()) return 0;
    return _arrPtr->getUid();
}

BitImage::ByteArray::ByteArray(Cosmos::ArrayOfOctet &rhs, unsigned int numBits):
    _uid(getByteAUid()), _validBits(numBits)
{
    if (rhs.ownsBuffer()) _array.take(rhs); // Take ownership when possible. (WaveImage).
    else _array = rhs; // Else make copy (MergeImage build-up).
    unsigned abits(rhs.size()*8);
    if (numBits > abits)
        _validBits = abits; // Crash protection
}

BitImage::ByteArray::~ByteArray()
{
}

bool BitImage::ByteArray::compare(const Cosmos::ConstArrayOfOctet &rhs, unsigned int numBits) const
{
    if (_validBits != numBits)   return false;
    if (_array.getBuffer() == 0) return false;
    if (_array.getBuffer() == rhs.getBuffer()) return true;
    int chkSize((_validBits+7) / 8);
    if (rhs.size() < chkSize) return false;
    for(int i(0); i < chkSize; ++i)
        if (_array[i] != rhs[i]) return false;
    return true; // All the same to get here.
}

namespace LTXC { namespace Helios {
        std::ostream &operator<<(std::ostream &str, const BitImage &rhs) {
            if (rhs._arrPtr.valid()) {
                int sx(rhs._arrPtr->data().size());
                str<<std::dec<<" BitArray:Size="<<sx<<" ValidBits="<<rhs.validBits()
                   <<std::hex<<std::setfill('0');
                if (sx > 32) sx = 32;
                const char *sep=" Data=";
                for(int i(0); i<sx; ++i, sep=(i%4?"":" ")) 
                    str<<sep<<std::setw(2)<<((int)rhs._arrPtr->data()[i]);
                int x(rhs.validBits()/8);
                if (x >= sx) {
                    int e((rhs.validBits()+7)/8);
                    x = e-32;
                    if (x > sx) sep=" ... ";
                    else x = sx;
                    for( ; x<e; ++x, sep=(x%4?"":" ")) 
                        str<<sep<<std::setw(2)<<((int)rhs._arrPtr->data()[x]);
                }
                str<<std::dec<<std::setfill(' ')
                   <<std::endl;
            }
            else str<<"NotValid";
            return str;
        }
    }
}

//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
namespace {
    // Separate extractors base of input data handling: 
    //  D8  = Extract 4symbols per 32bit word
    //  D16 = Extract 2symbols per 32bit word
    //  D32 = Extract 1symbol  per 32bit word
    //  Dn  = Extract 1symbol  per n-32bit words

    // LSB order extractors.
    const unsigned char LsbMsbSwap[256] = { // LSB order=index to Msb order value.
        0x00, 0x80, 0x40, 0xC0, 0x20, 0xA0, 0x60, 0xE0, 0x10, 0x90, 0x50, 0xD0, 0x30, 0xB0, 0x70, 0xF0,
        0x08, 0x88, 0x48, 0xC8, 0x28, 0xA8, 0x68, 0xE8, 0x18, 0x98, 0x58, 0xD8, 0x38, 0xB8, 0x78, 0xF8,
        0x04, 0x84, 0x44, 0xC4, 0x24, 0xA4, 0x64, 0xE4, 0x14, 0x94, 0x54, 0xD4, 0x34, 0xB4, 0x74, 0xF4,
        0x0C, 0x8C, 0x4C, 0xCC, 0x2C, 0xAC, 0x6C, 0xEC, 0x1C, 0x9C, 0x5C, 0xDC, 0x3C, 0xBC, 0x7C, 0xFC,
        0x02, 0x82, 0x42, 0xC2, 0x22, 0xA2, 0x62, 0xE2, 0x12, 0x92, 0x52, 0xD2, 0x32, 0xB2, 0x72, 0xF2,
        0x0A, 0x8A, 0x4A, 0xCA, 0x2A, 0xAA, 0x6A, 0xEA, 0x1A, 0x9A, 0x5A, 0xDA, 0x3A, 0xBA, 0x7A, 0xFA,
        0x06, 0x86, 0x46, 0xC6, 0x26, 0xA6, 0x66, 0xE6, 0x16, 0x96, 0x56, 0xD6, 0x36, 0xB6, 0x76, 0xF6,
        0x0E, 0x8E, 0x4E, 0xCE, 0x2E, 0xAE, 0x6E, 0xEE, 0x1E, 0x9E, 0x5E, 0xDE, 0x3E, 0xBE, 0x7E, 0xFE,
        0x01, 0x81, 0x41, 0xC1, 0x21, 0xA1, 0x61, 0xE1, 0x11, 0x91, 0x51, 0xD1, 0x31, 0xB1, 0x71, 0xF1,
        0x09, 0x89, 0x49, 0xC9, 0x29, 0xA9, 0x69, 0xE9, 0x19, 0x99, 0x59, 0xD9, 0x39, 0xB9, 0x79, 0xF9,
        0x05, 0x85, 0x45, 0xC5, 0x25, 0xA5, 0x65, 0xE5, 0x15, 0x95, 0x55, 0xD5, 0x35, 0xB5, 0x75, 0xF5,
        0x0D, 0x8D, 0x4D, 0xCD, 0x2D, 0xAD, 0x6D, 0xED, 0x1D, 0x9D, 0x5D, 0xDD, 0x3D, 0xBD, 0x7D, 0xFD,
        0x03, 0x83, 0x43, 0xC3, 0x23, 0xA3, 0x63, 0xE3, 0x13, 0x93, 0x53, 0xD3, 0x33, 0xB3, 0x73, 0xF3,
        0x0B, 0x8B, 0x4B, 0xCB, 0x2B, 0xAB, 0x6B, 0xEB, 0x1B, 0x9B, 0x5B, 0xDB, 0x3B, 0xBB, 0x7B, 0xFB,
        0x07, 0x87, 0x47, 0xC7, 0x27, 0xA7, 0x67, 0xE7, 0x17, 0x97, 0x57, 0xD7, 0x37, 0xB7, 0x77, 0xF7,
        0x0F, 0x8F, 0x4F, 0xCF, 0x2F, 0xAF, 0x6F, 0xEF, 0x1F, 0x9F, 0x5F, 0xDF, 0x3F, 0xBF, 0x7F, 0xFF };

    void extractD8Lsb(Cosmos::ArrayOfOctet &bitImage, unsigned int symSize, unsigned int numSyms, const unsigned char* symData) {
        union {
            unsigned char  btbl[2]; // Insert on byte1, extract on byte0
            unsigned short whole;   // Shift on whole image.
        } splitter;
        splitter.whole = 0;
        unsigned char *byteArr(bitImage.getBuffer());
        unsigned int numBits(symSize * numSyms);
        unsigned int genBits(0);
        splitter.btbl[1] = symData[0]; // Initialize with the first symbol value.
        unsigned int validBits(0);
        unsigned int spaceBits(0);
        unsigned int symIdx(1);
        int shift(symSize);
        while (true) {
            splitter.whole >>= shift;
            validBits += shift;
            spaceBits += shift;            
            if (validBits >= 8) {
                *byteArr++ = LsbMsbSwap[splitter.btbl[0]]; // Extract shifter bits 0-7.
                genBits   += 8;
                if (genBits >= numBits) break;
                validBits -= 8;
            }
            if (spaceBits >= symSize) {
                spaceBits = 0;
                shift     = symSize;
                if (symIdx < numSyms)
                    splitter.btbl[1] = symData[symIdx++];
                else splitter.btbl[1] = 0;
            }
            else shift = symSize - spaceBits; // Align for insertion.

            if ((validBits+shift) > 8)  // Align for extraction
                shift = 8 - validBits;
        }
    }

    void extractD16Lsb(Cosmos::ArrayOfOctet &bitImage, unsigned int symSize, unsigned int numSyms, const unsigned short* symData) {
        union {
            unsigned char  btbl[4]; // Extract on byte1, bits 15-8
            unsigned short wtbl[2]; // Insert  on word1, bits 31-16
            unsigned int   whole;   // Shift on whole image.
        } splitter;
        splitter.whole = 0;
        unsigned char *byteArr(bitImage.getBuffer());
        unsigned int numBits(symSize * numSyms);
        unsigned int genBits(0);
        splitter.wtbl[1] = symData[0]; // Initialize with the first symbol value.
        unsigned int validBits(0);
        unsigned int spaceBits(0);
        unsigned int symIdx(1);
        int shift(8);
        while(true) {
            splitter.whole >>= shift;
            validBits += shift;
            spaceBits += shift;            
            if (validBits >= 8) {
                *byteArr++ = LsbMsbSwap[splitter.btbl[1]]; // Extract shifter bits 8-15.
                genBits   += 8;
                if (genBits >= numBits) break;
                validBits -= 8;
            }
            if (spaceBits >= symSize) {
                spaceBits = 0;
                shift     = symSize;
                if (symIdx < numSyms)
                    splitter.wtbl[1] = symData[symIdx++];
                else splitter.wtbl[1] = 0;
            }
            else shift = symSize - spaceBits; // Align for insertion.

            if ((validBits+shift) > 8)  // Align for extraction
                shift = 8 - validBits;
        }
    }

    void extractD32Lsb(Cosmos::ArrayOfOctet &bitImage, unsigned int symSize, unsigned int numSyms, const unsigned int* symData) {
        union {
            unsigned char btbl[8];    // Extract on byte3, bits 31-24
            unsigned int  itbl[2];    // Insert on int[1] bits 63-32
            unsigned long long whole; // Shift on whole image.
        } splitter;
        splitter.whole = 0;
        unsigned char *byteArr(bitImage.getBuffer());
        unsigned int numBits(symSize * numSyms);
        unsigned int genBits(0);
        splitter.itbl[1] = symData[0]; // Initialize with the first symbol value.
        unsigned int validBits(0);
        unsigned int spaceBits(0);
        unsigned int symIdx(1);
        int shift(8);
        while(true) {
            splitter.whole >>= shift;
            validBits += shift;
            spaceBits += shift;            
            if (validBits >= 8) {
                *byteArr++ = LsbMsbSwap[splitter.btbl[3]]; // Extract shifter bits 31-24;
                genBits   += 8;
                if (genBits >= numBits) break;
                validBits -= 8;
            }
            if (spaceBits >= symSize) {
                spaceBits = 0;
                shift     = symSize;
                if (symIdx < numSyms)
                    splitter.itbl[1] = symData[symIdx++];
                else splitter.itbl[1] = 0;
            }
            else shift = symSize - spaceBits; // Align for insertion.

            if ((validBits+shift) > 8)  // Align for extraction
                shift = 8 - validBits;
        }
    }

    void extractDnLsb(Cosmos::ArrayOfOctet &bitImage, unsigned int symSize, unsigned int numSyms, const unsigned int *symData) {
        union {
            unsigned char btbl[8];    // Extract on byte3,   bits 24-31
            unsigned int  itbl[2];    // Insert on 2nd word, bits 32-63
            unsigned long long whole; // Shift on whole image.
        } splitter;
        unsigned char *byteArr(bitImage.getBuffer());
        unsigned int numBits(symSize * numSyms);
        unsigned int genBits(0);

        unsigned int wordInc((symSize + 31)/32);
        int wordOffs(0);
        splitter.itbl[1] = symData[wordOffs++]; // Initialize with LSW of the first symbol.
        int shift(8);
        unsigned int validBits(0);
        unsigned int spaceBits(0);
        unsigned int symIdx(0);
        unsigned int dBits(32);
        while(true) {
            splitter.whole >>= shift;
            validBits += shift;
            spaceBits += shift;            
            if (validBits >= 8) {
                *byteArr++ = LsbMsbSwap[splitter.btbl[3]]; // Extract shifter bits 31-24;
                genBits   += 8;
                if (genBits >= numBits) break;
                validBits -= 8;
            }
            if (spaceBits >= dBits) {
                dBits     = 32; // Default next data word for 32bits.
                if (symIdx < numSyms) {
                    splitter.itbl[1] = symData[(symIdx*wordInc) + wordOffs++];
                    if (wordOffs >= (int)wordInc) {
                        symIdx++; // Move to next symbol
                        wordOffs = 0;
                        dBits = symSize % 32; // NumBits in MSW of symbol
                        if (dBits == 0) dBits = 32;
                    }
                }
                else splitter.itbl[1] = 0;
                spaceBits = 0; // Space bits have been consumed.
                shift     = dBits; // Shift for next data word size.
            }
            else shift = dBits - spaceBits; // Align for insertion.

            if ((validBits+shift) > 8) 
                shift = 8 - validBits;
        }
    }
}

using Helios::WaveImage;
using Helios::MergeImage;
using Helios::SeqImage;
namespace {
  // lanes must be pushed into hwc by a caller
  bool verifyHwStore(Core::HWContext &hwc, Helios::HwStorage *hstr, const Helios::ImageLaneMem &image, Helios::RuntimeManager::PatType ptype) {
        // FIXME:: optimize for lastUpdateCount so scan is not needed each time
        for(Helios::ImageLaneMem::iterator imgLaneItr(image.findPerValue(hwc.getResource())); !imgLaneItr.atEnd(); ++imgLaneItr) {
            for(Core::SegmentRsrcIter segLaneItr(imgLaneItr.getResource()); !segLaneItr.atEnd(); ++segLaneItr) {
                Helios::RuntimeManager::PatternStore *pstr
                    (Helios::RuntimeManager::Reference().getPatStore(segLaneItr.getRegisterBus().getUid(), ptype));
                if (!pstr) return false; // If no patternStore, image cannot be loaded.

                Helios::UIntLaneMem::iterator idItr(hstr->getHwLaneIdMap().find(*segLaneItr));
                if (idItr.atEnd()) 
                    return false; // Image not loaded if no hwLaneIdMap

                if (!pstr->checkAndMarkLoaded(idItr.data(), imgLaneItr.data()))
                    return false; // Image not loaded if check fails
            }
        }
        return true;
    }
    // Bit copy from the src to dest array, bits are msb aligned in both buffers.
    void bitCopy(Cosmos::ArrayOfOctet &dest, const Cosmos::ConstArrayOfOctet &src, int dbits, int sbits) {
        if ((dbits + sbits) > dest.size()*8) return; // Crash protect.
        union {
            unsigned char  btbl[2]; // Extract on byte1, bits 15-8
            unsigned short whole;   // Shift and insert on whole image.
        } splitter;

        const unsigned char *srcPtr(src.getBuffer());
        unsigned char *dstPtr(&dest[dbits/8]);
        unsigned int genBits(0);
        unsigned int needBits(sbits);
        unsigned int spaceBits(0);
        unsigned int validBits(dbits%8);
        int shift(8);
        if (validBits) {
            splitter.whole = *dstPtr; // Initialize shifter with remainder byte.
            splitter.whole >>= 8-validBits; // Align to lsb.
            needBits += validBits;
        }
        else {
            splitter.whole = *srcPtr++; // Initialize shifter with first src byte;
            sbits    -= 8;
            validBits = 8;
        }

        while (true) {
            splitter.whole <<= shift;
            validBits += shift;
            spaceBits += shift;            
            if (validBits >= 16) {
                *dstPtr++ = splitter.btbl[1]; // Extract shifter bits 16-8.
                genBits   += 8;
                if (genBits >= needBits) break;
                validBits -= 8;
            }
            if (spaceBits >= 8) {
                spaceBits = 0;
                shift     = 8;
                if (sbits > 0) {
                    splitter.whole |= *srcPtr++;
                    sbits -= 8;
                }
            }
            else shift = 8 - spaceBits; // Align for insertion.

            if ((validBits+shift) > 16)  // Align for extraction
                shift = 16 - validBits;
        }
    }

    void zeroPad(Cosmos::ArrayOfOctet &dest, int dbits) {
        int padBits((dest.size()*8) - dbits);
        if (padBits) {
            unsigned char *dstPtr(&dest[dbits/8]);
            int remBits(dbits%8);
            if (remBits) {
                unsigned char data(*dstPtr);
                data >>= 8-remBits;
                data <<= remBits; // left shift assures pad bits are zero.
                padBits -= remBits;
            }
            for( ; padBits > 0; padBits-=8) 
                *dstPtr++ = 0;
        }
    }
}

WaveImage::WaveImage(const UserWaveform &p, unsigned int symSize, const UTL::SerdesWaveletControlSettingsStruct &cset):
    _parent(p), _numRepeats(1)
{

    Cosmos::CpuTickTime stim;
    UTL_SERDES_DATATYPE_ENUM dataType = p.getDataType();
    switch (dataType) {
    case UTL_SERDES_S1D_DATA: 
        {
            const UserWaveformS1D& data = dynamic_cast<const UserWaveformS1D&>(p);
        buildBitImageS1D(data, symSize, cset);
        break;
        }
    case UTL_SERDES_M1D_DATA:
        {
            const UserWaveformM1D& data = dynamic_cast<const UserWaveformM1D&>(p);
        buildBitImageM1D(data, symSize, cset);
        break;
        }
    case UTL_SERDES_S2D_DATA:
        {
            const UserWaveformS2D& data = dynamic_cast<const UserWaveformS2D&>(p);
        buildBitImageS2D(data, symSize, cset);
        break;
        }
    case UTL_SERDES_M2D_DATA:
        {
            const UserWaveformM2D& data = dynamic_cast<const UserWaveformM2D&>(p);
        buildBitImageM2D(data, symSize, cset);
        break;
        }
    default:
        break;
    }


}

WaveImage::~WaveImage()
{
}    



bool WaveImage::getBitImageSizeData(bool isDataset, unsigned int symSize, unsigned int& numSym, unsigned int& patSize, const UTL::SerdesWaveletControlSettingsStruct &cset)
{
    if (symSize <= 16) numSym *= 2;      // 2 symbols per 32bit word when 16bits or less.
    if (symSize <=  8) numSym *= 2;      // 4 symbols per 32bit word when  8bits or less.
    if (cset.SymbolCount > 0 && cset.SymbolCount < ((int)numSym)) numSym = cset.SymbolCount; // let SymbolCount truncate patData numSyms.

    if (numSym <= 0) {
        EV_String errorStr;
        errorStr.sprintf ("%s '%s' no Symbol data given.",
                          (isDataset ?"Dataset":"Wavelet"), static_cast<const char*>(cset.WaveformName));
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return true;
    }
    else if (cset.SymbolCount > 0 && ((cset.SymbolCount % numSym) != 0))  {
        EV_String errorStr;
        errorStr.sprintf ("%s '%s' symbol count is not a multiple of the patternData. SymbolCount= %d, PatternSymbols= %d",
                          (isDataset ? "Dataset":"Wavelet"), static_cast<const char*>(cset.WaveformName),
                          cset.SymbolCount, numSym);
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return true;
    }
    // _numRepeats == 0 if continuous
    if (cset.SymbolCount > 0) _numRepeats = (cset.SymbolCount * cset.Repeat) / numSym;
    else _numRepeats = cset.Repeat;
    if ((_numRepeats == 0) && (cset.Repeat == 1)) _numRepeats = 1;

    if (dbgPrintUsr)
        std::cout<<" UserWaveform buildImage: "<<cset.WaveformName
                 <<" Rpt:"<<cset.Repeat
                 <<" Sub:"<<cset.Subrate
                 <<" Sync:"<<cset.Sync<<" "<<cset.SyncDetected
                 <<" SymCount:"<<cset.SymbolCount
                 <<" Seed:"<<cset.SeedValue
                 <<" KeepAlive:"<<cset.KeepAlive<<" "<<cset.KeepAliveDetected
                 <<" SymA:"<<cset.SymbolAddress
                 <<" Loop:"<<cset.LoopNumber
                 <<" End:"<<cset.EndLoop
                 <<" PatData Syms:"<<numSym
                 <<" SymSize:"<<symSize
                 <<" PatSize :"<<patSize
                 <<std::endl;

    patSize = numSym * symSize;
    uint64_t patSizeBits =numSym * symSize;

    
    if (patSizeBits > 4294967296) {
        EV_String errorStr;


        errorStr.sprintf ("%s '%s' requires %d data bits which exceeds the maximum size of 4294967296 bits",
                          (isDataset ? "Dataset":"Wavelet"), static_cast<const char*>(cset.WaveformName),
                          patSizeBits);
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return true;
    }

    if (dbgPrintUsr)
        std::cout<<" UserWaveform buildImage: "<<cset.WaveformName
                 <<" Rpt:"<<cset.Repeat
                 <<" Sub:"<<cset.Subrate
                 <<" Sync:"<<cset.Sync<<" "<<cset.SyncDetected
                 <<" SymCount:"<<cset.SymbolCount
                 <<" Seed:"<<cset.SeedValue
                 <<" KeepAlive:"<<cset.KeepAlive<<" "<<cset.KeepAliveDetected
                 <<" SymA:"<<cset.SymbolAddress
                 <<" Loop:"<<cset.LoopNumber
                 <<" End:"<<cset.EndLoop
                 <<" PatData Syms:"<<numSym
                 <<" SymSize:"<<symSize
                 <<" PatSize :"<<patSize
                 <<std::endl;

    return false;
}

void WaveImage::copyDataToLaneRsrc(const Core::SitelessHwResource& pinRsc, const unsigned int *udat, unsigned imageBytes, unsigned int symSize, unsigned int numSym, unsigned int patSize)
{

    Cosmos::ArrayOfOctet barr;
            barr.resize(imageBytes); // Alloc a new array (always needed).
            if      (symSize <=  8) extractD8Lsb (barr, symSize, numSym, (const unsigned char*)  udat);
            else if (symSize <= 16) extractD16Lsb(barr, symSize, numSym, (const unsigned short*) udat);
            else if (symSize <= 32) extractD32Lsb(barr, symSize, numSym, udat);
            else                    extractDnLsb (barr, symSize, numSym, udat);
    _imageLaneMap.assign(pinRsc, BitImage(barr, patSize));
            barr.clear(); // Release reference to prior buffer.

}

void WaveImage::printBuildBitImageTimes(const Cosmos::CpuTickTime& stim,  double extractTime, unsigned int numCounts, unsigned int symSize, unsigned int numSym)
{
        Cosmos::CpuTickTime etim;
        std::cout<<" ImageBuildTime:"<<Cosmos::SecondsValue(etim.time(stim))
                 <<" Extract:"<<Cosmos::SecondsValue(extractTime)
                 <<" = "<<numCounts<<" * "<<Cosmos::SecondsValue(extractTime/numCounts)
                 <<" SymSize * NumSyms = "<<symSize<<" "<<numSym
                 <<std::endl;
        printInfo(std::cout);
    }


void WaveImage::buildBitImageS1D(const UserWaveformS1D &p, unsigned int symSize, const UTL::SerdesWaveletControlSettingsStruct &cset)
{
    const UTL::UnsignedS1D &usrData(p.getUserData());

    int symIdx((symSize+31)/32); // Symbol index size. Eg. PCIe3 130bit symbol = 5elements per symbol.
    unsigned int numSym(usrData.GetSize() / symIdx); // Dim1 is array length (common for all pins);
    unsigned int patSize = 0;
    bool error = getBitImageSizeData(p.isDataset(), symSize, numSym, patSize, cset);
    if (error) return;

    utl_IPinML pins(p.getPins());
    utl_IPinMLIter        piter;

    // create a SitelessHwResource  add resources for each loaded site and pin to this resource, all
    // the sites and pins have the same value, thus only call assign once per pin with the combined resources
    // for that pin.
    Core::SitelessHwResource pinRsc;
    for (SiteIter siter(ActiveSites.Begin()); !siter.End(); ++siter) {
        for(piter = pins.Begin(*siter); !piter.End(); ++piter) {
            pinRsc += SV3DResourceConverter(piter->GetTesterBusResourceItem()).getFirstResourceItem();
        }
    }


    Cosmos::CpuTickTime stim;
    setImageReference(p, symSize, numSym); // Image ref based strictly on the pattern data.

    unsigned imageBytes((patSize+7)/8);
    const unsigned *udat, *spptr;
    unsigned int numCounts(0);
    double extractTime(0);
    // Get the pointers to the S2D result 
    usrData.GetPointers(udat, spptr);

        
    Cosmos::CpuTickTime tim1;
    WaveImage::copyDataToLaneRsrc(pinRsc, udat, imageBytes, symSize, numSym, patSize);
    Cosmos::CpuTickTime tim2;
    extractTime += tim2.time(tim1);
    numCounts++;

    if (dbgPrintUsr) 
        printBuildBitImageTimes(stim,  extractTime, numCounts, symSize, numSym);

}

void WaveImage::buildBitImageM1D(const UserWaveformM1D &p, unsigned int symSize, const UTL::SerdesWaveletControlSettingsStruct &cset)
{
    const UTL::UnsignedM1D &usrData(p.getUserData());

    int symIdx((symSize+31)/32); // Symbol index size. Eg. PCIe3 130bit symbol = 5elements per symbol.
    unsigned int numSym(usrData.GetSize() / symIdx); // Dim1 is array length (common for all pins);
    unsigned int patSize = 0;
    bool error = getBitImageSizeData(p.isDataset(), symSize, numSym, patSize, cset);
    if (error) return;

    utl_IPinML pins(p.getPins());
    utl_IPinMLIter        piter;

    // create a map of site to Core::SitelessHwResource, add resources for all the pins on each loaded site
    // Each site has the save value per pin, but the sites values could be different.
    std::map<SITE, Core::SitelessHwResource> pinRscMap;
    for (SiteIter siter(ActiveSites.Begin()); !siter.End(); ++siter) {
        for(piter = pins.Begin(*siter); !piter.End(); ++piter) {
            Core::SitelessHwResource pinRsc;
            pinRsc += SV3DResourceConverter(piter->GetTesterBusResourceItem()).getFirstResourceItem();
            pinRscMap[*siter] += pinRsc;
        }
    }


    Cosmos::CpuTickTime stim;
    setImageReference(p, symSize, numSym); // Image ref based strictly on the pattern data.

    unsigned imageBytes((patSize+7)/8);
    const unsigned *stptr, *spptr;
    unsigned int numCounts(0);
    double extractTime(0);

    for (SiteIter siter(ActiveSites.Begin()); !siter.End(); ++siter) {
        Core::SitelessHwResource& pinRsc = pinRscMap[*siter];
        const UnsignedS1D data_ref(usrData[*siter]);
    	data_ref.GetPointers(stptr, spptr);
        
        Cosmos::CpuTickTime tim1;
        const unsigned int *udat(stptr);
        WaveImage::copyDataToLaneRsrc(pinRsc, udat, imageBytes, symSize, numSym, patSize);
        Cosmos::CpuTickTime tim2;
        extractTime += tim2.time(tim1);
        numCounts++;
    }

    if (dbgPrintUsr) 
        printBuildBitImageTimes(stim,  extractTime, numCounts, symSize, numSym);

}

void WaveImage::buildBitImageS2D(const UserWaveformS2D &p, unsigned int symSize, const UTL::SerdesWaveletControlSettingsStruct &cset)
{

    const UTL::UnsignedS2D &usrData(p.getUserData());

    int symIdx((symSize+31)/32); // Symbol index size. Eg. PCIe3 130bit symbol = 5elements per symbol.
    unsigned int numSym(usrData.GetSize(1) / symIdx); // Dim1 is array length (common for all pins);
    unsigned int patSize = 0;
    bool error = getBitImageSizeData(p.isDataset(), symSize, numSym, patSize, cset);
    if (error) return;

    utl_IPinML pins(p.getPins());
    utl_IPinMLIter        piter;

    // create a map of pinIndex to Core::SitelessHwResource, add resources for each loaded site, all
    // the sites have the same value, thus only call assign once per pin with the combined resources
    // for that pin.
    std::map<int, Core::SitelessHwResource> pinRscMap;
    for (SiteIter siter(ActiveSites.Begin()); !siter.End(); ++siter) {
        for(piter = pins.Begin(*siter); !piter.End(); ++piter) {
            Core::SitelessHwResource pinRsc;
            pinRsc += SV3DResourceConverter(piter->GetTesterBusResourceItem()).getFirstResourceItem();
            int pinIndex = piter->GetPinIndex();
            pinRscMap[pinIndex] += pinRsc;
        }
    }


    Cosmos::CpuTickTime stim;
    setImageReference(p, symSize, numSym); // Image ref based strictly on the pattern data.

    unsigned imageBytes((patSize+7)/8);
    const unsigned *stptr, *spptr;
    int value_dim = usrData.GetSize(1);
    unsigned int numCounts(0);
    double extractTime(0);
    // Get the pointers to the S2D result 
    usrData.GetPointers(stptr, spptr);

    std::map<int, Core::SitelessHwResource>::iterator pinRscMapIter;
    for (pinRscMapIter = pinRscMap.begin(); pinRscMapIter != pinRscMap.end(); pinRscMapIter++) {
        int pinIndex = pinRscMapIter->first;
        Core::SitelessHwResource& pinRsc = pinRscMapIter->second;
        Cosmos::CpuTickTime tim1;
        const unsigned int *udat(stptr + value_dim * pinIndex);
        WaveImage::copyDataToLaneRsrc(pinRsc, udat, imageBytes, symSize, numSym, patSize);
        Cosmos::CpuTickTime tim2;
        extractTime += tim2.time(tim1);
        numCounts++;
    }

    if (dbgPrintUsr) 
        printBuildBitImageTimes(stim,  extractTime, numCounts, symSize, numSym);

}

void WaveImage::buildBitImageM2D(const UserWaveformM2D &p, unsigned int symSize, const UTL::SerdesWaveletControlSettingsStruct &cset)
{
    const UTL::UnsignedM2D &usrData(p.getUserData());

    int symIdx((symSize+31)/32); // Symbol index size. Eg. PCIe3 130bit symbol = 5elements per symbol.
    unsigned int numSym(usrData.GetSize(1) / symIdx); // Dim1 is array length (common for all pins);
    unsigned int patSize = 0;
    bool error = getBitImageSizeData(p.isDataset(), symSize, numSym, patSize, cset);
    if (error) return;
    bool digitalData = getUserData().isDigitalData();

    Cosmos::CpuTickTime stim;
    setImageReference(p, symSize, numSym); // Image ref based strictly on the pattern data.

    unsigned imageBytes((patSize+7)/8);
    utl_IPinML pins(p.getPins());
    utl_IPinMLIter        piter;
    const unsigned *stptr, *spptr;
    int value_dim = usrData.GetSize(1);
    unsigned int numCounts(0);
    double extractTime(0);
    for (SiteIter siter(ActiveSites.Begin()); !siter.End(); ++siter) {
        const UnsignedS2D data_ref(usrData[*siter]);
    	data_ref.GetPointers(stptr, spptr);
        int pinIndex = 0;
        for(piter = pins.Begin(*siter); !piter.End(); ++piter) {
            Cosmos::CpuTickTime tim1;

            int pIndex = (digitalData) ? pinIndex : piter->GetPinIndex();
            // piter->GetPinIndex() returns the index in the PinGroup before the Null pins have been removed
            // for digital data  userData does not include Nullpins so GetPinIndex does not give the correct value. The pinIndex
            // variable simply gives the index into the array of pins to be loaded.
            const unsigned int *udat(stptr + value_dim * pIndex);
            Core::SitelessHwResource pinRsc = SV3DResourceConverter(piter->GetTesterBusResourceItem()).getFirstResourceItem();
            WaveImage::copyDataToLaneRsrc(pinRsc, udat, imageBytes, symSize, numSym, patSize);
            Cosmos::CpuTickTime tim2;
            extractTime += tim2.time(tim1);
            numCounts++;
            pinIndex++;
        }
    }

    if (dbgPrintUsr) 
        printBuildBitImageTimes(stim,  extractTime, numCounts, symSize, numSym);
}


bool WaveImage::validateImage(const UserData &parSeq)
{
    HwStorage *hstr(getHwStorage());
    if (!hstr) {
        std::string name(parSeq.getName());
        name+= (_parent.isDataset()?"-Dataset:":"-Wavelet:");
        name+= _parent.getName();
        uint64_t patSize(getSymbolSize() * getNumSymbols());
        if (patSize <= 0) {
            EV_String errorStr;
            errorStr.sprintf ("%s '%s' invalid pattern, no data available.",
                              (_parent.isDataset()?"Dataset":"Wavelet"), _parent.getName().c_str());
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
        }
        Cosmos::ulong64 temp = patSize; // SV3_PatPageSize * patSize could exceed max int value
        Cosmos::ulong64  minPatSize = (SV3_PatPageSize * temp) / calcGcd(SV3_PatPageSize,patSize);
        HELIOS_DRIVER *heliosDriver(HeliosDriverMrg::getInstance()->getHeliosDriver(parSeq.getPins()));
        if ( (heliosDriver!=NULL) && (parSeq.getPins().Begin()->GetHardwareType() == heliosDriver->GetRxHWType()) && ((minPatSize +SV3_PatPageSize-1)/SV3_PatPageSize > RuntimeManager::PatternStore::NumFpgaMemPages) ) {
            EV_String errorStr;
            errorStr.sprintf ("Unable to load %s '%s' for sequence '%s'. The %s requires %d data bits which exceeds the maximum RX memory size of %d bits for '%s' instrument.",
                              (_parent.isDataset()?"Dataset":"Wavelet"), _parent.getName().c_str(), parSeq.getName().c_str(), (_parent.isDataset()?"Dataset":"Wavelet"),
                              (minPatSize), (RuntimeManager::PatternStore::NumFpgaMemPages * RuntimeManager::PatternStore::MinPatBitSize), (heliosDriver->GetDriverName()));
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
        }
        if ( (heliosDriver!=NULL) && (parSeq.getPins().Begin()->GetHardwareType() == heliosDriver->GetTxHWType()) && ((minPatSize +SV3_PatPageSize-1)/SV3_PatPageSize > RuntimeManager::PatternStore::NumDeepMemPages) ) {
            EV_String errorStr;
            errorStr.sprintf ("Unable to load %s '%s' for sequence '%s'. The %s requires %d data bits which exceeds the maximum TX memory size of %d bits for '%s' instrument.",
                              (_parent.isDataset()?"Dataset":"Wavelet"), _parent.getName().c_str(), parSeq.getName().c_str(), (_parent.isDataset()?"Dataset":"Wavelet"),
                              (minPatSize), (RuntimeManager::PatternStore::NumFpgaMemPages * RuntimeManager::PatternStore::MinPatBitSize), (heliosDriver->GetDriverName()));
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
        }

        int loadRpts = minPatSize / patSize; 
        if (loadRpts == 0)
            loadRpts = 1;
        if (!isContinuous() && (( (_numRepeats * getNumSymbols()) % loadRpts) != 0)) {
            EV_String errorStr;
            errorStr.sprintf ("%s '%s' symbol execute count is not a multiple pattern load count. Repeat*SymbolCount= %d, LoadCount= %d",
                              (_parent.isDataset()?"Dataset":"Wavelet"), _parent.getName().c_str(),
                              (_numRepeats * getNumSymbols()), loadRpts);
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
        }
        setHwStorage(hstr = new HwStorage(loadRpts, Cosmos::PooledString(name.c_str())));
    }
    return true;
}

// lanes must be pushed into hwc by a caller
bool WaveImage::isLoaded(Core::HWContext &hwc) const
{
    HwStorage *hstr(getHwStorage());
    if (!hstr) return false;

    const utl_IPinML &pins(_parent.getPins());
    HELIOS_DRIVER *dvr(HeliosDriverMrg::getInstance()->getHeliosDriver(pins));
    Helios::RuntimeManager::PatType ptype(pins.GetHWTypes().Contains(dvr->getHWAttrTX())
					  ?Helios::RuntimeManager::Tx:Helios::RuntimeManager::Rx);

    return verifyHwStore(hwc, hstr, getImageLaneMap(), ptype);
}

void WaveImage::printInfo(std::ostream &ostr)
{
    ostr<<"WaveImage:"<<getSymbolSize()*getNumSymbols();
    if (isContinuous()) ostr<<", Cont";
    HwStorage *hstr(getHwStorage());
    if (hstr) ostr<<", HwStore="<<hstr->getName()<<" lrpt="<<hstr->getLoadedRepeats();
    ostr<<std::endl;
    if (dbgPrintUsr) {
        if (hstr) { 
            ostr<<" HwId:";
            hstr->getHwLaneIdMap().print(ostr);
        }
        ostr<<" Image:";
        _imageLaneMap.print(ostr);
    }
}



void WaveImage::getSlotUsage(std::map<int, std::vector<int>>& patSlots)
{

    Helios::HwStorage *hstr = getHwStorage();
    for(UIntLaneMem::iterator imgLaneItr(hstr->getHwLaneIdMap().iterate()); !imgLaneItr.atEnd(); ++imgLaneItr) { // For each unique image.
        int patSlot = imgLaneItr.data() & 0xff;
        
        // iterate through the segments to get the pins per segment which use this patSlot
        for(Core::SegmentRsrcIter segLaneItr(imgLaneItr.getResource()); !segLaneItr.atEnd(); ++segLaneItr) {
            
            int segId = segLaneItr.getRegisterBus().getUid();
            std::map<int, std::vector<int>>::iterator segIter = patSlots.find(segId);
            if (segIter == patSlots.end()) {
                std::vector<int> slotsPerPin;
                patSlots[segId] = slotsPerPin;
            }
            std::vector<int>& slotsPerPin  = patSlots[segId];
            // check to see if the slot is in the list already
            std::vector<int>::iterator viter = std::find(slotsPerPin.begin(), slotsPerPin.end(), patSlot);
            if ( viter == slotsPerPin.end())
                slotsPerPin.push_back(patSlot);
        }
    }
}

void WaveImage::getPatternSlotsUsed(StringS patternName, const Core::Resource &lanes, const std::map<int, int>& rscToPgid, int largestPgid, std::map<int, std::vector<int>>& patSlots)
{

    Helios::HwStorage *hstr = getHwStorage();
    const Cosmos::PooledString patName = hstr->getName();
    // check to make sure this is the pattern we are looking for.


    std::set<int> segsUsed;
    std::set<int> segB;
        
    for(UIntLaneMem::iterator imgLaneItr(hstr->getHwLaneIdMap().findPerValue(lanes)); !imgLaneItr.atEnd(); ++imgLaneItr) { // For each unique image.

        
        int patSlot = imgLaneItr.data() & 0xff;
        
        // iterate through the segments to get the pins per segment which use this patSlot
        for(Core::SegmentRsrcIter segLaneItr(imgLaneItr.getResource()); !segLaneItr.atEnd(); ++segLaneItr) {
            
            int segId = segLaneItr.getRegisterBus().getUid();
            if (segsUsed.find(segId) == segsUsed.end()) {
                segsUsed.insert(segId);
                std::string busName = segLaneItr.currRegisterBus()->getName();
                std::size_t found = busName.find("SV3BusB");
                if (found != std::string::npos)
                    segB.insert(segId);
            }
            if (segB.find(segId) != segB.end()) {
                // make the segId equal to the segId for the ABus, store all pgids for Abus and Bbus in Abus segId
                // one list per slot
                segId -=1;
            }


            std::map<int, std::vector<int>>::iterator segIter = patSlots.find(segId);
            if (segIter == patSlots.end()) {
                std::vector<int> slotsPerPin(largestPgid+1, -1);
                patSlots[segId] = slotsPerPin;
            }
            std::vector<int>& slotsPerPin  = patSlots[segId];
            // find which pins are used by this slot
            const Core::Resource& rsc = *segLaneItr;
            Cosmos::BitMask pinMask;
            rsc.constructMask(pinMask, false);
            
            for (Cosmos::BitMask::iterator pinIter = pinMask.begin(); !pinIter.atEnd(); ++pinIter) {
                int channel = *pinIter;
                std::map<int, int>::const_iterator lookupItr = rscToPgid.find(channel);
                if (lookupItr != rscToPgid.end()) {
                    int pgid = lookupItr->second;
                    if (pgid > slotsPerPin.size())
                        slotsPerPin.resize(pgid+1);
                    slotsPerPin[pgid] = patSlot;
                }
            }
        }
    }
}


//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
MergeImage::MergeImage(const UserSequence &p, const ImageTable &t, uint64_t n, int i):
    _parent(p), _mergeTbl(t), _id(i)
{
    Cosmos::CpuTickTime stim;
    unsigned int sSize(p.getSymbolSize());
    unsigned int rem(n % sSize);
    if (rem != 0)  // Should never happen.
        std::cout<<"***** "<<p.getName()<<" MergeImage "<<_id<<" error, non aligned bitSize."
                 <<" numBits="<<n
                 <<", symSize="<<sSize
                 <<", remainder="<<rem
                 <<std::endl;
    
    unsigned int imageBits(n); // Expand for fill 
    if ((imageBits % SV3_PatPageSize) > 0) {
        unsigned int fillBits(0);
        uint64_t fillRep(1); // Fill with zero's if non-continuous end.
        if (_mergeTbl.back() != 0 && _mergeTbl.back()->isContinuous())
            fillRep = sSize*_mergeTbl.back()->getNumSymbols();

        int minPatSize = (SV3_PatPageSize * fillRep) / calcGcd(SV3_PatPageSize,fillRep);
        fillBits = SV3_PatPageSize - (imageBits % SV3_PatPageSize);
        while(((fillBits % fillRep) != 0) && ((int)fillBits < minPatSize))
            fillBits += SV3_PatPageSize;

        if ((fillBits % fillRep) != 0) {
            EV_String errorStr;
            errorStr.sprintf ("Sequence '%s' image expansion error. \
Image cannot expand to %d bit multiple page size.  Image=%d, repeat=%d (bits)",
                              _parent.getName().c_str(), SV3_PatPageSize, imageBits, fillRep);
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return;
        }

        imageBits += fillBits;
        if (_mergeTbl.back() != 0 && _mergeTbl.back()->isContinuous())
            n = imageBits; // User fill, expand the imageReference to match true size.
    }
    setImageReference(p, sSize, n/sSize);

    Cosmos::ArrayOfOctet barr(imageBits/8); // Get image size.
    SV3DResourceConverter patLanes(_parent.getPins().GetFilteredTesterBusResource());
    buildRsrcImage(patLanes,barr,0,0);

    if (dbgPrintUsr) {
        Cosmos::CpuTickTime etim;
        std::cout<<" MergeBuildTime:"<<Cosmos::SecondsValue(etim.time(stim))
                 <<" SymSize * NumSyms = "<<sSize<<" "<<n/sSize
                 <<std::endl;
        printInfo(std::cout);
    }
}    

MergeImage::~MergeImage()
{
}    

bool MergeImage::isContinuous() const 
{
    return ((_mergeTbl.size() == 1) && (_mergeTbl[0] != 0) && _mergeTbl[0]->isContinuous());
}

void MergeImage::buildRsrcImage(const Core::SitelessHwResource &lanes, Cosmos::ArrayOfOctet &barr, int idx, int aBits)
{
    int bsize(barr.size()*8);
    if (idx >= (int)_mergeTbl.size()) { // Done
        if (aBits < bsize) // Zero pad to barr size.
            zeroPad(barr, aBits);

        // Assign image to given rsrcs
        _imageLaneMap.assign(lanes, BitImage(barr, bsize));
    }
    else {
        // Fill in image bits and recursively call for each index, re-using the barr for the merged image.
        for(ImageLaneMem::iterator imgItr(_mergeTbl[idx]->getImageLaneMap().findPerValue(lanes)); !imgItr.atEnd(); ++imgItr) {
            const BitImage &img(imgItr.data());
            int numRpt(_mergeTbl[idx]->getRequestRepeats());
            if (_mergeTbl[idx]->isContinuous()) // Continuous expands to bsize.
                numRpt = (bsize - aBits) / img.validBits();

            int tBits(aBits);
            for(int n(0); n < numRpt; n++) {
                bitCopy(barr, img.get(), tBits, img.validBits());
                tBits += img.validBits();
            }
            buildRsrcImage(imgItr.getResource(),barr,idx+1,tBits);
        }
}
}

bool MergeImage::validateImage(const UserData &parSeq)
{
    HwStorage *hstr(getHwStorage());
    if (!hstr) {
        std::stringstream name;
        name<<parSeq.getName();
        if      (_id == 0) name<<"-MrgTail";
        else if (_id < 0) name<<"-MrgWhole";
        else name<<"-MrgImg"<<_id;
        setHwStorage(hstr = new HwStorage(1, Cosmos::PooledString(name.str().c_str())));
    }
    return true;
}

// lanes must be pushed into hwc by a caller
bool MergeImage::isLoaded(Core::HWContext &hwc) const
{
    HwStorage *hstr(getHwStorage());
    if (!hstr) return false;

    const utl_IPinML &pins(_parent.getPins());
    HELIOS_DRIVER *dvr(HeliosDriverMrg::getInstance()->getHeliosDriver(pins));
    Helios::RuntimeManager::PatType ptype(pins.GetHWTypes().Contains(dvr->getHWAttrTX())
					  ?Helios::RuntimeManager::Tx:Helios::RuntimeManager::Rx);

    return verifyHwStore(hwc, hstr, getImageLaneMap(), ptype);
}

void MergeImage::printInfo(std::ostream &ostr)
{
    uint64_t numBits(getSymbolSize()*getNumSymbols());
    unsigned int imgBits(getImageLaneMap().iterate().data().validBits());
    unsigned int fillZeros(numBits % SV3_PatPageSize);
    ostr<<"MergeImage:"<<numBits
        <<", numItems:"<<_mergeTbl.size();
    if (fillZeros) ostr<<", fillZeros:"<<SV3_PatPageSize - fillZeros;
    if (imgBits != numBits) ostr<<", ImgBits="<<imgBits;
    
    HwStorage *hstr(getHwStorage());
    if (hstr) ostr<<", HwStore="<<hstr->getName();
    ostr<<std::endl;
    unsigned int mrgBits(0);
    for(size_t i(0); i<_mergeTbl.size(); ++i) {
        int rRep(_mergeTbl[i]->getRequestRepeats());
        numBits = getSymbolSize()*_mergeTbl[i]->getNumSymbols();
        ostr<<"     Merge["<<i<<"]:"<<numBits;
        if (rRep > 1) ostr<<" * "<<rRep<<" = "<<numBits*rRep;
        ostr<<", ImgBits="<<_mergeTbl[i]->getImageLaneMap().iterate().data().validBits();
        if (_mergeTbl[i]->isContinuous()) {
            ostr<<", Cont";
            rRep = (imgBits - mrgBits) / numBits;
            if (rRep > 1) ostr<<" * "<<rRep<<" = "<<numBits*rRep;
        }
        mrgBits += numBits*rRep;
        ostr<<std::endl;
    }
    if (dbgPrintUsr) {
        if (hstr) { 
            ostr<<" Mrg-HwId:";
            hstr->getHwLaneIdMap().print(ostr);
        }
        ostr<<" Mrg-Image:";
        _imageLaneMap.print(ostr);
    }
}

//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
SeqImage::SeqImage(const UserSequence &p, const ImageTable &t, uint64_t n):
    _parent(p), _patTable(t)
{ // Size limit validated in parent (UserSequence).
    unsigned int sSize(p.getSymbolSize());
    setImageReference(p, sSize, n/sSize);
}    

SeqImage::~SeqImage()
{
}    


void SeqImage::buildSeqImage(const Core::Resource &lanes)
{

    std::map<Core::Resource, std::vector<int>> rscToPatData;

    for (int patIndex = 0; patIndex < _patTable.size(); patIndex++) {
        if (_patTable[patIndex]->getHwStorage()) {// Crash protect.
            DataImage *dImg(_patTable[patIndex]);

            for(UIntLaneMem::iterator idItr(dImg->getHwStorage()->getHwLaneIdMap().findPerValue(lanes)); !idItr.atEnd(); ++idItr) {
                
                const Core::SitelessHwResource dataRsc = idItr.getResource();
                // convert rsc to bitMask
                Cosmos::BitMask dataBitMask;
                dataRsc.constructMask(dataBitMask, false);

                int patSlot = idItr.data() & 0xff; 
                int rptCount = (dImg->isContinuous()) ? 0xFFFF : dImg->getRequestRepeats();
                int patData = patSlot | (rptCount << 16);


                for (Core::RsrcItemIter rIter(dataRsc); !rIter.atEnd(); ++rIter) {
                    const Core::ResourceItem& rscId = rIter.getResourceItem();
                    Core::Resource rsc(rscId);
                    
                    // add an entry to rscToPatData for this rsc
                    if (rscToPatData.find(rsc) == rscToPatData.end()) {
                        std::vector<int> patDataList;
                        rscToPatData[rscId] = patDataList;
                    }
                    std::vector<int>& patDataList = rscToPatData[rsc];
                    patDataList.push_back(patData);
                }
            }
        }
    }


    // create the seqData array using the pgidToSlotList
    for (std::map<Core::Resource, std::vector<int>>::iterator rscIter = rscToPatData.begin(); rscIter != rscToPatData.end(); rscIter++) {
        Cosmos::ArrayOfOctet seqData((_patTable.size()+1) * 4); // Seq table is 4bytes per entry, plus a last entry = LoopCount.
        Core::Resource rsc = rscIter->first;

        std::vector<int>& patDataList = rscIter->second;
        int patOffset = 0;
        for (std::vector<int>::iterator patDataIter = patDataList.begin(); patDataIter != patDataList.end(); patDataIter++) {
            int patData = *patDataIter;
            int patSlot = patData & 0xFF;
            int rptCount = (patData >> 16);

            seqData[patOffset+3] = patSlot; // Byte0 is pattern Id.
            seqData[patOffset+2] = 0;
            seqData[patOffset+1] = rptCount & 0xFF;
            seqData[patOffset+0] = (rptCount >> 8) & 0xFF;
            patOffset += 4;
        }

        seqData[patOffset+3] = 1; // always set to run sequence 1 time.
        seqData[patOffset+2] = 0;
        seqData[patOffset+1] = 0;
        seqData[patOffset+0] = 0;

        // create  a siteLessResource from a ResourceId
        Core::SitelessHwResource sitelessRsc;
        sitelessRsc += SV3DResourceConverter(rsc);

        
        _imageLaneMap.assign(sitelessRsc, BitImage(seqData, seqData.size()*8));
    }
}




bool SeqImage::validateImage(const UserData &parSeq)
{
    HwStorage *hstr(getHwStorage());
    if (!hstr) {
        uint64_t seqSize(getSymbolSize() * getNumSymbols());
        if (seqSize <= 0) {
            EV_String errorStr;
            errorStr.sprintf ("Sequence '%s' invalid, no data available.", _parent.getName().c_str());
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false; // Unit-test bail-out point, real-mode uses exception
        }
        for(size_t i(0); i<_patTable.size(); ++i) 
            if (!_patTable[i]->validateImage(parSeq)) // Assure sub-elements are validated.
                return false; // Unit-test bail-out point, real-mode uses exception

        std::string name(_parent.getName());
        name+= "-Seq:";
        setHwStorage(hstr = new HwStorage(1, Cosmos::PooledString(name.c_str())));
    }
    return true;
}

bool SeqImage::loadImage(Core::HWContext &hwc, bool digitalData)
{
    bool status = true;
    HwStorage *hstr(getHwStorage());
    if (!hstr) return false;  // Crash protect, should never happen.

    // access to PatternStore should be preceded by this call
    Helios::RuntimeManager::Reference().waitForCommitDataRate(); // call this method before any SV3D register read/write

    for(size_t i(0); i<_patTable.size(); ++i) 
        _patTable[i]->loadImage(hwc, digitalData); // Assure sub-elements are loaded.

    buildSeqImage(hwc.getResource());  // All rsrcs have same num entries/bit but possibly unique data.

    // TX Sequence table is not memory managed for size. Eace segment contains 16 locations which are over-loaded as needed.
    // FIXME:: update lastUpdateCount so scan is not needed each time        
    for(Helios::ImageLaneMem::iterator imgLaneItr(_imageLaneMap.findPerValue(hwc.getResource())); !imgLaneItr.atEnd(); ++imgLaneItr) {
        // 32bit sequence table sizing allows LoadableImage to work for sequence loading.
        Helios::RuntimeManager::PatternStore::LoadableImage ldImg(hstr->getName(), imgLaneItr.data());
        for(Core::SegmentRsrcIter segLaneItr(imgLaneItr.getResource()); !segLaneItr.atEnd(); ++segLaneItr) {
            Helios::RuntimeManager::PatternStore *pstr
                (Helios::RuntimeManager::Reference().getPatStore(segLaneItr.getRegisterBus().getUid(), Helios::RuntimeManager::Seq));
            if (!pstr) continue; // Crash protect, should never get a null PatternStore.
            
            Helios::UIntLaneMem::iterator idItr(hstr->getHwLaneIdMap().find(*segLaneItr));
            if (idItr.atEnd() || // Check if already loaded.
                !pstr->checkAndMarkLoaded(idItr.data(), ldImg.getImage())) {
                Helios::UIntLaneMem *hwLaneIdMap(hstr->accessHwLaneIdMap());
                if (hwLaneIdMap) {// Load image and save hwId.
                    Core::HWContext::ResourcePusher push(hwc,*segLaneItr);
                    int hwId(pstr->loadImage(hwc, ldImg, RuntimeManager::PatType::Seq, digitalData));
                    if (hwId == -1) return false;
                    hwLaneIdMap->assign(*segLaneItr, hwId);
                }
            }
        }
    }
    if (dbgPrintUsr)
        printInfo(std::cout);
    return status;
}

// lanes must be pushed into hwc by a caller
bool SeqImage::isLoaded(Core::HWContext &hwc) const
{
    HwStorage *hstr(getHwStorage());
    if (!hstr) return false;

    for(size_t i(0); i<_patTable.size(); ++i) 
        if (!_patTable[i]->isLoaded(hwc))
            return false;

    // FIXME:: optimize for lastUpdateCount so scan is not needed each time
    for(Helios::ImageLaneMem::iterator imgLaneItr(_imageLaneMap.findPerValue(hwc.getResource())); !imgLaneItr.atEnd(); ++imgLaneItr) {
        for(Core::SegmentRsrcIter segLaneItr(imgLaneItr.getResource()); !segLaneItr.atEnd(); ++segLaneItr) {
            Helios::RuntimeManager::PatternStore *pstr
                (Helios::RuntimeManager::Reference().getPatStore(segLaneItr.getRegisterBus().getUid(), Helios::RuntimeManager::Seq));
            if (!pstr) return false; // If no patternStore, image cannot be loaded.
            Helios::UIntLaneMem::iterator idItr(hstr->getHwLaneIdMap().find(*segLaneItr));
            if (idItr.atEnd()) 
                return false; // Image not loaded if no hwLaneIdMap

            if (!pstr->checkAndMarkLoaded(idItr.data(), imgLaneItr.data()))
                return false; // Image not loaded if check fails
        }
    }
    return true;
}

void SeqImage::printInfo(std::ostream &ostr)
{
    ostr<<"Sequence:"<<_parent.getName()<<" NumImages:"<<_patTable.size()
        <<" BitLenght:"<<getSymbolSize()*getNumSymbols();
    HwStorage *hstr(getHwStorage());
    if (hstr) ostr<<", HwStore="<<hstr->getName();
    ostr<<std::endl;
    for(size_t i(0); i<_patTable.size(); ++i) {
        ostr<<" Pat["<<i<<"]:";
        _patTable[i]->printInfo(ostr);
    }
    if (dbgPrintUsr) {
        if (hstr) { 
            ostr<<" SeqHwId:";
            hstr->getHwLaneIdMap().print(ostr);
        }
        ostr<<" SeqImage:";
        if (_imageLaneMap.empty()) ostr<<std::endl;
        else _imageLaneMap.print(ostr);
    }
}

void SeqImage::getPatternSlotsUsed(StringS patternName, const Core::Resource &lanes, const std::map<int, int>& rscToPgid, int largestPgid, std::map<int, std::vector<int>>& patSlots)
{
    bool found = false;
    int numPats = _patTable.size();
    for (int patIndex  = 0; patIndex < numPats && found == false; patIndex++) {
        
        DataImage *dImg(_patTable[patIndex]);


        Helios::HwStorage *hstr = getHwStorage();
        const Cosmos::PooledString patName = dImg->getHwStorage()->getName();
        // check to make sure this is the pattern we are looking for.
        std::string patNameS ((const char*)patName);
        std::string targetPat ((const char*) patternName);
          

        std::size_t found = patNameS.find(targetPat);
        if (found == std::string::npos)
            continue;

        std::set<int> segsUsed;
        std::set<int> segB;

        for(UIntLaneMem::iterator imgLaneItr = dImg->getHwStorage()->getHwLaneIdMap().findPerValue(lanes); !imgLaneItr.atEnd(); ++imgLaneItr) {
            int patSlot = imgLaneItr.data() & 0xff;

            // iterate through the segments to get the pins per segment which use this patSlot
            for(Core::SegmentRsrcIter segLaneItr(imgLaneItr.getResource()); !segLaneItr.atEnd(); ++segLaneItr) {
                
                int segId = segLaneItr.getRegisterBus().getUid();

                if (segsUsed.find(segId) == segsUsed.end()) {
                    segsUsed.insert(segId);
                    std::string busName = segLaneItr.currRegisterBus()->getName();
                    std::size_t found = busName.find("SV3BusB");
                    if (found != std::string::npos)
                        segB.insert(segId);
                }
                if (segB.find(segId) != segB.end()) {
                    // make the segId equal to the segId for the ABus, store all pgids for Abus and Bbus in Abus segId
                    // one list per slot
                    segId -=1;
                }
                
                std::map<int, std::vector<int>>::iterator segIter = patSlots.find(segId);
                if (segIter == patSlots.end()) {
                    std::vector<int> slotsPerPin(largestPgid+1, -1);
                    patSlots[segId] = slotsPerPin;
                }
                std::vector<int>& slotsPerPin  = patSlots[segId];
                // find which pins are used by this slot
                const Core::Resource& rsc = *segLaneItr;
                Cosmos::BitMask pinMask;
                rsc.constructMask(pinMask, false);
                
                for (Cosmos::BitMask::iterator pinIter = pinMask.begin(); !pinIter.atEnd(); ++pinIter) {
                    int channel = *pinIter;
                    std::map<int, int>::const_iterator lookupItr = rscToPgid.find(channel);
                    if (lookupItr != rscToPgid.end()) {
                        int pgid = lookupItr->second;
                        if (pgid > slotsPerPin.size())
                            slotsPerPin.resize(pgid+1);
                        slotsPerPin[pgid] = patSlot;
                    }
                }
            }
        }
    }
}

//--------------------------------------------------------------------------------



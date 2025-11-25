/*************************************************************************\    
* (c) Copyright 2015-2015 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "PsmInstrument.h" // Assure can compile standalone
#include "boost/lexical_cast.hpp"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/resource/ResourceManager.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/xml/XmlParser.h"
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include <iomanip>

using namespace LTXC;
using Tailor::PsmInstrument;
using Tailor::Psm1Instrument;
using Tailor::Psm5Instrument;
using Tailor::Psm7Instrument;
using Tailor::Psm8Instrument;

namespace {
    Core::InstrumentId _PsmId1("LTXC","PHX_PSM1","00.AA","969-1660","0");
    int debugFlgs(Cosmos::EnvAccess::getInt("UPDATE_TEST", 0));
    Tailor::TailorFactory<Psm1Instrument> myFac1(_PsmId1.getFullName().c_str(), 
                                               Tailor::TailorFactoryItf::TopHat_V1);

    Core::InstrumentId _PsmId5("LTXC","PHX_PSM5","00.AA","974-1799","0");
    Tailor::TailorFactory<Psm5Instrument> myFac5(_PsmId5.getFullName().c_str(), 
                                               Tailor::TailorFactoryItf::TopHat_V1);

    Core::InstrumentId _PsmId7("LTXC","PHX_PSM7","00.AA","969-2015","0");
    Tailor::TailorFactory<Psm7Instrument> myFac7(_PsmId7.getFullName().c_str(), 
                                               Tailor::TailorFactoryItf::TopHat_V1);

    Core::InstrumentId _PsmId8("LTXC","PHX_PSM8","00.AA","969-2016","0");
    Tailor::TailorFactory<Psm8Instrument> myFac8(_PsmId8.getFullName().c_str(), 
                                               Tailor::TailorFactoryItf::TopHat_V1);


    //----------------------------------------------
    // Helper class for processing of Xml file.
    //  In config we only need the slots / relativeId's and chainType.
    typedef std::set<int> RelIds;
    typedef std::map<int, RelIds> SlotRelIds;
    typedef std::map<std::string, SlotRelIds> NamedSlotRelIds;

    // GX relativeID mapping to DPin relativeId.
    //                              0  1  2  3  4  5  6  7  8  9 10 11 12 13 14 15
    const short dpinRemap[192] = { -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,   //   0- 15
                                   -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,   //  16- 31
                                   -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,   //  32- 47
                                   -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,   //  48- 63
                                   -1,-1,-1,-1,-1,-1, 0, 1, 2, 3, 4, 5,-1,-1, 6, 7,   //  64- 79
                                   8 , 9,10,11,12,13,14,15,16,17,-1,-1,18,19,20,21,   //  80- 95
                                   22,23,24,25,26,27,28,29,-1,-1,30,31,32,33,34,35,   //  96-111
                                   36,37,38,39,40,41,-1,-1,42,43,44,45,46,47,-1,-1,   // 112-127
                                   -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,48,49,50,51,52,53,   // 128-143
                                   54,55,56,57,58,59,60,61,62,63,64,65,-1,-1,66,67,   // 144-159
                                   68,69,70,71,72,73,74,75,76,77,-1,-1,78,79,80,81,   // 160-175
                                   82,83,84,85,86,87,88,89,-1,-1,90,91,92,93,94,95 }; // 176-191
    bool isDPin(const Core::InstrumentInfo &iInfo) {
        const Core::ResourceId &rid(iInfo.getManagedResources());
        if (rid.getMask().empty()) return false;
        int num(rid.getMask().last() - rid.getMask().first());
        return (num == 95 || num == 96); // Use resource count for fast check condition.
    }

    //----------------------------------------------
//    const Cosmos::NameToken t_sChain("SpiChain");
//    const Cosmos::NameToken t_id("Id");
//    const Cosmos::NameToken t_name("Name");
//    const Cosmos::NameToken t_byte("Byte"); 
//    const Cosmos::NameToken t_bit("Bit");
//    const Cosmos::NameToken t_num("Num");
//    const Cosmos::NameToken t_slot("Slot");
//    const Cosmos::NameToken t_pins("Pins");

    class SpiChainConfig {

        const Cosmos::NameToken t_sChain;
        const Cosmos::NameToken t_id;
        const Cosmos::NameToken t_mode;
        const Cosmos::NameToken t_speed;
        const Cosmos::NameToken t_nbytes;
        const Cosmos::NameToken t_attnDefault;
        const Cosmos::NameToken t_activeHigh;
        const Cosmos::NameToken t_name;
        const Cosmos::NameToken t_nAttn;
        const Cosmos::NameToken t_nAttnDup;
        const Cosmos::NameToken t_byte;
        const Cosmos::NameToken t_bit;
        const Cosmos::NameToken t_num;
        const Cosmos::NameToken t_slot;
        const Cosmos::NameToken t_pins;

        NamedSlotRelIds _chainList; // List of named sections.
        std::string _parseErr;
            
        bool processBitXml(SlotRelIds &sRelIds, PsmInstrument::SpiChainInfo *cInfo, const bool isAtten, int byteNum, 
                           int slot, int sOffs, const Cosmos::XmlParser::TagList &bitList) {
            int bitNum(-1);
            for(unsigned int k(0); k < bitList.size(); ++k) {
                const Cosmos::XmlParser::TagSection *tData(bitList[k]);
                if (tData->isAttrib()) {
                    if      (tData->keyToken() == t_num)  bitNum  = atoi(tData->contents().c_str());
                    else if (tData->keyToken() == t_slot) slot    = atoi(tData->contents().c_str());
                    else if (tData->keyToken() == t_pins) {
                        if ((bitNum < 0) || (bitNum > 7)) {
                            std::cout<<"Error::PSM instrConfig chain bit, invalid bitNum "<<bitNum<<std::endl;
                            return false;
                        }
                        if ((slot < 0) || (slot > 30)) {
                            std::cout<<"Error::PSM instrConfig chain bit, invalid slot "<<slot<<std::endl;
                            return false;
                        }
                        // Bit-PinData is not order dependent so let BitMask parse it.
                        Cosmos::BitMask pinData(tData->contents().c_str()); 
                        int chainBit((byteNum*8)+bitNum);
                        if (isAtten) cInfo->_attMsk += chainBit; // Mark attenuation chain bits.
                        for(Cosmos::BitMask::iterator bItr(pinData.begin()); !bItr.atEnd(); ++bItr) 
                            sRelIds[slot+sOffs].insert(*bItr);
                    }
                }
            }
            return true;
        }
        bool processByteXml(SlotRelIds &sRelIds, PsmInstrument::SpiChainInfo *cInfo, bool isAtten, 
                            int sOffs, const Cosmos::XmlParser::TagList &byteList) {
            int byteNum(-1);
            int slot(-1);
            for(unsigned int k(0); k < byteList.size(); ++k) {
                const Cosmos::XmlParser::TagSection *tData(byteList[k]);
                const char *pinData(0);
                const Cosmos::XmlParser::TagSection *bitData(0);
                if (tData->isAttrib()) {
                    if      (tData->keyToken() == t_num)  byteNum = atoi(tData->contents().c_str());
                    else if (tData->keyToken() == t_slot) slot    = atoi(tData->contents().c_str());
                    else if (tData->keyToken() == t_pins) pinData = tData->contents().c_str();
                }
                else if (tData->keyToken() == t_bit) bitData = tData;

                if (pinData || bitData) {
                    if ((byteNum < 0) || (byteNum > cInfo->_numBytes)) {
                        std::cout<<"Error::PSM instrConfig chain byte, invalid byteNum "<<byteNum<<std::endl;
                        return false;
                    }
                    if (pinData) {
                        if ((slot < 0) || (slot > 30)) {
                            std::cout<<"Error::PSM instrConfig chain byte, invalid slot "<<slot<<std::endl;
                            return false;
                        }
                        int bitId(0), pin(0), n(0);
                        char c(1);
                        while((c != 0) && (bitId < 8)) {
                            c = *pinData++;
                            if ((c == 0) || (c == ',')) {
                                if (n > 0) {
                                    int chainBit((byteNum*8)+bitId);
                                    if (isAtten) cInfo->_attMsk += chainBit; // Mark attenuation chain bits.
                                    sRelIds[slot+sOffs].insert(pin);
                                }
                                pin = 0;
                                n = 0;
                                bitId++;
                            }
                            else if (isdigit(c)) {
                                pin *= 10;
                                pin += c - '0';
                                if (n >= 0) ++n;
                            }
                            else n = -1;
                        }
                        if ((bitId != 8) && (c != 0)) {
                            std::cout<<"Error::PSM instrConfig chain byte: "<<byteNum<<" BitId:"<<bitId<<std::endl;
                            return false;
                        }
                    }
                    else 
                        if (!processBitXml(sRelIds, cInfo, isAtten, byteNum, slot, sOffs, bitData->tagList()))
                            return false;
                }
//                else if (tData->keyToken() == t_bit) 
//                    if (!processBitXml(cInfo, slot, sOffs, tData->tagList()))
//                        return false;
            }
            return true;
        }
        bool processChainXml(Tailor::TailorHwInterface &hwItf, PsmInstrument::ChainTable &chainTbl, const Cosmos::XmlParser::TagList &chainList) {
            int chainId(-1);
            int numBytes(0);
            int mode(0);
            int speed(5); // Default to 5MHz
            int sOffs((hwItf.parentInstrInfo().getSlotId()<32)?0:32);
            int attnDefault(-1);
            bool activeHigh(0);
            std::string tName;
            bool isAtten(false);
            PsmInstrument::SpiChainInfo *chainInfo(0);
            for(unsigned int k(0); k < chainList.size(); ++k) {
                const Cosmos::XmlParser::TagSection *tData(chainList[k]);
                if (tData->isAttrib()) {
                    if      (tData->keyToken() == t_id)     chainId  = atoi(tData->contents().c_str());
                    else if (tData->keyToken() == t_mode)   mode     = atoi(tData->contents().c_str());
                    else if (tData->keyToken() == t_speed)  speed    = atoi(tData->contents().c_str());
                    else if (tData->keyToken() == t_nbytes) numBytes = atoi(tData->contents().c_str());
                    else if (tData->keyToken() == t_attnDefault) attnDefault = atoi(tData->contents().c_str());
                    else if (tData->keyToken() == t_activeHigh) activeHigh = atoi(tData->contents().c_str());
                    else if (tData->keyToken() == t_name) {
                        tName   = tData->contents().c_str();
                        isAtten  = (Cosmos::NameToken(tName.c_str()) == t_nAttn) || (Cosmos::NameToken(tName.c_str()) == t_nAttnDup);
                        if (Cosmos::NameToken(tData->contents().c_str()) == t_nAttn) {
                            isAtten = true;
                        }
                        else if (Cosmos::NameToken(tData->contents().c_str()) == t_nAttnDup) {
                            isAtten = true;
                        }
                        if (isAtten && (attnDefault == -1))
                            attnDefault = 1; // default for attenuation is 1 unless already defined
                    }
                }
                else {
                    if ((chainId < 0) || tName.empty()) {
                        std::cout<<"Error::PSM instrConfig no chainId / name"<<std::endl;
                        return false;
                    }
                    if (!chainInfo) { 
                        const char *sep = "";
                        std::string emsg;
                        if ((chainId < 0) || (chainId > hwItf.numSpiBuses())) emsg+=sep, emsg+="ChainId", sep=", ";
                        if ((mode    < 0) || (mode    > 3))                   emsg+=sep, emsg+="SpiMode", sep=", ";
                        if ((numBytes< 1) || (numBytes> 8192))                emsg+=sep, emsg+="NumBytes", sep=", ";
                        if (!emsg.empty()) {
                            std::cout<<"Error::PSM instrConfig chain: "<<hwItf.parentInstrInfo().getIndexName()
                                     <<":"<<hwItf.parentInstrInfo().getName()<<", invalid "<<emsg
                                     <<std::endl;
                            return false;
                        }

                        while (chainTbl.size() <= (unsigned) chainId) 
                            chainTbl.push_back(0);

                        chainInfo = chainTbl[chainId];
                        if (!chainInfo)
                            chainTbl[chainId] = chainInfo = new PsmInstrument::SpiChainInfo
                                (hwItf.getSpiBus(chainId), numBytes, (Core::SPI_Bus::SpiMode)mode, activeHigh, attnDefault);
                        else
                            if ((chainInfo->_numBytes != numBytes) || (chainInfo->_mode != (Core::SPI_Bus::SpiMode)mode)) {
                                std::cout<<"Error::PSM instrConfig chain overlay: "<<hwItf.parentInstrInfo().getIndexName()
                                         <<":"<<hwItf.parentInstrInfo().getName()<<" ChainId="<<chainId;
                                if (chainInfo->_numBytes != numBytes)
                                    std::cout<<", mismatch in numBytes";
                                if (chainInfo->_mode != (Core::SPI_Bus::SpiMode)mode)
                                    std::cout<<", mismatch in SpiMode";
                                std::cout<<std::endl;
                                return false;
                            }
                    }
                    if ((chainInfo->_speed <= 0) ||
                        (chainInfo->_speed > speed))
                        chainInfo->_speed = speed; // Set to slowest defined speed gt 0.
                    if (chainInfo->_attnDefault != attnDefault) {
                        if (chainInfo->_attnDefault < 0)
                            chainInfo->_attnDefault = attnDefault; // Save the selected setting
                        else
                            std::cout<<"Error::PSM instrConfig chain overlay: "<<hwItf.parentInstrInfo().getIndexName()
                                     <<":"<<hwItf.parentInstrInfo().getName()<<" ChainId="<<chainId
                                     <<" mismatch in AttenuationDefault setting" << std::endl;
                    }                  
                    if (tData->keyToken() == t_byte) 
                        if (!processByteXml(_chainList[tName], chainInfo, isAtten, sOffs, tData->tagList())) {
                            std::cout<<"Error::PSM instrConfig chainId="<<chainId<<", name="<<tName<<std::endl;
                            return false;
                        }
                }
            }
            return true;
        }

    public:
        SpiChainConfig(Tailor::TailorHwInterface &hwItf, PsmInstrument::ChainTable &chainTbl):
            t_sChain("SpiChain"), t_id("Id"), t_mode("SpiMode"), t_speed("Speed"), t_nbytes("NumBytes"), 
            t_attnDefault("AttnDefault"), t_activeHigh("ActiveHigh"), t_name("Name"), t_nAttn("Attenuate"), t_nAttnDup("AttenuateDup"), 
            t_byte("Byte"), t_bit("Bit"), t_num("Num"), t_slot("Slot"), t_pins("Pins") 
        { 
            const Core::InstrumentInfo &iInfo(hwItf.parentInstrInfo());
            std::string fileId(iInfo.getId().partNum());
            if (!iInfo.getId().variationId().empty() && (atoi(iInfo.getId().variationId().c_str()) != 0)) 
                fileId += "-" + iInfo.getId().variationId();

            std::string myFile(iInfo.getTypeInfo().getInstallDir()); // Get instr specific install directory
            if (!myFile.empty() && (myFile[myFile.length()-1] != '/')) myFile += '/';
            myFile += "/psm_" + fileId + ".xml"; // Append file destination
            Cosmos::XmlParser::FullFileBuffer parseFile(myFile.c_str());
            if (!parseFile) {
                std::cout<<"Error::PSM instrConfig setup: "<<iInfo.getIndexName()<<":"<<iInfo.getName()
                         <<" "<<parseFile.errString()
                         <<"\n  File= "<<myFile
                         <<std::endl;

                _parseErr = ("Opening file: "+myFile);
                return;
            }

            Cosmos::XmlParser myParser;
            Cosmos::XmlParser::TagSectionPtr treeRoot(myParser.parseFile(parseFile, false, true));
            if (!treeRoot.valid()) {
                std::cout<<"Error::PSM instrConfig setup: "<<iInfo.getIndexName()<<":"<<iInfo.getName()
                         <<", Empty file / non-xml file: \n  "<<myFile
                         <<std::endl;

                _parseErr = ("non-xml file: "+myFile);
                return;
            }
            else {
//                int sOffs((iInfo.getSlotId()<32) ? 0 : 32);
                const Cosmos::XmlParser::TagList &tagList(treeRoot->tagList());
                for(unsigned int k(0); k < tagList.size(); ++k)
                    if (tagList[k]->keyToken() == t_sChain) 
                        if (!processChainXml(hwItf, chainTbl, tagList[k]->tagList())) {
                            _parseErr = ("parsing file: "+myFile);
                            break;
                        }
            }

            const Cosmos::XmlParser::ParseErrList &errList(myParser.getErrors());
            if (!errList.empty())
                _parseErr = ("parsing file: "+myFile);

            if (!_parseErr.empty()) { // Log the XML parser errors, accumulate the errors
                std::cout<<"Error::PSM instrConfig: "<<iInfo.getIndexName()<<":"<<iInfo.getName()
                         <<", Xml Parse errors in spi chain config file: \n  "<<myFile
                         <<std::endl;
                if (!errList.empty()) {
                    std::cout<<"  Errors=";
                    const char *sep=" ";
                    for(unsigned int i = 0; i < errList.size(); ++i, sep=", ")
                        std::cout<<sep<<errList[i]->errText();
                    std::cout<<std::endl;
                }
            }
            if (debugFlgs) {
                for(auto chain : chainTbl) 
                    if (!chain) std::cout<<" Chain == Null"<<std::endl;
                    else std::cout<<" Chain"<<chain->_spi->name()
                                  <<" numBytes="<<chain->_numBytes
                                  <<" SpiMode="<<chain->_mode
                                  <<" speed="<<chain->_speed
                                  <<" AttnDefault="<<chain->_attnDefault
                                  <<" ActiveHigh="<<chain->_activeHigh
                                  <<" AttnMsk="<<chain->_attMsk
                                  <<std::endl;
            }
        }

        ~SpiChainConfig() { 
        }
        
        const std::string      hasParseErr() const { return _parseErr; }
        const NamedSlotRelIds &getNameList() const { return _chainList; } 

        SpiChainConfig(const SpiChainConfig&) = delete; // No copies
        SpiChainConfig &operator=(const SpiChainConfig&) = delete; // No assignment
    }; // end of SpiChainConfig class.
    //----------------------------------------------
}

//-----------------------------------------------------------------------------
PsmInstrument::SpiChainInfo::SpiChainInfo(Core::SPI_Bus &s, int n, Core::SPI_Bus::SpiMode m, bool ah, int ad):
    _spi(&s), _numBytes(n), _mode(m), _speed(0), _activeHigh(ah), _attnDefault(ad)
{
}

PsmInstrument::PsmInstrument(const Core::InstrumentId &id, Tailor::TailorHwInterface &hwif):
    TailorInstrModule(id, hwif)
{
    if (debugFlgs)
        std::cout << "PSM UPDATED" << std::endl;
//  if(const char* env_p = std::getenv("UPDATE_TEST"))
//  {
//      std::cout << "PSM UPDATED" << std::endl;
//  }
}

PsmInstrument::~PsmInstrument()
{
}

//-----------------------------------------------------------------------------
bool PsmInstrument::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Configured) {
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(getTailorHwInterface().getRegisterBus());

        alive = true;
	}
	if (str) *str << getStateString(alive);
	return alive;
}

void PsmInstrument::configFinalize(Core::HWContext &hwc, ConfigMode cmode)
{
	if (_state != Configured) return; // Do not redo other than first time.

	if (isAlive(hwc)) {
	  _state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;
}

void PsmInstrument::selfReset(Core::HWContext &hwc)
{
    for(auto chain : _spiChains) {
        if (!chain) continue;

        unsigned arrSize((chain->_numBytes + sizeof(Cosmos::BitMask::RawBitVal)-1) / sizeof(Cosmos::BitMask::RawBitVal));
        Cosmos::BitMask::RawBitVal initArr[arrSize];
        // Initialize chain.  Attenuation bits default to 1. all other bits to 0.
        if (chain->_attnDefault)
            for(unsigned offset(0); offset < arrSize; ++offset)
                initArr[offset] = chain->_attMsk.extract(offset*sizeof(Cosmos::BitMask::RawBitVal)*8);
        else
            for(unsigned offset(0); offset < arrSize; ++offset)
                initArr[offset] = 0;

        Cosmos::Mutex::Lock lock(chain->_spi->getMutex());
        chain->_spi->init (hwc, chain->_speed, chain->_mode);
        chain->_spi->write(hwc, (const unsigned char*) initArr, chain->_numBytes);
    }
}

// Create the special Resource Groups for the instrument.
void PsmInstrument::createSpecialGroups()
{
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	Cosmos::BitMask tMsk;

	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	std::string tailorBase("Slot");
	std::string hwtypeName(getName());
	if (std::string::npos != hwtypeName.find("PHX_"))
		hwtypeName.erase(0, 4);
    
	tailorBase += boost::lexical_cast<std::string>(getSlotId()) + "." + hwtypeName + "_";
	tMsk += getBaseRsrc();
	rMgr.createResourceGroup(tailorBase+boost::lexical_cast<std::string>(1), tMsk);
	rMgr.growResourceGroup(hwtypeName, tMsk);
	// Each Tophat instrument must create this resource group, so SMC+ can
	// associate the Tophat instrument with all applicable tasks.
	rMgr.growResourceGroup("CLIPON", tMsk);

    // Parse the XML config file for the instrument and get the intercepted resources.
    SpiChainConfig xmlConfig(getTailorHwInterface(), _spiChains);
    _xmlConfigErr = xmlConfig.hasParseErr();  // Save Xml config state.

    Core::Resource interceptSlot;
    for(NamedSlotRelIds::const_iterator nitr(xmlConfig.getNameList().begin()),
            netr(xmlConfig.getNameList().end()); nitr != netr; ++nitr) {
        Cosmos::BitMask tmsk;  // Get all intercepted resources that exist.
        for(SlotRelIds::const_iterator sitr(nitr->second.begin()),
                setr(nitr->second.end()); sitr != setr; ++sitr)
            if (interceptSlot.updateId(("Slot"+boost::lexical_cast<std::string>(sitr->first)).c_str())) {
                const Core::InstrumentInfo &iInfo(interceptSlot.getInstrInfo());
                int baseOffs(iInfo.getBaseRsrc()); // Adjust to slot position.
                bool mapDPin(isDPin(iInfo));
                for(RelIds::const_iterator ritr(sitr->second.begin()),
                        retr(sitr->second.end()); ritr != retr; ++ritr) {
                    int bId(*ritr);
                    if (mapDPin && (bId < 192)) bId = dpinRemap[bId];
                    if (bId >= 0) {
                        const Core::ResourceItem &rItem(rMgr.getResourceItem(bId + baseOffs));
                        if (rItem.getSlotId() == sitr->first)
                            tmsk += rItem.getRsrcNum(); // Or in intercepted resourceNum.
                    }
                }
            }
        std::string grpName("PSM_");
        grpName += nitr->first; // Build up resource based on xmlConfig names.
        rMgr.growResourceGroup(grpName, tmsk);
	}
}

void PsmInstrument::displayExtra(Core::HWContext &hwc, std::ostream &str, 
                  Core::ConfigDisplay::Flags flgs, const std::string &offs) const
{
    TailorInstrModule::displayExtra(hwc, str, flgs, offs);
	if (((int) flgs & Core::ConfigDisplay::Errors) && !_xmlConfigErr.empty())
		str << offs << "PSM XmlConfigError: "<<_xmlConfigErr<<std::endl;
}

//-----------------------------------------------------------------------------
Psm1Instrument::Psm1Instrument(const Core::InstrumentId &id, Tailor::TailorHwInterface &hwif):
  PsmInstrument(id, hwif)
{
    if (debugFlgs)
        std::cout << "PSM1 UPDATED" << std::endl;
}

Psm1Instrument::~Psm1Instrument()
{
}
std::string const &Psm1Instrument::getInstallDir() const
{
    if (debugFlgs)
        std::cout << "Psm1Instrument::getInstallDir() = " <<myFac1.findInstallDir()<< std::endl;

    return myFac1.findInstallDir();
}

std::string const &Psm1Instrument::getFactoryName() const
{
    if (debugFlgs)
        std::cout << "Psm1Instrument::getFactoryName() = " <<myFac1.name()<< std::endl;

    return myFac1.name();
}
void Psm1Instrument::identifyUnisonIDrivers()
{
}

void Psm1Instrument::instantiateDrivers()
{
  CommonSys::PluginFinder::loadIDriver("PHX", "psm1_tailor", getInstallDir());
}

//-----------------------------------------------------------------------------
Psm5Instrument::Psm5Instrument(const Core::InstrumentId &id, Tailor::TailorHwInterface &hwif):
  PsmInstrument(id, hwif)
{
    if (debugFlgs)
        std::cout << "PSM5 UPDATED" << std::endl;
}

Psm5Instrument::~Psm5Instrument()
{
}
std::string const &Psm5Instrument::getInstallDir() const
{
    if (debugFlgs)
        std::cout << "Psm5Instrument::getInstallDir() = " <<myFac5.findInstallDir()<< std::endl;

    return myFac5.findInstallDir();
}

std::string const &Psm5Instrument::getFactoryName() const
{
    if (debugFlgs)
        std::cout << "Psm5Instrument::getFactoryName() = " <<myFac5.name()<< std::endl;

    return myFac5.name();
}
void Psm5Instrument::identifyUnisonIDrivers()
{
}

void Psm5Instrument::instantiateDrivers()
{
  CommonSys::PluginFinder::loadIDriver("PHX", "psm5_tailor", getInstallDir());
}

//-----------------------------------------------------------------------------
Psm7Instrument::Psm7Instrument(const Core::InstrumentId &id, Tailor::TailorHwInterface &hwif):
  PsmInstrument(id, hwif)
{
  if(debugFlgs)
  {
      std::cout << "PSM7 UPDATED" << std::endl;
  }
}

Psm7Instrument::~Psm7Instrument()
{
}
std::string const &Psm7Instrument::getInstallDir() const
{
  if(debugFlgs)
  {
    std::cout << "Psm7Instrument::getInstallDir() = " <<myFac7.findInstallDir()<< std::endl;
  }
	return myFac7.findInstallDir();
}

std::string const &Psm7Instrument::getFactoryName() const
{
  if(debugFlgs)
  {
    std::cout << "Psm7Instrument::getFactoryName() = " <<myFac7.name()<< std::endl;
  }
	return myFac7.name();
}
void Psm7Instrument::identifyUnisonIDrivers()
{
}

void Psm7Instrument::instantiateDrivers()
{
  CommonSys::PluginFinder::loadIDriver("PHX", "psm7_tailor", getInstallDir());
}

//-----------------------------------------------------------------------------
Psm8Instrument::Psm8Instrument(const Core::InstrumentId &id, Tailor::TailorHwInterface &hwif):
  PsmInstrument(id, hwif)
{
  if(debugFlgs)
  {
      std::cout << "PSM8 UPDATED" << std::endl;
  }
}

Psm8Instrument::~Psm8Instrument()
{
}
std::string const &Psm8Instrument::getInstallDir() const
{
  if(debugFlgs)
  {
    std::cout << "Psm8Instrument::getInstallDir() = " <<myFac8.findInstallDir()<< std::endl;
  }
	return myFac8.findInstallDir();
}

std::string const &Psm8Instrument::getFactoryName() const
{
  if(debugFlgs)
  {
    std::cout << "Psm8Instrument::getFactoryName() = " <<myFac8.name()<< std::endl;
  }
	return myFac8.name();
}
void Psm8Instrument::identifyUnisonIDrivers()
{
}

void Psm8Instrument::instantiateDrivers()
{
  CommonSys::PluginFinder::loadIDriver("PHX", "psm8_tailor", getInstallDir());
}


//-----------------------------------------------------------------------------

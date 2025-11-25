/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "include/Psm.h" // Assure can compile standalone
#include "cosmlib/xml/XmlParser.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/resource/SitelessHwResource.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "tailor/config/infrastructure/TailorHwInterface.h"
#include "dev/PinSupport.h"
#include <iomanip>

//#define PSM_DEBUG

using namespace LTXC;

namespace {

    // DPin relativeID mapping to GX relativeId.
    //                            0   1   2   3   4   5   6   7   8   9  10  11  12  13  14  15
    const short gxRemap[96] = { 70 , 71, 72, 73, 74, 75, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87,   //   0- 15
                                88 , 89, 92, 93, 94, 95, 96, 97, 98, 99,100,101,102,103,106,107,   //  16- 31
                                108,109,110,111,112,113,114,115,116,117,120,121,122,123,124,125,   //  32- 47
                                138,139,140,141,142,143,144,145,146,147,148,149,150,151,152,153,   //  48- 63
                                154,155,158,159,160,161,162,163,164,165,166,167,168,169,172,173,   //  64- 79
                                174,175,176,177,178,179,180,181,182,183,186,187,188,189,190,191 }; //  80- 95
    bool isDPin(const Core::InstrumentInfo &iInfo) {
        const Core::ResourceId &rid(iInfo.getManagedResources());
        if (rid.getMask().empty()) return false;
        int num(rid.getMask().last() - rid.getMask().first());
        return (num == 95 || num == 96); // Use resource count for fast check condition.
    }

    //----------------------------------------------
    class StaticInfo {
    public:
        const Core::SitelessHwResource discRsrc;
        const Core::SitelessHwResource attnRsrc;
        const Core::SitelessHwResource attnDupRsrc;

        //----------------------------------------------
        // Map from ResourceItem to scanChain id.
        class ScanBit {
            unsigned int _uid;
            unsigned short _chainId;
            unsigned short _bitNum;
        public:
            ScanBit(int ci, int bi): _chainId(ci), _bitNum(bi) {
                static int ui(0);
                _uid = ui++;
            }
            ScanBit(const ScanBit &rhs):
                _uid(rhs._uid), _chainId(rhs._chainId), _bitNum(rhs._bitNum) {}
            int uniqueId() const { return _uid; }
            int chainId()  const { return _chainId; }
            int chainBit() const { return _bitNum; }
            int byteNum()  const { return _bitNum/8; }
            int byteBit()  const { return _bitNum%8; }
        private:
            ScanBit &operator=(const ScanBit&);
        };
        typedef std::map<const Core::ResourceItem*, struct ScanBit> RItemBitMap;
        RItemBitMap rItemConMap;
        RItemBitMap rItemAttnMap;
        RItemBitMap rItemAttnDupMap;

        //----------------------------------------------
        // Bit image of Current state for each Chain.
        class ChainData {
            Core::SPI_Bus &_spi;
            Core::SPI_Bus::SpiMode _mode;
            int _speed; // in MHz, default is 5.
            int _numBytes;
            bool _attnDefault;
            bool _activeHigh;
            Cosmos::BitMask _attMsk; // Bits that attenuate.
            Cosmos::BitMask::RawBitVal *_scanImage;
        public:
            ChainData(int n, Core::SPI_Bus::SpiMode m, int spd, Core::SPI_Bus &b, bool ad, bool ah, const Cosmos::BitMask at):
                _spi(b), _mode(m), _speed(spd), _numBytes(n), _attnDefault(ad), _activeHigh(ah), _attMsk(at), _scanImage(0) {}
            ~ChainData() {
                if (_scanImage) delete _scanImage;
                _scanImage = 0;
            }
            bool isAtten(int bitNum) const { return _attMsk[bitNum]; }
            bool isActiveHigh() const { return _activeHigh; }
            void clear() {
                unsigned wordSize((_numBytes + sizeof(Cosmos::BitMask::RawBitVal)-1) / sizeof(Cosmos::BitMask::RawBitVal));
                if (!_scanImage) // Must allocate as RawBitVal array so compiler assures proper CPU address alignment.
                    _scanImage = new Cosmos::BitMask::RawBitVal[wordSize];

                // Initialize chain.  Attenuation bits default to 1. all other bits to 0.
                if (_attnDefault)
                    for(unsigned offset(0); offset < wordSize; ++offset)
                        _scanImage[offset] = _attMsk.extract(offset*sizeof(Cosmos::BitMask::RawBitVal)*8);
                else
                    for(unsigned offset(0); offset < wordSize; ++offset)
                        _scanImage[offset] = 0;
            }
            unsigned char *scanImage() { return (unsigned char *) _scanImage; }
            void writeHw(Core::HWContext &hwc) {
                Cosmos::Mutex::Lock lock(_spi.getMutex());
                _spi.init(hwc, _speed, _mode);
                _spi.write(hwc, scanImage(), _numBytes);

                static bool doHwDebug(Cosmos::EnvAccess::getInt("PSM_HW_DEBUG",0));
                if (doHwDebug) {
                    std::cout<<"Chain:"<<_spi.name()<<" == "<<std::hex<<std::setfill('0');
                    for(int i(0); i<_numBytes; ++i) 
                        std::cout<<std::setw(2)<<((int)scanImage()[i]);
                    std::cout<<std::dec<<std::setfill(' ')<<std::endl;
                }
            }
            ChainData(const ChainData&) = delete; // No copies
            ChainData &operator=(const ChainData&) = delete; // No assignment
        };
        //----------------------------------------------
        // Global runtime chainTbl which contains current state.
        Cosmos::Mutex mu;
        std::vector<ChainData*> chainTbl;

        //----------------------------------------------
        // Helper class for processing of Xml file at startup time.
        // This class creates the global chainTbl and then goes away.
        class SpiChainConfig {

            typedef std::map<int,int> SlotRelId_BitMap;
            struct SpiChainInfo { // data read from Xml file.
                Core::SPI_Bus *spi;
                const int numBytes;
                const Core::SPI_Bus::SpiMode mode;
                int speed;
                int attnDefault;
                bool activeHigh;
                Cosmos::BitMask attMsk;
                SlotRelId_BitMap bitMap;
                SpiChainInfo(Core::SPI_Bus &s, int n, Core::SPI_Bus::SpiMode m, bool h): spi(&s), numBytes(n), mode(m), speed(0), attnDefault(-1), activeHigh(h) {}
            };
            std::vector<SpiChainInfo*> _chainConfig; // Index is Spi ID# for IMAx

            // Saved Ima0 info to keep from reparsing Ima1 (incase the same).
            Cosmos::XmlParser::TagSectionPtr _ima0Tree;
            std::string _ima0PartNum;
            bool _ima1Processed;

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
            const Cosmos::NameToken t_nDisc;
            const Cosmos::NameToken t_byte;
            const Cosmos::NameToken t_bit;
            const Cosmos::NameToken t_num;
            const Cosmos::NameToken t_slot;
            const Cosmos::NameToken t_pins;

        public:
            SpiChainConfig(): 
                _ima1Processed(false),
                t_sChain("SpiChain"), t_id("Id"), t_mode("SpiMode"), t_speed("Speed"), t_nbytes("NumBytes"), 
                t_attnDefault("AttnDefault"), t_activeHigh("ActiveHigh"), t_name("Name"), t_nAttn("Attenuate"), t_nAttnDup("AttenuateDup"), 
                t_nDisc("Disconnect"), t_byte("Byte"), t_bit("Bit"), t_num("Num"), t_slot("Slot"), t_pins("Pins") 
            { }

            ~SpiChainConfig() {
                for(unsigned int i(0); i<_chainConfig.size(); ++i)
                    delete _chainConfig[i];
            }

            bool processBitXml(struct SpiChainInfo *cInfo, const bool isAtten, int byteNum, 
                               int slot, int sOffs, int attrMode, const Cosmos::XmlParser::TagList &bitList) {
                int bitNum(-1);
                for(unsigned int k(0); k < bitList.size(); ++k) {
                    const Cosmos::XmlParser::TagSection *tData(bitList[k]);
                    if (tData->isAttrib()) {
                        if      (tData->keyToken() == t_num)  bitNum  = atoi(tData->contents().c_str());
                        else if (tData->keyToken() == t_slot) slot    = atoi(tData->contents().c_str());
                        else if (tData->keyToken() == t_pins) {
                            if ((bitNum < 0) || (bitNum > 7)) {
                                std::cout<<"Error::PSM systemDriver chain bit, invalid bitNum "<<bitNum<<std::endl;
                                return false;
                            }
                            if ((slot < 0) || (slot > 30)) {
                                std::cout<<"Error::PSM systemDriver chain bit, invalid slot "<<slot<<std::endl;
                                return false;
                            }

                            // Bit-PinData is not order dependent so let BitMask parse it.
                            Cosmos::BitMask pinData(tData->contents().c_str()); 
                            int chainBit((byteNum*8)+bitNum);
                            if (isAtten) cInfo->attMsk += chainBit; // Mark attenuation chain bits.
                            for(Cosmos::BitMask::iterator bItr(pinData.begin()); !bItr.atEnd(); ++bItr) 
                                cInfo->bitMap.insert(SlotRelId_BitMap::value_type(((attrMode<<30)|((slot+sOffs)<<16)|*bItr), chainBit));
                        }
                    }
                }
                return true;
            }
            bool processByteXml(struct SpiChainInfo *cInfo, const bool isAtten, int sOffs, int attrMode,
                                const Cosmos::XmlParser::TagList &byteList) {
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
                        if ((byteNum < 0) || (byteNum > cInfo->numBytes)) {
                            std::cout<<"Error::PSM systemDriver chain byte, invalid byteNum "<<byteNum<<std::endl;
                            return false;
                        }
                        if (pinData) {
                            if ((slot < 0) || (slot > 30)) {
                                std::cout<<"Error::PSM systemDriver chain byte, invalid slot "<<slot<<std::endl;
                                return false;
                            }
                            int bitId(0), pin(0), n(0);
                            char c(1);
                            while((c != 0) && (bitId < 8)) {
                                c = *pinData++;
                                if ((c == 0) || (c == ',')) {
                                    if (n > 0) {
                                        int chainBit((byteNum*8)+bitId);
                                        if (isAtten) cInfo->attMsk += chainBit; // Mark attenuation chain bits.
                                        cInfo->bitMap.insert(SlotRelId_BitMap::value_type(((attrMode<<30)|((slot+sOffs)<<16)|pin), chainBit));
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
                                std::cout<<"Error::PSM systemDriver chain byte: "<<byteNum<<" BitId:"<<bitId<<std::endl;
                                return false;
                            }
                        }
                        else 
                            if (!processBitXml(cInfo, isAtten, byteNum, slot, sOffs, attrMode, bitData->tagList()))
                                return false;
                    }
                }
                return true;
            }
            void processChainXml(Tailor::TailorHwInterface &hwItf, const Cosmos::XmlParser::TagList &chainList) {
                int chainId(-1);
                int numBytes(0);
                int mode(0);
                int speed(5); // 5 MHz default speed.
                int sOffs((hwItf.parentInstrInfo().getSlotId()<32)?0:32);
                int attnDefault(-1);
                bool activeHigh(0);
                bool isAtten(false);
                int attrMode(0);
                struct SpiChainInfo *chainInfo(0);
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
                            isAtten  = (Cosmos::NameToken(tData->contents().c_str()) == t_nAttn) || (Cosmos::NameToken(tData->contents().c_str()) == t_nAttnDup);
                            if (Cosmos::NameToken(tData->contents().c_str()) == t_nAttn) {
                                attrMode = 1;
                                isAtten = true;
                            }
                            else if (Cosmos::NameToken(tData->contents().c_str()) == t_nAttnDup) {
                                attrMode = 2;
                                isAtten = true;
                            }
                        if (isAtten && (attnDefault == -1))
                            attnDefault = 1; // default for attenuation is 1 unless already defined
                        }
                    }
                    else {
                        if (!chainInfo) { 
                            const char *sep = "";
                            std::string emsg;
                            if ((chainId < 0) || (chainId > hwItf.numSpiBuses())) emsg+=sep, emsg+="ChainId", sep=", ";
                            if ((mode    < 0) || (mode    > 3))                   emsg+=sep, emsg+="SpiMode", sep=", ";
                            if ((numBytes< 1) || (numBytes> 8192))                emsg+=sep, emsg+="NumBytes", sep=", ";
                            if (!emsg.empty()) {
                                std::cout<<"Error::PSM systemDriver chain: "<<hwItf.parentInstrInfo().getIndexName()
                                         <<":"<<hwItf.parentInstrInfo().getName()<<", invalid "<<emsg
                                         <<std::endl;
                                return;
                            }
                            if (speed < 1) speed = 5;
                            Core::SPI_Bus *spi(&hwItf.getSpiBus(chainId)); // Find existing chain info if possible.
                            for(unsigned int i(0); i<_chainConfig.size(); ++i)
                                if (_chainConfig[i]->spi == spi) {
                                    chainInfo = _chainConfig[i]; // Re-using chain with overlay data.
                                    break;
                                }

                            if (!chainInfo)
                                _chainConfig.push_back(chainInfo = new SpiChainInfo(hwItf.getSpiBus(chainId), numBytes, 
                                                                                    (Core::SPI_Bus::SpiMode)mode, activeHigh));
                            else
                                if ((chainInfo->numBytes != numBytes) || (chainInfo->mode != (Core::SPI_Bus::SpiMode)mode)) {
                                    std::cout<<"Error::PSM systemDriver chain overlay: "<<hwItf.parentInstrInfo().getIndexName()
                                             <<":"<<hwItf.parentInstrInfo().getName()<<" ChainId="<<chainId;
                                    if (chainInfo->numBytes != numBytes)
                                        std::cout<<", mismatch in numBytes";
                                    if (chainInfo->mode != (Core::SPI_Bus::SpiMode)mode)
                                        std::cout<<", mismatch in SpiMode";
                                    std::cout<<std::endl;
                                    return;
                                }
                            if ((chainInfo->speed <= 0) ||
                                (chainInfo->speed > speed))
                                chainInfo->speed = speed; // Set to slowest defined speed gt 0.
                            if (chainInfo->attnDefault != attnDefault) {
                                if (chainInfo->attnDefault < 0)
                                    chainInfo->attnDefault = attnDefault; // Save the selected setting
                                else
                                    std::cout<<"Error::PSM systemDriver chain overlay: "<<hwItf.parentInstrInfo().getIndexName()
                                             <<":"<<hwItf.parentInstrInfo().getName()<<" ChainId="<<chainId
                                             <<" mismatch in AttenuationDefault setting" << std::endl;
                            }
                           
                        }
                        if (tData->keyToken() == t_byte) 
                            if (!processByteXml(chainInfo, isAtten, sOffs, attrMode, tData->tagList())) {
                                std::cout<<"Error::PSM systemDriver chain definition: "<<hwItf.parentInstrInfo().getIndexName()
                                         <<":"<<hwItf.parentInstrInfo().getName()<<" ChainId="<<chainId<<std::endl;
                            }
                    }
                }
            }
            void processXmlTree(Tailor::TailorHwInterface &hwItf, Cosmos::XmlParser::TagSectionPtr xmlData) {
                const Cosmos::XmlParser::TagList &tagList(xmlData->tagList());
                for(unsigned int k(0); k < tagList.size(); ++k) 
                    if (tagList[k]->keyToken() == t_sChain) 
                        processChainXml(hwItf, tagList[k]->tagList());
            }

            void insert(Core::Instrument &instr) {

                if (_ima1Processed || (!_ima0PartNum.empty() && (instr.getSlotId() < 32)))
                    return; // Skip processing more than 1 PSM per Ima.

                Tailor::TailorHwInterface *hwItf(Tailor::TailorHwInterface::getInterface(&instr));
                if (!hwItf) {
                    std::cout<<"Error::PSM systemDriver setup: "<<instr.getIndexName()<<":"<<instr.getName()
                             <<", Non Tailor instrument detected"
                             <<std::endl;
                    return;
                }

                std::string fileId(instr.getId().partNum());
                if (!instr.getId().variationId().empty() && (atoi(instr.getId().variationId().c_str()) != 0)) 
                    fileId += "-" + instr.getId().variationId();

                if (!_ima0PartNum.empty() && (fileId == _ima0PartNum)) {
                    processXmlTree(*hwItf, _ima0Tree);
                    _ima1Processed = true;
                    return; // No need to reparse file.
                }

                std::string myFile(instr.getInstallDir()); // Get instr specific install directory
                if (!myFile.empty() && (myFile[myFile.length()-1] != '/')) myFile += '/';
                myFile += "/psm_" + fileId + ".xml"; // Append file destination
                Cosmos::XmlParser::FullFileBuffer parseFile(myFile.c_str());
                if (!parseFile) {
                    std::cout<<"Error::PSM systemDriver setup: "<<instr.getIndexName()<<":"<<instr.getName()
                             <<" "<<parseFile.errString()
                             <<"\n  File= "<<myFile
                             <<std::endl;
                    return;
                }
                Cosmos::XmlParser myParser;
                Cosmos::XmlParser::TagSectionPtr treeRoot(myParser.parseFile(parseFile, false, true));
                if (!treeRoot.valid()) {
                    std::cout<<"Error::PSM systemDriver setup: "<<instr.getIndexName()<<":"<<instr.getName()
                             <<", Empty file / non-xml file: \n  "<<myFile
                             <<std::endl;
                    return;
                }

                const Cosmos::XmlParser::ParseErrList &errList(myParser.getErrors());
                if (!errList.empty()) { // XML parser errors, accumulate the errors
                    std::cout<<"Error::PSM systemDriver setup: "<<instr.getIndexName()<<":"<<instr.getName()
                             <<", Xml Parse errors in file: \n  "<<myFile
                             <<std::endl;
                    std::cout<<"  Errors=";
                    const char *sep=" ";
                    for(unsigned int i = 0; i < errList.size(); ++i, sep=", ")
                        std::cout<<sep<<errList[i]->errText();
                    std::cout<<std::endl;
                    // Log errors but accept parsed structure;
                }

                processXmlTree(*hwItf, treeRoot); 

                if (instr.getSlotId() < 32) {
                    _ima0Tree = treeRoot;  // Save for ima1 re-usage if partNum matches.
                    _ima0PartNum = fileId;
                }
                else 
                    _ima1Processed = true;
            }

            void display(std::ostream &ostr, bool detail) {
                for(unsigned int i(0); i<_chainConfig.size(); ++i) {
                    struct SpiChainInfo *cInfo(_chainConfig[i]);
                    ostr<<" ChainCfg["<<i<<"] = "<<cInfo->spi->name()
                        <<" numBytes="<<cInfo->numBytes
                        <<" mode="<<cInfo->mode
                        <<" speed="<<cInfo->speed;
                    if (cInfo->attnDefault >= 0)
                        ostr<<" attnDefault="<<cInfo->attnDefault;
                    ostr<<" activeHigh="<<cInfo->activeHigh;
                    if (cInfo->attMsk.any())
                        ostr<<" attMsk="<<cInfo->attMsk;
                    ostr<<" bitMap["<<cInfo->bitMap.size()<<"]"
                        <<std::endl;
                }
            }

            ScanBit getScanBit(const Core::ResourceItem &rItem, int attrMode /* 0=Disconnect, 1=Attenuate, 2=AttenuateDup */) {
                int relId(rItem.getInstrRelativeId());
                if (isDPin(rItem.getInstrInfo())) relId = gxRemap[relId];
                int slotRelId(attrMode<<30 | rItem.getSlotId()<<16 | relId);
                for(unsigned int i(0); i<_chainConfig.size(); ++i) {
                    SlotRelId_BitMap::iterator itr(_chainConfig[i]->bitMap.find(slotRelId));
                    if (itr != _chainConfig[i]->bitMap.end())
                        return ScanBit(i, itr->second);
                }
                COSMOS_THROW(Cosmos::RuntimeError, "PSM scanchain setup error", ("Undefined bit for :"+rItem.getName()));
            }
            ChainData *getChainData(int chainId) {
                if ((chainId < 0) || (chainId >= (int)_chainConfig.size()))
                    COSMOS_THROW(Cosmos::RuntimeError, "PSM chain access error", "Undefined chain id");

                struct SpiChainInfo *cInfo(_chainConfig[chainId]);
                return new ChainData(cInfo->numBytes, cInfo->mode, cInfo->speed, *cInfo->spi, cInfo->attnDefault != 0, cInfo->activeHigh, cInfo->attMsk);
            }
        };

        StaticInfo():
            discRsrc(Core::Resource("PSM_Disconnect")),
            attnRsrc(Core::Resource("PSM_Attenuate")),
            attnDupRsrc(Core::Resource("PSM_AttenuateDup"))
        {
            if (!discRsrc.any() && !attnRsrc.any() && !attnDupRsrc.any()) {
                std::cout<<" **** No PSM Hardware detected"<<std::endl;
                return; // Nothing to do if no mappings.
            }

            Core::Resource psmTH("LTXC_TAILOR_TOPHAT");
            if (!psmTH.any()) return;

            SpiChainConfig chainConfig;
            for(Core::SlotRsrcIter sItr(psmTH); !sItr.atEnd(); ++sItr)
                chainConfig.insert(sItr.getInstrument());

            //chainConfig.display(std::cout, false);

            Cosmos::Mutex::Lock lock(mu);
            // Parse config definition and fill rItemMap.
            for(Core::RsrcItemIter rItr(discRsrc); !rItr.atEnd(); ++rItr)
                rItemConMap.insert(RItemBitMap::value_type(&rItr.getResourceItem(), chainConfig.getScanBit(rItr.getResourceItem(), 0))); // Disconnect
            for(Core::RsrcItemIter rItr(attnRsrc); !rItr.atEnd(); ++rItr)
                rItemAttnMap.insert(RItemBitMap::value_type(&rItr.getResourceItem(), chainConfig.getScanBit(rItr.getResourceItem(), 1))); // Attenuate
            for(Core::RsrcItemIter rItr(attnDupRsrc); !rItr.atEnd(); ++rItr)
                rItemAttnDupMap.insert(RItemBitMap::value_type(&rItr.getResourceItem(), chainConfig.getScanBit(rItr.getResourceItem(), 2))); // AttenuateDup

            // Verify all bits found.
            for(Core::RsrcItemIter rItr(discRsrc); !rItr.atEnd(); ++rItr)
                if (rItemConMap.find(&rItr.getResourceItem()) == rItemConMap.end()) {
                    std::cout<<"Error::PSM driver init: PsmDisonnect-Controlbit not found for "
                             <<rItr.getResourceItem()<<std::endl;
                }

            for(Core::RsrcItemIter rItr(attnRsrc); !rItr.atEnd(); ++rItr)
                if (rItemAttnMap.find(&rItr.getResourceItem()) == rItemAttnMap.end()) {
                    std::cout<<"Error::PSM driver init: PsmAttenuate-Controlbit not found for "
                             <<rItr.getResourceItem()<<std::endl;
                }

            for(Core::RsrcItemIter rItr(attnDupRsrc); !rItr.atEnd(); ++rItr)
                if (rItemAttnDupMap.find(&rItr.getResourceItem()) == rItemAttnDupMap.end()) {
                    std::cout<<"Error::PSM driver init: PsmAttenuateDup-Controlbit not found for "
                             <<rItr.getResourceItem()<<std::endl;
                }

            int numChains(-1);
            for(RItemBitMap::const_iterator itr(rItemConMap.begin()), etr(rItemConMap.end()); itr != etr; ++itr)
                if (numChains < itr->second.chainId()) numChains = itr->second.chainId();
            for(RItemBitMap::const_iterator itr(rItemAttnMap.begin()), etr(rItemAttnMap.end()); itr != etr; ++itr)
                if (numChains < itr->second.chainId()) numChains = itr->second.chainId();
            ++numChains; // convert max index to num chainsNeeded.

            for(int i(0); i < numChains; ++i) {
                chainTbl.push_back(chainConfig.getChainData(i));
                chainTbl.back()->clear();
            }

            /*std::cout<<" PSM init:  GotHere, numChains = "<<numChains
                     <<" rItemConMap.size = "<<rItemConMap.size()
                     <<" rItemAttnMap.size = "<<rItemAttnMap.size()
                     <<" rItemAttnDupMap.size = "<<rItemAttnDupMap.size()
                     <<" "<<discRsrc.getName()<<":"<<discRsrc.getNumResourceItems()
                     <<" "<<attnRsrc.getName()<<":"<<attnRsrc.getNumResourceItems()
                     <<" "<<attnDupRsrc.getName()<<":"<<attnDupRsrc.getNumResourceItems()
                     <<std::endl; */
        }
        ~StaticInfo() {
        }
    };
    StaticInfo &getStaticInfo() {
        static StaticInfo *self(new StaticInfo); // Compiler assure thread-safe onetime initialization.
        return *self;
    }
}

Psm PSM;

void Psm::Initialize()
{
    // Issue reset to PSM board to put all pins in a directConnect mode.
    StaticInfo &psm(getStaticInfo());
    if (psm.chainTbl.empty()) return;
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

    Cosmos::Mutex::Lock lock(psm.mu);
    for(unsigned int i(0); i < psm.chainTbl.size(); ++i) {
        psm.chainTbl[i]->clear();
        psm.chainTbl[i]->writeHw(hwc);
    }
}

void Psm::Disconnect(const PinML &pins)
{
    PSM_ConnectModeM1D modeM1d(pins.GetNumPins(), PSM_Disconnected); 
    Connect(pins, modeM1d);
}

void Psm::Connect(const PinML &pins,  const PSM_ConnectModeM &modeM){
    PSM_ConnectModeM1D modeM1d(pins.GetNumPins(), modeM);
    Connect(pins, modeM1d);
}

void Psm::Connect(const PinML &pins, const PSM_ConnectModeM1D &mode, bool forceLoad)
{
    StaticInfo &psm(getStaticInfo());
    if (psm.chainTbl.empty()) return;
    Cosmos::BitMask progChains;
    Cosmos::BitMask progBits;
    Cosmos::BitMask onBits;

    utl_IPinML ipins(UTL_GetInternalPinML(pins));
    utl_IPinMLIter piter(ipins.Begin());
    utl_IREnumM1DIter miter(mode, piter);

    Cosmos::Mutex::Lock lock(psm.mu);
    for( ; !piter.End(); ++piter) {
        const utl_PinSRec psRec(*piter);
        const Core::ResourceItem &ritem(psRec.GetTesterBusResourceItem());

        const StaticInfo::ScanBit *scanBit(0);
        const StaticInfo::RItemBitMap::iterator ritemConBit(psm.rItemConMap.find(&ritem));
        const StaticInfo::RItemBitMap::iterator ritemAttnBit(psm.rItemAttnMap.find(&ritem));
        const StaticInfo::RItemBitMap::iterator ritemAttnDupBit(psm.rItemAttnDupMap.find(&ritem));

        bool bitState(0);
        PSM_ConnectMode_ENUM pinMode((PSM_ConnectMode_ENUM) *miter);
        switch (pinMode) {
        case PSM_Attenuate:
        {
            if (ritemAttnBit != psm.rItemAttnMap.end()) {
                scanBit = &ritemAttnBit->second;
            }
            else if (ritemAttnDupBit != psm.rItemAttnDupMap.end()) {
                scanBit = &ritemAttnDupBit->second;
            }
            if (!scanBit) {
                std::stringstream detail;
                detail<<ritem;
                UTL_ReportError (UTL_ERR_INVALID_SETUP, "PSM.Connect: Attenuate not supported on pin",
                                 (*piter), StringS(detail.str().c_str()), __FILE__, __LINE__);
                continue; // Incase of utmode
            }
            bitState = 1;
            break;
        }
        case PSM_Disconnected:   bitState = 1;
        case PSM_DirectConnect:
        {
            if (ritemConBit != psm.rItemConMap.end())
                scanBit = &ritemConBit->second;
            else if (ritemAttnBit != psm.rItemAttnMap.end())
                scanBit = &ritemAttnBit->second;
            else if (ritemAttnDupBit != psm.rItemAttnDupMap.end())
                scanBit = &ritemAttnDupBit->second;
            break;
        }

        default:
            std::stringstream detail;
            detail<<"Mode="<<pinMode;
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "PSM.Connect: Unknown mode",
                             (*piter), StringS(detail.str().c_str()), __FILE__, __LINE__);
            continue; // Incase of utmode
        }

        bool isActiveHigh(psm.chainTbl[scanBit->chainId()]->isActiveHigh());
        bool bitIsAtten(psm.chainTbl[scanBit->chainId()]->isAtten(scanBit->chainBit()));
        if (bitIsAtten) bitState = !bitState; // PSM Atten control is inverted.

        if (!scanBit) {
            std::stringstream detail;
            detail<<ritem;
            UTL_ReportError (UTL_ERR_INVALID_SETUP, "PSM.Connect: NonMapped PSM pin",
                             (*piter), StringS(detail.str().c_str()), __FILE__, __LINE__);
            continue; // Incase of utmode
        }

        // Accumulate program bits to check for inconsistent setup.
        if (!progBits[scanBit->uniqueId()]) {
            progBits += scanBit->uniqueId();
            if (bitState) onBits += scanBit->uniqueId(); //
        }
        else if (bitState != onBits[scanBit->uniqueId()]) {
            std::stringstream detail;
            detail<<"Mode="<<pinMode;
            UTL_ReportError (UTL_ERR_INVALID_SETUP, "PSM.Connect: Mixed bit assignment",
                             (*piter), StringS(detail.str().c_str()), __FILE__, __LINE__);
            continue; // Incase of utmode
        }

        // Update scanImage for changes.
        unsigned char byteMsk(1<<(scanBit->byteBit()));
        if (isActiveHigh) { // PSM8
            if (pinMode == PSM_Attenuate) { // Attenuate
                progChains += scanBit->chainId();

                if (ritemConBit != psm.rItemConMap.end()) {
                    scanBit = &ritemConBit->second;
                    byteMsk = 1<<(scanBit->byteBit());
                    psm.chainTbl[scanBit->chainId()]->scanImage()[scanBit->byteNum()] |= byteMsk;
                }

                if (ritemAttnBit != psm.rItemAttnMap.end()) {
                    scanBit = &ritemAttnBit->second;
                    byteMsk = 1<<(scanBit->byteBit());
                    psm.chainTbl[scanBit->chainId()]->scanImage()[scanBit->byteNum()] |= byteMsk;
                }

                if (ritemAttnDupBit != psm.rItemAttnDupMap.end()) {
                    scanBit = &ritemAttnDupBit->second;
                    byteMsk = 1<<(scanBit->byteBit());
                    psm.chainTbl[scanBit->chainId()]->scanImage()[scanBit->byteNum()] |= byteMsk;
                }
            }
            if (pinMode == PSM_Disconnected) { // Disconnected
                progChains += scanBit->chainId();
                if (ritemConBit != psm.rItemConMap.end()) {
                    scanBit = &ritemConBit->second;
                    byteMsk = 1<<(scanBit->byteBit());
                    psm.chainTbl[scanBit->chainId()]->scanImage()[scanBit->byteNum()] |= byteMsk;
                }

                if (ritemAttnBit != psm.rItemAttnMap.end()) {
                    scanBit = &ritemAttnBit->second;
                    byteMsk = 1<<(scanBit->byteBit());
                    psm.chainTbl[scanBit->chainId()]->scanImage()[scanBit->byteNum()] &= ~byteMsk;
                }

                if (ritemAttnDupBit != psm.rItemAttnDupMap.end()) {
                    scanBit = &ritemAttnDupBit->second;
                    byteMsk = 1<<(scanBit->byteBit());
                    psm.chainTbl[scanBit->chainId()]->scanImage()[scanBit->byteNum()] &= ~byteMsk;
                }
            }
            if (pinMode == PSM_DirectConnect) { // DirectConnect
                progChains += scanBit->chainId();
                if (ritemConBit != psm.rItemConMap.end()) {
                    scanBit = &ritemConBit->second;
                    byteMsk = 1<<(scanBit->byteBit());
                    psm.chainTbl[scanBit->chainId()]->scanImage()[scanBit->byteNum()] &= ~byteMsk;
                }

                if (ritemAttnBit != psm.rItemAttnMap.end()) {
                    scanBit = &ritemAttnBit->second;
                    byteMsk = 1<<(scanBit->byteBit());
                    psm.chainTbl[scanBit->chainId()]->scanImage()[scanBit->byteNum()] &= ~byteMsk;
                }

                if (ritemAttnDupBit != psm.rItemAttnDupMap.end()) {
                    scanBit = &ritemAttnDupBit->second;
                    byteMsk = 1<<(scanBit->byteBit());
                    psm.chainTbl[scanBit->chainId()]->scanImage()[scanBit->byteNum()] &= ~byteMsk;
                }
            }
        }
        else { // PSM1, PSM5, PSM7, PSM8 HDVI Pins
            if (bitState == 1) { // Program bit if needed and mark chains needing write.
                if (pinMode == PSM_Attenuate) { // Attenuate
                    progChains += scanBit->chainId();

                    if (ritemConBit != psm.rItemConMap.end()) {
                        scanBit = &ritemConBit->second;
                        byteMsk = 1<<(scanBit->byteBit());
                        psm.chainTbl[scanBit->chainId()]->scanImage()[scanBit->byteNum()] |= byteMsk;
                    }

                    if (ritemAttnBit != psm.rItemAttnMap.end()) {
                        scanBit = &ritemAttnBit->second;
                        byteMsk = 1<<(scanBit->byteBit());
                        psm.chainTbl[scanBit->chainId()]->scanImage()[scanBit->byteNum()] &= ~byteMsk;
                    }

                    if (ritemAttnDupBit != psm.rItemAttnDupMap.end()) {
                        scanBit = &ritemAttnDupBit->second;
                        byteMsk = 1<<(scanBit->byteBit());
                        psm.chainTbl[scanBit->chainId()]->scanImage()[scanBit->byteNum()] &= ~byteMsk;
                    }
                }
                else { // Disconnected
                    progChains += scanBit->chainId();
                    if (ritemConBit != psm.rItemConMap.end()) {
                        scanBit = &ritemConBit->second;
                        byteMsk = 1<<(scanBit->byteBit());
                        psm.chainTbl[scanBit->chainId()]->scanImage()[scanBit->byteNum()] |= byteMsk;
                    }

                    if (ritemAttnBit != psm.rItemAttnMap.end()) {
                        scanBit = &ritemAttnBit->second;
                        byteMsk = 1<<(scanBit->byteBit());
                        psm.chainTbl[scanBit->chainId()]->scanImage()[scanBit->byteNum()] |= byteMsk;
                    }

                    if (ritemAttnDupBit != psm.rItemAttnDupMap.end()) {
                        scanBit = &ritemAttnDupBit->second;
                        byteMsk = 1<<(scanBit->byteBit());
                        psm.chainTbl[scanBit->chainId()]->scanImage()[scanBit->byteNum()] |= byteMsk;
                    }
                }
            }
            else { // DirectConnect
                progChains += scanBit->chainId();
                if (ritemConBit != psm.rItemConMap.end()) {
                    scanBit = &ritemConBit->second;
                    byteMsk = 1<<(scanBit->byteBit());
                    psm.chainTbl[scanBit->chainId()]->scanImage()[scanBit->byteNum()] &= ~byteMsk;
                }

                if (ritemAttnBit != psm.rItemAttnMap.end()) {
                    scanBit = &ritemAttnBit->second;
                    byteMsk = 1<<(scanBit->byteBit());
                    psm.chainTbl[scanBit->chainId()]->scanImage()[scanBit->byteNum()] &= ~byteMsk;
                }

                if (ritemAttnDupBit != psm.rItemAttnDupMap.end()) {
                    scanBit = &ritemAttnDupBit->second;
                    byteMsk = 1<<(scanBit->byteBit());
                    psm.chainTbl[scanBit->chainId()]->scanImage()[scanBit->byteNum()] &= ~byteMsk;
                }
            }
        }
    }

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    if (!forceLoad) { // Program changed chains.
        for(Cosmos::BitMask::iterator cId(progChains.begin()); !cId.atEnd(); ++cId)
            psm.chainTbl[*cId]->writeHw(hwc); // Write data to HW.
    }
    else { // Write all chains to HW.
        for(unsigned int i(0); i<psm.chainTbl.size(); ++i) 
            psm.chainTbl[i]->writeHw(hwc); // Write data to HW.
    }
}
PSM_ConnectModeM1D Psm::GetConnectMode(const PinML &pins)
{
    // Set default state for non controlled pins to be DirectConnect.
    PSM_ConnectModeM1D mode(pins.GetNumPins(), PSM_DirectConnect);

    StaticInfo &psm(getStaticInfo());
    if (psm.chainTbl.empty()) return mode;

    Cosmos::Mutex::Lock lock(psm.mu);
    utl_IPinML ipins(UTL_GetInternalPinML(pins));
    utl_IPinMLIter piter(ipins.Begin());
    utl_IRWEnumM1DIter miter(mode, piter);

    for( ; !piter.End(); ++piter) {
        const Core::ResourceItem &ritem(piter->GetTesterBusResourceItem());
        const StaticInfo::ScanBit *scanBit(0);
        const StaticInfo::ScanBit *scanConBit(0);
        const StaticInfo::ScanBit *scanAttnBit(0);
        const StaticInfo::RItemBitMap::iterator ritemConBit(psm.rItemConMap.find(&ritem));
        const StaticInfo::RItemBitMap::iterator ritemAttnBit(psm.rItemAttnMap.find(&ritem));
        const StaticInfo::RItemBitMap::iterator ritemAttnDupBit(psm.rItemAttnDupMap.find(&ritem));

        if (ritemAttnBit != psm.rItemAttnMap.end()) { // This is when attenuation exists without connection
            scanBit = &ritemAttnBit->second;
        }
        else if (ritemAttnDupBit != psm.rItemAttnDupMap.end()) { // This is when attenuation exists without connection
            scanBit = &ritemAttnDupBit->second;
        }
        else if (ritemConBit != psm.rItemConMap.end()) {
            scanBit = &ritemConBit->second;
        } 

        bool isActiveHigh(psm.chainTbl[scanBit->chainId()]->isActiveHigh());
        bool bitIsAtten(psm.chainTbl[scanBit->chainId()]->isAtten(scanBit->chainBit()));
        bool bitStateAttn(true);
        bool bitStateCon(true);

        if (isActiveHigh) { // PSM8 GX pins
            if (ritemAttnBit != psm.rItemAttnMap.end()) { // This is when attenuation exists without connection
                scanAttnBit = &ritemAttnBit->second;
                unsigned char byteMsk(1<<(scanAttnBit->byteBit()));
                bitStateAttn = ((psm.chainTbl[scanAttnBit->chainId()]->scanImage()[scanAttnBit->byteNum()] & byteMsk) == 0);
            }
            if (ritemConBit != psm.rItemConMap.end()) {
                scanConBit = &ritemConBit->second;
                unsigned char byteMsk(1<<(scanConBit->byteBit()));
                if (psm.chainTbl[scanConBit->chainId()]->isAtten(scanConBit->chainBit())) {
                    bitStateCon = ((psm.chainTbl[scanConBit->chainId()]->scanImage()[scanConBit->byteNum()] & byteMsk) == 0);
                }
                else {
                    bitStateCon = ((psm.chainTbl[scanConBit->chainId()]->scanImage()[scanConBit->byteNum()] & byteMsk) == 0);
                }
            }

            if (!bitIsAtten && bitStateCon)
                *miter = PSM_DirectConnect;
            else {
                if (bitStateAttn && bitStateCon) {
                  *miter = PSM_DirectConnect;
                }
                else if (bitStateAttn && !bitStateCon) {
                  *miter = PSM_Disconnected;
                }
                else if (!bitStateAttn && !bitStateCon) {
                  *miter = PSM_Attenuate;
                }
                else { // !bitStateAttn && bitStateCon
                    std::stringstream detail;
                    detail<<"bitStateAttn="<<bitStateAttn<<" bitStateCon="<<bitStateCon;
                    UTL_ReportError (UTL_ERR_INVALID_SETUP, "PSM.GetConnectMode: Reached unknown state",
                                     (*piter), StringS(detail.str().c_str()), __FILE__, __LINE__);
                }
            }
        }
        else { // PSM1, PSM5, PSM7, PSM8 HDVI Pins
            if (ritemAttnBit != psm.rItemAttnMap.end()) { // This is when attenuation exists without connection
                scanAttnBit = &ritemAttnBit->second;
                unsigned char byteMsk(1<<(scanAttnBit->byteBit()));
                *miter = (((psm.chainTbl[scanAttnBit->chainId()]->scanImage()[scanAttnBit->byteNum()] & byteMsk) == 0)
                          ? PSM_Attenuate : PSM_DirectConnect);
            }
            if (ritemConBit != psm.rItemConMap.end()) {
                scanConBit = &ritemConBit->second;
                unsigned char byteMsk(1<<(scanConBit->byteBit()));
                if (psm.chainTbl[scanConBit->chainId()]->isAtten(scanConBit->chainBit())) {
                    *miter = (((psm.chainTbl[scanConBit->chainId()]->scanImage()[scanConBit->byteNum()] & byteMsk) == 0)
                              ? PSM_Attenuate : PSM_DirectConnect);
                }
                else {
                    *miter = (((psm.chainTbl[scanConBit->chainId()]->scanImage()[scanConBit->byteNum()] & byteMsk) == 0)
                              ? PSM_DirectConnect : PSM_Disconnected);
                }
            }
        }
    }
    return mode;
}

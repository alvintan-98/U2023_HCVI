/****************************************************************************\
* (c) Copyright 2017-2017, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/
// builtinPats.cpp
// This contains the builtin pattern objects for the Helios instrument.
// *****************************************************************************
#include "builtInPats.h" // First include to assure standalone compile
#include "manageHwRuntime.h"
#include "cosmlib/string_util/EnvAccess.h"
#include <algorithm>
// For SV3D registers.
#include "config/phx_hsi1x/SV3D_RegDefinition.h"
#include "support_lib/hsix/resource_converter/sv3dResourceConverter.h"

using namespace LTXC;
using namespace UTL;
using Helios::BuiltinPat;
using Helios::DataGen;
using Helios::SV3DResourceConverter;

//-------------------------------------------------------------------------------
namespace {
    bool dbgPrintBip(Cosmos::EnvAccess::getInt("HELIOS_DRIVER_DEBUG") & 0x0010);
    //---------------------------------------------------------------
    class DGenManager {
        Cosmos::ManagedObjectMap<std::string, DataGen> _dgenMap;
        DataGen *_allZero;

        void insertDGen(DataGen *dg) {
            _dgenMap.insert(dg->getName(), dg);
        }

        DGenManager();
        ~DGenManager() {}

    public:
        static DGenManager &get() {
            static DGenManager *self(new DGenManager); // Compiler assures treadsafe one-time startup.
            return *self;
        }

        DataGen *determineDataGen(const std::string& name) const {
            std::string name_uppercase(name);
            transform(name.begin(), name.end(), name_uppercase.begin(), ::toupper);
            DataGen *dg(_dgenMap.find(name_uppercase));
            if (!dg) return _allZero;
            return dg;
        }

    private: // Disallow copies of any kind.
        DGenManager(const DGenManager&);
        DGenManager &operator=(const DGenManager&);
    };

    unsigned int makeMask(int nbits) {
        unsigned int msk(0);
        while(--nbits>=0) {
            msk <<= 1;
            msk |= 1;
        }
        return msk;
    }

    class PrbsGen : public DataGen {
        unsigned int _selCode;
        unsigned int (*_pGen)(unsigned int);
        ~PrbsGen() {} // Can only be disposed with baseclass destroy method.
    public:
        PrbsGen(const std::string &n, unsigned int sc, bool iv, unsigned int(*pg)(unsigned int)):
            DataGen(n, !iv, (Helios::RuntimeManager::PatternStore::PrbsPType), 1), _selCode(sc), _pGen(pg) {} // Remember, HSI HW is inverted.
        unsigned int handleInvert(unsigned int val) const {
            return DataGen::handleInvert(~val); // SV3D Prbs is invert of selection.
        }
        void fillImage(unsigned int symSize, unsigned int numSyms, 
                       unsigned int startSeed, Cosmos::ArrayOfOctet&) const;
        void getSignature(unsigned int sigSize, unsigned int offset, Cosmos::ArrayOfInt&) const;
        unsigned int  getPatLen() const { return _selCode; }
        unsigned int  getPatVal(unsigned int seed) const { return _pGen(seed); }
        void initForStart(Core::HWContext&, bool tx) const;
        bool usesPrbsBuiltin(const Core::Resource&) const { return true; }
    private: // Disallow copies of any kind.
        PrbsGen(const PrbsGen&);
        PrbsGen &operator=(const PrbsGen&);
    };
    class FixedPat : public DataGen {
        unsigned int _selCode;
        unsigned int _patVal;
        unsigned int _patLen;
        ~FixedPat() {} // Can only be disposed with baseclass destroy method.
    public:
        FixedPat(const std::string &n, unsigned int sc, bool iv, unsigned int pv, int pl, int ps):
            DataGen(n, iv, (Helios::RuntimeManager::PatternStore::UserPType)+sc, ps/pl), _patVal(pv), _patLen(pl), _selCode(sc) {
            _patVal &= makeMask(_patLen); // Assure pat can or into fill generation.
        }
        void fillImage(unsigned int symSize, unsigned int numSyms, 
                       unsigned int startSeed, Cosmos::ArrayOfOctet&) const;
        void getSignature(unsigned int sigSize, unsigned int offset, Cosmos::ArrayOfInt&) const;
        unsigned int  getPatLen() const { return _patLen;  }
        unsigned int  getPatVal(unsigned int) const { return _patVal; }
    private: // Disallow copies of any kind.
        FixedPat(const FixedPat&);
        FixedPat &operator=(const FixedPat&);
    };

    unsigned int pGen5(unsigned int seed) {
        int lsb = seed & 0x00000001; // lfsr[1]
        lsb ^= (((seed & 0x00000002) == 0) ? 0 : 1); // lfsr[2]
        lsb ^= (((seed & 0x00000008) == 0) ? 0 : 1); // lfsr[4]
        lsb ^= (((seed & 0x00000010) == 0) ? 0 : 1); // lfsr[5]
        return ((seed<<1)+lsb) & 0x1f;
    }
    unsigned int pGen7(unsigned int seed) {
        int lsb = (((seed & 0x00000040) == 0) ? 0 : 1); // lfsr[7]
        lsb    ^= (((seed & 0x00000020) == 0) ? 0 : 1); // lfsr[6]
        return ((seed<<1)+lsb) & 0x7f;
    }
    unsigned int pGen9(unsigned int seed) {
        int lsb = (((seed & 0x00000010) == 0) ? 0 : 1); // lfsr[5]
        lsb    ^= (((seed & 0x00000100) == 0) ? 0 : 1); // lfsr[9]
        return ((seed<<1)+lsb) & 0x1ff;
    }
    unsigned int pGen11(unsigned int seed) {
        int lsb = (((seed & 0x00000100) == 0) ? 0 : 1); // lfsr[9]
        lsb    ^= (((seed & 0x00000400) == 0) ? 0 : 1); // lfsr[11]
        return ((seed<<1)+lsb) & 0x7ff;
    }
    unsigned int pGen13(unsigned int seed) {
        int lsb = (((seed & 0x00000100) == 0) ? 0 : 1); // lfsr[9]
        lsb    ^= (((seed & 0x00000200) == 0) ? 0 : 1); // lfsr[10]
        lsb    ^= (((seed & 0x00000800) == 0) ? 0 : 1); // lfsr[12]
        lsb    ^= (((seed & 0x00001000) == 0) ? 0 : 1); // lfsr[13]
        return ((seed<<1)+lsb) & 0x1fff;
    }
    unsigned int pGen15(unsigned int seed) {
        int lsb = (((seed & 0x00002000) == 0) ? 0 : 1); // lfsr[14]
        lsb    ^= (((seed & 0x00004000) == 0) ? 0 : 1); // lfsr[15]
        return ((seed<<1)+lsb) & 0x7fff;
    }
    unsigned int pGen21(unsigned int seed) {
        int lsb = (((seed & 0x00040000) == 0) ? 0 : 1); // lfsr[19]
        lsb    ^= (((seed & 0x00100000) == 0) ? 0 : 1); // lfsr[21]
        return ((seed<<1)+lsb) & 0x1fffff;
    }
    unsigned int pGen23(unsigned int seed) {
        int lsb = (((seed & 0x00020000) == 0) ? 0 : 1); // lfsr[18]
        lsb    ^= (((seed & 0x00400000) == 0) ? 0 : 1); // lfsr[23]
        return ((seed<<1)+lsb) & 0x7fffff;
    }
    unsigned int pGen31(unsigned int seed) {
        int lsb = (((seed & 0x08000000) == 0) ? 0 : 1); // lfsr[28]
        lsb    ^= (((seed & 0x40000000) == 0) ? 0 : 1); // lfsr[31]
        return ((seed<<1)+lsb) & 0x7fffffff;
    }
}

DGenManager::DGenManager():
    _allZero(new FixedPat("ALL_ZERO", Helios::RuntimeManager::PatternStore::BltInZeroIdx,  false, 0x00, 8, 512))
{
    insertDGen(_allZero);
    insertDGen(new FixedPat("ALL_ONE",  Helios::RuntimeManager::PatternStore::BltInOneIdx,   false, 0xff, 8, 512));
    insertDGen(new FixedPat("TOGGLE",   Helios::RuntimeManager::PatternStore::BltInToggIdx,  false, 0xaa, 8, 512));
    insertDGen(new FixedPat("K28_5",    Helios::RuntimeManager::PatternStore::BltInK28p5Idx, false, 0x3eb05, 20, 2560));

    insertDGen(new PrbsGen("PRBS5",       5, false, pGen5));
    insertDGen(new PrbsGen("PRBS5_INV",   5, true,  pGen5));
    insertDGen(new PrbsGen("PRBS7",       7, false, pGen7));
    insertDGen(new PrbsGen("PRBS7_INV",   7, true,  pGen7));
    insertDGen(new PrbsGen("PRBS9",       9, false, pGen9));
    insertDGen(new PrbsGen("PRBS9_INV",   9, true,  pGen9));
    insertDGen(new PrbsGen("PRBS11",     11, false, pGen11));
    insertDGen(new PrbsGen("PRBS11_INV", 11, true,  pGen11));
    insertDGen(new PrbsGen("PRBS13",     13, false, pGen13));
    insertDGen(new PrbsGen("PRBS13_INV", 13, true,  pGen13));
    insertDGen(new PrbsGen("PRBS15",     15, false, pGen15));
    insertDGen(new PrbsGen("PRBS15_INV", 15, true,  pGen15));
    insertDGen(new PrbsGen("PRBS21",     21, false, pGen21));
    insertDGen(new PrbsGen("PRBS21_INV", 21, true,  pGen21));
    insertDGen(new PrbsGen("PRBS23",     23, false, pGen23));
    insertDGen(new PrbsGen("PRBS23_INV", 23, true,  pGen23));
    insertDGen(new PrbsGen("PRBS31",     31, false, pGen31));
    insertDGen(new PrbsGen("PRBS31_INV", 31, true,  pGen31));
}

void PrbsGen::fillImage(unsigned int symSize, unsigned int numSyms, 
                        unsigned int seed, Cosmos::ArrayOfOctet &arr) const
{
    unsigned char *byteArr(arr.getBuffer());
    int numBits(symSize * numSyms);
    int genBits(numBits);
    if (!seed) seed = 1;
    unsigned int strt(seed);
    for(int i(0); i < numBits; ++i) {
        unsigned char bmsk(0x80>>(i%8)); // Image at this point is hw based MSB first.
        if (handleInvert(seed = getPatVal(seed)) & 1) byteArr[i/8] |=  bmsk;
        else                                          byteArr[i/8] &= ~bmsk;
    }
    if (dbgPrintBip) 
        std::cout<<" PrbsGen: "<<genBits<<" : "<<strt<<" "<<seed<<std::endl; 
}

void PrbsGen::getSignature(unsigned int sigSize, unsigned int offset, Cosmos::ArrayOfInt &arr) const
{
    int prbsRep((1<<_selCode)-1);
    offset = offset % prbsRep;
    unsigned int genSize(0);
    unsigned int seed = 1;
    unsigned int strt(seed);
    for(unsigned int idx(0); genSize < (sigSize); ++idx) {
        seed = getPatVal(seed);
        if (idx >= offset) {
            unsigned int bmsk(0x1<<(genSize%32)); // Image at this point is hw based MSB first.
            // use prbs invert for signature
            if ((~seed) & 1) arr[genSize/32] |=  bmsk;
            else             arr[genSize/32] &= ~bmsk;
            genSize++;
        }

    }
    if (dbgPrintBip) 
        std::cout<<" PrbsSignatureGen: "<<(sigSize)<<" : "<<strt<<" "<<seed<<std::endl; 
}

// lanes must be pushed into hwc by a caller
void PrbsGen::initForStart(Core::HWContext &hwc, bool tx) const
{

    Helios::RuntimeManager::Reference().waitForCommitDataRate(); // call this method before any SV3D register read/write

    // We require that parent stuffed a converted resource in context.
    Core::Register &reg(hwc.getRegister());
    using namespace HELIOS::SV3D; // For registers;
    if (tx) {
        for(Core::SegmentRsrcIter segLaneItr(hwc.getResource()); !segLaneItr.atEnd(); ++segLaneItr) {
            reg.setResource(*segLaneItr);
            reg.write(PAT_PRBS_TX, _selCode);
        }
    }
    else {
        for(Core::SegmentRsrcIter segLaneItr(hwc.getResource()); !segLaneItr.atEnd(); ++segLaneItr) {
            reg.setResource(*segLaneItr);
            reg.write(PAT_PRBS_RX,  _selCode);
        }
    }

    HwStorage::initForStart(hwc, tx);
}

//--------------------------------------------------------------------------------
void FixedPat::fillImage(unsigned int symSize, unsigned int numSyms, 
                         unsigned int seed, Cosmos::ArrayOfOctet &arr) const
{
    union {
        unsigned char bytes[8];
        unsigned long long whole;
    } splitter;

    unsigned char *byteArr(arr.getBuffer());
    unsigned int numBits(symSize * numSyms);
    unsigned int genBits(0);
    unsigned int validBits(0);
    unsigned int spaceBits(0);
    splitter.whole = handleInvert(seed = getPatVal(seed)); // Initialize with the startSeed.
    int shift(getPatLen());
    while(true) {
        splitter.whole <<= shift;
        validBits += shift;
        spaceBits += shift;            
        if (validBits >= 40) {
            *byteArr++ = splitter.bytes[4]; // Extract shifter bits 39-32.
            genBits   += 8;
            if (genBits >= numBits) break;
            validBits -= 8;
        }

        if (spaceBits >= getPatLen()) {
            splitter.whole |= handleInvert(seed = getPatVal(seed));
            spaceBits -= getPatLen();
            shift = getPatLen();
        }
        else shift = getPatLen() - spaceBits; // Align for insertion.

        if ((validBits+shift) > 40) // Assure we do not shift out valid bits.
            shift = 40 - validBits;
    }
}

void FixedPat::getSignature(unsigned int sigSize, unsigned int offset, Cosmos::ArrayOfInt &arr) const
{
    if (_selCode == Helios::RuntimeManager::PatternStore::BltInK28p5Idx) { // KK_ToDo handle offset
        // There is difference in patVal data between DGenManager() and loadBuiltins(), hence signature is hard coded.
        unsigned int patVal=0x06be5;
        unsigned int patLen = 20;
        offset = offset % patLen;
        for(unsigned int i(offset), genSize(0); genSize < (sigSize); ++i, ++genSize) {           
            unsigned int patMsk(0x1 << (i % patLen));
            unsigned int bmskMsb(0x1 << (genSize % 32));
            if (!(patVal & patMsk)) { arr[genSize/32] &= ~bmskMsb; } 
            else                    { arr[genSize/32] |= bmskMsb;  }
        }
    }
    else {
        offset = offset % _patLen;
        for(unsigned int i(offset), genSize(0); genSize < (sigSize); ++i, ++genSize) {           
            unsigned int patMsk(0x1 << (i % _patLen));
            unsigned int bmskMsb(0x1<<(genSize % 32));
            if (!(_patVal & patMsk)) { arr[genSize/32] &= ~bmskMsb; } 
            else                     { arr[genSize/32] |= bmskMsb;  }
        }
    }
}

//--------------------------------------------------------------------------------
DataGen::DataGen(const std::string &n, bool iv, unsigned int hwid, unsigned int ldRpts):
    HwStorage(ldRpts, Cosmos::PooledString(("BuiltIn:"+n).c_str())), _name(n), _invert(iv)
{
    //Core::Resource lanes(Helios::UTL_INSTR_NAME_HSI_COMMON);
    Core::Resource lanes("Helios_SV3D");
    HwStorage::accessHwLaneIdMap()->assign(lanes, hwid);
    HwStorage::setLastHwUpdateCount(-1); // Builtin patterns are always valid.
}

//--------------------------------------------------------------------------------
BuiltinPat::BuiltinPat(const UserWaveform &p, const std::string &name, unsigned int symSize, 
                       const UTL::SerdesWaveletControlSettingsStruct &cset):
    _parent(p), _numRepeats(cset.Repeat), _seed(0)
{
    if (dbgPrintBip) 
        std::cout<<" BuiltinPat: "<<name
                 <<" WName:"<<cset.WaveformName
                 <<" Rpt:"<<cset.Repeat
                 <<" Sub:"<<cset.Subrate
                 <<" Sync:"<<cset.Sync<<" "<<cset.SyncDetected
                 <<" SymCount:"<<cset.SymbolCount
                 <<" Seed:"<<cset.SeedValue
                 <<" KeepAlive:"<<cset.KeepAlive<<" "<<cset.KeepAliveDetected
                 <<" SymA:"<<cset.SymbolAddress
                 <<" Loop:"<<cset.LoopNumber
                 <<" End:"<<cset.EndLoop
                 <<" SymSize:"<<symSize
                 <<std::endl;

    setImageReference(p, symSize, cset.SymbolCount);
    setHwStorage(DGenManager::get().determineDataGen(name));
}    

BuiltinPat::BuiltinPat(const UserSequence &p, const std::string &name):
    _parent(p), _numRepeats(0), _seed(0)
{
    setImageReference(p, p.getSymbolSize(), 1);
    setHwStorage(DGenManager::get().determineDataGen(name));
}    

BuiltinPat::~BuiltinPat()
{
}

const Helios::ImageLaneMem &BuiltinPat::getImageLaneMap() const 
{
    DataGen *dgen(static_cast<DataGen*>(getHwStorage()));
    if (_imageLaneMap.empty() && dgen != 0) {
        const SV3DResourceConverter parLanes(_parent.getPins().GetFilteredTesterBusResource());
        unsigned int numBits(getSymbolSize() * getNumSymbols());

        Cosmos::ArrayOfOctet userArr((numBits+7)/8); // Each assign separate array.
        dgen->fillImage(getSymbolSize(), getNumSymbols(), _seed, userArr);
        _imageLaneMap.assign(parLanes, BitImage(userArr, numBits));
    }
    return _imageLaneMap;
}
 
bool BuiltinPat::isLoaded(Core::HWContext&) const
{
    return true;
}

bool BuiltinPat::validateImage(const UserData&)
{
    return true; // Builtin is always valid.
}

bool BuiltinPat::loadImage(Core::HWContext&, bool)
{
    // Builtin has nothing to load. It is always loaded.
    return true;
}

void BuiltinPat::printInfo(std::ostream &ostr)
{
    DataGen *dgen(static_cast<DataGen*>(getHwStorage()));
    ostr<<"BuiltInImage:";
    if (dgen) ostr<<dgen->getName();
    ostr<<" "<<getSymbolSize()*getNumSymbols();
    if (isContinuous()) ostr<<", Cont";
    ostr<<std::endl;
}


//--------------------------------------------------------------------------------

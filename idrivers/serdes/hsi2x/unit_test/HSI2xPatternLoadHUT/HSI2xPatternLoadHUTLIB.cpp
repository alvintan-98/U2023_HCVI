//-----------------------------------------------------------------------------
// HSI2xPatternLoadHUTLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests the pattern load functionality for the HXS2x drivers.
// This test verifies the pattern load for the RX and TX pins. The TX
// pins are tested upto 8G bits of pattern data.  
// 
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include <Unison.h>
#include <PinSupport.h>
#include <Device.hxx>
#include <TestProg.hxx>

#include <unit_test/LtxUtso.h>
#include "UnisonDriver.h"

#include "cosmlib/numeric/EngValue.h"
#include "config/phx_hsi1x/HeliosGlobals.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SitelessHwResource.h"
#include "testerbus/manager/TesterBusIf.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/i2c/I2cGpio.h"
#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoard.h"
#include <iomanip>
//#include <boost/lexical_cast.hpp>
#include "cosmlib/string_util/EnvAccess.h"

// For registers.
#include "config/phx_hsi1x/SV3D_RegDefinition.h"
#include "XDB/Phoenix/derived/registers/PHX_HSI2x.h"
#include "support_lib/hsix/resource_converter/sv3dResourceConverter.h"


using namespace LTXC;
using Helios::SV3DResourceConverter;

bool load8MPat = true;
bool load128MPat = true;
bool load1GPat = true;
bool load2GPat = true;
bool load4GPat = true;
bool load8GPat = true;
bool testUserDefinedLoad = true;
bool testS1DInterface = true;
bool testM1DInterface = true;
bool testS2DInterface = true;
bool testM2DInterface = true;
bool singleSiteTests = true;
bool multipleSiteTests = true;
bool verifyTxData = false;
int  userLoadSizePages = 10;
bool isExtendTest = false;

TEST(GetOpVars)
{

    load8MPat = true;
    load128MPat = true;
    load1GPat = true;
    load2GPat = true;
    load4GPat = true;
    load8GPat = true;
    testUserDefinedLoad = true;
    testS1DInterface = true;
    testM1DInterface = true;
    testS2DInterface = true;
    testM2DInterface = true;
    singleSiteTests = true;
    multipleSiteTests = true;
    verifyTxData = false;
    userLoadSizePages = 10;
    isExtendTest = false;
    std::cout << "Checking OPVars " << std::endl;

    OpVar isExtendTest_var = OpVar::Find("IsExtendTest");
    if (isExtendTest_var.Valid()) {
        isExtendTest = isExtendTest_var.GetContent().GetBoolValue()[ActiveSites.Begin().GetValue()];
    }

    OpVar test8M_var = OpVar::Find("Test8MLoad");
    if (test8M_var.Valid()) {
        const Expression expr = test8M_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) 
           load8MPat = false;
    }

    OpVar test128M_var = OpVar::Find("Test128MLoad");
    if (test128M_var.Valid()) {
        const Expression expr = test128M_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) 
            load128MPat = false;
    }

    OpVar test1G_var = OpVar::Find("Test1GLoad");
    if (test1G_var.Valid()) {
        const Expression expr = test1G_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) 
            load1GPat = false;
    }

    OpVar test2G_var = OpVar::Find("Test2GLoad");
    if (test2G_var.Valid()) {
        const Expression expr = test2G_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) 
            load2GPat = false;
    }

    OpVar test4G_var = OpVar::Find("Test4GLoad");
    if (test4G_var.Valid()) {
        const Expression expr = test4G_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) 
            load4GPat = false;
    }

    OpVar test8G_var = OpVar::Find("Test8GLoad");
    if (test8G_var.Valid()) {
        const Expression expr = test8G_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) 
            load8GPat = false;
    }

    OpVar testUserDefined_var = OpVar::Find("TestUserDefinedLoad");
    if (testUserDefined_var.Valid()) {
        const Expression expr = testUserDefined_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) 
            testUserDefinedLoad = false;
    }

    OpVar testS1D_var = OpVar::Find("TestS1DInterface");
    if (testS1D_var.Valid()) {
        const Expression expr = testS1D_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) 
            testS1DInterface = false;
        if ( isExtendTest ) testS1DInterface = true;
    }

    OpVar testM1D_var = OpVar::Find("TestM1DInterface");
    if (testM1D_var.Valid()) {
        const Expression expr = testM1D_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) 
            testM1DInterface = false;
        if ( isExtendTest ) testM1DInterface = true;
    }

    OpVar testS2D_var = OpVar::Find("TestS2DInterface");
    if (testS2D_var.Valid()) {
        const Expression expr = testS2D_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) 
            testS2DInterface = false;
        if ( isExtendTest ) testS2DInterface = true;
    }

    OpVar testM2D_var = OpVar::Find("TestM2DInterface");
    if (testM2D_var.Valid()) {
        const Expression expr = testM2D_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) 
            testM2DInterface = false;
    }

    OpVar singleSites_var = OpVar::Find("SingleSiteTests");
    if (singleSites_var.Valid()) {
        const Expression expr = singleSites_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) 
            singleSiteTests = false;
    }
        
    OpVar multipleSites_var = OpVar::Find("MultipleSiteTests");
    if (multipleSites_var.Valid()) {
        const Expression expr = multipleSites_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) 
            multipleSiteTests = false;
    }

    OpVar verifyTxData_var = OpVar::Find("VerifyTXData");
    if (verifyTxData_var.Valid()) {
        const Expression expr = verifyTxData_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == true)) 
            verifyTxData = true;
    }

    OpVar userLoadSizePages_var = OpVar::Find("UserLoadSizePages");
    if (userLoadSizePages_var.Valid()) {
        const Expression expr = userLoadSizePages_var.GetContent();
        userLoadSizePages =  (expr.GetValue()).GetIntS();
        std::cout << "user defined pages = " << userLoadSizePages << std::endl;
    }

}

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

void swapBits(unsigned int orig, unsigned int & swapped)
{
    union {
        unsigned char  bytes[4];
        unsigned int   word;    
    } origValue;

    swapped = 0;
    origValue.word = orig;
    for (int byteIndex = 0; byteIndex < 4; byteIndex++)
        swapped |= (LsbMsbSwap[origValue.bytes[byteIndex]] << 8*byteIndex);
}


void VerifyPatData(int numWords, std::map<int, unsigned int> expectDataStartValue, PinML pins)
{
    IMPORT_UT_CONTEXT();
    std::cout << std::endl << "----- VerifyPatData. num memLocs used = " << expectDataStartValue.size() << std::endl;

    Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
    CHECK(!allPinsRsrc.empty());
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    SV3DResourceConverter allLanes(allPinsRsrc);
    for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        const Core::SitelessHwResource &segLanes(*segLaneItr);
        reg.setResource(segLanes); // Read all lanes for each segment.
        bool firstError = true;

        std::string busName = segLaneItr.currRegisterBus()->getName();
        std::size_t found = busName.find("SV3BusB");

        // BusB TX data does not have memory, skip reading BusB
        if (found != std::string::npos) continue;
        
        std::cout << "===============  Segment Resource = " << busName << "================" << std::endl;
        int memLoc = 4;
        std::map<int, unsigned int>::iterator memLocIter;
        for (memLocIter = expectDataStartValue.begin(); memLocIter != expectDataStartValue.end(); memLocIter++) {
            int id = (memLoc);

            reg.write(HELIOS::SV3D::CFG_TARGT_MSK, id); // Point to pattern ID.
            int patSize = reg.read(HELIOS::SV3D::PAT_DATA_LEN);
            int patSizeWords = (patSize +3) / 4;
            CHECK_EQUAL(numWords, patSizeWords);
            if (patSizeWords == 0)
                patSizeWords = numWords;
            std::vector<int> patData(patSizeWords,0);
            hwc.usDelay().wait(100);
            
            if (patSizeWords <= 0x800) {
                // read the pattern data in one block
                Cosmos::ArrayOfInt rdat(patData.data(), patSizeWords, false);
                reg.dmaRead(HELIOS::SV3D::PAT_DATA_MEM, rdat); // Read the pattern data block
            }
            else {
                reg.write(HELIOS::SV3D::CFG_TARGT_MSK, id); // Set to block mode.
                for(int tsize(0), wsize(0); tsize < patData.size(); tsize += wsize) {
                    hwc.usDelay().wait(100);
                    wsize = patData.size() - tsize;
                    if (wsize > 0x800) wsize = 0x800;
                    Cosmos::ArrayOfInt rdat(&patData[tsize], wsize, false);
                    reg.dmaRead(HELIOS::SV3D::PAT_DATA_MEM, rdat); // Read the pattern data block
                    reg.write(HELIOS::SV3D::CFG_TARGT_MSK, 0x80000000 | id); // Set to block mode.
                }
                reg.write(HELIOS::SV3D::CFG_TARGT_MSK, id); // Done writing, disable block mode.    }
            }
 

            //            std::cout << "Check Data for memLocIndex = " <<  memLocIter->first << " , memLoc = " << memLoc << std::endl;
            // swap the bits of the data so it can be compared
            // verify the data is the expected values, the data is algorythmically created (data = [32:24 = memLoc] [23-0] = memLoc + index]
            unsigned expectDataInitalValue = memLocIter->second;
            std::vector<int> expectData;
            for (int index = 0; index < patSizeWords; index++) {
                unsigned int expectDataNS = expectDataInitalValue + (index&0xFFFFF);
                unsigned int swappedExpectedData;
                swapBits(expectDataNS, swappedExpectedData);
                expectData.push_back(swappedExpectedData);
            }
            
            if (expectData !=  patData) {
                if (firstError) {
                    std::cout << std::endl;
                    firstError = false;
                }
                std::cout << "expectData != patData for memLocIndex = " << memLocIter->first << " , memLoc = " << memLoc << endl;
                bool error = true;
                CHECK_EQUAL(error, false);
                bool verbose = true;
                if (verbose) {
                    CHECK_EQUAL(patData.size(), expectData.size());
                    for (int index = 0; index < 4; index++) {
                        //                    for (int index = 0; index < patSizeWords; index++) {
                        if (patData[index] != expectData[index])
                            std::cout << "error,  patData[" << std::dec << index << "] = " << std::hex << patData[index] << " expectData[" << std::dec << index << "] = " << std::hex << expectData[index] << std::dec << std::endl;
                    }
                    std::cout << std::endl;
                }
            }
        memLoc++;   
        }
    }
    std::cout << "---- END VerifyPatData. num memLocs used = " << expectDataStartValue.size() << std::endl << std::endl;
}


void VerifySequenceLoad(int numUniqueSeqs, int numDataSets ,int numUniqueSites, PinML pins)
{
    IMPORT_UT_CONTEXT();
    Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
    
    CHECK(!allPinsRsrc.empty());
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    bool verbose = false;

    utl_IPinML ipins(UTL_GetInternalPinML(pins));
    ipins.DisableInvalidPins(); // Filter out NULL PinType
    int numPins = 0;
    for (utl_IPinMLIter piter = ipins.Begin(NO_SITES); !piter.End(); piter++) 
        numPins++;

    std::map<int, std::map<int,char>> pinToBus;
    std::map<int, std::map<int,int>> pinToChannel;
    std::map<int, int> pinIndexLookup;
    for (int site = 1; site <= numUniqueSites; ++site) {
        int pinIndex = 0;
        UTL::SITE usite = (UTL::SITE)site;
        for (utl_IPinMLIter piter = ipins.Begin(usite); !piter.End(); piter++) {
            int Channel = piter->GetBoardChannel();
            int pIndex = piter->GetPinIndex();
            pinToChannel[site][pIndex] = Channel;
            if (Channel < 16) {
                pinToBus[site][pIndex] = 'A';
            }
            else
                pinToBus[site][pIndex] = 'B';
            
            pinIndexLookup[pinIndex] = pIndex;
            pinIndex++;
        }
    }

    const StringS pinNameS = pins.GetName();
    const char* pinName = (const char*)pinNameS;
    std::cout << "---- VerifySequenceLoad,  numDataSets = " << numDataSets << ", NumSites = " << numUniqueSites << ", Pins = " << pinName << ", NumPins =" << numPins << std::endl;

    SV3DResourceConverter allLanes(allPinsRsrc);
    int curPatIndex = 4;
    int previous_slot = -1;
    for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        const Core::SitelessHwResource &segLanes(*segLaneItr);
        reg.setResource(segLanes); // Read all lanes for each segment.
        bool firstError = true;

        std::string busName = segLaneItr.currRegisterBus()->getName();
        
        std::size_t slot_pos1 = busName.find("Slot")+4;
        std::size_t slot_pos2 = busName.find(".",slot_pos1)+4;
        int current_slot = std::stoi(busName.substr(slot_pos1, slot_pos2-slot_pos1));
        if (current_slot != previous_slot){
            previous_slot = current_slot;
            curPatIndex = 4;
        }

        // BusB TX data does not have memory, skip reading BusB
        std::size_t found = busName.find("SV3BusB");
        char curBus = 'A';
        if (found != std::string::npos)
            curBus = 'B';

        std::map<int, int> channelToSequence;

        std::vector<int> seqData(13,0);
        Cosmos::ArrayOfInt rdat(seqData.data(), 13, false);
        
        //        if (verbose)
            std::cout << "====  Segment Resource = " << busName << "================" << std::endl;

        // check the sequence tables
        int numHwSequences = numUniqueSites * numPins;
        if (verbose)
            std::cout << " numHwSequences required = " << numHwSequences << std::endl;

        int AseqIndex = 0;
        int BseqIndex = 0;
        for (int siteIndex = 0; siteIndex < numUniqueSites; siteIndex++) {
            for (int pinIndex = 0; pinIndex < numPins; pinIndex++) {
                int pIndex = pinIndexLookup[pinIndex];
                char busName = pinToBus[siteIndex+1][pIndex];
                int channel = pinToChannel[siteIndex+1][pIndex];
                if (busName == curBus) {
                    int& seqIndex = (busName == 'A') ? AseqIndex : BseqIndex;
                    int targetPatIndex = curPatIndex;
                    for (int dsIndex = 0; dsIndex < numDataSets; dsIndex++) {
                        if (dsIndex == 0) {
                            //                        std::cout << "Sequence[" << seqIndex << "] " << std::endl;
                            reg.write(HELIOS::SV3D::CFG_TARGT_MSK, seqIndex); // Point to sequence slot
                            int seqSize = reg.read(HELIOS::SV3D::PAT_SEQ_LEN);
                            reg.dmaRead(HELIOS::SV3D::PAT_SEQ_MEM, rdat); // Read the sequence memory
                            if (verbose) {
                                int vindex=0;
                                for (std::vector<int>::iterator vIter = seqData.begin(); vIter != seqData.end(); vIter++) {
                                    std::cout << "   Data[" << vindex << "] = " <<  std::hex << *vIter << std::dec << std::endl;
                                    vindex++;
                                }
                            }
                            channelToSequence[channel] = seqIndex;
                        }
                        else if (dsIndex == numDataSets-1) {
                            curPatIndex++;
                            seqIndex++;
                        }
                        
                        unsigned int psEntry = rdat[dsIndex];
                        
                        //                    std::cout << "SeqEntry[" << dsIndex << "] = " << std::hex << psEntry << std::dec << std::endl;
                        CHECK_EQUAL (targetPatIndex, (psEntry >>24)&0xFF);
                        CHECK_EQUAL (1, (psEntry >> 8)&0xFFFF);
                        targetPatIndex += numHwSequences;
                    }
                }
            }
         }

        
        // check the pattern provider setups
        if (verbose)
            std::cout << "@@@@@@@@ PatternProvider dump" << std::endl;
        std::map<int, int>::iterator chanIter;
        for (chanIter = channelToSequence.begin(); chanIter != channelToSequence.end(); chanIter++) {
            int channel = chanIter->first;
            int seqIndex = chanIter->second;
            if ((curBus == 'A' && channel >= 16) || (curBus == 'B' && channel  < 16)) continue;
            if (channel > 16)
                channel -= 16;
            int targetPatProvidedId = 0x30000 | seqIndex;
            
            unsigned int gtm_value = 0x1 << (channel-1);
            reg.write(HELIOS::SV3D::CFG_TARGT_MSK, gtm_value); // Point to sequence slot
            int ppVal = reg.read(HELIOS::SV3D::TX_PAT_SELCT);
            if (verbose)
                std::cout << "Bus = " << curBus << " PatterProvided[" << channel << "] = " << std::hex << ppVal << ", expected = " << targetPatProvidedId << std::dec << std::endl;
            CHECK_EQUAL(targetPatProvidedId, ppVal);
        }
        
    }

    std::cout << "---- End VerifySequenceLoad,  numDataSets = " << numDataSets << ", NumSites = " << numUniqueSites << ", NumPins = " << numPins << std::endl;

}



void LoadTXPatternS1D(int numUniqueSeqs, int numDataSets, uint64_t numOutWords, int symbolSize, PinML txpins, bool verbose)
{
    
    IMPORT_UT_CONTEXT();
    UnitTestSetupObjects setup_object1 ("PSetup1");
    uint64_t numInWords = numOutWords * (symbolSize /32);

    if (verbose) std::cout << "LoadTXPatternS1D(" << numUniqueSeqs << ", " << numDataSets << ", " << numOutWords << ", symbolSize = " << symbolSize << " )" << std::endl;

    SERDES.DeleteAllSequences();
    SERDES.DeleteAllWaveforms();
    int numSites = ActiveSites.GetNumSites();

    StringS1D TxSymbolInstr(0);
    DatasetStruct TxStruct("Drive", "SRAM", "", "RPT 1");    
    FloatS TotalTime = 0;  
    FloatS TotalEndSeqTime = 0;
    uint64_t totalBits = numUniqueSeqs*numDataSets*numOutWords*symbolSize;
    std::cout << "##### Loading S1D data,  numSites = " << numSites << ", totalBits = " << totalBits << std:: endl;

    UnsignedS1D TxSymbolData1(numInWords, 10);
    TxSymbolData1[numInWords-1] = 110;
    UnsignedS1D TxSymbolData2(numInWords, 20);
    TxSymbolData2[numInWords-1] = 120;
    UnsignedS1D TxSymbolData3(numInWords, 30);
    TxSymbolData3[numInWords-1] = 130;
    UnsignedS1D TxSymbolData4(numInWords, 40);
    TxSymbolData4[numInWords-1] = 140;
    UnsignedS1D TxSymbolData5(numInWords, 50);
    TxSymbolData5[numInWords-1] = 150;
    UnsignedS1D TxSymbolData6(numInWords, 60);
    TxSymbolData6[numInWords-1] = 160;
    UnsignedS1D TxSymbolData7(numInWords, 70);
    TxSymbolData7[numInWords-1] = 170;
    UnsignedS1D TxSymbolData8(numInWords, 80);
    TxSymbolData8[numInWords-1] = 180;

    std::map<int, unsigned int> memLocToStartValue;

    if (verifyTxData) {
        int memLoc_index = 0;
        for (int dsIndex = 1; dsIndex <= numDataSets; dsIndex++) {
            memLocToStartValue[memLoc_index] =  (dsIndex << 24) | dsIndex;
            memLoc_index ++;
        }

        memLoc_index =0;
        for (int dsIndex = 1; dsIndex <= numDataSets; dsIndex++) {
            switch (dsIndex) {
            case 1: {
                unsigned int startValue = memLocToStartValue[memLoc_index];
                for (int index = 0; index < numInWords; index++) TxSymbolData1[index] = startValue + (index&0xFFFFF);
            }
                break;
            case 2: {
                unsigned int startValue = memLocToStartValue[memLoc_index];
                for (int index = 0; index < numInWords; index++) TxSymbolData2[index] = startValue + (index&0xFFFFF);
            }
                break;
            case 3: {
                unsigned int startValue = memLocToStartValue[memLoc_index];
                for (int index = 0; index < numInWords; index++) TxSymbolData3[index] = startValue + (index&0xFFFFF);
            }
                break;
            case 4: {
                unsigned int startValue = memLocToStartValue[memLoc_index];
                for (int index = 0; index < numInWords; index++) TxSymbolData4[index] = startValue + (index&0xFFFFF);
            }
                break;
            case 5: {
                unsigned int startValue = memLocToStartValue[memLoc_index];
                for (int index = 0; index < numInWords; index++) TxSymbolData5[index] = startValue + (index&0xFFFFF);
            }
                break;
            case 6: {
                unsigned int startValue = memLocToStartValue[memLoc_index];
                for (int index = 0; index < numInWords; index++) TxSymbolData6[index] = startValue + (index&0xFFFFF);
            }
                break;
            case 7: {
                unsigned int startValue = memLocToStartValue[memLoc_index];
                for (int index = 0; index < numInWords; index++) TxSymbolData7[index] = startValue + (index&0xFFFFF);
            }
                break;
            case 8: {
                unsigned int startValue = memLocToStartValue[memLoc_index];
                for (int index = 0; index < numInWords; index++) TxSymbolData8[index] = startValue + (index&0xFFFFF);
            }
                break;
            }
            memLoc_index++;
        }
    }
    
    int dataId =0;
    for (int seqId=1; seqId<=numUniqueSeqs; seqId++) {
        std::stringstream seqName;
        seqName << "Sequence_" << seqId;
        if (verbose) std::cout << "1) Name=" << seqName.str() << ", DefineSequence()" << std::endl;
        
        SERDES.DefineSequence(seqName.str().c_str(), txpins, SERDES_DISPARITY_NONE, 32); 
        for (int dsId=1; dsId<=numDataSets; dsId++) {
            std::stringstream dsName;
            dsName << seqName.str() << "_DS_" << dsId;
            dataId++;
            if (verbose) std::cout << "2) Name=" << seqName.str() << ", DefineDataset() " << dsName.str() << ", num words = " << numOutWords << ", symbolSize = " << symbolSize << std::endl;

            switch (dsId) {
            case 1: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolData1, TxSymbolInstr);
                break;
            case 2: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolData2, TxSymbolInstr);
                break;
            case 3: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolData3, TxSymbolInstr);
                break;
            case 4: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolData4, TxSymbolInstr);
                break;
            case 5: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolData5, TxSymbolInstr);
                break;
            case 6: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolData6, TxSymbolInstr);
                break;
            case 7: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolData7, TxSymbolInstr);
                break;
            case 8: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolData8, TxSymbolInstr);
                break;
            }

            if (verbose) std::cout << "3) Name=" << seqName.str() << ", AddDataset() " << dsName.str() << std::endl;
            SERDES.AddDataset(seqName.str().c_str(), dsName.str().c_str()); 
        }
        if (verbose) std::cout << "4) Name=" << seqName.str() << ", EndSequence()" << std::endl;
        TIME.StartTimer(); 
        SERDES.EndSequence(seqName.str().c_str());
        FloatS EndSeqTime = TIME.StopTimer();
        TotalEndSeqTime += EndSeqTime;
        
        if (verbose) std::cout << "5) Name=" << seqName.str() << ", Select()" << std::endl;
        SERDES.Select(seqName.str().c_str());
    }
    if (verbose) std::cout << "6) Prepare()=" << std::endl;
    TIME.StartTimer(); 
    SERDES.Prepare();
    FloatS PrepareTime = TIME.StopTimer();
    TotalTime = TotalEndSeqTime + PrepareTime;
    std::cout << "##### Done Loading SID, numSites = " << numSites << "  totalBits = " << totalBits << ", EndSequence time = " << TotalEndSeqTime << " , Prepare time = " << PrepareTime << " , total load time = " << TotalTime << std:: endl;


    if (RunTime.BreakpointActive("AfterSetup"))
        RunTime.Breakpoint("AfterSetup", StringS("S1D After Prepare\n"));


    // verify contents of data loaded by reading back the data from the HSI1x memory
    if (verifyTxData) {
        VerifyPatData(numInWords, memLocToStartValue, txpins);
    }       


    SERDES.Connect(txpins, SERDES_DCL_TO_DUT); // latest for Pins not connected
    SERDES.Start("Sequence_1", false);
    VerifySequenceLoad(numUniqueSeqs, numDataSets, 1, txpins);
    SERDES.Stop("Sequence_1");


    SERDES.DeleteAllSequences();
    SERDES.DeleteAllWaveforms();
}


void InitializeM1dData(UnsignedM1D& data,  int numWords, int dsIndex, int numUniqueSites, int& memLocIndex,  std::map<int, unsigned int>& memLocToStartValue)
{
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
        int site = *siter;
        if (site > numUniqueSites)
            site -= numUniqueSites;
        unsigned int startValue = (dsIndex << 28) | (site << 24) | dsIndex;
        if (*siter <= numUniqueSites)
            memLocToStartValue[memLocIndex] = startValue;
        for (int index = 0; index < numWords; index++) data[*siter][index] = startValue + (index&0xFFFFF);
        if (*siter <= numUniqueSites)
            memLocIndex++;
    }
}

void LoadTXPatternM1D(int numUniqueSeqs, int numDataSets, int numUniqueSites, uint64_t numWords, PinML txpins, bool verbose)
{
    
    if (verbose) std::cout << "LoadTXPatternM1D(" << numUniqueSeqs << ", " << numDataSets << ", " << numWords << ")" << std::endl;
    UnitTestSetupObjects setup_object1 ("PSetup1");

    SERDES.DeleteAllSequences();
    SERDES.DeleteAllWaveforms();
    int numSites = ActiveSites.GetNumSites();
    
    StringS1D TxSymbolInstr(0);
    DatasetStruct TxStruct("Drive", "SRAM", "", "RPT 1");    
    FloatS TotalTime = 0;  
    FloatS TotalEndSeqTime = 0;
    uint64_t totalBits = numUniqueSeqs*numDataSets*numWords*numUniqueSites*32;
    std::cout << "##### Loading M1D data,  numSites = " << numSites << ", totalBits = " << totalBits << std:: endl;

    UnsignedM1D TxSymbolData1(numWords, 10);
    UnsignedM1D TxSymbolData2(numWords, 20);
    UnsignedM1D TxSymbolData3(numWords, 30);
    UnsignedM1D TxSymbolData4(numWords, 40);
    UnsignedM1D TxSymbolData5(numWords, 50);
    UnsignedM1D TxSymbolData6(numWords, 60);
    UnsignedM1D TxSymbolData7(numWords, 70);
    UnsignedM1D TxSymbolData8(numWords, 80);

    std::map<int, unsigned int> memLocToStartValue;
    if (verifyTxData) {
        
        int memLocIndex = 0;
        for (int dsIndex = 1; dsIndex <= numDataSets; dsIndex++) {
            switch (dsIndex) {
            case 1:  InitializeM1dData(TxSymbolData1, numWords, dsIndex, numUniqueSites, memLocIndex, memLocToStartValue);  break;
            case 2:  InitializeM1dData(TxSymbolData2, numWords, dsIndex, numUniqueSites, memLocIndex, memLocToStartValue);  break;
            case 3:  InitializeM1dData(TxSymbolData3, numWords, dsIndex, numUniqueSites, memLocIndex, memLocToStartValue);  break;
            case 4:  InitializeM1dData(TxSymbolData4, numWords, dsIndex, numUniqueSites, memLocIndex, memLocToStartValue);  break;
            case 5:  InitializeM1dData(TxSymbolData5, numWords, dsIndex, numUniqueSites, memLocIndex, memLocToStartValue);  break;
            case 6:  InitializeM1dData(TxSymbolData6, numWords, dsIndex, numUniqueSites, memLocIndex, memLocToStartValue);  break;
            case 7:  InitializeM1dData(TxSymbolData7, numWords, dsIndex, numUniqueSites, memLocIndex, memLocToStartValue);  break;
            case 8:  InitializeM1dData(TxSymbolData8, numWords, dsIndex, numUniqueSites, memLocIndex, memLocToStartValue);  break;
            }
        }
    }
    else {
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
            int site = *siter;
            TxSymbolData1[*siter][0] += site*1000;
            TxSymbolData1[*siter][numWords-1] += site*1000;
            TxSymbolData2[*siter][0] += site*2000;
            TxSymbolData2[*siter][numWords-1] += site*2000;
            TxSymbolData3[*siter][0] += site*3000;
            TxSymbolData3[*siter][numWords-1] += site*3000;
            TxSymbolData4[*siter][0] += site*4000;
            TxSymbolData4[*siter][numWords-1] += site*4000;
            TxSymbolData5[*siter][0] += site*5000;
            TxSymbolData5[*siter][numWords-1] += site*5000;
            TxSymbolData6[*siter][0] += site*6000;
            TxSymbolData6[*siter][numWords-1] += site*6000;
            TxSymbolData7[*siter][0] += site*7000;
            TxSymbolData7[*siter][numWords-1] += site*7000;
            TxSymbolData8[*siter][0] += site*8000;
            TxSymbolData8[*siter][numWords-1] += site*8000;
        }
    }


    int dataId =0;
    for (int seqId=1; seqId<=numUniqueSeqs; seqId++) {
        std::stringstream seqName;
        seqName << "Sequence_" << seqId;
        if (verbose) std::cout << "1) Name=" << seqName.str() << ", DefineSequence()" << std::endl;
        
        SERDES.DefineSequence(seqName.str().c_str(), txpins, SERDES_DISPARITY_NONE, 32); 
        for (int dsId=1; dsId<=numDataSets; dsId++) {
            std::stringstream dsName;
            dsName << seqName.str() << "_DS_" << dsId;
            dataId++;
            if (verbose) std::cout << "2) Name=" << seqName.str() << ", DefineDataset() " << dsName.str() << ", num words = " << numWords << std::endl;
            switch (dsId) {
            case 1: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolData1, TxSymbolInstr);
                break;
            case 2: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolData2, TxSymbolInstr);
                break;
            case 3: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolData3, TxSymbolInstr);
                break;
            case 4: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolData4, TxSymbolInstr);
                break;
            case 5: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolData5, TxSymbolInstr);
                break;
            case 6: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolData6, TxSymbolInstr);
                break;
            case 7: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolData7, TxSymbolInstr);
                break;
            case 8: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolData8, TxSymbolInstr);
                break;
            }

            if (verbose) std::cout << "3) Name=" << seqName.str() << ", AddDataset() " << dsName.str() << std::endl;
            SERDES.AddDataset(seqName.str().c_str(), dsName.str().c_str()); 
        }
        if (verbose) std::cout << "4) Name=" << seqName.str() << ", EndSequence()" << std::endl;
        TIME.StartTimer(); 
        SERDES.EndSequence(seqName.str().c_str());
        FloatS EndSeqTime = TIME.StopTimer();
        TotalEndSeqTime += EndSeqTime;
        
        if (verbose) std::cout << "5) Name=" << seqName.str() << ", Select()" << std::endl;
        SERDES.Select(seqName.str().c_str());
    }
    if (verbose) std::cout << "6) Prepare()=" << std::endl;
    TIME.StartTimer(); 
    SERDES.Prepare();
    FloatS PrepareTime = TIME.StopTimer();
    TotalTime = TotalEndSeqTime + PrepareTime;
    std::cout << "##### Done loading M1D data, numSites = " <<  numSites << ", totalBits = " << totalBits << ", EndSequence time = " << TotalEndSeqTime << " , Prepare time = " << PrepareTime << " , total load time = " << TotalTime << std:: endl;

    if (RunTime.BreakpointActive("AfterSetup"))
        RunTime.Breakpoint("AfterSetup", StringS("M1D After Prepare\n"));


    if (verifyTxData) {
        VerifyPatData(numWords, memLocToStartValue, txpins);
    }       


    SERDES.Connect(txpins, SERDES_DCL_TO_DUT); // -ve test for Pins not connected
    SERDES.Start("Sequence_1", false);
    VerifySequenceLoad(numUniqueSeqs, numDataSets, numUniqueSites, txpins);
    SERDES.Stop("Sequence_1");


    SERDES.DeleteAllSequences();
    SERDES.DeleteAllWaveforms();
}


void InitializeS2dData(UnsignedS2D& data, utl_IPinML pins, int numWords, int seqIndex, int dsIndex, int& memLocIndex,  std::map<int, unsigned int>& memLocToStartValue, std::set<int> pPins)
{
    utl_IPinMLIter piter;
    for(piter = pins.Begin(NO_SITES); !piter.End(); ++piter) {
        int pinIndex = piter->GetPinIndex();
        bool addMemSlot = false;
        // maximum 4 sequences, 8 datasets, 8 pins
        unsigned int startValue = (seqIndex << 28) | (dsIndex << 24) | (pinIndex << 21);
        if (pPins.find(pinIndex) != pPins.end()) {
            addMemSlot = true;
            memLocToStartValue[memLocIndex] = startValue;
        }
        for (int index = 0; index < numWords; index++) data[pinIndex][index] = startValue + (index&0xFFFFF);
        if (addMemSlot)
            memLocIndex++;
    }
}

void LoadTXPatternS2D(int numUniqueSeqs, int numDataSets, uint64_t numWords, PinML txpins, bool verbose)
{
    
    if (verbose) std::cout << "LoadTXPatternS2D(" << numUniqueSeqs << ", " << numDataSets << ", " << numWords << ")" << std::endl;
    UnitTestSetupObjects setup_object1 ("PSetup1");

    SERDES.DeleteAllSequences();
    SERDES.DeleteAllWaveforms();
    int numSites = ActiveSites.GetNumSites();
    int numPins = txpins.GetNumPins();
    
    StringS1D TxSymbolInstr(0);
    DatasetStruct TxStruct("Drive", "SRAM", "", "RPT 1");    
    FloatS TotalTime = 0;  
    FloatS TotalEndSeqTime = 0;
    uint64_t totalBits = numUniqueSeqs*numDataSets*numWords*numPins*32;
    std::cout << "##### Loading S2D data,  numSites = " << numSites << ", totalBits = " << totalBits << std:: endl;

    UnsignedS2D TxSymbolData1(numPins, numWords, 10);
    UnsignedS2D TxSymbolData2(numPins, numWords, 20);
    UnsignedS2D TxSymbolData3(numPins, numWords, 30);
    UnsignedS2D TxSymbolData4(numPins, numWords, 40);
    UnsignedS2D TxSymbolData5(numPins, numWords, 50);
    UnsignedS2D TxSymbolData6(numPins, numWords, 60);
    UnsignedS2D TxSymbolData7(numPins, numWords, 70);
    UnsignedS2D TxSymbolData8(numPins, numWords, 80);
    utl_IPinML pins = UTL_GetInternalPinML(txpins);
    
    std::map<int, unsigned int> memLocToStartValue;
    if (verifyTxData) {
//         int pChannelPinIndexes[] = {4,5,6,12,13,14,15};
//         std::set<int> pPins(pChannelPinIndexes, pChannelPinIndexes+7);

        int pChannelPinIndexes[] = {0, 1, 2, 4, 5, 6, 7};
        std::set<int> pPins(pChannelPinIndexes, pChannelPinIndexes+7);

        int memLocIndex = 0;
        for (int dsIndex = 1; dsIndex <= numDataSets; dsIndex++) {
            switch (dsIndex) {
            case 1: InitializeS2dData(TxSymbolData1, pins, numWords, 0, dsIndex, memLocIndex, memLocToStartValue, pPins); break;
            case 2: InitializeS2dData(TxSymbolData2, pins, numWords, 0, dsIndex, memLocIndex, memLocToStartValue, pPins); break;
            case 3: InitializeS2dData(TxSymbolData3, pins, numWords, 0, dsIndex, memLocIndex, memLocToStartValue, pPins); break;
            case 4: InitializeS2dData(TxSymbolData4, pins, numWords, 0, dsIndex, memLocIndex, memLocToStartValue, pPins); break;
            case 5: InitializeS2dData(TxSymbolData5, pins, numWords, 0, dsIndex, memLocIndex, memLocToStartValue, pPins); break;
            case 6: InitializeS2dData(TxSymbolData6, pins, numWords, 0, dsIndex, memLocIndex, memLocToStartValue, pPins); break;
            case 7: InitializeS2dData(TxSymbolData7, pins, numWords, 0, dsIndex, memLocIndex, memLocToStartValue, pPins); break;
            case 8: InitializeS2dData(TxSymbolData8, pins, numWords, 0, dsIndex, memLocIndex, memLocToStartValue, pPins); break;
            }
        }
    }
    else {
        for (int pinIdnex =0; pinIdnex < numPins; pinIdnex++) {
            TxSymbolData1[pinIdnex][0] += (pinIdnex + 1000);
            TxSymbolData2[pinIdnex][0] += (pinIdnex + 1000);
            TxSymbolData3[pinIdnex][0] += (pinIdnex + 1000);
            TxSymbolData4[pinIdnex][0] += (pinIdnex + 1000);
            TxSymbolData5[pinIdnex][0] += (pinIdnex + 1000);
            TxSymbolData6[pinIdnex][0] += (pinIdnex + 1000);
            TxSymbolData7[pinIdnex][0] += (pinIdnex + 1000);
            TxSymbolData8[pinIdnex][0] += (pinIdnex + 1000);
        }
    }
     
    
    int dataId =0;
    for (int seqId=1; seqId<=numUniqueSeqs; seqId++) {
        std::stringstream seqName;
        seqName << "Sequence_" << seqId;
        if (verbose) std::cout << "1) Name=" << seqName.str() << ", DefineSequence()" << std::endl;
        
        SERDES.DefineSequence(seqName.str().c_str(), txpins, SERDES_DISPARITY_NONE, 32); 
        for (int dsId=1; dsId<=numDataSets; dsId++) {
            std::stringstream dsName;
            dsName << seqName.str() << "_DS_" << dsId;
            dataId++;
            if (verbose) std::cout << "2) Name=" << seqName.str() << ", DefineDataset() " << dsName.str() << ", num words = " << numWords << std::endl;

            switch (dsId) {
            case 1: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolData1, TxSymbolInstr);
                break;
            case 2: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolData2, TxSymbolInstr);
                break;
            case 3: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolData3, TxSymbolInstr);
                break;
            case 4: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolData4, TxSymbolInstr);
                break;
            case 5: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolData5, TxSymbolInstr);
                break;
            case 6: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolData6, TxSymbolInstr);
                break;
            case 7: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolData7, TxSymbolInstr);
                break;
            case 8: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolData8, TxSymbolInstr);
                break;
            }

            
            
            if (verbose) std::cout << "3) Name=" << seqName.str() << ", AddDataset() " << dsName.str() << std::endl;
            SERDES.AddDataset(seqName.str().c_str(), dsName.str().c_str()); 
        }
        if (verbose) std::cout << "4) Name=" << seqName.str() << ", EndSequence()" << std::endl;
        TIME.StartTimer(); 
        SERDES.EndSequence(seqName.str().c_str());
        FloatS EndSeqTime = TIME.StopTimer();
        TotalEndSeqTime += EndSeqTime;
        
        if (verbose) std::cout << "5) Name=" << seqName.str() << ", Select()" << std::endl;
        SERDES.Select(seqName.str().c_str());
    }
    if (verbose) std::cout << "6) Prepare()=" << std::endl;
    TIME.StartTimer(); 
    SERDES.Prepare();
    FloatS PrepareTime = TIME.StopTimer();
    TotalTime = TotalEndSeqTime + PrepareTime;
    std::cout << "##### Done loading S2D data, numSites = " << numSites << ", numPins = " << numPins << ",  totalBits = " << totalBits << ", EndSequence time = " << TotalEndSeqTime << " , Prepare time = " << PrepareTime << " , total load time = " << TotalTime << std:: endl;


    if (RunTime.BreakpointActive("AfterSetup"))
        RunTime.Breakpoint("AfterSetup", StringS("S2D After Prepare\n"));

    if (verifyTxData) {
        VerifyPatData(numWords, memLocToStartValue, txpins);
    }       


    SERDES.Connect(txpins, SERDES_DCL_TO_DUT); // -ve test for Pins not connected
    SERDES.Start("Sequence_1", false);
    VerifySequenceLoad(numUniqueSeqs, numDataSets, 1, txpins);
    SERDES.Stop("Sequence_1");


    SERDES.DeleteAllSequences();
    SERDES.DeleteAllWaveforms();
}


void InitializeM2dData(UnsignedM2D& data, utl_IPinML pins, int numWords, int dsIndex, int numUniqueSites, int& memLocIndex,  std::map<int, unsigned int>& memLocToStartValue, std::set<int> pPins)
{
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
        int site = *siter;
        utl_IPinMLIter piter;
        for(piter = pins.Begin(*siter); !piter.End(); ++piter) {
            if (site > numUniqueSites)
                site -= numUniqueSites;
            
            int pinIndex = piter->GetPinIndex();
            bool addMemSlot = false;
            unsigned int startValue = (dsIndex << 28) | (pinIndex << 24) | (site << 20)| dsIndex;
            if (pPins.find(pinIndex) != pPins.end()) {
                if (*siter <= numUniqueSites)  {
                    addMemSlot = true;
                    memLocToStartValue[memLocIndex] = startValue;
                }
            }
            for (int index = 0; index < numWords; index++) data[*siter][pinIndex][index] = startValue + (index&0xFFFFF);
            if (addMemSlot)
                memLocIndex++;
        }
    }
}


void LoadTXPatternM2D(int numUniqueSeqs, int numDataSets, int numUniqueSites, uint64_t numWords, PinML txpins, bool verbose)
{
    
    if (verbose) std::cout << "LoadTXPatternM2D(" << numUniqueSeqs << ", " << numDataSets << ", " << numWords << ")" << std::endl;
    UnitTestSetupObjects setup_object1 ("PSetup1");

    SERDES.DeleteAllSequences();
    SERDES.DeleteAllWaveforms();
    int numSites = ActiveSites.GetNumSites();
    int numPins = txpins.GetNumPins();
    
    StringS1D TxSymbolInstr(0);
    DatasetStruct TxStruct("Drive", "SRAM", "", "RPT 1");    
    FloatS TotalTime = 0;  
    FloatS TotalEndSeqTime = 0;
    uint64_t totalBits = numUniqueSeqs*numDataSets*numWords*numUniqueSites*numPins*32;
    std::cout << "##### Loading M2D data,  numSites = " << numSites << ", totalBits = " << totalBits << std:: endl;

    UnsignedM2D TxSymbolData1(numPins, numWords, 10);
    UnsignedM2D TxSymbolData2(numPins, numWords, 20);
    UnsignedM2D TxSymbolData3(numPins, numWords, 30);
    UnsignedM2D TxSymbolData4(numPins, numWords, 40);
    UnsignedM2D TxSymbolData5(numPins, numWords, 50);
    UnsignedM2D TxSymbolData6(numPins, numWords, 60);
    UnsignedM2D TxSymbolData7(numPins, numWords, 70);
    UnsignedM2D TxSymbolData8(numPins, numWords, 80);
    utl_IPinML pins = UTL_GetInternalPinML(txpins);

    std::map<int, unsigned int> memLocToStartValue;
    if (verifyTxData) { 
        //        int pChannelPinIndexes[] = {4,5,6,12,13,14,15};
        int pChannelPinIndexes[] = {0, 1, 2, 4, 5, 6, 7};
        std::set<int> pPins(pChannelPinIndexes, pChannelPinIndexes+7); 
        int memLocIndex = 0;
        for (int dsIndex = 1; dsIndex <= numDataSets; dsIndex++) {
            switch (dsIndex) {
            case 1: InitializeM2dData(TxSymbolData1, pins, numWords, dsIndex, numUniqueSites, memLocIndex, memLocToStartValue, pPins); break;
            case 2: InitializeM2dData(TxSymbolData2, pins, numWords, dsIndex, numUniqueSites, memLocIndex, memLocToStartValue, pPins); break;
            case 3: InitializeM2dData(TxSymbolData3, pins, numWords, dsIndex, numUniqueSites, memLocIndex, memLocToStartValue, pPins); break;
            case 4: InitializeM2dData(TxSymbolData4, pins, numWords, dsIndex, numUniqueSites, memLocIndex, memLocToStartValue, pPins); break;
            case 5: InitializeM2dData(TxSymbolData5, pins, numWords, dsIndex, numUniqueSites, memLocIndex, memLocToStartValue, pPins); break;
            case 6: InitializeM2dData(TxSymbolData6, pins, numWords, dsIndex, numUniqueSites, memLocIndex, memLocToStartValue, pPins); break;
            case 7: InitializeM2dData(TxSymbolData7, pins, numWords, dsIndex, numUniqueSites, memLocIndex, memLocToStartValue, pPins); break;
            case 8: InitializeM2dData(TxSymbolData8, pins, numWords, dsIndex, numUniqueSites, memLocIndex, memLocToStartValue, pPins); break;
            }
        }
    }
    else {    
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
            int site = *siter;
            for (int pinIdnex =0; pinIdnex < numPins; pinIdnex++) {
                TxSymbolData1[*siter][pinIdnex][0] += (site*10000) + (pinIdnex + 1000);
                TxSymbolData1[*siter][pinIdnex][numWords -1] += (site*10000) + (pinIdnex + 1000);
                TxSymbolData2[*siter][pinIdnex][0] += (site*10000) + (pinIdnex + 1000);
                TxSymbolData2[*siter][pinIdnex][numWords -1] += (site*10000) + (pinIdnex + 1000);
                TxSymbolData3[*siter][pinIdnex][0] += (site*10000) + (pinIdnex + 1000);
                TxSymbolData3[*siter][pinIdnex][numWords -1] += (site*10000) + (pinIdnex + 1000);
                TxSymbolData4[*siter][pinIdnex][0] += (site*10000) + (pinIdnex + 1000);
                TxSymbolData4[*siter][pinIdnex][numWords -1] += (site*10000) + (pinIdnex + 1000);
                TxSymbolData5[*siter][pinIdnex][0] += (site*10000) + (pinIdnex + 1000);
                TxSymbolData5[*siter][pinIdnex][numWords -1] += (site*10000) + (pinIdnex + 1000);
                TxSymbolData6[*siter][pinIdnex][0] += (site*10000) + (pinIdnex + 1000);
                TxSymbolData6[*siter][pinIdnex][numWords -1] += (site*10000) + (pinIdnex + 1000);
                TxSymbolData7[*siter][pinIdnex][0] += (site*10000) + (pinIdnex + 1000);
                TxSymbolData7[*siter][pinIdnex][numWords -1] += (site*10000) + (pinIdnex + 1000);
                TxSymbolData8[*siter][pinIdnex][0] += (site*10000) + (pinIdnex + 1000);
                TxSymbolData8[*siter][pinIdnex][numWords -1] += (site*10000) + (pinIdnex + 1000);
            }
        }
    }

    int dataId =0;
    for (int seqId=1; seqId<=numUniqueSeqs; seqId++) {
        std::stringstream seqName;
        seqName << "Sequence_" << seqId;
        if (verbose) std::cout << "1) Name=" << seqName.str() << ", DefineSequence()" << std::endl;
        
        SERDES.DefineSequence(seqName.str().c_str(), txpins, SERDES_DISPARITY_NONE, 32); 
        for (int dsId=1; dsId<=numDataSets; dsId++) {
            std::stringstream dsName;
            dsName << seqName.str() << "_DS_" << dsId;
            dataId++;

            if (verbose) std::cout << "2) Name=" << seqName.str() << ", DefineDataset() " << dsName.str() << ", num words = " << numWords << std::endl;

            switch (dsId) {
            case 1: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolData1, TxSymbolInstr);
                break;
            case 2: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolData2, TxSymbolInstr);
                break;
            case 3: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolData3, TxSymbolInstr);
                break;
            case 4: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolData4, TxSymbolInstr);
                break;
            case 5: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolData5, TxSymbolInstr);
                break;
            case 6: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolData6, TxSymbolInstr);
                break;
            case 7: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolData7, TxSymbolInstr);
                break;
            case 8: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolData8, TxSymbolInstr);
                break;
            }

            if (verbose) std::cout << "3) Name=" << seqName.str() << ", AddDataset() " << dsName.str() << std::endl;
            SERDES.AddDataset(seqName.str().c_str(), dsName.str().c_str()); 
        }
        if (verbose) std::cout << "4) Name=" << seqName.str() << ", EndSequence()" << std::endl;
        TIME.StartTimer(); 
        SERDES.EndSequence(seqName.str().c_str());
        FloatS EndSeqTime = TIME.StopTimer();
        TotalEndSeqTime += EndSeqTime;
        
        if (verbose) std::cout << "5) Name=" << seqName.str() << ", Select()" << std::endl;
        SERDES.Select(seqName.str().c_str());
    }
    if (verbose) std::cout << "6) Prepare()=" << std::endl;
    TIME.StartTimer(); 
    SERDES.Prepare();
    FloatS PrepareTime = TIME.StopTimer();
    TotalTime = TotalEndSeqTime + PrepareTime;
    std::cout << "##### Done loading M2D data, numSites = " << numSites << ", totalBits = " << totalBits << ", EndSequence time = " << TotalEndSeqTime << " , Prepare time = " << PrepareTime << " , total load time = " << TotalTime << std:: endl;

    if (RunTime.BreakpointActive("AfterSetup"))
        RunTime.Breakpoint("AfterSetup", StringS("M2D After Prepare\n"));

    if (verifyTxData) {
        VerifyPatData(numWords, memLocToStartValue, txpins);
    }     

  
    SERDES.Connect(txpins, SERDES_DCL_TO_DUT); // -ve test for Pins not connected
    SERDES.Start("Sequence_1", false);
    VerifySequenceLoad(numUniqueSeqs, numDataSets, numUniqueSites, txpins);
    SERDES.Stop("Sequence_1");

    SERDES.DeleteAllSequences();
    SERDES.DeleteAllWaveforms();
}


TEST(TxPatternLoad_1SitePerSlot)
{
    if (singleSiteTests == false) {
        cout << "Skipping Single Site Tests" << endl;
        return;
    }




    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Load of TX patterns 1 Site Per Slot     " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    // load the jitter LB which has pin assignment according to TxGroup 
    Loadboard* lb = (Loadboard *)TR_FindSymbol("TX1SitePerSlot2Slots", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK( EV_CURTP->GetActiveLoadboard()->GetName() ==  std::string("TX1SitePerSlot2Slots") );
    }

 
    PinML txpins = "All_TXp";
    PinML txpin = "port1_T1p";

#if 0
    LoadTXPatternS2D(1, 1, 512*8, txpins, false);
    return;
#endif // 0


    if (testS1DInterface) {
        std::cout << "Loading 1 pin, 1 site using S1D Data" << endl;
        if (load8MPat)   LoadTXPatternS1D(1, 8, 512*64, 32, txpin, false);
        if (load128MPat) LoadTXPatternS1D(1, 8, 512*1024, 32, txpin, false);
        if (load1GPat)   LoadTXPatternS1D(1, 8, 512*8192, 32, txpin, false);
        if (load2GPat)   LoadTXPatternS1D(1, 8, 512*16384, 32, txpin, false);
        if (load4GPat)   LoadTXPatternS1D(1, 8, 512*30000, 32, txpin, false);
        if (load8GPat)   LoadTXPatternS1D(1, 8, 512*65000, 32, txpin, false);
        if (testUserDefinedLoad)   LoadTXPatternS1D(1, 8, 512*userLoadSizePages, 32, txpin, false);
    }
    
    if (testM1DInterface) {
        std::cout << "Loading 1 pin, 1 site using M1D Data" << endl;
        if (load8MPat)   LoadTXPatternM1D(1, 8, 1, 512*64, txpin, false);
        if (load128MPat) LoadTXPatternM1D(1, 8, 1, 512*1024, txpin, false);
        if (load1GPat)   LoadTXPatternM1D(1, 8, 1, 512*8192, txpin, false);
        if (load2GPat)   LoadTXPatternM1D(1, 8, 1, 512*16384, txpin, false);
        if (load4GPat)   LoadTXPatternM1D(1, 8, 1, 512*30000, txpin, false);
        if (load8GPat)   LoadTXPatternM1D(1, 8, 1, 512*65000, txpin, false);
        if (testUserDefinedLoad)   LoadTXPatternM1D(1, 8, 1, 512*userLoadSizePages, txpin, false);
    }
    
    if (testS2DInterface) {
        std::cout << "Loading 8 pins, 1 site using S2D Data" << endl;
        if (load8MPat)   LoadTXPatternS2D(1, 8, 512*8, txpins, false);
        if (load128MPat) LoadTXPatternS2D(1, 8, 512*128, txpins, false);
        if (load1GPat)   LoadTXPatternS2D(1, 8, 512*1024, txpins, false);
        if (load2GPat)   LoadTXPatternS2D(1, 8, 512*2048, txpins, false);
        if (load4GPat)   LoadTXPatternS2D(1, 8, 512*4000, txpins, false);
        if (load8GPat)   LoadTXPatternS2D(1, 8, 512*8100, txpins, false);
        if (testUserDefinedLoad)   LoadTXPatternS2D(1, 8, 512*userLoadSizePages, txpins, false);
    }

    if (testM2DInterface) {
        std::cout << "Loading 8 pins, 1 site using M2D Data" << endl;
        if (load8MPat)   LoadTXPatternM2D(1, 8, 1, 512*8, txpins, false);
        if (load128MPat) LoadTXPatternM2D(1, 8, 1, 512*128, txpins, false);
        if (load1GPat)   LoadTXPatternM2D(1, 8, 1, 512*1024, txpins, false);
        if (load2GPat)   LoadTXPatternM2D(1, 8, 1, 512*2048, txpins, false);
        if (load4GPat)   LoadTXPatternM2D(1, 8, 1, 512*4000, txpins, false);
        if (load8GPat)   LoadTXPatternM2D(1, 8, 1, 512*8100, txpins, false);
        if (testUserDefinedLoad)   LoadTXPatternM2D(1, 8, 1, 512*userLoadSizePages, txpins, false);
    }

}



TEST(TxPatternLoad_4SitePerSlot)
{

    if (multipleSiteTests == false) {
        cout << "Skipping 4 sites per slot tests" << endl;
        return;
    }

    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Load of TX patterns 4 Sites Per Slot     " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    // load the jitter LB which has pin assignment according to TxGroup 
    Loadboard* lb = (Loadboard *)TR_FindSymbol("TX4SitesPerSlot2Slots", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK( EV_CURTP->GetActiveLoadboard()->GetName() ==  std::string("TX4SitesPerSlot2Slots") );
    }

 
    PinML txpins = "All_TXp";     // 8 pins
    PinML txpins2 = "port1_TXp";  // 4 pins
    PinML txpin = "port1_T1p";   // 1 pin

    if (testS1DInterface) {
        std::cout << "Loading 1 pin, 8 sites using S1D Data" << endl;
        if (load8MPat)   LoadTXPatternS1D(1, 8, 512*64, 32, txpin, false);
        if (load128MPat) LoadTXPatternS1D(1, 8, 512*1024, 32, txpin, false);
        if (load1GPat)   LoadTXPatternS1D(1, 8, 512*8192, 32, txpin, false);
        if (load2GPat)   LoadTXPatternS1D(1, 8, 512*16384, 32, txpin, false);
        if (load4GPat)   LoadTXPatternS1D(1, 8, 512*30000, 32, txpin, false);
        if (load8GPat)   LoadTXPatternM2D(1, 4, 4, 512*8191, txpins2, false);
        if (load8GPat)   LoadTXPatternS1D(1, 8, 512*65000, 32, txpin, false);
        if (testUserDefinedLoad) LoadTXPatternS1D(1, 8, 512*userLoadSizePages, 32, txpin, false);
    }

    if (testM1DInterface) {
        std::cout << "Loading 1 pin, 8 sites (4 unique) using M1D Data" << endl;
        if (load8MPat)   LoadTXPatternM1D(1, 8, 4, 512*16, txpin, false);
        if (load128MPat) LoadTXPatternM1D(1, 8, 4, 512*256, txpin, false);
        if (load1GPat)   LoadTXPatternM1D(1, 8, 4, 512*2048, txpin, false);
        if (load2GPat)   LoadTXPatternM1D(1, 8, 4, 512*4096, txpin, false);
        if (load4GPat)   LoadTXPatternM1D(1, 8, 4, 512*8000, txpin, false);
        if (load8GPat)   LoadTXPatternM1D(1, 8, 4, 512*16000, txpin, false);
        if (testUserDefinedLoad)   LoadTXPatternM1D(1, 8, 4, 512*userLoadSizePages, txpin, false);
    }

    if (testS2DInterface) {
        std::cout << "Loading 8 pins, 8 sites (4 unique) using S2D Data" << endl;
        if (load8MPat)   LoadTXPatternS2D(1, 8, 512*8, txpins, false);
        if (load128MPat) LoadTXPatternS2D(1, 8, 512*128, txpins, false);
        if (load1GPat)   LoadTXPatternS2D(1, 8, 512*1024, txpins, false);
        if (load2GPat)   LoadTXPatternS2D(1, 8, 512*2048, txpins, false);
        if (load4GPat)   LoadTXPatternS2D(1, 8, 512*4000, txpins, false);
        if (load8GPat)   LoadTXPatternS2D(1, 8, 512*8191, txpins, false);
        if (testUserDefinedLoad)   LoadTXPatternS2D(1, 8, 512*userLoadSizePages, txpins, false);
    }

    if (testM2DInterface) {
        std::cout << "Loading 4 pins, 8 sites (4 unique) using M2D Data" << endl;
        if (load8MPat)   LoadTXPatternM2D(1, 4, 4, 512*8, txpins2, false);
        if (load128MPat) LoadTXPatternM2D(1, 4, 4, 512*128, txpins2, false);
        if (load1GPat)   LoadTXPatternM2D(1, 4, 4, 512*1024, txpins2, false);
        if (load2GPat)   LoadTXPatternM2D(1, 4, 4, 512*2048, txpins2, false);
        if (load4GPat)   LoadTXPatternM2D(1, 4, 4, 512*4000, txpins2, false);
        if (load8GPat)   LoadTXPatternM2D(1, 4, 4, 512*8100, txpins2, false);
        if (testUserDefinedLoad)   LoadTXPatternM2D(1, 4, 4, 512*userLoadSizePages, txpins2, false);
    }

    SERDES.DeleteAllSequences();
    SERDES.DeleteAllWaveforms();
}


TEST(TxPatternLoad_64BitSymbol)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Load of TX patterns 1 Sites 64 bit symbols " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    // test 64 bit symbol size
    PinML txpin = "port1_T1p";
    LoadTXPatternS1D(1, 2, 512, 64,  txpin, false);
    
}


void verifyPatternSlotUsage(PinML pins, int numBytes)
{
    IMPORT_UT_CONTEXT();
    Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
    CHECK(!allPinsRsrc.empty());
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    SV3DResourceConverter allLanes(allPinsRsrc);
    for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        const Core::SitelessHwResource &segLanes(*segLaneItr);
        reg.setResource(segLanes); // Read all lanes for each segment.
        bool firstError = true;

        std::string busName = segLaneItr.currRegisterBus()->getName();
        std::size_t found = busName.find("SV3BusB");

        // BusB TX data does not have memory, skip reading BusB
        if (found != std::string::npos) continue;
        
        std::map<int, unsigned int>::iterator memLocIter;
        for (int slot = 4; slot < 40; slot++) {
            
            reg.write(HELIOS::SV3D::CFG_TARGT_MSK, slot); // Point to pattern ID.
            int patSize = reg.read(HELIOS::SV3D::PAT_DATA_LEN);
            if (slot <= 35) 
                CHECK_EQUAL(numBytes, patSize);
            else
                CHECK_EQUAL(0, patSize);
        }
    }
}


// This test verifies the Sequence Data is not being loaded into the pattern memory.
// It also verifies there are no ACK errors when sequence slots are reused. This test
// contains 18 sequences, sequence 17 and 18 will reused sequence memory locations.
TEST (SeqenceLoadTest)
{

    int numWords = 160;
    PinML txpin = "port1_T1p";

    UnsignedS1D TxSymbolData1(numWords,  0x10);
    UnsignedS1D TxSymbolData2(numWords,  0x20);
    UnsignedS1D TxSymbolData3(numWords,  0x30);
    UnsignedS1D TxSymbolData4(numWords,  0x40);
    UnsignedS1D TxSymbolData5(numWords,  0x50);
    UnsignedS1D TxSymbolData6(numWords,  0x60);
    UnsignedS1D TxSymbolData7(numWords,  0x70);
    UnsignedS1D TxSymbolData8(numWords,  0x80);
    UnsignedS1D TxSymbolData9(numWords,  0x90);
    UnsignedS1D TxSymbolData10(numWords, 0x100);
    UnsignedS1D TxSymbolData11(numWords, 0x110);
    UnsignedS1D TxSymbolData12(numWords, 0x120);
    UnsignedS1D TxSymbolData13(numWords, 0x130);
    UnsignedS1D TxSymbolData14(numWords, 0x140);
    UnsignedS1D TxSymbolData15(numWords, 0x150);
    UnsignedS1D TxSymbolData16(numWords, 0x160);
    UnsignedS1D TxSymbolData17(numWords, 0x170);
    UnsignedS1D TxSymbolData18(numWords, 0x180);
    UnsignedS1D TxSymbolData19(numWords, 0x190);
    UnsignedS1D TxSymbolData20(numWords, 0x200);
    UnsignedS1D TxSymbolData21(numWords, 0x210);
    UnsignedS1D TxSymbolData22(numWords, 0x220);
    UnsignedS1D TxSymbolData23(numWords, 0x230);
    UnsignedS1D TxSymbolData24(numWords, 0x240);
    UnsignedS1D TxSymbolData25(numWords, 0x250);
    UnsignedS1D TxSymbolData26(numWords, 0x260);
    UnsignedS1D TxSymbolData27(numWords, 0x270);
    UnsignedS1D TxSymbolData28(numWords, 0x280);
    UnsignedS1D TxSymbolData29(numWords, 0x290);
    UnsignedS1D TxSymbolData30(numWords, 0x300);
    UnsignedS1D TxSymbolData31(numWords, 0x310);
    UnsignedS1D TxSymbolData32(numWords, 0x320);
    UnsignedS1D TxSymbolData33(numWords, 0x330);
    UnsignedS1D TxSymbolData34(numWords, 0x340);
    UnsignedS1D TxSymbolData35(numWords, 0x350);
    UnsignedS1D TxSymbolData36(numWords, 0x360);
    UnsignedS1D TxSymbolData37(numWords, 0x370);
    UnsignedS1D TxSymbolData38(numWords, 0x380);
    UnsignedS1D TxSymbolData39(numWords, 0x390);
    UnsignedS1D TxSymbolData40(numWords, 0x400);
    
    // initialize values for the datasets
    for (int dsIndex =0; dsIndex < 40; dsIndex++) {
        switch (dsIndex) {
        case 0:
            for (int index =1; index < numWords; index++) TxSymbolData1[index] = TxSymbolData1[0] + index;     break;
        case 1:
            for (int index =1; index < numWords; index++) TxSymbolData2[index] = TxSymbolData2[0] + index;     break;
        case 2:
             for (int index =1; index < numWords; index++) TxSymbolData3[index] = TxSymbolData3[0] + index;     break;
        case 3:
            for (int index =1; index < numWords; index++) TxSymbolData4[index] = TxSymbolData4[0] + index;     break;
        case 4:
            for (int index =1; index < numWords; index++) TxSymbolData5[index] = TxSymbolData5[0] + index;     break;
        case 5:
            for (int index =1; index < numWords; index++) TxSymbolData6[index] = TxSymbolData6[0] + index;     break;
        case 6:
            for (int index =1; index < numWords; index++) TxSymbolData7[index] = TxSymbolData7[0] + index;     break;
        case 7:
            for (int index =1; index < numWords; index++) TxSymbolData8[index] = TxSymbolData8[0] + index;     break;
        case 8:
            for (int index =1; index < numWords; index++) TxSymbolData9[index] = TxSymbolData9[0] + index;     break;
        case 9:
            for (int index =1; index < numWords; index++) TxSymbolData10[index] = TxSymbolData10[0] + index;     break;
        case 10:
            for (int index =1; index < numWords; index++) TxSymbolData11[index] = TxSymbolData11[0] + index;     break;
        case 11:
            for (int index =1; index < numWords; index++) TxSymbolData12[index] = TxSymbolData12[0] + index;     break;
        case 12:
            for (int index =1; index < numWords; index++) TxSymbolData13[index] = TxSymbolData13[0] + index;     break;
        case 13:
            for (int index =1; index < numWords; index++) TxSymbolData14[index] = TxSymbolData14[0] + index;     break;
        case 14:
            for (int index =1; index < numWords; index++) TxSymbolData15[index] = TxSymbolData15[0] + index;     break;
        case 15:
            for (int index =1; index < numWords; index++) TxSymbolData16[index] = TxSymbolData16[0] + index;     break;
        case 16:
            for (int index =1; index < numWords; index++) TxSymbolData17[index] = TxSymbolData17[0] + index;     break;
        case 17:
            for (int index =1; index < numWords; index++) TxSymbolData18[index] = TxSymbolData18[0] + index;     break;
        case 18:
            for (int index =1; index < numWords; index++) TxSymbolData19[index] = TxSymbolData19[0] + index;     break;
        case 19:
            for (int index =1; index < numWords; index++) TxSymbolData20[index] = TxSymbolData20[0] + index;     break;
        case 20:
            for (int index =1; index < numWords; index++) TxSymbolData21[index] = TxSymbolData21[0] + index;     break;
        case 21:
            for (int index =1; index < numWords; index++) TxSymbolData22[index] = TxSymbolData22[0] + index;     break;
        case 22:
            for (int index =1; index < numWords; index++) TxSymbolData23[index] = TxSymbolData23[0] + index;     break;
        case 23:
            for (int index =1; index < numWords; index++) TxSymbolData24[index] = TxSymbolData24[0] + index;     break;
        case 24:
            for (int index =1; index < numWords; index++) TxSymbolData25[index] = TxSymbolData25[0] + index;     break;
        case 25:
            for (int index =1; index < numWords; index++) TxSymbolData26[index] = TxSymbolData26[0] + index;     break;
        case 26:
            for (int index =1; index < numWords; index++) TxSymbolData27[index] = TxSymbolData27[0] + index;     break;
        case 27:
            for (int index =1; index < numWords; index++) TxSymbolData28[index] = TxSymbolData28[0] + index;     break;
        case 28:
            for (int index =1; index < numWords; index++) TxSymbolData29[index] = TxSymbolData29[0] + index;     break;
        case 29:
            for (int index =1; index < numWords; index++) TxSymbolData30[index] = TxSymbolData30[0] + index;     break;
        case 30:
            for (int index =1; index < numWords; index++) TxSymbolData31[index] = TxSymbolData31[0] + index;     break;
        case 31:
            for (int index =1; index < numWords; index++) TxSymbolData32[index] = TxSymbolData32[0] + index;     break;
        case 32:
            for (int index =1; index < numWords; index++) TxSymbolData33[index] = TxSymbolData33[0] + index;     break;
        case 33:
            for (int index =1; index < numWords; index++) TxSymbolData34[index] = TxSymbolData34[0] + index;     break;
        case 34:
            for (int index =1; index < numWords; index++) TxSymbolData35[index] = TxSymbolData35[0] + index;     break;
        case 35:
            for (int index =1; index < numWords; index++) TxSymbolData36[index] = TxSymbolData36[0] + index;     break;
        case 36:
            for (int index =1; index < numWords; index++) TxSymbolData37[index] = TxSymbolData37[0] + index;     break;
        case 37:
            for (int index =1; index < numWords; index++) TxSymbolData38[index] = TxSymbolData38[0] + index;     break;
        case 38:
            for (int index =1; index < numWords; index++) TxSymbolData39[index] = TxSymbolData39[0] + index;     break;
        case 39:
            for (int index =1; index < numWords; index++) TxSymbolData40[index] = TxSymbolData40[0] + index;     break;
        }
    }

    StringS1D TxSymbolInstr(0);
    DatasetStruct TxStruct("Drive", "SRAM", "", "RPT 1");    
  
    StringS1D Empty(1, "");
    SERDES.DeleteAllSequences();
    SERDES.DeleteAllWaveforms();
    int SymbolSize = 32; // use 32 so it is the same as word size of UnsignedS1D
    
    SERDES.DefineDataset("DS_1", txpin, TxStruct, TxSymbolData1, TxSymbolInstr);
    SERDES.DefineDataset("DS_2", txpin, TxStruct, TxSymbolData2, TxSymbolInstr);
    SERDES.DefineDataset("DS_3", txpin, TxStruct, TxSymbolData3, TxSymbolInstr);
    SERDES.DefineDataset("DS_4", txpin, TxStruct, TxSymbolData4, TxSymbolInstr);
    SERDES.DefineDataset("DS_5", txpin, TxStruct, TxSymbolData5, TxSymbolInstr);
    SERDES.DefineDataset("DS_6", txpin, TxStruct, TxSymbolData6, TxSymbolInstr);
    SERDES.DefineDataset("DS_7", txpin, TxStruct, TxSymbolData7, TxSymbolInstr);
    SERDES.DefineDataset("DS_8", txpin, TxStruct, TxSymbolData8, TxSymbolInstr);
    SERDES.DefineDataset("DS_9", txpin, TxStruct, TxSymbolData9, TxSymbolInstr);
    SERDES.DefineDataset("DS_10", txpin, TxStruct, TxSymbolData10, TxSymbolInstr);
    SERDES.DefineDataset("DS_11", txpin, TxStruct, TxSymbolData11, TxSymbolInstr);
    SERDES.DefineDataset("DS_12", txpin, TxStruct, TxSymbolData12, TxSymbolInstr);
    SERDES.DefineDataset("DS_13", txpin, TxStruct, TxSymbolData13, TxSymbolInstr);
    SERDES.DefineDataset("DS_14", txpin, TxStruct, TxSymbolData14, TxSymbolInstr);
    SERDES.DefineDataset("DS_15", txpin, TxStruct, TxSymbolData15, TxSymbolInstr);
    SERDES.DefineDataset("DS_16", txpin, TxStruct, TxSymbolData16, TxSymbolInstr);
    SERDES.DefineDataset("DS_17", txpin, TxStruct, TxSymbolData17, TxSymbolInstr);
    SERDES.DefineDataset("DS_18", txpin, TxStruct, TxSymbolData18, TxSymbolInstr);
    SERDES.DefineDataset("DS_19", txpin, TxStruct, TxSymbolData19, TxSymbolInstr);
    SERDES.DefineDataset("DS_20", txpin, TxStruct, TxSymbolData20, TxSymbolInstr);
    SERDES.DefineDataset("DS_21", txpin, TxStruct, TxSymbolData21, TxSymbolInstr);
    SERDES.DefineDataset("DS_22", txpin, TxStruct, TxSymbolData22, TxSymbolInstr);
    SERDES.DefineDataset("DS_23", txpin, TxStruct, TxSymbolData23, TxSymbolInstr);
    SERDES.DefineDataset("DS_24", txpin, TxStruct, TxSymbolData24, TxSymbolInstr);
    SERDES.DefineDataset("DS_25", txpin, TxStruct, TxSymbolData25, TxSymbolInstr);
    SERDES.DefineDataset("DS_26", txpin, TxStruct, TxSymbolData26, TxSymbolInstr);
    SERDES.DefineDataset("DS_27", txpin, TxStruct, TxSymbolData27, TxSymbolInstr);
    SERDES.DefineDataset("DS_28", txpin, TxStruct, TxSymbolData28, TxSymbolInstr);
    SERDES.DefineDataset("DS_29", txpin, TxStruct, TxSymbolData29, TxSymbolInstr);
    SERDES.DefineDataset("DS_30", txpin, TxStruct, TxSymbolData30, TxSymbolInstr);
    SERDES.DefineDataset("DS_31", txpin, TxStruct, TxSymbolData31, TxSymbolInstr);
    SERDES.DefineDataset("DS_32", txpin, TxStruct, TxSymbolData32, TxSymbolInstr);
    SERDES.DefineDataset("DS_33", txpin, TxStruct, TxSymbolData33, TxSymbolInstr);
    SERDES.DefineDataset("DS_34", txpin, TxStruct, TxSymbolData34, TxSymbolInstr);
    SERDES.DefineDataset("DS_35", txpin, TxStruct, TxSymbolData35, TxSymbolInstr);
    SERDES.DefineDataset("DS_36", txpin, TxStruct, TxSymbolData36, TxSymbolInstr);
    SERDES.DefineDataset("DS_37", txpin, TxStruct, TxSymbolData37, TxSymbolInstr);
    SERDES.DefineDataset("DS_38", txpin, TxStruct, TxSymbolData38, TxSymbolInstr);
    SERDES.DefineDataset("DS_39", txpin, TxStruct, TxSymbolData39, TxSymbolInstr);
    SERDES.DefineDataset("DS_40", txpin, TxStruct, TxSymbolData40, TxSymbolInstr);

  StringS TxSequence;
  TxSequence = "Seq_1";
  SERDES.DefineSequence(TxSequence, txpin, SERDES_DISPARITY_NONE, SymbolSize); {
      SERDES.AddDataset(TxSequence, "DS_1");
      SERDES.AddDataset(TxSequence, "DS_2");
      SERDES.EndSequence(TxSequence);
      SERDES.Select(TxSequence);
  }
  TxSequence = "Seq_2";
  SERDES.DefineSequence(TxSequence, txpin, SERDES_DISPARITY_NONE, SymbolSize); {
      SERDES.AddDataset(TxSequence, "DS_3");
      SERDES.AddDataset(TxSequence, "DS_4");
      SERDES.EndSequence(TxSequence);
      SERDES.Select(TxSequence);
  }
  TxSequence = "Seq_3";
  SERDES.DefineSequence(TxSequence, txpin, SERDES_DISPARITY_NONE, SymbolSize); {
      SERDES.AddDataset(TxSequence, "DS_5");
      SERDES.AddDataset(TxSequence, "DS_6");
      SERDES.EndSequence(TxSequence);
      SERDES.Select(TxSequence);
  }
  TxSequence = "Seq_4";
  SERDES.DefineSequence(TxSequence, txpin, SERDES_DISPARITY_NONE, SymbolSize); {
      SERDES.AddDataset(TxSequence, "DS_7");
      SERDES.AddDataset(TxSequence, "DS_8");
      SERDES.EndSequence(TxSequence);
      SERDES.Select(TxSequence);
  }
  TxSequence = "Seq_5";
  SERDES.DefineSequence(TxSequence, txpin, SERDES_DISPARITY_NONE, SymbolSize); {
      SERDES.AddDataset(TxSequence, "DS_9");
      SERDES.AddDataset(TxSequence, "DS_10");
      SERDES.EndSequence(TxSequence);
      SERDES.Select(TxSequence);
  }
  TxSequence = "Seq_6";
  SERDES.DefineSequence(TxSequence, txpin, SERDES_DISPARITY_NONE, SymbolSize); {
      SERDES.AddDataset(TxSequence, "DS_11");
      SERDES.AddDataset(TxSequence, "DS_12");
      SERDES.EndSequence(TxSequence);
      SERDES.Select(TxSequence);
  }
  TxSequence = "Seq_7";
  SERDES.DefineSequence(TxSequence, txpin, SERDES_DISPARITY_NONE, SymbolSize); {
      SERDES.AddDataset(TxSequence, "DS_13");
      SERDES.AddDataset(TxSequence, "DS_14");
      SERDES.EndSequence(TxSequence);
      SERDES.Select(TxSequence);
  }
  TxSequence = "Seq_8";
  SERDES.DefineSequence(TxSequence, txpin, SERDES_DISPARITY_NONE, SymbolSize); {
      SERDES.AddDataset(TxSequence, "DS_15");
      SERDES.AddDataset(TxSequence, "DS_16");
      SERDES.EndSequence(TxSequence);
      SERDES.Select(TxSequence);
  }
  TxSequence = "Seq_9";
  SERDES.DefineSequence(TxSequence, txpin, SERDES_DISPARITY_NONE, SymbolSize); {
      SERDES.AddDataset(TxSequence, "DS_17");
      SERDES.AddDataset(TxSequence, "DS_18");
      SERDES.EndSequence(TxSequence);
      SERDES.Select(TxSequence);
  }
  TxSequence = "Seq_10";
  SERDES.DefineSequence(TxSequence, txpin, SERDES_DISPARITY_NONE, SymbolSize); {
      SERDES.AddDataset(TxSequence, "DS_19");
      SERDES.AddDataset(TxSequence, "DS_20");
      SERDES.EndSequence(TxSequence);
      SERDES.Select(TxSequence);
  }
  TxSequence = "Seq_11";
  SERDES.DefineSequence(TxSequence, txpin, SERDES_DISPARITY_NONE, SymbolSize); {
      SERDES.AddDataset(TxSequence, "DS_21");
      SERDES.AddDataset(TxSequence, "DS_22");
      SERDES.EndSequence(TxSequence);
      SERDES.Select(TxSequence);
  }
  TxSequence = "Seq_12";
  SERDES.DefineSequence(TxSequence, txpin, SERDES_DISPARITY_NONE, SymbolSize); {
      SERDES.AddDataset(TxSequence, "DS_24");
      SERDES.AddDataset(TxSequence, "DS_25");
      SERDES.EndSequence(TxSequence);
      SERDES.Select(TxSequence);
  }
  TxSequence = "Seq_13";
  SERDES.DefineSequence(TxSequence, txpin, SERDES_DISPARITY_NONE, SymbolSize); {
      SERDES.AddDataset(TxSequence, "DS_26");
      SERDES.AddDataset(TxSequence, "DS_27");
      SERDES.EndSequence(TxSequence);
      SERDES.Select(TxSequence);
  }
  TxSequence = "Seq_14";
  SERDES.DefineSequence(TxSequence, txpin, SERDES_DISPARITY_NONE, SymbolSize); {
      SERDES.AddDataset(TxSequence, "DS_28");
      SERDES.AddDataset(TxSequence, "DS_29");
      SERDES.EndSequence(TxSequence);
      SERDES.Select(TxSequence);
  }
  TxSequence = "Seq_15";
  SERDES.DefineSequence(TxSequence, txpin, SERDES_DISPARITY_NONE, SymbolSize); {
      SERDES.AddDataset(TxSequence, "DS_30");
      SERDES.AddDataset(TxSequence, "DS_31");
      SERDES.EndSequence(TxSequence);
      SERDES.Select(TxSequence);
  }
  TxSequence = "Seq_16";
  SERDES.DefineSequence(TxSequence, txpin, SERDES_DISPARITY_NONE, SymbolSize); {
      SERDES.AddDataset(TxSequence, "DS_32");
      SERDES.AddDataset(TxSequence, "DS_33");
      SERDES.EndSequence(TxSequence);
      SERDES.Select(TxSequence);
  }

  SERDES.Prepare(); // Load patterns to hardware (if selected)


  // verify the number of pattern slots used is 32 (max slot = 35)
  verifyPatternSlotUsage(txpin, 640);

  // all 16 sequence slots are filled, add 2 more sequences, these will reuse existing sequence
  // slots.

  TxSequence = "Seq_17";
  SERDES.DefineSequence(TxSequence, txpin, SERDES_DISPARITY_NONE, SymbolSize); {
      SERDES.AddDataset(TxSequence, "DS_3");
      SERDES.AddDataset(TxSequence, "DS_10");
      SERDES.AddDataset(TxSequence, "DS_20");
      SERDES.EndSequence(TxSequence);
      SERDES.Select(TxSequence);
  }

  TxSequence = "Seq_18";
  SERDES.DefineSequence(TxSequence, txpin, SERDES_DISPARITY_NONE, SymbolSize); {
      SERDES.AddDataset(TxSequence, "DS_7");
      SERDES.AddDataset(TxSequence, "DS_8");
      SERDES.AddDataset(TxSequence, "DS_10");
      SERDES.EndSequence(TxSequence);
      SERDES.Select(TxSequence);
  }
 

  SERDES.Prepare(); // Load patterns to hardware (if selected)

  // verify the number of pattern slots used is 32 (max slot = 35), no extra slots are used for patterns (loading existing patterns)
  verifyPatternSlotUsage(txpin, 640);

  // simulate select, and prepare to use the sequences after they have been loaded. This
  // used to cause sequence data to be loaded into pattern memory slots.

  SERDES.Select("Seq_1");
  SERDES.Select("Seq_2");
  SERDES.Select("Seq_3");
  SERDES.Select("Seq_4");
  SERDES.Select("Seq_5");
  
  SERDES.Prepare(); // Load patterns if needed

  // verify the number of pattern slots used is still 32 (max slot = 35)
  verifyPatternSlotUsage(txpin, 640);
  
  SERDES.DeleteAllSequences();
  SERDES.DeleteAllWaveforms();

}




// This test verifies we can load 128 pattern slots. This will be possible when the 
// firmware is changed from a maximum of 128 pattern slots to 1024. This is being
// done for SPR182327.
TEST(TxPatternLoad_1015PatSlots)
{
    if (singleSiteTests == false) {
        cout << "Skipping Single Site Tests" << endl;
        return;
    }

    // load the jitter LB which has pin assignment according to TxGroup 
    Loadboard* lb = (Loadboard *)TR_FindSymbol("TX1SitePerSlot2Slots", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK( EV_CURTP->GetActiveLoadboard()->GetName() ==  std::string("TX1SitePerSlot2Slots") );
    }


    bool verbose = false;
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Load of TX patterns 1015 patterns slots  " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    PinML txpins = "All_TXp";     // 8 pins
    int numWords = 512;
    int numPins = txpins.GetNumPins();

    StringS1D TxSymbolInstr(0);
    DatasetStruct TxStruct("Drive", "SRAM", "", "RPT 1");    

    UnsignedS2D TxSymbolDataS0D1(numPins, numWords, 10);
    UnsignedS2D TxSymbolDataS0D2(numPins, numWords, 20);
    UnsignedS2D TxSymbolDataS0D3(numPins, numWords, 30);
    UnsignedS2D TxSymbolDataS0D4(numPins, numWords, 40);
    UnsignedS2D TxSymbolDataS0D5(numPins, numWords, 50);
    UnsignedS2D TxSymbolDataS0D6(numPins, numWords, 60);
    UnsignedS2D TxSymbolDataS0D7(numPins, numWords, 70);
    UnsignedS2D TxSymbolDataS0D8(numPins, numWords, 80);
    UnsignedS2D TxSymbolDataS0D9(numPins, numWords, 90);
    UnsignedS2D TxSymbolDataS0D10(numPins, numWords, 100);

    UnsignedS2D TxSymbolDataS1D1(numPins, numWords, 11);
    UnsignedS2D TxSymbolDataS1D2(numPins, numWords, 21);
    UnsignedS2D TxSymbolDataS1D3(numPins, numWords, 31);
    UnsignedS2D TxSymbolDataS1D4(numPins, numWords, 41);
    UnsignedS2D TxSymbolDataS1D5(numPins, numWords, 51);
    UnsignedS2D TxSymbolDataS1D6(numPins, numWords, 61);
    UnsignedS2D TxSymbolDataS1D7(numPins, numWords, 71);
    UnsignedS2D TxSymbolDataS1D8(numPins, numWords, 81);
    UnsignedS2D TxSymbolDataS1D9(numPins, numWords, 91);
    UnsignedS2D TxSymbolDataS1D10(numPins, numWords, 101);


    UnsignedS2D TxSymbolDataS2D1(numPins, numWords, 12);
    UnsignedS2D TxSymbolDataS2D2(numPins, numWords, 22);
    UnsignedS2D TxSymbolDataS2D3(numPins, numWords, 32);
    UnsignedS2D TxSymbolDataS2D4(numPins, numWords, 42);
    UnsignedS2D TxSymbolDataS2D5(numPins, numWords, 52);
    UnsignedS2D TxSymbolDataS2D6(numPins, numWords, 62);
    UnsignedS2D TxSymbolDataS2D7(numPins, numWords, 72);
    UnsignedS2D TxSymbolDataS2D8(numPins, numWords, 82);
    UnsignedS2D TxSymbolDataS2D9(numPins, numWords, 92);
    UnsignedS2D TxSymbolDataS2D10(numPins, numWords, 102);

    UnsignedS2D TxSymbolDataS3D1(numPins, numWords, 13);
    UnsignedS2D TxSymbolDataS3D2(numPins, numWords, 23);
    UnsignedS2D TxSymbolDataS3D3(numPins, numWords, 13);
    UnsignedS2D TxSymbolDataS3D4(numPins, numWords, 43);
    UnsignedS2D TxSymbolDataS3D5(numPins, numWords, 53);
    UnsignedS2D TxSymbolDataS3D6(numPins, numWords, 63);
    UnsignedS2D TxSymbolDataS3D7(numPins, numWords, 73);
    UnsignedS2D TxSymbolDataS3D8(numPins, numWords, 83);
    UnsignedS2D TxSymbolDataS3D9(numPins, numWords, 93);
    UnsignedS2D TxSymbolDataS3D10(numPins, numWords, 103);

    UnsignedS2D TxSymbolDataS4D1(numPins, numWords, 14);
    UnsignedS2D TxSymbolDataS4D2(numPins, numWords, 24);
    UnsignedS2D TxSymbolDataS4D3(numPins, numWords, 34);
    UnsignedS2D TxSymbolDataS4D4(numPins, numWords, 44);
    UnsignedS2D TxSymbolDataS4D5(numPins, numWords, 54);
    UnsignedS2D TxSymbolDataS4D6(numPins, numWords, 64);
    UnsignedS2D TxSymbolDataS4D7(numPins, numWords, 74);
    UnsignedS2D TxSymbolDataS4D8(numPins, numWords, 84);
    UnsignedS2D TxSymbolDataS4D9(numPins, numWords, 94);
    UnsignedS2D TxSymbolDataS4D10(numPins, numWords, 104);

    UnsignedS2D TxSymbolDataS5D1(numPins, numWords, 15);
    UnsignedS2D TxSymbolDataS5D2(numPins, numWords, 25);
    UnsignedS2D TxSymbolDataS5D3(numPins, numWords, 35);
    UnsignedS2D TxSymbolDataS5D4(numPins, numWords, 45);
    UnsignedS2D TxSymbolDataS5D5(numPins, numWords, 55);
    UnsignedS2D TxSymbolDataS5D6(numPins, numWords, 65);
    UnsignedS2D TxSymbolDataS5D7(numPins, numWords, 75);
    UnsignedS2D TxSymbolDataS5D8(numPins, numWords, 85);
    UnsignedS2D TxSymbolDataS5D9(numPins, numWords, 95);
    UnsignedS2D TxSymbolDataS5D10(numPins, numWords, 105);

    UnsignedS2D TxSymbolDataS6D1(numPins, numWords, 16);
    UnsignedS2D TxSymbolDataS6D2(numPins, numWords, 26);
    UnsignedS2D TxSymbolDataS6D3(numPins, numWords, 36);
    UnsignedS2D TxSymbolDataS6D4(numPins, numWords, 46);
    UnsignedS2D TxSymbolDataS6D5(numPins, numWords, 56);
    UnsignedS2D TxSymbolDataS6D6(numPins, numWords, 66);
    UnsignedS2D TxSymbolDataS6D7(numPins, numWords, 76);
    UnsignedS2D TxSymbolDataS6D8(numPins, numWords, 86);
    UnsignedS2D TxSymbolDataS6D9(numPins, numWords, 96);
    UnsignedS2D TxSymbolDataS6D10(numPins, numWords, 106);

    UnsignedS2D TxSymbolDataS7D1(numPins, numWords, 17);
    UnsignedS2D TxSymbolDataS7D2(numPins, numWords, 27);
    UnsignedS2D TxSymbolDataS7D3(numPins, numWords, 37);
    UnsignedS2D TxSymbolDataS7D4(numPins, numWords, 47);
    UnsignedS2D TxSymbolDataS7D5(numPins, numWords, 57);
    UnsignedS2D TxSymbolDataS7D6(numPins, numWords, 67);
    UnsignedS2D TxSymbolDataS7D7(numPins, numWords, 77);
    UnsignedS2D TxSymbolDataS7D8(numPins, numWords, 87);
    UnsignedS2D TxSymbolDataS7D9(numPins, numWords, 97);
    UnsignedS2D TxSymbolDataS7D10(numPins, numWords, 107);

    UnsignedS2D TxSymbolDataS8D1(numPins, numWords, 18);
    UnsignedS2D TxSymbolDataS8D2(numPins, numWords, 28);
    UnsignedS2D TxSymbolDataS8D3(numPins, numWords, 38);
    UnsignedS2D TxSymbolDataS8D4(numPins, numWords, 18);
    UnsignedS2D TxSymbolDataS8D5(numPins, numWords, 58);
    UnsignedS2D TxSymbolDataS8D6(numPins, numWords, 68);
    UnsignedS2D TxSymbolDataS8D7(numPins, numWords, 78);
    UnsignedS2D TxSymbolDataS8D8(numPins, numWords, 88);
    UnsignedS2D TxSymbolDataS8D9(numPins, numWords, 98);
    UnsignedS2D TxSymbolDataS8D10(numPins, numWords, 108);

    UnsignedS2D TxSymbolDataS9D1(numPins, numWords, 19);
    UnsignedS2D TxSymbolDataS9D2(numPins, numWords, 29);
    UnsignedS2D TxSymbolDataS9D3(numPins, numWords, 39);
    UnsignedS2D TxSymbolDataS9D4(numPins, numWords, 49);
    UnsignedS2D TxSymbolDataS9D5(numPins, numWords, 59);
    UnsignedS2D TxSymbolDataS9D6(numPins, numWords, 69);
    UnsignedS2D TxSymbolDataS9D7(numPins, numWords, 79);
    UnsignedS2D TxSymbolDataS9D8(numPins, numWords, 89);
    UnsignedS2D TxSymbolDataS9D9(numPins, numWords, 99);
    UnsignedS2D TxSymbolDataS9D10(numPins, numWords, 109);

    UnsignedS2D TxSymbolDataS10D1(numPins, numWords, 21);
    UnsignedS2D TxSymbolDataS10D2(numPins, numWords, 31);
    UnsignedS2D TxSymbolDataS10D3(numPins, numWords, 41);
    UnsignedS2D TxSymbolDataS10D4(numPins, numWords, 51);
    UnsignedS2D TxSymbolDataS10D5(numPins, numWords, 61);
    UnsignedS2D TxSymbolDataS10D6(numPins, numWords, 71);
    UnsignedS2D TxSymbolDataS10D7(numPins, numWords, 81);
    UnsignedS2D TxSymbolDataS10D8(numPins, numWords, 91);
    UnsignedS2D TxSymbolDataS10D9(numPins, numWords, 101);
    UnsignedS2D TxSymbolDataS10D10(numPins, numWords, 111);

    UnsignedS2D TxSymbolDataS11D1(numPins, numWords, 22);
    UnsignedS2D TxSymbolDataS11D2(numPins, numWords, 32);
    UnsignedS2D TxSymbolDataS11D3(numPins, numWords, 42);
    UnsignedS2D TxSymbolDataS11D4(numPins, numWords, 52);
    UnsignedS2D TxSymbolDataS11D5(numPins, numWords, 62);
    UnsignedS2D TxSymbolDataS11D6(numPins, numWords, 72);
    UnsignedS2D TxSymbolDataS11D7(numPins, numWords, 82);
    UnsignedS2D TxSymbolDataS11D8(numPins, numWords, 92);
    UnsignedS2D TxSymbolDataS11D9(numPins, numWords, 102);
    UnsignedS2D TxSymbolDataS11D10(numPins, numWords, 112);

    UnsignedS2D TxSymbolDataS12D1(numPins, numWords, 23);
    UnsignedS2D TxSymbolDataS12D2(numPins, numWords, 33);
    UnsignedS2D TxSymbolDataS12D3(numPins, numWords, 43);
    UnsignedS2D TxSymbolDataS12D4(numPins, numWords, 53);
    UnsignedS2D TxSymbolDataS12D5(numPins, numWords, 63);
    UnsignedS2D TxSymbolDataS12D6(numPins, numWords, 73);
    UnsignedS2D TxSymbolDataS12D7(numPins, numWords, 83);
    UnsignedS2D TxSymbolDataS12D8(numPins, numWords, 93);
    UnsignedS2D TxSymbolDataS12D9(numPins, numWords, 103);
    UnsignedS2D TxSymbolDataS12D10(numPins, numWords, 113);

    UnsignedS2D TxSymbolDataS13D1(numPins, numWords, 24);
    UnsignedS2D TxSymbolDataS13D2(numPins, numWords, 34);
    UnsignedS2D TxSymbolDataS13D3(numPins, numWords, 44);
    UnsignedS2D TxSymbolDataS13D4(numPins, numWords, 54);
    UnsignedS2D TxSymbolDataS13D5(numPins, numWords, 64);
    UnsignedS2D TxSymbolDataS13D6(numPins, numWords, 74);
    UnsignedS2D TxSymbolDataS13D7(numPins, numWords, 84);
    UnsignedS2D TxSymbolDataS13D8(numPins, numWords, 94);
    UnsignedS2D TxSymbolDataS13D9(numPins, numWords, 104);
    UnsignedS2D TxSymbolDataS13D10(numPins, numWords, 114);


    UnsignedS2D TxSymbolDataS14D1(numPins, numWords, 25);
    UnsignedS2D TxSymbolDataS14D2(numPins, numWords, 35);
    UnsignedS2D TxSymbolDataS14D3(numPins, numWords, 45);
    UnsignedS2D TxSymbolDataS14D4(numPins, numWords, 55);
    UnsignedS2D TxSymbolDataS14D5(numPins, numWords, 65);
    
    utl_IPinML pins = UTL_GetInternalPinML(txpins);
    
    std::map<int, unsigned int> memLocToStartValue;
    int pChannelPinIndexes[] = {0, 1, 2, 4, 5, 6, 7};
    std::set<int> pPins(pChannelPinIndexes, pChannelPinIndexes+7);
    int memLocIndex = 0;
    int numDataSets = 10;   // 14 sequences, 7 pins, 10 datasets per pin = 980 + 1 seq, 7 pins, 5 datasets = 35. total 1115  pattern slots

    int numSequences = 15;
    if (userLoadSizePages < 16)
        numSequences = userLoadSizePages;


    InitializeS2dData(TxSymbolDataS0D1,    pins, numWords, 0, 0, memLocIndex, memLocToStartValue, pPins); 
    InitializeS2dData(TxSymbolDataS0D2,    pins, numWords, 0, 1, memLocIndex, memLocToStartValue, pPins); 
    InitializeS2dData(TxSymbolDataS0D3,    pins, numWords, 0, 2, memLocIndex, memLocToStartValue, pPins); 
    InitializeS2dData(TxSymbolDataS0D4,    pins, numWords, 0, 3, memLocIndex, memLocToStartValue, pPins); 
    InitializeS2dData(TxSymbolDataS0D5,    pins, numWords, 0, 4, memLocIndex, memLocToStartValue, pPins); 
    InitializeS2dData(TxSymbolDataS0D6,    pins, numWords, 0, 5, memLocIndex, memLocToStartValue, pPins); 
    InitializeS2dData(TxSymbolDataS0D7,    pins, numWords, 0, 6, memLocIndex, memLocToStartValue, pPins); 
    InitializeS2dData(TxSymbolDataS0D8,    pins, numWords, 0, 7, memLocIndex, memLocToStartValue, pPins); 
    InitializeS2dData(TxSymbolDataS0D9,    pins, numWords, 0, 8, memLocIndex, memLocToStartValue, pPins); 
    InitializeS2dData(TxSymbolDataS0D10,   pins, numWords, 0, 9, memLocIndex, memLocToStartValue, pPins); 
    if (numSequences > 1) {
        InitializeS2dData(TxSymbolDataS1D1,    pins, numWords, 1, 0, memLocIndex, memLocToStartValue, pPins); 
        InitializeS2dData(TxSymbolDataS1D2,    pins, numWords, 1, 1, memLocIndex, memLocToStartValue, pPins); 
        InitializeS2dData(TxSymbolDataS1D3,    pins, numWords, 1, 2, memLocIndex, memLocToStartValue, pPins); 
        InitializeS2dData(TxSymbolDataS1D4,    pins, numWords, 1, 3, memLocIndex, memLocToStartValue, pPins); 
        InitializeS2dData(TxSymbolDataS1D5,    pins, numWords, 1, 4, memLocIndex, memLocToStartValue, pPins); 
        InitializeS2dData(TxSymbolDataS1D6,    pins, numWords, 1, 5, memLocIndex, memLocToStartValue, pPins); 
        InitializeS2dData(TxSymbolDataS1D7,    pins, numWords, 1, 6, memLocIndex, memLocToStartValue, pPins); 
        InitializeS2dData(TxSymbolDataS1D8,    pins, numWords, 1, 7, memLocIndex, memLocToStartValue, pPins); 
        InitializeS2dData(TxSymbolDataS1D9,    pins, numWords, 1, 8, memLocIndex, memLocToStartValue, pPins); 
        InitializeS2dData(TxSymbolDataS1D10,   pins, numWords, 1, 9, memLocIndex, memLocToStartValue, pPins); 
        if (numSequences > 2) {
            InitializeS2dData(TxSymbolDataS2D1,    pins, numWords, 2, 0, memLocIndex, memLocToStartValue, pPins); 
            InitializeS2dData(TxSymbolDataS2D2,    pins, numWords, 2, 1, memLocIndex, memLocToStartValue, pPins); 
            InitializeS2dData(TxSymbolDataS2D3,    pins, numWords, 2, 2, memLocIndex, memLocToStartValue, pPins); 
            InitializeS2dData(TxSymbolDataS2D4,    pins, numWords, 2, 3, memLocIndex, memLocToStartValue, pPins); 
            InitializeS2dData(TxSymbolDataS2D5,    pins, numWords, 2, 4, memLocIndex, memLocToStartValue, pPins); 
            InitializeS2dData(TxSymbolDataS2D6,    pins, numWords, 2, 5, memLocIndex, memLocToStartValue, pPins); 
            InitializeS2dData(TxSymbolDataS2D7,    pins, numWords, 2, 6, memLocIndex, memLocToStartValue, pPins); 
            InitializeS2dData(TxSymbolDataS2D8,    pins, numWords, 2, 7, memLocIndex, memLocToStartValue, pPins); 
            InitializeS2dData(TxSymbolDataS2D9,    pins, numWords, 2, 8, memLocIndex, memLocToStartValue, pPins); 
            InitializeS2dData(TxSymbolDataS2D10,   pins, numWords, 2, 9, memLocIndex, memLocToStartValue, pPins); 
            if (numSequences > 3) {
                InitializeS2dData(TxSymbolDataS3D1,    pins, numWords, 3, 0, memLocIndex, memLocToStartValue, pPins); 
                InitializeS2dData(TxSymbolDataS3D2,    pins, numWords, 3, 1, memLocIndex, memLocToStartValue, pPins); 
                InitializeS2dData(TxSymbolDataS3D3,    pins, numWords, 3, 2, memLocIndex, memLocToStartValue, pPins); 
                InitializeS2dData(TxSymbolDataS3D4,    pins, numWords, 3, 3, memLocIndex, memLocToStartValue, pPins); 
                InitializeS2dData(TxSymbolDataS3D5,    pins, numWords, 3, 4, memLocIndex, memLocToStartValue, pPins); 
                InitializeS2dData(TxSymbolDataS3D6,    pins, numWords, 3, 5, memLocIndex, memLocToStartValue, pPins); 
                InitializeS2dData(TxSymbolDataS3D7,    pins, numWords, 3, 6, memLocIndex, memLocToStartValue, pPins); 
                InitializeS2dData(TxSymbolDataS3D8,    pins, numWords, 3, 7, memLocIndex, memLocToStartValue, pPins); 
                InitializeS2dData(TxSymbolDataS3D9,    pins, numWords, 3, 8, memLocIndex, memLocToStartValue, pPins); 
                InitializeS2dData(TxSymbolDataS3D10,   pins, numWords, 3, 9, memLocIndex, memLocToStartValue, pPins); 
                if (numSequences > 4) {
                    InitializeS2dData(TxSymbolDataS4D1,    pins, numWords, 4, 0, memLocIndex, memLocToStartValue, pPins); 
                    InitializeS2dData(TxSymbolDataS4D2,    pins, numWords, 4, 1, memLocIndex, memLocToStartValue, pPins); 
                    InitializeS2dData(TxSymbolDataS4D3,    pins, numWords, 4, 2, memLocIndex, memLocToStartValue, pPins); 
                    InitializeS2dData(TxSymbolDataS4D4,    pins, numWords, 4, 3, memLocIndex, memLocToStartValue, pPins); 
                    InitializeS2dData(TxSymbolDataS4D5,    pins, numWords, 4, 4, memLocIndex, memLocToStartValue, pPins); 
                    InitializeS2dData(TxSymbolDataS4D6,    pins, numWords, 4, 5, memLocIndex, memLocToStartValue, pPins); 
                    InitializeS2dData(TxSymbolDataS4D7,    pins, numWords, 4, 6, memLocIndex, memLocToStartValue, pPins); 
                    InitializeS2dData(TxSymbolDataS4D8,    pins, numWords, 4, 7, memLocIndex, memLocToStartValue, pPins); 
                    InitializeS2dData(TxSymbolDataS4D9,    pins, numWords, 4, 8, memLocIndex, memLocToStartValue, pPins); 
                    InitializeS2dData(TxSymbolDataS4D10,   pins, numWords, 4, 9, memLocIndex, memLocToStartValue, pPins); 
                    if (numSequences > 5) {
                        InitializeS2dData(TxSymbolDataS5D1,    pins, numWords, 5, 0, memLocIndex, memLocToStartValue, pPins); 
                        InitializeS2dData(TxSymbolDataS5D2,    pins, numWords, 5, 1, memLocIndex, memLocToStartValue, pPins); 
                        InitializeS2dData(TxSymbolDataS5D3,    pins, numWords, 5, 2, memLocIndex, memLocToStartValue, pPins); 
                        InitializeS2dData(TxSymbolDataS5D4,    pins, numWords, 5, 3, memLocIndex, memLocToStartValue, pPins); 
                        InitializeS2dData(TxSymbolDataS5D5,    pins, numWords, 5, 4, memLocIndex, memLocToStartValue, pPins); 
                        InitializeS2dData(TxSymbolDataS5D6,    pins, numWords, 5, 5, memLocIndex, memLocToStartValue, pPins); 
                        InitializeS2dData(TxSymbolDataS5D7,    pins, numWords, 5, 6, memLocIndex, memLocToStartValue, pPins); 
                        InitializeS2dData(TxSymbolDataS5D8,    pins, numWords, 5, 7, memLocIndex, memLocToStartValue, pPins); 
                        InitializeS2dData(TxSymbolDataS5D9,    pins, numWords, 5, 8, memLocIndex, memLocToStartValue, pPins); 
                        InitializeS2dData(TxSymbolDataS5D10,   pins, numWords, 5, 9, memLocIndex, memLocToStartValue, pPins); 
                        if (numSequences > 6) {
                            InitializeS2dData(TxSymbolDataS6D1,    pins, numWords, 6, 0, memLocIndex, memLocToStartValue, pPins); 
                            InitializeS2dData(TxSymbolDataS6D2,    pins, numWords, 6, 1, memLocIndex, memLocToStartValue, pPins); 
                            InitializeS2dData(TxSymbolDataS6D3,    pins, numWords, 6, 2, memLocIndex, memLocToStartValue, pPins); 
                            InitializeS2dData(TxSymbolDataS6D4,    pins, numWords, 6, 3, memLocIndex, memLocToStartValue, pPins); 
                            InitializeS2dData(TxSymbolDataS6D5,    pins, numWords, 6, 4, memLocIndex, memLocToStartValue, pPins); 
                            InitializeS2dData(TxSymbolDataS6D6,    pins, numWords, 6, 5, memLocIndex, memLocToStartValue, pPins); 
                            InitializeS2dData(TxSymbolDataS6D7,    pins, numWords, 6, 6, memLocIndex, memLocToStartValue, pPins); 
                            InitializeS2dData(TxSymbolDataS6D8,    pins, numWords, 6, 7, memLocIndex, memLocToStartValue, pPins); 
                            InitializeS2dData(TxSymbolDataS6D9,    pins, numWords, 6, 8, memLocIndex, memLocToStartValue, pPins); 
                            InitializeS2dData(TxSymbolDataS6D10,   pins, numWords, 6, 9, memLocIndex, memLocToStartValue, pPins); 
                            if (numSequences > 7) {
                                InitializeS2dData(TxSymbolDataS7D1,    pins, numWords, 7, 0, memLocIndex, memLocToStartValue, pPins); 
                                InitializeS2dData(TxSymbolDataS7D2,    pins, numWords, 7, 1, memLocIndex, memLocToStartValue, pPins); 
                                InitializeS2dData(TxSymbolDataS7D3,    pins, numWords, 7, 2, memLocIndex, memLocToStartValue, pPins); 
                                InitializeS2dData(TxSymbolDataS7D4,    pins, numWords, 7, 3, memLocIndex, memLocToStartValue, pPins); 
                                InitializeS2dData(TxSymbolDataS7D5,    pins, numWords, 7, 4, memLocIndex, memLocToStartValue, pPins); 
                                InitializeS2dData(TxSymbolDataS7D6,    pins, numWords, 7, 5, memLocIndex, memLocToStartValue, pPins); 
                                InitializeS2dData(TxSymbolDataS7D7,    pins, numWords, 7, 6, memLocIndex, memLocToStartValue, pPins); 
                                InitializeS2dData(TxSymbolDataS7D8,    pins, numWords, 7, 7, memLocIndex, memLocToStartValue, pPins); 
                                InitializeS2dData(TxSymbolDataS7D9,    pins, numWords, 7, 8, memLocIndex, memLocToStartValue, pPins); 
                                InitializeS2dData(TxSymbolDataS7D10,   pins, numWords, 7, 9, memLocIndex, memLocToStartValue, pPins); 
                                if (numSequences > 8) {
                                    InitializeS2dData(TxSymbolDataS8D1,    pins, numWords, 8, 0, memLocIndex, memLocToStartValue, pPins); 
                                    InitializeS2dData(TxSymbolDataS8D2,    pins, numWords, 8, 1, memLocIndex, memLocToStartValue, pPins); 
                                    InitializeS2dData(TxSymbolDataS8D3,    pins, numWords, 8, 2, memLocIndex, memLocToStartValue, pPins); 
                                    InitializeS2dData(TxSymbolDataS8D4,    pins, numWords, 8, 3, memLocIndex, memLocToStartValue, pPins); 
                                    InitializeS2dData(TxSymbolDataS8D5,    pins, numWords, 8, 4, memLocIndex, memLocToStartValue, pPins); 
                                    InitializeS2dData(TxSymbolDataS8D6,    pins, numWords, 8, 5, memLocIndex, memLocToStartValue, pPins); 
                                    InitializeS2dData(TxSymbolDataS8D7,    pins, numWords, 8, 6, memLocIndex, memLocToStartValue, pPins); 
                                    InitializeS2dData(TxSymbolDataS8D8,    pins, numWords, 8, 7, memLocIndex, memLocToStartValue, pPins); 
                                    InitializeS2dData(TxSymbolDataS8D9,    pins, numWords, 8, 8, memLocIndex, memLocToStartValue, pPins); 
                                    InitializeS2dData(TxSymbolDataS8D10,   pins, numWords, 8, 9, memLocIndex, memLocToStartValue, pPins); 
                                    if (numSequences > 9) {
                                        InitializeS2dData(TxSymbolDataS9D1,    pins, numWords, 9, 0, memLocIndex, memLocToStartValue, pPins); 
                                        InitializeS2dData(TxSymbolDataS9D2,    pins, numWords, 9, 1, memLocIndex, memLocToStartValue, pPins); 
                                        InitializeS2dData(TxSymbolDataS9D3,    pins, numWords, 9, 2, memLocIndex, memLocToStartValue, pPins); 
                                        InitializeS2dData(TxSymbolDataS9D4,    pins, numWords, 9, 3, memLocIndex, memLocToStartValue, pPins); 
                                        InitializeS2dData(TxSymbolDataS9D5,    pins, numWords, 9, 4, memLocIndex, memLocToStartValue, pPins); 
                                        InitializeS2dData(TxSymbolDataS9D6,    pins, numWords, 9, 5, memLocIndex, memLocToStartValue, pPins); 
                                        InitializeS2dData(TxSymbolDataS9D7,    pins, numWords, 9, 6, memLocIndex, memLocToStartValue, pPins); 
                                        InitializeS2dData(TxSymbolDataS9D8,    pins, numWords, 9, 7, memLocIndex, memLocToStartValue, pPins); 
                                        InitializeS2dData(TxSymbolDataS9D9,    pins, numWords, 9, 8, memLocIndex, memLocToStartValue, pPins); 
                                        InitializeS2dData(TxSymbolDataS9D10,   pins, numWords, 9, 9, memLocIndex, memLocToStartValue, pPins); 
                                        if (numSequences > 10) {
                                            InitializeS2dData(TxSymbolDataS10D1,   pins, numWords, 10, 0, memLocIndex, memLocToStartValue, pPins);
                                            InitializeS2dData(TxSymbolDataS10D2,   pins, numWords, 10, 1, memLocIndex, memLocToStartValue, pPins);
                                            InitializeS2dData(TxSymbolDataS10D3,   pins, numWords, 10, 2, memLocIndex, memLocToStartValue, pPins);
                                            InitializeS2dData(TxSymbolDataS10D4,   pins, numWords, 10, 3, memLocIndex, memLocToStartValue, pPins);
                                            InitializeS2dData(TxSymbolDataS10D5,   pins, numWords, 10, 4, memLocIndex, memLocToStartValue, pPins);
                                            InitializeS2dData(TxSymbolDataS10D6,   pins, numWords, 10, 5, memLocIndex, memLocToStartValue, pPins);
                                            InitializeS2dData(TxSymbolDataS10D7,   pins, numWords, 10, 6, memLocIndex, memLocToStartValue, pPins);
                                            InitializeS2dData(TxSymbolDataS10D8,   pins, numWords, 10, 7, memLocIndex, memLocToStartValue, pPins);
                                            InitializeS2dData(TxSymbolDataS10D9,   pins, numWords, 10, 8, memLocIndex, memLocToStartValue, pPins);
                                            InitializeS2dData(TxSymbolDataS10D10,  pins, numWords, 10, 9, memLocIndex, memLocToStartValue, pPins);
                                            if (numSequences > 11) {
                                                InitializeS2dData(TxSymbolDataS11D1,   pins, numWords, 11, 0, memLocIndex, memLocToStartValue, pPins);
                                                InitializeS2dData(TxSymbolDataS11D2,   pins, numWords, 11, 1, memLocIndex, memLocToStartValue, pPins);
                                                InitializeS2dData(TxSymbolDataS11D3,   pins, numWords, 11, 2, memLocIndex, memLocToStartValue, pPins);
                                                InitializeS2dData(TxSymbolDataS11D4,   pins, numWords, 11, 3, memLocIndex, memLocToStartValue, pPins);
                                                InitializeS2dData(TxSymbolDataS11D5,   pins, numWords, 11, 4, memLocIndex, memLocToStartValue, pPins);
                                                InitializeS2dData(TxSymbolDataS11D6,   pins, numWords, 11, 5, memLocIndex, memLocToStartValue, pPins);
                                                InitializeS2dData(TxSymbolDataS11D7,   pins, numWords, 11, 6, memLocIndex, memLocToStartValue, pPins);
                                                InitializeS2dData(TxSymbolDataS11D8,   pins, numWords, 11, 7, memLocIndex, memLocToStartValue, pPins);
                                                InitializeS2dData(TxSymbolDataS11D9,   pins, numWords, 11, 8, memLocIndex, memLocToStartValue, pPins);
                                                InitializeS2dData(TxSymbolDataS11D10,  pins, numWords, 11, 9, memLocIndex, memLocToStartValue, pPins);
                                                if (numSequences > 12) {
                                                    InitializeS2dData(TxSymbolDataS12D1,   pins, numWords, 12, 0, memLocIndex, memLocToStartValue, pPins);
                                                    InitializeS2dData(TxSymbolDataS12D2,   pins, numWords, 12, 1, memLocIndex, memLocToStartValue, pPins);
                                                    InitializeS2dData(TxSymbolDataS12D3,   pins, numWords, 12, 2, memLocIndex, memLocToStartValue, pPins);
                                                    InitializeS2dData(TxSymbolDataS12D4,   pins, numWords, 12, 3, memLocIndex, memLocToStartValue, pPins);
                                                    InitializeS2dData(TxSymbolDataS12D5,   pins, numWords, 12, 4, memLocIndex, memLocToStartValue, pPins);
                                                    InitializeS2dData(TxSymbolDataS12D6,   pins, numWords, 12, 5, memLocIndex, memLocToStartValue, pPins);
                                                    InitializeS2dData(TxSymbolDataS12D7,   pins, numWords, 12, 6, memLocIndex, memLocToStartValue, pPins);
                                                    InitializeS2dData(TxSymbolDataS12D8,   pins, numWords, 12, 7, memLocIndex, memLocToStartValue, pPins);
                                                    InitializeS2dData(TxSymbolDataS12D9,   pins, numWords, 12, 8, memLocIndex, memLocToStartValue, pPins);
                                                    InitializeS2dData(TxSymbolDataS12D10,  pins, numWords, 12, 9, memLocIndex, memLocToStartValue, pPins);
                                                    if (numSequences > 13) {
                                                        InitializeS2dData(TxSymbolDataS13D1,   pins, numWords, 13, 0, memLocIndex, memLocToStartValue, pPins);
                                                        InitializeS2dData(TxSymbolDataS13D2,   pins, numWords, 13, 1, memLocIndex, memLocToStartValue, pPins);
                                                        InitializeS2dData(TxSymbolDataS13D3,   pins, numWords, 13, 2, memLocIndex, memLocToStartValue, pPins);
                                                        InitializeS2dData(TxSymbolDataS13D4,   pins, numWords, 13, 3, memLocIndex, memLocToStartValue, pPins);
                                                        InitializeS2dData(TxSymbolDataS13D5,   pins, numWords, 13, 4, memLocIndex, memLocToStartValue, pPins);
                                                        InitializeS2dData(TxSymbolDataS13D6,   pins, numWords, 13, 5, memLocIndex, memLocToStartValue, pPins);
                                                        InitializeS2dData(TxSymbolDataS13D7,   pins, numWords, 13, 6, memLocIndex, memLocToStartValue, pPins);
                                                        InitializeS2dData(TxSymbolDataS13D8,   pins, numWords, 13, 7, memLocIndex, memLocToStartValue, pPins);
                                                        InitializeS2dData(TxSymbolDataS13D9,   pins, numWords, 13, 8, memLocIndex, memLocToStartValue, pPins);
                                                        InitializeS2dData(TxSymbolDataS13D10,  pins, numWords, 13, 9, memLocIndex, memLocToStartValue, pPins);
                                                        if (numSequences > 14) {
                                                            InitializeS2dData(TxSymbolDataS14D1,   pins, numWords, 14, 0, memLocIndex, memLocToStartValue, pPins);
                                                            InitializeS2dData(TxSymbolDataS14D2,   pins, numWords, 14, 1, memLocIndex, memLocToStartValue, pPins);
                                                            InitializeS2dData(TxSymbolDataS14D3,   pins, numWords, 14, 2, memLocIndex, memLocToStartValue, pPins);
                                                            InitializeS2dData(TxSymbolDataS14D4,   pins, numWords, 14, 3, memLocIndex, memLocToStartValue, pPins);
                                                            InitializeS2dData(TxSymbolDataS14D5,   pins, numWords, 14, 4, memLocIndex, memLocToStartValue, pPins);
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    int dataId =0;
    for (int seqId=1; seqId<=numSequences; seqId++) {
        std::stringstream seqName;
        seqName << "Sequence_" << seqId;
        if (verbose) std::cout << "1) Name=" << seqName.str() << ", DefineSequence()" << std::endl;
        
        SERDES.DefineSequence(seqName.str().c_str(), txpins, SERDES_DISPARITY_NONE, 32); 
        for (int dsId=1; dsId<=numDataSets; dsId++) {
            std::stringstream dsName;
            dsName << seqName.str() << "_DS_" << dsId;
            dataId++;
            if (verbose) std::cout << "2) Name=" << seqName.str() << ", DefineDataset() " << dsName.str() << ", num words = " << numWords << std::endl;
            bool addDataSet = true;

            switch (dataId) {
            case 1:   SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS0D1,  TxSymbolInstr);  break;
            case 2:   SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS0D2,  TxSymbolInstr);  break;
            case 3:   SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS0D3,  TxSymbolInstr);  break;
            case 4:   SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS0D4,  TxSymbolInstr);  break;
            case 5:   SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS0D5,  TxSymbolInstr);  break;
            case 6:   SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS0D6,  TxSymbolInstr);  break;
            case 7:   SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS0D7,  TxSymbolInstr);  break;
            case 8:   SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS0D8,  TxSymbolInstr);  break;
            case 9:   SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS0D9,  TxSymbolInstr);  break;
            case 10:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS0D10,  TxSymbolInstr); break;
            case 11:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS1D1,  TxSymbolInstr);  break;
            case 12:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS1D2,  TxSymbolInstr);  break;
            case 13:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS1D3,  TxSymbolInstr);  break;
            case 14:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS1D4,  TxSymbolInstr);  break;
            case 15:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS1D5,  TxSymbolInstr);  break;
            case 16:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS1D6,  TxSymbolInstr);  break;
            case 17:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS1D7,  TxSymbolInstr);  break;
            case 18:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS1D8,  TxSymbolInstr);  break;
            case 19:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS1D9,  TxSymbolInstr);  break;
            case 20:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS1D10,  TxSymbolInstr);  break;
            case 21:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS2D1,  TxSymbolInstr);  break;
            case 22:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS2D2,  TxSymbolInstr);  break;
            case 23:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS2D3,  TxSymbolInstr);  break;
            case 24:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS2D4,  TxSymbolInstr);  break;
            case 25:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS2D5,  TxSymbolInstr);  break;
            case 26:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS2D6,  TxSymbolInstr);  break;
            case 27:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS2D7,  TxSymbolInstr);  break;
            case 28:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS2D8,  TxSymbolInstr);  break;
            case 29:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS2D9,  TxSymbolInstr);  break;
            case 30:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS2D10,  TxSymbolInstr);  break;
            case 31:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS3D1,  TxSymbolInstr);  break;
            case 32:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS3D2,  TxSymbolInstr);  break;
            case 33:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS3D3,  TxSymbolInstr);  break;
            case 34:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS3D4,  TxSymbolInstr);  break;
            case 35:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS3D5,  TxSymbolInstr);  break;
            case 36:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS3D6,  TxSymbolInstr);  break;
            case 37:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS3D7,  TxSymbolInstr);  break;
            case 38:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS3D8,  TxSymbolInstr);  break;
            case 39:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS3D9,  TxSymbolInstr);  break;
            case 40:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS3D10,  TxSymbolInstr);  break;
            case 41:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS4D1,  TxSymbolInstr);  break;
            case 42:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS4D2,  TxSymbolInstr);  break;
            case 43:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS4D3,  TxSymbolInstr);  break;
            case 44:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS4D4,  TxSymbolInstr);  break;
            case 45:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS4D5,  TxSymbolInstr);  break;
            case 46:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS4D6,  TxSymbolInstr);  break;
            case 47:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS4D7,  TxSymbolInstr);  break;
            case 48:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS4D8,  TxSymbolInstr);  break;
            case 49:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS4D9,  TxSymbolInstr);  break;
            case 50:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS4D10,  TxSymbolInstr);  break;
            case 51:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS5D1,  TxSymbolInstr);  break;
            case 52:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS5D2,  TxSymbolInstr);  break;
            case 53:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS5D3,  TxSymbolInstr);  break;
            case 54:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS5D4,  TxSymbolInstr);  break;
            case 55:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS5D5,  TxSymbolInstr);  break;
            case 56:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS5D6,  TxSymbolInstr);  break;
            case 57:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS5D7,  TxSymbolInstr);  break;
            case 58:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS5D8,  TxSymbolInstr);  break;
            case 59:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS5D9,  TxSymbolInstr);  break;
            case 60:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS5D10,  TxSymbolInstr);  break;
            case 61:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS6D1,  TxSymbolInstr);  break;
            case 62:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS6D2,  TxSymbolInstr);  break;
            case 63:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS6D3,  TxSymbolInstr);  break;
            case 64:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS6D4,  TxSymbolInstr);  break;
            case 65:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS6D5,  TxSymbolInstr);  break;
            case 66:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS6D6,  TxSymbolInstr);  break;
            case 67:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS6D7,  TxSymbolInstr);  break;
            case 68:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS6D8,  TxSymbolInstr);  break;
            case 69:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS6D9,  TxSymbolInstr);  break;
            case 70:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS6D10,  TxSymbolInstr);  break;
            case 71:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS7D1,  TxSymbolInstr);  break;
            case 72:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS7D2,  TxSymbolInstr);  break;
            case 73:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS7D3,  TxSymbolInstr);  break;
            case 74:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS7D4,  TxSymbolInstr);  break;
            case 75:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS7D5,  TxSymbolInstr);  break;
            case 76:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS7D6,  TxSymbolInstr);  break;
            case 77:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS7D7,  TxSymbolInstr);  break;
            case 78:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS7D8,  TxSymbolInstr);  break;
            case 79:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS7D9,  TxSymbolInstr);  break;
            case 80:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS7D10,  TxSymbolInstr);  break;
            case 81:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS8D1,  TxSymbolInstr);  break;
            case 82:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS8D2,  TxSymbolInstr);  break;
            case 83:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS8D3,  TxSymbolInstr);  break;
            case 84:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS8D4,  TxSymbolInstr);  break;
            case 85:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS8D5,  TxSymbolInstr);  break;
            case 86:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS8D6,  TxSymbolInstr);  break;
            case 87:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS8D7,  TxSymbolInstr);  break;
            case 88:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS8D8,  TxSymbolInstr);  break;
            case 89:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS8D9,  TxSymbolInstr);  break;
            case 90:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS8D10,  TxSymbolInstr);  break;
            case 91:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS9D1,  TxSymbolInstr);  break;
            case 92:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS9D2,  TxSymbolInstr);  break;
            case 93:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS9D3,  TxSymbolInstr);  break;
            case 94:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS9D4,  TxSymbolInstr);  break;
            case 95:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS9D5,  TxSymbolInstr);  break;
            case 96:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS9D6,  TxSymbolInstr);  break;
            case 97:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS9D7,  TxSymbolInstr);  break;
            case 98:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS9D8,  TxSymbolInstr);  break;
            case 99:  SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS9D9,  TxSymbolInstr);  break;
            case 100: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS9D10,  TxSymbolInstr);  break;
            case 101: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS10D1, TxSymbolInstr);  break;
            case 102: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS10D2, TxSymbolInstr);  break;
            case 103: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS10D3, TxSymbolInstr);  break;
            case 104: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS10D4, TxSymbolInstr);  break;
            case 105: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS10D5, TxSymbolInstr);  break;
            case 106: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS10D6, TxSymbolInstr);  break;
            case 107: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS10D7, TxSymbolInstr);  break;
            case 108: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS10D8, TxSymbolInstr);  break;
            case 109: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS10D9, TxSymbolInstr);  break;
            case 110: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS10D10, TxSymbolInstr);  break;
            case 111: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS11D1, TxSymbolInstr);  break;
            case 112: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS11D2, TxSymbolInstr);  break;
            case 113: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS11D3, TxSymbolInstr);  break;
            case 114: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS11D4, TxSymbolInstr);  break;
            case 115: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS11D5, TxSymbolInstr);  break;
            case 116: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS11D6, TxSymbolInstr);  break;
            case 117: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS11D7, TxSymbolInstr);  break;
            case 118: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS11D8, TxSymbolInstr);  break;
            case 119: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS11D9, TxSymbolInstr);  break;
            case 120: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS11D10, TxSymbolInstr);  break;
            case 121: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS12D1, TxSymbolInstr);  break;
            case 122: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS12D2, TxSymbolInstr);  break;
            case 123: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS12D3, TxSymbolInstr);  break;
            case 124: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS12D4, TxSymbolInstr);  break;
            case 125: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS12D5, TxSymbolInstr);  break;
            case 126: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS12D6, TxSymbolInstr);  break;
            case 127: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS12D7, TxSymbolInstr);  break;
            case 128: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS12D8, TxSymbolInstr);  break;
            case 129: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS12D9, TxSymbolInstr);  break;
            case 130: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS12D10, TxSymbolInstr);  break;
            case 131: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS13D1, TxSymbolInstr);  break;
            case 132: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS13D2, TxSymbolInstr);  break;
            case 133: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS13D3, TxSymbolInstr);  break;
            case 134: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS13D4, TxSymbolInstr);  break;
            case 135: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS13D5, TxSymbolInstr);  break;
            case 136: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS13D6, TxSymbolInstr);  break;
            case 137: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS13D7, TxSymbolInstr);  break;
            case 138: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS13D8, TxSymbolInstr);  break;
            case 139: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS13D9, TxSymbolInstr);  break;
            case 140: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS13D10, TxSymbolInstr);  break;
            case 141: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS14D1, TxSymbolInstr);  break;
            case 142: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS14D2, TxSymbolInstr);  break;
            case 143: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS14D3, TxSymbolInstr);  break;
            case 144: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS14D4, TxSymbolInstr);  break;
            case 145: SERDES.DefineDataset(dsName.str().c_str(), txpins, TxStruct, TxSymbolDataS14D5, TxSymbolInstr);  break;

            default: 
                addDataSet = false;
                break;
            }

            
            
            if (addDataSet) {
                if (verbose) std::cout << "3) Name=" << seqName.str() << ", AddDataset() " << dsName.str() << std::endl;
                SERDES.AddDataset(seqName.str().c_str(), dsName.str().c_str()); 
            }
        }
        if (verbose) std::cout << "4) Name=" << seqName.str() << ", EndSequence()" << std::endl;
        TIME.StartTimer(); 
        SERDES.EndSequence(seqName.str().c_str());
        FloatS EndSeqTime = TIME.StopTimer();
        
        if (verbose) std::cout << "5) Name=" << seqName.str() << ", Select()" << std::endl;
        SERDES.Select(seqName.str().c_str());

        if (verbose) std::cout << "6) Prepare()=" << std::endl;
        TIME.StartTimer(); 
        SERDES.Prepare();
        FloatS PrepareTime = TIME.StopTimer();
        
        SERDES.DeleteAllSequences();

    }
    //    if (verbose) std::cout << "6) Prepare()=" << std::endl;
    //    TIME.StartTimer(); 
    //    SERDES.Prepare();
    //    FloatS PrepareTime = TIME.StopTimer();


    if (RunTime.BreakpointActive("AfterSetup"))
        RunTime.Breakpoint("AfterSetup", StringS("S2D After Prepare\n"));

    VerifyPatData(numWords, memLocToStartValue, txpins);


    SERDES.DeleteAllSequences();
    SERDES.DeleteAllWaveforms();

}







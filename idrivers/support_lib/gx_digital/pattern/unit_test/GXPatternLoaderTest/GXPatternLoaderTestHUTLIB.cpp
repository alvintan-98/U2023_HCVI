////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Jennifer Luo
// Module:      GXPatternLoaderTestHUTLIB.cpp
//
// Description:
//  Hardware unit test for testing GX pattern loader operation.
//
////////////////////////////////////////////////////////////////////////////////

//#include <unit_test/LtxSutMacros.h>
#include <TIPattern.hxx>

#include <Unison.h>
#include <testerbus/manager/TesterBusIf.h>
#include <testerbus/manager/InstrumentTable.h>
#include <instrument_generic/generic/Instrument.h>


#include "PHX_GX1.h"
#include "GX_Opcode.h"

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>

#endif

#include <UTL_ModelInterface.h>
#include <UnisonDriver.h>
#include "UTL_CosmosExceptions.h"

#include <unit_test/LtxUtso.h>

#include <UTLErrorHandlerSA.hxx>
#include "GX_PatternLV.h"
#include "GX_WFCompiler.h"
#include "GX_BurstLoader.h"

#include "gx_digital.h"
#include "GX1Globals.h"
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"

using namespace std;
using namespace LTXC;
using namespace LTXC::PHX_GX1::SEG1::STG;
using namespace Cosmos;

const char *SetupNames[] = {
	"DIGSetup1"
};

const char PatMemDumperPath[] = "../../../../../../../digital/type_gx_digital/inhouse/";
bool hasScan = false;
const unsigned int MaxPatternPerSetup = 6;
struct PatternLoadInfoStruct {
    char PatName[256];
    unsigned int ParStartAddr;
    unsigned int ParNumLoadAddr;
    unsigned int ScanStartAddr;
    unsigned int ScanNumLoadAddr;
} PatternLoaderPatternInfo[MaxPatternPerSetup] = {
      { "DIGFormats",              0,      40,   0,    0 },
      { "DIGPat1",                40,       1,   0,    0 },
      { "DIGPat128",              48,     128,   0,    0 },
      { "DIGPat8kminus1",        176,    8191,   0,    0 },
      { "DIGPat10k",            8368,   10240,   0,    0 },
      { "MSDIAllFormatJSRI",    18608,     40,   0,    0 }
};

// *****************************************************************************

static unsigned int hut_debug_code = 0;
// Set the environment variable HUT_DEBUG before executing the test. (e.g., $ setenv HUT_DEBUG 0x1; GXPatternLoaderTestLIB.ut)

// ---------------------------------------------------------------------------

static unsigned int htoi(const char* s)
{
	unsigned int code;
	std::istringstream(s) >> std::hex >> code;
	return (code);
}

// ---------------------------------------------------------------------------

// This should be the 1st TEST to ensure these variables gets set correctly
TEST (SetGlobalDebugEnvironment)
{
	const char *HUT_DEBUG_STRING = getenv("HUT_DEBUG");
	if (HUT_DEBUG_STRING != NULL) {
		hut_debug_code = htoi(HUT_DEBUG_STRING);
		std::cout << "HUT_DEBUG (input string) : " << HUT_DEBUG_STRING << " - hut_debug_code : " << hut_debug_code << " (0x" << std::hex << hut_debug_code << std::dec << ")" << std::endl;
	} // if (HUT_DEBUG_STRING != NULL)
} // TEST (SetGlobalDebugEnvironment)

//----------------------------------------------------------------------------
bool IsDebug() {
	static bool debug = !!::getenv("DIGITAL_DEBUG");
	return debug;
}

bool SetupEntryObject(const char *Name)
{
	BaseSymbol *symb = TR_FindSymbol(Name);
	bool ret = false;
	if ( symb != NULL ) {
		switch( symb->GetType() ) {
			case EV_PAT_SETUP: {
					EVO_PatSetup *setup = (EVO_PatSetup *)symb;
					boolean stat = symb->Execute();

					// TODO .. temp code until we decide who will SetActivePins
					PatternSetup setup1 = RunTime.GetActivePatternSetup();
					setup1.SetActivePins("AllPins");

					setup->LoadTiming();
					ev_RunTime.RegisterPatSetup(setup);
					ret = true;

					if ( IsDebug() ) {
						std::cout << "SetupEntryObject " << Name << " type = EV_PAT_SETUP ret = " << ret << std::endl;
					}
				}
				break;
			case EV_MASK:
				((EVO_Mask *)symb)->Setup();
				ret = true;
				if ( IsDebug() ) {
					std::cout << "SetupEntryObject " << Name << " type = EV_MASK ret = " << ret << std::endl;
				}
				break;
			case EV_LEVELS:
				symb->Execute();
				ret = true;
				if ( IsDebug() ) {
					std::cout << "SetupEntryObject " << Name << " type = EV_LEVELS ret = " << ret << std::endl;
				}
				break;
			case EV_NEW_FLOW:
				((EVO_Flow *)symb)->ExecPrep();
				ret = true;
				if ( IsDebug() ) {
					std::cout << "SetupEntryObject " << Name << " type = EV_FLOW ret = " << ret << std::endl;
				}
				break;
			case EV_FLOWNODE:
				ev_RunTime.RegisterFlowNode((EVO_FlowNode *)symb);
				((EVO_FlowNode *)symb)->ExecSpec();
				ret = true;
				if ( IsDebug() ) {
					std::cout << "SetupEntryObject " << Name << " type = EV_FLOWNODE ret = " << ret << std::endl;
				}
				break;
			default:
				break;
		}
	}
	if ( ret == false )
		cout << "Failed to exec object " << Name << endl;
	return ret;
}

static utl_HWAttr &getDigitalFilter()
{
    return GX::GXDigitalSupport::GetGXHWAttrFilter();
}


const char* OpcodeName[] = {
        "INC",
        "RPTI",
        "RPT",
        "",
        "",
        "HALT",
        "HALT_FAIL",
        "SET_FLAG",
        "CLR_FLAG",
        "TRIGGER",
        "GOTO",
        "GOTO_KA",
        "LOOPHEAD",
        "LOOPEND",
        "",
        "",
        "",
        "JSR",
        "JSRI",
        "JSRM",
        "RET",
        "LSXPP",
        "EVAL"
};


const char* CondName[] = {
        "",
        "CPU",
        "GlobalSF",
        "UsrFlag1",
        "UsrFlag2",
        "UsrFlag3",
        "MSPGBSY",
        "EVALFlag"
};

const char* RspgName[] = {
        "",
        "NEXT",
        "LOOP EX"
};

const char* DspgName[] = {
        "",
        "NEXT",
        "LOOP EX"
};

const char* FcName[] = {
        "",
        "RESET",
        "CNT OFF",
        "CNT ON"
};

char * instName(unsigned int code) {
    try {
        return (char *)OpcodeName[code];
    } catch (...) {
        return (char *)"Invalid";
    }
}

char * condName(unsigned int code) {
    try {
        return (char *)CondName[code];
    } catch (...) {
        return (char *)"Invalid";
    }
}

char * rspgName(unsigned int code) {
    try {
        return (char *)RspgName[code];
    } catch (...) {
        return (char *)"Invalid";
    }
}

char * dspgName(unsigned int code) {
    try {
        return (char *)DspgName[code];
    } catch (...) {
        return (char *)"Invalid";
    }
}

char * fcName(unsigned int code) {
    try {
        return (char *)FcName[code];
    } catch (...) {
        return (char *)"Invalid";
    }
}

const char* BoolName[] = {
        "False",
        "True"
};

char * boolName(unsigned int code) {
    try {
        return (char *)BoolName[code];
    } catch (...) {
        return (char *)"Invalid";
    }
}

const char* DcName[] = {
        "",
        "CAP",
        "CAP ON",
        "CAP OFF"
};

char * dcName(unsigned int code) {
    try {
        return (char *)DcName[code];
    } catch (...) {
        return (char *)"Invalid";
    }
}

const char* HcName[] = {
        "",
        "LOG",
        "LOG ON",
        "LOG OFF"
};

char * hcName(unsigned int code) {
    try {
        return (char *)HcName[code];
    } catch (...) {
        return (char *)"Invalid";
    }
}

void DumpPatternMemory(FILE *fp, unsigned int slotNum, unsigned int segNum, unsigned int startVec, unsigned int numVec, std::vector<unsigned int > chansToDump)
{
    unsigned int chanPerSeg = 64;
    unsigned int chunkWordSize = 64;
    unsigned int chanPerWrd = 4;
    unsigned int vecsPerChunk = 8;

    Core::Register &reg = Core::TesterBusIf().getThreadInfo().getHWContext().getRegister();

    LTXC::Core::Instrument *instr(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotNum));
    if ( instr ) {
        LTXC::Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segNum));
        reg.setRegisterBus(regBus);

        unsigned int numChunks = int((numVec + vecsPerChunk - 1) / vecsPerChunk);
        unsigned int startChunkVector = int(startVec/vecsPerChunk) * vecsPerChunk;
        if ( startVec != startChunkVector )    // Since not starting at modulo vecsPerChunk, need to add another chunk
            numChunks = numChunks + 1;
        unsigned int loadAddr = (startChunkVector / vecsPerChunk) * chunkWordSize;
        reg.write(VMEM_DAT_P, loadAddr & VMEM_DAT_P_ADR);
        unsigned int vecNum = loadAddr >> 3;    // User VectorLoadAddress=UserVectorNumber*8, hence UserVectorNumber=VectorLoadAddress/8
        //std::cout << "numChunks=" << numChunks << ", startChunkVector=" << startChunkVector << ", loadAddr=" << loadAddr << std::endl;

        fprintf(fp, "\n");
        fprintf(fp, "                     111111 11112222 22222233 33333333 44444444 44555555 55556666\n");
        fprintf(fp, "  Vector  01234567 89012345 67890123 45678901 23456789 01234567 89012345 67890123     Opcode Operand Condition   PS   TS     RSPG     DSPG FailCntA FailCntB Scope   TSU FreqT  DataCap  HistCap\n");
        fprintf(fp, "------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n");

        std::vector<unsigned int > buffer;
        for ( unsigned int chunk = 0; chunk < numChunks; chunk++ ) {
            // Step 1: read chunkWordSize (64) word chunk of pattern memory
            buffer.clear();
            for ( unsigned int i = 0; i < chunkWordSize; i++  ) {
                unsigned int data = reg.read(VMEM_DAT);
                buffer.push_back(data);
            }

            unsigned int startIdx = 0;
            unsigned int stopIdx  = vecsPerChunk;

            // Step 2: Create/Dump 8 vectors for current chunk of pattern memory
            unsigned int vecIdx = startIdx;
            while ( vecIdx < stopIdx ) { // Loops though vecIdx = 0 to 7
                // Step 2.1: Extract vector data
                std::string vecStr;
                unsigned int bufIdx = 0;
                unsigned int chan = 0;
                while ( chan < chanPerSeg ) { // Loops through chan = 0 to 63
                    unsigned int VecDataA = 0;
                    unsigned int VecDataB = 0;
                    unsigned int VecDataC = 0;

                    if ( (chunk * numChunks + vecIdx) < numVec ) {
                        for ( unsigned int j = 0; j < chansToDump.size(); j++ ) {
                            unsigned int segFirstChanNum = (segNum - 1) * chanPerSeg;
                            unsigned int segLastChanNum = segNum * chanPerSeg - 1;
                            if ( (chansToDump[j] >= segFirstChanNum) && (chansToDump[j] <= segLastChanNum) ) {
                                unsigned int segChanNum = chansToDump[j]-segFirstChanNum;
                                if ( (segChanNum/chanPerWrd)*chanPerWrd == chan ) {
                                    unsigned int chanOffset = (chan == 0) ? segChanNum : (segChanNum % chan);
                                    unsigned int mask = 0xFF << (8*chanOffset);
                                    VecDataA += (buffer[bufIdx] & mask);
                                    VecDataB += (buffer[bufIdx+16] & mask);
                                    VecDataC += (buffer[bufIdx+32] & mask);
                                }
                            }
                        }
                    }

                    for ( unsigned int chan1 = 0; chan1 < chanPerWrd; chan1++ ) { // Loops though chan1 = 0 to 3
                        unsigned int vecBit = ((VecDataA & (1 << vecIdx)) + (2 * (VecDataB & (1 << vecIdx))) + (4 * (VecDataC & (1 << vecIdx)))) >> vecIdx;

                        std::stringstream ssVecBit;
                        ssVecBit << vecBit;
                        vecStr += ssVecBit.str();
                        VecDataA = VecDataA >> vecsPerChunk;
                        VecDataB = VecDataB >> vecsPerChunk;
                        VecDataC = VecDataC >> vecsPerChunk;
                    }
                    bufIdx += 1;
                    chan += chanPerWrd;
                    if ( (chan % 8) == 0 )
                        vecStr += " ";
                }

                // Step 2.2: Extract instruction/opcode
                unsigned int instIdx = (unsigned int)(vecIdx*2 + 48);
                unsigned int opc_0_31 = buffer[instIdx] & 0xffffffff;
                unsigned int opc_32_63 = buffer[instIdx + 1] & 0xffffffff;
                unsigned int ts   = (opc_0_31 >>  0) & 0xff;             // All, Short
                unsigned int ps   = (opc_0_31 >>  8) & 0xff;             // All, Short
                unsigned int dspg = (opc_0_31 >> 16) & 0x3;              // All
                unsigned int rspg = (opc_0_31 >> 18) & 0x3;              // All
                unsigned int fca  = (opc_0_31 >> 22) & 0x3;              // All
                unsigned int fcb  = (opc_0_31 >> 24) & 0x3;              // All
                unsigned int st   = (opc_0_31 >> 26) & 0x1;              // All
                unsigned int tsua = (opc_0_31 >> 27) & 0x1;              // All
                unsigned int fmt  = (opc_0_31 >> 28) & 0x1;              // All
                unsigned int operand = (opc_32_63 >>  0) & 0xfffff;      // All, Short
                unsigned int opcode  = (opc_32_63 >> 20) & 0x1f;         // All, Short
                unsigned int cond    = (opc_32_63 >> 25) & 0x7;          // All, Short
                unsigned int dc      = (opc_32_63 >> 28) & 0x3;          // All
                unsigned int hc      = (opc_32_63 >> 30) & 0x3;          // All
                if ( (chunk * numChunks + vecIdx) >= numVec ) {
                    opc_0_31 = 0;
                    opc_32_63 = 0;
                    ts   = 0;
                    ps   = 0;
                    dspg = 0;
                    rspg = 0;
                    fca  = 0;
                    fcb  = 0;
                    st   = 0;
                    tsua = 0;
                    fmt  = 0;
                    operand = 0;
                    opcode  = 0;
                    cond    = 0;
                    dc      = 0;
                    hc      = 0;
                }
                std::string instStr(OpcodeName[opcode]);

                // print line of output
                fprintf(fp, "%8d: %s %9s %7d %9s %4d %4d %8s %8s %8s %8s %5s %5s %5s %8s %8s\n",
                        vecNum,
                        vecStr.c_str(),
                        instStr.c_str(),
                        operand,
                        condName(cond),
                        ps,
                        ts,
                        rspgName(rspg),
                        dspgName(dspg),
                        fcName(fca),
                        fcName(fcb),
                        boolName(st),
                        boolName(tsua),
                        boolName(fmt),
                        dcName(dc),
                        hcName(hc));
                vecIdx = vecIdx + 1;
                vecNum = vecNum + 1;
            }
            fprintf(fp, "\n");
        }
        fprintf(fp, "\n");
    }
}

/*void DumpPatternMemory(FILE *fp, unsigned int slotNum, unsigned int segNum, unsigned int startVec, unsigned int numVec)
{
    unsigned int chanPerSeg = 64;
    unsigned int chunkWordSize = 64;
    unsigned int chanPerWrd = 4;
    unsigned int vecsPerChunk = 8;

    Core::Register &reg = Core::TesterBusIf().getThreadInfo().getHWContext().getRegister();

    LTXC::Core::Instrument *instr(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotNum));
    if ( instr ) {
        LTXC::Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segNum));
        reg.setRegisterBus(regBus);

        unsigned int numChunks = int((numVec + vecsPerChunk - 1) / vecsPerChunk);
        unsigned int startChunkVector = int(startVec/vecsPerChunk) * vecsPerChunk;
        if ( startVec != startChunkVector )    // Since not starting at modulo vecsPerChunk, need to add another chunk
            numChunks = numChunks + 1;
        unsigned int loadAddr = (startChunkVector / vecsPerChunk) * chunkWordSize;
        reg.write(VMEM_DAT_P, loadAddr & VMEM_DAT_P_ADR);
        unsigned int vecNum = loadAddr >> 3;    // User VectorLoadAddress=UserVectorNumber*8, hence UserVectorNumber=VectorLoadAddress/8
        //std::cout << "numChunks=" << numChunks << ", startChunkVector=" << startChunkVector << ", loadAddr=" << loadAddr << std::endl;

        fprintf(fp, "\n");
        fprintf(fp, "                     111111 11112222 22222233 33333333 44444444 44555555 55556666\n");
        fprintf(fp, "  Vector  01234567 89012345 67890123 45678901 23456789 01234567 89012345 67890123    Opcode Operand Condition   PS   TS     RSPG     DSPG FailCntA FailCntB Scope   TSU FreqT  DataCap  HistCap\n");
        fprintf(fp, "-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n");

        std::vector<unsigned int > buffer;
        for ( unsigned int chunk = 0; chunk < numChunks; chunk++ ) {
            // Step 1: read chunkWordSize (64) word chunk of pattern memory
            buffer.clear();
            for ( unsigned int i = 0; i < chunkWordSize; i++  ) {
                unsigned int data = reg.read(VMEM_DAT);
                buffer.push_back(data);
            }

            unsigned int startIdx = 0;
            unsigned int stopIdx  = vecsPerChunk;

            // Step 2: Create/Dump 8 vectors for current chunk of pattern memory
            unsigned int vecIdx = startIdx;
            while ( vecIdx < stopIdx ) { // Loops though vecIdx = 0 to 7
                // Step 2.1: Extract vector data
                std::string vecStr;
                unsigned int bufIdx = 0;
                unsigned int chan = 0;
                while ( chan < chanPerSeg ) { // Loops though chan = 0 to 63
                    unsigned int VecDataA = buffer[bufIdx];
                    unsigned int VecDataB = buffer[bufIdx+16];
                    unsigned int VecDataC = buffer[bufIdx+32];
                    // std::cout << "chan: " << chan << ", A: " << VecDataA << ", B: " << VecDataB << ", C: " << VecDataC << std::endl;
                    for ( unsigned int chan1 = 0; chan1 < chanPerWrd; chan1++ ) { // Loops though chan1 = 0 to 3
                        unsigned int vecBit = ((VecDataA & (1 << vecIdx)) + (2 * (VecDataB & (1 << vecIdx))) + (4 * (VecDataC & (1 << vecIdx)))) >> vecIdx;

                        std::stringstream ssVecBit;
                        ssVecBit << vecBit;
                        vecStr += ssVecBit.str();
                        VecDataA = VecDataA >> vecsPerChunk;
                        VecDataB = VecDataB >> vecsPerChunk;
                        VecDataC = VecDataC >> vecsPerChunk;
                    }
                    bufIdx += 1;
                    chan += chanPerWrd;
                    if ( (chan % 8) == 0 )
                        vecStr += " ";
                }

                // Step 2.2: Extract instruction/opcode
                unsigned int instIdx = (unsigned int)(vecIdx*2 + 48);
                unsigned int opc_0_31 = buffer[instIdx] & 0xffffff;
                unsigned int opc_32_63 = buffer[instIdx + 1] & 0xffffff;
                unsigned int ts   = (opc_0_31 >>  0) & 0xff;             // All, Short
                unsigned int ps   = (opc_0_31 >>  8) & 0xff;             // All, Short
                unsigned int dspg = (opc_0_31 >> 16) & 0x3;              // All
                unsigned int rspg = (opc_0_31 >> 18) & 0x3;              // All
                unsigned int fca  = (opc_0_31 >> 22) & 0x3;              // All
                unsigned int fcb  = (opc_0_31 >> 24) & 0x3;              // All
                unsigned int st   = (opc_0_31 >> 26) & 0x1;              // All
                unsigned int tsua = (opc_0_31 >> 27) & 0x1;              // All
                unsigned int fmt  = (opc_0_31 >> 28) & 0x1;              // All
                unsigned int operand = (opc_32_63 >>  0) & 0xfffff;      // All, Short
                unsigned int opcode  = (opc_32_63 >> 20) & 0x1f;         // All, Short
                unsigned int cond    = (opc_32_63 >> 25) & 0x7;          // All, Short
                unsigned int dc      = (opc_32_63 >> 28) & 0x3;          // All
                unsigned int hc      = (opc_32_63 >> 30) & 0x3;          // All
                std::string instStr(OpcodeName[opcode]);

                // print line of output
                fprintf(fp, "%8d: %s %8s %7d %9s %4d %4d %8s %8s %8s %8s %5s %5s %5s %8s %8s\n",
                        vecNum,
                        vecStr.c_str(),
                        instStr.c_str(),
                        operand,
                        condName(cond),
                        ps,
                        ts,
                        rspgName(rspg),
                        dspgName(dspg),
                        fcName(fca),
                        fcName(fcb),
                        boolName(st),
                        boolName(tsua),
                        boolName(fmt),
                        dcName(dc),
                        hcName(hc));
                vecIdx = vecIdx + 1;
                vecNum = vecNum + 1;
            }
            fprintf(fp, "\n");
        }
        fprintf(fp, "\n");
    }
}*/
void DumpDspMemory(FILE *fp, unsigned int slotNum, unsigned int segNum, unsigned int startVec, unsigned int numVec)
{
    unsigned int chanPerSeg = 64;
    unsigned int chunkWordSize = 64;
    unsigned int chanPerWrd = 4;
    unsigned int vecsPerChunk = 8;

    Core::Register &reg = Core::TesterBusIf().getThreadInfo().getHWContext().getRegister();

    LTXC::Core::Instrument *instr(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotNum));
    if ( instr ) {
        LTXC::Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segNum));
        reg.setRegisterBus(regBus);

        unsigned int numChunks = int((numVec + vecsPerChunk - 1) / vecsPerChunk);
        unsigned int startChunkVector = int(startVec/vecsPerChunk) * vecsPerChunk;
        if ( startVec != startChunkVector )    // Since not starting at modulo vecsPerChunk, need to add another chunk
            numChunks = numChunks + 1;
        unsigned int loadAddr = (startChunkVector / vecsPerChunk) * chunkWordSize;
        reg.write(VMEM_DAT_P, loadAddr & VMEM_DAT_P_ADR);
        unsigned int vecNum = loadAddr >> 3;    // User VectorLoadAddress=UserVectorNumber*8, hence UserVectorNumber=VectorLoadAddress/8

        fprintf(fp, "\n");
        fprintf(fp, "--- numChunks = %d, startChunkVector = %d, loadAddr = %d, ---\n\n", numChunks, startChunkVector, loadAddr);

        unsigned int *vmemData = (unsigned int *)malloc(numChunks * 64 * sizeof(unsigned int));
        if ( vmemData == NULL )
            return;
        ArrayOfInt dmaBuffer((int *)vmemData, numChunks * 64, false);
        reg.dmaRead(VMEM_DAT, dmaBuffer);
        for ( unsigned int chunk = 0; chunk < numChunks; chunk++ ) {
            fprintf(fp, "dumping chunk %d\n", chunk);

             std::vector<unsigned int > buffer;

            for ( unsigned int i = 0; i < 64; i++  )
                buffer.push_back(vmemData[chunk*64+i]);

            for ( unsigned int i = 0; i < 8; i++  ) {
                for ( unsigned int j = 0; j < 8; j++  )
                    fprintf(fp, "0x%08x  ", buffer[i*8+j] & 0xFFFFFFFF);
                fprintf(fp, "\n");
            }
        }
        fprintf(fp, "\n");

        free(vmemData);
    }
}
void GetPatternMemoryInfo(std::string patName, unsigned int slot, unsigned int slotIndex, unsigned int parStartAddr, unsigned int parNumVecs, unsigned int scanStartAddr, unsigned int scanNumVecs, std::string &parSeg1diffCmd, std::string &parSeg2diffCmd, std::string &scanSeg1diffCmd, std::string &scanSeg2diffCmd, std::vector<unsigned int > chansToDump, bool hasScan)
{
    std::string str;
    str += parStartAddr;
    str += " -num=";
    str += parNumVecs;
    std::string seg1DumpStr(" -seg=1 -start=");
    seg1DumpStr += str;
    std::string seg2DumpStr(" -seg=2 -start=");
    seg2DumpStr += str;
    std::string seg3DumpStr(" -seg=3 -start=");
    seg3DumpStr += str;

    std::string seg1DumpName(patName);
    std::stringstream ss;
    ss << "StartAddr";
    ss << parStartAddr;
    ss << "LoadAddr";
    ss << parNumVecs;

    seg1DumpName += "_PatMemFirstSlot";
    seg1DumpName += "Seg1";
    seg1DumpName += ss.str();
    seg1DumpName += ".dump";

    std::string seg2DumpName(patName);
    seg2DumpName += "_PatMemFirstSlot";
    seg2DumpName += "Seg2";
    seg2DumpName += ss.str();
    seg2DumpName += ".dump";

#if 0
    std::vector <unsigned int >::iterator pos;
    for ( pos = chansToDump.begin(); pos != chansToDump.end(); pos++ ) {
        std::cout << "chansToDump : " << std::dec << *pos << std::endl;
    }
#endif

    std::cout << "Read pattern memory for " << patName << " slot " << slot << " segment 1" << std::endl;
    FILE *fp = fopen(seg1DumpName.c_str(), "w");
    if ( fp != NULL ) {
        DumpPatternMemory(fp, slot, 1, parStartAddr, parNumVecs, chansToDump);
        fclose(fp);
    }

    std::cout << "Read pattern memory for " << patName << " slot " << slot << " segment 2" << std::endl;
    fp = fopen(seg2DumpName.c_str(), "w");
    if ( fp != NULL ) {
        DumpPatternMemory(fp, slot, 2, parStartAddr, parNumVecs, chansToDump);
        fclose(fp);
    }

    // compare the pattern memory for first segment
    parSeg1diffCmd.clear();
    parSeg1diffCmd += "diff -q ";
    std::string seg1GoldName(patName);
    seg1GoldName += "_PatMem";

    std::string slotName;
    switch ( slotIndex ) {
    case 0:
        slotName = "First";
        break;
    case 1:
        slotName = "Second";
        break;
    case 2:
        slotName = "Third";
        break;
    }
    seg1GoldName += slotName;
    seg1GoldName += "SlotSeg1";

    seg1GoldName += ss.str();
    seg1GoldName += ".dump";

    parSeg1diffCmd += seg1DumpName;
    parSeg1diffCmd += " ";
    parSeg1diffCmd += seg1GoldName;
    parSeg1diffCmd += ".gold";

    // compare the pattern memory for second segment
    parSeg2diffCmd.clear();
    parSeg2diffCmd += "diff -q ";
    std::string seg2GoldName(patName);
    seg2GoldName += "_PatMem";
    seg2GoldName += slotName;
    seg2GoldName += "SlotSeg2";
    seg2GoldName += ss.str();
    seg2GoldName += ".dump";

    parSeg2diffCmd += seg2DumpName;
    parSeg2diffCmd += " ";
    parSeg2diffCmd += seg2GoldName;
    parSeg2diffCmd += ".gold";

    if ( hasScan ) {
        str.clear();
        str += scanStartAddr;
        str += " -num=";
        str += scanNumVecs;
        std::string seg1ScanDumpStr(" -seg=1 -start=");
        seg1ScanDumpStr += str;
        std::string seg2ScanDumpStr(" -seg=2 -start=");
        seg2ScanDumpStr += str;
        std::string seg3ScanDumpStr(" -seg=3 -start=");
        seg3ScanDumpStr += str;

        ss.str(std::string());
        ss.clear();
        ss << "StartAddr";
        ss << scanStartAddr;
        ss << "LoadAddr";
        ss << scanNumVecs;

        std::string seg1ScanDumpName(patName);
        seg1ScanDumpName += "_ScanPatMemFirstSlot";
        seg1ScanDumpName += "Seg1";
        seg1ScanDumpName += ss.str();
        seg1ScanDumpName += ".dump";

        std::string seg2ScanDumpName(patName);
        seg2ScanDumpName += "_ScanPatMemFirstSlot";
        seg2ScanDumpName += "Seg2";
        seg2ScanDumpName += ss.str();
        seg2ScanDumpName += ".dump";

        std::cout << "Read scan pattern memory for " << patName << " slot " << slot << " segment 1" << std::endl;
        fp = fopen(seg1ScanDumpName.c_str(), "w");
        if ( fp != NULL ) {
            DumpDspMemory(fp, slot, 1, scanStartAddr, scanNumVecs);
            fclose(fp);
        }

        std::cout << "Read scan pattern memory for " << patName << " slot " << slot << " segment 2" << std::endl;
        fp = fopen(seg2ScanDumpName.c_str(), "w");
        if ( fp != NULL ) {
            DumpDspMemory(fp, slot, 2, scanStartAddr, scanNumVecs);
            fclose(fp);
        }

        // compare the scan pattern memory for first segment
        scanSeg1diffCmd.clear();
        scanSeg1diffCmd += "diff -q ";

        unsigned int numSites = ActiveSites.GetNumSites();
        std::string seg1ScanGoldName(patName);
        if ( numSites > 1 ) {
            seg1ScanGoldName += "_";
            ss.str(std::string());
            ss.clear();
            ss << numSites;
            seg1ScanGoldName += ss.str();
            seg1ScanGoldName += "Sites";
        }
        seg1ScanGoldName += "_ScanPatMemFirstSlot";
        seg1ScanGoldName += "Seg1";
        seg1ScanGoldName += ss.str();
        seg1ScanGoldName += ".dump";

        scanSeg1diffCmd += seg1ScanDumpName;
        scanSeg1diffCmd += " ";
        scanSeg1diffCmd += seg1ScanGoldName;
        scanSeg1diffCmd += ".gold";

        // compare the scan pattern memory for second segment
        scanSeg2diffCmd.clear();
        scanSeg2diffCmd += "diff -q ";

        std::string seg2ScanGoldName(patName);
        if ( numSites > 1 ) {
            seg1ScanGoldName += "_";
            ss.str(std::string());
            ss.clear();
            ss << numSites;
            seg2ScanGoldName += ss.str();
            seg1ScanGoldName += "Sites";
        }
        seg2ScanGoldName += "_ScanPatMemFirstSlot";
        seg2ScanGoldName += "Seg2";
        seg2ScanGoldName += ss.str();
        seg2ScanGoldName += ".dump";


        scanSeg2diffCmd += seg2ScanDumpName;
        scanSeg2diffCmd += " ";
        scanSeg2diffCmd += seg2ScanGoldName;
        scanSeg2diffCmd += ".gold";
    }
}
TEST(GXPatternLoaderTestHUT)
{
    try {
        std::string testName("GXPatternLoaderTestHUT");
        std::cout << "Executing " << testName << " ......" << std::endl;

        UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

        PinML pins("AllPins");
        DIGITAL.SetTimeout(2);

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

        int setupNum = 0;
        UTL::PatternSetup usetup(SetupNames[setupNum]);
        CHECK(usetup.Valid());
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setupNum]);

        SetupEntryObject(SetupNames[setupNum]);

        // Clear pattern memory
        std::string clearCmd(PatMemDumperPath);
        clearCmd += "ClearPatMem.py";
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        // Disable NULL_PINS and pins not of this hwType
        iPins.SetFilter(getDigitalFilter());
        const LTXC::Core::Resource &patRsrcs(iPins.GetFilteredTesterBusResource());

        std::map<int, std::vector<unsigned int> > segChanToDumpMap;
        for ( utl_IPinMLIter pinItr = iPins.Begin(NO_SITES); !pinItr.End(); pinItr++ ) {
            const utl_PinSRec& pinRec = (*pinItr);
            unsigned int segId = pinRec.GetBoardSlot();
            std::map<int, std::vector<unsigned int> >::iterator segChanToDumpMapIterator = segChanToDumpMap.find(segId);
            unsigned int channum = pinRec.GetBoardChannel();
            if ( segChanToDumpMapIterator != segChanToDumpMap.end() ) {
                std::vector<unsigned int>& chans = segChanToDumpMapIterator->second;
                bool chanFound = false;
                for ( unsigned int i = 0; i < chans.size(); i++ ) {
                    if ( chans[i] == channum ) {
                        chanFound = true;
                        break;
                    }
                }
                if ( !chanFound )
                    chans.push_back(channum);
            } else {
                std::vector<unsigned int> chans;
                chans.push_back(channum);
                segChanToDumpMap[segId] = chans;
            }
        }
        // setup segments to be processed
        std::set<int> slotList;
        for ( LTXC::Core::SegmentRsrcIter segItr(patRsrcs); !segItr.atEnd(); ++segItr ) {
            LTXC::Core::Resource rsrc(*segItr);
            int slot = rsrc.getSlotId();
            if ( slotList.insert(slot).second ) {
                ;   // add check later
            }
        }

        unsigned int wfc_id = usetup.GetIdentifier();
        UTLWFCompilerSupport wfc1(wfc_id);
        CHECK(wfc1.Valid() && (patsetup != NULL));
        if (wfc1.Valid()) {
            GX::WFCompilerManager *WCM = GX::WFCompilerManager::instance();
            CHECK(WCM != NULL );
            if ( WCM != NULL ) {
                CHECK(WCM->ProcessEvent(wfc_id, UTL_WFC_RESOLVE_EVENT) == true);
                CHECK(WCM->ProcessEvent(wfc_id, UTL_WFC_COMPILE_EVENT) == true);
                CHECK(WCM->ProcessEvent(wfc_id, UTL_WFC_EXECUTE_EVENT) == true);
                CHECK(WCM->ProcessEvent(wfc_id, UTL_WFC_CARRY_EVENT) == true);

                GX_BurstLoader Ldr(0);
                Ldr.ExecuteEvent(UTL_BL_ALLOCATE);
                patsetup->ClearPatterns();

                std::cout << "Reload patterns for Pattern Setup (" << SetupNames[setupNum] << ")...... " << std::endl;
                int numPatRows = patsetup->GetNumPatternListRows();
                std::cout << "  Pattern\tPattern Name" << std::endl;
                std::cout << "------------\t-------------------------------" << std::endl;
                for ( int rowIndex = 0; rowIndex < numPatRows; rowIndex++) {
                	EVO_TIPattern *ptrTIPat = (EVO_TIPattern *)patsetup->GetPatternListRowObject(rowIndex);
                	if ( ptrTIPat != NULL ) {
                		std::cout << (rowIndex + 1) << " of " << numPatRows << "\t\t" << ptrTIPat -> GetName() << std::endl;
                	}
                }
                patsetup->LoadPatterns();
            }
        }

        std::streambuf *psbuf, *backup;
        std::ofstream filestr;

        unsigned int slotIndex = 0;
        // Dump pattern memory for each segments and each slot
        for ( std::set<int>::iterator iter = slotList.begin(); iter != slotList.end(); ++iter, slotIndex++ ) {
            unsigned int slot = *iter;

            std::string parSeg1diffCmd, parSeg2diffCmd, scanSeg1diffCmd, scanSeg2diffCmd;
            for ( unsigned int ii = 0; ii < MaxPatternPerSetup; ii++ ) {
                if ( strcmp(PatternLoaderPatternInfo[ii].PatName, "") == 0 )
                    continue;
                parSeg1diffCmd.clear();
                parSeg2diffCmd.clear();
                scanSeg1diffCmd.clear();
                scanSeg2diffCmd.clear();

                GetPatternMemoryInfo(PatternLoaderPatternInfo[ii].PatName, slot, slotIndex,
                        PatternLoaderPatternInfo[ii].ParStartAddr, PatternLoaderPatternInfo[ii].ParNumLoadAddr,
                        PatternLoaderPatternInfo[ii].ScanStartAddr, PatternLoaderPatternInfo[ii].ScanNumLoadAddr,
                        parSeg1diffCmd, parSeg2diffCmd, scanSeg1diffCmd, scanSeg2diffCmd, segChanToDumpMap[slot], hasScan);

                CHECK(system(parSeg1diffCmd.c_str()) == 0);
                CHECK(system(parSeg2diffCmd.c_str()) == 0);
                if ( hasScan ) {
                    CHECK(system(scanSeg1diffCmd.c_str()) == 0);
                    CHECK(system(scanSeg2diffCmd.c_str()) == 0);
                }
            }
        }
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)
}

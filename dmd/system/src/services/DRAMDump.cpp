/**
 *  Copyright(C) Credence Systems Corporation 2003.
 *  All rights reserved.
 *
 *  HistRamDump - Diamond History RAM dumper utility
 * 
 *  Description:   This utility dumps History RAM contents for given board.
 *
 *  @author Suren Baghdasaryan
 *  @reversion 11/04/05
 *
 *  **********************************************************************
 */                                                               
#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include "CSCKalosRT.h"
#include "rt_common.h"
#include "CSCMessageDriverInterface.h"
#include "dmd_addr.h"
#include "Util.h"
#include "CSCRT_DPIN96RT.h"
#include "rt_common.h"           //for enum values for omni formats               
#include "Util.h"                // wait()
#include "CSCBitScramble.h"
#include "CDPIN96RegDef.h"
#include "CSCDPIN96DRAMField.h"
#include "DPIN96VecBlkTrnsp_RevC.h"
using namespace std;
using namespace csc;

#define HIST_RAM_DEPTH  64
#define HIST_RAM_WIDTH  12  /* 12 bytes for 96 channels */
#define CHAN_NUM        96

void readVectorData(CSCDPIN96VecBlkTrnsp_RevC& trnsp, const VecMemAddr addr, UINT32* buf)
{
    char* pBuf;
    pBuf = (char*)buf;
    int   bitMode  = 3;
    UINT32 vecSize = trnsp.getBitMode_DriveSide_VecSize( bitMode );
    trnsp.readVector((UINT32)addr, pBuf, vecSize, 1, CSCDPIN96VecBlkTrnsp_RevC::KeLD_DPIN96_VectorType_MC0_3bits);
    pBuf = (char*)(buf + CSCDPIN96DRAMField::getLinkedRecSize());
    trnsp.readVector((UINT32)addr, pBuf, vecSize, 1, CSCDPIN96VecBlkTrnsp_RevC::KeLD_DPIN96_VectorType_MC1_3bits);
}
/*
void readScanVectorData(CSCDPIN96VecBlkTrnsp_RevC& trnsp, const VecMemAddr addr,
  csc::Channel channel, UINT32 *buf)
{
    char *pBuf = reinterpret_cast<char*>(buf);
    int bitMode = 3;
    UINT32 vecSize = trnsp.getBitMode_DriveSide_VecSize(bitMode);
    trnsp.readVector(static_cast<UINT32>(addr), pBuf, vecSize, 1,
	  channel < 48
	  ? CSCDPIN96VecBlkTrnsp_RevC::KeLD_DPIN96_VectorType_MC0_3bits
	  : CSCDPIN96VecBlkTrnsp_RevC::KeLD_DPIN96_VectorType_MC1_3bits);
}
*/
void printAddrData(UINT32* pBuf, ostream* pStream)
{
    (*pStream) << "| " << setw(4) << CSCDPIN96DRAMField::getFSet(pBuf);
    (*pStream) << " | " << setw(4) << CSCDPIN96DRAMField::getTSet(pBuf);
    (*pStream) << " | " << setw(6) << CSCDPIN96DRAMField::getRepeatCount(pBuf);
    (*pStream) << " | " << setw(4) << CSCDPIN96DRAMField::getJumpLabel(pBuf);
    (*pStream) << " | " << setw(4) << CSCDPIN96DRAMField::getXref(pBuf);
    (*pStream) << " | " << setw(3) << CSCDPIN96DRAMField::getICS(pBuf);
    (*pStream) << " | " << setw(6) << CSCDPIN96DRAMField::getCycleTypeErr(pBuf);
    (*pStream) << " | " << setw(7) << CSCDPIN96DRAMField::getCycleTypeData(pBuf);
    (*pStream) << " | " << setw(7) << CSCDPIN96DRAMField::getFCStart(pBuf);
    (*pStream) << " | " << setw(5) << CSCDPIN96DRAMField::getFCEnd(pBuf);
    (*pStream) << " | " << setw(7) << CSCDPIN96DRAMField::getDCStart(pBuf);
    (*pStream) << " | " << setw(5) << CSCDPIN96DRAMField::getDCEnd(pBuf);
    (*pStream) << " | " << setw(3) << CSCDPIN96DRAMField::getAssertScanData(pBuf);
    (*pStream) << " | " << setw(6) << CSCDPIN96DRAMField::getOpCode(pBuf);
    (*pStream) << " | " << setw(4) << CSCDPIN96DRAMField::getIdleBit(pBuf) << " | ";
    UINT32 value;
    for (Channel channel = 0; channel < 48; channel++)
    {
        value = CSCDPIN96DRAMField::getBits(pBuf, 3, channel);
        (*pStream) << " " << setw(1) << value;
    }
    (*pStream) << endl;
}

int main(int argc, char *argv[])
{
    if (argc > 4)
    {
        UINT32 module = atoi(argv[1]);
        UINT32 slot = atoi(argv[2]);
        UINT32 startAddr = atoi(argv[3]);
        UINT32 addrCount = atoi(argv[4]);

        ostream* pStream;
        fstream file;
        if (argc > 5)
        {
            string fileName = argv[5];
            file.open(fileName.c_str(), ios::out);
            if (!file.is_open())
            {
                cerr << "can not open " << fileName.c_str() << endl;
                return -1;
            }
            pStream = &file; 
        }
        else
        {
            pStream = &cout;
        }
        try
        {
            CSCMessageDriverInterface *pMsgDrvIF = CSCMessageDriverInterface::getInstance();
            CSCDPIN96VecBlkTrnsp_RevC vecBlkTrnsp(pMsgDrvIF->getInstInfoObj((int)module, (int)slot), module, slot);
            if (!vecBlkTrnsp.init())
            {
                cerr << "can not initialize the vector memory transporter" << endl;
                return false;
            }

            UINT32 buf[CSCDPIN96DRAMField::getLinkedRecSize() * 2];
            UINT32* pBuf;
            VecMemAddr currAddr;
            (*pStream) << "DRAM contents for addresses from " 
                       << dec << startAddr << "(0x" << hex << startAddr << ") to "
                       << dec << startAddr + addrCount << "(0x" << hex << startAddr + addrCount << ")" << endl;
            (*pStream) << "|      Address     | FSet | TSet | Repeat | Jump | XRef | ICS | CycErr | CycData | FCStart | FCEnd | DCStart | DCEnd | ASD | OpCode | Idle |"
                       << endl;
            (*pStream) << setfill('0');
            for (VecMemAddr addr = 0; addr < addrCount; addr++)
            {
                currAddr = startAddr + addr;
                readVectorData(vecBlkTrnsp, currAddr, buf);
                // dump VMC0
                pBuf = buf;
                (*pStream) << "| " << dec << setw(8) << currAddr << " (00-47) ";
                printAddrData(pBuf, pStream);
                // dump VMC1
                pBuf += CSCDPIN96DRAMField::getLinkedRecSize();
                (*pStream) << "| " << dec << setw(8) << currAddr << " (48-95) ";
                printAddrData(pBuf, pStream);
            }
    	    return 0;
        }
        catch (CSCException& ex)
        {
            cerr << "ERROR: " << ex.getMessage() << endl;
        }
        catch (exception& ex)
        {
            cerr << "ERROR: " << ex.what() << endl;
        }
		CSCException::clearException();

        if (file.is_open())
        {
            file.close();
        }
    }
    else
    {
        cout << "Usage: DRAMDump <module> <slot> <start addr> <addr count> [fileName]" << endl;
    }
	return 1;
}



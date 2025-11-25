/**
 *  Copyright(C) Credence Systems Corporation 2003.
 *  All rights reserved.
 *
 *  ScanDump - Diamond Scan configuration and memory dumper
 * 
 *  Description:   This utility dumps Scan configuration registers and scan memory content for specified board.
 *
 *  @author Suren Baghdasaryan
 *  @reversion 12/04/07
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
/*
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
{*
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
*}
void printAddrData(UINT32* pBuf, ostream* pStream)
{
    cout << "| " << setw(4) << CSCDPIN96DRAMField::getFSet(pBuf);
    cout << " | " << setw(4) << CSCDPIN96DRAMField::getTSet(pBuf);
    cout << " | " << setw(6) << CSCDPIN96DRAMField::getRepeatCount(pBuf);
    cout << " | " << setw(4) << CSCDPIN96DRAMField::getJumpLabel(pBuf);
    cout << " | " << setw(4) << CSCDPIN96DRAMField::getXref(pBuf);
    cout << " | " << setw(3) << CSCDPIN96DRAMField::getICS(pBuf);
    cout << " | " << setw(6) << CSCDPIN96DRAMField::getCycleTypeErr(pBuf);
    cout << " | " << setw(7) << CSCDPIN96DRAMField::getCycleTypeData(pBuf);
    cout << " | " << setw(7) << CSCDPIN96DRAMField::getFCStart(pBuf);
    cout << " | " << setw(5) << CSCDPIN96DRAMField::getFCEnd(pBuf);
    cout << " | " << setw(7) << CSCDPIN96DRAMField::getDCStart(pBuf);
    cout << " | " << setw(5) << CSCDPIN96DRAMField::getDCEnd(pBuf);
    cout << " | " << setw(3) << CSCDPIN96DRAMField::getAssertScanData(pBuf);
    cout << " | " << setw(6) << CSCDPIN96DRAMField::getOpCode(pBuf);
    cout << " | " << setw(4) << CSCDPIN96DRAMField::getIdleBit(pBuf) << " | ";
    UINT32 value;
    for (Channel channel = 0; channel < 48; channel++)
    {
        value = CSCDPIN96DRAMField::getBits(pBuf, 3, channel);
        cout << " " << setw(1) << value;
    }
    cout << endl;
}
*/
UINT32 getScanMode(CSCDPIN96VecBlkTrnsp_RevC& vecBlkTrnsp, const UINT32 regPage)
{
    UINT32 data;
    if (vecBlkTrnsp.readReg(regPage, A_VMC_SCAN_CSR, data))
    {
        return (data & M_VMC_SCAN_CSR);
    }
    return 0;
}

void getScanID(CSCDPIN96VecBlkTrnsp_RevC& vecBlkTrnsp, const UINT32 regPage, map<Channel, UINT32>& chanToLocalBus)
{
    chanToLocalBus.clear();
    UINT32 data, addr = A_VMC_SCAN_ID;
    for (UINT32 chan = 0; chan < S_VMC_SCAN_ID; chan++)
    {
        if (vecBlkTrnsp.readReg(regPage, addr, data))
        {
            UINT32 value = 0;
            if (data & 0x10) // Scan Out
            {
                value |= 0x01000000;
            }
            if (data & 0x08) // Scan Out
            {
                value |= 0x00010000;
            }
            if (value)
            {
                value |= (((data & 0x20) >> 2) | (data & 0x07));
                chanToLocalBus[chan] = value;
            }
        }
        addr += 4;
    }
}

void getScanCfg(CSCDPIN96VecBlkTrnsp_RevC& vecBlkTrnsp, const UINT32 regPage, map<UINT32, UINT32>& scanCfg)
{
    scanCfg.clear();
    UINT32 data, addr = A_VMC_SCAN_CFG_BUS;
    for (UINT32 bus = 0; bus < S_VMC_SCAN_CFG_BUS; bus++)
    {
        if (vecBlkTrnsp.readReg(regPage, addr, data))
        {
            if (data & 0x8000)
            {
                scanCfg[bus] = (data & 0x03FF);
            }
        }
        addr += 4;
    }
}

void readScanBits(const UINT32 recData, const UINT32 cyclesToRead, vector<UINT32>& results)
{
    UINT32 value = recData;
    for (UINT32 cycle = 0; cycle < cyclesToRead; ++cycle)
    {
        results.push_back((value & 0x7));
        value >>= 3;
    }
}

void readHalfRec(const csc::UINT16* recData, vector<UINT32>& results)
{
    readScanBits((recData[0] >> 4) | (recData[1] << 12), 5, results);
    readScanBits((recData[1] >> 3) | (recData[2] << 13), 5, results);
    readScanBits((recData[2] >> 2) | (recData[3] << 14), 5, results);
    readScanBits((recData[3] >> 1), 5, results);
    readScanBits(recData[4], 5, results);
    readScanBits((recData[4] >> 15) | (recData[5] << 1), 5, results);
    readScanBits((recData[5] >> 14) | (recData[6] << 2), 5, results);
    readScanBits((recData[6] >> 13), 1, results);
}

int main(int argc, char *argv[])
{
    if (argc > 5)
    {
        UINT32 module = atoi(argv[1]);
        UINT32 slot = atoi(argv[2]);
        UINT32 vmcNo = atoi(argv[3]);
        UINT32 startAddr = atoi(argv[4]);
        UINT32 cycleCount = atoi(argv[5]);
        UINT32 dividerCycle;
        if (argc > 6)
        {
            dividerCycle = atoi(argv[6]);
        }
        else
        {
            dividerCycle = atoi(argv[6]);
        }
        if (vmcNo < 2)
        {
            UINT32 regPage;
            if (vmcNo == 0)
            {
                regPage = dpin96::Page_MemCtrl_0;
            }
            else
            {
                regPage = dpin96::Page_MemCtrl_1;
            }
            
            try
            {
                CSCMessageDriverInterface *pMsgDrvIF = CSCMessageDriverInterface::getInstance();
                CSCDPIN96VecBlkTrnsp_RevC vecBlkTrnsp(pMsgDrvIF->getInstInfoObj((int)module, (int)slot), module, slot);
                if (!vecBlkTrnsp.init())
                {
                    cerr << "Can not initialize the vector memory transporter" << endl;
                    return false;
                }
                // dump VMC_SCAN_CSR
                UINT32 scanMode = getScanMode(vecBlkTrnsp, regPage);
                cout << "Scan Mode = " << scanMode << endl;
                // dump VMC_SCAN_RUN_PTR
                UINT32 scanRunPtr = vecBlkTrnsp.getScanRunPtr(vmcNo);
                // dump VMC_SCAN_RUN_OFFSET
                UINT32 scanRunOffs = vecBlkTrnsp.getScanOffset(vmcNo);
                cout << "Scan run pointer = " << scanRunPtr << endl;
                cout << "Scan run offset = " << scanRunOffs << endl;
                // dump VMC_SCAN_ID
                map<Channel, UINT32> chanToLocalBus;
                getScanID(vecBlkTrnsp, regPage, chanToLocalBus);
                map<Channel, UINT32>::const_iterator iterScanID;
                map<UINT32, vector<UINT32>* > mapLocalBuses;
                vector<UINT32>* pVec;

                cout << "---------------------------------------" << endl;
                cout << "| Channel to local bus map            |" << endl;
                cout << "---------------------------------------" << endl;
                cout << "| Channel | Scan local bus | In | Out |" << endl;
                cout << setfill(' ');
                for (iterScanID = chanToLocalBus.begin(); iterScanID != chanToLocalBus.end(); ++iterScanID)
                {
                    cout << "|" << dec << setw(8) << iterScanID->first << " |" 
                         << setw(15) << (iterScanID->second & 0xFFFF) << " |";
                    if (iterScanID->second & 0x00FF0000)
                    {
                        cout << "  X |";
                    }
                    else
                    {
                        cout << "    |";
                    }
                    if (iterScanID->second & 0xFF000000)
                    {
                        cout << "  X  |";
                    }
                    else
                    {
                        cout << "     |";
                    }
                    cout << endl;
                    pVec = new vector<UINT32>();
                    pVec->reserve(CSCDPIN96DRAMField::getLinkedRecSize());
                    mapLocalBuses[(iterScanID->second & 0xFFFF)] = pVec;
                    //cout << "adding " << (iterScanID->second & 0xFFFF) << endl;
                }
                // dump VMC_SCAN_CFG_BUS
                map<UINT32, UINT32> scanCfg;
                getScanCfg(vecBlkTrnsp, regPage, scanCfg);
                map<UINT32, UINT32>::const_iterator iterScanCfg;

                cout << "-------------------------------" << endl;
                cout << "| Local bus to scan chain map |" << endl;
                cout << "-------------------------------" << endl;
                cout << "|  Local Bus   |  Scan chain  |" << endl;
                cout << setfill(' ');
                for (iterScanCfg = scanCfg.begin(); iterScanCfg != scanCfg.end(); ++iterScanCfg)
                {
                    if (mapLocalBuses.find(iterScanCfg->first) != mapLocalBuses.end())
                    {
                        cout << "|" << dec << setw(13) << iterScanCfg->first << " |" 
                             << setw(13) << iterScanCfg->second << " |" << endl;
                    }
                }

                map<UINT32, vector<UINT32>* >::iterator iterChain;
                cout << setfill(' ');
                string line = "-----------------";
                for (iterChain = mapLocalBuses.begin(); iterChain != mapLocalBuses.end(); ++iterChain)
                {
                    line += "-----";
                }
                cout << line << endl;
                cout << "| CYCLE\\CHAINS:";
                for (iterChain = mapLocalBuses.begin(); iterChain != mapLocalBuses.end(); ++iterChain)
                {
                    cout << " |" << setw(3) << iterChain->first;
                }
                cout << " |" << endl;
                cout << line << endl;

                Channel channel = vmcNo * 48;
        		UINT32 recSize = CSCDPIN96DRAMField::getLinkedRecSize();
		        UINT32 recData[recSize];
    			UINT32 cycPerAddr = CSCDPIN96DRAMField::getNumScanVectorsPerAddress();
                UINT32 chainCount = (1 << scanMode);

                UINT32 addr = startAddr;
                UINT32 absCycle = 0;
                for (UINT32 cycle = 0; cycle < cycleCount; cycle += cycPerAddr)
                {
                    for (UINT32 chain = 0; chain < chainCount; ++chain)
                    {
    		            vecBlkTrnsp.readScanVectorData(addr, channel, recData);
                        addr++;
                        UINT32 chainID = (recData[0] & 0xF);
//cout << "found chain id " << chainID << endl;
                        iterChain = mapLocalBuses.find(chainID);
                        if (iterChain != mapLocalBuses.end())
                        {
                            readHalfRec((csc::UINT16*)recData, *(iterChain->second));
                            readHalfRec(((csc::UINT16*)recData) + CSCDPIN96DRAMField::getLinkedRecSize(), *(iterChain->second));
                        }
                    }
                    for (UINT32 cycleOffs = 0; cycleOffs < cycPerAddr; cycleOffs++)
                    {
                        cout << "|" << setw(14) << dec << cycle + cycleOffs;
                        for (iterChain = mapLocalBuses.begin(); iterChain != mapLocalBuses.end(); ++iterChain)
                        {
                            cout << " |" << setw(3) << hex << (*(iterChain->second))[cycleOffs];
                        }
                        cout << " |" << endl;
                        absCycle++;
                        if (dividerCycle > 0 && (absCycle % dividerCycle) == 0)
                        {
                            cout << endl;
                            absCycle = 0;
                        }
                    }
                    for (iterChain = mapLocalBuses.begin(); iterChain != mapLocalBuses.end(); ++iterChain)
                    {
                        iterChain->second->clear();
                    }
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
        }
        else
        {
            cerr << "Invalid VMC number parameter (should be 0 or 1)" << endl;
        }
    }
    else
    {
        cout << "Usage: ScanDump <module> <slot> <vmc> <start address> <cycle count>" << endl;
    }
	return 1;
}



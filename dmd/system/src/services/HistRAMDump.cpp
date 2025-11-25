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

using namespace std;
using namespace csc;

#define HIST_RAM_DEPTH  64
#define HIST_RAM_WIDTH  12  /* 12 bytes for 96 channels */
#define CHAN_NUM        96

int getFailCycleCount(DPIN96RT* pRT)
{
/*
    unsigned long counter = 0;
    pRT->getCycleCounter(OMNI0, counter);
    return (int)counter;
*/
    csc_rt::UINT histPg = RT_HIST_LVM_CCTR;
    csc_rt::UINT* buf = new csc_rt::UINT[HIST_RAM_DEPTH];  
    memset(buf, 0, sizeof(csc_rt::UINT) * HIST_RAM_DEPTH);
    if (pRT->hist_get_pg(OMNI0, histPg, 0, HIST_RAM_DEPTH - 1, buf) != OK)
    {
        delete []buf;
        throw domain_error("Can not read from History RAM");
    }
    csc_rt::UINT* p = buf;
    p++;
    UINT32 count = 1;
    while (count < HIST_RAM_DEPTH && *p != 0)
    {
        ++count;
        ++p;
    }
    delete[] buf;
    return count;
}

void getFailCycles(DPIN96RT* pRT, vector<CycleCount>& cycleList, int depth)
{
    csc_rt::UINT histPg = RT_HIST_CCTR;
    csc_rt::UINT* buf = new csc_rt::UINT[HIST_RAM_DEPTH];  
    memset(buf, 0, sizeof(csc_rt::UINT) * HIST_RAM_DEPTH);
    if (pRT->hist_get_pg(OMNI0, histPg, 0, HIST_RAM_DEPTH - 1, buf) != OK)
    {
        delete []buf;
        throw domain_error("Can not read from History RAM");
    }
    csc_rt::UINT* p = buf;
    for (int i = 0; i < depth; i++, p++)
    {
        cycleList.push_back(*p + 1);
    }
    delete[] buf;
}

void getFailPin(DPIN96RT* pRT, const UINT32 boardOffs, const UINT32 depth, UINT08*& data)
{
    csc_rt::UINT *dataPtr;
    csc_rt::UINT vplist[CHAN_NUM + 1];
    csc_rt::UINT *buf = new csc_rt::UINT[CHAN_NUM * depth];  

    vplist[0] = CHAN_NUM;
    UINT32 diagMapOffset = boardOffs * dpin96::IC_VPM_IO_CHAN_NUM;
    for (int i = 0; i < CHAN_NUM; i++)
    {
        vplist[i + 1] = i + diagMapOffset;
    }
    memset(buf, 0, sizeof(csc_rt::UINT) * CHAN_NUM * depth);
    if (pRT->hist_get_tg(vplist, 0, (depth - 1), buf) != OK)
    {
        delete [] buf;
        CSCErrorHardwareFailureException e;
        e.setFormattedMessage(e.getFormat(), "DPIN96CardImp::getFailPin() - Error on reading from hardware.");
        THROW_FORMAT(e); 
    }
    memset(data, 0, sizeof(UINT08) * HIST_RAM_WIDTH * depth);
    csc::UINT08* p = data;
    int idx;
    for (unsigned int i = 0; i < depth; i++)
    {
        for (int j = 0; j < CHAN_NUM; j++)
        {
            dataPtr = buf + j * depth + i;
            idx = j % 8;
            if ((j % 8) == 0 && (j >= 8))
            {
                p++;
            }
            // compare the fail bit only on four edges
            // the bit 22
            //if (*dataPtr & 0x400010/*0x400000*/)
            //compare fail on all 4 edges to determine the fail status
           if ((*dataPtr & 0x400000) || (*dataPtr & 0x010000) || (*dataPtr & 0x400) || (*dataPtr & 0x10))
            { 
                *p = *p | ( 1 << idx);
            }
        }
        p++;
    }
    delete [] buf;
}

int main(int argc, char *argv[])
{
    if (argc > 2)
    {
        UINT32 module = atoi(argv[1]);
        UINT32 slot = atoi(argv[2]);
        ostream* pStream;
        fstream file;
        if (argc > 3)
        {
            string fileName = argv[3];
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
            //  find board offset
            vector<CSCTHConfigMap::SlotConfigMap> configMap;
            vector<CSCTHConfigMap::SlotConfigMap>::iterator configIter;
            pMsgDrvIF->getTestHeadConfig(configMap);
            UINT32 boardOffs;
            for (configIter = configMap.begin(); configIter != configMap.end(); ++configIter)
            {
                if (module == configIter->get_m_module() &&
                    slot == configIter->get_m_slot())
                {
                    boardOffs = configIter->get_m_sequence();
                    break;
                }	    
            }
            if (configIter == configMap.end())
            {
                throw domain_error("Resource is not found in current configuration!");
            }
            CSCKalosRT *pKalosRT = new CSCKalosRT;
            pKalosRT->setInstrumentInfo(pMsgDrvIF->getInstInfoObj((int)module, (int)slot));
            DPIN96RT* pRT = new DPIN96RT(pMsgDrvIF->getInstInfoObj((int)module, (int)slot));
            vector<CycleCount> cycleList;
            UINT32 depth = getFailCycleCount(pRT);
            getFailCycles(pRT, cycleList, depth);
            (*pStream) << "Fail count = " << depth << endl;
            UINT08* data = new csc::UINT08[HIST_RAM_WIDTH * depth]; 
            getFailPin(pRT, boardOffs, depth, data);
            UINT08 mask;
            int i = 0;
            char buf[256];
            vector<CycleCount>::iterator iterCycle;
            for (iterCycle = cycleList.begin(); iterCycle != cycleList.end(); ++iterCycle)
            {
                sprintf(buf, "%16llu", *iterCycle);
                (*pStream) << buf << " ";
                for (int byte = 0; byte < HIST_RAM_WIDTH; ++byte)
                {
                    mask = 1;
                    while (mask)
                    {
                        if ((data[i] & mask) != 0)
                        {
                            (*pStream) << 'X';
                        }
                        else
                        {
                            (*pStream) << '.';
                        }
                        mask <<= 1;
                    }
                    i++;
                }
                (*pStream) << endl;
            }
            delete[] data;
            delete pRT;
            delete pKalosRT;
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
        cout << "Usage: HistRAMDump <module> <slot> [fileName]" << endl;
    }
	return 1;
}



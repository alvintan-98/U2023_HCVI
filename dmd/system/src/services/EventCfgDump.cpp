/**
 *  Copyright(C) Credence Systems Corporation 2003.
 *  All rights reserved.
 *
 *  Event Config Dump - Diamond Event configuration dumper utility
 * 
 *  Description:   This utility dumps Event Configuration.
 *
 *  @author Suren Baghdasaryan
 *  @reversion 12/20/06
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
#include <sstream>
#include "UtilImpl.h"

#include "testerbus/instrument/InstrumentInfo.h"
#include "testerbus/hwaccess/RegisterBus.h"
#include "DPIN96_BI.h"
#include "testerbus/hwaccess/HWContext.h"       // HWContext
#include "instrument_generic/generic/Instrument.h"       // LTXC::Core::Resource::Instrument
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/ThreadInfo.h"       // for Core::ThreadInfo

using namespace std;
using namespace csc;
using namespace LTXC;

#define DIBU_MODULE 0
#define DIBU_SLOT   9

const unsigned int BPM0_OFFS      = 0x4000;
const unsigned int BPM1_OFFS      = 0x4800;
const unsigned int BPM2_OFFS      = 0x5000;
const unsigned int BPM3_OFFS      = 0x5800;
const unsigned int THMB_OFFS      = 0x6000;
/*
#define BPM_EVENT_DELAYS        0x200
#define BPM_EVENT_OUT_RB        0x40
#define BPM_EVENT_LOGIC_OR      0x400
#define BPM_EVENT_LOGIC_AND     0x420
#define BPM_EVENT_CONN          0x200

#define BPM_SLOT_COUNT          10
#define BPM_EVENT_COUNT         10

#define THMB_ID                 4
#define THMB_SLOT_COUNT         4
#define THMB_EVENT_COUNT        15
#define THMB_DEBUGREG_COUNT     6
#define THMB_FASTLOGIC_OR       0x400

#define LOGTBL_COUNT       16
#define FASTLOGTBL_COUNT   15
*/

#define THMB_ID     4

#define PAGE_REG    0xFC
#define WORD_SIZE   4

unsigned long g_moduleOffs[] = { 
    BPM0_OFFS, 
    BPM1_OFFS, 
    BPM2_OFFS, 
    BPM3_OFFS, 
    THMB_OFFS 
};

unsigned long getSlotBitMask(unsigned long* buf, unsigned long module, unsigned long slot)
{
    if (module == THMB_ID)
    {
        if (slot < 4)
        {
            unsigned long word, offs, low;
            word = (slot * 15) / 16;
            offs = (slot * 15) % 16;
            low = (buf[word] >> offs);
            if (offs > 1)
            {
                unsigned long bitsRead = 16 - offs;
                unsigned long bitsLeft = 15 - bitsRead;
                unsigned long mask = (1 << bitsLeft) - 1;
                unsigned long high = (buf[word + 1] & mask);
                return ((high << bitsRead) | low);
            }
            else
            {
                return low & 0x03FF;
            }
        }
        else
        {
            return (buf[3] >> 12) & 0x3;
        }
    }
    else
    {
        if (slot < 10)
        {
            unsigned long word, offs, low;
            word = (slot * 10) / 16;
            offs = (slot * 10) % 16;
            low = (buf[word] >> offs);
            if (offs > 6)
            {
                unsigned long bitsRead = 16 - offs;
                unsigned long bitsLeft = 10 - bitsRead;
                unsigned long mask = (1 << bitsLeft) - 1;
                unsigned long high = (buf[word + 1] & mask);
                return ((high << bitsRead) | low);
            }
            else
            {
                return low & 0x03FF;
            }
        }
        else
        {
            return ((buf[6] >> 4) | ((buf[7] & 0x7) << 13));
        }
    }
}

unsigned int readBPMReg(Core::RegisterBus & dmdBus, unsigned int  module, unsigned int  address)
{
    if (address & 0x800000) {
        // TBD Error
    }
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( dmdBus );
    unsigned int data = (reg.read(g_moduleOffs[module] + address) & 0xFFFF);

    CSCUtilImpl::DMD_wait(1.0e-6);
    return data;
}

void writeBPMReg(Core::RegisterBus & dmdBus, unsigned int module, unsigned int address, unsigned int data)
{
    if (address & 0x800000) {
        // TBD Error
    }
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( dmdBus );
    reg.write(g_moduleOffs[module] + address, data);

    //  wait default delay
    CSCUtilImpl::DMD_wait(1.0e-6);   
}

void showLogicTables(unsigned int module, Core::RegisterBus & dmdBus, unsigned long addr, char* delimiter)
{
    unsigned long slotBuf[16];
    unsigned long bits, eventNo, slotCount;
    int tblCount;
    bool bFirst;
    string str = "";
    char buf[1024];
    tblCount = 16;
    if (module == THMB_ID)
    {
        slotCount = 5;
    }
    else
    {
        slotCount = 11;
    }
    for (int logTbl = 0; logTbl < tblCount; logTbl++)
    {
        for (int i = 0; i < 16; ++i)
        {
            slotBuf[i] = readBPMReg(dmdBus, module, addr);
            addr += WORD_SIZE;
        }
        bFirst = true;
        for (unsigned int slot = 0; slot < slotCount; ++slot)
        {
            bits = getSlotBitMask(slotBuf, module, slot);
            eventNo = 0;
            while (bits)
            {
                while ((bits & 0x1) != 1)
                {
                    bits >>= 1;
                    eventNo++;
                }
                if (bFirst)
                {
                    bFirst = false;
                }
                else
                {
                    sprintf(buf, " %s ", delimiter);
                    str += buf;
                }
                if (slot < 10)
                {
                    sprintf(buf, "Slot%d.%d", (unsigned int) slot, (int)eventNo);
                }
                else
                {
                    sprintf(buf, "THMB.%d", (int)eventNo);
                }
                str += buf;
                bits &= 0xFFFE;
            }
        }
        if (str.size() > 0)
        {
            cout << "LOG" << logTbl << " = ";
            cout << str.c_str();
            cout << endl;
            str = "";
        }
//        addr += 8 * WORD_SIZE; // skip to the next table of the same type
    }
}

void showFastLogicTables(unsigned int module, Core::RegisterBus & dmdBus, unsigned long addr)
{
    unsigned int logTblCount, slotCount, bitmask;
    if (module == THMB_ID)
    {
        logTblCount = 15;
        slotCount = 4;
        bitmask = 0xF;
    }
    else
    {
        logTblCount = 10;
        slotCount = 10;
        bitmask = 0x3FF;
    }
    writeBPMReg(dmdBus, module, PAGE_REG, 1);
    for (unsigned long logTbl = 0; logTbl < logTblCount; ++logTbl)
    {
        unsigned int eventLineNo;
        if (module == THMB_ID)
        {
            eventLineNo = logTbl;
        }
        else
        {
            eventLineNo = 8;
        }
        unsigned long data = readBPMReg(dmdBus, module, addr);
        if ((data & bitmask) != 0)
        {
           if (data & 0x4000)
           {
               cout << "FAST_LOG" << logTbl << "[ASYNC]";
           }
           else
           {
               cout << "FAST_LOG" << logTbl;
           }
           unsigned long mask = 1;
           bool bFirst = true;
           for (unsigned long slot = 0; slot < slotCount; ++slot)
           {
               if (data & mask)
               {
                   if (bFirst)
                   {
                       cout << " = Slot" << slot << "." << eventLineNo;
                       bFirst = false;
                   }
                   else
                   {
                       cout << " | Slot" << slot << "." << eventLineNo;
                   }
               }
               mask <<= 1;
           }
           cout << endl;
        }
        addr += 4;
    }
    writeBPMReg(dmdBus, module, PAGE_REG, 0);
}

void printConnectionData(unsigned int module, Core::RegisterBus & dmdBus, unsigned long addr, unsigned long eventNo, char* buf)
{
    bool bASyncIn, bASyncOut;
    unsigned long data = readBPMReg(dmdBus, module, addr);
    bASyncIn = data & 0x0800;
    bASyncOut = data & 0x0200;
    data &= 0xFF;
    if (data != 255)
    {
        cout << buf << eventNo << " = ";
        if (data < 160)
        {
            //int srcSlot = (data / 32);
            //int event = (data % 32);
            int srcSlot = (data / 16);
            int event = (data % 16);
            cout << "Slot" << srcSlot << "." << event;
        }
        else
        if (data < 192)
        {
            int event = data - 160;
            cout << "THMB." << event;
        }
        else
        if (data < 208)
        {
            int logicTbl = data - 192;
            cout << "LOG" << logicTbl;
        }
        else
        if (data < 224)
        {
            int logicTbl = data - 208;
            cout << "FAST_LOG" << logicTbl;
        }
        else
        if (data < 254)
        {
            int logicTbl = data - 224;
            cout << "SER_LOG" << logicTbl;
        }
        else
        if (data == 254)
        {
            cout << "STATIC_HIGH";
        }
        else
        {
            cout << "DISCONNECTED";
        }
        if (bASyncIn || bASyncOut)
        {
            cout << "[";
            if (bASyncIn)
            {
                cout << " ASYNC_IN ";
            }
            if (bASyncOut)
            {
                cout << " ASYNC_OUT ";
            }
            cout << "]";
        }
        cout << endl;
    }
}

unsigned long printRegisters(Core::RegisterBus & dmdBus, unsigned long module,
                             unsigned long page, unsigned long addr, unsigned long itemSize, 
                             unsigned long skipSize, unsigned long depth, bool bHeader)
{
    unsigned long data;
    writeBPMReg(dmdBus, module, PAGE_REG, page);
    if (bHeader)
    {
        // print header
        cout << "ADDR";
        for (unsigned long col = 0; col < itemSize; ++col)
        {
            cout << "\t+" << col * WORD_SIZE;
        }
        cout << endl;
    }
    // print contents
    cout << std::showbase << std::hex;// << std::setw (8);
    for (unsigned long row = 0; row < depth; ++row)
    {
        cout << addr;
        for (unsigned long col = 0; col < itemSize; ++col)
        {
            data = readBPMReg(dmdBus, module, addr);
            cout << "\t" << data;
            addr += WORD_SIZE;
        }
        cout << endl;
        addr += skipSize * WORD_SIZE;
    }
    cout << std::dec << std::noshowbase;
    writeBPMReg(dmdBus, module, PAGE_REG, 0);
    return addr;
}

int main(int argc, char *argv[])
{
    try
    {
        unsigned long module, slotCount, eventCount;
        if (argc > 1)
        {
            if (stricmp(argv[1], "thmb") == 0)
            {
                module = THMB_ID;
            }
            else
            {
                module = (unsigned long)atol(argv[1]);
                if (module > THMB_ID)
                {
                    module = 0;
                }
            }
        }
        else
        {
            module = 0;
        }
        if (module == THMB_ID)
        {
            slotCount = 4;
            eventCount = 15;
            cout << "****************THMB SETUP****************" << endl;
        }
        else
        {
            slotCount = 10;
            eventCount = 10;
            cout << "****************BPM " << module << " SETUP****************" << endl;       
        }
        CSCMessageDriverInterface *pMsgDrvIF = CSCMessageDriverInterface::getInstance();
        Core::InstrumentInfo const * instInfo(pMsgDrvIF->getInstInfoObj(DIBU_MODULE, DIBU_SLOT));
        Core::RegisterBus & dmdBus(instInfo->getInstr().getBus().getRegisterBus("DmdBus"));
        char buf[256];
        unsigned long addr;

        if (module == THMB_ID)
        {
            cout << "Fast logic Registers:" << endl;
            printRegisters(dmdBus, module, 1, 0x400, 1, 0, 15, true);
        }
        else
        {
            cout << "Delay Registers:" << endl;
            addr = printRegisters(dmdBus, module, 1, 0x200, 10, 0, 10, true);
            printRegisters(dmdBus, module, 1, addr, 15, 0, 1, false);

            cout << "Fast logic Registers:" << endl;
            printRegisters(dmdBus, module, 1, 0x400, 1, 0, 10, true);
        }

        cout << "Logic OR Table Registers:" << endl;
        printRegisters(dmdBus, module, 0, 0x400, 16, 0, 16, true);
        cout << endl;
        /*
        cout << "Logic AND Table Registers:" << endl;
        printRegisters(dmdBus, module, 0, 0x420, 8, 8, 16, true);
        cout << endl;
        */
        cout << "Connection Registers:" << endl;
        if (module == THMB_ID)
        {
            addr = printRegisters(dmdBus, module, 0, 0x200, 15, 0, 4, true);
            printRegisters(dmdBus, module, 0, addr, 6, 0, 1, false);
        }
        else
        {
            addr = printRegisters(dmdBus, module, 0, 0x200, 10, 0, 10, true);
            printRegisters(dmdBus, module, 0, addr, 15, 0, 1, false);
        }
        cout << endl;

        if (module != THMB_ID)
        {
            // read delays
            cout << "Event line delays:" << endl;
            unsigned long data;
            cout << "| SLOT\t| EL0\t| EL1\t| EL2\t| EL3\t| EL4\t| EL5\t| EL6\t| EL7\t| EL8\t| EL9\t| EL10\t| EL11\t| EL12\t| EL13\t| EL14\t|" << endl;
            writeBPMReg(dmdBus, module, PAGE_REG, 0x1);
            addr = 0x200;
            for (unsigned int slot = 0; slot < slotCount; slot++)
            {
                cout << "| " << slot << "\t|";
                for (unsigned int event = 0; event < eventCount; event++)
                {
                    data = readBPMReg(dmdBus, module, addr);
                    cout << data << "\t|";
                    addr += WORD_SIZE;
                }
                cout << endl;
            }
            cout << "| THMB\t|";
            for (int event = 0; event < 15; event++)
            {
                data = readBPMReg(dmdBus, module, addr);
                cout << data << "\t|";
                addr += WORD_SIZE;
            }
            cout << endl << endl;
            writeBPMReg(dmdBus, module, PAGE_REG, 0x0);
        }
        cout << "Fast Logic OR Tables:" << endl;
        showFastLogicTables(module, dmdBus, 0x400);
        cout << endl;

        cout << "Logic OR Tables:" << endl;
        showLogicTables(module, dmdBus, 0x400, "|");
        cout << endl;

        /*
        cout << "Logic AND Tables:" << endl;
        showLogicTables(module, dmdBus, 0x420, "&");
        cout << endl;
        */

        // show event line connections
        cout << "Event Line Connections:" << endl;
        unsigned long eventNo;
        addr = 0x200;
        for (unsigned int slot = 0; slot < slotCount; ++slot)
        {
/*
            if (module == THMB_ID)
            {
                sprintf(buf, "BPM%d.", slot);
            }
            else
*/
            {
                sprintf(buf, "Slot%d.", slot);
            }
            for (eventNo = 0; eventNo < eventCount; ++eventNo)
            {
                printConnectionData(module, dmdBus, addr, eventNo, buf);
                addr += WORD_SIZE;
            }
        }
        if (module == THMB_ID)
        {
            strcpy(buf, "DEBUG.");
            for (eventNo = 0; eventNo < 6; ++eventNo)
            {
                printConnectionData(module, dmdBus, addr, eventNo, buf);
                addr += WORD_SIZE;
            }
        }
        else
        {
            strcpy(buf, "THMB.");
            for (eventNo = 0; eventNo < 15; ++eventNo)
            {
                printConnectionData(module, dmdBus, addr, eventNo, buf);
                addr += WORD_SIZE;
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

    return 1;
}


/**
 *  Copyright(C) Credence Systems Corporation 2004
 *  All rights reserved.
 *  
 *  DPIN96ReaderWriterRT - low level RT library methods.
 *
 *  @author Gary L. Schaps
 *  @version 29Nov04
 *
 *  **********************************************************************
 *   Revision History
 *
 *   Date       Revision	Author		Description
 *   --------------------------------------------------------------------
 *   8/11/04	0.1		gschaps		created	
 *   3/20/05	0.2		gschaps		updated constructor
 *
 *  **********************************************************************
 */
//##ModelId=418ACA3C038D
#include "CSCRT_DPIN96ReaderWriterRT.h"
#include <iostream>
#include "dmd_addr_impl.h"
#include "DPIN96_BI.h"

#include "instrument_generic/generic/Instrument.h"       // LTXC::Core::Resource::Instrument
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"       // for Core::ThreadInfo

using namespace LTXC;


DPIN96ReaderWriterRT::DPIN96ReaderWriterRT(Core::InstrumentInfo const * instInfo) :
    m_pInstInfo(instInfo),
    m_dmdBus(instInfo->getInstr().getBus().getRegisterBus("DmdBus")),
    m_iRwiChnlsActive(0)
{

}

//##ModelId=418ACA3C0397
DPIN96ReaderWriterRT::~DPIN96ReaderWriterRT() {

}

//##ModelId=418ACA3C0398
void
DPIN96ReaderWriterRT::K2write(unsigned int section, RtAddress Reg, unsigned int data)
{
    uintptr_t reg = reinterpret_cast<uintptr_t>(Reg);	// 32_to_64_porting
    struct RegisterDesc* pOldReg=m_pReg;

    if (reg >= NUM_RtAddress){
        CSCErrorInvalidParam e("CSCDPIN96ReaderWriterRT::K2write() - invalid register address.");
        e.setFormattedMessage(e.getFormat(), " invalid register address.");
        THROW_FORMAT(e);
    }
    if (section > K_MAXSECTION) {
        CSCErrorInvalidParam e("CSCDPIN96ReaderWriterRT::K2write() - section exceeds upper limit.");
        e.setFormattedMessage(e.getFormat(), " section exceeds upper limit.");
        THROW_FORMAT(e);
    }
    m_pReg = &datamap[reg];
    if (m_pReg->bitfield)
    {
    	// Read-modify write
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus( m_dmdBus );
        reg.write(BI_PAGE, SetupPageSel(section));
        unsigned int writeData = reg.read(m_pReg->address);
        writeData &= ~(m_pReg->mask);
        writeData |= ((data<<(m_pReg->lsb)) & (m_pReg->mask));
        reg.write(m_pReg->address, writeData);
    }
    else
    {
        /*
         * Workaround for the 2p5 write enable glitch:
         * If the current vpin has channels enabled then all omni registers
         * must be read before being written. If not some 2p5 registers
         * may become corrupted. Their write enable lines will glitch
         * during the write latching in data. Which registers are corrupted
         * varies from die to die. Depends on the process, layout, and skew
         * between the clocks.
         */

        if (m_iRwiChnlsActive && RtIsOmniSection(section))
        {
            struct RegisterDesc* poldreg=m_pReg;
            m_pReg = 0;
            KdummyRead(section,poldreg->address);
            m_pReg=poldreg;
        }

		// Regular write
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus( m_dmdBus );
        reg.write(BI_PAGE, SetupPageSel(section));
        reg.write(m_pReg->address, data);
    }
    m_pReg=pOldReg;
}

//##ModelId=418ACA3C03AA
void
DPIN96ReaderWriterRT::K2writeOffset(unsigned int section, RtAddress Reg, unsigned int offset, unsigned int data)
{
    uintptr_t reg = (uintptr_t)Reg;
    struct RegisterDesc* pOldReg=m_pReg;
    if (reg >= NUM_RtAddress){
        CSCErrorInvalidParam e("CSCDPIN96ReaderWriterRT::K2writeOffset() - RtAddress exceeds upper limit.");
        e.setFormattedMessage(e.getFormat(), " RtAddress exceeds upper limit.");
        THROW_FORMAT(e);
    }
    m_pReg = &datamap[reg];
    if (offset >= m_pReg->size){
        CSCErrorInvalidParam e("CSCDPIN96ReaderWriterRT::K2writeOffset() - offset exceeds register size.");
        e.setFormattedMessage(e.getFormat(), " offset exceeds register size.");
        THROW_FORMAT(e);
    }

    if (m_pReg->bitfield)
        KmodifyWrite(section,m_pReg->address+(offset<<DB_TO_PCI_ADDR),
        m_pReg->mask,data<<(m_pReg->lsb));
    else
        Kwrite(section,m_pReg->address+(offset<<DB_TO_PCI_ADDR),data);
    m_pReg=pOldReg;
}

//##ModelId=418ACA3C03D2
void 
DPIN96ReaderWriterRT::KmodifyWrite(unsigned int section, unsigned int offset, unsigned int mask, unsigned int data)
{
    /*
     * Get the tester address
     */
    if (section > K_MAXSECTION){
        CSCErrorInvalidParam e("CSCDPIN96ReaderWriterRT::K2modifyWrite() - section exceeds upper limit.");
        e.setFormattedMessage(e.getFormat(), " section exceeds upper limit.");
        THROW_FORMAT(e);
    }

    Cmd_RMWrite(section, offset, mask, (unsigned int*) &data);  
    return;
}

//##ModelId=418ACA3C03BF
void
DPIN96ReaderWriterRT::Kwrite(unsigned int section, unsigned int offset, unsigned int data)
{
    /*
     * Get the tester address
     */
    if (section > K_MAXSECTION) {
        CSCErrorInvalidParam e("CSCDPIN96ReaderWriterRT::Kwrite() - section exceeds upper limit.");
        e.setFormattedMessage(e.getFormat(), " section exceeds upper limit.");
        THROW_FORMAT(e);
    }

    /*
     * Workaround for the 2p5 write enable glitch:
     * If the current vpin has channels enabled then all omni registers
     * must be read before being written. If not some 2p5 registers
     * may become corrupted. Their write enable lines will glitch
     * during the write latching in data. Which registers are corrupted
     * varies from die to die. Depends on the process, layout, and skew
     * between the clocks.
     */

    if (m_iRwiChnlsActive && RtIsOmniSection(section))
    {
        struct RegisterDesc* pOldReg=m_pReg;
        m_pReg = 0;
        KdummyRead(section,offset);
        m_pReg=pOldReg;
    }

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );
    reg.write(BI_PAGE, SetupPageSel(section));
    reg.write(offset, data);
    return;
}

//##ModelId=418ACA3C03E6
void 
DPIN96ReaderWriterRT::K2burstwrite(unsigned int section, RtAddress Reg, unsigned int offset,
    unsigned int nElements, unsigned int* pData)
{
    uintptr_t reg = reinterpret_cast<uintptr_t>(Reg);	// 32_to_64_porting
    unsigned int i;
    struct RegisterDesc* pOldReg = m_pReg;

    if (RtSectionCheck(section) == false){
        CSCErrorInvalidParam e("CSCDPIN96ReaderWriterRT::K2burstwrite() - invalid section.");
        e.setFormattedMessage(e.getFormat(), " invalid section.");
        THROW_FORMAT(e);
    }

    if (reg>=NUM_RtAddress){
        CSCErrorInvalidParam e("CSCDPIN96ReaderWriterRT::K2burstwrite() - invalid RT address.");
        e.setFormattedMessage(e.getFormat(), " invalid RT address.");
        THROW_FORMAT(e);
    }
    m_pReg = &datamap[reg];
    if (offset+nElements > m_pReg->size){
        CSCErrorInvalidParam e("CSCDPIN96ReaderWriterRT::K2burstwrite() - invalid offset or nElements.");
        e.setFormattedMessage(e.getFormat(), " invalid offset or nElements.");
        THROW_FORMAT(e);
    }

   /*
    * Short sequences or registers which don't support burst write
    * default back to K2writeOffset.
    */
    if (nElements<2 || m_pReg->noburstwrite)
    {
        for (i=0; i<nElements; i++)
            K2writeOffset(section, Reg, offset+i, pData[i]);
        m_pReg=pOldReg;
        return;
    }

   /*
    * Workaround for Omni 2p5 write enable glitch:
    * If writing to the omni and the active vpin enables one or more
    * channels then a read must be done the write. If the address being written 
    * is a central register a read is needed before the burst. For channel
    * registers a read is needed before each write. This makes a burst
    * impossible.
    */
    if (m_iRwiChnlsActive && RtIsOmniSection(section))
    {
        if (m_pReg->chnl)
        {
            for (i=0; i<nElements; i++)
                K2writeOffset(section, Reg, offset+i, pData[i]);
            m_pReg=pOldReg;
            return;
        }
        else
        {
            /* read before the burst */
            K2dummyReadOffset(section, Reg, offset);
        }
    }
    Cmd_BurstWrite(section, m_pReg->address+(offset<<DB_TO_PCI_ADDR), nElements,
        (unsigned int *) pData);

    m_pReg=pOldReg;
}

//##ModelId=418ACA3D0030
void
DPIN96ReaderWriterRT::KdummyRead(unsigned int section, unsigned int offset)
{
    m_bDummyRead=true;
    Kread(section, offset);
    m_bDummyRead=false;
}

//##ModelId=418ACA3D0013
unsigned int 
DPIN96ReaderWriterRT::Kread(unsigned int section, unsigned int offset)
{
    unsigned int rdval;
    Cmd_Read(section, offset, (unsigned int *) &rdval, sizeof(unsigned int));
    return ((unsigned int) rdval);
}

//##ModelId=418ACA3D008B
unsigned int
DPIN96ReaderWriterRT::Cmd_RMWrite(unsigned int section, unsigned int Addr,
    unsigned int mask, unsigned int* pData)
{
    char size= sizeof(*pData );
    unsigned int tempData(0);
    switch (size) {
    case sizeof(unsigned char):
        tempData = (unsigned char) *pData; //temp value
        break;
    case sizeof(unsigned short):
        tempData = (unsigned short) *pData; //temp value
        break;
    case sizeof(unsigned int):
        tempData = (unsigned int) *pData; //temp value
        break;
    default:
        CSCErrorInvalidParam e("CSCDPIN96ReaderWriterRT::Cmd_RMWrite() - invalid data size.");
        e.setFormattedMessage(e.getFormat(), " invalid data size.");
        THROW_FORMAT(e);
    }

    // change each caller to use XDB register *.h file as they call the writeDPIN96Reg directly
    // pageSel is not need with the new *.h file
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );
    reg.write(BI_PAGE, SetupPageSel(section));
    unsigned int writeData = reg.read(Addr);
    writeData &= ~mask;
    writeData |= (tempData & mask);
    reg.write(Addr, writeData);

    return 0; // signature for write cmd
}

//##ModelId=418ACA3D00BC
unsigned int
DPIN96ReaderWriterRT::Cmd_Read(unsigned int section, unsigned int Addr,
    unsigned int* Data, char size)
{ 
    // change each caller to use XDB register *.h file as they call the readDPIN96Reg directly
    // pageSel is not need with the new *.h file

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );
    reg.write(BI_PAGE, SetupPageSel(section));
    unsigned int readData = reg.read(Addr);

    switch (size) {
    case sizeof(unsigned char):
        * Data = * (unsigned char*) &readData;
        break;
    case sizeof(unsigned short):
        * Data = * (unsigned short *) &readData;
        break;
    case sizeof(unsigned int):
        * Data = * (unsigned int *) &readData;
        break;
    default:
        CSCErrorInvalidParam e("CSCDPIN96ReaderWriterRT::Cmd_Read() - invalid data size.");
        e.setFormattedMessage(e.getFormat(), " invalid data size.");
        THROW_FORMAT(e);
    }
    return 1; // signature for read cmd
}

//##ModelId=418ACA3D00EE
unsigned int
DPIN96ReaderWriterRT::RtIsOmniSection(unsigned int section)
{
    if (RtSectionCheck(section) == false){
        CSCErrorInvalidParam e("CSCDPIN96ReaderWriterRT::RtIsOmniSection() - invalid section.");
        e.setFormattedMessage(e.getFormat(), " invalid section.");
        THROW_FORMAT(e);
    }
    return rtSectionInfo[section].bIncludesOmni;
}

//##ModelId=418ACA3D004E
void
DPIN96ReaderWriterRT::K2burstread(unsigned int section, RtAddress Reg, unsigned int offset,
    unsigned int nElements, unsigned int* pResult)
{
    unsigned int i;
    //FILE *pSave;
    uintptr_t reg = reinterpret_cast<uintptr_t>(Reg);	// 32_to_64_porting
    struct RegisterDesc* pOldReg = m_pReg;

    if (RtSectionCheck(section) == false){
        CSCErrorInvalidParam e("CSCDPIN96ReaderWriterRT::K2burstread() - invalid section.");
        e.setFormattedMessage(e.getFormat(), " invalid section.");
        THROW_FORMAT(e);
    }
    if (reg>=NUM_RtAddress){
        CSCErrorInvalidParam e("CSCDPIN96ReaderWriterRT::K2burstread() - invalid RT address.");
        e.setFormattedMessage(e.getFormat(), " invalid RT address.");
        THROW_FORMAT(e);
    }
    m_pReg = &datamap[reg];
    if (offset+nElements > m_pReg->size){
        CSCErrorInvalidParam e("CSCDPIN96ReaderWriterRT::K2burstread() - invalid offset or nElements.");
        e.setFormattedMessage(e.getFormat(), " invalid offset or nElements.");
        THROW_FORMAT(e);
    }

    /*
     * Short sequences or registers which don't support burst read
     * default back to K2readOffset
     */
    if (nElements<2 || m_pReg->noburstread)
    {
        for (i=0; i<nElements; i++)
            pResult[i] = K2readOffset(section,Reg,offset+i);
	m_pReg=pOldReg;
        return;
    } else {
        Cmd_BurstRead(section, m_pReg->address+(offset<<DB_TO_PCI_ADDR),
            nElements, (unsigned int*)pResult);
        for (i=0; i<nElements; i++)
            pResult[i] &= m_pReg->mask;
    }
    m_pReg=pOldReg;
}

//##ModelId=418ACA3D0063
unsigned int
DPIN96ReaderWriterRT::K2readOffset(unsigned int section, RtAddress Reg, unsigned int offset)
{
    unsigned int value;
    struct RegisterDesc* pOldReg = m_pReg;
    uintptr_t reg = reinterpret_cast<uintptr_t>(Reg);	// 32_to_64_porting

    if (reg >= NUM_RtAddress){
        CSCErrorInvalidParam e("CSCDPIN96ReaderWriterRT::K2readOffset() - invalid register address.");
        e.setFormattedMessage(e.getFormat(), " invalid register address.");
        THROW_FORMAT(e);
    }
    m_pReg = &datamap[reg];
    if (offset >= m_pReg->size){
        CSCErrorInvalidParam e("CSCDPIN96ReaderWriterRT::K2readOffset() - invalid register offset.");
        e.setFormattedMessage(e.getFormat(), " invalid register offset.");
        THROW_FORMAT(e);
    }

    value = Kread(section,m_pReg->address+(offset<<DB_TO_PCI_ADDR));
    if (m_pReg->bitfield){
        value = (value&(m_pReg->mask)) >> (m_pReg->lsb);
    }else{
        value = value&(m_pReg->mask);
    }
#ifdef OLD_DEBUG
    if (g_kreadTrace)
    {
        /* example: read OMNI0:history_ram+3 = 0x15330 */
        printf("read %s:%s+%d = 0x%X\n",
        RtGetSectionName(section),
        pReg->name,
        offset,
	value
        );
    }
#endif
    m_pReg=pOldReg;
    return value;
}

// 32_to_64_porting
//##ModelId=418ACA3D0077
unsigned int
DPIN96ReaderWriterRT::Cmd_BurstRead(unsigned int section, unsigned int address,
    unsigned int nElements, unsigned int* pData)
{
    // change each caller to use XDB register *.h file as they call the readDPIN96Reg directly
    // pageSel is not need with the new *.h file
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );
    reg.write(BI_PAGE, SetupPageSel(section));
    Cosmos::ArrayOfInt data((int*) pData, nElements, false);
    //reg.postMemBlkRead(address, data);
    for(int i(0); i < data.size(); ++i)
        data[i] = reg.read(address + i*4);

    return 1; // signature for read cmd
}

//##ModelId=418ACA3D0026
unsigned int
DPIN96ReaderWriterRT::K2read(unsigned int section, RtAddress Reg)
{
    unsigned int value;
    struct RegisterDesc* pOldReg=m_pReg;
    uintptr_t reg = reinterpret_cast<uintptr_t>(Reg);	// 32_to_64_porting

    if (reg >= NUM_RtAddress){
        CSCErrorInvalidParam e("CSCDPIN96ReaderWriterRT::K2read() - invalid register address.");
        e.setFormattedMessage(e.getFormat(), " invalid register address.");
        THROW_FORMAT(e);
    }
    m_pReg = &datamap[reg];
    value = Kread(section, m_pReg->address);
    if (m_pReg->bitfield)
        value = (value&(m_pReg->mask)) >> (m_pReg->lsb);
    else
        /* ze'ev may want this mask omitted */
        value = value&(m_pReg->mask);

#ifdef OLD_DEBUG
    if (g_kreadTrace)
    {
        /* example: read OMNI0:history_ram = 0x15330 */
        printf("read %s:%s = 0x%X\n",
            RtGetSectionName(section),
            m_pReg->name,
            value
        );
    }
#endif
    m_pReg=pOldReg;
    return value;
}

//##ModelId=41DDCAAE028D
unsigned int
DPIN96ReaderWriterRT::K2maskRead(unsigned int section, RtAddress reg, unsigned int mask)
{
    return K2read(section,reg)&mask;
}

unsigned int
DPIN96ReaderWriterRT::Cmd_BurstWrite(unsigned int section, unsigned int address, unsigned int nElements,
      unsigned int* pData)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );
    reg.write(BI_PAGE, SetupPageSel(section));
    Cosmos::ArrayOfInt data((int*) pData, nElements, false);
    //reg.postMemBlkWrite(address, data);
    for(int i(0); i < data.size(); ++i)
        reg.write(address + i*4, data[i]);

    return 0; // signature for write command
}

void
DPIN96ReaderWriterRT::K2dummyReadOffset(unsigned int section, RtAddress reg, unsigned int offset)
{
    m_bDummyRead=TRUE;
    K2readOffset(section,reg,offset);
    m_bDummyRead=FALSE;
}

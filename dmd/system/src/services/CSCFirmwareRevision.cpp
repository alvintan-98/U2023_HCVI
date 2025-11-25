//**************************************************************
//
//  Revision Information:
//
//  $Revision:  0.1$
//  $Date:  06/28/05 10:15p $
//  $Author:    rtai$
//
//**************************************************************
//
//  $Workfile:   CSCFirmwareRevision.cpp $
//
//--------------------------------------------------------------
//
//  Copyright(C) Credence Systems Inc., 2003
//
//  Version:    1.0
//
//  Date:       06/28/05
//
//  Author:     Regine Tai
//
//  Description:  This class retrieves firmware revision from all
//                instrument and stores the information in the
//                CSCTHConfigMap class. 
//
//--------------------------------------------------------------

#include "CSCFirmwareRevision.h"
#include "Dps16OpRegDef.h"
#include "dmd_addr.h"
#include "CDPIN96RegDef.h"
#include "DIBUType.h"
#include "UtilImpl.h"

#include "CSCHDVIRegDef.h"
#include "testerbus/manager/TesterBusIf.h"

using namespace std;
using namespace csc;


CSCFirmwareRevision * CSCFirmwareRevision::m_pFirmwareRevision = 0;

CSCFirmwareRevision* CSCFirmwareRevision::getInstance()
{
   if (m_pFirmwareRevision == 0) {
      m_pFirmwareRevision = new CSCFirmwareRevision();
   }
   return m_pFirmwareRevision;
}

CSCFirmwareRevision::CSCFirmwareRevision()
{
    m_THConfig = CSCTHConfigMap::getInstance();
    m_DrvIf = CSCMessageDriverInterface::getInstance();
}


CSCFirmwareRevision::~CSCFirmwareRevision()
{
}



void CSCFirmwareRevision::setFwRevToTHConfig() 
{
    CSCTHConfigMap::SlotConfigTable slotConfigMaps;
    m_DrvIf->getTestHeadConfig(slotConfigMaps);
    for (CSCTHConfigMap::SlotConfigTable::iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
       CSCTHConfigMap::SlotConfigMap &entry = itr->second;
       switch (entry.get_m_instrumentType()) {
       case csc::keInstrumentType_DPS16: 
           retrieveFwRevFromDPS16(entry);
           break;
       case csc::keInstrumentType_DPin96:
           retrieveFwRevFromDPIN96(entry);
           break;
       case csc::keInstrumentType_VIS16:
           retrieveFwRevFromVIS16(entry);
           break;   
	   case csc::keInstrumentType_MULTI_WAVE:
		   retrieveFwRevFromMULTI_WAVE(entry);
		   break;  
       case csc::keInstrumentType_DIBU:
           retrieveFwRevFromDIBU(entry);
           break;     
       case csc::keInstrumentType_HDVI:
           retrieveFwRevFromHDVI(entry);
           break;     
       default:
           break;
       }
    }
}

void CSCFirmwareRevision::retrieveFwRevFromDPS16(CSCTHConfigMap::SlotConfigMap  &entry) 
{
    csc::UINT32 regVal, data, rev, ver, build;

    char revStr[128];
    int slot = entry.get_m_slot();

    regVal = m_DrvIf->readData(slot, dps16::dpsRArrayRevReg);
    ver = ((regVal >> 8) & 0xFF );  // board version  bit 8..15
    //entry.set_m_instrumentVer(ver);
    rev = ((regVal >> 0) & 0xFF );  // board revision  bit 0..7
    //entry.set_m_instrumentRev(rev);
    build = ((regVal >> 29) & 0x7 );  // firmware revision  bit 28..31
    sprintf(revStr, "%3u.%3u.%3u", rev, ver, build);
    entry.set_m_FW_Rev("BI", revStr);

    // wait until message fifo clear
    int maxLoops = 100000;
    int l = 0;

    data = 1;
    while (data && (l++ < maxLoops)) {
        data = m_DrvIf->readData(slot, dps16::dpsRSequencerReadBackReg);
        CSCUtilImpl::DMD_wait(0.000002);
    }
    if ((l > maxLoops) && (data != 0)) {
        CSCErrorHardwareFailureException e("CSCFirmwareRevision::retrieveFwRevFromDPS16() - time out");
        e.setFormattedMessage(e.getFormat(), " DPS16 sequencer is busy");
        THROW_FORMAT(e); 
    }

    // read Command Serializer U112 revision
    m_DrvIf->writeData(slot, dps16::dpsWCmdReadSerializer, 0);
    CSCUtilImpl::DMD_wait(0.00001);
    regVal = m_DrvIf->readData(slot, dps16::dpsRCmdReadResultSerializer);
    rev = (regVal >> 12) & 0xF;  // firmware revision  
    ver = (regVal >> 8)  & 0xF;  // firmware version  
    build = regVal & 0xFF;        // firmware build  
    sprintf(revStr, "%3u.%3u.%3u", rev, ver, build);
    entry.set_m_FW_Rev("IC", revStr);        

}

void CSCFirmwareRevision::retrieveFwRevFromVIS16(CSCTHConfigMap::SlotConfigMap  &entry) 
{
    
    csc::UINT32 regVal, rev, ver;
    //csc::UINT32 CHVersionReg = 0x180034;
    csc::UINT32 BI_VerRevReg = 0x34;
    csc::UINT32 IC_VerRevReg = 0x180034;
    csc::UINT32 LS_VerRevReg = 0x178034;
    csc::UINT32 BI_buildReg = 0xec;
    csc::UINT32 IC_buildReg = 0x1800ec;
    csc::UINT32 LS_buildReg = 0x1780ec;


    char revStr[128];
    
    int slot = entry.get_m_slot();

    // set VIS16 board version & revision
    //regVal = m_DrvIf->readData(slot, vis16::BoardVersionReg);
	
	m_DrvIf->writeData(slot, BI_VerRevReg, 0);
    regVal = m_DrvIf->readData(slot, BI_VerRevReg);
    rev = ((regVal >> 8) & 0xFF );  // board revision  bit 8..15
    ver = ((regVal >> 0) & 0xFF );  // board version  bit 0..7
	
    // set BI FPGA Rev
    regVal = m_DrvIf->readData(slot, BI_buildReg);
    sprintf(revStr, "%3u.%3u.%3u", rev, ver, regVal & 0xFFFF);
    entry.set_m_FW_Rev("BI", revStr);

	m_DrvIf->writeData(slot, BI_VerRevReg, 0);

    // set Level Shift FPGA Rev
	m_DrvIf->writeData(slot, LS_VerRevReg, 0);
	CSCUtilImpl::DMD_wait(10E-6);
    regVal = m_DrvIf->readData(slot, LS_VerRevReg);
    rev = ((regVal >> 8) & 0xFF );  // board revision  bit 8..15
    ver = ((regVal >> 0) & 0xFF );  // board version  bit 0..7
    regVal = m_DrvIf->readData(slot, LS_buildReg);
    sprintf(revStr, "%3u.%3u.%3u", rev, ver, regVal & 0xFFFF);
    entry.set_m_FW_Rev("LS", revStr);

	m_DrvIf->writeData(slot, LS_VerRevReg, 0);

    // set IC Channel FPGA Rev
	m_DrvIf->writeData(slot, IC_VerRevReg, 0);
	CSCUtilImpl::DMD_wait(10E-6);
    regVal = m_DrvIf->readData(slot, IC_VerRevReg);
    rev = ((regVal >> 8) & 0xFF );  // board revision  bit 8..15
    ver = ((regVal >> 0) & 0xFF );  // board version  bit 0..7
    regVal = m_DrvIf->readData(slot, IC_buildReg);
    sprintf(revStr, "%3u.%3u.%3u", rev, ver, regVal & 0xFFFF);
    entry.set_m_FW_Rev("IC", revStr);

    m_DrvIf->writeData(slot, IC_VerRevReg, 0);
    CSCUtilImpl::DMD_wait(10E-6);
}

void CSCFirmwareRevision::retrieveFwRevFromMULTI_WAVE(CSCTHConfigMap::SlotConfigMap  &entry)
{
	csc::UINT32 regVal, rev, ver;

    csc::UINT32 BI_VerRevReg;
    csc::UINT32 IC_VerRevReg = 0x40034;
    csc::UINT32 MW_BoardVersionReg = 0x30;
	
	char revStr[128];
    int slot = entry.get_m_slot();
	
	unsigned int boardVersion;
	
	boardVersion = m_DrvIf->readData(slot, MW_BoardVersionReg);
	
	boardVersion &= 0xff;
	if(boardVersion < 3)
	{
		BI_VerRevReg = 0x34;
	}
	else
	{
		BI_VerRevReg = 0x1034;
	}

    // set MULTI_WAVE board version & revision

   	m_DrvIf->writeData(slot, BI_VerRevReg, 0);
    regVal = m_DrvIf->readData(slot, BI_VerRevReg);
	
    rev = ((regVal >> 8) & 0xFF );  // board revision  bit 8..15
    ver = ((regVal >> 0) & 0xFF );  // board version  bit 0..7
	
    // set BI FPGA Rev
    m_DrvIf->writeData(slot, BI_VerRevReg, 1);
    regVal = m_DrvIf->readData(slot, BI_VerRevReg);
	
    sprintf(revStr, "%3u.%3u.%3u", rev, ver, regVal & 0xFFFF);
    entry.set_m_FW_Rev("BI", revStr);
	
	m_DrvIf->writeData(slot, BI_VerRevReg, 0);

    // set IC Channel FPGA Rev
	
	m_DrvIf->writeData(slot, IC_VerRevReg, 0);
	CSCUtilImpl::DMD_wait(10E-6);
    regVal = m_DrvIf->readData(slot, IC_VerRevReg);
	
    rev = ((regVal >> 8) & 0xFF );  // board revision  bit 8..15
    ver = ((regVal >> 0) & 0xFF );  // board version  bit 0..7
	
    m_DrvIf->writeData(slot, IC_VerRevReg, 1);
	CSCUtilImpl::DMD_wait(10E-6);
    regVal = m_DrvIf->readData(slot, IC_VerRevReg);
	
    sprintf(revStr, "%3u.%3u.%3u", rev, ver, regVal & 0xFFFF);
	entry.set_m_FW_Rev("IC", revStr);
	
	m_DrvIf->writeData(slot, IC_VerRevReg, 0);
	CSCUtilImpl::DMD_wait(10E-6);
}

void CSCFirmwareRevision::retrieveFwRevFromDPIN96(CSCTHConfigMap::SlotConfigMap  &entry) 
{
    UINT32 uiData  = 0;
    UINT32 uiRev   = 0;
    UINT32 uiVer   = 0;
    UINT32 uiBuild = 0;
    int slot = entry.get_m_slot();

    // read BI FW Rev
    UINT32 data= 0x0;
    UINT32 addr= A_BI_FW_REV;
    UINT32 page= dpin96::Page_IC_0;
    data = m_DrvIf->readData(slot, addr, page);
    uiData = data & M_BI_FW_REV;        
    uiRev   = (uiData >> 16 ) & 0xFF;
    uiVer   = (uiData >>  8 ) & 0xFF;
    uiBuild = uiData & 0xFF;    
    string revStr;
    char rev[128];
    
    // set BI FW Rev to THConfig
    sprintf(rev, "%3u.%3u.%3u", uiRev, uiVer, uiBuild); 
    revStr = rev;
    entry.set_m_FW_Rev("BI", revStr);

    
    // read IC FW Rev
    data= 0x0;
    addr= A_IC_FW_REV;
    page= dpin96::Page_IC_0;
    data = m_DrvIf->readData(slot, addr, page);
    uiData = data & M_IC_FW_REV;        
    uiRev   = (uiData >> 16 ) & 0xFF;
    uiVer   = (uiData >>  8 ) & 0xFF;
    uiBuild = uiData & 0xFF;
    
    // set IC FW Rev to THConfig
    sprintf(rev, "%3u.%3u.%3u", uiRev, uiVer, uiBuild); 
    revStr = rev;
    entry.set_m_FW_Rev("IC", revStr);

    // read MC0 FW Rev
    data= 0x0;
    addr= A_MC_FW_REV;
    page= dpin96::Page_MemCtrl_0;
    data = m_DrvIf->readData(slot, addr, page);
    uiData= data & M_MC_FW_REV;
    uiRev   = (uiData >> 16 ) & 0xFF;
    uiVer   = (uiData >>  8 ) & 0xFF;
    uiBuild = uiData & 0xFF;
    
    // set MC FW Rev to THConfig
    sprintf(rev, "%3u.%3u.%3u", uiRev, uiVer, uiBuild); 
    revStr = rev;
    entry.set_m_FW_Rev("MC0", revStr);

    // read MC1 FW Rev
    data= 0x0;
    addr= A_MC_FW_REV;
    page= dpin96::Page_MemCtrl_1;
    data = m_DrvIf->readData(slot, addr, page);
    uiData= data & M_MC_FW_REV;
    uiRev   = (uiData >> 16 ) & 0xFF;
    uiVer   = (uiData >>  8 ) & 0xFF;
    uiBuild = uiData & 0xFF;
    
    // set MC FW Rev to THConfig
    sprintf(rev, "%3u.%3u.%3u", uiRev, uiVer, uiBuild); 
    revStr = rev;
    entry.set_m_FW_Rev("MC1", revStr);

}

void CSCFirmwareRevision::retrieveFwRevFromDIBU(CSCTHConfigMap::SlotConfigMap  &entry) 
{
    csc::UINT32 regVal, rev, ver, build;
    
    const csc::UINT32 DIBU_BI_VerReg = 0x0004;
    const csc::UINT32 DIBU_IC_VerReg = 0x1C0000;

    char revStr[128];
    int slot = entry.get_m_slot();

    regVal = m_DrvIf->readData(slot, DIBU_BI_VerReg);
    rev = ((regVal >> 16) & 0xFF );  // revision
    ver = ((regVal >> 8) & 0xFF );   // version
    build = (regVal & 0xFF );     // build
    sprintf(revStr, "%3u.%3u.%3u", rev, ver, build);
    entry.set_m_FW_Rev("BI", revStr);

    regVal = m_DrvIf->readData(slot, DIBU_IC_VerReg);
    rev = ((regVal >> 16) & 0xFF );  // revision
    ver = ((regVal >> 8) & 0xFF );   // version
    build = (regVal & 0xFF );     // build
    sprintf(revStr, "%3u.%3u.%3u", rev, ver, build);
    entry.set_m_FW_Rev("IC", revStr);        

}

std::string CSCFirmwareRevision::getBpmVersion(unsigned int module)
{
    string version = "";
    char revStr[128];
    unsigned int rev = 0, ver = 0, build = 0;
    unsigned int verInfo;
    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(m_THConfig->getConfigTable());
    int slot = translator.physicalCageSlot2systemSlot(module, 9); // use its bucket's dibu
    CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.find(slot));
    if (itr != slotConfigMaps.end() && itr->second.get_m_instrumentType() == keInstrumentType_DIBU) {
        CSC::Services::Dibu::DIBUCardImp dibu(itr->second.get_m_instInfoPtr(), slot, "");
        if (dibu.getBpmVersionInfo(module, verInfo)) {
            build = verInfo & 0xF;
            ver = (verInfo >> 8) & 0xFF;
            rev = (verInfo >> 16) & 0xF;
            sprintf(revStr, "%3u.%3u.%3u", rev, ver, build);
            version = revStr;
        }
    }
    return version;
}

std::string CSCFirmwareRevision::getThmbVersion()
{
    string version="";
    {  // if Bus based, then return, THMB is only for Star Based BPM
        return version;
    }
    // SPR137877: Unison does not support Star backplane -- Star-specific code deleted.
}


void CSCFirmwareRevision::retrieveFwRevFromHDVI(CSCTHConfigMap::SlotConfigMap  &entry)
{
    csc::UINT32 regVal, rev, ver, build;

    char revStr[128];
    char blankStr[128];
    int slot = entry.get_m_slot();
    
    regVal = m_DrvIf->readData(slot, CSCHDVI::REGDEF::CSCHDVI_BI_FWRevision);
    rev = ((regVal >> 16) & 0xFF );  // revision
    ver = ((regVal >> 8) & 0xFF );   // version
    build = (regVal & 0xFF );     // build
    sprintf(revStr, "%3u.%3u.%3u", rev, ver, build);
    entry.set_m_FW_Rev("BI", revStr);
    
    regVal = m_DrvIf->readData(slot, CSCHDVI::REGDEF::CSCHDVI_IC_FPGARevision);
    csc::UINT32 srev =  (regVal       & 0xFF    ); // sub revision
    csc::UINT32 frev = ((regVal >> 8) & 0xFFFFF ); // final revision

    /* CR #128676 - Ignore the HW Rev. part of the FW so that it is the same on all HW rev's.
                    I'm leaving in the register read in case it is necessary for sequence reasons.
                    The extra sprintf is there so that the compiler doesn't "Warn not used".
    */
    csc::UINT32 hrev = ((regVal >> 28)& 0xF     ); // hardware revision
    sprintf(blankStr, "%3u", hrev);
    sprintf(revStr, "    %3u.%3u", frev, srev);  // CR 128676 ignore the hrev
    entry.set_m_FW_Rev("IC", revStr);
}


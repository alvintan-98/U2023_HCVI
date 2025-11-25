//
// Copyright (C) LTX-Credence 2010
//               ALL RIGHTS RESERVED
//
// Module: DMD_PatternLV.cpp
// Created: Oct 22, 2010
// Description:
//


#include "DMD_Pattern.h"

#if !defined(STAND_ALONE)
#include "EV_Attr.hxx"
#include "DMD_PatternExec.h"
#include "DMD_BurstLoader.h"
#endif

#if !defined(STAND_ALONE)
#include "CInstrumentManager.h"
#include "CSCDPIN96PVB.h"
#include "CSCDPIN96PVS.h"
#include "CSCDPIN96SVB.h"
#include "CSCDPIN96SVS.h"
#include "CRCCalc.h"
#include <map>                               //    STL vector class
#include <vector>                            //    STL vector class
#include <iostream>
#include <sstream>
#include <iomanip>
#include "dmd_addr.h"
#include "instrument_generic/generic/Instrument.h" // LTXC::Core::Instrument
#include "instrument_generic/generic/InstrumentBusSM.h"

extern bool LtxSoftwareUnitTest;

#endif // !defined(STAND_ALONE)

using namespace LTXC;

const char* ev_Indent (int indent);

//HELP! these constants are defined in WSVectorDataStorage.hxx.  How do we get to them here???
//These belong in UTL_Common..

int64_t WS_VEC_TYPE_SCAN =      0x0800000000000000LL;
int64_t WS_BACKGROUND_CHANGE =  0x0400000000000000LL;
int64_t WS_BACKGROUND_MASK =  0x000000FFFFF00000LL;
int64_t WS_SCAN_OFFSET_MASK  = 0x00000000000FFFFFLL;
#define WS_BACKGROUND_SHIFT  20

static int staticDebug = 0;
static int staticPrintAddrOnly = 0;


DMDRevNumber::
DMDRevNumber():
    TSRevNumber()
    
{
    InitializeRevisionChangeData();
    InitializeSectionRevisions(DMD_LastSectId, DMD_LastBlockSecId);
    UpdateReleaseSectionRevisions();

}

DMDRevNumber::
~DMDRevNumber()
    
{
}


void DMDRevNumber::
InitializeRevisionChangeData()

{

    // Add revision change data following this, for example if revision is now 1 because DMD_WS_GLOBAL_DATA changed to 
    // section revision 1, the following revChangeDefs code would be added: Note each new revision will add an entry
    // to the revChangeDefs data (see the SetupRevisionDataForWrite for more examples).

    /*
    TSRevChangeData changeData(1);                                                                      // new revision number is 1
    changeData.GetSectionChanges().push_back(TSsectChangeData(DMD_GLobalData, TSGlobalSection, 1));     // caused by change in DMD_GLobalData to changing to section revision 1
    revChangeDefs.push_back(changeData);
    */

}

void DMDRevNumber::
ClearFileRevisions()
{
    filePatRevision = 0;
    fileBlockSectionRevs.clear();
    fileSectionRevs.clear();
    fileBlockSectionRevs.resize(DMD_LastBlockSecId, 0);
    fileSectionRevs.resize(DMD_LastSectId, 0);
}


// Setup revision number info for unit test for writing the upf file (unit test API)
void DMD_PatternLV::
SetupRevisionDataForWrite(int revNumber)
{
    std::vector<TSRevChangeData> revChangeDefs;
    std::set<int> blkSectUsed;
    std::set<int> sectUsed;
    int DMD_NewGlobalSect = DMD_LastSectId;
    int DMD_NewGlobalSect2 = DMD_LastSectId;
    int DMD_NewBlockSec = DMD_LastBlockSecId;
    
    switch (revNumber) {
      case 0: {
          // simulate an write data for a rev 1 file.  The file will be rev 1 if it contains the new section.
          
          // modify rev defintions for rev 1
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(DMD_NewGlobalSect, TSGlobalSection, 0));    // caused by adding new section DMD_NewGlobalSect
          revChangeDefs.push_back(changeData);

          // set the new section used, this will make the rev for this translation be 1.
          sectUsed.insert(DMD_NewGlobalSect);
          m_revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);

          
      }
      break;

      case 1: {
          // simulate an write data for a rev 1 file.  The file will be rev 1 if it contains the new section.
          
          // modify rev defintions for rev 1
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(DMD_NewGlobalSect, TSGlobalSection, 0));    // caused by adding new section DMD_NewGlobalSect
          revChangeDefs.push_back(changeData);

          // do no set the new section used, this will make the rev for this translation be 0.
          m_revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
          
      }
      break;

      case 2: {
          // simulate an write data for a rev 2 file.  The file will be rev 2 if it contains  if it contains DMD_WS_RPT_INDIRECT_DATA
          // or rev 1 if it contains the DMD_NEW_GLOBAL_SECT section, or rev 0 otherwise.
          
          // modify rev defintions for rev 2
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(DMD_NewGlobalSect, TSGlobalSection, 0));    // caused by adding new section DMD_NewGlobalSect
          revChangeDefs.push_back(changeData);
          TSRevChangeData changeData2(2);                                                                  // new revision number is 2
          changeData2.GetSectionChanges().push_back(TSsectChangeData(DMD_GLobalData, TSGlobalSection, 1)); // caused by adding modifying the rev for DMD_GLobalData
          revChangeDefs.push_back(changeData2);

          // set the new section used, this will make the rev for this translation be 2 
          sectUsed.insert(DMD_NewGlobalSect);
          m_revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
      }
      break;

      case 3: {
          // simulate an write data for a rev 3 file.  The file will be 
          //   rev 3 if it contains  the DMD_NewBlockSec
          //   rev 2 if it contains  the DMD_GLobalData
          //   rev 1 if it contains  the DMD_NewGlobalSect
          
          // modify rev defintions for rev 3
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(DMD_NewGlobalSect, TSGlobalSection, 0));    // caused by adding new section DMD_NewGlobalSect
          revChangeDefs.push_back(changeData);
          TSRevChangeData changeData2(2);                                                                  // new revision number is 2
          changeData2.GetSectionChanges().push_back(TSsectChangeData(DMD_GLobalData, TSGlobalSection, 1)); // caused by adding modifying the rev for DMD_GLobalData
          revChangeDefs.push_back(changeData2);
          TSRevChangeData changeData3(3);                                                                     // new revision number is 3
          changeData3.GetSectionChanges().push_back(TSsectChangeData(DMD_NewBlockSec, TSBlockSection, 0));    // caused by adding new section DMD_NewBlockSec
          revChangeDefs.push_back(changeData3);

          // set the DMD_NewBlockSec  used, this will make the rev for this translation be 3.
          blkSectUsed.insert(DMD_NewBlockSec);
          m_revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
      }
      break;

      case 4: {
          // simulate an write data for a rev 3 file.  The file will be 
          //   rev 3 if it contains  the DMD_NewBlockSec
          //   rev 2 if it contains  the DMD_GLobalData
          //   rev 1 if it contains  the DMD_NewGlobalSect
          
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(DMD_NewGlobalSect, TSGlobalSection, 0));    // caused by adding new section DMD_NewGlobalSect
          revChangeDefs.push_back(changeData);
          TSRevChangeData changeData2(2);                                                                  // new revision number is 2
          changeData2.GetSectionChanges().push_back(TSsectChangeData(DMD_GLobalData, TSGlobalSection, 1)); // caused by adding modifying the rev for DMD_GLobalData
          revChangeDefs.push_back(changeData2);
          TSRevChangeData changeData3(3);                                                                     // new revision number is 3
          changeData3.GetSectionChanges().push_back(TSsectChangeData(DMD_NewBlockSec, TSBlockSection, 0));    // caused by adding new section DMD_NewBlockSec
          revChangeDefs.push_back(changeData3);

          // don't set the DMD_NewBlockSec, this will make the rev for this translation be 2 (has globalData)
          m_revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
      }

      break;
      case 5: {
          // simulate an write data for a rev 5 file.  The file will be 
          //   rev 3 if it contains  the DMD_NewBlockSec
          //   rev 5 if it contains  the DMD_GLobalData
          //   rev 1 if it contains  the DMD_NewGlobalSect


          // define change def data for rev 5
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(DMD_NewGlobalSect, TSGlobalSection, 0));    // caused by adding new section DMD_NewGlobalSect
          revChangeDefs.push_back(changeData);
          TSRevChangeData changeData2(2);                                                                  // new revision number is 2
          changeData2.GetSectionChanges().push_back(TSsectChangeData(DMD_GLobalData, TSGlobalSection, 1)); // caused by adding modifying the rev for DMD_GLobalData
          revChangeDefs.push_back(changeData2);
          TSRevChangeData changeData3(3);                                                                     // new revision number is 3
          changeData3.GetSectionChanges().push_back(TSsectChangeData(DMD_NewBlockSec, TSBlockSection, 0));    // caused by adding new section DMD_NewBlockSec
          revChangeDefs.push_back(changeData3);
          TSRevChangeData changeData4(4);                                                                        // new revision number is 4
          changeData4.GetSectionChanges().push_back(TSsectChangeData(DMD_NewGlobalSect2, TSGlobalSection, 0));   // caused by adding new section DMD_NewGlobalSect2
          revChangeDefs.push_back(changeData4);
          TSRevChangeData changeData5(5);                                                                         // new revision number is 5
          changeData5.GetSectionChanges().push_back(TSsectChangeData(DMD_GLobalData, TSGlobalSection, 2));        // caused by adding modifying the rev for DMD_GLobalData
          revChangeDefs.push_back(changeData5);

          // write rev 5 file
          sectUsed.insert(DMD_NewGlobalSect);
          sectUsed.insert(DMD_NewGlobalSect2);
          m_revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
      }
      break;

    }
}


// Setup revision number info for unit test for reading the upf file (unit test API)
void DMD_PatternLV::
SetupRevisionDataForRead(int revNumber)
{
    std::vector<TSRevChangeData> revChangeDefs;
    std::vector<int> releaseBlockSectionRevs;
    std::vector<int> releaseSectionRevs;
    std::set<int> blkSectUsed;
    std::set<int> sectUsed;

    int DMD_NewGlobalSect = DMD_LastSectId;
    int DMD_NewGlobalSect2 = DMD_LastSectId;
    int DMD_NewBlockSec = DMD_LastBlockSecId;

    switch (revNumber) {
      case 0: {


          // define change def data for rev 5
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(DMD_NewGlobalSect, TSGlobalSection, 0));    // caused by adding new section DMD_NewGlobalSect
          revChangeDefs.push_back(changeData);
          TSRevChangeData changeData2(2);                                                                  // new revision number is 2
          changeData2.GetSectionChanges().push_back(TSsectChangeData(DMD_GLobalData, TSGlobalSection, 1)); // caused by adding modifying the rev for DMD_GLobalData
          revChangeDefs.push_back(changeData2);
          TSRevChangeData changeData3(3);                                                                     // new revision number is 3
          changeData3.GetSectionChanges().push_back(TSsectChangeData(DMD_NewBlockSec, TSBlockSection, 0));    // caused by adding new section DMD_NewBlockSec
          revChangeDefs.push_back(changeData3);
          TSRevChangeData changeData4(4);                                                                        // new revision number is 4
          changeData4.GetSectionChanges().push_back(TSsectChangeData(DMD_NewGlobalSect2, TSGlobalSection, 0));   // caused by adding new section DMD_NewGlobalSect2
          revChangeDefs.push_back(changeData4);
          TSRevChangeData changeData5(5);                                                                         // new revision number is 5
          changeData5.GetSectionChanges().push_back(TSsectChangeData(DMD_GLobalData, TSGlobalSection, 2));        // caused by adding modifying the rev for DMD_GLobalData
          revChangeDefs.push_back(changeData5);

          m_revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
      }
      break;

    }
}



#if !defined(STAND_ALONE)
utl_HWAttr &GetD96DigitalFilter()
{
    static utl_HWAttr DigitalFilter;
    if (DigitalFilter.GetNumHWTypes() == 0) {
        UTL_RESOURCE_MANAGER *PM = UTL_RESOURCE_MANAGER::instance();
        DigitalFilter.Add(PM->GetHardwareType(UTL_DMD_HWTYPE_DD1096_32));
        DigitalFilter.Add(PM->GetHardwareType(UTL_DMD_HWTYPE_DD1096_64));
    }
    return DigitalFilter;
}

static void printUInt32(csc::UINT32 num)
{
    for (int k = 0; k < 32; ++k)
    {
        if (!(k % 4))
        {
            if (!(k % 8))
                std::cout << "  |  " ;
            else
                std::cout << " " ;
        }
        std::cout << (int)((num >> 31 - k ) & 0x1);
    }
    std::cout << std::endl;
}

bool isDMD(int slotId)
{
    std::stringstream slot;
    slot << "Slot" << slotId;
    LTXC::Core::Resource rsrc(slot.str());
    LTXC::Core::Instrument &instr(rsrc.getInstrument());
    std::string instName(instr.getName());
    if(instName.find("DD1096") == std::string::npos)
        return false;
    return true;
}

//-------------------------------------------------------------------------------------------------------
// Set or clear the VMC0 pattern memory for the trigger microinstruction
//-------------------------------------------------------------------------------------------------------
void UpdateTrigMicroinstruction(int syncrefid, int slotId, int addr, bool doClear, bool debug)
{
    int param (doClear ? 0x00000000 : 0x00000002);
    int opcode(doClear ? 0x00000000 : 0x00001A00);
    std::stringstream slot;
    slot << "Slot" << slotId;

    LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
    LTXC::Core::Resource rsrc(slot.str());
    LTXC::Core::Instrument &instr(rsrc.getInstrument());
    std::string instName(instr.getName());
    if(instName.find("DD1096") == std::string::npos)
        return;
    LTXC::Core::RegisterBus &regBus(instr.getBus().getRegisterBus("DmdBus"));
    LTXC::Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(regBus);

    unsigned int active_page = reg.read(0x10); // save the active page

    reg.write(A_BI_PAGE,     0x8);  // vmc0
    reg.write(A_VMC_VLD_PTR, addr);
    reg.write(A_VMC_VLC_CSR, 0x100); // VMC_VLC_CSR fetch now (of the VLC from DRAM based on the current value of VMC_VLD_PTR)

    bool isValid = Core::TesterBus::TesterItf::isSimMode() ? true : false;
    unsigned int timeout = 0;
    while (isValid == false) {
        unsigned int vmc_vlc_csr_vld(reg.read(A_VMC_VLC_CSR) & 0xf0000); //Read the 4 valid bits in VMC_VLC_CSR
        if(vmc_vlc_csr_vld)
            isValid = true;
        if (timeout > 16){
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Time out while waiting for vector data to be valid");
            break;
        }
        ++timeout;
    }

    unsigned int vmc_vlc_direct_access_0(reg.read(A_VMC_VLC_DIRECT_ACCESS_0)); // only need to read and write
    unsigned int vmc_vlc_direct_access_1(debug ? reg.read(A_VMC_VLC_DIRECT_ACCESS_1) : 0);
    unsigned int vmc_vlc_direct_access_2(reg.read(A_VMC_VLC_DIRECT_ACCESS_2)); // only need to read/modify/write this one
    unsigned int vmc_vlc_direct_access_3(reg.read(A_VMC_VLC_DIRECT_ACCESS_3)); // only need to read and write
    unsigned int vmc_vlc_direct_access_4(reg.read(A_VMC_VLC_DIRECT_ACCESS_4)); // only need to read and write
    unsigned int vmc_vlc_direct_access_5(reg.read(A_VMC_VLC_DIRECT_ACCESS_5)); // only need to read and write
    unsigned int vmc_vlc_direct_access_6(reg.read(A_VMC_VLC_DIRECT_ACCESS_6)); // only need to read and write

    if(debug) {
        std::cout << "DMD_PatternLV::LoadSyncRefs UpdateTrigMicroinstruction"
                  << " syncrefid = " << syncrefid
                  << " slotId = " << slotId
                  << " addr = " << addr
                  << " doClear = " << doClear << std::endl;

        std::stringstream ss1, ss2;
        ss1 << "0x" << std::hex << std::setfill('0') << std::setw(8) << vmc_vlc_direct_access_1;
        ss2 << "0x" << std::hex << std::setfill('0') << std::setw(8) << vmc_vlc_direct_access_2;
        std::cout << "UpdateTrigMicroinstruction before" << std::endl;
        std::cout << "VMC_VLC_DIRECT_ACCESS_1[" << addr << "] = " << ss1.str() << std::endl;
        std::cout << "VMC_VLC_DIRECT_ACCESS_2[" << addr << "] = " << ss2.str() << std::endl;
    }

    vmc_vlc_direct_access_1 = param;       // Param field
    vmc_vlc_direct_access_2 &= 0xFFFF00FF; // clear Op Code D76:72 and Cond Op Code D79:77
    vmc_vlc_direct_access_2 |= opcode;     // set   Op Code to 0x1a - Send trigger or 0x00 - no op

    reg.write(A_VMC_VLC_DIRECT_ACCESS_0, vmc_vlc_direct_access_0);
    reg.write(A_VMC_VLC_DIRECT_ACCESS_1, vmc_vlc_direct_access_1);
    reg.write(A_VMC_VLC_DIRECT_ACCESS_2, vmc_vlc_direct_access_2);
    reg.write(A_VMC_VLC_DIRECT_ACCESS_3, vmc_vlc_direct_access_3);
    reg.write(A_VMC_VLC_DIRECT_ACCESS_4, vmc_vlc_direct_access_4);
    reg.write(A_VMC_VLC_DIRECT_ACCESS_5, vmc_vlc_direct_access_5);
    reg.write(A_VMC_VLC_DIRECT_ACCESS_6, vmc_vlc_direct_access_6);

    reg.write(A_VMC_VLC_CSR, 0x200); // VMC_VLC_CSR flush now

    if(debug) {
        vmc_vlc_direct_access_1 = reg.read(A_VMC_VLC_DIRECT_ACCESS_1);
        vmc_vlc_direct_access_2 = reg.read(A_VMC_VLC_DIRECT_ACCESS_2);

        std::stringstream ss1, ss2;
        ss1 << "0x" << std::hex << std::setfill('0') << std::setw(8) << vmc_vlc_direct_access_1;
        ss2 << "0x" << std::hex << std::setfill('0') << std::setw(8) << vmc_vlc_direct_access_2;
        std::cout << "UpdateTrigMicroinstruction after" << std::endl;
        std::cout << "VMC_VLC_DIRECT_ACCESS_1[" << addr << "] = " << ss1.str() << std::endl;
        std::cout << "VMC_VLC_DIRECT_ACCESS_2[" << addr << "] = " << ss2.str() << std::endl;
    }
    reg.write(0x10, active_page); // restore the active page
}

#endif

// ***************************************************************************************
//     DMD_PatternLVManager class
// ***************************************************************************************

DMD_PatternLVManager* DMD_PatternLVManager::m_instance = 0;    // static singleton pointer
void (*DMD_PatternLV::testPort)(unsigned int*, unsigned int) = 0;

DMD_PatternLVManager::DMD_PatternLVManager()
{
}

DMD_PatternLVManager::~DMD_PatternLVManager()
{
  for (std::vector<DMD_PatternLV*>::iterator iter(m_patlvidArray.begin()); iter != m_patlvidArray.end(); ++iter) {
    if (*iter) {
      delete *iter;
    }
  }
  m_patlvidArray.clear();
  m_pidArray.clear();
  m_instance = NULL;
}

DMD_PatternLVManager * DMD_PatternLVManager::Instance()
{
  if (m_instance == NULL) {
    m_instance = new DMD_PatternLVManager();
  }
  return m_instance;
}

// get pointer to DMD_PatternLV instance indexed by PatternLVID, or create one if missing
DMD_PatternLV* DMD_PatternLVManager::
GetPatternLV(int plvid)
{
  if (plvid < 0)
    return NULL;

  // if plvid is beyond the array bounds, resize the array
  if (plvid >= m_patlvidArray.size())
    m_patlvidArray.resize(plvid + 1);

  // if needed, create an instance of DMD_PatternLV
  if (m_patlvidArray[plvid] == NULL) 
    {
      UTLInstrPatVarSupport PatLV(plvid);
      DMD_PatternLV* patlv = new DMD_PatternLV(plvid);
#if !defined(STAND_ALONE)
      UTLSrcPatVarSupport srcPatlv = PatLV.GetSourcePatLV();
      utl_IPinML iPins  = UTL_GetInternalPinML(srcPatlv.GetPins());
      utl_HWAttr hwType = GetD96DigitalFilter();
      iPins.SetFilter(hwType);
      utl_IPinMLIter pinItr = iPins.Begin();
      if (!pinItr.End()) 
	  m_patlvidArray[plvid] = patlv;
      else
	  delete patlv;
#else
      m_patlvidArray[plvid] = patlv;
#endif 
    }

  return m_patlvidArray[plvid];
}


// Returns the GX_PatternLV object for the patlvid, if one
// does not exist it is created even if there are no DMD filtered
// pins (the tester contains DMD baoards to the DMD Translation).
DMD_PatternLV * DMD_PatternLVManager::
GetPatternLVForTranslation(int plvid)
{
  if (plvid < 0)
    return NULL;

  // if plvid is beyond the array bounds, resize the array
  if (plvid >= m_patlvidArray.size())
    m_patlvidArray.resize(plvid + 1);

  // if needed, create an instance of DMD_PatternLV
  if (m_patlvidArray[plvid] == NULL) 
    {
      UTLInstrPatVarSupport PatLV(plvid);
      DMD_PatternLV* patlv = new DMD_PatternLV(plvid);
      m_patlvidArray[plvid] = patlv;
    }

  return m_patlvidArray[plvid];
}



// Get pointer to DMD_PatternLV instance indexed by PID
// Replaces BaseStatusObj * EV_TestProg::GetPatternPid (int pid)

// sbadalya 157757 05-26-2015
// remove the patternlv object from the manager and destruct
// the DMD_PatternLV object.
void DMD_PatternLVManager::
DeletePatternLV(unsigned int patlvid)
{
    if (patlvid >= 0 && patlvid < m_patlvidArray.size())
    {
        delete m_patlvidArray[patlvid];
        m_patlvidArray[patlvid] = NULL;
    }
}

///----------------DMD_MICROINSTR CLASS



// ***************************************************************************************
//     DMD_InstrDataRec
// ***************************************************************************************


DMD_InstrDataRec::DMD_InstrDataRec():
    m_microInstr(0), m_operand(0), m_wftRef(0), m_srcVecId(0), m_flags(0)
{
}

DMD_InstrDataRec::
DMD_InstrDataRec(unsigned int microInst,
		 unsigned int operand,
		 unsigned int vectorDataIdx,
		 unsigned int wftIdx,
		 unsigned int flags)

{
  m_microInstr  = microInst;
  m_operand  = operand;
  m_srcVecId = vectorDataIdx;
  m_wftRef = wftIdx;
  m_flags = flags;
}



void DMD_InstrDataRec::Clear()
{
  m_microInstr = 0;
  m_operand  = 0;
  m_srcVecId = 0;
  m_wftRef = 0;
  m_flags = 0;
}

void DMD_InstrDataRec::Save(unsigned int*& buf) const
{
    *buf = m_microInstr;
    buf++;
    *buf = m_operand;
    buf++;
    *buf = m_srcVecId;
    buf++;
    *buf = m_wftRef;
    buf++;
    *buf = m_flags;
    buf++;
}

void DMD_InstrDataRec::Load(unsigned int*& buf)
{
    m_microInstr = *buf;
    buf++;
    m_operand = *buf;
    buf++;
    m_srcVecId = *buf;
    buf++;
    m_wftRef = *buf;
    buf++;
    m_flags = *buf;
    buf++;

}

// ***************************************************************************************
//     DMD_InstrData
// ***************************************************************************************

DMD_InstrData::DMD_InstrData(unsigned int size)
{
    m_records.reserve(size);
}

DMD_InstrData::~DMD_InstrData()
{
    m_records.clear();
}


// Change the last record.  The last record has to have a simple
// INC instruction otherwise we are going to destroy the last
// micro instruction.  Don't do the change if that is the case.
// Jump, conditional jump, loop end all require moving the
// micro instruction to the previous vector so we need this method.
// This method is only built to change up to two of the last instructions.
// If num_instructions is 2 then this means that the micro instruction we are
// translating requires both the second to the last vector and the last
// vector change micro instructions.  The first time this is called for the
// second to the last vector, that vector info will be replaced correctly and
// the next to the last vector will be replace temporarily with an INC instruction.
// A second call is required to do the change for the last vector.
int DMD_InstrData::ChangeLastElement(unsigned int microInst, unsigned int condMicroInst, unsigned int operand, unsigned int vectorIdx, int num_instructions)
{

   bool status = false;
    unsigned int changeVectorIdx = m_records.size() - num_instructions;
    if (changeVectorIdx < 0) return status;

    DMD_InstrDataRec& instrRec = m_records[changeVectorIdx];
    unsigned int origOpcode;
    if (instrRec.GetMicroInstr() != 0) {
	return status;
    }

    instrRec.SetMicroInstr(microInst);
    instrRec.SetOperand(operand);
    instrRec.SetCondMicroInstr(condMicroInst);
    status = true;
    return status;
}

void DMD_InstrData::Serialize(unsigned int *buf, bool bWrite)
{

   unsigned int i;
   std::vector<DMD_InstrDataRec>::const_iterator it;
   if (bWrite == true)  //WRITE
   {
        *buf = m_records.size();
        buf ++;
        for (it = m_records.begin(); it != m_records.end(); ++it)
        {
            it->Save(buf);
            //buf++;
        }
        m_records.clear();
   }
   else // READ
   {
       unsigned int elemCount = *buf;
       buf++;
       m_records.clear();
       m_records.reserve(elemCount);
       for (i = 0; i < elemCount; ++i)
       {
           DMD_InstrDataRec tmp;
           tmp.Load(buf);
           m_records.push_back(tmp);

       }
   }

}

DMD_InstrDataRec& DMD_InstrData::operator[] (int vectorId)
{
     return m_records[vectorId];
}

unsigned int DMD_InstrData::GetBufSize()
{
    return (sizeof(DMD_InstrDataRec)*m_records.size() + sizeof(int) );
}

void DMD_InstrData::print()
{
  int indent=1;
  int i;
  bool nothing_printed = true;
  fprintf(stdout, "\n");
  fprintf(stdout, "%s******Dump of Translated Micro Instructions******\n",EV_NS(ev_Indent(indent)));

   int firstVectorId;
   int lastVectorId;
   int record_size = m_records.size();
   for (i = 0; i < record_size; ++i)
    {
        int vectorId = m_records[i].GetVectorId();
        int instruction = m_records[i].GetMicroInstr();
        int operand = m_records[i].GetOperand();
        if (i == 0) {
           firstVectorId = vectorId;
        }
        if ((instruction != 0) && (operand != 0)) {
           fprintf(stdout, "%sVectorId #%d: Instr = %10u, Operand: %10u\n", EV_NS(ev_Indent(indent+1)), vectorId, instruction, operand);
           nothing_printed = false;
        }
        if (i+1 == record_size) {
           lastVectorId = vectorId;
        }
    }
   fprintf(stdout, "%sVectorId range is =  %d...%d\n ", EV_NS(ev_Indent(indent+1)), firstVectorId, lastVectorId);
   if (nothing_printed)
      fprintf(stdout, "%sNo instructions other than INC in the pattern.\n",EV_NS(ev_Indent(indent+1)));
   fprintf(stdout, "\n");

}

// ***************************************************************************************
//     DMD_GlobalData
// ***************************************************************************************

DMD_GlobalData::DMD_GlobalData()
{
    m_match_vector_loc.reserve(10);
    m_match_vector_rpt.reserve(10);
    m_matchVectorCount = 0;
    m_stop_vector_loc.reserve(10);
    m_stopVectorCount = 0;
    m_capture_vector_loc.reserve(10);
    m_captureVectorCount = 0;
    m_missingCaptureData = 0;
    m_bytes_read = 0;
    m_flags.Clear();
}

DMD_GlobalData::~DMD_GlobalData()
{
    m_match_vector_loc.clear();
    m_match_vector_rpt.clear();
    m_matchVectorCount = 0;
    m_stop_vector_loc.clear();
    m_stopVectorCount = 0;
    m_capture_vector_loc.clear();
    m_captureVectorCount = 0;
    m_missingCaptureData = 0;
    m_bytes_read = 0;
    m_flags.Clear();
    m_loopData.clear();
}

void DMD_GlobalData::AddMatchVector(unsigned int location, unsigned int repeat_value)
{
    m_match_vector_loc.push_back(location);
    m_match_vector_rpt.push_back(repeat_value);
    m_matchVectorCount++;

}

void DMD_GlobalData::AddStopVector(unsigned int location)
{
    m_stop_vector_loc.push_back(location);
    m_stopVectorCount++;
}

void DMD_GlobalData::AddCaptureVector(unsigned int location)
{
    m_capture_vector_loc.push_back(location);
    m_captureVectorCount++;
}

void DMD_GlobalData::Serialize(unsigned int *buf, bool bWrite)
{

  int i;
   std::vector<int>::const_iterator it;
   if (bWrite == true)  //WRITE
   {
        // 3 = accounting for the individual counts which also need to be written.
        // 1 = m_flag value
        int totalCount = m_matchVectorCount + m_stopVectorCount + m_captureVectorCount + m_loopData.size()*3 + 4 + 1;
        //memcpy(buf, &m_matchVectorCount, sizeof(int));
        memcpy(buf, &totalCount, sizeof(int));
        buf ++;
        // Process match vector info
        *buf = m_matchVectorCount;
        buf ++;
        for (it = m_match_vector_loc.begin(); it != m_match_vector_loc.end(); ++it)
        {
            *buf = *it;
            buf++;
        }
        for (it = m_match_vector_rpt.begin(); it != m_match_vector_rpt.end(); ++it)
        {
            *buf = *it;
            buf++;
        }
        // Process stop vector info
        *buf = m_stopVectorCount;
        buf ++;
        for (it = m_stop_vector_loc.begin(); it != m_stop_vector_loc.end(); ++it)
        {
            *buf = *it;
            buf++;
        }
        // Process capture vector info
        *buf = m_captureVectorCount;
        buf ++;
        for (it = m_capture_vector_loc.begin(); it != m_capture_vector_loc.end(); ++it)
        {
            *buf = *it;
            buf++;
        }
        *buf = m_flags.all;
        buf++;

        // loopMap data
        *buf = m_loopData.size() * 3;
        buf++;
	std::map<unsigned int, DMDLoopModData>::iterator lm;
        for ( lm = m_loopData.begin(); lm != m_loopData.end(); lm++ ) {
            *buf = lm->first;
            buf++;
            *buf = lm->second.endLoopOffset;
            buf++;
            *buf = lm->second.opcodeData.all;
            buf++;
        }

   }
   else // READ
   {
       m_matchVectorCount = 0;
       m_stopVectorCount = 0;
       m_captureVectorCount = 0;
       int totalCount = 0;
       memcpy(&totalCount, buf, sizeof(int));
       buf++;

       int bytes_read = sizeof(int);
       //is there a way to initialize the whole array?
       //anyway, this is a temporary solution
       // Read Match data
       m_match_vector_loc.clear();
       m_match_vector_rpt.clear();

       m_matchVectorCount = *buf;
       buf++;
       m_match_vector_loc.reserve(m_matchVectorCount);
       m_match_vector_rpt.reserve(m_matchVectorCount);
       for (i = 0; i < m_matchVectorCount; ++i)
       {
            m_match_vector_loc.push_back(*buf);
            buf++;
       }
       for (i = 0; i < m_matchVectorCount; ++i)
       {
            m_match_vector_rpt.push_back(*buf);
            buf++;
       }
       bytes_read = bytes_read + ((m_matchVectorCount * 2) + sizeof(int));

       // Read Stop data
       m_stop_vector_loc.clear();
       m_stopVectorCount = *buf;
       buf++;
       m_stop_vector_loc.reserve(m_stopVectorCount);
       for (i = 0; i < m_stopVectorCount; ++i)
       {
            m_stop_vector_loc.push_back(*buf);
            buf++;
       }
       bytes_read = bytes_read + ((m_stopVectorCount * sizeof(int)) + sizeof(int));

       // Read capture data
       // Checking for backward binary compatiblity for Layne - spr 129995.
       // This code can be removed when we go to alpha release.
       m_capture_vector_loc.clear();
       if (bytes_read < m_bytes_read) {
          m_captureVectorCount = *buf;
          buf++;
          m_capture_vector_loc.reserve(m_captureVectorCount);
          for (i = 0; i < m_captureVectorCount; ++i)
          {
               m_capture_vector_loc.push_back(*buf);
               buf++;
          }
          bytes_read = bytes_read + ((m_captureVectorCount * sizeof(int)) + sizeof(int));
       }
       else {
          m_captureVectorCount = 0;
          m_missingCaptureData = 1;
       }

       // Read flag settings if it is in the database
       m_flags.all = *buf;
       bytes_read = bytes_read + sizeof(unsigned int);
       buf++;

        // read m_loopData
        unsigned int loopStartMapSize = *buf;
        buf++;
        bytes_read = bytes_read + sizeof(unsigned int);
        for ( int ii =0; ii < (loopStartMapSize / 3); ii++ ) {
            unsigned int first = *buf++;
	    DMDLoopModData loopModData;
	    loopModData.endLoopOffset = *buf++;
	    loopModData.opcodeData.all = *buf++;
	    m_loopData[first] = loopModData;
            bytes_read = bytes_read + 3*sizeof(unsigned int);
        }

       bytes_read = bytes_read + sizeof(int);
   }
}

unsigned int DMD_GlobalData::GetBufSize()
{
    // 5 = besides data we also write match count total, stop count total, capture count total, flags and grand total.
    int totalSize = ((2 * (sizeof(int)*m_matchVectorCount)) + (sizeof(int)*m_stopVectorCount) + (sizeof(int)*m_captureVectorCount) + 5*(sizeof(int)));
    totalSize += m_loopData.size() * 12 + 4;
    return(totalSize);
}


void DMD_GlobalData::DebugDump(FILE* file, int indent)
{
  int i;
  fprintf(file, "\n");
  fprintf(file, "%s******DebugDump of Global Instrument Data******\n", EV_NS(ev_Indent(indent)));
  fprintf(file, "%sNumMatchVectors = %d \n", EV_NS(ev_Indent(indent)), m_matchVectorCount);
   for (i = 0; i < m_matchVectorCount; ++i)
    {
        fprintf(file, "%sMatchVector: Location %10u, RepeatValue: %10u\n ", EV_NS(ev_Indent(indent+1)), m_match_vector_loc[i], m_match_vector_rpt[i]);
    }
  fprintf (file, "%sNumStopVectors = %d \n", EV_NS(ev_Indent(indent)), m_stopVectorCount);
   for (i = 0; i < m_stopVectorCount; ++i)
    {
        fprintf(file,"%sStopVector: Location %10u\n ", EV_NS(ev_Indent(indent+1)), m_stop_vector_loc[i]);
    }
  fprintf (file, "%sNumCaptureVectors = %d \n", EV_NS(ev_Indent(indent)), m_captureVectorCount);
   for (i = 0; i < m_captureVectorCount; ++i)
    {
        fprintf(file, "%sCaptureVector: Location %10u\n ", EV_NS(ev_Indent(indent+1)), m_capture_vector_loc[i]);
    }
  fprintf (file, "%sDPin32Flag = %d \n", EV_NS(ev_Indent(indent)), m_flags.all);
  if (m_flags.all != 0) {
     unsigned int i;
     i = 1<<(sizeof(m_flags.all) * 8 - 1);
     fprintf(file, "     ");
     while (i > 0) {
        if (m_flags.all & i)
           fprintf(file,"1");
        else
           fprintf(file,"0");
        i >>= 1;
     }
     fprintf(file,"\n");
  }
}


// Returns match vector info. Returns status will be 0 if data is valid.
int DMD_GlobalData::GetMatchVectorInfo(int index, int& dest_offset, int& match_rpt_value)
{
  if (index < 0 && index >= m_matchVectorCount) return -1;
  dest_offset = m_match_vector_loc[index];
  match_rpt_value = m_match_vector_rpt[index];
  return 0;
}


// Returns stop vector info. Returns status will be 0 if data is valid.
int DMD_GlobalData::GetStopVectorInfo(int index, int& dest_offset)
{
  if (index < 0 && index >= m_stopVectorCount) return -1;
  dest_offset = m_stop_vector_loc[index];
  return 0;
}

// Returns stop vector info. Returns status will be 0 if data is valid.
int DMD_GlobalData::GetCaptureVectorInfo(int index, int& dest_offset)
{
  if (index < 0 && index >= m_captureVectorCount) return -1;
  dest_offset = m_capture_vector_loc[index];
  return 0;
}

// Returns capture vector info. If an old epf file is read and this feature
// isn't supported when this information is requested throw a warning.
unsigned int DMD_GlobalData::GetNumCaptureVectors()
{
  if ( m_missingCaptureData) {

#if defined(PHASE_EXEC_LIB)
//  This code was added during alpha for backward binary file compatablity for Layne and it should
//  be removed at some point (SPR129995).  The customer will never see this error.
    UTL_ReportError(UTL_ERR_GENERIC_WARNING,
       "Internal error in DMD_GlobalData::GetNumCaptureVectors(): Unknown number of capture vectors in this pattern. This feature is new since the pattern was last compiled. If the pattern contains any \"Next\" micro instructions for capture then a recompile is necessary for capture to work properly.");
#endif
  }
  return m_captureVectorCount;
}

// Returns flag micro info. If an old epf file is read and this feature
// isn't supported when this information is requested throw a warning.
unsigned int DMD_GlobalData::AllDPin96Flags(int& missingFlag) const
{
  return m_flags.all;
}

// The passed in buffer already has some of the error message in it so tack on
// the specifics about the micro instruction issues.
void DMD_GlobalData::GetFlagError(char*& buff)
{
  char tmp[256];
  tmp[0] = '\0';
  unsigned int i;
  i = 1<<(sizeof(m_flags.all) * 8 - 1);
  int bit_loc = 0;
  while (i > 0) {
     if (m_flags.all & i) {
        switch (bit_loc) {
           case 0:
              strcat(tmp, "   COND\n");
           break;
           case 1:
              strcat(tmp, "   CJMP\n");
           break;
           case 2:
              strcat(tmp, "   CJSR\n");
           break;
           case 3:
              strcat(tmp, "   ENDLOOP_CPU\n");
           break;
           case 4:
              strcat(tmp, "   LOOP_CPU\n");
           break;
           case 5:
              strcat(tmp, "   RESET_FLAG\n");
           break;
           case 6:
              strcat(tmp, "   SETFLAG\n");
           break;
           case 7:
              strcat(tmp, "   TRIG\n");
           break;
           case 8:
              strcat(tmp, "   CENDLOOP <F1,F2,F3>\n");
           break;

           default:
              strcat(tmp, "\n");
           break;
        }
     }
     i >>= 1;
     bit_loc++;
  }
  strcat(tmp, "These instructions are only supported on digital option D1096-32.\n");
  strcat(buff, tmp);
}

bool DMD_PatternLV::m_enable_mtd_match = true;

// ***************************************************************************************
//     DMD_PatternLV class
// ***************************************************************************************


DMD_PatternLV::
DMD_PatternLV(int patlvid):
  PatLVId(patlvid),
  PatLV(patlvid),
  PID(-1),
  DMDXref(NULL),
  physical_addr(-1),
  m_ScanConfigId(-1),
  m_debugPrint(0),
  m_scanDebugPrint(0),
  m_printAddrOnly(0),
  globalInstrData(),
  LoaderStatus(DMD_PatternStale | DMD_InitialLoad),
  m_revNumber(),
  m_validData(true),
  modLoadSize(false)

  {
    UTLPatternSupport utlPat = PatLV.GetParent();
    int revValue = utlPat.GetUnitTestRevCheckValue();

#if !defined(STAND_ALONE)
    m_debugPrint = (getenv("DMD_PAT_LOAD_DEBUG") != NULL);
    m_scanDebugPrint = (getenv("DMD_SCAN_LOAD_DEBUG") != NULL);
    m_printAddrOnly = (getenv("DMD_LOAD_ADDR_ONLY") != NULL);
    m_verifyPat = (getenv("DMD_PAT_VERIFY") != NULL);
    ReadFileData();
#else
    // Check to see if unit test for checking pattern revsion
    if (revValue >= 0)
        SetupRevisionDataForWrite(revValue);

#endif


#if !defined(STAND_ALONE)
    if (LtxSoftwareUnitTest) {
        UTL::StringS patName = (const char*)PatLV.GetName();
        if (patName.Length() != 0) {
            // modify the patternSize for the pattern Allocator unit test.  This is done so we can test
            // the pattern allocation for all of memory without huge pattern files.
            const char* patSizeStr = getenv((const char*)patName);
            if (patSizeStr != NULL) {
                int patSize =  atoi(patSizeStr);
                SetPatternSize(patSize);
                modLoadSize = true;
            }
        }
    }
#endif

    if (m_debugPrint) {
       DMDXref->DebugDump(stdout, 1);
    }

}

bool DMD_PatternLV::ReadFileData()
{
#if !defined(STAND_ALONE)

    UTLPatternSupport utlPat = PatLV.GetParent();
    int revValue = utlPat.GetUnitTestRevCheckValue();

    int bytes_read = -1;
    // Check to see if unit test for checking pattern revsion
    if (revValue >= 0)
        SetupRevisionDataForRead(revValue);

    UTLInstrVarCacheObj enableInsrVarCache(&PatLV);

    int revisionDataSize = 0;
    m_revNumber.UpdateFileRevisions();
    int numBytes =  PatLV.GetTSData((int)DMD_RevisionDataSize, (void *)&revisionDataSize, sizeof(int), false);
    if (numBytes <= 0) {
        m_revNumber.ClearFileRevisions();
    }
    else {
        std::vector<unsigned int> data;
        data.resize(revisionDataSize);
        void* dataBuffer = &data[0];
        
        int bytesRead = PatLV.GetTSData(DMD_RevisionData, dataBuffer, revisionDataSize*sizeof(int), false);
        if (bytesRead != -1) {
            m_revNumber.Deserialize(data);
            bool validRevision = m_revNumber.CheckRevision();
            if (validRevision == false) {
                UTLSrcPatVarSupport srcPatVar = PatLV.GetSourcePatLV();
                std::string fileName;
                int line=0;
                bool bstatus = srcPatVar.GetFileAndLine(0, fileName, line);

                m_validData = false;
                std::string msg("Unable to create the D96 pattern object for ");
                msg += GetName();
                msg += std::string(" because the binary file ");
                if (bstatus == true) {
                    msg += fileName;
                    msg += std::string(".upf ");
                }
                msg += std::string("is incompatible with this Unison release.");
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, msg.c_str());
                return false;
            }
        }
        else {
            m_validData = false;
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Unable to read the DMD pattern revision number data");
            return false;
        }
    }




    bytes_read = GetGlobalData();

    // bytes read will be 0 in the case of translation if the RecreateLV happens before the DMD_PatternLV
    // object has been created. This can happen if the pattern is modified before the initial run of the
    // program (in that case the initial Translate will create the Translated PatternLV object by reading
    // it from disk, then will translate the pattern. The translation will create the DMD_PatternLV object
    // after RecreateLV is called.
    if (bytes_read != 0) {

	if (bytes_read == -1) {
	    char errMsg[1024];
	    sprintf(errMsg, "D96: Unable to load pattern \"%s\". Unable to resolve global data. Please recompile the pattern.", (const char*)PatLV.GetName());
            m_validData = false;
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, errMsg);
	    return false;
	}
	if (m_debugPrint) {
	    globalInstrData.DebugDump(stdout, 0);
	}
	
	int num_bytes = PatLV.GetTSData(DMD_PatternSize, (void*)&PatternSize, sizeof(int), false);
	if (num_bytes != sizeof(int)) {
            m_validData = false;
	    UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Internal error in DMD_PatternLV::DMD_PatternLV(): Unable to read the PatternSize");
	    return false;
	}
	
	DMDXref = new DMDGenericPatXref();
	if (DMDXref == NULL) return false;
	
	int xref_size = 0;
	num_bytes = PatLV.GetTSData(DMD_XrefSize, (void*)&xref_size, sizeof(int), false);
	
	std::vector<int> xref_data;
	if (xref_size > 0) {
	    int num_elements = (xref_size -1)/4 +1;
	    xref_data.resize(num_elements);
	    //std::cout << "num_bytes = " << num_bytes << " , xref_size = " << xref_size << std::endl;
	    void *data_buffer = &xref_data[0];
	    bytes_read = PatLV.GetTSData(DMD_XrefData, data_buffer, xref_size, false);
	    //std::cout << "bytes_read = " << bytes_read << std::endl;
	    if (bytes_read == xref_size)
		DMDXref->Deserialize(xref_data);
	    else
		UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Internal error in DMD_PatternLV::DMD_PatternLV(): Unable to read the Xref data");
	}
    }
	
#endif
    return true;
}


void DMD_PatternLV::Clear()
{
    delete DMDXref;
    DMDXref = NULL;
}

void DMD_PatternLV::RemapPattern()
{
    Clear();
    m_validData = ReadFileData();
    MarkPatternForReload();
}

#define DMD_SendPipeline  96
#define DMD_MatchPipeline 96


DMD_PatternLV::
DMD_PatternLV():
  PatLVId(-1),
  PatLV(-1),
  PID(-1),
  DMDXref(NULL),
  physical_addr(-1),
  m_ScanConfigId(-1),
  m_debugPrint(0),
  m_scanDebugPrint(0),
  m_printAddrOnly(0),
  globalInstrData(),
  LoaderStatus(DMD_PatternStale | DMD_InitialLoad)
{
    m_debugPrint = (getenv("DMD_PAT_LOAD_DEBUG") != NULL);
    m_scanDebugPrint = (getenv("DMD_SCAN_LOAD_DEBUG") != NULL);
    m_printAddrOnly = (getenv("DMD_LOAD_ADDR_ONLY") != NULL);
}

DMD_PatternLV::
~DMD_PatternLV()

{

#if !defined(STAND_ALONE)
    int patPId = GetPID();
    if ( patPId >= 0 ) {
	DMD_PatternAllocator::Instance()->DeallocPattern(patPId);
    }
#endif // !defined(STAND_ALONE)

    delete DMDXref;
}

const char* DMD_PatternLV::
GetName() const
{
    static std::string name("");
    UTLSrcPatVarSupport srcpat =  PatLV.GetSourcePatLV();
    name = srcpat.GetName().c_str();
    if (name.empty())
	return NULL;
    return name.c_str();
}


void DMD_PatternLV::
SetLoaderStatus(int bits)
{
    LoaderStatus = bits;
}

void DMD_PatternLV::
ResetLoaderStatus(int bits)
{
    ((DMD_PatternLV*)(this))->LoaderStatus = LoaderStatus & ~bits;

}


void /* DMD_PatternLVStatus*/ DMD_PatternLV::
MarkPatternForReload()
{
    SetLoaderStatus(DMD_PatternStale | DMD_InitialLoad);

}

void /* DMD_PatternLVStatus*/ DMD_PatternLV::
ResetForcePatternReloadFlags(/*DMD_StaleVectors*/)
{
    //TODO:  Move reporting down into driver.
    // PatLV.ResetForcePatternReloadFlags(DMD_StaleVectors);

}

int DMD_PatternLV::
GetPID() const
{
    return PatLV.GetID();;
}

unsigned int DMD_PatternLV::
GetPhysicalAddress() const
{
    return physical_addr;
}



void DMD_PatternLV::
SetPhysicalAddress(unsigned int physical_address)
{
    // physical memory address in tester hardware
    physical_addr = physical_address;
}


//-------------------------------------------------------------------------------------------------------



//-------------------------------------------------------------------------------------------------------
// Dump contents of the object.
//-------------------------------------------------------------------------------------------------------
void DMD_PatternLV::
DebugDump(FILE* file, int indent)
{

#if !defined(STAND_ALONE)

    fprintf (file, "%sDebugDump of DMD_PatternLV object \n",  EV_NS(ev_Indent(indent)));
    fprintf (file, "%sPatLVID = %d \n",  EV_NS(ev_Indent(indent+1)), PatLVId);
    fprintf (file, "%sPID = %d \n",  EV_NS(ev_Indent(indent+1)), PID);
    fprintf (file, "%sScanConfigId = %d \n",  EV_NS(ev_Indent(indent+1)), m_ScanConfigId);
    fprintf (file, "%sPatternSize = %d \n",  EV_NS(ev_Indent(indent+1)), PatternSize);
    fprintf (file, "%sLoaderStatus = %X \n",  EV_NS(ev_Indent(indent+1)), LoaderStatus);
    fprintf (file, "%sPhysicalAddr = %d \n",  EV_NS(ev_Indent(indent+1)), physical_addr);
    
    DMD_PatternAllocator *PA = DMD_PatternAllocator::Instance();
    if (m_ScanConfigId != -1) {
	csc::UINT32 scan_addr = PA->GetScanAddr(GetPID());
	fprintf (file, "%sScanLoadAddr = %d \n",  EV_NS(ev_Indent(indent+1)), scan_addr);
    }

  if (DMDXref != NULL)
      DMDXref->DebugDump(file, indent+1);

  globalInstrData.DebugDump(file, indent+1);

  fprintf (file, "**** End DMD_PatternLV Dump ****\n");
  fprintf (file, "\n");

#endif // defined(STAND_ALONE)

}

//-------------------------------------------------------------------------------------------------------
// Convert the Xref Data into a stream of ints.
//-------------------------------------------------------------------------------------------------------
void DMD_PatternLV::
SerializeXrefData(IntVector& data) const
{
    if (DMDXref == NULL) return;
    DMDXref->Serialize(data);
}

//-----------------------------------------------------------------------------
//  Calculate the size (in ints) of the buffer needed to store the serialized this object.
//-----------------------------------------------------------------------------
unsigned int DMD_PatternLV::
GetXrefSerializedSize(void) const
{
    if (DMDXref == NULL) return 0;
    return DMDXref->GetSerializedSize();
}

//-----------------------------------------------------------------------------
//  Create Xref data for stream of ints.
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Add entry in the Xref object.
//-----------------------------------------------------------------------------
void DMD_PatternLV::
AddMainXrefEntry (int source_addr, int entry_type, int num_vecs, int new_end, int table_index)
{
    if (DMDXref == NULL) return;
    DMDXref->AddMainEntry(source_addr, entry_type, num_vecs, new_end, table_index);
 }


//-----------------------------------------------------------------------------
// Return corresponding source pattern offset for given tester pattern offset
//-----------------------------------------------------------------------------
int DMD_PatternLV::
GetGenericSourceOffset(int dest_offset)
{
   if (DMDXref == NULL) return -1;
   int src_offset = -1;
   DMDXref->GetOrigAddr (dest_offset,  src_offset);
   return src_offset;

 }

//-----------------------------------------------------------------------------
// Return corresponding tester offset(es) for given source offset
//-----------------------------------------------------------------------------
int DMD_PatternLV::
GetGenericDestOffset(int src_offset, int& destBeginOffset, int& destEndOffset)
{
   if (DMDXref == NULL) return -1;
   DMDXref->GetDestAddr (src_offset, destBeginOffset, destEndOffset);
   return destBeginOffset;
}

#if !defined(STAND_ALONE)


// testing ports
void DMD_PatternLV::
testPortRegisterVldCallback( void (*callback)(unsigned int *, unsigned int) )
{
    testPort = callback;
}

void DMD_PatternLV::
callbackVldTest( unsigned int *micro_insts, unsigned int num_elements )
{
    if ( testPort != NULL ) {
	(*testPort)(micro_insts, num_elements);
    }
}


//-------------------------------------------------------------------------
// Returns true if the vector at the specified physical address contains
// a micro-instruction other than NOP.  Returns false if instruction is NOP
// or address in not the range of the vectors in this pattern. Also returns
// the Source Pattern offset and the micro-instruction string if the patMemLoc
// contains a micro-instruction. If the inst is a stop (STOP_IDLE, STOP_FAIL)
// stop_inst will be true.
//-------------------------------------------------------------------------
bool DMD_PatternLV::
AddressContainsMicroInstr(unsigned int patMemLoc, bool& stop_instr, int& sourceOffset, std::string& microInst)

{
    // modLoadSize is true for D96PatAllocatorSUT, we have told the PatternLV is bigger than it is.
    // When this is true we will return false for the AddressContainsMicroInstr to prevent accssing an invalid vector.
    if (modLoadSize) return false;

    stop_instr = false;
    if (patMemLoc < physical_addr || patMemLoc > physical_addr + PatternSize)  return false;
    unsigned int patternOfset = patMemLoc-physical_addr;

    // Get the generic pattern offset and then find which block that offset is in.
    sourceOffset = GetGenericSourceOffset(patternOfset);
    UTLSrcPatVarSupport utlSrcPat =  PatLV.GetSourcePatLV();
    int SrcPatternSize = utlSrcPat.GetPatternSize();
    if (sourceOffset < 0 || sourceOffset >= SrcPatternSize) return false;

    int block = 0;
    int offset = 0;
    int numBlocks = utlSrcPat.GetNumBlocks();
    bool vecFound = false;
    if (sourceOffset == SrcPatternSize-1) {
	block = numBlocks-1;
	offset = utlSrcPat.GetBlockStartOffset(block);
	vecFound = true;
    }

    for (; block < numBlocks && vecFound == false; block++) {
	int blockSize = utlSrcPat.GetBlockSize(block);
	if (sourceOffset >= offset & sourceOffset < offset+blockSize) {
	    vecFound = true;
	    break;
	}
	offset += blockSize;
    }

    if (vecFound == false) return false;
    int blockOffset = sourceOffset - offset;
    std::vector<int> microids = utlSrcPat.GetMicroInstrIds(block, true);
    if (microids.size() < blockOffset) return false;

    UTLPatternMicroInstrData utlMicroInst = utlSrcPat.GetMicroInstrData(microids[blockOffset]);
    bool containsMicro = utlMicroInst.IsNOP()==false;

    if (utlMicroInst.GetInstr() == UTL_GENERIC_STOP_IDLE || utlMicroInst.GetInstr() == UTL_GENERIC_STOP_FAIL)
	stop_instr = true;

    microInst.clear();
    if (containsMicro) {
	microInst = utlSrcPat.GetMicroInstr(sourceOffset);
    }
    else {
        // check to see if the pattern ends on a scan vector
        std::vector<int> scanLengths =  utlSrcPat.GetScanLengthBlockData(block);
        if (scanLengths.empty() == false && blockOffset < scanLengths.size())
            if (scanLengths[blockOffset] > 0) {
                std::string microinst("ScanVector");
                microInst = microinst;
                containsMicro = true;
            }
    }
    return containsMicro;
}


#endif // !defined(STAND_ALONE)

void DMD_PatternLV::
InitTranslation()
{
    if (DMDXref != NULL) delete DMDXref;
    DMDXref = new DMDGenericPatXref();

}

unsigned int DMD_PatternLV::
GetNumJumpDestinations() const
{ 
#if !defined(STAND_ALONE)
    UTLSrcPatVarSupport utlSrcPat =  PatLV.GetSourcePatLV();
    int numRefs = utlSrcPat.GetNumMicroInstrRefs();
    std::set<std::pair <int, int> > destJumpSet; 
    for (int refIdx = 0; refIdx < numRefs; refIdx++) {
        int fromSrcOffset(-1), toSrcOffset(-1);
        const char* refName(NULL);
        UTL_MicroRefType refType;
        UTLSrcPatVarSupport toSrcPatVar = utlSrcPat.GetMicroInstrRef(refIdx, refName, fromSrcOffset, toSrcOffset, refType);
        if (toSrcPatVar.Valid() && ((refType == UTL_MICRO_REF_JMP) || (refType == UTL_MICRO_REF_ENDLOOP_CPU)))
            destJumpSet.insert(std::make_pair(toSrcPatVar.GetID(), toSrcOffset)) ;
    }
    return destJumpSet.size();
#endif // !defined(STAND_ALONE)
    return 0;
}


//-------------------------------------------------------------------------------------------------------
// Get the global data.  This is information about match, stop, capture vectors and some flag settings.
//-------------------------------------------------------------------------------------------------------
int DMD_PatternLV::GetGlobalData()
{
    unsigned int buf_size = 0;
    int size = sizeof(unsigned int);
    int bytes_read = PatLV.GetTSData (DMD_GLobalDataSize, (void*)&buf_size, size, false);  // index 0 contains buffer size for data blob
    std::vector<unsigned int> global_buf;
    if ((buf_size > 0) && (bytes_read != 0)) {
        global_buf.resize(buf_size);
        void* buf = &global_buf[0];
        bytes_read = PatLV.GetTSData (DMD_GLobalData, buf, buf_size, false);  // index 1 for data blob
        if (bytes_read != -1)  {
            globalInstrData.SetBytesRead(bytes_read);
            globalInstrData.Serialize((unsigned int *)buf, false);
        }
    }
    return bytes_read;
}  // End of GetGlobalData()

//-----------------------------------------------------------------------------
//  Fill globalInstrData from stream of ints.
//-----------------------------------------------------------------------------
void DMD_PatternLV::DeserializeGlobalData(unsigned int*serialized_data, unsigned int data_size)
{
    globalInstrData.SetBytesRead(data_size);
    globalInstrData.Serialize(serialized_data, false);
}

#if !defined(STAND_ALONE)


//-------------------------------------------------------------------------------------------------------
// Notification callback for SyncRef mapping from TrigRefId to PhysicalId
// The groupid parameter is used to specify which entries are valid. The only
// entries valid will be the ones whoose global trigger refid uses the specified
// cpgid. This method is only for MSDI patterns.
//-------------------------------------------------------------------------------------------------------
void DMD_PatternLV::
NotifySyncRefMapping(int syncrefid, const std::vector<UTL_PatternTrigger>& patternTriggers)
{
    bool modified(false);
    std::map<int, std::vector<UTL_PatternTrigger> >::iterator synref_itr = SyncRefMapping.find(syncrefid);
    if (synref_itr == SyncRefMapping.end()) {
        SyncRefMapping[syncrefid] = patternTriggers;
        modified = true;
    }
    else {
        // Found in the map. See if they changed.
        const std::vector<UTL_PatternTrigger>& oldPatternTriggers(synref_itr->second);
        int oldSize(oldPatternTriggers.size()), newSize(patternTriggers.size());
        if(oldSize != newSize) {
            SyncRefMapping[syncrefid] = patternTriggers;
            modified = true;
        }
        else {
            // Size is equal. Check individual elements
            for(int i=0; i<oldSize; ++i) {
                if((oldPatternTriggers[i].slotId    != patternTriggers[i].slotId)    ||
                   (oldPatternTriggers[i].segmentId != patternTriggers[i].segmentId) ||
                   (oldPatternTriggers[i].instance  != patternTriggers[i].instance)) {
                    SyncRefMapping[syncrefid] = patternTriggers;
                    modified = true;
                    break;
                }
            }
        }
    }
    if(modified) {
	SetLoaderStatus(DMD_PatternStale);
    }
}

unsigned int DMD_PatternLV::GetNumMatchVectors()
{
  return globalInstrData.GetNumMatchVectors();
}

int DMD_PatternLV::GetCaptureVectorInfo(int index, int& dest_offset)
{
	return globalInstrData.GetCaptureVectorInfo(index, dest_offset);
}


int DMD_PatternLV::GetMatchVectorInfo(int index, int& dest_offset, int& match_rpt_value)
{
  return globalInstrData.GetMatchVectorInfo(index, dest_offset, match_rpt_value);
}

unsigned int DMD_PatternLV::GetNumStopVectors()
{
  return globalInstrData.GetNumStopVectors();
}

int DMD_PatternLV::GetStopVectorInfo(int index, int& dest_offset)
{
  return globalInstrData.GetStopVectorInfo(index, dest_offset);
}

unsigned int DMD_PatternLV::GetNumCaptureVectors()
{
	return globalInstrData.GetNumCaptureVectors();
}

int DMD_PatternLV::GetScanConfigId() const
{
    return m_ScanConfigId;
}

void DMD_PatternLV::SetScanConfigId(int id)
{
    m_ScanConfigId = id;
}

//-------------------------------------------------------------------------------------------------------
// Build the data lookup table.  This lookup is used in determining the vector data per signal.
//-------------------------------------------------------------------------------------------------------
bool DMD_PatternLV::BuildDataLookup(int signalCount, UTLSrcPatVarSupport &utlSrcPat, const DataLookUpTable &dataLookup,
    std::vector < std::vector <int> > &DataLU, std::vector<int> &validPins, std::vector<int> &sigIdLookup,
    CSCRM_ResMap* pResMap, int firstSignalID, int &largestPinDefined)
{
    bool status = true;
    char errMsg[1024];

    std::vector<unsigned int >::iterator vItr;
    int data_lookup_size = dataLookup.size();
    for (int sigIdx = 0; sigIdx < signalCount; sigIdx++) {
        int pgid = validPins[sigIdx];
        std::vector <unsigned int > ltog = utlSrcPat.GetLCellIdToGCellIdLookup(pgid);
        int ltog_size = ltog.size();
        if (m_debugPrint) {
            for (int k = 0; k < ltog_size; k++) {
                std::cout << "For SigIdx = " << sigIdx << ", pgid = " << pgid << ",  GetLCellIdToGCellIdLookup ltog[" << k << "] = " << ltog[k] << std::endl;
            }
        }
        for (vItr = ltog.begin(); vItr != ltog.end(); vItr++ ) {
            unsigned int gcellid = *vItr;
            if (gcellid == 0) {
                // Move on to the next. push a dummy value data this gcell is not used. The order of
		// the DataLU need to be maintained the index is the lcellid.
                DataLU.at(sigIdx).push_back(0);
                continue;
            }
            int data_val(0);
            std::map<unsigned int, unsigned char>::const_iterator luItr = dataLookup[validPins[sigIdx]].find(gcellid);
            if (luItr != dataLookup[validPins[sigIdx]].end()) {
                data_val = luItr->second;
                DataLU.at(sigIdx).push_back(data_val);
                if (m_debugPrint) {
                    std::cout << "   WFC dataLookup[pgid = " << pgid << "][gcellid = " << gcellid << "] = " <<  data_val  << std::endl;
                }
            }
            else {
                // The WFCompiler's dataLookup table did not match the Pattern's gcellid's...Error out after the debug prints.
                status = false;
            }
        }
        if (m_debugPrint) {
            std::cout << "\n" << std::endl;
        }

        if (status == false) {
	    sprintf(errMsg, "Error in DMD_PatternLV::BuildDataLookup(): Unable to load pattern \"%s\". The per pin timeset lookup from WFCompiler does not have entries for all pins that are used by the pattern.", (const char*)utlSrcPat.GetName().c_str());
	    UTL_ReportError(UTL_ERR_GENERIC_WARNING, errMsg);
            return status;
        }

        unsigned int channelid = pResMap->getGroupIDBySignal(sigIdLookup[sigIdx]);
        if (channelid == 0) continue;
        sigIdLookup[sigIdx] = channelid - firstSignalID;

        if (sigIdLookup[sigIdx] > largestPinDefined) {
            largestPinDefined = sigIdLookup[sigIdx];
        }
    }
    if (m_debugPrint) {
        for (int i = 0 ; i < signalCount; i++) {
            std::vector<int> dataVal;
            std::vector<int>::iterator dataItr;
            dataVal = DataLU.at(i);
            int j = 0;
            std::cout << "Sig pgid = " <<  validPins[i] << std::endl;
            for (dataItr = dataVal.begin(); dataItr != dataVal.end(); dataItr++) {
                std::cout << "  DataLU[pgid=" << i << "][data=" << j << "] " << "=" << *dataItr << ",  ";
                j++;
            }
            std::cout << "\n" << std::endl;
        }
    }
    return status;
}  // end of BuildDataLookup()

//-------------------------------------------------------------------------------------------------------
// Check micro instructions against instruments.  Not all micro instructions are supported on all
// D1096 boards.  The D1096_16 board is limited in micro instruction support.
//-------------------------------------------------------------------------------------------------------
bool DMD_PatternLV::CheckD96MicroInstructions(UTLSrcPatVarSupport &utlSrcPat, int signalCount,
    std::vector<int> &validPins, std::vector<int> &sigIdLookup, CSCRM_ResMap* pResMap, UTL_DMDHelpers* dmdHelper)
{
    int status = true;
    int missingFlag = 0;
    unsigned int dpin96_flags = globalInstrData.AllDPin96Flags(missingFlag);
    if (missingFlag) {
        char buf[1024];
        sprintf(buf, "Internal error in DMD_PatternLV::CheckD96MicroInstructions(): Unable to check pattern \"%s\" micro instructions against supported instrument types. This feature is new since the pattern was last compiled. To take advantage of this feature it is necessary to recompile the pattern.", utlSrcPat.GetName().c_str());
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, buf);
	return false;
    }
    if (dpin96_flags  > 0) {
        CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
        if (signalCount > 0)  {  // Assumes that scan pins are part of this total
            for (int sigIx = 0; sigIx < signalCount; sigIx++) {
                unsigned int pgidId = validPins[sigIx];
                csc::SignalID sigId = sigIdLookup[sigIx];
                std::vector<csc::ResID> pinResources;
                pResMap->getResources(sigId, TRUE, pinResources);  // over only qualified sites
                for(int i = 0; i < pinResources.size(); i++) {
                    csc::ResID resourceId = pinResources[i];
                    CSCRM_ResourceInfo* resInfo = pResMap->getResourceInfoByID(resourceId);
                    csc::Slot slotNum = resInfo->getSlot();
                    csc::VecMemSize memSize = instrMgr->getVMemDepth(csc::keInstrumentType_DPin96, slotNum);
                    if (memSize == CSCCardImpBase::VM_16M) {
                        char *buff = new char[1024];
                        sprintf(buff, "D96: Unable to load pattern \"%s\". The digital option D1096-16 located in slot %d does not support the following micro instructions:\n", utlSrcPat.GetName().c_str(), slotNum);
                        globalInstrData.GetFlagError(buff);
                        UTL_ReportError(UTL_ERR_GENERIC_WARNING, buff);
                        delete[] buff;
                        return false;
                    }
                }
            }
        }
    }
    return status;
}  // end of CheckD96MicroInstructions

//-------------------------------------------------------------------------------------------------------
// Setup all the pin structures we need to do the rest of the load.  Both pattern pins and scan pins
// need to be filtered by slice, digital type, compiled type, and NULL_PIN state.
// Build the filtered scan pins as we do the final filter on the pattern pins.  When we first
// get the scan pins they have not been filtered at all.
//-------------------------------------------------------------------------------------------------------
bool DMD_PatternLV::SetupPins(UTLDigitalSlice slice, UTLSrcPatVarSupport &utlSrcPat, std::vector<int> &validPins, std::vector<int> &validScanPins, std::vector<int> &sigIdLookup, std::vector<int> &scanPinIndexToPatternPinIndex,int &largestPgid)
{
    bool bHasScan = false;
    UTL::PinML patPinML = PatLV.GetPins();
    // Filtering NULL pins and HW types out now.
    UTL::PinML patternPins;        // Will contain the filtered pins when done.
    utl_IPinMLIter pinItr;
    if (patPinML.Valid()) {
        utl_IPinML ipins = UTL_GetInternalPinML(patPinML);
        // Disable NULL_PINS and pins not of this hwType
        ipins.SetFilter(GetD96DigitalFilter());
        for (pinItr = ipins.Begin(NO_SITES); !pinItr.End(); ++pinItr) {
            const utl_PinSRec& pinRec = (*pinItr);
            int pgid = pinRec.GetPgid();
            largestPgid = (pgid > largestPgid) ? pgid : largestPgid;
            validPins.push_back(pgid);
            PinML pin = UTL_GetPinMLFromPgid(pgid);
            patternPins += pin;
            csc::SignalID sigId = UTL_DMDGetSignalID(pinRec);
            sigIdLookup.push_back(sigId);
        } // all pins
        if (m_debugPrint) {
            std::cout << "Valid pins from SetupPins(): " << std::endl;
	    int size = validPins.size();
            for (int j = 0; j < size; j++) {
                std::cout << "  pgid[" << j << "] = " << validPins[j] << " sigIdLookup[" << j << "] = " << sigIdLookup[j] << std::endl;
            }
            if (size == 0) {
                std::cout << "  No valid pins from SetupPins() " << std::endl;
            }
        }
    }
    // Did we filter them all out?
    int patternPinCount = patternPins.GetNumPins();
    if (patternPinCount == 0) {
        return bHasScan;
    }

    // If we are in a scan pattern then set up the scan pin information
    // based on the filtered patternPin information.
    // Do Scan pins next.
    // TODO:  Expect at some point that these pins will be be filtered so
    // that we only get pins compiled for DMD.  At the moment we are not
    // guaranteed anything.
    int scanPinCount = 0;
    UTL::PinML scanPins;  // will contain completely filtered scan pins
    UTLPatternType patType = utlSrcPat.GetPatternType();
    bHasScan = (patType.GetPatternContent() == UTL_SCAN_PAT);

    // If no scan then skip over pin processing.
    if (bHasScan == false) return bHasScan;

    int nonNullScanCount = 0;

    PinML unfilteredScanPins = utlSrcPat.GetScanPins();
    UTL::PinML interimScanPins;  // will contain filtered scan pins per hardware and NULL pins.

    int interimScanCount = unfilteredScanPins.GetNumPins();

    if (interimScanCount > 0) {
        utl_IPinMLIter scanPinItr;
        if (unfilteredScanPins.Valid()) {
            utl_IPinML ipins = UTL_GetInternalPinML(unfilteredScanPins);
            // Disable NULL_PINS and pins not of this hwType
            ipins.SetFilter(GetD96DigitalFilter());
            for (scanPinItr = ipins.Begin(NO_SITES); !scanPinItr.End() ; scanPinItr++) {
                int pgid = (*scanPinItr).GetPgid();
                if (pgid > largestPgid) largestPgid = pgid;  // save off for later
                const PinML pin = UTL_GetPinMLFromPgid(pgid);
                interimScanPins += pin;
                scanPinCount++;
            }
            // Now filter scan pins based on whether we can find them in the patternPins.
            // This filters them on their compile type.
            if (scanPinCount > 0) {
                scanPinCount = 0;   // starting yet another filter
                PinMLIter s1;
                for (s1 = interimScanPins.Begin(); !s1.End(); ++s1) {
                    int pinLoc = patternPins.Find(*s1);
                    if (pinLoc != -1) {   // found it in the patternPins
                       scanPinIndexToPatternPinIndex.push_back(pinLoc);
                       int pgid = UTL_GetPgidFromPinML(*s1);
                       validScanPins.push_back(pgid);
                       scanPins += (*s1);
                       scanPinCount++;
                    }
                }
            }
        }
    }
    bHasScan = (scanPinCount > 0) ? true : false;  // did we filter all the pins out or not?
    return bHasScan;
}  // end of SetupPins

// Scan through the input PinML (list of pins to test), and return an
// equivalent list of integer pin numbers (PGIDs) and signal numbers (legacy
// DMD).
bool DMD_PatternLV::SetupPinsForSlotCal(UTL::PinML patPinML,
    int hwType, int digType,
    std::vector<int> &validPins,
    std::vector<int> &sigIdLookup, int &largestPgid)
{
    bool bHasScan = false;
    // Filtering NULL pins and HW types out now.
    UTL::PinML patternPins;        // Will contain the filtered pins when done.
    utl_IPinMLIter pinItr;
    if (patPinML.Valid()) {
        utl_IPinML ipins = UTL_GetInternalPinML(patPinML);
        // Disable NULL_PINS and pins not of this hwType
        ipins.SetFilter(GetD96DigitalFilter());
        for (pinItr = ipins.Begin(NO_SITES); !pinItr.End(); ++pinItr) {
            const utl_PinSRec& pinRec = (*pinItr);
            int pgid = pinRec.GetPgid();
            largestPgid = (pgid > largestPgid) ? pgid : largestPgid;
            validPins.push_back(pgid);
            PinML pin = UTL_GetPinMLFromPgid(pgid);
            patternPins += pin;
            csc::SignalID sigId = UTL_DMDGetSignalID(pinRec);
            sigIdLookup.push_back(sigId);
        } // for pinItr
        if (staticDebug) {
            std::cout << "Valid pins from SetupPins(): " << std::endl;
            int size = validPins.size();
            for (int j = 0; j < size; j++) {
                std::cout << "  pgid[" << j << "] = " << validPins[j] << " sigIdLookup[" << j << "] = " << sigIdLookup[j] << std::endl;
            }
            if (size == 0) {
                std::cout << "  No valid pins from SetupPins() " << std::endl;
            }
        }
    }
    // Did we filter them all out?
    int patternPinCount = patternPins.GetNumPins();
    if (patternPinCount == 0) {
        COSMOS_THROW(Cosmos::OutOfBounds,
            "DMD_PatternLV::SetupPinsForSlotCal: Filtered pin list is empty!", "");
    }

    // There are no scan pins for slot cal 
    return bHasScan;
}  // end of SetupPinsForSlotCal

//-------------------------------------------------------------------------------------------------------
// Build the Local vector Id to Gwid Lookup table.  The workspace now contains lvectorid information.
//-------------------------------------------------------------------------------------------------------
bool DMD_PatternLV::BuildLVectorIdToGwidLookup(std::vector<unsigned int> &vectorIdToGwidLookup, UTLSrcPatVarSupport &utlSrcPat)
{
    bool status = false;
    vectorIdToGwidLookup.clear();
    std::vector<int> ltogvectorids = utlSrcPat.GetLVectorIdToVectorIdLookup();
    int *buf = &ltogvectorids[0];
    int num = ltogvectorids.size();
    if (num > 0) {
        status = true;
        vectorIdToGwidLookup.resize(num);
        int ii;
        for (ii = 0; ii < num; ii++) {
           UTLVectorIdSupport vectorID(buf[ii]);
           UTLGWidSupport gwidID(vectorID.GetGWid());
           vectorIdToGwidLookup[ii] = gwidID.GetID();
        }
    }
    if (m_debugPrint) {
    int lookup_size = vectorIdToGwidLookup.size();
    std::cout << "Building LVectorIdToGwid Lookup table with  " << num << " entries." << std::endl;
    for (int q = 0; q < lookup_size; q++) {
        std::cout << q << ")" << " vectorIdToGwidLookup[lvector = " << q << " ] = gwid  " << vectorIdToGwidLookup[q] << std::endl;
    }
    }
    return status;
}  // end of BuildLVectorIdToGwidLookup

//-------------------------------------------------------------------------------------------------------
// Called from DMD_Pattern::Load for each slice of the pattern.
//-------------------------------------------------------------------------------------------------------
bool DMD_PatternLV::LoadSyncRefs()
{
    bool status(true);
    if(SyncRefMapping.size() == 0)
        return status; // nothing to load

    UTLPatternSupport utlPat = PatLV.GetParent();
    UTLSrcPatVarSupport utlSrcPat =  PatLV.GetSourcePatLV();
    std::map<int, std::vector<std::pair<int,int> > > syncRefLocs;
    utlSrcPat.GetSyncRefUsages(syncRefLocs);

    unsigned int phys_addr(GetPhysicalAddress());

    // Load the trigger microinstructions into pattern memory.
    std::map<int, std::vector<UTL_PatternTrigger> >::iterator itrSyncRefMap(SyncRefMapping.begin()), etrSyncRefMap(SyncRefMapping.end());
    for( ; itrSyncRefMap != etrSyncRefMap; ++itrSyncRefMap) {
        int syncrefid(itrSyncRefMap->first);
        std::vector<UTL_PatternTrigger>& patternTriggers(itrSyncRefMap->second);
        std::vector<UTL_PatternTrigger>::iterator itrPatTrigs(patternTriggers.begin()), etrPatTrigs(patternTriggers.end());
        for( ; itrPatTrigs != etrPatTrigs; ++itrPatTrigs) {
            UTL_PatternTrigger &patternTrigger(*itrPatTrigs);
            int slotId(patternTrigger.slotId); // DMD does not use segmentId or instance
            if(!isDMD(slotId))
                continue;
            std::map<int, std::vector<std::pair<int,int> > >::iterator itrSyncRefLocs(syncRefLocs.find(syncrefid));
            if(itrSyncRefLocs != syncRefLocs.end()) {
                std::vector<std::pair<int,int> > locations(itrSyncRefLocs->second);
                std::vector<std::pair<int,int> >::iterator itrLocs(locations.begin()), etrLocs(locations.end());
                for( ; itrLocs != etrLocs; ++itrLocs) {
                    int vector_offset(itrLocs->first); // DMD only supports TRIG and not RESYNC so does not need itrLocs->second = micro-instruction id
                    int vector_addr(phys_addr + vector_offset);
                    UpdateTrigMicroinstruction(syncrefid, slotId, vector_addr, false, m_debugPrint); // false = set it
                }
            }
        }
    }
    return status;
}


bool DMD_PatternLV::
GetScanLookups(UTLSrcPatVarSupport& utlSrcPat,
	       const DataLookUpTable& dataLookup,
	       DMD_ScanSetup*& scanSetup,
	       std::vector<std::vector<int16_t>>& scanIdToLCellId,
	       std::vector<std::vector<int>>& ScanDataLU,
	       std::vector<DMD_PatScanChainData>& ScanChainData,
	       std::vector<int>& pgidToScanPinIndex,
	       std::vector<int>& scanPinIndexToPatternPinIndex,
	       std::vector<int>& validScanPins,
	       std::vector<int>& validPins,
	       int scanPinCount,
	       bool& complete_load,
	       int& num_scan_elements,
	       int& chainCount,
	       int largestPgid)
{
    bool hasScan = true;
    scanSetup = DMD_ScanSetup::GetScanSetup(m_ScanConfigId);
    
    if (scanSetup) {
	char errMsg[1024];

	scanSetup->Execute();
	
	// always load the entire scan pattern , temporary until I can get the incremental load code
	// implemented.
	complete_load = true;
	
	// initialize the data for ScanVectorSet
	std::map<int, int>& scanChainMap = scanSetup->GetScanChainMap();
	chainCount = scanChainMap.size();
	num_scan_elements = utlSrcPat.GetPatternSize(UTL_ScanBlk);
	
	std::vector< unsigned int >::iterator vItr;
	scanIdToLCellId.resize(scanPinCount);
	
	bool useScanCompression = DMD_WFCManager::Instance()->UsesScanCompression();
	
	for(int scanPinIndex = 0; scanPinIndex < scanPinCount; ++scanPinIndex) {
	    int patternPinIndex = scanPinIndexToPatternPinIndex[scanPinIndex];
	    int pgid  = validPins[patternPinIndex];
	    std::vector<unsigned int > ltog = utlSrcPat.GetLCellIdToGCellIdLookup(pgid);
	    
	    pgidToScanPinIndex[pgid] = scanPinIndex;
	    scanIdToLCellId[scanPinIndex] = utlSrcPat.GetScanIdToLCellId(pgid);
	    
	    if (m_debugPrint)
		printf("Dump of ScanDataLU table \n");
	    
	    int lcellid  = -1;
	    for (vItr = ltog.begin(); vItr != ltog.end(); vItr++) {
		lcellid++;
		unsigned int gcellid = *vItr;
		int data_val(0);
		int scan_data_val = 0;
		std::map<unsigned int, unsigned char>::const_iterator luItr = dataLookup[validScanPins[scanPinIndex]].find(gcellid);
		if (luItr != dataLookup[validScanPins[scanPinIndex]].end()) {
		    data_val = luItr->second;
		    scan_data_val = 0;
		    
		    if (useScanCompression) {
			
			// this code converts the compressed form for the M/N/O bits inot the format needed
			// for loading scan. The meaning of the MNO bits are as follows:
			// 
			//    Compressed                 Scan
			// M  Data  (bit 0)            M  input dat   (bit 0)
			// N  I/O   (bit 1)            N  mask        (bit 1)
			// 0  Mask  (bit 2)            0  output data (bit 2)
			
			if (data_val & 0x2) {
			    scan_data_val =  (data_val & 0x4) >> 1;    // move the mask bit
			    scan_data_val |= ((data_val & 0x1) << 2);  // output pin data
			}
			else {
			    scan_data_val = (data_val & 0x1);         // input pin data
			}
		    }

		    if (m_debugPrint)
			printf("  ScanDataLU[%s][%X] = %d, lcellid = %d \n", UTL_GetPinName(pgid), gcellid, data_val,  lcellid);
		    
		}
		else {
		    if (m_debugPrint)
			printf("  ScanDataLU[%s][%X] = unused, lcellid = %d \n", UTL_GetPinName(pgid), gcellid,  lcellid);
		}
		
		ScanDataLU.at(scanPinIndex).push_back(scan_data_val);
	    }
	    if (m_debugPrint)
		printf("\n");
	}
	
	std::map<int, int>::iterator scanChainMap_it;
	// get the scan chain data for each of the scan chains before loading the blocks
	
	for (scanChainMap_it = scanChainMap.begin(); scanChainMap_it != scanChainMap.end(); scanChainMap_it++) {
	    
	    DMD_PatScanChainData ChainData;
	    
	    ChainData.ChainId =  scanChainMap_it->second;
	    int chain_pgid = scanChainMap_it->first;
	    PinML chain_pins = UTL_GetPinMLFromPgid(chain_pgid);
	    const utl_IPinML chain_ipins = UTL_GetInternalPinML(chain_pins);
	    ChainData.NumPins = chain_ipins.GetNumPins();
	    
	    if (ChainData.NumPins == 1) {
		// this chain uses all three bits for on scan pin
		int scan_pin_index = pgidToScanPinIndex[chain_pgid];
		if (scan_pin_index != -1) {
		    ChainData.ScanPinLoc1 = pgidToScanPinIndex[chain_pgid];
		}
		else {
		    sprintf(errMsg, "Internal error in DMD_PatternLV::LoadSlice(): Unable to load pattern \"%s\". Illegal chain pgid = %d.", utlSrcPat.GetName().c_str(), chain_pgid);
		    UTL_ReportError(UTL_ERR_GENERIC_WARNING, errMsg);
		    return false;
		}
	    }
	    else {
		// The pattern is sharing the 3 bits betweens input and output pins, Get the data for
		// the input and output pins.
		utl_PinSRec pinRec1 = chain_ipins.GetPinRec(UTL::SITE_1, 0);
		utl_PinSRec pinRec2 = chain_ipins.GetPinRec(UTL::SITE_1, 1);
		int pin_pair_pgid1 = pinRec1.GetPgid();
		int pin_pair_pgid2 = pinRec2.GetPgid();
		if (pin_pair_pgid1 > largestPgid || pin_pair_pgid2 > largestPgid) {
		    sprintf(errMsg, "Internal error in DMD_PatternLV::LoadSlice(): Unable to load pattern \"%s\". Illegal chain pgid for shared in/out.", utlSrcPat.GetName().c_str());
		    UTL_ReportError(UTL_ERR_GENERIC_WARNING, errMsg);
		    return false;
		}
		
		int scan_pin_index1 = pgidToScanPinIndex[pin_pair_pgid1];
		if (scan_pin_index1 != -1) {
		    ChainData.ScanPinLoc1 = scan_pin_index1;
		}
		int scan_pin_index2 = pgidToScanPinIndex[pin_pair_pgid2];
		if (scan_pin_index2 != -1) {
		    ChainData.ScanPinLoc2 = scan_pin_index2;
		}
		// Check if we had any problems and bail.
		if ((scan_pin_index2 == -1) || (scan_pin_index1 == -1)) {
		    sprintf(errMsg, "Internal error in DMD_PatternLV::LoadSlice(): Unable to load pattern \"%s\". Illegal chain pgid for shared in/out.", utlSrcPat.GetName().c_str());
		    UTL_ReportError(UTL_ERR_GENERIC_WARNING, errMsg);
		    return false;
		}
	    }
	    ScanChainData.push_back(ChainData);
	}
    }
    else {
	hasScan = false;
    }
    return hasScan;
}


//-------------------------------------------------------------------------------------------------------
// Called from DMD_Pattern::Load for each slice of the pattern.
//-------------------------------------------------------------------------------------------------------
bool DMD_PatternLV::LoadSlice(UTLDigitalSlice slice, bool complete_load, int hwType)
{
    m_timeLoadVecData = 0.0;
    m_timeLoadOpCodes = 0.0;
    m_timeLoadScanData = 0.0;

    char errMsg[1024];
    // clear the label name to offset cache - do we even need this any more?
    m_LabelToOffset.clear();
    bool status = true;
    if (LoaderStatus & DMD_InitialLoad)
	complete_load = true;
    else
	complete_load = false;

    UTLPatternSupport utlPat = PatLV.GetParent();
    UTLSrcPatVarSupport utlSrcPat =  PatLV.GetSourcePatLV();

    if ((utlPat.GetPatternStatus() & UTL_PAT_FORCE_RELOAD) || (LoaderStatus & DMD_PatternStale)) {
    Cosmos::CpuTickTime startVectorTime;
    UTLInstrVarCacheObj enableInsrVarCache(&PatLV);
    UTLSrcPatVarCacheObj enableSrcVarCache(&utlSrcPat);

    int digType = UTLPatternSupport::GetDigitalTypeId("D96");

    int dataRatio = slice.GetDataRatio();

    SitesContext sitesContext(LOADED_SITES_TYPE);

    if (m_debugPrint || m_printAddrOnly) {
        std::cout << "Loading pattern " << utlSrcPat.GetName() << std::endl;
        //m_debugPrint = FALSE;
    }
    UTL_PatternStatusFlags pat_status = utlPat.GetPatternStatus();
    if (pat_status & UTL_PAT_GWID_OUT_OF_SYNC) {
        sprintf(errMsg, "D96: Unable to load pattern \"%s\". Changes to global resources (such as editing OXBI cells in the Pattern Group Waveform Table) have been made to the pattern.  Please save all changes, unload the test program, recompile the pattern, and reload.", utlSrcPat.GetName().c_str());
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, errMsg);
        return false;
    }

    UTL_DMDHelpers *dmdHelper = UTL_DMDHelpers::Instance();
    CSCRM_ResMap   *pResMap = CSCRM_ResMap::getInterface();

    bool valid_instruments = false;
    csc::UINT32 num_instruments = pResMap->getJobInstrumentTypeCount();
    if (num_instruments > 0) {
        std::set<csc::teInstrumentType> instr_types;
        pResMap->getJobInstrumentTypes(instr_types);
        std::set<csc::teInstrumentType>::iterator instr_iter = instr_types.find(csc::keInstrumentType_DPin96);
        if (instr_iter != instr_types.end())
            valid_instruments = true;
    }
    if (valid_instruments == false)
        return true; // nothing to load

    std::vector<int> validPins;      // sig index yields pgid for patternPins - built during filtering
    std::vector<int> sigIdLookup;    // index by pgid yields sigId
    std::vector<int> validScanPins;  // the pgid equivalent of scanPins - built during filtering
    std::vector<int> scanPinIndexToPatternPinIndex;  // a scan index yields an equivalent pin index where the pin is located in patternPins
    std::vector< std::vector<int16_t> > scanIdToLCellId;
    int largestPgid = 0;

    bool bHasScan = SetupPins(slice, utlSrcPat, validPins, validScanPins, sigIdLookup, scanPinIndexToPatternPinIndex, largestPgid);
    std::vector< int > pgidToScanPinIndex(largestPgid+1,-1);
    if (validPins.size() == 0) {
        //Exit quietly if nothing to do.
        //std::cout <<  "All pins filtered out.  No DMD pattern pins. Unable to load pattern " << utlSrcPat.GetName().c_str() << std::endl;
        ResetLoaderStatus(DMD_PatternStale);
        SetLoaderStatus(DMD_PatternLoaded);
        ResetForcePatternReloadFlags(/* DMD_StaleVectors*/);
        return 1;
    } 


    int cpgid = utlPat.GetPatternNameSpace().GetID();
    const PatternGroupLookup& lkTable = DMD_WFCManager::Instance()->GetPatternGroupLookup(cpgid);
    const LookUpTable& tsetLookup = lkTable.GetTmSetLookupTable();
    if (tsetLookup.size() <= 0) {
        sprintf(errMsg, "Internal error in DMD_PatternLV::LoadSlice(): Unable to load pattern \"%s\". Error obtaining tsetLookup table from WFCompiler.", utlSrcPat.GetName().c_str());
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, errMsg);

        return false;
    }
    const LookUpTable& fsetLookup = lkTable.GetFmtSetLookupTable();
    if (fsetLookup.size() <= 0) {
        sprintf(errMsg, "Internal error in DMD_PatternLV::LoadSlice(): Unable to load pattern \"%s\". Error obtaining fsetLookup table from WFCompiler.", utlSrcPat.GetName().c_str());
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, errMsg);
        return false;
    }
    const DataLookUpTable& dataLookup = lkTable.GetDataLookupTable();
    if (dataLookup.size() <= 0) {
        sprintf(errMsg, "Internal error in DMD_PatternLV::LoadSlice(): Unable to load pattern \"%s\". Error obtaining dataLookup table from WFCompiler.", utlSrcPat.GetName().c_str());
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, errMsg);
        return false;
    }

    if (largestPgid > dataLookup.size()-1) {
        sprintf(errMsg, "Error in DMD_PatternLV::LoadSlice(): Unable to load pattern \"%s\". The per pin timeset lookup from WFCompiler does not have entries for all pins that are used by the pattern.", (const char*)utlSrcPat.GetName().c_str());
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, errMsg);
        return false;
    }


    int numBlocks = PatLV.GetNumBlocks();
    DMD_ScanSetup* scanSetup  = NULL;
    csc::UINT32 crc16, crc32;
    csc::UINT32* svsBuf = NULL;
    csc::UINT32* svbBuf = NULL;
    csc::UINT32 svbSize = 0;
    csc::UINT32 svsBufSize = 0;
    csc::UINT32 headerSize=0;
    csc::UINT32 footerSize=0;
    int chainCount=0;

    int scanPinCount = validScanPins.size();
    std::vector < std::vector <int> > ScanDataLU(scanPinCount);
    std::vector<DMD_PatScanChainData> ScanChainData;
    int num_scan_elements = 0;

    DMD_PatternExec* patExec = NULL;
    if (bHasScan) {
	bHasScan = GetScanLookups(utlSrcPat, dataLookup, scanSetup, scanIdToLCellId, ScanDataLU, ScanChainData, 
				  pgidToScanPinIndex, scanPinIndexToPatternPinIndex, validScanPins, validPins,
				  scanPinCount, complete_load, num_scan_elements, chainCount, largestPgid);
	if (bHasScan) {

	    complete_load = true;
	    CSCDPIN96SVS::getSize(headerSize,footerSize,chainCount);
            csc::UINT32 svbCount = (num_scan_elements -1 ) / 72 + 1;
            svbSize  = CSCDPIN96SVB::getSize(chainCount); //in 32 bit words

            svsBufSize = headerSize + footerSize + svbCount*svbSize; //in 32 bit words
            svsBuf = new csc::UINT32[svsBufSize];
            //do we need to clear ?
            memset(svsBuf,0,svsBufSize * sizeof(csc::UINT32));
            svbBuf = svsBuf + headerSize;

            CSCDPIN96SVS::setHeaderStart(svsBuf, CSCDPIN96SVS::htStart);
            CSCDPIN96SVS::setFormat(svsBuf, CSCDPIN96SVS::hfFormat1);
            CSCDPIN96SVS::setChainCount(svsBuf, chainCount - 1);
            CSCDPIN96SVS::setHeaderSigature(svsBuf, CSCDPIN96SVS::SIGNATURE);
            CSCDPIN96SVS::setSVBCount(svsBuf, svbCount - 1);

	    std::vector<DMD_PatScanChainData>::iterator scanChainDataIter;
	    for (scanChainDataIter = ScanChainData.begin(); scanChainDataIter != ScanChainData.end(); scanChainDataIter++) {
                CSCDPIN96SVS::setChainIdTag(svsBuf, scanChainDataIter->ChainId, CSCDPIN96SVS::htSCID);
                CSCDPIN96SVS::setChainId(svsBuf, scanChainDataIter->ChainId, scanChainDataIter->ChainId);
	    }
        }
    }

    unsigned int signalCount = validPins.size();
    int blockVectorCount = 8192; //default size but can change later
    int currentBlock = 0;
    int currentVector = 0; //vector index inside the translated block
    int sigIdx;
    int iSignalCount;

    unsigned int* dataPtr = NULL;
    int dataSize = 0;
    const int bitsPerPin = 3;

    int16* blockVectorData[signalCount];
    for (sigIdx = 0; sigIdx < signalCount; sigIdx++) {
        blockVectorData[sigIdx] = NULL;
    }

    int blockStartOffset;


    CSCRM_InstrumentTypeInfo* instrTypeInfo = pResMap->getInstrumentTypeByType(csc::keInstrumentType_DPin96);
    unsigned int firstSignalID = instrTypeInfo->getFirstSigGroup();

    std::vector< int > label_locations;

#ifdef OLD_CODE
/*  Need something like this in the future for backward compability checking..
    // Verify that the micro instructions we are about to see are supported.
    char* tmpbuf = new char[256];
    int ok = pat.CheckForValidMicroInstr(tmpbuf,label_locations);
    if (!ok) {
        sprintf(errMsg, "D96: Unable to load pattern \"%s\". Incompatible version of binary pattern encountered. The micro instruction \"%s\" is not supported.", patSrcVar.GetName(),tmpbuf);
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
        delete[] tmpbuf;
        status = false;
        return status;
    }
    else {
        delete[] tmpbuf;
    }
*/
#endif

    status = CheckD96MicroInstructions(utlSrcPat, signalCount, validPins, sigIdLookup, pResMap, dmdHelper);
    if (status == false) return status;

    int largestPinDefined = 0;
    bool mystatus;

    std::vector < std::vector <int> > DataLU(signalCount);
    mystatus = BuildDataLookup(signalCount, utlSrcPat, dataLookup, DataLU, validPins, sigIdLookup, pResMap, firstSignalID, largestPinDefined);
    if (mystatus == false) {
        return false;
    }

    std::vector<unsigned int> vectorIdToGwidLookup;
    mystatus = BuildLVectorIdToGwidLookup(vectorIdToGwidLookup, utlSrcPat);
    if (mystatus == false) {
        sprintf(errMsg, "Internal error in DMD_PatternLV::LoadSlice(): Unable to load pattern \"%s\". Problems building local vector to gwid lookup table.", utlSrcPat.GetName().c_str());
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, errMsg);
        return false;
    }

    unsigned int sigWords = CSCDPIN96PVB::getSigWords(largestPinDefined + 1); //need real count, 1 based
    unsigned int pvbSize = CSCDPIN96PVB::getSize(sigWords, bitsPerPin); //in 32 bit words
    //Athough the description says the following functions return sizes in 32bit word, they actually return bytes.
    //Need to compensate that
    unsigned int pvbHeaderSize = CSCDPIN96PVB::getHeaderSize() / sizeof(csc::UINT32);
    unsigned int pvbFooterSize = CSCDPIN96PVB::getFooterSize() / sizeof(csc::UINT32);
    csc::UINT32  pvsHeaderSize =2;
    csc::UINT32  pvsFooterSize =2;
    CSCDPIN96PVS::getSize(pvsHeaderSize, pvsFooterSize);
    csc::UINT32  crcBufSize = pvsHeaderSize*sizeof(csc::UINT32) - sizeof(csc::UINT32);

    static int nextStartAddr = 0;   // KLUDGE
    DMD_PatternAllocator *PA = DMD_PatternAllocator::Instance();
    csc::UINT32 startAddr = physical_addr;
    //if (startAddr == -1) startAddr = nextStartAddr;

    //struct timeval block_start;
    //struct timeval block_end;
    //double tS = 0;
    //double tE = 0;

/*
    int num = mylookup.size();
    std::cout << "Building LVectorIdToGwid Lookup table with  " << num << " entries." << std::endl;
    for (int q = 0; q < num; q++) {
        std::cout << q << ")" << " mylookup[lvector = " << q << " ] = gwid  " << mylookup[q] << std::endl;
    }
*/

    csc::UINT32* priorPvsBuf = NULL;
	CSCInstrumentType::ThreadTable threadedLoader;
	CSCInstrumentManager::getIMInstance()->getInstrumentTypePtr(csc::keInstrumentType_DPin96)->initUODVecLoader(threadedLoader);

    std::vector<int> lvectorids;

    int scanElem = 0;
    for (currentBlock = 0; currentBlock< numBlocks; ++currentBlock) {
        //gettimeofday(&block_start,0);
	
	
        // The new workspace contains local vectorids so we get them directly.
        lvectorids = utlSrcPat.GetVectorIds(currentBlock, complete_load);

        /* int n = lvectorids.size();
        std::cout << "Dumping info back from getting the local vector ids. " << std::endl;
        std::cout << "There are " << n << " lvectorids in vector data for block " << currentBlock << std::endl;
        for (int q=0; q < n; q++) {
            int vidx  = lvectorids[q];
            int gwid = vectorIdToGwidLookup[vidx];
            std::cout << "Source vector " << q << "lvectorids = " << vidx << " gwid = " << gwid << std::endl;
        } */

	bool load_block = true;
	if (complete_load == false)
	load_block = utlSrcPat.IsBlockDirty(currentBlock);

        // Get Instrument Specific Data which was written using AllocateTSBlockData() by translator.
        unsigned int indirect_size = 0;
        std::vector<unsigned int> indirect_buf;
        // index DMD_BlockDataSize contains buffer size needed for getting data blob
        int size = sizeof(unsigned int);
        int bytes_read = PatLV.GetTSBlockData(currentBlock, DMD_BlockDataSize, (void*)&indirect_size, size, false, true);
        if (indirect_size > 0 ) {
            indirect_buf.resize(indirect_size);
            dataPtr = &(indirect_buf[0]);
            // index DMD_BlockData contains data blob
            bytes_read = PatLV.GetTSBlockData (currentBlock, DMD_BlockData, (void*&)dataPtr, indirect_size, false, true);
        }


        if (((bytes_read == -1) || (indirect_size <= 0)) && complete_load == true) {
            sprintf(errMsg, "Internal error in DMD_PatternLV::LoadSlice(): Unable to load pattern \"%s\". Problems obtaining instrument specific data for block %d.", utlSrcPat.GetName().c_str(), currentBlock);
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, errMsg);
            return false;
        }
	
	DMD_InstrData instrData;
	instrData.Serialize(dataPtr);
	blockVectorCount = instrData.GetElemCount();
        if (blockVectorCount > 8192) {
            char errMsg[1024];
	    sprintf(errMsg, "D96: Unable to load pattern \"%s\". The pattern contains an invalid translation for D96 micro-instructons.. Please recompile the pattern.", (const char*)PatLV.GetName());
	    UTL_ReportError(UTL_ERR_GENERIC_WARNING, errMsg);
            status = false;
            break;
        }


	std::vector<unsigned int> microInstrs;
	microInstrs.clear();

        if (dataPtr && load_block) {
            if (m_debugPrint)
                instrData.print();
            //Read the vertical stripes of vector data.
            int16* dataBuf[signalCount];
            for (sigIdx = 0; sigIdx < signalCount; sigIdx++) {
                // read all the data and filter it later on if we want to skip any
                int bufferSize = utlPat.GetVectorBlockSize() * dataRatio;
                int16* data_buffer = new int16[bufferSize];
                int pgid = validPins[sigIdx];
                int numVectorData = utlSrcPat.GetVectorData(currentBlock, UTL_NormalBlk, pgid, data_buffer, bufferSize, false, complete_load);
                if (numVectorData == -1) {
                   sprintf(errMsg, "Internal error in DMD_PatternLV::LoadSlice(): Problems encountered in \"GetVectorData\" where there may be an invalid block number, invalid pin, or the buffer may be too small.");
                   UTL_ReportError(UTL_ERR_GENERIC_WARNING, errMsg);
                   return false;
                }
                blockVectorData[sigIdx] = data_buffer;
            }


            unsigned int pvsSize =  pvbSize * blockVectorCount + pvsHeaderSize + pvsHeaderSize;
            unsigned int* buf = new unsigned int[pvsSize]; // allocate and initialize pvs memory
            memset(buf,0,pvsSize * sizeof(unsigned int));
            csc::UINT32 *pvsBuf = (csc::UINT32*)buf;

            CSCDPIN96PVS::setHeaderStart(pvsBuf, CSCDPIN96PVS::htStart);
            CSCDPIN96PVS::setFormat(pvsBuf, CSCDPIN96PVS::hfFormat1);
            CSCDPIN96PVS::setSignalCount(pvsBuf, largestPinDefined/*signalCount -1*/); //it is 0 based
            CSCDPIN96PVS::setHeaderSigature(pvsBuf, CSCDPIN96PVS::SIGNATURE);
            CSCDPIN96PVS::setPVBCount(pvsBuf, blockVectorCount-1);//0 based
            CRCCalc::initCRC(crc32);
            CRCCalc::calcCRC32_pciex(crc32, (unsigned char*)pvsBuf, crcBufSize);
            csc::UINT32* pvbBuf = pvsBuf+2/*pvsHeaderSize*/;

            int offset, num_vectors, largest_offset;
// LRS: Implementation may not be right.  Needs to be reviewed by Gary.
            blockStartOffset = utlSrcPat.GetBlockStartOffset(currentBlock);
            UTLTestProgSupport::IncrPatternLoadedSize(num_vectors);

            //cout << "Block "  <<  currentBlock << " contains " << blockVectorCount << "vectors" << std::endl;
            for (currentVector = 0; currentVector < blockVectorCount ; ++currentVector) {

                int global_srcVector = instrData[currentVector].GetVectorId();  // global value relative to start of pattern
                int srcVector = global_srcVector - blockStartOffset;   // turn it into a local value within the block

//                printf ("Inside LoadSlice() - startAddr = %d, currentVector = %d, global_srcVector = %d, blockStartOffset = %d, srcVector = %d\n",
//                                startAddr, currentVector, global_srcVector, blockStartOffset, srcVector);

                CSCDPIN96PVB::setHeaderStart(pvbBuf, CSCDPIN96PVB::htStart);
                CSCDPIN96PVB::setFormat(pvbBuf, CSCDPIN96PVB::hfFormat1); //always  has this value
                CSCDPIN96PVB::setSigWords(pvbBuf, sigWords -1 );//0 based
                CSCDPIN96PVB::setICS(pvbBuf, 0);//set to 1 if in matchloop

                if (instrData[currentVector].GetWFT() == 255) { //idle vectors
                    CSCDPIN96PVB::setFSet(pvbBuf, 255);
                    CSCDPIN96PVB::setTSet(pvbBuf, 255);
                }
                else {
                    int vidx  = lvectorids[srcVector];
                    int gwid = vectorIdToGwidLookup[vidx];
                    // std::cout << " srcVector = " << srcVector << " lvectorid = " << vidx << ", gwid = " << gwid << std::endl;
                    // if (m_printAddrOnly)  {  // compare old approach with new approach
                       //int mygwid = pat.GetVectorGwidArray(global_srcVector,srcVector);
                       //if (mygwid != gwid)
                          //cout << "NO MATCH for vector " << srcVector <<  " lvectorid = " << vidx << " : gwid = "  << gwid << ", mygwid = " << mygwid << std::endl;
                    // }

                    LookUpTable::const_iterator tsItr = tsetLookup.find(gwid);
                    csc::UINT32 tset =  (tsItr != tsetLookup.end()) ? tsItr->second : -1;
                    LookUpTable::const_iterator fsItr = fsetLookup.find(gwid);
                    const csc::UINT32 fset = (fsItr != fsetLookup.end()) ? fsItr->second : -1;
                    CSCDPIN96PVB::setFSet(pvbBuf, fset);
                    CSCDPIN96PVB::setTSet(pvbBuf, tset);
                }

                int DCStartFlag = instrData[currentVector].GetDCStart();
                int DCEndFlag = instrData[currentVector].GetDCEnd();
                //int ignoreFlag = instrData[currentVector].GetIgnoreFail();

                CSCDPIN96PVB::setCycleTypeErr(pvbBuf,DCStartFlag);
                CSCDPIN96PVB::setCycleTypeData(pvbBuf,DCEndFlag);
                //CSCDPIN96PVB::setIgnoreFail(pvbBuf,ignoreFlag);

                CSCDPIN96PVB::setXref(pvbBuf, 0, false);
                //CSCDPIN96PVB::setCycleTypeData(pvbBuf,0);
                CSCDPIN96PVB::setFCStart(pvbBuf, 0);
                CSCDPIN96PVB::setFCEnd(pvbBuf, 0);
                csc::UINT32 operand = 0;
                CSCDPIN96PVB::OpCode opCode;
		CSCDPIN96PVB::OpCode lastOpCode;
                CSCDPIN96PVB::CondOpCode condOpCode;


		opCode = (CSCDPIN96PVB::OpCode) instrData[currentVector].GetMicroInstr();
		condOpCode = (CSCDPIN96PVB::CondOpCode) instrData[currentVector].GetCondMicroInstr();
		operand = instrData[currentVector].GetOperand();
		if (opCode == CSCDPIN96PVB::LoopEnd1) {
		    if (lastOpCode == CSCDPIN96PVB::LoopEnd2) {  //SPR137565
			char buff[1024];
			sprintf(buff, "D96: Unable to load pattern \"%s\". The EndLoop micro-instruction on vector %d does not comply with hardware limitations requiring at least 1 vector between ENDLOOPA and ENDLOOPB. Please fix and recompile the pattern.", utlSrcPat.GetName().c_str(), global_srcVector+1);
			UTL_ReportError(UTL_ERR_GENERIC_WARNING, buff);
			status = false;
                        break;
		    }
		}
		lastOpCode = opCode;

                unsigned int instr_flags =  instrData[currentVector].GetFlags();
                if (instr_flags != 0) {
                    if ((instr_flags & DMD_InstSendPipeline) == DMD_InstSendPipeline)
                        operand = utlPat.GetPatternSendPipeline() -2;
                    else if ((instr_flags & DMD_InstMatchPipeline) == DMD_InstMatchPipeline)
                        operand = utlPat.GetPatternMatchPipeline() -2;
                }

		if (DMD_PatternLV::testPort != NULL) {
		    unsigned int microcode_L32 = 0;
		    unsigned int microcode_U32 = 0;
		    uint64_t microcode = 0;
		    microcode_L32 = (operand & DMDOperandMask);
		    microcode_U32 |= (opCode & DMDOpcodeMask);
		    microcode_U32 |= ((condOpCode & DMDCondMask) << DMDCondShift);
                    if (DCEndFlag || DCStartFlag) 
                        microcode_U32 |= ((((DCEndFlag & 1) << 1) | (DCStartFlag&1)) << DMDDCShift);
		    microInstrs.push_back(microcode_L32);
		    microInstrs.push_back(microcode_U32);
		}
			    

                CSCDPIN96PVB::setOpCode(pvbBuf,opCode);
                CSCDPIN96PVB::setCondOpCode(pvbBuf,condOpCode);
                CSCDPIN96PVB::setRepeatCount(pvbBuf, operand);
                for (int sigIdx = 0 ; sigIdx < signalCount; ++sigIdx) {
                    int pgid = validPins[sigIdx];
                    unsigned int data;
		    data = blockVectorData[sigIdx][srcVector];
                    int dmd_data = DataLU[sigIdx][data];
                    /* Inline - CSCDPIN96PVB::setPinData(pvbBuf,  sigWords, bitsPerPin,
                                                         sigIdLookup[sigIdx], DataLU[sigIdx][data]); */

//                    printf ("  Inside LoadSlice() - Vector Addr: %d , Pgid: %d, dmd_data = %d ( DataLU[ sigIdx = %d ][ data = %d ] )\n",
//                                 virtualSrcVector, pgid, dmd_data, sigIdx, data);

                    csc::UINT32* pos = pvbBuf +  (3 + (sigIdLookup[sigIdx] / 32));
                    csc::UINT32 i, mask = (1 << (sigIdLookup[sigIdx] % 32));
                    for (i = 0; i < bitsPerPin; ++i) {
                        if (dmd_data & 0x1) {
                            *pos |= mask;
                        }
                        else {
                            *pos &= (~mask);
                        }
                        dmd_data >>= 1;
                        pos += sigWords;
                    }
                }
                CRCCalc::initCRC(crc16);
                CRCCalc::calcCRC16_pciex(crc16, (unsigned char*)pvbBuf, pvbSize*sizeof(csc::UINT32) - sizeof(csc::UINT32));
                CRCCalc::finilizeCRC16(crc16);
                csc::UINT32* pvbFooter = pvbBuf + pvbSize - pvbFooterSize;
                CSCDPIN96PVB::setCRC16(pvbFooter, crc16);
                CSCDPIN96PVB::setHeaderEnd(pvbFooter, CSCDPIN96PVB::htEnd);
                CRCCalc::calcCRC32_pciex(crc32, (unsigned char*)pvbBuf, pvbSize*sizeof(csc::UINT32));
                pvbBuf+=pvbSize;
            } //loop over vectors




            //make sure the pointer points to PVS Footer at this time.
            csc::UINT32* pvsFooter = pvsBuf + pvsSize - pvsFooterSize;
            CSCDPIN96PVS::setHeaderEnd(pvsFooter,CSCDPIN96PVS::htEnd);
            CSCDPIN96PVS::setReserved(pvsFooter, 0);

            CRCCalc::calcCRC32_pciex(crc32, (unsigned char*)pvsFooter, pvsFooterSize*sizeof(csc::UINT32) - sizeof(csc::UINT32));
            CRCCalc::finilizeCRC32(crc32);
            CSCDPIN96PVS::setCRC32(pvsFooter, crc32);

            ///--------------------------------------Load to HW
            if (m_debugPrint || m_printAddrOnly)
                std::cout << "Loading pattern pid = " << PatLVId << " block(" << currentBlock << ") at memory location " << startAddr << std::endl;
            for(CSCInstrumentType::ThreadTable::const_iterator itr(threadedLoader.begin()), etr(threadedLoader.end()); itr != etr; ++itr)
                (*itr)->loadUODVectors((csc::UINT32*)pvsBuf, startAddr, (csc::UINT32)pvsSize);
            if (priorPvsBuf) delete[] priorPvsBuf;
            priorPvsBuf = pvsBuf;

	    if (DMD_PatternLV::testPort != NULL) {
		DMD_PatternLV::callbackVldTest(microInstrs.data(), microInstrs.size()/2);
	    }


            startAddr += blockVectorCount;
            /****************************************/
            /*  NOTE:  Only temporary.              */
            /****************************************/
            //nextStartAddr = startAddr;

            // Delete the stripes of data buffer that were allocated.
            for (sigIdx = 0; sigIdx < signalCount; sigIdx++) {
                if (blockVectorData[sigIdx] != NULL) {
                    int16* pinData = blockVectorData[sigIdx];
                    delete [] pinData;
                    blockVectorData[sigIdx] = NULL;
                }
            }

	    utlSrcPat.ClearBlockDirty(currentBlock);
        } // block is dirty and needs to be loaded.
        else {
            // block is not dirty or DataPtr == NULL because of a problem
            if (complete_load) {
		// error invalid load, DataPtr is NULL
                status = false;
            }
	    else {
		// partial load, block was not dirty.
		startAddr += blockVectorCount;
	    }
		
        }

	if ((Core::TesterBus::TesterItf::isSimMode() == true) && (currentBlock >= 2) && (!(m_debugPrint))) {
	    // Under simulator excersize the block loading code / logic for couple of blocks only
	    break; // out of for ( int currentBlock = 0; ...) loop
	}

        //gettimeofday(&block_end,0);
        //tS = block_start.tv_sec*1000000 + block_start.tv_usec;
        //tE = block_end.tv_sec*1000000 + block_end.tv_usec;
        //std::cout << " block(" << currentBlock << ") = " << tE - tS << ";" << std::endl;

    }//loop over blocks
    Cosmos::CpuTickTime stopVectorTime;
    m_timeLoadVecData = stopVectorTime.time(startVectorTime);

    if (bHasScan && status == true) {
	
	// load the scan data 
	Cosmos::CpuTickTime startScanDataTime;
	unsigned int scanSignalCount = validScanPins.size();
	int16* scanBlockVectorData[scanSignalCount];
	for (sigIdx = 0; sigIdx < scanSignalCount; sigIdx++) {
	    scanBlockVectorData[sigIdx] = NULL;
	}

	int numScanBlocks = utlSrcPat.GetNumBlocks(UTL_ScanBlk);
	for (int scanBlock = 0; scanBlock< numScanBlocks; ++scanBlock) {
	    
	    
	    int num_scan_elements = utlSrcPat.GetBlockSize(scanBlock, UTL_ScanBlk);
	    for (int scanPinIndex = 0; scanPinIndex < scanSignalCount; scanPinIndex++) {
		
		int bufferSize = (num_scan_elements-1) /4 +1;
		
		int16 data_buffer[bufferSize];
		int16* scanCellData = new int16[num_scan_elements];
		int pgid = validScanPins[scanPinIndex];
		std::vector<int16>& scanid_to_lcellid = scanIdToLCellId[scanPinIndex];
		
		int numVectorData = utlSrcPat.GetVectorData(scanBlock, UTL_ScanBlk, pgid, data_buffer, bufferSize, false, complete_load);
		if (numVectorData == -1) {
		    sprintf(errMsg, "Internal error in DMD_PatternLV::LoadSlice(): Problems encountered in \"GetVectorData\" where there may be an invalid block number, invalid pin, or the buffer may be too small.");
		    UTL_ReportError(UTL_ERR_GENERIC_WARNING, errMsg);
		    return false;
		}
		
		for (int scan_cell_index = 0; scan_cell_index < num_scan_elements; scan_cell_index++) {
		    int word_index = scan_cell_index / 4;
		    int word_shift = (scan_cell_index % 4) *2;
		    int scanId = (data_buffer[word_index] >> word_shift) & 0x3;
		    
		    int lcellid = scanid_to_lcellid[scanId];
		    scanCellData[scan_cell_index] = lcellid;
		}
		
		scanBlockVectorData[scanPinIndex] = scanCellData;
	    }
	    
	    
	    // This block contains scan data (num_vectors < largest_offset)
	    FillScanBlockData(scanBlock, numScanBlocks, num_scan_elements, scanElem, svbBuf, svbSize, scanPinCount, scanPinIndexToPatternPinIndex, 
			      validScanPins, ScanDataLU, scanSetup, utlSrcPat, scanBlockVectorData, ScanChainData);
		
	    for (int scanPinIndex = 0; scanPinIndex < scanSignalCount; scanPinIndex++) {
		
		delete[] scanBlockVectorData[scanPinIndex] ;
	    }

	    if ((Core::TesterBus::TesterItf::isSimMode() == true) && (scanBlock >= 2) && (!(m_debugPrint))) {
		// Under simulator excersize the block loading code / logic for couple of blocks only
		break; // out of for ( int currentBlock = 0; ...) loop
	    }
	}

        CSCDPIN96SVS::setHeaderEnd(svbBuf,  CSCDPIN96SVS::htEnd);
        CRCCalc::initCRC(crc32);
        CRCCalc::calcCRC32_pciex(crc32, (unsigned char*)svsBuf, svsBufSize  * sizeof(csc::UINT32));
        CRCCalc::finilizeCRC32(crc32);
        CSCDPIN96SVS::setCRC32(svbBuf, crc32);
	
        csc::UINT32 startAddr = PA->GetScanAddr(GetPID());
	
        if (m_debugPrint || m_printAddrOnly)
            std::cout << "Loading Scan pattern " << PatLVId << " at memory location " << startAddr << std::endl;
        for(CSCInstrumentType::ThreadTable::const_iterator itr(threadedLoader.begin()), etr(threadedLoader.end()); itr != etr; ++itr)
            (*itr)->loadUODScanVectors((csc::UINT32*)svsBuf, startAddr, (csc::UINT32)svsBufSize);
	
        DumpSVS(svsBuf, svsBufSize, chainCount);
	Cosmos::CpuTickTime stopScanDataTime;
	m_timeLoadScanData = stopScanDataTime.time(startScanDataTime); 
    }
    

    for(CSCInstrumentType::ThreadTable::const_iterator itr(threadedLoader.begin()), etr(threadedLoader.end()); itr != etr; ++itr)
        (*itr)->waitForDone(10); // Wait for threading loaders to finish with buffers before deleting them.
    if (priorPvsBuf) delete[] priorPvsBuf;
    if (svsBuf)      delete[] svsBuf;

    //TODO: Loader flags need to end up down in driver area eventually
    ResetLoaderStatus(DMD_PatternStale);
    SetLoaderStatus(DMD_PatternLoaded);
    ResetForcePatternReloadFlags(/*DMD_StaleVectors*/);
    //DebugDump(stdout, 1);
    if (m_printAddrOnly) {
        std::cout << "    Pattern load complete for " << utlSrcPat.GetName() << std::endl;
    }

    //-----------------------------------------------------
    // verify pattern data in memory
    //-----------------------------------------------------
    //bool verifyStatus = true;
    if(m_verifyPat && !Core::TesterBus::TesterItf::isSimMode()) {
	/*verifyStatus =*/ VerifyPattern(slice, hwType);
    }


    }


    return status;
}



// This method returns the Slot Cal vector data for given blockNum and pin.
// The valid blockNum value is: 0 <= blockNum < GetNumDigitalSliceBlocks()
// The block_type specifies whether to get the data form a Normal (Parallel)
// vector block or a Scan block (Always==normal for slot cal).
// The valid pin (Pin Identifier) is one of the pins obtained by GetPins().
// The caller is responsible for providing a large enough buffer to store the
// vector data information.
// The buffer_size identifies the size of buffer passed in.
// Returns the number of vector data (short int) returned in the buffer for
// the uncompressed data.  Throws an exception if either the blockNum or
// pin or source pattern is invalid or buffer is not large enough for return
// data.
int DMD_PatternLV::GetSlotCalVectorData(int blockNum,
    UTL_SrcBlkType /*block_type*/,  // always parallel
    int /*pin*/,                    // data is the same for all pins 
    short int* buffer,
    int buffer_size,
    bool /*compressData*/,          // never compressed
    bool /*completeLoad*/,          // always load
    bool /*force_seek*/ )
{
    unsigned const NUM_VECTORS=8;
    for (int i=0; i<NUM_VECTORS; ++i) {
        if (i >= buffer_size) {
            std::ostringstream detail;
            detail << "buffer size = " << buffer_size
                << ", pattern length = " << NUM_VECTORS ;
            COSMOS_THROW(Cosmos::OutOfBounds,
                "DMD_PatternLV::GetSlotCalVectorData: buffer overrun: ",
                detail.str());
        }
        // Define a toggle pattern, with drive high on the first vector.
        buffer[i] = ((i%2) == 0) ? 1 : 0;
    }
    return NUM_VECTORS;
}

//-------------------------------------------------------------------------------------------------------
// Called from Slot-to-slot cal, to load the DPIN96 slot cal pattern.
//-------------------------------------------------------------------------------------------------------
// Args:
//   patPinML -- DPIN96 pins to load
//   hwType will be e.g.  DIGITAL_PHX_DRIVER::hwTypeDD1096_32
bool DMD_PatternLV::LoadSlotCalSlice(UTL::PinML patPinML, int hwType)
{
    char errMsg[1024];
    bool status = true;
    bool complete_load=true;  // always complete load for slot cal

    // Always force pattern reload for the Slot cal pattern.  It's short.
    {

    int digType = UTLPatternSupport::GetDigitalTypeId("D96");

    int dataRatio = 1;  // always 1 for the Slot cal pattern.

    if (staticDebug || staticPrintAddrOnly) {
        std::cout << "Loading slot cal pattern " << std::endl;
    }
    // Load pattern unconditionally, do not check for GWID sync status.

    UTL_DMDHelpers *dmdHelper = UTL_DMDHelpers::Instance();
    CSCRM_ResMap   *pResMap = CSCRM_ResMap::getInterface();

    bool valid_instruments = false;
    csc::UINT32 num_instruments = pResMap->getJobInstrumentTypeCount();
    if (num_instruments > 0) {
        std::set<csc::teInstrumentType> instr_types;
        pResMap->getJobInstrumentTypes(instr_types);
        std::set<csc::teInstrumentType>::iterator instr_iter = instr_types.find(csc::keInstrumentType_DPin96);
        if (instr_iter != instr_types.end())
            valid_instruments = true;
    }
    if (valid_instruments == false)  {
        COSMOS_THROW(Cosmos::OutOfBounds, "DMD_PatternLV::LoadSlotCalSlice: No valid instruments found!", "");

        return true; // nothing to load
    }

    std::vector<int> validPins;      // sig index yields pgid for patternPins - built during filtering
    std::vector<int> sigIdLookup;    // index by pgid yields sigId
    int largestPgid = 0;

    bool bHasScan = SetupPinsForSlotCal(patPinML, hwType, digType, validPins, sigIdLookup, largestPgid);

    if (validPins.size() == 0) {
        //Exit quietly if nothing to do.
        std::cout <<  "All pins filtered out.  Unable to load slot cal pattern. " << std::endl;
        return 1;
    } 


    int numBlocks = 1;  // PatLV.GetNumBlocks();
    csc::UINT32 crc16, crc32;
    csc::UINT32* svsBuf = NULL;
    csc::UINT32* svbBuf = NULL;

    // There are no scan pins for slot cal.

    // For slot cal, signalCount == 32.  We run the same pattern on the first
    // 32 pins, and calibrate one board at a time.  Pins 32-95 do not drive
    // the common node, so the pattern data for those pins are don't-care.
    unsigned int const signalCount = 32;  //validPins.size();
    int blockVectorCount = 8192; //default size but can change later
    int currentBlock = 0;
    int currentVector = 0; //vector index inside the translated block
    int sigIdx;
    int iSignalCount;

    unsigned int* dataPtr = NULL;
    int dataSize = 0;
    const int bitsPerPin = 3;

    int16* blockVectorData[signalCount];
    for (sigIdx = 0; sigIdx < signalCount; sigIdx++) {
        blockVectorData[sigIdx] = NULL;
    }

    CSCRM_InstrumentTypeInfo* instrTypeInfo = pResMap->getInstrumentTypeByType(csc::keInstrumentType_DPin96);

    int const largestPinDefined = 31;   // always last pin per board for slot cal

    // I don't think we need either data lookup or GWID table for the slot cal
    // pattern.

    unsigned int const sigWords = 1;  // 32 pins = 1 word(s) always for slot cal.
    unsigned int pvbSize = CSCDPIN96PVB::getSize(sigWords, bitsPerPin); //in 32 bit words
    //Athough the description says the following functions return sizes in 32bit word, they actually return bytes.
    //Need to compensate that
    unsigned int pvbHeaderSize = CSCDPIN96PVB::getHeaderSize() / sizeof(csc::UINT32);
    unsigned int pvbFooterSize = CSCDPIN96PVB::getFooterSize() / sizeof(csc::UINT32);
    csc::UINT32  pvsHeaderSize =2;
    csc::UINT32  pvsFooterSize =2;
    CSCDPIN96PVS::getSize(pvsHeaderSize, pvsFooterSize);
    csc::UINT32  crcBufSize = pvsHeaderSize*sizeof(csc::UINT32) - sizeof(csc::UINT32);

    //DMD_PatternAllocator *PA = DMD_PatternAllocator::Instance();
    csc::UINT32 startAddr = 0;

    csc::UINT32* priorPvsBuf = NULL;
    CSCInstrumentType::ThreadTable threadedLoader;
    CSCInstrumentManager::getIMInstance()->getInstrumentTypePtr(csc::keInstrumentType_DPin96)->initUODVecLoader(threadedLoader);

    int scanElem = 0;
    for (currentBlock = 0; currentBlock< numBlocks; ++currentBlock) {
        //gettimeofday(&block_start,0);


        bool load_block = true;  // always load for slot cal

        // Get Instrument Specific Data which was written using AllocateTSBlockData() by translator.
        int size = sizeof(unsigned int);

        // slot cal uses a fixed 16 vector pattern, with 8 "pad" vectors after the JUMP
        blockVectorCount = 16;

        int numVectorData = 0;
        if (load_block) {
            //Read the vertical stripes of vector data.
            for (sigIdx = 0; sigIdx < signalCount; sigIdx++) {
                // read all the data and filter it later on if we want to skip any
                // vector block size = 1024*8, I believe.
                int bufferSize = 8192 * dataRatio;  //utlPat.GetVectorBlockSize() * dataRatio;
                int16* data_buffer = new int16[bufferSize];
                int pgid = validPins[sigIdx];
                numVectorData = GetSlotCalVectorData(currentBlock, UTL_NormalBlk, pgid, data_buffer, bufferSize, false, complete_load);
                if (numVectorData == -1) {
                   sprintf(errMsg, "Internal error in DMD_PatternLV::LoadSlotCalSlice(): Problems encountered "
                   "in \"GetSlotCalVectorData\" where there may be an invalid block number, invalid pin, "
                   "or the buffer may be too small.");
                   UTL_ReportError(UTL_ERR_GENERIC_WARNING, errMsg);
                   return false;
                }
                blockVectorData[sigIdx] = data_buffer;
            }

            // TODO:  who loads the signal map?


            unsigned int pvsSize =  pvbSize * blockVectorCount + pvsHeaderSize + pvsHeaderSize;
            unsigned int* buf = new unsigned int[pvsSize]; // allocate and initialize pvs memory
            memset(buf,0,pvsSize * sizeof(unsigned int));
            csc::UINT32 *pvsBuf = (csc::UINT32*)buf;

            CSCDPIN96PVS::setHeaderStart(pvsBuf, CSCDPIN96PVS::htStart);
            CSCDPIN96PVS::setFormat(pvsBuf, CSCDPIN96PVS::hfFormat1);
            CSCDPIN96PVS::setSignalCount(pvsBuf, largestPinDefined/*signalCount -1*/); //it is 0 based
            CSCDPIN96PVS::setHeaderSigature(pvsBuf, CSCDPIN96PVS::SIGNATURE);
            CSCDPIN96PVS::setPVBCount(pvsBuf, blockVectorCount-1);//0 based
            CRCCalc::initCRC(crc32);
            CRCCalc::calcCRC32_pciex(crc32, (unsigned char*)pvsBuf, crcBufSize);
            csc::UINT32* pvbBuf = pvsBuf+2/*pvsHeaderSize*/;

            int offset, num_vectors, largest_offset;
            // Always start at 0 for slot cal; there is only 1 block.
            const int blockStartOffset = 0;
            UTLTestProgSupport::IncrPatternLoadedSize(num_vectors);

            //cout << "Block "  <<  currentBlock << " contains " << blockVectorCount << "vectors" << std::endl;
            for (currentVector = 0; currentVector < blockVectorCount ; ++currentVector) {

                // The slot cal pattern is smaller than 1 block, so the global
                // vector number is simply == to the current vector number.
                int global_srcVector = currentVector;  // global value relative to start of pattern
                int srcVector = global_srcVector - blockStartOffset;   // turn it into a local value within the block

                if (staticDebug || staticPrintAddrOnly) {
                    printf ("Inside LoadSlotCalSlice() - startAddr = %d, currentVector = %d, global_srcVector = %d, blockStartOffset = %d, srcVector = %d\n",
                                    startAddr, currentVector, global_srcVector, blockStartOffset, srcVector);
                }

                CSCDPIN96PVB::setHeaderStart(pvbBuf, CSCDPIN96PVB::htStart);
                CSCDPIN96PVB::setFormat(pvbBuf, CSCDPIN96PVB::hfFormat1); //always  has this value
                CSCDPIN96PVB::setSigWords(pvbBuf, sigWords -1 );//0 based
                CSCDPIN96PVB::setICS(pvbBuf, 0);//set to 1 if in matchloop

                // There are no 'idle' vectors in the slot cal pattern.

                // There is one format set needed for slot cal (NRZ), and
                // one tset (M1 == drive at T=0.0).  I don't think any
                // lookups are necessary.  However, I don't know what loads
                // the tset and fset memories.
                csc::UINT32 const fset = 0;
                csc::UINT32 const tset = 0;
                CSCDPIN96PVB::setFSet(pvbBuf, fset);
                CSCDPIN96PVB::setTSet(pvbBuf, tset);

                // No data capture in slot cal.
                int DCStartFlag = 0;
                int DCEndFlag = 0;
                //int ignoreFlag = instrData[currentVector].GetIgnoreFail();

                CSCDPIN96PVB::setCycleTypeErr(pvbBuf,DCStartFlag);
                CSCDPIN96PVB::setCycleTypeData(pvbBuf,DCEndFlag);
                //CSCDPIN96PVB::setIgnoreFail(pvbBuf,ignoreFlag);

                CSCDPIN96PVB::setXref(pvbBuf, 0, false);
                //CSCDPIN96PVB::setCycleTypeData(pvbBuf,0);
                CSCDPIN96PVB::setFCStart(pvbBuf, 0);
                CSCDPIN96PVB::setFCEnd(pvbBuf, 0);
                csc::UINT32 operand = 0;
                CSCDPIN96PVB::OpCode opCode;
                //CSCDPIN96PVB::OpCode lastOpCode;
                CSCDPIN96PVB::CondOpCode condOpCode;


                if (currentVector == (6)) {
                    // To comply with VMC firmware restrictions, put the Jump
                    // opcode one vector ahead of where the jump will actually
                    // occur.  For example, for an 8-vector pattern, put the
										// Jump opcode on the 7th vector (addr offset 6), and the
										// jump will occur on the 8th vector during pattern
										// execution.
                    //opCode = CSCDPIN96PVB::Jump;
                    opCode = CSCDPIN96PVB::LoopEnd1;
                    operand = 0xFFFF;  // jump to location 0
                }
								else if (currentVector == (0)) {
                    opCode = CSCDPIN96PVB::LoopStart1;
                    operand = 0xFFFFFF;
								}
                else {
                    opCode = CSCDPIN96PVB::Inc;
                    // operand is don't-care
                }
                condOpCode = CSCDPIN96PVB::UnCond;
                //lastOpCode = opCode;

                // I suspect that slot cal needs no flags.
                // unsigned int instr_flags =  instrData[currentVector].GetFlags();

                CSCDPIN96PVB::setOpCode(pvbBuf,opCode);
                CSCDPIN96PVB::setCondOpCode(pvbBuf,condOpCode);
                CSCDPIN96PVB::setRepeatCount(pvbBuf, operand);
                for (int sigIdx = 0 ; sigIdx < signalCount; ++sigIdx) {
                    int pgid = validPins[sigIdx];
                    unsigned int data;
                    data = blockVectorData[sigIdx][srcVector];
                    int dmd_data = data;  // no DataLU for slot cal

                    if (staticDebug || staticPrintAddrOnly) {
                        printf ("  Inside LoadSlotCalSlice() - Vector Addr: %d , Pgid: %d, dmd_data = %d \n",
                                     srcVector, pgid, dmd_data);
                    }

                    // TODO:  Understand why modulo 128 is necessary.
                    unsigned int sigId = (sigIdLookup[sigIdx] % 128);
                    //  Add 3 to skip over PVB header and instruction words.
                    csc::UINT32* pos = pvbBuf +  (3 + (sigId / 32));
                    csc::UINT32 i, mask = (1 << (sigId % 32));
                    for (i = 0; i < bitsPerPin; ++i) {
                        if (dmd_data & 0x1) {
                            *pos |= mask;
                        }
                        else {
                            *pos &= (~mask);
                        }
                        dmd_data >>= 1;
                        pos += sigWords;
                    }
                }
                CRCCalc::initCRC(crc16);
                CRCCalc::calcCRC16_pciex(crc16, (unsigned char*)pvbBuf, pvbSize*sizeof(csc::UINT32) - sizeof(csc::UINT32));
                CRCCalc::finilizeCRC16(crc16);
                csc::UINT32* pvbFooter = pvbBuf + pvbSize - pvbFooterSize;
                CSCDPIN96PVB::setCRC16(pvbFooter, crc16);
                CSCDPIN96PVB::setHeaderEnd(pvbFooter, CSCDPIN96PVB::htEnd);
                CRCCalc::calcCRC32_pciex(crc32, (unsigned char*)pvbBuf, pvbSize*sizeof(csc::UINT32));
                pvbBuf+=pvbSize;
            } //loop over vectors

            //make sure the pointer points to PVS Footer at this time.
            csc::UINT32* pvsFooter = pvsBuf + pvsSize - pvsFooterSize;
            CSCDPIN96PVS::setHeaderEnd(pvsFooter,CSCDPIN96PVS::htEnd);
            CSCDPIN96PVS::setReserved(pvsFooter, 0);

            CRCCalc::calcCRC32_pciex(crc32, (unsigned char*)pvsFooter, pvsFooterSize*sizeof(csc::UINT32) - sizeof(csc::UINT32));
            CRCCalc::finilizeCRC32(crc32);
            CSCDPIN96PVS::setCRC32(pvsFooter, crc32);
            if (staticDebug || staticPrintAddrOnly) {
                std::cout << "PVS contents = " << std::hex << std::endl;
                for (int i=0; i<pvsSize; ++i) {
                    std::cout << "0x" << pvsBuf[i] << std::endl;
                }
                std::cout << std::dec << std::endl;
            }

            ///--------------------------------------Load to HW
            if (staticDebug || staticPrintAddrOnly)
                std::cout << "Loading pattern pid = " << 0 << " block(" << currentBlock << ") at memory location " << startAddr << std::endl;
            for(CSCInstrumentType::ThreadTable::const_iterator itr(threadedLoader.begin()), etr(threadedLoader.end()); itr != etr; ++itr)
                (*itr)->loadUODVectors((csc::UINT32*)pvsBuf, startAddr, (csc::UINT32)pvsSize);
            if (priorPvsBuf) delete[] priorPvsBuf;
            priorPvsBuf = pvsBuf;

            startAddr += blockVectorCount;

            // Delete the stripes of data buffer that were allocated.
            for (sigIdx = 0; sigIdx < signalCount; sigIdx++) {
                if (blockVectorData[sigIdx] != NULL) {
                    int16* pinData = blockVectorData[sigIdx];
                    delete [] pinData;
                    blockVectorData[sigIdx] = NULL;
                }
            }

        } // block is dirty and needs to be loaded.
        else {
            // block is not dirty or DataPtr == NULL because of a problem
            if (complete_load) {
                // error invalid load, DataPtr is NULL
                status = false;
            }
            else {
                // partial load, block was not dirty.
                startAddr += blockVectorCount;
            }
                
        }
    }//loop over blocks

    // There are no scan pins for slot cal.

    for(CSCInstrumentType::ThreadTable::const_iterator itr(threadedLoader.begin()), etr(threadedLoader.end()); itr != etr; ++itr)
        (*itr)->waitForDone(10); // Wait for threading loaders to finish with buffers before deleting them.
    if (priorPvsBuf) delete[] priorPvsBuf;
    if (svsBuf)      delete[] svsBuf;

    //TODO: Loader flags need to end up down in driver area eventually
    //DebugDump(stdout, 1);
    if (staticPrintAddrOnly) {
        std::cout << "    Pattern load complete for " << "Slot_Cal_Pat" << std::endl;
    }
    }

    return status;
}  // DMD_PatternLV::LoadSlotCalSlice

void DMD_PatternLV::DumpSVS(csc::UINT32* svsBuf, int svsBufSize, int chainCount)
{
    if (m_scanDebugPrint)
    {
        csc::UINT32 headerSize, footerSize, data, svbCount, svbSize;
        CSCDPIN96SVS::getSize(headerSize,footerSize, chainCount);
        svbCount = svsBuf[1]+1;
        std::cout <<  "--------------------------------------" << std::endl;
        std::cout << " SVB chain count : " <<  chainCount  <<  std::endl;
        std::cout << " ------------------HEADER--------------" << std::endl;

        for (int i = 0; i < headerSize; ++i)
        {
            printUInt32(*svsBuf);
            svsBuf++;
        }
        svbSize  = CSCDPIN96SVB::getSize(chainCount);
        std::cout << "SVB size : " << svbSize << std::endl;
        for (int svb = 0 ; svb < svbCount; ++svb)
        {
            std::cout << " ------------------SVB " << svb << " -----------" << std::endl;
            for (int i = 0 ; i < svbSize ; ++i )
            {
                printUInt32(*svsBuf);
                svsBuf++;
            }
        }
        std::cout << " ------------------FOOTER--------------" << std::endl;
        for (int i = 0; i < footerSize; ++i)
        {
            printUInt32(*svsBuf);
            svsBuf++;
        }
    }

}



void DMD_PatternLV::FillScanBlockData(int currentBlock,
				    int numBlocks,
				    int numScanElements,
				    int& scanElem,
				    csc::UINT32 *& svbBuf,
				    csc::UINT32 svbSize,
				    int scanPinCount,
                                    std::vector<int> &scanPinIndexToPatternPinIndex,
				    std::vector<int> &scanPinIndexToPgid,
				    std::vector < std::vector <int> >& scanDataLU,
				    DMD_ScanSetup* scanSetup,
				    UTLSrcPatVarSupport& utlSrcPat,
				    short int **blockVectorData,
				    std::vector<DMD_PatScanChainData>& scanChainData)

{
    std::map<int, int>& scanChainMap = scanSetup->GetScanChainMap();
    csc::UINT32 chainCount = scanChainMap.size();

    std::vector<UTLScanLoadSupportData> scanLoadData  = utlSrcPat.GetScanBlockData(currentBlock);
    std::vector<UTLScanLoadSupportData>::const_iterator itShifts;
    int svbOffset = 0; //points to the position in the pvb, where previos shift ended. range 0..71
    int svbVectorCount = CSCDPIN96SVB::getVectorSize(); //total  vector count in the SVB, 72

    std::vector<DMD_PatScanChainData>::iterator scanChainData_it;

    // fill in the blockVectorData for each scan chain for this block
    for (scanChainData_it = scanChainData.begin(); scanChainData_it != scanChainData.end(); scanChainData_it++)  {
        if (scanChainData_it->NumPins == 1)   {
	    if (scanChainData_it->ScanPinLoc1 >= 0) {
		// this chain uses all three bits for on scan pin
		scanChainData_it->blockVectorData1 = blockVectorData[scanChainData_it->ScanPinLoc1];
	    }
	}
	else {
	    // the pattern is sharing the 3 bits betweens input and output pins, Get the data for
	    // int input and output pins.
	    if (scanChainData_it->ScanPinLoc1 >= 0)  {
		scanChainData_it->blockVectorData1 = blockVectorData[scanChainData_it->ScanPinLoc1];
	    }
	    
	    if (scanChainData_it->ScanPinLoc2 >= 0)  {
		scanChainData_it->blockVectorData2 = blockVectorData[scanChainData_it->ScanPinLoc2];
	    }
	}
    }


    for (int scan_index = 0; scan_index < numScanElements; scan_index++) {

	// loop through the scan chains that need to be loaded. Some of these chains may be using input/output
	// pairs, and some may be individual pins. The pgid will either contain one or two pins depending on
	// whether the input/output pins are sharing the 3 bits or not
	for (scanChainData_it = scanChainData.begin(); scanChainData_it != scanChainData.end(); scanChainData_it++) {

	    unsigned int dmd_data = 0;
	    if (scanChainData_it->NumPins == 1)  {
		// this chain uses all three bits for on scan pin
		
		if (scanChainData_it->ScanPinLoc1 >= 0) {
		    int16 lcellid = scanChainData_it->blockVectorData1[scan_index] ;
		    dmd_data = scanDataLU[scanChainData_it->ScanPinLoc1][lcellid];
		}
	    }
	    else   {
		unsigned int dmd_data1 = 0;
		unsigned int dmd_data2 = 0;
		
		if (scanChainData_it->ScanPinLoc1 >= 0)    {
		    int16 lcellid = scanChainData_it->blockVectorData1[scan_index] ;
		    dmd_data1 = scanDataLU[scanChainData_it->ScanPinLoc1][lcellid];
		}
		
		if (scanChainData_it->ScanPinLoc2 >= 0)   {
		    int16 lcellid = scanChainData_it->blockVectorData2[scan_index] ;
		    dmd_data2 = scanDataLU[scanChainData_it->ScanPinLoc2][lcellid];
		}
		
		dmd_data = (dmd_data1 | dmd_data2);
	    }
	    
	    
	    
	    CSCDPIN96SVB::setScanData(svbBuf, scanChainData_it->ChainId, scanElem, dmd_data); //vector is 0..71
	    if (scanElem % 9 == 0) {
		if (scanElem == 0) {
		    if (scanChainData_it->ChainId == 0)  {
			CSCDPIN96SVB::setTag(svbBuf, scanElem / 9, scanChainData_it->ChainId, CSCDPIN96SVB::htgFirst);
		    }
		    else   {
			if (scanChainData_it->ChainId  == chainCount - 1) {
			    CSCDPIN96SVB::setTag(svbBuf, scanElem / 9, scanChainData_it->ChainId, CSCDPIN96SVB::htgLast);
			}
			else {
			    CSCDPIN96SVB::setTag(svbBuf, scanElem / 9, scanChainData_it->ChainId, CSCDPIN96SVB::htgNext);
			}
		    }
		}
		else   {
		    CSCDPIN96SVB::setTag(svbBuf, scanElem / 9, scanChainData_it->ChainId, CSCDPIN96SVB::htgMcd);
		}
	    }

	}
	
	scanElem++;
	if  (scanElem  == svbVectorCount)   {
	    FinalizeSVB(svbBuf, svbSize, chainCount);
	    svbBuf+=svbSize;
	    scanElem = 0;
	}
	

    } //loop over shifts in current block
    
    if (currentBlock == numBlocks -1 && scanElem >0 ) //there is an incomplete SVB
    {
        FinalizeSVB(svbBuf, svbSize, chainCount);
        svbBuf+=svbSize;
    }
}


void DMD_PatternLV::FinalizeSVB(csc::UINT32* svbBuf,int svbSize, int chainCount)
{
    CSCDPIN96SVB::setHeaderStart(svbBuf,CSCDPIN96SVB::htStart);
    CSCDPIN96SVB::setFormat(svbBuf,CSCDPIN96SVB::hfFormat1);
    CSCDPIN96SVB::setChainCount(svbBuf,chainCount - 1);
    CSCDPIN96SVB::setHeaderReserved(svbBuf,0);
    CSCDPIN96SVB::setHeaderEnd(svbBuf,chainCount, CSCDPIN96SVB::htEnd);
    csc::UINT32 crc16;
    CRCCalc::initCRC(crc16);
    CRCCalc::calcCRC16_pciex(crc16, (unsigned char*)svbBuf, svbSize*sizeof(csc::UINT32) - sizeof(csc::UINT32));
    CRCCalc::finilizeCRC16(crc16);
    CSCDPIN96SVB::setCRC16(svbBuf, chainCount, crc16);
}


DMD_PatternLV* DMD_PatternLV::
 GetPatternLV(std::string patName, UTLDigitalSlice digSlice)
{
    DMD_PatternLV* dmdPatLV = NULL;
    UTL::Pattern pat(patName.c_str());    
    int patid = pat.GetIdentifier(); 
    UTLPatternSupport utlpat(patid);
    if (utlpat.Valid()) {
	unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("D96"); 
	UTLPatternType patType(D96_PAT, digital_typeid, digSlice.GetDataRatio()); 
	UTLInstrPatVarSupport utlpatlv = utlpat.GetTranslatedPatternVar(digSlice, patType); 
	if (utlpatlv.Valid()) {
	    DMD_PatternLVManager *dmdPatLVMgr = DMD_PatternLVManager::Instance(); 
	    dmdPatLV = dmdPatLVMgr->GetPatternLV(utlpatlv); 
	}
    }
    return dmdPatLV;
}



#endif // !defined(STAND_ALONE)

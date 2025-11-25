// Tester.cpp: implementation of the CSCBuTester class.
//
//////////////////////////////////////////////////////////////////////


#include "wx/string.h"
#include "Tester.h"
#include "InstDps16.h"
#include "InstVIS16.h"
#include "InstDIBU.h"

#include <iostream>

#include <wx/log.h>
#include <wx/string.h>


#if defined(DEVICE_DRIVER)

#include <string>
#include <sstream>
#include <stdlib.h>
#include <iomanip>
#include <fstream>
#include "CSCFirmwareRevision.h"

//////////////////////////////////////////

#include <fstream> // For printf, scanf definitions, many files are dependent on

   //#include "CInstrumentManager.h"

#ifdef DIAMOND_LINUX
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <errno.h>
#endif

   //<unitTestName>UT_DPIN96CardImp</unitTestName>
   //<unitTestFiles>
   //DPIN96CardImp.cpp
   //</unitTestFiles>

   //using namespace std;
   //using namespace csc;
csc::teOnlineMode THConfigMode();

   /////////////////////////

using namespace csc;
using namespace std;

#elif defined(PCI_API_DRIVER)

#include <PciApi.h>

#endif //DEVICE_DRIVER

#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"

#include "instrument_generic/generic/Instrument.h"

const int
    CSCBuTester::m_iSysFuncs = 1;

CSCBuTester::SSysFunc CSCBuTester::m_arrSysFuncs[m_iSysFuncs] = {
    {
    1, "usleep", (FuncVoidType) (&CSCBuTester::usleep)}
};


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCBuTester::CSCBuTester(CSCBringupFrame * pMainFrame):
m_pMainFrame(pMainFrame), m_bBroadcast(false)
#if defined(DEVICE_DRIVER)
#ifdef STATUS_MAILBOX
    , m_pSmb(NULL), m_arrBoardStatusServer(NULL)
#endif //STATUS_MAILBOX
#endif
{
    memset(m_Instruments, 0, MAX_INSTRUMENT * sizeof(CSCInstrument *));
    CSCBuCommon::SetTesterMode();
}

CSCBuTester::~CSCBuTester()
{
#if defined(DEVICE_DRIVER)
#ifdef STATUS_MAILBOX

    CSCTHConfigMap *pTHConfig = CSCTHConfigMap::getInstance();
    unsigned int uiConfigMapSize = pTHConfig->get_m_configMapSize();

    if (m_arrBoardStatusServer) {
        for (unsigned int i = 0; i < uiConfigMapSize; i++)
            delete m_arrBoardStatusServer[i];

        delete[]m_arrBoardStatusServer;
    }

    CSCStatusMailboxMonitor::deleteInstance();
#endif //STATUS_MAILBOX

#endif //DEVICE_DRIVER

    int iInstCount = CSCInstrument::InstrumentCount();

    for (int iInst = 0; iInst < iInstCount; iInst++) {
        delete m_Instruments[iInst];
    }
}

CSCInstrument *
CSCBuTester::GetSelectedInstrument()
{
    int iBoardInd = m_pMainFrame->SelectedInstInd();

#ifdef PCI_API_DRIVER
    static int iPrevInstInd = -1;

    if (iPrevInstInd != iBoardInd) {
        if (updateConfig(m_InstInfoList[iBoardInd])) {
            cout << "updateConfig() FAILED!" << endl;
            exit(0);
        }
        iPrevInstInd = iBoardInd;
    }
#endif //PCI_API_DRIVER

    return m_Instruments[iBoardInd];
};

CSCInstrument *
CSCBuTester::GetInstrument(int iInstIndex)
{
    return m_Instruments[iInstIndex];
}


bool
CSCBuTester::ReadInst(unsigned int &uiRdData, CSCInstrument * pInst,
                      unsigned int uiAddr, unsigned int &uiPrevData)
{
    bool bRet = true;

    if (m_bBroadcast) {
        for (int iInst = 0; iInst < CSCInstrument::InstrumentCount(); iInst++) {
            if (m_Instruments[iInst] == pInst) {
                bRet = pInst->ReadL(uiAddr, uiRdData, uiPrevData);
            } else {
                unsigned int uiData = 0;
                unsigned int uiPrev;

                m_Instruments[iInst]->ReadL(uiAddr, uiData, uiPrev);
            }
        }
    } else {
        bRet = pInst->ReadL(uiAddr, uiRdData, uiPrevData);
    }
    return bRet;
}

#ifndef EMULATOR
void
CSCBuTester::BurstRdDp96Reg(unsigned int *&puiBurstRd, CSCInstDpin96 * pInst,
                            int iSectInd, int iRegInd, unsigned int uiOffset,
                            unsigned int uiSize)
{
    if (m_bBroadcast) {
        unsigned int uiAddr = pInst->RegAddress(iRegInd) + uiOffset;

        for (int iInst = 0; iInst < CSCInstrument::InstrumentCount(); iInst++) {
            csc::UINT32 *puiBurstOther = new csc::UINT32[uiSize];

            if (m_Instruments[iInst] == pInst) {
                pInst->BurstReadReg(puiBurstRd, iSectInd, iRegInd, uiOffset,
                                    uiSize);
            } else {
                if (m_Instruments[iInst]->IsKindOf(CLASSINFO(CSCInstDpin96))) {
                    ((CSCInstDpin96 *) m_Instruments[iInst])->
                        BurstReadReg(puiBurstOther, iSectInd, iRegInd,
                                     uiOffset, uiSize);
                } else {
                    unsigned int uiData = 0;
                    unsigned int uiPrev;

                    m_Instruments[iInst]->ReadL(uiAddr, uiData, uiPrev);
                }
            }
            delete[]puiBurstOther;
        }
    } else {
        pInst->BurstReadReg(puiBurstRd, iSectInd, iRegInd, uiOffset, uiSize);
    }
}
#endif //EMULATOR

void
CSCBuTester::RdDp96Reg(unsigned int &uiRdData, CSCInstDpin96 * pInst,
                       int iSectInd, int iRegInd, unsigned int uiOffset,
                       unsigned int &uiPrevData, unsigned char ucVpin)
{
    if (m_bBroadcast) {
        unsigned int uiAddr = pInst->RegAddress(iRegInd) + uiOffset;

        for (int iInst = 0; iInst < CSCInstrument::InstrumentCount(); iInst++) {
            if (m_Instruments[iInst] == pInst) {
                pInst->ReadReg(uiRdData, iSectInd, iRegInd, uiOffset,
                               uiPrevData, ucVpin);
            } else {
                unsigned int uiData = 0;
                unsigned int uiPrev;

                if (m_Instruments[iInst]->IsKindOf(CLASSINFO(CSCInstDpin96))) {
                    ((CSCInstDpin96 *) m_Instruments[iInst])->ReadReg(uiData,
                                                                      iSectInd,
                                                                      iRegInd,
                                                                      uiOffset,
                                                                      uiPrev,
                                                                      ucVpin);
                } else {
                    m_Instruments[iInst]->ReadL(uiAddr, uiData, uiPrev);
                }
            }
        }
    } else {
        pInst->ReadReg(uiRdData, iSectInd, iRegInd, uiOffset, uiPrevData,
                       ucVpin);
    }
}


bool
CSCBuTester::RdDp96Addr(unsigned int &uiRdData, CSCInstDpin96 * pInst,
                        int iSectInd, unsigned int uiAddr,
                        unsigned int &uiPrevData, unsigned char ucVpin)
{
    bool bRet = true;

    if (m_bBroadcast) {
        for (int iInst = 0; iInst < CSCInstrument::InstrumentCount(); iInst++) {
            if (m_Instruments[iInst] == pInst) {
                bRet =
                    pInst->ReadSectAddr(uiRdData, iSectInd, uiAddr,
                                        uiPrevData, ucVpin);
            } else {
                unsigned int uiData = 0;
                unsigned int uiPrev;

                if (m_Instruments[iInst]->IsKindOf(CLASSINFO(CSCInstDpin96))) {
                    ((CSCInstDpin96 *) m_Instruments[iInst])->
                        ReadSectAddr(uiData, iSectInd, uiAddr, uiPrev,
                                     ucVpin);
                } else {
                    m_Instruments[iInst]->ReadL(uiAddr, uiData, uiPrev);
                }
            }
        }
    } else {
        bRet =
            pInst->ReadSectAddr(uiRdData, iSectInd, uiAddr, uiPrevData,
                                ucVpin);
    }
    return bRet;
}

bool
CSCBuTester::WriteInst(CSCInstrument * pInst, unsigned int uiAddr,
                       unsigned int uiOffset, unsigned int uiData)
{
    if (m_bBroadcast) {
        for (int iInst = 0; iInst < CSCInstrument::InstrumentCount(); iInst++) {
            if (!m_Instruments[iInst]->CmdWriteL(uiAddr, uiOffset, uiData)) {
                return false;
            }
        }
        return true;
    } else {
        return pInst->CmdWriteL(uiAddr, uiOffset, uiData);
    }
}

bool
CSCBuTester::WrDp96Addr(unsigned int uiWrData, CSCInstDpin96 * pInst,
                        int iSectInd, unsigned int uiAddr, unsigned int mask,
                        unsigned char lsb, unsigned char bitfield,
                        unsigned char ucVpin)
{
    if (m_bBroadcast) {
        for (int iInst = 0; iInst < CSCInstrument::InstrumentCount(); iInst++) {
            if (m_Instruments[iInst]->IsKindOf(CLASSINFO(CSCInstDpin96))) {
                if (!((CSCInstDpin96 *) m_Instruments[iInst])->
                    WriteSectAddr(uiWrData, iSectInd, uiAddr, mask, lsb,
                                  bitfield, ucVpin))
                    return false;
            } else {
                if (!m_Instruments[iInst]->CmdWriteL(uiAddr, 0, uiWrData))
                    return false;
            }
        }
    } else {
        if (!pInst->
            WriteSectAddr(uiWrData, iSectInd, uiAddr, mask, lsb, bitfield,
                          ucVpin))
            return false;

    }

    return true;
}


unsigned int
CSCBuTester::WrDp96Reg(unsigned int uiWrData, CSCInstDpin96 * pInst,
                       int iSectInd, int iRegInd, unsigned int uiOffset,
                       unsigned char ucVpin)
{
    unsigned int uiRetData = 0;

    if (m_bBroadcast) {
        unsigned int uiAddr = pInst->RegAddress(iRegInd) + uiOffset;

        for (int iInst = 0; iInst < CSCInstrument::InstrumentCount(); iInst++) {
            if (m_Instruments[iInst] == pInst) {
                uiRetData =
                    ((CSCInstDpin96 *) m_Instruments[iInst])->
                    WriteReg(uiWrData, iSectInd, iRegInd, uiOffset, ucVpin);
            } else {
                if (m_Instruments[iInst]->IsKindOf(CLASSINFO(CSCInstDpin96))) {
                    ((CSCInstDpin96 *) m_Instruments[iInst])->
                        WriteReg(uiWrData, iSectInd, iRegInd, uiOffset,
                                 ucVpin);
                } else {
                    if (!m_Instruments[iInst]->
                        CmdWriteL(uiAddr, uiOffset, uiWrData))
                        return uiRetData;
                }
            }
        }
    } else {
        return pInst->WriteReg(uiWrData, iSectInd, iRegInd, uiOffset, ucVpin);
    }

    return uiRetData;
}


int
CSCBuTester::InitTester()
{
    DMD_TRY int iRet = 0;

#ifdef DEVICE_DRIVER

    int iInst = 0;
    int iVis16 = -1;

    CSCTHConfigMap *pTHConfig = CSCTHConfigMap::getInstance();
    unsigned int uiConfigMapSize = pTHConfig->get_m_configMapSize();

    csc::teOnlineMode theOnlineMode = THConfigMode();
    if (theOnlineMode == keOnline) {
        CSCBuCommon::m_eTesterMode = CSCBuCommon::TESTER_ONLINE_MODE;
    } else if (theOnlineMode == keSimulation) {
        CSCBuCommon::m_eTesterMode = CSCBuCommon::TESTER_SIMULATION_MODE;
    } else {
        CSCBuCommon::m_eTesterMode = CSCBuCommon::TESTER_OFFLINE_MODE;
    }

    // if no card presented
    if (!uiConfigMapSize)       // hardware not found
    {
        if (theOnlineMode != keOnline) {
            CSCTHConfigMap::SlotConfigMap slotConfigMap(0);
            strcpy(m_InstInfoList[0],
                   theOnlineMode ==
                   keSimulation ? "Simulation" : "Offline");
            m_Instruments[0] = new CSCInstDpin96(0, slotConfigMap, 0);
        }
    } else {
        int iDpin96 = 0;
		unsigned int prevModuleNum = CSC::DMD::UNUSED_LONG;

		CSCInstDIBU* pInstDIBU = NULL;

		int iAddBoards[5]={-1,-1,-1,-1,-1};

		string thmbVersion = CSCFirmwareRevision::getInstance()->getThmbVersion();
        //string thmbVersion = "THMB FPGA Rev:   1.  5.  2";

		if(!thmbVersion.empty()) {
			wxString strThmb("THMB");
			strcpy(m_InstInfoList[iInst], strThmb.c_str());
			iAddBoards[4] = iInst;
            iInst++;
		}

		LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
		unsigned int index = 0;
		CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(pTHConfig->getConfigTable());
		for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr, ++index) {
			CSCTHConfigMap::SlotConfigMap const &slotConfigMap(itr->second);
			csc::teInstrumentType instrument_type = slotConfigMap.get_m_instrumentType();
			int slotNum = slotConfigMap.get_m_slot();
			int moduleNum;
			translator.systemSlot2physicalCageSlot(slotNum, moduleNum);
			ostringstream strExistInst;

            // SPR 137877:  Do not attempt to read the BPM version for any
            // system other than a Diamond.  It will segv if no BPM is
            // present.
            std::string systemTypeName = LTXC::Core::TesterBusIf().getSystemConfiguratorName();
			if ((systemTypeName == "DMD") && (moduleNum != prevModuleNum)) {
				string bpmVer = CSCFirmwareRevision::getInstance()->getBpmVersion(moduleNum);
                //string bpmVer = "BPM FPGA Rev :   1.  9.  3 (Star)";
				if(!bpmVer.empty())
				{
					wxString strBpm;

					strBpm.Printf("BPM @ M%d", moduleNum);
                    strcpy(m_InstInfoList[iInst], strBpm.c_str());

					iAddBoards[moduleNum] = iInst;
					iInst++;
				}
				prevModuleNum = moduleNum;
			}

            if (instrument_type != csc::keInstrumentType_Unknown &&
                instrument_type != csc::keInstrumentType_Invalid &&
                instrument_type != csc::keInstrumentType_empty) {

                if(instrument_type != keInstrumentType_DPin96)
                {
                    strExistInst << getInstrumentTypeName(instrument_type) <<
                        " @ M" << moduleNum << ":S" << slotNum;
                    strcpy(m_InstInfoList[iInst], strExistInst.str().c_str());
                }

                switch (instrument_type) {
                 case csc::keInstrumentType_DPin96:
                 {
                     m_Instruments[iInst] = new CSCInstDpin96(index, slotConfigMap, iDpin96++);

                     strExistInst << m_Instruments[iInst]->InstrumentTypeName() <<
                         " @ M" << moduleNum << ":S" << slotNum;
                     strcpy(m_InstInfoList[iInst], strExistInst.str().c_str());
                 }
                     break;

                 case csc::keInstrumentType_DPS16:
                     m_Instruments[iInst] =
                         new CSCInstDps16(index, slotConfigMap);
                     break;
                 case csc::keInstrumentType_VIS16:
                     m_Instruments[iInst] =
                         new CSCInstVIS16(index, slotConfigMap, ++iVis16);
                     break;
                 case csc::keInstrumentType_DIBU:
				 {
					 m_Instruments[iInst] = new CSCInstDIBU(index, slotConfigMap);

					 if(!pInstDIBU)
						 pInstDIBU = (CSCInstDIBU*)m_Instruments[iInst];
				 }
                     break;
                 default:
                     m_Instruments[iInst] =
                         new CSCInstrument(index, slotConfigMap);
                     break;
                }
                iInst++;
            }
        }
		if(pInstDIBU)
		{
			for(int i=0; i < 5; i++) {
			   if(iAddBoards[i]!=-1)
			   {
				   m_Instruments[iAddBoards[i]] = new CSCInstOdd(pInstDIBU->GetSlotConfigMap(), i);
			   }
			}
		}
    }

    if(iVis16!=-1)
        CSCInstVIS16::CreateVIS16Type();

#ifdef STATUS_MAILBOX
    InitStatusMailBox();
#endif //STATUS_MAILBOX

#elif defined(PCI_API_DRIVER)

    iRet = initSystem(m_InstInfoList);

    if (!iRet) {
        for (; iInst < MAX_INSTRUMENT; iInst++) {
            if (!strcmp(m_InstInfoList[iInst], "endlist")) {
                strcpy(m_InstInfoList[iInst], "");
                break;
            } else {
                m_Instruments[iInst] = new CSCInstDpin96(iInst);
            }
        }
    }
#else //EMULATOR

#if 0
// strcpy(m_InstInfoList[0], "(E) : Dps16 @ M0:S3");
// m_Instruments[0] = new CSCInstDps16();

//	strcpy(m_InstInfoList[0], "(E) : VIS16 @ M0:S0");
//    m_Instruments[0] = new CSCInstVIS16(0, 0, 0);

//    strcpy(m_InstInfoList[0], "(E) : Dpin96 @ M0:S0");
//    m_Instruments[0] = new CSCInstDpin96(0, 0, 0, 0);

    strcpy(m_InstInfoList[0], "(E) : DIBU @ M0:S9");
    m_Instruments[0] = new CSCInstDIBU(0, 0, 9);

	strcpy(m_InstInfoList[1], "(E) : Dpin96 @ M0:S1");
	m_Instruments[1] = new CSCInstDpin96(1, 0, 0, 1);

#else
	strcpy(m_InstInfoList[0], "(E) : Dpin96 @ M0:S0");
	m_Instruments[0] = new CSCInstDpin96(0, 0, 0, 0);

    strcpy(m_InstInfoList[1], "(E) : Dpin96 @ M0:S1");
    m_Instruments[1] = new CSCInstDpin96(1, 1, 0, 1);
#endif

	strcpy(m_InstInfoList[2], "(E) : XXXXX @ M0:S2");
	m_Instruments[2] = new CSCInstrument(2, 0, 2);

	strcpy(m_InstInfoList[3], "(E) : Dps16 @ M0:S3");
    m_Instruments[3] = new CSCInstDps16(3, 0, 3);

	strcpy(m_InstInfoList[4], "(E) : VIS16 @ M0:S4");
    m_Instruments[4] = new CSCInstVIS16(4, 0, 4);

	strcpy(m_InstInfoList[6], "(E) : DIBU @ M0:S6");
	m_Instruments[6] = new CSCInstDIBU(6, 0, 6);





#endif //DEVICE_DRIVER


    return iRet;

DMD_CATCH}

#if defined(DEVICE_DRIVER)
csc::teOnlineMode THConfigMode()
{
    CSCTHConfigMap *pTHConfig = CSCTHConfigMap::getInstance();

    csc::teOnlineMode thOnLineMode = pTHConfig->get_THConfigMode();
    return thOnLineMode;
}

#endif // DEVICE_DRIVER


void
CSCBuTester::usleep(unsigned int usec)
{
    CSCBuCommon::usleep(usec);
}

int
CSCBuTester::FindSysFunc(const char *strFuncName)
{
    for (int i = 0; i < m_iSysFuncs; i++) {
        if (strcmp(strFuncName, m_arrSysFuncs[i].strFunc) == 0) {
            return i;
        }
    }
    return -1;
}

bool
CSCBuTester::FuncCall(int iFuncInd, UArgType * parrFuncArgs)
{
    bool bRet = true;

    int iFt = m_arrSysFuncs[iFuncInd].iFuncTypeInd;

    switch (iFt) {
     case 1:
         {
             int iArg0 = parrFuncArgs[0].tpInt;

             (this->*(FuncIntType) m_arrSysFuncs[iFuncInd].pFuncPtr) (iArg0);
         }
         break;
    }
    return bRet;
}

wxString
CSCBuTester::BoardModuleSlot(int iBoardInd)
{
    wxString str = BoardInfo(iBoardInd);
    int pos = str.Find("@");

    if (pos == -1)
        return "";

    wxString ms = str.Right(str.Length() - pos - 2);

    return ms;
}

int
CSCBuTester::InstrumentCount()
{
    return CSCInstrument::InstrumentCount();
}

int
CSCBuTester::InstDpin96Count()
{
    return CSCInstDpin96::InstDpin96Count();
}

int
CSCBuTester::InstDps16Count()
{
    return CSCInstDps16::InstDps16Count();
}

int
CSCBuTester::InstVIS16Count()
{
    return CSCInstVIS16::InstVIS16Count();
}

int
CSCBuTester::InstDIBUCount()
{
    return CSCInstDIBU::InstDIBUCount();
}



#if defined(DEVICE_DRIVER)

#ifdef STATUS_MAILBOX
void
CSCBuTester::InitStatusMailBox()
{
    // Create instance
    m_pSmb = CSCStatusMailboxMonitor::getInstance();

    if (!m_pSmb)
        return;

    m_pSmb->setPollPeriod(0.1);

    CSCTHConfigMap *pTHConfig = CSCTHConfigMap::getInstance();
    unsigned int uiBoards = pTHConfig->get_m_configMapSize();
    unsigned int index;

    m_arrBoardStatusServer = new(CSCBoardStatusServer *)[uiBoards];

    if (!uiBoards) {
        printf("No board is installed\n");
        return;
    }

    int iInst = 0;

    CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(pTHConfig->getConfigTable());
    for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr, ++index) {
        const CSCTHConfigMap::SlotConfigMap &slotConfigMap(itr->second);
        csc::teInstrumentType instrument_type = slotConfigMap.get_m_instrumentType();

        if (instrument_type == csc::keInstrumentType_Unknown ||
            instrument_type == csc::keInstrumentType_Invalid ||
            instrument_type == csc::keInstrumentType_empty) {
            m_arrBoardStatusServer[i] = NULL;
        } else {
            switch (instrument_type) {
             case csc::keInstrumentType_DPin96:
                 m_arrBoardStatusServer[index] = new CSCDpin96StatusServer(index, slotConfigMap.get_m_devicePtr(), m_pSmb);
                 break;
             default:
                 m_arrBoardStatusServer[index] = NULL;
                 break;
            }
            if (m_arrBoardStatusServer[index]) {
                m_Instruments[iInst]->setBoardStatusServer(m_arrBoardStatusServer[index]);
            }
            iInst++;
        }
    }

//    m_pSmb->attachCommonStatusCallback(CSCBuTester::StatusCallback);
}

/*
void CSCBuTester::ChangeMailboxStatus()
{
   static unsigned int uiChangeTime=0;

   if(!(uiChangeTime++ % 10))
      return;

   m_pStMlBox->
}
*/

void
CSCBuTester::ShowStatusFlag(wxString & strStatusFlag)
{
    ::wxMutexGuiEnter();
    wxGetApp().GetFrame()->getStatusMailboxTextCtrl()->
        AppendText(strStatusFlag);
    ::wxMutexGuiLeave();
}

/*void *
CSCBuTester::StatusCallback(unsigned int uiBoardIndex,
                            unsigned int uiStatus, unsigned int uiSuppData)
{
    wxString strStatusFlag;

    CSCTHConfigMap *pTHConfig = CSCTHConfigMap::getInstance();
    const CSCTHConfigMap::SlotConfigMap & slot( pTHConfig->getConfigMapEntry(uiBoardIndex));

    strStatusFlag.Printf("\tM%d S%d / %s :   0x%04X   0x%04X\n",
                         slot.get_m_module(), slot.get_m_slot(),
                         getInstrumentTypeName(slot.get_m_instrumentType()),
                         uiSuppData, uiStatus);

    ShowStatusFlag(strStatusFlag);

    return NULL;
}*/
#endif //STATUS_MAILBOX

#endif //DEVICE_DRIVER

CSCInstrument *
CSCBuTester::FindModuleSlotBoard(int iModule, int iSlot)
{
    for (int i = 0; i < InstrumentCount(); i++) {
        if (m_Instruments[i]->getModule() == iModule
            && m_Instruments[i]->getSlot() == iSlot)
            return m_Instruments[i];
    }

    return NULL;
}

CSCInstDpin96*
CSCBuTester::FirstDpin96Inst()
{
    for (int i = 0; i < InstrumentCount(); i++) {
        if (m_Instruments[i]->InstrumentType() == CSCBuCommon::IT_DPin96)
			return (CSCInstDpin96*)m_Instruments[i];
    }
    return NULL;
}


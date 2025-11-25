//*********************************************************************
//
//  Revision Information:
//
//  $Revision: 5 $
//  $Date:  2/6/05 9:20a $
//  $Author:    gschaps $
//
//*********************************************************************
//
//  $Workfile:   CSCCaptureManager.cpp $
//
//---------------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2003
//
//  Version:    1.0
//
//  Date:       03/16/04
//
//  Author:     Gary Schaps
//
//  Description: The implementation of class CSCCaptureManager 
//
//---------------------------------------------------------------------

/*
#include "CSCCP_CaptureManager.h"
#include <iostream>
#include <vector>
#include <deque>
#include "CInstrumentManager.h"
#include "CSCRM_ResMap.h"
#include "idTranslations.h"

using namespace std;
using namespace csc;

// #define SIMULATE_MODE

//##ModelId=406088BB028D
CSCCaptureManager* CSCCaptureManager::m_pCaptureManager = 0;

//##ModelId=41DDCAA20217
char CSCCaptureManager::m_CurrentState = '0';

//##ModelId=406088BC0251
CSCCaptureManager *CSCCaptureManager::getInstance()
{
    if (!m_pCaptureManager){
        m_pCaptureManager = new CSCCaptureManager();
    }
    return m_pCaptureManager;
}

csc::UINT CSCCaptureManager::calculateElapsedTime(csc::SignalID signal, VecMemAddr startAddr){
    CSCInstrumentType *pInstrumentType = 0;
    CSCDPIN96Type* pDPIN96Type;
    csc::UINT32 tsetAddr, fsetAddr, repeatCount, vData=0;
    csc_rt::UINT period_value;
    csc::UINT elapsedTime=0;
    int numOfTypes; 

    if (startAddr == 0){
        return 0;
    } 
    CSCInstrumentManager *instMgr = CSCInstrumentManager::getIMInstance();
    CSCInstrumentType **arrayOfInstType = 0;
    instMgr->getArrayOfInstTypePtr(arrayOfInstType, numOfTypes);
    pInstrumentType = arrayOfInstType[keInstrumentType_DPin96];
    //if (pDPIN96Type == (dynamic_cast<CSCDPIN96Type *>(pInstrumentType))){
    pDPIN96Type = (dynamic_cast<CSCDPIN96Type *>(pInstrumentType));
    if ( pDPIN96Type) {  
        if ((m_pRT = pDPIN96Type->getRT(signal)) == 0){
            CSCErrorInvalidParam e("CSCCaptureManager::collectHardwareData() - Error obtaining device driver.");
            e.setFormattedMessage(e.getFormat(), " obtaining device driver.");
            THROW_FORMAT(e);
        }
    }else{
        CSCErrorInvalidParam e("CSCCaptureManager::collectHardwareData() - Error obtaining device driver.");
        e.setFormattedMessage(e.getFormat(), " obtaining device driver.");
        THROW_FORMAT(e);
    }
    for (unsigned int i=0; i<startAddr; ++i){
        pDPIN96Type->getVectorData(i, signal, 0, tsetAddr, fsetAddr, vData, repeatCount); 
        m_pRT->tg_get_period(ALL_OMNI, static_cast<csc_rt::UINT>(tsetAddr), &period_value);
        if (repeatCount == 0){
            elapsedTime += period_value;
        }else{
            elapsedTime += period_value * repeatCount;
        }
    }
    return elapsedTime;
}


//##ModelId=406088BC0071
void CSCCaptureManager::analyzeHardwareData(csc::SignalID signal, const string& signalName,
    csc::VecMemAddr startAddr)  
{
    int i, sz = m_VMemAddrs.size();
    std::vector<CSCCaptureData* > hwdata;
    CaptureDataMap::iterator pos;
    csc::UINT elapsedTime ;
    csc_rt::UINT t1=0, t2=0, t3=0, t4=0;
    csc_rt::UINT f1, f2, f3, f4;
    csc::UINT vData;
    CSCCaptureData *cData;
    const string& sName = signalName;

    pos = m_CaptureData.find(signal);
    if (pos != m_CaptureData.end()){
        hwdata = pos->second;
    }else{
        CSCErrorInvalidParam e("CSCCaptureManager::analyzeHardwareData() - Error accessing hardware data.");
        e.setFormattedMessage(e.getFormat(), " accessing hardware data.");
        THROW_FORMAT(e);
    }

    //
    // send this signal name to the CaptureWriter for mapping to VCD
    //
    if (m_pCaptureWriter->addSignalName(signalName) == false){
        CSCErrorInvalidParam e("CSCCaptureManager::analyzeHardwareData() - Error storing signal name.");
        e.setFormattedMessage(e.getFormat(), " storing signal name.");
        THROW_FORMAT(e);
    }

    elapsedTime = calculateElapsedTime(signal, startAddr);

    for (i=0; i<sz; ++i){
	cData = hwdata.at(i);

	t1 = cData->getT1();
	t2 = cData->getT2();
	t3 = cData->getT3();
	t4 = cData->getT4();
	
	f1 = cData->getF1();
	f2 = cData->getF2();
	f3 = cData->getF3();
	f4 = cData->getF4();

	vData = cData->getVData();
        analyzeData(t1, t2, t3, t4, f1, f2, f3, f4, vData, elapsedTime, sName);
	elapsedTime += cData->getPeriod();
    }
    analyzeData(t1, t2, t3, t4, f1, f2, f3, f4, vData, elapsedTime, sName);

} // analyzeHardwareData()


//##ModelId=40E0648901EF
void CSCCaptureManager::analyzeData(csc_rt::UINT t1, csc_rt::UINT t2, csc_rt::UINT t3, 
    csc_rt::UINT t4, csc_rt::UINT f1, csc_rt::UINT f2, csc_rt::UINT f3, csc_rt::UINT f4,
    csc::UINT vData, csc::UINT elapsedTime, const std::string& signalName) 
{
    //
    //  process the edges in time order, favoring the lower numbered edge
    //  when edges hold the same values.
    //
    csc_rt::UINT edge = findFirst(t1, t2, t3, t4);
    if (edge == t1){
        processF1(f1, vData, elapsedTime, t1, signalName);
        edge = findFirst(t2, t3, t4);
        if (edge == t2){
            processF2(f2, vData, elapsedTime, t2, signalName);
	    if (t3 <= t4){
	        processF3(f3, vData, elapsedTime, t3, signalName);
	        processF4(f4, vData, elapsedTime, t4, signalName);
            }else{
	        processF4(f4, vData, elapsedTime, t4, signalName);
	        processF3(f3, vData, elapsedTime, t3, signalName);
            } 
        }else if (edge == t3){
	    processF3(f3, vData, elapsedTime, t3, signalName);
	    if (t2 <= t4){
	        processF2(f2, vData, elapsedTime, t2, signalName);
	        processF4(f4, vData, elapsedTime, t4, signalName);
            }else{
	        processF4(f4, vData, elapsedTime, t4, signalName);
	        processF2(f2, vData, elapsedTime, t2, signalName);
            } 
        }else if (edge == t4){
            processF4(f4, vData, elapsedTime, t4, signalName);
            if (t2 <= t3){
	        processF2(f2, vData, elapsedTime, t2, signalName);
	        processF3(f3, vData, elapsedTime, t3, signalName);
            }else{
	        processF3(f3, vData, elapsedTime, t3, signalName);
	        processF2(f2, vData, elapsedTime, t2, signalName);
            } 
        }
    }else if (edge == t2){
        processF2(f2, vData, elapsedTime, t2, signalName);
        edge = findFirst(t1, t3, t4);
        if (edge == t1){
            processF1(f1, vData, elapsedTime, t1, signalName);
	    if (t3 <= t4){
	        processF3(f3, vData, elapsedTime, t3, signalName);
	        processF4(f4, vData, elapsedTime, t4, signalName);
            }else{
	        processF4(f4, vData, elapsedTime, t4, signalName);
	        processF3(f3, vData, elapsedTime, t3, signalName);
            } 
	}else if (edge == t3){
            processF3(f3, vData, elapsedTime, t3, signalName);
            if (t1 <= t4){
	        processF1(f1, vData, elapsedTime, t1, signalName);
	        processF4(f4, vData, elapsedTime, t4, signalName);
            }else{
	        processF4(f4, vData, elapsedTime, t4, signalName);
	        processF1(f1, vData, elapsedTime, t1, signalName);
            } 
	}else if (edge == t4){
            processF4(f4, vData, elapsedTime, t4, signalName);
            if (t1 <= t3){
	        processF1(f1, vData, elapsedTime, t1, signalName);
	        processF3(f3, vData, elapsedTime, t3, signalName);
            }else{
	        processF3(f3, vData, elapsedTime, t3, signalName);
	        processF1(f1, vData, elapsedTime, t1, signalName);
            } 
	}
    }else if (edge == t3){
	processF3(f3, vData, elapsedTime, t3, signalName);
	edge = findFirst(t1, t2, t4);
	if (edge == t1){
            processF1(f1, vData, elapsedTime, t1, signalName);
            if (t3 <= t4){
	        processF3(f3, vData, elapsedTime, t3, signalName);
	        processF4(f4, vData, elapsedTime, t4, signalName);
            }else{
	        processF4(f4, vData, elapsedTime, t4, signalName);
	        processF3(f3, vData, elapsedTime, t3, signalName);
            } 
	}else if (edge == t2){
            processF2(f2, vData, elapsedTime, t2, signalName);
            if (t1 <= t4){
	        processF1(f1, vData, elapsedTime, t1, signalName);
	        processF4(f4, vData, elapsedTime, t4, signalName);
            }else{
	        processF4(f4, vData, elapsedTime, t4, signalName);
	        processF1(f1, vData, elapsedTime, t1, signalName);
            } 
	}else if (edge == t4){
            processF4(f4, vData, elapsedTime, t4, signalName);
            if (t1 <= t2){
	        processF1(f1, vData, elapsedTime, t1, signalName);
	        processF2(f2, vData, elapsedTime, t2, signalName);
            }else{
	        processF2(f2, vData, elapsedTime, t2, signalName);
	        processF1(f1, vData, elapsedTime, t1, signalName);
            } 
        }
    }else if (edge == t4){
	processF4(f4, vData, elapsedTime, t4, signalName);
	edge = findFirst(t1, t2, t3);
	if (edge == t1){
	    processF1(f1, vData, elapsedTime, t1, signalName);
	    if (t2 <= t3){
	        processF2(f2, vData, elapsedTime, t2, signalName);
	        processF4(f3, vData, elapsedTime, t3, signalName);
            }else{
	        processF3(f3, vData, elapsedTime, t3, signalName);
	        processF2(f2, vData, elapsedTime, t2, signalName);
            } 
	}else if (edge == t2){
	    processF2(f2, vData, elapsedTime, t2, signalName);
	    if (t1 <= t3){
	        processF1(f1, vData, elapsedTime, t1, signalName);
	        processF3(f3, vData, elapsedTime, t3, signalName);
            }else{
	        processF3(f3, vData, elapsedTime, t3, signalName);
	        processF1(f1, vData, elapsedTime, t1, signalName);
            } 
	}else if (edge == t3){
            processF3(f3, vData, elapsedTime, t3, signalName);
            if (t1 <= t2){
	        processF1(f1, vData, elapsedTime, t1, signalName);
	        processF2(f2, vData, elapsedTime, t2, signalName);
            }else{
	        processF2(f2, vData, elapsedTime, t2, signalName);
	        processF1(f1, vData, elapsedTime, t1, signalName);
            } 
        }
    }
} // analyzeData()

//##ModelId=406088BC005D
void CSCCaptureManager::collectHardwareData(csc::SignalID signal)
{
    int i, numOfTypes, sz = m_VMemAddrs.size();
    csc_rt::UINT vplist[] = {1, getSignalGroup(signal)};
    std::vector<CSCCaptureData* > hwdata;
    csc::UINT32 tsetAddr;
    csc::UINT32 fsetAddr;
    csc::UINT32 vData=0;
    csc::UINT32 repeatCount;
    CSCInstrumentType *pInstrumentType = 0;
    CSCDPIN96Type* pDPIN96Type;

    CSCInstrumentManager *instMgr = CSCInstrumentManager::getIMInstance();
    CSCInstrumentType **arrayOfInstType = 0;
    instMgr->getArrayOfInstTypePtr(arrayOfInstType, numOfTypes);
    pInstrumentType = arrayOfInstType[keInstrumentType_DPin96];

#ifdef SIMULATE_MODE
        vData = 1;
#else
    //
    //  get the CSCRT instance for this signal
    //
	pDPIN96Type = (dynamic_cast<CSCDPIN96Type *>(pInstrumentType));
	//if (pDPIN96Type == (dynamic_cast<CSCDPIN96Type *>(pInstrumentType)) ){
	if( pDPIN96Type ) {
	  if ((m_pRT = pDPIN96Type->getRT(signal)) == 0){
            CSCErrorInvalidParam e("CSCCaptureManager::collectHardwareData() - Error obtaining device driver.");
            e.setFormattedMessage(e.getFormat(), " obtaining device driver.");
            THROW_FORMAT(e);
	  }
	}else{
	  CSCErrorInvalidParam e("CSCCaptureManager::collectHardwareData() - Error obtaining device driver.");
	  e.setFormattedMessage(e.getFormat(), " obtaining device driver.");
	  THROW_FORMAT(e);
	}
#endif

    //
    //  iterate through the vector addresses for this file, collecting time/event pairs
    //
    for (i=0; i<sz; ++i){
	CSCCaptureData *cData = new CSCCaptureData();
#ifdef SIMULATE_MODE
        csc::BYTE vData = vData += 1;
#else
	// get tset, fset pointer and vector data from vector
	pDPIN96Type->getVectorData(m_VMemAddrs.at(i), signal, 0, tsetAddr,
            	         fsetAddr, vData, repeatCount);
#endif
	cData->setVData(vData);
        // get period in Kalos format, save it
	csc_rt::UINT period_value;
#ifdef SIMULATE_MODE
        period_value = 100000; // 100 ns
#else
        m_pRT->tg_get_period(ALL_OMNI, static_cast<csc_rt::UINT>(tsetAddr),
	    &period_value);
#endif
	cData->setPeriod(period_value);
	// get fset pointer
	// get f1 through f4, save them
	RtTgFmt f1, f2, f3, f4;
#ifdef SIMULATE_MODE
        f1 = RT_FMT_LVM_HIZ;
#else
	m_pRT->tg_get_f1(vplist, static_cast<csc_rt::UINT>(fsetAddr), &f1);
#endif
	cData->setF1(static_cast<csc::UINT>(f1));
#ifdef SIMULATE_MODE
        f2 = RT_FMT_DLV_N;
#else
	m_pRT->tg_get_f2(vplist, static_cast<csc_rt::UINT>(fsetAddr), &f2);
#endif
	cData->setF2(static_cast<csc::UINT>(f2));
#ifdef SIMULATE_MODE
	f3 = static_cast<RtTgFmt>(RT_FMT_DC);
#else
	m_pRT->tg_get_f3(vplist, static_cast<csc_rt::UINT>(fsetAddr), &f3);
#endif
	cData->setF3(static_cast<csc::UINT>(f3));
#ifdef SIMULATE_MODE
	f4 = RT_FMT_ELVN_MLO;
#else
	m_pRT->tg_get_f4(vplist, static_cast<csc_rt::UINT>(fsetAddr), &f4);
#endif
	cData->setF4(static_cast<csc::UINT>(f4));
	// get t1 through t4, save them
	csc_rt::UINT t1, t2, t3, t4;
#ifdef SIMULATE_MODE
        t1 = 20000; // 20 ns
#else
	m_pRT->tg_get_t1(vplist, static_cast<csc_rt::UINT>(tsetAddr), &t1);
#endif
	cData->setT1(t1);
#ifdef SIMULATE_MODE
        t2 = 40000; // 40 ns
#else
	m_pRT->tg_get_t2(vplist, static_cast<csc_rt::UINT>(tsetAddr), &t2);
#endif
	cData->setT2(t2);
#ifdef SIMULATE_MODE
        t3 = 60000; // 60 ns
#else
	m_pRT->tg_get_t3(vplist, static_cast<csc_rt::UINT>(tsetAddr), &t3);
#endif
	cData->setT3(t3);
#ifdef SIMULATE_MODE
        t4 = 80000; // 80 ns
#else
	m_pRT->tg_get_t4(vplist, static_cast<csc_rt::UINT>(tsetAddr), &t4);
#endif
	cData->setT4(t4);
	hwdata.push_back(cData);
    }
    m_CaptureData.insert(std::make_pair(signal, hwdata));

} // collectHardwareData()

//##ModelId=406088BC0099
void CSCCaptureManager::releaseHardwareData(csc::SignalID signal)
{
    int i, j;

    map<SignalID, vector<CSCCaptureData *> >::iterator pos;
    pos = m_CaptureData.find(signal);
    if (pos != m_CaptureData.end()){
        vector<CSCCaptureData *> theData = pos->second;
	j=theData.size();
        for (i=0; i<j; ++i){
	   delete theData.at(i);
        }
    }else{
        CSCErrorInvalidParam e("CSCCaptureManager::freeHardwareData() - Error freeing hardware data.");
        e.setFormattedMessage(e.getFormat(), " freeing hardware data.");
        THROW_FORMAT(e);
    }
    m_CaptureData.erase(pos);
} // releaseHardwareData

//##ModelId=406088BC00C1
void CSCCaptureManager::setVMemAddrs(const std::vector<csc::VecMemAddr>& vMemAddrs)
{
    m_VMemAddrs = vMemAddrs;
}

//##ModelId=406088BC00AD
void CSCCaptureManager::createFile(const string& fileName) 
{
    if (m_pCaptureWriter->createFile(fileName) == false){
        CSCErrorInvalidParam e("CSCCaptureManager::creatFile() - Error writing VCD file.");
        e.setFormattedMessage(e.getFormat(), " writing vcd file.");
        THROW_FORMAT(e);
    }
}

//##ModelId=406088BC025D
CSCCaptureManager::CSCCaptureManager()
{
    m_pCaptureWriter = CSCCaptureWriter::getInstance();
}

//##ModelId=406088BC025C
CSCCaptureManager::~CSCCaptureManager()
{
    delete m_pRT; 
}

// findFirst() - find the first edge 
//##ModelId=4068B50702AF
csc_rt::UINT CSCCaptureManager::findFirst(csc_rt::UINT t1, csc_rt::UINT t2, csc_rt::UINT t3, csc_rt::UINT t4)
{
    deque<csc_rt::UINT>coll;
    coll.push_back(t1);
    coll.push_back(t2);
    coll.push_back(t3);
    coll.push_back(t4);
    return *min_element(coll.begin(), coll.end());
}


// findFirst() - find the first edge 

//##ModelId=4068B507033B
csc_rt::UINT CSCCaptureManager::findFirst(csc_rt::UINT e1, csc_rt::UINT e2, csc_rt::UINT e3)
{
    deque<csc_rt::UINT>coll;
    coll.push_back(e1);
    coll.push_back(e2);
    coll.push_back(e3);
    return *min_element(coll.begin(), coll.end());
}


// processF1() - determine if a value change has occurred

//##ModelId=406088BC0111
void CSCCaptureManager::processF1(csc_rt::UINT f1,
    csc::UINT vData, csc::UINT elapsedTime, csc_rt::UINT t1, const string& signalName)
{
    switch (f1){
        case RT_FMT_LVM_HIZ:
            if ((vData & 0x1) == LVM){
	        if (m_CurrentState != 'z'){
                    //
                    // generate new time/event pair
                    //   update current state
                    //
	            if (m_pCaptureWriter->addTimeEvent(elapsedTime + t1, 'z', signalName) == false){
                        CSCErrorInvalidParam e("CSCCaptureManager::processF1() - Error saving timed event.");
                        e.setFormattedMessage(e.getFormat(), " saving timed event.");
                        THROW_FORMAT(e);
	            }
	            m_CurrentState = 'z';
                }
	    }
            break;

        case RT_FMT_DLV_M:
            if ((vData & 0x1) == LVM){
                if (m_CurrentState != '1'){
		    //
	            // generate new time/event pair
		    //   update current state
		    //
	            if (m_pCaptureWriter->addTimeEvent(elapsedTime + t1, '1', signalName) == false){
                        CSCErrorInvalidParam e("CSCCaptureManager::processF1() - Error saving timed event.");
                        e.setFormattedMessage(e.getFormat(), " saving timed event.");
                        THROW_FORMAT(e);
	            }
	            m_CurrentState = '1';
		}
            }else{
		if (m_CurrentState != '0'){
		    //
	            // generate new time/event pair
		    //   update current state
		    //
	            if (m_pCaptureWriter->addTimeEvent(elapsedTime + t1, '0', signalName) == false){
                        CSCErrorInvalidParam e("CSCCaptureManager::processF1() - Error saving timed event.");
                        e.setFormattedMessage(e.getFormat(), " saving timed event.");
                        THROW_FORMAT(e);
	            }
	            m_CurrentState = '0';
		}
	    }
            break; 

        case RT_FMT_DLV_N_PRE_Z:
        case RT_FMT_DLV_N:
            if ((vData & 0x2) == LVN){
                if (m_CurrentState != '1'){
		    //
	            // generate new time/event pair
		    //   update current state
		    //
	            if (m_pCaptureWriter->addTimeEvent(elapsedTime + t1, '1', signalName) == false){
                        CSCErrorInvalidParam e("CSCCaptureManager::processF1() - Error saving timed event.");
                        e.setFormattedMessage(e.getFormat(), " saving timed event.");
                        THROW_FORMAT(e);
	            }
	            m_CurrentState = '1';
                }
            }else{
		if (m_CurrentState != '0'){
		    //
	            // generate new time/event pair
		    //   update current state
		    //
	            if (m_pCaptureWriter->addTimeEvent(elapsedTime + t1, '0', signalName) == false){
                        CSCErrorInvalidParam e("CSCCaptureManager::processF1() - Error saving timed event.");
                        e.setFormattedMessage(e.getFormat(), " saving timed event.");
                        THROW_FORMAT(e);
	            }
	            m_CurrentState = '0';
	        }
	    }
            break; 

        case RT_FMT_DLV_N_:
            if ((vData & 0x2) == LVN){
                if (m_CurrentState != '0'){
		    //
	            // generate new time/event pair
		    //   update current state
		    //
	            if (m_pCaptureWriter->addTimeEvent(elapsedTime + t1, '0', signalName) == false){
                        CSCErrorInvalidParam e("CSCCaptureManager::processF1() - Error saving timed event.");
                        e.setFormattedMessage(e.getFormat(), " saving timed event.");
                        THROW_FORMAT(e);
	            }
	            m_CurrentState = '0';
		}
            }else{
		if (m_CurrentState != '1'){
		    //
	            // generate new time/event pair
		    //   update current state
		    //
	            if (m_pCaptureWriter->addTimeEvent(elapsedTime + t1, '1', signalName) == false){
                        CSCErrorInvalidParam e("CSCCaptureManager::processF1() - Error saving timed event.");
                        e.setFormattedMessage(e.getFormat(), " saving timed event.");
                        THROW_FORMAT(e);
	            }
	            m_CurrentState = '1';
	        }
	    }
            break; 

        case RT_FMT_DH:
	    if (m_CurrentState != '1'){
	        //
	        // generate new time/event pair
	        //   update current state
	        //
	        if (m_pCaptureWriter->addTimeEvent(elapsedTime + t1, '1', signalName) == false){
                    CSCErrorInvalidParam e("CSCCaptureManager::processF1() - Error saving timed event.");
                    e.setFormattedMessage(e.getFormat(), " saving timed event.");
                    THROW_FORMAT(e);
	        }
	        m_CurrentState = '1';
            }
            break; 

        case RT_FMT_DL:
	    if (m_CurrentState != '0'){
                //
	        // generate new time/event pair
	        //   update current state
	        //
	        if (m_pCaptureWriter->addTimeEvent(elapsedTime + t1, '0', signalName) == false){
                    CSCErrorInvalidParam e("CSCCaptureManager::processF1() - Error saving timed event.");
                    e.setFormattedMessage(e.getFormat(), " saving timed event.");
                    THROW_FORMAT(e);
	        }
	        m_CurrentState = '0';
            }
            break; 

	case RT_FMT_DC:
	case RT_FMT_OW:
        case RT_FMT_EM:
        case RT_FMT_EV:
	    break;

        default:
            CSCErrorInvalidParam e("CSCCaptureManager::analyzeHardwareData() - unexpected F1 format.");
            e.setFormattedMessage(e.getFormat(), " unexpected format #1.");
            THROW_FORMAT(e);
            break; 
    }
} // processF1()


// processF2() - determine if a value change has occurred
//##ModelId=406088BC016B
void CSCCaptureManager::processF2(csc_rt::UINT f2, csc::UINT vData,
    csc::UINT elapsedTime, csc_rt::UINT t2, const string& signalName){ 
  
    switch (f2){
        case RT_FMT_LVM_HIZ:
            if ((vData & 0x1) == LVM){
	        if (m_CurrentState != 'z'){
                    //
                    // generate new time/event pair
                    //   update current state
                    //
	            if (m_pCaptureWriter->addTimeEvent(elapsedTime + t2, 'z', signalName) == false){
                        CSCErrorInvalidParam e("CSCCaptureManager::processF2() - Error saving timed event.");
                        e.setFormattedMessage(e.getFormat(), " saving timed event.");
                        THROW_FORMAT(e);
	            }
	            m_CurrentState = 'z';
                }
	    }
            break;

        case RT_FMT_DLV_M:
            if ((vData & 0x1) != LVM){
                if ((vData & 0x1) == LVM){
                    if (m_CurrentState != '1'){
		        //
	                // generate new time/event pair
		        //   update current state
		        //
	                if (m_pCaptureWriter->addTimeEvent(elapsedTime + t2, '1', signalName) == false){
                            CSCErrorInvalidParam e("CSCCaptureManager::processF2() - Error saving timed event.");
                            e.setFormattedMessage(e.getFormat(), " saving timed event.");
                            THROW_FORMAT(e);
	                }
	                m_CurrentState = '1';
                    }
                }else{
		    if (m_CurrentState != '0'){
		        //
	                // generate new time/event pair
		        //   update current state
		        //
	                if (m_pCaptureWriter->addTimeEvent(elapsedTime + t2, '0', signalName) == false){
                            CSCErrorInvalidParam e("CSCCaptureManager::processF2() - Error saving timed event.");
                            e.setFormattedMessage(e.getFormat(), " saving timed event.");
                            THROW_FORMAT(e);
	                }
	                m_CurrentState = '0';
	            }
	        }
            }
            break; 

        case RT_FMT_DLV_N:
        case RT_FMT_DLV_N_PRE_Z:
            if ((vData & 0x1) != LVM){
                if ((vData & 0x2) == LVN){
                    if (m_CurrentState != '1'){
		        //
	                // generate new time/event pair
		        //   update current state
		        //
	                if (m_pCaptureWriter->addTimeEvent(elapsedTime + t2, '1', signalName) == false){
                            CSCErrorInvalidParam e("CSCCaptureManager::processF2() - Error saving timed event.");
                            e.setFormattedMessage(e.getFormat(), " saving timed event.");
                            THROW_FORMAT(e);
	                }
	                m_CurrentState = '1';
                    }
                }else{
		    if (m_CurrentState != '0'){
		        //
	                // generate new time/event pair
		        //   update current state
		        //
	                if (m_pCaptureWriter->addTimeEvent(elapsedTime + t2, '0', signalName) == false){
                            CSCErrorInvalidParam e("CSCCaptureManager::processF2() - Error saving timed event.");
                            e.setFormattedMessage(e.getFormat(), " saving timed event.");
                            THROW_FORMAT(e);
	                }
	                m_CurrentState = '0';
	            }
	        }
            }
            break; 

        case RT_FMT_DLV_N_:
            if ((vData & 0x1) != LVM){
                if ((vData & 0x2) == LVN){
                    if (m_CurrentState != '0'){
		        //
	                // generate new time/event pair
		        //   update current state
		        //
	                if (m_pCaptureWriter->addTimeEvent(elapsedTime + t2, '0', signalName) == false){
                            CSCErrorInvalidParam e("CSCCaptureManager::processF2() - Error saving timed event.");
                            e.setFormattedMessage(e.getFormat(), " saving timed event.");
                            THROW_FORMAT(e);
	                }
	                m_CurrentState = '0';
		    }
                }else{
		    if (m_CurrentState != '1'){
		        //
	                // generate new time/event pair
		        //   update current state
		        //
	                if (m_pCaptureWriter->addTimeEvent(elapsedTime + t2, '1', signalName) == false){
                            CSCErrorInvalidParam e("CSCCaptureManager::processF2() - Error saving timed event.");
                            e.setFormattedMessage(e.getFormat(), " saving timed event.");
                            THROW_FORMAT(e);
	                }
	                m_CurrentState = '1';
	            }
	        }
	    }
            break; 

        case RT_FMT_DH:
	    if (m_CurrentState != '1'){
		//
	        // generate new time/event pair
		//   update current state
		//
	        if (m_pCaptureWriter->addTimeEvent(elapsedTime + t2, '1', signalName) == false){
                    CSCErrorInvalidParam e("CSCCaptureManager::processF2() - Error saving timed event.");
                    e.setFormattedMessage(e.getFormat(), " saving timed event.");
                    THROW_FORMAT(e);
	        }
	        m_CurrentState = '1';
            }
            break; 

        case RT_FMT_DL:
	    if (m_CurrentState != '0'){
                //
	        // generate new time/event pair
		//   update current state
		//
	        if (m_pCaptureWriter->addTimeEvent(elapsedTime + t2, '0', signalName) == false){
                    CSCErrorInvalidParam e("CSCCaptureManager::processF2() - Error saving timed event.");
                    e.setFormattedMessage(e.getFormat(), " saving timed event.");
                    THROW_FORMAT(e);
	        }
	        m_CurrentState = '0';
            }
            break; 

	case RT_FMT_DC:
	case RT_FMT_OW:
        case RT_FMT_EM:
        case RT_FMT_EV:
	    break;

        default:
            CSCErrorInvalidParam e("CSCCaptureManager::analyzeHardwareData() - unexpected F2 format.");
            e.setFormattedMessage(e.getFormat(), " unexpected format #2.");
            THROW_FORMAT(e);
            break; 
    }
}  // processF2()


// processF3() - determine if a value change has occurred
//##ModelId=406088BC01B1
void CSCCaptureManager::processF3(csc_rt::UINT f3,
    csc::UINT vData, csc::UINT elapsedTime, csc_rt::UINT t3, const string& signalName){

    switch (f3){
        case RT_FMT_DLV_M:
	    if (m_CurrentState != 'z'){
                if ((vData & 0x1) == LVM){
                    if (m_CurrentState != '1'){
		        //
	                // generate new time/event pair
		        //   update current state
		        //
	                if (m_pCaptureWriter->addTimeEvent(elapsedTime + t3, '1', signalName) == false){
                            CSCErrorInvalidParam e("CSCCaptureManager::processF3() - Error saving timed event.");
                            e.setFormattedMessage(e.getFormat(), " saving timed event.");
                            THROW_FORMAT(e);
	                }
	                m_CurrentState = '1';
                    }
                }else{
		    if (m_CurrentState != '0'){
		        //
	                // generate new time/event pair
		        //   update current state
		        //
	                if (m_pCaptureWriter->addTimeEvent(elapsedTime + t3, '0', signalName) == false){
                            CSCErrorInvalidParam e("CSCCaptureManager::processF3() - Error saving timed event.");
                            e.setFormattedMessage(e.getFormat(), " saving timed event.");
                            THROW_FORMAT(e);
	                }
	                m_CurrentState = '0';
	            }
	        }
            }
            break; 

        case RT_FMT_DLV_N:
        case RT_FMT_DLV_N_PRE_Z:
	    if (m_CurrentState != 'z'){
                if ((vData & 0x2) == LVN){
                    if (m_CurrentState != '1'){
		        //
	                // generate new time/event pair
		        //   update current state
		        //
	                if (m_pCaptureWriter->addTimeEvent(elapsedTime + t3, '1', signalName) == false){
                            CSCErrorInvalidParam e("CSCCaptureManager::processF3() - Error saving timed event.");
                            e.setFormattedMessage(e.getFormat(), " saving timed event.");
                            THROW_FORMAT(e);
	                }
	                m_CurrentState = '1';
                    }
                }else{
		    if (m_CurrentState != '0'){
		        //
	                // generate new time/event pair
		        //   update current state
		        //
	                if (m_pCaptureWriter->addTimeEvent(elapsedTime + t3, '0', signalName) == false){
                            CSCErrorInvalidParam e("CSCCaptureManager::processF3() - Error saving timed event.");
                            e.setFormattedMessage(e.getFormat(), " saving timed event.");
                            THROW_FORMAT(e);
	                }
	                m_CurrentState = '0';
	            }
	        }
            }
            break; 

        case RT_FMT_DLV_N_:
	    if (m_CurrentState != 'z'){
                if (((vData & 0x1) == LVM) || ((vData & 0x2) == LVN)){
                    if (m_CurrentState != '0'){
		        //
	                // generate new time/event pair
		        //   update current state
		        //
	                if (m_pCaptureWriter->addTimeEvent(elapsedTime + t3, '0', signalName) == false){
                            CSCErrorInvalidParam e("CSCCaptureManager::processF3() - Error saving timed event.");
                            e.setFormattedMessage(e.getFormat(), " saving timed event.");
                            THROW_FORMAT(e);
	                }
	                m_CurrentState = '0';
                    }
                }else{
		    if (m_CurrentState != '1'){
		        //
	                // generate new time/event pair
		        //   update current state
		        //
	                if (m_pCaptureWriter->addTimeEvent(elapsedTime + t3, '1', signalName) == false){
                            CSCErrorInvalidParam e("CSCCaptureManager::processF3() - Error saving timed event.");
                            e.setFormattedMessage(e.getFormat(), " saving timed event.");
                            THROW_FORMAT(e);
	                }
	                m_CurrentState = '1';
	            }
	        }
            }
            break; 

        case RT_FMT_DH:
	    if (m_CurrentState != '1'){
		//
	        // generate new time/event pair
		//   update current state
		//
	        if (m_pCaptureWriter->addTimeEvent(elapsedTime + t3, '1', signalName) == false){
                    CSCErrorInvalidParam e("CSCCaptureManager::processF3() - Error saving timed event.");
                    e.setFormattedMessage(e.getFormat(), " saving timed event.");
                    THROW_FORMAT(e);
	        }
	        m_CurrentState = '1';
            }
            break; 

        case RT_FMT_DL:
	    if (m_CurrentState != '0'){
                //
	        // generate new time/event pair
		//   update current state
		//
	        if (m_pCaptureWriter->addTimeEvent(elapsedTime + t3, '0', signalName) == false){
                    CSCErrorInvalidParam e("CSCCaptureManager::processF3() - Error saving timed event.");
                    e.setFormattedMessage(e.getFormat(), " saving timed event.");
                    THROW_FORMAT(e);
	        }
	        m_CurrentState = '0';
            }
            break; 

	case RT_FMT_DC:
	case RT_FMT_OW:
        case RT_FMT_EM:
        case RT_FMT_EV:
	    break;

        default:
            CSCErrorInvalidParam e("CSCCaptureManager::analyzeHardwareData() - unexpected F2 format.");
            e.setFormattedMessage(e.getFormat(), " unexpected format #3.");
            THROW_FORMAT(e);
            break; 
    }
}  // processF3()


// processF4() - determine if a value change has occurred
//##ModelId=406088BC0201
void CSCCaptureManager::processF4(csc_rt::UINT f4,
    csc::UINT vData, csc::UINT elapsedTime, csc_rt::UINT t4, const string& signalName){

    switch (f4){
        case RT_FMT_DLV_M:
	    if (m_CurrentState != 'z'){
                if ((vData & 0x1) == LVM){
                    if (m_CurrentState != '1'){
		        //
	                // generate new time/event pair
		        //   update current state
		        //
	                if (m_pCaptureWriter->addTimeEvent(elapsedTime + t4, '1', signalName) == false){
                            CSCErrorInvalidParam e("CSCCaptureManager::processF4() - Error saving timed event.");
                            e.setFormattedMessage(e.getFormat(), " saving timed event.");
                            THROW_FORMAT(e);
	                }
	                m_CurrentState = '1';
                    }
                }else{
		    if (m_CurrentState != '0'){
		        //
	                // generate new time/event pair
		        //   update current state
		        //
	                if (m_pCaptureWriter->addTimeEvent(elapsedTime + t4, '0', signalName) == false){
                            CSCErrorInvalidParam e("CSCCaptureManager::processF4() - Error saving timed event.");
                            e.setFormattedMessage(e.getFormat(), " saving timed event.");
                            THROW_FORMAT(e);
	                }
	                m_CurrentState = '0';
	            }
	        }
            }
            break; 

        case RT_FMT_DLV_N:
        case RT_FMT_DLV_N_PRE_Z:
	    if (m_CurrentState != 'z'){
                if ((vData & 0x2) == LVN){
                    if (m_CurrentState != '1'){
		        //
	                // generate new time/event pair
		        //   update current state
		        //
	                if (m_pCaptureWriter->addTimeEvent(elapsedTime + t4, '1', signalName) == false){
                            CSCErrorInvalidParam e("CSCCaptureManager::processF4() - Error saving timed event.");
                            e.setFormattedMessage(e.getFormat(), " saving timed event.");
                            THROW_FORMAT(e);
	                }
	                m_CurrentState = '1';
                    }
                }else{
		    if (m_CurrentState != '0'){
		        //
	                // generate new time/event pair
		        //   update current state
		        //
	                if (m_pCaptureWriter->addTimeEvent(elapsedTime + t4, '0', signalName) == false){
                            CSCErrorInvalidParam e("CSCCaptureManager::processF4() - Error saving timed event.");
                            e.setFormattedMessage(e.getFormat(), " saving timed event.");
                            THROW_FORMAT(e);
	                }
	                m_CurrentState = '0';
	            }
	        }
            }
            break; 

        case RT_FMT_DLV_N_:
	    if (m_CurrentState != 'z'){
                if ((vData & 0x1) == LVM){
                    if (m_CurrentState != '0'){
		        //
	                // generate new time/event pair
		        //   update current state
		        //
	                if (m_pCaptureWriter->addTimeEvent(elapsedTime + t4, '0', signalName) == false){
                            CSCErrorInvalidParam e("CSCCaptureManager::processF4() - Error saving timed event.");
                            e.setFormattedMessage(e.getFormat(), " saving timed event.");
                            THROW_FORMAT(e);
	                }
	                m_CurrentState = '0';
                    }
                }else{
		    if (m_CurrentState != '1'){
		        //
	                // generate new time/event pair
		        //   update current state
		        //
	                if (m_pCaptureWriter->addTimeEvent(elapsedTime + t4, '1', signalName) == false){
                            CSCErrorInvalidParam e("CSCCaptureManager::processF4() - Error saving timed event.");
                            e.setFormattedMessage(e.getFormat(), " saving timed event.");
                            THROW_FORMAT(e);
	                }
	                m_CurrentState = '1';
	            }
	        }
            }
            break; 

        case RT_FMT_DH:
	    if (m_CurrentState != '1'){
		//
	        // generate new time/event pair
		//   update current state
		//
	        if (m_pCaptureWriter->addTimeEvent(elapsedTime + t4, '1', signalName) == false){
                    CSCErrorInvalidParam e("CSCCaptureManager::processF4() - Error saving timed event.");
                    e.setFormattedMessage(e.getFormat(), " saving timed event.");
                    THROW_FORMAT(e);
	        }
	        m_CurrentState = '1';
            }
            break; 

        case RT_FMT_DL:
	    if (m_CurrentState != '0'){
                //
	        // generate new time/event pair
		//   update current state
		//
	        if (m_pCaptureWriter->addTimeEvent(elapsedTime + t4, '0', signalName) == false){
                    CSCErrorInvalidParam e("CSCCaptureManager::processF4() - Error saving timed event.");
                    e.setFormattedMessage(e.getFormat(), " saving timed event.");
                    THROW_FORMAT(e);
	        }
	        m_CurrentState = '0';
            }
            break; 

	case RT_FMT_ELVN_MLO:
            if ((vData & 0x4) == LVO){
	        if ((m_CurrentState != '0') && (m_CurrentState != '1') && (m_CurrentState != 'x')){
                    //
	            // generate new time/event pair
		    //   update current state
		    //
	            if (m_pCaptureWriter->addTimeEvent(elapsedTime + t4, 'x', signalName) == false){
                         CSCErrorInvalidParam e("CSCCaptureManager::processF4() - Error saving timed event.");
                         e.setFormattedMessage(e.getFormat(), " saving timed event.");
                         THROW_FORMAT(e);
	            }
	            m_CurrentState = 'x';
                }
            }
	    break;

	case RT_FMT_DC:
	case RT_FMT_OW:
        case RT_FMT_EM:
        case RT_FMT_EV:
	    break;

        default:
            CSCErrorInvalidParam e("CSCCaptureManager::analyzeHardwareData() - unexpected F2 format.");
            e.setFormattedMessage(e.getFormat(), " unexpected format #4.");
            THROW_FORMAT(e);
            break; 
    }
}  // processF4()
*/

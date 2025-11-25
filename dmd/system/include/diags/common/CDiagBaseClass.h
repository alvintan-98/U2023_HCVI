#pragma once
#ifndef CDiagBaseClass_h
#define CDiagBaseClass_h

#define	DLOG_ENABLE		1

#include <cstring>
#include <stdlib.h>
#include <iostream>                          //    cout, cin, cerr
//##ModelId=405B462E033C
#include <fstream>                           //    file stream
#include <unistd.h>                          //    for usleep()
#include "CSCRM_ServicesResMapInterfaceImpl.h" //   CSCRM_ServicesResMapIn
#include <map>                               //    STL map class
#include "CDiagController.h"
#include <vector>

#if (DLOG_ENABLE)

using namespace DCV;
#endif	// DLOG_ENABLE

class CSCDiagBaseClass
{
public:

   //##ModelId=405B4633037F
    CSCDiagBaseClass(){ 
#		if (DLOG_ENABLE)
		// Create m_dlog only in the "most basic" base class
		m_dlog = new DCV::GenericDlog();
#		endif	// DLOG_ENABLE
    };
    
   //##ModelId=405B46330380
    virtual ~CSCDiagBaseClass() {
#		if (DLOG_ENABLE)
		// SPR131372 - Delete m_dlog only in the "most basic" base class
		// If this crashes, remove the redundant delete in the derived class.
		delete m_dlog;
		m_dlog = NULL;
#		endif	// DLOG_ENABLE
	};

   //##ModelId=405B46330389
    virtual void registerTest(void) = 0; //pure virtual function
   //##ModelId=405B463303A7
    virtual int runTest(void)  = 0;


   //##ModelId=405B463303C5
    virtual void loadResourceMap(void) = 0;
   //##ModelId=405B463303D9
    virtual void calibrate(csc::UINT32 slot) = 0;

   //##ModelId=405B463203E3
    static CSC::Diag::teDiagResult m_diagStatus;
   //##ModelId=405B4633002D
    CSCRM_ServicesResMapInterfaceImpl* m_ResMapIfImpl;
   //##ModelId=405B4633004B
    CSCRM_ServicesResMapInterface *m_ResMap;
   //##ModelId=405B46330069
    CSCInstrumentManager *m_IManager;
   //##ModelId=405B46330087
    CSCMessageDriverInterface *m_MsgIF;
   //##ModelId=405B463300A5
    CSCTHConfigMap *m_THConfig;
   //##ModelId=405B463300C3
    CSCDPS16Type *m_DPS16Type;

   //##ModelId=405B46330109
    CSCDPIN96CardImp *p_srv;

   //##ModelId=405B46330159
    csc::UINT32 m_slot[10];

   //##ModelId=405B4633019F
    csc::UINT32 m_currentSlot;
   //##ModelId=405B463301C7
    csc::UINT32 m_currentBoard;

	// DLOG_ENABLE
#   if (DLOG_ENABLE)
	DCV::GenericDlog *m_dlog; // declare m_dlog only in the "most basic" base class
#   endif // DLOG_ENABLE

    /*
   //##ModelId=405B463301E4
    int m_numDPSInstruments;
   //##ModelId=405B4633020C
   static int m_numInstantiation;
   //##ModelId=405B46330220
    double m_incrementSize;
   //##ModelId=405B46330234
    double m_filterTime;

   //##ModelId=405B46330253
    int m_numSgrp;
   //##ModelId=405B46330267
    int m_numSite;
    */
};



#endif /* CDiagBaseClass_h */

#ifndef CSCCP_CAPTURE_MANAGER_H_HEADER_INCLUDED
#define CSCCP_CAPTURE_MANAGER_H_HEADER_INCLUDED
//**************************************************************
//
//  Revision Information:
//
//  $Revision: 2 $
//  $Date:  10/19/04 9:15a $
//  $Author:    gschaps $
//
//**************************************************************
//
//  $Workfile:   CSCCaptureManager.h $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2003
//
//  Version:    1.0
//
//  Date:       03/15/04
//
//  Author:     Gary Schaps
//
//  Description:    The header file of class CSCCaptureManager 
//
//--------------------------------------------------------------

/*
#include "CscDmdApi.h"
#include <map>
#include "CSCGenericException.h"
#include "CSCBasicTypes.h"
#include "CSCRT_DPIN96RT.h"
#include "CSCCP_CaptureData.h"
#include "CSCCP_CaptureWriter.h"
#include "rt_common.h"
#include "DPIN96Type.h"
#include "CSCRM_ServicesResMapInterfaceImpl.h"
#include "CInstrumentType.h"

//##Documentation
//## This class creates the time/event pairs for each signal

class CSCCaptureManager
{
 public:

   //##ModelId=406088BA015E
   typedef std::map<csc::SignalID, std::vector<CSCCaptureData* > > CaptureDataMap;

   //##ModelId=406088BA017C
   typedef struct {
       std::string signalName;
       csc::UINT time;
       char event;
   }timeEvent;

   //##Documentation
   //## collect raw tsets, fsets and vector data from hardware
   //##ModelId=406088BC005D
   void collectHardwareData(csc::SignalID); 

   //##Documentation
   //## analyze raw tsets, fsets and vector data 
   //##ModelId=406088BC0071
   void analyzeHardwareData(csc::SignalID, const std::string& signalName, csc::VecMemAddr startAddr);

   //##Documentation
   //## release memory allocated by collectHardwareData()
   //##ModelId=406088BC0099
   void releaseHardwareData(csc::SignalID); 

   //##Documentation
   //## create a VCD file
   //##ModelId=406088BC00AD
   void createFile(const std::string& fileName); 

   //##Documentation
   //##ModelId=406088BC00C1
   void setVMemAddrs(const std::vector<csc::VecMemAddr>& vMemAddrs);

   //##Documentation
   //##ModelId=406088BC00D5
   int getEdgeInTime(int edgeNumber, csc_rt::UINT t1, csc_rt::UINT t2, csc_rt::UINT t3, csc_rt::UINT t4);

   //##Documentation
   //## analyze F1
   //##ModelId=406088BC0111
   void processF1(csc_rt::UINT format,
		  csc::UINT VData,
		  csc::UINT elapsedTime,
		  csc_rt::UINT f1,
		  const std::string& signalName);

   //##Documentation
   //## analyze F2
   //##ModelId=406088BC016B
   void processF2(csc_rt::UINT format,
		  csc::UINT VData,
		  csc::UINT elapsedTime,
		  csc_rt::UINT f2,
		  const std::string& signalName);

   //##Documentation
   //## analyze F3
   //##ModelId=406088BC01B1
   void processF3(csc_rt::UINT format,
		  csc::UINT VData,
		  csc::UINT elapsedTime,
		  csc_rt::UINT f3,
		  const std::string& signalName);

   //##Documentation
   //## analyze F4
   //##ModelId=406088BC0201
   void processF4(csc_rt::UINT format,
		  csc::UINT VData,
		  csc::UINT elapsedTime,
		  csc_rt::UINT f4,
		  const std::string& signalName);

   //##Documentation
   //##ModelId=406088BC0251
   static CSCCaptureManager* getInstance();

   //##Documentation
   //##ModelId=406088BC025C
   ~CSCCaptureManager();

   //##Documentation
   //## find the first edge in time
   //##ModelId=4068B50702AF
   csc_rt::UINT findFirst(csc_rt::UINT t1, csc_rt::UINT t2, csc_rt::UINT t3, csc_rt::UINT t4);

   //##Documentation
   //## find the first edge in time
   //##ModelId=4068B507033B
   csc_rt::UINT findFirst(csc_rt::UINT e1, csc_rt::UINT e2, csc_rt::UINT e3);

   //##Documentation
   //## analyze data collected from hardware
   //
   //##ModelId=40E0648901EF
   void analyzeData(csc_rt::UINT t1, csc_rt::UINT t2, csc_rt::UINT t3, csc_rt::UINT t4,
                    csc_rt::UINT f1, csc_rt::UINT f2, csc_rt::UINT f3, csc_rt::UINT f4,
		    csc::UINT vData, csc::UINT elapasedTime, const std::string& signalName); 

   //##Documentation
   //## convert a cycle count to elapsed time (sum the periods)
   //
   //##ModelId=41FFDCC30128
   csc::UINT calculateElapsedTime(csc::SignalID signal, csc::VecMemAddr startAddr);


 private:
    //##Documentation
    //## pointer to the only instance of this class
    //##ModelId=406088BB028D
   static CSCCaptureManager* m_pCaptureManager;

    //##Documentation
    //## vector memory addresses for all cycles requested
    //##ModelId=406088BB02AA
   std::vector<csc::VecMemAddr> m_VMemAddrs;

    //##Documentation
    //## a map of CSCCaptureData instances
    //##ModelId=406088BB0337
   CaptureDataMap m_CaptureData;

    //##Documentation
    //## pointer to a CSCCaptureWriter
    //##ModelId=406088BB035F
   CSCCaptureWriter* m_pCaptureWriter;

    //##Documentation
    //## pointer to an instance of the RT library wrapper
   DPIN96RT* m_pRT;

    //##Documentation
    //## constructor
    //##ModelId=406088BC025D
   CSCCaptureManager();

   //##ModelId=406088BB03A5
    static const csc::UINT32 LVM = 0x1;
   //##ModelId=406088BB03D7
    static const csc::UINT32 LVN = 0x2;
   //##ModelId=406088BC002B
    static const csc::UINT32 LVO = 0x4;

    static char m_CurrentState;

};

*/

#endif // CSCCP_CAPTURE_MANAGER_H_HEADER_INCLUDED

   
   
   
		     

  
   

   





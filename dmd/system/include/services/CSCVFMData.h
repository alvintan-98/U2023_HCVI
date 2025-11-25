//**************************************************************
//
//  Revision Information:
//
//  $Revision: 1 $
//  $Date:  07/18/03 4:30p $
//  $Author:    rtai $
//
//**************************************************************
//
//  $Workfile:   CSCVFMData.h $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2003
//
//  Version:    1.0
//
//  Date:       07/18/03
//
//  Author:     Regine Tai
//
//  Description:    The header file of class CSCVFMData 
//
//--------------------------------------------------------------
#ifndef SERVICES_DIAMOND_INSTRUMENT_CSCVFMDATA_H_HEADER_INCLUDED_C0EA4997
#define SERVICES_DIAMOND_INSTRUMENT_CSCVFMDATA_H_HEADER_INCLUDED_C0EA4997

#include <vector>
#include "CSCBasicTypes.h"
#include "CscDmdApi.h"

//##ModelId=3F1486CA026A
//##Documentation
//## This class holds the vector memory address of failed cycle and the failed
//## signal ID list. 
class CSCVFMData
{
 public:
   //##ModelId=3F14946600BE
   //##Documentation
   //## -------------------------------------------------------------------
   //## NAME
   //## 
   //##     getVmemAddr
   //## 
   //## SYNOPSIS
   //## 
   //##     VecMemAddr getVmemAddr();
   //## 
   //## RETURN VALUE
   //## 
   //##     VecMemAddr
   //## 
   //## ARGUMENTS
   //## 
   //##     None
   //## 
   //## DESCRIPTION
   //## 
   //##     It returns the vector memory address of failed cycle.
   //## -------------------------------------------------------------------
   csc::VecMemAddr getVmemAddr();

   //##ModelId=3F14946C03E7
   //##Documentation
   //## -------------------------------------------------------------------
   //## NAME
   //## 
   //##     getFailSignals
   //## 
   //## SYNOPSIS
   //## 
   //##     void getFailSignals(vector<SignalID> &listOfSignalID);
   //## 
   //## RETURN VALUE
   //## 
   //##     void
   //## 
   //## ARGUMENTS
   //## 
   //##     OUT:
   //##             vector<SignalID> &listOfSignalID
   //## 
   //## DESCRIPTION
   //## 
   //##     It returns the vector of failed signal IDs
   //## -------------------------------------------------------------------
   void getFailSignals(std::vector<csc::SignalID> &listOfSignalID);

   //##ModelId=4165ED06039F
   void getActualStates(std::vector<CSC::DMD::CSCCompareState> &actual);
   void getActualStatesPerEdge(std::vector<CSC::DMD::CSCCompareState> &actual, unsigned int edge);
   
   //##ModelId=4165ED0700A7
   void getExpectStates(std::vector<CSC::DMD::CSCCompareState> &expect);
   void getExpectStatesPerEdge(std::vector<CSC::DMD::CSCCompareState> &actual, unsigned int edge);

   //##ModelId=3F14947A00C6
   //##Documentation
   //## -------------------------------------------------------------------
   //## NAME
   //## 
   //##     setVmemAddr
   //## 
   //## SYNOPSIS
   //## 
   //##     void setVmemAddr(VecMemAddr vmemAddr);
   //## 
   //## RETURN VALUE
   //## 
   //##     void
   //## 
   //## ARGUMENTS
   //## 
   //##     IN:
   //##             VecMemAddr  vmemAddr	
   //## 
   //## DESCRIPTION
   //## 
   //##     It sets the vector memory address of failed cycle.
   //## -------------------------------------------------------------------
   void setVmemAddr(csc::VecMemAddr vmemAddr);

   //##ModelId=3F14947F018C
   //##Documentation
   //## -------------------------------------------------------------------
   //## NAME
   //## 
   //##     addFailSignals
   //## 
   //## SYNOPSIS
   //## 
   //##     void addFailSignals(SignalID SignalID);
   //## 
   //## RETURN VALUE
   //## 
   //##     void
   //## 
   //## ARGUMENTS
   //## 
   //##     IN:
   //##             SignalID SignalID
   //## 
   //## DESCRIPTION
   //## 
   //##     It adds one signal ID at a time.
   //## -------------------------------------------------------------------
   void addFailSignals(std::vector<csc::SignalID> &failSignals);
   
   //##ModelId=4165ED0701A2
   void addActualStates(std::vector<CSC::DMD::CSCCompareState> &actual);
   
   //##ModelId=4165ED070292
   void addExpectStates(std::vector<CSC::DMD::CSCCompareState> &expect);

   //##ModelId=3F29B11100B0
   void addFailSignal(csc::SignalID failSignal);
   
   //##ModelId=4165ED07038C
   void addActualState(CSC::DMD::CSCCompareState actual);
   void addActualStatePerEdge(CSC::DMD::CSCCompareState actual, unsigned int edge);
   
   //##ModelId=4165ED0800A9
   void addExpectState(CSC::DMD::CSCCompareState expect);
   void addExpectStatePerEdge(CSC::DMD::CSCCompareState actual, unsigned int edge);

   //##ModelId=3F15833203D8
   //##Documentation
   //## Constructor. 
   //## It initializes the member attributes.
   CSCVFMData();

   //##ModelId=3F15833801E1
   //##Documentation
   //## Desctructor.
   //## It frees the memory of m_failSignals. 
   ~CSCVFMData();

 private:
   //##ModelId=3F149368011F
   //##Documentation
   //## The vector memory address of failed cycle
   csc::VecMemAddr m_vmemAddr;

   //##ModelId=3F14936E01E6
   //##Documentation
   //## A vector of failed signal IDs
   std::vector<csc::SignalID> m_failSignals;

   //##ModelId=4165ED0601F0
   std::vector<CSC::DMD::CSCCompareState> m_actualStates;

   //##ModelId=4165ED060309
   std::vector<CSC::DMD::CSCCompareState> m_expectStates;

   // for four edges
   std::vector<CSC::DMD::CSCCompareState> m_actualStatesPerEdge[4];

   // for four edges
   std::vector<CSC::DMD::CSCCompareState> m_expectStatesPerEdge[4];
};



#endif /* SERVICES_DIAMOND_INSTRUMENT_CSCVFMDATA_H_HEADER_INCLUDED_C0EA4997 */

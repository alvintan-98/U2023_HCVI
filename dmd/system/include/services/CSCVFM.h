//**************************************************************
//
//  Revision Information:
//
//  $Revision: 1 $
//  $Date:  07/18/03 5:30p $
//  $Author:    rtai $
//
//**************************************************************
//
//  $Workfile:   CSCVFM.h $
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
//  Description:    The header file of class CSCVFM 
//
//--------------------------------------------------------------
#ifndef SERVICES_DIAMOND_INSTRUMENT_CSCVFM_H_HEADER_INCLUDED_C0EA28FD
#define SERVICES_DIAMOND_INSTRUMENT_CSCVFM_H_HEADER_INCLUDED_C0EA28FD

#include "CSCVFMData.h"
#include <map>
#include "CSCGenericException.h"
class CSCVFMData;

//##ModelId=3F149F1801CD
//##Documentation
//## This class holds the consolidated fail data that acquired
//## from each failed functional boards, such as DPIN128, or 96.
//## Now we only consider DPIN128's fail memory structure since 96 is not
//## available yet. 
//## The fail record contains fail cycle, fail vmem address, and fail signals.
//## The fail cycle is the same among the boards, so the consolidation is based
//## on the fail cycle. In this class, it holds the map of <failCycles,
//## CSCVFMData*>, where CSCVFMData stores the rest of fail data exclude the
//## fail cycle. The reason to separate is that the CSCVFMData may be expanded
//## if other functional boards are added and the fail data structure may be
//## different, but the pre-condition is that they all have the universal
//## unique cycle count. That is why using the map with fail cycle as the key
//## and the CSCVFMData is the value, then the elements will be automatically
//## sorted by the fail cycle in ascending order.
class CSCVFM
{
 public:
   //##ModelId=3F149F240146
   //##Documentation
   //## -------------------------------------------------------------------
   //## NAME
   //## 
   //##     insertFailRecord
   //## 
   //## SYNOPSIS
   //## 
   //##     void insertFaiRecord(CYCLE failCycle, CSCVFMData *);
   //## 
   //## RETURN VALUE
   //## 
   //##     void
   //## 
   //## ARGUMENTS
   //## 
   //##     IN:
   //##           CYCLE  failCycle;
   //##           CSCVFMData *vfmData
   //##  
   //##  DESCRIPTION
   //## 
   //##     It inserts a fail record into the m_failRecordMap. If the fail
   //##     cycle is found, replace the Vmem address by setVemeAddr() and
   //##     add the signal by using addFailSignal(). If fail cycle is not
   //##     found, insert a new record.
   //##     The Vmem address should be the same across different resources.
   //## 
   //## -------------------------------------------------------------------
   void insertFailRecord(csc::CycleCount failCycle, CSCVFMData* vfmData);

   //##ModelId=3F149F2C02AE
   //##Documentation
   //## -------------------------------------------------------------------
   //## NAME
   //## 
   //##     getFailRecord
   //## 
   //## SYNOPSIS
   //## 
   //##     void getFailRecord(CYCLE *failCycle, CSCVFMData **vfmData);
   //## 
   //## RETURN VALUE
   //## 
   //##     void
   //## 
   //## ARGUMENTS
   //## 
   //##     OUT:
   //##              CYCLE &failCycle
   //##              CSCVFMData *vfmData
   //## 
   //## DESCRIPTION
   //## 
   //##     It returns the current iterator of the VFM record from the
   //##     m_failRecordMap.
   //## -------------------------------------------------------------------
   void getFailRecord(csc::CycleCount *failCycle, CSCVFMData** vfmData);

   //##ModelId=3F149F8D0374
   //##Documentation
   //## Constructor.
   CSCVFM();

   //##ModelId=3F149F920140
   //##Documentation
   //## Destructor.
   //## It frees up the memory of m_failRecordMap.
   ~CSCVFM();

   // It frees up the memory of m_failRecordMap.
   //##ModelId=3F81A758035D
   void removeVFM();

   //##ModelId=3F15C34F010E
   //##Documentation
   //## -------------------------------------------------------------------
   //## NAME
   //## 
   //##     getFailCount
   //## 
   //## SYNOPSIS
   //## 
   //##     int getFailCount();
   //## 
   //## RETURN VALUE
   //## 
   //##     int
   //## 
   //## ARGUMENTS
   //## 
   //##     None
   //## 
   //## DESCRIPTION
   //## 
   //##     It returns the number of fail cycles.
   //## -------------------------------------------------------------------
   unsigned int getFailCount();

   // -------------------------------------------------------------------
   // NAME
   // 
   //     setIndex
   // 
   // SYNOPSIS
   // 
   //     void setIndex(unsigned int);
   // 
   // RETURN VALUE
   // 
   //     void
   // 
   // ARGUMENTS
   // 
   //     unsigned int
   // 
   // DESCRIPTION
   // 
   //     It sets the index to the m_failRecordMap
   // -------------------------------------------------------------------
   //##ModelId=3F15C6A10028
    void setIndex(unsigned int index);


   //## -------------------------------------------------------------------
   //## NAME
   //## 
   //##     insertCumulativeFail
   //## 
   //## SYNOPSIS
   //## 
   //##     void insertCumulativeFail();
   //## 
   //## RETURN VALUE
   //## 
   //##     void
   //## 
   //## ARGUMENTS
   //## 
   //##     vector<csc::SignalID> &failSignals
   //## 
   //## DESCRIPTION
   //## 
   //##     It inserts the ccumulated fail signals to m_cumulativeFailSignals
   //## -------------------------------------------------------------------
   //##ModelId=40E064A50099
   void insertCumulativeFail(std::vector<csc::SignalID> &signalList);


 private:
   //##ModelId=3F149F5B01D9
   //##Documentation
   //## It is a map of <failCycle, CSCVFMData *> where failCycle is the key
   //## to the CSCVFMData object. It is one to one mapping. By using map,
   //## the retrieving data is sorted by fail cycle in ascending order
   //## automatically.
   std::map<csc::CycleCount, CSCVFMData *> m_failRecordMap;

   //##ModelId=3F15C6FA038E
   //##Documentation
   //## It is the iterator for accessing m_failRecordMap
   std::map<csc::CycleCount, CSCVFMData *>::iterator m_failRecordIterator;

   //##ModelId=3F26D9FE039D
   unsigned int m_indexOfFailRecord;

   // Cumulative Fail Signal IDs
   //##ModelId=40E064A5005D
   std::vector<csc::SignalID> m_cumulativeFailSignals;

};



#endif /* SERVICES_DIAMOND_INSTRUMENT_CSCVFM_H_HEADER_INCLUDED_C0EA28FD */

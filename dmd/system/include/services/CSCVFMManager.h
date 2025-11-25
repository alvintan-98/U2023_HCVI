#pragma once
//**************************************************************
//
//  Revision Information:
//
//  $Revision: 1 $
//  $Date:  06/24/03 4:30p $
//  $Author:    rtai $
//
//**************************************************************
//
//  $Workfile:   CSCVFMManager.h $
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
//  Description:    The header file of class CSCVFMManager 
//
//--------------------------------------------------------------
#ifndef SERVICES_DIAMOND_INSTRUMENT_CSCVFMMANAGER_H_HEADER_INCLUDED_C0EA4782
#define SERVICES_DIAMOND_INSTRUMENT_CSCVFMMANAGER_H_HEADER_INCLUDED_C0EA4782

#include "CSCVFM.h"

//##ModelId=3F14862902DD
//##Documentation
//## This class creates the Virtual Fail Memory (VFM) for 
//## each qualified sites. It instantiates CSCVFM per site, and
//## holds the map of <qualifiedSites, CSCVFM*>. From the query 
//## point of view, the site will always be given in order to get
//## the corresponding VFM, so the site is the key to access VFM.
class CSCVFMManager
{
 public:
   // -------------------------------------------------------------------
   // NAME
   // 
   //     retrieveFailMemory
   // 
   // SYNOPSIS
   // 
   //     void retrieveFailMemory();
   // 
   // RETURN VALUE
   // 
   //     void
   // 
   // ARGUMENTS
   // 
   //     None
   // 
   // DESCRIPTION
   // 
   //     It retrieves fail pin memoery, fail vmemAddr and fail cycle memory 
   //     and create the fail data for each failed site.
   //     1. Get the resource ID that has pattern failed
   //     2. Loop thru each failed resource to read back the fail data,
   //        for each fail record
   //         2.1 Read back fail cycle, Vmem address, fail pins
   //         2.2 Loop thru each fail pins, by given RESID + CHANNEL to get
   //               SITE and SIGNALID, then insertFailRecord to CSCVFM
   //               according to the SITE.
   // 
   // -------------------------------------------------------------------
   //##ModelId=3F81A75803A3
   void retrieveFailMemory();

   //##Documentation
   //## -------------------------------------------------------------------
   //## NAME
   //## 
   //##     createVFM
   //## 
   //## SYNOPSIS
   //## 
   //##     void createVFM();
   //## 
   //## RETURN VALUE
   //## 
   //##     void
   //## 
   //## ARGUMENTS
   //## 
   //##     None
   //## 
   //## DESCRIPTION
   //## 
   //##     It creates the virtual fail memory (VFM) for each failed site.
   //##     It reads the cumulative fail pin registers to figure out what
   //##     pin fails and what is the corresponding site.
   //##     1. Get the resource ID that has pattern failed
   //##     2. Loop thru each failed resource to read back the cumulative fail pins ,
   //##         2.2 Loop thru each fail pins, by given RESID + CHANNEL to get
   //##               SITE and SIGNALID, then create the VFM construct 
   //##               for each fail site
   //## 
   //## -------------------------------------------------------------------
   //##ModelId=3F148A910110
   void createVFM();


   //##ModelId=3F1582EE03E4
   //##Documentation
   //## Constructor
   CSCVFMManager();

   //##ModelId=3F1582F70345
   //##Documentation
   //## Destructor.
   //## It frees up the memory of m_VFMmap.
   ~CSCVFMManager();


   //##ModelId=3F15C33900B2
   //##Documentation
   //## -------------------------------------------------------------------
   //## NAME
   //## 
   //##     getVFM
   //## 
   //## SYNOPSIS
   //## 
   //##     CSCVFM* getVFM(Site site);
   //## 
   //## RETURN VALUE
   //## 
   //##     bool
   //## 
   //## ARGUMENTS
   //## 
   //##     IN:
   //##             Site site
   //## 
   //## DESCRIPTION
   //## 
   //##     If the given site has fail data, it returns the reference of 
   //##     the VFM object, otherwise return 0
   //##     
   //## -------------------------------------------------------------------
   CSCVFM* getVFM(csc::Site site);

   //##ModelId=3F15C44800FA
   //##Documentation
   //## -------------------------------------------------------------------
   //## NAME
   //## 
   //##     getSiteStatus
   //## 
   //## SYNOPSIS
   //## 
   //##     CSCControlFlag getSiteStatus(Site site);
   //## 
   //## RETURN VALUE
   //## 
   //##     CSCControlFlag - PASS/FAIL
   //## 
   //## ARGUMENTS
   //## 
   //##     IN:
   //##             Site site
   //## 
   //## DESCRIPTION
   //## 
   //##     It returns PASS/FAIL by given a site number
   //## -------------------------------------------------------------------
   CSC::DMD::CSCControlFlags getSiteStatus(csc::Site site);

   //##ModelId=3F15C50F001C
   //##Documentation
   //## -------------------------------------------------------------------
   //## NAME
   //## 
   //##     setCaptureDepth
   //## 
   //## SYNOPSIS
   //## 
   //##     void setCaptureDepth(int depth);
   //## 
   //## RETURN VALUE
   //## 
   //##     void
   //## 
   //## ARGUMENTS
   //## 
   //##     IN:
   //##             int depth;
   //## 
   //## DESCRIPTION
   //## 
   //##     It sets the capture depth of VFM for each site.
   //## -------------------------------------------------------------------
   void setCaptureDepth(unsigned int depth);


   //##ModelId=3F1C2EAE02A4
   //##Documentation
   //## -------------------------------------------------------------------
   //## NAME
   //## 
   //##     removeVFM
   //## 
   //## SYNOPSIS
   //## 
   //##     void removeVFM();
   //## 
   //## RETURN VALUE
   //## 
   //##     void
   //## 
   //## ARGUMENTS
   //## 
   //##     None
   //## 
   //## DESCRIPTION
   //## 
   //##     It removes the virtual fail memory (VFM) that is created
   //## previously.
   //## -------------------------------------------------------------------
   void removeVFM();

   //##ModelId=3F1DCDE40201
   typedef std::map<csc::Site, CSCVFM *>::const_iterator VFM_ITR_TYPE;

   //##ModelId=4165EC530188
   static CSCVFMManager* getInstance();


   void setCaptureSource(CSC::DMD::CSCCaptureSource captureSource);


   void consolidateFailData(
       csc::Slot slot,
       unsigned int depth, 
       bool *failResult,
       CSC::DMD::CSCCompareState *actual,
       CSC::DMD::CSCCompareState *expect,
       std::vector<csc::CycleCount> cycleList,
       std::vector<csc::VecMemAddr> vMemAddrList,
       unsigned int chanStart,
       unsigned int chanEnd,
       std::vector<CSC::DMD::CSCCompareState> &actualPerEdge1,
       std::vector<CSC::DMD::CSCCompareState> &actualPerEdge2,
       std::vector<CSC::DMD::CSCCompareState> &actualPerEdge3,
       std::vector<CSC::DMD::CSCCompareState> &actualPerEdge4,
       std::vector<CSC::DMD::CSCCompareState> &expectPerEdge1,
       std::vector<CSC::DMD::CSCCompareState> &expectPerEdge2,
       std::vector<CSC::DMD::CSCCompareState> &expectPerEdge3,
       std::vector<CSC::DMD::CSCCompareState> &expectPerEdge4,
	   std::string &errorBuf);

 private:
   //##ModelId=3F1497380318
   //##Documentation
   //## It is the map of <site, CSCVFM> where site is the qualified site and it
   //## is the key to the CSCVFM object.
   std::map<csc::Site, CSCVFM *> m_VFMMap;

   //##ModelId=3F1DCDE7011F
   //##Documentation
   //## The capture depth of VFM
   unsigned int m_captureDepth;
   
   //##ModelId=4165EC530157
   static CSCVFMManager *m_VFMManager;

   CSC::DMD::CSCCaptureSource m_captureSource;

};



#endif /* SERVICES_DIAMOND_INSTRUMENT_CSCVFMMANAGER_H_HEADER_INCLUDED_C0EA4782 */

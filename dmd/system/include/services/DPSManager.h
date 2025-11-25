//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: DPSManager.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
// 
// Date: Nov 12, 2003
//
// Author: Regine Tai
//
// History:
//
// 11/12/03 RT: Created.
//
//-------------------------------------------------------------------

#ifndef INCLUDE_SERVICES_DPSMANAGER_H_HEADER_INCLUDED_C04D2D35
#define INCLUDE_SERVICES_DPSMANAGER_H_HEADER_INCLUDED_C04D2D35

#include "CSCRM_ResMap.h"
#include "CInstrumentManager.h"

// This class is to aquire the data from all the DPS type of boards and consolidates
// the data to be per site and per signal base. It is a singleton class, so make 
// the constructor private, and use getInstance() to instantiate.
//##ModelId=3FB2839602E5
class CSCDPSManager
{
 public:
   // -------------------------------------------------------------------
   // NAME
   // 
   //     getOverCurrentLatchStatus
   // 
   // RETURN VALUE
   // 
   //     bool - true if over current, otherwise false 
   // 
   // ARGUMENTS
   // 
   //     IN csc::SignalID  signalID
   //     IN unsigned long siteNum  
   //
   // DESCRIPTIONS:
   //  
   //       This method returns true if over current latch happened, otherwise
   //       returns false. Before calling this method, the acquireOverCurrentStatus
   //       is required to call first.
   //
   // NOTE: The function is obsolete
   // -------------------------------------------------------------------  
   //bool getOverCurrentLatchStatus(csc::SignalID signalID, unsigned long siteNum);


   // -------------------------------------------------------------------
   // NAME
   // 
   //     getMeasData
   // 
   // RETURN VALUE
   // 
   //     void 
   // 
   // ARGUMENTS
   // 
   //     IN csc::SignalID - elemental signal ID, not a group 
   //     IN unsigned long siteNum
   //
   // DESCRIPTIONS:
   //  
   //       This method returns the ADC measurement data by given
   //       a signalID and siteNum. 
   // -------------------------------------------------------------------  
   //double getMeasData(csc::SignalID signalID, unsigned long siteNum);

   //##ModelId=3FB28DC700D9
   ~CSCDPSManager();


 private:
   // acquire the over current source latch status
   // NOTE: The function is obsolete
   //##ModelId=3FFF1F0902CD
   void acquireOverCurrentLatchStatus();          
     
   //##ModelId=3FB28DBE0130
   CSCDPSManager();

   // resource map pointer
   //##ModelId=3FDE0D510189
   CSCRM_ResMapInterface *m_pResMap;
   
   // instrument manager pointer
   //##ModelId=3FDE0D5101A7
   CSCInstrumentManager *m_pInstMgr;

   // The ADC raw data array is number of physical DPS elements *
   // maximum number of instrument
   //##ModelId=3FDE0D5101CF
   double m_ADCDataAry[csc::NUMINSTRUMENTS][dps16::numPhysicalDPS];
                             
   //##ModelId=3FFF1F090238
   csc::UINT32 m_latchStatusAry[csc::NUMINSTRUMENTS];

   // Once the acquireMeasData has being called, the value would be true,
   // otherwise it is false
   //##ModelId=3FDE0D5101ED
   bool m_getAcquiredData;

   //##ModelId=3FDE0D51020E
   static CSCDPSManager *m_DPSManager;

   //##ModelId=3FFF1F090269
   int m_maskBit[dps16::numPhysicalDPS];

};



#endif /* INCLUDE_SERVICES_DPSMANAGER_H_HEADER_INCLUDED_C04D2D35 */

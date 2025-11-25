/******************************************************************************
 *
 *  Copyright: Credence Systems GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       BPMSpiRegCache.h
\par        Project:
               Project description
\brief      brief file description
\author     B.Heibler
\par        $Date: 2007-11-15 12:08:39 +0100 (Thu, 15 Nov 2007) $
\version    1.0
\par        $Revision: 3116 $
\par        $URL: http://lux/repos/rd40/trunk/dmd/system/src/services/BPMSpiRegCache.h $
\par        $Id: BPMSpiRegCache.h 3116 2007-11-15 11:08:39Z bheibler $
 

Helper class used by BPMSpiInterfaceImp to speed up performance of the
event routing. The current implementation of the event routing clears
all register before setting up the new route. So I use a cache to 
minimize register access.

******************************************************************************
*/
 

 
#ifndef BPMSPIREGCACHE_H
#define BPMSPIREGCACHE_H
 
/*****************************************************************************
 **  Includes
 ****************************************************************************/

#include "testerbus/instrument/InstrumentInfo.h"

/*****************************************************************************
 ****************************************************************************/
 

 
/*****************************************************************************
 **  Referenced Classes
 ****************************************************************************/
 
 
/*****************************************************************************
 ****************************************************************************/ 

 
#define BPM_MAX_ADDR_SPACE 0x800
#define BPM_NUM_ADDR_PAGES 2
 
 
/*****************************************************************************
 **
 **  Class Definition
 **
 ****************************************************************************/
 
/**
\brief Brief class description
\ingroup module  this tag is only required if this class is part of a module

Detailed description of the type

*/   
class BPMSpiRegCache
{
   
   public:
      BPMSpiRegCache();
      virtual ~BPMSpiRegCache();
      void setCacheInfo(LTXC::Core::InstrumentInfo const * instInfo, unsigned int module, unsigned int baseAddress); 
      void setActivePage(unsigned int page);
      void writeToCache(bool cacheEnabled, unsigned int address, unsigned int data);

      
   private:
      LTXC::Core::InstrumentInfo const *m_pInstInfo; 
      unsigned int      m_module;
      unsigned int      m_baseAddress;   
      unsigned int      m_activePage;
 
      typedef struct
      {
         bool written;
         unsigned int data;  
      } regDef_t;
      
      
      regDef_t m_regHardwareState[BPM_NUM_ADDR_PAGES][BPM_MAX_ADDR_SPACE];
      regDef_t m_regNewState[BPM_NUM_ADDR_PAGES][BPM_MAX_ADDR_SPACE];
      
      unsigned int m_minAddr[BPM_NUM_ADDR_PAGES];
      unsigned int m_maxAddr[BPM_NUM_ADDR_PAGES];
   
}; // BPMSpiRegCache

 


/*****************************************************************************
 ****************************************************************************/   



/*****************************************************************************
 **  Inline Functions
 ****************************************************************************/
 
/*****************************************************************************
 ****************************************************************************/ 
#endif

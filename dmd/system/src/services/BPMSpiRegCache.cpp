/******************************************************************************
 *
 *  Copyright: Credence Systems GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       BPMSpiRegCache.cc
\par        Project:
               Project description
\brief      brief file description
\author     B.Heibler
\par        $Date: 2007-11-15 12:08:39 +0100 (Thu, 15 Nov 2007) $
\version    1.0
\par        $Revision: 3116 $
\par        $URL: http://lux/repos/rd40/trunk/dmd/system/src/services/BPMSpiRegCache.cpp $
\par        $Id: BPMSpiRegCache.cpp 3116 2007-11-15 11:08:39Z bheibler $
 

Helper class used by BPMSpiInterfaceImp to speed up performance of the
event routing. The current implementation of the event routing clears
all register before setting up the new route. So I use a cache to 
minimize register access.

******************************************************************************
*/
 
 
/*****************************************************************************
 **  Includes
 ****************************************************************************/
#include "BPMSpiRegCache.h"
#include "BPMRegDef.h"
#include <vector>
#include <utility>
#include "testerbus/hwaccess/HWContext.h"       // HWContext

#include <cassert>




/*****************************************************************************
 ****************************************************************************/
 

  
/*****************************************************************************
 **  Referenced Classes
 ****************************************************************************/
 
/*****************************************************************************
 ****************************************************************************/ 
 
 
using namespace std;
using namespace CSC::Services;
using namespace LTXC;
 
/*****************************************************************************
 **  Global Variables
 ****************************************************************************/
 

 
/*****************************************************************************
 ****************************************************************************/ 

 
 
 
/*****************************************************************************
 ** Public Methods
 ****************************************************************************/  


/** 
******************************************************************************

\brief  nothing
\ingroup myModule  this tag is only required if the method belongs to a group
 
\param  a  no comment

\return    no comment
\retval    return value 1
\retval    return value 2

detailed function description


*****************************************************************************/
BPMSpiRegCache::BPMSpiRegCache()
{
	m_pInstInfo = 0;
	m_module = 0;
	m_baseAddress = 0;   
	m_activePage = 0;
    
    
    for(unsigned int page = 0; page < BPM_NUM_ADDR_PAGES; page++)
    {
		m_minAddr[page] = BPM_MAX_ADDR_SPACE -1;
		m_maxAddr[page] = 0;
        
        for(unsigned int address = 0; address < BPM_MAX_ADDR_SPACE; address++)
        {
	        m_regNewState[page][address].data = 0;
		    m_regNewState[page][address].written = false;   
	        m_regHardwareState[page][address].data = 0;        
		    m_regHardwareState[page][address].written = false;           
        }
    }
    
}

/** 
******************************************************************************

\brief  nothing
\ingroup myModule  this tag is only required if the method belongs to a group
 
\param  a  no comment

\return    no comment
\retval    return value 1
\retval    return value 2

detailed function description


*****************************************************************************/
BPMSpiRegCache::~BPMSpiRegCache()
{
}


/** 
******************************************************************************

\brief  nothing
\ingroup myModule  this tag is only required if the method belongs to a group
 
\param  a  no comment

\return    no comment
\retval    return value 1
\retval    return value 2

detailed function description


*****************************************************************************/
void BPMSpiRegCache::setCacheInfo(Core::InstrumentInfo const * instInfo, unsigned int module, unsigned int baseAddress)
{
	m_pInstInfo = instInfo;
	m_module = module;
	m_baseAddress = baseAddress;   

    
}


/** 
******************************************************************************

\brief  nothing
\ingroup myModule  this tag is only required if the method belongs to a group
 
\param  a  no comment

\return    no comment
\retval    return value 1
\retval    return value 2

detailed function description


*****************************************************************************/
void BPMSpiRegCache::setActivePage(unsigned int page)
{
  	m_activePage = page;  
}

/** 
******************************************************************************

\brief  nothing
\ingroup myModule  this tag is only required if the method belongs to a group
 
\param  a  no comment

\return    no comment
\retval    return value 1
\retval    return value 2

detailed function description


*****************************************************************************/
void BPMSpiRegCache::writeToCache(bool cacheEnabled, unsigned int address, unsigned int data)
{
    assert(address <= BPM_MAX_ADDR_SPACE);
    
    if(cacheEnabled)
    {
 	    m_regNewState[m_activePage][address].data = data;
	    m_regNewState[m_activePage][address].written = true;
    
	    if(address < m_minAddr[m_activePage])
    	  m_minAddr[m_activePage] = address;
    
	    if(address > m_maxAddr[m_activePage])
    	  m_maxAddr[m_activePage] =  address;
    }
    else  // if the cache is not active write now store the state to speed up further writes if the cache is enabled
    {
        m_regHardwareState[m_activePage][address].data = data;
        m_regHardwareState[m_activePage][address].written = true;
    }
      
}


/** 
******************************************************************************

\brief  nothing
\ingroup myModule  this tag is only required if the method belongs to a group
 
\param  a  no comment

\return    no comment
\retval    return value 1
\retval    return value 2

detailed function description


*****************************************************************************/


/*****************************************************************************
 ****************************************************************************/


/*****************************************************************************
 ** Protected Methods
 ****************************************************************************/  


/*****************************************************************************
 ****************************************************************************/




/*****************************************************************************
 ** Private Methods
 ****************************************************************************/  


/*****************************************************************************
 ****************************************************************************/

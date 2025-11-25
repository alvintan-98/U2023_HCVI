/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveInterface.h
\par        Project:
               Multiwave
\brief      rtom
\author     Marten Wobst
\par        $Date: 2007-06-29 11:41:14 +0200 (Fri, 29 Jun 2007) $
\version    1.0
\par        $Revision: 2224 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/

#ifndef CSC_MW_INTERFACE_H
#define CSC_MW_INTERFACE_H
             
// mw

#include "CSCMultiWavePerSignalInterface.h"

// std

#include <map>
#include <vector>
#include <string>

/**
\n CSCMultiWaveInterface is the abstract class that contains the Signal interface
*/

class CSCMultiWaveInterface
{
	public:
            virtual ~CSCMultiWaveInterface() {}
	
	/**
	\brief
	Get Multiwave Signalinterface by Name    
	\par Synopsis: cscTester->MultiWave()->Signal(const std::string& name)
	\param[in]  name   
	\arg signal name
	\returns CSCMultiWavePerSignalInterface*
	\arg Interface class
	*/		
	
	virtual CSCMultiWavePerSignalInterface* Signal(const std::string& name) = 0;

};

#endif


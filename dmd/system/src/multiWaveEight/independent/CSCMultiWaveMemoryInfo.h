 /******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveMemoryInfo.h
\par        Project:
               Multiwave
\brief      memory info
\author     Marten Wobst
\par        $Date: 2006-02-21 13:26:17 +0100 (Tue, 21 Feb 2006) $
\version    1.0
\par        $Revision: 508 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/

#ifndef CSC_MULTI_WAVE_8_MEMORY_INFO_H
#define CSC_MULTI_WAVE_8_MEMORY_INFO_H

#include <string>

class CSCMultiWaveMemoryInfo
{

	public:		CSCMultiWaveMemoryInfo(std::string name,unsigned int length,unsigned int address,std::string hash,bool hashSet);
				~CSCMultiWaveMemoryInfo();

	private:
	
				std::string 	m_name;
				std::string		m_hash;
				bool			m_hashSet;
				unsigned int	m_length;
				unsigned int	m_address;

};

#endif

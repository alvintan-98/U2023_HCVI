/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
 ******************************************************************************
\file       CSCMultiWaveRipplesRW.h
\par        Project:
               Multiwave
\brief      pmu
\author     Marten Wobst
\par        $Date: 2007-06-29 11:41:14 +0200 (Fri, 29 Jun 2007) $
\version    1.0
\par        $Revision: 2224 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

 ******************************************************************************
 */
      
#ifndef MULTIWAVE_RIPPLES_RW_H
#define MULTIWAVE_RIPPLES_RW_H

//

#include "CSCTransCodeBuffer.h"

// xml

#include <xercesc/parsers/XercesDOMParser.hpp>
#include <xercesc/dom/DOM.hpp>
#include <xercesc/sax/HandlerBase.hpp>
#include <xercesc/util/XMLString.hpp>
#include <xercesc/util/PlatformUtils.hpp>

//

XERCES_CPP_NAMESPACE_USE

#include "CSCMultiWaveRipples.h"

// class

class CSCMultiWaveRipplesRW 
{
	public:
	
		CSCMultiWaveRipplesRW(CSCMultiWaveRipples *mother);
		~CSCMultiWaveRipplesRW();
	private:
		
		// XML 
				
		XercesDOMParser			*m_parser;
		ErrorHandler			*m_parserErrorHandler;
		CSCXMLTranscodeBuffer	m_tb;
		CSCMultiWaveRipples 	*m_mother;
};

#endif

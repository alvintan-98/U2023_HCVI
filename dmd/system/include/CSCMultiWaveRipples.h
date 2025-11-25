/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveRipples.h
\par        Project:
               Multiwave
\brief      CSCMultiWaveRipples
\author     Marten Wobst
\par        $Date: 2007-08-13 09:27:48 +0200 (Mon, 13 Aug 2007) $
\version    1.0
\par        $Revision: 2408 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/

#ifndef CSC_MULTIWAVE_MULTIWAVE_RIPPLES_H
#define CSC_MULTIWAVE_MULTIWAVE_RIPPLES_H

//diamond

#include "CscDmdApi.h"

//std

#include <string>
#include <vector>

//multiwave

#include "CSCMultiWaveValidator.h"
#include <stdarg.h>
#include <sstream>
#include <iostream>

// fref

class DspWaveform;
class CSCMultiWaveRipplesRW;

//namespace multiwave
//{
	const double LOOP_FOREVER       = 0;
//}
	

class CSCSyncTracks
{
	public:
	
			CSCSyncTracks(const CSC::DMD::CSCSyncTypes &syncType,const CSC::DMD::CSCSyncOperation &initValue = CSC::DMD::SET_LOW);
			~CSCSyncTracks();
			
			void set(CSC::DMD::CSCSyncOperation type,unsigned int begin,unsigned int width = 1);

	private:

			typedef std::vector<CSC::DMD::CSCSyncOperation> 	syncs_t;
			typedef syncs_t::iterator							syncsIt_t; 
			
			syncs_t								m_syncs;
			CSC::DMD::CSCSyncTypes				m_syncType;	
};

class CSCMultiWaveRipples
{
		public:
		
#ifndef DOXYGEN_SHOULD_SKIP_THIS
		
				CSCMultiWaveRipples(const std::string& name);
				virtual ~CSCMultiWaveRipples();
				
				std::string getName();
				
				virtual std::vector< std::string > getAttributes() = 0;
				virtual std::string getAttributeValue(const std::string &) = 0;
				virtual void setAttributeValue(const std::string &,const std::string &) = 0;	
				
		protected:
		
				virtual const char *getIdentifyName() = 0;
				
		private:

				std::string m_name;
				CSCMultiWaveRipplesRW	*m_rw;
				
#endif /* DOXYGEN_SHOULD_SKIP_THIS */

};



#endif

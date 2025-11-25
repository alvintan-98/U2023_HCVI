/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       MultiWaveTypeMux.h
\par        Project:
               Multiwave
\brief      mux
\author     Marten Wobst
\par        $Date: 2007-06-29 11:41:14 +0200 (Fri, 29 Jun 2007) $
\version    1.0
\par        $Revision: 2224 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/

#ifndef MULTIWAVE_TYPE_8_MUX_H
#define MULTIWAVE_TYPE_8_MUX_H

// dmd

#include "CSCBasicTypes.h"
#include "CscDmdApi.h"

// class

class CSCMultiWaveType;

class CSCMultiWaveTypeMux
{
	public:
			CSCMultiWaveTypeMux(CSCMultiWaveType *);
			~CSCMultiWaveTypeMux();
			
			// chan_type =  0  : Both ADC and DAC channels
			//           =  1  : ADC channels only
			//           = -1  : DAC channels only
			void connect(csc::UINT32 signalId,CSC::DMD::CSCLinkPath path,CSC::DMD::CSCMuxPath mode, int chan_type=0);
//			void getConnection(csc::UINT32 signalId,CSC::DMD::CSCLinkPath path,CSC::DMD::CSCMuxPath &mode);
			
	private:
		
			CSCMultiWaveType *m_type;
};

#endif


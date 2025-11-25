/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveTypeDDS.h
\par        Project:
               Multiwave
\brief      DDS
\author     Marten Wobst
\par        $Date: 2007-06-29 11:41:14 +0200 (Fri, 29 Jun 2007) $
\version    1.0
\par        $Revision: 2224 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/

#ifndef MULTIWAVE_TYPE_8_DDS_H
#define MULTIWAVE_TYPE_8_DDS_H

// dmd

#include "CSCBasicTypes.h"
#include "CscDmdApi.h"

// fref

class CSCMultiWaveType;

// class

class CSCMultiWaveTypeDDS
{
	public:
			CSCMultiWaveTypeDDS(CSCMultiWaveType *);
			~CSCMultiWaveTypeDDS();
			
			// set
			
			void setRefFrequency(csc::UINT32 signalId,CSC::DMD::CSCClockSelection,double);
			void powerUpRefClock(csc::UINT32 signalId,CSC::DMD::CSCClockSelection,bool enable);
	private:

			CSCMultiWaveType *m_type;
};

#endif

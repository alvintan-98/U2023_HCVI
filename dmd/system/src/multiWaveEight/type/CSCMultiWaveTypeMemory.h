/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       MultiWaveTypeMemory.h
\par        Project:
               Multiwave
\brief      pmu
\author     Marten Wobst
\par        $Date: 2007-12-10 11:55:45 +0100 (Mon, 10 Dec 2007) $
\version    1.0
\par        $Revision: 3259 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/
      
#ifndef MULTIWAVE_8_MEMORY_H
#define MULTIWAVE_8_MEMORY_H

//std
#include <vector>

//mw

#include "CSCMultiWaveRipples.h"
#include "cosmlib/array/ArrayDefinitions.h" // In /vobs/lc-comp/cosmos/cosmlib/array/ArrayDefinitions.h
#include "CSCBasicTypes.h"

class CSCMultiWaveMemoryInfo;
class CSCMultiWaveType;
class CSCMultiWaveEightCard;
class CSCMultiWaveArbitraryWave;

class CSCMultiWaveTypeMemory
{
	public:
			CSCMultiWaveTypeMemory(CSCMultiWaveType *);
			~CSCMultiWaveTypeMemory();
			
			void getWaveformDataArray(CSCMultiWaveEightCard&, csc::Channel, const std::string&, CSC::DMD::CSCSignalPath,
									  LTXC::Cosmos::ArrayOfDouble&, LTXC::Cosmos::ArrayOfInt&);

			void getWaveform(csc::SignalID signalId,CSCMultiWaveArbitraryWave *);
			void loadWaveform(csc::SignalID signalId,CSCMultiWaveArbitraryWave *);  // auto alloc
		
			void createWaveform(csc::SignalID signalId,CSCMultiWaveArbitraryWave *);		// auto alloc
			void removeWaveform(csc::SignalID signalId,CSCMultiWaveArbitraryWave *);		// auto free	
			unsigned int getSizeOfMemory(csc::UINT32 signalId);
			
			void measRamDataClk(csc::SignalID signalId,double &f);
			void setMeasRamDataClk(csc::UINT32 signalId,double t);
			
			void blockUpload(csc::UINT32 signalId,csc::UINT32 *data,unsigned char *sync,unsigned int count,unsigned int address);
			void blockDownload(csc::UINT32 signalId,csc::UINT32 *data,unsigned char *sync,unsigned int count,unsigned int address);
			
			
			
	private:
		
			CSCMultiWaveType		*m_type;
};

#endif


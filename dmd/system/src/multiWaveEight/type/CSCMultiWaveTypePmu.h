/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       MultiWaveTypePmu.h
\par        Project:
               Multiwave
\brief      pmu
\author     Marten Wobst
\par        $Date: 2007-11-26 09:23:41 +0100 (Mon, 26 Nov 2007) $
\version    1.0
\par        $Revision: 3175 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/
      
#ifndef MULTIWAVE_8_PMU_H
#define MULTIWAVE_8_PMU_H

//

#include "CSCBasicTypes.h"
#include "CscDmdApi.h"

// stdc

#include <values.h>

// fref

class CSCMultiWaveType;
class CSCMultiWaveEightPmuTools;

// class

class CSCMultiWaveTypePmu
{
	public:
				CSCMultiWaveTypePmu(CSCMultiWaveType *);
				~CSCMultiWaveTypePmu();

				void setForceMode(csc::UINT32 signalId,const CSC::DMD::CSCForceMode mode);
				
				/*
				
				CSC::DMD::CSCForceMode
				
				IFVM 		
				VFIM 		
				IFIM 		
				VFVM 		
				RFIM 		
				RFVM 		
				MIXED 		
				UNKNOWN_FORCEMODE
				
				*/
				
				
//				CSC::DMD::CSCForceMode getForceMode(csc::UINT32 signalId);
				
				void setVForce(csc::UINT32 signalId,double voltage,double range);
//				void getVForce(csc::UINT32 signalId,double &voltage);
//				bool getVRange(csc::UINT32 signalId,double &range);
				
				void setIForce(csc::UINT32 signalId,double current,double range);
//				void getIForce(csc::UINT32 signalId,double &current);
//				bool getIRange(csc::UINT32 signalId,double &range);
				
				void setVMeasRange(csc::UINT32 signalId,double p,double n = MAXDOUBLE);
				void setIMeasRange(csc::UINT32 signalId,double range);
				
				void setVClampPositive(csc::UINT32 signalId,double pClamp);
				void setVClampNegative(csc::UINT32 signalId,double nClamp);
				
//				void getVClampPositive(csc::UINT32 signalId,double &pClamp);
//				void getVClampNegative(csc::UINT32 signalId,double &nClamp);
				
				void turnOn(csc::UINT32 signalId);
				void turnOff(csc::UINT32 signalId);
				
				void linkFS(csc::UINT32 signalId,bool on);
				
				void setMultiple(csc::UINT32,csc::UINT32);
				void getMultiple(csc::UINT32,csc::UINT32 &);
				
				void trigger(csc::UINT32 signalId);

				void getMeasValueV(csc::UINT32 signalId,double &value);
				void getMeasValueI(csc::UINT32 signalId,double &value);
				
				//
							
				void isBusy(csc::UINT32 signalId,bool &);
//				void isTurnOn(csc::UINT32 signalId,bool &);
//				void islinkFS(csc::UINT32 signalId,bool &);
				
				
				// cal
				
				void setMeasGain(csc::UINT32 signalId,int value);
				void setMeasOffset(csc::UINT32 signalId,int value);
				
				void setForceGain(csc::UINT32 signalId,int value);
				void setForceOffset(csc::UINT32 signalId,int value);
				
				void getMeasGain(csc::UINT32 signalId,int &value);

				void setClampGainP(csc::UINT32 signalId,int value);
				void setClampGainN(csc::UINT32 signalId,int value);

				void setClampOffsetP(csc::UINT32 signalId,int value);
				void setClampOffsetN(csc::UINT32 signalId,int value);

				void readCalDataFromEeprom(csc::UINT32 signalId);
				void writeCalDataToEeprom(csc::UINT32 signalId);
	                       
	private:

				class CSCMultiWaveType		*m_type;  
};

#endif

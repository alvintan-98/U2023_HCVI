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
      
#ifndef MULTIWAVE_8_CARD_PMU_H
#define MULTIWAVE_8_CARD_PMU_H

// mw

#include "CSCMultiWavePmuTypes.h"
#include "CSCMultiWaveEightParts.h"

// dmd

#include "CSCBasicTypes.h"
#include "CscDmdApi.h"

// std

#include <vector>
#include <string>

// class

class CSCMultiWaveEightCardPmu : public CSCMultiWaveCardParts
{
	public:
				CSCMultiWaveEightCardPmu(multiwave::CSCMultiWaveCardPartsParamter_t *);
				virtual ~CSCMultiWaveEightCardPmu();
			
				virtual void setForceMode(csc::UINT32 signalId,const CSC::DMD::CSCForceMode mode);
				virtual CSC::DMD::CSCForceMode getForceMode(csc::UINT32 channel);
				
				virtual void setVForce(csc::UINT32 signalId,csc::UINT32 voltage,multiwave::pmu::range_voltage range);
				virtual void getVForce(csc::UINT32 channel,csc::UINT32 &voltage);
				virtual bool getVRange(csc::UINT32 channel,multiwave::pmu::range_voltage &range);
				
				virtual void setIForce(csc::UINT32 signalId,csc::UINT32 current,multiwave::pmu::range_current range);
				virtual void getIForce(csc::UINT32 channel,csc::UINT32 &current);
				virtual bool getIRange(csc::UINT32 channel,multiwave::pmu::range_current &range);
				
				virtual void setVMeasRange(csc::UINT32 signalId,multiwave::pmu::range_voltage range);
				virtual void setIMeasRange(csc::UINT32 signalId,multiwave::pmu::range_current range);
								
				virtual void getVMeasRange(csc::UINT32 channel,multiwave::pmu::range_voltage &range);
				virtual void getIMeasRange(csc::UINT32 channel,multiwave::pmu::range_current &range);

				virtual void setVClampPositive(csc::UINT32 signalId,csc::UINT32 pClamp);
				virtual void setVClampNegative(csc::UINT32 signalId,csc::UINT32 nClamp);
				
				virtual void getVClampPositive(csc::UINT32 channel,csc::UINT32 &pClamp);
				virtual void getVClampNegative(csc::UINT32 channel,csc::UINT32 &nClamp);
				
				virtual void isBusy(csc::UINT32 channel,bool &);

				virtual void turnOn(csc::UINT32 signalId);
				virtual void turnOff(csc::UINT32 signalId);	
				virtual void isTurnOn(csc::UINT32 channel,bool &);

				virtual void linkFS(csc::UINT32 signalId,bool on);	
				virtual void islinkFS(csc::UINT32 channel,bool &);
				
				virtual void setMultiple(csc::UINT32 signalId,csc::UINT32 count);
				virtual void getMultiple(csc::UINT32 channel,csc::UINT32 &count);
				
				virtual void trigger(csc::UINT32 signalId);

				virtual void getMeasValueV(csc::UINT32 channel,csc::UINT32 &value,csc::UINT32 &count);
				virtual void getMeasValueI(csc::UINT32 channel,csc::UINT32 &value,csc::UINT32 &count);

				virtual bool setIRange(csc::UINT32 signalId,multiwave::pmu::range_current range);
				virtual bool setVRange(csc::UINT32 signalId,multiwave::pmu::range_voltage range);
				
				//
				
				virtual void setMeasGain(csc::UINT32 signalId,int value);
				virtual void setMeasOffset(csc::UINT32 signalId,int value);
				
				virtual void setForceGain(csc::UINT32 signalId,int value);
				virtual void setForceOffset(csc::UINT32 signalId,int value);
				
				virtual void getMeasGain(csc::UINT32 channel,int &value);
				virtual void getMeasOffset(csc::UINT32 channel,int &value);
				
				virtual void getForceGain(csc::UINT32 channel,int &value);
				virtual void getForceOffset(csc::UINT32 channel,int &value);

				virtual void writeCalDataToEeprom(csc::UINT32 signalId);
				virtual void readCalDataFromEeprom(csc::UINT32 signalId);
				
				virtual void setClampOffsetN(csc::UINT32 channel,int value);
				virtual void setClampOffsetP(csc::UINT32 channel,int value);
				virtual void setClampGainN(csc::UINT32 channel,int value);
				virtual void setClampGainP(csc::UINT32 channel,int value);

//				virtual void getClampOffsetN(csc::UINT32 channel,int &value);
//				virtual void getClampOffsetP(csc::UINT32 channel,int &value);
//				virtual void getClampGainN(csc::UINT32 channel,int &value);
//				virtual void getClampGainP(csc::UINT32 channel,int &value);
//

				virtual void initRegister();
				void init();
				virtual std::string className() { return "CSCMultiWaveEightCardPmu"; }	
				
				// range stuff
				
				virtual double rangeEnumToVoltage(multiwave::pmu::range_voltage range,bool *isOk = NULL);
				virtual multiwave::pmu::range_voltage rangeVoltageToEnum(double range,bool *isOk = NULL);
				virtual double rangeEnumToCurrent(multiwave::pmu::range_current current,bool *isOk = NULL);
				virtual multiwave::pmu::range_current rangeCurrentToEnum(double current,bool *isOk = NULL);
				
				virtual csc::UINT32 voltageDoubleTo32(double &,double &);
				virtual csc::UINT32 forceDoubleTo32(double &,double &);
				virtual csc::UINT32 pclampDoubleTo32(double &);
				virtual csc::UINT32 nclampDoubleTo32(double &);

	protected:
	
				virtual void getMeasValue(csc::UINT32 channel,csc::UINT32 &value,csc::UINT32 &count);
				virtual bool pollMeas(csc::UINT32 channel,csc::UINT32 count);
	                        virtual void turn(csc::UINT32 signalId,bool on);

};


#endif

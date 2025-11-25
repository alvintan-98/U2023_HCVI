/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveRamp.h
\par        Project:
               Multiwave
\brief      ...
\author     Marten Wobst
\par        $Date: 2007-08-06 14:55:09 +0200 (Mon, 06 Aug 2007) $
\version    1.0
\par        $Revision: 2370 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/

#ifndef CSC_MULTIWAVE_MULTIWAVE_RAMP_WAVE_H
#define CSC_MULTIWAVE_MULTIWAVE_RAMP_WAVE_H

//multiwave

#include "CSCMultiWaveRipples.h"

/**
\n CSCMultiWaveRampWave is the abstract class is used to generate a triangle waveform 
on the generator output.
This signal can be used for threshold tests on DUT inputs.
*/

class CSCMultiWaveRampWave : public CSCMultiWaveRipples
{	
	public:
	
		typedef enum
		{
			DIRECTION_POSITIVE,
			DIRECTION_NEGATIVE
			
		} rampDirection_t;
	
		/** 
		\brief 
		Select the generator or digitizer signal path. This is necessary due to the different
		data format in the memory for data up and download.
		\param[in] path
		\arg LOW_FREQUENCY
		\arg HIGH_FREQUENCY
		\returns void
		*/ 
			
		void setPath(CSC::DMD::CSCSignalPath path);
		
		/** 
		\brief 
		Setup the loop mode for waveform generation
		\param[in] loop
		\arg CONDITION number of waveform cycles to generate (eg. 1.3 generates 1.3 times the waveform)
		\arg 0 thru n
		\arg CONDITION endless waveform generation
		\arg 0
		\arg LOOP_FOREVER
		\returns void
		*/ 
		
		void setLoop(double loop);
		
		/** 
		\brief setMin
		\param[in] minU
		\arg minimum
		\returns void
		*/ 
		
		void setMin(double minU);
		
		/** 
		\brief setMax
		\param[in] maxU
		\arg maximum
		\returns void
		*/ 
		
		void setMax(double maxU);
		
		/** 
		\brief set the start direction
		\param[in] direction
		\arg DIRECTION_POSITIVE
		\arg DIRECTION_NEGATIVE
		\returns void
		*/ 
		
		void setStartDirection(rampDirection_t direction);
		
		/** 
		\brief set positive slew rate
		\param[in] pos
		\arg slew rate
		\returns void
		*/ 
		
		void setSlewRatePositive(double pos);
		
		/** 
		\brief set negative slew rate
		\param[in] neg
		\arg slew rate
		\returns void
		*/
		
		void setSlewRateNegative(double neg);
		
		/** 
		\brief setStartOffset
		\param[in] start
		\arg start offset
		\returns void
		*/ 
		
		void setStartOffset(double start);
		
		/** 
		\brief getPath
		\returns CSC::DMD::CSCSignalPath
		\arg LOW_FREQUENCY
		\arg HIGH_FREQUENCY
		\see setPath
		*/ 
		
		CSC::DMD::CSCSignalPath getPath();
		
		/** 
		\brief getLoop
		\returns loop
		\see setLoop
		*/
		
		double getLoop();
		
		/** 
		\brief getMin
		\returns min
		\see setMin
		*/
		
		double getMin();
		
		/** 
		\brief getMax
		\returns max
		\see setMax
		*/
		
		double getMax();
		
		/** 
		\brief getStartDirection
		\returns rampDirection_t
		\arg DIRECTION_POSITIVE
		\arg DIRECTION_NEGATIVE
		*/ 
		
		rampDirection_t getStartDirection();
		
		/** 
		\brief getSlewRatePositive
		\returns positive slew rate
		\see setSlewRatePositive
		*/
		
		double getSlewRatePositive();
		
		/** 
		\brief getSlewRateNegative
		\returns negative slew rate
		\see setSlewRatePositive
		*/
		
		double getSlewRateNegative();
		
		/** 
		\brief getStartOffset
		\returns offset
		\see setPhaseOffset
		*/
		
		double getStartOffset();

#ifndef DOXYGEN_SHOULD_SKIP_THIS
						
			CSCMultiWaveRampWave(const std::string& name);
			
			virtual std::vector< std::string > getAttributes();
			virtual std::string getAttributeValue(const std::string &);
			virtual void setAttributeValue(const std::string &,const std::string &);
			
	protected:
		
		virtual const char *getIdentifyName();
			
	private:
	
			class validRampWave : public multiwave::extended::abstractValid
			{
				public:		
							validRampWave();
							virtual ~validRampWave();
							
							virtual void valueRead();
							virtual void valueWrite();
			};
			
			multiwave::extended::valid<CSC::DMD::CSCSignalPath,CSCMultiWaveRampWave::validRampWave>		m_path;
			multiwave::extended::valid<rampDirection_t,CSCMultiWaveRampWave::validRampWave>				m_direction;
			multiwave::extended::valid<double,CSCMultiWaveRampWave::validRampWave>						m_loop;
			multiwave::extended::valid<double,CSCMultiWaveRampWave::validRampWave>						m_min;
			multiwave::extended::valid<double,CSCMultiWaveRampWave::validRampWave>						m_max;
			multiwave::extended::valid<double,CSCMultiWaveRampWave::validRampWave>						m_mPos;
			multiwave::extended::valid<double,CSCMultiWaveRampWave::validRampWave>						m_mNeg;
			multiwave::extended::valid<double,CSCMultiWaveRampWave::validRampWave>						m_start;

#endif /* DOXYGEN_SHOULD_SKIP_THIS */

};

#endif

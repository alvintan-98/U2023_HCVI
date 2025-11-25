/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveArbitrary.h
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

#ifndef CSC_MULTIWAVE_MULTIWAVE_ARB_WAVE_H
#define CSC_MULTIWAVE_MULTIWAVE_ARB_WAVE_H

//multiwave

#include "CSCMultiWaveRipples.h"

// std

#include <map>

/**
\n CSCMultiWaveArbitraryWave is the abstract class is used to generate and digitize arbitrary waveforms. 
Random data can be downloaded to the per channel generator memory. Also captured data from the
digitizer memory is uploaded using the arbitrary waveform object.
/see CSCMultiWaveMemoryPerSignalInterface
/see CSCMultiWaveArmCtrlPerSignalInterface
*/

class CSCMultiWaveArbitraryWave : public CSCMultiWaveRipples
{   	
	public:
	
		/** 
		\brief 
		Set pointer to waveform data
		\param[in] dspWaveformPointer 
		\arg dspwaveform pointer
		\returns void
		*/ 
	
		void setDspWaveform(DspWaveform *dspWaveformPointer);
		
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
		Setup the length of the sample array
		\param[in] length
		\arg length of wave
		\returns void 
		*/
		
		void setLength(unsigned int length);
		
		/** 
		\brief 
		Set the number of ADC samples skipped during waveform recording.
		E.g.: 1 store every sampled data, 4: store every 4th converter sample and skip three
		samples
		increment: 1..max number of samples
		Note: For arbitrary generator mode the increment must be set to 1.
		This means every sample is generated.
		\param[in] inc
		\arg increment
		\returns void
		*/ 
		
		void setIncrement(unsigned int inc);
		
		/** 
		\brief
		Setup the start offset
		\param[in] offset
		\arg offset
		\returns void
		*/ 
		
		void setOffset(unsigned int offset);
		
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
		\brief 
		Setup the amplitude of the waveform to be generated. The amplitude must not
		exceed the range setting of the generator.
		\param[in] amplitude
		\arg UNIT volt
		\arg MIN 0
		\arg MAX range
		\returns void
		*/
		
		void setAmplitude(double amplitude);
		
		/** 
		\brief 
		Setup range
		\param[in] range
		\arg UNIT volt
		\returns void
		*/
		
		void setRange(double range);
		
		/** 
		\brief
		Setup the segment count
		\param[in] segmentCount
		\arg segmentCount
		\returns void
		*/
		
		void setSegmentCount(unsigned int segmentCount);

		/** 
		\brief getAmplitude
		\returns amplitude
		\arg UNIT volt
		\see setAmplitude
		*/ 
		
		double getAmplitude();
		
		/** 
		\brief getDspWaveform	
		\returns DspWaveform
		\see setDspWaveform
		*/ 
		
		DspWaveform *getDspWaveform();
		
		/** 
		\brief getPath
		\returns CSC::DMD::CSCSignalPath
		\arg LOW_FREQUENCY
		\arg HIGH_FREQUENCY
		\see setPath
		*/ 
		
		CSC::DMD::CSCSignalPath getPath();
		
		/** 
		\brief getLength
		\returns length
		\see setLength 
		*/
		
		unsigned int getLength();
		
		/** 
		\brief getIncrement
		\returns increment
		\see setIncrement
		*/ 
		
		unsigned int getIncrement();
		
		/** 
		\brief getOffset
		\returns offset
		\see setOffset
		*/ 
		
		unsigned int getOffset();
		
		/** 
		\brief getLoop
		\returns loop
		\see setLoop
		*/
		
		double getLoop();
		
		/** 
		\brief getRange
		\returns range
		\see setRange
		*/
		
		double getRange();
		
		/** 
		\brief getSegmentCount
		\returns segment count
		\see setSegmentCount
		*/
		
		unsigned int getSegmentCount();
		
#ifndef DOXYGEN_SHOULD_SKIP_THIS
		
		CSCMultiWaveArbitraryWave(const std::string& name);
		
		virtual std::vector< std::string > getAttributes();
		virtual std::string getAttributeValue(const std::string &);
		virtual void setAttributeValue(const std::string &,const std::string &);
	
	protected:
		
		virtual const char *getIdentifyName();
			
	private:
	
		class validArbitraryWave : public multiwave::extended::abstractValid
		{
			public:		
						validArbitraryWave();
						virtual ~validArbitraryWave();
						
						virtual void valueRead();
						virtual void valueWrite();
		};

		multiwave::extended::valid<DspWaveform*,CSCMultiWaveArbitraryWave::validArbitraryWave> 				m_dspwaveform;
		multiwave::extended::valid<CSC::DMD::CSCSignalPath,CSCMultiWaveArbitraryWave::validArbitraryWave>	m_path;
		
		multiwave::extended::valid<unsigned int,CSCMultiWaveArbitraryWave::validArbitraryWave>				m_length;
		multiwave::extended::valid<unsigned int,CSCMultiWaveArbitraryWave::validArbitraryWave> 			m_inc;
		multiwave::extended::valid<unsigned int,CSCMultiWaveArbitraryWave::validArbitraryWave> 			m_offset;
		multiwave::extended::valid<double,CSCMultiWaveArbitraryWave::validArbitraryWave>					m_loop;
		multiwave::extended::valid<double,CSCMultiWaveArbitraryWave::validArbitraryWave>					m_amplitude;
		multiwave::extended::valid<double,CSCMultiWaveArbitraryWave::validArbitraryWave>					m_range;
		multiwave::extended::valid<unsigned int,CSCMultiWaveArbitraryWave::validArbitraryWave> 			m_segmentCount;
		
#endif /* DOXYGEN_SHOULD_SKIP_THIS */

};  

#endif

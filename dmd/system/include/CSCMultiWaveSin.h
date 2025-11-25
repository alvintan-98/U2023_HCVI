/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveSin.h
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

#ifndef CSC_MULTIWAVE_MULTIWAVE_SIN_WAVE_H
#define CSC_MULTIWAVE_MULTIWAVE_SIN_WAVE_H

//multiwave

#include "CSCMultiWaveRipples.h"

/**
\n CSCMultiWaveSineWave is the abstract class is used to generate sin waveforms. 
Each Generator channel contains a sine wave table with a length of 1024 samples in
the onboard FPGA. This allows generation of sine waves without downloading data to
the onboard memory.
*/

class CSCMultiWaveSineWave : public CSCMultiWaveRipples
{	
	public:
	
	/** 
	\brief 
	Select the generator or digitizer signal path. This is necessary due to the different
	data format in the memory for data up and download.
	\param[in] path
	\arg LOW_FREQUENCY
	\arg HIGH_FREQUENCY
	\returns void
	\par Example
	\code
	// awg sine wave setup

	CSCMultiWaveSineWave sinWave("hf_sine");
	
	sinWave.setPath(HIGH_FREQUENCY);
	sinWave.setIncrement(1);
	sinWave.setLoop(LOOP_FOREVER);
	sinWave.setAmplitude( 2.7 );
	
	cscTester->MultiWave()->Signal("sigA")->ConnectionCtrl()->connect(SIGNAL_PATH_HF,MUX_DIFFERENTIAL);
	
	cscTester->MultiWave()->Signal("sigA")->OutputCtrl()->setHfFilter(F_1P2_MHZ);
	cscTester->MultiWave()->Signal("sigA")->OutputCtrl()->setHfRange(2.7);
	
	cscTester->MultiWave()->Signal("sigA")->ArmCtrl()->armAWG(&sinWave);
	cscTester->MultiWave()->Signal("sigA")->OutputCtrl()->start();
	\endcode
	*/ 
	
	void setPath(CSC::DMD::CSCSignalPath path);
	
	/** 
	\brief  
	Set the start position for sine waveform generation in the internal sine wave table.
	\param[in] offset
	\arg MIN 0
	\arg MAX 2 * PI 
	\returns void
	*/
	
	void setPhaseOffset(double offset);
	
	/**
	\brief 
	Setup the amplitude of the waveform to be generated. The amplitude must not
	exceed the range setting of the generator.
	\param[in] amplitude
	\arg UNIT volt
	\arg MIN 0
	\arg MAX range
	\returns void
	\see setPath
	*/
		
	void setAmplitude(double amplitude);
	
	/** 
	\brief
	Set the increment value of the data pointer of the sine waveform data. With the help of
	the increment it is possible to generate different sine output frequencies without
	touching the converter sample clock.
	E.g. Increment of 3 triples the output frequency compared to increment 1.
	Only every 3rd sample of the internal sine wave table gets generated.
	\param[in] inc
	\arg MIN 1
	\arg MAX 1023
	\returns void
	\see setPath
	*/ 
		
	void setIncrement(unsigned int inc);
	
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
	\brief getPath
	\returns CSC::DMD::CSCSignalPath
	\arg LOW_FREQUENCY
	\arg HIGH_FREQUENCY
	*/

	CSC::DMD::CSCSignalPath getPath();
	
	/** 
	\brief getOffset
	\returns offset
	\see setPhaseOffset
	*/ 

	unsigned int getOffset();
	
	/** 
	\brief getIncrement
	\returns increment
	\see setIncrement
	*/ 
		
	unsigned int getIncrement();
	
	/** 
	\brief getLoop
	\returns loop
	\see setLoop
	*/

	double getLoop();
	
	/** 
	\brief getAmplitude
	\returns amplitude
	\arg UNIT volt
	\see setAmplitude
	*/ 

	double getAmplitude();

#ifndef DOXYGEN_SHOULD_SKIP_THIS		
		
		CSCMultiWaveSineWave(const std::string& name);	

		virtual std::vector< std::string > getAttributes();
		virtual std::string getAttributeValue(const std::string &);
		virtual void setAttributeValue(const std::string &,const std::string &);

	protected:
		
		virtual const char *getIdentifyName();		
		
	private:
		void setOffset(unsigned int offset);
	
		class validSineWave : public multiwave::extended::abstractValid
		{
			public:		
						validSineWave();
						virtual ~validSineWave();
						
						virtual void valueRead();
						virtual void valueWrite();
		};
		
		multiwave::extended::valid<CSC::DMD::CSCSignalPath,CSCMultiWaveSineWave::validSineWave>	m_path;
		multiwave::extended::valid<unsigned int,CSCMultiWaveSineWave::validSineWave> 			m_inc;
		multiwave::extended::valid<unsigned int,CSCMultiWaveSineWave::validSineWave> 			m_offset;
		multiwave::extended::valid<double,CSCMultiWaveSineWave::validSineWave>					m_loop;
		multiwave::extended::valid<double,CSCMultiWaveSineWave::validSineWave>					m_amplitude;

#endif /* DOXYGEN_SHOULD_SKIP_THIS */
		
};

#endif
